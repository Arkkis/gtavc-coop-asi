// Vice City's side of the co-op code: the coop*.cpp/.h files are the same text in both game trees (tools/coop-shared.sh checks it);
// what only one game has lives in its own coop_game.h, coop_game.cpp and cooptest_game.inc. Included by coop_internal.h.
#pragma once
#include "Bike.h"

#define COOP_GAME_NAME "VC"
#define COOP_DAT_FILE "data/gta_vc.dat"	// the game's main data file (the version check hashes its size)
// the pillion's crosshair, as a fraction of the screen (vc/sync.cpp draws it, PillionTarget's ray goes through it): near the middle, the
// plugin's own pillion camera (vc/sync.cpp CamProcHook) frames the rider below it
#define COOP_PILLION_CHAIR_X 0.5f
#define COOP_PILLION_CHAIR_Y 0.45f
#include "Ropes.h"	// the swatrope test step
// the wire's protocol (docs/WIRE.md in the core): raised by hand when the fixed layout (the WIRE regions) or a rule both sides must
// share changes; COOP_PROTOCOL_MIN the oldest this build still speaks; COOP_PROTOCOL_WIRE the layout's hash at this protocol (the build
// refuses to compile when the WIRE regions no longer hash to it)
#define COOP_PROTOCOL 88
#define COOP_PROTOCOL_MIN 88
#define COOP_PROTOCOL_WIRE 0xc76bf78au

// WIRE BEGIN (hashed into COOP_WIRE_HASH, see coop_internal.h)
// the misc packet carries this many script radar blips (III's NUMRADARBLIPS; VC's 75 do not fit one unfragmented packet and go as three
// chunks, parts 2, 7 and 8)
#define COOP_MISC_BLIPS 32
// ... and this many DISPLAY_TEXT lines (VC has 48; its race result screens show 6-8 at once, each at most ~40 characters with the numbers
// in)
#define COOP_MISC_TEXTS 8
#define COOP_MISC_TEXT_LEN 64	// a DISPLAY_TEXT line's characters (MiscText)
#define COOP_WEAPON_SLOTS TOTAL_WEAPON_SLOTS	// the player's weapons, one per slot (ProfileHeader)
#define COOP_PED_TYPES NUM_PEDTYPES	// ped types the stats count kills by (MiscGame)
// WIRE END

// side state only VC has (host.game, guest.game, guest.link.game, coopLink.game)
struct CoopHostGame {
	// the guest's stunt results waiting for the script's GET_WHEELIE_STATS (two wheels, wheelie, stoppie: ms and metres), zeroes when read
	int32 stuntT[3]; float stuntD[3];
	// GameGuestTargets: how long the guest has held its gun on the asked ped (the script's own test counts the same way: +2 a call on
	// target, -1 a call, true past 20)
	int8 robAim;
	// the RC car made for the guest (a vehicle handle, 0 none): the host's script gave the host an RC car
	// (GIVE_REMOTE_CONTROLLED_MODEL_TO_PLAYER); dropped at rcDropAt (ms, 0 none)
	int32 rcRef; uint32 rcDropAt, rcMadeAt;
	// Demolition Man: 1 + the bomb (script $3335..) the guest's RC carries, 0 none (its state global reads 3, "planted", to the script
	// meanwhile)
	int32 bombCarry;
	int32 bombTgt[4];	// the target blips last seen in $3379..$3382 (one the script's own pick-up wrote over is cleared, not leaked)
	bool bombFire;
	int32 halfTimerLast[4];
	// ParkedBike: the second bike parked at each of parkSpots while linked (a vehicle handle, 0 none or ridden away)
	int32 parkBikeRef[5];
	// HalfTimers: the second mission vehicle made for the other player (PCJ Playground, the odd jobs), a vehicle handle, 0 none, -1 none
	// needed
	// HalfTimers: each mission's timer as last seen (0 when that mission does not run)
	int32 spareRef;
	uint32 planeBombDropAt;	// when the guest's plane bomb left it (ms): its collision records are cleared 600 ms (the plane is no hit)
	int32 planeBombRef;	// HAT_2: the carried bomb object made for the guest's plane (pool handle), 0 none
	uint8 cellBy, cellTalk;	// the cellphone: who pressed answer (1 host, 2 guest, 0 nobody), who is on the call (SET_CHAR_ANSWERING_MOBILE)
	int8 cellSlot;	// 1 + the mission audio slot of the guest's call: its voice follows the guest (0 none)
	// GameOddJobCommand: an odd job's block running for one player (ice cream's customer search, pizza's throw): 0 none, 1 the host, 2 the
	// guest
	uint8 ojPass;
	bool ojTurn;	// the ice cream search's last turn was the guest's
	// the job's vehicle variable as the script had it before the pass; the guest's own copy of pizza's "thrown" latch ($8009)
	int32 ojVar, ojThrown; bool ojFireSeen;
	int32 ojPizzas;	// pizza: the guest's own pizzas ($8008 is the host's)
	uint32 ojSlotAt[6];	// pizza: when each thrown pizza's slot was last filled (NowMs), 0 never
	bool seatSent;	// ArenaSeat: the guest was told to sit in the arena's spare car (event 88)
	bool raceOn;	// HotringFrame: the race runs and the guest's laps are counted here
	// the guest's next checkpoint index (the script's $7436), its finishing place (0 still racing), what event 89 last said
	int8 raceK, raceFin, raceSentPos, raceSentFlags;
	int16 raceLaps, raceSentLaps;	// the guest's laps
	int32 raceProg;	// the guest's progress as the script counts its own ($6989: laps*100 + next checkpoint)
	float raceHostGap;	// the guest's 2D distance to the host's next checkpoint (a tie on progress goes to the nearer)
	uint32 raceSentAt;	// when event 89 last went (resent every second)
	bool fareTurn;	// SideFareCentre: the last fare search was centred on the partner's car (the next is the owner's)
	void *lift;	// GameLiftFade: the script taking the host through a rooftop lift, nil none
	uint32 guestLiftAt;	// HostLiftFrame: when a rooftop lift last set the guest down (NowMs), 0 once it may ride back
	CVector guestLiftTo;	// and where
};
struct CoopGuestGame {
	// ATTACH_CUTSCENE_OBJECT_TO_VEHICLE waiting for my copy of the vehicle (the event comes before the list that makes it; until 0 = free)
	struct { int32 obj, veh; uint32 until; } cutAttach[4];
	int32 cutRide;	// CutsceneRideFrame: my copy of the vehicle the scene's actors are attached to (a vehicle handle), 0 none
	bool frozeMe;	// the host's script froze the player (FREEZE_CHAR_POSITION, event 102): undone at link loss
	// when I last collected an asset's revenue (ms, 0 never): a host list from before it heard does not fill my copy again
	uint32 assetTookAt;
	int8 cellSlot;	// 1 + the mission audio slot of the host's cellphone call: its voice follows the host's avatar (0 none)
	int32 hooker;	// this game's handle of the prostitute it took over for its player's car (GameGuestSolicit), 0 none
	// GuestRideFrame: the host's script attached the host to a vehicle (event 114), mine goes on it too once my copy of it is here: beside the
	// host (rideBeside, the host's own place in rideHostOff) or on the other side (CoopRideBeside)
	bool rideBeside;
	CVector rideHostOff;
	bool rideWant; int16 rideWeapon, rideType; int32 rideVeh; float rideRot; uint32 rideSince, rideWarpAt, rideLandAt; CVector rideOff;
	// GuestStandFrame: the host's script put the host on a stand (event 86: the range's), mine goes beside it
	bool standWant; int16 standWeapon, standType; int32 standRot; int32 standModel; uint32 standSince; CVector standAt, standOff;
	int32 rcId; int16 rcModel; uint8 rcEnd, rcBlow; uint32 rcSince; bool rcOn;
	// GuestRaceFrame: the arena's car for me (event 88: the host's handle, its area, where it stands), 0 none
	int32 seatId; int8 seatArea; uint32 seatSince; CVector seatAt;
	// Hotring (event 89): my laps and place, flags 1 the race runs, 2 the cars are held at the start; when told; my counters shown
	// my RC car: the host's handle of the car made for me (event 80), what the host took it away with (event 81), when it was told, and
	// whether it is mine to fly
	int16 raceLaps; int8 racePos, raceFlags; uint32 raceAt; bool raceHud;
};
struct CoopGuestLinkGame {
	// the host's SET_MAX_WANTED_LEVEL took over mine: my own cap (stars, chaos points) as it was, put back at link loss
	bool maxWantedTaken;
	int32 ownMaxWanted, ownMaxWantedN;
	// ApplyPlayerPerks: the host's player perks arrived once in this link (a later rise of max health or armour is a reward given now)
	bool perksSeen;
	// GuestDoorFrame: the host's open doors; armed once I stand outside every door's spot (a mall door's one sphere is its way in and out)
	uint8 doorGates; bool doorArmed, doorNear;
	// floorArea was taken from the host beside me (its scene's end, its warp), not from a floor or a door: it follows the host's while the
	// host stays near
	bool floorOfHost;
	int8 floorArea; uint32 floorAt;	// GuestAreaFrame: the area of the last floor I stood on (an interior's own), and when it was probed
	bool sceneWas;	// GuestAreaFrame: a host scene showed here last frame
	bool restarting;	// GuestAreaFrame: I was wasted or busted last frame (my restart resets my area)
	bool answeringMobile;	// CUT_CELLPHONE: guest ped entered PED_ANSWER_MOBILE, cleared on link loss
	uint32 doorAt;	// GuestDoorFrame: when it last warped me through a door (an audit line 2 s after)
	// GuestDoorFrame: the door (index+1) I fade out at, which way, and when the fade began: the warp waits for the black
	int8 doorGo; bool doorGoIn; uint32 doorGoAt;
	// ... the host rides in my vehicle (or I in its): its script decides, I go when its area changes; the passenger's area is loaded, its
	// vehicle still on the way
	bool doorGoHost, doorGoLoaded;
	// GuestAreaFrame: where I stood at the last probe (an interior is entered on foot only through a door; its floor decides only after a
	// warp)
	CVector floorPos;
	CVector liftFrom;	// GuestLiftFrame: where I stood last frame
};
struct CoopLinkGame {
	bool pillionAims;	// PillionAim: the local player aims from a bike's pillion seat
	float pillionAt[3];	// what its crosshair is on (the camera's ray)
	float aimWant[2][3];	// SeatAim: the aim's direction; [0] the local player, [1] the avatar
	float armFix[2][4];	// SeatAimArm: the upper arm's turn that lays the barrel along it (RtQuat: imag, real)
	float torsoFix[2][4];	// and the torso's share of it
	int aimGood[2];	// SeatAim: frames in a row the barrel was within 2 degrees (the line says so once)
	// HeadFrame: the head's anim frame laid out as the player's is (its bone id, the frames' spacing and start past the current anim)
	int32 headNode, headStep, headStart;
	bool headTried;
	void *headWas;	// GameTurnHead: the frame last turned, what the turn wrote and the anim's pose under it (RtQuat: imag, real)
	float headPut[4], headUnder[4];
	// CCoop::VehGunFired (host): rounds held per vehicle gun no player fires, sent at most every 150 ms
	struct {
		int32 veh;
		uint32 at;
		uint8 n;
	} vehGun[4];
	int vehGunNext;
	// AvatarMinigun: the other player's shot count last seen, and when it last rose
	uint8 minigunShots;
	uint32 minigunShotAt;
	uint8 golfCam;	// GolfSecurityCam: local golf club entrance camera (0 off, 1 south, 2 north)
	// GameAdrenalineTimeScale (guest): the host was told my pill slows the world (EV_GAME 5 on), not yet that it ended
	bool adrenalineSent;
	float timeScaleSaid;	// AdrenalineFrame: the time scale last logged (0: not yet)
};

// ped states in the logs carry III's numbers, so the scenarios' regexes (state 52 = entering a car) read the same in both trees: VC's enum
// has 4 more entries from PED_UNKNOWN and 2 more from PED_JUMP
// weapons travel as VC types; test switches and their log lines use III's ids (7 = sniper rifle, 8 = rocket launcher) so the scenarios read the same
static const int coopWeaponIds[13] = { WEAPONTYPE_UNARMED, WEAPONTYPE_BASEBALLBAT, WEAPONTYPE_COLT45, WEAPONTYPE_UZI, WEAPONTYPE_SHOTGUN,
	WEAPONTYPE_RUGER, WEAPONTYPE_M4, WEAPONTYPE_SNIPERRIFLE, WEAPONTYPE_ROCKETLAUNCHER, WEAPONTYPE_FLAMETHROWER, WEAPONTYPE_MOLOTOV,
	WEAPONTYPE_GRENADE, WEAPONTYPE_DETONATOR };
static inline int CoopTestWeapon(int iii){ return iii >= 0 && iii < 13 ? coopWeaponIds[iii] : iii; }
static inline int
CoopLogWeapon(int vc)
{
	for(int i = 0; i < 13; i++) if(coopWeaponIds[i] == vc) return i;
	return vc;
}
// a weapon type the engine can place: it has a slot (GiveWeapon indexes m_weapons[slot])
static inline bool
CoopWeaponOK(int t)
{
	return t == WEAPONTYPE_UNARMED
		|| (t > 0 && t < WEAPONTYPE_TOTALWEAPONS && CWeaponInfo::GetWeaponInfo((eWeaponType)t)->m_nWeaponSlot >= 0);
}

// the weapon's second model: the minigun's barrels (CPed::AddWeaponModel puts it on the player only when loaded)
static inline int
CoopWeaponModel2(int t)
{
	return t > 0 && t < WEAPONTYPE_TOTALWEAPONS ? CWeaponInfo::GetWeaponInfo((eWeaponType)t)->m_nModel2Id : -1;
}
// first person (sniper, M4, Ruger, M60, rocket launcher): the engine blends the standard idle on the player, so the other side's avatar stood with
// its gun down. VC's sniper rifle and rocket launcher have no aim anim of their own (weapon.dat: unarmed): the rifles hold RIFLE_fire at its fire
// frame (the M4's 15 of 30 a second), the M60 its own (13), the rocket launcher its walk group's idle_rocket (on the shoulder)
static inline bool CoopFirstPersonAimAnim(int w, int &id, int &group, int &ms){
	if(w == WEAPONTYPE_ROCKETLAUNCHER){
		group = ASSOCGRP_PLAYERROCKET;
		id = ANIM_STD_IDLE;
		ms = 0;
		return true;
	}
	if(w == WEAPONTYPE_CAMERA) return false;
	group = w == WEAPONTYPE_M60 ? ASSOCGRP_M60 : ASSOCGRP_RIFLE;
	id = ANIM_WEAPON_FIRE;
	ms = w == WEAPONTYPE_M60 ? 433 : 500;
	return true;
}
static inline int CoopLogState(int s){ return s < 37 ? s : s < 41 ? s - 4 : s - 6; }

// engine calls whose form differs between the games
// a bike's m_fLeanLRAngle
static inline float
CoopBikeLeanAngle(CVehicle *v)
{
	return v->IsBike() ? ((CBike*)v)->m_fLeanLRAngle : 0.0f;
}
// a bike's m_fLeanLRAngle x100
static inline int8
CoopBikeLean(CVehicle *v)
{
	return (int8)Clamp(CoopBikeLeanAngle(v)*100.0f, -127.0f, 127.0f);
}
// the guest's adrenaline pill tells the host when it slows and ends (EV_GAME 5, GameAdrenalineTimeScale): its pickup sets no slow motion
static inline bool
CoopPillClockSent(void)
{
	return true;
}
bool GameAdrenalineTimeScale(class CPlayerPed *p, bool on);	// coop_game.cpp: may the exe set the time scale for this pill
bool GameAdrenalineTimeScale(class CPlayerPed *p, bool on);
static inline bool CoopCanExitCar(CVehicle *v){ return v->CanPedExitCar(false); }
// a car's slowdown from a ped it knocks down grows with its mass up to 1400 (CPed::KillPedWithCar, 0x524811)
static inline float
CoopRunOverScale(CVehicle *car)
{
	return Min(car->m_fMass / 1400.0f, 1.0f);
}
static inline uint8 CoopArea(void){ return CGame::currArea; }	// the interior (or outdoors) the game shows
#define COOP_MAX_AREA AREA_PRINT_WORKS
// NpcPed.fade bits 1-5: the interior a ped belongs to, 0 none. The engine draws peds and lets shots hit them in every area; linked, one made
// inside an interior's ped-path box (the mall's shoppers, the station's police) is that interior's until it leaves the box (TagPedAreas), and a
// game showing another area neither draws it (CoopAreaHides) nor lets a player's shot stop at it (CoopShotPasses)
#define CoopPedArea(p) ((p)->m_area > 0 && (p)->m_area <= COOP_MAX_AREA && (p)->m_area != AREA_EVERYWHERE ? (p)->m_area : 0)
#define CoopSetPedArea(p, a) ((p)->m_area = (a))
#define COOP_WEAPON_TYPES WEAPONTYPE_TOTALWEAPONS	// weapon types the info table has
// the level a point lies in (CWorld's big building lists)
static inline eLevelName
CoopLevelAt(const CVector &pos)
{
	return CTheZones::GetLevelFromPosition(&pos);
}
// a crane's hook: it moves with its crane (no cranes here)
static inline bool
CoopIsCraneHook(CEntity *e)
{
	return false;
}
#include "Remote.h"
#define COOP_WIDESCREEN FrontEndMenuManager.m_PrefsUseWideScreen
// host, a guest linking: script screen state of this game for it (VC: DISPLAY_RADAR)
#define COOP_LINKUP_STATE() do{ if(CHud::m_HideRadar) CCoop::CutEvent(CUT_RADAR, 1); }while(0)
#define COOP_WEAPON_M16 WEAPONTYPE_M4	// the assault rifle
// the TAXI script (75): its globals ($N, offset 4N; read from main.scm) but the player handle $2, the lifetime fares $369 /
// reward flag $373 / help flag $375 (one count for both), banked for a second job
static const int16 taxiGlobals[] = { 18, 313, 314, 372, 374, 6706, 6707, 6708, 6709, 6710, 6711, 6712, 6713, 6714, 6715, 6716, 6717,
	6721, 6722, 6723, 6724, 6725, 6726, 6727, 6728, 6729, 6731, 6732, 6733, 6734, 6735, 6736, 6737, 6738, 6739 };
#define COOP_TAXI_DEST_X 6725	// the fare's destination ($x, $y)
#define COOP_TAXI_DEST_Y 6726
#define COOP_TAXI_REGIONS 2	// the taxi's destination lists (mainland, beach) and the extra destinations of each (coop_sidejob_game.inc)
#define COOP_TAXI_EXTRAS 20
#define COOP_TAXI_DRAW 372	// the drawn destination number
#define COOP_TAXI_FARE 6711	// the fare (ped handle)
#define COOP_TAXI_FARES 6712	// the shift's fares
// the side missions are the scripts TAXI 75, AMBULAN 76, FIRETRU 77, COPCAR 78 (the vigilante), started by the side-mission key in the vehicle; the shared code
// knows them by III's numbers (taxi 14, paramedic 11, firefighter 12, vigilante 13), and VC's scripts 7-14 are story missions. 0: not one
bool GameScriptKnown(void);	// main.scm is the one this mod's mission numbers, globals and offsets were read from (coop_game.cpp)
static inline int CoopSideNum(int n){ return !GameScriptKnown() ? 0 : n == 75 ? 14 : n == 76 ? 11 : n == 77 ? 12 : n == 78 ? 13 : 0; }
// ms an exit or drag sequence this game's engine plays on a copy is left alone: VC's jacked-out clip runs 4.13 s, and 4 s unseated a
// dragged driver just before its end
#define COOP_EXIT_BUDGET 6000
static inline bool CoopHeliModel(int m){ return m == MI_CHOPPER; }	// made as a CHeli
// a plane of the engine's own kind (VC's CPlane: the air train, the dead Dodo), no wheels: a mirror made as a car crashed in CAutomobile's
// wheel setup (a mod put one in traffic)
static inline bool
CoopPlaneModel(int m)
{
	return m == MI_AIRTRAIN || m == MI_DEADDODO;
}
// a vehicle's kind for the stand-in of a model the other game lacks (NpcVeh.fade bits 1-3): 0 car, 1 boat, 2 heli, 3 bike
static inline int
CoopVehClass(CVehicle *v)
{
	return v->IsBoat() ? 1 : CoopHeliModel(v->GetModelIndex()) ? 2 : v->IsBike() ? 3 : 0;
}
static inline int
CoopStockVehicle(int cls)
{
	return cls == 1 ? MI_REEFER : cls == 2 ? MI_CHOPPER : cls == 3 ? MI_PCJ600 : MI_STALLION;
}
// an anim group's first anim id (its assocList is indexed from it; the bike groups start at ANIM_BIKE_RIDE)
#define COOP_ANIM_FIRST(g) ((g).firstAnimId)
#define COOP_WEAPON_AK WEAPONTYPE_RUGER	// the gang rifle (its anim)
// a move state's gait: idle, walk, run, sprint; -1 none. VC has a fifth move state, PEDMOVE_JOG, between walk and run (no anim of its own:
// SetMoveAnim plays nothing
// for it): a table indexed ms - STILL read RUNFAST for run and past its end for sprint (a garbage anim id to BlendAnimation, the
// intermittent SIGSEGV in the animation update)
static inline int
CoopGait(int ms)
{
	return ms == PEDMOVE_STILL ? 0 : ms == PEDMOVE_WALK ? 1 : ms == PEDMOVE_JOG || ms == PEDMOVE_RUN ? 2 : ms == PEDMOVE_SPRINT ? 3 : -1;
}
#define COOP_SPECIAL_SLOTS (MI_SPECIAL21 - MI_SPECIAL01 + 1)	// the special-character model slots
#define COOP_ONSCN_CLOCK (CUserDisplay::OnscnTimer.m_sClocks[0])	// the script's on-screen clock and counter (VC splits III's one entry)
#define COOP_ONSCN_COUNTER (CUserDisplay::OnscnTimer.m_sCounters[0])
#define COOP_CLOCK_OFF m_nClockOffset
#define COOP_CLOCK_TEXT m_aClockText
#define COOP_CUT_ENSURE_ANIM(name) CCutsceneMgr::CoopEnsureAnim(name)
#define COOP_AUDIO_SLOT(a) a	// the mission audio slot argument
#define COOP_AUDIO_SLOT_(a) a,
#define COOP_GAME_SCRIPT_SOUNDS	// script sounds only this game has
#define COOP_CREDITS_MUSIC() ((void)0)	// (III's end credits' tune; VC's credits are not this)
#define COOP_BLIP_SHORT(t) ((t).m_bShortRange)	// a blip shown only near
#define COOP_BLIP_SET_SHORT(t, v) ((t).m_bShortRange = (v))
#define COOP_BLIP_POS(x, y) CVector(x, y, 0.0f)
// the "locate here" cylinder: pink in VC (CShadows::RenderIndicatorShadow)
#define COOP_LOCATE_MARKER SPHERE_MARKER_R, SPHERE_MARKER_G, SPHERE_MARKER_B, SPHERE_MARKER_A, SPHERE_MARKER_PULSE_PERIOD
// Vice City: LAWYER1 ("The Party", key LAW_1) is mission script 3; the list ends with COKERUN (96); keys are REGISTER_MISSION_PASSED where
// the script has one, else its SCRIPT_NAME
#define FIRST_STORY_MISSION 3
// test hooks (cooptest.inc)
#define COOP_SOAK_MISSIONS 94	// story mission scripts a soak picks from (from FIRST_STORY_MISSION)
#define COOP_INTRO_SCRIPT "intro"	// the prologue mission script's name
#define COOP_PLAYER_OUTFIT "player2"	// an outfit the player can wear
#define COOP_LAUNCH_DRESSES_PLAYER 0	// every outfit has its cutscene Tommy (csplayN): a launch keeps the player's clothes
#define COOP_TEST_OBJECT MI_BIN	// a small loose object for object tests
#define COOP_FRAME_LIMITER FrontEndMenuManager.m_PrefsFrameLimiter
#define COOP_ZONE_AT(p) CTheZones::FindSmallestNavigationZoneForPosition(&(p), true, false)	// the smallest named zone a point lies in
// a ped's task changing hands (PedTask): the objectives CPed::SetObjective(obj, entity) takes a ped for, those it takes a car for, the last wait state
#define COOP_OBJ_PED_CASES case OBJECTIVE_KILL_CHAR_ON_FOOT: case OBJECTIVE_KILL_CHAR_ANY_MEANS: case OBJECTIVE_MUG_CHAR: \
	case OBJECTIVE_KILL_CHAR_ON_BOAT: case OBJECTIVE_FLEE_CHAR_ON_FOOT_TILL_SAFE: case OBJECTIVE_FLEE_CHAR_ON_FOOT_ALWAYS: \
	case OBJECTIVE_GOTO_CHAR_ON_FOOT: case OBJECTIVE_GOTO_CHAR_ON_FOOT_WALKING: case OBJECTIVE_HASSLE_CHAR: case OBJECTIVE_GUARD_ATTACK: \
	case OBJECTIVE_FOLLOW_CHAR_IN_FORMATION: case OBJECTIVE_AIM_GUN_AT: case OBJECTIVE_SOLICIT_FOOT: case OBJECTIVE_WAIT_ON_FOOT_FOR_COP:
#define COOP_OBJ_CAR_CASES case OBJECTIVE_LEAVE_CAR: case OBJECTIVE_LEAVE_CAR_AND_DIE: case OBJECTIVE_FLEE_CAR: \
	case OBJECTIVE_ENTER_CAR_AS_PASSENGER: case OBJECTIVE_ENTER_CAR_AS_DRIVER: case OBJECTIVE_DESTROY_CAR: case OBJECTIVE_SOLICIT_VEHICLE: \
	case OBJECTIVE_BUY_ICE_CREAM:
// and those it takes a point or nothing for that need no target, route or attractor of the other side's (a random ped's: wait, flee till safe,
// guard a spot, wait in its car (then get out), go/run/sprint to an area, steal any car, wander): any other is dropped
#define COOP_OBJ_PLAIN_CASES case OBJECTIVE_WAIT_ON_FOOT: case 3: case 4: case 6: case 7: case 23: case OBJECTIVE_GOTO_AREA_ON_FOOT: case 25: \
	case 35: case 47: case 49:
#define COOP_WAITSTATE_LAST WAITSTATE_PLAYANIM_HANDSUP_SIMPLE
#define COOP_EVENT_LAST 22	// the last event type CPed::InvestigateEvent's switch knows (0x526e65: event-6 <= 16)
#define COOP_GARAGE_MINX(g) ((g).m_fInfX)	// a garage's bounding box
// the avatar's ped model id: free in VC's ide files (89 is CLa, KENT_1's guards: the guest deleted them as avatars): usually;
// ClaimAvatarModel
#define COOP_AVATAR_ID 107
extern int coopAvatarModel;
#define MI_COOPAVATAR coopAvatarModel
extern uint32 coopScriptAreaMs;	// when a script's SET_AREA_VISIBLE last changed the host's area: GameScriptMovesHost leaves the area alone a second after
#define COOP_GARAGE_MAXX(g) ((g).m_fSupX)
#define COOP_GARAGE_MINY(g) ((g).m_fInfY)
#define COOP_GARAGE_MAXY(g) ((g).m_fSupY)
#define COOP_GARAGE_MINZ(g) ((g).m_fInfZ)
#define COOP_BODYCAST(o) 0
#define COOP_MELEE_WEAPON WEAPONTYPE_HAMMER	// a melee blow on a car
#define COOP_MELEE_PROOF(v) ((int)(v)->bMeleeProof)
#define COOP_PACMAN_CARRIED(v) -1
// a passenger stays when the driver is jacked (else PedSetInCarCB sends it out)
#define COOP_STAY_ON_JACK(p, on) ((p)->bStayInCarOnJack = (on))
#define COOP_ADD_CLOCK(t) CUserDisplay::OnscnTimer.AddClock(t, nil, true)
#define COOP_ADD_COUNTER(c) CUserDisplay::OnscnTimer.AddCounter(c, COUNTER_DISPLAY_NUMBER, nil, 0)
#define COOP_TEST_PUSH 0.3f	// COOP_TESTPUSH's shove, x mass (the clear car-park spot: 5.2 m)
// the guest always wakes at the host's hospital or police station: the intro and An Old Friend register no pass (MissionsPassed 0 through
// The Party and in every hand session), and INITIAL sets the restart points
#define COOP_RESPAWN_AT_RESTARTS true
#define COOP_KILL_NORTH 0	// (the airport runway is a strip along x: north of it there is no ground)
#define COOP_TEST_SPOTS \
	/* the Ocean Beach car park where the intro car stops: open, level within 0.15 m over about 35 x 25 m (COOP_FLATPROBE_AT=100,-835), */ \
	/* facing north */ \
	{ "flat", 95.0f, -840.0f, 11.0f, 0.0f }, \
	/* Ocean Beach, the pavement where Ken's lawyer cutscene ends (LAWYER1): shop fronts and windows round it */ \
	{ "shop", 119.0f, -826.8f, 9.8f, 0.0f }, \
	/* Ocean Beach, a quay: open water (level 6) 5 m north-east, a boat spawns on it (COOP_WATERPROBE=+ms) */ \
	{ "water", 62.0f, -790.0f, 10.5f, 0.0f }, \
	/* Ocean Beach north, on the pavement (ped node 365.9 -489.5 12.8) before the police station windows (od_copwindows at 361..381 */ \
	/* -484..-475, z 14.9) */ \
	{ "window", 366.0f, -489.5f, 13.0f, 0.0f }, \
	/* Ocean Beach north-east: 40 car path nodes within 120 m none disabled and 48 enabled in the 80-140 m ring VC's car maker looks in */ \
	/* (COOP_NODEPROBE), the road heading 330; the nodes file itself disables 655 car nodes */ \
	{ "street", 250.0f, -600.0f, 11.0f, 330.0f }, \
	/* 316 m south-south-west of "street": 35 car nodes none disabled, 28 in the ring, the road heading 247 */ \
	{ "street2", 150.0f, -900.0f, 9.6f, 247.0f }, \
	/* Vice Point, 24 m off the road (car node 426.5 298.2, heading 185): 48 car nodes within 120 m none disabled, 36 in the ring, 29 ped */ \
	/* nodes within 60 m */ \
	{ "vicepoint", 450.0f, 300.0f, 12.0f, 180.0f }, \
	{ "runway", -1690.0f, -1300.0f, 15.5f, 0.0f },	/* Escobar airport, the south end of the north-south runway at x -1690: flat from y -1310 to past -1010, facing north (a canal crosses it near y -1340) */

#define COOP_HELP_FOREVER CHud::m_HelpMessageDisplayForever	// the help text stays until cleared (PRINT_HELP_FOREVER)
#define COOP_SET_HELP(text, quick, forever) CHud::SetHelpMessage(text, quick, forever)
#define COOP_HUD_FONT FONT_STANDARD	// the co-op HUD lines and waiting screen: VC's FONT_BANK is the handwriting font (no "=")
#define COOP_HUD_MASK 'X'	// a hidden address's or code's characters on the co-op screens (the HUD font's '*' is a small raised star)
#define COOP_HUD_STAR '>'	// the wanted star of VC's HUD: a character of the font below
#define COOP_HUD_STAR_FONT FONT_STANDARD
#define COOP_HUD_STAR_COLOUR 97, 194, 247	// a lit star, r, g, b
#define COOP_PANEL_LIFT 96.0f	// the co-op panel's bottom above the screen's margin, in 448-high HUD units: above VC's two-line centre messages
#define COOP_STATIC_WAITING(e) (e)->bIsStaticWaitingForCollision

// the keys: engine constants the shared files name, by co-op name (tools/coop-shared.sh check refuses a bare engine one there).
// A game without one gives a value nothing has (-1).
#define COOP_ANIM_ARREST ANIM_STD_ARREST
#define COOP_ANIM_BOAT_DRIVE ANIM_STD_BOAT_DRIVE
#define COOP_ANIM_CAR_DRIVEBY_LEFT ANIM_STD_CAR_DRIVEBY_LEFT
#define COOP_ANIM_CAR_DRIVEBY_RIGHT ANIM_STD_CAR_DRIVEBY_RIGHT
#define COOP_ANIM_CAR_DRIVE_LEFT ANIM_STD_CAR_DRIVE_LEFT
#define COOP_ANIM_CAR_DRIVE_RIGHT ANIM_STD_CAR_DRIVE_RIGHT
#define COOP_ANIM_CAR_LOOKBEHIND ANIM_STD_CAR_LOOKBEHIND
#define COOP_ANIM_CAR_SIT ANIM_STD_CAR_SIT
#define COOP_ANIM_CAR_SIT_LO ANIM_STD_CAR_SIT_LO
#define COOP_ANIM_CAR_SIT_P ANIM_STD_CAR_SIT_P
#define COOP_ANIM_CAR_SIT_P_LO ANIM_STD_CAR_SIT_P_LO
#define COOP_ANIM_FIGHT_IDLE ANIM_STD_FIGHT_IDLE
#define COOP_ANIM_HIGHIMPACT_FRONT ANIM_STD_HIGHIMPACT_FRONT
#define COOP_ANIM_IDLE ANIM_STD_IDLE
#define COOP_ANIM_IDLE_TIRED ANIM_STD_IDLE_TIRED
#define COOP_ANIM_KO_FRONT ANIM_STD_KO_FRONT
#define COOP_ANIM_NUM ANIM_STD_NUM
#define COOP_ANIM_RUN ANIM_STD_RUN
#define COOP_ANIM_RUNFAST ANIM_STD_RUNFAST
#define COOP_ANIM_WALK ANIM_STD_WALK
// standing idles' partial variations, a look either way, a chat's hands, a scratch: the std group's own order (no name of its own here)
#define COOP_ANIM_ROADCROSS ((AnimationId)153)
#define COOP_ANIM_CHAT ((AnimationId)11)
#define COOP_ANIM_XPRESS_SCRATCH ((AnimationId)152)
#define COOP_ANIM_TRANS_SCALE (1.0f/1024.0f)	// a compressed key frame's translation unit
#define COOP_CAM_PATH(i) (TheCamera.m_arrPathArray[i])	// a cutscene camera's spline i (FOV, up, source, target): its own buffer
#define COOP_CAM_DROP() 1.0f	// the cutscene camera sits this far below its splines plus the scene offset
#define COOP_ANIMGRP_PLAYER ASSOCGRP_PLAYER
#define COOP_ANIMGRP_STD ASSOCGRP_STD
// revive (coop_revive.cpp): the medic's CPR (its block streamed in, ped.ifp), else kneeling (DUCK_down); the player's top health
#define COOP_REVIVE_CPR_GROUP ((AssocGroupId)24)
#define COOP_REVIVE_CPR_ANIM ((AnimationId)214)
#define COOP_REVIVE_KNEEL_ANIM ((AnimationId)157)
#define COOP_PLAYER_MAX_HEALTH ((float)CWorld::Players[0].m_nMaxHealth)
#define COOP_WEAPON_BASEBALLBAT WEAPONTYPE_BASEBALLBAT
#define COOP_WEAPON_COLT45 WEAPONTYPE_COLT45
#define COOP_WEAPON_DETONATOR WEAPONTYPE_DETONATOR
#define COOP_WEAPON_DROWNING WEAPONTYPE_DROWNING
#define COOP_WEAPON_EXPLOSION WEAPONTYPE_EXPLOSION
#define COOP_WEAPON_FALL WEAPONTYPE_FALL
#define COOP_WEAPON_FLAMETHROWER WEAPONTYPE_FLAMETHROWER
#define COOP_WEAPON_GRENADE WEAPONTYPE_GRENADE
#define COOP_WEAPON_MOLOTOV WEAPONTYPE_MOLOTOV
#define COOP_WEAPON_RAMMEDBYCAR WEAPONTYPE_RAMMEDBYCAR
#define COOP_WEAPON_ROCKETLAUNCHER WEAPONTYPE_ROCKETLAUNCHER
#define COOP_WEAPON_RUNOVERBYCAR WEAPONTYPE_RUNOVERBYCAR
#define COOP_WEAPON_SNIPERRIFLE WEAPONTYPE_SNIPERRIFLE
#define COOP_WEAPON_TOTALWEAPONS WEAPONTYPE_TOTALWEAPONS
#define COOP_WEAPON_UNARMED WEAPONTYPE_UNARMED
#define COOP_WEAPON_UNIDENTIFIED WEAPONTYPE_UNIDENTIFIED
#define COOP_WEAPON_UZI WEAPONTYPE_UZI
#define COOP_WEAPON_UZI_DRIVEBY ((eWeaponType)42)	// plugin-sdk has the enum constant but not vc/engine/engine.h
#define COOP_MODEL_ARMY MI_ARMY
#define COOP_MODEL_BARRACKS MI_BARRACKS
#define COOP_MODEL_COOPAVATAR MI_COOPAVATAR
#define COOP_MODEL_COP MI_COP
#define COOP_MODEL_ENFORCER MI_ENFORCER
#define COOP_MODEL_FBI MI_FBI
#define COOP_MODEL_FBICAR MI_FBICAR
#define COOP_MODEL_FIREMAN MI_FIREMAN
#define COOP_MODEL_FIRETRUCK MI_FIRETRUCK
#define COOP_MODEL_GRENADE MI_GRENADE
#define COOP_MODEL_MALE01 MI_MALE01
#define COOP_MODEL_MEDIC MI_MEDIC
#define COOP_MODEL_MISSILE MI_MISSILE
#define COOP_MODEL_MOLOTOV MI_MOLOTOV
#define COOP_MODEL_MONEY MI_MONEY
#define COOP_MODEL_PICKUP_ADRENALINE MI_PICKUP_ADRENALINE
#define COOP_MODEL_PICKUP_BRIBE MI_PICKUP_BRIBE
#define COOP_MODEL_PICKUP_HEALTH MI_PICKUP_HEALTH
#define COOP_MODEL_PICKUP_INFO MI_PICKUP_INFO
#define COOP_MODEL_PICKUP_BODYARMOUR MI_PICKUP_BODYARMOUR
#define COOP_MODEL_PLAYER MI_PLAYER
#define COOP_MODEL_POLICE MI_POLICE
#define COOP_MODEL_RHINO MI_RHINO
#define COOP_MODEL_KILLFRENZY MI_PICKUP_KILLFRENZY	// a rampage's pickup
#define COOP_PICKUP_TYPES (PICKUP_PROPERTY_FORSALE + 1)	// the pickup types (plugin-sdk's ePickupType: the last one)
#define COOP_DODO_SPOTS { { 240.0f, -1272.0f, 11.0f }, { 240.0f, -1281.0f, 11.0f } }	// the Ocean View hotel
#define COOP_MODEL_SPECIAL01 MI_SPECIAL01
#define COOP_MODEL_STALLION MI_STALLION
#define COOP_MODEL_SWAT MI_SWAT
#define COOP_MOVE_NONE PEDMOVE_NONE
#define COOP_MOVE_RUN PEDMOVE_RUN
#define COOP_MOVE_SPRINT PEDMOVE_SPRINT
#define COOP_MOVE_STILL PEDMOVE_STILL
#define COOP_MOVE_WALK PEDMOVE_WALK
#define COOP_PED_ARRESTED PED_ARRESTED
#define COOP_PED_ARREST_PLAYER PED_ARREST_PLAYER
#define COOP_PED_CARJACK PED_CARJACK
#define COOP_PED_CHAT PED_CHAT
#define COOP_PED_DEAD PED_DEAD
#define COOP_PED_DIE PED_DIE
#define COOP_PED_DRAG_FROM_CAR PED_DRAG_FROM_CAR
#define COOP_PED_DRIVING PED_DRIVING
#define COOP_PED_ENTER_CAR PED_ENTER_CAR
#define COOP_PED_EXIT_CAR PED_EXIT_CAR
#define COOP_PED_FALL PED_FALL
#define COOP_PED_FLAG_PLAYER1 PED_FLAG_PLAYER1
#define COOP_PED_FLEE_ENTITY PED_FLEE_ENTITY
#define COOP_PED_FLEE_POS PED_FLEE_POS
#define COOP_PED_HANDR PED_HANDR
#define COOP_PED_IDLE PED_IDLE
#define COOP_PED_INVESTIGATE PED_INVESTIGATE
#define COOP_PED_MID PED_MID
#define COOP_PED_NONE PED_NONE
#define COOP_PED_OPEN_DOOR PED_OPEN_DOOR
#define COOP_PED_SEEK_CAR PED_SEEK_CAR
#define COOP_PED_SEEK_ENTITY PED_SEEK_ENTITY
#define COOP_PED_SEEK_POS PED_SEEK_POS
#define COOP_PED_SNIPER_MODE PED_SNIPER_MODE
#define COOP_PED_STEAL_CAR PED_STEAL_CAR
#define COOP_PED_WANDER_PATH PED_WANDER_PATH
#define COOP_EXPLOSION_CAR EXPLOSION_CAR
#define COOP_EXPLOSION_GRENADE EXPLOSION_GRENADE
#define COOP_EXPLOSION_HELI_BOMB EXPLOSION_HELI_BOMB
#define COOP_EXPLOSION_MOLOTOV EXPLOSION_MOLOTOV
#define COOP_EXPLOSION_ROCKET EXPLOSION_ROCKET
#define COOP_RADAR_NORTH_UP() (FrontEndMenuManager.m_bMenuMapActive)	// the pause menu's map: no turning with the camera
#define COOP_RADAR_SPRITE_COUNT RADAR_SPRITE_COUNT
#define COOP_RADAR_SPRITE_NONE RADAR_SPRITE_NONE
#define COOP_RADAR_TRACE_RED RADAR_TRACE_RED

// what the shared files ask about an id without knowing this engine's numbering (macros: the same bytes as the expressions they replaced)
#define CoopAnimIsStd(id) ((id) < ANIM_STD_NUM)	// in the standard group every ped has (past it: a weapon's or a scene's own group)
#define CoopAnimIsGait(id) ((id) <= ANIM_STD_IDLE)	// walk, run, sprint, idle: the move state plays them
// a car entry or exit anim (a van's rear door ones lie apart)
#define CoopAnimIsCarDoor(id) (((id) >= ANIM_STD_CAR_ALIGN_DOOR_LHS && (id) <= ANIM_STD_CAR_SHUFFLE_LO_RHS) \
	|| ((id) >= ANIM_STD_VAN_OPEN_DOOR_REAR_LHS && (id) <= ANIM_STD_VAN_GET_OUT_REAR_RHS))
// SetObjective reads the ped's m_attractor for these (an ATM, a seat, a bus stop...): a ped taken over has none on this side
#define CoopObjectiveNeedsAttractor(o) ((o) == OBJECTIVE_GOTO_ATM_ON_FOOT || (o) == OBJECTIVE_GOTO_ICE_CREAM_VAN_ON_FOOT \
	|| (o) == OBJECTIVE_GOTO_PIZZA_ON_FOOT || (o) == OBJECTIVE_GOTO_SEAT_ON_FOOT || (o) == OBJECTIVE_GOTO_SHELTER_ON_FOOT \
	|| (o) == OBJECTIVE_GOTO_BUS_STOP_ON_FOOT)
// a run into a wall, falling, the gestures of a wait and a turn on the spot: what an engine starts by itself on any ped that is bumped, stopped or in the air
#define COOP_ANIM_IS_FALL(id) ((id) == ANIM_STD_HIT_WALL || (id) == ANIM_STD_XPRESS_SCRATCH || (id) == ANIM_STD_ROADCROSS \
	|| (id) == ANIM_STD_TURN_180 || ((id) >= ANIM_STD_FALL && (id) <= ANIM_STD_FALL_COLLAPSE))
#define CoopAnimIsDeathPose(id) (((id) >= ANIM_STD_KO_FRONT && (id) <= ANIM_STD_HIGHIMPACT_RIGHT) || (id) == ANIM_STD_HIT_FLOOR \
	|| (id) == ANIM_STD_HIT_FLOOR_FRONT || (id) == ANIM_STD_FALL_COLLAPSE || (id) == ANIM_STD_DROWN)
#define CoopAnimIsFight(id) ((id) >= ANIM_STD_FIGHT_IDLE && (id) <= ANIM_STD_PARTIAL_PUNCH)
#define CoopAnimHitByGun(dir) (ANIM_STD_HITBYGUN_FRONT + (dir))	// the flinch of a shot from front, left, back, right (0-3)
#define CoopAnimHighImpact(dir) (ANIM_STD_HIGHIMPACT_FRONT + (dir))	// the knock-down, same directions
// a bullet weapon (a hit's kind 2: the hit player flinches)
#define CoopWeaponIsGun(w) (((w) >= WEAPONTYPE_COLT45 && (w) <= WEAPONTYPE_LASERSCOPE) || (w) == WEAPONTYPE_M60 \
	|| (w) == WEAPONTYPE_MINIGUN)
// a blow (a hit's kind 1: the hit player defends or falls): VC's fists, clubs and blades
#define CoopWeaponIsMelee(w) ((w) >= WEAPONTYPE_UNARMED && (w) <= WEAPONTYPE_CHAINSAW)
#define CoopMoveOK(ms) ((ms) >= PEDMOVE_STILL && (ms) <= PEDMOVE_SPRINT)	// a move state off the wire
// CoopGait's inverse: idle, walk, run, sprint. Not PEDMOVE_STILL + g: VC's eMoveState has PEDMOVE_JOG between walk and run (no gait
// of its own), so run came out as JOG and sprint as RUN (a host ped sprinting in PED_ATTACK ran on the guest)
#define CoopMoveOfGait(g) ((g) == 0 ? PEDMOVE_STILL : (g) == 1 ? PEDMOVE_WALK : (g) == 2 ? PEDMOVE_RUN : PEDMOVE_SPRINT)
// a ped that gets out without shutting the door (it flees); the seat list carries it
#define CoopLeavesDoorOpen(p) PedLeavesDoorOpen(p)
#define CoopTestLeaveOpen(p) PedFleesAfterExitSet(p, true)	// the tests: it gets out like that
// a seated ped a script made safe from shots (VC: SET_CHAR_CAN_BE_SHOT_IN_VEHICLE 0); the seat list carries it
#define CoopOccShielded(p) (!(p)->bCanBeShotInVehicle)
#define CoopOccShield(p, on) do{ if((p)->bCanBeShotInVehicle == (on)){ (p)->bCanBeShotInVehicle = !(on); \
	printf("[COOP] seated mirror ped (model %d) safe from shots: %d\n", (p)->GetModelIndex(), (int)(on)); } }while(0)
// the guest's projectiles the host shows in flight (CoopProj); a remote grenade lies there until it is set off
#define CoopProjSent(t) ((t) == WEAPONTYPE_GRENADE || (t) == WEAPONTYPE_MOLOTOV || (t) == WEAPONTYPE_ROCKETLAUNCHER \
	|| (t) == WEAPONTYPE_ROCKET || (t) == WEAPONTYPE_TEARGAS || (t) == WEAPONTYPE_DETONATOR_GRENADE)
#define CoopProjModel(t) ((t) == WEAPONTYPE_MOLOTOV ? MI_MOLOTOV : ((t) == WEAPONTYPE_ROCKETLAUNCHER \
	|| (t) == WEAPONTYPE_ROCKET) ? MI_MISSILE : (t) == WEAPONTYPE_TEARGAS ? MI_TEARGAS : MI_GRENADE)
// an object no script made that the world list carries all the same: a police spike strip's segments (the guest saw none)
#define CoopWorldObjToo(o) ((o)->ObjectCreatedBy == CONTROLLED_SUB_OBJECT && (o)->GetModelIndex() == MI_PLC_STINGER)
#define COOP_ONSCN_MORE 2	// on-screen counters past the first (TextHeader.more): the engine has three
#define COOP_WEATHER_MAX 6	// extra sunny (4), hurricane (5), extra colours (6)
#define COOP_ONSCN_COUNTER_N(i) (CUserDisplay::OnscnTimer.m_sCounters[1 + (i)])
#define CoopOwnCounters() (guest.game.raceHud)	// Hotring shows the guest its own laps and place in counters 2 and 3 (GuestRaceFrame)
// WorldObj.flags bits 8-13: the area a script object shows in (SET_OBJECT_AREA_VISIBLE: the guest's copy showed in every area)
#define CoopObjAreaBits(o) (((o)->m_area & WOF_AREA_MASK) << WOF_AREA_SHIFT)
#define CoopObjSetArea(o, flags) do{ int8 a_ = (int8)(((flags) >> WOF_AREA_SHIFT) & WOF_AREA_MASK); if((o)->m_area != a_){ (o)->m_area = a_; \
	printf("[COOP] world object model %d shows in area %d\n", (o)->GetModelIndex(), a_); } }while(0)
// vc/animguard.cpp: a reference of ours on the animation blocks somebody plays from, looked at anew every frame; Hold: at once
void AnimGuardFrame(bool linked);
void AnimGuardHold(int block);
void GameHeliSmokes(class CVehicle *v, bool on);
bool GameIsGuestTaxi(class CVehicle *v);	// host: the shortcut taxi that waits for the guest
void GameVehBitApply(class CVehicle *v, bool on);
void GameGearGuard(class CVehicle *v);	// sync.cpp: a car's or bike's current gear back into 0..nNumberOfGears (logged once a car)
// NpcVeh.vflags 128: MAKE_HELI_COME_CRASHING_DOWN (the host's copy falls and blows up, the mirror only smokes), or, on a Kaufman cab, the
// shortcut taxi for the guest
#define CoopVehGameBit(v) ((v)->IsCar() && (((CAutomobile*)(v))->bHeliDestroyed || GameIsGuestTaxi(v)))
#define CoopVehGameBitApply(v, on) GameVehBitApply(v, on)
#define CoopCopCarToo(m) ((m) == MI_VICECHEE)	// police car models past the five keyed ones: the vice squad's Cheetah
// NpcPed.entryBits bit 4: SET_CHAR_NEVER_TARGETTED (the guest's auto-aim skips the mirror too)
#define CoopPedGameBit(p) ((p)->bNeverEverTargetThisPed)
#define CoopPedGameBitApply(p, on) do{ if((p)->bNeverEverTargetThisPed != (on)){ (p)->bNeverEverTargetThisPed = (on); \
	printf("[COOP] mirror ped never targetted: %d\n", (int)(on)); } }while(0)
// NpcPed.fade's high byte: 1 + the body part shot or cut off a ped (its neck or stump bleeds)
#define CoopPedLostPart(p) ((p)->m_bodyPartBleeding >= 0 ? 1 + (p)->m_bodyPartBleeding : 0)
#define CoopPedLosePart(p, part) do{ int n_ = (int)(part) - 1; if(n_ >= 0 && n_ < PED_NODE_MAX && (p)->m_bodyPartBleeding != n_){ \
	(p)->bBodyPartJustCameOff = true; (p)->m_bodyPartBleeding = n_; printf("[COOP] mirror ped (model %d) lost body part %d\n", \
	(p)->GetModelIndex(), n_); } }while(0)
// the mouse follow camera's Beta that puts it behind a ped of heading h: VC's Front is -(cos Beta, sin Beta)
#define COOP_MOUSECAM_BETA_BEHIND(h) ((h) - 1.5707963f)
#define COOP_MOUSECAM_ALPHA_UP 1.0f	// the mouse follow camera's Alpha per radian of upward look (test aimlock)

// ---- CCoop members only this game has, free functions (coop.h keeps the ones both games share)
// VC, guest: its player's car drew a prostitute that is the host's: taken over, so her whole approach runs in the game whose player she
// goes to (true: wait, she is not this game's yet)
bool GameGuestSolicit(class CPed *p);
// VC, host: GET_WHEELIE_STATS found nothing of the host's: the guest's last stunt results, once (EV_GAME 1)
void GameGuestStunt(int32 *params);
// VC, ATTACH_CHAR_TO_CAR of the host's player: the guest rides beside it, not on the other side: the host's gun covers one side of the vehicle
// only (attach type 1 left, 3 right, a turn limit under a half turn), so a mission flown for it keeps every target on that side
inline bool CoopRideBeside(int type, float limitDeg) { return (type == 1 || type == 3) && limitDeg < 180.0f; }
#define COOP_RIDE_BESIDE_M 1.2f	// how far behind the host: the next door of the helicopter
// guest num's place on it: the second player beside the host or on the other side, the third on the side the second is not, the fourth behind
// the third or the second; mirrored: on the side the host is not
inline CVector
CoopRideOff(const CVector &off, bool beside, int num, bool *mirrored)
{
	*mirrored = num == 2 ? !beside : num == 3 ? beside : true;
	bool behind = num == 2 ? beside : num == 3 ? !beside : true;
	return CVector(*mirrored ? -off.x : off.x, off.y - (behind ? COOP_RIDE_BESIDE_M : 0.0f), off.z);
}
void GameHostRides(class CVehicle *v, const CVector &off, int type, float limitDeg);	// host: the script attached the host's player to v
// VC, host: the guest holds a gun on this ped (IS_PLAYER_TARGETTING_CHAR: a store's clerk held up)
bool GameGuestTargets(class CPed *ped);
// VC: the local player collected an asset's revenue (the pickup stays): the other game empties its copy
void GameAssetCollected(class CPickup *p);
// VC: Tommy's cellphone (the main script's "cell" thread): either player answers; the call's texts are the answerer's, its voice positional for the other
bool GameCellKey(void *script, bool hostPressed);	// IS_BUTTON_PRESSED 0 4: the guest's key too, and who pressed it takes the call
// the call's checks on the player (0 on foot, 1 drowning, 2 playing, 3 can start a mission) for whoever has it
bool GameCellCheck(void *script, int what, class CPed *ped, bool def);
// SET_CHAR_ANSWERING_MOBILE: true when the guest's own player does it (not the host's ped)
bool GameCellAnswering(void *script, class CPed *ped, bool on);
void GameCellAudio(void *script, int slot);	// LOAD_MISSION_AUDIO in the call
bool GameLiftFade(class CRunningScript *s, bool out);	// host, DO_FADE: the fade of the host's own ride in a rooftop lift
void GameGuestLifted(class CRunningScript *s, const CVector &to);	// host: this script moves the guest; a rooftop lift does not take it again at once
bool GameGuestLiftWaits(class CRunningScript *s, const CVector &spot);	// host: this locate is the way back of the rooftop lift that set the guest down
void HostLiftFrame(void);	// host: lets that guest ride back once it is off the spot
bool GameDoorRidesTo(const class CVector &pos);	// host: an interior door that takes the player's vehicle along puts it there
bool GameHostInLift(class CRunningScript *s);	// host: this script is taking the host, and not the guest, through a rooftop lift
void GamePizzaOver(void);	// VC, host: no pizza run (or no link): the markers back to the shop go
void GameCellTextFor(void *script);	// host: before each command
// VC: the local pillion's shot flies where its camera looks (CWeapon::FireInstantHit)
bool GamePillionShotTarget(class CEntity *shooter, const CVector &from, CVector &target, float range);
bool GamePillionAiming(void);	// VC: the local player aims from a bike's pillion seat or a car's passenger seat (the HUD draws the crosshair)
int GameSeatSide(void);	// VC: that seat: 0 a bike's pillion, 1 a car's left window, -1 its right
// VC: a pillion's aim IK angles (CPed::AimGun): less its drive-by pose's own turn
void GameSeatAim(class CPed *p, float &yaw, float &pitch);
// VC: after the aim IK, the pillion's arm turned at the shoulder until the barrel points along the aim
void GameSeatAimArm(class CPed *p);
// host: guest c's RC car (nil: none), and whose RC car this is (-1: no guest's)
class CVehicle *CoopRcOf(int c);
int CoopRcOwner(class CVehicle *v);
// the engine's two unnamed player-control locks: SAFE is the one MakePlayerSafe and a script's hold put on (the other player's ctrlLock), SCRIPT
// the one SET_PLAYER_CONTROL puts on
#define COOP_PLAYERCONTROL_SAFE PLAYERCONTROL_UNK8
#define COOP_PLAYERCONTROL_SCRIPT PLAYERCONTROL_UNK10
