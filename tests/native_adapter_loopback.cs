using System;
using System.Buffers.Binary;
using System.Linq;
using System.Net;
using System.Net.Sockets;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Security.Cryptography.X509Certificates;
using System.Threading;
using System.Threading.Tasks;

public static partial class AuthenticatedLoopback
{
    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    private delegate IntPtr CreateHost(uint limit, [Out] byte[] session, [Out] byte[] lobby);
    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    private delegate void Destroy(IntPtr handle);
    [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
    private delegate IntPtr Accept(IntPtr host, IntPtr socket, ulong channel, int approved, IntPtr local,
        IntPtr root, byte[] pinnedClient, out ulong superseded);
    [UnmanagedFunctionPointer(CallingConvention.Cdecl, CharSet = CharSet.Unicode)]
    private delegate IntPtr Dial(IntPtr socket, IntPtr local, IntPtr root, byte[] pinnedHost,
        [MarshalAs(UnmanagedType.LPWStr)] string name, byte[] request, [Out] byte[] response);
    [UnmanagedFunctionPointer(CallingConvention.Cdecl, CharSet = CharSet.Unicode)]
    private delegate IntPtr DialRoute(IntPtr socket, IntPtr local, IntPtr root, byte[] pinnedHost,
        [MarshalAs(UnmanagedType.LPWStr)] string name, int lobby, byte[] reconnect, [Out] byte[] response);

    public static void RunNative(string library)
    {
        IntPtr dll = NativeLibrary.Load(library);
        try { VerifyNative(dll); }
        finally { NativeLibrary.Free(dll); }
    }

    private static T Export<T>(IntPtr dll, string name) where T : Delegate =>
        Marshal.GetDelegateForFunctionPointer<T>(NativeLibrary.GetExport(dll, name));

    private static void VerifyNative(IntPtr dll)
    {
        var create = Export<CreateHost>(dll, "vr_p1_create");
        var destroy = Export<Destroy>(dll, "vr_p1_destroy");
        var closeLink = Export<Destroy>(dll, "vr_p1_close_link");
        var accept = Export<Accept>(dll, "vr_p1_accept");
        var acceptDirect = Export<Accept>(dll, "vr_p1_accept_direct");
        var dial = Export<Dial>(dll, "vr_p1_connect");
        var dialRoute = Export<DialRoute>(dll, "vr_p1_connect_route");
        using X509Certificate2 ca = CreateCa("VoidRelay native loopback CA");
        using X509Certificate2 hostCert = Issue(ca, true);
        using X509Certificate2 clientCert = Issue(ca, false);
        using X509Certificate2 otherClient = Issue(ca, false);
        using X509Certificate2 otherHost = Issue(ca, true);
        using X509Certificate2 unrelatedCa = CreateCa("VoidRelay native untrusted CA");
        byte[] session = new byte[32];
        byte[] lobby = new byte[32];
        IntPtr host = create(8, session, lobby);
        if (host == IntPtr.Zero) throw new InvalidOperationException("Native host allocation failed.");
        using var stopDirectory = new CancellationTokenSource();
        string directory = Guid.NewGuid().ToString("N");
        Task directoryServer = VoidRelayLobbyDirectory.Serve(directory, TimeSpan.FromSeconds(30), stopDirectory.Token);

        (bool, byte[], ulong) Exchange(ulong channel, byte[] lobbyId, byte[] reconnect,
            X509Certificate2 presentedClient, X509Certificate2 pinnedClient, X509Certificate2 pinnedHost,
            int approved, X509Certificate2 clientTrust = null, string hostName = HostName, byte protocol = 1,
            bool directOnly = false, int? lookup = null)
        {
            byte[] request = new byte[120];
            Array.Copy(Probe, request, 4);
            request[7] = protocol;
            Array.Copy(System.Text.Encoding.ASCII.GetBytes("0.10.0_2"), 0, request, 8, 8);
            Array.Copy(session, 0, request, 24, 32);
            Array.Copy(lobbyId, 0, request, 56, 32);
            Array.Copy(reconnect, 0, request, 88, 32);
            byte[] response = new byte[38];
            var listener = new TcpListener(IPAddress.Loopback, 0);
            listener.Start();
            try
            {
                var endpoint = (IPEndPoint)listener.LocalEndpoint;
                if (!CryptographicOperations.FixedTimeEquals(lobbyId, new byte[32]))
                {
                    string lobbyHex = Convert.ToHexString(lobbyId);
                    byte[] advertisement = VoidRelayLobbyDirectory.Entry(lobbyHex, Convert.ToHexString(session),
                        endpoint.Address.GetAddressBytes(), (ushort)endpoint.Port);
                    if (!VoidRelayLobbyDirectory.Register(directory, advertisement).GetAwaiter().GetResult())
                        throw new InvalidOperationException("Could not register the test lobby.");
                    byte[] resolved = VoidRelayLobbyDirectory.Lookup(directory, lobbyHex).GetAwaiter().GetResult();
                    if (resolved == null) throw new InvalidOperationException("Could not resolve the test lobby.");
                    Array.Copy(resolved, 32, request, 24, 32);
                    endpoint = new IPEndPoint(new IPAddress(resolved.AsSpan(64, 4)),
                        BinaryPrimitives.ReadUInt16BigEndian(resolved.AsSpan(68, 2)));
                }
                var server = Task.Run(() =>
                {
                    using TcpClient peer = listener.AcceptTcpClient();
                    var acceptMode = directOnly ? acceptDirect : accept;
                    IntPtr link = acceptMode(host, peer.Client.Handle, channel, approved, hostCert.Handle,
                        ca.Handle, pinnedClient.GetCertHash(HashAlgorithmName.SHA256), out ulong superseded);
                    if (link != IntPtr.Zero) closeLink(link);
                    return (link != IntPtr.Zero, superseded);
                });
                using (var peer = new TcpClient(AddressFamily.InterNetwork))
                {
                    peer.Connect(endpoint.Address, endpoint.Port);
                    IntPtr local = presentedClient?.Handle ?? IntPtr.Zero;
                    IntPtr root = (clientTrust ?? ca).Handle;
                    byte[] pin = pinnedHost.GetCertHash(HashAlgorithmName.SHA256);
                    IntPtr link = lookup.HasValue
                        ? dialRoute(peer.Client.Handle, local, root, pin, hostName, lookup.Value, reconnect, response)
                        : dial(peer.Client.Handle, local, root, pin, hostName, request, response);
                    if (link != IntPtr.Zero) closeLink(link);
                    peer.Close();
                    var result = server.GetAwaiter().GetResult();
                    bool both = link != IntPtr.Zero && result.Item1;
                    if ((link != IntPtr.Zero) != result.Item1)
                        throw new InvalidOperationException("Only one native endpoint accepted the exchange.");
                    return (both, response, result.Item2);
                }
            }
            finally { listener.Stop(); }
        }

        try
        {
            var empty = new byte[32];
            var wrongHost = Exchange(1, empty, empty, clientCert, clientCert, otherHost, 1);
            var wrongClient = Exchange(1, lobby, empty, otherClient, clientCert, hostCert, 1);
            var wrongTrust = Exchange(1, empty, empty, clientCert, clientCert, hostCert, 1, unrelatedCa);
            var wrongName = Exchange(1, empty, empty, clientCert, clientCert, hostCert, 1, null, "other.test");
            var missingClient = Exchange(1, empty, empty, null, clientCert, hostCert, 1);
            if (new[] { wrongHost, wrongClient, wrongTrust, wrongName, missingClient }
                .Any(test => test.Item1 || test.Item2[0] != 0))
                throw new InvalidOperationException("An unexpected peer reached native admission.");
            var incompatible = Exchange(1, empty, empty, clientCert, clientCert, hostCert, 1, null, HostName, 2);
            if (incompatible.Item1 || incompatible.Item2[4] != 1)
                throw new InvalidOperationException("Native adapter accepted an incompatible VoidRelay protocol.");
            var denied = Exchange(1, lobby, empty, clientCert, clientCert, hostCert, 0);
            if (denied.Item1 || denied.Item2[4] != 4)
                throw new InvalidOperationException("Native lobby join did not respect host refusal.");
            var noLobby = Exchange(1, lobby, empty, clientCert, clientCert, hostCert, 1, directOnly: true);
            var noListing = Exchange(1, empty, empty, clientCert, clientCert, hostCert, 1,
                directOnly: true, lookup: 1);
            if (noLobby.Item1 || noLobby.Item2[4] != 10 || noListing.Item1 || noListing.Item2[0] != 0)
                throw new InvalidOperationException("The Internet-direct listener provided lobby access.");
            var direct = Exchange(1, empty, empty, clientCert, clientCert, hostCert, 1, directOnly: true, lookup: 0);
            if (!direct.Item1 || direct.Item2[5] != 1)
                throw new InvalidOperationException("Native authenticated direct join failed.");
            var token = new byte[32];
            Array.Copy(direct.Item2, 6, token, 0, 32);
            for (byte slot = 2; slot < 8; ++slot)
            {
                using X509Certificate2 next = Issue(ca, false);
                var guest = Exchange(slot, lobby, empty, next, next, hostCert, 1);
                if (!guest.Item1 || guest.Item2[5] != slot)
                    throw new InvalidOperationException("Native adapter assigned the wrong guest slot.");
            }
            var full = Exchange(8, lobby, empty, otherClient, otherClient, hostCert, 1);
            if (full.Item1 || full.Item2[4] != 5)
                throw new InvalidOperationException("Native adapter exceeded the host-inclusive limit.");
            var otherIdentity = Exchange(8, lobby, token, otherClient, otherClient, hostCert, 1);
            if (otherIdentity.Item1)
                throw new InvalidOperationException("Another authenticated identity used the seated peer's token.");
            var resumed = Exchange(8, lobby, token, clientCert, clientCert, hostCert, 1);
            if (!resumed.Item1 || resumed.Item2[5] != 1 || resumed.Item3 != 1)
                throw new InvalidOperationException("Native lobby reconnect did not supersede the direct channel.");
            Console.WriteLine("Native DLL mutual TLS, Internet-direct lobby exclusion, directory-resolved LAN lobby, capacity and reconnect passed.");
        }
        finally
        {
            stopDirectory.Cancel();
            try { directoryServer.GetAwaiter().GetResult(); }
            finally { destroy(host); }
        }
    }
}
