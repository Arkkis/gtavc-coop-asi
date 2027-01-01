// Vice City's rows of the shared test tables (cooptest_hooks.cpp and cooptest_game.cpp include it; checked by
// COOP_GAME_TEST_KEYS of coop_contract.h): its COOP_STEPS verbs, its hooks by moment, the drop-mission hook's moment, and the
// declarations of the row functions cooptest_game.cpp defines. A test build only.
#pragma once
namespace CoopTest {
StepFnType Step_perk, Step_cambehind, Step_area, Step_jump, Step_bursttyre, Step_drunk, Step_asset, Step_forsale, Step_listpicks, Step_takeasset,
	Step_counters, Step_listcounters, Step_proj, Step_throw, Step_listproj, Step_holdup, Step_cut, Step_gbursttyre, Step_crashheli,
	Step_notarget, Step_gunship, Step_stunt, Step_storystats, Step_havoc, Step_worldflags, Step_garagewire, Step_vehgun, Step_bigflash,
	Step_swatrope, Step_pedphone, Step_synced, Step_pilot, Step_stinger, Step_camera, Step_photo, Step_avweapon, Step_faceped, Step_fullpool, Step_stepout,
	Step_animunload;
HookFn Hook_COOP_GUESTSAVE, Hook_COOP_GUESTLOADFLAGS;
HookFn Hook_COOP_ANSWERCELL, Hook_COOP_RCGIVE, Hook_COOP_RCFLY, Hook_COOP_RCBOMB, Hook_COOP_RCHIT, Hook_COOP_MANYBLIPS,
	Hook_COOP_CLOTHESSHOPS, Hook_COOP_WORKERANIMS, Hook_COOP_WATERPROBE, Hook_COOP_NODEPROBE, Hook_COOP_BIKELOG, Hook_COOP_BIKEFALL,
	Hook_COOP_BIKEKNOCK, Hook_COOP_MELEEBLOW, Hook_COOP_VEHAUDIO, Hook_COOP_BADGROUND, Hook_COOP_STANDAT,
	Hook_COOP_TESTGUESTCRIME, Hook_COOP_TESTADRENALINE;
}	// namespace CoopTest

#define COOP_DROPMISSION_MOMENT M_FRAME	// before the link, so the guest never joins the player riding in Ken's car

#define COOP_GAME_STEPS \
	{ "perk", Step_perk, "perk (host)" }, \
	{ "cambehind", Step_cambehind, "cambehind (either side)" }, \
	{ "area", Step_area, "area:N (host)" }, \
	{ "jump", Step_jump, "jump:off or jump:main:off (host: the mission script goes on there)" }, \
	{ "bursttyre", Step_bursttyre, "bursttyre:w (host)" }, \
	{ "drunk", Step_drunk, "drunk:n (host)" }, \
	{ "asset", Step_asset, "asset:n (host)" }, \
	{ "forsale", Step_forsale, "forsale:price (host)" }, \
	{ "listpicks", Step_listpicks, "listpicks (either side)" }, \
	{ "takeasset", Step_takeasset, "takeasset (either side)" }, \
	{ "counters", Step_counters, "counters (host)" }, \
	{ "listcounters", Step_listcounters, "listcounters (either side)" }, \
	{ "proj", Step_proj, "proj:teargas|remote (either side)" }, \
	{ "throw", Step_throw, "throw:p (either side)" }, \
	{ "listproj", Step_listproj, "listproj (either side)" }, \
	{ "avweapon", Step_avweapon, "avweapon[:N] (either side)" }, \
	{ "holdup", Step_holdup, "holdup (host)" }, \
	{ "cut", Step_cut, "cut:type[:a[:id]] (host)" }, \
	{ "gbursttyre", Step_gbursttyre, "gbursttyre:w (guest)" }, \
	{ "crashheli", Step_crashheli, "crashheli (host)" }, \
	{ "notarget", Step_notarget, "notarget (host)" }, \
	{ "gunship", Step_gunship, "gunship (either side)" }, \
	{ "stunt", Step_stunt, "stunt:ms (guest)" }, \
	{ "storystats", Step_storystats, "storystats (host)" }, \
	{ "havoc", Step_havoc, "havoc:n (host)" }, \
	{ "worldflags", Step_worldflags, "worldflags[:event,riot,flags]" }, \
	{ "garagewire", Step_garagewire, "garagewire (either side)" }, \
	{ "vehgun", Step_vehgun, "vehgun (host)" }, \
	{ "bigflash", Step_bigflash, "bigflash (host)" }, \
	{ "swatrope", Step_swatrope, "swatrope:x,y,z (host)" }, \
	{ "pedphone", Step_pedphone, "pedphone (host)" }, \
	{ "synced", Step_synced, "synced (either side)" }, \
	{ "pilot", Step_pilot, "pilot (host)" }, \
	{ "stinger", Step_stinger, "stinger:x,y,heading (host)" }, \
	{ "camera", Step_camera, "camera (either side)" }, \
	{ "faceped", Step_faceped, "faceped (host)" }, \
	{ "lookped", Step_faceped, "lookped (host)" }, \
	{ "stoplook", Step_faceped, "stoplook (host)" }, \
	{ "removesound", Step_faceped, "removesound (host)" }, \
	{ "fullpool", Step_fullpool, "fullpool (either side)" }, \
	{ "animunload", Step_animunload, "animunload:block (either)" }, \
	{ "stepout", Step_stepout, "stepout (host)" }, \
	{ "aligndoor", Step_stepout, "aligndoor (host)" }, \
	{ "photo", Step_photo, "photo[:m=model] (either side)" },
#define COOP_GAME_FRAME_HOOKS \
	{ "COOP_GUESTSAVE", M_FRAME, Hook_COOP_GUESTSAVE }, \
	{ "COOP_GUESTLOADFLAGS", M_FRAME, Hook_COOP_GUESTLOADFLAGS }, \
	{ "COOP_ANSWERCELL", M_FRAME, Hook_COOP_ANSWERCELL }, \
	{ "COOP_RCGIVE", M_FRAME, Hook_COOP_RCGIVE }, \
	{ "COOP_RCFLY", M_FRAME, Hook_COOP_RCFLY }, \
	{ "COOP_RCBOMB", M_FRAME, Hook_COOP_RCBOMB }, \
	{ "COOP_RCHIT", M_FRAME, Hook_COOP_RCHIT }, \
	{ "COOP_BADGROUND", M_FRAME, Hook_COOP_BADGROUND }, \
	{ "COOP_STANDAT", M_FRAME, Hook_COOP_STANDAT }, \
	{ "COOP_TESTADRENALINE", M_FRAME, Hook_COOP_TESTADRENALINE },
#define COOP_GAME_HOSTLINKED_HOOKS \
	{ "COOP_TESTGUESTCRIME", M_HOSTLINKED, Hook_COOP_TESTGUESTCRIME }, \
	{ "COOP_MANYBLIPS", M_HOSTLINKED, Hook_COOP_MANYBLIPS }, \
	{ "COOP_CLOTHESSHOPS", M_HOSTLINKED, Hook_COOP_CLOTHESSHOPS },
#define COOP_GAME_FRAMEEND_HOOKS \
	{ "COOP_STAGELOG", M_FRAMEEND, Hook_COOP_STAGELOG }, \
	{ "COOP_WORKERANIMS", M_FRAMEEND, Hook_COOP_WORKERANIMS }, \
	{ "COOP_WATERPROBE", M_FRAMEEND, Hook_COOP_WATERPROBE }, \
	{ "COOP_NODEPROBE", M_FRAMEEND, Hook_COOP_NODEPROBE }, \
	{ "COOP_BIKELOG", M_FRAMEEND, Hook_COOP_BIKELOG }, \
	{ "COOP_BIKEFALL", M_FRAMEEND, Hook_COOP_BIKEFALL }, \
	{ "COOP_BIKEKNOCK", M_FRAMEEND, Hook_COOP_BIKEKNOCK }, \
	{ "COOP_MELEEBLOW", M_FRAMEEND, Hook_COOP_MELEEBLOW }, \
	{ "COOP_VEHAUDIO", M_FRAMEEND, Hook_COOP_VEHAUDIO },
