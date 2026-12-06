using System;
using System.IO;
using System.Net;
using System.Net.Sockets;
using System.Threading;
using System.Threading.Tasks;

public static class SessionControllerLoopback
{
    public static void Run(string dll) => RunAsync(dll).GetAwaiter().GetResult();

    private static async Task RunAsync(string dll)
    {
        string fixture = Path.Combine(Path.GetTempPath(), "VoidRelay-P1-controller-" + Guid.NewGuid().ToString("N"));
        string credentials = Path.Combine(fixture, "pair");
        string hostBox = Path.Combine(fixture, "host-box");
        string guestBox = Path.Combine(fixture, "guest-box");
        Directory.CreateDirectory(fixture);
        TextWriter previous = Console.Out;
        using var trace = new StringWriter();
        using var deadline = new CancellationTokenSource(TimeSpan.FromSeconds(35));
        using var stop = CancellationTokenSource.CreateLinkedTokenSource(deadline.Token);
        try
        {
            VerifyInternetProfiles(dll, fixture);
            var reservation = new TcpListener(IPAddress.Loopback, 0);
            reservation.Start();
            int port = ((IPEndPoint)reservation.LocalEndpoint).Port;
            reservation.Stop();
            VoidRelayPairing.Generate(credentials, "127.0.0.1", port);
            using var host = new VoidRelaySessionController(dll, Path.Combine(credentials, "host"));
            using var guest = new VoidRelaySessionController(dll, Path.Combine(credentials, "guest"));
            Console.SetOut(TextWriter.Synchronized(trace));
            Task startHost = host.Watch(hostBox, stop.Token);
            Task startGuest = guest.Watch(guestBox, stop.Token);
            try
            {
                await Action(hostBox, "host", deadline.Token);
                await Expect(trace, "P1 host listening", deadline.Token);
                await Action(guestBox, "direct", deadline.Token);
                await Expect(trace, "P1 authenticated direct join; slot 1.", deadline.Token);
                await Action(guestBox, "stop", deadline.Token);
                await Expect(trace, "P1 guest disconnected.", deadline.Token);
                await Action(guestBox, "lobby", deadline.Token);
                await Expect(trace, "P1 authenticated lobby join; slot 1.", deadline.Token);
            }
            finally
            {
                stop.Cancel();
                await Task.WhenAll(startHost, startGuest);
            }
            if (File.Exists(Path.Combine(hostBox, "ready")) || File.Exists(Path.Combine(guestBox, "ready")))
                throw new InvalidOperationException("Controller ready marker survived shutdown.");
        }
        finally
        {
            Console.SetOut(previous);
            if (Directory.Exists(fixture)) Directory.Delete(fixture, true);
        }
        Console.WriteLine("Paired profiles, menu mailbox, native host and direct/lobby reconnect passed over loopback.");
    }

    private static void VerifyInternetProfiles(string dll, string fixture)
    {
        const string bind = "192.168.10.25";
        const string destination = "93.184.216.34";
        const string source = "1.1.1.1";
        const int port = 32260;
        string pair = Path.Combine(fixture, "internet-pair");
        VoidRelayPairing.Generate(pair, bind, port, destination, source);
        string host = Path.Combine(pair, "host");
        string guest = Path.Combine(pair, "guest");
        string hostRoute = Path.Combine(host, "route.txt");
        string guestRoute = Path.Combine(guest, "route.txt");
        if (File.ReadAllLines(hostRoute)[1] != bind || File.ReadAllLines(hostRoute)[4] != source
            || File.ReadAllLines(guestRoute)[1] != destination || File.ReadAllLines(guestRoute)[4] != "")
            throw new InvalidOperationException("Internet pairing confused local, WAN or source addresses.");
        using (var hostProfile = new VoidRelaySessionController(dll, host)) { }
        using (var guestProfile = new VoidRelaySessionController(dll, guest)) { }
        foreach (string address in new[] { "100.64.0.1", "100.127.255.254", "192.168.1.2", "127.0.0.1",
                                           "169.254.1.2", "192.0.2.1", "198.18.0.1", "203.0.113.1",
                                           "224.0.0.1", "240.0.0.1", "::ffff:93.184.216.34" })
        {
            if (VoidRelaySessionController.PublicAddress(IPAddress.Parse(address)))
                throw new InvalidOperationException("An unsuitable Internet destination passed route validation.");
        }
        File.WriteAllLines(guestRoute, new[] { "guest", destination, port.ToString() });
        try
        {
            using var invalid = new VoidRelaySessionController(dll, guest);
            throw new InvalidOperationException("A legacy profile accepted a public route without the opt-in.");
        }
        catch (InvalidDataException) { }
        Console.WriteLine("Opt-in Internet profiles, bind/destination split and special-use IPv4 rejection passed without dialing.");
    }

    private static async Task Action(string mailbox, string action, CancellationToken stop)
    {
        string ready = Path.Combine(mailbox, "ready");
        while (!File.Exists(ready)) await Task.Delay(20, stop);
        string nonce = File.ReadAllText(ready);
        string draft = Path.Combine(mailbox, "test-draft");
        File.WriteAllText(draft, nonce + "\n" + action);
        File.Move(draft, Path.Combine(mailbox, "request"));
    }

    private static async Task Expect(StringWriter trace, string marker, CancellationToken stop)
    {
        while (!trace.ToString().Contains(marker, StringComparison.Ordinal))
        {
            if (stop.IsCancellationRequested)
                throw new InvalidOperationException("Expected controller evidence: " + marker + "\n" + trace);
            await Task.Delay(40);
        }
    }
}
