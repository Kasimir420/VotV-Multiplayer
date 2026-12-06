# Approved project decisions

Planning completed 2026-12-05. These requirements are binding until explicitly amended by the owner. Implementation details remain provisional until verified against the actual game and upstream code.

| ID | Decision |
| --- | --- |
| D01 | Vanilla-first multiplayer only; no gameplay overhaul or unrelated content. Begin with Multivoid as a foundation, retain compatible working components, replace only where needed. Respect upstream licensing. |
| D02 | Target exclusively Voices of the Void 0.10.0_2 for initial development; isolate version-specific integrations where practical. No active 0.9.0n support. |
| D03 | Up to eight players total, including host; initial two-player tests, then four through eight. |
| D04 | Player-hosted sessions first; prepare for dedicated servers later, subject to feasibility. Windows and possibly Linux later, not a prerequisite for initial release. |
| D05 | Retain the familiar Multivoid connection model; do not unnecessarily replace it. |
| D06 | Players can join and leave running sessions without restarting the world. |
| D07 | Keep existing Multivoid economy behavior, checked against the target vanilla mechanics; correct sync and duplication faults, no added accounts or price changes. |
| D08 | Individual inventories and personal status, including all relevant new 0.10.0_2 mechanics. |
| D09 | Time accelerates only when all connected players sleep; stop if one wakes; disconnected players excluded. |
| D10 | Full vanilla event, creature and story synchronization; world events once, personal effects remain personal where appropriate. |
| D11 | Host saves world and individual player data, persistent identities per world; automatic backups, recovery, preserve vanilla format where feasible. |
| D12 | Host-configurable death/respawn rules: individual death or shared reload; default as close to vanilla as feasible. |
| D13 | Vanilla vehicles and seating only, no added passengers. Accurate animation, seating, physics and vehicle state. |
| D14 | Full host/admin/moderator/player roles and configurable permissions; kick/ban/unban, diagnostics, backups/recovery; hard cap of eight; no gameplay cheats. |
| D15 | Hybrid host-authoritative world, responsive local input, prediction/interpolation where justified and validated, correction of desync. |
| D16 | Broad mod compatibility and extensible integrations; People Multipack high priority, VoidSecurity and popular community mods considered; compatibility confirmed by tests, not assumed. |
| D17 | Integrated vanilla-style multiplayer menus, hosting/joining, player list, settings, permissions, ping/status, diagnostics and compatibility warnings; no redesign of vanilla screens. |
| D18 | In-game text chat and optional proximity voice chat, host-controlled, push-to-talk, volume and mute; voice after core stability. |
| D19 | Professional quality: evidence-based FPS/CPU/RAM/network measurements, long sessions, latency/loss tests, regressions, structured diagnostics and release gates. |
| D20 | Controlled development with the approved development agent; analysis first, task IDs and acceptance tests, focused commits, documented versions, no unapproved scope changes or unsupported claims. |

## Additional owner directives
- Every task and phase has an explicit expected result and acceptance evidence.
- Report every deviation immediately, even minor deviations. The affected work is paused pending a decision as described in AGENTS.md.
- Development agent has permission to push necessary project changes; README.md is reserved for the owner through the planning chat. No automatic README edits. Release-related documentation changes are requested via PROGRESS.md.
- The public README must stay accurate in all three languages (English, German and Russian). English is authoritative; AI translation notice remains visible.
- Public descriptions must not claim unverified features or publish sensitive internal data.

## Amendments

### 2026-12-06 — P0-02 acceptance and P0-03 qualification

The owner accepted P0-02 and approved evaluation of UE4SS v4.0.0 in a separate test installation with only necessary loader files. Exclude all optional cheat, console and debug mods. Verify the ABI before reusing any Multivoid component. Build Windows x64 on GitHub Actions. The owner alone executes game tests, including launch, shutdown and controls.

P0-03 acceptance requires a successful native Windows-x64 build, a testable artifact with SHA-256, exact 0.10.0_2 identification, clear rejection of incompatible versions, functioning initialization and deinitialization, diagnostic logs, installation and removal instructions, vanilla gameplay preservation, and protection of existing installs and saves. No gameplay cheats may ship.

### 2026-12-06 — Main-menu version display ahead of P7

The owner explicitly approved pulling forward the version display from P7-01 during P1-01. Add one persistent, non-interactive line in the upper left of the original title menu. Derive the number and status from the built VoidRelay version. Use SemVer with `dev`, `alpha`, `beta` and `rc` prereleases and an unqualified stable version. The rest of P7-01 retains its scheduled position. The exception carries no game launch authority.

The owner refined the early scope to put the VoidRelay version directly to the right of the original game version, using its runtime font, size and color. Leave the vanilla text intact and use its menu layout and resolution scaling. Show the suffix only after the title menu has fully loaded. Exclude intro, loading, pause and gameplay. Game operation remains limited to the P7-01 test authorization.
