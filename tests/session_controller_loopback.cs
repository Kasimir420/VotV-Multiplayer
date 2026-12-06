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
