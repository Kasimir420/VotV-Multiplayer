# P0-04 — Vanilla baseline and disposable save fixture

Status: vanilla save/load and backup checks passed. Performance measurement outstanding.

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

**P0-04 remains open.** The load/save/reload test and backup integrity check passed. The roadmap still requires a reproducible vanilla performance baseline. Only the performance capture is outstanding, so the owner does not need to repeat the save/reload test. Phase 0 and P1 remain gated.
