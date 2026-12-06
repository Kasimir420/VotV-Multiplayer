using System;
using System.Collections.Generic;
using System.IO;
using System.Net;
using System.Net.Sockets;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Security.Cryptography.X509Certificates;
using System.Text;
using System.Threading;
using System.Threading.Tasks;

public sealed class VoidRelaySessionController : IDisposable
{
    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    private delegate IntPtr Create(uint limit, [Out] byte[] session, [Out] byte[] lobby);
    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    private delegate void Free(IntPtr value);
    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    private delegate void Disconnect(IntPtr host, ulong channel, int deliberate);
    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    private delegate IntPtr Accept(IntPtr host, IntPtr socket, ulong channel, int approved, IntPtr local,
        IntPtr root, byte[] pinnedClient, out ulong superseded);
    [UnmanagedFunctionPointer(CallingConvention.Cdecl, CharSet = CharSet.Unicode)]
    private delegate IntPtr Join(IntPtr socket, IntPtr local, IntPtr root, byte[] pinnedHost,
        [MarshalAs(UnmanagedType.LPWStr)] string name, int lobby, byte[] reconnect, [Out] byte[] response);

    private static readonly string[] Refusals = { "", "protocol", "game build", "session", "host declined",
        "session full", "stale reconnect", "channel in use", "offer not delivered", "host unavailable",
        "wrong lobby", "unauthenticated", "peer already seated" };
    private const string HostName = "voidrelay.test";
    private readonly string role;
    private readonly IPAddress address;
    private readonly int port;
    private readonly bool internet;
    private readonly IPAddress guestSource;
    private readonly X509Certificate2 local;
    private readonly X509Certificate2 root;
    private readonly byte[] pin;
    private readonly IntPtr library;
    private readonly Create create;
    private readonly Free destroy;
    private readonly Free closeLink;
    private readonly Accept accept;
    private readonly Accept acceptDirect;
    private readonly Join join;
    private readonly Disconnect disconnect;
    private readonly byte[] reconnect = new byte[32];

    public VoidRelaySessionController(string dll, string profile)
    {
        string[] fields = File.ReadAllLines(Path.Combine(profile, "route.txt"));
        internet = fields.Length == 5 && fields[3] == "internet-direct";
        if ((fields.Length != 3 && !internet) || (fields[0] != "host" && fields[0] != "guest")
            || !IPAddress.TryParse(fields[1], out address)
            || !int.TryParse(fields[2], out port) || port < 1 || port > 65535)
            throw new InvalidDataException("Expected a paired host or guest profile with an IPv4 route.");
        role = fields[0];
        bool hosting = role == "host";
        if (internet)
        {
            if ((hosting ? !PrivateAddress(address) || IPAddress.IsLoopback(address) : !PublicAddress(address))
                || (fields[4].Length != 0 && (!hosting || !IPAddress.TryParse(fields[4], out guestSource)
                    || !PublicAddress(guestSource))))
                throw new InvalidDataException("The Internet route does not match the paired bind, destination or source policy.");
        }
        else if (!PrivateAddress(address))
        {
            throw new InvalidDataException("A public destination requires a generated Internet-direct profile.");
        }
        library = NativeLibrary.Load(Path.GetFullPath(dll));
        try
        {
            create = Export<Create>("vr_p1_create");
            destroy = Export<Free>("vr_p1_destroy");
            closeLink = Export<Free>("vr_p1_close_link");
            accept = Export<Accept>("vr_p1_accept");
            acceptDirect = Export<Accept>("vr_p1_accept_direct");
            join = Export<Join>("vr_p1_connect_route");
            disconnect = Export<Disconnect>("vr_p1_disconnect");
            root = ReadPublic(profile, "root.cer");
            using X509Certificate2 peer = ReadPublic(profile, "peer.cer");
            pin = peer.GetCertHash(HashAlgorithmName.SHA256);
            byte[] pfx = File.ReadAllBytes(Path.Combine(profile, "identity.pfx"));
            try
            {
                string password = File.ReadAllText(Path.Combine(profile, "identity.password")).Trim();
#pragma warning disable SYSLIB0057 // Compatible with the Windows runner's PowerShell and .NET 8.
                local = new X509Certificate2(pfx, password, X509KeyStorageFlags.UserKeySet);
#pragma warning restore SYSLIB0057
            }
            finally { CryptographicOperations.ZeroMemory(pfx); }
            if (!local.HasPrivateKey) throw new InvalidDataException("Profile is missing its role's private key.");
        }
        catch
        {
            local?.Dispose();
            root?.Dispose();
            NativeLibrary.Free(library);
            throw;
        }
    }

    private static X509Certificate2 ReadPublic(string profile, string file)
    {
#pragma warning disable SYSLIB0057
        return new X509Certificate2(File.ReadAllBytes(Path.Combine(profile, file)));
#pragma warning restore SYSLIB0057
    }

    internal static bool PrivateAddress(IPAddress address)
    {
        if (address.AddressFamily != AddressFamily.InterNetwork) return false;
        byte[] o = address.GetAddressBytes();
        return o[0] == 127 || o[0] == 10 || (o[0] == 172 && o[1] >= 16 && o[1] <= 31)
            || (o[0] == 192 && o[1] == 168);
    }

    internal static bool PublicAddress(IPAddress address)
    {
        if (address.AddressFamily != AddressFamily.InterNetwork || PrivateAddress(address)) return false;
        byte[] o = address.GetAddressBytes();
        return o[0] != 0 && o[0] < 224
            && !(o[0] == 100 && o[1] >= 64 && o[1] <= 127)
            && !(o[0] == 169 && o[1] == 254)
            && !(o[0] == 192 && ((o[1] == 0 && (o[2] == 0 || o[2] == 2))
                || (o[1] == 31 && o[2] == 196) || (o[1] == 52 && o[2] == 193)
                || (o[1] == 88 && o[2] == 99) || (o[1] == 175 && o[2] == 48)))
            && !(o[0] == 198 && (o[1] == 18 || o[1] == 19 || (o[1] == 51 && o[2] == 100)))
            && !(o[0] == 203 && o[1] == 0 && o[2] == 113);
    }

    private T Export<T>(string name) where T : Delegate =>
        Marshal.GetDelegateForFunctionPointer<T>(NativeLibrary.GetExport(library, name));

    private static bool Disconnected(TcpClient peer) => peer.Client.Poll(0, SelectMode.SelectRead);

    private async Task Host(CancellationToken stop)
    {
        var listener = new TcpListener(address, port);
        var guests = new Dictionary<ulong, (TcpClient Socket, IntPtr Link)>();
        IntPtr host = create(8, new byte[32], new byte[32]);
        if (host == IntPtr.Zero) throw new InvalidOperationException("Could not create the native session.");
        try
        {
            listener.Server.ExclusiveAddressUse = true;
            listener.Start(8);
            Console.WriteLine("P1 host listening on " + address + ":" + port
                + (internet ? "; Internet direct only" : "") + "; pre-approved peer pin required.");
            ulong channel = 0;
            while (!stop.IsCancellationRequested)
            {
                foreach (ulong left in new List<ulong>(guests.Keys))
                {
                    if (!Disconnected(guests[left].Socket)) continue;
                    CloseGuest(left);
                    disconnect(host, left, 0);
                    Console.WriteLine("P1 guest disconnected.");
                }
                if (!listener.Pending())
                {
                    await Task.Delay(50, stop);
                    continue;
                }
                TcpClient peer = listener.AcceptTcpClient();
                if (guestSource != null
                    && (peer.Client.RemoteEndPoint is not IPEndPoint source || !source.Address.Equals(guestSource)))
                {
                    peer.Dispose();
                    Console.WriteLine("P1 incoming connection outside the configured guest source was refused.");
                    continue;
                }
                channel++;
                Accept acceptRoute = internet ? acceptDirect : accept;
                IntPtr link = acceptRoute(host, peer.Client.Handle, channel, 1, local.Handle, root.Handle, pin,
                    out ulong superseded);
                if (link == IntPtr.Zero)
                {
                    peer.Dispose();
                    Console.WriteLine("P1 incoming connection refused.");
                    continue;
                }
                if (superseded != 0 && guests.ContainsKey(superseded)) CloseGuest(superseded);
                guests.Add(channel, (peer, link));
                Console.WriteLine("P1 authenticated guest admitted; connected guests: " + guests.Count + ".");
            }
        }
        finally
        {
            listener.Stop();
            foreach (ulong remaining in new List<ulong>(guests.Keys)) CloseGuest(remaining);
            destroy(host);
        }

        void CloseGuest(ulong id)
        {
            var guest = guests[id];
            closeLink(guest.Link);
            guest.Socket.Dispose();
            guests.Remove(id);
        }
    }

    private async Task Client(bool lobby, CancellationToken stop)
    {
        using var peer = new TcpClient(AddressFamily.InterNetwork);
        using var deadline = CancellationTokenSource.CreateLinkedTokenSource(stop);
        deadline.CancelAfter(TimeSpan.FromSeconds(8));
        await peer.ConnectAsync(address, port, deadline.Token);
        byte[] response = new byte[38];
        IntPtr link = join(peer.Client.Handle, local.Handle, root.Handle, pin, HostName, lobby ? 1 : 0,
            reconnect, response);
        if (link == IntPtr.Zero)
        {
            int refusal = response[4];
            if (refusal == 6) CryptographicOperations.ZeroMemory(reconnect);
            Console.WriteLine("P1 join refused: " + (refusal > 0 && refusal < Refusals.Length
                ? Refusals[refusal] : "peer authentication or transport failed") + ".");
            CryptographicOperations.ZeroMemory(response);
            return;
        }
        Array.Copy(response, 6, reconnect, 0, reconnect.Length);
        byte slot = response[5];
        CryptographicOperations.ZeroMemory(response);
        try
        {
            Console.WriteLine("P1 authenticated " + (lobby ? "lobby" : "direct") + " join; slot " + slot + ".");
            while (!stop.IsCancellationRequested && !Disconnected(peer)) await Task.Delay(100, stop);
            Console.WriteLine("P1 session link closed.");
        }
        finally { closeLink(link); }
    }

    public async Task Watch(string mailbox, CancellationToken stop)
    {
        Directory.CreateDirectory(mailbox);
        using var ownership = new FileStream(Path.Combine(mailbox, "controller.lock"),
            FileMode.OpenOrCreate, FileAccess.ReadWrite, FileShare.None);
        string nonce = Convert.ToHexString(RandomNumberGenerator.GetBytes(16)).ToLowerInvariant();
        string ready = Path.Combine(mailbox, "ready");
        string request = Path.Combine(mailbox, "request");
        File.Delete(request); // Ignore commands from a previous controller.
        File.WriteAllText(ready, nonce, Encoding.ASCII);
        Console.WriteLine("P1 controller ready for the verified game's title-menu commands.");
        Task work = null;
        CancellationTokenSource action = null;
        try
        {
            while (!stop.IsCancellationRequested)
            {
                if (work?.IsCompleted == true)
                {
                    await Finish(work);
                    action.Dispose();
                    action = null;
                    work = null;
                }
                string command = ReadRequest(request, nonce);
                if (command == "stop") action?.Cancel();
                else if (command != null && work == null)
                {
                    bool hosting = command == "host" && role == "host";
                    bool joining = (command == "direct" || (!internet && command == "lobby")) && role == "guest";
                    if (hosting || joining)
                    {
                        action = CancellationTokenSource.CreateLinkedTokenSource(stop);
                        CancellationToken token = action.Token;
                        work = Task.Run(() => hosting ? Host(token) : Client(command == "lobby", token));
                    }
                    else Console.WriteLine("P1 command unavailable for this profile.");
                }
                await Task.Delay(100, stop);
            }
        }
        catch (OperationCanceledException) when (stop.IsCancellationRequested) { }
        finally
        {
            File.Delete(ready);
            action?.Cancel();
            if (work != null) await Finish(work);
            action?.Dispose();
        }
    }

    private static string ReadRequest(string path, string nonce)
    {
        if (!File.Exists(path)) return null;
        try
        {
            string value;
            using (var stream = new FileStream(path, FileMode.Open, FileAccess.Read, FileShare.None))
            {
                if (stream.Length > 40) return null;
                using var reader = new StreamReader(stream, Encoding.ASCII, false);
                value = reader.ReadToEnd();
            }
            if (!value.StartsWith(nonce + "\n", StringComparison.Ordinal)) return null;
            return value.Substring(nonce.Length + 1);
        }
        finally { File.Delete(path); }
    }

    private static async Task Finish(Task work)
    {
        try { await work; }
        catch (OperationCanceledException) { }
        catch (SocketException error) { Console.WriteLine("P1 route error: " + error.SocketErrorCode + "."); }
        catch (Exception error) { Console.WriteLine("P1 action failed: " + error.GetType().Name + "."); }
    }

    public void Dispose()
    {
        CryptographicOperations.ZeroMemory(reconnect);
        local.Dispose();
        root.Dispose();
        NativeLibrary.Free(library);
    }
}
