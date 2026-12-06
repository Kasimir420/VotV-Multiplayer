using System;
using System.Net;
using System.Net.Sockets;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Security.Cryptography.X509Certificates;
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
        var dial = Export<Dial>(dll, "vr_p1_connect");
        using X509Certificate2 ca = CreateCa("VoidRelay native loopback CA");
        using X509Certificate2 hostCert = Issue(ca, true);
        using X509Certificate2 clientCert = Issue(ca, false);
        using X509Certificate2 otherClient = Issue(ca, false);
        using X509Certificate2 otherHost = Issue(ca, true);
        byte[] session = new byte[32];
        byte[] lobby = new byte[32];
        // Host plus one guest. Reconnect must reuse the occupied seat.
        IntPtr host = create(2, session, lobby);
        if (host == IntPtr.Zero) throw new InvalidOperationException("Native host allocation failed.");

        (bool, byte[], ulong) Exchange(ulong channel, byte[] lobbyId, byte[] reconnect,
            X509Certificate2 presentedClient, X509Certificate2 pinnedClient, X509Certificate2 pinnedHost,
            int approved)
        {
            byte[] request = new byte[120];
            Array.Copy(Probe, request, 4);
            request[7] = 1;
            Array.Copy(System.Text.Encoding.ASCII.GetBytes("0.10.0_2"), 0, request, 8, 8);
            Array.Copy(session, 0, request, 24, 32);
            Array.Copy(lobbyId, 0, request, 56, 32);
            Array.Copy(reconnect, 0, request, 88, 32);
            byte[] response = new byte[38];
            var listener = new TcpListener(IPAddress.Loopback, 0);
            listener.Start();
            try
            {
                var server = Task.Run(() =>
                {
                    using TcpClient peer = listener.AcceptTcpClient();
                    IntPtr link = accept(host, peer.Client.Handle, channel, approved, hostCert.Handle,
                        ca.Handle, pinnedClient.GetCertHash(HashAlgorithmName.SHA256), out ulong superseded);
                    if (link != IntPtr.Zero) closeLink(link);
                    return (link != IntPtr.Zero, superseded);
                });
                using (var peer = new TcpClient(AddressFamily.InterNetwork))
                {
                    peer.Connect(IPAddress.Loopback, ((IPEndPoint)listener.LocalEndpoint).Port);
                    IntPtr link = dial(peer.Client.Handle, presentedClient.Handle, ca.Handle,
                        pinnedHost.GetCertHash(HashAlgorithmName.SHA256), HostName, request, response);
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
            if (wrongHost.Item1 || wrongClient.Item1 || wrongHost.Item2[0] != 0 || wrongClient.Item2[0] != 0)
                throw new InvalidOperationException("An unexpected peer reached native admission.");
            var denied = Exchange(1, lobby, empty, clientCert, clientCert, hostCert, 0);
            if (denied.Item1 || denied.Item2[4] != 4)
                throw new InvalidOperationException("Native lobby join did not respect host refusal.");
            var direct = Exchange(1, empty, empty, clientCert, clientCert, hostCert, 1);
            if (!direct.Item1 || direct.Item2[5] != 1)
                throw new InvalidOperationException("Native authenticated direct join failed.");
            var token = new byte[32];
            Array.Copy(direct.Item2, 6, token, 0, 32);
            var full = Exchange(2, lobby, empty, otherClient, otherClient, hostCert, 1);
            if (full.Item1 || full.Item2[4] != 5)
                throw new InvalidOperationException("Native adapter exceeded the host-inclusive limit.");
            var resumed = Exchange(2, lobby, token, clientCert, clientCert, hostCert, 1);
            if (!resumed.Item1 || resumed.Item2[5] != 1 || resumed.Item3 != 1)
                throw new InvalidOperationException("Native lobby reconnect did not supersede the direct channel.");
            Console.WriteLine("Native DLL mutual TLS, wrong peer rejection, direct join, lobby refusal, capacity and reconnect passed.");
        }
        finally { destroy(host); }
    }
}
