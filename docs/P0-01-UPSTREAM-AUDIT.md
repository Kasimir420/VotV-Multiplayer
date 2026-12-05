# P0-01 — Multivoid upstream audit

## Provenance and scope

- VoidRelay starting commit: `c241827fd30303d6a59895f24fbc0d39b76fcf28`.
- Reviewed [Multivoid source revision](https://github.com/VOTV-MP/Multivoid/tree/d80b31f5c0e8340ad24500ff5a11896a0bfafa29): `d80b31f5c0e8340ad24500ff5a11896a0bfafa29` (`main` when fetched on 2026-12-05). This is the audit pin. The upstream checkout is separate from VoidRelay.
- Upstream build identity in `src/votv-coop/CMakeLists.txt` and `include/coop/net/protocol.h`: game `0.9.0n`, protocol/build `347`. The catalog `include/ue_wrap/facts/game_builds.inc` only identifies `0.9.0n`, and the only checked-in fingerprint table is `fingerprints_0.9.0n.inc`.
- Reviewed source entry points, build manifests, nested dependency pins, packaging inputs, license notices and source boundaries. Results are static. The target game, compiled mod and actual sessions remain untested.

## Reuse decisions

Paths in this table are relative to the upstream `src/votv-coop/` directory, unless stated otherwise.

| Area and evidence | Decision for VoidRelay |
| --- | --- |
| `src/coop/net/session.cpp`, `include/coop/net/protocol.h`, `src/coop/session/session_join.cpp` and `player_handshake_version.cpp` | Candidate for conditional reuse. Keep the existing connection model, transport and session lifecycle where verified. Review protocol identities, endpoints and the host-inclusive player limit before adopting a build. Session arrays and some wire records are sized by the upstream limit. Connecting to upstream-operated services requires a separate integration decision. |
| `src/coop/session/world_ready_answer.cpp` and `src/coop/props/prop_snapshot.cpp` | Candidate for conditional reuse. The host gates joining peers while it sends world state. Preserve the snapshot and readiness design if the target-version inventory shows the underlying state can be captured safely. |
| `src/loader/cppmod_entry.cpp`, `src/bootstrap/`, `src/ue_wrap/`, `src/harness/compat_boot.cpp` | Loader layout and wrapper structure are candidates. Revalidate the loader, executable and pak identity, reflection, engine integration and function fingerprints against a legitimate `0.10.0_2` install. The `0.9.0n` profile and observations are prior-version evidence only. |
| `src/coop/player/`, `props/`, `desk/`, `items/order_sync.cpp`, `world/`, `save/` and corresponding `ue_wrap` adapters | Review per subsystem. Preserve independently verified authority, outcomes and applicable economy behavior. Defer game-facing actions, item and vehicle semantics, save layouts, sleep, devices and events to target evidence and their roadmap gates. Hold the adapted garden-hose files pending the provenance decision. |
| `src/ui/`, `src/coop/permissions/`, `src/coop/cheats/`, `sources.cmake`, `src/harness/` | Candidate UI, permissions and test scaffolding. Exclude gameplay-cheat features from the port. Upstream test scaffolding and prior results provide test-design inputs. |
| Root `assets/paks/`, `assets/branding/`, `assets/fonts/FSEX300.ttf` under the mod, and root `.github/ci/package.ps1` | Exclude the starter-skin pak and previews, upstream game-derived branding, and the game-extracted font copy. Packaging currently stages the pak and previews by default and requires a pak for the release lane. Treat a VoidRelay-specific packaging path as future work under the approved gates. |
| Root `server/`, `.github/workflows/`, and `reference/` | Retain server and CI as reference until a roadmap task needs them. The master and signaling binaries are separate infrastructure. Upstream reusable workflows reference Multivoid `@main` and should not be inherited as moving inputs. Read-only reference trees are outside the import boundary. |

No upstream code, asset, submodule, build output or third-party dependency is imported by this audit.

## Dependency and notice inventory

[Multivoid's MIT license](https://github.com/VOTV-MP/Multivoid/blob/d80b31f5c0e8340ad24500ff5a11896a0bfafa29/LICENSE) identifies pelmentor and Multivoid contributors. Retain its complete text and copyright in any source or binary distribution containing applicable Multivoid material. Keep file-level attributions and the applicable original license texts, notices, attribution requirements and credits with imported code and packaging. The pinned [upstream third-party notices](https://github.com/VOTV-MP/Multivoid/blob/d80b31f5c0e8340ad24500ff5a11896a0bfafa29/THIRD-PARTY-NOTICES.md) are the starting index. Before importing or distributing a component, reconcile its pinned source with that index and reconcile the notices with the actual artifacts.

| Component | Pinned input | License and scope |
| --- | --- | --- |
| MinHook | `05c06c5bbca226b72ffb40fc0caaef33bcaf6f74` | BSD-2-Clause, including separate HDE notices |
| GameNetworkingSockets | `fa489fd2cb0fc86ef2503e330935d3eb03a6a064` | BSD-3-Clause, static transport. Includes curve25519-donna (public domain or MIT) and ed25519-donna (public-domain notice) as described in upstream notices |
| Abseil, WebRTC, picojson | Nested GNS gitlinks `c2435f8342c2d0ed8101cb43adfd605fdc52dca2`, `30a3e787948dd6cdd541773101d664b85eb332a6`, `111c9be5188f7350c2eac9ddaedd8cca3d7bf394` respectively | Abseil Apache-2.0, WebRTC BSD-style with additional rights material, picojson BSD-2-Clause. Abseil and WebRTC are inputs to the ICE build. GNS uses picojson for its certificate tool |
| Dear ImGui | `01380c579715e62fb9a8d6ec0502c4ea83bfde6e` | MIT, overlay |
| Opus | `ddbe48383984d56acd9e1ab6a090c54ca6b735a6` | BSD-3-Clause, audio codec. Retain the supplied COPYING and applicable patent notices |
| Vulkan-Headers | `c46850864f4661461b0f6cb9922c058ffea4915e` | Apache-2.0 OR MIT, build headers |
| FreeType, miniaudio, miniz | Vendored `2.13.3`, `0.11.22`, `3.0.2` respectively | FTL (selected by upstream, including credit), public domain or MIT-0, MIT respectively. Preserve notices for the chosen files. Review any retained optional FreeType sources separately |
| Protocol Buffers, OpenSSL, nlohmann/json | vcpkg baseline `9b965a116838c6cdcd36bca60d1b81b030c8ab8d`. Protobuf override `3.21.12` (highest recorded port revision 4 at that baseline). OpenSSL `3.6.2#0`, nlohmann/json `3.12.0#2` at baseline | BSD-3-Clause, Apache-2.0, MIT respectively. The manifest declares OpenSSL and upstream notices list it as linked. The primary GNS crypto selection is BCrypt plus the reference 25519 implementations. Resolved dependency and emitted-library evidence are pending P0-03 |
| Embedded fonts | Exact files at the audit pin under `src/votv-coop/assets/fonts/` | Roboto Apache-2.0, JetBrains Mono and Cascadia Code OFL-1.1, Twemoji subset with CC-BY-4.0 graphics and Apache-2.0 font build/code. The Fixedsys Excelsior notice expressly identifies the shipped copy as game-extracted. Exclude that copy |
| Adapted or ported material | RE-UE4SS `7f7cc36f8cdc082566cd676acc26975a22a41aaa`, LuckPerms `25f223317a9ec2b6e73369126b630eca07d79506`, UAssetAPI fork `0b4d2cff87bd391d56e9a208e35c92d77238bacb`; Watchers of the Void original revision unresolved | MIT per upstream notices. Retain each applicable notice and per-site attribution. For Watchers, [Multivoid PR #91](https://github.com/VOTV-MP/Multivoid/pull/91) identifies contribution head `9fee0ae33531840be4603d026810bbb920be4f5e` and merge `ee381b6270b80c863627363ba26cfc687cef9315`; these establish the contribution's identity. The notice leaves the original source revision unrecorded |
| Loader, platform and CI | UE4SS or unreal-shimloader loading model, Windows x64 SDK, MSVC with MASM, CMake 3.20+, vcpkg, GitHub Actions | Loader selected and pinned during P0-03. No direct UE4SS imports are expected from upstream build design. Keep separate license and provenance evidence if a loader or other external tool is bundled |

The Rust server's `Cargo.toml` declares Rust 1.80 and `Cargo.lock` pins the dependency graph. Its direct dependencies and registry license expressions at their locked versions are below. The registry metadata check covered all locked registry packages, including platform targets and build-time crates. It did not inspect packaged license files or establish which artifacts actually ship. In particular, retain both applicable ring terms, check `unicode-ident`'s Unicode-3.0 term, and verify transitive licenses and notices against the intended build before any distribution.

| Direct dependency | Locked version | Registry expression |
| --- | --- | --- |
| base64 | 0.22.1 | MIT OR Apache-2.0 |
| getrandom | 0.2.17 | MIT OR Apache-2.0 |
| hmac | 0.12.1 | MIT OR Apache-2.0 |
| ring | 0.17.14 | Apache-2.0 AND ISC |
| rustls-pemfile | 2.2.0 | Apache-2.0 OR ISC OR MIT |
| serde | 1.0.228 | MIT OR Apache-2.0 |
| serde_json | 1.0.150 | MIT OR Apache-2.0 |
| sha1 | 0.10.7 | MIT OR Apache-2.0 |
| socket2 | 0.6.5 | MIT OR Apache-2.0 |
| tokio | 1.52.3 | MIT |
| tokio-rustls | 0.26.4 | MIT OR Apache-2.0 |

### Rust transitive registry inventory

Version pins and registry checksums are from Multivoid's pinned [Cargo.lock](https://github.com/VOTV-MP/Multivoid/blob/d80b31f5c0e8340ad24500ff5a11896a0bfafa29/server/Cargo.lock). Below are the remaining locked crates, grouped by the license expression returned for each version.

| Registry expression | Transitive crates and versions |
| --- | --- |
| MIT OR Apache-2.0 | block-buffer 0.10.4, cc 1.3.0, cfg-if 1.0.4, cpufeatures 0.2.17, crypto-common 0.1.7, digest 0.10.7, errno 0.3.14, find-msvc-tools 0.1.9, libc 0.2.186, log 0.4.33, once_cell 1.21.4, proc-macro2 1.0.106, quote 1.0.46, rustls-pki-types 1.15.0, serde_core 1.0.228, serde_derive 1.0.228, shlex 2.0.1, signal-hook-registry 1.4.8, syn 2.0.119, tokio-macros 2.7.0, typenum 1.20.1, windows-link 0.2.1, windows-sys 0.52.0 and 0.61.2, windows-targets 0.52.6, windows_aarch64_gnullvm 0.52.6, windows_aarch64_msvc 0.52.6, windows_i686_gnu 0.52.6, windows_i686_gnullvm 0.52.6, windows_i686_msvc 0.52.6, windows_x86_64_gnu 0.52.6, windows_x86_64_gnullvm 0.52.6, windows_x86_64_msvc 0.52.6 |
| Apache-2.0 OR MIT | pin-project-lite 0.2.17, zeroize 1.9.0 |
| MIT/Apache-2.0 | version_check 0.9.5 |
| MIT | bytes 1.12.1, generic-array 0.14.7, itoa 1.0.18, mio 1.2.2, zmij 1.0.23 |
| ISC | rustls-webpki 0.103.15, untrusted 0.9.0 |
| BSD-3-Clause | subtle 2.6.1 |
| Apache-2.0 OR ISC OR MIT | rustls 0.23.45 |
| Unlicense OR MIT | memchr 2.8.3 |
| (MIT OR Apache-2.0) AND Unicode-3.0 | unicode-ident 1.0.24 |
| Apache-2.0 WITH LLVM-exception OR Apache-2.0 OR MIT | wasi 0.11.1+wasi-snapshot-preview1 |

## Reproduction and observed results

Environment: Windows 11 Pro x64 (10.0.26300), Git 2.56.1, no game or mod process started, no host/client roles, source revisions above. Public source and metadata queries used Git, GitHub CLI and PowerShell.

| Check | Reproduction and expected result | Observed |
| --- | --- | --- |
| Upstream identity and object integrity | In the audit checkout, `git rev-parse HEAD`, `git status --porcelain` and `git fsck --no-dangling`. Expect the recorded pin, a clean checkout and no errors. | PASS. Exact commit matched, status was empty and fsck reported no errors. |
| Native dependency and asset inventory | At the pin, `git ls-files --stage`, `git ls-files assets`, inspect `.gitmodules`, `src/votv-coop/vcpkg.json`, `CMakeLists.txt`, `LICENSE` and `THIRD-PARTY-NOTICES.md`. Query the GNS Git tree recursively and vcpkg's `versions/baseline.json` and Protobuf version history at their recorded pins. Expect reproducible source identities and identifiable restrictions. | PASS for the manifest, dependency and exclusion evidence. The Watchers source revision remains open. Actual link inputs are NOT TESTED. |
| Target rule comparison | Open the game build table, `slot_count.h`, `sleep_rest.cpp` and `sources.cmake` and compare against decisions D02, D03, D09 and D14. | FAIL for direct reuse. Source shows a prior game version, 16 slots, host-only sleep configuration and compiled gameplay cheat sources. Adaptation is held for the relevant roadmap tasks. |
| Rust manifest and registry inventory | For each registry entry in `server/Cargo.lock`, query `https://crates.io/api/v1/crates/<name>/<version>` and read `version.license`. Expect version-specific registry license expressions. | PASS for the locked registry metadata. Artifacts and legal texts for a future server distribution are NOT TESTED. |
| VoidRelay publication scope | Review the staged path list, run `git diff --cached --check` and compare the staged README object against the parent. Expect English audit and project-status documents only, no staging errors and an identical README object. | See [PROGRESS.md](../PROGRESS.md) for the staging result. |
| Game/loader/build/session | Requires P0-02/P0-03 or later and a legitimate target installation. | NOT TESTED. No gameplay or compatibility result is inferred from this audit. |

On 2026-12-05 the owner approved all six dispositions in the [deviation register](../PROGRESS.md#deviations-mandatory-immediate-alarm). The exact revision and reuse boundary are documented, the source notices are pinned by reference, and the audit commit contains only documentation. Unresolved and excluded material stays outside VoidRelay. P0-01 passed. Next task: P0-02.
