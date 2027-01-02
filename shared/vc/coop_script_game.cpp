// Vice City's own part of coop_script.cpp, compiled on its own: the RC toy events, mission contacts, interior doors and areas
#include "coop_internal.h"
#include "coop_multi.h"
#include "CarGen.h"
// distances (metres)
#define COOP_DOOR_NEAR_M 6.0f	// by an interior's door: no floor probe runs
#define COOP_BESIDE_HOST_M 30.0f	// a guest put down within this of the host stands where the host does
#define COOP_FLOOR_WARP_M 10.0f	// moved this far since the last floor probe: a warp
#define COOP_FLOOR_HOST_M 40.0f	// on another area's floor within this of the host: the host's floor is the right one
#define COOP_RIDE_WARP_M 30.0f	// no copy of the host's vehicle here and further than this from it: go to the host
#define COOP_SEAT_LOST_M 40.0f	// further than this from where I sat down in a vehicle now gone: the seat is given up

void GameCutsceneHead(const CutEv &e, char *name, bool loaded) {}	// (III's cutscene heads: VC cutscenes have none)

// guest: a hit on the host's copy of my RC car takes my RC's health
static void
HitMyRc(const CutEv &e)
{
	CVehicle *rc = CWorld::Players[0].m_pRemoteVehicle;
	MirrorVeh *m = guest.game.rcOn && rc ? FindMirrorVehById(guest.game.rcId) : nil;
	if(!m || m->veh != rc || e.id != guest.game.rcId) return;
	rc->m_fHealth = Max(0.0f, rc->m_fHealth - e.a/10.0f);
	DMAudio.PlayOneShot(rc->m_audioEntityId, SOUND_WEAPON_HIT_VEHICLE, 1.0f);	// the hit's sound played on the host's copy only
	printf("[COOP] my RC car hit on the host for %.1f (health %.0f)\n", e.a/10.0f, rc->m_fHealth);	// always on
}

// guest: the host's script loaded a mission text: so does this game, unless it has it loaded
static void
LoadHostMissionText(const CutEv &e)
{
	char key[8], now[8];
	memcpy(key, e.name, 7);
	key[7] = 0;
	// events carry names in lower case; the exe looks the table up by its exact name, all upper case, and loads none when it finds none
	// (a counter then showed its number with no label)
	for(char *c = key; *c; c++) *c = toupper(*c);
	TheText.GetNameOfLoadedMissionText(now);
	// always on
	if(key[0] && strcmp(key, now) != 0){
		TheText.LoadMissionText(key);
		TheText.GetNameOfLoadedMissionText(now);
		printf("[COOP] mission text %s %s\n", key, now[0] ? "loaded" : "not found in this game's text file");
	}
}

// host: a guest joining mid-mission takes the mission's text from the last LOAD_MISSION_TEXT, which a long mission pushes out of the cut ring
void
GameJoinerEvents(void)
{
	char now[8];
	TheText.GetNameOfLoadedMissionText(now);
	if(now[0]) CCoop::CutEvent(CUT_LOAD_MISSION_TEXT, 0, 0, 0, nil, now);
}

// guest: my own weapon in the slot the stand's gun took (the range's end gives back the host's stored pistol, not mine): put back
// 2 s after I came off the stand, once that give has come
static CWeapon standOwn;
static int standOwnSlot = -1;
static uint32 standOwnBackAt;
// guest: the host's player was put on a stand: mine goes beside it with the same gun (GuestStandFrame places it)
static void
StandBesideHost(const CutEv &e)
{
	CPlayerPed *me = FindPlayerPed();
	if(!me || !CoopWeaponOK(e.a) || e.a <= WEAPONTYPE_UNARMED) return;
	if(me->m_attachedTo) me->DettachPedFromEntity();
	// the script's SET_PLAYER_AMMO that follows lands on it
	int slot = me->GetWeaponSlot((eWeaponType)e.a);
	int own = CWeaponInfo::GetWeaponInfo((eWeaponType)e.a)->m_nWeaponSlot;
	if(standOwnSlot < 0 && own >= 0 && own < COOP_WEAPON_SLOTS){
		standOwn = me->m_weapons[own];
		standOwnSlot = own;
		standOwnBackAt = 0;
	}
	if(slot < 0 || me->GetWeapon(slot).m_eWeaponType != e.a) GiveExactWeapon(me, e.a, 0, false);
	else LoadWeaponModels(e.a);
	guest.game.standWant = true;
	guest.game.standSince = NowMs();
	guest.game.standWeapon = e.a;
	guest.game.standModel = e.id;
	guest.game.standRot = e.id2;
	guest.game.standType = e.col;
	guest.game.standAt = CVector(e.x, e.y, e.z);
	guest.game.standOff = CVector(e.tx, e.ty, e.tz);
	// always on
	printf("[COOP] the host's script put the host on a stand (model %d at %.1f %.1f %.1f, weapon %d): mine goes beside it\n",
		e.id, e.x, e.y, e.z, CoopLogWeapon(e.a));
}

// guest: the host's player was attached to a vehicle: mine rides it too, beside the host or on its other side (GuestRideFrame places it)
static void
RideBesideHost(const CutEv &e)
{
	if(!CoopWeaponOK(e.a)) return;
	guest.game.rideWant = true;
	guest.game.rideSince = NowMs();
	guest.game.rideWeapon = e.a;
	guest.game.rideVeh = e.id;
	guest.game.rideRot = e.tx;
	guest.game.rideHostOff = CVector(e.x, e.y, e.z);
	guest.game.rideBeside = CoopRideBeside(e.col, e.tx);
	bool mirrored;
	guest.game.rideOff = CoopRideOff(guest.game.rideHostOff, guest.game.rideBeside, CoopGuestNum(), &mirrored);
	// the other side of the vehicle, facing out too (the attach type faces 0 front 1 left 2 back 3 right)
	guest.game.rideType = !mirrored ? e.col : e.col == 1 ? 3 : e.col == 3 ? 1 : e.col;
	// always on
	printf("[COOP] the host's script attached the host to vehicle %d (offset %.1f %.1f %.1f, facing %.0f, weapon %d): mine goes %s\n",
		e.id, e.x, e.y, e.z, e.tx, CoopLogWeapon(e.a), mirrored ? "on its other side" : "beside it");
}

// guest: the host's player came off its stand or vehicle: mine too
static void
OffMyStand(void)
{
	CPlayerPed *me = FindPlayerPed();
	guest.game.standWant = false;
	guest.game.rideWant = false;
	if(standOwnSlot >= 0) standOwnBackAt = NowMs() | 1;
	// off a flying vehicle: beside the host once the script has set it down (GuestRideFrame)
	if(me && me->m_attachedTo && me->m_attachedTo->IsVehicle()) guest.game.rideLandAt = NowMs() | 1;
	// always on
	if(me && me->m_attachedTo){
		me->DettachPedFromEntity();
		printf("[COOP] off my stand: the host's script took the host off its own\n");
	}
}

// guest: my copy of the vehicle a scene's actors are attached to (Supply & Demand's talk in the boat) is held still while the scene is
// loaded, as the script's FREEZE_CAR_POSITION holds the host's: the waves rocked the copy between two lists and the actors shook with it.
// One that moves on the host is left to its lists.
static void
CutsceneRideFrame(void)
{
	const float STILL_SPEED = 0.02f;	// m per 20 ms step: the list places a slower vehicle where the host has it
	if(!guest.game.cutRide) return;
	CVehicle *v = CPools::GetVehicle(guest.game.cutRide);
	MirrorVeh *m = v ? FindMirrorVeh(v) : nil;
	bool hold = m && CCutsceneMgr::HasLoaded() && !Predicting(v) && m->speed.MagnitudeSqr() < STILL_SPEED*STILL_SPEED;
	if(v && (bool)v->bIsFrozen != hold){
		v->bIsFrozen = hold;
		printf("[COOP] the scene's vehicle %d %s\n", m ? m->id : -1, hold ? "held still" : "let go");	// always on
	}
	if(hold) m->speed = m->turn = CVector(0.0f, 0.0f, 0.0f);
	if(!v || !CCutsceneMgr::HasLoaded()) guest.game.cutRide = 0;
}

// guest: a cutscene object attached to a bone, frame or vehicle; a vehicle not made here yet is waited for
static void
AttachCutsceneObject(const CutEv &e)
{
	CObject *o = CutObj(e.id);
	CEntity *to = nil;
	if(e.type == CUT_CUTSCENE_VEHICLE){
		CCoop::CutsceneObjectAttached(o);	// the lead rides: the follower hides
		MirrorVeh *m = FindMirrorVehById(e.id2);
		to = m ? (CEntity*)m->veh : (FindPlayerVehicle() && e.col ? (CEntity*)FindPlayerVehicle() : nil);
	}
	else to = CutObj(e.id2);
	// my copy of the vehicle is not made yet (a car the script created this frame): GuestCutAttachFrame tries for 5 s
	if(e.type == CUT_CUTSCENE_VEHICLE && o && !to && CCutsceneMgr::HasLoaded()){
		for(int k = 0; k < (int)ARRAY_SIZE(guest.game.cutAttach); k++) if(!guest.game.cutAttach[k].until){
			guest.game.cutAttach[k].obj = e.id;
			guest.game.cutAttach[k].veh = e.id2;
			guest.game.cutAttach[k].until = NowMs() + 5000;
			break;
		}
		printf("[COOP] cutscene object %d waits for my copy of vehicle %d\n", e.id, e.id2);
		return;
	}
	if(!CCutsceneMgr::HasLoaded() || !o || !to){
		printf("[COOP] cutscene attach %d: object %d or its parent %d is not here (loaded %d)\n",
			e.type, e.id, e.id2, (int)CCutsceneMgr::HasLoaded());
		return;
	}
	if(e.type == CUT_CUTSCENE_BONE) CCutsceneMgr::AttachObjectToBone(o, (CObject*)to, e.a);
	else if(e.type == CUT_CUTSCENE_COMPONENT){
		char n[9];
		memcpy(n, e.name, 8);
		n[8] = 0;
		CCutsceneMgr::AttachObjectToFrame(o, to, n);
	}
	else{
		CCutsceneMgr::AttachObjectToParent(o, to);
		if(!Predicting((CVehicle*)to)) guest.game.cutRide = CPools::GetVehicleRef((CVehicle*)to);
	}
	printf("[COOP] cutscene object %d attached (%s) to %d\n",
		e.id, e.type == CUT_CUTSCENE_BONE ? "bone" : e.type == CUT_CUTSCENE_COMPONENT ? "frame" : "vehicle", e.id2);
}

// guest: ENSURE_PLAYER_HAS_DRIVE_BY_WEAPON for my seated player, as the command does it
static void
GiveDriveByWeapon(const CutEv &e)
{
	CPlayerPed *me = FindPlayerPed();
	if(!me || !me->bInVehicle) return;
	if(me->GetWeapon(WEAPONSLOT_SUBMACHINEGUN).m_eWeaponType){
		if((int)me->GetWeapon(WEAPONSLOT_SUBMACHINEGUN).m_nAmmoTotal < e.a)
			me->SetAmmo(me->GetWeapon(WEAPONSLOT_SUBMACHINEGUN).m_eWeaponType, e.a);
	}
	else{
		GiveExactWeapon(me, WEAPONTYPE_UZI, e.a, false);
		if(me->m_storedWeapon == WEAPONTYPE_UNIDENTIFIED) me->m_storedWeapon = me->GetWeapon()->m_eWeaponType;
		WeaponInHand(me, WEAPONTYPE_UZI);
	}
	printf("[COOP] script drive-by weapon for the guest (%d rounds)\n", e.a);
}

// guest: what the host's script sets for "the player's" screen and pad, on mine too (undone at link loss, GameScriptLinkLost)
static void
PlayerScreenPadEvent(const CutEv &e)
{
	switch(e.type){
		// SET_PLAYER_DRUNKENNESS
		case CUT_DRUNKENNESS:
			if(CPlayerPed *me = FindPlayerPed()){
				// 0: faded out, whose last step clears the blur (the script's own CMBlur::ClearDrunkBlur)
				if(e.a <= 0 && me->m_nDrunkenness) me->m_nFadeDrunkenness = 1;
				else{
					me->m_nDrunkenness = Clamp(e.a, 0, 255);
					me->m_nFadeDrunkenness = 0;
				}
			}
			printf("[COOP] script drunkenness %d for the guest\n", e.a);
			break;
		// SET_DRUNK_INPUT_DELAY
		case CUT_DRUNK_INPUT_DELAY:
			CPad::GetPad(0)->SetDrunkInputDelay(Clamp(e.a, 0, CPad::DRUNK_STEERING_BUFFER_SIZE - 1));
			printf("[COOP] script drunk input delay %d for the guest\n", e.a);
			break;
		// DISPLAY_RADAR
		case CUT_RADAR:
			CHud::m_HideRadar = e.a != 0;
			printf("[COOP] script radar %s for the guest\n", e.a ? "hidden" : "shown");
			break;
		// SET_PLAYER_IS_IN_STADIUM
		case CUT_IN_STADIUM:
			CTheScripts::bPlayerIsInTheStatium = e.a != 0;
			printf("[COOP] script stadium flag %d for the guest\n", e.a);
			break;
		// OVERRIDE_NEXT_RESTART
		case CUT_OVERRIDE_RESTART:
			CRestart::OverrideNextRestart(CVector(e.x, e.y, e.z), e.tx);
			printf("[COOP] script overrides my next restart: %.1f %.1f %.1f\n", e.x, e.y, e.z);
			break;
		// CANCEL_OVERRIDE_RESTART
		case CUT_CANCEL_OVERRIDE_RESTART:
			CRestart::CancelOverrideRestart();
			printf("[COOP] script cancels my restart override\n");
			break;
		// FORCE_RAIN
		case CUT_FORCE_RAIN:
			CWeather::bScriptsForceRain = e.a != 0;
			printf("[COOP] script forces rain %d for the guest\n", e.a);
			break;
		// SWITCH_SECURITY_CAMERA / SWITCH_LIFT_CAMERA
		case CUT_CAMERA_OVERLAY:
			if(e.a == 0) CSpecialFX::bVideoCam = e.id != 0; else CSpecialFX::bLiftCam = e.id != 0;
			printf("[COOP] script %s camera overlay %d for the guest\n", e.a ? "lift" : "security", e.id);
			break;
		// FLASH_HUD_OBJECT
		case CUT_FLASH_HUD:
			CHud::m_ItemToFlash = e.a;
			printf("[COOP] script flashes HUD item %d for the guest\n", e.a);
			break;
		// SHUT_PLAYER_UP
		case CUT_SHUT_PLAYER_UP:
			DMAudio.ShutUpPlayerTalking(e.a != 0);
			printf("[COOP] script shuts the player up %d for the guest\n", e.a);
			break;
		// SET_PLAYER_MOOD
		case CUT_PLAYER_MOOD:
			DMAudio.SetPlayersMood(e.a, e.id);
			printf("[COOP] script mood %d for %d ms for the guest\n", e.a, e.id);
			break;
	}
}

// guest: the cutscene prop commands only VC has (objects named by the host's handles, cutMap, as SET_CUTSCENE_ANIM's)
static void
CutscenePropEvent(const CutEv &e)
{
	switch(e.type){
		// LOAD_UNCOMPRESSED_ANIM (before the cutscene loads)
		case CUT_LOAD_UNCOMPRESSED_ANIM: {
			char n[9];
			memcpy(n, e.name, 8);
			n[8] = 0;
			CCutsceneMgr::LoadAnimationUncompressed(n);
			printf("[COOP] cutscene anim %s loads uncompressed\n", n);
			break;
		}
		// SET_CUTSCENE_ANIM_TO_LOOP
		case CUT_CUTSCENE_ANIM_LOOP: {
			char n[9];
			memcpy(n, e.name, 8);
			n[8] = 0;
			if(CCutsceneMgr::HasLoaded()) CCutsceneMgr::SetCutsceneAnimToLoop(n);
			printf("[COOP] cutscene anim %s loops\n", n);
			break;
		}
		// ADD_BIG_GUN_FLASH
		case CUT_BIG_GUN_FLASH:
			CWeapon::AddGunFlashBigGuns(CVector(e.x, e.y, e.z), CVector(e.tx, e.ty, e.tz));
			{
				static uint32 said;
				if(CoopEvery(said, 2000)){
					printf("[COOP] script's big gun flash at %.0f %.0f %.0f shown\n", e.x, e.y, e.z);
				}
			}
			break;
		// CREATE_DUST_EFFECT_FOR_CUTSCENE_HELI: under my copy of the heli
		case CUT_CUTSCENE_PROP_113:
			if(CObject *o = CutObj(e.id)) CVehicle::HeliDustGenerate(o, e.x, e.y, e.a);
			break;
		// DISABLE_CUTSCENE_SHADOWS
		case CUT_CUTSCENE_SHADOWS_OFF:
			CCutsceneMgr::DisableCutsceneShadows();
			break;
		case CUT_CUTSCENE_BONE: case CUT_CUTSCENE_COMPONENT: case CUT_CUTSCENE_VEHICLE:	// ATTACH_CUTSCENE_OBJECT_TO_BONE / _TO_COMPONENT / _TO_VEHICLE
			AttachCutsceneObject(e);
			break;
	}
}

// TURN_PLAYER_TO_FACE_CHAR, PLAYER_LOOK_AT_CHAR_ALWAYS and STOP_PLAYER_LOOKING for the guest's own player
void ScriptPlayerLooksAtChar(CPed *, CPed *);	// vc/script.cpp
void ScriptPlayerStopsLooking(CPed *);
static void
PlayerLookEvent(const CutEv &e)
{
	CPlayerPed *me = FindPlayerPed();
	if(!me) return;
	if(e.type == CUT_STOP_PLAYER_LOOKING){
		ScriptPlayerStopsLooking(me);
		printf("[COOP] script: the player stops looking for the guest\n");	// always on
		return;
	}
	if(e.type == CUT_TURN_PLAYER_TO_CHAR){
		if(me->bInVehicle) return;
		CVector2D d(me->GetPosition().x - e.x, me->GetPosition().y - e.y);
		if(!e.a && d.MagnitudeSqr() > SQR(30.0f)){
			printf("[COOP] script turns the player to %.0f %.0f: mine is %.0f m off, left as it is\n", e.x, e.y, d.Magnitude());
			return;
		}
		float angle = CGeneral::GetATanOfXY(d.x, d.y) + HALFPI;
		if(angle > TWOPI) angle -= TWOPI;
		me->m_fRotationCur = me->m_fRotationDest = angle;
		me->SetHeading(angle);
		printf("[COOP] script turns the player to face %.0f %.0f for the guest: heading %.0f\n", e.x, e.y, RADTODEG(angle));	// always on
		return;
	}
	CPed *at = e.id == -1 ? (CPed *)proxy : nil;
	for(int k = 0; !at && k < COOP_MIRROR_PEDS; k++)
		if(guest.mirrorPeds[k].ped && guest.mirrorPeds[k].id == e.id) at = guest.mirrorPeds[k].ped;
	if(!at || (at->GetPosition() - me->GetPosition()).MagnitudeSqr() > SQR(50.0f)){
		printf("[COOP] script: the player looks at char %d: %s\n", e.id, at ? "mine is over 50 m from it" : "no copy of it here");
		return;
	}
	ScriptPlayerLooksAtChar(me, at);
	printf("[COOP] script: the player looks at char %d for the guest\n", e.id);	// always on
}

void
GameRcEvent(const CutEv &e)
{
	switch(e.type){
		// GIVE_REMOTE_CONTROLLED_MODEL_TO_PLAYER: the host made one for the guest (RcGuestFrame)
		case CUT_RC_GIVEN:
			if(guest.game.rcOn) break;
			guest.game.rcId = e.id;
			guest.game.rcModel = e.a;
			guest.game.rcSince = NowMs();
			guest.game.rcEnd = 0;
			printf("[COOP] script gave me an RC car: host car %d (model %d)\n", e.id, e.a);
			break;
		case CUT_RC_HIT:	// the host's copy of my RC car was hit (a worker's hammer or pistol, SERG3): my RC's health is mine
			HitMyRc(e);
			break;
		// LOAD_MISSION_TEXT on the host: the guest runs no script, so a counter's or timer's mission key (TEX3_11) read "missing"
		case CUT_LOAD_MISSION_TEXT:
			LoadHostMissionText(e);
			break;
		// TAKE_REMOTE_CONTROLLED_CAR_FROM_PLAYER / BLOW_UP_RC_BUGGY
		case CUT_RC_ENDED:
			if(guest.game.rcId){
				guest.game.rcEnd = 1;
				guest.game.rcBlow = e.a != 0;
			}
			break;
		// ATTACH_CHAR_TO_OBJECT of the host's player (The Shootist's range stands): mine is beside it, with the same gun (GuestStandFrame)
		case CUT_ATTACH_CHAR_TO_OBJECT:
			StandBesideHost(e);
			break;
		// ATTACH_CHAR_TO_CAR of the host's player (Phnom Penh '86: the door gun of Lance's helicopter): mine rides it too
		// (GuestRideFrame)
		case CUT_ATTACH_CHAR_TO_CAR:
			RideBesideHost(e);
			break;
		case CUT_DETACH_CHAR_FROM_CAR:	// DETACH_CHAR_FROM_CAR of the host's player: off my stand too
			OffMyStand();
			break;
		case CUT_CELLPHONE: {	// the cellphone call begins (a 1) or ends (a 0); id: who is on it (1 host, 2 me)
			CPlayerPed *me = FindPlayerPed();
			if(e.id == 2 && me){
				guest.link.game.answeringMobile = e.a != 0;
				if(e.a) me->SetAnswerMobile(); else me->ClearAnswerMobile();
			}
			if(!e.a) guest.game.cellSlot = 0;
			printf("[COOP] cellphone: the %s's call %s\n", e.id == 2 ? "guest" : "host", e.a ? "begins" : "ends");	// always on
			break; }
		// an arena's car for me (GuestRaceFrame)
		case CUT_ARENA_CAR:
			guest.game.seatId = e.id;
			guest.game.seatArea = e.a;
			guest.game.seatAt = CVector(e.x, e.y, e.z);
			guest.game.seatSince = NowMs();
			// always on
			printf("[COOP] the arena's car %d at %.1f %.1f %.1f is mine to sit in\n", e.id, e.x, e.y, e.z);
			break;
		// Hotring: my laps, place, the race's state
		case CUT_HOTRING_RESULT:
			guest.game.raceLaps = e.a;
			guest.game.racePos = e.id;
			guest.game.raceFlags = e.id2;
			guest.game.raceAt = e.id2 ? NowMs() : 0;
			break;
		case CUT_MISSION_CONTACT:
			guest.game.cellSlot = e.id == 1 ? e.a + 1 : 0;
			break;
		// what the host's script sets for "the player's" screen and pad: mine too (undone at link loss, GameScriptLinkLost)
		case CUT_DRUNKENNESS: case CUT_DRUNK_INPUT_DELAY: case CUT_RADAR: case CUT_IN_STADIUM: case CUT_OVERRIDE_RESTART:
		case CUT_CANCEL_OVERRIDE_RESTART: case CUT_FORCE_RAIN: case CUT_CAMERA_OVERLAY: case CUT_FLASH_HUD: case CUT_SHUT_PLAYER_UP:
		case CUT_PLAYER_MOOD:
			PlayerScreenPadEvent(e);
			break;
		case CUT_TURN_PLAYER_TO_CHAR: case CUT_PLAYER_LOOK_AT_CHAR: case CUT_STOP_PLAYER_LOOKING:
			PlayerLookEvent(e);
			break;
		// the cutscene prop commands only VC has. Objects are named by the host's handles (cutMap, as SET_CUTSCENE_ANIM's)
		case CUT_LOAD_UNCOMPRESSED_ANIM: case CUT_CUTSCENE_ANIM_LOOP: case CUT_BIG_GUN_FLASH: case CUT_CUTSCENE_PROP_113:
		case CUT_CUTSCENE_SHADOWS_OFF: case CUT_CUTSCENE_BONE: case CUT_CUTSCENE_COMPONENT: case CUT_CUTSCENE_VEHICLE:
			CutscenePropEvent(e);
			break;
		// FREEZE_CHAR_POSITION of the player's ped
		case CUT_FREEZE_CHAR:
			if(CPlayerPed *me = FindPlayerPed()){
				me->bIsFrozen = e.a != 0;
				guest.game.frozeMe = e.a != 0;
			}
			printf("[COOP] script freezes the player: %d for the guest\n", e.a);
			break;
		// SET_CHAR_DROWNS_IN_WATER of the player's ped
		case CUT_CHAR_DROWNS:
			if(CPlayerPed *me = FindPlayerPed()) me->bDrownsInWater = e.a != 0;
			printf("[COOP] script: the player drowns in water %d for the guest\n", e.a);
			break;
		case CUT_DRIVEBY_WEAPON:	// ENSURE_PLAYER_HAS_DRIVE_BY_WEAPON, as the command does it
			GiveDriveByWeapon(e);
			break;
		// PLAY_ANNOUNCEMENT
		// a voice line of the call: the host's is heard where the host stands, mine everywhere (CellFrame)
		case CUT_ANNOUNCEMENT:
			if(e.a >= 0 && e.a <= 1){
				DMAudio.PlayRadioAnnouncement(e.a + STREAMED_SOUND_ANNOUNCE_BRIDGE_CLOSED);
				printf("[COOP] script radio announcement %d for the guest\n", e.a);
			}
			break;
	}
}

// generated from main.scm: the locate before each LOAD_AND_LAUNCH_MISSION_INTERNAL (vx >= 0: globals)
static const struct { int16 n, vx, vy, vz; float x, y, z; } missionContacts[] = {
	{ 2, -1, -1, -1, 204.2f, -1287.8f, 14.4f },
	{ 3, 456, 457, 458, 0, 0, 0 },
	{ 4, 456, 457, 458, 0, 0, 0 },
	{ 5, 456, 457, 458, 0, 0, 0 },
	{ 6, 456, 457, 458, 0, 0, 0 },
	{ 7, 459, 460, 461, 0, 0, 0 },
	{ 8, 459, 460, 461, 0, 0, 0 },
	{ 9, 459, 460, 461, 0, 0, 0 },
	{ 10, 459, 460, 461, 0, 0, 0 },
	{ 11, 459, 460, 461, 0, 0, 0 },
	{ 12, 462, 463, 464, 0, 0, 0 },
	{ 13, 462, 463, 464, 0, 0, 0 },
	{ 14, 462, 463, 464, 0, 0, 0 },
	{ 15, 462, 463, 464, 0, 0, 0 },
	{ 16, 510, 511, 512, 0, 0, 0 },
	{ 17, -1, -1, -1, 491.0f, -77.7f, 10.4f },
	{ 18, 465, 466, 467, 0, 0, 0 },
	{ 19, 465, 466, 467, 0, 0, 0 },
	{ 20, 465, 466, 467, 0, 0, 0 },
	{ 21, 468, 469, 470, 0, 0, 0 },
	{ 22, 468, 469, 470, 0, 0, 0 },
	{ 23, 468, 469, 470, 0, 0, 0 },
	{ 24, 468, 469, 470, 0, 0, 0 },
	{ 25, 492, 493, 494, 0, 0, 0 },
	{ 26, 492, 493, 494, 0, 0, 0 },
	{ 27, 471, 472, 473, 0, 0, 0 },
	{ 28, 471, 472, 473, 0, 0, 0 },
	{ 29, 471, 472, 473, 0, 0, 0 },
	{ 30, 471, 472, 473, 0, 0, 0 },
	{ 31, -1, -1, -1, -378.3f, -579.8f, 24.5f },
	{ 32, -1, -1, -1, -397.4f, -561.3f, 18.7f },
	{ 33, -1, -1, -1, -348.5f, -541.8f, 16.4f },
	{ 34, 474, 475, 476, 0, 0, 0 },
	{ 35, 474, 475, 476, 0, 0, 0 },
	{ 36, 474, 475, 476, 0, 0, 0 },
	{ 37, 474, 475, 476, 0, 0, 0 },
	{ 38, 474, 475, 476, 0, 0, 0 },
	{ 39, 474, 475, 476, 0, 0, 0 },
	{ 40, 474, 475, 476, 0, 0, 0 },
	{ 41, 474, 475, 476, 0, 0, 0 },
	{ 42, 474, 475, 476, 0, 0, 0 },
	{ 43, 474, 475, 476, 0, 0, 0 },
	{ 44, 474, 475, 476, 0, 0, 0 },
	{ 45, 474, 475, 476, 0, 0, 0 },
	{ 46, 474, 475, 476, 0, 0, 0 },
	{ 47, 474, 475, 476, 0, 0, 0 },
	{ 48, 474, 475, 476, 0, 0, 0 },
	{ 49, 474, 475, 476, 0, 0, 0 },
	{ 50, 474, 475, 476, 0, 0, 0 },
	{ 51, 474, 475, 476, 0, 0, 0 },
	{ 52, -1, -1, -1, -378.3f, -579.8f, 24.5f },
	{ 53, 477, 478, 479, 0, 0, 0 },
	{ 54, 477, 478, 479, 0, 0, 0 },
	{ 55, 477, 478, 479, 0, 0, 0 },
	{ 56, 480, 481, 482, 0, 0, 0 },
	{ 57, 480, 481, 482, 0, 0, 0 },
	{ 58, 480, 481, 482, 0, 0, 0 },
	{ 59, 480, 481, 482, 0, 0, 0 },
	{ 60, 483, 484, 485, 0, 0, 0 },
	{ 61, 483, 484, 485, 0, 0, 0 },
	{ 62, 483, 484, 485, 0, 0, 0 },
	{ 63, 486, 487, 488, 0, 0, 0 },
	{ 64, 486, 487, 488, 0, 0, 0 },
	{ 65, 486, 487, 488, 0, 0, 0 },
	{ 66, -1, -1, -1, -665.63f, 1231.86f, 10.1f },
	{ 67, 516, 517, 518, 0, 0, 0 },
	{ 68, 519, 520, 521, 0, 0, 0 },
	{ 69, 522, 523, 524, 0, 0, 0 },
	{ 70, 525, 526, 527, 0, 0, 0 },
	{ 71, 528, 529, 530, 0, 0, 0 },
	{ 79, -1, -1, -1, -1110.33f, 1331.1f, 20.1119f },
	{ 80, -1, -1, -1, -1110.33f, 1331.1f, 20.1119f },
	{ 81, -1, -1, -1, -1110.33f, 1331.1f, 20.1119f },
	{ 82, -1, -1, -1, -967.705f, -827.3f, 5.7702f },
};

// A mission picked from the menu past Phnom Penh '86 (COK_2, script 13) gets the mainland it opens: its passed block (mission 13, 13985-14584) sets $847,
// stops the hurricanes, deletes the bridge barriers, opens the bridge roads and adds the mainland's restart points. The select sets up no earlier progress,
// and a later mission would lead over a closed bridge.
static void
OpenMainland(int n)
{
	int32 *flag = (int32*)&CTheScripts::ScriptSpace[847*4];
	if(n <= 13 || *flag) return;
	*flag = 1;
	CStats::NoMoreHurricanes = 0;
	CRestart::AddHospitalRestartPoint(CVector(-822.7f, 1157.9f, 10.1f), 4.0f);
	CRestart::AddPoliceRestartPoint(CVector(-659.5f, 760.4f, 10.5f), 133.0f);
	CRestart::AddHospitalRestartPoint(CVector(-885.2f, -470.4f, 12.1f), 276.0f);
	CRestart::AddPoliceRestartPoint(CVector(-871.9f, -682.3f, 10.2f), 328.1f);
	static const float roads[][6] = { { 189.8f, 230.3f, 0, 248, 258.5f, 30 }, { -38, 84.3f, 0, -102.3f, 95.1f, 30 }, { 175, 236.1f, 0, 161, 242.4f, 30 },
		{ 149.8f, 231.4f, 0, 136, 235.3f, 30 }, { 63.4f, 188.6f, 0, 49.4f, 189.7f, 30 }, { -214.6f, -948.8f, 0, -258.7f, -920.6f, 30 },
		{ -787.8f, -519.4f, 10, -657.5f, -475.2f, 20 }, { -99.8f, 1041.9f, 0, -129, 1097.4f, 30 } };
	static const bool peds[] = { true, true, false, false, false, true, true, true };
	for(int i = 0; i < ARRAY_SIZE(roads); i++){
		const float *r = roads[i];
		float x1 = Min(r[0], r[3]), x2 = Max(r[0], r[3]), y1 = Min(r[1], r[4]), y2 = Max(r[1], r[4]), z1 = Min(r[2], r[5]),
			z2 = Max(r[2], r[5]);
		ThePaths.SwitchRoadsOffInArea(x1, x2, y1, y2, z1, z2, false);
		if(peds[i]) ThePaths.SwitchPedRoadsOffInArea(x1, x2, y1, y2, z1, z2, false);
	}
	static const int barriers[] = { 1782, 1783, 1779, 1784, 1781 };
	for(int i = 0; i < ARRAY_SIZE(barriers); i++){
		CObject *o = CPools::GetObjectPool()->GetAt(*(int32*)&CTheScripts::ScriptSpace[barriers[i]*4]);
		if(!o) continue;
		CWorld::Remove(o);
		CWorld::RemoveReferencesToDeletedObject(o);
		delete o;
	}
	int mi = CTheScripts::UsedObjectArray[31].index;	// $1779 comes back as the open gate
	CStreaming::RequestModel(mi, STREAMFLAGS_DONT_REMOVE);
	CStreaming::LoadAllRequestedModels(false);
	CObject *o = new CObject(mi, false);
	if(!o) return;	// the object pool is full
	o->ObjectCreatedBy = MISSION_OBJECT;
	o->SetPosition(CVector(-712.524f, -489.428f, 12.549f));
	o->SetOrientation(0.0f, 0.0f, 0.0f);
	o->GetMatrix().UpdateRW();
	o->UpdateRwFrame();
	CWorld::Add(o);
	*(int32*)&CTheScripts::ScriptSpace[1779*4] = CPools::GetObjectPool()->GetIndex(o);
	static const int gens[] = { 1844, 1867, 1842, 1843 };	// the four parked cars it switches on (14556-14577)
	for(int i = 0; i < ARRAY_SIZE(gens); i++){
		int32 g = *(int32*)&CTheScripts::ScriptSpace[gens[i]*4];
		if(g >= 0 && g < NUM_CARGENS) CTheCarGenerators::CarGeneratorArray[g].SwitchOn();
	}
	CTheScripts::StartNewScript(47526)->m_bIsActive = true;	// and the thread it starts (14584: the Malibu's contact marker)
	printf("[COOP] mission select: mission %d is past COK_2, the mainland opened (bridges, roads, restarts, 4 car generators, the Malibu thread)\n",
		n);
}

// A mission picked from the menu starts where its contact's marker is (the locate the main script waits in before launching it), on foot,
// in the interior the marker's floor belongs to: FIN_1 (and every mansion mission) had the host on the driveway by its first car.
bool
PlaceAtContact(int n)
{
	if(!GameScriptKnown()) return false;
	OpenMainland(n);
	CVector at(0.0f, 0.0f, 0.0f);
	for(int i = 0; i < ARRAY_SIZE(missionContacts); i++){
		if(missionContacts[i].n != n) continue;
		if(missionContacts[i].vx < 0) at = CVector(missionContacts[i].x, missionContacts[i].y, missionContacts[i].z);
		else
			at = CVector(*(float*)&CTheScripts::ScriptSpace[missionContacts[i].vx*4],
				*(float*)&CTheScripts::ScriptSpace[missionContacts[i].vy*4], *(float*)&CTheScripts::ScriptSpace[missionContacts[i].vz*4]);
		break;
	}
	CPlayerPed *me = FindPlayerPed();
	if(!me || at.MagnitudeSqr2D() < 1.0f) return false;	// no contact known (or its globals not set yet): the first car decides, as before
	if(me->bInVehicle) WarpPlayerOutOfCar(me);
	CTimer::Stop();
	CStreaming::LoadSceneCollision(at);	// LoadScene loads no collision: the floor probe found nothing
	CStreaming::LoadScene(at);
	CColPoint cp;
	CEntity *ent = nil;
	int area = AREA_MAIN_MAP;
	if(CWorld::ProcessVerticalLine(at + CVector(0.0f, 0.0f, 1.0f), at.z - 3.0f, cp, ent, true, false, false, false, false, false, nil)
	   && ent && ent->IsBuilding() && ent->m_area != AREA_EVERYWHERE)
		area = ent->m_area;
	if(area != CGame::currArea){
		CGame::currArea = area;
		CStreaming::RemoveBuildingsNotInArea(area);
		CStreaming::LoadScene(at);
	}
	CTimer::Update();
	me->Teleport(at);
	printf("[COOP] mission select: mission %d starts at its contact %.1f %.1f %.1f, area %d\n", n, at.x, at.y, at.z, area);
	return true;
}

void GameSendMisc(MiscHeader &h, uint8 *out) {}
bool GameMiscPart(int part, const uint8 *body, int size) { return false; }

// VC's interior doors are the script SHIT's (main space): a locate at each door warps the player in or out and sets the area. The guest
// runs no script, and the host's counting the guest there warped it in and straight back out (CCoop::DoorScript). The guest's own game
// walks it through the same doors, at the same spots, while the host's script has them open (the gate globals, MiscGame.doorGates).
// A vehicle goes through as in the script (DoorVehicle): along at the mall and the mansion, left at the door at the others (the script deletes
// it there; here it stays, the other player may sit on it). A way out is open whenever the door's block runs: $313 (on a
// mission) shuts only the strip club's and the Malibu's ways in, and $993-$995 only pick the fade (a guest inside when a mission started never got out).
enum {
	DOOR_OPEN = 1,	// $1084 == 1, or the player in the door's zone (InteriorDoor.zone): every door
	DOOR_STRIP = 2,	// $313 == 0
	DOOR_STRIP2 = 4,	// $999 == 1
	DOOR_MALIBU = 8,	// $996 == 0
	DOOR_POLICE = 16,	// $313 == 0 (no mission), $997 == 1 or $1000 == 1: the police station's way in
	DOOR_MANSION_FRONT = 32,	// $1001 > 1
	DOOR_MANSION = 64,	// $239 == 0
	DOOR_BANK = 128,	// $251 == 1
};

static uint8
DoorGates(void)
{
	if(!GameScriptKnown()) return 0;
	uint8 g = 0;
	if(CoopScriptVar(1084) == 1) g |= DOOR_OPEN;
	bool onMission = CCoop::OnMissionFor(true);	// $313, not for the host's own taxi job
	if(!onMission) g |= DOOR_STRIP;
	if(CoopScriptVar(999) == 1) g |= DOOR_STRIP2;
	if(CoopScriptVar(996) == 0) g |= DOOR_MALIBU;
	if(CoopScriptVar(1001) > 1) g |= DOOR_MANSION_FRONT;
	if(CoopScriptVar(239) == 0) g |= DOOR_MANSION;
	if(CoopScriptVar(251) == 1) g |= DOOR_BANK;
	if(!onMission || CoopScriptVar(997) == 1 || CoopScriptVar(1000) == 1) g |= DOOR_POLICE;
	return g;
}

// what a door does with the vehicle its player comes in
enum DoorVehicle {
	DOOR_LEAVE_BIKE,	// a bike or a caddy stays behind, its player goes on foot; no other vehicle
	DOOR_LEAVE_ANY,
	DOOR_RIDE_BIKE,	// a bike or a caddy goes along; no other vehicle
	DOOR_RIDE_ANY,
};
struct DoorSpot {
	// 0 a locate (centre and half sizes), 1 a box (two corners), 2 the script's angled area (one side's two ends, z from and to, then the
	// other side's length)
	uint8 kind;
	float a[7];
	float to[4];	// where it puts the player, heading in degrees (-1: kept)
};
struct InteriorDoor {
	const char *name, *zone, *inKey;	// zone: IS_PLAYER_IN_ZONE beside $1084 and exit PRINT_BIG key; inKey: entry PRINT_BIG key
	int area;
	uint8 enterGates, exitGates;
	DoorSpot in, out;	// in: the way in (outside) and the spot inside; out: the way out (inside) and the spot outside
	DoorVehicle inVeh, outVeh;
};
#define LOC(x,y,z,rx,ry,rz) 0, { x, y, z, rx, ry, rz }
#define BOX(x1,y1,z1,x2,y2,z2) 1, { x1, y1, z1, x2, y2, z2 }
#define ANG(x1,y1,z1,x2,y2,z2,w) 2, { x1, y1, z1, x2, y2, z2, w }
#define MALL(x,y,z,r,ix,iy,iz,ih,ox,oy,oz,oh) { "mall", "BEACH3", "MALL1", 4, DOOR_OPEN, DOOR_OPEN, \
	{ LOC(x,y,z,r,r,3.0f), { ix, iy, iz, ih } }, { LOC(x,y,z,r,r,3.0f), { ox, oy, oz, oh } }, DOOR_RIDE_BIKE, DOOR_RIDE_BIKE }
static const InteriorDoor interiorDoors[] = {	// read from main.scm (SHIT)
	{ "strip club", "BEACH1", "STRIP", 5, DOOR_OPEN|DOOR_STRIP|DOOR_STRIP2, DOOR_OPEN|DOOR_STRIP2,
	{ LOC(95.3f, -1468.3f, 9.5f, 1.5f, 1.5f, 3.0f), { 91.2f, -1460.9f, 10.0f, -1.0f } },
	{ LOC(92.23f, -1463.1f, 9.5f, 1.5f, 1.5f, 3.0f), { 97.7f, -1472.2f, 9.7f, -1.0f } } },
	{ "hotel", "BEACH1", "HOTEL", 1, DOOR_OPEN, DOOR_OPEN,
	{ BOX(222.0f, -1274.0f, 11.0f, 229.0f, -1280.7f, 14.0f), { 225.0f, -1277.3f, 11.5f, -1.0f } },
	{ BOX(235.0f, -1274.0f, 11.0f, 227.5f, -1280.7f, 16.0f), { 233.5f, -1278.45f, 11.0f, -1.0f } } },
	{ "area 11", "BEACH1", "SCARF", 11, DOOR_OPEN, DOOR_OPEN,
	{ LOC(26.95f, -1328.3f, 13.0f, 1.0f, 1.0f, 2.0f), { 27.19f, -1327.0f, 12.0f, -1.0f } },
	{ LOC(26.73f, -1329.8f, 13.0f, 1.0f, 1.0f, 2.0f), { 27.33f, -1331.1f, 11.8f, -1.0f } } },
	{ "malibu", "BEACH3", "MALIBU", 17, DOOR_OPEN|DOOR_STRIP|DOOR_MALIBU, DOOR_OPEN|DOOR_MALIBU,
	{ LOC(491.0f, -77.7f, 10.4f, 1.5f, 1.5f, 3.0f), { 484.2f, -72.5f, 9.5f, -1.0f } },
	{ LOC(488.6f, -75.4f, 10.4f, 1.5f, 1.5f, 3.0f), { 493.1f, -82.4f, 9.8f, -1.0f } } },
	{ "cafe", "HAVANA", "UMBERTO", 7, DOOR_OPEN, DOOR_OPEN,
	{ LOC(-1170.0f, -609.0f, 11.0f, 1.5f, 1.5f, 3.0f), { -1170.0f, -611.5f, 11.0f, -1.0f } },
	{ LOC(-1170.0f, -606.5f, 11.0f, 1.5f, 1.5f, 3.0f), { -1170.0f, -605.0f, 11.0f, -1.0f } } },
	{ "downtown", "DTOWN", "RANGE", 10, DOOR_OPEN, DOOR_OPEN,
	{ LOC(-667.85f, 1211.9f, 11.0f, 1.5f, 1.5f, 3.0f), { -667.8f, 1221.0f, 10.3f, -1.0f } },
	{ LOC(-667.8f, 1217.8f, 11.0f, 1.5f, 1.5f, 3.0f), { -667.8f, 1210.0f, 10.3f, -1.0f } }, DOOR_LEAVE_ANY, DOOR_LEAVE_ANY },
	{ "bank", "HAVANA", "BANKINT", 3, DOOR_OPEN|DOOR_BANK, DOOR_OPEN|DOOR_BANK,
	{ LOC(-896.5f, -341.0f, 13.4f, 1.4f, 1.4f, 3.0f), { -903.0f, -341.0f, 12.5f, -1.0f } },
	{ LOC(-900.0f, -340.9f, 13.4f, 1.5f, 1.5f, 3.0f), { -893.0f, -341.0f, 12.0f, -1.0f } } },
	MALL(448.8f, 999.9f, 18.4f, 3.5f, 448.3f, 1006.0f, 18.0f, 0.0f, 449.7f, 992.2f, 17.0f, 180.0f),
	MALL(380.1f, 999.0f, 19.4f, 3.5f, 380.0f, 1006.4f, 18.2f, 0.0f, 379.3f, 991.4f, 17.0f, 180.0f),
	MALL(353.3f, 1124.5f, 19.4f, 3.2f, 363.0f, 1124.4f, 17.5f, 270.0f, 344.5f, 1123.5f, 17.0f, 90.0f),
	MALL(367.8f, 1210.3f, 26.0f, 2.7f, 372.0f, 1210.0f, 24.4f, 270.0f, 364.0f, 1210.0f, 24.0f, 90.0f),
	MALL(380.6f, 1253.5f, 17.5f, 3.5f, 380.0f, 1246.7f, 18.0f, 180.0f, 378.0f, 1263.6f, 16.5f, 0.0f),
	MALL(448.0f, 1253.0f, 19.2f, 3.0f, 448.5f, 1245.0f, 18.0f, 180.0f, 449.0f, 1263.0f, 16.5f, 0.0f),
	MALL(474.5f, 1124.0f, 19.3f, 3.5f, 467.4f, 1123.7f, 17.0f, 90.0f, 482.0f, 1124.5f, 15.3f, 0.0f),
	{ "mansion front", "STARI", "MANSION", 2, DOOR_OPEN|DOOR_MANSION|DOOR_MANSION_FRONT, DOOR_OPEN,
	{ BOX(-382.0f, -558.5f, 18.537f, -375.0f, -554.5f, 24.537f), { -378.5f, -560.0f, 19.0f, 190.0f } },
	{ BOX(-382.0f, -554.5f, 18.537f, -375.0f, -550.5f, 24.537f), { -377.06f, -545.43f, 16.0f, -1.0f } }, DOOR_RIDE_ANY, DOOR_RIDE_ANY },
	{ "mansion roof", "STARI", "MANSION", 2, DOOR_OPEN|DOOR_MANSION, DOOR_OPEN,
	{ BOX(-340.402f, -579.221f, 34.52f, -331.269f, -568.389f, 38.113f), { -329.24f, -582.5f, 34.5f, -1.0f } },
	{ LOC(-330.1f, -578.9f, 34.5f, 2.0f, 2.0f, 3.0f), { -341.738f, -573.984f, 35.305f, -1.0f } }, DOOR_LEAVE_BIKE, DOOR_RIDE_ANY },
	{ "mansion side", "STARI", "MANSION", 2, DOOR_OPEN|DOOR_MANSION, DOOR_OPEN,
	{ LOC(-354.0f, -580.6f, 11.0f, 1.5f, 1.5f, 3.0f), { -338.5f, -578.8f, 10.6f, 270.0f } },
	{ LOC(-346.3f, -578.8f, 10.6f, 1.5f, 1.5f, 3.0f), { -354.0f, -586.0f, 10.6f, 180.0f } }, DOOR_RIDE_BIKE, DOOR_RIDE_ANY },
	{ "police station", "BEACH2", "POL_HQ", 12, DOOR_OPEN|DOOR_POLICE, DOOR_OPEN,
	{ ANG(399.0f, -474.5f, 11.0f, 394.3f, -470.8f, 14.5f, 2.5f), { 393.8f, -475.8f, 11.4f, 137.0f } },
	{ ANG(399.3f, -472.9f, 11.0f, 394.8f, -469.3f, 14.5f, 1.5f), { 399.38f, -468.6f, 10.7f, 330.0f } } },
};
#undef LOC
#undef BOX
#undef ANG

// The script's IS_PLAYER_IN_ANGLED_AREA (PlayerInAngledAreaCheckCommand): a rectangle with one side from a[0],a[1] to a[3],a[4], the other
// a[6] long at a right angle to it; how far p is along each side, 0..1 inside (m metres of margin)
static bool
InAngledSpot(const DoorSpot &d, const CVector &p, float m)
{
	float ang = CGeneral::GetRadianAngleBetweenPoints(d.a[0], d.a[1], d.a[3], d.a[4]) + HALFPI;
	CVector2D s1(d.a[3] - d.a[0], d.a[4] - d.a[1]), s2(d.a[6]*Sin(ang), -d.a[6]*Cos(ang)), r(p.x - d.a[0], p.y - d.a[1]);
	float l1 = s1.Magnitude(), l2 = s2.Magnitude();
	if(l1 < 0.01f || l2 < 0.01f) return false;
	float u = (r.x*s1.x + r.y*s1.y)/l1, v = (r.x*s2.x + r.y*s2.y)/l2;
	return u >= -m && u <= l1 + m && v >= -m && v <= l2 + m;
}
#undef MALL

static bool
InDoorSpot(const DoorSpot &d, const CVector &p)
{
	if(d.kind == 2) return InAngledSpot(d, p, 0.0f) && p.z >= Min(d.a[2], d.a[5]) && p.z <= Max(d.a[2], d.a[5]);
	if(d.kind == 1)
		return p.x >= Min(d.a[0], d.a[3]) && p.x <= Max(d.a[0], d.a[3]) && p.y >= Min(d.a[1], d.a[4]) && p.y <= Max(d.a[1], d.a[4])
		    && p.z >= Min(d.a[2], d.a[5]) && p.z <= Max(d.a[2], d.a[5]);
	return Abs(p.x - d.a[0]) < d.a[3] && Abs(p.y - d.a[1]) < d.a[4] && Abs(p.z - d.a[2]) < d.a[5];
}

static bool
NearDoorSpot(const DoorSpot &d, const CVector &p, float m)	// within m of the spot (2D)
{
	if(d.kind == 2) return InAngledSpot(d, p, m);
	if(d.kind == 1)
		return p.x >= Min(d.a[0], d.a[3]) - m && p.x <= Max(d.a[0], d.a[3]) + m && p.y >= Min(d.a[1], d.a[4]) - m
			&& p.y <= Max(d.a[1], d.a[4]) + m;
	return Abs(p.x - d.a[0]) < d.a[3] + m && Abs(p.y - d.a[1]) < d.a[4] + m;
}

static float
DistTo(const DoorSpot &d, const CVector &p)
{
	return (CVector2D(p) - CVector2D(d.to[0], d.to[1])).Magnitude();
}

// What the host's script does at a door (SET_AREA_VISIBLE, LOAD_SCENE): the area's buildings, models and floor loaded before the next frame is
// drawn. The guest would only drop the other area's buildings and let streaming bring the new ones in over seconds (interiors popping in).
static void
LoadAreaScene(int area, const CVector &at)
{
	uint32 t = NowMs();
	CTimer::Suspend();
	CGame::currArea = area;
	CStreaming::RemoveBuildingsNotInArea(area);
	CStreaming::LoadSceneCollision(at);
	CStreaming::LoadScene(at);
	CTimer::Resume();
	printf("[COOP] area %d scene loaded at %.0f %.0f %.0f in %d ms\n", area, at.x, at.y, at.z, (int)(NowMs() - t));
}

static bool
DoorTakesVehicle(DoorVehicle rule, CVehicle *v)	// the door works for a player in v (nil: on foot)
{
	enum { MODEL_CADDY = 187 };
	return !v || rule == DOOR_LEAVE_ANY || rule == DOOR_RIDE_ANY || v->IsBike() || v->GetModelIndex() == MODEL_CADDY;
}
static bool DoorRides(DoorVehicle rule) { return rule == DOOR_RIDE_BIKE || rule == DOOR_RIDE_ANY; }

bool
GameDoorRidesTo(const CVector &pos)
{
	for(int i = 0; i < (int)ARRAY_SIZE(interiorDoors); i++){
		const InteriorDoor &d = interiorDoors[i];
		if(DoorRides(d.inVeh) && DistTo(d.in, pos) < 1.0f || DoorRides(d.outVeh) && DistTo(d.out, pos) < 1.0f) return true;
	}
	return false;
}

// the warp the door script does, once this screen is black. v: the vehicle that goes along (nil: on foot)
static void
DoorWarp(CPed *me, CVehicle *v, const InteriorDoor &d, bool in)
{
	const DoorSpot *go = in ? &d.in : &d.out;
	int area = in ? d.area : AREA_MAIN_MAP;
	CVector p = me->GetPosition(), to(go->to[0], go->to[1], go->to[2]);
	// the other player stands where the door puts me: its avatar pushed me aside, and the strip club's way out is 0.7 m from where its way in puts one
	// (I was outside again at once, vc_door_strip_both). Set down 1.2 m on, straight away from the spot that leads back.
	if(haveRemote && !guest.link.game.doorGoHost && remote.area == area && (CVector2D(remote.x, remote.y) - CVector2D(to)).Magnitude() < 1.0f
		&& Abs(remote.z - to.z) < 3.0f){
		const DoorSpot &back = in ? d.out : d.in;
		CVector2D c = back.kind == 0 ? CVector2D(back.a[0], back.a[1]) : CVector2D((back.a[0] + back.a[3])*0.5f,
			(back.a[1] + back.a[4])*0.5f);
		CVector2D away = CVector2D(to) - c;
		if(away.Magnitude() > 0.1f){
			away.Normalise();
			to.x += away.x*1.2f;
			to.y += away.y*1.2f;
			printf("[COOP] door: the other player stands on the spot: set down 1.2 m on, at %.1f %.1f\n", to.x, to.y);
		}
	}
	printf("[COOP] door: %s %s (area %d -> %d) at %.1f %.1f %.1f, to %.1f %.1f %.1f\n",
		in ? "into" : "out of", d.name, CGame::currArea, area, p.x, p.y, p.z, to.x, to.y, to.z);
	guest.link.game.floorArea = area;
	guest.link.game.floorAt = guest.link.game.doorAt = NowMs();
	guest.link.game.floorOfHost = false;
	guest.link.game.floorPos = to;	// the door's own move is no warp to GuestAreaFrame (the mansion's side door puts me 15 m on)
	LoadAreaScene(area, to);
	if(v && v->pDriver != me);	// a passenger: the driver's game moves the vehicle
	else if(v){
		float heading = go->to[3] >= 0.0f ? DEGTORAD(go->to[3]) : v->GetForward().Heading();
		to.z += v->GetDistanceFromCentreOfMassToBaseOfModel();
		v->Teleport(to);
		v->SetHeading(heading);
		v->m_vecMoveSpeed = v->m_vecTurnSpeed = CVector(0.0f, 0.0f, 0.0f);
	}else{
		to.z += me->GetDistanceFromCentreOfMassToBaseOfModel();
		me->Teleport(to);
	}
	if(!v && go->to[3] >= 0.0f){
		me->m_fRotationCur = me->m_fRotationDest = DEGTORAD(go->to[3]);
		me->SetHeading(DEGTORAD(go->to[3]));
	}
	const char *key = in ? d.inKey : d.zone;
	// the script's PRINT_BIG <name> 3000 2: the command takes 1 off the style (2 here is WASTED's, in the heading font)
	if(key && key[0]) CMessages::AddBigMessage(TheText.Get(key), 3000, 1);
}

enum { DOOR_HOST_WAIT_MS = 3000 };	// how long the one aboard waits for the other's game
static const float DOOR_ARRIVED_M = 4.0f;

// guest: fading out at a door (as the script does, on this screen only): warp once black, then fade back in; true while a door warp runs
static bool
WarpAtDoorFade(CPed *me, uint32 now)
{
	if(!guest.link.game.doorGo) return false;
	int32 since = (int32)(now - guest.link.game.doorGoAt);
	if(TheCamera.GetScreenFadeStatus() != FADE_2 && since < 1500) return true;
	const InteriorDoor &d = interiorDoors[guest.link.game.doorGo - 1];
	bool in = guest.link.game.doorGoIn, go = true;
	CVehicle *v = me->bInVehicle ? me->m_pMyVehicle : nil;
	if(!guest.link.game.doorGoLoaded){
		if(guest.link.game.doorGoHost && remote.area != (in ? d.area : AREA_MAIN_MAP)){
			if(since < DOOR_HOST_WAIT_MS) return true;
			printf("[COOP] door: the host does not go %s %s: I stay\n", in ? "into" : "out of", d.name);
			go = false;
		}
		if(go){
			if(v && !DoorRides(in ? d.inVeh : d.outVeh)){
				printf("[COOP] door: I leave my vehicle at the door\n");
				if(v->pDriver == me) v->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
				WarpPlayerOutOfCar((CPlayerPed*)me);
				v = nil;
			}
			DoorWarp(me, v, d, in);
			guest.link.game.doorGoLoaded = true;
			guest.link.game.doorGoAt = now;
			since = 0;
		}
	}
	// a passenger stays in the dark until its vehicle is through
	if(go && v && v->pDriver != me && since < DOOR_HOST_WAIT_MS && DistTo(in ? d.in : d.out, v->GetPosition()) > DOOR_ARRIVED_M) return true;
	guest.link.game.doorGo = 0;
	TheCamera.Fade(0.5f, FADE_IN);
	guest.link.ownFadeUntil = now + 600;
	CPad::GetPad(0)->SetEnablePlayerControls(COOP_PLAYERCONTROL_SCRIPT);
	return true;
}

// guest, always on: 2 s after a door warp, where the player stands, its floor and the buildings drawn (or not) around it
static void
AuditDoorArrival(CPed *me, uint32 now)
{
	if(guest.link.game.doorAt && (int32)(now - guest.link.game.doorAt) > 2000){
		guest.link.game.doorAt = 0;
		CVector q = me->GetPosition();
		CColPoint cp;
		CEntity *ent = nil;
		bool hit = CWorld::ProcessVerticalLine(q + CVector(0.0f, 0.0f, 1.0f), q.z - 3.0f, cp, ent, true, false, false, false, false, false,
			nil);
		int n = 0;
		for(int i = CPools::GetBuildingPool()->GetSize()-1; i >= 0; i--){
			CBuilding *b = CPools::GetBuildingPool()->GetSlot(i);
			if(b && b->m_rwObject && (b->GetPosition() - q).MagnitudeSqr() < 100.0f*100.0f) n++;
		}
		for(int i = CPools::GetBuildingPool()->GetSize()-1; i >= 0; i--){	// the ones of this area not drawn here: what streaming left out
			CBuilding *b = CPools::GetBuildingPool()->GetSlot(i);
			if(b && !b->m_rwObject && b->m_area == CGame::currArea && (b->GetPosition() - q).MagnitudeSqr() < 100.0f*100.0f)
				printf("[COOP] door: area %d building %s %.0f m away not drawn (loaded %d, visible %d)\n",
					CGame::currArea, CModelInfo::GetModelInfo(b->GetModelIndex())->GetModelName(),
				       (b->GetPosition() - q).Magnitude(), CStreaming::HasModelLoaded(b->GetModelIndex()), b->bIsVisible);
		}
		printf("[COOP] door: 2 s later in area %d at %.1f %.1f %.1f, floor %s area %d, %d buildings drawn within 100 m\n",
			CGame::currArea, q.x, q.y, q.z, hit && ent ? "of" : "none,", hit && ent ? ent->m_area : -1, n);
	}
}

static bool
HostRidesWithMe(void)
{
	CPed *me = FindPlayerPed();
	return me->bInVehicle && proxy && proxy->bInVehicle && proxy->m_pMyVehicle == me->m_pMyVehicle;
}

// guest: the player steps through door number door (in: the way in): the screen fades out and the controls stop, the warp follows
static void
FadeOutAtDoor(int door, bool in, uint32 now)
{
	guest.link.game.doorArmed = false;
	guest.link.game.doorGo = door + 1;
	guest.link.game.doorGoIn = in;
	guest.link.game.doorGoAt = now;
	guest.link.game.doorGoLoaded = false;
	guest.link.game.doorGoHost = HostRidesWithMe();
	guest.link.ownFadeUntil = now + 2*DOOR_HOST_WAIT_MS;
	CPad::GetPad(0)->SetDisablePlayerControls(COOP_PLAYERCONTROL_SCRIPT);	// stands still in the dark, as the script's SET_PLAYER_CONTROL 0
	TheCamera.SetFadeColour(0, 0, 0);
	TheCamera.Fade(0.5f, FADE_OUT);
}

static void
GuestDoorFrame(void)
{
	CPed *me = FindPlayerPed();
	if(!me) return;
	uint32 now = NowMs();
	if(WarpAtDoorFade(me, now)) return;
	AuditDoorArrival(me, now);
	if(!GameScriptKnown()) return;	// the doors' spots are the original script's
	CVehicle *v = me->bInVehicle ? me->m_pMyVehicle : nil;
	if(me->InVehicle() && !v || me->DyingOrDead() || CCutsceneMgr::IsRunning() || !TheCamera.m_bLookingAtPlayer) return;
	CVector p = v ? v->GetPosition() : me->GetPosition();
	bool withHost = HostRidesWithMe();
	uint8 gates = guest.link.game.doorGates;
	bool anywhere = false;
	guest.link.game.doorNear = false;
	for(int i = 0; i < (int)ARRAY_SIZE(interiorDoors); i++){
		const InteriorDoor &d = interiorDoors[i];
		bool in = InDoorSpot(d.in, p), out = InDoorSpot(d.out, p);
		// which way: a door with one spot for both (the mall's) goes to the far side; else the area says (the hotel's spots overlap)
		bool shared = memcmp(d.in.a, d.out.a, sizeof(d.in.a)) == 0;
		// a spot I stand in keeps the doors shut until I step off it, if it is one that could take me from the area I am in: a way in while outdoors,
		// this interior's way out while inside, a shared spot both. (Every spot counted once: the hotel's way in puts me down inside its own box, and
		// a guest turning straight round never left it, so its way out stayed shut, vc_door_hotel_guest. None counted: the strip club's way in puts me
		// 0.7 m from its way out, the host stood there, its avatar pushed me onto it and I was outside again, vc_door_strip_both.)
		anywhere |= shared ? in || out : CGame::currArea == AREA_MAIN_MAP ? in : CGame::currArea == d.area && out;
		guest.link.game.doorNear |= NearDoorSpot(d.in, p, COOP_DOOR_NEAR_M) || NearDoorSpot(d.out, p, COOP_DOOR_NEAR_M);
		// the host aboard went through (its game saw the vehicle in the spot, mine did not)
		if(withHost && remote.area != CGame::currArea){
			bool goneIn = CGame::currArea == AREA_MAIN_MAP && remote.area == d.area;
			bool goneOut = CGame::currArea == d.area && remote.area == AREA_MAIN_MAP;
			if(goneIn && NearDoorSpot(d.in, p, COOP_DOOR_NEAR_M) || goneOut && NearDoorSpot(d.out, p, COOP_DOOR_NEAR_M)){
				FadeOutAtDoor(i, goneIn, now);
				return;
			}
		}
		if(!guest.link.game.doorArmed) continue;
		bool goIn = in && (shared ? DistTo(d.out, p) < DistTo(d.in, p) : CGame::currArea == AREA_MAIN_MAP);
		bool goOut = out && (shared ? DistTo(d.in, p) < DistTo(d.out, p) : CGame::currArea == d.area);
		if(!goIn && !goOut) continue;
		uint8 g = gates;
		int16 zi = CTheZones::FindZoneByLabelAndReturnIndex((char*)d.zone, ZONE_DEFAULT);
		if(zi >= 0 && CTheZones::PointLiesWithinZone(&p, CTheZones::GetNavigationZone(zi))) g |= DOOR_OPEN;
		const DoorSpot *go = nil;
		if(goIn && (g & d.enterGates) == d.enterGates) go = &d.in;
		else if(goOut && (g & d.exitGates) == d.exitGates) go = &d.out;
		if(!go || !DoorTakesVehicle(go == &d.in ? d.inVeh : d.outVeh, v)) continue;
		// with the host aboard, a metre in: I brake here, and its copy of my vehicle a little behind would stop short of its script's spot
		if(withHost && !NearDoorSpot(*go, p, -1.0f)) continue;
		FadeOutAtDoor(i, go == &d.in, now);
		return;
	}
	if(!anywhere && !guest.link.game.doorArmed){
		guest.link.game.doorArmed = true;
		if(coopAudit) printf("[COOP] door: armed at %.1f %.1f %.1f (area %d)\n", p.x, p.y, p.z, CGame::currArea);
	}
}

// VC's interiors are areas (CGame::currArea): only buildings of the current area are drawn and streamed. The host's scripts set it
// (SET_AREA_VISIBLE) and the guest runs none, so it stayed on the main map and saw the outside of the mansion, the mall, the
// Malibu around the people inside. The guest takes the area of the floor it stands on (an interior's floor is its own area's;
// the main map's is 0), and the host's while a cutscene or a scripted camera of the host's plays here (the scene is where the host's script is).
static void
GuestAreaFrame(void)
{
	uint32 now = NowMs();
	// my restart at a hospital or police station is on the main map: the area of the interior I was wasted or busted in was kept over the
	// game's own reset, and by the police station's door no probe ran to drop it (the street not drawn, no door working). Beside the host
	// the host's is right.
	bool restarting = CWorld::Players[0].m_WBState != WBSTATE_PLAYING;
	if(guest.link.game.restarting && !restarting){
		CVector pos = FindPlayerCoors();
		bool hostNear = (pos - CVector(remote.x, remote.y, remote.z)).MagnitudeSqr() < COOP_BESIDE_HOST_M*COOP_BESIDE_HOST_M;
		printf("[COOP] restarted: area %d -> %d\n", (int)guest.link.game.floorArea, hostNear ? (int)remote.area : AREA_MAIN_MAP);
		guest.link.game.floorArea = hostNear ? remote.area : AREA_MAIN_MAP;
		guest.link.game.floorOfHost = hostNear;
		guest.link.game.floorPos = pos;
		guest.link.game.floorAt = now;
		guest.link.game.doorArmed = false;	// a restart on a door's spot goes nowhere until I step off it
	}
	guest.link.game.restarting = restarting;
	// by a door no probe runs: the walk through it is no warp (the place of the last probe was over 10 m back once inside, and with the
	// host by the door outside the guest took the host's area: the street drawn around it in the mall)
	if(guest.link.game.doorNear) guest.link.game.floorPos = FindPlayerCoors();
	// not by a door: a doorstep's floor is the interior's (the mall's), GuestDoorFrame decides there
	if(!guest.link.game.doorNear && CoopEveryAt(now, guest.link.game.floorAt, 250)){
		CVector pos = FindPlayerCoors();
		CColPoint cp;
		CEntity *ent = nil;
		bool warped = (pos - guest.link.game.floorPos).MagnitudeSqr() > COOP_FLOOR_WARP_M*COOP_FLOOR_WARP_M;
		// an interior's collision reaches outside its walls: the police station's is the only floor under the pavement in front of it, and
		// a guest
		// there took area 12 and dropped the street's windows. On foot one goes in only by a door (GuestDoorFrame); after a warp beside the
		// host the host's area is right (its script set it), and only a warp away from it lets the floor decide
		// and out only by a door: the Ammu-Nation range's floor is the main map's (The Shootist: the guest dropped the range walking on it)
		// a floor's word
		// a floor that says nothing (one drawn in every area, or none under me yet) after a warp to the host's side: the host's area. I
		// came
		// along with the host's warp out of the concert hall onto such a floor and kept the hall's area, the street not drawn; a stadium's
		// floor says none either
		if(CWorld::ProcessVerticalLine(pos + CVector(0.0f, 0.0f, 1.0f), pos.z - 3.0f, cp, ent, true, false, false, false, false, false, nil)
			&& ent && ent->IsBuilding() && ent->m_area != AREA_EVERYWHERE){
			int area = ent->m_area;
			bool hostNear = (pos - CVector(remote.x, remote.y, remote.z)).MagnitudeSqr() < COOP_BESIDE_HOST_M*COOP_BESIDE_HOST_M;
			if(area != AREA_MAIN_MAP && CGame::currArea == AREA_MAIN_MAP && !warped)
				area = AREA_MAIN_MAP; else if(area == AREA_MAIN_MAP && guest.link.game.floorArea != AREA_MAIN_MAP
					&& !warped) area = guest.link.game.floorArea; else if(area != AREA_MAIN_MAP && warped && hostNear) area = remote.area;
			if(area != guest.link.game.floorArea) guest.link.game.floorOfHost = false;
			guest.link.game.floorArea = area;
		}else if(warped && guest.link.game.floorArea != remote.area
			&& (pos - CVector(remote.x, remote.y, remote.z)).MagnitudeSqr() < COOP_BESIDE_HOST_M*COOP_BESIDE_HOST_M){
			printf("[COOP] warped beside the host onto a floor of no area: the host's area %d (I had %d)\n",
				(int)remote.area, (int)guest.link.game.floorArea);
			guest.link.game.floorArea = remote.area;
			guest.link.game.floorOfHost = true;
		}
		guest.link.game.floorPos = pos;
	}
	// an area I took from the host beside me follows the host's: its scene ended in the lawyer's office with me 7 m away, I took area 6, the script
	// set the host's back to 0 a moment later and I kept the office's for good, the street not drawn (vc_cut_area_*)
	// Not when my own floor is my area's: the host went through its door and I stayed (both in the Ocean View hotel room after a load, where
	// the guest is set down with the host's area: the host's way out took mine with it, the room unloaded round me; and the other way, the
	// host's way in drew the lobby round me on the street). By a door no probe runs above, so the floor is asked here.
	if(guest.link.game.floorOfHost && guest.link.game.floorArea != remote.area
		&& (FindPlayerCoors() - CVector(remote.x, remote.y, remote.z)).MagnitudeSqr() < COOP_FLOOR_HOST_M*COOP_FLOOR_HOST_M){
		CVector pos = FindPlayerCoors();
		CColPoint cp;
		CEntity *ent = nil;
		if(CWorld::ProcessVerticalLine(pos + CVector(0.0f, 0.0f, 1.0f), pos.z - 3.0f, cp, ent, true, false, false, false, false, false, nil)
			&& ent && ent->IsBuilding() && ent->m_area == guest.link.game.floorArea){
			printf("[COOP] the host beside me went from area %d to %d: I stand on my area's floor, I stay\n",
				(int)guest.link.game.floorArea, (int)remote.area);
			guest.link.game.floorOfHost = false;
		}else{
			printf("[COOP] the host beside me went from area %d to %d: mine too\n", (int)guest.link.game.floorArea, (int)remote.area);
			guest.link.game.floorArea = remote.area;
		}
	}
	bool scene = CCutsceneMgr::IsRunning() || !TheCamera.m_bLookingAtPlayer;
	// a scripted camera nearer this player than the host is this player's own (its stunt jump): the host inside an interior showed the
	// guest the interior's area only
	if(scene && !CCutsceneMgr::IsRunning()){
		CVector c = TheCamera.GetPosition();
		if((c - FindPlayerCoors()).MagnitudeSqr() < (c - CVector(remote.x, remote.y, remote.z)).MagnitudeSqr()) scene = false;
	}
	// a host scene ended: a guest left on another area's floor near the host comes to the host (BANK_2: the script puts
	if(guest.link.game.sceneWas && !scene && !FindPlayerVehicle()){
		// the host outside the Malibu, the guest stayed inside on the club's floor in area 0, walled in by its outside)
		CVector pos = FindPlayerCoors(), hp(remote.x, remote.y, remote.z);
		CColPoint cp;
		CEntity *ent = nil;
		// GuestFollowHost takes me there
		// the floor after the jump is the host's (by the club's door no probe runs)
		if((pos - hp).Magnitude() < COOP_FLOOR_HOST_M && (pos - hp).Magnitude() > 5.0f
			&& CWorld::ProcessVerticalLine(pos + CVector(0.0f, 0.0f, 1.0f), pos.z - 3.0f, cp, ent, true, false, false, false, false, false,
				nil)
			&& ent && ent->IsBuilding() && ent->m_area != AREA_EVERYWHERE && ent->m_area != remote.area){
			printf("[COOP] host scene ended: I stand on area %d's floor, the host is in area %d %.0f m away: to the host\n",
				ent->m_area, remote.area, (pos - hp).Magnitude());
			guest.link.jumpUntil = NowMs() + 8000;
			guest.link.jumpNear = true;
			guest.link.game.floorPos = hp;
			guest.link.game.floorArea = remote.area;
			guest.link.game.floorAt = NowMs();
			guest.link.game.floorOfHost = true;
		}
	}
	guest.link.game.sceneWas = scene;
	int area = scene ? remote.area : guest.link.game.floorArea;
	if(area != CGame::currArea && area >= 0 && area <= AREA_PRINT_WORKS){
		printf("[COOP] area %d -> %d (%s)\n", CGame::currArea, area, scene ? "the host's scene" : "the floor I stand on");
		// a scene of the host's plays where the host is, a cutscene where its camera is: loaded there now, not streamed in later. Streamed
		// during the cutscene, a big texture dictionary comes in two halves and the model read beside it took the first half only
		// (LAW_1A's office 540 m from the host's player: lawcutmapa white on the guest)
		CVector at = scene ? CVector(remote.x, remote.y, remote.z) : FindPlayerCoors();
		if(CCutsceneMgr::IsRunning() && area != AREA_MAIN_MAP) at = TheCamera.GetPosition();
		LoadAreaScene(area, at);
	}
}

#include "Fluff.h"

void
GameScriptLinkLost(void)
{
	CHud::m_HideRadar = false;
	if(guest.link.game.maxWantedTaken){	// the host's SET_MAX_WANTED_LEVEL: my own cap again
		*(int32 *)ADDR_CWanted_MaximumWantedLevel = guest.link.game.ownMaxWanted;
		*(int32 *)ADDR_CWanted_nMaximumWantedLevel = guest.link.game.ownMaxWantedN;
		guest.link.game.maxWantedTaken = false;
		printf("[COOP] link lost: max wanted level %d again\n", guest.link.game.ownMaxWanted);
	}
	CHud::m_ItemToFlash = -1;
	guest.game.cellSlot = 0;	// the host's call: its voice followed the host's avatar, and would on the next link
	// on the shooting range's stand when the link went: my own weapon of that slot back now (OffMyStand never came), and nothing kept
	// for a later range
	if(standOwnSlot >= 0){
		if(CPlayerPed *me = FindPlayerPed()){
			LoadWeaponModels(standOwn.m_eWeaponType);
			me->m_weapons[standOwnSlot] = standOwn;
			printf("[COOP] link lost on the range's stand: my own weapon %d back in slot %d\n", CoopLogWeapon(standOwn.m_eWeaponType),
				standOwnSlot);
		}
		standOwnSlot = -1;
		standOwnBackAt = 0;
	}
	CTheScripts::bPlayerIsInTheStatium = false;
	CWeather::bScriptsForceRain = false;
	CSpecialFX::bVideoCam = CSpecialFX::bLiftCam = false;
	CPad::GetPad(0)->SetDrunkInputDelay(0);
	CRestart::CancelOverrideRestart();
	DMAudio.ShutUpPlayerTalking(false);
	DMAudio.ClearMissionAudio(0);
	DMAudio.ClearMissionAudio(1);
	if(guest.link.game.answeringMobile){
		guest.link.game.answeringMobile = false;
		if(CPlayerPed *me = FindPlayerPed()) me->ClearAnswerMobile();
	}
	if(guest.game.frozeMe){
		guest.game.frozeMe = false;
		if(CPlayerPed *me = FindPlayerPed()) me->bIsFrozen = false;
	}
	if(CTimeCycle::m_bExtraColourOn && CGame::currArea == AREA_MAIN_MAP) CTimeCycle::StopExtraColour(false);
}

enum {
	PERK_FIREPROOF = 1,
	PERK_FASTRELOAD = 2,
	PERK_FREEHEALTH = 4,
	PERK_DRIVEBY = 8,
	PERK_DOOMAIM = 16,
	PERK_TAXINITRO = 32,
	PERK_RCNOCONTACT = 64,
	PERK_SPRINT = 128	// paramedic level 12 (CUT_NEVER_TIRED reaches only a guest linked when it was given)
};

static int
PlayerPerks(const CPlayerInfo &pi)
{
	return (pi.m_bFireproof ? PERK_FIREPROOF : 0) | (pi.m_bFastReload ? PERK_FASTRELOAD : 0)
		| (pi.m_bGetOutOfHospitalFree ? PERK_FREEHEALTH : 0) |
		(pi.m_bDriveByAllowed ? PERK_DRIVEBY : 0) | (pi.m_pPed && pi.m_pPed->bDoomAim ? PERK_DOOMAIM : 0) |
		(CVehicle::bAllTaxisHaveNitro ? PERK_TAXINITRO : 0) | (CVehicle::bDisableRemoteDetonationOnContact ? PERK_RCNOCONTACT : 0) |
		(pi.m_bInfiniteSprint ? PERK_SPRINT : 0);
}

// The host's story stats on the guest's stats page (the story is shared: its numbers are the host's, as the missions passed already are).
// One table both ways: MiscGame.gameStats, floats by their bits. The guest's own kills, distances and shots stay its own.
static void
StatsWire(int32 *w, bool apply)
{
	int n = 0;
	if(!apply) memset(w, 0, 64*sizeof(int32));
#define SW_F(v) do{ if(apply) memcpy(&(v), &w[n], 4); else memcpy(&w[n], &(v), 4); n++; }while(0)
#define SW_I(v) do{ if(apply) (v) = w[n]; else w[n] = (v); n++; }while(0)
	SW_F(CStats::LoanSharks);
	SW_F(CStats::StoresKnockedOff);
	SW_F(CStats::MovieStunts);
	SW_F(CStats::Assassinations);
	SW_F(CStats::PizzasDelivered);
	SW_F(CStats::GarbagePickups);
	SW_F(CStats::IceCreamSold);
	SW_F(CStats::TopShootingRangeScore);
	SW_F(CStats::ShootingRank);
	SW_F(CStats::AutoPaintingBudget);
	SW_F(CStats::FashionBudget);
	SW_F(CStats::PropertyBudget);
	SW_F(CStats::WeaponBudget);
	SW_I(CStats::PhotosTaken);
	SW_I(CStats::HighestLevelAmbulanceMission);
	SW_I(CStats::HighestLevelVigilanteMission);
	SW_I(CStats::HighestLevelFireMission);
	SW_I(CStats::LivesSavedWithAmbulance);
	SW_I(CStats::CriminalsCaught);
	SW_I(CStats::FiresExtinguished);
	SW_I(CStats::PassengersDroppedOffWithTaxi);
	SW_I(CStats::MoneyMadeWithTaxi);
	SW_I(CStats::NumPropertyOwned);
	SW_I(CStats::BloodRingKills);
	SW_I(CStats::BloodRingTime);
	SW_I(CStats::BestTimeBombDefusal);
	SW_I(CStats::SafeHouseVisits);
	{
		int32 owned = 0;
		for(int k = 0; k < CStats::TOTAL_PROPERTIES; k++) if(CStats::PropertyOwned[k]) owned |= 1 << k;
		if(apply){
			owned = w[n];
			for(int k = 0; k < CStats::TOTAL_PROPERTIES; k++) CStats::PropertyOwned[k] = (owned >> k) & 1;
		} else w[n] = owned;
		n++;
	}
	for(int k = 0; k < CStats::TOTAL_FASTEST_TIMES; k++) SW_I(CStats::FastestTimes[k]);
	for(int k = 0; k < CStats::TOTAL_HIGHEST_SCORES; k++) SW_I(CStats::HighestScores[k]);
	for(int k = 0; k < CStats::TOTAL_BEST_POSITIONS; k++) SW_I(CStats::BestPositions[k]);
#undef SW_F
#undef SW_I
	static_assert(13 + 14 + 1 + CStats::TOTAL_FASTEST_TIMES + CStats::TOTAL_HIGHEST_SCORES + CStats::TOTAL_BEST_POSITIONS + 1 <= 64,
		"MiscGame.gameStats is too short");
	if(!apply) w[63] = 0x53544154;	// "STAT": a zeroed block (an older or empty packet) is not applied
}

void
GameFillMiscGame(MiscGame &gm)
{
	StatsWire(gm.gameStats, false);
	gm.doorGates = DoorGates();
	const CPlayerInfo &pi = CWorld::Players[0];
	gm.gameState[0] = pi.m_nMaxHealth;
	gm.gameState[1] = pi.m_nMaxArmour;
	gm.gameState[2] = PlayerPerks(pi);
	gm.gameState[3] = CTimeCycle::m_bExtraColourOn ? 1 + (uint8)CTimeCycle::m_ExtraColour : 0;
	gm.gameState[4] = (uint8)CScrollBar::TonightsEvent;	// the story's world flags the guest's own, idle script never set
	gm.gameState[5] = (uint8)CTheScripts::RiotIntensity;
	gm.gameState[6] = (CStats::PamphletMissionPassed ? 1 : 0) | (CTheScripts::bPlayerHasMetDebbieHarry ? 2 : 0);
	gm.gameState[7] = (uint8)(Clamp(*(int32 *)ADDR_CWanted_MaximumWantedLevel, 0, 6) + 1);	// SET_MAX_WANTED_LEVEL (0: an older host)
}

// An interior's colours (SET_EXTRA_COLOURS: the script sets them as the host walks in). The guest runs no script: in the area the host
// is in it takes the host's (a mission may set its own); back on the main map without the host it drops them; alone in an interior
// it takes that area's from the main script's doors.
static void
ApplyExtraColours(const MiscGame &gm)
{
	int ec = gm.gameState[3];
	bool on = CTimeCycle::m_bExtraColourOn != 0;
	if(haveRemote && CGame::currArea == remote.area){
		if(ec && (!on || CTimeCycle::m_ExtraColour != ec - 1)){
			CTimeCycle::StartExtraColour(ec - 1, false);
			printf("[COOP] area %d: the host's colours %d\n", (int)CGame::currArea, ec - 1);
		}
		else if(!ec && on){
			CTimeCycle::StopExtraColour(false);
			printf("[COOP] area %d: the host's colours off\n", (int)CGame::currArea);
		}
	}else if(CGame::currArea == AREA_MAIN_MAP && on){
		CTimeCycle::StopExtraColour(false);
		printf("[COOP] back on the main map: interior colours off\n");
	// in an interior without the host: the colours the main script (SHIT) sets at that area's doors (SET_EXTRA_COLOURS n, the engine's n -
	// 1)
	}else if(CGame::currArea != AREA_MAIN_MAP){
		// hotel 1, mansion 2, bank 3, mall 4, strip club 5, area 10, area 11, Malibu 12, area 17 (area 7 has none)
		static const uint8 areaColour[20] = { 0, 3, 8, 4, 6, 2, 0, 0, 0, 0, 7, 3, 5, 0, 0, 0, 0, 1, 0, 0 };
		int want = CGame::currArea > 0 && CGame::currArea < 20 ? areaColour[CGame::currArea] : 0;
		if(want && (!on || CTimeCycle::m_ExtraColour != want - 1)){
			CTimeCycle::StartExtraColour(want - 1, false);
			printf("[COOP] area %d: its own colours %d (the host is elsewhere)\n", (int)CGame::currArea, want - 1);
		}
	}
}

// What VC's script gives "the player" for good (odd-job rewards, a mission's rules): the host's CPlayerInfo holds it and the guest runs
// no script. State, not events: a guest that joins later gets it too. MiscGame.gameState: [0] max health, [1] max armour, [2] PERK_* bits.
static void
ApplyPlayerPerks(const MiscGame &gm)
{
	CPlayerInfo &pi = CWorld::Players[CWorld::PlayerInFocus];
	int maxH = gm.gameState[0], maxA = gm.gameState[1], perks = gm.gameState[2];
	if(maxH < 100 || maxA < 100) return;	// a zeroed state: leave mine
	int had = PlayerPerks(pi);
	if(maxH != pi.m_nMaxHealth || maxA != pi.m_nMaxArmour || perks != had)
		// always on
		printf("[COOP] player perks from the host: max health %d (was %d), max armour %d (was %d), perks 0x%x (was 0x%x)\n",
			maxH, (int)pi.m_nMaxHealth, maxA, (int)pi.m_nMaxArmour, perks, had);
	// a reward given now fills the bar, as the script's command does for the host (the first state of a link is what the host already had)
	if(pi.m_pPed && guest.link.game.perksSeen){
		if(maxH > pi.m_nMaxHealth) pi.m_pPed->m_fHealth = maxH;
		if(maxA > pi.m_nMaxArmour) pi.m_pPed->m_fArmour = maxA;
	}
	guest.link.game.perksSeen = true;
	pi.m_nMaxHealth = maxH;
	pi.m_nMaxArmour = maxA;
	pi.m_bFireproof = (perks & PERK_FIREPROOF) != 0;
	pi.m_bFastReload = (perks & PERK_FASTRELOAD) != 0;
	pi.m_bGetOutOfHospitalFree = (perks & PERK_FREEHEALTH) != 0;
	pi.m_bDriveByAllowed = (perks & PERK_DRIVEBY) != 0;
	pi.m_bInfiniteSprint = (perks & PERK_SPRINT) != 0;
	if(pi.m_pPed) pi.m_pPed->bDoomAim = (perks & PERK_DOOMAIM) != 0;
	CVehicle::bAllTaxisHaveNitro = (perks & PERK_TAXINITRO) != 0;
	CVehicle::bDisableRemoteDetonationOnContact = (perks & PERK_RCNOCONTACT) != 0;
}

// The pause menu's 100% checklist (CCoop::ChecklistRow). Flags are main.scm's (the passed flag each mission sets beside its
// PLAYER_MADE_PROGRESS); a one-off shows the district it starts in, found from its launcher's locate.
static const int16 storyFlags[] = { 224, 225, 226, 227, 229, 230, 231, 232, 233, 235, 236, 237, 238, 239, 242, 244, 245, 246, 248, 249, 250, 251,
	254, 255, 257, 258, 259, 260, 266, 267, 268, 272, 273, 269, 270, 275, 276, 277, 279, 280, 281, 282, 284, 285, 286, 288, 289, 290,
	298, 299, 300, 301, 302, 308, 309, 310 };
static const struct { const char *name; int16 flag; float x, y; const char *where; } oneOffs[] = {
	{ "HOTRING", 1597, -1110.3f, 1331.1f }, { "BLOODRING", 1598, -1110.3f, 1331.1f }, { "DIRTRING", 55, -1110.3f, 1331.1f },
	{ "RIFLE RANGE", 108, -665.6f, 1231.9f }, { "TRIAL BY DIRT", 363, -430.0f, 1405.0f }, { "TEST TRACK", 364, -430.0f, 1405.0f },
	{ "PCJ PLAYGROUND", 339, 504.4f, -311.8f }, { "CONE CRAZY", 351, 125.0f, -1155.0f },
	{ "RC RAIDER PICKUP", 398, -1235.1f, -1235.7f }, { "RC BANDIT RACE", 8241, 718.5f, 701.4f }, { "RC BARON RACE", 8485, 307.9f, 1254.6f },
	{ "CHOPPER CHECKPOINT", 1584, 0, 0, "DOWNTOWN" }, { "CHOPPER CHECKPOINT", 1585, 0, 0, "OCEAN BEACH" },
	{ "CHOPPER CHECKPOINT", 1586, 0, 0, "VICE POINT" }, { "CHOPPER CHECKPOINT", 1587, 0, 0, "LITTLE HAITI" },
	{ "DISTRIBUTION", 612, 0, 0, "LITTLE HAITI" }, { "CHECKPOINT CHARLIE", 607, -585.8f, -1506.8f } };

static const char *
OneOffWhere(int i)	// the district a one-off starts in, from the map's zones (once they are loaded)
{
	static char names[ARRAY_SIZE(oneOffs)][24];
	if(oneOffs[i].where) return oneOffs[i].where;
	if(!names[i][0]){
		CVector at(oneOffs[i].x, oneOffs[i].y, 10.0f);
		CZone *z = CTheZones::FindSmallestNavigationZoneForPosition(&at, false, true);
		if(!z) z = CTheZones::FindSmallestNavigationZoneForPosition(&at, true, false);
		if(!z || !z->name[0] || z == CTheZones::GetPointerForNavigationZoneIndex(0)) return nil;	// not loaded yet, or only the whole map
		wchar *w = z->GetTranslatedName();
		if(!w) return nil;
		int c = 0;
		for(; w[c] && c < 23; c++) names[i][c] = toupper((char)w[c]);
		names[i][c] = 0;
	}
	return names[i];
}

static int
SetBits(uint32 v)
{
	int n = 0;
	for(; v; v &= v - 1) n++;
	return n;
}

const char *
GameChecklistRow(int row, int *done, int *total, const char **where)
{
	*where = nil;
	if(!GameScriptKnown()) return nil;
	if(row == 0){
		*total = ARRAY_SIZE(storyFlags);
		*done = 0;
		for(int f : storyFlags) *done += CoopScriptVar(f) != 0;
		return "STORY MISSIONS";
	}
	if(row >= 1 && row <= ARRAY_SIZE(oneOffs)){
		*total = 1;
		*done = CoopScriptVar(oneOffs[row-1].flag) != 0;
		*where = OneOffWhere(row-1);
		return oneOffs[row-1].name;
	}
	row -= ARRAY_SIZE(oneOffs);
	switch(row){
	case 1:
		*total = 100;
		*done = Min(CWorld::Players[0].m_nCollectedPackages, 100);
		return "HIDDEN PACKAGES";
	case 2:
		*total = 36;
		*done = Min(CStats::NumberOfUniqueJumpsFound, 36);
		return "UNIQUE STUNT JUMPS";
	case 3:
		*total = 35;
		*done = Min(CStats::NumberKillFrenziesPassed, 35);
		return "RAMPAGES";
	case 4:
		*total = 15;
		*done = Clamp(CoopScriptVar(1531), 0, 15);
		return "STORES ROBBED";
	case 5:
		*total = 6;
		*done = 0;
		for(int f = 1588; f <= 1593; f++) *done += CoopScriptVar(f) != 0;
		return "SUNSHINE AUTOS RACES";
	// four lists of six
	case 6:
		*total = 24;
		*done = 0;
		for(int g = 0; g < TOTAL_COLLECTCARS_GARAGES; g++) *done += SetBits(CGarages::CarTypesCollected[g] & 0x3F);
		return "SUNSHINE AUTOS IMPORTS";
	case 7:
		*total = 15;
		*done = Min(CStats::NumPropertyOwned, 15);
		return "PROPERTIES";
	case 8:
		*total = 12;
		*done = Clamp(CStats::HighestLevelAmbulanceMission, 0, 12);
		return "PARAMEDIC LEVEL (ONE GO)";
	case 9:
		*total = 12;
		*done = Clamp(CStats::HighestLevelFireMission, 0, 12);
		return "FIREFIGHTER LEVEL (ONE GO)";
	case 10:
		*total = 12;
		*done = Clamp(CStats::HighestLevelVigilanteMission, 0, 12);
		return "VIGILANTE LEVEL (ONE GO)";
	case 11:
		*total = 100;
		*done = Clamp(CoopScriptVar(369), 0, 100);
		return "TAXI FARES (IN TOTAL)";
	case 12:
		*total = 1;
		*done = CoopScriptVar(389) != 0;
		*where = "PIZZA BIKE";
		return "PIZZA BOY 10 LEVELS (ONE GO)";
	}
	return nil;
}

// guest: the engine's mission clean-up turns the drunk blur and steering, the camera overlays, the HUD flash and the shut-up off on the host
// without a script command, so no "off" came (a failed PHIL2 left the guest drunk all session): off here when the host's mission ends
static bool hostWasOnMission;
static void
MissionEndOffs(const MiscGame &gm)
{
	bool on = gm.onMission == 1;	// (2: the host's own taxi job)
	if(hostWasOnMission && !on){
		// fading out: its last step clears the blur (CMBlur::ClearDrunkBlur), a plain 0 leaves it on
		if(CPlayerPed *me = FindPlayerPed()) if(me->m_nDrunkenness) me->m_nFadeDrunkenness = 1;
		CPad::GetPad(0)->SetDrunkInputDelay(0);
		CSpecialFX::bVideoCam = CSpecialFX::bLiftCam = false;
		CHud::m_ItemToFlash = -1;
		DMAudio.ShutUpPlayerTalking(false);
		printf("[COOP] the host's mission is over: my drunkenness, overlays, HUD flash and shut-up off\n");
	}
	hostWasOnMission = on;
}

void
GameApplyMiscGame(const MiscGame &gm)
{
	MissionEndOffs(gm);
	guest.link.game.doorGates = gm.doorGates;
	ApplyPlayerPerks(gm);
	// the host's SET_MAX_WANTED_LEVEL: my HUD's copy of the stand-in's stars and my own crimes stop at the same cap (an early save's 4
	// showed 4 while the stand-in had 6, and the level was set again every packet)
	int32 &maxWanted = *(int32 *)ADDR_CWanted_MaximumWantedLevel;
	if(gm.gameState[7] && gm.gameState[7] - 1 != maxWanted){
		auto &lg = guest.link.game;
		if(!lg.maxWantedTaken){
			lg.maxWantedTaken = true;
			lg.ownMaxWanted = maxWanted;
			lg.ownMaxWantedN = *(int32 *)ADDR_CWanted_nMaximumWantedLevel;
		}
		CWanted::SetMaximumWantedLevel(gm.gameState[7] - 1);
		printf("[COOP] max wanted level %d from the host\n", gm.gameState[7] - 1);
	}
	if(gm.gameStats[63] == 0x53544154){
		int32 mine[64];
		StatsWire(mine, false);
		if(memcmp(mine, gm.gameStats, 63*sizeof(int32))){
			MiscGame g2 = gm;
			StatsWire(g2.gameStats, true);
			printf("[COOP] the host's story stats are on my stats page: %d properties, %.0f stores, %.0f assassinations, vigilante level %d\n",
				CStats::NumPropertyOwned, CStats::StoresKnockedOff, CStats::Assassinations, CStats::HighestLevelVigilanteMission);
		}
	}
	ApplyExtraColours(gm);
	// the stadium's sign, the riot's noise, the leaflets in the litter, Debbie Harry's taxi line
	CScrollBar::TonightsEvent = gm.gameState[4];
	CTheScripts::RiotIntensity = gm.gameState[5];
	CStats::PamphletMissionPassed = (gm.gameState[6] & 1) != 0;
	CTheScripts::bPlayerHasMetDebbieHarry = (gm.gameState[6] & 2) != 0;
}

// A vehicle the host's script attached the host's player to (ATTACH_CHAR_TO_CAR: Phnom Penh '86, the helicopter's door gun): the guest is
// attached to its copy of the vehicle with the same gun, beside the host or on the other side facing out (CoopRideBeside: the helicopter flies
// round the island with its left side to it, all the mission's gunmen are on that side). Its shots are its own (hit events).
static void
GuestRideFrame(void)
{
	CPlayerPed *me = FindPlayerPed();
	// the script took the host off the vehicle (and puts it down somewhere): I was let go in the air, so I land beside the host
	if(me && guest.game.rideLandAt && (int32)(NowMs() - guest.game.rideLandAt) > 500){
		guest.game.rideLandAt = 0;
		if(!me->bInVehicle && !me->m_attachedTo){
			CVector to(remote.x + 1.5f, remote.y, remote.z + 0.5f);
			me->Teleport(to);
			me->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
			printf("[COOP] off the vehicle the host rode: beside the host at %.1f %.1f %.1f\n", to.x, to.y, to.z);	// always on
		}
	}
	if(!guest.game.rideWant || !me) return;
	// always on
	if((int32)(NowMs() - guest.game.rideSince) > 15000){
		guest.game.rideWant = false;
		printf("[COOP] vehicle %d the host is attached to is not here: I stay off it\n", guest.game.rideVeh);
		return;
	}
	MirrorVeh *m = FindMirrorVehById(guest.game.rideVeh);
	if(me->bInVehicle){
		WarpPlayerOutOfCar(me);
		return;
	}
	// my copy of the host's vehicle is not here: far from the host I have none, so I go to the host (once a second) and wait for it
	if(!m || !m->veh){
		CVector to(remote.x + 2.0f, remote.y, remote.z + 1.0f);
		if((to - me->GetPosition()).MagnitudeSqr() > COOP_RIDE_WARP_M*COOP_RIDE_WARP_M
			&& (!guest.game.rideWarpAt || (int32)(NowMs() - guest.game.rideWarpAt) > 1000)){
			guest.game.rideWarpAt = NowMs();
			if(me->m_attachedTo) me->DettachPedFromEntity();
			me->Teleport(to);
			// always on
			printf("[COOP] vehicle %d the host is attached to is not here: I go to the host at %.1f %.1f %.1f\n",
				guest.game.rideVeh, to.x, to.y, to.z);
		}
		return;
	}
	if(me->m_attachedTo) me->DettachPedFromEntity();
	eWeaponType w = (eWeaponType)guest.game.rideWeapon;
	if(w > WEAPONTYPE_UNARMED){
		int mi = CWeaponInfo::GetWeaponInfo(w)->m_nModelId;
		if(mi > 0 && !CStreaming::HasModelLoaded(mi)){
			CStreaming::RequestModel(mi, STREAMFLAGS_DONT_REMOVE);
			CStreaming::LoadAllRequestedModels(false);
		}
	}
	// the script's angle is the turn limit either side of the facing (the exe takes it as given): a negative one flipped the aim each frame
	me->AttachPedToEntity(m->veh, guest.game.rideOff, guest.game.rideType, DEGTORAD(guest.game.rideRot), w);
	guest.game.rideWant = false;
	// always on
	printf("[COOP] attached to my copy of vehicle %d %s at %.1f %.1f %.1f, weapon %d\n",
		guest.game.rideVeh, guest.game.rideBeside ? "beside the host" : "on its other side",
		FindPlayerCoors().x, FindPlayerCoors().y, FindPlayerCoors().z, CoopLogWeapon(w));
}

// The Shootist's range: the host's script stands the host's player on a stand (ATTACH_CHAR_TO_OBJECT: sniper mode, the gun, a turn limit) and
// scores the targets the bullets damage. The guest stands on the same stand 1.2 m to the side that has no wall, in the host's area; its shots
// reach the targets on the host as its avatar's (avatar bullets do damage objects), so both players' hits count.
static void
GuestStandFrame(void)
{
	CPlayerPed *me = FindPlayerPed();
	if(standOwnBackAt && (int32)(NowMs() - standOwnBackAt) > 2000){
		if(me){
			LoadWeaponModels(standOwn.m_eWeaponType);
			me->m_weapons[standOwnSlot] = standOwn;
			// always on
			printf("[COOP] off the stand: my own weapon %d (ammo %d) back in slot %d\n", CoopLogWeapon(standOwn.m_eWeaponType),
				(int)standOwn.m_nAmmoTotal, standOwnSlot);
		}
		standOwnSlot = -1;
		standOwnBackAt = 0;
	}
	if(!guest.game.standWant || !me || me->m_attachedTo) return;
	// always on
	if((int32)(NowMs() - guest.game.standSince) > 15000){
		guest.game.standWant = false;
		printf("[COOP] no stand of model %d near %.1f %.1f here: I stay off it\n",
			guest.game.standModel, guest.game.standAt.x, guest.game.standAt.y);
		return;
	}
	CObject *obj = nil;
	CObjectPool *op = CPools::GetObjectPool();
	for(int i = op->GetSize() - 1; i >= 0 && !obj; i--){
		CObject *o = op->GetSlot(i);
		if(o && o->GetModelIndex() == guest.game.standModel && (o->GetPosition() - guest.game.standAt).MagnitudeSqr() < 1.0f) obj = o;
	}
	if(!obj) return;	// the host's object not mirrored yet
	if(me->bInVehicle){
		WarpPlayerOutOfCar(me);
		return;
	}
	if(remote.area != CGame::currArea) LoadAreaScene(remote.area, guest.game.standAt);
	eWeaponType w = (eWeaponType)guest.game.standWeapon;
	int ammo = me->GetWeapon(me->GetWeaponSlot(w)).m_eWeaponType == w ? me->GetWeapon(me->GetWeaponSlot(w)).m_nAmmoTotal : 0;
	me->AttachPedToEntity(obj, guest.game.standOff, guest.game.standType, DEGTORAD(guest.game.standRot), w);
	if(ammo > 0) me->SetAmmo(w, ammo);	// the host's SET_PLAYER_AMMO came first; the stand's 30000 is not the mission's
	// the side with the clearest view down the range: a lane's divider wall stood 7 m ahead 1.2 m to one side
	static const float sides[] = { 1.2f, -1.2f, 0.6f, -0.6f };
	CVector off = guest.game.standOff;
	float best = -1.0f, view[4];
	int num = CoopGuestNum();
	for(int i = 0; i < 4; i++){
		me->m_vecAttachOffset = guest.game.standOff + CVector(sides[i], 0.0f, 0.0f);
		me->PositionAttachedPed();
		CVector eye = me->GetPosition() + CVector(0.0f, 0.0f, 0.6f);
		CColPoint cp;
		CEntity *hit = nil;
		// a stand faces along its forward (attach type 0: the range's)
		view[i] = CWorld::ProcessLineOfSight(eye, eye + obj->GetForward()*30.0f, cp, hit, true, false, false, true, false, false,
			true) ? (cp.point - eye).Magnitude() : 30.0f;
		if(view[i] > best + 0.5f){
			best = view[i];
			off = me->m_vecAttachOffset;
		}
	}
	// more guests: one each side in turn, each pair a stand further out
	if(CoopMultiMany()) off = guest.game.standOff + CVector(1.2f*(float)(num/2)*(num & 1 ? -1.0f : 1.0f), 0.0f, 0.0f);
	me->m_vecAttachOffset = off;
	me->PositionAttachedPed();
	guest.game.standWant = false;
	guest.link.game.floorArea = remote.area;
	guest.link.game.floorPos = FindPlayerCoors();
	guest.link.game.floorAt = NowMs();
	// always on
	printf("[COOP] my stand's view down the range per side +1.2/-1.2/+0.6/-0.6: %.1f %.1f %.1f %.1f m\n",
		view[0], view[1], view[2], view[3]);
	// always on
	printf("[COOP] on my stand beside the host's at %.1f %.1f %.1f (side %+.1f), area %d, weapon %d ammo %d\n",
		FindPlayerCoors().x, FindPlayerCoors().y, FindPlayerCoors().z, off.x - guest.game.standOff.x, CGame::currArea, CoopLogWeapon(w),
		me->GetWeapon(me->GetWeaponSlot(w)).m_nAmmoTotal);
}

// an arena's start (event 88): the script warped the host into its car, I sit in the spare beside it (brought there first, in the host's area,
// when I am away); Hotring (event 89): my own laps and place in the counters the script shows the host (its car health is mine too), my car
// held at the start while the host's is
static void
GuestRaceFrame(void)
{
	CPlayerPed *me = FindPlayerPed();
	if(guest.game.seatId && me){
		MirrorVeh *m = FindMirrorVehById(guest.game.seatId);
		// always on
		if((int32)(NowMs() - guest.game.seatSince) > 10000){
			printf("[COOP] the arena's car %d never came: I sit in none\n", guest.game.seatId);
			guest.game.seatId = 0;
		}
		else if(!m && ((me->GetPosition() - guest.game.seatAt).MagnitudeSqr() > COOP_SEAT_LOST_M*COOP_SEAT_LOST_M || CGame::currArea != guest.game.seatArea)){
			if(me->bInVehicle && me->m_pMyVehicle) WarpPlayerOutOfCar(me);
			LoadAreaScene(guest.game.seatArea, guest.game.seatAt);
			me->Teleport(guest.game.seatAt + CVector(0.0f, 0.0f, 3.0f));
			guest.link.game.floorArea = guest.game.seatArea;
			guest.link.game.floorPos = guest.game.seatAt;
			guest.link.game.floorAt = NowMs();
			printf("[COOP] to the arena's car in area %d\n", guest.game.seatArea);	// always on
		}else if(m && m->veh){
			if(me->bInVehicle && me->m_pMyVehicle != m->veh) WarpPlayerOutOfCar(me);
			if(!me->bInVehicle){
				if(m->occ[0]){
					SeatRemove(m->veh, m->occ[0]);
					m->occ[0] = nil;
				}
				WarpSeat(me, m->veh, 0);
				m->veh->SetStatus(STATUS_ABANDONED);
				printf("[COOP] in the arena's car %d (model %d)\n", m->id, m->model);	// always on
			}
			guest.game.seatId = 0;
		}
	}
	bool on = guest.game.raceAt && (int32)(NowMs() - guest.game.raceAt) < 3000;
	CVehicle *mine = FindPlayerVehicle();
	bool hold = on && (guest.game.raceFlags & 2) && mine;
	// always on
	if(mine && mine->bIsFrozen != hold && (hold || mine->bInfiniteMass)){
		mine->bIsFrozen = mine->bInfiniteMass = hold;
		printf("[COOP] hotring: my car %s at the start\n", hold ? "held" : "let go");
	}
	bool hud = on && (guest.game.raceFlags & 1);
	if(hud){
		if(!guest.game.raceHud){
			CUserDisplay::OnscnTimer.AddCounter(6988*4, COUNTER_DISPLAY_NUMBER, (char*)"HOTR_06", 1);
			CUserDisplay::OnscnTimer.AddCounter(7441*4, COUNTER_DISPLAY_NUMBER, (char*)"HOTR_09", 2);
			guest.game.raceHud = true;
			printf("[COOP] hotring: my laps and place shown\n");	// always on
		}
		*CTheScripts::GetPointerToScriptVariable(6988*4) = guest.game.raceLaps;
		*CTheScripts::GetPointerToScriptVariable(7441*4) = guest.game.racePos;
		if(mine) *CTheScripts::GetPointerToScriptVariable(7001*4) = Max(0, ((int)mine->m_fHealth - 250)/10);
	}else if(guest.game.raceHud){
		CUserDisplay::OnscnTimer.ClearCounter(6988*4);
		CUserDisplay::OnscnTimer.ClearCounter(7441*4);
		guest.game.raceHud = false;
		printf("[COOP] hotring: my counters cleared\n");	// always on
	}
}


// The rooftop lifts: a spot at the foot of three towers and one on each roof, on the main map, where the main script PICKUPS fades the
// screen, moves the player and fades back. Its locate takes either player, one at a time, and the ride is that player's alone, as an
// interior door's is: the other one's screen, camera and place stay, and it can take the lift itself.
struct LiftRide {
	float from[3], to[3];	// the spot stepped on, where it sets the player down
};
static const LiftRide liftRides[] = {	// read from main.scm (PICKUPS)
	{ { -557.1f, 782.1f, 21.8f }, { -556.1f, 787.8f, 96.5f } },
	{ { -551.8f, 787.4f, 97.5f }, { -562.1f, 782.0f, 21.8f } },
	{ { -830.9f, 1312.4f, 10.5f }, { -815.0f, 1353.9f, 65.4f } },
	{ { -811.7f, 1354.2f, 66.4f }, { -829.6f, 1308.8f, 10.5f } },
	{ { -410.5f, 1120.9f, 10.1f }, { -446.9f, 1128.3f, 55.6f } },
	{ { -451.1f, 1128.1f, 55.6f }, { -410.5f, 1117.7f, 10.0f } },
};
#define COOP_LIFT_FROM_M 25.0f	// a rider is not held while its screen fades out: on a bike it is this far off the spot by the move
#define COOP_LIFT_TO_M 5.0f	// and this near the place it is set down at the first time it is seen there

#define COOP_LIFT_REST_MS 2000	// a guest set down by a lift is not taken back this long, and then not before it stood off the way back
#define COOP_LIFT_HALF_M 2.5f	// half a spot's side
#define COOP_LIFT_BACK_M 8.0f	// the spot that leads back is this near the place a lift sets down at (3 to 5 m)

static bool
LiftMoved(const CVector &from, const CVector &to)	// one step from a lift's spot to where that lift leads
{
	for(const LiftRide &l : liftRides)
		if((from - CVector(l.from[0], l.from[1], l.from[2])).Magnitude() < COOP_LIFT_FROM_M
			&& (to - CVector(l.to[0], l.to[1], l.to[2])).Magnitude() < COOP_LIFT_TO_M)
			return true;
	return false;
}

bool
GameHostInLift(CRunningScript *s)
{
	return CCoop::IsHostLinked() && s && host.game.lift == s;
}

static bool
LiftScript(CRunningScript *s)
{
	return strcasecmp(s->m_abScriptName, "PICKUPS") == 0 && s->m_nIp < SIZE_MAIN_SCRIPT;
}

// A lift sets the player down a metre or two from the spot that leads back. The guest was moved with its run key still down, ran onto that
// spot and was taken back, up and down several times a second: it never got onto the roof. With the key held on it stands against the wall
// inside that spot, so the time alone does not do: it rides back once it has left the spot and steps in again.
void
GameGuestLifted(CRunningScript *s, const CVector &to)
{
	if(!LiftScript(s)) return;
	host.game.guestLiftAt = NowMs();
	host.game.guestLiftTo = to;
}

bool
GameGuestLiftWaits(CRunningScript *s, const CVector &spot)
{
	return host.game.guestLiftAt != 0 && CCoop::IsHostLinked() && FindPlayerPed() == CCoop::GuestStandIn() && LiftScript(s)
		&& (spot - host.game.guestLiftTo).Magnitude() < COOP_LIFT_BACK_M;
}

// Watched each frame, not when the script asks: its checks are not asked of a guest just moved until it has walked 3 m (GuestMarkerHeld),
// and a guest going straight back is inside the spot by then. Where the lift sets down is off the spot, so standing there is enough.
void
HostLiftFrame(void)
{
	if(host.game.guestLiftAt == 0) return;
	if(!CCoop::IsHostLinked()){
		host.game.guestLiftAt = 0;
		return;
	}
	if(!haveRemote || CoopWithin(NowMs(), host.game.guestLiftAt, COOP_LIFT_REST_MS)) return;
	for(const LiftRide &l : liftRides){
		if((CVector(l.from[0], l.from[1], l.from[2]) - host.game.guestLiftTo).Magnitude() > COOP_LIFT_BACK_M) continue;
		if(Abs(remote.x - l.from[0]) <= COOP_LIFT_HALF_M && Abs(remote.y - l.from[1]) <= COOP_LIFT_HALF_M) return;
	}
	host.game.guestLiftAt = 0;
	printf("[COOP] lift: the guest is off the way back, it may ride again\n");
}

// host, at a script's DO_FADE: true when it belongs to the host's own ride in a lift. The other fades of PICKUPS are the outfit pickups'.
// A guest on the back of the host's bike rides along: its screen fades with the host's.
bool
GameLiftFade(CRunningScript *s, bool out)
{
	if(!CCoop::IsHostLinked()) return false;
	if(!out){
		bool mine = GameHostInLift(s);
		if(mine) host.game.lift = nil;
		return mine;
	}
	if(!LiftScript(s) || s->m_coop.guestLocate || CCoop::ClothesFor(s) != 0) return false;
	CVehicle *v = FindPlayerVehicle();
	if(v && v->pDriver == FindPlayerPed() && CCoop::IsGuestCar(v)) return false;
	host.game.lift = s;
	CVector p = FindPlayerCoors();
	printf("[COOP] lift: the host rides from %.0f %.0f %.0f, the guest's screen stays\n", p.x, p.y, p.z);
	return true;
}

// guest, before GuestFollowHost: the host's ride in a lift is no warp to follow, and my own (the host's script moves me) comes out of the
// black on this screen
static void
GuestLiftFrame(void)
{
	CPlayerPed *me = FindPlayerPed();
	if(!me) return;
	CVector hostAt(remote.x, remote.y, remote.z), pos = me->GetPosition();
	bool aboard = me->bInVehicle && remote.vehModel >= 0;	// on the back of the host's bike: moved with it
	if(haveRemote && !aboard && guest.link.lastRemote.MagnitudeSqr() > 1.0f && LiftMoved(guest.link.lastRemote, hostAt)){
		printf("[COOP] lift: the host took it to %.0f %.0f %.0f, I stay\n", hostAt.x, hostAt.y, hostAt.z);
		guest.link.lastRemote = hostAt;
	}
	if(!me->bInVehicle && guest.link.game.liftFrom.MagnitudeSqr() > 1.0f && LiftMoved(guest.link.game.liftFrom, pos)){
		printf("[COOP] lift: I took it to %.0f %.0f %.0f\n", pos.x, pos.y, pos.z);
		TheCamera.SetFadeColour(0, 0, 0);
		TheCamera.m_fFLOATingFade = 255.0f;
		CDraw::FadeValue = 255;
		TheCamera.Fade(0.5f, FADE_IN);
		guest.link.ownFadeUntil = NowMs() + 600;
	}
	guest.link.game.liftFrom = pos;
}

// ATTACH_CUTSCENE_OBJECT_TO_VEHICLE whose vehicle had no copy here when the event came (event 111)
static void
GuestCutAttachFrame(void)
{
	for(int k = 0; k < (int)ARRAY_SIZE(guest.game.cutAttach); k++){
		if(!guest.game.cutAttach[k].until) continue;
		CObject *o = CCutsceneMgr::HasLoaded() ? CutObj(guest.game.cutAttach[k].obj) : nil;
		MirrorVeh *m = o ? FindMirrorVehById(guest.game.cutAttach[k].veh) : nil;
		if(o && m && m->veh){
			CCutsceneMgr::AttachObjectToParent(o, m->veh);
			guest.game.cutRide = CPools::GetVehicleRef(m->veh);
			printf("[COOP] cutscene object %d attached (vehicle) to %d, once its copy was here\n",
				guest.game.cutAttach[k].obj, guest.game.cutAttach[k].veh);
			guest.game.cutAttach[k].until = 0;
		}else if(!o || (int32)(NowMs() - guest.game.cutAttach[k].until) > 0){
			printf("[COOP] cutscene object %d never got vehicle %d\n", guest.game.cutAttach[k].obj, guest.game.cutAttach[k].veh);
			guest.game.cutAttach[k].until = 0;
		}
	}
}

void
GameGuestMiscFrame(void)
{
	GuestCutAttachFrame();
	CutsceneRideFrame();
	GuestLiftFrame();
	GuestDoorFrame();
	GuestAreaFrame();
	GuestStandFrame();
	GuestRideFrame();
	GuestRaceFrame();
}
