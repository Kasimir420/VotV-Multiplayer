# P0-04 — Vanilla baseline and disposable save fixture

Status: accepted on 2026-12-06. See the owner result and authorized performance capture below.

## Verified preparation — 2026-12-06

- Build: official vanilla Voices of the Void 0.10.0_2, itch.io upload 20450350 as verified in [P0-02](P0-02-TARGET-INVENTORY.md). Use the existing separately extracted vanilla game files, with no UE4SS or VoidRelay in that copy.
- Source: the owner's isolated P0-02 `VoidRelayP002` world. With the game closed, copied the entire disposable `Saved/SaveGames` tree, including its isolated profile data, to a local backup. Copied the verified backup to a separate working profile for P0-04. All eight file SHA-256 values matched in source, backup and working copy, with the source manifest checked before and after the copy. The local backup manifest SHA-256 is `3e8dab42ac8ef69b3bea920c9dffcc5188b8b26dbc4f65d511b1c1205dfecde2`. No save files or private paths are published.
- The owner-only launcher points to the verified vanilla executable and the working profile. It was inspected as text and was not executed. The agent ran no game test. The later owner test outcome is recorded below.
- The read-only [sampler](../tools/Measure-VoidRelayBaseline.ps1) was smoke-tested against the active PowerShell process with `-Seconds 2 -DelaySeconds 0`. It produced two ordered CPU/RAM samples with a nonzero working set and refused to overwrite the existing CSV. This verifies the sampler only.
- Reference machine: Windows 11 Pro x64 10.0.26300, Ryzen 7 5800X (16 logical CPUs), Radeon RX 6600 with reported driver version 32.0.21045.29003. Record the actual runtime settings and sampling conditions with the results.

## Owner test procedure

1. Close any existing VotV session yourself when ready. Run `start-vanilla-baseline.bat` from the local P0-04 fixture folder. Open the copied `VoidRelayP002` world. Record whether it loads and whether the inventory and visible world state look as expected. Keep the local backup untouched. Save once using the normal game flow, reload the working copy and record the result.
2. For a reproducible idle measurement, choose a stationary view in that disposable world and describe the location or view. Record mode, resolution, renderer if known, frame cap/VSync and graphics preset. After the world stabilizes, select the VotV process from the verified vanilla folder in PowerShell, then run the sampler from the fixture folder. The 10-second delay gives you time to return focus to the game. Keep the same view for the approximately 60-second sample.

   ```powershell
   Get-Process -Name VotV-Win64-Shipping | Select-Object Id, Path
   .\Measure-VoidRelayBaseline.ps1 -ProcessId 12345 -OutputPath .\vanilla-baseline.csv
   ```

   Replace `12345` with the listed PID of the vanilla copy. The sampler reads process CPU time and working set. Its CPU percent is normalized across logical processors. No process is started, stopped or sent input by the script.
3. For FPS, use an already available read-only frame-rate display such as the Windows Game Bar Performance widget if FPS is available for this game. Record the tool and three FPS readings around 15, 30 and 45 seconds into the same stationary scene, or provide a capture covering the interval if your existing tool supports it. If no reading is available, mark FPS as NOT TESTED and report the limitation. This is a measurement protocol, with no pass/fail performance threshold.
4. Send the recorded settings, FPS readings, CPU/RAM CSV or aggregate values, and the result of loading and reloading the disposable copy. Note any test failure or unexpected game behavior. Keep the backup and personal game data out of the report.

## Owner runtime evidence — 2026-12-06

The owner reports that the restored vanilla `VoidRelayP002` world loaded, saved, reloaded and exited normally. This is the runtime result for the disposable working copy.

| Check | Observation | Result |
| --- | --- | --- |
| Official vanilla identity | Re-ran the offline SHA-256 preflight on the separate vanilla installation. Shipping executable and base pak matched 0.10.0_2. The UE4SS proxy file was absent. | PASS |
| Backup integrity | The backup manifest SHA-256 still matches the pre-test digest above. All eight backup files match their recorded SHA-256 values. | PASS |
| Restored world load, save and reload | Owner reports all three succeeded. In the working copy, `data10.sav`, `main.sav` and `main.png` differ from the matching backup files. `main.sav` is 805,574 bytes and was updated at 06:02:54 UTC. These writes corroborate a save to the isolated profile. File changes alone do not prove reload. | PASS, using owner evidence for gameplay and read-only hash evidence for disk changes. |
| Shutdown and errors | Owner reports a normal exit. The isolated `Saved/Logs` directory contains only an empty `cef3.log`, and the tested profile contains no crash dump, WER report or crash-context file. The logs supply no independent gameplay or shutdown confirmation. | PASS on owner report. No crash evidence found in the inspected profile. |
| Vanilla FPS, CPU and RAM | No session measurement CSV, frame-time trace or other matching performance capture was found in the fixture, relevant game test folders or checked local output locations. The two-row PowerShell smoke test was unrelated to the game. | NOT TESTED / measurement outstanding. |

The save checks passed in the owner run. The separate authorized measurement below closes the remaining performance requirement.

## Authorized performance capture — 2026-12-06

The owner authorized one agent-operated launch, control and shutdown for this isolated P0-04 test. The official 0.10.0_2 vanilla executable was launched with the existing isolated P0-04 working profile and checked to have no loader proxy. The saved world `VoidRelayP002`, Infinite mode, normal difficulty, day 1, Main slot, loaded successfully. The view stayed stationary at the outdoor saved position beside a wooden post, looking across the dark path. No inputs were sent during sampling. The 1920 × 1080 borderless configuration reported D3D11, 100% render scale, VSync off and no limit in the saved Unreal settings field. The latter does not establish whether other game or driver limits were active.

| Metric | Measurement |
| --- | --- |
| Sampling interval | 60 process samples, 60.724 seconds elapsed, around 07:10:14–07:11:15 CET. |
| Process CPU share, normalized to 16 logical processors | Mean 18.93%, minimum 16.33%, maximum 22.87%. |
| Process RAM, resident working set | Mean 4,388.04 MiB, minimum 4,366.73 MiB, maximum 4,440.25 MiB. |
| FPS | 60.0 at each of three screenshot readings near 15, 30 and 45 seconds. The game's displayed FPS and the pre-existing D3D11 overlay agreed. This is a stationary-scene spot baseline. No frame percentile or continuous frame-time figure is available. |

Process data was recorded by the existing [PowerShell sampler](../tools/Measure-VoidRelayBaseline.ps1). The local CSV SHA-256 is `88a839459d2dbf842536aa5417e1c2e49212ff52cf5729a7007c51024ee0daac`. It was parsed with the German decimal locale used by the sampler host. The optional portable [PresentMon v2.6.1](https://github.com/GameTechDev/PresentMon/releases/tag/v2.6.1) ETW probe failed with access denied before game launch. No elevation, permission change, instrumentation install or new project dependency was used. The existing FPS display supplied the planned point measurements.

The pre-existing Autosave menu entry showed unrecognized metadata, a default timestamp and 96 bytes. Its file hash was unchanged from the original disposable backup in the preceding check. The Main entry loaded normally and is the slot qualified by this task. Autosave recovery remains outside this run and will be covered when P6 addresses it. The game was closed using its normal menu after the measurement and the launched PID was verified gone. The backup hashes matched again.

**P0-04 PASS.** The measured vanilla baseline, owner-verified save/reload and checked backup meet the task gate. **P0 PASS.** P0-01 provenance and license review, P0-02 official game identity, P0-03 native artifact and exercised bootstrap lifecycle, and this vanilla baseline satisfy the Foundation gate. No proprietary assets, third-party binaries, save files, or private logs were added to the repository. Verified stable-release progress is 5% and P1-01 is next.
