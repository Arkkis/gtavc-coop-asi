# Vice City co-op (ASI plugin)

Co-op for the original Vice City 1.0 exe as an ASI plugin (`coopvc.asi`), beside other mods (Rainbomizer is the main target: the whole game co-op beside it, nothing Rainbomizer-specific). **Host** runs the real world, **guest** mirrors it and owns the car it drives.
**Read `core/AGENTS.md` first**: the shared core (`core/`, git submodule of `gta-coop-core`: the shared co-op files, the patch layer, every build, run and test tool, the zero-Rockstar-code rule, the coding style and good practice every change follows, architecture, invariants, the detail skills). This file holds only what is Vice City's own.

## Layout
| Path | What |
|---|---|
| `core/` | the shared core (git submodule; on this machine the working copy is a symlink to the sibling checkout `../gta-coop-core`, so uncommitted core work builds at once: `tools/core-dev.sh link` sets that up, `tools/core-dev.sh pin` records the core's HEAD before this repo is committed, after the core is) |
| `game.env` | this game's values for the core tools (plugin name, build and sandbox dirs, exe, Steam install, test spots) |
| `local.env` | this machine's paths, read after `game.env` (untracked): `EXE`, `STEAM`, `LOADER`, `PLUGIN_SDK` |
| `vc/` | the plugin's game directory: build detection, addresses (`addr/`), hooks, engine headers (`engine/`) |
| `shared/vc/` | the game's own part of the shared co-op files (`coop_game.h/.cpp`, `coop_<area>_game.cpp`, the test hooks `cooptest_game.cpp` with their rows in `cooptest_game.h`), each `.cpp` compiled on its own beside `core/shared/` (`cooptest*` in a test build only) |
| `tools/` | `scenarios.sh` (the scenarios only Vice City runs) and `missions/` (the suite keeps only the missions `mission-cover.py` picks from a traced run: together they run every script command with a co-op rule; the rest are throw-away files in `missions/spare/`, run with `core/tools/asi-scn.sh tools/missions/spare/<file>.sh`), `asi-na.txt` (checks n/a on the original exe), `scn-tags.tsv`, `scn-game.sh` (MAPC/MAPE: the shared scenarios' III spots and names turned into VC's), `core-submodule.sh` |
| `docs/` | `SYNC-VC.md` (what is synced: Verified only with a passing scenario), `PLAN-asi-vc.md` |
| `build-vc/`, `build-vc-release/`, `dist/` | builds and release zips (ignored) |
| `gameasivc/` | the test sandbox (ignored) |

## Build and test
- Clone with the core: `git clone --recursive <url>` (or `git submodule update --init` after a plain clone).
- Build: `core/tools/asi-lock-build.sh` (debug, test hooks: `build-vc/coopvc.asi`), `core/tools/asi-lock-build.sh release` (`build-vc-release/`: what ships). Check the exit status.
- Test: `core/tools/asi-scn.sh [-j 2] <scenario>...` (the core's scenarios plus `tools/scenarios.sh`; verdicts `gameasivc/scn/<name>.out`), `core/tools/scn-select.py [--why] [--run]` picks what a change can have broken, `core/tools/nettest.sh` the unit tests, `core/tools/style-check.py <files changed>` the coding rules (run it before calling a change done; rules in `core/AGENTS.md`). The user's hand test: `core/tools/asi-handtest.sh` (logs `gameasivc/run/hand-host|hand-join/coop-asi.log`).
- Version: `VERSION` (semver); changelog `CHANGELOG-VC.md` (player-facing, `## Unreleased`, worded for Vice City alone). Release zip: `core/tools/package.sh`.
- What is synced: `docs/SYNC-VC.md`; update it in the same change that adds, fixes, verifies or removes a synced thing.
- Extras (what single-player lacks) are plugins of their own beside `coopvc.asi`: `core/docs/PLUGINS.md` (the C interface
  `core/shared/coop_plugin.h`, the sample `core/sample/coopsample.c` built by `core/tools/asi-build.sh sample`, scenarios `plugin_sample_both|host|guest`).

## The Vice City plugin
- **Vice City ASI** (`vc/`, `coopvc.asi`, `docs/PLAN-asi-vc.md`). Same core and shared files; the core tools take the game from `game.env` (sandbox `gameasivc/`, n/a checks in `tools/asi-na.txt`). Addresses: `vc/addr/addr.tsv` (plugin-sdk), `own.tsv` (plugin-sdk lines it lacks, or exe evidence per row), `fix.tsv` by hand (a ctor row is `Class::ctor (args)`, overloads `Name (args)` with a space; a row replaces every plugin-sdk row of its base name, so each overload still used is listed; same source column as `own.tsv`, checked the same way); own bodies for what the exe has in line in `vc/own.cpp`. Things that bit:
  - The VC exe has functions at unaligned addresses (`CCamera::TakeControl` 0x46A4F8 is right); vtable slot 2 is the destructor (III's 0); `CGarages::TriggerMessage` is in line in `CGarage::Update` (8 copies: `veh.cpp` reads the message globals).
  - The guest's second population pass (`coopframe.cpp`/`hooks.cpp`) needs three things: `CPopulation::ManagePopulation` skipped during the pass (it removed every interior ped of the host's area: 365 mall peds), its own stride cursor for `GeneratePedCreationCoors` (0x7030D4; the shared one never searched the police station's nodes), and the ground under the guest loaded on the host (`CColStore::LoadCollision`'s second position, "the other player's ground"; without it the station's cops failed the ground check).
  - The guest's pedals go into a car after its step (`AutoControlHook`): set before it, they stalled the car under the AI swap (`ride_guest_drives`); a ped takes the interior it was made in (`PedCtorHook`), and a shot or blast passes peds of another area (`CoopShotBegin`, the exe's rules in `shared/vc/coop_game.cpp`).
  - `COOP_SCRIPTTRACE=2` also prints each command's arguments; a crash prints `[COOP] CRASH raw stack:` (every word from esp) after the frame walk, for a smashed frame.
  - A co-op field added to an engine class goes at the class's end (CBike's `m_coopLean` mid-class put every later bike field 4 bytes off in the ASI); sizes plugin-sdk has wrong or lacks are `engine.tsv` class rows (`tMessage` 0x2C, `tBigMessage` 0xB0, `CCrane` 0x7C). The ASI log is opened `"wb"` (text mode wrote `\r\n`, `$`-anchored checks failed).
  - **A mod loaded after us can cut out a call-site hook we placed in `DllMain`** (Rainbomizer's `ProcessOneCommand` call, 0x44FDB5: every script-side co-op call was lost): `patch::Retake` at the first frame, `patch::Audit` logs any site another mod changed after us (`was changed after us by`). Rainbomizer test base `ASI_BASE=base-rainbomizer` (`base-rbforced`: ForcedMission set); `asi-scn.sh` takes `ASI_HENV`/`ASI_GENV` for extra per-side env (a trace).
  - A virtual function's plugin-sdk row can point into data (`CVehicle::BurstTyre` 0x69CA7C is in .rdata): call it through its vtable slot (`inline.h`), and check a hook on it fires; a member that pops arguments is `__thiscall` even when the call site looks cdecl (`CBike::KnockOffRider`, `ret 10h`). Long batches take `ASI_PLUGIN=<frozen copy>` so a rebuild meanwhile does not mix binaries. `vc` is untracked: no `sed -i` with `q` there (it truncates the file).
