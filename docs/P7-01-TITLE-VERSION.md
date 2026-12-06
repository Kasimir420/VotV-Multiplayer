# P7-01 early scope — title version

`VERSION` holds the project SemVer. The CMake build derives the on-screen line, native bootstrap log, `version.txt` and ZIP name from it. CI adds the first 12 hexadecimal characters of its source commit as `+g<revision>` and records the full SHA in the bootstrap log and Actions summary. Unidentified local builds use `+local`. Change `VERSION` when advancing the project stage or version.

| Version form | On-screen status |
| --- | --- |
| `0.1.0-dev.1` | Development Build |
| `0.1.0-alpha.1` | Alpha Build |
| `0.1.0-beta.1` | Beta Build |
| `0.1.0-rc.1` | Release Candidate |
| `0.1.0` | Stable |

Static inspection of the official target's `/Game/umg/interfaces/ui_menu` export found the vanilla `txt_version` inside `HorizontalBox_122`. The script waits for the `menu` level, the active title panel, the end of the `canvas_begin` fade and populated vanilla text. It appends a hit-test-invisible sibling that copies the original font and color, while leaving the original TextBlock intact. Both labels share the same horizontal layout, scaling and lifetime. The native bootstrap must accept the game's executable, base pak and loader and expose the matching build-specific entry point before the script can attach it. The package uses the already-qualified UE4SS v4.0.0 runtime. It includes no copied game assets.

## Owner test

1. Download the Windows x64 Actions artifact. Compare the inner ZIP's `Get-FileHash -Algorithm SHA256` output with its included `.sha256` sidecar, then extract the ZIP. Prepare a separate official 0.10.0_2 test copy with disposable saves and the minimal loader from [the bootstrap owner instructions](P0-03-OWNER-TEST.md). Install **both** `VoidRelay` and `VoidRelayMenu` from the ZIP into the test copy's `ue4ss/Mods`. If upgrading a disposable copy, replace both folders together while the game is closed.
2. From the extracted ZIP, run `pwsh -NoLogo -NoProfile -File Test-VoidRelayGameBuild.ps1 -GameRoot '<WindowsNoEditor directory>' -VerifyTitleInstall`. Require exit code 0. The option compares the DLL, menu script and both enable markers with the package and reports missing or stale files. Launch the test copy using its isolated `-UserDir` and `-SaveToUserDir`. Verify the suffix is absent during the intro. On the fully loaded title screen, check for one readable suffix beside the original game version, matching `version.txt`. Resize the viewport and check alignment again. Open and close settings to check the normal controls.
3. Enter a disposable world. Verify that the line is absent during gameplay and in the pause menu. Return to the title menu and check that exactly one matching line appears. Close the game normally.
4. Report the archive name, the displayed text, whether each screen passed and any warning beginning with `[VoidRelayMenu]` in `ue4ss/UE4SS.log`. The expected diagnostic on each new title instance is `[VoidRelayMenu] attached VoidRelay v…`. To remove the display, remove `ue4ss/Mods/VoidRelayMenu` from the closed test copy. To remove both mod components, also remove `ue4ss/Mods/VoidRelay`.

Visual and navigation checks are owner-operated unless the owner explicitly authorizes agent operation for that test.

## 2026-12-06 acceptance

The owner authorized agent operation for P7-01. Tested the [dev.4 artifact](https://github.com/Kasimir420/VotV-Multiplayer/actions/runs/47681598065/artifacts/16000808319) on Windows using official VotV 0.10.0_2 with verified UE4SS 4.0.0, a dedicated executable copy and a disposable `-UserDir`. The title showed `Alpha 0.10.0 | VoidRelay v0.1.0-dev.4+g9e0d22764f88 | Development Build`.

| Check | Observed result |
| --- | --- |
| 1. Package and version identity | PASS. ZIP SHA-256 matched the sidecar. The installed files matched the package, and the displayed version and status matched the preflight evidence, package metadata and native log. CTest passed all five stage cases. |
| 2. Original title version and style | PASS. `Alpha 0.10.0` remained intact. The suffix was adjacent on the same baseline with the original font, size and color. The script passed the live font and color structs to the sibling TextBlock. |
| 3. Layout and ordinary controls | PASS. The title row remained aligned and readable at 1600 × 900 and after maximizing to a 1920 × 1009 client viewport. Settings opened and Back worked. The vanilla dialog layered over the title background as designed. |
| 4. Intro and return fade | PASS. Opening credit screen and return-to-title fade observations showed no suffix. |
| 5. Loading screens | PASS. Initial loading, loading the test world and loading the title again all showed no suffix. |
| 6. Active world | PASS. The disposable Infinite-mode Main slot loaded and displayed the normal HUD without a VoidRelay version. |
| 7. Pause menu | PASS. The pause screen showed only the original game version. Its Menu control returned to the title. |
| 8. Return and clean exit | PASS. Exactly one suffix appeared after the return fade. UE4SS recorded one attachment per title instance, with no VoidRelay Lua errors in this run. Exit and Quit closed the process normally, and the bootstrap recorded `deinitialized reason=process_exit`. |
