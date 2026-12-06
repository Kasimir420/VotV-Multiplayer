using System;
using System.Net;
using System.Security.Cryptography;
using System.Threading;
using System.Threading.Tasks;

public static class LobbyDirectoryLoopback
{
    public static void Run() => RunAsync().GetAwaiter().GetResult();

    private static async Task RunAsync()
    {
        string instance = Guid.NewGuid().ToString("N");
        string lobby = Convert.ToHexString(RandomNumberGenerator.GetBytes(32));
        string session = Convert.ToHexString(RandomNumberGenerator.GetBytes(32));
        byte[] entry = VoidRelayLobbyDirectory.Entry(lobby, session, IPAddress.Loopback.GetAddressBytes(), 32123);
        using var stop = new CancellationTokenSource(TimeSpan.FromSeconds(12));
        Task server = VoidRelayLobbyDirectory.Serve(instance, TimeSpan.FromSeconds(2), stop.Token);
        try
        {
            if (await VoidRelayLobbyDirectory.Lookup(instance, lobby) != null
                || !await VoidRelayLobbyDirectory.Register(instance, entry))
                throw new InvalidOperationException("Directory missed registration.");
            byte[] candidate = await VoidRelayLobbyDirectory.Lookup(instance, lobby);
            if (candidate == null || !CryptographicOperations.FixedTimeEquals(candidate, entry))
                throw new InvalidOperationException("Directory returned the wrong route.");
            if (!await VoidRelayLobbyDirectory.Unregister(instance, lobby)
                || await VoidRelayLobbyDirectory.Lookup(instance, lobby) != null
                || !await VoidRelayLobbyDirectory.Register(instance, entry))
                throw new InvalidOperationException("Directory failed explicit withdrawal.");
            await Task.Delay(TimeSpan.FromSeconds(2.2), stop.Token);
            if (await VoidRelayLobbyDirectory.Lookup(instance, lobby) != null)
                throw new InvalidOperationException("Directory retained an expired registration.");

            byte[] privateRoute = VoidRelayLobbyDirectory.Entry(lobby, session, new byte[] { 192, 168, 1, 25 }, 32123);
            if (!await VoidRelayLobbyDirectory.Register(instance, privateRoute))
                throw new InvalidOperationException("Directory did not accept a private LAN route.");
            byte[] privateCandidate = await VoidRelayLobbyDirectory.Lookup(instance, lobby);
            if (privateCandidate == null || !CryptographicOperations.FixedTimeEquals(privateCandidate, privateRoute))
                throw new InvalidOperationException("Directory returned the wrong LAN route.");
            entry[64] = 192;
            entry[65] = 0;
            if (await VoidRelayLobbyDirectory.Register(instance, entry))
                throw new InvalidOperationException("Directory accepted an out-of-scope registration.");
            Console.WriteLine("Directory registration, private LAN lookup, withdrawal, expiry and public-route rejection passed.");
        }
        finally
        {
            stop.Cancel();
            await server;
        }
    }
}
