# Development progress

Updated: 2026-12-06.

- Verified progress toward stable release: **5%**
- Current phase: P1 — Session foundation
- Current task: P1-01 — Connection flow, version and session identity
- Owner-approved early P7-01 slice: title-menu version display passed.
- Confirmed playable build: none
- Stable release: none

## Phase acceptance register

P0 passed on 2026-12-06. P1–P9 are OPEN. Use ROADMAP.md weights. Only accepted phase gates count. Every completion must reference task/test evidence and build commit.

## Task records

| Task | Status | Evidence / result |
| --- | --- | --- |
| P0-01 | PASS | [Pinned-source audit, inventories and check results](docs/P0-01-UPSTREAM-AUDIT.md). Multivoid pin `d80b31f5c0e8340ad24500ff5a11896a0bfafa29`. Verified upstream identity and repository integrity, dependency metadata and source restrictions. Direct reuse failed the source comparison. No build, installation or host/client testing was required for the source audit or performed. All six dispositions are approved and unresolved material is excluded. Evidence commit: `bfcc51f61017204a26a72d3561102179b6fa8c4d`. |
| P0-02 | PASS | [Target installation inventory and compatibility matrix](docs/P0-02-TARGET-INVENTORY.md). Verified local executable and pak identities, compared the base package against the confirmed 0.9.0n reference, and inspected representative cooked exports. Official upload 20450350 matches the static inventory byte-for-byte for the launcher, shipping executable and base pak. Owner confirmed clean launch and new-world load. The expanded inventory/save matrix distinguishes owner observations, reproducible static checks and open questions for P2/P6. |
| P0-03 | PASS | [Offline build check and loader findings](docs/P0-03-BUILD-BOOTSTRAP.md). Four static cases passed. Owner approved loader evaluation with optional cheat, console and debug mods excluded, ABI review before reuse and a GitHub Actions native build. Native build and offline harness passed at `55cb2eccd701f1873fdbad9ed88a70a6771addec`. The downloaded artifact checksum and fresh local test copy are verified. Owner confirmed normal gameplay startup. Runtime logs show target initialization, Unreal readiness and process-exit deinitialization. The optional console scan warning is explained below. |
| P0-04 | PASS | [Vanilla baseline procedure and disposable fixture](docs/P0-04-VANILLA-BASELINE.md). Eight backup and working-copy files matched the isolated vanilla source. CPU/RAM sampler smoke passed offline. The owner confirmed load, save, reload and clean exit. Working-copy file changes corroborate the save. All eight backup hashes still match. The subsequent authorized run recorded 60 CPU/RAM samples over 60.724 s and three 60.0 FPS readings. |
| P1-01 | AWAITING OWNER GAME AND TWO-MACHINE TEST | [Adapter and controller evidence](docs/P1-01-CONNECTION-FOUNDATION.md). [Windows CI](https://github.com/Kasimir420/VotV-Multiplayer/actions/runs/47696676042) passed the native regressions, private-directory and paired-controller tests, public-address policy and Internet-direct loopback checks. The new packaged DLL passed its TLS and controller fixtures again locally. The [Internet owner procedure](docs/P1-01-INTERNET-TEST.md) is ready. P1-01-D01 remains open. |
| P7-01 version display | PASS | [Eight acceptance checks and reproduction steps](docs/P7-01-TITLE-VERSION.md). Verified with Windows x64 artifact `0.1.0-dev.4+g9e0d22764f88` in the dedicated 0.10.0_2 installation under explicit test authorization. The remaining P7-01 tasks stay scheduled in P7. |

### P7-01 version display verification

- [Windows x64 CI run](https://github.com/Kasimir420/VotV-Multiplayer/actions/runs/47617798999) for `8df6855315a580ca4028e5fc1300aa591b4536a4` passed the native build and both CTest cases, `bootstrap_offline` and `build_version_offline`.
- Downloaded and verified `VoidRelay-0.1.0-dev.1+g8df6855315a5-windows-x64.zip` from the [Actions artifact](https://github.com/Kasimir420/VotV-Multiplayer/actions/runs/47617798999/artifacts/15973874197). Its SHA-256 is `e58abc2399deca86842ac8c987da6c2f95c0ad797d3d8b322f2e3d85081157c4`.
- Extracted the archive to a temporary directory, checked both mod folders and their enable markers, and verified the package version against its name. Re-ran the Lua 5.4 fixture against the downloaded script and matched its generated gate name to the native DLL. No game session or game installation was used for these checks.
- [Final Windows x64 CI run](https://github.com/Kasimir420/VotV-Multiplayer/actions/runs/47681598065) for `9e0d22764f8804c9b82649c42efbea1e9100b94d` passed both CTest cases. The [downloaded dev.4 ZIP](https://github.com/Kasimir420/VotV-Multiplayer/actions/runs/47681598065/artifacts/16000808319) matched its SHA-256 sidecar, `cb3e4d3a7f22fa968e4a5da72457fad8cf0d1c5c7c9026f5a56a6efdc393ce3d`. The expanded Lua fixture passed locally before packaging and the installed components matched the archive.

The initial repository URL returned `Repository not found` from Git and failed authenticated lookup. The owner supplied `Kasimir420/VotV-Multiplayer`, which was cloned successfully at `c241827fd30303d6a59895f24fbc0d39b76fcf28`. This access blocker is resolved.

Audit publication evidence: on Windows 11 Pro x64, `git diff --cached --check` passed, the staged path list contained this register, CHANGELOG.md and the audit, and the staged README.md object matched the parent. There is no staged game asset or upstream source.

## Deviations (mandatory immediate alarm)

Preserve existing entries. Report new deviations immediately in the active session and pause the affected work pending owner disposition.

- P1-01-D01 (2026-12-06): production direct and lobby transport requires authenticated connections and an approved discovery source. The upstream direct-address and signing paths are unsuitable as-is. The native Schannel adapter, paired title controller and private-directory inputs pass offline and loopback tests. The opt-in Internet-direct fixture is packaged with a single-port owner procedure. A successful forwarding test, real two-network game evidence and any broader lobby approval remain pending. Status: OPEN.
- P1-01-D02 (2026-12-06): Schannel rejected the initial TLS fixture because it could not use generated ephemeral keys. The fixture now imports keys into disposable per-user key containers and releases them on disposal. The intended certificate pair and six negative cases passed locally without a change to the trust policy. Status: RESOLVED in the fixture.
- P1-01-D03 (2026-12-06): the first combined directory and native adapter test failed to compile because a C# using directive followed the type declaration (CS1529). Corrected the import and reran the suite against the checksummed native DLL from Windows CI. Status: RESOLVED in the fixture.
- P1-01-D04 (2026-12-06): the cross-process directory commands passed, but the original serve command blocked PowerShell job cancellation. The CLI now waits interruptibly and cancels the listener on shutdown. The local retest passed, including failure to connect to the named pipe after stopping the job. Status: RESOLVED in the local CLI.
- P1-01-D05 (2026-12-06): combined Windows CI run 47688813583 passed the five native regressions, but the directory client's framework default owner check rejected the explicitly user-SID-owned pipe. The local combined CLI runner also exposed a duplicate Add-Type. Both ends now use the same explicit user SID, and the CLI reuses the loaded type. Status: RESOLVED in run 47689264300.
- P1-01-D06 (2026-12-06): run 47689076285 passed native TLS and the directory assertions, but the Actions PowerShell wrapper propagated the expected exit code 1 from lookup of a withdrawn entry. The test runner now returns explicit success after all assertions. Status: RESOLVED in run 47689264300.
- P1-01-D07 (2026-12-06): the verified UE4SS v4.0.0 binary does not export the raw Lua C API. Use the existing verified Lua load gate and a fixed-command local file mailbox to the Windows test controller. The controller uses PowerShell 7.4+, already used by the local directory. Cooked title widget bindings can be checked statically and mocked, while live callback and input behavior require owner evidence. Status: OPEN for owner verification.

- P7-01-D01 (2026-12-06): the title-menu version display was originally scheduled with P7-01. The owner explicitly approved implementing this slice during P1-01. The remaining P7-01 scope and its acceptance remain in P7. Status: RESOLVED / owner approved.
- P7-01-D02 (2026-12-06): visual and navigation evidence was pending after offline testing. The owner-authorized dev.4 test supplied title, settings, gameplay, pause, return, two viewport sizes and clean exit evidence. Status: RESOLVED / retest passed.
- P7-01-D03 (2026-12-06): the owner reported a missing title line. The isolated installation contained only the legacy P0-03 bootstrap at `55cb2ecc`. Added package-to-install verification and diagnosed missing menu files in the native log. The preflight refused the stale DLL and passed after replacing both components. Status: RESOLVED / retest passed.
- P7-01-D04 (2026-12-06): the first artifact displayed the label over opening credits. The final implementation uses the same horizontal box as the vanilla version and waits until intro opacity reaches zero. The dev.4 run showed opening credits without the suffix. Status: RESOLVED / retest passed.
- P7-01-D05 (2026-12-06): dev.2 displayed the line during the black opening transition even after separating the loading panel. The explicit fade gate also kept the suffix out of the return-to-title fade in dev.4. Status: RESOLVED / retest passed.

Recorded on 2026-12-05 CET during P0-01. In each row, the cited paths refer to the audit pin unless noted. The owner explicitly approved all six dispositions on 2026-12-05 after planning review. The approved requirements are unchanged.

| ID | Task | Requirement and expected result | Observed evidence and impact | Owner decision approved on 2026-12-05 | Status |
| --- | --- | --- | --- | --- | --- |
| P0-01-D01 | P0-01 | D02 and COMPATIBILITY.md require a basis for `0.10.0_2`. Version-dependent portions need target evidence before adoption. | `src/votv-coop/CMakeLists.txt` sets `0.9.0n`, and `src/votv-coop/include/ue_wrap/facts/` has only that build and fingerprint table. Startup and gameplay on `0.10.0_2` remain unverified. | Use this revision as a source reference only for version-specific behavior. Inventory the actual `0.10.0_2` installation in P0-02. | RESOLVED / owner approved |
| P0-01-D02 | P0-01 | AGENTS.md bars publishing proprietary game assets or unauthorized third-party content. Any candidate for reuse needs verified provenance and permission. | The pinned `THIRD-PARTY-NOTICES.md` and `assets/paks/README.md` identify the bundled starter skins as third-party game conversions outside the repository license. `assets/branding/README.md` describes game-derived imagery. `src/votv-coop/assets/fonts/LICENSE-FixedsysExcelsior.txt` documents extraction of the distributed copy from the game. `.github/ci/package.ps1` stages the skin assets and requires a pak in release mode. Upstream packaging cannot be carried over as-is. | Exclude the pak, previews, upstream game-derived branding and game-extracted font. Keep asset-free packaging within the approved roadmap gates. | RESOLVED / owner approved |
| P0-01-D03 | P0-01 | AGENTS.md and COMPATIBILITY.md require exact provenance before reuse. | The Watchers attribution in `THIRD-PARTY-NOTICES.md` explicitly leaves the original source revision unrecorded. PR #91's head and merge commits identify the contribution but leave the original revision unknown. The garden-hose implementation cannot be cleared for import yet. | Exclude the Watchers-derived files unless the original revision and applicable license text are verified. Reopen review only if that evidence becomes available. | RESOLVED / owner approved |
| P0-01-D04 | P0-01 | D03/D14 require a hard limit of eight total players. | `src/votv-coop/include/coop/player/slot_count.h` sets the host-inclusive `kMaxPeers` to 16. The protocol sizes member arrays using that value. | Keep the eight-player hard cap. Address the limit and wire identity in P1-01 and P7-02. | RESOLVED / owner approved |
| P0-01-D05 | P0-01 | D09 requires all connected players to sleep before accelerating time. | `src/votv-coop/src/coop/player/sleep_rest.cpp` includes a host-only speed-up mode. Direct reuse would retain an incompatible mode. | Require all connected players to sleep for time acceleration. Implement and verify the approved behavior in P5-02. | RESOLVED / owner approved |
| P0-01-D06 | P0-01 | D14 forbids gameplay cheats in VoidRelay. | `src/votv-coop/sources.cmake` appends the cheat source list to the mod. Related UI and dispatch require review before importing that area. | Exclude gameplay-cheat features. Review permission and UI boundaries during their scheduled tasks. | RESOLVED / owner approved |

### P0-02 findings — 2026-12-05 CET

The owner approved all four dispositions on 2026-12-05 after planning review. The underlying requirements are unchanged. Use a separate official installation and isolated disposable saves. Preserve existing installs, mods, configuration and personal game data.

| ID | Task | Requirement and expected result | Observed evidence and impact | Owner decision approved on 2026-12-05 | Status |
| --- | --- | --- | --- | --- | --- |
| P0-02-D01 | P0-02 | TESTING.md requires legitimate target and disposable data for gameplay evidence. A vanilla baseline needs a clean environment. | Existing loader and shim files, prior Multivoid reports, and a cheat configuration are present in the discovered installation. The existing per-user VotV state is separate from the install directory. No clean vanilla behavior can be attributed to an ordinary launch of this setup. | Use a separate, clean official `0.10.0_2` installation with isolated disposable saves. Preserve existing installations, mods, settings and personal saves. | RESOLVED / clean launch and new world confirmed by owner |
| P0-02-D02 | P0-02 | D02 specifies exactly `0.10.0_2`. Build recognition must distinguish it from the first `0.10.0` preview. | The directory and dated manifest are consistent with the official `_2` release. Packaged ProjectVersion says `0.10.0`, and the PE version resource has no discriminating value. The local PE stamp and pak index are reproducible, but their match to the original distributor archive is unverified. | Verify the exact `0.10.0_2` identity against the official distribution before relying on its build fingerprint. | RESOLVED / official build verified |
| P0-02-D03 | P0-02 | D08 and D11 require target inventory and save semantics. Old offsets and record shapes must not be used without verification. | Pak comparison and cooked metadata show new inventory interfaces and item representation, removal of old active paths and a changed save model with separate metadata and container assets. The documented `0.9.0n` direct adapter assumptions are incompatible. | Inspect active inventory and save behavior on the actual target. Keep unverified `0.9.0n` inventory and save implementations out of the port. | RESOLVED for P0-02 / adapters and runtime checks tracked in P2 and P6 |
| P0-02-D04 | P0-02 | D07 and P4 require the target's original prices and applicable existing economy behavior. | Parsed shop data shows 20 target-only rows and changed integer price fields in 28 of 473 shared rows. Copying prior catalog values would lose target behavior. Actual transaction outcomes are untested. | Preserve all original prices, items and economy mechanics of the target release. Confirm transaction behavior at the corresponding roadmap gate. | APPROVED / P4 validation pending |

### P0-03 findings — 2026-12-06 CET

The owner explicitly accepted P0-02 and approved both P0-03 dispositions on 2026-12-06. See DECISIONS.md and ROADMAP.md for the binding qualification criteria.

| ID | Task | Requirement and expected result | Observed evidence and impact | Proposed disposition | Status |
| --- | --- | --- | --- | --- | --- |
| P0-03-D01 | P0-03 | D14 and the P0-01 disposition exclude gameplay cheats. The test loader setup must preserve vanilla gameplay. | The pinned UE4SS v4.0.0 developer archive enables `CheatManagerEnablerMod`, `ConsoleCommandsMod` and `ConsoleEnablerMod` in `ue4ss/Mods/mods.txt` by default. Using the stock setup would violate the loader test boundary. | Evaluate the official loader alone in a separate copy with optional mods absent or disabled. Keep those mods out of all VoidRelay artifacts. Qualify the exact loader and lifecycle through the owner test gate. | RESOLVED / minimal test installation inspected |
| P0-03-D02 | P0-03 | P0-03 requires a clean reproducible native build. | Visual Studio is installed locally without the required x64 C++ workload. `vswhere -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64` returned no install and `vcvars64.bat` was absent. The offline file identity check is complete. | Use the repository's enabled GitHub Actions with an explicit Windows C++ toolchain for the native artifact. Record the runner and compiler versions, build output and owner test instructions. | RESOLVED / hosted native build passed |

| P0-03-D03 | P0-03 | Review the candidate ABI before adopting any upstream code. | The official source SDK build references an inaccessible UEPseudo submodule. The v4.0.0 loader also adds a nonvirtual address-keyed callback dispatcher alongside legacy virtual dispatch. | Restrict the original bootstrap to the audited, exact v4.0.0 runtime and its minimal lifecycle callbacks. Import no Multivoid implementation. Qualify startup and shutdown by owner test. | RESOLVED / pinned bootstrap lifecycle verified |

| P0-03-D04 | P0-03 | Required loader initialization and shutdown must succeed with optional console features excluded. | UE4SS logged two candidates for the optional ConsoleManagerSingleton signature, then logged successful scanning, event-loop start and event-loop end. The pinned source excludes this optional scan from fatal error accounting. The bootstrap logged Unreal readiness and deinitialization. | Record the diagnostic with the console-disabled qualification boundary. No fix is needed for the approved configuration. | RESOLVED / optional warning, required lifecycle passed |

### P0-04 finding — 2026-12-06 CET

| ID | Task | Requirement and expected result | Observed evidence and impact | Proposed disposition | Status |
| --- | --- | --- | --- | --- | --- |
| P0-04-D01 | P0-04 | ROADMAP.md requires a reproducible vanilla performance baseline alongside the save checks. | Owner reported successful load/save/reload and exit. The working save changed and the verified backup remained intact. Searches of the fixture and relevant local output folders found no session CSV or frame-time trace. The fixture log contains no measurements. FPS, process CPU and RAM are outstanding, so P0 and P1 cannot advance. | Retain the completed save test. Use an existing capture if available, or record only the pending performance measurements using the documented stationary-scene protocol. | RESOLVED / authorized baseline recorded |

| P0-04-D02 | P0-04 | Capture frame-rate evidence for the vanilla baseline. | Optional PresentMon ETW probe returned access denied before launch. The existing in-game FPS readout and D3D11 overlay both supplied the three planned readings during the same process-sampling interval. | Use the pre-planned spot-measurement route. Continuous frame-time data remains untested. | RESOLVED / three FPS readings recorded |
| P0-04-D03 | P0-04 | The disposable vanilla save fixture must support the baseline. | The pre-existing 96-byte Autosave entry was labeled unknown in vanilla. Its earlier hash matched the source backup. The Main slot loaded and supported the measurement. | Preserve the Autosave evidence and carry the recovery question into P6. The qualified P0 fixture is the Main slot. | RESOLVED for P0 / Autosave not qualified |

## README update requests

Only the owner through the planning chat edits README.md. Record proposed changes, verified progress, installation or hosting details, supported versions, limitations and links here for owner publication in English, German and Russian.

The owner-only README currently describes initial project setup and 0% verified progress. P0 is accepted and verified progress is now 5%. Owner update requested for the phase and percentage in English, German and Russian. A playable multiplayer build is still unverified.
