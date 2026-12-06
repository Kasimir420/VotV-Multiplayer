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
2. From the extracted ZIP, run `pwsh -NoLogo -NoProfile -File Test-VoidRelayGameBuild.ps1 -GameRoot '<WindowsNoEditor directory>' -VerifyTitleInstall`. Require exit code 0. The option compares the DLL, menu script and both enable markers with the package and reports missing or stale files. Launch the test copy using its isolated `-UserDir` and `-SaveToUserDir`. Verify that the line is absent during the intro. In the main and settings screens, check the upper-left corner for one readable `VoidRelay v<version> | <status>` line matching `version.txt` and verify that vanilla labels and controls remain usable.
3. Enter a disposable world. Verify that the line is absent during gameplay and in the pause menu. Return to the title menu and check that exactly one matching line appears. Close the game normally.
4. Report the archive name, the displayed text, whether each screen passed and any warning beginning with `[VoidRelayMenu]` in `ue4ss/UE4SS.log`. The expected diagnostic on each new title instance is `[VoidRelayMenu] attached VoidRelay v…`. To remove the display, remove `ue4ss/Mods/VoidRelayMenu` from the closed test copy. To remove both mod components, also remove `ue4ss/Mods/VoidRelay`.

Visual and navigation checks are owner-operated unless the owner explicitly authorizes agent operation for that test.
