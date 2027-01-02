// script.cpp -- Vice City 1.0: what the host's script commands tell the guest (the CCoop lines inside the command handlers of
// Script*.cpp). Own code, as III's iii/script.cpp: every command passes GameScriptCommand, which reads the command's number and
// arguments at the script's position before the original handler runs, lets it run (or not) and records the event. A check's result
// is changed through the compare hook (cmpFilter: the raw result before the NOT bit changes the value it hands UpdateCompareFlag).
#include "engine.h"
#include "coop.h"
#include "coop_game.h"
#include "../core/src/game.h"
#include "../core/src/patch.h"
#include "opcodes.h"
#include <ctype.h>
#define COOP_VAULT_M 8.0f	// a player within this of the bank's vault is in it (metres)

struct Cmd { uint16 op; uint8 n, key; };	// n arguments; key: an 8-byte name stands 1 = before them, 2 = after them
static const Cmd cmds[] = {	// the handlers with a co-op line (their argument counts read from the exe's command table)
	{OP_SHAKE_CAM, 1}, {OP_SET_PLAYER_COORDINATES, 4}, {OP_ADD_AMMO_TO_PLAYER, 3}, {OP_POINT_CAMERA_AT_PLAYER, 3},
	{OP_POINT_CAMERA_AT_CAR, 3},
	{OP_POINT_CAMERA_AT_CHAR, 3},
	{OP_RESTORE_CAMERA, 0},
	{OP_SET_TIME_SCALE, 1},
	{OP_SET_FIXED_CAMERA_POSITION, 6},
	{OP_POINT_CAMERA_AT_POINT, 4},
	{OP_DO_FADE, 2}, {OP_DELETE_CAR, 1},
	{OP_OVERRIDE_NEXT_RESTART, 4},
	{OP_CANCEL_OVERRIDE_RESTART, 0},
	{OP_DRAW_SHADOW, 10},
	{OP_SET_PLAYER_HEADING,
	2}, {OP_IS_PLAYER_TOUCHING_OBJECT, 2}, {OP_SET_PLAYER_AMMO, 3}, {OP_ADD_ONE_OFF_SOUND, 4}, {OP_ADD_CONTINUOUS_SOUND, 4},
		{OP_REMOVE_SOUND, 1},
	{OP_GIVE_WEAPON_TO_PLAYER, 3},
	{OP_GET_CHAR_WEAPON_IN_SLOT, 2},
	{OP_CREATE_PICKUP_WITH_AMMO, 6},
	{OP_SET_PLAYER_CONTROL, 2},
	{OP_SET_CURRENT_PLAYER_WEAPON, 2},
	{OP_STORE_WANTED_LEVEL, 1},
	{OP_SET_CHAR_OBJ_KILL_PLAYER_ON_FOOT,
	2}, {OP_SET_CHAR_OBJ_KILL_PLAYER_ANY_MEANS, 2}, {OP_SET_CHAR_OBJ_FLEE_PLAYER_ON_FOOT_TILL_SAFE, 2},
		{OP_SET_CHAR_OBJ_FLEE_PLAYER_ON_FOOT_ALWAYS, 2},
	{OP_SET_CHAR_OBJ_GOTO_PLAYER_ON_FOOT, 2},
	{OP_SET_CHAR_OBJ_LEAVE_CAR, 2},
	{OP_SET_CHAR_OBJ_ENTER_CAR_AS_PASSENGER, 2},
	{OP_SET_CHAR_OBJ_ENTER_CAR_AS_DRIVER,
	2}, {OP_SET_PLAYER_AS_LEADER, 2}, {OP_SET_CAR_HEAVY, 2}, {OP_SET_POLICE_IGNORE_PLAYER, 2, 2}, {OP_GENERATE_RANDOM_INT_IN_RANGE, 2},
	{OP_SET_CHAR_OBJ_GOTO_COORD_ON_FOOT, 3},
		{OP_TURN_CHAR_TO_FACE_CHAR,
	2}, {OP_TURN_PLAYER_TO_FACE_CHAR, 2}, {OP_PLAYER_LOOK_AT_CHAR_ALWAYS, 2},
	{OP_STOP_PLAYER_LOOKING, 1}, {OP_TURN_CHAR_TO_FACE_PLAYER, 2}, {OP_HAS_PICKUP_BEEN_COLLECTED, 1},
	{OP_APPLY_BRAKES_TO_PLAYERS_CAR, 2}, {OP_SET_PLAYER_HEALTH, 2},
		{OP_SET_CHAR_HEALTH,
	2}, {OP_SET_CAR_HEALTH, 2}, {OP_CHAR_LOOK_AT_PLAYER_ALWAYS, 2}, {OP_LOAD_SPECIAL_CHARACTER, 1, 2}, {OP_SET_CUTSCENE_OFFSET, 3},
		{OP_DRAW_CORONA, 9},
	{OP_DRAW_LIGHT, 6},
	{OP_IS_PLAYER_PLAYING, 1},
	{OP_SET_CAN_RESPRAY_CAR, 2},
	{OP_UNLOAD_SPECIAL_CHARACTER, 1},
	{OP_CREATE_OBJECT_NO_OFFSET, 0},
	{OP_SWITCH_WIDESCREEN, 1},
	{OP_SET_CAR_PROOFS, 6},
	{OP_SET_SWAT_REQUIRED, 1},
	{OP_SET_FBI_REQUIRED, 1},
	{OP_SET_ARMY_REQUIRED, 1},
	{OP_IS_CAR_ON_SCREEN, 1},
	{OP_IS_CHAR_ON_SCREEN, 1},
	{OP_GET_RANDOM_CHAR_IN_ZONE, 3, 1},
	{OP_IS_PLAYER_SHOOTING, 1},
	{OP_LOAD_CUTSCENE, 0, 1},
	{OP_CREATE_CUTSCENE_OBJECT, 1},
	{OP_SET_CUTSCENE_ANIM, 1, 2},
	{OP_START_CUTSCENE, 0},
	{OP_CLEAR_CUTSCENE, 0},
	{OP_RESTORE_CAMERA_JUMPCUT, 0},
	{OP_IS_PROJECTILE_IN_AREA, 6},
	{OP_LOAD_SPECIAL_MODEL, 1, 2},
	{OP_IS_CHAR_IN_PLAYERS_GROUP, 2},
	{OP_ANCHOR_BOAT, 2},
	{OP_SET_CAMERA_ZOOM, 1},
	{OP_SET_PLAYER_NEVER_GETS_TIRED, 2},
	{OP_SET_PLAYER_VISIBLE, 2},
	{OP_UNDRESS_CHAR, 1, 2},
	{OP_DRESS_CHAR, 1},
	{OP_ADD_ARMOUR_TO_PLAYER, 2},
	{OP_START_KILL_FRENZY, 8, 1},
	{OP_WARP_PLAYER_INTO_CAR, 2},
	{OP_SET_CAMERA_BEHIND_PLAYER, 0},
	{OP_GIVE_PLAYER_DETONATOR, 0},
	{OP_LOAD_ALL_MODELS_NOW, 0},
	{OP_DRAW_SPRITE, 9},
	{OP_DRAW_RECT, 8},
	{OP_LOAD_SPRITE, 1, 2},
	{OP_LOAD_TEXTURE_DICTIONARY, 0, 1}, {OP_REMOVE_TEXTURE_DICTIONARY, 0}, {OP_PLAY_MISSION_PASSED_TUNE, 1}, {OP_SET_CAR_WATERTIGHT, 2}, {OP_SET_CAR_STATUS, 2},
	{OP_SET_CAR_HEADING, 2}, {OP_SET_CAR_COORDINATES, 4},
	{OP_ADD_MOVING_PARTICLE_EFFECT, 12}, {OP_DRAW_SPHERE, 4}, {OP_POLICE_RADIO_MESSAGE, 3}, {OP_SET_CAR_STRONG, 2}, {OP_SWITCH_RUBBISH, 1},
	{OP_REMOVE_ALL_PLAYER_WEAPONS, 1}, {OP_SET_EVERYONE_IGNORE_PLAYER, 2}, {OP_IS_COLLISION_IN_MEMORY, 1}, {OP_SET_WANTED_MULTIPLIER, 1},
	{OP_SET_CAMERA_IN_FRONT_OF_PLAYER, 0},
	{OP_LOAD_SCENE, 3},
	{OP_LOAD_MISSION_AUDIO, 1, 2},
	{OP_PLAY_MISSION_AUDIO, 1},
	{OP_SET_MISSION_AUDIO_POSITION, 4},
	{OP_ACTIVATE_SAVE_MENU, 0}, {OP_FLASH_HUD_OBJECT, 1}, {OP_SET_UPSIDEDOWN_CAR_NOT_DAMAGED, 2}, {OP_CAN_PLAYER_START_MISSION, 1},
	{OP_MAKE_PLAYER_SAFE_FOR_CUTSCENE, 1},
	{OP_SET_ALL_CARS_CAN_BE_DAMAGED, 1},
	{OP_LOAD_COLLISION, 1},
	{OP_SET_DRUNK_INPUT_DELAY, 2},
	{OP_CLEAR_MISSION_AUDIO, 1},
	{OP_SET_GET_OUT_OF_JAIL_FREE, 2},
	{OP_SET_FREE_HEALTH_CARE, 2},
	{OP_LOAD_AND_LAUNCH_MISSION_INTERNAL, 1},
	{OP_SET_NEAR_CLIP, 1},
	{OP_SET_RADIO_CHANNEL, 2},
	{OP_FORCE_RAIN, 1},
	{OP_START_CREDITS, 0},
	{OP_STOP_CREDITS, 0},
	{OP_CREATE_SINGLE_PARTICLE, 8},
	{OP_SET_MUSIC_DOES_FADE, 1},
	{OP_PLAY_END_OF_GAME_TUNE, 0},
	{OP_STOP_END_OF_GAME_TUNE, 0}, {OP_SET_SCRIPT_FIRE_AUDIO, 2}, {OP_MAKE_CRAIGS_CAR_A_BIT_STRONGER, 2}, {OP_LOAD_END_OF_GAME_TUNE, 0},
	{OP_IS_PLAYER_TARGETTING_CHAR, 2},
	{OP_SET_INTERPOLATION_PARAMETERS, 2},
	{OP_ATTACH_CHAR_TO_CAR, 8},
	{OP_DETACH_CHAR_FROM_CAR, 1},
	{OP_REMOVE_ALL_CHAR_WEAPONS,
	1}, {OP_GET_POSITION_OF_ANALOGUE_STICKS, 1}, {OP_GET_AMMO_IN_PLAYER_WEAPON, 2}, {OP_SET_CAR_FORWARD_SPEED, 2}, {OP_SET_AREA_VISIBLE, 1},
		{OP_SET_CUTSCENE_ANIM_TO_LOOP, 0, 1},
	{OP_SET_CHAR_OBJ_WALK_TO_CHAR, 2}, {OP_SET_CHAR_OBJ_AIM_GUN_AT_CHAR, 2}, {OP_SWITCH_SECURITY_CAMERA, 1}, {OP_DRAW_WEAPONSHOP_CORONA, 9},
	{OP_FREEZE_CHAR_POSITION, 2},
	{OP_SET_CHAR_DROWNS_IN_WATER, 2},
	{OP_SET_HELI_STABILISER, 2},
	{OP_SHUT_PLAYER_UP, 2},
	{OP_SET_PLAYER_MOOD, 3},
	{OP_ATTACH_CHAR_TO_OBJECT, 8},
	{OP_GET_WHEELIE_STATS, 1},
	{OP_SWITCH_LIFT_CAMERA, 1},
	{OP_FREEZE_CAR_POSITION, 2},
	{OP_HAS_CHAR_BEEN_DAMAGED_BY_CHAR, 2},
	{OP_IS_CHAR_DROWNING_IN_WATER, 1},
	{OP_DISABLE_CUTSCENE_SHADOWS, 0},
	{OP_ATTACH_CUTSCENE_OBJECT_TO_BONE, 3},
	{OP_ATTACH_CUTSCENE_OBJECT_TO_COMPONENT, 2, 2},
	{OP_SET_CHAR_ANSWERING_MOBILE, 2}, {OP_SET_PLAYER_DRUNKENNESS, 2}, {OP_SET_CAN_BURST_CAR_TYRES, 2}, {OP_FIRE_HUNTER_GUN, 1},
	{OP_ATTACH_CUTSCENE_OBJECT_TO_VEHICLE, 2},
	{OP_LOAD_MISSION_TEXT, 0, 1},
	{OP_ENSURE_PLAYER_HAS_DRIVE_BY_WEAPON, 2},
	{OP_LOAD_UNCOMPRESSED_ANIM, 0, 1},
	{OP_FREEZE_CAR_POSITION_AND_DONT_LOAD_COLLISION, 2},
	{OP_PLAY_ANNOUNCEMENT, 1},
	{OP_SET_PLAYER_IS_IN_STADIUM, 1},
	{OP_DISPLAY_RADAR, 1},
	{OP_ADD_BIG_GUN_FLASH,
	6}, {OP_CREATE_DUST_EFFECT_FOR_CUTSCENE_HELI, 3}, {OP_DISARM_CAR_BOMB, 1}, {OP_IS_PLAYER_DEAD, 1}, {OP_HAS_PLAYER_BEEN_ARRESTED, 1},
		{OP_IS_POINT_ON_SCREEN,
	4}, {OP_IS_PLAYER_IN_CAR, 2}, {OP_IS_PLAYER_PRESSING_HORN, 1}, {OP_HAS_CHAR_SPOTTED_PLAYER, 2}, {OP_IS_BUTTON_PRESSED, 2},
		{OP_ALTER_WANTED_LEVEL, 2},
	{OP_ALTER_WANTED_LEVEL_NO_DROP, 2}, {OP_IS_WANTED_LEVEL_GREATER, 2},
	{OP_CLEAR_WANTED_LEVEL, 1}, {OP_TERMINATE_THIS_SCRIPT, 0}, {OP_CREATE_CHAR_INSIDE_CAR, 3},
	{OP_WARP_PLAYER_FROM_CAR_TO_COORD, 4},
	{OP_CREATE_CAR, 4},
	{OP_STORE_CAR_CHAR_IS_IN, 1},
	{OP_STORE_CAR_CHAR_IS_IN_NO_SAVE, 1},
	{OP_STORE_CAR_PLAYER_IS_IN, 1},
	{OP_STORE_CAR_PLAYER_IS_IN_NO_SAVE, 1},
	{OP_IS_PLAYER_WEARING, 1, 2},
	{OP_IS_CHAR_IN_CAR, 2},
	{OP_IS_CHAR_IN_ANY_CAR, 1},
	{OP_IS_CAR_DEAD, 1},
	{OP_IS_PLAYER_SITTING_IN_CAR, 2},
	{OP_IS_PLAYER_SITTING_IN_ANY_CAR, 1},
	{OP_IS_CHAR_SITTING_IN_CAR, 2},
	{OP_IS_CHAR_SITTING_IN_ANY_CAR, 1},
	{OP_IS_CHAR_ON_FOOT, 1},
	{OP_IS_CHAR_IN_ANY_BOAT, 1},
	{OP_IS_CHAR_IN_ANY_HELI, 1},
	{OP_IS_CHAR_IN_ANY_PLANE, 1},
	{OP_IS_CHAR_IN_ANY_POLICE_VEHICLE, 1}, {OP_CREATE_CHAR_AS_PASSENGER, 4},
};

static int32 *const params = (int32 *)ADDR_ScriptParams;	// CTheScripts::ScriptParams
// the check running and its raw result
static CRunningScript *cmpScript;
static int cmpOp;
static int32 cmpP[12];
static bool cmpRaw, cmpSeen;
bool GameCompareFilter(bool raw);	// hooks.cpp's CmpHook asks this
bool IsPlayerCheckCommand(int32 c);	// hooks.cpp
void WarpPlayerOutOfCar(CPlayerPed *ped);	// own.cpp
static CVector
Ground(const int32 *p)
{
	CVector v = *(CVector *)p;
	if(v.z <= -100.0f) v.z = CWorld::FindGroundZForCoord(v.x, v.y);
	return v;
}
// CRunningScript::CollectParameters
static void
Collect(CRunningScript *s, uint32 *ip, int n)
{
	exe::RunningScriptCollectParameters(s, ip, n);
}
// StoreParameters: the arguments at ip are variables: type 2 a global (ScriptSpace + int16), 3 a local (the script's m_anLocalVariables)
static void Store(CRunningScript *s, uint32 *ip, int n, const int32 *v)
{
	for(int i = 0; i < n; i++){
		uint8 *a = &CTheScripts::ScriptSpace[*ip];
		int16 idx = *(int16 *)(a + 1);
		*ip += 3;
		if(a[0] == 2) *(int32 *)&CTheScripts::ScriptSpace[idx] = v[i];
		else if(a[0] == 3) s->m_anLocalVariables[idx] = v[i];
	}
}
static int32 *
VarAt(CRunningScript *s, uint32 ip)
{
	uint8 *a = &CTheScripts::ScriptSpace[ip];
	int16 idx = *(int16 *)(a + 1);
	return a[0] == 2 ? (int32 *)&CTheScripts::ScriptSpace[idx] : a[0] == 3 ? &s->m_anLocalVariables[idx] : nil;
}
static CPed *PedAt(int32 h) { return h >= 0 ? CPools::GetPedPool()->GetAt(h) : nil; }
static CVehicle *VehAt(int32 h) { return h >= 0 ? CPools::GetVehiclePool()->GetAt(h) : nil; }
static bool In(CPed *p, int kind)	// 0 any car, 1 boat, 2 heli, 3 plane, 4 police
{
	if(!p || !p->bInVehicle || !p->m_pMyVehicle) return false;
	// CVehicle::GetVehicleAppearance
	CVehicle *v = p->m_pMyVehicle;
	int app = exe::VehicleGetVehicleAppearance(v);
	// VEHICLE_APPEARANCE_PLANE 3, HELI 4, BOAT 5
	return kind == 0 || (kind == 1 && app == 5) || (kind == 2 && app == 4) || (kind == 3 && app == 3)
		|| (kind == 4 && exe::VehicleIsLawEnforcementVehicle(v));
}

// A store holdup (SHOP1-5, HARD3: IS_PLAYER_TARGETTING_CHAR $2 on the clerk) makes wanted whoever held the clerk up: the script's
// ALTER_WANTED_LEVEL_NO_DROP $2 reached the host in the exe and the guest in the shared after-case, so a holdup by one player gave the
// other the stars too, anywhere on the map. Both players on the same clerk: both. Kept per script until it asks of another clerk.
struct Holdup {
	CRunningScript *s;
	char name[8];	// a script slot is reused: another script there starts clean
	int32 clerk;
	uint8 robbers;	// 1 the host, 2 the guest
};
static Holdup holdups[8];
static Holdup *
HoldupOf(CRunningScript *s, bool make)
{
	Holdup *free = nil;
	for(Holdup &h : holdups){
		if(h.s == s && memcmp(h.name, s->m_abScriptName, 8) == 0) return &h;
		if((!h.s || h.s == s) && !free) free = &h;
	}
	if(free && make){
		free->s = s;
		memcpy(free->name, s->m_abScriptName, 8);
		free->robbers = 0;
	}
	return make ? free : nil;
}
static void
HoldupNote(CRunningScript *s, int32 clerk, bool host, bool guest)
{
	if(s->m_bIsMissionScript || !CCoop::IsHostLinked()) return;
	Holdup *h = HoldupOf(s, host || guest);
	if(!h) return;
	if(h->clerk != clerk) h->robbers = 0;
	h->clerk = clerk;
	uint8 was = h->robbers;
	h->robbers |= (host ? 1 : 0) | (guest ? 2 : 0);
	if(h->robbers != was)	// always on, once per robber
		printf("[COOP] %.8s: clerk %d held up by %s\n", s->m_abScriptName, clerk,
			h->robbers == 3 ? "both players" : h->robbers == 2 ? "the guest" : "the host");
}
// the robbers of this script's holdup, 0 none (everyone's, as before)
static uint8
HoldupRobbers(CRunningScript *s)
{
	// the ambient bank vault (AMBBANK: LOCATE_PLAYER_ANY_MEANS_3D in a 4 m box, then 4 stars): whoever stands in it, not both players
	if(memcmp(s->m_abScriptName, "AMBBANK", 8) == 0 && GameScriptKnown()){
		const CVector vault(-926.81f, -327.838f, 13.3894f);
		CPed *hp = CCoop::RealHostPed(), *g = CCoop::GuestStandIn();
		uint8 in = (hp && (hp->GetPosition() - vault).Magnitude() < COOP_VAULT_M ? 1 : 0)
		| (g && (g->GetPosition() - vault).Magnitude() < COOP_VAULT_M ? 2 : 0);
		return in ? in : 3;	// neither found there: as before
	}
	Holdup *h = s->m_bIsMissionScript ? nil : HoldupOf(s, false);
	return h ? h->robbers : 0;
}

// the raw result of a check the original handler computed, changed handler changes its value
bool
GameCompareFilter(bool raw)
{
	if(!cmpScript) return raw;
	CRunningScript *s = cmpScript;
	int32 *P = cmpP;
	cmpSeen = true;
	cmpRaw = raw;
	switch(cmpOp){
	case OP_IS_BUTTON_PRESSED:
		if(P[0] == 0 && P[1] == 16 && CCoop::GuestCrossPressed()) raw = true;
		if(P[0] == 0 && (CCoop::GuestShopping() || CCoop::guestButtons)) raw = CCoop::GuestButton(P[1]);
		else if(P[0] == 0 && (P[1] == 19 || P[1] == 14) && GameScriptKnown()) raw = CCoop::MissionKey(s, raw);
		if(P[0] == 0 && P[1] == 4) raw = GameCellKey(s, raw);
		break;
	// the copy of the guest's car as the guest's game saw it
	case OP_IS_CAR_IN_AIR_PROPER: {
		CVehicle *v = VehAt(P[0]);
		if(v) raw = CCoop::ScriptCarInAir(v, raw);
		break;
	}
	// in a side job both players'
	case OP_IS_PLAYER_PLAYING:
		raw = CCoop::ScriptPlayerPlaying(GameCellCheck(s, 2, nil, raw));
		break;
	case OP_CAN_PLAYER_START_MISSION:
		raw = CCoop::MissionStartTogether(s, GameCellCheck(s, 3, CWorld::Players[P[0]].m_pPed, raw));	// a mission: both players together
		break;
	case OP_IS_COLLISION_IN_MEMORY: {	// the host's island, or (linked) the guest's; a side job's its player's
		CVector at = FindPlayerPed()->GetPosition();
		raw = CCoop::SideOwned() ? CTheZones::GetLevelFromPosition(&at) == P[0] : CCoop::ScriptIslandHere(P[0]);
		break;
	}
	case OP_IS_CHAR_ON_FOOT:
		raw = GameCellCheck(s, 0, PedAt(P[0]), raw);
		break;
	case OP_IS_CHAR_DROWNING_IN_WATER:
		raw = GameCellCheck(s, 1, PedAt(P[0]), raw);
		break;
	case OP_IS_PLAYER_TARGETTING_CHAR: {	// the host's own aim, or the guest's (both noted: a holdup's stars are its robbers')
		CPed *p = PedAt(P[1]);
		bool byGuest = p && GameGuestTargets(p);
		HoldupNote(s, P[1], raw, byGuest);
		raw = raw || byGuest;
		break;
	}
	}
	cmpRaw = raw;
	return raw;
}

static CPlayerPed *collPlayer;	// a SET_COLL_OBJ_*_PLAYER command's player while its handler runs
typedef void (__thiscall *SetObjFn)(CPed *, int, void *);
static SetObjFn setObjective;
static void __fastcall SetObjectiveHook(CPed *p, void *, int obj, void *target)
{
	if(collPlayer && target == (void *)collPlayer) target = CCoop::NearerPlayer(p, collPlayer);
	setObjective(p, obj, target);
}
// GET_RANDOM_CHAR_IN_ZONE of a side job: the fare comes near its driver (CCoop::SideFareCentre)
static uint32 doorRideFrom;	// since when a door script waits for the guest's vehicle with the host aboard (0: not)
static bool fareNear;
static CVector farePos;
// the security desks (main script SECURI: the golf club, the airport) take the weapons of the player who passed their check and lay them
// out as pickups, that player's alone: the guest's slots are read from its packets and their pickups made in its game; the host's are not
// listed to the guest. Handled whole here (r: the command's result): the shared after-cases would take and give the other player's too
static bool
Confiscation(CRunningScript *s, int op, const int32 *P, uint32 ip, int8 (*run)(CRunningScript *), int8 *r)
{
	if(!CCoop::IsHostLinked() || !s->m_coop.player || !GameScriptKnown() || _stricmp(s->m_abScriptName, "securi") != 0) return false;
	bool forGuest = s->m_coop.player == 2;
	switch(op){
	case OP_GET_CHAR_WEAPON_IN_SLOT: {
		if(!forGuest || PedAt(P[0]) != CWorld::Players[0].m_pPed || P[1] < 1 || P[1] > COOP_WEAPON_SLOTS) return false;
		int32 v[3];
		CCoop::GuestWeaponSlot(P[1] - 1, &v[0], &v[1]);
		v[2] = v[0] > COOP_WEAPON_UNARMED ? CPickups::ModelForWeapon((eWeaponType)v[0]) : 0;
		Store(s, &ip, 3, v);
		s->m_nIp = ip;
		*r = 0;
		return true;
	}
	case OP_REMOVE_ALL_PLAYER_WEAPONS:
		if(!forGuest){
			*r = run(s);
			return true;
		}
		CCoop::GuestWeaponsTaken();
		break;
	case OP_GIVE_WEAPON_TO_PLAYER:
		if(!forGuest){
			*r = run(s);
			return true;
		}
		CCoop::CutEvent(CUT_GIVE_WEAPON, P[1], P[2]);
		break;
	case OP_CREATE_PICKUP_WITH_AMMO: {
		if(!forGuest){
			*r = run(s);
			CCoop::HostOwnPickup(*VarAt(s, ip));
			return true;
		}
		CCoop::CutEvent(CUT_OWN_PICKUP, P[1], P[0], P[2], (const CVector *)&P[3]);
		int32 none = -1;	// REMOVE_PICKUP passes it by
		Store(s, &ip, 1, &none);
		break;
	}
	default: return false;
	}
	s->m_nIp = ip;
	*r = 0;
	return true;
}
static CRunningScript *darkenedHost;	// the script whose DO_FADE last faded the host's screen out, nil once a script faded it in
static int cutModel = -1;	// CREATE_CUTSCENE_OBJECT's model while its handler runs (CutObjHook)

int8
GameScriptCommand(CRunningScript *s, int8 (*run)(CRunningScript *))
{
	// 2: the main script too
	// test only: every mission-script command with the result of the one before
	static const char *st = TestEnv("COOP_SCRIPTTRACE");
	static const bool strace = st != nil, straceAll = st && st[0] == '2';
	static uint16 at[0x700];
	if(!at[OP_SHAKE_CAM]) for(int i = 0; i < ARRAY_SIZE(cmds); i++) if(cmds[i].op < ARRAY_SIZE(at)) at[cmds[i].op] = i + 1;
	uint32 ip = s->m_nIp + 2;
	int op = *(uint16 *)&CTheScripts::ScriptSpace[s->m_nIp] & 0x7FFF;
	bool neg = (*(uint16 *)&CTheScripts::ScriptSpace[s->m_nIp] & 0x8000) != 0;
	if(strace && (straceAll || s->m_nIp >= SIZE_MAIN_SCRIPT) && !(op == 1 || op == 2 || op == 0x4D || op == 0xD6))
		printf("[COOP] script %.8s ip %d op %03X cond %d\n", s->m_abScriptName, s->m_nIp, op, s->m_bCondResult);
	// PRINT_BIG logs it
	if(op == 0xBA && !strncmp((char *)&CTheScripts::ScriptSpace[ip], "M_FAIL", 8))
		printf("[COOP] mission failed (M_FAIL from %.8s at %d)\n", s->m_abScriptName, (int)(s->m_nIp - SIZE_MAIN_SCRIPT));
	// logged for the odd job checks
	if(op == OP_REGISTER_ODDJOB_MISSION_PASSED) printf("[COOP] odd job passed (%.8s)\n", s->m_abScriptName);
	// SET_COLL_OBJ_KILL_PLAYER_ON_FOOT .. GOTO_PLAYER_ON_FOOT: a gang told to go for "the player" goes for the nearer one, ped by ped
	// (SetObjectiveHook)
	if(op >= 0x25F && op <= 0x267 && (op & 1)){
		uint32 cip = ip;
		Collect(s, &cip, 2);
		collPlayer = params[1] >= 0 && params[1] < 2 ? CWorld::Players[params[1]].m_pPed : nil;
		int8 r = run(s);
		collPlayer = nil;
		return r;
	}
	if(op == OP_LOCATE_PLAYER_ANY_MEANS_3D){
		enum { LOCATE_3D_ARGS = 8 };	// the player, the place, the half sizes, the marker
		uint32 after = ip;
		Collect(s, &after, LOCATE_3D_ARGS);
		if(GameGuestLiftWaits(s, *(CVector *)&params[1])){	// answered no
			cmpScript = nil;
			*((bool *)s + 0x82) = neg;
			exe::RunningScriptUpdateCompareFlag(s, false);
			s->m_nIp = after;
			return 0;
		}
	}
	// a locate the guest alone satisfied: its save point must not open the host's menu, the mission it starts is the guest's
	if(IsPlayerCheckCommand(op) && !(op < ARRAY_SIZE(at) && at[op])){
		int8 r = run(s);
		if(CCoop::GuestCheckPassed()){
			bool g = FindPlayerPed() == CCoop::GuestStandIn();
			CCoop::guestLocateScript = g ? (void *)s : nil;
			s->m_coop.guestLocate = g;
		}
		return r;
	}
	// a buy script ends here with no pass (always on)
	if(op == OP_MISSION_HAS_FINISHED && s->m_bIsMissionScript) printf("[COOP] mission finished: %.8s\n", s->m_abScriptName);
	if(op >= ARRAY_SIZE(at) || !at[op]) return run(s);
	const Cmd &c = cmds[at[op] - 1];
	int32 P[12];
	char name[9] = "";
	uint32 keyAt = 0;
	#define F(i) (*(float *)&P[i])
	#define V(i) ((CVector *)&P[i])
	if(c.key == 1){
		keyAt = ip;
		memcpy(name, &CTheScripts::ScriptSpace[ip], 8);
		ip += 8;
	}
	// reads, changes nothing
	if(c.n){
		Collect(s, &ip, c.n);
		memcpy(P, params, c.n * 4);
	}
	if(c.key == 2){
		keyAt = ip;
		memcpy(name, &CTheScripts::ScriptSpace[ip], 8);
		ip += 8;
	}
	for(char *p = name; *p; p++) *p = tolower(*p);
	bool skip = false, hostSide = false, isPlayer = false, extra = false, guestStores = false;
	CPlayerPed *swapped = nil;
	int swapIdx = -1;
	int coopFor = 0;
	int32 *storeVar = nil;
	char keySaved[8];
	bool keyPut = false;
	bool seatHeld = false;
	CVehicle *seatCar = nil;
	CVector carFrom;
	int8 own;
	if(Confiscation(s, op, P, ip, run, &own)) return own;
	// SECURI's golf entrance camera shares one global across both players and would put each in the other's cam; GolfSecurityCam runs it per player
	if(CCoop::IsHostLinked() && GameScriptKnown() && _strnicmp(s->m_abScriptName, "securi", 8) == 0
		&& (op == OP_SET_FIXED_CAMERA_POSITION || op == OP_POINT_CAMERA_AT_POINT || op == OP_RESTORE_CAMERA_JUMPCUT
		|| op == OP_SET_CAMERA_IN_FRONT_OF_PLAYER || op == OP_SWITCH_SECURITY_CAMERA)){
		s->m_nIp = ip;
		return 0;
	}
	switch(op){	// before the handler
	// an interior door deletes the bike its player came on; one the guest sits on too (the host on its pillion) stays the guest's
	case OP_DELETE_CAR: {
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[0]);
		if(v && CCoop::DoorScript() && CCoop::IsGuestCar(v)){
			printf("[COOP] door: the guest's bike %d is not deleted\n", P[0]);
			skip = true;
		}
		break;
	}
	// the copy of the guest's car stays the player's
	case OP_SET_CAR_STATUS: {
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[0]);
		if(v && CCoop::ScriptCarStatus(v, P[1])) skip = true;
		break;
	}
	case OP_SET_CAR_COORDINATES: {
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[0]);
		if(v) carFrom = v->GetPosition();
		break;
	}
	case OP_SET_PLAYER_COORDINATES: {
		CVector pos = Ground(P + 1);
		if(!CCoop::GuestScript()){
			CPlayerPed *ped = CWorld::Players[P[0]].m_pPed;
			CVector gpos;
			bool gInVeh, gStopped;
			// the exe's handler moves a seated player's car with it: the host rides in the guest's car, or the guest stands at the
			// contact on foot: the host goes alone
			if(ped->bInVehicle && CCoop::IsGuestCar(ped->m_pMyVehicle) && ped->m_pMyVehicle->pDriver != ped){
				// ... except through a door the vehicle goes through: the guest's game takes it, the script waits in the dark (the
				// spot is the way back too: going on beside it would send the host straight back)
				uint32 &waitFrom = doorRideFrom;
				enum { DOOR_RIDE_WAIT_MS = 3000, DOOR_RIDE_NEAR_M = 4 };
				if(CCoop::DoorScript() && GameDoorRidesTo(pos)){
					uint32 now = CTimer::GetTimeInMilliseconds();
					if(!waitFrom) waitFrom = now;
					if((ped->m_pMyVehicle->GetPosition() - pos).MagnitudeSqr2D() < DOOR_RIDE_NEAR_M*DOOR_RIDE_NEAR_M){
						printf("[COOP] door: in the guest's vehicle to %.0f %.0f %.0f, after %d ms\n", pos.x, pos.y, pos.z, (int)(now - waitFrom));
						waitFrom = 0;
						s->m_nIp = ip;
						return 0;
					}
					if((int32)(now - waitFrom) < DOOR_RIDE_WAIT_MS) return 1;	// this command again next frame
				}
				waitFrom = 0;
				printf("[COOP] script moves the host out of the guest's car to %.0f %.0f %.0f\n", pos.x, pos.y, pos.z);
				WarpPlayerOutOfCar(ped);
			}
			else if(!GameHostInLift(s) && ped->bInVehicle && CCoop::PlayerCandidate(1, nil, &gpos, &gInVeh, &gStopped) && !gInVeh
				&& (ped->m_pMyVehicle->GetPosition() - pos).MagnitudeSqr2D() > COOP_HOST_CAR_AWAY_M*COOP_HOST_CAR_AWAY_M
				&& (gpos - pos).MagnitudeSqr2D() < (ped->m_pMyVehicle->GetPosition() - pos).MagnitudeSqr2D()){
				printf("[COOP] script moves the host to %.0f %.0f %.0f where the guest stands on foot: the host leaves its car behind\n",
					pos.x, pos.y, pos.z);
				WarpPlayerOutOfCar(ped);
			}
			// a lift takes the host alone: a guest beside it stays, or takes the lift itself
			if(!GameHostInLift(s)) CCoop::ScriptMovesHost(pos, s);
			break;
		}
		printf("[COOP] script moves the guest to %.0f %.0f %.0f (its own check started this)\n", pos.x, pos.y, pos.z);
		CCoop::CutEvent(CUT_PLAYER_COORDINATES, 0, 0, 0, &pos);
		GameGuestLifted(s, pos);
		s->m_nIp = ip;
		return 0;
	}
	case OP_SET_CHAR_OBJ_GOTO_COORD_ON_FOOT:
		// the marker's short walk into a mission: a script the guest's own check started walks the guest's player, not the host's
		if(CCoop::GuestScript() && PedAt(P[0]) == FindPlayerPed()){
			CVector to(F(1), F(2), 0.0f);
			printf("[COOP] script walks the guest to %.0f %.0f (its own check started this)\n", to.x, to.y);
			CCoop::CutEvent(CUT_PLAYER_GOTO, 0, 0, 0, &to);
			skip = true;
		}
		break;
	case OP_SET_PLAYER_CONTROL:
		if(CCoop::GuestScript()){
			CCoop::guestOnlyHold = P[1] == 0;
			printf("[COOP] script %s the guest's controls (its own check started this)\n", CCoop::guestOnlyHold ? "holds" : "releases");
			s->m_nIp = ip;
			return 0;
		}
		// the doors' script's hold is the walking player's own: not sent as a cut, the other player plays on (its hold locked the
		// guest's controls while the host walked an interior door)
		if(!(hostSide = CCoop::HostSideCommand() || CCoop::HostAloneCommand())) CCoop::scriptHoldsPlayer = P[1] == 0;
		break;
	case OP_DO_FADE:
		// the script that darkened the host's screen brings it back, whoever its checks have passed for since
		if(CCoop::GuestOwnsCamera() && !(P[1] != 0 && darkenedHost == s)){
			s->m_nIp = ip;
			return 0;
		}
		darkenedHost = P[1] == 0 ? s : nil;
		if(GameLiftFade(s, P[1] == 0) || CCoop::HostAloneCommand()) CCoop::HostOwnFade();
		break;
	case OP_SET_CAMERA_IN_FRONT_OF_PLAYER:
		if(GameHostInLift(s)) return run(s);	// the host's camera alone: no event to the guest
		skip = CCoop::GuestOwnsCamera();
		break;
	case OP_POINT_CAMERA_AT_PLAYER: case OP_POINT_CAMERA_AT_CAR: case OP_POINT_CAMERA_AT_CHAR: case OP_RESTORE_CAMERA:
	case OP_SET_FIXED_CAMERA_POSITION:
	case OP_POINT_CAMERA_AT_POINT: case OP_SWITCH_WIDESCREEN: case OP_RESTORE_CAMERA_JUMPCUT: case OP_SET_CAMERA_BEHIND_PLAYER:
		skip = CCoop::GuestOwnsCamera();
		isPlayer = op == OP_POINT_CAMERA_AT_CHAR && PedAt(P[0]) == FindPlayerPed();
		break;
	case OP_UNDRESS_CHAR: case OP_DRESS_CHAR: {
		CPed *p = PedAt(P[0]);
		isPlayer = p && p->IsPlayer();
		coopFor = isPlayer ? CCoop::ClothesFor(s) : 0;
		if(op == OP_DRESS_CHAR){
			CCoop::ClothesDone(s);
			skip = coopFor == 2;
			break;
		}
		if(isPlayer){
			const char *mine = CCoop::PickedOutfit(s, name, false), *theirs = CCoop::PickedOutfit(s, name, true);
			if(coopFor != 2) CCoop::AvatarUndress();
			// the handler reads the outfit from here
			if(mine != name || strncmp(mine, name, 8)){
				memcpy(keySaved, &CTheScripts::ScriptSpace[keyAt], 8);
				strncpy((char *)&CTheScripts::ScriptSpace[keyAt], mine, 8);
				keyPut = true;
			}
			strncpy(name, theirs, 8);
		}
		skip = coopFor == 2;
		break;
	}
	case OP_IS_CAR_ON_SCREEN: {
		CVehicle *v = VehAt(P[0]);
		extra = v && CCoop::OnGuestScreen(v);
		break;
	}
	case OP_IS_CHAR_ON_SCREEN: {
		CPed *p = PedAt(P[0]);
		extra = p && CCoop::OnGuestScreen(p);
		break;
	}
	case OP_IS_PLAYER_IN_CAR: {
		CVehicle *v = VehAt(P[1]);
		extra = v && CCoop::IsGuestCar(v) && !CCoop::HostTaxiCommand();	// (the guest took the host's cab: the host's job is over)
		break;
	}
	case OP_IS_CAR_DEAD: {
		CVehicle *v = VehAt(P[0]);
		extra = v && CCoop::GuestRcDead(v);
		break;
	}
	// the player's ped asked about: the guest's counts too
	case OP_IS_CHAR_IN_CAR: case OP_IS_CHAR_SITTING_IN_CAR: case OP_IS_PLAYER_SITTING_IN_CAR: {
		CPed *p = op == OP_IS_PLAYER_SITTING_IN_CAR ? CWorld::Players[P[0]].m_pPed : PedAt(P[0]);
		CVehicle *v = VehAt(P[1]);
		CPed *gp = p ? CCoop::GuestPedFor(p) : nil;
		extra = gp && v && gp->bInVehicle && gp->m_pMyVehicle == v && !CCoop::HostTaxiCommand();
		break;
	}
	case OP_IS_CHAR_IN_ANY_CAR: case OP_IS_CHAR_SITTING_IN_ANY_CAR: case OP_IS_PLAYER_SITTING_IN_ANY_CAR: case OP_IS_CHAR_IN_ANY_BOAT:
	case OP_IS_CHAR_IN_ANY_HELI:
	case OP_IS_CHAR_IN_ANY_PLANE: case OP_IS_CHAR_IN_ANY_POLICE_VEHICLE: {
		CPed *p = op == OP_IS_PLAYER_SITTING_IN_ANY_CAR ? CWorld::Players[P[0]].m_pPed : PedAt(P[0]);
		CPed *gp = p && !CCoop::HostTaxiCommand() ? CCoop::GuestPedFor(p) : nil;
		extra = In(gp,
			op == OP_IS_CHAR_IN_ANY_BOAT ? 1 : op == OP_IS_CHAR_IN_ANY_HELI ? 2 : op == OP_IS_CHAR_IN_ANY_PLANE ? 3
				: op == OP_IS_CHAR_IN_ANY_POLICE_VEHICLE ? 4 : 0);
		break;
	}
	case OP_ALTER_WANTED_LEVEL: case OP_ALTER_WANTED_LEVEL_NO_DROP: {	// a holdup's stars: its robbers' alone
		uint8 robbers = P[0] == 0 && CCoop::IsHostLinked() ? HoldupRobbers(s) : 0;
		if(!robbers) break;
		// the handler's "player" is whoever passed the store's last check (the guest's stand-in when it did): the host's stars set here
		skip = true;
		CPlayerPed *hp = CCoop::RealHostPed();
		if(robbers & 1 && hp){
			if(op == OP_ALTER_WANTED_LEVEL) hp->SetWantedLevel(P[1]);
			else hp->SetWantedLevelNoDrop(P[1]);
		}
		if(!(robbers & 2)) P[0] = -1;	// the shared after-case gives the guest none
		break;
	}
	case OP_HAS_CHAR_SPOTTED_PLAYER: {
		CPed *p = PedAt(P[0]), *g = CCoop::GuestStandIn();
		// CPed::OurPedCanSeeThisOne
		extra = p && g && CCoop::NearerPlayer(p, CWorld::Players[P[1]].m_pPed) == g
			&& exe::PedOurPedCanSeeThisOne(p, g, false);
		break;
	}
	case OP_IS_CHAR_IN_PLAYERS_GROUP: {
		CPed *p = PedAt(P[0]);
		extra = p && p->m_leader && p->m_leader == CCoop::GuestStandIn();
		break;
	}
	case OP_SET_CHAR_OBJ_KILL_PLAYER_ON_FOOT: case OP_SET_CHAR_OBJ_KILL_PLAYER_ANY_MEANS:
	case OP_SET_CHAR_OBJ_FLEE_PLAYER_ON_FOOT_TILL_SAFE:
	case OP_SET_CHAR_OBJ_FLEE_PLAYER_ON_FOOT_ALWAYS: case OP_SET_CHAR_OBJ_GOTO_PLAYER_ON_FOOT: case OP_TURN_CHAR_TO_FACE_PLAYER:
	// "the player": the nearer one (the handler reads Players[i].m_pPed)
	case OP_CHAR_LOOK_AT_PLAYER_ALWAYS: case OP_SET_PLAYER_AS_LEADER: {
		CPed *p = PedAt(P[0]);
		if(!p || P[1] < 0 || P[1] >= 2) break;
		CPed *t = op == OP_SET_PLAYER_AS_LEADER ? CCoop::GroupLeader(p,
			CWorld::Players[P[1]].m_pPed) : CCoop::NearerPlayer(p, CWorld::Players[P[1]].m_pPed);
		if(t && t != CWorld::Players[P[1]].m_pPed){
			swapIdx = P[1];
			swapped = CWorld::Players[P[1]].m_pPed;
			CWorld::Players[P[1]].m_pPed = (CPlayerPed *)t;
		}
		break;
	}
	case OP_IS_PLAYER_WEARING: {	// a skin's model name is no outfit's: the outfit the script dressed the player in is asked instead
		int wears = P[0] == 0 ? CCoop::SkinWornIn(name) : -1;
		if(wears < 0) break;
		cmpScript = nil;
		*((bool *)s + 0x82) = neg;
		(s->*exe::RunningScriptUpdateCompareFlagFn())(wears != 0);
		s->m_nIp = ip;
		return 0;
	}
	case OP_IS_WANTED_LEVEL_GREATER:	// the stars of the player the script's last check named (the guest's too), as III asks them
		if(P[0] == 0 && CWorld::Players[0].m_pPed){
			bool greater = CCoop::ScriptWantedLevel(s, CWorld::Players[0].m_pPed->m_pWanted->GetWantedLevel()) > P[1];
			cmpScript = nil;
			*((bool *)s + 0x82) = neg;
			(s->*exe::RunningScriptUpdateCompareFlagFn())(greater);
			s->m_nIp = ip;
			return 0;
		}
		break;
	case OP_SET_CHAR_OBJ_LEAVE_CAR: {
		CPed *p = PedAt(P[0]);
		CVehicle *v = VehAt(P[1]);
		if(p && v) CCoop::ScriptPlayerLeavesCar(p, v);
		break;
	}
	case OP_SET_CHAR_OBJ_ENTER_CAR_AS_PASSENGER: {
		CPed *p = PedAt(P[0]);
		CVehicle *v = VehAt(P[1]);
		if(p && v) CCoop::ScriptPedWantsSeat(p, v);
		break;
	}
	case OP_SET_CHAR_OBJ_ENTER_CAR_AS_DRIVER: {
		CPed *p = PedAt(P[0]);
		seatCar = VehAt(P[1]);
		seatHeld = p && seatCar && CCoop::ScriptDriverSeatHeld(p, seatCar);
		break;
	}
	case OP_WARP_PLAYER_INTO_CAR: {
		CVehicle *v = VehAt(P[1]);
		if(v) CCoop::ScriptTakesDriverSeat(v);
		CCoop::exitKeyHeldAtWarp = true;
		break;
	}
	case OP_CREATE_CHAR_INSIDE_CAR: {
		CVehicle *v = VehAt(P[0]);
		if(v) CCoop::ScriptTakesDriverSeat(v);
		break;
	}
	case OP_GENERATE_RANDOM_INT_IN_RANGE: {	// the taxi's destination
		int out;
		if(!CCoop::TaxiDestination(s, P[0], P[1], &out)) return run(s);
		Store(s, &ip, 1, &out);
		s->m_nIp = ip;
		return 0;
	}
	case OP_STORE_CAR_CHAR_IS_IN:
	case OP_STORE_CAR_CHAR_IS_IN_NO_SAVE: {	// "is the player in a car" passed for the guest: the script stores the guest's car
		CPed *p = PedAt(P[0]);
		if(!p || p->bInVehicle) break;
		CVehicle *v = CCoop::GuestCarFor(p);
		static CVehicle *logged = (CVehicle*)-1;	// a CLEO script may ask every frame
		if(v != logged) printf("[COOP] script stores the car of a ped on foot: %s\n", v ? "the guest's car" : "none");
		logged = v;
		if(!v && !CCoop::IsLinked()) break;
		int32 h = v ? CPools::GetVehiclePool()->GetIndex(v) : -1;
		Store(s, &ip, 1, &h);
		s->m_nIp = ip;
		return 0;
	}
	case OP_STORE_CAR_PLAYER_IS_IN: case OP_STORE_CAR_PLAYER_IS_IN_NO_SAVE: {	// "back in a police car?" passed for the other player: its car
		CPlayerPed *p = FindPlayerPed();
		if(op == OP_STORE_CAR_PLAYER_IS_IN && s == CCoop::sideMission) storeVar = VarAt(s, ip);
		if(!p || p->bInVehicle || !CCoop::IsHostLinked()) break;
		// the exe's handler, asked with the player on foot, leaves its second argument unread: the script runs on from inside the command (a crash)
		CPed *other = p == CCoop::RealHostPed() ? CCoop::GuestPedFor(p) : CCoop::RealHostPed();
		CVehicle *v = other && other->bInVehicle ? other->m_pMyVehicle : nil;
		printf("[COOP] script stores the car of a player on foot: %s\n", v ? "the other player's car" : "none");
		int32 h = v ? CPools::GetVehiclePool()->GetIndex(v) : -1;
		Store(s, &ip, 1, &h);
		s->m_nIp = ip;
		if(storeVar) CCoop::SideStoredCar(storeVar);
		return 0;
	}
	case OP_GET_WHEELIE_STATS: case OP_GET_POSITION_OF_ANALOGUE_STICKS:
		guestStores = true;
		break;
	case OP_SET_AREA_VISIBLE:
		if(CCoop::GuestScript()){
			printf("[COOP] script area %d is the guest's: the host stays in %d\n", P[0], CGame::currArea);
			skip = true;
		}
		else if(CCoop::IsLinked() && P[0] != CGame::currArea){
			printf("[COOP] script area %d -> %d\n", CGame::currArea, P[0]);
			coopScriptAreaMs = CTimer::GetTimeInMilliseconds();
		}
		break;
	case OP_SET_CHAR_ANSWERING_MOBILE: {
		CPed *p = PedAt(P[0]);
		if(p && GameCellAnswering(s, p, P[1] != 0)) skip = true;
		break;
	}
	case OP_LOAD_MISSION_TEXT:	// the second taxi job's: the table is the one loaded, and the first job's texts on screen are in its buffer
		skip = CCoop::sideMission && CCoop::sideMission2;
		break;
	case OP_START_KILL_FRENZY:
		CCoop::FrenzyKey(name);
		break;
	case OP_DRAW_CORONA: case OP_DRAW_WEAPONSHOP_CORONA: {
		CVector pos = Ground(P);
		CCoop::DrawEvent(DRAWT_CORONA, pos, F(3), P[6], P[7], P[8], P[4], P[5]);
		skip = CCoop::SideDrawIsGuests();
		break;
	}
	case OP_FLASH_HUD_OBJECT:
		if(CHud::m_ItemToFlash != P[0]) CCoop::CutEvent(CUT_FLASH_HUD, P[0]);
		break;
	case OP_FORCE_RAIN:
		if(CWeather::bScriptsForceRain != (P[0] != 0)) CCoop::CutEvent(CUT_FORCE_RAIN, P[0] != 0);
		break;
	case OP_SWITCH_SECURITY_CAMERA:
		if(CCoop::GuestOwnsCamera()) skip = true;
		if(skip || CSpecialFX::bVideoCam != (P[0] != 0)) CCoop::CutEvent(CUT_CAMERA_OVERLAY, 0, P[0] != 0);
		break;
	case OP_SWITCH_LIFT_CAMERA:
		if(CCoop::GuestOwnsCamera()) skip = true;
		if(skip || CSpecialFX::bLiftCam != (P[0] != 0)) CCoop::CutEvent(CUT_CAMERA_OVERLAY, 1, P[0] != 0);
		break;
	case OP_SET_PLAYER_IS_IN_STADIUM:
		if(CTheScripts::bPlayerIsInTheStatium != (P[0] != 0)) CCoop::CutEvent(CUT_IN_STADIUM, P[0] != 0);
		break;
	case OP_DISPLAY_RADAR:
		if(CHud::m_HideRadar != (P[0] == 0)) CCoop::CutEvent(CUT_RADAR, P[0] == 0);
		break;
	case OP_STOP_PLAYER_LOOKING:
		CCoop::CutEvent(CUT_STOP_PLAYER_LOOKING);
		break;
	// the guest's player looks at its copy of that char too; -1 the host's player (its avatar there)
	case OP_PLAYER_LOOK_AT_CHAR_ALWAYS: {
		CPed *t = PedAt(P[1]);
		if(t && !CCoop::IsProxy(t)) CCoop::CutEvent(CUT_PLAYER_LOOK_AT_CHAR, 0, t == FindPlayerPed() ? -1 : CPools::GetPedRef(t));
		break;
	}
	// the guest's player turns too; the guest alone passed the check: only it turns (as SET_PLAYER_HEADING)
	case OP_TURN_PLAYER_TO_FACE_CHAR: {
		CPed *t = PedAt(P[1]);
		if(!t) break;
		bool guestOnly = CCoop::GuestScript();
		CVector target = t->bInVehicle && t->m_pMyVehicle ? t->m_pMyVehicle->GetPosition() : t->GetPosition();
		CCoop::CutEvent(CUT_TURN_PLAYER_TO_CHAR, guestOnly ? 1 : 0, 0, 0, &target);
		if(guestOnly) skip = true;
		break;
	}
	case OP_SET_PLAYER_VISIBLE:
		if(P[0] == 0 && CCoop::playerHidden != (P[1] == 0)) CCoop::ScriptHidPlayer(P[1] == 0);
		break;
	case OP_SET_CAR_HEALTH: case OP_SET_CAN_RESPRAY_CAR: case OP_SET_CAR_PROOFS: case OP_SET_CAR_WATERTIGHT: case OP_SET_CAR_STRONG:
	case OP_SET_CAR_HEAVY:
	case OP_SET_UPSIDEDOWN_CAR_NOT_DAMAGED: case OP_MAKE_CRAIGS_CAR_A_BIT_STRONGER: case OP_ANCHOR_BOAT: case OP_SET_CAR_FORWARD_SPEED:
	case OP_SET_HELI_STABILISER:
	case OP_FREEZE_CAR_POSITION: case OP_SET_CAN_BURST_CAR_TYRES: case OP_FREEZE_CAR_POSITION_AND_DONT_LOAD_COLLISION:
	case OP_DISARM_CAR_BOMB: {
		CVehicle *v = VehAt(P[0]);
		if(!v || !CCoop::IsGuestCar(v)) return run(s);
		break;
	}
	case OP_SET_PLAYER_HEALTH:	// the guest's own meal at a food stand (main script FUD): the host's health stays
		if(P[0] != 0 || !CCoop::GuestScript()) return run(s);
		CCoop::CutEvent(CUT_PLAYER_HEALTH, Min(P[1], (int32)CWorld::Players[0].m_nMaxHealth));
		s->m_nIp = ip;
		return 0;
#include "coop_script_cmds_before.inc"	// the cases both games share
	}
	// the guest passed it: the handler is not asked. Its NOT bit is set here, as the exe's ProcessOneCommand does per command (+0x82)
	if(extra && !skip){
		// CRunningScript::UpdateCompareFlag
		cmpScript = nil;
		*((bool *)s + 0x82) = neg;
		exe::RunningScriptUpdateCompareFlag(s, true);
		s->m_nIp = ip;
		return 0;
	}
	int8 r = 0;
	cmpScript = s;
	cmpOp = op;
	memcpy(cmpP, P, sizeof(P));
	cmpSeen = false;
	// a refused start: its trigger switched streaming off for a mission that never comes to switch it on again
	if(skip && op == OP_LOAD_AND_LAUNCH_MISSION_INTERNAL) *(bool*)ADDR_CStreaming_ms_disableStreaming = false;
	if(skip) s->m_nIp = ip; else r = run(s);
	cmpScript = nil;
	if(keyPut) memcpy(&CTheScripts::ScriptSpace[keyAt], keySaved, 8);
	if(swapIdx >= 0) CWorld::Players[swapIdx].m_pPed = swapped;
	cutModel = -1;
	// the model the slot got, not the one asked for: the exe picks the scene's Tommy (csplay) of the outfit worn (SpecialHook)
	if(op == OP_LOAD_SPECIAL_CHARACTER && P[0] >= 1 && P[0] <= COOP_SPECIAL_SLOTS)
		if(CBaseModelInfo *mi = CModelInfo::GetModelInfo(COOP_MODEL_SPECIAL01 + P[0] - 1)) snprintf(name, sizeof(name), "%s", mi->GetModelName());
	switch(op){	// after it
	// the guest's own car too (CCoop::ScriptPosedCar)
	case OP_SET_CAR_HEADING: {
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[0]);
		if(v) CCoop::ScriptPosedCar(v, false, v->GetPosition());
		break;
	}
	case OP_SET_CAR_COORDINATES: {
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[0]);
		if(v) CCoop::ScriptPosedCar(v, true, carFrom);
		break;
	}
	case OP_OVERRIDE_NEXT_RESTART: {
		CVector pos = Ground(P), h(F(3), 0.0f, 0.0f);
		CCoop::CutEvent(CUT_OVERRIDE_RESTART, 0, 0, 0, &pos, nil, &h);
		break;
	}
	case OP_CANCEL_OVERRIDE_RESTART:
		CCoop::CutEvent(CUT_CANCEL_OVERRIDE_RESTART);
		break;
	case OP_SET_PLAYER_AMMO: {
		int ammo = P[2];
		// on a stand (the Shootist's range) each player gets half, the two score together
		if(CCoop::IsHostLinked() && CWorld::Players[0].m_pPed->m_attachedTo){
			ammo = (P[2] + 1) / 2;
			CWorld::Players[0].m_pPed->SetAmmo((eWeaponType)P[1], ammo);
			printf("[COOP] range ammo halved for co-op: %d each\n", ammo);
		}
		CCoop::CutEvent(CUT_PLAYER_AMMO, P[1], ammo);
		break;
	}
	// the joined player holds that wheel: a passenger seat
	case OP_SET_CHAR_OBJ_ENTER_CAR_AS_DRIVER:
		if(seatHeld){
			CPed *p = PedAt(P[0]);
			if(p) p->SetObjective((eObjective)17, seatCar);
		}
		break;
	case OP_SET_CAR_HEAVY:
		CCoop::CutEvent(CUT_CAR_FLAG, CARFLAG_HEAVY, P[1] != 0, P[0]);
		break;
	case OP_TURN_CHAR_TO_FACE_CHAR: {
		CPed *p = PedAt(P[0]);
		if(p && !p->bInVehicle && CCoop::GuestScript()) CCoop::CutEvent(CUT_PLAYER_HEADING, (int)(p->m_fRotationCur * 57.29578f * 10.0f));
		break;
	}
	case OP_HAS_PICKUP_BEEN_COLLECTED:
		if(!(cmpSeen && cmpRaw)) CCoop::SavePointCheck(s, false);
		else{	// the info help goes to whoever took the pickup; VC's save points are pickups
			bool byGuest = CCoop::GuestCollected(P[0]);
			CCoop::ScriptPlayer(s, byGuest ? 1 : 0);
			CCoop::guestLocateScript = byGuest ? (void *)s : nil;
			s->m_coop.guestLocate = byGuest;
			CCoop::SavePointCheck(s, !byGuest);
			int i = P[0] & 0xFFFF;
			if(i < NUMPICKUPS && CPickups::aPickUps[i].m_eModelIndex == MI_PICKUP_CLOTHES) CCoop::ClothesPickup(s, byGuest);
		}
		break;
	case OP_SET_CHAR_HEALTH: {
		CPed *p = PedAt(P[0]);
		if(p && p->IsPlayer() && p == CWorld::Players[0].m_pPed) CCoop::CutEvent(CUT_PLAYER_HEALTH, P[1]);
		break;
	}
	case OP_ANCHOR_BOAT:
		CCoop::CutEvent(CUT_CAR_FLAG, CARFLAG_ANCHORED, P[1] != 0, P[0]);
		break;
	case OP_UNDRESS_CHAR:
		if(isPlayer && coopFor != 1) CCoop::CutEvent(CUT_UNDRESS_CHAR, 0, 0, 0, nil, name);
		break;
	case OP_DRESS_CHAR:
		if(isPlayer && coopFor != 1) CCoop::CutEvent(CUT_DRESS_CHAR);
		break;
	case OP_GIVE_PLAYER_DETONATOR: CCoop::CutEvent(CUT_GIVE_WEAPON, 34, 1)	/* WEAPONTYPE_DETONATOR */; break;
	case OP_LOAD_MISSION_AUDIO:
		CCoop::CutEvent(CUT_LOAD_MISSION_AUDIO, P[0] - 1, 0, 0, nil, name);
		GameCellAudio(s, P[0] - 1);
		break;
	case OP_PLAY_MISSION_AUDIO:
		CCoop::CutEvent(CUT_PLAY_MISSION_AUDIO, P[0] - 1);
		break;
	case OP_SET_MISSION_AUDIO_POSITION:
		CCoop::CutEvent(CUT_MISSION_AUDIO_POSITION, P[0] - 1, 0, 0, V(1));
		break;
	case OP_CLEAR_MISSION_AUDIO:
		CCoop::CutEvent(CUT_CLEAR_MISSION_AUDIO, P[0] - 1);
		break;
	case OP_MAKE_PLAYER_SAFE_FOR_CUTSCENE:	// a contact's start is both players' scene (its fade, widescreen), and no other start meanwhile
		CCoop::CutEvent(CUT_SAFE_FOR_CUTSCENE);
		CCoop::MissionStartCommitted(s);
		break;
	case OP_SET_DRUNK_INPUT_DELAY:
		if(P[0] == 0) CCoop::CutEvent(CUT_DRUNK_INPUT_DELAY, P[1]);
		break;
	case OP_SET_INTERPOLATION_PARAMETERS: {
		CVector v(F(0), 100.0f - F(0), 0.0f);
		CCoop::CutEvent(CUT_CAMERA_INTERPOLATION, 0, P[1], 0, &v);
		break;
	}
	case OP_ATTACH_CHAR_TO_CAR: {
		CPed *p = PedAt(P[0]);
		if(p && p == FindPlayerPed() && VehAt(P[1])){
			CVector rot(F(6), 0.0f, 0.0f);
			CCoop::CutEvent(CUT_ATTACH_CHAR_TO_CAR, P[7], P[1], 0, V(2), nil, &rot, P[5]);
			GameHostRides(VehAt(P[1]), *V(2), P[5], F(6));
		}
		break;
	}
	case OP_DETACH_CHAR_FROM_CAR: {	// the host's player only: a script's own gunmen are let go too (Supply & Demand's speeders, one by one)
		CPed *p = PedAt(P[0]);
		if(p && p->IsPlayer() && p == CWorld::Players[0].m_pPed) CCoop::CutEvent(CUT_DETACH_CHAR_FROM_CAR);
		break;
	}
	case OP_REMOVE_ALL_CHAR_WEAPONS: {
		CPed *p = PedAt(P[0]);
		if(p && p->IsPlayer() && p == CWorld::Players[0].m_pPed) CCoop::CutEvent(CUT_REMOVE_WEAPONS);
		break;
	}
	case OP_SET_CAR_FORWARD_SPEED:
		CCoop::CutEvent(CUT_CAR_FLAG, CARFLAG_FORWARD_SPEED, (int)(F(1) * 100.0f), P[0]);
		break;
	case OP_SET_CUTSCENE_ANIM_TO_LOOP:
		CCoop::CutEvent(CUT_CUTSCENE_ANIM_LOOP, 0, 0, 0, nil, name);
		break;
	case OP_FREEZE_CHAR_POSITION: {
		CPed *p = PedAt(P[0]);
		if(p && p->IsPlayer() && p == CWorld::Players[0].m_pPed) CCoop::CutEvent(CUT_FREEZE_CHAR, P[1] != 0);
		break;
	}
	case OP_SET_CHAR_DROWNS_IN_WATER: {
		CPed *p = PedAt(P[0]);
		if(p && p->IsPlayer() && p == CWorld::Players[0].m_pPed) CCoop::CutEvent(CUT_CHAR_DROWNS, P[1] != 0);
		break;
	}
	case OP_SET_HELI_STABILISER:
		CCoop::CutEvent(CUT_CAR_FLAG, CARFLAG_HELI_STABILISER, P[1] != 0, P[0]);
		break;
	case OP_SHUT_PLAYER_UP:
		if(P[0] == 0) CCoop::CutEvent(CUT_SHUT_PLAYER_UP, P[1] != 0);
		break;
	case OP_SET_PLAYER_MOOD:
		if(P[0] == 0) CCoop::CutEvent(CUT_PLAYER_MOOD, P[1], P[2]);
		break;
	case OP_ATTACH_CHAR_TO_OBJECT: {
		CPed *p = PedAt(P[0]);
		CObject *o = CPools::GetObjectPool()->GetAt(P[1]);
		if(p && o && p == FindPlayerPed()){
			CVector at = o->GetPosition();
			CCoop::CutEvent(CUT_ATTACH_CHAR_TO_OBJECT, P[7], o->GetModelIndex(), P[6], &at, nil, V(2), P[5]);
		}
		break;
	}
	case OP_GET_WHEELIE_STATS: {	// nothing of the host's: the guest's last stunt (the handler left the six in ScriptParams)
		int32 v[6];
		memcpy(v, params, sizeof(v));
		GameGuestStunt(v);
		uint32 at2 = s->m_nIp - 6 * 3;
		Store(s, &at2, 6, v);
		break;
	}
	case OP_GET_POSITION_OF_ANALOGUE_STICKS:
		// the guest's shop menu: the host's stick moves nothing
		if(CCoop::GuestShopping()){
			int32 z[4] = {};
			uint32 at2 = s->m_nIp - 4 * 3;
			Store(s, &at2, 4, z);
		}
		break;
	case OP_GET_AMMO_IN_PLAYER_WEAPON:
		// the guest's shop visit: its own ammo. The stand-in gains 500 at each weapon the guest takes in hand, and at 9999 the shop sells
		// no more
		if(CCoop::GuestShopping()){
			int32 n = CCoop::GuestAmmo(P[1]);
			uint32 at2 = s->m_nIp - 3;
			if(n >= 0) Store(s, &at2, 1, &n);
		}
		break;
	case OP_FREEZE_CAR_POSITION:
		CCoop::CutEvent(CUT_CAR_FLAG, CARFLAG_FROZEN, P[1] != 0, P[0]);
		break;
	case OP_DISABLE_CUTSCENE_SHADOWS:
		CCoop::CutEvent(CUT_CUTSCENE_SHADOWS_OFF);
		break;
	case OP_ATTACH_CUTSCENE_OBJECT_TO_BONE:
		CCoop::CutEvent(CUT_CUTSCENE_BONE, P[2], P[0], P[1]);
		break;
	case OP_ATTACH_CUTSCENE_OBJECT_TO_COMPONENT:
		CCoop::CutEvent(CUT_CUTSCENE_COMPONENT, 0, P[0], P[1], nil, name);
		break;
	case OP_SET_PLAYER_DRUNKENNESS:
		if(P[0] == 0) CCoop::CutEvent(CUT_DRUNKENNESS, P[1]);
		break;
	case OP_SET_CAN_BURST_CAR_TYRES:
		CCoop::CutEvent(CUT_CAR_FLAG, CARFLAG_TYRES_DONT_BURST, !P[1], P[0]);
		break;
	case OP_FIRE_HUNTER_GUN: {
		CVehicle *v = VehAt(P[0]);
		if(v) CCoop::VehGunFired(v, 0, nil);
		break;
	}
	case OP_ATTACH_CUTSCENE_OBJECT_TO_VEHICLE:
		CCoop::CutEvent(CUT_CUTSCENE_VEHICLE, 0, P[0], P[1], nil, nil, nil, CCoop::IsGuestCar(VehAt(P[1])));
		CCoop::CutsceneObjectAttached(CPools::GetObject(P[0]));
		break;
	case OP_LOAD_MISSION_TEXT:
		if(skip) break;
		CCoop::MissionTextLoaded();
		CCoop::CutEvent(CUT_LOAD_MISSION_TEXT, 0, 0, 0, nil, name);
		break;
	case OP_ENSURE_PLAYER_HAS_DRIVE_BY_WEAPON:
		if(P[0] == 0) CCoop::CutEvent(CUT_DRIVEBY_WEAPON, P[1]);
		break;
	case OP_LOAD_UNCOMPRESSED_ANIM:
		CCoop::CutEvent(CUT_LOAD_UNCOMPRESSED_ANIM, 0, 0, 0, nil, name);
		break;
	case OP_FREEZE_CAR_POSITION_AND_DONT_LOAD_COLLISION:
		CCoop::CutEvent(CUT_CAR_FLAG, CARFLAG_FROZEN_NO_COLLISION, P[1] != 0, P[0]);
		break;
	case OP_PLAY_ANNOUNCEMENT:
		CCoop::CutEvent(CUT_ANNOUNCEMENT, P[0]);
		break;
	case OP_ADD_BIG_GUN_FLASH:
		CCoop::CutEvent(CUT_BIG_GUN_FLASH, 0, 0, 0, V(0), nil, V(3));
		break;
	case OP_DISARM_CAR_BOMB:
		CCoop::CutEvent(CUT_CAR_FLAG, CARFLAG_DISARM_BOMB, 0, P[0]);
		break;
	case OP_STORE_CAR_PLAYER_IS_IN:
		if(storeVar) CCoop::SideStoredCar(storeVar);
		break;
#include "coop_script_cmds_after.inc"	// the cases both games share
	}
	(void)neg;
	(void)guestStores;
	return r;
}

// a mission's cleanup (CMissionCleanup::Process 0x451550) takes the scripted camera and the letterbox off: the guest runs no cleanup
typedef void (__fastcall *CleanFn)(void *, void *);
static CleanFn cleanOrig;
static void __fastcall
CleanHook(void *c, void *)
{
	if(!TheCamera.m_bLookingAtPlayer) CCoop::CutEvent(CUT_RESTORE_CAMERA_JUMPCUT);
	cleanOrig(c, nil);
	CCoop::CutEvent(CUT_WIDESCREEN, 0);
	CCoop::MissionCleanupDone();	// the guest's stand-in, mission audio and special characters too
}

// CShadows::RenderIndicatorShadow (0x568DF0, a locate's area highlight): the guest draws it too, and its own side job's marker is the guest's only
typedef void (__cdecl *IndFn)(uint32, uint8, void *, CVector *, float, float, float, float, int16);
static IndFn indOrig;
static void __cdecl IndHook(uint32 id, uint8 type, void *tex, CVector *pos, float fx, float fy, float sx, float sy, int16 in)
{
	CCoop::DrawEvent(DRAWT_LOCATE, *pos, fx > -sy ? fx : -sy);
	if(!CCoop::SideDrawIsGuests()) indOrig(id, type, tex, pos, fx, fy, sx, sy, in);
}

// CRunningScript::DoDeatharrestCheck (0x460D00): the guest wasted or busted fails the mission too (co-op has it in the function; the script is in
// ebx at its first IsRestartingAfterDeath call, 0x460D40)
static uintptr_t deadOrig;
// A failed check pops the mission's gosub return: a mission launched while the guest is still wasted or busted has none yet on its first frame, and
// the pop would underflow the stack (a garbage IP). It fails at its next check, from inside its gosub.
static bool __cdecl
GuestFailsHere(CRunningScript *s)
{
	return s->m_nStackPointer != 0 && GuestFailsMission(s);
}
static __declspec(naked) void DeadStub(void) { __asm { call dword ptr [deadOrig]
	test al, al
	jnz done
	push ebx
	call GuestFailsHere
	add esp, 4
done:	ret } }

// CREATE_CHAR_AS_PASSENGER reads its seat at 0x452AB8 (`mov eax,[ScriptParams+12]`, after CWorld::Add): a player sits in that seat (the other player
// rides along): another free seat, or the player steps out (CCoop::ScriptPassengerSeat). The vehicle is at [esp+8] there (the pushed ped, then it)
static int __cdecl PassengerSeat(CVehicle *v, int seat) { return CCoop::ScriptPassengerSeat(v, seat); }
static __declspec(naked) void PassengerSeatStub(void) { __asm {
	push ecx
	push edx
	push dword ptr ds:[ADDR_CTheScripts_ScriptParams_plusC]	// CTheScripts::ScriptParams+0xC, used by ProcessCommands400To499
	push dword ptr [esp+24]
	call PassengerSeat
	add esp, 8
	pop edx
	pop ecx
	ret } }

// the zone test of GET_RANDOM_CHAR_IN_ZONE (0x455F0C, call CTheZones::PointLiesWithinZone (pos*, zone), ped in ebx): also within 90 m of
// the side job's driver, not a fare just dropped
static bool __cdecl FareZone(CVector *pos, void *zone, CPed *ped)
{
	if(!exe::TheZonesPointLiesWithinZone(pos, zone)) return false;
	return !fareNear
		|| ((pos->x - farePos.x) * (pos->x - farePos.x) + (pos->y - farePos.y) * (pos->y - farePos.y) <= COOP_FARE_NEAR_M*COOP_FARE_NEAR_M
			&& !CCoop::SideFareRecent(ped));
}
static __declspec(naked) void FareZoneStub(void) { __asm {
	push ebx
	push dword ptr [esp+12]
	push dword ptr [esp+12]
	call FareZone
	add esp, 12
	ret } }

// the cutscene's player object wears the mission starter's skin, and the other player follows it through the scene
typedef CCutsceneObject *(__cdecl *CutObjFn)(int);
static CutObjFn cutObjOrig;
static CCutsceneObject *__cdecl CutObjHook(int model)
{
	int m = cutModel;
	cutModel = -1;
	if(m < 0) return cutObjOrig(model);	// the shared files' own call (the guest's replay)
	CCutsceneObject *o = cutObjOrig(CCoop::CutscenePlayerModel(m, CCoop::missionByGuest));
	CCoop::CutsceneLead(o, m, CCoop::missionByGuest);
	return o;
}

// CRunningScript::Init: the co-op state of a script slot starts empty (the side table outlives the slot's last script)
typedef void (__thiscall *InitFn)(CRunningScript *);
static InitFn scriptInit;
static void __fastcall
ScriptInitHook(CRunningScript *s)
{
	scriptInit(s);
	memset((void *)&s->m_coop, 0, sizeof(CoopScriptState));
}

// halved mission clocks' briefings (CoopHalfText at the end of CText::Get, 0x584F30): the full time written out, halved while linked
wchar *CoopHalfText(const char *key, wchar *text);	// coop_game.cpp
typedef wchar *(__thiscall *TextGetFn)(void *, const char *);
static TextGetFn textGet;
// and the CO-OP menu page's rows (ui.cpp)
static wchar *__fastcall
TextGetHook(void *text, void *, const char *key)
{
	if(key && !strcmp(key, "CO_ONOF")){	// the CO-OP: ON/OFF row reads its state
		static wchar onOff[16];	// style-ok: function-static, the game keeps the returned text
		AsciiToUnicode(CCoop::off ? "CO-OP: OFF" : "CO-OP: ON", onOff);
		return onOff;
	}
	if(key && !strcmp(key, "CO_TAG")){	// and the PLAYER TAG row its setting
		static wchar tag[24];	// style-ok: function-static, the game keeps the returned text
		AsciiToUnicode(CCoop::TagMenuText(), tag);
		return tag;
	}
	if(key && !strcmp(key, "CO_NAME")){	// and the PLAYER NAME row the name, also while it is typed
		static wchar name[64];	// style-ok: function-static, the game keeps the returned text
		AsciiToUnicode(CCoop::NameMenuText(), name);
		return name;
	}
	if(key && !strcmp(key, "CO_FPS")){	// and the FRAME RATE row its rate
		static wchar fps[24];	// style-ok: function-static, the game keeps the returned text
		AsciiToUnicode(CCoop::FpsMenuText(), fps);
		return fps;
	}
	if(key){
		extern const char *GameSettingsMenuText(const char *key);	// ui.cpp, the sub-menus and their settings
		if(const char *t = GameSettingsMenuText(key)){
			static wchar sets[64];	// style-ok: function-static, the game keeps the returned text
			AsciiToUnicode(t, sets);
			return sets;
		}
	}
	const unsigned short *m = key && !strcmp(key, "CO_SKIN") ? CCoop::SkinMenuText() : CoreMenuText(key);
	if(m) return (wchar *)m;
	bool ours = patch::Leads(FN_CText_Get, (void *)TextGetHook);	// ZMenu's hook under ours writes itself over it on every call
	wchar *t = textGet(text, key);
	if(ours) patch::Again(FN_CText_Get, (void *)TextGetHook);
	return CoopHalfText(key, t);
}

void
GameTextHooks(void)	// ui.cpp, the first front-end frame (the CO-OP menu page's rows), else here
{
	static bool tried;
	if(tried) return;
	tried = true;
	// CText::Get
	patch::Begin("co-op texts: the CO-OP menu page, halved mission clocks' briefings");
	textGet = (TextGetFn)patch::Hook(FN_CText_Get, TextGetHook, 7);
	patch::End();
}

// CCutsceneMgr::Update has the skip keys' FinishCutscene in line; every key's branch jumps to 0x406331 (`cmp bCamLoaded,0`,
// `mov ms_wasCutsceneSkipped,1`, then the je on that cmp). A linked guest's skip goes to the function's end instead: the host's scene,
// only the host skips it (the skip reaches the guest)
static bool skipRefused;
static bool __cdecl
SkipRefusedC(void)
{
	if(!CCoop::IsGuest()) return false;
	if(!skipRefused){
		skipRefused = true;
		Log("[COOP] cutscene skip refused: the host's scene");
	}
	return true;
}
static __declspec(naked) void CutSkipStub(void) { __asm {
	call SkipRefusedC
	test al, al
	jnz refused
	mov byte ptr ds:[ADDR_CCutsceneMgr_ms_wasCutsceneSkipped], 1
	cmp byte ptr ds:[ADDR_bCamLoaded], 0	// data, used by CCutsceneMgr::DeleteCutsceneData
	ret
refused:
	add esp, 4
	push SITE_unnamed_405FC0_plus3E0	// in 0x405FC0+0x3E0 (an unnamed function a table points to)
	ret
} }

void
GameScriptMoreHooks(void)
{
	patch::Begin("script slot state");
	scriptInit = (InitFn)patch::Hook(FN_CRunningScript_Init, ScriptInitHook, 8);	// CRunningScript::Init
	patch::End();
	GameTextHooks();
	// call to CTheZones::PointLiesWithinZone in 0x455750+0x7BC (an unnamed function a table points to)
	patch::Begin("taxi fares near their driver");
	patch::Call(SITE_FareZoneStub_call, FareZoneStub);
	patch::End();
	// CCutsceneMgr::CreateCutsceneObject
	patch::Begin("the cutscene's players");
	cutObjOrig = (CutObjFn)patch::Hook(FN_CCutsceneMgr_CreateCutsceneObject, CutObjHook, 5);
	patch::End();
	// in 0x405FC0+0x371 (an unnamed function a table points to)
	patch::Begin("no cutscene skip for the guest");
	patch::CallAt(SITE_CutSkipStub_call, CutSkipStub, "\x80\x3D\x25\x70\x6F\x00\x00\xC6\x05\x37\x0B\xA1\x00\x01", 14);
	patch::End();
	patch::Begin("a script's passenger beside a player");
	patch::CallAt(0x452AB8, PassengerSeatStub, "\xA1\x44\x74\x7D\x00", 5);	// in 0x4528E0+0x1D8 (an unnamed function a table points to)
	patch::End();
	// call to CPlayerInfo::IsRestartingAfterDeath in 0x460C00+0x140 (an unnamed function)
	patch::Begin("mission failure for the guest");
	deadOrig = patch::Call(SITE_DeadStub_call, DeadStub);
	patch::End();
	// unnamed function, called by CTheScripts::IsPlayerStopped and CTheScripts::HighlightImportantArea
	patch::Begin("locate markers");
	indOrig = (IndFn)patch::Hook(FN_unnamed_568DF0, IndHook, 7);
	patch::End();
	// CPed::SetObjective
	patch::Begin("collectives go for the nearer player");
	setObjective = (SetObjFn)patch::Hook(FN_CPed_SetObjective_eObjective_voidp, SetObjectiveHook, 9);
	patch::End();
	// CMissionCleanup::Process
	patch::Begin("mission cleanup");
	cleanOrig = (CleanFn)patch::Hook(FN_CMissionCleanup_Process, CleanHook, 5);
	patch::End();
}

// what PLAYER_LOOK_AT_CHAR_ALWAYS and STOP_PLAYER_LOOKING do (0x458608, 0x45869E), for the guest's own player
void
ScriptPlayerLooksAtChar(CPed *p, CPed *t)
{
	exe::PedSetLookFlagEntity(p, t, true, false);
	p->SetLookTimer(60000);
}
void
ScriptPlayerStopsLooking(CPed *p)
{
	p->ClearLookFlag();
	PedStopKeepTryingToLook(p);
	int32 state = p->m_nPedState;
	if(state == 2 || state == 3) exe::PedRestorePreviousState(p);	// looking to a heading, at an entity
}
