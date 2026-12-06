using System;
using System.Buffers.Binary;
using System.Collections.Generic;
using System.IO;
using System.IO.Pipes;
using System.Linq;
using System.Security.AccessControl;
using System.Security.Principal;
using System.Threading;
using System.Threading.Tasks;

public static class VoidRelayLobbyDirectory
{
    private const int IdSize = 32;
    private const int EntrySize = 70;
    private const int Capacity = 128;
    private const string Prefix = "VoidRelay-Lobbies-";
    private const byte Publish = 1;
    private const byte Resolve = 2;
    private const byte Remove = 3;

    private static string PipeName(string instance)
    {
        if (string.IsNullOrEmpty(instance) || instance.Length > 40
            || instance.Any(c => !char.IsAsciiLetterOrDigit(c) && c != '-'))
            throw new ArgumentException("Use an ASCII alphanumeric directory name, optionally with hyphens.");
        return Prefix + instance;
    }

    public static async Task Serve(string instance, TimeSpan lease, CancellationToken stop)
    {
        string pipe = PipeName(instance);
        var catalog = new Dictionary<string, (byte[] Entry, long Expires)>(StringComparer.Ordinal);
        long leaseMs = checked((long)lease.TotalMilliseconds);
        if (leaseMs < 1 || leaseMs > 120000) throw new ArgumentOutOfRangeException(nameof(lease));
        using WindowsIdentity operatorIdentity = WindowsIdentity.GetCurrent();
        var access = new PipeSecurity();
        access.SetAccessRuleProtection(true, false);
        access.SetOwner(operatorIdentity.User);
        access.AddAccessRule(new PipeAccessRule(new SecurityIdentifier(WellKnownSidType.NetworkSid, null),
            PipeAccessRights.FullControl, AccessControlType.Deny));
        access.AddAccessRule(new PipeAccessRule(operatorIdentity.User, PipeAccessRights.FullControl,
            AccessControlType.Allow));
        while (!stop.IsCancellationRequested)
        {
            using var connection = NamedPipeServerStreamAcl.Create(pipe, PipeDirection.InOut, 1,
                PipeTransmissionMode.Byte, PipeOptions.Asynchronous, 0, 0, access);
            try
            {
                await connection.WaitForConnectionAsync(stop);
                using var requestTimeout = CancellationTokenSource.CreateLinkedTokenSource(stop);
                requestTimeout.CancelAfter(TimeSpan.FromSeconds(2));
                await Handle(connection, catalog, leaseMs, requestTimeout.Token);
            }
            catch (OperationCanceledException) when (stop.IsCancellationRequested) { break; }
            catch (OperationCanceledException) { }
            catch (IOException) { }
        }
    }

    private static async Task Handle(Stream connection,
        Dictionary<string, (byte[] Entry, long Expires)> catalog, long leaseMs, CancellationToken stop)
    {
        byte[] command = new byte[1];
        await connection.ReadExactlyAsync(command, stop);
        byte operation = command[0];
        if (operation != Publish && operation != Resolve && operation != Remove) return;
        byte[] request = new byte[operation == Publish ? EntrySize : IdSize];
        await connection.ReadExactlyAsync(request, stop);
        if (!ValidId(request.AsSpan(0, IdSize))) return;
        string key = Convert.ToHexString(request.AsSpan(0, IdSize));
        long now = Environment.TickCount64;
        foreach (string expired in catalog.Where(pair => pair.Value.Expires <= now).Select(pair => pair.Key).ToArray())
            catalog.Remove(expired);

        if (operation == Publish && ValidEntry(request) && (catalog.ContainsKey(key) || catalog.Count < Capacity))
        {
            catalog[key] = (request, now + leaseMs);
            await connection.WriteAsync(new byte[] { 1 }, stop);
        }
        else if (operation == Resolve && catalog.TryGetValue(key, out var item))
        {
            await connection.WriteAsync(new byte[] { 1 }, stop);
            await connection.WriteAsync(item.Entry, stop);
        }
        else if (operation == Remove && catalog.Remove(key))
        {
            await connection.WriteAsync(new byte[] { 1 }, stop);
        }
        else
        {
            await connection.WriteAsync(new byte[] { 0 }, stop);
        }
    }

    public static byte[] Entry(string lobbyHex, string sessionHex, byte[] address, ushort port)
    {
        byte[] lobby = Convert.FromHexString(lobbyHex);
        byte[] session = Convert.FromHexString(sessionHex);
        if (!ValidId(lobby) || !ValidId(session) || address.Length != 4 || port == 0)
            throw new ArgumentException("Expected 32-byte IDs, an IPv4 address and a nonzero port.");
        byte[] entry = new byte[EntrySize];
        Array.Copy(lobby, 0, entry, 0, IdSize);
        Array.Copy(session, 0, entry, IdSize, IdSize);
        Array.Copy(address, 0, entry, 64, 4);
        BinaryPrimitives.WriteUInt16BigEndian(entry.AsSpan(68, 2), port);
        if (!ValidEntry(entry)) throw new ArgumentException("The test directory accepts only private IPv4 or loopback routes.");
        return entry;
    }

    private static bool ValidId(ReadOnlySpan<byte> id) =>
        id.Length == IdSize && id.IndexOfAnyExcept((byte)0) >= 0;

    private static bool ValidEntry(ReadOnlySpan<byte> entry) =>
        entry.Length == EntrySize && ValidId(entry.Slice(0, IdSize)) && ValidId(entry.Slice(IdSize, IdSize))
        && (entry[64] == 127 || entry[64] == 10 || (entry[64] == 172 && entry[65] >= 16 && entry[65] <= 31)
            || (entry[64] == 192 && entry[65] == 168))
        && BinaryPrimitives.ReadUInt16BigEndian(entry.Slice(68, 2)) != 0;

    private static async Task<byte[]> Request(string instance, byte operation, byte[] body, bool expectEntry)
    {
        using var stop = new CancellationTokenSource(TimeSpan.FromSeconds(3));
        using var connection = new NamedPipeClientStream(".", PipeName(instance), PipeDirection.InOut,
            PipeOptions.Asynchronous, TokenImpersonationLevel.Identification);
        await connection.ConnectAsync(stop.Token);
        using WindowsIdentity caller = WindowsIdentity.GetCurrent();
        var owner = (SecurityIdentifier)connection.GetAccessControl().GetOwner(typeof(SecurityIdentifier));
        if (owner != caller.User) throw new UnauthorizedAccessException("Unexpected local directory owner.");
        await connection.WriteAsync(new byte[] { operation }, stop.Token);
        await connection.WriteAsync(body, stop.Token);
        byte[] status = new byte[1];
        await connection.ReadExactlyAsync(status, stop.Token);
        if (status[0] != 1) return null;
        if (!expectEntry) return status;
        byte[] reply = new byte[EntrySize];
        await connection.ReadExactlyAsync(reply, stop.Token);
        return ValidEntry(reply) && reply.AsSpan(0, IdSize).SequenceEqual(body) ? reply : null;
    }

    public static async Task<bool> Register(string instance, byte[] entry) =>
        ValidEntry(entry) && await Request(instance, Publish, entry, false) != null;

    public static async Task<byte[]> Lookup(string instance, string lobbyHex)
    {
        byte[] id = Convert.FromHexString(lobbyHex);
        return ValidId(id) ? await Request(instance, Resolve, id, true) : null;
    }

    public static async Task<bool> Unregister(string instance, string lobbyHex)
    {
        byte[] id = Convert.FromHexString(lobbyHex);
        return ValidId(id) && await Request(instance, Remove, id, false) != null;
    }
}
