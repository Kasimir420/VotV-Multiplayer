# Development roadmap — Voices of the Void 0.10.0_2

Status: approved project direction; implementation pending. All tasks are OPEN until evidence satisfies the acceptance criteria. The roadmap is a contract, not a claim of working functionality. See [AGENTS.md](AGENTS.md) for mandatory deviation reporting. Do not silently change a requirement.

## Milestones and verified progress
| Phase | Outcome | Weight | Status |
| --- | --- | ---: | --- |
| P0 | Verified upstream and target-version foundation | 5% | Accepted |
| P1 | Reliable sessions and connection | 10% | Open |
| P2 | Player state and movement | 12% | Open |
| P3 | Items, physics and vanilla vehicles | 13% | Open |
| P4 | Station equipment and economy | 15% | Open |
| P5 | World, events and time | 12% | Open |
| P6 | Persistent worlds and player saves | 13% | Open |
| P7 | Administration and integrated menus | 8% | Open |
| P8 | Compatibility and communication | 7% | Open |
| P9 | Release qualification | 5% | Open |

**Verified progress: 5%.** P0 is accepted. P1 and later phase gates remain open. Award a phase's weight only when every required task and phase gate has passed. Partial work is described in PROGRESS.md, not presented as tested completion. Weights total 100; dedicated server work is a separate future milestone. Reassess weights only with explicit owner approval.

## P0 — Foundation (5%)
Expected outcome: a reproducible, license-compliant development baseline with verified target game integration.
- P0-01 Upstream audit: inspect [Multivoid](https://github.com/VOTV-MP/Multivoid), pin exact revision, inventory licenses/dependencies and retain required notices. Acceptance: provenance and reuse decisions documented; no game assets or unauthorized code committed.
- P0-02 Target inventory: inspect a legitimate local 0.10.0_2 installation; compare actual game changes with upstream assumptions. Acceptance: evidence-based compatibility matrix of relevant systems, unknowns and adapter requirements; no guessed reflection names or formats.
- P0-03 Build/bootstrap: evaluate the minimal UE4SS v4.0.0 loader in a separate test installation. Verify the ABI before importing Multivoid components. Acceptance: native Windows-x64 build on GitHub Actions, a test artifact with SHA-256, correct 0.10.0_2 recognition and controlled unsupported-version refusal, owner-verified initialization/deinitialization and logs, documented install/remove, preserved vanilla mechanics and existing installations/saves, and exclusion of optional cheat, console and debug mods.
- P0-04 Test baseline: capture vanilla behavior and performance, create disposable world and backup fixture. Acceptance: reproducible baseline and test instructions; vanilla save loading remains intact.
Gate: target version startup and baseline evidence, legal review, clean repository; otherwise blocked.

## P1 — Session foundation (10%)
Expected outcome: stable host/client session lifecycle.
- P1-01 Preserve familiar upstream connection flow, validate versions and session identity. Acceptance: correct clients connect, incompatible clients receive useful rejection, limit 8 includes host.
- P1-02 Host-owned world and session state; join snapshot and orderly state updates. Acceptance: late join sees current world, disconnect does not restart host, stale session data rejected.
- P1-03 Lifecycle/error recovery. Acceptance: deliberate disconnect, retry, host exit, reconnect and failed joins leave no ghost player or frozen world; errors recorded.
- P1-04 Network robustness. Acceptance: measured latency/loss testing; no permanent desync or crash under agreed test conditions; report unknowns.
Gate: repeatable real two-player join/leave/rejoin session; do not claim larger capacity yet.

## P2 — Player state (12%)
Expected outcome: connected players move and interact as distinct characters.
- P2-01 Identity & lifecycle: per-world persistent player ID, collision-safe assignment, name changes do not reset identity. Acceptance: two distinct users stay distinct across rejoin; spoofed or unknown identity cannot overwrite data.
- P2-02 Movement: responsive local input, remote animation and interpolation, corrections only as needed. Acceptance: walking, running, crouching, jumping and relevant vanilla movement observed in both directions; no lasting divergence.
- P2-03 Personal status and equipment. Acceptance: actual 0.10.0_2 health, hunger, energy and other observed personal mechanics remain independent; correct remote equipment presentation.
- P2-04 Inventories: preserve actual new inventory semantics. Acceptance: independent containers, transfers, action conflicts and reconnect tests without loss, duplication or cross-player overwrite.
Gate: two-player personal-state test matrix passes including input latency and inventory integrity.

## P3 — World objects and vehicles (13%)
Expected outcome: shared objects and original vehicles behave consistently, without new seats or gameplay.
- P3-01 Object identities/lifecycle: track creation, movement, pickup, placement, use and deletion using verified vanilla behavior. Acceptance: host/client agree on identities and state after competing actions and late join.
- P3-02 Physics: consistent authoritative state and smooth presentation without continuous unnecessary scans. Acceptance: representative props settle correctly; no permanent drift or duplicated items.
- P3-03 Vehicle occupancy and animation: original seats only. Acceptance: host and client independently enter/drive/exit every verified target vehicle; correct seating and animations from both perspectives; simultaneous entry resolves to one valid occupant.
- P3-04 Vehicle state: actual vanilla battery, fuel or other relevant properties and interactions. Acceptance: observed changes persist and synchronize; transactions are atomic and no duplication occurs.
Gate: real shared-object and vehicle tests, with conflict and disconnect scenarios; no added passengers.

## P4 — Equipment, signals and economy (15%)
Expected outcome: the original station workload is playable by multiple users.
- P4-01 Catalog station devices and 0.10.0_2 mechanics. Acceptance: documented evidence and test coverage for every discovered relevant device, not just prior-version devices.
- P4-02 Signal workflow: preserve scanning, tuning, processing, storage and submission where present. Acceptance: host/client see consistent values; rapid legitimate tuning input applies responsively without dropped steps or lasting divergence.
- P4-03 Terminals and computers: exclusive/concurrent modes configurable by host. Acceptance: concurrent independent navigation where supported, authoritative shared changes, predictable conflict handling; exclusive mode blocks other input safely and releases ownership on leave.
- P4-04 Displays and feedback: text, numbers, animations, indicators and sound as applicable. Acceptance: both perspectives show the verified vanilla feedback, including upgrade monitor text and animation.
- P4-05 Economy/tasks/upgrades: preserve existing Multivoid economy semantics and target vanilla prices/rewards, no added accounts. Acceptance: purchases, rewards and shared progression settle once; concurrency tests catch duplication.
Gate: two-player end-to-end station cycle, equipment conflict tests, no gameplay redesign.

## P5 — Shared world, time and events (12%)
Expected outcome: common world progression with distinct personal experiences.
- P5-01 World time/weather/day progression where applicable. Acceptance: host/client agree across a day transition and late join.
- P5-02 Sleep: time accelerates only when all connected players sleep; wakes stop acceleration, disconnected users excluded. Acceptance: test one of two, all, wake, join/leave while sleeping.
- P5-03 Global events, NPCs and creatures: one authoritative occurrence, consistent behavior, state and animations. Acceptance: representative verified events tested, no duplicate event execution; enumerate untested rare events.
- P5-04 Personal effects/story: distinguish world events from player-specific effects using game evidence. Acceptance: shared story advances once while personal effects do not leak to unrelated players.
- P5-05 Death modes: host-configurable individual or group reload, vanilla-like default. Acceptance: both modes work without unrelated player data loss or unapproved consequences.
Gate: representative story/world transitions and documented event coverage; no fabricated coverage for inaccessible scenarios.

## P6 — Persistence (13%)
Expected outcome: safe world and individual player restoration.
- P6-01 Save architecture: preserve vanilla format where feasible; version metadata and stable world/player mapping. Acceptance: backup & restore of disposable world, no cross-world profile collision.
- P6-02 Save transactions: coordinate world and personal data, validate writes, recover interrupted saves. Acceptance: deliberate interruption and disk/write failure tests retain last valid generation.
- P6-03 Rejoin and restart: restore inventory, location, equipment and actual personal status. Acceptance: two players retain separate data through graceful exit, reconnect and host restart; no duplicate or missing item.
- P6-04 Backups/recovery: safe rotation and explicit restore, preserve originals. Acceptance: corrupt newest copy test restores prior consistent checkpoint, clearly reports recovery.
Gate: repeated save/reload and failure injection with disposable copies; no testing on a valuable live save without explicit authorization.

## P7 — Multiplayer UX and administration (8%)
Expected outcome: usable vanilla-style multiplayer interface with controlled host settings.
- P7-01 Main/host/join menu, player list, ping/status, errors and diagnostics. Acceptance: end-to-end host/join workflow, no vanilla screen redesign, usable ordinary controls.
  - Owner-approved early slice during P1-01: a non-interactive, build-derived VoidRelay version and status immediately to the right of the unmodified vanilla version, using the same style and layout. Verify scaling, title and settings navigation and exclusion from intro, loading, pause and gameplay. The remaining P7-01 work stays in P7.
- P7-02 Per-world settings: player limit, death/respawn, simultaneous device access, communication settings. Acceptance: authorization enforced, persisted, validated and synchronized.
- P7-03 Roles/permissions: host/admin/mod/player, kick/ban/unban, backup/restore access. Acceptance: permitted actions succeed, forbidden actions fail, limit cannot exceed eight; no cheat commands.
- P7-04 Compatibility warnings and localization-ready text. Acceptance: clear error/warning UI, no misleading success notices. English first; German/Russian localization is desirable and subject to review.
Gate: host/admin/client walkthrough with permission and settings regression evidence.

## P8 — Compatibility and communication (7%)
Expected outcome: verified compatibility foundation, priority mod testing and optional communication.
- P8-01 Mod/version manifest comparison and integration interfaces. Acceptance: mismatches reported accurately; vanilla works cleanly; unsupported content does not silently corrupt shared state.
- P8-02 People Multipack compatibility: identify exact version, inspect actual content and test supported interactions. Acceptance: explicit tested matrix and known limitations; other popular mods and VoidSecurity tracked separately.
- P8-03 Text chat and session messages: acceptance: reliable messages, identity, join/leave announcements, bounded input and clean UI.
- P8-04 Optional proximity voice after core gates: host toggle, push-to-talk, per-player volume/mute. Acceptance: explicit microphone permission, no capture when disabled, proximity verified, reliable muting; no recording or telemetry by default.
Gate: clean vanilla regression, priority compatibility evidence, communication tests; feasibility blockers require owner decision rather than silent removal.

## P9 — Release qualification (5%)
Expected outcome: a tested, reproducible first stable build, ready for owner approval.
- P9-01 Load testing with two, four and eight actual players; record CPU/RAM/FPS/network and session duration. Acceptance: agreed budgets met, no critical crashes, corruption or lasting desync; unavailable players/test rigs are blockers, not passes.
- P9-02 Network and regression matrix: latency/loss, reconnect, gameplay, saves, events, permissions and compatibility. Acceptance: relevant gates and regression suite pass with build identity and evidence.
- P9-03 Packaging and installation: reproducible release artifact, license/credits, checksum, clean install and uninstall tests. Acceptance: verified on supported setup, no proprietary assets or secrets.
- P9-04 Release review: approved version, changelog, known limitations, installation/hosting instructions and README update request. Acceptance: owner approves tested artifact and updates public README; no unapproved deviations or critical bugs.
Gate: all phase gates passed and owner release approval; only then declare stable. First playable test build may be evaluated earlier, explicitly marked experimental, only after core session, movement, essential interactions and safe save checks; owner controls release and README.

## Future tracks (not counted in first stable percent)
Dedicated server feasibility and implementation; broader version ports; additional tested mod integrations and community-requested features within vanilla-first scope. No commitment to release dates.
