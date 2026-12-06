# P1-01 owner test — private IPv4 pairing

The test scope is title-menu commands, authenticated admission and reconnect. World replication, shared saves and character synchronization remain outside this test. Only the owner runs the game. Use independent copies of official VotV 0.10.0_2 with fresh disposable user directories.

## Install

1. Extract the Windows x64 Actions artifact. Compare the inner ZIP's SHA-256 with its sidecar, then extract the ZIP.
2. On both computers, prepare the minimal UE4SS v4.0.0 loader in a separate test copy using [P0-03-OWNER-TEST.md](P0-03-OWNER-TEST.md). The installation root is that copy's `WindowsNoEditor`. Place the artifact's `VoidRelay`, `VoidRelayMenu` and `VoidRelaySession` folders in `WindowsNoEditor/VotV/Binaries/Win64/ue4ss/Mods`.
3. Use a private IPv4 address of the host and a route to TCP port 32260 on both machines. Avoid router forwarding or public endpoints. The companion controller requires PowerShell 7.4 or newer (`pwsh`). Run the pairing command from the extracted artifact on the host. Replace the sample address with the actual private IPv4 address and use a new profile directory.

```powershell
pwsh -NoProfile -File ./p1-controller/Start-VoidRelayP1Controller.ps1 -Operation Pair -Profile ./private-p1-pair -PrivateHostAddress 192.168.1.25 -Port 32260
```

Keep the `host` folder on the host. Share only the `guest` folder with the intended tester over a protected private channel. These folders contain private keys and their local import passwords. Never post, log or upload them. The test pair expires in two days. The host approves its one guest by distributing the profile. The controller loads the certificates into temporary Windows user key containers. No certificate-store installation is required.

## Run and report

1. Start the companion controller on each computer using that computer's own role folder and isolated game root. This command launches the controller only.

```powershell
pwsh -NoProfile -File ./p1-controller/Start-VoidRelayP1Controller.ps1 -Operation Run -Profile '<host or guest folder>' -GameRoot '<isolated WindowsNoEditor directory>'
```

2. Manually launch each isolated test copy with `-UserDir="<fresh absolute test directory>" -SaveToUserDir`. Wait until its title menu is fully visible. On the host press **Ctrl+Shift+F9**. Expect the host controller to report listening on the configured private address and port.
3. On the guest press **Ctrl+Shift+F10**. Expect `P1 authenticated direct join; slot 1.` in the guest controller and an admitted guest in the host controller. Both games remain at their title screens.
4. On the guest press **Ctrl+Shift+F12**. Wait for the host to report the disconnect. Within 30 seconds press **Ctrl+Shift+F11** on the guest. The guest should resolve the selected one-host lobby through the authenticated host endpoint and return to slot 1. This test uses the same pinned host for both routes. It uses no public directory or Internet relay.
5. Stop the controllers with **Ctrl+C** in their own consoles and close the isolated game copies when convenient. Send the exact artifact name, whether each role reached the title screen, the outcome of Host, Direct, Stop and Lobby, and relevant sanitized `[VoidRelaySession]` and `P1` log lines. Redact network addresses and user paths. Do not send profiles or reconnect secrets.

If a reconnect is refused as stale after its 30-second window, repeat the join once for a fresh attempt. Do not substitute your normal installation or personal save. The two-machine and game-entry checks remain pending until the owner reports them.
