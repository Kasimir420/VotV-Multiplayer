using System;
using System.Collections.Generic;
using System.IO;
using System.Net;
using System.Net.Security;
using System.Net.Sockets;
using System.Security.Authentication;
using System.Security.Cryptography;
using System.Security.Cryptography.X509Certificates;
using System.Runtime.InteropServices;
using System.Threading;
using System.Threading.Tasks;

public static partial class AuthenticatedLoopback
{
    private const string HostName = "voidrelay.test";
    private static readonly SslApplicationProtocol Protocol = new SslApplicationProtocol("voidrelay-test/1");
    private const SslProtocols EnabledTls = SslProtocols.Tls12 | SslProtocols.Tls13;
    private static readonly byte[] Probe = { 0x56, 0x52, 0x4a, 0x31 };

    public static void Run()
    {
        using X509Certificate2 ca = CreateCa("VoidRelay loopback test CA");
        using X509Certificate2 unrelatedCa = CreateCa("VoidRelay untrusted loopback CA");
        using X509Certificate2 host = Issue(ca, true);
        using X509Certificate2 client = Issue(ca, false);
        using X509Certificate2 otherHost = Issue(ca, true);
        using X509Certificate2 otherClient = Issue(ca, false);
        using X509Certificate2 unrelatedHost = Issue(unrelatedCa, true);

        Check("approved peers", ca, host, client, host, client, HostName, Protocol, true);
        Check("wrong host with valid local CA chain", ca, otherHost, client, host, client, HostName, Protocol, false);
        Check("host outside the configured trust chain", ca, unrelatedHost, client, unrelatedHost, client,
            HostName, Protocol, false);
        Check("wrong client with valid local CA chain", ca, host, otherClient, host, client, HostName, Protocol, false);
        Check("missing client certificate", ca, host, null, host, client, HostName, Protocol, false);
        Check("host name mismatch", ca, host, client, host, client, "wrong.voidrelay.test", Protocol, false);
        Check("wrong application protocol", ca, host, client, host, client, HostName,
            new SslApplicationProtocol("different-test/1"), false);
    }

    private static X509Certificate2 CreateCa(string name)
    {
        using RSA key = RSA.Create(2048);
        var request = new CertificateRequest("CN=" + name, key, HashAlgorithmName.SHA256, RSASignaturePadding.Pkcs1);
        request.CertificateExtensions.Add(new X509BasicConstraintsExtension(true, false, 0, true));
        request.CertificateExtensions.Add(new X509KeyUsageExtension(X509KeyUsageFlags.KeyCertSign, true));
        DateTimeOffset now = DateTimeOffset.UtcNow;
        return request.CreateSelfSigned(now.AddMinutes(-5), now.AddHours(1));
    }

    private static X509Certificate2 Issue(X509Certificate2 ca, bool server)
    {
        using RSA key = RSA.Create(2048);
        var request = new CertificateRequest(server ? "CN=" + HostName : "CN=VoidRelay loopback client",
            key, HashAlgorithmName.SHA256, RSASignaturePadding.Pkcs1);
        request.CertificateExtensions.Add(new X509BasicConstraintsExtension(false, false, 0, true));
        request.CertificateExtensions.Add(new X509KeyUsageExtension(X509KeyUsageFlags.DigitalSignature, true));
        request.CertificateExtensions.Add(new X509EnhancedKeyUsageExtension(
            new OidCollection { new Oid(server ? "1.3.6.1.5.5.7.3.1" : "1.3.6.1.5.5.7.3.2") }, true));
        if (server)
        {
            var names = new SubjectAlternativeNameBuilder();
            names.AddDnsName(HostName);
            request.CertificateExtensions.Add(names.Build());
        }
        DateTimeOffset now = DateTimeOffset.UtcNow;
        using X509Certificate2 signed = request.Create(ca, now.AddMinutes(-1), now.AddMinutes(30),
            RandomNumberGenerator.GetBytes(16));
        using X509Certificate2 issued = signed.CopyWithPrivateKey(key);
        byte[] pfx = issued.Export(X509ContentType.Pfx);
        try
        {
            // Schannel needs a usable key container. Omit PersistKeySet so
            // disposal removes the temporary key; do not install the CA.
#pragma warning disable SYSLIB0057 // Windows runner PowerShell also supports .NET 8.
            return new X509Certificate2(pfx, (string)null, X509KeyStorageFlags.UserKeySet);
#pragma warning restore SYSLIB0057
        }
        finally
        {
            CryptographicOperations.ZeroMemory(pfx);
        }
    }

    private static X509ChainPolicy Trust(X509Certificate2 ca)
    {
        var policy = new X509ChainPolicy
        {
            TrustMode = X509ChainTrustMode.CustomRootTrust,
            RevocationMode = X509RevocationMode.NoCheck,
            DisableCertificateDownloads = true
        };
        policy.CustomTrustStore.Add(ca);
        return policy;
    }

    private static RemoteCertificateValidationCallback Pin(X509Certificate2 expected)
    {
        byte[] expectedHash = expected.GetCertHash(HashAlgorithmName.SHA256);
        return (_, presented, chain, errors) =>
        {
            if (presented == null || chain == null || errors != SslPolicyErrors.None)
            {
                Console.WriteLine("Certificate policy: " + errors);
                return false;
            }
            using var certificate = new X509Certificate2(presented);
            return CryptographicOperations.FixedTimeEquals(
                expectedHash, certificate.GetCertHash(HashAlgorithmName.SHA256));
        };
    }

    private static bool IsAuthenticated(SslStream stream)
    {
        return stream.IsAuthenticated && stream.IsEncrypted && stream.IsMutuallyAuthenticated
            && stream.NegotiatedApplicationProtocol == Protocol;
    }

    private static async Task<bool> Serve(TcpListener listener, X509Certificate2 ca,
        X509Certificate2 certificate, X509Certificate2 expectedClient, CancellationToken token)
    {
        using TcpClient peer = await listener.AcceptTcpClientAsync(token);
        using var tls = new SslStream(peer.GetStream(), false, Pin(expectedClient));
        try
        {
            await tls.AuthenticateAsServerAsync(new SslServerAuthenticationOptions
            {
                ServerCertificate = certificate,
                ClientCertificateRequired = true,
                ApplicationProtocols = new List<SslApplicationProtocol> { Protocol },
                EnabledSslProtocols = EnabledTls,
                CertificateChainPolicy = Trust(ca)
            }, token);
            if (!IsAuthenticated(tls)) return false;
            byte[] received = new byte[Probe.Length];
            await tls.ReadExactlyAsync(received, token);
            if (!CryptographicOperations.FixedTimeEquals(received, Probe)) return false;
            await tls.WriteAsync(Probe, token);
            return true;
        }
        catch (AuthenticationException error) { Console.WriteLine("Server TLS: " + error.Message); return false; }
        catch (IOException error) { Console.WriteLine("Server I/O: " + error.Message); return false; }
    }

    private static async Task<bool> Connect(IPEndPoint endpoint, X509Certificate2 ca,
        X509Certificate2 certificate, X509Certificate2 expectedHost, string hostName,
        SslApplicationProtocol protocol, CancellationToken token)
    {
        using var peer = new TcpClient(AddressFamily.InterNetwork);
        await peer.ConnectAsync(endpoint.Address, endpoint.Port, token);
        using var tls = new SslStream(peer.GetStream(), false, Pin(expectedHost));
        var certificates = new X509CertificateCollection();
        if (certificate != null) certificates.Add(certificate);
        try
        {
            await tls.AuthenticateAsClientAsync(new SslClientAuthenticationOptions
            {
                ClientCertificates = certificates,
                TargetHost = hostName,
                ApplicationProtocols = new List<SslApplicationProtocol> { protocol },
                EnabledSslProtocols = EnabledTls,
                CertificateChainPolicy = Trust(ca)
            }, token);
            if (!IsAuthenticated(tls)) return false;
            await tls.WriteAsync(Probe, token);
            byte[] received = new byte[Probe.Length];
            await tls.ReadExactlyAsync(received, token);
            return CryptographicOperations.FixedTimeEquals(received, Probe);
        }
        catch (AuthenticationException error) { Console.WriteLine("Client TLS: " + error.Message); return false; }
        catch (IOException error) { Console.WriteLine("Client I/O: " + error.Message); return false; }
    }

    private static void Check(string name, X509Certificate2 ca, X509Certificate2 host,
        X509Certificate2 client, X509Certificate2 expectedHost, X509Certificate2 expectedClient,
        string hostName, SslApplicationProtocol protocol, bool expected)
    {
        var listener = new TcpListener(IPAddress.Loopback, 0);
        listener.Start();
        try
        {
            using var timeout = new CancellationTokenSource(TimeSpan.FromSeconds(8));
            Task<bool[]> exchange = Task.WhenAll(Serve(listener, ca, host, expectedClient, timeout.Token),
                Connect((IPEndPoint)listener.LocalEndpoint, ca, client, expectedHost, hostName,
                    protocol, timeout.Token));
            bool[] result = exchange.GetAwaiter().GetResult();
            if (result[0] != expected || result[1] != expected)
                throw new InvalidOperationException(name + ": authenticated application exchange had an unexpected result.");
            Console.WriteLine(name + ": " + (expected ? "accepted" : "rejected before application exchange"));
        }
        finally
        {
            listener.Stop();
        }
    }
}
