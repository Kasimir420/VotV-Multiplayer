# P1-01 — Connection flow, version and session identity

Status: the native Windows DLL contains the authenticated admission adapter and shared seat logic. An opt-in title-menu companion issues test commands to a paired-session controller. The game runtime and two-machine evidence are pending.

## Pinned upstream behavior

Reviewed Multivoid `d80b31f5c0e8340ad24500ff5a11896a0bfafa29` from the P0-01 pin. The current VoidRelay artifact is the validated bootstrap only.

| Boundary | Upstream source evidence | P1-01 adaptation |
| --- | --- | --- |
| Host and join flow | `ui/host_window_native.cpp`, `ui/server_browser_actions.cpp` and `coop/session/session_join.cpp` expose host, connect, direct connect and lobby paths. Lobby join has an advertised protocol and game precheck and can resolve either a direct address or a signaling route. | Preserve the player-facing flow and keep the host as admission authority. Use the same compatibility and identity rules on direct and lobby paths. Validate the transport separately from any future game-facing integration. |
| Version refusal | `include/coop/net/protocol.h` checks packet magic and protocol 347. `coop/net/session_receive.cpp` can inspect a mismatching protocol for refusal. `coop/session/player_handshake_version.cpp` compares target and actual game build before applying the Join. | Use VoidRelay's own protocol identity and target 0.10.0_2. Define stable refusal reasons for unsupported protocol, game build and session identity, and retain useful client feedback. Do not treat 0.9.0n wire data as confirmed target behavior. |
| Session identity | `coop/session/session_join.cpp` and `coop/net/lobby_client.cpp` carry the selected lobby identity to the rendezvous. `coop/net/session_start.cpp` establishes the transport identity. `coop/net/session_receive.cpp` handles pending messages before assigning a player slot. | Verify that a connection is bound to the current host session independently of browser metadata, display name and eventual per-world persistent player identity. A failed or incompatible attempt must not consume a player slot. |
| Hard cap | `include/coop/player/slot_count.h` sets 16 host-inclusive slots. `coop/net/session_status.cpp` separates pending sockets from seated peers and applies capacity before promotion. `include/coop/net/protocol.h` sizes acknowledgement fields from that slot count. | Enforce eight total, including the host, at every admission path. Review peer-indexed fields, bounds and protocol identity together. Validate the seventh guest and the refusal of an eighth guest without relying on UI configuration alone. |
| Service boundary | `include/coop/net/protocol.h` defaults to Multivoid-operated master endpoints. The P0 audit reserved external services for a separate integration decision. | Preserve the lobby flow as a candidate. Keep external endpoints out of early test defaults and use local/explicit test endpoints when available. External service use remains pending its own approval and compatibility evidence. No upstream services were contacted. |

## Implemented admission policy

The policy uses VoidRelay protocol 1 and the exact advertised target identifier `0.10.0_2`. It obtains a fresh 256-bit session identifier from the Windows system RNG and fails closed if randomness fails. The ID binds a request to the current session. It is not a reconnect credential or proof of a remote game executable's contents. The native bootstrap separately verifies the local game's files. The policy checks protocol, advertised build, current session, host approval and capacity before any future seat mutation. A configured limit is between one and eight, inclusive of the host.

The reference transport promotes a pending peer in `session_status.cpp` before the separate game-build handshake in `player_handshake_version.cpp`. P1-01 must call the VoidRelay policy before promotion. Its state transition will also keep the current seat and connection intact if sending a reconnect acceptance fails. The policy and its offline harness are separate from UE4SS and are not linked to any external service.

## Seat transactions and loopback

The host event loop owns one table of seven guest slots. Both routes carry the session ID and go through the same checks. A selected-lobby join also carries the host-issued lobby ID. A new or resumed seat is committed only after the client acknowledges the offer. An unacknowledged offer leaves a previously admitted channel in place. Successful reconnect replaces the channel and rotates the 256-bit credential. An explicit leave frees the slot immediately. An interrupted, previously admitted connection retains a 30-second reconnect window, then releases the slot. The transport must supply the authenticated peer identity and channel handle independently of the untrusted Join frame. Reconnect requires the existing seat's peer identity in addition to the credential. Persistent player identities remain in P2.

The loopback fixture binds solely to IPv4 `127.0.0.1` on an ephemeral port. It exchanges versioned binary frames, checks both routes against the same table and exercises refusal and acknowledgment across real sockets. Credentials in that fixture exist only inside the local test. A production transport must encrypt the exchange, authenticate the intended host, assign unique channel handles and separate the client's offered seat from a confirmed admission. The fixture's selected lobby is a local listing and does not provide production discovery.

## 2026-12-06 test evidence

[GitHub Actions run 47685225552](https://github.com/Kasimir420/VotV-Multiplayer/actions/runs/47685225552) built commit `c2668a982285be93f4166f707de4190783fda4bc` with MSVC on Windows Server 2022 x64. `ctest --test-dir build -C Release --output-on-failure --verbose` reported five passes and zero failures.

| Test | Result |
| --- | --- |
| `session_admission_offline` | PASS. Exact game label, VoidRelay protocol, wrong-session and host refusals, one-to-eight configuration and host-inclusive capacity. |
| `host_session_offline` | PASS. Failed initial delivery leaves slot 1 available. Seven guests fill the table. On failed reconnect acknowledgment the old channel remains current. Success replaces its channel and rotates the credential. Disconnect expiry and explicit leave release the seat. |
| `session_loopback` | PASS. Direct and selected-lobby joins share one real loopback listener and host table. Wrong protocol, target, lobby and host decisions are refused. Both routes refuse overflow. Aborted initial and reconnect offers leave the table intact. Reconnect crosses routes, and released slots can be assigned again. Malformed frames also fail decoding. |
| Bootstrap and build version regressions | PASS. No game launch, connection to an external service or gameplay observation was required or performed. |

## Production and game gates

The pinned GNS headers distinguish strong IP authentication from unauthenticated connection modes. Upstream additionally uses its own peer identity layer and external master/rendezvous integration. No third-party implementation or service has been imported into VoidRelay. Before enabling production paths, qualify the exact transport build and identity flow, record distribution notices, and select an approved discovery source. Keep authentication, host approval and the hard cap independent of the chosen route. After integration, provide the owner an isolated test artifact and procedure for host/client acceptance. A P1 launch or game operation requires explicit approval. The full phase requires a repeatable, real two-player join/leave/rejoin session.

### Authentication reuse review

| Candidate at the audited pin | Evidence and disposition |
| --- | --- |
| Multivoid direct and selected-lobby flow | `coop/session/session_join.cpp` uses a host identity for an identity-bearing invite or lobby selection and retains the direct-address entry point. Keep the two entry points and resolve them into one host-authoritative admission path (D05 and D15). Discovery metadata by itself supplies no proof of the connected peer. |
| Pending state and peer proof | `coop/net/peer_admission.cpp` separates pending peers and uses fresh signed challenges. Its transcript binds direction, protocol, both durable keys and challenge values. Keep those validation properties. The raw-address route can continue without an independently advertised host identity. Its proof identifies the key held by the responder in that case, without establishing it as the intended host. Exclude that fallback and the existing promotion/supersession order from any reuse. |
| GNS identity binding | Multivoid's `coop/net/peer_identity.cpp` installs the durable key as a generic identity through `ResetIdentity`. It documents the independent ephemeral GNS transport key and unsigned certificate. The signed challenge reviewed above does not include that transport key or a channel-binding value. These sources alone do not qualify the connection for sending VoidRelay reconnect credentials. Keep GNS as a candidate and require evidence of a trusted binding to the encrypted channel before enabling it. |
| Lobby discovery, P2P signaling and relay | `coop/net/session_start.cpp` can select an upstream signaling endpoint by default. Keep all external routes disabled until their operating service, identity provenance and artifact notices have been explicitly cleared. |

This review uses Multivoid `d80b31f5c0e8340ad24500ff5a11896a0bfafa29` and GNS `fa489fd2cb0fc86ef2503e330935d3eb03a6a064`. No source code or dependency was imported. No game-facing ABI evidence is inferred from this review.

### Mutual TLS qualification fixture

Run `pwsh -NoLogo -NoProfile -File tests/Test-AuthenticatedLoopback.ps1`. The test uses Windows Schannel through PowerShell's .NET runtime, with a private per-test trust root, exact SHA-256 leaf certificate pins, host-name verification, required client authentication and an application protocol identifier. It serves only a loopback address. Certificates and temporary keys are generated for the test and never added to Windows trust stores; certificate downloads are disabled.

The local run passed: the intended pair exchanged the probe; the wrong host and wrong client signed by the same test CA, an untrusted chain even with a matching leaf pin, a missing client certificate, the wrong host name and the wrong application protocol all stopped before application exchange. Schannel initially rejected generated ephemeral keys. The fixture was corrected to use disposable key containers without persisting keys or changing certificate policy.

[Windows CI run 47687314130](https://github.com/Kasimir420/VotV-Multiplayer/actions/runs/47687314130) verified commit `77723697865c7d0ce0209009f106fecdbd086bd4`. All five native CTest cases passed, including the strengthened peer-identity admission decision and the direct/selected-lobby loopback regression. The dedicated TLS step repeated the positive and six negative cases on Windows Server 2022 and passed.

This demonstrates one authenticated encrypted channel on the tested Windows TLS stack. It does not qualify GNS, the game's production transport adapter, or a lobby directory. The native seat harness separately verifies that an empty authenticated identity, a duplicate fresh join for the same identity and a reconnect token presented by another identity are refused. P1-01-D01 stays open.

## Native admission adapter and local directory

The `vr_p1_*` entry points in `main.dll` accept a connected Windows TCP socket and a preselected local certificate, private trust root and expected SHA-256 leaf pin. Schannel handles the TLS 1.2 handshake and authenticated encryption. The adapter verifies the peer certificate on both ends, checks the private trust chain and certificate purpose, checks the host name on the client and requires an ECDHE/GCM cipher suite. Certificate retrieval is restricted to local chain data. Admission and reconnect credentials are exchanged after those checks pass. The host checks approval and the eight-player cap for both direct and selected-lobby routes. [Microsoft Schannel authentication](https://learn.microsoft.com/en-us/windows/win32/secauthn/performing-authentication-using-schannel) · [Microsoft certificate-validation reference](https://learn.microsoft.com/en-us/windows/win32/secauthn/manually-validating-schannel-credentials)

The contract is defined in `src/native_session.h`. The caller owns sockets and certificates, assigns unique channel handles, supplies the pins independently of directory output, and retires a superseded channel after authenticated confirmation. Session operations must be serialized off the game thread. The adapter bounds the handshake and admission exchange to an eight-second budget. Deliberate leave and interrupted connections are separate operations. Bootstrap does not open a socket, start a service or change game behavior. The game-facing host/join controller, its long-lived network loop, WAN/NAT/relay operation and real game tests remain outside this qualification.

### Directory operation

Run the following on Windows with PowerShell 7.4 or newer. Start the server in its own console under the same Windows account as the directory client.

```powershell
pwsh -NoProfile -File tools/Start-VoidRelayLobbyDirectory.ps1 -Operation Serve
```

In another console, use the actual IDs issued by the host and the port of the loopback test listener.

```powershell
pwsh -NoProfile -File tools/Start-VoidRelayLobbyDirectory.ps1 -Operation Publish -Lobby $lobby -Session $session -Port $port
pwsh -NoProfile -File tools/Start-VoidRelayLobbyDirectory.ps1 -Operation Resolve -Lobby $lobby
pwsh -NoProfile -File tools/Start-VoidRelayLobbyDirectory.ps1 -Operation Remove -Lobby $lobby
```

The process serves an in-memory catalog of at most 128 entries, with a 30-second renewable lease. It uses a local named pipe with an explicit same-user allow rule and a deny rule for network logons. It accepts candidate routes on IPv4 loopback and RFC 1918 private networks. Entries contain lobby ID, session ID, address and port. They carry neither credentials nor certificate pins. The operator distributes the CA and expected endpoint pins through a trusted channel, and removes or rotates compromised pins out of band. The adapter currently performs offline chain verification; automated revocation distribution and shared remote discovery remain unqualified. [Microsoft named-pipe access guidance](https://learn.microsoft.com/en-us/windows/win32/ipc/named-pipes)

### Licensing and qualification boundary

The adapter, directory and harness are original VoidRelay source covered by the repository's MIT license. The adapter calls Windows Schannel, Crypt32 and Winsock from the operating system. The directory uses the PowerShell-shipped .NET libraries. No external runtime, GNS binary, Multivoid code, game asset or certificate is redistributed by this change. The earlier GNS assessment remains a separate source-reference record. Direct and selected-lobby flows remain host-authoritative under D05 and D15.

No external service has been configured or launched. The local process qualifies an explicitly operated directory on one Windows machine. Any remotely accessible deployment requires separate approval and a transport and access policy. P1-01-D01 remains open until the approved production directory and complete game integration have evidence.

### Native adapter evidence, 2026-12-06

[Windows Server 2022 x64 CI](https://github.com/Kasimir420/VotV-Multiplayer/actions/runs/47689264300) built commit `6355602fb7fc49546b8a4c2810912593878dffda` with MSVC and passed all five native CTest regressions. The native integration test loaded `build/Release/main.dll` and invoked its actual exports over TCP loopback. A direct client and six directory-resolved clients occupied all seven guest seats. The next guest was refused. A lobby reconnect from the original client superseded the direct channel; a different authenticated identity could not use that client's credential. Wrong host or client pins, a wrong trust root, a wrong hostname, a missing client certificate, an incompatible protocol and host refusal were each rejected. The independent managed TLS qualification also passed.

The local directory suite passed registration, lookup, explicit removal, expiry, non-loopback address rejection and cross-process CLI shutdown. It checked that the pipe was unreachable after shutdown. The operator script and its source ship in `lobby-directory/` inside the [test artifact](https://github.com/Kasimir420/VotV-Multiplayer/actions/runs/47689264300/artifacts/16003578606). The downloaded ZIP matched SHA-256 `5c43460cbc7ff2ea743e204460ada52e6873dd1d909e348af1fc8df727c3bb67` and its extracted DLL passed the native integration test again locally.

No P1 phase weight is credited until its gate passes. The measured P0 vanilla baseline is a comparison reference, with performance thresholds and duration for P1 qualification remaining subject to the existing owner review rules.

## Private two-machine owner fixture

[Owner installation and verification instructions](P1-01-OWNER-TEST.md) cover the private IPv4 pairing and four title-menu commands. The separate Lua component uses the existing build-specific native gate and the target's title widget, viewport state, switcher, intro opacity and level name. It publishes only fixed commands in a local mailbox with the current controller nonce. Pairing, sockets, TLS and host admission run in the companion process. No game state is written by the adapter.

The pairing tool creates a distinct certificate/key for each role and a private two-day trust profile. It avoids player certificate-store configuration. The organizer generates both credentials for this disposable pair and must transfer only the intended guest profile privately. Persistent player device keys and scalable enrollment are outside this fixture. Host approval is the explicit issuance of the guest profile. The native policy still caps the total at eight.

The controller binds the configured private IPv4 address only after the Host command. The direct and lobby commands share the pinned TLS channel and the host's admission checks. The host can return its current session and lobby IDs on that channel so a second computer can resolve the selected host's lobby without a public service. The standalone operator catalog remains local; it can record private LAN routes, while arbitrary-host remote directory browsing and public service deployment remain unqualified. The guest remains at the game's title screen after admission. World snapshots and shared world state remain P1-02 work.

Static inspection used the cooked target `ui_menu` exports, the target game-mode import of `AddToViewport`, and the verified UE4SS v4.0.0 Lua interface. Live key dispatch, game/controller handoff on each machine, firewall setup and connections across two real machines still require owner evidence. No game process was started, inspected or manipulated for this fixture.

[Windows CI run 47691551208](https://github.com/Kasimir420/VotV-Multiplayer/actions/runs/47691551208) passed five native CTest regressions, the native TLS qualification, the standalone directory's private-LAN and CLI lifecycle checks, and the full paired controller mailbox/direct/reconnect/lobby sequence over real loopback sockets. Local Lua 5.4 mocks passed for both the existing version label and the new companion. The companion refuses commands without the native build gate, an active fully loaded title viewport and a current controller marker.

The [owner test package](https://github.com/Kasimir420/VotV-Multiplayer/actions/runs/47691551208/artifacts/16004589247) is `VoidRelay-0.1.0-dev.4+ga695991ac2a5-windows-x64.zip` with SHA-256 `0dbce053d570ce4fa9fb3e683bd9e0b3bd906a18080488cb8c40829943833c24`. The downloaded artifact matched its sidecar. The official game and loader fingerprints and all three installed mod components were checked in a new disposable host copy. The paired controller regression passed again against the installed DLL using temporary credentials. No actual host or guest profile was generated for the owner.

## Internet-direct owner fixture

[The Internet test procedure](P1-01-INTERNET-TEST.md) separates the private bind address from the public destination and covers DS-Lite, CGNAT, double NAT and the temporary TCP-only forwarding rule. The optional guest source check runs before TLS. The Internet listener never returns a lobby ID and rejects authenticated lobby requests. The direct route retains the same mutual TLS, private trust root, host name and leaf pin verification, host approval, session and version gates, capacity and reconnect logic as the private fixture. No router or firewall configuration was applied.

[Windows CI run 47696676042](https://github.com/Kasimir420/VotV-Multiplayer/actions/runs/47696676042) passed all five native CTest cases and the TLS, directory and paired controller suites for commit `ccc8c8f422f039dfae513d5b7c26d7d57b9413d3`. The new loopback tests verified direct-only admission and refusal of lobby lookup and lobby join. Policy tests verified the explicit public destination, private bind address and special-use address rejection without dialing any public address. The [downloaded test artifact](https://github.com/Kasimir420/VotV-Multiplayer/actions/runs/47696676042/artifacts/16007238851) matched SHA-256 `dc21a8cfecf6f2f43f8fe6c8d7ff7653d43de4e708861a21cc3b872a7fa336ca`, contained the operator guide, and passed the TLS and controller test suites again against its packaged DLL. Actual WAN reachability, the owners' router rules and a game join between the two networks have not been tested.
