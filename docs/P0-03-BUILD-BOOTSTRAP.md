# P0-03 — Build and bootstrap

## Offline build verification

`tools/Test-VoidRelayGameBuild.ps1` checks the shipping executable and base pak against the SHA-256 values established from the official 0.10.0_2 distribution in [P0-02](P0-02-TARGET-INVENTORY.md). It reads files and writes a result to the terminal. It does not start the game, load a DLL or inspect personal saves. It verifies base bytes only, including when a separate loader has been installed beside them.

```powershell
pwsh -NoLogo -NoProfile -File tools/Test-VoidRelayGameBuild.ps1 -GameRoot '<WindowsNoEditor directory>'
```

On 2026-12-06, all four checks passed on Windows 11 Pro x64 from the P0-02 acceptance commit `9e90c49ad37c9db4d747582aaadc2f88f8358b01` plus this change. No game or host/client process was started by these checks.

| Input | Expected exit | Observed |
| --- | ---: | --- |
| Separately extracted official itch.io upload 20450350 | 0 | PASS. Both SHA-256 values matched. |
| Local, previously fingerprinted 0.9.0n | 1 | PASS. Rejected at the shipping executable and named the required 0.10.0_2 version. |
| Empty temporary directory | 2 | PASS. Identified the missing shipping executable. |
| Official shipping executable copied to a temporary fixture with a synthetic wrong pak | 1 | PASS. Rejected at the base pak. |

## Loader and toolchain findings

- Candidate for evaluation: [UE4SS v4.0.0](https://github.com/UE4SS-RE/RE-UE4SS/releases/tag/v4.0.0), source commit `30afe5fff94a94c2313e220b2002059a080da9a0`. The downloaded developer archive SHA-256 matched the publisher asset digest `02401c207b8fecfa0f38e8bf4df1d83ee87d7e190af2f02ca5d4bc7cd7c2ef8c`. Official [C++ mod installation](https://docs.ue4ss.com/guides/installing-a-c%2B%2B-mod.html) describes a mod folder containing `dlls/main.dll` and an enable marker. The reviewed source still resolves `start_mod` and `uninstall_mod`. It also performs event-dispatch calls outside the legacy virtual dispatch, so the pinned Multivoid loader shim requires an ABI review before adopting it for this candidate.
- The developer archive's `ue4ss/Mods/mods.txt` enables `CheatManagerEnablerMod`, `ConsoleCommandsMod` and `ConsoleEnablerMod`. The candidate archive was inspected outside the repo. No loader files or optional mods were installed or copied into VoidRelay. Evaluate only the necessary loader files in a separate test copy with optional mods disabled or absent, pending disposition.
- `vswhere` identifies Visual Studio Community but no installed x64 VC tools. The expected `vcvars64.bat` is absent, and no C++ compiler was found on PATH. The repository has GitHub Actions enabled. A clean hosted native build is a proposed route, not a build result.

The offline identity check is the first P0-03 deliverable. Runtime rejection, native build, logs, install/removal and loader startup/shutdown are pending. Once there is a tested build artifact, the owner runs the documented game checks. No bootstrap test build has been published.

## ABI source audit and implementation boundary

The owner approved this path on 2026-12-06. The full official SDK source build depends on the inaccessible `RE-UE4SS/UEPseudo` submodule. The reviewed public source and official release binary are sufficient to evaluate the compiled loader boundary for this bootstrap. No Multivoid implementation is imported.

- [CppMod.cpp at the v4.0.0 commit](https://github.com/UE4SS-RE/RE-UE4SS/blob/30afe5fff94a94c2313e220b2002059a080da9a0/UE4SS/src/Mod/CppMod.cpp) resolves two C exports and considers a null start result a refusal. Explicit uninstall calls the mod export. It does not delete the returned object directly.
- [CppUserModBase.hpp](https://github.com/UE4SS-RE/RE-UE4SS/blob/30afe5fff94a94c2313e220b2002059a080da9a0/UE4SS/include/Mod/CppUserModBase.hpp) declares 15 legacy void virtuals and a virtual destructor. The bootstrap callback table targets only this Windows-x64 layout. The Unreal-ready callback is slot 2, after the destructor and update. Other slots remain inert.
- The additional nonvirtual dispatcher in [CppUserModBase.cpp](https://github.com/UE4SS-RE/RE-UE4SS/blob/30afe5fff94a94c2313e220b2002059a080da9a0/UE4SS/src/Mod/CppUserModBase.cpp) uses the object address as a map key. The audited loader call sites do not access the returned object's fields on this path. VoidRelay registers no dispatcher callbacks, GUI tabs, hooks or inputs. This is a source review for a minimal object, with loader integration still requiring the owner test.
- The bootstrap checks the exact shipping UE4SS.dll binary before returning that object. The loader package is supplied separately from its official archive. The artifact includes only original VoidRelay binaries, instructions and minimal settings.
- Loader shutdown is a separate check. An explicit `uninstall_mod` call is logged separately from process exit. The shim uses a minimal detach marker on normal process teardown, without assuming that UE4SS invokes its explicit uninstall path on game exit.

## Native build and artifact evidence — 2026-12-06

- Source commit `55cb2eccd701f1873fdbad9ed88a70a6771addec`. [GitHub Actions run 47609294149](https://github.com/Kasimir420/VotV-Multiplayer/actions/runs/47609294149) passed on `windows-2022` with Visual Studio 2022 and MSVC `19.44.35230.0`. Reproduce the hosted sequence with `cmake -S . -B build -G "Visual Studio 17 2022" -A x64`, `cmake --build build --config Release` and `ctest --test-dir build -C Release --output-on-failure --verbose`.
- CTest `bootstrap_offline` passed (1/1). It verified a known SHA-256 vector and unreadable file handling, loaded the actual DLL into a standalone test harness, checked the exported lifecycle functions, and verified the controlled refusal and log from that non-game host. The offline PowerShell check also rejects the fingerprinted 0.9.0n install. No incompatible-game process or actual UE4SS lifecycle was exercised by CI.
- [Actions artifact 15970222390](https://github.com/Kasimir420/VotV-Multiplayer/actions/runs/47609294149/artifacts/15970222390) contains `VoidRelay-P0-03-windows-x64-55cb2eccd701.zip` and its checksum. Re-downloaded and independently verified inner ZIP SHA-256 `c763e6c3a709c0359f6e47457c0f78544e3dc805d14f38bfaffbd351713316b5`. Installed `main.dll` SHA-256 `14cb32ec8c48db0a8b1853d962d30f0fb8f6209d1a63c2d66fe6fe16330e8982`.
- Prepared a fresh local test installation from the official archive. The offline preflight confirmed the base EXE and pak bytes. The local loader file list consists of the verified official `dwmapi.dll` and `UE4SS.dll`, the loader license, minimal settings, and VoidRelay's `main.dll` and enable marker. The loader's consoles and hot reload are disabled. The downloadable artifact excludes the game and the loader binaries. No optional mods are present in the local test installation. The existing installations and saves were not modified.
- [Owner test instructions](P0-03-OWNER-TEST.md) cover verification, installation, logs and removal. The dedicated local launcher prepares an unused isolated user directory. The agent did not run it. Initialization, Unreal readiness, deinitialization and vanilla behavior on the target remain NOT TESTED until the owner reports results. P0-04 remains pending P0-03 acceptance.

## Owner runtime qualification — 2026-12-06

The owner reported a successful manual run on the separate test installation. The tested bootstrap identifies itself as `55cb2eccd701f1873fdbad9ed88a70a6771addec` in the session log. No game process was started, stopped or operated during log review.

| Check | Evidence | Result |
| --- | --- | --- |
| Native build, artifact and refusal | Actions run 47609294149 and the independently checked ZIP digest above. CTest refusal from a native non-game host. Offline preflight rejects the actual 0.9.0n install and a wrong pak fixture. | PASS for the build and refusal evidence in scope. No incompatible-game runtime session was involved. |
| Target initialization | Bootstrap log records `start_request`, `checking_base_pak_sha256`, then `initialized game=0.10.0_2 loader=4.0.0` at 05:49:26 UTC. | PASS |
| Unreal readiness and play | Bootstrap emits `unreal_ready` at 05:49:27 UTC. UE4SS identifies Shipping Unreal 4.27, completes its required scan and starts its event loop. Owner reports the game started and ran normally. | PASS |
| Clean teardown | UE4SS ends its event loop at 05:52:56 UTC (06:52:56 CET). Bootstrap appends `deinitialized reason=process_exit`. The isolated profile had no crash dump or crash-context file during the review. | PASS for process-exit deinitialization. No separate `uninstall_mod` callback was observed in this run. |
| Loader diagnostics | One optional `ConsoleManagerSingleton` scan warned about two candidates. The [pinned scanner](https://github.com/UE4SS-RE/RE-UE4SS/blob/30afe5fff94a94c2313e220b2002059a080da9a0/deps/first/patternsleuth_bind/src/lib.rs) marks the signature optional and excludes failures for optional signatures from the error collection. The same run reports scan success and clean event-loop exit. Two callback garbage-collection notices were followed by normal loop exit. | Non-blocking diagnostics for the approved configuration with console features disabled. No additional fatal error, bootstrap refusal, exception or crash was observed. |
| Installation, removal and scope | The retained allowlist and settings show only VoidRelay in the loader's Mods directory, with console and hot reload disabled. Installation and removal are covered by the [handoff](P0-03-OWNER-TEST.md). The artifact and test setup are separate from personal installations and saves. | PASS for documented installation/removal and prescribed setup. No gameplay or optional mods were shipped. |

P0-03 passed for the pinned bootstrap and the minimum UE4SS v4.0.0 configuration. The optional scan warning is recorded without extending qualification to console-dependent features. P0-04 follows.
