# Co-op ASI for Vice City (gta-vc.exe 1.0), playable with Rainbomizer

Goal (the user, 2026-12-01): the co-op ASI for VC, so the whole game plays co-op beside the Vice City Rainbomizer
(GTAMadman/Vice-City-Rainbomizer 2.1.1, 1.0 only). Nothing in co-op knows Rainbomizer: it is one more mod, made to work the way
every other mod is (`src/patch.*` chaining, `docs/PLAN-asi-compat.md`). Same core (`src/`) and shared files (`shared/`), a game
directory `vc/`.

Exe: the 1.0 `gta-vc.exe` (3,088,896 bytes, sha1 48e124b4..., read-only; `EXE` in `local.env`); plugin-sdk's 1.0 check (0x667BF0 = 55 89 E5 53) passes. The Steam gta-vc.exe carries SteamStub (`.bind`) and is not a target.

## Steps
- [x] The tools take a game: `core/tools/asi_game.py` (iii|vc, first argument or `ASI_GAME`); `asi-addr`, `asi-headers`, `asi-opcodes`, `asi-exe` read it.
- [x] `vc/addr`: `addr.tsv` (plugin-sdk VC: 1,560 functions, 362 globals), `own.tsv` and `fix.tsv` (rows plugin-sdk lacks or has wrong, each with its
  source: a plugin-sdk line or exe evidence; see `docs/PLAN-clean.md` items 4 and 4b); own bodies for what the exe has in line in `vc/own.cpp`.
- [x] `vc/engine/base.h` (VC world bounds, pool allocators, side tables for the classes the co-op build made bigger), `inline.h` (header bodies),
  `engine.tsv` (the contract and class sizes plugin-sdk lacks, e.g. `tMessage` 0x2C). The shared files compile clean (`core/tools/asi-try.sh vc`).
- [x] `vc/*.cpp`: `game.cpp` (build check, frame hooks, menu start, pools), `coopframe.cpp` (the `CGame::Process` call sites), `hooks.cpp`,
  `veh.cpp`, `script.cpp`, `cutscene.cpp`, `fixes.cpp`, `ui.cpp`, `missing.cpp`: III's files with VC addresses (each site read from the exe),
  and `sync.cpp` for what III's lacked (crimes, kills, text and blip ownership, payphones, groups, contacts, hookers, flamethrower, RC rotors, the
  guest's zone models, held horns, jacks of a leaving copy, the players' lines, no evasion for the avatar and mirrors, the pillion's aim). Left
  out on purpose: skins, the cutscene partner, noclip, rear mirror, hints, menu extras, checklist and debug lines (singleplayer has none; the extras code is out of the tree); the
  Rhino and fire truck gunner's mouse camera (the exe has no free camera: the turret goes by the keys; the pillion's free aim and its mouse
  camera are in); the bus fare's payee (no VC mission reads it).
- [x] `core/tools/asi-build.sh vc`, `asi-run.sh`/`asi-pair.sh`/`asi-sym.py`/`asi-scn.sh` with `ASI_GAME=vc` (sandbox `gameasivc/` from the Steam VC files + this exe).
- [x] Co-op behaviour of the guest's world checked call site by call site (2026-12-01): the guest's world is the host's copy (no deletion of
  mirror peds, no money or weapons from dead peds, the on-screen timer and the rampage end the host's, no own clock); the guest's car is the
  player's (clear-area, player-only damage flag, hydraulics, the stand-in's flags for the armed-kill objective and `IS_PLAYER_STOPPED`);
  traffic and ped lights and planes on `SyncedMs`; the radio key the driver's; an RC flown on foot; collectives go for the nearer player;
  mirror peds leave cars (room to leave); bus fares and the ice cream van's buyers for the guest's vehicle; the quick jack of the avatar and
  a ridden mirror bike; mirror cops' cars held still while they get out; the mission cleanup's stand-in reset (`MissionCleanupDone`); the
  shortcut taxi for the guest after a death or an arrest (its ride on the guest's screen); the avatar's minigun barrels; while linked, wasted
  and busted pass no time (the exe's in-line pass-time skipped).
- [x] VC scenarios pass (2026-12-04: every scenario the suite runs passes, `asi-scn.sh status`, but `paramedic_share` (III spots; `vc_paramedic_share`
  passes) and the skin extras (their scenarios are gone); the gameplay autoplays `mission_cok_2_guest`,
  `mission_cok_4_guest`, `mission_hat_2`, `mission_cub_4_guest` still misfire under two pairs: gameplay is tested by hand). Fixed on the way: the
  guest's car blowing up with it, heli kill credit, halved briefings, cutscene anim slots with no animation, the map-list node pool (3200 ->
  6400), the hang watch's heartbeat; the punch test's camera (the exe fights where the camera looks).
- [x] Rainbomizer 2.1.1 in a test base (`ASI_BASE=base-rainbomizer`): smoke set, then the story missions it randomizes (a mission marker starts
  another mission; the host runs scripts, so the guest only mirrors). What broke and the fixes: `docs/PLAN-asi-compat.md` section 8;
  `vc_mission_by_script` (lawyer3 randomized to another mission), six mission autoplays and the smoke set pass beside it, with SilentPatchVC too;
  left: the weapon randomizer swaps the test's own gun/camera (`aim_*`, `vc_photo_real_guest`). Next: the user's hand test.
