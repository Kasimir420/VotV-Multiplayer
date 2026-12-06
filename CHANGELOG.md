# Changelog

## Unreleased
- Established project scope, initial roadmap, architecture goals, acceptance and testing rules, compatibility priorities and progress register.
- Recorded the P0-01 Multivoid source pin, component reuse decisions, dependency and notice inventory, and static audit evidence.
- Closed P0-01 after owner approval of all six dispositions. Recorded the exclusions and the approved handling of version, player limit, sleep and cheat differences.
- Recorded the P0-02 local build fingerprints, package and Blueprint comparison, compatibility matrix, and pending decisions before clean target checks.
- Recorded owner approval of the four P0-02 dispositions, including separate official game files and disposable test saves.
- Verified the official 0.10.0_2 distribution and documented the owner-operated P0-02 test handoff.
- Accepted P0-02 with owner-reported vanilla observations and verified cooked inventory and save metadata. Recorded requirements for P2, P4 and P6.
- Added the read-only P0-03 target-build check and recorded four static results plus loader qualification findings.
- Built and verified the Windows-x64 P0-03 bootstrap artifact. The owner-operated game test and reviewed lifecycle logs passed for the minimal loader configuration.
- Prepared the P0-04 vanilla measurement procedure and verified a local backup and working copy of the isolated test world.
- Recorded the passing owner-operated P0-04 save/reload result and verified backup integrity. Completed the authorized vanilla FPS/CPU/RAM baseline and accepted P0-04 and Phase 0.
- Started P1-01 with the pinned upstream connection and host admission review.
- Added build-derived SemVer and a title-menu version line to the owner-approved early P7-01 scope. Visual qualification is pending.
- Restricted the version line to the title panel and added verification that both installed components match the downloaded package.
- Placed the version suffix beside the original game version with the same runtime typography and color, gated on completion of the title intro.
- Verified the early P7-01 title-version scope in the isolated 0.10.0_2 test installation, including two viewport sizes and the complete title-to-world-to-title flow.
- Resumed P1-01 with VoidRelay protocol identification, session identity and host-side admission checks.
- Added transactional guest seats, bounded reconnect with credential rotation, and direct/selected-lobby loopback coverage for the shared admission flow.
- Bound reconnect credentials to transport-authenticated peer identities and verified mutual TLS with pinned peers in a Windows loopback fixture.
- Integrated mutual Schannel TLS with native host admission, direct joins and lobby reconnects. Added a separately operated local lobby directory with bounded, expiring listings.
- Added an opt-in P1 title-menu companion, automatic disposable certificate pairing, and authenticated direct and selected-host lobby joins for private IPv4 testing.
- Added an opt-in Internet-direct test profile with distinct private bind and public destination addresses, optional source filtering and native lobby exclusion.
- No playable multiplayer release is claimed.
