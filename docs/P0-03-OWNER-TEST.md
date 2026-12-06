# P0-03 owner test — Windows x64 bootstrap

This bootstrap checks the official 0.10.0_2 base files and UE4SS v4.0.0, then records lifecycle events. It has no multiplayer or gameplay functionality. Only the owner runs the game.

## Verify and install

1. Download the Actions artifact and extract the outer download. Compare the SHA-256 of the inner `VoidRelay-P0-03-windows-x64-*.zip` with its corresponding `.sha256` file using `Get-FileHash -Algorithm SHA256`. Extract the inner ZIP. Keep the installation and the new disposable save profile separate from existing game data.
2. Use a fresh copy of the official target game. Run `pwsh -NoLogo -NoProfile -File Test-VoidRelayGameBuild.ps1 -GameRoot '<WindowsNoEditor directory>'` from the extracted artifact. Require an exit code of 0. Never install into an existing modded or personal installation.
3. Download the **shipping** `UE4SS_v4.0.0.zip` from the [official release](https://github.com/UE4SS-RE/RE-UE4SS/releases/tag/v4.0.0). Its SHA-256 is `251ad0d1381a241750e036f5918cbf2b5d7ec58ebc608cb2dd09d459d0c81e45`. Extract it to staging. Copy only `dwmapi.dll` to the test copy's `VotV/Binaries/Win64` and only `ue4ss/UE4SS.dll` and its `LICENSE` into that directory's `ue4ss` subdirectory. Do not copy the archive's Mods, settings, or other directories.
4. Save the following as `VotV/Binaries/Win64/ue4ss/UE4SS-settings.ini` in the test copy. Copy the artifact's `ue4ss/Mods/VoidRelay` folder into the test copy at the matching path under `VotV/Binaries/Win64`. The loader's Mods directory should contain only VoidRelay.

```ini
[General]
EnableHotReloadSystem = 0

[Debug]
ConsoleEnabled = 0
GuiConsoleEnabled = 0
GuiConsoleVisible = 0
```

## Owner-only game checks

1. Launch the test shipping executable from its `WindowsNoEditor` working directory with `-UserDir="<fresh absolute test directory>" -SaveToUserDir`. Verify that the new save tree is isolated before creating a world. The first launch can take extra time because the entire base pak is read for SHA-256.
2. Check that the menu appears and open a disposable world. Expect normal vanilla controls and behavior with no added menu, debug console, or optional mod. Check `ue4ss/Mods/VoidRelay/dlls/VoidRelay-bootstrap.log` for `initialized game=0.10.0_2 loader=4.0.0` and `unreal_ready`. If initialization is missing, provide the sanitized loader and bootstrap log lines.
3. Quit from the game menu. Expect a clean exit and one `deinitialized` entry for the session. `reason=process_exit` is the teardown marker if UE4SS did not call explicit uninstall, and `reason=loader_uninstall` records the actual callback. Report the observed reason.
4. A wrong game revision should produce a `rejected` entry and no `initialized` entry if UE4SS can load on that revision. Perform this optional check only with a separate disposable incompatible install. The certified Windows build also includes an automated native refusal check in a non-game process, and the offline preflight independently rejects 0.9.0n.
5. When the test process is closed, remove the test copy's exact `dwmapi.dll` file and `ue4ss` directory created above, or discard the separate test copy. Keep the personal installation and save profile out of these steps. Checks are owner-reported and no result is assumed.

Report the archive name or source revision, whether the menu and disposable world loaded, the `initialized`, `unreal_ready` and `deinitialized` lines you saw, and any unexpected change or error. Do not share personal saves or unredacted logs.
