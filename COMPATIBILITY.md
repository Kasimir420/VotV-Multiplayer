# Compatibility

## Game version
0.10.0_2 is the sole initial target. The [P0-02 static inventory](docs/P0-02-TARGET-INVENTORY.md) records the local executable and pak identities, observed package changes, and per-system adapter requirements. The official download matches the inventoried launcher, shipping executable and base pak. The owner confirmed vanilla startup and a new-world load. The Windows-x64 P0-03 bootstrap has verified startup and process-exit teardown with the minimal pinned UE4SS v4.0.0 configuration. Multiplayer behavior remains untested. Identify the supported loader and exact dependency versions during P0.

## Upstream
[Multivoid by VOTV-MP](https://github.com/VOTV-MP/Multivoid) is the planned initial foundation. Exact revision, licenses, compatible subsystems and porting effort must be verified and documented before reuse. Preserve required copyright and license notices. No upstream ownership or endorsement claimed.

## Community mods
| Candidate | Priority | Verified version | Status |
| --- | --- | --- | --- |
| Clean vanilla | Critical | 0.10.0_2 target | Not tested |
| People Multipack | Very high | TBD | Not tested |
| VoidSecurity | High | TBD | Not tested |
| Popular community mods | High | TBD | Not tested |
| Other integrations | As appropriate | TBD | Not tested |

Generic support is preferred. Add dedicated integrations where generic synchronization is insufficient, never change another mod's intended mechanics without approval. Record exact mod version, game version, build, scenarios and observed outcomes. Distinguish successful startup, coexistence and verified synchronized functionality. Report mismatches clearly; no untested compatibility promises.
