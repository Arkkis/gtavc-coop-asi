// Vice City's side of the co-op code (see coop_game.h)
#include "coop_internal.h"
#include "coop_multi.h"
#include "Garages.h"
#include "PathFind.h"
#include "CarGen.h"
#include "Ropes.h"
// distances (metres)
#define COOP_SPARE_NEAR_M 15.0f	// a free vehicle of the mission's model this near the player's serves the other player
#define COOP_PARKED_SEEN_M 50.0f	// the second parked bike is made and removed only with both players at least this far
#define COOP_PARKED_FAR_M 200.0f	// and made only with one of them within this
#define COOP_RANGE_GUEST_M 20.0f	// the guest standing within this of the host at the shooting range is in it
#define COOP_HOLDUP_M 10.0f	// a ped within this of the guest's raised gun is held up (the script's own range)

void GameRocketAt(CVector pos) {}	// host: the guest's rocket, as the stand-in (GuestRocketAt): no plane takes rockets here

// host: the guest's camera photographed it (HAS_CHAR_BEEN_PHOTOGRAPHED)
void
GameMarkPhotographed(CPed *ped)
{
	ped->bHasBeenPhotographed = true;
}
// a target breaks at once where the guest saw it hit
bool
GameBulletSmashes(CObject *o)
{
	return o->m_nCollisionDamageEffect >= DAMAGE_EFFECT_SMASH_COMPLETELY;
}
// host: what its own bullet does to a smashable object
void
GameBulletOnObject(CObject *o, const CVector &from)
{
	o->ObjectDamage(50.0f);
}

// audit: a bike's riders against its lean
// a bike's riders sit in its lean matrix, which the engine works out during the world step: placing the bike from the other side's state
// after the step (PlaceGuestCar, PlaceHostCar: matrix and lean) would leave them seated in the pose from before it, drawn upright while
// the bike leans. Worked out again and both riders re-seated after every placing
static void
ReseatBikeRiders(CVehicle *v)
{
	if(!v || !v->IsBike()) return;
	((CBike*)v)->bLeanMatrixClean = false;
	CPed *rs[2] = { v->pDriver, v->pPassengers[0] };
	// not a rider getting off: it is bInVehicle until its anim ends, and re-seated it would be put back on the bike every frame while the anim
	// moves it beside it
	for(int i = 0; i < 2; i++)
		if(rs[i] && rs[i]->bInVehicle && rs[i]->m_pMyVehicle == v && rs[i]->m_nPedState != PED_EXIT_CAR
			&& rs[i]->m_nPedState != PED_DRAG_FROM_CAR){
			rs[i]->SetPedPositionInCar();
			rs[i]->GetMatrix().UpdateRW();
			rs[i]->UpdateRwFrame();
		}
}

static void
BikeRiderAudit(void)
{
	static uint32 last;
	if(!coopAudit || NowMs() - last < 500) return;
	CPed *me = FindPlayerPed();
	if(!me || !me->bInVehicle || !me->m_pMyVehicle || !me->m_pMyVehicle->IsBike()) return;
	last = NowMs();
	CBike *b = (CBike*)me->m_pMyVehicle;
	CPed *rs[2] = { b->pDriver, b->pPassengers[0] };
	static int32 saidRider[2] = { -1, -1 };	// the rider of the last sample: the frame a rider sits down it is not yet placed in the lean
	for(int i = 0; i < 2; i++){
		CPed *r = rs[i];
		int32 ref = r ? CPools::GetPedRef(r) : -1;
		bool wasSeen = r && ref == saidRider[i];
		saidRider[i] = ref;
		if(!r) continue;
		printf("[COOP] bike rider %s %s: lean %.2f bike right.z %.2f leanmat right.z %.2f clean %d rider right.z %.2f want %.2f ride %d ridep %d state %d at wall %u\n",
			i ? "pillion" : "driver", r == me ? "me" : r == proxy ? "avatar" : "other", b->m_fLeanLRAngle, b->GetRight().z,
			b->m_leanMatrix.GetRight().z, (int)b->bLeanMatrixClean, r->GetRight().z, b->GetRight().z - Sin(b->m_fLeanLRAngle),
			RpAnimBlendClumpGetAssociation(r->GetClump(), ANIM_BIKE_RIDE) != nil,
			RpAnimBlendClumpGetAssociation(r->GetClump(), ANIM_BIKE_RIDE_P) != nil, (int)r->m_nPedState, (unsigned)NowMs());
		if(wasSeen && Abs(b->GetRight().z) < 0.15f && Abs(r->GetRight().z - (b->GetRight().z - Sin(b->m_fLeanLRAngle))) > 0.08f)
			printf("[COOP] bike rider %s drawn off the bike's lean\n", i ? "pillion" : "driver");
		char buf[2048];	// one printf: another thread's line cannot land inside it
		int n = CoopAppended(0, snprintf(buf, sizeof(buf), "[COOP] bike rider %s anims:", i ? "pillion" : "driver"), sizeof(buf));
		for(CAnimBlendAssociation *a = RpAnimBlendClumpGetFirstAssociation(r->GetClump()); a; a = RpAnimBlendGetNextAssociation(a))
			if(a->blendAmount > 0.02f) n = CoopAppended(n, snprintf(buf + n, sizeof(buf) - n, " %d@%.2f", a->animId, a->blendAmount), sizeof(buf));
		snprintf(buf + n, sizeof(buf) - n, " (pedlean %.2f)", b->m_fPedLeanAmountLR);
		printf("%s\n", buf);
	}
}

// main.scm starts with three jumps: over the globals, over the model names, over the mission table (its head: the main part's size, the
// longest mission, the mission count; then each mission's offset). Any script edited in length shows in it, and every mission number, global
// and offset used here holds for one table only. Read from the script as the game loaded it (a mod loader may have taken another file than
// data/main.scm). 0: no script loaded yet
static uint32
ScriptTableHash(void)
{
	const uint8 *space = CTheScripts::ScriptSpace;
	int32 names, table;
	uint16 count;
	memcpy(&names, space + 3, 4);
	if(names < 8 || names > SIZE_MAIN_SCRIPT - 32) return 0;
	memcpy(&table, space + names + 3, 4);
	if(table <= names || table > SIZE_MAIN_SCRIPT - 32) return 0;
	memcpy(&count, space + table + 16, 2);
	int32 end = table + 20 + count*4;
	if(end > SIZE_MAIN_SCRIPT) return 0;
	uint32 h = 2166136261u;
	for(int32 i = table + 8; i < end; i++) h = CoopFnv(h, space[i]);
	return h ? h : 1;
}

#define ORIGINAL_SCRIPT_HASH 0xB091EDF2u
static uint32 loadedScriptHash;	// 0 until a script is loaded; the file does not change while the game runs
bool
GameScriptKnown(void)
{
	if(!loadedScriptHash){
		loadedScriptHash = ScriptTableHash();
		if(!loadedScriptHash) return false;
		if(loadedScriptHash == ORIGINAL_SCRIPT_HASH) printf("[COOP] main.scm: the original\n");
		else
			printf("[COOP] main.scm: not the original (%08x): no shared side jobs, odd jobs, races or shop visits, no together rule, no checklist\n",
				loadedScriptHash);
	}
	return loadedScriptHash == ORIGINAL_SCRIPT_HASH;
}

// ---------------------------------------------------------------- Tommy's cellphone (main.scm's "cell" thread)
// The call rings ("MOBRING", help "ANSWER") while "the player" ($3) is on foot; IS_BUTTON_PRESSED 0 4 with CAN_PLAYER_START_MISSION
// answers it ($1179 = 1), SET_CHAR_ANSWERING_MOBILE $3 puts the phone to the ear, the voice lines play as mission audio with PRINT_NOW
// subtitles, and the end ($1180 = 0, $1179 = 0) puts it away. Linked, either player on foot gets the call and either may answer: the
// guest's key counts, the checks on "the player" ask the answerer, the guest's own player holds the phone, the subtitles are the
// answerer's screen alone and the voice is heard by the other player where the answerer stands (positional, as a car radio).
static bool
CellScript(void *s)
{
	return s && CCoop::IsHostLinked() && GameScriptKnown() && !strcmp(((CRunningScript*)s)->m_abScriptName, "cell");
}
static int32 CellVar(int n) { return *CTheScripts::GetPointerToScriptVariable(n*4); }
static bool CellAnswered(void) { return CellVar(1179) == 1; }
static bool GuestCellReady(void) { return host.guestCurVeh < 0 && !GuestOutOfPlay(); }
static void CellFrame(void);

bool
GameCellKey(void *s, bool hostPressed)
{
	if(!CellScript(s)) return hostPressed;
	bool guestPressed = (remote.act & COOP_ACT_ANSWER) != 0;
	if(CellAnswered()) return host.game.cellBy == 2 ? guestPressed : hostPressed;	// the wait for the key's release: the answerer's key
	CPlayerPed *hp = CCoop::RealHostPed();
	uint8 by = hostPressed && hp && !hp->bInVehicle ? 1 : guestPressed && GuestCellReady() ? 2 : 0;
	if(by && by != host.game.cellBy) printf("[COOP] cellphone: the %s presses answer\n", by == 2 ? "guest" : "host");	// always on
	host.game.cellBy = by;
	return by != 0;
}

bool
GameCellCheck(void *s, int what, CPed *ped, bool def)
{
	if(!CellScript(s) || (what <= 1 && ped != CCoop::RealHostPed())) return def;
	if(what == 3) return host.game.cellBy == 2 ? GuestCellReady() : def;	// pressed by the guest: whether the guest can take it
	bool byGuest = CellAnswered() && host.game.cellBy == 2;
	if(CellAnswered() && !byGuest) return def;	// the host's call: the host's checks
	switch(what){
	// ringing: either player on foot keeps it ringing
	case 0:
		return byGuest ? host.guestCurVeh < 0 : def || GuestCellReady();
	case 1: return byGuest ? false : def && !GuestCellReady();
	case 2: return byGuest ? !GuestOutOfPlay() : def;
	}
	return def;
}

bool
GameCellAnswering(void *s, CPed *ped, bool on)
{
	if(!CellScript(s) || ped != CCoop::RealHostPed()) return false;
	if(on){
		host.game.cellTalk = host.game.cellBy == 2 ? 2 : 1;
		printf("[COOP] cellphone: the %s answers\n", host.game.cellTalk == 2 ? "guest" : "host");	// always on
		CCoop::CutEvent(CUT_CELLPHONE, 1, host.game.cellTalk);
		return host.game.cellTalk == 2;
	}
	uint8 who = host.game.cellTalk;
	host.game.cellTalk = host.game.cellBy = 0;
	host.game.cellSlot = 0;
	if(who) CCoop::CutEvent(CUT_CELLPHONE, 0, who);
	return who == 2;
}

void
GameCellAudio(void *s, int slot)
{
	if(!CellScript(s) || !CellAnswered()) return;	// the ring is everyone's
	bool byGuest = host.game.cellBy == 2;
	host.game.cellSlot = byGuest ? slot + 1 : 0;
	CCoop::CutEvent(CUT_MISSION_CONTACT, slot, byGuest ? 2 : 1);
	CellFrame();
}

void
GameCellTextFor(void *s)
{
	if(!CellScript(s)) return;
	CCoop::textFor = CellAnswered() && host.game.cellBy ? host.game.cellBy : 0;	// ringing: both see "ANSWER"; the talk: the answerer alone
}

// guest: a host ped on the phone (a script's SET_CHAR_ANSWERING_MOBILE, a street ped's call) holds one too: its copy only has the anims
static void
MirrorPhones(void)
{
	if(!CCoop::IsGuest()) return;
	for(int i = 0; i < COOP_MIRROR_PEDS; i++){
		MirrorPed *m = &guest.mirrorPeds[i];
		CPed *p = m->ped;
		if(!p || m->owned || !p->m_rwObject || p->bInVehicle) continue;
		RpClump *c = p->GetClump();
		CAnimBlendAssociation *in = RpAnimBlendClumpGetAssociation(c, ANIM_STD_PHONE_IN),
			*out = RpAnimBlendClumpGetAssociation(c, ANIM_STD_PHONE_OUT);
		bool phone = RpAnimBlendClumpGetAssociation(c, ANIM_STD_PHONE_TALK) || (in && in->currentTime >= 0.85f)
			|| (out && out->currentTime < 0.5f);
		if(phone && !p->m_pWeaponModel){
			if(!CStreaming::HasModelLoaded(MI_MOBILE)){
				CStreaming::RequestModel(MI_MOBILE, STREAMFLAGS_DONT_REMOVE);
				continue;
			}
			p->AddWeaponModel(MI_MOBILE);
			if(coopAudit) printf("[COOP] mirror ped %d is on the phone: one put in its hand\n", m->id);
		}else if(!phone && p->m_pWeaponModel && p->m_wepModelID == MI_MOBILE) p->RemoveWeaponModel(MI_MOBILE);
	}
}

// guest: a SWAT man coming down a rope (from a police heli, or a script's CREATE_SWAT_ROPE) is a copy with the abseil anim and the host's
// positions. A police heli's rope hangs from its mirror (HeliControlHook, by the host's list); a script's hangs from where the copy was
// first seen sliding for as long as it slides, then falls as the original's does.
// (guest, per link: cleared by GameResetGuestLink) by mirror ped slot: the rope's upper end, the copy it was set up for (its handle, -1
// none), whether it slides from a heli. Here, not in guest.link.game: coop_game.h comes before COOP_MIRROR_PEDS
static struct {
	CVector top[COOP_MIRROR_PEDS];
	int32 whoseRef[COOP_MIRROR_PEDS];
	bool fromHeli[COOP_MIRROR_PEDS];
} ropes;
void
GameResetGuestLink(void)
{
	memset(&ropes, 0, sizeof(ropes));
	for(int i = 0; i < COOP_MIRROR_PEDS; i++) ropes.whoseRef[i] = -1;
	// set down beside the host: the host's area (the link's reset left 0). After the host loaded a save in the Ocean View hotel room (area
	// 1) the guest stood on the room's spot in area 0, inside the hotel's outer walls, and the door there kept the floor probe off: no
	// interior, no way out
	if(haveRemote){
		guest.link.game.floorArea = remote.area;
		guest.link.game.floorOfHost = true;
		guest.link.game.floorPos = FindPlayerCoors();
		guest.link.game.floorAt = NowMs();
	}
}
bool
GameOnRope(CPed *p)
{
	return p->m_rwObject && RpAnimBlendClumpGetAssociation(p->GetClump(), ANIM_STD_ABSEIL);
}

static void
MirrorRopes(void)
{
	if(!CCoop::IsGuest()) return;
	CVector *top = ropes.top;
	int32 *whoseRef = ropes.whoseRef;
	bool *fromHeli = ropes.fromHeli;
	for(int i = 0; i < COOP_MIRROR_PEDS; i++){
		MirrorPed *m = &guest.mirrorPeds[i];
		CPed *p = m->ped;
		if(!p || m->owned || !p->m_rwObject || p->bInVehicle || !RpAnimBlendClumpGetAssociation(p->GetClump(), ANIM_STD_ABSEIL)){
			whoseRef[i] = -1;
			continue;
		}
		if(whoseRef[i] != CPools::GetPedRef(p)){
			whoseRef[i] = CPools::GetPedRef(p);
			top[i] = p->GetPosition();
			fromHeli[i] = false;
			for(int v = 0; v < COOP_MIRROR_VEHS; v++){
				CVehicle *h = guest.mirrorVehs[v].veh;
				if(h && CoopHeliModel(h->GetModelIndex()) && h->GetPosition().z > top[i].z
					&& (CVector2D(h->GetPosition()) - CVector2D(top[i])).MagnitudeSqr() < sq(12.0f)){
					fromHeli[i] = true;
					break;
				}
			}
			printf("[COOP] mirror ped %d comes down a rope: one hung %s\n",
				m->id, fromHeli[i] ? "from the heli over it" : "where it starts");
		}
		if(!fromHeli[i]) CRopes::RegisterRope((uintptr)p, top[i], false);
	}
}

// both sides, each frame: the other player's call is heard where that player stands
static void
CellFrame(void)
{
	// host: the answerer wasted or busted mid-call (the cell script skips its SET_CHAR_ANSWERING_MOBILE 0) or the link dropped: the
	// call is over, or later mission dialogue kept following the other player
	uint8 who = host.game.cellTalk;
	if(!CCoop::IsGuest() && who && (!CCoop::IsHostLinked() || (who == 2 ? GuestOutOfPlay() : CWorld::Players[0].m_WBState != WBSTATE_PLAYING))){
		host.game.cellTalk = host.game.cellBy = 0;
		host.game.cellSlot = 0;
		if(CCoop::IsHostLinked()) CCoop::CutEvent(CUT_CELLPHONE, 0, who);
		printf("[COOP] cellphone: the %s's call ended with its death, arrest or the link\n", who == 2 ? "guest" : "host");	// always on
	}
	int8 slot = CCoop::IsGuest() ? guest.game.cellSlot : CCoop::IsHostLinked() ? host.game.cellSlot : 0;
	CVector at;
	if(slot && CCoop::OtherPlayerAt(&at)) DMAudio.SetMissionAudioLocation(slot - 1, at.x, at.y, at.z);
}

// the avatar's chainsaw is heard: idling in its hand (CPlayerPed::ProcessControl plays that for a player), revving while its attack anims
// play (CPed::Attack). The puppet runs neither; the cut itself arrives as hits.
static void
AvatarChainsaw(void)
{
	if(!proxy || !proxy->m_rwObject || proxy->bInVehicle || proxy->DyingOrDead()
		|| proxy->GetWeapon()->m_eWeaponType != WEAPONTYPE_CHAINSAW)
		return;
	RpClump *c = proxy->GetClump();
	bool attack = false;
	for(int id = ANIM_MELEE_ATTACK; id <= ANIM_MELEE_ATTACK_FINISH; id++){
		CAnimBlendAssociation *a = RpAnimBlendClumpGetAssociation(c, id);
		if(a && a->blendAmount > 0.3f) attack = true;
	}
	DMAudio.PlayOneShot(proxy->m_audioEntityId, attack ? SOUND_WEAPON_CHAINSAW_ATTACK : SOUND_WEAPON_CHAINSAW_IDLE, 0.0f);
	static uint32 said;
	static bool was;
	if(coopAudit && (attack != was || !said || (int32)(NowMs() - said) > 3000)){
		said = NowMs();
		was = attack;
		printf("[COOP] the avatar's chainsaw is heard: %s\n", attack ? "cutting" : "idling");
	}
}

// the avatar's minigun is heard spinning up, firing and running down (CPlayerPed::ProcessControl's own, which a puppet does not run). Its
// turning barrel is a CPlayerPed atomic and is not drawn.
static float avatarSpin;	// the avatar's minigun barrel speed (radians a step), drawn by the ASI's ped render
float GameAvatarMinigunSpin(void) { return avatarSpin; }
static void
AvatarMinigun(void)
{
	float &spin = avatarSpin;
	uint8 &shots = coopLink.game.minigunShots;
	uint32 &shotAt = coopLink.game.minigunShotAt;
	if(!proxy || !proxy->m_rwObject || proxy->bInVehicle || proxy->DyingOrDead()
		|| proxy->GetWeapon()->m_eWeaponType != WEAPONTYPE_MINIGUN){
		spin = 0.0f;
		return;
	}
	if(remote.shotCount != shots){
		shots = remote.shotCount;
		shotAt = NowMs();
	}
	CAnimBlendAssociation *fire = RpAnimBlendClumpGetAssociation(proxy->GetClump(), ANIM_WEAPON_FIRE);
	if(fire && fire->blendAmount > 0.3f){
		spin = Min(0.45f, spin + CTimer::GetTimeStep() * 0.013f);
		if(shotAt && (int32)(NowMs() - shotAt) < 200) DMAudio.PlayOneShot(proxy->m_audioEntityId, SOUND_WEAPON_MINIGUN_ATTACK, 0.0f);
		else DMAudio.PlayOneShot(proxy->m_audioEntityId, SOUND_WEAPON_MINIGUN_2, spin * (20.0f / 9.0f));
		static uint32 said;
		if(coopAudit && CoopEvery(said, 3000)){
			printf("[COOP] the avatar's minigun is heard: spin %.2f, firing %d\n", spin, (int)(shotAt && (int32)(NowMs() - shotAt) < 200));
		}
	}else if(spin > 0.0f){
		if(spin >= 0.45f) DMAudio.PlayOneShot(proxy->m_audioEntityId, SOUND_WEAPON_MINIGUN_3, 0.0f);
		spin = Max(0.0f, spin - CTimer::GetTimeStep() * 0.003f);
	}
}

// the avatar on the phone holds one (the engine's CPed::AnswerMobile puts it in the hand of a ped in PED_ANSWER_MOBILE; the puppet only has the anims)
static void
AvatarPhone(void)
{
	if(!proxy || !proxy->m_rwObject || proxy->bInVehicle) return;
	RpClump *c = proxy->GetClump();
	CAnimBlendAssociation *in = RpAnimBlendClumpGetAssociation(c, ANIM_STD_PHONE_IN),
		*out = RpAnimBlendClumpGetAssociation(c, ANIM_STD_PHONE_OUT);
	bool phone = RpAnimBlendClumpGetAssociation(c, ANIM_STD_PHONE_TALK) || (in && in->currentTime >= 0.85f)
		|| (out && out->currentTime < 0.5f);
	if(phone && !proxy->m_pWeaponModel) proxy->AddWeaponModel(MI_MOBILE);
	else if(!phone && proxy->m_pWeaponModel && proxy->m_wepModelID == MI_MOBILE) proxy->RemoveWeaponModel(MI_MOBILE);
}

// A player walking aslant under the mouse camera has its thighs turned to where it walks. The engine does so for the local player only, so
// the turn goes over (coopFootTurn, gunLR on foot) and the avatar's thighs get the same two turns after its anims are worked out
static float legsNow;
static uint32 legsFrame;
static struct {
	float turn;	// eased: the state comes in steps
	RtQuat put[2], under[2];	// the thighs as turned, and as the anims had them
	void *was[2];
} avatarLegs;
void
CoopLegsTurned(float a)	// the engine turned the local player's legs this frame
{
	legsNow = a;
	legsFrame = CTimer::GetFrameCounter();
}
static void
AvatarLegs(void)
{
	float &turn = avatarLegs.turn;
	RtQuat *put = avatarLegs.put, *under = avatarLegs.under;
	void **was = avatarLegs.was;
	coopFootTurn = legsFrame == CTimer::GetFrameCounter() ? legsNow : 0.0f;
	bool foot = proxy && proxy->m_rwObject && !proxy->bInVehicle && !proxy->DyingOrDead() && remote.guestVeh < 0 && remote.seatVeh < 0;
	float want = foot ? remote.gunLR/COOP_GUN_SCALE : 0.0f;
	if(Abs(want) > HALFPI) want = 0.0f;	// the engine's own stops at 50 degrees
	turn += (want - turn)*(1.0f - powf(0.5f, CTimer::GetTimeStep()/(50.0f/30.0f)));
	static uint32 said;
	if(coopAudit && (coopFootTurn != 0.0f || want != 0.0f) && CoopEvery(said, 1000))
		printf("[COOP] legs turned: mine %.2f, the avatar's %.2f\n", coopFootTurn, turn);
	if(!foot || Abs(turn) < 0.01f){
		was[0] = was[1] = nil;
		return;
	}
	static const RwV3d side = { 0.0f, 0.0f, 1.0f }, along = { 1.0f, 0.0f, 0.0f };
	for(int i = 0; i < 2; i++){
		RpHAnimStdInterpFrame *f = proxy->m_pFrames[i ? PED_UPPERLEGR : PED_UPPERLEGL]->hanimFrame;
		if(!f) continue;
		if(f == was[i] && !memcmp(&f->q, &put[i], sizeof(RtQuat))) memcpy(&f->q, &under[i], sizeof(RtQuat));	// the anim skipped it
		memcpy(&under[i], &f->q, sizeof(RtQuat));
		RtQuatRotate(&f->q, &side, 0.1f*180.0f/PI, rwCOMBINEPOSTCONCAT);
		RtQuatRotate(&f->q, &along, RADTODEG(turn), rwCOMBINEPOSTCONCAT);
		memcpy(&put[i], &f->q, sizeof(RtQuat));
		was[i] = f;
	}
}

// Malibu's crowd: the door script's club part (main.scm 137752-141103) makes 25 dancers on the floor, five line dancers and a stage dancer
// while $986 says the player is inside, and deletes them when it walks out. It only counts the host: a guest alone in the club would see a few
// street peds and no dancers. The host makes the same crowd while the guest is in the club and the host is not, and
// deletes it when the guest leaves or the host walks in (its script then makes its own). Bouncers and the bought club's stage dancer are
// special characters (slots 18, 19, which a mission may hold): left out.
static const struct { int16 model; uint8 type; } clubDancers[] = {	// $1090 1-25, in the script's order
	{83,4},
	{35,5},
	{13,5},
	{35,5},
	{83,4},
	{37,4},
	{47,4},
	{105,5},
	{35,5},
	{13,5},
	{35,5},
	{105,5},
	{37,4},
	{47,4},
	{13,5},
	{47,4},
	{105,5},
	{35,5},
	{13,5},
	{35,4},
	{37,4},{105,5},{13,5},{105,5},{35,5} };
static const struct {
	int16 model;
	float x, y;
} clubLine[] = { {6,474.0f,-72.14f}, {61,473.2f,-70.9f}, {93,472.4f,-69.65f}, {4,471.6f,-68.4f}, {1,470.8f,-67.15f} };
static const int16 clubModels[] = { 1, 4, 6, 13, 35, 37, 47, 61, 83, 93, 105 };
static int clubStage = -1;	// index of the stage dancer in clubPeds, -1 none
static bool clubBouncers;	// this crowd loaded the bouncers' special character (slot 19, "BGA")
static int32 clubPeds[ARRAY_SIZE(clubDancers) + ARRAY_SIZE(clubLine) + 1 + 4];	// handles, -1 none; the last the stage dancer
static int clubNumPeds;	// 0: no crowd of ours
static uint32 clubTurnMs;

static CPed *
ClubPed(int model, int type, CVector pos, float heading, bool dancer)
{
	CPed *p = new CCivilianPed((ePedType)type, model);	// CREATE_CHAR
	p->CharCreatedBy = MISSION_CHAR;
	p->bRespondsToThreats = false;
	p->bAllowMedicsToReviveMe = false;
	p->bIsPlayerFriend = false;
	pos.z += 1.0f;
	p->SetPosition(pos);
	p->SetOrientation(0.0f, 0.0f, 0.0f);
	CTheScripts::ClearSpaceForMissionEntity(pos, p);
	CWorld::Add(p);
	p->m_nZoneLevel = CTheZones::GetLevelFromPosition(&pos);
	CPopulation::ms_nTotalMissionPeds++;
	p->m_fRotationCur = p->m_fRotationDest = DEGTORAD(heading);
	p->SetHeading(DEGTORAD(heading));
	if(dancer){	// GOSUB 141159
		p->m_fearFlags = 0;
		p->bRespondsToThreats = true;
		p->SetPedStats((ePedStats)11);
		int32 t = 999999;
		p->SetWaitState(WAITSTATE_STRIPPER, &t);
	}else
		p->SetPedStats((ePedStats)30);
	return p;
}

static void
ClubRemove(const char *why, bool unload)
{
	for(int i = 0; i < clubNumPeds; i++){
		CPed *p = clubPeds[i] >= 0 ? CPools::GetPedPool()->GetAt(clubPeds[i]) : nil;
		if(p && p->CharCreatedBy == MISSION_CHAR) CTheScripts::RemoveThisPed(p);
	}
	if(unload){
		for(int m : clubModels) CStreaming::SetMissionDoesntRequireModel(m);
		CStreaming::RemoveAnim(CAnimManager::GetAnimationBlockIndex("STRIP"));
	}
	if(clubBouncers && !CTheScripts::IsPlayerOnAMission()) CStreaming::SetMissionDoesntRequireSpecialChar(18);
	clubBouncers = false;
	clubStage = -1;
	printf("[COOP] club crowd for the guest removed: %s\n", why);	// always on
	clubNumPeds = 0;
}

// always on, every 5 s while the guest is in the club: how many peds on the club's floor play a dance (STRIP block) anim, on either game
static void
ClubDanceAudit(void)
{
	static uint32 last;
	if(coopState != COOP_LINKED || (isHost ? remote.area : CGame::currArea) != AREA_MALIBU_CLUB || (last && (int32)(NowMs() - last) < 5000))
		return;
	last = NowMs();
	CAnimBlock *b = CAnimManager::GetAnimationBlock("STRIP");
	int peds = 0, dancing = 0;
	for(int i = CPools::GetPedPool()->GetSize() - 1; i >= 0; i--){
		CPed *p = CPools::GetPedPool()->GetSlot(i);
		if(!p || p->IsPlayer() || p == proxy || !p->m_rwObject) continue;
		CVector v = p->GetPosition();
		if(v.x < 465.0f || v.x > 485.0f || v.y < -75.0f || v.y > -50.0f || v.z < 5.0f || v.z > 20.0f) continue;
		peds++;
		for(CAnimBlendAssociation *a = RpAnimBlendClumpGetFirstAssociation(p->GetClump()); a; a = RpAnimBlendGetNextAssociation(a)){
			int idx = a->hierarchy - CAnimManager::GetAnimation(0);
			if(b && idx >= b->firstIndex && idx < b->firstIndex + b->numAnims){
				dancing++;
				break;
			}
		}
	}
	printf("[COOP] club: %d of %d peds on the floor dance (strip block loaded %d)\n", dancing, peds, b && b->isLoaded);
}

static void
ClubFrame(void)
{
	ClubDanceAudit();
	bool hostIn = *CTheScripts::GetPointerToScriptVariable(986*4) == 1;
	bool want = isHost && coopState == COOP_LINKED && remoteReady && remote.area == AREA_MALIBU_CLUB && !hostIn;
	if(!want){
		if(clubNumPeds) ClubRemove(hostIn ? "the host walked in" : "the guest left the club", !hostIn);
		return;
	}
	if(clubNumPeds){	// the script's 10 s step: the line dancers turn together, the stage dancer dances again
		if((int32)(NowMs() - clubTurnMs) < 10000) return;
		clubTurnMs = NowMs();
		float h = CGeneral::GetRandomNumberInRange(0.0f, 360.0f);
		for(int i = ARRAY_SIZE(clubDancers); i < clubNumPeds; i++){
			CPed *p = clubPeds[i] >= 0 ? CPools::GetPedPool()->GetAt(clubPeds[i]) : nil;
			if(!p || p->DyingOrDead()) continue;
			if(i < (int)(ARRAY_SIZE(clubDancers) + ARRAY_SIZE(clubLine))){
				p->m_fRotationCur = p->m_fRotationDest = DEGTORAD(h);
				p->SetHeading(DEGTORAD(h));
			}
			else if(i == clubStage){
				int32 t = 8000;
				p->SetWaitState((eWaitState)25, &t);
			}
		}
		return;
	}
	bool loaded = true;
	for(int m : clubModels){
		if(!CStreaming::HasModelLoaded(m)){
			CStreaming::RequestModel(m, STREAMFLAGS_DEPENDENCY | STREAMFLAGS_NOFADE | STREAMFLAGS_SCRIPTOWNED);
			loaded = false;
		}
	}
	int strip = CAnimManager::GetAnimationBlockIndex("STRIP");
	if(!CAnimManager::GetAnimationBlock("STRIP")->isLoaded){
		CStreaming::RequestAnim(strip, STREAMFLAGS_SCRIPTOWNED);
		loaded = false;
	}
	// the bouncers are special character 19 ("BGA"), a slot the missions use too: only while no mission runs
	bool bouncers = !CTheScripts::IsPlayerOnAMission();
	if(bouncers && !CStreaming::HasSpecialCharLoaded(18)){
		CStreaming::RequestSpecialChar(18, "BGA", STREAMFLAGS_DEPENDENCY | STREAMFLAGS_SCRIPTOWNED);
		loaded = false;
	}
	if(!loaded || CPools::GetPedPool()->GetNoOfFreeSpaces() < (int)ARRAY_SIZE(clubPeds) + 20) return;
	for(auto &d : clubDancers){	// GOSUB 141105: a random spot and heading on the floor
		CVector pos(CGeneral::GetRandomNumberInRange(474.0f, 481.0f), CGeneral::GetRandomNumberInRange(-69.0f, -61.0f), 9.0f);
		clubPeds[clubNumPeds++] = CPools::GetPedPool()->GetIndex(ClubPed(d.model, d.type, pos,
			CGeneral::GetRandomNumberInRange(0.0f, 360.0f), true));
	}
	float h = CGeneral::GetRandomNumberInRange(0.0f, 360.0f);	// the line dancers take the last random heading
	for(auto &l : clubLine)
		clubPeds[clubNumPeds++] = CPools::GetPedPool()->GetIndex(ClubPed(l.model, PEDTYPE_CIVMALE, CVector(l.x, l.y, 9.5f), h, true));
	bool bought = *CTheScripts::GetPointerToScriptVariable(1092*4) != 0;
	if(!bought){	// the club not bought yet: a plain stage dancer
		clubStage = clubNumPeds;
		clubPeds[clubNumPeds++] = CPools::GetPedPool()->GetIndex(ClubPed(35, PEDTYPE_CIVFEMALE, CVector(465.25f, -54.66f, 10.5f), 50.0f,
			false));
	}
	if(bouncers){	// main.scm 139704-140069: two at the door, two inside (other spots once the club is bought)
		static const struct { float x, y, z, h; } at[2][4] = {
			{ { 487.8f, -77.3f, 10.5f, 55.0f }, { 490.9f, -74.4f, 10.5f, 55.0f }, { 463.2f, -58.16f, 10.5f, 250.0f },
				{ 465.5f, -51.7f, 14.7f, 134.0f } },
			{ { 487.8f, -77.3f, 10.5f, 55.0f }, { 490.9f, -74.4f, 10.5f, 55.0f }, { 467.65f, -60.36f, 9.5f, 250.0f },
				{ 468.0f, -55.6f, 10.5f, 60.0f } } };
		for(int k = 0; k < 4; k++){
			CPed *b = ClubPed(MI_SPECIAL01 + 18, PEDTYPE_CIVMALE, CVector(at[bought][k].x, at[bought][k].y, at[bought][k].z),
				at[bought][k].h, false);
			if(!bought && k == 2) b->m_fHealth = 200.0f;
			clubPeds[clubNumPeds++] = CPools::GetPedPool()->GetIndex(b);
		}
		clubBouncers = true;
	}
	clubTurnMs = NowMs();
	printf("[COOP] club crowd for the guest made: %d peds (%d bouncers)\n", clubNumPeds, bouncers ? 4 : 0);	// always on
}

// missions two players finish in half the time get half the clock while linked (Demolition Man's is RcBombs'): a timer seen rising to near its
// full value has just been set by the script, and loses half the full value once
static const struct
{
	const char *script;
	int16 var;
	int32 full;
	bool keep;	// not halved
	int16 spare;
} halfTimers[] = {
	{ "ASSIN3", 6400, 540000, false, 0 },	// Autocide: five targets across the city
	{ "BIKE2", 5281, 121000, false, 0 },	// Messing with the Man: the chaos meter (the guest's damage counts)
	// PCJ Playground: a PCJ for the guest, the clock kept whole: both start at one place and the checkpoints follow one another, so a second
	// player saves little time
	{ "T4X4_1", 1614, 120000, true, MI_PCJ600 },
	{ "PROTEC1", 4566, 301000, false, 0 },	// Shakedown: the mall's shop fronts
};

// odd jobs whose vehicle the other player needs one of too: the job's vehicle variable; a second one of its model stands beside it once a
// player rides it (the arenas' cars the script warps the host into, the heli and boat jobs, the ice cream van, the pizza scooter)
static const struct { const char *script; int16 var; } oddJobVehicles[] = {
	{ "OVALRNG", 7000 },
	{ "MM", 7192 },
	{ "KICKST", 7402 },
	{ "ICECRE1", 7831 },
	{ "HELI1SC", 7874 },
	{ "HELI2SC", 7874 },
	{ "HELI3SC", 7874 },
	{ "HELI4SC", 7874 }, { "BMX_2", 1777 }, { "CARPRK1", 1605 }, { "PIZZA", 7965 },
};

static CVehicle *
NewSpare(int model)
{
	if(CModelInfo::IsBoatModel(model)) return new CBoat(model, MISSION_VEHICLE);
	if(CoopHeliModel(model)) return new CHeli(model, MISSION_VEHICLE);
	if(CModelInfo::IsBikeModel(model)){
		CBike *b = new CBike(model, MISSION_VEHICLE);
		if(b) b->bIsStanding = true;
		return b;
	}
	return new CAutomobile(model, MISSION_VEHICLE);
}

// the second vehicle a mission needs, beside the one a player rides (its model is loaded); a mission vehicle until the mission ends.
// Beside it on the same ground (or water), right, left, behind or ahead, as far as the vehicle is wide (a heli's rotor)
static void
SpareVehicle(int model)
{
	CVehicle *hv = FindPlayerVehicle(), *gv = proxy && proxy->bInVehicle ? proxy->m_pMyVehicle : nil;
	if(host.game.spareRef < 0 || (host.game.spareRef && CPools::GetVehicle(host.game.spareRef))) return;	// (-1: decided, none made)
	if(hv && gv && hv->GetModelIndex() == model && gv->GetModelIndex() == model){
		if(!host.game.spareRef){
			host.game.spareRef = -1;
			printf("[COOP] mission vehicle %d: both players ride one\n", model);
		}
		return;
	}
	// the guest's started the mission (either player's counts): the host's goes beside it
	if(!hv || hv->GetModelIndex() != model) hv = gv;
	if(!hv || !CStreaming::HasModelLoaded(model)) return;
	CPool<CVehicle,CAutomobile> *vp = CPools::GetVehiclePool();
	for(int i = 0; i < vp->GetSize(); i++){	// the second bike parked at the start (ParkedBike) is still there: none needed
		CVehicle *v = vp->GetSlot(i);
		if(v && v != hv && v->GetModelIndex() == model && !v->pDriver && v->GetStatus() != STATUS_WRECKED
			&& (v->GetPosition() - hv->GetPosition()).MagnitudeSqr() < COOP_SPARE_NEAR_M*COOP_SPARE_NEAR_M){
			if(!host.game.spareRef){
				host.game.spareRef = -1;
				printf("[COOP] mission vehicle %d: a free one stands %.1f m away\n",
					model, (v->GetPosition() - hv->GetPosition()).Magnitude());
			}
			return;
		}
	}
	CColModel *col = CModelInfo::GetModelInfo(model)->GetColModel();
	bool heli = CoopHeliModel(model) || CModelInfo::IsHeliModel(model);	// (VC's Maverick is a car with a heli's handling)
	float wide = heli ? 13.0f : Max(2.5f, col->boundingBox.max.x - col->boundingBox.min.x + 0.8f);
	bool boat = CModelInfo::IsBoatModel(model), onGround;
	// the ground under it (a heli set down still hovered 5 m up)
	float base = boat ? hv->GetPosition().z - hv->GetDistanceFromCentreOfMassToBaseOfModel()
		: CWorld::FindGroundZFor3DCoord(hv->GetPosition().x,
		hv->GetPosition().y, hv->GetPosition().z + 2.0f, &onGround);
	// a heli on a roof pad has little flat roof round it: its corners too, and nearer
	CVector dirs[8] = {
		hv->GetRight(), -hv->GetRight(), -hv->GetForward(), hv->GetForward(),
		(hv->GetRight() + hv->GetForward())*0.707f, (hv->GetForward() - hv->GetRight())*0.707f,
		(hv->GetRight() - hv->GetForward())*0.707f, (-hv->GetRight() - hv->GetForward())*0.707f
	};
	CVector at;
	int k, tries = heli ? 16 : 4;
	for(k = 0; k < tries; k++){
		at = hv->GetPosition()
			+ dirs[k & 7]*(heli ? (k < 8 ? wide : 10.0f) : k < 2 ? wide : col->boundingBox.max.y - col->boundingBox.min.y + 1.0f);
		bool found = false;
		float gz;
		if(boat) found = CWaterLevel::GetWaterLevel(at.x, at.y, at.z, &gz, false);
		else gz = CWorld::FindGroundZFor3DCoord(at.x, at.y, at.z + 2.0f, &found);
		CWorld::pIgnoreEntity = hv;	// the line starts inside the rider's own vehicle (an ice cream van's box stopped it)
		bool clear = found && Abs(gz - base) < 1.5f
			&& CWorld::GetIsLineOfSightClear(hv->GetPosition(), at, true, true, false, true, false, false, false);
		CWorld::pIgnoreEntity = nil;
		if(clear){
			at.z = gz;
			break;
		}
	}
	if(k == tries){
		// always on
		if(!host.game.spareRef){
			host.game.spareRef = -1;
			printf("[COOP] mission vehicle %d: no room beside the player's (%d places tried)\n", model, tries);
		}
		return;
	}
	CVehicle *v = NewSpare(model);
	if(!v) return;	// the vehicle pool is full
	at.z += v->GetDistanceFromCentreOfMassToBaseOfModel();
	v->SetPosition(at);
	v->SetHeading(hv->GetForward().Heading());
	v->SetStatus(STATUS_ABANDONED);
	v->bEngineOn = false;
	v->m_nDoorLock = CARLOCK_UNLOCKED;
	v->m_area = hv->m_area;	// an arena's
	CWorld::Add(v);
	host.game.spareRef = CPools::GetVehicleRef(v);
	printf("[COOP] mission vehicle %d for the other player made at %.1f %.1f %.1f\n", model, at.x, at.y, at.z);	// always on
}

static void
SpareVehicleDone(void)
{
	CVehicle *v = host.game.spareRef > 0 ? CPools::GetVehicle(host.game.spareRef) : nil;
	host.game.spareRef = 0;
	if(v && v->VehicleCreatedBy == MISSION_VEHICLE){
		v->VehicleCreatedBy = RANDOM_VEHICLE;
		printf("[COOP] the guest's mission vehicle left to the population\n");
	}
}

// a second bike parked beside one the game parks, while linked, so both players ride from there: PCJ Playground's start (main.scm O4X4_1:
// 507.4,-308.8, heading 176, the start box 504.4..510.4,-311.8..-305.8, no generator) and the four pizza scooter generators (main.scm $1831,
// $1833, $1834, $1835: the pizza job's; $1834 only after it is won), 2 m to its right, else its left. Put there while that spot's generator runs and
// both players are 50 m off or more (never popping in on screen); once ridden away it is any parked bike and the next goes there when the
// spot is free again. A generator's spot waits for the generator's own bike: ours 2 m off blocks the generator (CheckForBlockage), so put
// there first it was the only scooter at the restaurant; with the generator's bike gone and nobody near, ours goes too so it can make one.
static const struct { int model; float x, y, z, heading; int16 gen; const char *name; } parkSpots[] = {
	{ MI_PCJ600, 507.4f, -308.8f, 10.8f, 176.0f, -1, "co-op playground PCJ" },
	{ MI_PIZZABOY, -904.2f, 808.9f, 10.5f, 269.6f, 1831, "pizza scooter" },
	{ MI_PIZZABOY, -1028.2f, 82.2f, 11.2f, 171.9f, 1833, "pizza scooter" },
	{ MI_PIZZABOY, -350.8f, -534.9f, 11.4f, 86.5f, 1834, "pizza scooter" },
	{ MI_PIZZABOY, 413.8f, 97.7f, 10.5f, 301.3f, 1835, "pizza scooter" },
};

static void
ParkedBike(void)
{
	if(!isHost || !CCoop::IsHostLinked() || !proxy || !FindPlayerPed()) return;
	for(int s = 0; s < (int)ARRAY_SIZE(parkSpots); s++){
		float h = DEGTORAD(parkSpots[s].heading);
		CVector gen(parkSpots[s].x, parkSpots[s].y, parkSpots[s].z), side(Cos(h)*2.0f, Sin(h)*2.0f, 0.0f);
		int32 &ref = host.game.parkBikeRef[s];
		CVehicle *v = ref ? CPools::GetVehicle(ref) : nil;
		bool genBike = true;
		if(parkSpots[s].gen >= 0){
			int32 g = *CTheScripts::GetPointerToScriptVariable(parkSpots[s].gen*4);
			CCarGenerator *cg = g >= 0 && g < NUM_CARGENS ? &CTheCarGenerators::CarGeneratorArray[g] : nil;
			CVehicle *own = cg && cg->m_nVehicleHandle >= 0 ? CPools::GetVehicle(cg->m_nVehicleHandle) : nil;
			genBike = own && !own->pDriver && (own->GetPosition() - gen).MagnitudeSqr2D() < 1.5f*1.5f;
			// (switched off, or not made yet)
			if(!v && (!cg || cg->GetUsesRemaining() == 0)) continue;
		}
		float dh = (FindPlayerCoors() - gen).Magnitude(), dg = (proxy->GetPosition() - gen).Magnitude();
		if(v){
			if(v->pDriver || (v->GetPosition() - gen).MagnitudeSqr2D() > 4.5f*4.5f){
				ref = 0;
				printf("[COOP] the second %s was taken\n", parkSpots[s].name);
			}else if(!genBike && dh >= COOP_PARKED_SEEN_M && dg >= COOP_PARKED_SEEN_M){
				ref = 0;
				DeleteVehicle(v);	// (it would keep the generator from making its own)
			}
			continue;
		}
		ref = 0;
		if(!genBike) continue;
		if(dh < COOP_PARKED_SEEN_M || dg < COOP_PARKED_SEEN_M || (dh > COOP_PARKED_FAR_M && dg > COOP_PARKED_FAR_M)) continue;
		int model = parkSpots[s].model;
		if(!CStreaming::HasModelLoaded(model)){
			CStreaming::RequestModel(model, STREAMFLAGS_DEPENDENCY);
			continue;
		}
		CVector at;
		bool found = false;
		// its right, else its left (the right of Pizza's at -904,809 is under the restaurant's roof)
		for(int k = 0; k < 2 && !found; k++){
			at = gen + (k ? -side : side);
			at.z = CWorld::FindGroundZFor3DCoord(at.x, at.y, gen.z + 2.0f, &found);
			found = found && Abs(at.z - gen.z) < 2.0f;
		}
		if(!found) continue;	// (no collision loaded there yet)
		CPool<CVehicle,CAutomobile> *vp = CPools::GetVehiclePool();
		bool taken = false;
		for(int i = 0; i < vp->GetSize() && !taken; i++){
			CVehicle *o = vp->GetSlot(i);
			taken = o && (o->GetPosition() - at).MagnitudeSqr2D() < 1.2f*1.2f;	// (the generator's own bike stands 2 m off)
		}
		if(taken) continue;
		CBike *b = new CBike(model, PARKED_VEHICLE);
		if(!b) break;	// the vehicle pool is full
		b->bIsStanding = true;
		b->bIsStatic = false;
		b->bEngineOn = false;
		b->bLightsOn = false;
		at.z += b->GetDistanceFromCentreOfMassToBaseOfModel();
		b->SetPosition(at);
		b->SetOrientation(0.0f, 0.0f, h);
		b->SetStatus(STATUS_ABANDONED);
		b->m_nDoorLock = CARLOCK_UNLOCKED;
		CWorld::Add(b);
		ref = CPools::GetVehicleRef(b);
		printf("[COOP] second %s parked at %.1f %.1f %.1f\n", parkSpots[s].name, at.x, at.y, at.z);	// always on
	}
}

// the arenas (Hotring, Bloodring, Dirt Ring): the script warps the host into its car; the guest sits in the spare beside it (event 88, GuestRaceFrame)
static void
ArenaSeat(CRunningScript *m)
{
	bool arena = m && isHost && CCoop::IsHostLinked()
		&& (strcasecmp(m->m_abScriptName, "OVALRNG") == 0 || strcasecmp(m->m_abScriptName, "MM") == 0
			|| strcasecmp(m->m_abScriptName, "KICKST") == 0);
	if(!arena){
		host.game.seatSent = false;
		return;
	}
	CVehicle *sv = host.game.spareRef > 0 ? CPools::GetVehicle(host.game.spareRef) : nil;
	if(host.game.seatSent || !sv || sv->pDriver) return;
	host.game.seatSent = true;
	CCoop::CutEvent(CUT_ARENA_CAR, CGame::currArea, host.game.spareRef, 0, &sv->GetPosition());
	// always on
	printf("[COOP] arena %s: the guest is told to sit in car %d (area %d)\n", m->m_abScriptName, host.game.spareRef, CGame::currArea);
}

// Hotring (OVALRNG) for two: the script counts the host's laps and place; the guest's, in the spare car of the same model, are counted
// here the way the script counts the host's: checkpoint k of the ten at $7507.. (3 floats each) is reached inside a 24 m box, the next index
// wraps 9 -> 0 and a wrap is a lap; progress laps*100 + next index, a tie going to the one nearer its own next checkpoint. Its laps and place go to the
// guest (event 89); the host's place counts the guest ahead of it, and the guest's win ends the race as won (OVALRNG at 14651, coop_sidejob_game.inc)
static int32 &OvalVar(int n){ return *CTheScripts::GetPointerToScriptVariable(n*4); }
static CVector
OvalCheckpoint(int k)
{
	float *f = (float*)CTheScripts::GetPointerToScriptVariable((7507 + 3*((k + 10) % 10))*4);
	return CVector(f[0], f[1], f[2]);
}
// car, progress
static const int16 ovalOpponents[15][2] = {
	{ 7007, 7009 }, { 7011, 7013 }, { 7015, 7017 }, { 7019, 7023 }, { 7025, 7029 }, { 7031, 7035 }, { 7037, 7041 },
	{ 7043, 7047 }, { 7049, 7053 }, { 7055, 7059 }, { 7061, 7065 }, { 7067, 7071 }, { 7073, 7077 }, { 7079, 7083 }, { 7085, 7089 }
};

static int
OvalGuestPlace(const CVector &at)
{
	CVector2D tgt = OvalCheckpoint(host.game.raceK - 1);
	float mine = (CVector2D(at) - tgt).Magnitude();
	int place = 1;
	for(int i = 0; i < 15; i++){
		int32 prog = OvalVar(ovalOpponents[i][1]);
		CVehicle *v = CPools::GetVehiclePool()->GetAt(OvalVar(ovalOpponents[i][0]));
		if(prog > host.game.raceProg) place++;
		else if(prog == host.game.raceProg && v && v->GetStatus() != STATUS_WRECKED
			&& (CVector2D(v->GetPosition()) - tgt).Magnitude() < mine)
			place++;
	}
	int32 hp = OvalVar(6988)*100 + OvalVar(7436);
	if(hp > host.game.raceProg || (hp == host.game.raceProg && (CVector2D(FindPlayerCoors()) - tgt).Magnitude() < mine)) place++;
	return place;
}

static void
HotringFrame(bool running)
{
	if(!running){
		// always on
		if(host.game.raceSentAt){
			CCoop::CutEvent(CUT_HOTRING_RESULT, 0, 0, 0);
			printf("[COOP] hotring: over for the guest\n");
		}
		host.game.raceOn = false;
		host.game.raceSentAt = 0;
		return;
	}
	CVehicle *mine = CPools::GetVehiclePool()->GetAt(OvalVar(7000));
	CVehicle *gv = host.guestCurVeh >= 0 && host.guestCurSeat == 0 ? CPools::GetVehicle(host.guestCurVeh) : nil;
	// the guest races only in a car like the host's
	if(gv && (!mine || gv->GetModelIndex() != mine->GetModelIndex() || gv == mine)) gv = nil;
	bool phase = OvalVar(6986) == 9;
	if(phase && !host.game.raceOn){
		host.game.raceOn = true;
		host.game.raceK = OvalVar(7436);
		host.game.raceLaps = OvalVar(6988);
		host.game.raceFin = 0;
		if(const char *t = TestEnv("COOP_OVALLAPS")) host.game.raceLaps = atoi(t);	// test: the guest's laps done at the start
		CVector c = OvalCheckpoint(host.game.raceK - 1);
		// always on
		printf("[COOP] hotring: the race starts, the guest %s (laps %d, next checkpoint %d at %.1f %.1f %.1f)\n",
			gv ? "races" : "is in no race car", host.game.raceLaps, host.game.raceK, c.x, c.y, c.z);
	}else if(!phase) host.game.raceOn = false;
	int place = 0;
	if(host.game.raceOn){
		CVector at = gv ? gv->GetPosition() : proxy ? proxy->GetPosition() : FindPlayerCoors();
		if(gv && !host.game.raceFin){
			CVector d = at - OvalCheckpoint(host.game.raceK - 1);
			if(Abs(d.x) < 24.0f && Abs(d.y) < 24.0f && Abs(d.z) < 24.0f){
				host.game.raceK = (host.game.raceK + 1) % 10;
				// always on
				if(host.game.raceK == 0){
					host.game.raceLaps++;
					printf("[COOP] hotring: the guest's lap %d done\n", host.game.raceLaps);
				}
				else if(coopAudit) printf("[COOP] hotring: the guest's checkpoint, next %d\n", host.game.raceK);
			}
		}
		host.game.raceProg = host.game.raceLaps*100 + host.game.raceK;
		host.game.raceHostGap = (CVector2D(at) - CVector2D(OvalCheckpoint(OvalVar(7436) - 1))).Magnitude();
		place = host.game.raceFin ? host.game.raceFin : OvalGuestPlace(at);
		// always on
		if(!host.game.raceFin && host.game.raceLaps >= 12){
			host.game.raceFin = place;
			printf("[COOP] hotring: the guest finishes in place %d\n", place);
		}
	}
	if(!gv && !host.game.raceOn && !host.game.raceSentAt) return;	// no guest race car yet: nothing to show it
	int flags = (host.game.raceOn ? 1 : 0) | (mine && mine->bIsFrozen ? 2 : 0);
	int laps = Min((int)host.game.raceLaps, 12);
	uint32 now = NowMs();
	if(host.game.raceSentAt && laps == host.game.raceSentLaps && place == host.game.raceSentPos && flags == host.game.raceSentFlags
		&& (int32)(now - host.game.raceSentAt) < 1000)
		return;
	if(coopAudit || place != host.game.raceSentPos) printf("[COOP] hotring: the guest's lap %d place %d (flags %d)\n", laps, place, flags);
	host.game.raceSentLaps = laps;
	host.game.raceSentPos = place;
	host.game.raceSentFlags = flags;
	host.game.raceSentAt = now;
	CCoop::CutEvent(CUT_HOTRING_RESULT, laps, place, flags);
}

// The police station is out of bounds past its lobby for anyone not in the cop uniform: the door script gives its player two stars there
// (main.scm 113416, SECURI: inside ($987), $313 0, not wearing "player6", outside the 5 m box round 392 -478.5 12.4). The guest runs no script and
// walked the whole station unwanted: the host gives the guest's wanted level the same.
static void
StationWanted(void)
{
	if(!isHost || !CCoop::IsLinked() || !haveRemote || remote.area != AREA_POLICE_STATION || !host.sensor || !host.sensor->m_pWanted) return;
	if(CCoop::OnMissionFor(true) || strncasecmp(remote.outfit, "player6", sizeof(remote.outfit)) == 0) return;
	if(CCutsceneMgr::IsRunning()) return;
	if(Abs(remote.pedPos[0] - 392.0f) < 5.0f && Abs(remote.pedPos[1] + 478.5f) < 5.0f && Abs(remote.pedPos[2] - 12.4f) < 5.0f) return;
	// the way from the lobby box to the exit door (SHIT's exit area 399.3 -472.9 to 394.8 -469.3, main.scm 120199) is not past the lobby:
	// the box stops short of the door, and a packet can still carry the street spots either side of it (395.8 -473.5 coming in, 399.4
	// -468.6 going out) with the station's area. Within 4.5 m of the door counts as the lobby: walking in and back out gave two stars
	float dx = remote.pedPos[0] - 397.3f, dy = remote.pedPos[1] + 471.7f;
	if(dx*dx + dy*dy < 4.5f*4.5f && Abs(remote.pedPos[2] - 12.0f) < 5.0f) return;
	if(host.sensor->m_pWanted->GetWantedLevel() >= 2) return;
	CCoop::SensorWanted(SENSOR_WANTED_NODROP, 2);
	// always on
	printf("[COOP] police station: the guest is past the lobby out of uniform at %.1f %.1f %.1f: two stars\n",
		remote.pedPos[0], remote.pedPos[1], remote.pedPos[2]);
}

static void
HalfTimers(void)
{
	CRunningScript *m = nil;
	for(CRunningScript *s = CTheScripts::pActiveScripts; s && !m; s = s->GetNext())
		if(s->m_bIsMissionScript && s->m_nIp >= SIZE_MAIN_SCRIPT) m = s;
	bool spareMission = false;
	for(int i = 0; i < (int)ARRAY_SIZE(halfTimers); i++){
		int32 &last = host.game.halfTimerLast[i];
		if(!isHost || !CCoop::IsHostLinked() || !m || strcasecmp(m->m_abScriptName, halfTimers[i].script) != 0){
			last = 0;
			continue;
		}
		int32 *t = CTheScripts::GetPointerToScriptVariable(halfTimers[i].var*4);
		if(*t > last && *t > halfTimers[i].full*3/4){
			if(halfTimers[i].spare) SpareVehicle(halfTimers[i].spare);
			if(!halfTimers[i].keep) *t -= halfTimers[i].full/2;
			// always on
			printf("[COOP] %s timer %s for co-op: %d ms\n", halfTimers[i].script, halfTimers[i].keep ? "kept whole" : "halved", *t);
		}
		last = *t;
		if(halfTimers[i].spare) spareMission = true;
	}
	for(int i = 0; i < (int)ARRAY_SIZE(oddJobVehicles) && m; i++){
		if(!isHost || !CCoop::IsHostLinked() || strcasecmp(m->m_abScriptName, oddJobVehicles[i].script) != 0) continue;
		spareMission = true;
		CVehicle *v = CPools::GetVehiclePool()->GetAt(*CTheScripts::GetPointerToScriptVariable(oddJobVehicles[i].var*4));
		if(v && v->pDriver && v->pDriver->IsPlayer()) SpareVehicle(v->GetModelIndex());
	}
	if(!spareMission && host.game.spareRef) SpareVehicleDone();
	ArenaSeat(m);
	if(!m || strcasecmp(m->m_abScriptName, "PIZZA") != 0 || !isHost || !CCoop::IsHostLinked()) GamePizzaOver();
	HotringFrame(m && strcasecmp(m->m_abScriptName, "OVALRNG") == 0 && isHost && CCoop::IsHostLinked());
}

// briefings that write the full time out (no number to halve): the halved time while linked; texts reach the guest as the host's strings
static const struct { const char *key, *from, *to; } halfTexts[] = {
	{ "ASM3_12", "9 MINUTES", "4 1/2 MINUTES" },	// Autocide
	{ "PRO1_13", "five minutes", "two and a half minutes" },	// Shakedown
	{ "TEX3_7", "7 minutes", "3 1/2 minutes" },	// Demolition Man (RcBombs)
};
wchar *
CoopHalfText(const char *key, wchar *text)
{
	if(!text || !CCoop::IsHostLinked()) return text;
	for(int i = 0; i < (int)ARRAY_SIZE(halfTexts); i++){
		if(strcmp(key, halfTexts[i].key) != 0) continue;
		static wchar out[ARRAY_SIZE(halfTexts)][256];
		const char *from = halfTexts[i].from, *to = halfTexts[i].to;
		int fl = strlen(from), o = 0;
		for(wchar *c = text; *c && o < (int)ARRAY_SIZE(out[i]) - 1; ){
			int k = 0;
			while(k < fl && c[k] == (wchar)from[k]) k++;
			if(k == fl){
				for(const char *t = to; *t && o < (int)ARRAY_SIZE(out[i]) - 1; t++) out[i][o++] = *t;
				c += fl;
			}
			else out[i][o++] = *c++;
		}
		out[i][o] = 0;
		CoopTextCloseCodes((uint16*)out[i]);
		printf("[COOP] briefing %s says %s\n", key, to);	// always on
		return out[i];
	}
	return text;
}

// The pillion's free aim (co-op only: vanilla gives the rider behind nothing). Held right mouse button or fire: the camera is the
// mouse car camera (GunnerCam), the gun follows its crosshair through the aim IK (CPed::AimGun, torso and arm) while the seat's
// ride anim keeps the legs; the aim turns at most 135 degrees off the bike's nose, the IK's own limits keep the torso's twist natural.
// The aim is at what the crosshair is on; SeatAimArm turns the torso and arm on until the barrel points there, and shots fly along the
// barrel (PillionShotTarget), past the bike; the other game's avatar copies the aim
// and shots as on foot (COOP_ACT_AIM, GameAvatarSeatAim).
static CBike *
PillionBike(CPed *p)
{
	if(!p || !p->bInVehicle || p->m_nPedState != PED_DRIVING || !p->m_rwObject) return nil;
	CVehicle *v = p->m_pMyVehicle;
	return v && v->IsBike() && v->pPassengers[0] == p ? (CBike*)v : nil;
}

static bool
PillionArmed(CPed *p)
{
	return CWeaponInfo::GetWeaponInfo(p->GetWeapon()->m_eWeaponType)->m_nWeaponSlot == WEAPONSLOT_SUBMACHINEGUN;
}

#define PILLION_ARC DEGTORAD(135.0f)
#define PILLION_STEADY DEGTORAD(8.0f)	// a barrel this near the crosshair shoots at it (GamePillionShotTarget)

static const AnimationId pillionPoses[3] = { ANIM_BIKE_DRIVEBY_LHS, ANIM_BIKE_DRIVEBY_FORWARD, ANIM_BIKE_DRIVEBY_RHS };
static const float pillionPoseTurn[3] = { DEGTORAD(90.0f), 0.0f, DEGTORAD(-90.0f) };	// how far each pose turns the gun off the nose

// A car passenger's free aim works as the pillion's, out of its own window only: the rear left seat leans out of the left (the exe's
// left drive-by lean), the others out of the right (its mirrored copy, GameSeatDriveByPose); the aim stays within CAR_ARC_LO..HI off the
// nose on that side (not across the cabin, nor along the car's flanks). Held right mouse button (fire alone stays the exe's look-left or
// look-right drive-by); a Rhino's or fire truck's passenger works its gun instead.
static int PillionPoseNow(CPed *p);
#define CAR_ARC_LO DEGTORAD(20.0f)
#define CAR_ARC_HI DEGTORAD(160.0f)

// The vehicle p free-aims from (a bike's pillion seat, a car's passenger seat) and its side: 0 the bike's, 1 the left window, -1 the right
static CVehicle *
AimSeat(CPed *p, int &side)
{
	side = 0;
	if(CBike *b = PillionBike(p)) return b;
	if(!p || !p->bInVehicle || p->m_nPedState != PED_DRIVING || !p->m_rwObject) return nil;
	CVehicle *v = p->m_pMyVehicle;
	if(!v || !v->IsCar() || v->pDriver == p || CarHasGun(v)) return nil;
	if(v->pPassengers[1] == p) side = 1;
	else if(v->pPassengers[0] == p || v->pPassengers[2] == p) side = -1;
	return side ? v : nil;
}

// The aim's angle off the nose (left positive) kept within what the seat reaches: the pillion's PILLION_ARC, a car window's arc
static float
SeatArc(int side, float rel)
{
	if(!side) return Clamp(rel, -PILLION_ARC, PILLION_ARC);
	float s = rel*side;
	if(s < 0.0f) s = Abs(rel) > HALFPI ? CAR_ARC_HI : CAR_ARC_LO;	// across the cabin: the nearer end of the window's arc
	return side*Clamp(s, CAR_ARC_LO, CAR_ARC_HI);
}

// A car passenger's lean out of its window (the exe's drive-by anim, held once played); nil while off
static CAnimBlendAssociation *
CarSeatPose(CPed *p, int side, bool on)
{
	AnimationId id = side > 0 ? ANIM_STD_CAR_DRIVEBY_LEFT : ANIM_STD_CAR_DRIVEBY_RIGHT;
	CAnimBlendAssociation *a = RpAnimBlendClumpGetAssociation(p->GetClump(), id);
	if(!on){
		if(a) a->blendDelta = -1000.0f;
		return nil;
	}
	// the arm IK measures from it (PointGunInDirectionUsingArm)
	p->m_fRotationCur = p->m_fRotationDest = p->m_pMyVehicle->GetForward().Heading();
	if(!a || a->blendDelta < 0.0f){
		a = CAnimManager::AddAnimation(p->GetClump(), ASSOCGRP_STD, id);
		if(side < 0) GameSeatDriveByPose(p);
	}
	return a;
}

// The seat's aim pose now playing (the bike's or the car window's) and how far it turns the gun off the nose; nil: none
static CAnimBlendAssociation *
SeatPoseNow(CPed *p, float &turn)
{
	int side;
	if(!AimSeat(p, side)) return nil;
	if(side){
		AnimationId id = side > 0 ? ANIM_STD_CAR_DRIVEBY_LEFT : ANIM_STD_CAR_DRIVEBY_RIGHT;
		CAnimBlendAssociation *a = RpAnimBlendClumpGetAssociation(p->GetClump(), id);
		turn = side*HALFPI;
		return a && a->blendDelta >= 0.0f ? a : nil;
	}
	int i = PillionPoseNow(p);
	if(i < 0) return nil;
	turn = pillionPoseTurn[i];
	return RpAnimBlendClumpGetAssociation(p->GetClump(), pillionPoses[i]);
}

static int
PillionPoseNow(CPed *p)
{
	for(int i = 0; i < 3; i++)
		if(CAnimBlendAssociation *a = RpAnimBlendClumpGetAssociation(p->GetClump(), pillionPoses[i]))
			if(a->blendDelta >= 0.0f) return i;
	return -1;
}

// The bike drive-by pose (a partial anim: the upper body, over the seat's ride anim) for the side aimed at, with some hysteresis;
// -1: none. Returns the pose's anim, nil while off
static CAnimBlendAssociation *
PillionPose(CPed *p, float rel, bool on)
{
	int cur = PillionPoseNow(p), want = -1;
	if(on){
		float edge = DEGTORAD(45.0f), slack = cur == 0 || cur == 2 ? DEGTORAD(-5.0f) : DEGTORAD(5.0f);
		want = rel > edge + slack ? 0 : rel < -(edge + slack) ? 2 : 1;
	}
	CAnimBlendAssociation *got = nil;
	// the arm IK measures from it (PointGunInDirectionUsingArm): a seated avatar's was stale, its gun pointed at the sky
	if(on) p->m_fRotationCur = p->m_fRotationDest = p->m_pMyVehicle->GetForward().Heading();
	for(int i = 0; i < 3; i++){
		CAnimBlendAssociation *a = RpAnimBlendClumpGetAssociation(p->GetClump(), pillionPoses[i]);
		if(i == want){
			if(!a || a->blendDelta < 0.0f)
				a = CAnimManager::AddAnimation(p->GetClump(), ((CBike*)p->m_pMyVehicle)->m_bikeAnimType, pillionPoses[i]);
			got = a;
		}else if(a)
			a->blendDelta = -1000.0f;
	}
	return got;
}

// The seat's aim pose for the aim rel off the nose: the bike's side poses, or the car window's lean
static CAnimBlendAssociation *
SeatPose(CPed *p, int side, float rel, bool on)
{
	return side ? CarSeatPose(p, side, on) : PillionPose(p, rel, on);
}

// The gun's muzzle and the way its barrel points, as last drawn: the fire offset lies along the right hand's x axis
static void
PillionBarrel(CPed *p, CVector &muzzle, CVector &dir)
{
	CVector off = CWeaponInfo::GetWeaponInfo(p->GetWeapon()->m_eWeaponType)->m_vecFireOffset;
	CVector back = off - CVector(0.3f, 0.0f, 0.0f);
	muzzle = off;
	p->TransformToNode(muzzle, PED_HANDR);
	p->TransformToNode(back, PED_HANDR);
	dir = muzzle - back;
	dir.Normalise();
}

// The aim's direction (yaw, pitch down positive)
static CVector
AimDir(float yaw, float pitch)
{
	return CVector(-Sin(yaw)*Cos(pitch), Cos(yaw)*Cos(pitch), -Sin(pitch));
}

// The IK's angles (CPed::AimGun) less the drive-by pose's own turn; the aim itself is kept for SeatAimArm
void
GameSeatAim(CPed *p, float &yaw, float &pitch)
{
	float turn;
	if(!SeatPoseNow(p, turn)) return;
	CVector t = AimDir(yaw, pitch);
	float *want = coopLink.game.aimWant[CCoop::IsProxy(p) ? 1 : 0];
	want[0] = t.x;
	want[1] = t.y;
	want[2] = t.z;
	yaw -= turn;
}

// A turn about a world axis c, added to a bone's held turn (RtQuat) in that bone's own frame (m: its matrix as last drawn); at most lim
static void
TurnInFrame(RtQuat *fix, RwMatrix *m, const CVector &c, float deg, float lim)
{
	CVector r(m->right.x, m->right.y, m->right.z), u(m->up.x, m->up.y, m->up.z), f(m->at.x, m->at.y, m->at.z);
	CVector l(DotProduct(c, r)/r.Magnitude(), DotProduct(c, u)/u.Magnitude(), DotProduct(c, f)/f.Magnitude());
	l.Normalise();
	RwV3d ax = { l.x, l.y, l.z };
	RtQuat was = *fix;
	RtQuatRotate(fix, &ax, deg, rwCOMBINEPRECONCAT);
	if(fix->real < Cos(DEGTORAD(lim/2.0f))) *fix = was;
}

static void
ApplyTurn(RtQuat *fix, RpHAnimStdInterpFrame *bone)
{
	float sn = Sqrt(fix->imag.x*fix->imag.x + fix->imag.y*fix->imag.y + fix->imag.z*fix->imag.z);
	if(sn < 1.0e-4f) return;
	RwV3d ax = { fix->imag.x/sn, fix->imag.y/sn, fix->imag.z/sn };
	RtQuatRotate(&bone->q, &ax, RADTODEG(2.0f*Atan2(sn, fix->real)), rwCOMBINEPRECONCAT);
}

static float TurnDeg(const RtQuat *q) { return RADTODEG(2.0f*Acos(Min(Abs(q->real), 1.0f))); }

// After the IK: its arm pitch only rolls a gun held out sideways, so the torso and the arm at the shoulder turn on until the barrel
// (as last drawn) points along the aim: half the remaining angle each frame, two fifths of it the torso's, each held as a turn in
// the bone's own frame
void
GameSeatAimArm(CPed *p)
{
	float turn;
	CAnimBlendAssociation *pose = SeatPoseNow(p, turn);
	if(!pose) return;
	int k = CCoop::IsProxy(p) ? 1 : 0;
	RtQuat *arm = (RtQuat*)coopLink.game.armFix[k], *torso = (RtQuat*)coopLink.game.torsoFix[k];
	if(pose && !pose->IsRunning()){
		RpHAnimHierarchy *hier = GetAnimHierarchyFromSkinClump(p->GetClump());
		RwMatrix *mats = RpHAnimHierarchyGetMatrixArray(hier);
		CVector m, d, t(coopLink.game.aimWant[k][0], coopLink.game.aimWant[k][1], coopLink.game.aimWant[k][2]);
		PillionBarrel(p, m, d);
		CVector c = CrossProduct(d, t);
		float off = RADTODEG(Atan2(c.Magnitude(), DotProduct(d, t)));
		if(c.Magnitude() > 1.0e-4f){
			TurnInFrame(torso, &mats[RpHAnimIDGetIndex(hier, p->m_pFrames[PED_MID]->nodeID)], c, 0.2f*off, 25.0f);
			TurnInFrame(arm, &mats[RpHAnimIDGetIndex(hier, p->m_pFrames[PED_UPPERARMR]->nodeID)], c, 0.3f*off, 60.0f);
		}
		int &good = coopLink.game.aimGood[k];
		if(off < 2.0f){
			if(++good == 10)
				printf("[COOP] pillion gun lines up with the aim (%s): %.1f degrees off, the torso turned %.0f degrees, the arm %.0f\n",
					k ? "avatar" : "local", off, TurnDeg(torso), TurnDeg(arm));
		}else if(good < 10)
			good = 0;
	}
	ApplyTurn(torso, p->m_pFrames[PED_MID]->hanimFrame);
	ApplyTurn(arm, p->m_pFrames[PED_UPPERARMR]->hanimFrame);
}

// a new aim starts uncorrected
static void
PillionAimStart(int k)
{
	float *f = coopLink.game.armFix[k], *g = coopLink.game.torsoFix[k];
	f[0] = f[1] = f[2] = g[0] = g[1] = g[2] = 0.0f;
	f[3] = g[3] = 1.0f;
	coopLink.game.aimGood[k] = 0;
}

// the pillion rider: the point its gun aims at, the crosshair's (or COOP_PILLIONAIM's angle off the bike's nose) from beside the rider
static CVector
PillionTarget(CVehicle *b, const CVector &hand, float nose, const char *test, float range)
{
	CVector at;
	if(test && strcmp(test, "cam") != 0){
		float a = nose + DEGTORAD(atof(test));
		at = hand + CVector(-Sin(a), Cos(a), -0.05f)*50.0f;
	}else{
		// the ray through the crosshair (as CCamera::Find3rdPersonCamTargetVector, at the pillion's spot), from beside the rider
		CCam &cam = TheCamera.Cams[TheCamera.ActiveCam];
		float ax = DEGTORAD((COOP_PILLION_CHAIR_X - 0.5f)*1.8f*0.5f*cam.FOV*CDraw::GetAspectRatio()),
			ay = DEGTORAD((0.5f - COOP_PILLION_CHAIR_Y)*1.8f*0.5f*cam.FOV);
		CVector ray = cam.Front + cam.Up*Tan(ay) + CrossProduct(cam.Front, cam.Up)*Tan(ax);
		ray.Normalise();
		CVector src = cam.Source + DotProduct(hand - cam.Source, ray)*ray;
		at = src + ray*range;
		CColPoint cp;
		CEntity *hit = nil;
		CWorld::pIgnoreEntity = b;	// what the crosshair is on (riders are not in the line test)
		if(CWorld::ProcessLineOfSight(src, at, cp, hit, true, true, true, true, true, false, false, true))
			at = cp.point;
		CWorld::pIgnoreEntity = nil;
	}
	return at;
}

// the pillion rider, audit: its aim and the barrel's against the bike's nose, and its gun's state, once a second
static void
AuditPillionAim(CPlayerPed *me, CWeapon *w, float rel, const CVector &barrel, float nose, bool fire)
{
	static uint32 said;
	if(CoopEvery(said, 1000)){
		printf("[COOP] pillion aim %.0f pitch %.0f (barrel %.0f pitch %.0f), fire %d, weapon %d state %d clip %d timer %d\n",
			RADTODEG(rel), RADTODEG(me->m_fFPSMoveHeading),
			RADTODEG(CGeneral::LimitRadianAngle(CGeneral::GetRadianAngleBetweenPoints(barrel.x, barrel.y, 0.0f, 0.0f) - nose)),
			RADTODEG(Atan2(-barrel.z, barrel.Magnitude2D())), (int)fire, w->m_eWeaponType, w->m_eWeaponState, w->m_nAmmoInClip,
			(int)(w->m_nTimer - CTimer::GetTimeInMilliseconds()));
	}
}

// the pillion rider fires once its gun is up, at the bike drive-by's rate; an emptied clip reloads as long as on foot
static void
FirePillionGun(CPlayerPed *me, CVehicle *b, CWeapon *w, CWeaponInfo *info, CVector *hand)
{
	CWorld::pIgnoreEntity = b;	// its own bike under the gun
	w->Fire(me, hand);
	CWorld::pIgnoreEntity = nil;
	// the bike drive-by's rate (CBike::DoDriveByShootings): VC 1.0's Fire leaves the timer at now for a player's gun, and the pillion
	// fired every frame
	if(w->m_eWeaponState != WEAPONSTATE_RELOADING) w->m_nTimer = Max(w->m_nTimer, CTimer::GetTimeInMilliseconds() + 70);
	// that emptied the clip: the reload takes as long as on foot (its anim's length), not the weapon data's half second
	if(w->m_eWeaponState == WEAPONSTATE_RELOADING){
		CAnimBlendAssociation *ra = CPed::GetReloadAnim(info) ? CAnimManager::GetAnimAssociation(info->m_AnimToPlay,
			CPed::GetReloadAnim(info)) : nil;
		uint32 ms = ra ? (uint32)(ra->hierarchy->totalLength*1000.0f) : 0;
		if(ms < (uint32)info->m_nReload) ms = Max((uint32)info->m_nReload, 1000u);
		w->m_nTimer = CTimer::GetTimeInMilliseconds() + ms;
		printf("[COOP] pillion reloads for %u ms\n", ms);
	}
}

static void
PillionAim(void)
{
	CPlayerPed *me = FindPlayerPed();
	int side;
	CVehicle *b = AimSeat(me, side);
	bool &on = coopLink.game.pillionAims;
	CPad *pad = CPad::GetPad(0);
	// degrees off the bike's nose, left positive, or "cam": the crosshair's; held aimed (and firing with COOP_PILLIONFIRE)
	const char *test = TestEnv("COOP_PILLIONAIM");
	bool ok = coopState == COOP_LINKED && b && PillionArmed(me) && !pad->ArePlayerControlsDisabled()
		&& !CCutsceneMgr::IsRunning() && !CCutsceneMgr::IsCutsceneProcessing() && TheCamera.m_bLookingAtPlayer;
	bool fire = ok && (pad->GetCarGunFired() || TestEnv("COOP_PILLIONFIRE"));
	// a car passenger's fire alone is the exe's drive-by (look left or right and fire): its free aim is the right mouse button's
	if(!ok || !(pad->NewMouseControllerState.RMB || (fire && !side) || test)){
		if(on){
			if(me){
				me->ClearAimFlag();
				int was;
				if(AimSeat(me, was)) SeatPose(me, was, 0.0f, false);
			}
			printf("[COOP] pillion aim off\n");
		}
		on = false;
		return;
	}
	CWeapon *w = me->GetWeapon();
	CWeaponInfo *info = CWeaponInfo::GetWeaponInfo(w->m_eWeaponType);
	CVector hand, barrel;
	PillionBarrel(me, hand, barrel);
	CVector at;
	float nose = b->GetForward().Heading();
	at = PillionTarget(b, hand, nose, test, info->m_fRange);
	CVector d = at - hand;
	float rel = CGeneral::LimitRadianAngle(CGeneral::GetRadianAngleBetweenPoints(d.x, d.y, 0.0f, 0.0f) - nose);
	float in = SeatArc(side, rel);
	if(in != rel){	// out of the seat's reach (behind the rider, across the car): aimed and shot at the arc's edge
		float a = nose + in;
		float flat = d.Magnitude2D();
		d = CVector(-Sin(a)*flat, Cos(a)*flat, d.z);
		at = hand + d;
		rel = in;
	}
	coopLink.game.pillionAt[0] = at.x;
	coopLink.game.pillionAt[1] = at.y;
	coopLink.game.pillionAt[2] = at.z;
	if(!on){
		printf("[COOP] %s aim on: %.0f degrees off the nose of %d\n", side ? "car passenger" : "pillion", RADTODEG(rel), HandleOfVehicle(b));
		PillionAimStart(0);
	}
	on = true;
	CAnimBlendAssociation *pose = SeatPose(me, side, rel, true);
	me->SetAimFlag(nose + rel);
	me->m_fFPSMoveHeading = Atan2(-d.z, d.Magnitude2D());	// down positive, as Find3rdPersonQuickAimPitch
	w->Update(me->m_audioEntityId, nil);
	if(coopAudit) AuditPillionAim(me, w, rel, barrel, nose, fire);
	// once the gun is up (as CBike::DoDriveByShootings)
	if(fire && pose && !pose->IsRunning() && CTimer::GetTimeInMilliseconds() > w->m_nTimer)
		FirePillionGun(me, b, w, info, &hand);
}

static bool
AimSeatOf(CPed *p)
{
	int side;
	return AimSeat(p, side) != nil;
}
// the local player's free-aim seat: 0 a bike's pillion, 1 a car's left window, -1 its right
int
GameSeatSide(void)
{
	int side;
	AimSeat(FindPlayerPed(), side);
	return side;
}
bool GamePillionAiming(void) { return coopLink.game.pillionAims && AimSeatOf(FindPlayerPed()); }
// a bike's pillion rider armed; a car's passenger only while it aims (the gun in hand alone held the view out of the window the whole ride)
bool
GamePillionCam(void)
{
	return coopState == COOP_LINKED && AimSeatOf(FindPlayerPed()) && PillionArmed(FindPlayerPed())
		&& (!GameSeatSide() || coopLink.game.pillionAims)
		&& !CCutsceneMgr::IsRunning() && !CCutsceneMgr::IsCutsceneProcessing()
		&& TheCamera.m_bLookingAtPlayer && !TheCamera.pToGarageWeAreIn && !TheCamera.m_bWideScreenOn;
}
bool GameSeatAims(CPed *p) { return coopLink.game.pillionAims && AimSeatOf(p); }

bool
GamePillionShotTarget(CEntity *shooter, const CVector &from, CVector &target, float range)
{
	if(shooter != FindPlayerPed() || !GamePillionAiming()) return false;
	CVector m, d;
	// where the gun points: the IK keeps it on the crosshair (SeatAim), a fast turn of the mouse sprays as the gun swings
	PillionBarrel((CPed*)shooter, m, d);
	// held on the crosshair (the barrel within PILLION_STEADY of it): at the crosshair's point, so the bike's bounce and the pose's sway
	// shake neither the shots nor the crosshair (vc/sync.cpp draws it still then)
	CVector at(coopLink.game.pillionAt[0], coopLink.game.pillionAt[1], coopLink.game.pillionAt[2]);
	CVector a = at - from;
	if(a.MagnitudeSqr() > 0.01f){
		a.Normalise();
		if(DotProduct(a, d) > Cos(PILLION_STEADY)) d = a;
	}
	target = from + d*range;
	return true;
}

// --- a right-seat car passenger's drive-by: the exe's right lean (DRIVEBY_R) is the driver's, out past the passenger. A passenger in
// a right seat (front or rear) gets the left lean mirrored instead, built once from the loaded DRIVEBY_L: each bone's rotation reflected
// across the body's middle (L and R bones trade sequences). Mirrored whole, the gun hand would stay on the wheel and the empty hand go
// to the window, so the right arm has keys of its own: solved on player.dff's skeleton to put the right hand where the mirror puts the
// left, with its grip reflected. Bikes and boats keep their own anims.
struct AnimSeq {	// CAnimBlendSequence
	void *vtbl;
	int32 type;
	char name[24];
	int32 numFrames;
	int16 boneTag;
	float *keys;
	int16 *packed;
};
struct AnimHier {	// CAnimBlendHierarchy
	char name[24];
	AnimSeq *seqs;
	int16 numSeqs;
	bool compressed, keepCompressed;
	float totalLength;
	void *link;
};
struct AnimNode {	// CAnimBlendNode
	float theta, invSin;
	int32 frameA, frameB;
	float remaining;
	AnimSeq *seq;
	void *assoc;
};
static_assert(sizeof(AnimSeq) == 0x30 && sizeof(AnimHier) == 0x28 && sizeof(AnimNode) == 0x1C, "the exe's anim layouts");

static AnimHier rightLean;
static CAnimBlendHierarchy *rightLeanSrc;	// the exe's right lean it stands in for: the anim sync names that one
static int rightLeanBuilt;	// 0 not yet, 1 built, -1 failed
struct ArmKeys {
	const char *bone;
	float q[3][4];
};
static AnimSeq rightLeanSeqs[32];

// the bone a name's mirror is: "L x" and "R x" trade (also inside "Bip01 L Clavicle"); the middle bones are their own
static void
MirrorBone(const char *name, char *out)
{
	strncpy(out, name, 23);
	out[23] = '\0';
	for(char *c = out; *c; c++){
		bool word = (c == out || c[-1] == ' ') && c[1] == ' ';
		if(word && (*c == 'L' || *c == 'R')){
			*c = *c == 'L' ? 'R' : 'L';
			break;
		}
	}
}

// a sequence's keys as floats: rotation x y z w, the time since the last key, and (KF_TRANS) a translation
static float *
SeqKeys(const AnimSeq *s, int &stride)
{
	stride = s->type & 2 ? 8 : 5;
	float *k = new float[s->numFrames*stride];
	for(int i = 0; i < s->numFrames; i++){
		float *d = k + i*stride;
		if(s->keys){
			memcpy(d, s->keys + i*stride, stride*sizeof(float));
			continue;
		}
		const int16 *p = s->packed + i*(s->type & 2 ? 8 : 5);	// compressed: rotation /4096, time /60, translation /128
		for(int j = 0; j < 4; j++) d[j] = p[j]/4096.0f;
		d[4] = p[4]/60.0f;
		for(int j = 5; j < stride; j++) d[j] = p[j]/128.0f;
	}
	return k;
}

static bool
BuildRightLean(void)
{
	if(rightLeanBuilt) return rightLeanBuilt > 0;
	rightLeanBuilt = -1;
	CAnimBlendAssociation *base = CAnimManager::GetAnimAssociation(ASSOCGRP_STD, ANIM_STD_CAR_DRIVEBY_LEFT);
	AnimHier *src = base ? (AnimHier *)base->hierarchy : nil;
	if(!src || !src->seqs || src->numSeqs <= 0 || src->numSeqs > 32){
		printf("[COOP] right-seat drive-by: no left lean to mirror, the exe's right lean stays\n");
		return false;
	}
	// the right arm's own keys (rotations as the engine keeps them: x y z w), at 1/30 and 2/30 s and the lean's end (1/10 s)
	static const float armT[3] = { 1.0f/30.0f, 2.0f/30.0f, 0.1f };
	static const ArmKeys arm[] = {
		{ "R UpperArm", { { 0.0041f, -0.0190f, -0.6372f, 0.7705f }, { 0.2971f, 0.0094f, -0.1971f, 0.9342f },
			{ 0.0961f, -0.1453f, 0.0724f, 0.9820f } } },
		{ "R Forearm", { { 0.0f, 0.0f, -0.4452f, 0.8954f }, { 0.0f, 0.0f, -0.8410f, 0.5411f }, { 0.0f, 0.0f, -0.8512f, 0.5249f } } },
		{ "R Hand", { { 0.7507f, 0.5407f, -0.1188f, 0.3605f }, { 0.3719f, 0.7374f, 0.2085f, 0.5239f },
			{ 0.5941f, 0.7651f, -0.0086f, 0.2481f } } },
	};
	snprintf(rightLean.name, sizeof(rightLean.name), "driveby_r_seat");
	rightLean.seqs = rightLeanSeqs;
	rightLean.numSeqs = src->numSeqs;
	for(int i = 0; i < src->numSeqs; i++){
		AnimSeq &d = rightLeanSeqs[i];
		const AnimSeq *from = nil;
		char want[24];
		MirrorBone(src->seqs[i].name, want);
		for(int j = 0; j < src->numSeqs && !from; j++)
			if(!_stricmp(src->seqs[j].name, want)) from = &src->seqs[j];
		d.vtbl = src->seqs[i].vtbl;
		d.boneTag = src->seqs[i].boneTag;
		memcpy(d.name, src->seqs[i].name, sizeof(d.name));
		if(!from || from->numFrames <= 0) continue;
		int stride;
		float *k = SeqKeys(from, stride);
		for(int f = 0; f < from->numFrames; f++){	// a bone's frame reflects across its own z, the body's side to side
			float *q = k + f*stride;
			q[0] = -q[0];
			q[1] = -q[1];
			if(stride == 8) q[7] = -q[7];
		}
		float len = 0.0f;
		for(int f = 0; f < from->numFrames; f++) len += k[f*stride + 4];
		rightLean.totalLength = Max(rightLean.totalLength, len);
		d.type = from->type & 3;
		d.numFrames = from->numFrames;
		d.keys = k;
		d.packed = nil;
		for(const auto &a : arm){
			if(_stricmp(d.name, a.bone) || stride == 8) continue;	// (an arm has no translation in the stock anims)
			// from the mirror's first key (the arm at rest) up to the window
			float *r = new float[4*5];
			memcpy(r, k, 4*sizeof(float));
			r[4] = 0.0f;
			for(int j = 0; j < 3; j++){
				float *q = r + (j + 1)*5, *last = q - 5, dot = 0.0f;
				memcpy(q, a.q[j], 4*sizeof(float));
				for(int c = 0; c < 4; c++) dot += q[c]*last[c];
				if(dot < 0.0f) for(int c = 0; c < 4; c++) q[c] = -q[c];	// the short way round
				q[4] = armT[j] - (j ? armT[j - 1] : 0.0f);
			}
			delete[] k;
			d.keys = r;
			d.numFrames = 4;
			d.type = 1;
		}
	}
	// (a compressed anim's own length is not worked out until it first plays: the keys give it)
	if(fabsf(rightLean.totalLength - armT[2]) > 0.02f){
		printf("[COOP] right-seat drive-by: the left lean is %.2f s, not the %.2f s the arm's keys were made for: the exe's right lean stays\n",
			rightLean.totalLength, armT[2]);
		return false;
	}
	rightLeanBuilt = 1;
	printf("[COOP] right-seat drive-by: the left lean mirrored (%d bones, %.2f s)\n", src->numSeqs, rightLean.totalLength);
	return true;
}

// the right lean the exe (or the avatar's copy) just started on p, a passenger in a car's right seat: the mirrored left lean instead
void
GameSeatDriveByPose(CPed *p)
{
	CVehicle *v = p->m_pMyVehicle;
	if(!p->bInVehicle || !v || !v->IsCar() || !p->m_rwObject || (v->pPassengers[0] != p && v->pPassengers[2] != p)) return;
	CAnimBlendAssociation *a = RpAnimBlendClumpGetAssociation(p->GetClump(), ANIM_STD_CAR_DRIVEBY_RIGHT);
	if(!a || (AnimHier *)a->hierarchy == &rightLean || !BuildRightLean()) return;
	int n = AnimAssocNumNodes(a);
	AnimNode *nodes = (AnimNode *)AnimAssocNodes(a);
	for(int i = 0; i < n; i++){
		if(!nodes[i].seq) continue;
		AnimSeq *to = nil;
		for(int j = 0; j < rightLean.numSeqs && !to; j++)
			if(!_stricmp(rightLeanSeqs[j].name, nodes[i].seq->name)) to = &rightLeanSeqs[j];
		nodes[i].seq = to && to->numFrames > 0 ? to : nil;
	}
	rightLeanSrc = a->hierarchy;
	a->hierarchy = (CAnimBlendHierarchy *)&rightLean;
	a->SetCurrentTime(a->currentTime);
}

// the hierarchy an anim plays from as its group lists it: the mirrored lean goes on the wire as the exe's right lean (the other side mirrors it too)
CAnimBlendHierarchy *
GameAnimSource(CAnimBlendHierarchy *h)
{
	return h == (CAnimBlendHierarchy *)&rightLean && rightLeanSrc ? rightLeanSrc : h;
}

// AvatarDriveBy: the other player rides pillion here: its gun follows its aim (sent as on foot), the legs keep the ride anim
bool
GameAvatarRiderDriveBy(void)
{	// the other player rides a bike and plays one of its drive-by anims (they come with its anim set): the gun in hand and its shots
	if(!proxy->m_pMyVehicle->IsBike() || proxy->m_pMyVehicle->pDriver != proxy || !haveRemote) return false;
	for(int i = 0; i < Min((int)remote.numAnims, COOP_MAX_ANIMS); i++)
		if(remote.anims[i].id >= ANIM_BIKE_DRIVEBY_LHS && remote.anims[i].id <= ANIM_BIKE_DRIVEBY_FORWARD) return true;
	return false;
}

bool
GameAvatarSeatAim(void)
{
	int side;
	if(!AimSeat(proxy, side)) return false;
	bool on = haveRemote && (remote.act & COOP_ACT_AIM) && PillionArmed(proxy);
	if(!on && side && !proxy->bIsAimingGun) return false;	// a car passenger not aiming: the exe's drive-by, as before
	if(on && !proxy->bIsAimingGun) PillionAimStart(1);
	SeatPose(proxy, side, SeatArc(side, CGeneral::LimitRadianAngle(remote.aimYaw - proxy->m_pMyVehicle->GetForward().Heading())), on);
	int mi = PillionArmed(proxy) ? CWeaponInfo::GetWeaponInfo(proxy->GetWeapon()->m_eWeaponType)->m_nModelId : -1;
	// the gun in hand, as its player holds it: sitting down took it away (RemoveWeaponWhenEnteringVehicle keeps it for players only)
	if(mi > 0 && !proxy->m_pWeaponModel && CStreaming::HasModelLoaded(mi)){
		proxy->AddWeaponModel(mi);
		printf("[COOP] the pillion avatar holds its gun (model %d)\n", mi);
	}
	if(on)
		proxy->SetAimFlag(remote.aimYaw);
	else if(proxy->bIsAimingGun)
		proxy->ClearAimFlag();
	return true;
}

// The stunt bonuses (main.scm polls GET_WHEELIE_STATS of player 0: two wheels in a car, a bike's wheelie and stoppie). The engine counts
// each player's in its own game (CPlayerInfo::Process); the guest's results go to the host as a reliable event and the script reads them
// when the host's own are empty, so the guest's stunt pays the shared wallet and shows its bonus text on the guest's screen.
static void
GuestStuntFrame(void)
{
	if(isHost || coopState != COOP_LINKED || !guest.guestActive) return;
	CPlayerInfo &pi = CWorld::Players[CWorld::PlayerInFocus];
	if(!pi.m_nLastTimeCarSpentOnTwoWheels && !pi.m_nLastTimeSpentOnWheelie && !pi.m_nLastTimeSpentOnStoppie) return;
	CoopEvent e = {};
	e.kind = EV_GAME;
	e.game.what = EVG_STUNTS;
	e.game.i[0] = pi.m_nLastTimeCarSpentOnTwoWheels;
	e.game.f[0] = pi.m_nLastDistanceCarTravelledOnTwoWheels;
	e.game.i[1] = pi.m_nLastTimeSpentOnWheelie;
	e.game.f[1] = pi.m_nLastDistanceTravelledOnWheelie;
	e.game.i[2] = pi.m_nLastTimeSpentOnStoppie;
	e.game.f[2] = pi.m_nLastDistanceTravelledOnStoppie;
	QueueEvent(e);
	printf("[COOP] my stunt goes to the host: two wheels %d ms, wheelie %d ms, stoppie %d ms\n", e.game.i[0], e.game.i[1], e.game.i[2]);
	pi.m_nLastTimeCarSpentOnTwoWheels = pi.m_nLastTimeSpentOnWheelie = pi.m_nLastTimeSpentOnStoppie = 0;	// as the script's read does
}

// Host: the gun of a vehicle no player drives fired (FIRE_HUNTER_GUN, an AI Predator, a police heli). The players' own vehicle guns
// travel as a counter in the state packet; these have no packet of their own, so each goes as an event, at most one per vehicle every
// 150 ms carrying the rounds since. The guest draws them on its copy: trace and sound, no damage (the host's hits arrive as hits).
void
CCoop::VehGunFired(CVehicle *v, int kind, const CVector *to)
{
	if(!isHost || coopState != COOP_LINKED || !v) return;
	if(v->pDriver && (v->pDriver->IsPlayer() || IsProxyEntity(v->pDriver))) return;	// a player's: the state packet's counter
	auto &held = coopLink.game.vehGun;
	int &next = coopLink.game.vehGunNext;
	int32 id = CPools::GetVehicleRef(v);
	uint32 now = NowMs();
	int k = -1;
	for(int i = 0; i < 4; i++) if(held[i].veh == id) k = i;
	if(k < 0){
		k = next;
		next = (next + 1) % 4;
		held[k].veh = id;
		held[k].at = 0;
		held[k].n = 0;
	}
	held[k].n++;
	if(held[k].at && (int32)(now - held[k].at) < 150) return;
	CoopEvent e = {};
	e.kind = EV_GAME;
	e.game.what = EVG_VEHGUN;
	e.game.i[0] = id;
	e.game.i[1] = kind;
	e.game.i[2] = Min((int)held[k].n, 3);
	if(to){
		e.game.f[0] = to->x;
		e.game.f[1] = to->y;
		e.game.f[2] = to->z;
	}
	QueueEvent(e);
	static uint32 said;
	if(coopAudit && CoopEveryAt(now, said, 1000)){
		printf("[COOP] vehicle %d (model %d) nobody plays fired its gun (kind %d): sent\n", id, v->GetModelIndex(), kind);
	}
	held[k].at = now;
	held[k].n = 0;
}

static void
ShowVehGun(const EvGame &g)
{
	MirrorVeh *m = FindMirrorVehById(g.i[0]);
	CVehicle *v = m ? m->veh : nil;
	if(!v){
		if(coopAudit) printf("[COOP] gun of vehicle %d not shown: no copy\n", g.i[0]);
		return;
	}
	int n = Max(1, Min(g.i[2], 3));
	if(g.i[1] == 0){
		CVector src = v->GetMatrix() * vecHunterGunPos, dst = src + v->GetForward()*80.0f;
		CBulletTraces::AddTrace(&src, &dst, WEAPONTYPE_HELICANNON, v);
		CWeapon gun(WEAPONTYPE_M4, 1);
		gun.AddGunshell(v, src, CVector2D(0.0f, 0.1f), 0.025f);
	}else if(g.i[1] == 1){
		CVector fwd(v->GetForward().x, v->GetForward().y, 0.0f);
		if(fwd.MagnitudeSqr() < 0.01f) fwd = CVector(0.0f, 1.0f, 0.0f);
		fwd.Normalise();
		for(int i = 0; i < n; i++) for(int side = -1; side <= 1; side += 2){
			CVector src = v->GetMatrix() * CVector(2.0f*side, 2.5f, 1.0f);
			GameAddTrace(src, src + fwd*60.0f);
		}
	}else{
		CVector to(g.f[0], g.f[1], g.f[2]), d = to - v->GetPosition();
		if(d.MagnitudeSqr() < 0.01f) return;
		d.Normalise();
		GameAddTrace(v->GetPosition() + d*3.0f, to);
	}
	DMAudio.PlayOneShot(v->m_audioEntityId, SOUND_WEAPON_SHOT_FIRED, 0.0f);
	static uint32 said;
	// always on
	if(CoopEvery(said, 1000)){
		printf("[COOP] the host's vehicle %d (model %d) fired its gun (kind %d, %d rounds): shown on its copy\n",
			g.i[0], v->GetModelIndex(), g.i[1], n);
	}
}


// The local player's blow landed (FightStrike or CWeapon::FireMelea called the exe's one-off blow sound, 0x5525D0): the exe plays
// it only for FindPlayerPed, so the other player heard none. Its copy plays it if its player is near enough (the helper checks).
void
CCoop::MeleeBlow(const CVector &at, float radius)
{
	if(coopState != COOP_LINKED) return;
	CoopEvent e = {};
	e.kind = EV_GAME;
	e.game.what = EVG_MELEEBLOW;
	e.game.f[0] = at.x;
	e.game.f[1] = at.y;
	e.game.f[2] = at.z;
	e.game.i[0] = *(int32 *)&radius;
	QueueEvent(e);
	if(coopAudit) printf("[COOP] my blow's sound goes to the other player at %.1f %.1f %.1f (radius %.1f)\n", at.x, at.y, at.z, radius);
}

// guest: my bike threw its rider (vc/hooks.cpp KnockHook) with the host's avatar riding pillion: the host falls from its copy too
// (CUT_BIKE_KNOCK_RIDER is the host's cut channel, one way; this is the guest's way)
void
GameSendBikeKnock(int weapon, int dirBack)
{
	if(coopState != COOP_LINKED || isHost) return;
	CoopEvent e = {};
	e.kind = EV_GAME;
	e.game.what = EVG_BIKEKNOCK;
	e.game.i[0] = weapon;
	e.game.i[1] = dirBack;
	QueueEvent(e);
	printf("[COOP] my bike threw its rider: the host riding pillion falls too\n");	// always on
}

// A pickup's collect sound (cDMAudio::PlayFrontEndSound out of CPickups::GivePlayerGoodiesWithPickUpMI: the hidden package's and
// the rest): only the finder's game played it.
void
CCoop::PickupSound(int sound, int param)
{
	if(coopState != COOP_LINKED) return;
	CoopEvent e = {};
	e.kind = EV_GAME;
	e.game.what = EVG_PICKUPSOUND;
	e.game.i[0] = sound;
	e.game.i[1] = param;
	QueueEvent(e);
}

// The adrenaline pill slows the shared world: one time scale, the host's (it reaches the guest in the misc header).
// The host's own pill runs as vanilla. The guest's sets no time scale while linked: it tells the host (EV_GAME 5 on, with its game ms
// left) and the host slows as for its own (coop.cpp's guestAdrenalineUntil block), until the guest's own clock ends it (EV_GAME 5 off:
// run out, or ClearAdrenaline: a car, a train, death). The pill's strong punch and quick legs stay the taker's (m_bAdrenalineActive).
bool
GameAdrenalineTimeScale(CPlayerPed *p, bool on)
{
	if(coopState != COOP_LINKED) return true;
	if(isHost){
		if(on || !host.guestAdrenalineUntil || (int32)(host.guestAdrenalineUntil - NowMs()) <= 0) return true;
		printf("[COOP] my adrenaline ran out: the guest's still slows the world\n");	// always on
		return false;
	}
	if(!guest.guestActive) return true;	// not in the host's world yet: the own one
	bool &sent = coopLink.game.adrenalineSent;
	if(on == sent) return false;
	int32 left = on ? (int32)(PlayerAdrenalineEnd(p) - CTimer::GetTimeInMilliseconds()) : 0;
	CoopEvent e = {};
	e.kind = EV_GAME;
	e.game.what = EVG_ADRENALINE;
	e.game.i[0] = on;
	e.game.i[1] = Max(0, left);
	QueueEvent(e);
	sent = on;
	if(on) printf("[COOP] my adrenaline: the host slows the world for both (%d ms of my game time left)\n", left);	// always on
	else printf("[COOP] my adrenaline ended: sent to the host\n");
	return false;
}

static void
GuestAdrenaline(const EvGame &g)	// host: EV_GAME 5, the guest's pill began (i[0] 1, i[1] its game ms left) or ended (0)
{
	if(g.i[0]){
		int32 left = Max(0, Min((int)g.i[1], 20000));
		// the guest's own clock ends it (EV_GAME 5 off); this is the cap if that never comes: 20 s of game time at a third of the speed
		host.guestAdrenalineUntil = NowMs() + left*3 + 5000;
		if(!host.guestAdrenalineUntil) host.guestAdrenalineUntil = 1;	// (0 is never)
		printf("[COOP] the guest took adrenaline: the world slows for both (%d ms of its game time left)\n", left);	// always on
	}else{
		host.guestAdrenalineUntil = 0;	// coop.cpp's block puts the time scale back unless the host's own pill still runs
		// always on
		printf("[COOP] the guest's adrenaline ended%s\n",
			FindPlayerPed() && FindPlayerPed()->m_bAdrenalineActive ? ": the host's own still slows the world"
				: ": the world back to full speed");
	}
}

void
GameEvent(const EvGame &g)
{
	if(CoopCheatEvent(g)) return;
	if(g.what == EVG_MELEEBLOW){
		GameMeleeBlow(g);
		return;
	}
	if(g.what == EVG_PICKUPSOUND){
		GamePickupSound(g);
		return;
	}
	if(g.what == EVG_BIKEKNOCK){	// host: the guest's bike threw its rider, and me riding pillion on my copy of it
		if(!isHost) return;
		CutEv e = {};
		e.a = g.i[0];
		e.id = g.i[1];
		GameBikeKnockRider(e);
		return;
	}
	if(g.what == EVG_ADRENALINE){	// the guest's adrenaline pill began or ended (GameAdrenalineTimeScale)
		if(isHost) GuestAdrenaline(g);
		return;
	}
	if(g.what == EVG_VEHGUN){
		if(!isHost) ShowVehGun(g);
		return;
	}
	if(g.what == EVG_STUNTS && isHost){
		for(int k = 0; k < 3; k++){
			host.game.stuntT[k] = g.i[k];
			host.game.stuntD[k] = g.f[k];
		}
		printf("[COOP] the guest's stunt: two wheels %d ms, wheelie %d ms, stoppie %d ms\n", g.i[0], g.i[1], g.i[2]);
	}
}

// A prostitute comes to a car its player's own ProcessControl picked, talks through its window, gets in beside a player driver and then works
// on PlayerInFocus (money, health, m_pHooker). On the host the guest's driver is the civilian avatar, so nothing of it ran for the guest. The
// guest's game takes the ped over instead: every step then runs where the player she goes to is the real one.
bool
GameGuestSolicit(CPed *p)
{
	if(!CCoop::IsGuest()) return false;
	MirrorPed *m = FindMirrorPed(p);
	if(!m || m->owned) return false;
	static uint32 asked;
	if(asked && (int32)(NowMs() - asked) < 2000) return true;
	asked = NowMs();
	if(RequestOwn(m)){
		m->autoOwned = 0;
		// a copy is made a plain civilian: the seat, the money and the health go by her type
		p->m_nPedType = PEDTYPE_PROSTITUTE;
		guest.game.hooker = CPools::GetPedRef(p);
		printf("[COOP] a prostitute (ped %d) near my car is the host's: taken over so she can come to me\n", m->id);
	}
	return true;
}

static void
HookerAudit(void)
{
	if(!coopAudit || !CCoop::IsGuest() || !guest.game.hooker) return;
	static uint32 said;
	if(said && (int32)(NowMs() - said) < 2000) return;
	said = NowMs();
	CPed *p = CPools::GetPed(guest.game.hooker);
	if(!p){
		guest.game.hooker = 0;
		return;
	}
	MirrorPed *m = FindMirrorPed(p);
	printf("[COOP] the prostitute I took: state %d objective %d (car %d) owned %d in vehicle %d door %d, %.1f m from me, my money %d, timer %d ms, made by %d\n",
		(int)p->m_nPedState, (int)p->m_objective, p->m_carInObjective ? 1 : 0, m ? (int)m->owned : -1, (int)p->bInVehicle,
		(int)p->m_vehDoor, (p->GetPosition() - FindPlayerCoors()).Magnitude(), CWorld::Players[CWorld::PlayerInFocus].m_nMoney,
		(int)(p->m_objectiveTimer - CTimer::GetTimeInMilliseconds()), (int)p->CharCreatedBy);
}

void
GameGuestStunt(int32 *p)
{
	if(!isHost || coopState != COOP_LINKED) return;
	// the host's own stunt this call: its bonus text is the host's
	if(p[0] || p[2] || p[4]){
		CCoop::ScriptCar(CCoop::runningScript, 0);
		return;
	}
	if(!host.game.stuntT[0] && !host.game.stuntT[1] && !host.game.stuntT[2]) return;
	CCoop::ScriptCar(CCoop::runningScript, 1);	// the guest's: its bonus text goes to the guest alone (TextForScript), as the jumper's
	for(int k = 0; k < 3; k++){
		p[2*k] = host.game.stuntT[k];
		*(float*)&p[2*k + 1] = host.game.stuntD[k];
		host.game.stuntT[k] = 0;
	}
	printf("[COOP] script reads the guest's stunt: %d %d %d ms\n", p[0], p[2], p[4]);
}

static void AreaLog(void);
static void CopLog(void);
// SECURI's golf entrance security camera run per player while linked (main.scm shares one global across both; script's confiscation stays as is)
static void
GolfSecurityCam(void)
{
	uint8 &cam = coopLink.game.golfCam;
	CPlayerPed *me = FindPlayerPed();
	bool canView = coopState == COOP_LINKED && me && CGame::currArea == 0 && !CCutsceneMgr::IsRunning()
		&& !CCutsceneMgr::IsCutsceneProcessing() && !TheCamera.pToGarageWeAreIn && !TheCamera.m_bWideScreenOn;
	bool inBox = false;
	CVector p;
	if(me){
		p = me->GetPosition();
		inBox = Abs(p.x - 95.0f) <= 8.0f && Abs(p.y - 267.7f) <= 8.0f && Abs(p.z - 21.0f) <= 3.0f;
	}
	if(!cam && canView && inBox && TheCamera.m_bLookingAtPlayer){
		cam = p.y < 267.7f ? 1 : 2;
		TheCamera.SetCamPositionForFixedMode(cam == 1 ? CVector(99.0f, 257.0f, 24.4f) : CVector(90.3f, 277.6f, 24.5f),
			CVector(0.0f, 0.0f, 0.0f));
		TheCamera.TakeControlNoEntity(CVector(95.0f, 267.7f, 21.0f), 2, CAMCONTROL_SCRIPT);
		CSpecialFX::bVideoCam = true;
		printf("[COOP] golf club security camera %d on\n", (int)cam);
	}else if(cam && (!canView || !inBox)){
		uint8 prev = cam;
		cam = 0;
		CSpecialFX::bVideoCam = false;
		if(!CCutsceneMgr::IsRunning() && !CCutsceneMgr::IsCutsceneProcessing() && !TheCamera.pToGarageWeAreIn){
			TheCamera.RestoreWithJumpCut();
			if(me){
				float h = RADTODEG(me->m_fRotationCur);
				while(h < 0.0f) h += 360.0f;
				while(h >= 360.0f) h -= 360.0f;
				if((prev == 1 && h > 155.0f && h < 245.0f) || (prev == 2 && (h > 290.0f || h < 110.0f)))
					TheCamera.SetCameraDirectlyInFrontForFollowPed_CamOnAString();
			}
		}
		printf("[COOP] golf club security camera %d off\n", (int)prev);
	}
}
// CCoop::Process, first: the riders as the last frame drew them; a call's voice where its answerer stands; Malibu's crowd for a guest
// inside
static void
AdrenalineFrame(void)	// both, linked: the time scale on each change (the host's adrenaline, the guest's, a script's)
{
	if(coopState != COOP_LINKED) return;
	float &said = coopLink.game.timeScaleSaid, now = CTimer::GetTimeScale();
	if(said == now) return;
	if(said != 0.0f) printf("[COOP] time scale %.2f here (was %.2f)\n", now, said);	// always on
	said = now;
}

void
GameFrameStart(void)
{
	AnimGuardFrame(coopState == COOP_LINKED);
	AdrenalineFrame();
	bool known = GameScriptKnown();
	if(known) GolfSecurityCam();
	AreaLog();
	CopLog();
	GuestStuntFrame();
	BikeRiderAudit();
	CellFrame();
	MirrorPhones();
	MirrorRopes();
	HookerAudit();
	if(known){	// they read the script's globals or stand in for its places
		ClubFrame();
		HalfTimers();
		StationWanted();
		ParkedBike();
	}
	PillionAim();
	HostLiftFrame();
}

// A fallen bike is lifted by its own physics while bIsBeingPickedUp (CPed::EnterCar sets it 0.47 s into the pick-up/pull-up anim, the jump-on
// sets it at once). The avatar does no engine entry, so on the host the bike the guest picked up would lie on the ground through the guest's
// anims and its mirror on the guest with it, until the guest sat and the bike snapped upright. The host lifts
// it when the avatar's anims do, and lets go once the avatar sits (as the engine does when its ped has got on).
static void
AvatarLiftsBike(void)
{
	if(!isHost || !proxy || proxy->bInVehicle || !proxy->m_rwObject) return;	// undressed (no model): no clump
	CAnimBlendAssociation *a = nil;
	static const int lifts[] = { ANIM_STD_BIKE_PICKUP_LHS, ANIM_STD_BIKE_PICKUP_RHS, ANIM_STD_BIKE_PULLUP_LHS, ANIM_STD_BIKE_PULLUP_RHS },
		jumps[] = { ANIM_BIKE_JUMPON_LHS, ANIM_BIKE_JUMPON_RHS };
	for(int id : lifts)
		if((a = RpAnimBlendClumpGetAssociation(proxy->GetClump(), id)) && a->currentTime > 0.4667f) break; else a = nil;
	if(!a) for(int id : jumps) if((a = RpAnimBlendClumpGetAssociation(proxy->GetClump(), id))) break;
	if(!a) return;
	CBike *best = nil;
	float bd = 3.0f;
	for(int i = 0; i < CPools::GetVehiclePool()->GetSize(); i++){
		CVehicle *v = CPools::GetVehiclePool()->GetSlot(i);
		if(!v || !v->IsBike() || v->pDriver || v->GetStatus() != STATUS_ABANDONED) continue;
		float d = (v->GetPosition() - proxy->GetPosition()).Magnitude();
		if(d < bd){
			bd = d;
			best = (CBike*)v;
		}
	}
	if(!best || best->bIsBeingPickedUp) return;
	best->bIsBeingPickedUp = true;	// the engine clears it once the guest's copy runs as its car (STATUS_PLAYER/PHYSICS) or the rider is on
	// always on
	printf("[COOP] the avatar lifts bike %d (anim %d at %.2f, up.z %.2f)\n",
		HandleOfVehicle(best), a->animId, a->currentTime, best->GetUp().z);
}

static void TagPedAreas(void);
static void AvatarRidesBeside(void);
void
GameAfterPlacing(void)	// CCoop::PostWorld, after the avatar is placed: the bikes' riders in the lean the placing gave
{
	TagPedAreas();
	if(proxy) proxy->m_area = AREA_MAIN_MAP;	// (UpdateProxy hides it by its player's area)
	AvatarRidesBeside();
	AvatarLiftsBike();
	AvatarPhone();
	AvatarChainsaw();
	AvatarMinigun();
	AvatarLegs();
	ReseatBikeRiders(FindPlayerVehicle());
	if(proxy && proxy->bInVehicle && proxy->m_pMyVehicle != FindPlayerVehicle()) ReseatBikeRiders(proxy->m_pMyVehicle);
}

void GameIntroEnded(void) {}

// HostWaitFrame: the exe's own user pause, so the waiting screen never sees the world run
void
GameUserPause(bool on)
{
	if(on) CTimer::StartUserPause();
	else CTimer::EndUserPause();
}

bool
GameCheatIsWanted(const char *typed)
{
	static const char *const wanted[] = { "ENOLAEMEVAEL", "EVILAEMEKATTNOWUOY" };	// LEAVEMEALONE, YOUWONTTAKEMEALIVE (reversed)
	for(const char *w : wanted) if(!strncmp(w, typed, strlen(w))) return true;
	return false;
}
int
GamePedModelRoom(void)
{
	// CStore<CPedModelInfo, PEDMODELSIZE 130>: its count first
	return 130 - *(int32*)ADDR_CModelInfo_ms_pedModelStore;
}
// the on/off cheats the other player copies (EV_GAME 150, SendCheatSwitches): the five both games have (VC's other switches, hover, nitro and
// bCheat4..10, are still flipped by the replay alone)
extern bool gbFastTime;
uint32
GameCheatSwitches(void)
{
	return (gbFastTime ? 1 : 0) | (CVehicle::bWheelsOnlyCheat ? 2 : 0) | (CVehicle::bAllDodosCheat ? 4 : 0) | (CVehicle::bCheat3 ? 8 : 0)
		| (CPed::bNastyLimbsCheat ? 16 : 0);
}
void
GameSetCheatSwitches(uint32 b)
{
	gbFastTime = (b & 1) != 0;
	CVehicle::bWheelsOnlyCheat = (b & 2) != 0;
	CVehicle::bAllDodosCheat = (b & 4) != 0;
	CVehicle::bCheat3 = (b & 8) != 0;
	CPed::bNastyLimbsCheat = (b & 16) != 0;
}

// a script moved the host beside the guest, who is in an interior while the host is not: the host takes that area. The Shootist's
// range is reached by the Ammu-Nation's door (main.scm INTERIO: SET_AREA_VISIBLE 10); the guest goes through it, the stand-in meets the script's
// check inside, and the script puts the host on the range in area 0: the cutscene and the range would play with no range drawn on either game.
// Not when the script set the host's area itself just before (SET_AREA_VISIBLE, vc/script.cpp): a door's way out sets area 0 and puts the host on
// the street a few metres from a guest still inside a frame later, and the host would take the interior back with it, the lobby drawn round it
// on the pavement
uint32 coopScriptAreaMs;
void
GameScriptMovesHost(const CVector &pos)
{
	CVector g(remote.x, remote.y, remote.z);
	if(coopScriptAreaMs && CTimer::GetTimeInMilliseconds() - coopScriptAreaMs < 1000) return;
	// the range's floor is the main map's: the guest standing by is the sign
	if(remote.area == AREA_MAIN_MAP || remote.area == CGame::currArea || (g - pos).Magnitude() > COOP_RANGE_GUEST_M) return;
	printf("[COOP] script moves the host to %.0f %.0f %.0f, %.0f m from the guest in area %d: the host goes there from %d\n",
		pos.x, pos.y, pos.z, (g - pos).Magnitude(), remote.area, CGame::currArea);
	SetCoopArea(remote.area);
	CStreaming::RemoveBuildingsNotInArea(CGame::currArea);
	CStreaming::LoadScene(pos);
}

// UpdateProxy: true while the avatar rides with its player in something only this game has (III: a train)
bool
GameAvatarRide(void)
{
	return false;
}

// The sit anim of a seat is the engine's own CPed::AddInCarAnims(car, isDriver): cars, low cars, boats and bikes (ANIM_BIKE_RIDE/RIDE_P in
// the bike's own anim group): naming the car anims here would seat a pillion host in the car passenger pose.
void GameSitAnim(CPed *ped, CVehicle *car, bool driver) { ped->AddInCarAnims(car, driver); }
// host: the guest's avatar is warped to the wheel, so PedSetInCarCB's "someone takes the wheel: the passengers get out" never runs and a jacked
// car's passenger would ride on with the guest; the same rule here, the host player riding along excepted
void
GameDriverTaken(CVehicle *v)
{
	for(int i = 0; i < v->m_nNumMaxPassengers; i++){
		CPed *p = v->pPassengers[i];
		if(p && !p->bStayInCarOnJack && !p->bHeldHostageInCar && p->m_leader != proxy && !p->IsPlayer() && !CCoop::IsProxy(p)
			&& p->m_objective != OBJECTIVE_LEAVE_CAR){
			p->SetObjective(OBJECTIVE_LEAVE_CAR, v);
			p->m_leaveCarTimer = CTimer::GetTimeInMilliseconds();
			printf("[COOP] the guest took the wheel of %d: passenger ped %d gets out\n",
				HandleOfVehicle(v), CPools::GetPedPool()->GetIndex(p));
		}
	}
}
void
GameJackPassengers(CVehicle *v, CPed *dragged)
{
	CPlayerPed *player = nil;
	CCopPed *cop = nil;
	v->MakeNonDraggedPedsLeaveVehicle(dragged, proxy, player, cop);
	for(int i = 0; i < v->m_nNumMaxPassengers; i++){
		CPed *p = v->pPassengers[i];
		if(p && p != dragged && p->m_objective == OBJECTIVE_LEAVE_CAR)
			printf("[COOP] the guest jacks %d: passenger ped %d gets out in %d ms%s\n",
				HandleOfVehicle(v), CPools::GetPedPool()->GetIndex(p), (int)(p->m_leaveCarTimer - CTimer::GetTimeInMilliseconds()),
				p->bHeldHostageInCar ? ", held hostage" : "");
	}
}
// a sit anim of this game's own vehicles (bikes)
bool
GameRideAnimOn(CPed *ped)
{
	return RpAnimBlendClumpGetAssociation(ped->GetClump(), ANIM_BIKE_RIDE)
		|| RpAnimBlendClumpGetAssociation(ped->GetClump(), ANIM_BIKE_RIDE_P);
}
// the other side's lean, not the one this copy's step worked out (riders re-seated in it: ReseatBikeRiders)
void
GameSetBikeLean(CVehicle *v, float angle)
{
	if(v->IsBike()) ((CBike*)v)->m_fLeanLRAngle = ((CBike*)v)->m_coopLean = angle;
}

CVehicle*
GameOwnKindVehicle(int model, uint8 createdBy)
{
	if(!CModelInfo::IsBikeModel(model)) return nil;
	CBike *b = new CBike(model, createdBy);
	if(createdBy != MISSION_VEHICLE) b->bIsStanding = true;	// a real one stands on its stand (a mirror stands as the list says)
	return b;
}

// A cutscene object keeps no ped frames, so its head's anim frame is found as the player's is laid out: two of the player's bones'
// frames give their spacing and where they start past the hierarchy's current anim
static bool
HeadFrame(RpHAnimHierarchy *hier, RpHAnimStdInterpFrame *&frame, RwMatrix *&mat)
{
	CoopLinkGame &g = coopLink.game;
	if(!g.headTried){
		CPed *pl = FindPlayerPed();
		RpHAnimHierarchy *ph = pl && pl->m_rwObject ? GetAnimHierarchyFromSkinClump(pl->GetClump()) : nil;
		if(!ph) return false;
		g.headTried = true;
		uint8 *anim = HAnimCurrentAnim(ph);
		int32 ia = RpHAnimIDGetIndex(ph, pl->m_pFrames[PED_MID]->nodeID), ib = RpHAnimIDGetIndex(ph, pl->m_pFrames[PED_HEAD]->nodeID);
		uint8 *fa = (uint8 *)pl->m_pFrames[PED_MID]->hanimFrame, *fb = (uint8 *)pl->m_pFrames[PED_HEAD]->hanimFrame;
		if(anim && ia >= 0 && ib > ia && (fb - fa) % (ib - ia) == 0){
			g.headStep = (int32)((fb - fa)/(ib - ia));
			g.headStart = (int32)(fa - anim - ia*g.headStep);
			g.headNode = pl->m_pFrames[PED_HEAD]->nodeID;
		}
		bool ok = g.headStep >= 0x18 && g.headStep <= 0x40 && g.headStart > 0 && g.headStart < 0x100;
		printf("[COOP] cutscene head frames: %s (step %d, start %d)\n", ok ? "found" : "not found", g.headStep, g.headStart);
		if(!ok) g.headStep = 0;
	}
	int32 i = g.headStep ? RpHAnimIDGetIndex(hier, g.headNode) : -1;
	uint8 *anim = HAnimCurrentAnim(hier);
	RwMatrix *mats = RpHAnimHierarchyGetMatrixArray(hier);
	if(i < 0 || !anim || !mats) return false;
	frame = (RpHAnimStdInterpFrame *)(anim + g.headStart + i*g.headStep);
	mat = &mats[i];
	return true;
}

bool
GameTurnHead(CEntity *e, float deg)
{
	CoopLinkGame &g = coopLink.game;
	RpClump *clump = e->m_rwObject && RwObjectGetType(e->m_rwObject) == rpCLUMP ? (RpClump*)e->m_rwObject : nil;
	RpHAnimHierarchy *hier = clump ? GetAnimHierarchyFromSkinClump(clump) : nil;
	RpHAnimStdInterpFrame *frame;
	RwMatrix *m;
	if(!hier || !HeadFrame(hier, frame, m)) return false;
	if(frame == g.headWas && !memcmp(&frame->q, g.headPut, sizeof(RtQuat))) memcpy(&frame->q, g.headUnder, sizeof(RtQuat));	// the anim skipped it
	memcpy(g.headUnder, &frame->q, sizeof(RtQuat));
	CVector r(m->right.x, m->right.y, m->right.z), u(m->up.x, m->up.y, m->up.z), f(m->at.x, m->at.y, m->at.z);
	CVector l(r.z/r.Magnitude(), u.z/u.Magnitude(), f.z/f.Magnitude());	// the world's up in the bone's frame (the object turns about z only)
	if(l.Magnitude() < 0.5f) return true;
	l.Normalise();
	RwV3d ax = { l.x, l.y, l.z };
	RtQuatRotate(&frame->q, &ax, deg, rwCOMBINEPRECONCAT);
	memcpy(g.headPut, &frame->q, sizeof(RtQuat));
	g.headWas = frame;
	return true;
}
void
GameNeedCollision(const CVector &at)
{
	// a scene with streaming off (The Party's yacht) starts with all collision let go and none loaded: the yacht's deck has a slot only
	// CColStore::LoadCollision asks for. The player's ground stays, the scene's is its second position (as LoadColHook, hooks.cpp)
	bool &off = *(bool *)ADDR_CStreaming_ms_disableStreaming, &second = *(bool *)ADDR_CColStore_LoadCollision_second;
	CVector2D &secondAt = *(CVector2D *)ADDR_CColStore_LoadCollision_secondAt;
	float &margin = *(float *)ADDR_CColStore_LoadCollision_margin;
	bool wasOff = off, wasSecond = second;
	CVector2D wasAt = secondAt, player = FindPlayerCoors();
	off = false;
	second = true;
	secondAt = CVector2D(at.x, at.y);
	margin = 0.0f;
	exe::ColStoreLoadCollision(player);
	margin = -119.0f;
	CStreaming::LoadAllRequestedModels(false);
	off = wasOff;
	second = wasSecond;
	secondAt = wasAt;
}
// the cutscene models' faces have bones of their own (tags from 5001); a street ped's has none
bool
GameJaw(CEntity *e, CVector axes[2])
{
	enum { BONE_HEAD = 5, BONE_JAW = 5018 };
	RpClump *clump = e->m_rwObject && RwObjectGetType(e->m_rwObject) == rpCLUMP ? (RpClump*)e->m_rwObject : nil;
	RpHAnimHierarchy *hier = clump ? GetAnimHierarchyFromSkinClump(clump) : nil;
	if(!hier) return false;
	int32 head = RpHAnimIDGetIndex(hier, BONE_HEAD), jaw = RpHAnimIDGetIndex(hier, BONE_JAW);
	if(head < 0 || jaw < 0) return false;
	e->UpdateRpHAnim();	// off the screen too
	RwMatrix *mats = RpHAnimHierarchyGetMatrixArray(hier);
	if(!mats) return false;
	const RwMatrix &h = mats[head], &j = mats[jaw];
	auto inHead = [&](const RwV3d &v){
		return CVector(v.x*h.right.x + v.y*h.right.y + v.z*h.right.z, v.x*h.up.x + v.y*h.up.y + v.z*h.up.z,
			v.x*h.at.x + v.y*h.at.y + v.z*h.at.z);
	};
	axes[0] = inHead(j.right);
	axes[1] = inHead(j.up);
	return true;
}

static bool IsRcModel(int m){ return m == MI_RCGOBLIN || m == MI_RCRAIDER || m == MI_RCBARON; }
// the two players' RC toys fly through each other (the guest's pushed the host's chopper about)
bool
GameSkipContact(CEntity *a, CEntity *b)
{
	return a->IsVehicle() && b->IsVehicle() && IsRcModel(a->GetModelIndex()) && IsRcModel(b->GetModelIndex());
}
bool GameCutHeroLeads(void) { return true; }	// Tommy leads (the scene's voice is his)
// Tommy's outfits: the plain one, the shops' play1..play12 and the cutscene doubles csplay*
bool
GameIsHeroOutfit(const char *name)
{
	if(!name || !name[0]) return false;
	if(!CGeneral::faststricmp(name, "player") || !_strnicmp(name, "csplay", 6)) return true;
	if(_strnicmp(name, "play", 4) || !name[4]) return false;
	for(const char *c = name + 4; *c; c++) if(*c < '0' || *c > '9') return false;
	return true;
}
// A cutscene actor is skinned: its bones' matrices, brought up to its matrix after the world step (the root bone carries the scene's
// turn, the object keeps the start's). Matrices kept in the frame's space (a hierarchy built so) are put into the world by the object's
bool
GameBodyPose(CEntity *e, CoopBodyPose *p)
{
	RpClump *clump = e->m_rwObject && RwObjectGetType(e->m_rwObject) == rpCLUMP ? (RpClump*)e->m_rwObject : nil;
	RpHAnimHierarchy *hier = clump ? GetAnimHierarchyFromSkinClump(clump) : nil;
	if(!hier) return false;
	e->GetMatrix().UpdateRW();
	e->UpdateRwFrame();
	e->UpdateRpHAnim();
	RwMatrix *mats = RpHAnimHierarchyGetMatrixArray(hier);
	int n = HAnimNumNodes(hier);
	if(!mats || n < 2 || n > 128) return false;
	CMatrix &m = e->GetMatrix();
	// the bones in the clump's space, or (some builds) already in the world's
	bool local = (CVector(mats[0].pos.x, mats[0].pos.y, mats[0].pos.z) - m.GetPosition()).Magnitude() > 30.0f;
	auto place = [&](const RwV3d &v){
		CVector c(v.x, v.y, v.z);
		return local ? m*c : c;
	};
	auto turn = [&](const RwV3d &v){
		CVector c(v.x, v.y, v.z);
		return local ? Multiply3x3(m, c) : c;
	};
	p->pos = place(mats[0].pos);
	p->right = turn(mats[0].right);
	p->up = turn(mats[0].up);
	p->fwd = turn(mats[0].at);
	p->feetZ = p->topZ = p->pos.z;
	for(int i = 1; i < n; i++){
		float z = place(mats[i].pos).z;
		p->feetZ = Min(p->feetZ, z);
		p->topZ = Max(p->topZ, z);
	}
	return true;
}
void GameAddTrace(CVector src, CVector dst) { CBulletTraces::AddTrace(&src, &dst, WEAPONTYPE_UZI, nil); }

// The other player flies a Hunter or a Sea Sparrow and fires: this game's copy shows the rounds (a trace from the muzzle CAutomobile::ProcessControl
// uses, a shell, the sound). Visual only: the hits are that player's (its hit events, or the host's own damage).
void
GameReplayVehGun(CVehicle *v, int n)
{
	if(v->GetModelIndex() != MI_HUNTER && v->GetModelIndex() != MI_SEASPAR) return;
	CVector src = v->GetMatrix() * (v->GetModelIndex() == MI_HUNTER ? vecHunterGunPos : vecSeaSparrowGunPos);
	CVector dst = src + v->GetForward()*80.0f;
	CBulletTraces::AddTrace(&src, &dst, v->GetModelIndex() == MI_HUNTER ? WEAPONTYPE_HELICANNON : WEAPONTYPE_M4, v);
	CWeapon gun(WEAPONTYPE_M4, 1);
	gun.AddGunshell(v, src, CVector2D(0.0f, 0.1f), 0.025f);
	DMAudio.PlayOneShot(v->m_audioEntityId, SOUND_WEAPON_SHOT_FIRED, 0.0f);
	static uint32 said;
	if(CoopEvery(said, 1000)){
		printf("[COOP] the other player's gunship fired %d round(s): shown on vehicle %d\n", n, HandleOfVehicle(v));
	}
}

// Guest: the host's Hunter fired a rocket pair. Real projectiles from the copy's pylons; CExplosion::AddExplosion ends them without a blast
// (CCoop::HostGunship), the host's blast arriving as its event.
void
GameReplayVehRockets(CVehicle *v, int n)
{
	if(v->GetModelIndex() != MI_HUNTER) return;
	CWeapon gun(WEAPONTYPE_ROCKETLAUNCHER, 100);
	for(int side = -1; side <= 1; side += 2){
		CVector source = vecHunterRocketPos;
		source.x *= side;
		source = v->GetMatrix()*source;
		gun.FireProjectile(v, &source, 0.0f);
	}
	DMAudio.PlayOneShot(v->m_audioEntityId, SOUND_WEAPON_SHOT_FIRED, 0.0f);
}

void
CoopTracePedState(CPed *ped, int newState, void *caller)
{
	if(!CCoop::IsProxy(ped)) return;
	static int lastNew = -1;
	static uintptr lastCaller;
	if(lastNew == newState && lastCaller == (uintptr)caller) return;	// once per change
	lastNew = newState;
	lastCaller = (uintptr)caller;
	printf("[COOP] avatar seated in %s %d (model %d) put into state %d from %d, caller +0x%lx (addr2line -f -e <binary>) at wall %u\n",
		ped->m_pMyVehicle && ped->m_pMyVehicle->IsBike() ? "bike" : "car",
		ped->m_pMyVehicle ? CPools::GetVehiclePool()->GetIndex(ped->m_pMyVehicle) : -1,
		ped->m_pMyVehicle ? ped->m_pMyVehicle->GetModelIndex() : -1, newState, (int)ped->m_nPedState,
		(unsigned long)((uintptr)caller - CoopCodeBase()), (unsigned)NowMs());
}

// An asset's revenue (PICKUP_ASSET_REVENUE) is the host's: it accrues there and its copy on the guest shows the host's amount (no
// rate of its own). Whoever collects pays the shared wallet through its own game, and the other game's copy is emptied (EV_TAKEN).
// IS_PLAYER_TARGETTING_CHAR (a store's clerk held up): the script's own test is the host's camera and crosshair within 10 m. The guest's
// is its aim as it sends it: a gun raised, within 10 m, a clear line, its facing within 15 degrees of the ped (the free aim's crosshair
// sits off the player's facing, so no tighter), held as long as the host must hold its own.
bool
GameGuestTargets(CPed *ped)
{
	if(!isHost || coopState != COOP_LINKED || !haveRemote || !ped) return false;
	host.game.robAim = Max(0, host.game.robAim - 1);
	if(!(remote.act & COOP_ACT_AIM) || remote.vehModel >= 0 || remote.guestDead) return false;
	if(remote.weapon <= WEAPONTYPE_UNARMED || remote.weapon >= WEAPONTYPE_TOTALWEAPONS
		|| CWeaponInfo::GetWeaponInfo((eWeaponType)remote.weapon)->m_eWeaponFire == WEAPON_FIRE_MELEE)
		return false;
	CVector from(remote.pedPos[0], remote.pedPos[1], remote.pedPos[2] + 0.6f), to = ped->GetPosition() + CVector(0.0f, 0.0f, 0.4f);
	if((to - from).Magnitude() > COOP_HOLDUP_M) return false;
	float d = CGeneral::GetRadianAngleBetweenPoints(to.x, to.y, from.x, from.y) - remote.aimYaw;
	while(d > PI) d -= TWOPI;
	while(d < -PI) d += TWOPI;
	if(Abs(d) > DEGTORAD(15.0f)) return false;
	CColPoint point;
	CEntity *hit;
	if(CWorld::ProcessLineOfSight(from, to, point, hit, true, true, true, true, true, false) && hit != ped && hit != proxy) return false;
	host.game.robAim += 2;
	if(host.game.robAim <= 20) return false;
	// always on, once per hold
	if(host.game.robAim < 23)
		printf("[COOP] the guest holds its gun on ped %d (model %d): the script's targetting check is true\n",
			CPools::GetPedRef(ped), ped->GetModelIndex());
	host.game.robAim = 24;
	return true;
}

// The guest's tear gas on the host: its canister is a copy without a projectile of its own (ApplyProjectiles), so the smoke and the
// choking CProjectileInfo::Update gives a real one are made here, the choking as the guest's (its stand-in is the reason).
void
GameProjGhost(int type, const CVector &pos)
{
	if(type != WEAPONTYPE_TEARGAS) return;
	CParticle::AddParticle(PARTICLE_TEARGAS, pos, CVector(0.2f, 0.0f, 0.0f), 0, 0.0f, 0, 0, 0, 0);
	CParticle::AddParticle(PARTICLE_TEARGAS, pos, CVector(-0.2f, 0.0f, 0.0f), 0, 0.0f, 0, 0, 0, 0);
	if(CTimer::GetTimeInMilliseconds() & 0x200) CWorld::SetPedsChoking(pos.x, pos.y, pos.z, 6.0f, host.sensor);
}

void
GameBikeWheels(CVehicle *v, uint8 *wheels, bool apply)
{
	if(!v->IsBike()) return;
	CBike *b = (CBike*)v;
	if(apply){
		// a tyre from the other side, kept inside the engine's states (0 ok, 1 burst, 2 missing)
		b->m_wheelStatus[0] = wheels[0] > 2 ? 2 : wheels[0];
		b->m_wheelStatus[1] = wheels[1] > 2 ? 2 : wheels[1];
	}
	else{
		wheels[0] = b->m_wheelStatus[0];
		wheels[1] = b->m_wheelStatus[1];
		wheels[2] = wheels[3] = 0;
	}
}

// Guest: a mirror heli the host's script sent crashing down (bHeliDestroyed). Its fall and its blast are the host's; the flag makes
// CAutomobile::ProcessControl trail the grey smoke behind the mirror (it skips the forces and the explosion for a mirror).
void
GameHeliSmokes(CVehicle *v, bool on)
{
	if(!v->IsCar() || ((CAutomobile*)v)->bHeliDestroyed == on) return;
	((CAutomobile*)v)->bHeliDestroyed = on;
	printf("[COOP] mirror heli %d comes crashing down %d\n", CPools::GetVehiclePool()->GetIndex(v), on);
}

// NpcVeh.vflags 128 on the guest: a Kaufman cab with it is the shortcut taxi the host made for this player, any other car a heli coming down
void GameGuestTaxiMirror(CVehicle *v, bool on);
void
GameVehBitApply(CVehicle *v, bool on)
{
	if(v->GetModelIndex() == MI_KAUFMAN) GameGuestTaxiMirror(v, on);
	else GameHeliSmokes(v, on);
}
// host: the guest is dead or under arrest (its taxi is made when that ends)
bool
GameGuestOutOfPlayNow(void)
{
	return isHost && haveRemote
		&& (remote.guestDead || remote.pedState == PED_ARRESTED || remote.pedState == PED_DIE || remote.pedState == PED_DEAD);
}
CVector GameGuestCoors(void) { return CVector(remote.x, remote.y, remote.z); }
// the point a boat is measured from, handed back to CBoat::ProcessControl (GameBoatBurnFrom, GameBoatParkFrom)
static CVector boatFrom;
// host: CBoat::ProcessControl burns a boat under 250 health and blows it up only within 200 m (x and y) of the camera; linked, the guest's
// camera counts too (the guest's RC plane bombed a boat 290 m from the host: health 0, never blown up, the mission never passed). The point
// the boat is measured from: the nearer camera
const CVector *
GameBoatBurnFrom(CVehicle *boat)
{
	CVector &g = boatFrom;
	static uint32 said;
	const CVector *c = &TheCamera.GetPosition();
	if(!CCoop::IsHostLinked() || !haveRemote) return c;
	g = WireVec(remote.cam);
	const CVector &p = boat->GetPosition();
	float dc = Max(Abs(c->x - p.x), Abs(c->y - p.y)), dg = Max(Abs(g.x - p.x), Abs(g.y - p.y));
	for(int i = 0; i < CoopMultiCount(); i++){
		CoopPlace o;
		if(i == CoopMultiCur() || !CoopMultiPlace(i, o) || !o.hasCam) continue;
		CVector at = o.cam.GetPosition();
		float d = Max(Abs(at.x - p.x), Abs(at.y - p.y));
		if(d >= dg) continue;
		dg = d;
		g = at;
	}
	if(dg >= dc) return c;
	if(dc >= 200.0f && dg < 200.0f && CoopEvery(said, 2000))
		printf("[COOP] boat %d (health %.0f) burns by the guest's camera, %.0f m off (mine %.0f m)\n", CPools::GetVehicleRef(boat),
			boat->m_fHealth, dg, dc);
	return &g;
}
// host: CBoat::ProcessControl stops an abandoned boat over 150 m from the player's centre of the world (its RC toy, else the player) and skips
// the rest, its fire and sinking too; linked, the guest's centre counts as well (the guest's RC plane bombed the jetmax 290 m from the host:
// health 0, held still, never blown up). The point the boat is measured from: the nearer centre (mine is the exe's own, given)
const CVector *
GameBoatParkFrom(CVehicle *boat, const CVector *mine)
{
	CVector &g = boatFrom;
	static uint32 said;
	if(!CCoop::IsHostLinked() || !haveRemote) return mine;
	CVehicle *rc = host.game.rcRef ? CPools::GetVehicle(host.game.rcRef) : nil;
	g = rc && rc->GetStatus() != STATUS_WRECKED ? rc->GetPosition() : GameGuestCoors();
	const CVector &p = boat->GetPosition();
	float dm = (*mine - p).Magnitude(), dg = (g - p).Magnitude();
	for(int i = 0; i < CoopMultiCount(); i++){
		CoopPlace o;
		if(i == CoopMultiCur() || !CoopMultiPlace(i, o)) continue;
		CVehicle *orc = CoopRcOf(i);
		CVector at = orc && orc->GetStatus() != STATUS_WRECKED ? orc->GetPosition() : o.at;
		float d = (at - p).Magnitude();
		if(d >= dg) continue;
		dg = d;
		g = at;
		rc = orc;
	}
	if(dg >= dm) return mine;
	if(dm > 150.0f && dg <= 150.0f && CoopEvery(said, 2000))
		printf("[COOP] abandoned boat %d (health %.0f) kept going by the guest's %s, %.0f m off (mine %.0f m)\n", CPools::GetVehicleRef(boat),
			boat->m_fHealth, rc ? "RC toy" : "player", dg, dm);
	return &g;
}
// host: the car the guest's avatar sits in (the ASI's ped removal measures by its speed)
CVehicle *
GameGuestCurVeh(void)
{
	return isHost ? GuestCar() : nil;
}
// guest: its screen's fade is its own for that long (the taxi ride's)
void
GameGuestOwnFade(int ms)
{
	guest.link.ownFadeUntil = NowMs() + ms;
}

void
GameMeleeCar(CVehicle *v, CPed *by, int weapon, float impulse, int piece, const CVector &, const CVector &)
{
	if(!v->IsCar()) return;	// as CWeapon::FireMelee: cars only
	if(by && v->bIsLawEnforcer) ((CPlayerPed *)by)->SetWantedLevelNoDrop(1);
	// the last thing it crashed into would change the blow (CAutomobile::VehicleDamage reads it as this one's cause)
	CEntity *hitBy = v->m_pDamageEntity;
	v->m_pDamageEntity = nil;
	float was = v->m_fHealth;
	AsiCarDamage(v, impulse, piece);
	v->m_pDamageEntity = hitBy;
	if(by && v->m_fHealth < was){	// what the scripts ask: by which weapon, and whose
		AsiVehDamageWeapon(v) = weapon;
		AsiVehDamagedBy(v) = by;
		by->RegisterReference(&AsiVehDamagedBy(v));
	}
}
void
GameBurstTyre(CVehicle *v, int wheel)
{
	if(v->IsBike() && wheel > 1) wheel -= 2;
	v->BurstTyre(wheel, true);
}
float GameMaxArmour(void) { return CWorld::Players[CWorld::PlayerInFocus].m_nMaxArmour; }
// a weapon's HUD icon, as CHud::Draw finds it (0x5584E3): the texture named as its model in the model's own dictionary; bare hands: the HUD's fist
static void *
WeaponIconTexture(int weapon)
{
	int model = CWeaponInfo::GetWeaponInfo((eWeaponType)weapon)->m_nModelId;
	if(model <= 0) return *(void **)ADDR_CHud_Sprites;	// CHud::Sprites[0]
	CBaseModelInfo *mi = AsiModelInfo(model);
	int slot = mi ? ModelTxdSlot(mi) : -1;
	TxdDef *def = slot >= 0 ? CTxdStore::ms_pTxdPool->GetSlot(slot) : nil;
	void *dict = def ? TxdDictionary(def) : nil;	// nil while the model is not loaded
	if(!dict) return nil;
	return exe::TexDictionaryFindNamedTextureFn()(dict, mi->m_name);
}

bool
GameDrawWeaponIcon(int weapon, const CRect &to, uint8 alpha)
{
	void *texture = weapon >= 0 && weapon <= WEAPONTYPE_CAMERA ? WeaponIconTexture(weapon) : nil;	// a CSprite2d is this one pointer
	if(!texture) return false;
	CRGBA white(255, 255, 255, alpha);
	CRect upright(to.left, to.top, to.right, to.bottom);	// the sprite's upper edge goes to the rect's top, which holds the larger y in ours
	exe::SpriteDraw(&texture, upright, white);
	return true;
}

void GameFontNoShadow(void) { exe::FontSetDropShadowPosition(0); }
bool
GameWorldToScreen(const CVector &at, float &x, float &y)
{
	RwV3d in = { at.x, at.y, at.z }, out;
	float w, h;
	// CSprite::CalcScreenCoors; false: no test against the far plane
	if(!exe::SpriteCalcScreenCoorsHooked(in, &out, &w, &h, false) || out.z <= 0.0f)
		return false;
	x = out.x;
	y = out.y;
	return true;
}

void
GameFixBike(CVehicle *v)
{
	((CBike*)v)->Fix();
}
void
GameCarFlag(CVehicle *v, int flag, int value)
{
	bool on = value != 0;
	// ANCHOR_BOAT
	if(flag == 9){
		if(v->IsBoat()) ((CBoat*)v)->m_bIsAnchored = on;
		printf("[COOP] script anchors my boat: %d (a boat %d)\n", (int)on, (int)v->IsBoat());
	}
	else if(flag == 10){	// SET_CAR_FORWARD_SPEED
		v->SetMoveSpeed(v->GetForward() * (value/100.0f / GAME_SPEED_TO_CARAI_SPEED));
		if(v->IsRealHeli() && v->IsCar()) ((CAutomobile*)v)->m_aWheelSpeed[1] = 0.22f;
	}
	if(flag == 11) v->bHeliMinimumTilt = on;	// SET_HELI_STABILISER
	// DISARM_CAR_BOMB
	else if(flag == 12){
		v->m_bombType = CARBOMB_NONE;
		v->m_pBombRigger = nil;
	}
	// FREEZE_CAR_POSITION_AND_DONT_LOAD_COLLISION (the copy's collision is the guest's own streaming)
	else if(flag == 13){
		v->bIsFrozen = on;
		v->bInfiniteMass = on;
	}
	if(flag == 6) v->bTyresDontBurst = on;
	else if(flag == 7) v->bIsFrozen = on;	// FREEZE_CAR_POSITION
	else if(flag == 8){	// SET_CAR_HEAVY
		v->bIsHeavy = on;
		v->m_fMass = (on ? 3.0f : 1.0f) * v->pHandling->fMass;
		v->m_fTurnMass = (on ? 5.0f : 1.0f) * v->pHandling->fTurnMass;
	}
	printf("[COOP] script car flag %d value %d for the car the guest drives\n", flag, value);
}

uint32
GamePickupExtra(const CPickup &p)
{
	return p.m_eType == PICKUP_ASSET_REVENUE ? (uint32)Max(p.m_fRevenue, 0.0f) : 0;
}

void
GamePickupApply(CPickup &p, uint32 extra)
{
	if(p.m_eType != PICKUP_ASSET_REVENUE) return;
	p.m_nMoneySpeed = 0;	// the host's clock fills it
	if(coopAudit && (int)p.m_fRevenue != (int)extra)
		printf("[COOP] asset revenue here %d -> %u from the host\n", (int)p.m_fRevenue, (unsigned)extra);
	// a list from before the host heard of my take
	if(guest.game.assetTookAt && (int32)(NowMs() - guest.game.assetTookAt) < 2000 && extra > p.m_fRevenue) return;
	p.m_fRevenue = extra;
}

bool
GamePickupEmptied(CPickup &p)
{
	if(p.m_eType != PICKUP_ASSET_REVENUE) return false;
	p.m_fRevenue = 0.0f;
	return true;
}

void
GameAssetCollected(CPickup *p)
{
	if(coopState != COOP_LINKED) return;
	if(!isHost) guest.game.assetTookAt = NowMs() | 1;
	// always on
	printf("[COOP] asset revenue %.0f collected here at %.0f %.0f %.0f\n", p->m_fRevenue, p->m_vecPos.x, p->m_vecPos.y, p->m_vecPos.z);
	CCoop::PickupTaken(p->m_eModelIndex, p->m_vecPos);
}

void
GameGarageBox(const CGarage &g, float *box)
{
	box[0] = g.m_fInfX;
	box[1] = g.m_fSupX;
	box[2] = g.m_fInfY;
	box[3] = g.m_fSupY;
	box[4] = g.m_fInfZ;
	box[5] = g.m_fSupZ;
}

#include "PCSave.h"
const char *CCoop::missionKeys[] = {
	"LAW_1",
		"LAW_2", "LAW_3", "LAW_4", "COL_1", "COL_2", "COL_3", "COL_4", "COL_5", "COK_1", "COK_2", "COK_3", "COK_4", "ASS_1", "KENT_1",
		"TEX_1",
	"TEX_3",
		"TEX_2", "BANK_1", "BANK_2", "BANK_3", "BANK_4", "PHIL_1", "PHIL_2", "PORN_1", "PORN_2", "PORN_3", "PORN_4", "BUD_1", "BUD_2",
		"BUD_3",
	"CNT_1",
		"CNT_2", "BUYPRO1", "CARBUY1", "BUYPRO2", "ICECUT", "TAXCUT", "BUYPRO3", "BOATBY", "BUYPRO4", "BUYPRO5", "LNKVBUY", "HYCOBUY",
		"OCHEBUY",
	"WASHBUY",
		"VCPTBUY", "SKUMBUY", "CAP_1", "FIN_1", "BIKE_1", "BIKE_2", "BIKE_3", "CUB_1", "CUB_2", "CUB_3", "CUB_4", "HAT_1", "HAT_2", "HAT_3",
	"ROCK_1",
		"ROCK_2", "ROCK_3", "RANGE", "JOB_1", "JOB_2", "JOB_3", "JOB_4", "JOB_5", "TAXI_1", "TAXI_2", "TAXI_3", "TAXI", "AMBULAN",
		"FIRETRU",
	"COPCAR",
		"OVALRNG", "MM", "KICKST", "RACE", "CREAM", "HELI1SC", "HELI2SC", "HELI3SC", "HELI4SC", "BMX_1", "BMX_2", "T4X4_1", "CARPRK1",
		"PIZZA",
	"RCHELI", "RCRACE1", "RCPLNE1", "COKERUN" };
int CCoop::numMissionKeys = ARRAY_SIZE(CCoop::missionKeys);

// Mission script `index` of main.scm is a story mission: a contact's (with its payphone strands: the assassinations), started by both players
// together (CCoop::MissionStartTogether). The rest start apart: the intro, the property sales and their cutscenes (36-50), the shooting range
// (66), the vehicle side jobs, the stadium, races, odd jobs and RC toys (75-96).
bool
GameStoryMission(int index)
{
	if(!GameScriptKnown()) return false;
	static const uint8 story[][2] = {
		{ 2, 2 },	// HOTEL: An Old Friend
		{ 3, 6 },	// LAWYER1-4: Ken Rosenberg
		{ 7, 11 },	// GENERL1, COL2, GENERL3, COL_4, COL_5: Colonel Cortez
		{ 12, 16 },	// BARON1-5: Ricardo Diaz
		{ 17, 17 },	// KENT1: Death Row
		{ 18, 20 },	// SERG1, SERG3, SERG2: Avery Carrington
		{ 21, 24 },	// BANKJO1-4: The Job (Malibu)
		{ 25, 26 },	// PHIL1-2: Phil Cassidy
		{ 27, 30 },	// PORNO1-4: the film studio
		{ 31, 33 },	// PROTEC1-3: the protection racket
		{ 34, 35 },	// COUNT1-2: the print works
		{ 51, 52 },	// CAP_1: Cap the Collector, FIN_1: Keep Your Friends Close
		{ 53, 55 },	// BIKE1-3: Mitch Baker
		{ 56, 59 },	// CUBAN1-4: Umberto Robina
		{ 60, 62 },	// HAIT1-3: Auntie Poulet
		{ 63, 65 },	// ROCKB1-3: Love Fist
		{ 67, 71 },	// ASSIN1-5: the payphone contracts
		{ 72, 74 },	// TAXWAR1-3: Kaufman Cabs
	};
	for(int i = 0; i < (int)ARRAY_SIZE(story); i++)
		if(index >= story[i][0] && index <= story[i][1]) return true;
	return false;
}

bool
GameSaveSlot(int slot)
{
	// VC: 0 is success (III returned true), 2 a failed write, false (0 too) when the file cannot be created: nErrorCode tells
	bool ok = PcSaveHelper.SaveSlot(slot) == 0;
	return ok && PcSaveHelper.nErrorCode == SAVESTATUS_SUCCESSFUL;
}

// VC garages are parallelograms: three corners and two heights (CGarages::AddOne). On the wire: the first corner (x, y), the second
// (x, y), the third as its signed distance along the first side's left normal (box[4]) and, in box[5]'s four bytes, the floor z in
// 1/32 m and the third corner's slide along the first side in 1/64 m (three of the script's garages are skewed, up to 16 m:
// test step garagewire); the height in quarter metres in the pad byte. The axis-aligned extents alone made a rotated garage its bounding box.
void
GameGarageWire(const CGarage &g, float *box, uint8 *pad)
{
	CVector2D d2 = g.m_vDir2*g.m_fDir2Len;
	// (coop_rules.cpp)
	CoopGarageWire(g.m_vecCorner1.x, g.m_vecCorner1.y, g.m_vDir1.x, g.m_vDir1.y, g.m_fDir1Len, d2.x, d2.y, g.m_fInfZ, g.m_fSupZ, box, pad);
}

void
GameAddGarage(const float *box, int pad, int type, int target)
{
	float c[8];
	if(!CoopGarageUnwire(box, pad, c)) return;	// off the wire
	CGarages::AddOne(c[0], c[1], c[2], c[3], c[4], c[5], c[6], c[7], type, target);
}

// The door script (SHIT) switches an interior's ped paths on as the player walks in and off as it walks out, so on the host they
// are on only while the host is inside: the pass around a guest inside would find no path to make a ped on and the guest's mall
// would stay empty. The pass switches the paths of the area it runs in on, and back off when it leaves it.
// The boxes are the script's (main.scm 120011-132452), but the bank's on box is its wider off box: the script's on box (x -918.5..-898)
// holds no ped path the pass could use, and a guest alone in the bank met nobody (vc_pop_in_bank_guest: 0, one player alone there 5).
static const struct { uint8 area; float on[6], off[6]; } interiorPedRoads[] = {
	{ AREA_POLICE_STATION, { 354.9f, -483.1f, 21.0f, 406.0f, -490.0f, 0.0f }, { 354.9f, -483.1f, 21.0f, 406.0f, -490.0f, 0.0f } },
	{ AREA_POLICE_STATION, { 376.66f, -453.85f, -10.0f, 328.91f, -504.02f, 30.0f },
		{ 376.66f, -453.85f, -10.0f, 328.91f, -504.02f, 30.0f } },
	{ AREA_MALIBU_CLUB, { 468.0f, -77.0f, 0.0f, 490.0f, -54.0f, 30.0f }, { 468.0f, -77.0f, 0.0f, 490.0f, -54.0f, 30.0f } },
	{ AREA_MALL, { 474.0f, 1250.0f, 17.0f, 356.0f, 1003.0f, 32.0f }, { 474.0f, 1250.0f, 17.0f, 356.0f, 1003.0f, 32.0f } },
	{ AREA_MANSION, { -414.0f, -597.0f, 12.0f, -332.0f, -555.0f, 30.0f }, { -414.0f, -597.0f, 12.0f, -332.0f, -555.0f, 30.0f } },
	{ AREA_BANK, { -956.0f, -355.0f, 5.0f, -898.0f, -328.0f, 25.0f }, { -956.0f, -355.0f, 5.0f, -898.0f, -328.0f, 25.0f } },
};

static void
SwitchInteriorPedRoads(uint8 area, bool on)
{
	for(const auto &r : interiorPedRoads){
		if(r.area != area) continue;
		const float *b = on ? r.on : r.off;
		ThePaths.SwitchPedRoadsOffInArea(Min(b[0], b[3]), Max(b[0], b[3]), Min(b[1], b[4]), Max(b[1], b[4]), Min(b[2], b[5]),
			Max(b[2], b[5]), !on);
	}
	// and the station's zone is all police while the player is inside (main.scm 119941, 120404: SET_ZONE_PED_INFO "STREET2", the
	if(area == AREA_POLICE_STATION){
		// last number 1000 inside, 20 by day and 10 by night outside): a guest alone in there met the street's people, 2 or 3 cops among 30
		char label[8] = "STREET2";
		for(int16 z = CTheZones::FindZoneByLabelAndReturnIndex(label,
			ZONE_INFO); z >= 0; z = CTheZones::FindNextZoneByLabelAndReturnIndex(label, ZONE_INFO)){
			CTheZones::SetZonePedInfo(z, 1, 14, 0, 0, 0, 0, 0, 0, 0, 0, 0, on ? 1000 : 20);
			CTheZones::SetZonePedInfo(z, 0, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, on ? 1000 : 10);
		}
	}
}

// A ped is made in the area the game shows then (CPed::CPed: the host's, or the guest's during the pass around it). It stays that interior's
// while it is inside one of the interior's ped-path boxes; anywhere else it is everyone's (area 0: a mission's ped, a cop that ran out after a
// player, anyone made in an interior without paths). Host, every frame before the lists go out.
static void
TagPedAreas(void)
{
	if(!isHost) return;
	for(int i = CPools::GetPedPool()->GetSize()-1; i >= 0; i--){
		CPed *p = CPools::GetPedPool()->GetSlot(i);
		if(!p || p->IsPlayer() || p == proxy || p->m_area == AREA_MAIN_MAP) continue;
		bool in = false;
		if(!p->bInVehicle){
			CVector q = p->GetPosition();
			for(const auto &r : interiorPedRoads){
				if(r.area != p->m_area) continue;
				const float *b = r.off;
				in |= q.x > Min(b[0], b[3]) - 2.0f && q.x < Max(b[0], b[3]) + 2.0f && q.y > Min(b[1], b[4]) - 2.0f
					&& q.y < Max(b[1], b[4]) + 2.0f && q.z > Min(b[2], b[5]) - 2.0f && q.z < Max(b[2], b[5]) + 2.0f;
			}
		}
		if(!in) p->m_area = AREA_MAIN_MAP;
	}
}

// A population pass run in an interior with ped paths of its own makes people inside those boxes only, while linked: with one player inside the
// police station and the other on the street outside, the inside pass filled the street with the station's police (its zone is all police then),
// and its count of the people around was full of them before the interior had its own (the mansion: 1-3 inside for a guest alone, 23 for the host)
bool
CoopPedSpotOutsideInterior(const CVector &q)
{
	if(!CCoop::IsLinked() || CGame::currArea == AREA_MAIN_MAP) return false;
	bool boxes = false;
	for(const auto &r : interiorPedRoads){
		if(r.area != CGame::currArea) continue;
		boxes = true;
		const float *b = r.off;
		if(q.x > Min(b[0], b[3]) - 2.0f && q.x < Max(b[0], b[3]) + 2.0f && q.y > Min(b[1], b[4]) - 2.0f && q.y < Max(b[1], b[4]) + 2.0f
		   && q.z > Min(b[2], b[5]) - 2.0f && q.z < Max(b[2], b[5]) + 2.0f) return false;
	}
	return boxes;
}

bool
CoopPedCountsInArea(CPed *p)	// is p one of the people the pass running now (CGame::currArea) counts against its cap
{
	bool boxes = false;
	for(const auto &r : interiorPedRoads) boxes |= r.area == CGame::currArea;
	return CoopPedArea(p) == (boxes ? CGame::currArea : 0);
}

static int
PedShotArea(CPed *p)	// -1: anyone's
{
	if(p == proxy) return remote.area;
	// (swapped: the guest's stand-in, anyone's)
	if(p == CWorld::Players[CWorld::PlayerInFocus].m_pPed && !PlayerSwapped()) return CGame::currArea;
	if(p->IsPlayer()) return -1;
	return CoopPedArea(p) ? CoopPedArea(p) : -1;
}

int coopShotArea = -1;	// the area of whoever fires now (CWeapon::Fire sets it for the length of the shot), -1 no filter

void
CoopShotBegin(CEntity *shooter)
{
	coopShotArea = CCoop::IsLinked() && shooter && shooter->IsPed() ? PedShotArea((CPed*)shooter) : -1;
}

// ---- both players at one side's guns of a vehicle (CoopRideBeside: Phnom Penh '86)
static bool rideTogether[MULTI_MAX];	// per guest: both ride it now, its avatar was put in its place this frame
static int32 hostRideVeh;	// host: the vehicle, its own place on it
static CVector hostRideOff;

void
GameHostRides(CVehicle *v, const CVector &off, int type, float limitDeg)
{
	hostRideVeh = CCoop::IsHostLinked() && CoopRideBeside(type, limitDeg) ? CPools::GetVehicleRef(v) : 0;
	hostRideOff = off;
}

// Both sides, after the avatar is placed: on the vehicle, in its player's place. Drawn in the past as on foot, the guest's avatar hung in the
// air metres behind the host's helicopter, in the line of the host's gun.
static void
AvatarRidesBeside(void)
{
	const float RIDE_NEAR_M = 25.0f;	// its player is aboard, not still on the way there
	int c = CoopMultiCur();
	bool mirrored;
	rideTogether[c] = false;
	CPlayerPed *me = FindPlayerPed();
	if(!CCoop::IsLinked() || !proxy || proxy->bInVehicle || proxy->DyingOrDead() || remote.pedState == COOP_PED_DIE
		|| remote.pedState == COOP_PED_DEAD || !me || !me->m_attachedTo || !me->m_attachedTo->IsVehicle()) return;
	CVehicle *v = (CVehicle*)me->m_attachedTo;
	if(isHost ? !hostRideVeh || CPools::GetVehicle(hostRideVeh) != v : !guest.game.rideBeside) return;
	CVector at = v->GetMatrix() * (isHost ? CoopRideOff(hostRideOff, true, CoopGuestNum(), &mirrored) : guest.game.rideHostOff);
	if((WireVec(remote.pedPos) - at).MagnitudeSqr() > RIDE_NEAR_M*RIDE_NEAR_M) return;
	proxy->SetPosition(at);
	proxy->GetMatrix().UpdateRW();
	proxy->UpdateRwFrame();
	rideTogether[c] = true;
}

// a shot fired in one area does not stop at a ped of another (a player by the mall's wall shot the shoppers inside; the hotel's lobby lies
// on its own street)
bool
CoopShotPasses(CEntity *e)
{
	if(coopShotArea < 0 || !e->IsPed()) return false;
	// (an area is set for the players' shots, not a gunman's) an arm's length apart at one side's guns, neither player shoots the other
	bool any = false;
	for(bool r : rideTogether) any |= r;
	if(any && (e == proxy || CoopMultiIsProxy(e) || e == FindPlayerPed())) return true;
	int a = PedShotArea((CPed*)e);
	return a >= 0 && a != coopShotArea;
}

bool
CoopAreaHides(CEntity *e)	// a ped of an interior this game does not show is not drawn
{
	if(!CCoop::IsLinked() || !e->IsPed() || ((CPed*)e)->IsPlayer()) return false;
	int a = CoopPedArea((CPed*)e);
	return a && a != CGame::currArea;
}

// COOP_AREALOG: once a second, how many peds within 80 m this game does not draw for their interior, and whether a shot of the local player
// at the nearest of them passes it (the line of sight CWeapon::Fire makes, with and without the rule)
static void
AreaLog(void)
{
	static uint32 last;
	if(!TestEnv("COOP_AREALOG") || !CCoop::IsLinked() || !FindPlayerPed() || (last && (int32)(NowMs() - last) < 1000)) return;
	last = NowMs();
	int n = 0, shown = 0, by[COOP_MAX_AREA + 1] = {};
	CPed *nearest = nil;
	float nd = 80.0f*80.0f;
	CVector me = FindPlayerCoors();
	for(int i = CPools::GetPedPool()->GetSize()-1; i >= 0; i--){
		CPed *p = CPools::GetPedPool()->GetSlot(i);
		if(!p || p->IsPlayer() || p == proxy) continue;
		float d = (p->GetPosition() - me).MagnitudeSqr();
		if(d > 80.0f*80.0f) continue;
		if(!CoopAreaHides(p)){
			if(CoopPedArea(p)) shown++;
			continue;
		}
		n++;
		by[CoopPedArea(p)]++;
		if(d < nd && p->bUsesCollision && !p->bInVehicle){
			nd = d;
			nearest = p;
		}
	}
	char areas[160] = "";
	for(int a = 0; a <= COOP_MAX_AREA; a++) if(by[a]) sprintf(areas + strlen(areas), " %d:%d", a, by[a]);
	printf("[COOP] area: %d peds of other interiors not drawn here (by area%s), %d of this interior drawn, I am in area %d\n",
		n, areas, shown, CGame::currArea);
	if(nearest){
		// the last 1.5 m of the shot's line and 1.5 m on: nothing else in between
		CVector to = nearest->GetPosition(), dir = me + CVector(0.0f, 0.0f, 0.5f) - to;
		dir.Normalise();
		CVector from = to + dir*1.5f;
		to = to - dir*1.5f;
		CColPoint cp;
		CEntity *hit = nil, *hit2 = nil;
		// its bones where it stands (a ped not drawn keeps the last drawn frame's, and its hit spheres with them)
		nearest->UpdateRpHAnim();
		CoopShotBegin(FindPlayerPed());
		CWorld::pIgnoreEntity = FindPlayerPed();
		CWorld::ProcessLineOfSight(from, to, cp, hit, false, true, true, false, false, false, false);
		coopShotArea = -1;
		CWorld::ProcessLineOfSight(from, to, cp, hit2, false, true, true, false, false, false, false);
		CWorld::pIgnoreEntity = nil;
		coopShotArea = CGame::currArea;	// a blast of mine: the same test the explosion's ped list makes
		bool spared = CoopShotPasses(nearest);
		coopShotArea = -1;
		printf("[COOP] area: a blast of mine %s ped %d of area %d\n",
			spared ? "spares" : "hurts", CPools::GetPedRef(nearest), CoopPedArea(nearest));
		printf("[COOP] area: a shot at ped %d of area %d from area %d %s (without the rule it %s)\n",
			CPools::GetPedRef(nearest), CoopPedArea(nearest), CGame::currArea, hit == nearest ? "stops at it" : "passes it",
			hit2 == nearest ? "stops at it" : "passes it");
	}
}

// COOP_COPLOG (VC, either side): once a second, the police on foot within 40 m of this player: how many, in pursuit, firing or aiming
static void
CopLog(void)
{
	static uint32 last;
	if(!TestEnv("COOP_COPLOG") || !CCoop::IsLinked() || !FindPlayerPed() || (last && (int32)(NowMs() - last) < 1000)) return;
	last = NowMs();
	int n = 0, pursuit = 0, armed = 0, attack = 0;
	CVector me = FindPlayerCoors();
	for(int i = CPools::GetPedPool()->GetSize()-1; i >= 0; i--){
		CPed *p = CPools::GetPedPool()->GetSlot(i);
		if(!p || p->m_nPedType != PEDTYPE_COP || p->bInVehicle || p->DyingOrDead() || (p->GetPosition() - me).MagnitudeSqr() > 40.0f*40.0f)
			continue;
		n++;
		if(((CCopPed*)p)->m_bIsInPursuit) pursuit++;
		if(p->m_nPedState == PED_ATTACK || p->m_nPedState == PED_AIM_GUN || p->m_nPedState == PED_FIGHT) attack++;
		if(p->m_objective == OBJECTIVE_KILL_CHAR_ON_FOOT || p->m_objective == OBJECTIVE_KILL_CHAR_ANY_MEANS) armed++;
	}
	printf("[COOP] cops: %d on foot within 40 m of me, %d in pursuit, %d sent to kill, %d attacking, my wanted level %d, health %.0f\n",
		n, pursuit, armed, attack, FindPlayerPed()->m_pWanted->GetWantedLevel(), FindPlayerPed()->m_fHealth);
}

void
SetCoopArea(uint8 a)
{
	if(a == CGame::currArea) return;
	SwitchInteriorPedRoads(CGame::currArea, false);
	CGame::currArea = a;
	SwitchInteriorPedRoads(a, true);
}


// cutscene follower shots planned by hand (coop_cutfollow.cpp): none yet
const CoopCutOverride gameCutOverrides[] = {
	{ nil, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f },
};
