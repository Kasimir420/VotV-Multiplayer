# Testing and acceptance

## Evidence rules
A compile is not a gameplay test. A mocked test is not proof of live interoperability. Unknown, unavailable, or untested means NOT VERIFIED. Use a legitimate target-version installation and disposable saves. Never overwrite a player's valuable saves.

For every task record: task ID; commit/build/version; environment and mod versions; host/client roles; exact reproduction steps; expected vs observed; logs/screenshots/metrics with private material removed; PASS/FAIL/BLOCKED/NOT TESTED.

## Game testing and owner approval

- The owner runs practical in-game tests by default. Before every future game launch, obtain explicit owner approval for that launch and the specific test scope. Approval never transfers to another launch or task.
- Without explicit approval for the test scope, the agent must not launch, operate, or end the game. The one-time approval on 2026-12-06 covers only the isolated P0-04 performance test, including its launch, controls, and shutdown.
- Agents may independently run static analysis, builds, and automated checks that do not start the game.
- For each handoff, provide the ready-to-use test build when the roadmap task produces one, the exact game and mod versions, setup and fixture instructions, ordered steps, expected outcomes, and the evidence to return. For vanilla checks, identify the exact official game build and isolated fixture.
- Record practical tests as NOT TESTED until the owner reports results or an agent performs the specifically authorized test. Wait for that evidence before advancing through any required gate.

## Required matrix
| Area | Conditions |
| --- | --- |
| Session | 2 initially; 4 and 8 for release; join, leave, late join, reconnect, host exit, incompatible versions |
| Player | Movement, animation, equipment, inventory, personal needs; host and client actions reversed |
| Interactions | Concurrent pickup/use, ownership transfer, object persistence, vehicle occupancy/animations |
| Station | Verified device catalog, signal tuning, displays, exclusive and concurrent use, upgrades/economy |
| World | Time, all-player sleep, global versus personal events, story and death modes |
| Saves | Restart, backups, corrupt copy, interrupted write, identity and inventory isolation |
| Admin | Roles, permission denials, cap of eight, settings persistence, kick/ban/unban |
| Mods | Clean vanilla, People Multipack exact version, representative combinations, mismatch warnings |
| Communication | Text chat, voice on/off, input permissions, mute, distance, disconnect |
| Performance | Baseline vanilla and modded, host/client FPS, CPU, RAM, network, long sessions, latency/loss |

## Gates
Before each phase, propose measurable budgets and test duration based on baseline and obtain owner approval if they create or change requirements. Run relevant prior regression tests. A required failed/missing test blocks acceptance and must be recorded in PROGRESS.md immediately. Never silently substitute a smaller test or waive a failure. Stable releases require all weighted phases accepted and owner approval. Experimental builds are clearly labeled; document limitations before distribution.

## Release checklist
- Reproducible build and clean install/uninstall.
- Exact game version and dependency compatibility stated.
- Tested world and player save recovery.
- No unresolved critical issues or unapproved deviations.
- Release notes, known issues and setup instructions reviewed.
- README update proposed in all three languages; only owner/planning chat may modify README.
