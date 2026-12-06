# P7-01 early scope — title version

`VERSION` holds the project SemVer. The CMake build derives the on-screen line, native bootstrap log, `version.txt` and ZIP name from it. CI adds the first 12 hexadecimal characters of its source commit as `+g<revision>` and records the full SHA in the bootstrap log and Actions summary. Unidentified local builds use `+local`. Change `VERSION` when advancing the project stage or version.

| Version form | On-screen status |
| --- | --- |
| `0.1.0-dev.1` | Development Build |
| `0.1.0-alpha.1` | Alpha Build |
| `0.1.0-beta.1` | Beta Build |
| `0.1.0-rc.1` | Release Candidate |
| `0.1.0` | Stable |

Static inspection of the official target's `/Game/umg/interfaces/ui_menu` export found the root `CanvasPanel_0` and the Blueprint's checks of `GetCurrentLevelName` against `menu`. The shipped UE4SS Lua component checks that same level before adding one hit-test-invisible text block to the root canvas. The text belongs to that menu's widget tree lifetime. The native bootstrap must accept the game's executable, base pak and loader and expose the matching build-specific entry point before the script can attach it. The package uses the already-qualified UE4SS v4.0.0 runtime. It includes no copied game assets.

## Owner test

1. Download the Windows x64 Actions artifact. Compare the inner ZIP's `Get-FileHash -Algorithm SHA256` output with its included `.sha256` sidecar, then extract the ZIP. Prepare a separate official 0.10.0_2 test copy with disposable saves and the minimal loader from [the bootstrap owner instructions](P0-03-OWNER-TEST.md). Install **both** `VoidRelay` and `VoidRelayMenu` from the ZIP into the test copy's `ue4ss/Mods`. If upgrading a disposable copy, replace both folders together while the game is closed.
2. Launch the test copy using its isolated `-UserDir` and `-SaveToUserDir`. Check the upper-left corner for one `VoidRelay v<version> | <status>` line, and compare the version with `version.txt`. Check the main screen and a settings screen at your normal resolution. Verify that the line is readable, that it does not cover vanilla labels or controls, and that the ordinary controls still work.
3. Enter a disposable world. Verify that the line is absent during gameplay and in the pause menu. Return to the title menu and check that exactly one matching line appears. Close the game normally.
4. Report the archive name, the displayed text, whether each screen passed and any warning beginning with `[VoidRelayMenu]` in `ue4ss/UE4SS.log`. The expected diagnostic on each new title instance is `[VoidRelayMenu] attached VoidRelay v…`. To remove the display, remove `ue4ss/Mods/VoidRelayMenu` from the closed test copy. To remove both mod components, also remove `ue4ss/Mods/VoidRelay`.

The owner performs the visual and navigation checks. Their result is pending.
