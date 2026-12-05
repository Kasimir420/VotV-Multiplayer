# Development progress

Updated: 2026-12-05.

- Verified progress toward stable release: **0%**
- Current phase: P0 — Foundation
- Current task: P0-02 — Target inventory
- Confirmed playable build: none
- Stable release: none

## Phase acceptance register

All P0–P9 are OPEN. Use ROADMAP.md weights. Only accepted phase gates count. Every completion must reference task/test evidence and build commit.

## Task records

| Task | Status | Evidence / result |
| --- | --- | --- |
| P0-01 | PASS | [Pinned-source audit, inventories and check results](docs/P0-01-UPSTREAM-AUDIT.md). Multivoid pin `d80b31f5c0e8340ad24500ff5a11896a0bfafa29`. Verified upstream identity and repository integrity, dependency metadata and source restrictions. Direct reuse failed the source comparison. No build, installation or host/client testing was required for the source audit or performed. All six dispositions are approved and unresolved material is excluded. Evidence commit: `bfcc51f61017204a26a72d3561102179b6fa8c4d`. |

The initial repository URL returned `Repository not found` from Git and failed authenticated lookup. The owner supplied `Kasimir420/VotV-Multiplayer`, which was cloned successfully at `c241827fd30303d6a59895f24fbc0d39b76fcf28`. This access blocker is resolved.

Audit publication evidence: on Windows 11 Pro x64, `git diff --cached --check` passed, the staged path list contained this register, CHANGELOG.md and the audit, and the staged README.md object matched the parent. There is no staged game asset or upstream source.

## Deviations (mandatory immediate alarm)

Preserve existing entries. Report new deviations immediately in the active session and pause the affected work pending owner disposition.

Recorded on 2026-12-05 CET during P0-01. In each row, the cited paths refer to the audit pin unless noted. The owner explicitly approved all six dispositions on 2026-12-05 after planning review. The approved requirements are unchanged.

| ID | Task | Requirement and expected result | Observed evidence and impact | Owner decision approved on 2026-12-05 | Status |
| --- | --- | --- | --- | --- | --- |
| P0-01-D01 | P0-01 | D02 and COMPATIBILITY.md require a basis for `0.10.0_2`. Version-dependent portions need target evidence before adoption. | `src/votv-coop/CMakeLists.txt` sets `0.9.0n`, and `src/votv-coop/include/ue_wrap/facts/` has only that build and fingerprint table. Startup and gameplay on `0.10.0_2` remain unverified. | Use this revision as a source reference only for version-specific behavior. Inventory the actual `0.10.0_2` installation in P0-02. | RESOLVED / owner approved |
| P0-01-D02 | P0-01 | AGENTS.md bars publishing proprietary game assets or unauthorized third-party content. Any candidate for reuse needs verified provenance and permission. | The pinned `THIRD-PARTY-NOTICES.md` and `assets/paks/README.md` identify the bundled starter skins as third-party game conversions outside the repository license. `assets/branding/README.md` describes game-derived imagery. `src/votv-coop/assets/fonts/LICENSE-FixedsysExcelsior.txt` documents extraction of the distributed copy from the game. `.github/ci/package.ps1` stages the skin assets and requires a pak in release mode. Upstream packaging cannot be carried over as-is. | Exclude the pak, previews, upstream game-derived branding and game-extracted font. Keep asset-free packaging within the approved roadmap gates. | RESOLVED / owner approved |
| P0-01-D03 | P0-01 | AGENTS.md and COMPATIBILITY.md require exact provenance before reuse. | The Watchers attribution in `THIRD-PARTY-NOTICES.md` explicitly leaves the original source revision unrecorded. PR #91's head and merge commits identify the contribution but leave the original revision unknown. The garden-hose implementation cannot be cleared for import yet. | Exclude the Watchers-derived files unless the original revision and applicable license text are verified. Reopen review only if that evidence becomes available. | RESOLVED / owner approved |
| P0-01-D04 | P0-01 | D03/D14 require a hard limit of eight total players. | `src/votv-coop/include/coop/player/slot_count.h` sets the host-inclusive `kMaxPeers` to 16. The protocol sizes member arrays using that value. | Keep the eight-player hard cap. Address the limit and wire identity in P1-01 and P7-02. | RESOLVED / owner approved |
| P0-01-D05 | P0-01 | D09 requires all connected players to sleep before accelerating time. | `src/votv-coop/src/coop/player/sleep_rest.cpp` includes a host-only speed-up mode. Direct reuse would retain an incompatible mode. | Require all connected players to sleep for time acceleration. Implement and verify the approved behavior in P5-02. | RESOLVED / owner approved |
| P0-01-D06 | P0-01 | D14 forbids gameplay cheats in VoidRelay. | `src/votv-coop/sources.cmake` appends the cheat source list to the mod. Related UI and dispatch require review before importing that area. | Exclude gameplay-cheat features. Review permission and UI boundaries during their scheduled tasks. | RESOLVED / owner approved |

## README update requests

Only the owner through the planning chat edits README.md. Record proposed changes, verified progress, installation or hosting details, supported versions, limitations and links here for owner publication in English, German and Russian.

The owner-only README currently describes initial project setup and 0% verified progress. The verified percentage is still 0%. No public README update is required for this intermediate audit.
