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
