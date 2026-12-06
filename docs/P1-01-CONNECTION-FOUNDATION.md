# P1-01 — Connection flow, version and session identity

Status: after P7-01 title-version acceptance on 2026-12-06, implemented the host-side admission policy as an offline Windows library. No VoidRelay session connection or network test has run.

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

## Next implementation and evidence

1. Implement the seat state transitions, reconnect credential and common transport integration after provenance review. Apply the same gate to direct and lobby joins before changing the seat table. Treat transmission failures as failed admission.
2. Run controlled loopback cases for compatibility, host decisions, host-inclusive capacity, failed admission rollback and stale or valid reconnect attempts. The standalone `session_admission_offline` fixture exercises input decisions only.
3. Produce an isolated test artifact and provide owner-operated host/client steps to confirm the visible connection and refusal paths. A P1 launch or game operation requires new explicit approval. P1-02 owns world snapshot and stale world-state handling. The full P1 gate also requires actual repeatable two-player join/leave/rejoin.

No P1 phase weight is credited until its gate passes. The measured P0 vanilla baseline is a comparison reference, with performance thresholds and duration for P1 qualification remaining subject to the existing owner review rules.
