// Vice City's part of coop_mirror.cpp: the functions of the game contract (core/shared/coop_contract.h) for it, compiled on its own
#include "coop_internal.h"
#include "coop_multi.h"

// ---------------------------------------------------------------- RC cars (Demolition Man, Bombs Away, the RC races)
// The host's script gives the host's player an RC car (GIVE_REMOTE_CONTROLLED_MODEL_TO_PLAYER). The guest runs no script, so the host makes a second
// one beside it for the guest (event 80 carries its handle), grants it to the guest whatever the ownership rules say, and the guest flies it on its
// own game as the engine does the host's (CRemote::PutPlayerInRemoteCar, STATUS_PLAYER_REMOTE, its own pad): the host's copy is placed from the
// guest's state as any owned car. The script's end of the RC car (TAKE_REMOTE_CONTROLLED_CAR_FROM_PLAYER, BLOW_UP_RC_BUGGY) is event 81 and drops both.
bool
CCoop::IsGuestRc(CVehicle *v)
{
	return isHost && host.game.rcRef && v && CPools::GetVehicleRef(v) == host.game.rcRef;
}

// every guest has an RC car of its own: each one's rcRef and bombCarry, for what looks at them all
static int32 rcOf[MULTI_MAX];
static int bombOf[MULTI_MAX];
static bool bombTimerHalf;	// Demolition Man: the 7-minute timer ($3402) was halved for co-op this run ($3403 0 clears it)

static void
RcNote(void)
{
	rcOf[CoopMultiCur()] = host.game.rcRef;
	bombOf[CoopMultiCur()] = host.game.bombCarry;
}

CVehicle*
CoopRcOf(int c)
{
	return isHost && c >= 0 && c < MULTI_MAX && rcOf[c] ? CPools::GetVehicle(rcOf[c]) : nil;
}

int
CoopRcOwner(CVehicle *v)
{
	for(int i = 0; v && i < MULTI_MAX; i++) if(CoopRcOf(i) == v) return i;
	return -1;
}

// Demolition Man (SERG3) keeps the radar for one carrier: its pick-up (GOSUB 21067) shows coord blips for the targets not yet bombed ($3396..$3399
// != 1, at $3367..$3378; handles $3379..$3382) and hides the bombs' ($3339..$3342), a landing (21232) the reverse. With two carriers (the guest's
// RC, which the script never sees) the radar stays the carrying one while either carries: the target blips kept, the bombs' hidden.
// an object moved by hand: its world sector and drawn frame follow (SetPosition alone left the host drawing the guest's bomb where it lay)
static void
PlaceObject(CObject *o, const CVector &at)
{
	CWorld::Remove(o);
	o->SetPosition(at);
	o->GetMatrix().UpdateRW();
	o->UpdateRwFrame();
	CWorld::Add(o);
}

// the exe's index check still passes the handle of a cleared blip until its slot is used again
static bool
BlipLive(int32 h)
{
	int i = h ? CRadar::GetActualBlipArrayIndex(h) : -1;
	return i != -1 && CRadar::ms_RadarTrace[i].m_bInUse;
}

static void
RcBombCarryBlips(void)
{
	int32 *sg = (int32*)&CTheScripts::ScriptSpace[0];
	for(int k = 0; k < 4; k++){
		if(host.game.bombTgt[k] != sg[3379+k] && BlipLive(host.game.bombTgt[k])) CRadar::ClearBlip(host.game.bombTgt[k]);
		if(BlipLive(sg[3339+k])) CRadar::ClearBlip(sg[3339+k]);
		if(sg[3396+k] != 1 && !BlipLive(sg[3379+k])){
			CVector p(*(float*)&sg[3367+3*k], *(float*)&sg[3368+3*k], *(float*)&sg[3369+3*k]);
			if(p.z <= MAP_Z_LOW_LIMIT) p.z = CWorld::FindGroundZForCoord(p.x, p.y);
			sg[3379+k] = CRadar::SetCoordBlip(BLIP_COORD, p, 5, BLIP_DISPLAY_BOTH);
			CRadar::ChangeBlipScale(sg[3379+k], 3);
		}
		host.game.bombTgt[k] = sg[3379+k];
	}
}

// the guest's bomb is set down (or its RC gone) while the host carries none: the bombs not planted get their blips back, the targets lose theirs
static void
RcBombLandBlips(void)
{
	int32 *sg = (int32*)&CTheScripts::ScriptSpace[0];
	for(int k = 0; k < 4; k++) if(sg[3392+k] == 1) return;
	for(int i = 0; i < MULTI_MAX; i++) if(i != CoopMultiCur() && bombOf[i]) return;
	for(int k = 0; k < 4; k++){
		if(BlipLive(sg[3379+k])) CRadar::ClearBlip(sg[3379+k]);
		if(BlipLive(sg[3339+k])) CRadar::ClearBlip(sg[3339+k]);
		if(sg[3392+k] == 3) continue;
		sg[3339+k] = CRadar::SetEntityBlip(BLIP_OBJECT, sg[3335+k], 6, BLIP_DISPLAY_BOTH);
		CRadar::ChangeBlipScale(sg[3339+k], 3);
	}
}

// host: a Demolition Man bomb carried under an RC car, 64 the guest's (bombCarry), 128 the host's (state 1): the guest hangs it under the carrier
int
CoopObjCarried(CObject *o)
{
	CPlayerInfo &pl = CWorld::Players[0];
	if(!isHost || !pl.m_pRemoteVehicle || !GameScriptKnown() || CoopScriptVar(3327) != CPools::GetVehicleRef(pl.m_pRemoteVehicle)) return 0;
	int32 ref = CPools::GetObjectPool()->GetIndex(o);
	for(int i = 0; i < 4; i++)
		if(CoopScriptVar(3335+i) == ref) return host.game.bombCarry == i+1 ? WOF_CARRIED_GUEST : CoopScriptVar(3392+i) == 1 ? WOF_CARRIED_HOST : 0;
	return 0;
}

bool
CCoop::GuestRcDead(CVehicle *v)
{
	if(!IsHostLinked() || !v || v != CWorld::Players[0].m_pRemoteVehicle) return false;
	bool dead = false;
	for(int i = 0; i < MULTI_MAX; i++){
		if(!rcOf[i]) continue;
		CVehicle *g = CPools::GetVehicle(rcOf[i]);
		if(!g || g->GetStatus() == STATUS_WRECKED || g->bIsDrowning) dead = true;
	}
	static uint32 said;
	uint32 now = NowMs();
	// always on (a log throttle, not link state)
	if(dead && CoopEveryAt(now, said, 5000)){
		printf("[COOP] the guest's RC car is wrecked: the host's reads dead to the script\n");
	}
	return dead;
}

bool
CoopGuestRcAt(CVector *at)
{
	CVehicle *v = isHost && host.game.rcRef ? CPools::GetVehicle(host.game.rcRef) : nil;
	if(v) *at = v->GetPosition();
	return v != nil;
}

// the 2 s after an RC ends (m_bInRemoteMode, 0xD4): CPlayerInfo::Process then sets bRemoveFromWorld on m_pRemoteVehicle with no nil
// check (0x4BDD4E): the car must live until then
bool
CoopRcEndHolds(CVehicle *v)
{
	CPlayerInfo &pl = CWorld::Players[0];
	return v && v == pl.m_pRemoteVehicle && pl.m_bInRemoteMode;
}

static void
RcPlaneBombRemove(void)
{
	if(!host.game.planeBombRef) return;
	CObject *o = CPools::GetObjectPool()->GetAt(host.game.planeBombRef);
	if(o){
		CWorld::Remove(o);
		delete o;
	}
	host.game.planeBombRef = 0;
}

static void
RcDropHost(void)
{
	if(!host.game.rcRef) return;
	RcPlaneBombRemove();
	if(host.game.bombCarry){
		int32 *st = (int32*)&CTheScripts::ScriptSpace[(3392 + host.game.bombCarry-1)*4];
		if(*st == 3){
			*st = 0;
			host.game.bombCarry = 0;
			RcBombLandBlips();
		}
		host.game.bombCarry = 0;
	}
	CVehicle *v = CPools::GetVehicle(host.game.rcRef);
	if(v) v->bRemoveFromWorld = true;
	printf("[COOP] RC car %d made for the guest: removed\n", host.game.rcRef);	// always on
	host.game.rcRef = 0;
	host.game.rcDropAt = 0;
	RcNote();
}

struct RcGiving {
	CAutomobile *rc;
	int first;
	mutable int next;
};

static void
RcGiveOne(const void *arg)
{
	static const float side[] = { -4.0f, 8.0f, -8.0f, 12.0f, -12.0f };	// metres to the right of the host's
	const RcGiving &r = *(const RcGiving*)arg;
	CAutomobile *rc = r.rc;
	if(!CCoop::IsHostLinked()) return;
	RcDropHost();
	CVector p = rc->GetPosition() + rc->GetRight()*4.0f;
	if(CoopMultiCur() != r.first){
		// the next side with nothing in the way; the last two are taken as they are
		do p = rc->GetPosition() + rc->GetRight()*side[r.next];
		while(r.next++ < 3 && !CWorld::GetIsLineOfSightClear(rc->GetPosition(), p, true, false, false, true, false, false, false));
	}
	CAutomobile *car = CRemote::MakeRemoteCar(p.x, p.y, p.z, rc->GetForward().Heading(), rc->GetModelIndex());
	car->SetStatus(STATUS_ABANDONED);
	host.game.rcRef = CPools::GetVehicleRef(car);
	host.game.rcMadeAt = NowMs();
	RcNote();
	cutOnlyFor = CoopMultiCur() + 1;
	CCoop::CutEvent(CUT_RC_GIVEN, rc->GetModelIndex(), host.game.rcRef);
	cutOnlyFor = 0;
	printf("[COOP] RC car %d (model %d) made for the guest beside the host's\n", host.game.rcRef, rc->GetModelIndex());	// always on
}

void
CCoop::RcGive(CAutomobile *rc)
{
	RcGiving r = { rc, CoopMultiCur(), 0 };
	CoopMultiEach(RcGiveOne, &r);
}

static void
RcTakeOne(const void *arg)
{
	bool blowUp = *(const bool*)arg;
	if(!isHost || !host.game.rcRef) return;
	cutOnlyFor = CoopMultiCur() + 1;
	CCoop::CutEvent(CUT_RC_ENDED, blowUp ? 1 : 0);
	cutOnlyFor = 0;
	host.game.rcDropAt = NowMs() + 3000;
	printf("[COOP] the host's RC car taken (blow up %d): the guest's goes too\n", (int)blowUp);	// always on
}

void CCoop::RcTake(bool blowUp) { CoopMultiEach(RcTakeOne, &blowUp); }

bool
CCoop::GuestRcCamera(CVehicle *target, int16 mode, int16 sw)
{
	if(!target || !guest.game.rcId || target->GetModelIndex() != guest.game.rcModel) return false;
	CPlayerInfo &pl = CWorld::Players[0];
	if(target == pl.m_pRemoteVehicle) return false;
	// else its own RC takes the camera when it comes (PutPlayerInRemoteCar)
	if(pl.m_pRemoteVehicle) TheCamera.TakeControl(pl.m_pRemoteVehicle, mode, sw, CAMCONTROL_SCRIPT);
	return true;
}

void
CCoop::GuestRcHit(CVehicle *v, CEntity *by, float damage)
{
	// (the guest's own blast hurt it there already)
	int c = CoopRcOwner(v);
	if(c < 0 || !by || by == v || (host.guestBlast && c == CoopMultiCur()) || damage <= 0.0f) return;
	cutOnlyFor = c + 1;
	CutEvent(CUT_RC_HIT, (int)Min(damage*10.0f + 0.5f, 32000.0f), rcOf[c]);	// (tenths in the event's int16)
	cutOnlyFor = 0;
	printf("[COOP] the guest's RC car hit here for %.1f: sent\n", damage);	// always on
}

// guest: its RC car is the mirror of the car the host made for it, owned and flown here
static void
RcGuestFrame(void)
{
	CPlayerInfo &pl = CWorld::Players[0];
	uint32 now = NowMs();
	if(guest.game.rcEnd){
		guest.game.rcEnd = 0;
		guest.game.rcId = 0;
		if(guest.game.rcOn && pl.m_pRemoteVehicle && !pl.m_bInRemoteMode) pl.BlowUpRCBuggy(guest.game.rcBlow != 0);
		guest.game.rcOn = false;
		CVehicle::bDisableRemoteDetonation = false;
		return;
	}
	if(!guest.game.rcId) return;
	MirrorVeh *m = FindMirrorVehById(guest.game.rcId);
	if(!guest.game.rcOn){
		if(!m || !m->veh){
			if((int32)(now - guest.game.rcSince) > 10000){
				printf("[COOP] RC car %d never came: no RC car for me\n", guest.game.rcId);
				guest.game.rcId = 0;
			}
			return;
		}
		if(!m->owned && !RequestOwnVeh(m)) return;
		// the engine's own 2 s ending of the last one still runs: at its end it removes whatever car the player flies then
		if(pl.m_bInRemoteMode) return;
		CVehicle *v = m->veh;
		v->SetStatus(STATUS_PLAYER_REMOTE);
		v->bIsLocked = true;
		CRemote::PutPlayerInRemoteCar((CAutomobile*)v);
		// the fire button is the bombs', not the self-destruct (the script sets this on the host)
		CVehicle::bDisableRemoteDetonation = true;
		guest.game.rcOn = true;
		printf("[COOP] my RC car: %d (model %d)\n", guest.game.rcId, v->GetModelIndex());	// always on
		return;
	}
	CVehicle *rc = pl.m_pRemoteVehicle;
	if(pl.m_bInRemoteMode) return;	// ending: the engine's own 2 s
	if(!rc || !m || m->veh != rc || !m->owned || rc->GetStatus() == STATUS_WRECKED){
		// always on
		printf("[COOP] my RC car %d is gone (%s): out of it\n",
			guest.game.rcId, !m || m->veh != rc ? "the host dropped it" : !m->owned ? "the host took it back" : "wrecked");
		if(rc) CRemote::TakeRemoteControlledCarFromPlayer(false);
		guest.game.rcId = 0;
		guest.game.rcOn = false;
		CVehicle::bDisableRemoteDetonation = false;
		return;
	}
	rc->SetStatus(STATUS_PLAYER_REMOTE);
}

// Demolition Man (SERG3): the script carries and drops the bombs for the host's RC only ($3327; bomb objects $3335..$3338, states $3392..$3395:
// 0 free, 1 carried, 2 dropped, 3 planted). The guest's RC does the same here: its bomb reads 3 to the script while carried (bombCarry says
// which; the script's pick-up and release skip it and the host still picks up another), released with the guest's fire button above 1.2 m.

// SERG3's 16 workers ($3311..$3326) go for the host's RC when it enters each one's box (LOCATE_CHAR_ANY_MEANS_CAR_3D $33xx $3327 x y z, then
// SET_CHAR_OBJ_DESTROY_CAR, running, the flag $3426.. that plays a shout): the guest's RC gets the same, the boxes copied from the script.
static void
RcWorkers(CVehicle *g)
{
	static const struct { int16 ped, flag; uint8 x, z; bool wake; } w[16] = {
		{3311,3426,7,6,1},
		{3312,3427,12,6,1},
		{3313,3428,10,3,1},
		{3314,0,10,3,1},
		{3315,3429,7,5,1},
		{3316,3430,15,4,1},
		{3317,3431,15,3,1},
		{3318,3432,15,6,1},
		{3319,3433,18,3,1},
		{3320,3434,15,6,1},
		{3321,3435,15,4,1},
		{3322,3436,15,6,1},
		{3323,3437,10,4,1},
		{3324,0,18,3,0},
		{3325,3459,18,3,0},
		{3326,0,18,3,0} };
	if(g->GetStatus() == STATUS_WRECKED) return;
	int32 *sg = (int32*)&CTheScripts::ScriptSpace[0];
	static uint32 said;
	bool say = !said || (int32)(NowMs() - said) > 1000;
	for(int i = 0; i < 16; i++){
		CPed *p = CPools::GetPedPool()->GetAt(sg[w[i].ped]);
		if(say && p && p->m_objective == OBJECTIVE_DESTROY_CAR && p->m_carInObjective == g){
			said = NowMs();
			CVector head = p->GetMatrix() * CVector(0.5f, 0.0f, 0.6f);
			CColPoint cp;
			CEntity *hit = nil;
			CWorld::bIncludeDeadPeds = true;
			CWorld::ProcessLineOfSight(head, g->GetPosition(), cp, hit, true, true, true, true, false, true, false);
			CWorld::bIncludeDeadPeds = false;
			// always on
			printf("[COOP] RC worker %d on the guest's RC: state %d, %.1f m, weapon %d range %.0f, sight hits %s, RC collision %d health %.0f\n",
				w[i].ped, p->m_nPedState, (g->GetPosition() - p->GetPosition()).Magnitude(), p->GetWeapon()->m_eWeaponType,
				CWeaponInfo::GetWeaponInfo(p->GetWeapon()->m_eWeaponType)->m_fRange,
				hit == g ? "the RC"
					: hit ? (hit->IsBuilding() ? "a building" : hit->IsVehicle() ? "another car" : hit->IsPed() ? "a ped" : "an object")
					: "nothing",
				(int)g->bUsesCollision, g->m_fHealth);
		}
		if(!p || p->DyingOrDead() || (p->m_objective == OBJECTIVE_DESTROY_CAR && p->m_carInObjective == g)) continue;
		CVector d = g->GetPosition() - p->GetPosition();
		if(Abs(d.x) > w[i].x || Abs(d.y) > w[i].x || Abs(d.z) > w[i].z) continue;
		// after another guest's RC: only for one clearly nearer
		if(p->m_objective == OBJECTIVE_DESTROY_CAR && CoopRcOwner(p->m_carInObjective) >= 0
			&& p->m_carInObjective->GetStatus() != STATUS_WRECKED
			&& d.Magnitude() > (p->m_carInObjective->GetPosition() - p->GetPosition()).Magnitude() - 3.0f)
			continue;
		if(w[i].wake){
			int32 t = 300;
			p->SetWaitState(WAITSTATE_FALSE, &t);
		}
		p->bScriptObjectiveCompleted = false;
		p->SetObjective(OBJECTIVE_DESTROY_CAR, g);
		if(w[i].wake) p->bIsRunning = true;
		if(w[i].flag) sg[w[i].flag] = 1;
		printf("[COOP] RC worker %d goes for the guest's RC\n", w[i].ped);	// always on
	}
}

static void
RcBombs(CVehicle *g)
{
	RcWorkers(g);
	int32 *st = (int32*)&CTheScripts::ScriptSpace[3392*4];
	CObject *b[4];
	CPlayerInfo &pl = CWorld::Players[0];
	bool ok = pl.m_pRemoteVehicle && CoopScriptVar(3327) == CPools::GetVehicleRef(pl.m_pRemoteVehicle);
	for(int i = 0; i < 4; i++){
		b[i] = ok ? CPools::GetObjectPool()->GetAt(CoopScriptVar(3335+i)) : nil;
		if(!b[i]) ok = false;
	}
	if(!ok){
		host.game.bombCarry = 0;
		return;
	}
	int32 *sg = (int32*)&CTheScripts::ScriptSpace[0];
	if(sg[3403] == 0) bombTimerHalf = false;
	else if(!bombTimerHalf){	// two carriers: half the time (the first pick-up, the script's or the guest's, set 420000)
		bombTimerHalf = true;
		sg[3402] /= 2;
		printf("[COOP] RC bomb timer halved for co-op: %d ms\n", sg[3402]);
	}
	bool fire = (remote.act & COOP_ACT_FIRE) != 0, edge = fire && !host.game.bombFire;
	host.game.bombFire = fire;
	// any landing takes the targets off the radar in the script: back while the host still carries one
	for(int i = 0; i < 4; i++)
		if(st[i] == 1){
			RcBombCarryBlips();
			break;
		}
	if(host.game.bombCarry){
		int i = host.game.bombCarry-1;
		if(st[i] != 3){
			host.game.bombCarry = 0;
			return;
		}
		RcBombCarryBlips();
		CObject *o = b[i];
		CVector at = g->GetMatrix() * CVector(0.0f, 0.0f, -0.4f);
		if(!o->bIsStatic){
			o->SetIsStatic(true);
			o->RemoveFromMovingList();
		}
		o->bUsesCollision = false;
		PlaceObject(o, at);
		bool dead = g->GetStatus() == STATUS_WRECKED;
		bool found;
		float ground = CWorld::FindGroundZFor3DCoord(g->GetPosition().x, g->GetPosition().y, g->GetPosition().z, &found);
		if(dead){
			st[i] = 0;
			host.game.bombCarry = 0;
			RcBombLandBlips();
			return;
		}
		if(edge && g->GetPosition().z - ground > 1.2f){
			st[i] = 2;
			host.game.bombCarry = 0;
			if(o->bIsStatic){
				o->SetIsStatic(false);
				o->AddToMovingList();
			}
			o->bUsesCollision = true;
			o->bUseCollisionRecords = true;
			o->m_pCollidingEntity = g;
			o->SetMoveSpeed(CVector(0.0f, 0.0f, -1.0f) * METERS_PER_SECOND_TO_GAME_SPEED);
			printf("[COOP] RC bomb %d dropped by the guest at %.1f %.1f %.1f\n", i, at.x, at.y, at.z);
		}
		return;
	}
	for(int i = 0; i < 4; i++)
		if(st[i] == 0 && (b[i]->GetPosition() - g->GetPosition()).Magnitude() < 0.7f){
			// "planted" to the script: its pick-up waits for every other bomb free or planted, so 9 kept the host from picking one up
			st[i] = 3;
			host.game.bombCarry = i+1;
			// the 7-minute timer starts on the first pick-up, as the script's own
			if(sg[3403] == 0){
				sg[3403] = 1;
				sg[3402] = 420000;
			}
			CMessages::AddMessageJumpQ(TheText.Get("TEX3_10"), 2000, 2);
			RcBombCarryBlips();
			printf("[COOP] RC bomb targets on the radar for the guest's bomb\n");
			printf("[COOP] RC bomb %d picked up by the guest\n", i);
			return;
		}
}

// Hat Trick's RC plane (HAT_2, script 61): one bomb under the plane ($5885, made by the script for the host's), dropped by the fire button above 0.5 m while
// $5863 is 0; the dropped object is $5886, which the script's state 1 explodes on a hit and scores in its area. The guest's plane carries a bomb the host
// makes, and on its fire button that object becomes the script's $5886 (state, timers and handle written as the script's own drop does).
static void
RcPlaneBomb(CVehicle *g)
{
	CPlayerInfo &pl = CWorld::Players[0];
	if(host.game.planeBombDropAt && (int32)(NowMs() - host.game.planeBombDropAt) < 600){
		CObject *d = CPools::GetObjectPool()->GetAt(CoopScriptVar(5886));
		if(d) d->m_nCollisionRecords = 0;
	}else host.game.planeBombDropAt = 0;
	if(!pl.m_pRemoteVehicle || g->GetModelIndex() != MI_RCBARON || CoopScriptVar(5883) != CPools::GetVehicleRef(pl.m_pRemoteVehicle)){
		RcPlaneBombRemove();
		return;
	}
	CObject *o = host.game.planeBombRef ? CPools::GetObjectPool()->GetAt(host.game.planeBombRef) : nil;
	if(!o){
		o = new CObject(CTheScripts::UsedObjectArray[184].index, false);
		o->ObjectCreatedBy = MISSION_OBJECT;
		o->SetPosition(g->GetPosition());
		o->bUsesCollision = false;
		CWorld::Add(o);
		o->SetIsStatic(true);
		o->RemoveFromMovingList();
		host.game.planeBombRef = CPools::GetObjectPool()->GetIndex(o);
		printf("[COOP] RC plane bomb made for the guest\n");
	}
	bool fire = (remote.act & COOP_ACT_FIRE) != 0, edge = fire && !host.game.bombFire;
	host.game.bombFire = fire;
	CVector at = g->GetMatrix() * CVector(0.0f, 0.0f, -0.5f);
	PlaceObject(o, at);
	bool found;
	float ground = CWorld::FindGroundZFor3DCoord(g->GetPosition().x, g->GetPosition().y, g->GetPosition().z, &found);
	if(!edge || CoopScriptVar(5863) != 0 || g->GetPosition().z - ground < 0.5f) return;
	if(o->bIsStatic){
		o->SetIsStatic(false);
		o->AddToMovingList();
	}
	o->bUsesCollision = true;
	o->bUseCollisionRecords = true;
	o->m_pCollidingEntity = g;	// as SORT_OUT_OBJECT_COLLISION_WITH_CAR: the plane it falls from is no hit
	int32 now = CoopScriptVar(4811);
	int32 *sg = (int32*)&CTheScripts::ScriptSpace[0];
	sg[5886] = host.game.planeBombRef;
	sg[5863] = 1;
	sg[5864] = now + 250;
	sg[5870] = now + 3000;
	sg[5871] = now + 500;
	host.game.planeBombRef = 0;
	host.game.planeBombDropAt = NowMs();
	printf("[COOP] RC plane bomb dropped by the guest at %.1f %.1f %.1f\n", at.x, at.y, at.z);
}

void
CCoop::RcFrame(void)
{
	if(!isHost){
		if(guest.guestActive) RcGuestFrame();
		return;
	}
	RcNote();
	if(!host.game.rcRef) return;
	uint32 now = NowMs();
	CVehicle *v = CPools::GetVehicle(host.game.rcRef);
	CPlayerInfo &pl = CWorld::Players[0];
	bool hostHasRc = pl.m_pRemoteVehicle || pl.m_bInRemoteMode;
	if(!v || !IsHostLinked() || (host.game.rcDropAt && (int32)(now - host.game.rcDropAt) > 0)
		|| (!hostHasRc && !host.game.rcDropAt && (int32)(now - host.game.rcMadeAt) > 3000)){
		RcDropHost();
		return;
	}
	if(v->GetStatus() == STATUS_WRECKED && !host.game.rcDropAt) host.game.rcDropAt = now + 3000;
	{	// audit: what the host's RC and pad say, every 2 s
		static uint32 said;
		CVehicle *hr = pl.m_pRemoteVehicle;
		if(hr && CoopEveryAt(now, said, 1000)){
			// always on
			printf("[COOP] host RC %d at %.1f %.1f %.1f status %d, remote mode %d, controls disabled %d, accelerate %d, collision %d, stick %d %d cross %d r2 %d l2 %d, gas %.2f speed %.2f %.2f %.2f, guest's RC at %.1f %.1f %.1f\n",
				CPools::GetVehicleRef(hr), hr->GetPosition().x, hr->GetPosition().y, hr->GetPosition().z, hr->GetStatus(),
				(int)pl.m_bInRemoteMode, (int)CPad::GetPad(0)->ArePlayerControlsDisabled(), (int)CPad::GetPad(0)->GetAccelerate(),
				(int)hr->bUsesCollision, CPad::GetPad(0)->NewState.LeftStickX, CPad::GetPad(0)->NewState.LeftStickY,
				CPad::GetPad(0)->NewState.Cross, CPad::GetPad(0)->NewState.RightShoulder2, CPad::GetPad(0)->NewState.LeftShoulder2,
				hr->m_fGasPedal, hr->m_vecMoveSpeed.x, hr->m_vecMoveSpeed.y, hr->m_vecMoveSpeed.z, v->GetPosition().x, v->GetPosition().y,
				v->GetPosition().z);
		}
	}
	if(!GameScriptKnown()) return;	// the bombs are the toy missions' globals
	RcBombs(v);
	RcPlaneBomb(v);
}
