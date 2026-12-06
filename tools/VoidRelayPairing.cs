using System;
using System.IO;
using System.Net;
using System.Security.AccessControl;
using System.Security.Cryptography;
using System.Security.Cryptography.X509Certificates;
using System.Security.Principal;

public static class VoidRelayPairing
{
    public static void Generate(string rootPath, string target, int port)
    {
        if (!IPAddress.TryParse(target, out IPAddress address) || !VoidRelaySessionController.PrivateAddress(address)
            || port < 1 || port > 65535)
            throw new ArgumentException("Expected a private IPv4 address and TCP port.");
        if (Directory.Exists(rootPath) || File.Exists(rootPath))
            throw new IOException("Pairing output must be a new directory.");
        Directory.CreateDirectory(rootPath);
        using WindowsIdentity caller = WindowsIdentity.GetCurrent();
        var access = new DirectorySecurity();
        access.SetOwner(caller.User);
        access.SetAccessRuleProtection(true, false);
        access.AddAccessRule(new FileSystemAccessRule(caller.User, FileSystemRights.FullControl,
            InheritanceFlags.ContainerInherit | InheritanceFlags.ObjectInherit, PropagationFlags.None,
            AccessControlType.Allow));
        new DirectoryInfo(rootPath).SetAccessControl(access);

        using RSA caKey = RSA.Create(2048);
        var request = new CertificateRequest("CN=VoidRelay private P1 test pair", caKey,
            HashAlgorithmName.SHA256, RSASignaturePadding.Pkcs1);
        request.CertificateExtensions.Add(new X509BasicConstraintsExtension(true, false, 0, true));
        request.CertificateExtensions.Add(new X509KeyUsageExtension(X509KeyUsageFlags.KeyCertSign, true));
        DateTimeOffset now = DateTimeOffset.UtcNow;
        using X509Certificate2 ca = request.CreateSelfSigned(now.AddMinutes(-5), now.AddDays(3));
        using X509Certificate2 host = Issue(ca, true);
        using X509Certificate2 guest = Issue(ca, false);
        Save(Path.Combine(rootPath, "host"), "host", address, port, ca, host, guest);
        Save(Path.Combine(rootPath, "guest"), "guest", address, port, ca, guest, host);
    }

    private static X509Certificate2 Issue(X509Certificate2 ca, bool host)
    {
        using RSA key = RSA.Create(2048);
        var request = new CertificateRequest(host ? "CN=voidrelay.test" : "CN=VoidRelay invited guest", key,
            HashAlgorithmName.SHA256, RSASignaturePadding.Pkcs1);
        request.CertificateExtensions.Add(new X509BasicConstraintsExtension(false, false, 0, true));
        request.CertificateExtensions.Add(new X509KeyUsageExtension(X509KeyUsageFlags.DigitalSignature, true));
        request.CertificateExtensions.Add(new X509EnhancedKeyUsageExtension(
            new OidCollection { new Oid(host ? "1.3.6.1.5.5.7.3.1" : "1.3.6.1.5.5.7.3.2") }, true));
        if (host)
        {
            var names = new SubjectAlternativeNameBuilder();
            names.AddDnsName("voidrelay.test");
            request.CertificateExtensions.Add(names.Build());
        }
        DateTimeOffset now = DateTimeOffset.UtcNow;
        using X509Certificate2 cert = request.Create(ca, now.AddMinutes(-2), now.AddDays(2),
            RandomNumberGenerator.GetBytes(16));
        return cert.CopyWithPrivateKey(key);
    }

    private static void Save(string path, string role, IPAddress address, int port, X509Certificate2 ca,
        X509Certificate2 local, X509Certificate2 peer)
    {
        Directory.CreateDirectory(path);
        File.WriteAllLines(Path.Combine(path, "route.txt"), new[] { role, address.ToString(), port.ToString() });
        File.WriteAllBytes(Path.Combine(path, "root.cer"), ca.Export(X509ContentType.Cert));
        File.WriteAllBytes(Path.Combine(path, "peer.cer"), peer.Export(X509ContentType.Cert));
        string password = Convert.ToHexString(RandomNumberGenerator.GetBytes(24));
        byte[] pfx = local.Export(X509ContentType.Pfx, password);
        try
        {
            File.WriteAllBytes(Path.Combine(path, "identity.pfx"), pfx);
            File.WriteAllText(Path.Combine(path, "identity.password"), password);
        }
        finally { CryptographicOperations.ZeroMemory(pfx); }
    }
}
