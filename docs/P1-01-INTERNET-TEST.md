# P1-01 owner test — direct IPv4 over the Internet

This test uses one inbound TCP port on the host. It requires the same checksummed artifact on both PCs and isolated VotV 0.10.0_2 copies with the qualified UE4SS v4.0.0 loader. Follow [the installation instructions](P1-01-OWNER-TEST.md) to install the three mod folders. The operator starts and controls each game. No VPN, lobby directory or Internet relay participates.

## 1. Check the host connection

- On the router, read the WAN **IPv4** status. Compare it with the host's public IPv4 as shown by the ISP or a trusted IPv4-only address check. Use that IPv4 address for pairing if it is globally routable and the router can forward an inbound port. Keep addresses out of public logs.
- If the WAN IPv4 is in `100.64.0.0/10`, is private, or differs from the public IPv4, a local router rule alone may be insufficient. If you control both NAT routers, forward the same TCP port through both. For provider CGNAT or DS-Lite, ask the provider for a reachable public IPv4 or a usable provider-side mapping. A public IPv6 address does not make this IPv4 test reachable. You can swap host and guest if the other connection supports inbound IPv4. [CGN shared address space](https://www.rfc-editor.org/info/rfc6598/) · [DS-Lite](https://www.rfc-editor.org/info/rfc6333/) · [IANA special-use IPv4 registry](https://www.iana.org/assignments/iana-ipv4-special-registry/)
- Use the host PC's private LAN IPv4 for the local bind and reserve it in DHCP if it changes. The controller will never bind to the router's public IP or to every interface.

## 2. Pair and open the one test port

Run on the host from the extracted archive with PowerShell 7.4 or newer. Supply the actual addresses when prompted; the output folder must be new.

```powershell
$lan = Read-Host 'Host PC private LAN IPv4'
$wan = Read-Host 'Host router public WAN IPv4'
pwsh -NoProfile -File ./p1-controller/Start-VoidRelayP1Controller.ps1 -Operation Pair -Profile ./p1-internet -PrivateHostAddress $lan -PublicHostAddress $wan -Port 32260
```

Keep the `host` folder. Send only `guest` to the intended player via a protected private channel. These folders contain private keys and passwords. The pair expires after two days. The controller imports its paired certificate automatically. If Leon's outbound IPv4 is known and stable, you can append `-GuestPublicAddress <Leon-IPv4>` to the pairing command to reject other source IPs before TLS.

On the host router, forward **external TCP 32260 → host PC's private LAN IPv4, TCP 32260**. Specify Leon's source IPv4 in the router rule if supported and known. In Windows Firewall allow only that local address, TCP port and the controller's `pwsh.exe` on the actual network profile. If using a Windows Firewall GUI rule, select these filters and add Leon's remote IP if known. No UDP rule, automatic port mapping or DMZ is needed. [Microsoft Windows Firewall commands](https://learn.microsoft.com/en-us/windows/security/operating-system-security/network-security/windows-firewall/configure-with-command-line)

Example from an elevated PowerShell **7** on the host, for an already-private Windows network profile. Set `$lan` again in that console. Add `-RemoteAddress <Leon-IPv4>` when known.

```powershell
$lan = Read-Host 'Host PC private LAN IPv4'
New-NetFirewallRule -Name 'VoidRelay-P1-TCP-32260' -DisplayName 'VoidRelay P1 TCP 32260' -Direction Inbound -Action Allow -Protocol TCP -LocalAddress $lan -LocalPort 32260 -Profile Private -Program (Get-Process -Id $PID).Path
```

## 3. Run and verify

1. Start the companion on each computer with its own profile folder and isolated `WindowsNoEditor` path. Launch the test game manually and wait for its title menu.

```powershell
pwsh -NoProfile -File ./p1-controller/Start-VoidRelayP1Controller.ps1 -Operation Run -Profile '<host or guest folder>' -GameRoot '<isolated WindowsNoEditor directory>'
```

2. Host presses **Ctrl+Shift+F9**. The controller should report that it is listening on the private IP and configured port in Internet-direct mode.
3. Leon can run `Test-NetConnection -ComputerName <host-public-IPv4> -Port 32260` from his network. `TcpTestSucceeded: True` verifies only the TCP path. The probe does not authenticate, and the host may log a refusal. If it is false, check the bind address, profile, firewall, router rule and upstream IPv4 mapping before testing the game join. Testing from the host LAN is not equivalent to testing from Leon's network. [Microsoft Test-NetConnection](https://learn.microsoft.com/powershell/module/nettcpip/test-netconnection)
4. Leon presses **Ctrl+Shift+F10** and should see `P1 authenticated direct join; slot 1.`. Host should see one authenticated guest. Stop on the guest with **Ctrl+Shift+F12**; after the host sees the disconnect, reconnect with **Ctrl+Shift+F10** within 30 seconds. Both games remain at their title screens. Internet profiles deliberately disable the lobby shortcut.
5. After the test, stop the controllers and remove the temporary router forwarding and host firewall rule. If you used the exact rule above, remove it with `Remove-NetFirewallRule -Name 'VoidRelay-P1-TCP-32260'`.

Please report which PC hosted, whether the host has usable inbound public IPv4, whether the TCP probe passed, and the sanitized host/guest results for direct join and reconnect. Do not send public IP addresses, profiles, passwords or tokens. The live Internet route is awaiting owner evidence.
