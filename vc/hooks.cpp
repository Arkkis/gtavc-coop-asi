// hooks.cpp -- Vice City 1.0: the engine hooks. Addresses read from the exe (tools/asi-exe.py vc); III's file (iii/hooks.cpp) is the
// pattern: the same hooks, placed as each VC site is found.
#include "engine.h"
#include "coop.h"
#include "coop_multi.h"
#include "coop_game.h"
#include "coop_packets.h"	// CutEv
#include "coop_rules.h"	// the time compares on the NowMs clock (CoopEveryAt)
#include "opcodes.h"
#include "../core/src/patch.h"
#define COOP_RC_COLLISION_M 50.0f	// the host's body within this of its RC car shares the car's collision (metres)
// coop_game.cpp: the interior rules
extern int coopShotArea;
void CoopShotBegin(CEntity *shooter);
bool CoopShotPasses(CEntity *e);
bool CoopAreaHides(CEntity *e);

// Script commands. The original's ProcessOneCommand becomes the shared files' ProcessOneCommandInner; linked, a command goes through
// CCoop::RunScriptCommand, and each UpdateCompareFlag tells the shared files its result. The player checks by name (VC numbers them
// its own way: tools/asi-opcodes.py writes the numbers from plugin-sdk's command list).
bool IsPlayerCheckCommand(int32 c)
{
	static const uint16 checks[] = {
		OP_IS_PLAYER_IN_AREA_2D, OP_IS_PLAYER_IN_AREA_3D, OP_IS_PLAYER_IN_CAR, OP_IS_PLAYER_IN_MODEL, OP_IS_PLAYER_IN_ANY_CAR,
		OP_LOCATE_PLAYER_ANY_MEANS_2D, OP_LOCATE_PLAYER_ON_FOOT_2D, OP_LOCATE_PLAYER_IN_CAR_2D, OP_LOCATE_STOPPED_PLAYER_ANY_MEANS_2D,
		OP_LOCATE_STOPPED_PLAYER_ON_FOOT_2D, OP_LOCATE_STOPPED_PLAYER_IN_CAR_2D, OP_LOCATE_PLAYER_ANY_MEANS_CHAR_2D,
		OP_LOCATE_PLAYER_ON_FOOT_CHAR_2D, OP_LOCATE_PLAYER_IN_CAR_CHAR_2D, OP_LOCATE_PLAYER_ANY_MEANS_3D, OP_LOCATE_PLAYER_ON_FOOT_3D,
		OP_LOCATE_PLAYER_IN_CAR_3D, OP_LOCATE_STOPPED_PLAYER_ANY_MEANS_3D, OP_LOCATE_STOPPED_PLAYER_ON_FOOT_3D,
		OP_LOCATE_STOPPED_PLAYER_IN_CAR_3D, OP_LOCATE_PLAYER_ANY_MEANS_CHAR_3D, OP_LOCATE_PLAYER_ON_FOOT_CHAR_3D,
		OP_LOCATE_PLAYER_IN_CAR_CHAR_3D, OP_IS_PLAYER_IN_ZONE, OP_IS_PLAYER_IN_AREA_ON_FOOT_2D, OP_IS_PLAYER_IN_AREA_IN_CAR_2D,
		OP_IS_PLAYER_STOPPED_IN_AREA_2D, OP_IS_PLAYER_STOPPED_IN_AREA_ON_FOOT_2D, OP_IS_PLAYER_STOPPED_IN_AREA_IN_CAR_2D,
		OP_IS_PLAYER_IN_AREA_ON_FOOT_3D, OP_IS_PLAYER_IN_AREA_IN_CAR_3D, OP_IS_PLAYER_STOPPED_IN_AREA_3D,
		OP_IS_PLAYER_STOPPED_IN_AREA_ON_FOOT_3D, OP_IS_PLAYER_STOPPED_IN_AREA_IN_CAR_3D, OP_LOCATE_PLAYER_ANY_MEANS_CAR_2D,
		OP_LOCATE_PLAYER_ON_FOOT_CAR_2D, OP_LOCATE_PLAYER_IN_CAR_CAR_2D, OP_LOCATE_PLAYER_ANY_MEANS_CAR_3D, OP_LOCATE_PLAYER_ON_FOOT_CAR_3D,
		OP_LOCATE_PLAYER_IN_CAR_CAR_3D, OP_LOCATE_COLL_ANY_MEANS_PLAYER_2D, OP_LOCATE_COLL_ON_FOOT_PLAYER_2D,
		OP_LOCATE_COLL_IN_CAR_PLAYER_2D, OP_IS_PLAYER_STOPPED, OP_IS_PLAYER_IN_ANGLED_AREA_2D, OP_IS_PLAYER_IN_ANGLED_AREA_ON_FOOT_2D,
		OP_IS_PLAYER_IN_ANGLED_AREA_IN_CAR_2D, OP_IS_PLAYER_STOPPED_IN_ANGLED_AREA_2D, OP_IS_PLAYER_STOPPED_IN_ANGLED_AREA_ON_FOOT_2D,
		OP_IS_PLAYER_STOPPED_IN_ANGLED_AREA_IN_CAR_2D, OP_IS_PLAYER_IN_ANGLED_AREA_3D, OP_IS_PLAYER_IN_ANGLED_AREA_ON_FOOT_3D,
		OP_IS_PLAYER_IN_ANGLED_AREA_IN_CAR_3D, OP_IS_PLAYER_STOPPED_IN_ANGLED_AREA_3D, OP_IS_PLAYER_STOPPED_IN_ANGLED_AREA_ON_FOOT_3D,
		OP_IS_PLAYER_STOPPED_IN_ANGLED_AREA_IN_CAR_3D, OP_IS_PLAYER_SHOOTING_IN_AREA, OP_IS_CURRENT_PLAYER_WEAPON, OP_IS_PLAYER_IN_TAXI,
		OP_IS_PLAYER_SITTING_IN_CAR, OP_IS_PLAYER_SITTING_IN_ANY_CAR, OP_IS_PLAYER_ON_FOOT,
		OP_IS_PLAYER_IN_ANY_BOAT, OP_IS_PLAYER_IN_ANY_HELI, OP_IS_PLAYER_IN_ANY_PLANE, OP_IS_PLAYER_IN_FLYING_VEHICLE,
		OP_IS_PLAYER_ON_ANY_BIKE, OP_IS_PLAYER_IN_INFO_ZONE, OP_CHECK_FOR_PED_MODEL_AROUND_PLAYER,
	};
	for(uint16 o : checks) if(o == c) return true;
	return false;
}

bool IsPlayerKindCommand(int32 c)	// what the player rides in: asked of one player, not of either (RunKindCheck)
{
	return c == OP_IS_PLAYER_IN_ANY_BOAT || c == OP_IS_PLAYER_IN_ANY_HELI || c == OP_IS_PLAYER_IN_ANY_PLANE
		|| c == OP_IS_PLAYER_IN_FLYING_VEHICLE || c == OP_IS_PLAYER_ON_ANY_BIKE;
}

typedef int8 (__fastcall *CmdFn)(CRunningScript *, void *);
static CmdFn cmdOrig;
typedef void (__fastcall *CmpFn)(CRunningScript *, void *, int);
static CmpFn cmpOrig;
static int8 CmdRun(CRunningScript *s) { return cmdOrig(s, nil); }
// script.cpp
int8 GameScriptCommand(CRunningScript *s, int8 (*run)(CRunningScript *));
bool GameCompareFilter(bool raw);
void GameTextAfter(void);
// the texts and blips the original command makes are tagged while the shared files' owner of this
int8 CRunningScript::ProcessOneCommandInner(void)
{	// command is set (a race's turn sets drawOwner around this call only: tagged after the whole command they were everybody's)
	GameTextAfter();
	int8 r = GameScriptCommand(this, CmdRun);
	GameTextAfter();
	return r;
}
int8 CoopMultiCommand(CRunningScript *s, int8 (*body)(CRunningScript*));	// coop_multi.cpp
static int8 CmdBody(CRunningScript *s)
{
	CCoop::runningScript = s;
	CCoop::TextForScript(s);
	GameCellTextFor(s);	// a cellphone call's texts are the answerer's
	// sync.cpp: whose screen the texts this command adds are for
	void GameTextBefore(void);
	void GameTextAfter(void);
	GameTextBefore();
	int8 r = CCoop::IsHostLinked() || CCoop::HoldMode() ? CCoop::RunScriptCommand(s) : s->ProcessOneCommandInner();
	GameTextAfter();
	return r;
}
static int8 __fastcall CmdHook(CRunningScript *s, void *) { return CoopMultiCommand(s, CmdBody); }
static void __fastcall
CmpHook(CRunningScript *s, void *, int flag)
{
	bool f = GameCompareFilter((flag & 0xFF) != 0);
	CCoop::NoteCompare(f);
	cmpOrig(s, nil, f);
}


// --- damage (the top of CPed::InflictDamage and CVehicle::InflictDamage)
uint32 NowMs(void);
// CPed::FightStrike: a ped's blow lands where CPed::Fight found its fist, foot or head (TransformToNode). A skinned ped's
// frame, pose and bones follow only when it is drawn: a ped fighting the guest behind the host's camera struck from where it was last
// drawn (melee-guest 20 and 40 m behind the host: the touch point 23 and 44 m from the avatar, 0 hits in 704 blows), and with only its
// frame brought along, from its last drawn pose (0.9 m off, fist never out: 0 hits in 406), so no ped's fists ever hurt a guest who
// fought out of the host's view. Its frame, its pose at this moment of the anim (RpAnimBlendClumpUpdateAnimations 0x404690 with no
// time step: the times stay, only the limbs are set) and its bones are brought to it first, and the touch point taken again; the same
// for the peds it may strike. Only for the peds the host does not draw.
// And test only (COOP_DAMAGETRACE): the local player's fist strike and the ped it hits
typedef bool (__thiscall *FightStrikeFn)(CPed *, CVector *, bool);
static FightStrikeFn fightStrike;
typedef void (__thiscall *FightHitFn)(CPed *, CPed *, CVector *, CVector *, int16);
static FightHitFn fightHit;
static bool damageTrace;
static bool avatarStruck;	// FightHitPed landed on the guest's avatar (FightHitHook), within one FightStrike
// a skinned ped's frame, its pose at this moment of its anims and its bones, as if it were drawn
static void
PoseNow(CPed *p)
{
	p->GetMatrix().UpdateRW();
	p->UpdateRwFrame();
	if(RpAnimBlendClumpGetFirstAssociation(p->GetClump()))
		exe::RpAnimBlendClumpUpdateAnimations(p->GetClump(), 0.0f, true);
	p->UpdateRpHAnim();
}
static bool __fastcall FightStrikeHook(CPed *p, void *, CVector *at, bool weapon)
{
	// m_fightState, m_numNearPeds (m_nearPeds at 0x56C)
	uint8 *b = (uint8 *)p;
	int state = (int8)b[0x521], n = *(uint16 *)(b + 0x594);
	if(!p->IsPlayer() && p->m_rwObject && !p->GetIsOnScreen()){	// one the host draws keeps the engine's touch point (melee-guest beside the
		CVector was = *at;	// host, posed again anyway: fist 0.95 m from the avatar against 0.53 m, hits 0-43 a run against 30-40)
		PoseNow(p);
		// and those it may strike: the hit test takes their limbs' spheres from their bones (AnimatePedColModelSkinnedWorld), the avatar
		// 40 m behind the host's camera stale too (touch point 0.25 m off, 0 hits in 321)
		for(int i = 0; i < n; i++)
			if(CPed *q = ((CPed **)(b + 0x56C))[i]) if(!q->IsPlayer() && q->m_rwObject && !q->GetIsOnScreen()) PoseNow(q);
		// the node CPed::Fight takes for m_curFightMove (FIGHTMOVE_KNEE 4 .. FIGHTMOVE_GROUNDKICK 17)
		int node;
		switch(*(int32 *)(b + 0x518)){
		case 4: node = 11; break;	// knee: PED_LOWERLEGR
		case 5: case 6: node = 5; break;	// hook, jab: PED_HANDL
		case 8: case 9: case 10: case 15: case 17: node = 10; break;	// kicks: PED_FOOTR
		case 11: node = 2; break;	// forward right: PED_HEAD
		case 12: case 13: node = 9; break;	// back kick, back flip: PED_FOOTL
		case 14: node = 3; break;	// back left: PED_UPPERARML
		default: node = PED_HANDR; break;
		}
		CVector touch(0.0f, 0.0f, 0.0f);
		p->TransformToNode(touch, node);
		*at = touch;
		if((was - touch).MagnitudeSqr() > 4.0f){
			static uint32 lastSaid;
			if((int32)(NowMs() - lastSaid) > 2000){
				lastSaid = NowMs();
				printf("[COOP] ped %d strikes out of the host's view: its blow moved %.1f m to where it stands\n", CPools::GetPedRef(p),
					(was - touch).Magnitude());
			}
		}
	}
	avatarStruck = false;
	bool r = fightStrike(p, at, weapon);
	// a ped fighting the guest (its target the stand-in or the avatar) whose blow is in the avatar's body and missed its limbs: it lands.
	// The engine tests the blow against the avatar's limb spheres from its bones, which not every body hit meets: tested against its body
	// instead, a column about its position, as the spheres would stand
	CPed *t = p->m_pedInObjective;
	// (-1: FIGHTSTATE_JUST_ATTACKED)
	if(!p->IsPlayer() && !CCoop::IsMirrorPed(p) && state != -1 && !avatarStruck && t
		&& (CCoop::IsSensor(t) || CCoop::IsProxy(t))){
		CPed *av = nil;
		for(int i = 0; i < n; i++) if(CCoop::IsProxy(((CPed **)(b + 0x56C))[i])) av = ((CPed **)(b + 0x56C))[i];
		if(av && av->bUsesCollision && av->m_fHealth > 0.0f){
			CVector c = av->GetPosition(), d = c - *at, out = *at - p->GetPosition();
			float side = Sqrt(d.x*d.x + d.y*d.y), up = at->z - c.z;
			// limb sphere 0.25 + strike radius 0.34 (fistfite.dat), the blow out toward it, from the feet to above the head
			if(side < 0.55f && up > -1.0f && up < 0.9f && out.x*(c.x - p->GetPosition().x) + out.y*(c.y - p->GetPosition().y) > 0.0f){
				int16 piece = up > 0.45f ? 6 : up > -0.3f ? 0 : 5;	// PEDPIECE_HEAD, PEDPIECE_TORSO, PEDPIECE_RIGHTLEG
				CVector dir(d.x, d.y, 0.0f);
				fightHit(p, av, at, &dir, piece);
				static uint32 lastSaid;
				if(damageTrace || (int32)(NowMs() - lastSaid) > 2000){
					lastSaid = NowMs();
					printf("[COOP] ped %d's blow (move %d) is in the avatar's body, %.2f m from its middle, %.2f up: it lands (piece %d)\n",
						CPools::GetPedRef(p), *(int32 *)(b + 0x518), side, up, (int)piece);
				}
			}
		}
	}
	if(!damageTrace) return r;
	if(p == FindPlayerPed()){
		CPed *n0 = n ? *(CPed **)(b + 0x56C) : nil;
		printf("[COOP] fight strike by the player: weapon %d state %d, %d near, first %p mirror %d col %d at %.2f m from the touch point -> %d\n",
			(int)weapon, state, n, (void *)n0, n0 ? (int)CCoop::IsMirrorPed(n0) : -1, n0 ? (int)n0->bUsesCollision : -1,
			n0 ? (n0->GetPosition() - *at).Magnitude() : -1.0f, (int)r);
		CVector me = p->GetPosition(), f = p->GetForward();
		printf("[COOP] fight strike move %d at %.2f %.2f %.2f, player at %.2f %.2f %.2f facing %.2f %.2f, ped at %.2f %.2f %.2f\n",
			*(int32 *)(b + 0x518), at->x, at->y, at->z, me.x, me.y, me.z, f.x, f.y, n0 ? n0->GetPosition().x : 0.0f,
			n0 ? n0->GetPosition().y : 0.0f, n0 ? n0->GetPosition().z : 0.0f);
	}
	// host: a ped fighting the guest (its target the stand-in or the avatar): whether the avatar is among its near peds and where its blow lands
	if(p != FindPlayerPed() && t && (CCoop::IsSensor(t) || CCoop::IsProxy(t))){
		CPed *av = nil;
		for(int i = 0; i < n; i++) if(CCoop::IsProxy(((CPed **)(b + 0x56C))[i])) av = ((CPed **)(b + 0x56C))[i];
		printf("[COOP] fight strike by ped %p at the %s: move %d state %d, %d near, avatar among them %d (col %d, %.2f m from the touch point), target %.2f m off -> %d\n",
			(void *)p, CCoop::IsSensor(t) ? "stand-in" : "avatar", *(int32 *)(b + 0x518), state, n, av != nil, av ? (int)av->bUsesCollision : -1,
			av ? (av->GetPosition() - *at).Magnitude() : -1.0f, (t->GetPosition() - p->GetPosition()).Magnitude(), (int)r);
		if(av){	// where the blow is against the striker and the avatar: whether the fist is out, at what height, facing it
			CVector d = *at - p->GetPosition(), f = p->GetForward(), toAv = av->GetPosition() - p->GetPosition(), c = av->GetBoundCentre();
			float fl = Sqrt(f.x*f.x + f.y*f.y), tl = Sqrt(toAv.x*toAv.x + toAv.y*toAv.y);
			printf("[COOP] fight strike geometry: fist %.2f m ahead %.2f aside %.2f up of the ped, ped faces the avatar %.2f (cos), avatar %.2f m off "
				"(%.2f up), its bound centre %.2f m from the fist (radius %.2f), ped onscreen %d avatar onscreen %d\n",
				(d.x*f.x + d.y*f.y)/fl, (d.x*f.y - d.y*f.x)/fl, d.z, (toAv.x*f.x + toAv.y*f.y)/(fl*tl), tl, toAv.z, (c - *at).Magnitude(),
				av->GetBoundRadius(), (int)p->GetIsOnScreen(), (int)av->GetIsOnScreen());
			// the limb spheres the hit test uses (AnimatePedColModelSkinnedWorld, world space from the bones): the nearest to the fist
			uint8 *cm = exe::PedModelInfoAnimatePedColModelSkinnedWorld(CModelInfo::ms_modelInfoPtrs[av->GetModelIndex()], av->GetClump());
			int ns = *(int16 *)(cm + 0x28), best = -1;
			float bd = 1e9f;
			uint8 *sp = *(uint8 **)(cm + 0x34);
			for(int i = 0; i < ns; i++){ CVector sc = *(CVector *)(sp + i*0x14); float dd = (sc - *at).Magnitude(); if(dd < bd){ bd = dd; best = i; } }
			if(best >= 0){
				CVector sc = *(CVector *)(sp + best*0x14);
				printf("[COOP] fight strike spheres: %d, nearest %d %.2f m from the fist (radius %.2f), at %.2f %.2f %.2f, avatar at %.2f %.2f %.2f, sphere 0 at %.2f %.2f %.2f\n",
					ns, best, bd, *(float *)(sp + best*0x14 + 12), sc.x, sc.y, sc.z, av->GetPosition().x, av->GetPosition().y, av->GetPosition().z,
					((CVector *)sp)->x, ((CVector *)sp)->y, ((CVector *)sp)->z);
			}
		}
	}
	return r;
}
static void __fastcall FightHitHook(CPed *p, void *, CPed *victim, CVector *a, CVector *b, int16 dmg)
{
	if(CCoop::IsProxy(victim)) avatarStruck = true;
	if(!damageTrace){
		fightHit(p, victim, a, b, dmg);
		return;
	}
	if(p != FindPlayerPed())
		printf("[COOP] fight hit by ped %p on %p (avatar %d, stand-in %d) damage %d\n", (void *)p, (void *)victim, (int)CCoop::IsProxy(victim),
			(int)CCoop::IsSensor(victim), dmg);
	if(p == FindPlayerPed())
		printf("[COOP] fight hit by the player on %p (mirror %d) damage %d\n", (void *)victim, (int)CCoop::IsMirrorPed(victim), dmg);
	fightHit(p, victim, a, b, dmg);
}

typedef bool (__thiscall *PedDamageFn)(CPed *, CEntity *, int, float, int, uint8);
// VC: and the hit's position, a CVector by value
typedef void (__thiscall *VehDamageFn)(CVehicle *, CEntity *, int, float, float, float, float);
static PedDamageFn pedDamage;
static VehDamageFn vehDamage;

typedef void (__thiscall *PedBumpFn)(CPed *, CPed *);
static PedBumpFn pedBump;

static void __fastcall
PedBumpHook(CPed *ped, void *, CPed *other)
{
	pedBump(ped, other);
	CCoop::PedBumped(other, ped);
}

static bool __fastcall
PedDamageHook(CPed *ped, void *, CEntity *by, int method, float damage, int piece, uint8 dir)
{
	// always on: what hurt the local player
	if(ped == FindPlayerPed() && damage > 0.0f
		&& (method == WEAPONTYPE_FALL || method == WEAPONTYPE_RAMMEDBYCAR || method == WEAPONTYPE_RUNOVERBYCAR)){
		static uint32 said;
		uint32 now = NowMs();
		if(CoopEveryAt(now, said, 300)){
			printf("[COOP] player hurt: weapon %d damage %.1f by %s %d, health %.0f\n",
				method, damage,
				!by ? "nothing" : by->IsVehicle() ? "vehicle" : by->IsPed() ? "ped" : by->IsBuilding() ? "building" : "object",
				by ? by->GetModelIndex() : -1, ped->m_fHealth);
		}
	}
	static bool trace0 = TestEnv("COOP_DAMAGETRACE") != nil;
	if(trace0)
		printf("[COOP] damage in: ped %p type %d by %p (player %d, avatar %d) weapon %d %.0f mirror %d\n",
			(void *)ped, ped->m_nPedType, (void *)by, by == FindPlayerPed(), CCoop::IsProxy(by), method, damage,
			(int)CCoop::IsMirrorPed(ped));
	if(CCoop::RedirectSensorDamage(ped, by, method, damage, piece, dir)) return false;
	CCoop::HostTakesBack(ped, by, "hit");
	if(CCoop::AvatarHit(ped, by, method, damage, piece, dir)) return false;
	// a player burning in its own game burns (the other player's flames lit it)
	if(!CCoop::ApplyingRemoteHit() && !(ped->IsPlayer() && method == WEAPONTYPE_FLAMETHROWER && ped->m_pFire)
		&& (CCoop::IsAvatarHarmless(by) || (CCoop::IsProxy(by) && ped->IsPlayer()))){
		CCoop::HarmlessHit(ped);
		return false;
	}
	if(CCoop::OnDamage(ped, by, method, damage, piece)) return false;
	static bool trace = TestEnv("COOP_DAMAGETRACE") != nil;	// test only: what the exe's handler made of each hit
	// revive: the hit that would kill the local player leaves it down instead (lent health around the exe's handler)
	float lent = CCoop::ReviveGuard(ped, method);
	if(lent < 0.0f) return false;
	ped->m_fHealth += lent;
	float was = ped->m_fHealth;
	bool r = pedDamage(ped, by, method, damage, piece, dir);
	if(lent > 0.0f) CCoop::ReviveAfterHit(ped, lent);
	if(trace)
		printf("[COOP] damage: ped %p type %d weapon %d %.0f piece %d: %d, health %.0f -> %.0f, state %d\n",
			(void *)ped, ped->m_nPedType, method, damage, piece, r, was, ped->m_fHealth, ped->m_nPedState);
	return r;
}

static void __fastcall
VehDamageHook(CVehicle *v, void *, CEntity *by, int weapon, float damage, float x, float y, float z)
{
	if(CCoop::IsAvatarHarmless(by) || (CCoop::IsProxy(by) && v == FindPlayerVehicle())) return;
	if(CCoop::OnDamage(v, by, weapon, damage, 0)) return;
	if(!v->bCanBeDamaged) return;
	if(CCoop::HostTakesBack(v, by, "hit")) {}
	else if(CCoop::IsHostLinked() && CCoop::IsMirror(v)){
		CCoop::GuestRcHit(v, by, damage);
		return;
	}
	// the original refuses the guest's car as attacker
	if(v->bOnlyDamagedByPlayer && by != FindPlayerPed() && by != FindPlayerVehicle() && CCoop::IsPlayersCar(by)){
		bool only = v->bOnlyDamagedByPlayer;
		v->bOnlyDamagedByPlayer = false;
		float was = v->m_fHealth;
		vehDamage(v, by, weapon, damage, x, y, z);
		v->bOnlyDamagedByPlayer = only;
		if(v->m_fHealth < was) CCoop::GuestCarHit(v, damage);
		return;
	}
	float was = v->m_fHealth;
	vehDamage(v, by, weapon, damage, x, y, z);
	// co-op: past the proofs (the guest's car takes the host's bullets in its own game)
	if(v->m_fHealth < was) CCoop::GuestCarHit(v, damage);
}

// --- pickups (CPickups::Update, after a CPickup::Update that says the player took it)
typedef bool (__thiscall *PickupFn)(CPickup *, CPlayerPed *, CVehicle *, int);
static PickupFn pickupUpdate[2];	// the two calls in CPickups::Update (0x441C52, 0x441CCF): another mod may have hooked one of them
static bool Pickup(PickupFn fn, CPickup *pickup, CPlayerPed *player, CVehicle *vehicle, int playerId)
{
	float revenue = pickup->m_fRevenue;
	uint8 type = pickup->m_eType;
	int money = CWorld::Players[CWorld::PlayerInFocus].m_nMoney;
	bool taken = fn(pickup, player, vehicle, playerId);
	// PICKUP_PROPERTY_FORSALE: the action key bought it (price m_nQuantity), the host's script runs the purchase; always on
	if(taken && type == PICKUP_PROPERTY_FORSALE)
		printf("[COOP] property for $%u: buy pressed (on a mission %d, money %d)\n", pickup->m_nQuantity,
			(int)CTheScripts::IsPlayerOnAMission(), money);
	if(taken) CCoop::PickupTaken(pickup->m_eModelIndex, pickup->m_vecPos);
	else if(type == 16 && revenue > 0.0f && pickup->m_fRevenue == 0.0f){	// PICKUP_ASSET_REVENUE collected (one revenue for both players)
		pickup->m_fRevenue = revenue;
		GameAssetCollected(pickup);
		pickup->m_fRevenue = 0.0f;
	}
	return taken;
}
static bool __fastcall
PickupHook0(CPickup *p, void *, CPlayerPed *pl, CVehicle *v, int id)
{
	return Pickup(pickupUpdate[0], p, pl, v, id);
}
static bool __fastcall
PickupHook1(CPickup *p, void *, CPlayerPed *pl, CVehicle *v, int id)
{
	return Pickup(pickupUpdate[1], p, pl, v, id);
}

// --- shots (CWeapon::Fire and its Fire* functions). VC 1.0 has no CWeapon::ProcessLineOfSight of its own: each Fire* calls
// CWorld::ProcessLineOfSight in line, once per bullet or pellet, so those call sites are taken, with the Fire* call around them saying whose
// shot it is. The target is the caller's own local: what it draws and reports follows the change.
enum { W_GRENADE = 12, W_DETGRENADE, W_TEARGAS, W_MOLOTOV, W_SPAS12 = 20, W_STUBBY, W_ROCKETLAUNCHER = 30 };	// VC's eWeaponType
static float shotAngle;	// this shotgun's angle between two pellets (FireShotgun)
enum { SHOT_NONE, SHOT_PED, SHOT_SHOTGUN, SHOT_FIRSTPERSON, SHOT_CAR };
static struct { int kind; CEntity *shooter; float range; int pellet, pellets; bool said; } shot;
static float
Range(int type)
{
	return CWeaponInfo::GetWeaponInfo((eWeaponType)type)->m_fRange;
}
static CCam &Cam(void) { return TheCamera.Cams[TheCamera.ActiveCam]; }

typedef bool (__cdecl *LineFn)(const CVector &, const CVector &, CColPoint &, CEntity *&, bool, bool, bool, bool, bool, bool, bool, bool);
enum { NLINES = 9 };
static const uint32_t (&lineSites)[NLINES] = SITES_CWeapon_ProcessLineOfSight_calls;
static LineFn lineOrig[NLINES];

static bool
Line(LineFn fn, const CVector &from, const CVector &to, CColPoint &point, CEntity *&entity, bool a, bool b, bool c, bool d, bool e, bool f, bool g, bool h)
{
	CVector &target = const_cast<CVector &>(to), aim;
	CEntity *me = FindPlayerPed(), *myCar = FindPlayerVehicle();
	// test only (aimlock): this player's shot at the locked target; told below as any shot of mine
	if(shot.kind != SHOT_NONE && CCoop::TestAimPoint(shot.shooter, const_cast<CVector &>(from), aim)) target = aim;
	switch(shot.kind){
	case SHOT_PED:
		if(CCoop::AvatarShotTarget(shot.shooter, from, aim, shot.range)) target = aim;
		// the pillion's shot along its barrel, told to the other game as any shot of mine
		else if(GamePillionShotTarget(shot.shooter, from, aim, shot.range)){
			target = aim;
			if(!shot.said){
				shot.said = true;
				bool r = fn(from, target, point, entity, a, b, c, d, e, f, g, h);
				CCoop::PlayerShot(target);
				return r;
			}
		}else if(shot.shooter == me && !shot.said){
			shot.said = true;
			bool r = fn(from, target, point, entity, a, b, c, d, e, f, g, h);
			CCoop::PlayerShot(target);
			return r;
		}
		break;
	case SHOT_SHOTGUN: {
		int i = shot.pellet++;
		if(CCoop::AvatarShotTarget(shot.shooter, from, aim, shot.range)){	// the other player's pellets fan out around its own shot
			CVector dir(aim.x - from.x, aim.y - from.y, aim.z - from.z), left(-dir.y, dir.x, 0.0f);
			float l = sqrtf(left.x*left.x + left.y*left.y), k = (i - shot.pellets/2) * shotAngle * shot.range;
			if(l > 0.0f){
				left.x /= l;
				left.y /= l;
			}
			target = CVector(aim.x + left.x*k, aim.y + left.y*k, aim.z);
		}else if(i == shot.pellets/2 && shot.shooter == me){
			bool r = fn(from, target, point, entity, a, b, c, d, e, f, g, h);
			CCoop::PlayerShot(target);
			return r;
		}
		break;
	}
	case SHOT_FIRSTPERSON:
		if(shot.shooter == me && !shot.said){
			shot.said = true;
			bool r = fn(from, target, point, entity, a, b, c, d, e, f, g, h);
			CCoop::PlayerShot(target);
			return r;
		}
		break;
	case SHOT_CAR:
		if(myCar && shot.shooter == myCar && !shot.said){
			shot.said = true;
			CCoop::PlayerShot(target);
		}
		break;
	}
	return fn(from, target, point, entity, a, b, c, d, e, f, g, h);
}
template<int N> static bool __cdecl
LineAt(const CVector &from, const CVector &to, CColPoint &point, CEntity *&entity, bool a, bool b, bool c, bool d, bool e, bool f, bool g, bool h)
{
	return Line(lineOrig[N], from, to, point, entity, a, b, c, d, e, f, g, h);
}
template<int N> static void
PlaceLines(void)
{
	lineOrig[N] = (LineFn)patch::Call(lineSites[N], (const void *)&LineAt<N>);
	PlaceLines<N + 1>();
}
template<> void PlaceLines<NLINES>(void) {}

typedef bool (__thiscall *FireFn)(CWeapon *, CEntity *, CVector *);
typedef bool (__thiscall *FireCarFn)(CWeapon *, CVehicle *, bool, bool);
typedef bool (__thiscall *FireProjFn)(CWeapon *, CEntity *, CVector *, float);
typedef bool (__thiscall *FireOneFn)(CWeapon *, CEntity *);
static FireFn fire, fireInstant, fireShotgun;
static FireCarFn fireCar, fireCarInstant;
static FireProjFn fireProj;
static FireOneFn fireSniper, fireM16;

static bool
Shot(int kind, CWeapon *w, CEntity *shooter)	// this Fire* call's shot: the line hooks read it
{
	int was = shot.kind;
	shot.kind = kind;
	shot.shooter = shooter;
	shot.range = Range(w->m_eWeaponType);
	shot.pellet = 0;
	shot.said = false;
	int t = w->m_eWeaponType;
	shot.pellets = t == W_STUBBY ? 5 : 3;
	shotAngle = (t == W_STUBBY ? 18.0f : t == W_SPAS12 ? 6.0f : 9.0f) * 3.14159265f / 180.0f / (shot.pellets - 1);
	return was != SHOT_NONE;
}

static bool __fastcall
FireHook(CWeapon *w, void *, CEntity *shooter, CVector *source)
{
	CoopShotBegin(shooter);	// the shooter's area for the length of the shot (CWeapon::Fire)
	bool fired = fire(w, shooter, source);
	coopShotArea = -1;
	if(fired){
		if(shooter == FindPlayerPed()) CCoop::PlayerFired();
		else if(shooter && shooter->IsPed()) CCoop::PedFired((CPed *)shooter);
	}
	return fired;
}
// the exe runs the police helis' bullet test (CHeli::TestBulletCollision 0x5AC6C0) inside every instant-hit shot (0x5D19FF, 0x5D1CBC,
// 0x5D1EB8, FireM16_1stPerson 0x5CC21C), the avatar's too; co-op does not on those paths, and the shared AvatarShotTarget runs it for the
// avatar inside its HeliWatch: the exe's test brought the heli down first, outside the watch, and the guest got no credit (heli_guest_bullets_down)
typedef bool (__cdecl *HeliBulletFn)(CVector *, CVector *, CVector *, int);
static HeliBulletFn heliBullet;
static bool __cdecl HeliBulletSite(CVector *from, CVector *to, CVector *at, int damage)
{ return shot.kind != SHOT_NONE && CCoop::IsProxy(shot.shooter) ? false : heliBullet(from, to, at, damage); }
static bool __fastcall
FireInstantHook(CWeapon *w, void *, CEntity *shooter, CVector *source)
{
	Shot(SHOT_PED, w, shooter);
	bool r = fireInstant(w, shooter, source);
	shot.kind = SHOT_NONE;
	return r;
}
static bool __fastcall
FireShotgunHook(CWeapon *w, void *, CEntity *shooter, CVector *source)
{
	Shot(SHOT_SHOTGUN, w, shooter);
	bool r = fireShotgun(w, shooter, source);
	shot.kind = SHOT_NONE;
	return r;
}
static bool __fastcall
FireM16Hook(CWeapon *w, void *, CEntity *shooter)
{
	Shot(SHOT_FIRSTPERSON, w, shooter);
	bool r = fireM16(w, shooter);
	shot.kind = SHOT_NONE;
	return r;
}
static bool __fastcall
FireCarInstantHook(CWeapon *w, void *, CVehicle *shooter, bool left, bool right)
{
	Shot(SHOT_CAR, w, shooter);
	bool r = fireCarInstant(w, shooter, left, right);
	shot.kind = SHOT_NONE;
	return r;
}

static bool __fastcall
FireCarHook(CWeapon *w, void *, CVehicle *shooter, bool left, bool right)
{
	CoopShotBegin(shooter->pDriver);
	bool fired = fireCar(w, shooter, left, right);
	coopShotArea = -1;
	if(fired && shooter == FindPlayerVehicle()) CCoop::PlayerFired();
	return fired;
}

static bool __fastcall
FireProjHook(CWeapon *w, void *, CEntity *shooter, CVector *source, float power)
{
	int t = w->m_eWeaponType;
	bool thrown = t == W_GRENADE || t == W_DETGRENADE || t == W_MOLOTOV || t == W_TEARGAS;
	if(thrown && CCoop::IsProxy(shooter)) power = CCoop::AvatarThrowPower();	// the other player's avatar throws with that player's power
	if(thrown && shooter == FindPlayerPed()) CCoop::Threw(power);
	bool fired = fireProj(w, shooter, source, power);
	if(fired && shooter == FindPlayerPed() && t == W_ROCKETLAUNCHER){	// first person: the avatar's rocket flies the same way
		CVector f = Cam().Front, s = source ? *source : shooter->GetPosition();
		float r = Range(t) * 10.0f;
		CCoop::PlayerShot(CVector(s.x + f.x*r, s.y + f.y*r, s.z + f.z*r));
	}
	return fired;
}

static bool __fastcall
FireSniperHook(CWeapon *w, void *, CEntity *shooter)
{
	bool fired = fireSniper(w, shooter);
	if(fired && shooter == FindPlayerPed()){	// the camera's line, as the original's bullet flies
		CVector s = Cam().Source, d = Cam().Front;
		float l = sqrtf(d.x*d.x + d.y*d.y + d.z*d.z), r = Range(w->m_eWeaponType);
		if(l > 0.0f) CCoop::PlayerShot(CVector(s.x + d.x/l*r, s.y + d.y/l*r, s.z + d.z/l*r));
	}
	return fired;
}

// --- cars
// a script just warped the player into a car (CCoop::exitKeyHeldAtWarp) while the exit key, which also skips
// cutscenes, is still down, or the held key stole the driver's seat: the key is ignored until let go (else the player
// gets straight back out). CPlayerInfo::Process's two reads of it
// (0x4BD730 ExitVehicleJustDown, 0x4BD743 GetExitVehicle)
static bool ExitKeyFilter(bool down)
{
	if(!CCoop::exitKeyHeldAtWarp) return down;
	static bool said;	// one line a press, not one a frame
	CPad *p = CPad::GetPad(0);
	if(!exe::PadGetExitVehicle(p) && !exe::PadExitVehicleJustDown(p))
		CCoop::exitKeyHeldAtWarp = said = false;
	else if(down){
		if(!said) printf("[COOP] exit key still down from before the script's warp into the car or the steal: ignored\n");
		said = true;
		down = false;
	}
	return down;
}
// CPad::ExitVehicleJustDown
static bool __fastcall
ExitJustDownHook(CPad *p)
{
	return ExitKeyFilter(exe::PadExitVehicleJustDown(p));
}
// CPad::GetExitVehicle
static bool __fastcall
ExitHeldHook(CPad *p)
{
	return ExitKeyFilter(exe::PadGetExitVehicle(p));
}
// CPlayerInfo::Process, the enter key beside a car: the seat rule decides driver or passenger (its SetObjective(ENTER_CAR_AS_DRIVER) call)
bool GameIsGuestTaxiMirror(CVehicle *v);	// own.cpp
static void __fastcall EnterHook(CPed *ped, void *, int, void *v)
{
	// guest: the shortcut taxi the host made for it: the back seat, never the driver's
	if(GameIsGuestTaxiMirror((CVehicle *)v)){
		ped->SetObjective((eObjective)17, v);
		printf("[COOP] shortcut taxi: my enter key, a passenger entry\n");
	}
	else CCoop::EnterObjective(ped, (CVehicle *)v);
}
// a boat has one passenger seat (co-op; the exe gives every boat none, CVehicleModelInfo::GetMaximumNumberOfPassengersFromNumberOfDoors
// 0x578A70): the other player rides along in the boat its player drives.
typedef int (__cdecl *MaxPassFn)(int);
static MaxPassFn maxPass;
static int __cdecl MaxPassHook(int id)
{
	int n = maxPass(id);
	void *mi = id >= 0 ? CModelInfo::ms_modelInfoPtrs[id] : nil;
	return n == 0 && mi && ((CVehicleModelInfo *)mi)->m_vehicleType == VEHICLE_TYPE_BOAT ? 1 : n;
}
// co-op: the enter key on a boat's deck while someone drives it takes the passenger seat (the exe's SetSeekBoatPosition call at 0x4BD9A9)
typedef void (__thiscall *SeekBoatFn)(CPed *, CVehicle *);
static SeekBoatFn seekBoat;
static void __fastcall
SeekBoatHook(CPed *p, void *, CVehicle *boat)
{
	if(!CCoop::BoardBoatAsPassenger(p, boat)) seekBoat(p, boat);
}
// co-op's car search also takes a boat someone drives up to 4 m below the player (the exe: 2 m either way, so from a jetty the boat at
// the water was never found). When the exe found nothing and the player is not on a boat, the nearest such boat within 10 m is the
// car: at 0x4BDBCC (`cmp dword [esp+0x44],0`: the car found; [esp+0x18] we-are-on-a-boat; [ebx] the player ped)
static void __cdecl DrivenBoatNear(CPed *ped, CVehicle **found)
{
	if(*found || !CCoop::IsLinked() || !ped) return;
	CVector at = ped->GetPosition();
	float best = 10.0f;
	auto *pool = CPools::GetVehiclePool();
	for(int i = 0; i < pool->GetSize(); i++){
		CVehicle *v = pool->GetSlot(i);
		if(!v || VehicleType(v) != 1 || !v->pDriver || v->pDriver == ped) continue;	// a boat
		CVector c = v->GetPosition();
		float d = (CVector2D(c) - CVector2D(at)).Magnitude();
		if(d < best && c.z < at.z && at.z - 4.0f < c.z){
			best = d;
			*found = v;
		}
	}
}
static __declspec(naked) void BoatSearchStub(void)
{
	__asm {
		pushad
		cmp dword ptr [esp + 0x3C], 0
		jne skip
		lea eax, [esp + 0x68]
		push eax
		push dword ptr [ebx]
		call DrivenBoatNear
		add esp, 8
	skip:
		popad
		cmp dword ptr [esp + 0x48], 0
		ret
	}
}
// co-op: the enter key at a boat someone drives boards it as a passenger (the exe does nothing). Its `cmp dword [eax+0x1A8],0` (eax the boat,
// [ebx] the player ped; jne skips) becomes a call that boards first and leaves the same flags
static void __cdecl BoatBoard(CPed *ped, CVehicle *boat) { if(boat->pDriver) CCoop::BoardBoatAsPassenger(ped, boat); }
static __declspec(naked) void BoatBoardStub(void)
{
	__asm {
		pushad
		push eax
		push dword ptr [ebx]
		call BoatBoard
		add esp, 8
		popad
		cmp dword ptr [eax + 0x1A8], 0
		ret
	}
}

// CPlayerInfo::FindClosestCarSectorList skips cars without collision, a guest's mirrors excepted. The exe's `mov al,[ebx+0x51]; and al,1`
// (ebx the car, a je after it) becomes a call here: al and the zero flag say "has collision or is a mirror", every other register kept
static int __cdecl CarEnterable(CEntity *e) { return e->bUsesCollision || CCoop::IsMirror(e); }
static __declspec(naked) void CarSearchStub(void)
{
	__asm {
		pushad
		push ebx
		call CarEnterable
		add esp, 4
		mov [esp + 28], eax
		popad
		test al, al
		ret
	}
}

typedef void (__thiscall *VehFn)(CVehicle *);
typedef void (__thiscall *BlowFn)(CVehicle *, CEntity *);
typedef void *(__thiscall *VehDtorFn)(CVehicle *);
static VehFn autoControl;
static BlowFn autoBlowUp, boatBlowUp, bikeBlowUp;
static VehDtorFn vehDtor;

// CAutomobile::ProcessControl gives the car the guest drives the guest's pedals, steering, horn and siren. The exe reads no pad for a
// driver that is not a player ped, and what its horn code took from pad 0 is replaced here, after the step
// The exe reads pad 0 for any STATUS_PLAYER car, and this game's copy of the other player's car is one: its pad is blank for that car's
// step. Else the fire button of one player fired the other's Hunter or Sea Sparrow (real rockets, the kills pinned on the guest) and a
// passenger's horn key sounded the driver's car and flipped its siren on this screen only.
// pad 0 as it was before the blank, while the blank stands: a passenger's drive-by (DriveBy) and car gun (RunGun, veh.cpp) inside the step read it
static uint8 padKept[sizeof(CPad)];
static bool padBlanked;
// the real pad 0 back for a call inside the step, and the same call again to blank it after; nothing while no blank stands
void
SwapKeptPad(void)
{
	if(!padBlanked) return;
	uint8 now[sizeof(CPad)];
	CPad *pad0 = CPad::GetPad(0);
	memcpy(now, pad0, sizeof(now));
	memcpy(pad0, padKept, sizeof(padKept));
	memcpy(padKept, now, sizeof(padKept));
}
bool CannonAimed(CVehicle *v);	// sync.cpp
static void __fastcall AutoControlHook(CVehicle *v)
{
	CPad *pad0 = CPad::GetPad(0);
	bool blank = CCoop::IsLinked() && v->GetStatus() == STATUS_PLAYER && !CCoop::LocalPlayerDrives(v);
	if(blank){
		CCoop::KeysNotMine(v, "horn");
		memcpy(padKept, pad0, sizeof(padKept));
		memset(&pad0->NewState, 0, sizeof(pad0->NewState));
		memset(&pad0->OldState, 0, sizeof(pad0->OldState));
		memset(pad0->bHornHistory, 0, sizeof(pad0->bHornHistory));
	}
	padBlanked = blank;
	// the mouse on the cannon does not steer the truck too (the menu's mouse steering)
	uint8 &noMouseSteer = *(uint8 *)ADDR_CVehicle_m_bDisableMouseSteering, was = noMouseSteer;
	if(CannonAimed(v)) noMouseSteer = 1;
	autoControl(v);
	noMouseSteer = was;
	padBlanked = false;
	if(blank) memcpy(pad0, padKept, sizeof(padKept));
	if(CCoop::PrepareGuestPad(v)){
		CCoop::GuestCarPedals(v);
		CCoop::GuestHornState(v);
	}
}
static void *__fastcall
VehDtorHook(CVehicle *v)
{
	CCoop::VehicleDeleted(v);
	return vehDtor(v);
}
static void __fastcall
AutoBlowUpHook(CVehicle *v, void *, CEntity *by)
{
	if(!CCoop::BlowUpBlocked(v, __builtin_return_address(0))) autoBlowUp(v, by);
}
static void __fastcall
BoatBlowUpHook(CVehicle *v, void *, CEntity *by)
{
	if(!CCoop::BlowUpBlocked(v, __builtin_return_address(0))) boatBlowUp(v, by);
}
static void __fastcall
BikeBlowUpHook(CVehicle *v, void *, CEntity *by)
{
	if(!CCoop::BlowUpBlocked(v, __builtin_return_address(0))) bikeBlowUp(v, by);
}

typedef void (__cdecl *SeatFn)(void *, void *);
static SeatFn pedSetInCar;
static void __cdecl SeatHook(void *anim, void *arg)	// CPed::PedSetInCarCB, after a passenger was given the seat behind its door
{
	CPed *ped = (CPed *)arg;
	CVehicle *v = ped->m_pMyVehicle;
	bool passenger = v && ped->m_objective == 17;	// OBJECTIVE_ENTER_CAR_AS_PASSENGER
	pedSetInCar(anim, arg);
	// only when the callback seated it (co-op calls it there): it returns early for a ped no longer entering, and seating that one anyway
	// left the player in a seat outside the car (the intro, skipped, waited for good)
	if(passenger && ped->bInVehicle && ped->m_pMyVehicle == v) CCoop::PassengerSeated(ped, v);
}

// --- explosions (CExplosion::AddExplosion; VC 1.0 has the sound flag, no radius)
typedef bool (__cdecl *ExplFn)(CEntity *, CEntity *, int, const CVector &, uint32, bool);
static ExplFn addExplosion;
static bool __cdecl ExplHook(CEntity *victim, CEntity *culprit, int type, const CVector &pos, uint32 life, bool sound)
{
	// 2: a rocket. The host's rocket or grenade, flown here by its avatar: the blast is the host's event
	if(CCoop::IsGuest() && culprit && (CCoop::IsProxy(culprit) || (type == 2 && CCoop::HostGunship(culprit)))){
		printf("[COOP] the avatar's projectile ends here without a blast (the host's comes as an event)\n");
		return false;
	}
	if(!addExplosion(victim, culprit, type, pos, life, sound)) return false;
	CCoop::OnExplosion((eExplosionType)type, pos, culprit);
	return true;
}

// --- the AI's player (CWorld::Process around each moving entity's ProcessControl, both loops)
static CEntity *aiEntity;	// the entity whose ProcessControl runs (the police heli's shot needs its heli)
static void __cdecl AiStep(CEntity *e)
{
	CCoop::HealNaNMirrorEntity(e);
	CCoop::AiBegin(e);
	aiEntity = e;
	((void (__thiscall *)(CEntity *))(*(void ***)e)[8])(e);	// ProcessControl
	aiEntity = nullptr;
	CCoop::AiEnd();
}
// the exe's `mov ecx,ebx; mov edi|ebp,[ecx]; call [edi|ebp+0x20]`: the same register holds the vtable afterwards, as there
static __declspec(naked) void AiStepEdi(void) { __asm { push ebx
	call AiStep
	add esp, 4
	mov edi, [ebx]
	ret } }
static __declspec(naked) void AiStepEbp(void) { __asm { push ebx
	call AiStep
	add esp, 4
	mov ebp, [ebx]
	ret } }

// --- the guest's vehicle on the host reads pad 1, a blank one (CAutomobile/CBike/CBoat::ProcessControl, STATUS_PLAYER): the
// exe's `push 0; call [reg+0x48]` (ProcessControlInputs of pad 0) in each, the vehicle in ecx. Its pedals and steering come as state.
// A boat steers and fires its guns on its driver's game only (a passenger's pad did both on its copy).
static void ControlInputs(CVehicle *v, int pad) { ((void (__thiscall *)(CVehicle *, int))(*(void ***)v)[18])(v, pad); }
static void __fastcall CarInputs(CVehicle *v)
{
	if(CCoop::PrepareGuestPad(v)){
		ControlInputs(v, 1);
		CCoop::GuestCarPedals(v);
		GameGearGuard(v);	// before this ProcessControl's CalculateDriveAcceleration
	}
	else if(CCoop::LocalPlayerDrives(v)) ControlInputs(v, 0);	// a pillion's stick steered the driver's bike on its own copy
}
static void __fastcall BoatInputs(CVehicle *v)
{
	bool guest = CCoop::PrepareGuestPad(v);
	if(guest || CCoop::LocalPlayerDrives(v)) ControlInputs(v, guest ? 1 : 0);
	if(guest) CCoop::GuestCarPedals(v);
}
// CVehicle::DoFixedMachineGuns
static void __fastcall
BoatGuns(CVehicle *v)
{
	if(!CCoop::PrepareGuestPad(v) && CCoop::LocalPlayerDrives(v)) exe::VehicleDoFixedMachineGuns(v);
}

// --- flying (CVehicle::FlyingControl reads CCoop::DriverPad for a STATUS_PLAYER heli or plane: this game's copy of the other
// player's reads a blank pad). The hook on 0x5B54C0 names the vehicle for the exe's 24 `call CPad::GetPad` inside it
static CVehicle *flyV;
// 0x5B57E7 call to CPad::GetPad in CVehicle::FlyingControl (0x5B54C0)+0x327; 0x5B5A7E call to CPad::GetPad in CVehicle::FlyingControl
// (0x5B54C0)+0x5BE; 0x5B5AA8 call to CPad::GetPad in CVehicle::FlyingControl (0x5B54C0)+0x5E8; 0x5B5AD2 call to CPad::GetPad in
// CVehicle::FlyingControl (0x5B54C0)+0x612; 0x5B5B1B call to CPad::GetPad in CVehicle::FlyingControl (0x5B54C0)+0x65B; 0x5B5D9E call to
// CPad::GetPad in CVehicle::FlyingControl (0x5B54C0)+0x8DE; 0x5B5DB0 call to CPad::GetPad in CVehicle::FlyingControl (0x5B54C0)+0x8F0;
// 0x5B616A call to CPad::GetPad in CVehicle::FlyingControl (0x5B54C0)+0xCAA; 0x5B6190 call to CPad::GetPad in CVehicle::FlyingControl
// (0x5B54C0)+0xCD0; 0x5B6A37 call to CPad::GetPad in CVehicle::FlyingControl (0x5B54C0)+0x1577; 0x5B6A49 call to CPad::GetPad in
// CVehicle::FlyingControl (0x5B54C0)+0x1589 0x5B6E42 call to CPad::GetPad in CVehicle::FlyingControl (0x5B54C0)+0x1982; 0x5B6E6C call
// to CPad::GetPad in CVehicle::FlyingControl (0x5B54C0)+0x19AC; 0x5B6E98 call to CPad::GetPad in CVehicle::FlyingControl
// (0x5B54C0)+0x19D8; 0x5B6EBE call to CPad::GetPad in CVehicle::FlyingControl (0x5B54C0)+0x19FE; 0x5B6EDB call to CPad::GetPad in
// CVehicle::FlyingControl (0x5B54C0)+0x1A1B; 0x5B6F24 call to CPad::GetPad in CVehicle::FlyingControl (0x5B54C0)+0x1A64; 0x5B6F35 call
// to CPad::GetPad in CVehicle::FlyingControl (0x5B54C0)+0x1A75; 0x5B6F5F call to CPad::GetPad in CVehicle::FlyingControl
// (0x5B54C0)+0x1A9F; 0x5B6F85 call to CPad::GetPad in CVehicle::FlyingControl (0x5B54C0)+0x1AC5; 0x5B6FA2 call to CPad::GetPad in
// CVehicle::FlyingControl (0x5B54C0)+0x1AE2; 0x5B6FCC call to CPad::GetPad in CVehicle::FlyingControl (0x5B54C0)+0x1B0C; 0x5B7015 call
// to CPad::GetPad in CVehicle::FlyingControl (0x5B54C0)+0x1B55; 0x5B7041 call to CPad::GetPad in CVehicle::FlyingControl
// (0x5B54C0)+0x1B81
static const uint32 (&flySites)[24] = SITES_CVehicle_FlyingControl_GetPad_calls;
static CPad *__cdecl
FlyPad(int n)
{
	return CPad::GetPad(flyV && flyV->GetStatus() == STATUS_PLAYER ? CCoop::DriverPad(flyV) : n);
}
typedef void (__thiscall *FlyFn)(CVehicle *, int);
static FlyFn flyOrig;
static void __fastcall
FlyHook(CVehicle *v, void *, int model)
{
	CVehicle *was = flyV;
	flyV = v;
	flyOrig(v, model);
	flyV = was;
}

// --- a vehicle's fixed guns (CVehicle::FireFixedMachineGuns, 0x5C8E40): each round is its player's hit on the guest (FixedGunBegin/End
// around the two FireOneInstantHitRound calls), and the shot sound's call is followed by the notice that draws the pair on the other side
static CVehicle *gunsV;
typedef void (__thiscall *GunsFn)(CVehicle *);
static GunsFn fixedGuns;
static void __fastcall
FixedGunsHook(CVehicle *v)
{
	CVehicle *was = gunsV;
	gunsV = v;
	fixedGuns(v);
	gunsV = was;
}
typedef void (__cdecl *RoundFn)(CVector *, CVector *, int);
static RoundFn oneRound;
static void __cdecl
RoundHook(CVector *a, CVector *b, int dmg)
{
	CCoop::FixedGunBegin(gunsV);
	oneRound(a, b, dmg);
	CCoop::FixedGunEnd();
}
typedef void (__thiscall *ShotSoundFn)(void *, int, int, float);
static ShotSoundFn gunSound;
static void __fastcall GunSoundHook(void *dm, void *, int e, int snd, float vol)
{
	gunSound(dm, e, snd, vol);
	if(gunsV){
		CCoop::BoatGunFired(gunsV);
		CCoop::VehGunFired(gunsV, 1, nil);
	}
}

// FireOneInstantHitRound's damage calls name nobody as the attacker; co-op names CCoop::FixedGunShooter() (the guest's player for the
// rounds of the boat it drives: its hits then go to the host). Ped at 0x5C9DBE, vehicle at 0x5C9EFB
static PedDamageFn roundPed;
static VehDamageFn roundVeh;
static bool __fastcall
RoundPedHit(CPed *p, void *, CEntity *by, int w, float d, int piece, uint8 dir)
{
	return roundPed(p, CCoop::FixedGunShooter(), w, d, piece, dir);
}
static void __fastcall
RoundVehHit(CVehicle *v, void *, CEntity *by, int w, float d, float x, float y, float z)
{
	roundVeh(v, CCoop::FixedGunShooter(), w, d, x, y, z);
}

// --- drive-by (CAutomobile/CBike/CBoat::DoDriveByShootings). The exe's drive-by is the driver's alone. The shooter is the local
// player in any seat (CCoop::DriveByShooter): a passenger takes the driver's place for the call and leans out of its own side only (rear
// left: left; the others: right); a driver with the other player in the front seat (mayFire false) shoots out of the left only.
// The look flags are CCam's at +8 (left) and +9 (right).
// --- police helis (CHeli::UpdateHelis, GenerateHeli, ProcessControl): the guest's stars call helis too, a new one goes to the
// player that needs it, one stays when only the host goes below the sea, and its shot is logged and seen by the guest
// for CWanted::NumOfHelisRequired (thiscall, the host's wanted)
static int __fastcall
HelisNeeded(void *, void *)
{
	return CCoop::HelisRequired();
}
// GenerateHeli's FindPlayerCoors
static CVector *__cdecl
HeliCoors(CVector *out)
{
	*out = CCoop::HeliTarget();
	return out;
}
typedef CVector *(__cdecl *CoorsFn)(CVector *);
static CoorsFn playerCoors;
static CVector *__cdecl
HeliKeepCoors(CVector *out)
{
	playerCoors(out);
	if(CCoop::GuestKeepsHelis() && out->z < -2.0f) out->z = 0.0f;
	return out;
}
// CStreaming::StreamVehiclesAndPeds: the law models either player's stars need (SWAT, FBI, army, helis, Vice squad), each a call on the host's CWanted
// Without stars, StreamVehiclesAndPeds drops SWAT, FBI and army (cancelling a request still loading) unless their vehicle is loaded: co-op
// keeps the ped model while a mirror waits for it or stands here (CCoop::MirrorWantsModel). The exe reads the vehicle's load state
// (a byte, 1 = loaded) to decide; it reads ours instead, set just before from that byte or the mirror's wish (a SWAT rider of a host's
// bike, with a ped randomizer: never loaded on the guest, the bike would ride on empty).
static unsigned char keepSwat, keepFbi, keepArmy;
static unsigned char
KeepLaw(uintptr_t vehLoaded, int pedModel)
{
	return *(unsigned char *)vehLoaded == 1 || CCoop::MirrorWantsModel(pedModel) ? 1 : 0;
}
// enforcer's state, MI_SWAT
static bool __fastcall
SwatNeeded(void *, void *)
{
	keepSwat = KeepLaw(ADDR_keepSwat_orig, 2);
	return CCoop::LawRequired(&CWanted::AreSwatRequired);
}
// fbiranch, MI_FBI
static bool __fastcall
FbiNeeded(void *, void *)
{
	keepFbi = KeepLaw(ADDR_keepFbi_orig, 3);
	return CCoop::LawRequired(&CWanted::AreFbiRequired);
}
// rhino, MI_ARMY
static bool __fastcall
ArmyNeeded(void *, void *)
{
	keepArmy = KeepLaw(ADDR_keepArmy_orig, 4);
	return CCoop::LawRequired(&CWanted::AreArmyRequired);
}
// The exe's ChoosePoliceCarModel makes a vice squad Cheetah only 120 s of game time after the last one (the first: 120 s after the game
// started), with the Cheetah and the cycle's pair of vice cops loaded. COOP_COPLOG says which of these holds a vice squad back;
// COOP_VICEDUE (test only) makes the first one due at once, as in a world that has run two minutes.
static const uint32 VICE_SPACING_MS = 120000;	// the exe's spacing of vice squad Cheetahs (0x426870)
static const int VICE_FIRST_COP_MODEL = 97;	// the vice cops, two a cycle from here (StreamVehiclesAndPeds requests 0x61 at 0x409180)
static const int VICE_CYCLES = 4;	// MiamiViceCycle's values (the exe's switch at 0x409452)
static const bool viceLog = LogEnv("COOP_COPLOG") != nil;
static const bool viceDueTest = TestEnv("COOP_VICEDUE") != nil;
static bool viceDueSet;	// COOP_VICEDUE done (test only, once a process)
// While the vice squad is required, StreamVehiclesAndPeds first makes all eight vice cops deletable, which cancels a cop still queued or
// being read (RemoveModel), then asks for the cycle's pair again (while no vice cop is about). A read is taken up two frames after it
// starts, so the pair loads only when the exe skips that pass in between (five models queued, a cutscene): a quiet stream around the
// host cancelled it every frame for the whole of a 150 s chase of the guest. While the guest's stars need the squad, the pair's cancel
// is skipped (ViceCopDeletable): the request the exe renews at once stands and completes. Once no player needs it the exe's other
// branch makes the Cheetah and every vice cop deletable, so nothing is held for nobody.
static bool viceKeepPair;	// this pass: the guest needs the squad and the exe asks for the cycle's pair again
enum ViceLogStage { VICELOG_NONE, VICELOG_KEPT, VICELOG_RELEASING };
static ViceLogStage viceLogStage;	// COOP_COPLOG: the keep was said; the exe's release ran once and is to be said
static int
ViceCycleCop(void)
{
	return VICE_FIRST_COP_MODEL + 2*Clamp(*(int32 *)ADDR_CCarCtrl_MiamiViceCycle, 0, VICE_CYCLES - 1);
}
static void
ViceStateLog(const char *what)
{
	int cop = ViceCycleCop();
	CStreamingInfo *info = &CStreaming::Info(0);
	int kept = 0;	// vice cops of any cycle the streamer may not drop
	for(int m = VICE_FIRST_COP_MODEL; m < VICE_FIRST_COP_MODEL + 2*VICE_CYCLES; m++)
		if(info[m].m_flags & STREAMFLAGS_DONT_REMOVE) kept++;
	printf("[COOP] vice squad %s: Cheetah load state %d flags %d, cops %d %d load state %d %d flags %d %d, vice cops kept %d of %d\n",
		what, info[MI_VICECHEE].m_loadState, info[MI_VICECHEE].m_flags, cop, cop + 1, info[cop].m_loadState, info[cop + 1].m_loadState,
		info[cop].m_flags, info[cop + 1].m_flags, kept, 2*VICE_CYCLES);
}
typedef void (__cdecl *RemoveModelFn)(int32);
static RemoveModelFn viceRemove;
static void __cdecl
ViceCopDeletable(int32 id)
{
	int cop = ViceCycleCop();
	if(viceKeepPair && (id == cop || id == cop + 1)) return;
	viceRemove(id);
}
static bool __fastcall
ViceNeeded(void *, void *)
{
	viceKeepPair = false;
	if(!CCoop::LawRequired(&CWanted::AreMiamiViceRequired)){
		if(viceLogStage == VICELOG_RELEASING){	// the exe's release ran on the last pass
			ViceStateLog("no longer needed: released");
			viceLogStage = VICELOG_NONE;
		}else if(viceLogStage == VICELOG_KEPT) viceLogStage = VICELOG_RELEASING;
		return false;
	}
	viceKeepPair = *(int32 *)ADDR_CPopulation_NumMiamiViceCops == 0 && CCoop::GuestLawRequired(&CWanted::AreMiamiViceRequired);
	if(viceLog && viceKeepPair && viceLogStage != VICELOG_KEPT){
		ViceStateLog("for the guest's stars: the cycle's cops kept requested");
		viceLogStage = VICELOG_KEPT;
	}
	uint32 &last = *(uint32 *)ADDR_CCarCtrl_LastTimeMiamiViceGenerated;
	uint32 now = CTimer::GetTimeInMilliseconds();
	if(viceDueTest && !viceDueSet){
		last = now - VICE_SPACING_MS - 1;	// unsigned, as the exe compares it: due even in a world younger than the spacing
		viceDueSet = true;
		printf("[COOP] test: the vice squad is due at once\n");
	}
	static uint32 said;	// (a log throttle)
	if(viceLog && CoopEveryAt(NowMs(), said, 10000)){
		int32 cycle = *(int32 *)ADDR_CCarCtrl_MiamiViceCycle, cop = VICE_FIRST_COP_MODEL + 2*Clamp(cycle, 0, 3);
		printf("[COOP] vice squad asked for: game time %u ms, due after %u (the last at %u + %u), cycle %d, Cheetah loaded %d, "
			"its cops %d %d loaded %d %d\n", now, last + VICE_SPACING_MS, last, VICE_SPACING_MS, cycle,
			(int)CStreaming::HasModelLoaded(MI_VICECHEE), cop, cop + 1, (int)CStreaming::HasModelLoaded(cop),
			(int)CStreaming::HasModelLoaded(cop + 1));
	}
	return true;
}
static RoundFn heliRound;
static void __cdecl HeliRound(CVector *a, CVector *b, int dmg)
{
	if(aiEntity){
		CCoop::HeliShot(aiEntity);
		CCoop::VehGunFired((CVehicle *)aiEntity, 2, b);
	}
	heliRound(a, b, dmg);
}

static VehFn driveBy[3];	// the calls in CAutomobile, CBike and CBoat::ProcessControl
void GameSeatDriveByPose(CPed *p);	// coop_game.cpp
// The exe's drive-by starts every shot at the car model's front seat (the bullet, what it hits, the flash and the smoke). A shooter on the
// back seat (seat 1 up): the model's front seat is the back one for the length of the call.
static void SwapSeatPos(CVehicle *v)
{
	CVector *at = ((CVehicleModelInfo *)CModelInfo::GetModelInfo(v->GetModelIndex()))->m_positions;
	CVector front = at[CAR_POS_FRONTSEAT];
	at[CAR_POS_FRONTSEAT] = at[CAR_POS_BACKSEAT];
	at[CAR_POS_BACKSEAT] = front;
}
static void DriveBy(VehFn fn, CVehicle *v)
{
	CCoop::UnswapPlayer();
	int seat;
	bool mayFire;
	CPed *me = CCoop::DriveByShooter(v, seat, mayFire);
	// the pillion's or car passenger's free aim owns the drive-by pose (the exe's drive-by blended it out every frame)
	if(me && me == FindPlayerPed() && GamePillionAiming()) me = nil;
	// a seated player undressed by a replayed UNDRESS_CHAR has no clump until its DRESS_CHAR: the exe reads its anims
	if(me && me->m_rwObject){
		CCam *cam = &TheCamera.Cams[TheCamera.ActiveCam];
		bool &left = CamLookingLeft(cam), &right = CamLookingRight(cam), wasLeft = left, wasRight = right;
		CPed *driver = v->pDriver, *front = v->pPassengers[0];
		if(!mayFire || seat == 1) right = false;
		else if(seat >= 0) left = false;
		if(seat >= 0){
			v->pDriver = me;
			v->pPassengers[0] = nil;
		}
		// a car passenger's car is not its to drive, so the car's step blanked pad 0 (AutoControlHook): the call gets the real pad back,
		// else the fire button never reads down
		if(seat >= 0) SwapKeptPad();
		if(seat >= 1) SwapSeatPos(v);
		fn(v);
		if(seat >= 1) SwapSeatPos(v);
		if(seat >= 0) SwapKeptPad();
		v->pDriver = driver;
		v->pPassengers[0] = front;
		left = wasLeft;
		right = wasRight;
		if(seat == 0 || seat == 2) GameSeatDriveByPose(me);	// a right seat's lean is its own (coop_game.cpp)
	}
	CCoop::ReswapPlayer();
}
static void __fastcall DriveByAuto(CVehicle *v) { DriveBy(driveBy[0], v); }
static void __fastcall DriveByBike(CVehicle *v) { DriveBy(driveBy[1], v); }
static void __fastcall DriveByBoat(CVehicle *v) { DriveBy(driveBy[2], v); }

// --- fists and bats spare a ped of the shooter's own type (CWeapon::FireMelee; co-op lets the avatar be hit), and the avatar is a male
// civilian: for the call it is of another type, so a civilian's blow hurts it as it would the player.
typedef bool (__thiscall *MeleeFn)(CWeapon *, CEntity *, CVector *);
static MeleeFn melee;
CEntity *meleeBy;	// who strikes just now, and with what: sync.cpp's VehicleDamageHook
int meleeWeapon;
static bool __fastcall MeleeHook(CWeapon *w, void *, CEntity *shooter, CVector *src)
{
	meleeBy = shooter;
	meleeWeapon = w->m_eWeaponType;
	CPed *a = nil;
	if(shooter && shooter->IsPed())
		for(int i = 0; i < PedNumNearPeds(shooter) && i < 10 && !a; i++){	// its near peds
			CPed *p = PedNearPed(shooter, i);
			if(p && p != shooter && CCoop::IsProxy(p) && p->m_nPedType == ((CPed *)shooter)->m_nPedType) a = p;
		}
	uint32 type = a ? a->m_nPedType : 0;
	if(a) a->m_nPedType = type + 1;
	bool r = melee(w, shooter, src);
	if(a) a->m_nPedType = type;
	meleeBy = nil;
	return r;
}

// test only (COOP_NOSOUND, set by asi-run.sh for a game without a sound driver): a mission sample never ends there and a script
// waiting for one holds its player's controls: every sample is finished at once (cDMAudio::IsMissionAudioSampleFinished's call of
// cAudioManager's, 0x5F97A1)
typedef bool (__thiscall *AudioDoneFn)(void *, uint8);
static AudioDoneFn audioDone;
static bool __fastcall AudioDoneHook(void *am, void *, uint8 slot) { return true; }
// call to 0x5DAE30 in cDMAudio::ClearMissionAudio
void
GameNoSoundHook(void)
{
	if(TestEnv("COOP_NOSOUND")){
		patch::Begin("test: no sound driver");
		audioDone = (AudioDoneFn)patch::Call(SITE_AudioDoneHook_call, AudioDoneHook);
		patch::End();
	}
}

// --- one-shot sounds: cDMAudio::CreateOneShotScriptObject never frees a sound object no audio slot took (co-op's FIX): co-op keeps far
// more entities with sounds, and the pool of script objects filled in a long gunfight. Its call of cAudioManager::CreateEntity
// (0x5F9A25) frees the object when no slot took it (cAudioScriptObject::operator delete 0x5F9450). The exe already checks the pool.
typedef int (__thiscall *EntityFn)(void *, int, void *);
static EntityFn createEntity;
static int __fastcall OneShotEntity(void *am, void *, int type, void *o)
{
	int e = createEntity(am, type, o);
	if(e < 0) exe::AudioScriptObjectDelete(o);
	return e;
}

// --- the other player's sounds the exe plays for its own player alone
// A blow's one-off sound (0x5525D0): CPed::FightStrike and CWeapon::FireMelea call it only when the striking ped is FindPlayerPed,
// so the other player heard none of the host's punches, knife swings and the like. Forwarded as EVG_MELEEBLOW; its copy calls the
// same helper, whose own listener-distance check and one-a-second throttle decide as they would for a real player standing there.
typedef void (__cdecl *BlowSoundFn)(float, float, float, float);
static BlowSoundFn blowSound;
static void __cdecl
BlowSoundHook(float x, float y, float z, float radius)
{
	blowSound(x, y, z, radius);
	CVector at(x, y, z);
	CCoop::MeleeBlow(at, radius);
}

// A pickup's collect sound: the exe plays it as cDMAudio::PlayFrontEndSound out of CPickups::GivePlayerGoodiesWithPickUpMI (the
// hidden package's 0x52 and the rest). Forwarded as EVG_PICKUPSOUND, its copy plays the same frontend sound. The return address
// tells the caller: the goodies function spans up to CPickups::CreateSomeMoney, a weapon's and the money's sounds come out of
// CPickup::Update (volume: the weapon), and no other PlayFrontEndSound is forwarded (the
// menus and the big messages keep theirs to themselves).
typedef void (__thiscall *FrontEndSoundFn)(void *, uint16, uint32);
static FrontEndSoundFn frontEndSound;
static void __fastcall
FrontEndSoundHook(void *dma, void *, uint16 sound, uint32 volume)
{
	uintptr_t ret = (uintptr_t)_ReturnAddress();
	frontEndSound(dma, sound, volume);
	if((ret >= FN_CPickups_GivePlayerGoodiesWithPickUpMI && ret < FN_CPickups_CreateSomeMoney)
		|| (ret >= FN_CPickup_Update && ret < FN_CPickups_RemovePickUp)) CCoop::PickupSound(sound, volume);
}

// the other game's blow sound (GameEvent EVG_MELEEBLOW)
void
GameMeleeBlow(const EvGame &g)
{
	float radius;
	*(int32 *)&radius = g.i[0];
	static uint32 said;
	if(CoopEveryAt(NowMs(), said, 1000)) printf("[COOP] the other player's blows land here too: their sounds play (at %.1f %.1f %.1f)\n", g.f[0], g.f[1], g.f[2]);
	blowSound(g.f[0], g.f[1], g.f[2], radius);
}

// the other game's pickup's collect sound (GameEvent EVG_PICKUPSOUND)
void
GamePickupSound(const EvGame &g)
{
	printf("[COOP] the other player picked a pickup (sound %d): its sound plays here\n", g.i[0]);
	exe::DMAudioPlayFrontEndSound((void *)ADDR_cDMAudio, (uint16)g.i[0], g.i[1]);
}

// What co-op cannot run without (game.cpp opens the core feature around this)
void
GameCoreEngineHooks(void)
{
	pedDamage = (PedDamageFn)patch::Hook(FN_CPed_InflictDamage, PedDamageHook, 6);	// CPed::InflictDamage
	pedBump = (PedBumpFn)patch::Hook(FN_CPed_CollideWithPed, PedBumpHook, 5);	// CPed::CollideWithPed
	// fld [abs]: moves as it is
	fightStrike = (FightStrikeFn)patch::Hook(FN_CPed_FightStrike, FightStrikeHook, 6);
	// always: a blow that lands is seen (the guest's avatar, FightStrikeHook); and test only (COOP_DAMAGETRACE): the fist fight, step by step
	fightHit = (FightHitFn)patch::Hook(FN_CPed_FightHitPed, FightHitHook, 6);
	if(TestEnv("COOP_DAMAGETRACE")) damageTrace = true;
	vehDamage = (VehDamageFn)patch::Hook(FN_CVehicle_InflictDamage, VehDamageHook, 5);	// CVehicle::InflictDamage
	addExplosion = (ExplFn)patch::Hook(FN_CExplosion_AddExplosion, ExplHook, 5);	// CExplosion::AddExplosion
	autoControl = (VehFn)patch::Hook(0x593030, AutoControlHook, 6);	// fld [abs]
	// CVehicle's destructor: stores the vtable 0x69C9F4 that 0x5BAC10 stores, the constructor every vehicle class's constructor calls
	// first; called by CAutomobile's and CBoat's destructors
	vehDtor = (VehDtorFn)patch::Hook(0x5BAB30, VehDtorHook, 9);
	// unnamed function, slot 32 of the vtable CAutomobile::CAutomobile stores (0x69AD90)
	autoBlowUp = (BlowFn)patch::Hook(0x588A60, AutoBlowUpHook, 5);
	// unnamed function, slot 32 of the vtable CBoat::CBoat stores (0x69B0B4)
	boatBlowUp = (BlowFn)patch::Hook(0x59F760, BoatBlowUpHook, 6);
	// unnamed function, slot 32 of the vtable CBike::CBike stores (0x6D7B34)
	bikeBlowUp = (BlowFn)patch::Hook(0x60A480, BikeBlowUpHook, 9);
	// unnamed function, called by CPed::SetEnterCar_AllClear and CPed::SetCarJack_AllClear, pushed (a callback) in
	// CPed::SetEnterCar_AllClear
	pedSetInCar = (SeatFn)patch::Hook(FN_CPed_PedAnimAlignCB, SeatHook, 7);
	patch::Call(SITE_ExitJustDownHook_call, ExitJustDownHook);
	patch::Call(SITE_ExitHeldHook_call, ExitHeldHook);
	patch::Call(0x4BDC14, EnterHook);	// call to CPed::SetObjective in CPlayerInfo::Process (0x4BCA90)+0x1184
	// call to CPed::SetSeekBoatPosition in CPlayerInfo::Process (0x4BCA90)+0xF19
	seekBoat = (SeekBoatFn)patch::Call(0x4BD9A9, SeekBoatHook);
	maxPass = (MaxPassFn)patch::Hook(FN_CVehicleModelInfo_GetMaximumNumberOfPassengersFromNumberOfDoors, MaxPassHook, 11);
	patch::CallAt(0x4BDBCC, BoatSearchStub, "\x83\x7C\x24\x44\x00", 5);	// cmp dword [esp+0x44],0
	patch::CallAt(0x4BDC24, BoatBoardStub, "\x83\xB8\xA8\x01\x00\x00\x00", 7);	// cmp dword [eax+0x1A8],0
	patch::CallAt(0x4BC337, CarSearchStub, "\x8A\x43\x51\x24\x01", 5);	// mov al,[ebx+0x51]; and al,1
	// mov ecx,ebx; mov edi|ebp,[ecx]; call [..+0x20]
	patch::CallAt(0x4D7717, AiStepEdi, "\x89\xD9\x8B\x39\xFF\x57\x20", 7);
	patch::CallAt(SITE_AiStepEbp_call, AiStepEbp, "\x89\xD9\x8B\x29\xFF\x55\x20", 7);
}

// The co-op skins (players/<name>/, coop_skins.cpp) join the streaming's special models once its directory is read
typedef void (*SkinsFn)(void);
static SkinsFn skinsOrig;
static void
SkinsHook(void)
{
	skinsOrig();
	CCoop::LoadSkins();
}
// CStreaming::RequestSpecialModel: the player's model (MI_PLAYER) is the skin in the outfit the script asks for (CCoop::PlayerModelName)
typedef void (*SpecialFn)(int, const char *, int);
static SpecialFn specialOrig;
static void
SpecialHook(int mi, const char *name, int flags)
{
	if(mi == COOP_MODEL_PLAYER) name = CCoop::PlayerModelName(name);
	// a scene's Tommy (csplay): the exe picks the one of the outfit this game's player wears, by its model's name. In co-op it is the scene's
	// player's outfit, on both sides (the guest showed its own clothes)
	const char *wear = mi != COOP_MODEL_PLAYER && name && !_strnicmp(name, "csplay", 6) ? CCoop::CutsceneLeadOutfit() : nil;
	if(!wear){
		specialOrig(mi, name, flags);
		if(mi == COOP_MODEL_PLAYER) CCoop::PlayerModelAsked();
		return;
	}
	char *worn = CModelInfo::GetModelInfo(COOP_MODEL_PLAYER)->GetModelName();
	char kept[24], asked[24];
	snprintf(kept, sizeof(kept), "%s", worn);
	snprintf(asked, sizeof(asked), "%s", name);
	snprintf(worn, 21, "%s", wear);	// the name's field: 21 bytes
	specialOrig(mi, asked, flags);
	snprintf(worn, 21, "%s", kept);
}

// A few ped files (kentpaul, lawyer) list the right arm's bones before the left's, all others the left's first. The game's anims go by a
// bone's place in that list, so those peds move each arm by the other's anim: hands and elbows turn the wrong way. The two arms change places
// in the file's data before the game reads it. Only exactly that order, in the skin format of the game's own files.
enum { ARM_L_AT = 6, ARM_R_AT = 11, ARM_BONES = 5, BONE_ARM_R = 21, BONE_ARM_L = 31, SKIN_BONE_BYTES = 4 + 64 };
enum { RW_EXTENSION = 3, RW_CLUMP = 0x10, RW_FRAMELIST = 0xE, RW_GEOMETRY = 0xF, RW_GEOMETRYLIST = 0x1A, RW_SKIN = 0x116, RW_HANIM = 0x11E };

static int
ArmOtherSide(int bone)	// the place of the same bone of the other arm
{
	if(bone >= ARM_L_AT && bone < ARM_L_AT + ARM_BONES) return bone + ARM_BONES;
	return bone >= ARM_R_AT && bone < ARM_R_AT + ARM_BONES ? bone - ARM_BONES : bone;
}

static void
SwapBytes(uint8 *a, uint8 *b, int n)
{
	for(int i = 0; i < n; i++){
		uint8 t = a[i];
		a[i] = b[i];
		b[i] = t;
	}
}

// the hierarchy {version, id, nodes, flags, key frame size, nodes * {id, index, flags}}: true when the right arm comes first
static bool
ArmsWrong(uint8 *p, uint32 size)
{
	int32 *n = (int32 *)p;
	if(size < 12 || n[2] < ARM_R_AT + ARM_BONES || n[2] > 64 || size < 20 + (uint32)n[2]*12) return false;
	int32 *node = n + 5;
	for(int i = 0; i < ARM_BONES; i++)
		if(node[(ARM_L_AT + i)*3] != BONE_ARM_R + i || node[(ARM_R_AT + i)*3] != BONE_ARM_L + i) return false;
	return true;
}

// the skin {bones, 4 bone places a vertex, 4 weights a vertex, bones * {unused, matrix}}
static void
SwapArmSkin(uint8 *p, uint32 verts)
{
	for(uint32 i = 0; i < verts*4; i++) p[4 + i] = (uint8)ArmOtherSide(p[4 + i]);
	uint8 *mats = p + 4 + verts*20;
	for(int i = 0; i < ARM_BONES; i++) SwapBytes(mats + (ARM_L_AT + i)*SKIN_BONE_BYTES, mats + (ARM_R_AT + i)*SKIN_BONE_BYTES, SKIN_BONE_BYTES);
}

struct ArmScan {
	int32 *nodes;	// of a hierarchy with the arms the wrong way round
	uint8 *skin;
	uint32 verts;
	int skins;
};

static void
ScanPedFile(uint8 *p, uint32 size, ArmScan &a)
{
	while(size >= 12){
		uint32 type = ((uint32 *)p)[0], len = ((uint32 *)p)[1];
		p += 12;
		size -= 12;
		if(type == 0 || len > size) return;
		if(type == RW_CLUMP || type == RW_FRAMELIST || type == RW_GEOMETRYLIST || type == RW_GEOMETRY || type == RW_EXTENSION) ScanPedFile(p, len, a);
		else if(type == RW_HANIM){ if(ArmsWrong(p, len)) a.nodes = (int32 *)p + 5; }
		else if(type == RW_SKIN && len > 4){
			uint32 bones = *(uint32 *)p, mats = 4 + bones*SKIN_BONE_BYTES;
			a.skins++;
			if(bones >= ARM_R_AT + ARM_BONES && bones <= 64 && len > mats && (len - mats) % 20 == 0){
				a.skin = p;
				a.verts = (len - mats)/20;
			}
		}
		p += len;
		size -= len;
	}
}

// Kent Paul's own ped file (kentpaul) is the lawyer's body under Kent Paul's textures, which do not fit it: his only right body is the
// cutscene one (cskent). A cutscene body has the peds' bones by the same ids, turned the same way, with the bones of the face, the finger
// tips and the toe tips added and all in another order. Read as a ped, its file is written anew as the game's ped files are: the peds' bones
// in their order, each vertex on an added bone moved to the nearest one kept (the face is still, as every ped's).
enum { PED_BONES = 24, CUT_BONES_MAX = 64, RW_STRUCT = 1, RW_CLUMP_FILE_MAX = 512*1024 };
static const struct PedBone { int32 id, cutId, flags; } pedBones[PED_BONES] = {	// a ped file's nodes; the id in a cutscene's; push 2, pop 1
	{ 0, 0, 0 }, { 1, 1, 0 }, { 2, 2, 0 }, { 3, 3, 2 }, { 4, 4, 0 }, { 5, 5, 3 },
	{ 31, 31, 2 }, { 32, 32, 0 }, { 33, 33, 0 }, { 34, 34, 0 }, { 35, 35, 1 }, { 21, 21, 0 }, { 22, 22, 0 }, { 23, 23, 0 }, { 24, 24, 0 }, { 25, 25, 1 },
	{ 41, 41, 2 }, { 42, 42, 0 }, { 43, 43, 0 }, { 2000, 2003, 1 }, { 51, 51, 0 }, { 52, 52, 0 }, { 53, 53, 0 }, { 2001, 2005, 1 },
};
struct RwFileFrame {	// 56 bytes, as in the file
	float right[3], up[3], at[3], pos[3];
	int32 parent;
	uint32 flags;
};

struct CutBody {
	int32 nodeId[CUT_BONES_MAX];	// the file's nodes in their order
	int nodes;
	int toPed[CUT_BONES_MAX];	// the ped node a file's node goes to
	uint8 *out;
	uint32 at;
	bool ok;
};

static void Fail(CutBody &b) { b.ok = false; }

static int
PedBoneOf(int32 cutId)
{
	for(int i = 0; i < PED_BONES; i++) if(pedBones[i].cutId == cutId) return i;
	return -1;
}

static void
PutBytes(CutBody &b, const void *p, uint32 n)
{
	if(b.at + n > RW_CLUMP_FILE_MAX) b.ok = false;
	if(!b.ok) return;
	memcpy(b.out + b.at, p, n);
	b.at += n;
}

static uint32
PutChunk(CutBody &b, uint32 type, uint32 version)	// a chunk's header; its length is set by EndChunk
{
	uint32 h[3] = { type, 0, version }, start = b.at;
	PutBytes(b, h, sizeof(h));
	return start;
}
static void EndChunk(CutBody &b, uint32 start) { if(b.ok) ((uint32 *)(b.out + start))[1] = b.at - start - 12; }

// the frame's node id from its extension, -1: none
static int32
FrameNode(uint8 *ext, uint32 size, uint8 **hier)
{
	while(size >= 12){
		uint32 type = ((uint32 *)ext)[0], len = ((uint32 *)ext)[1];
		if(len > size - 12) return -1;
		if(type == RW_HANIM && len >= 12){
			if(((int32 *)(ext + 12))[2] > 0) *hier = ext + 12;
			return ((int32 *)(ext + 12))[1];
		}
		ext += 12 + len;
		size -= 12 + len;
	}
	return -1;
}

// the frame list: the clump's own frame and the peds' bones, each under the nearest kept one
static void
CutFrames(CutBody &b, uint8 *p, uint32 size, uint32 version)
{
	uint32 head = ((uint32 *)p)[1];
	int32 n = *(int32 *)(p + 12);
	if(((uint32 *)p)[0] != RW_STRUCT || n < PED_BONES + 1 || n > CUT_BONES_MAX || head != 4 + n*sizeof(RwFileFrame)) return Fail(b);
	RwFileFrame *frames = (RwFileFrame *)(p + 16), kept[PED_BONES + 1];
	uint8 *ext = p + 12 + head, *end = p + size, *hier = nil;
	int now[CUT_BONES_MAX], bone[CUT_BONES_MAX], k = 0;	// a frame's new number (its nearest kept parent's), its ped node
	int32 id[CUT_BONES_MAX];
	for(int i = 0; i < n; i++){
		if(ext + 12 > end || ((uint32 *)ext)[0] != RW_EXTENSION || ext + 12 + ((uint32 *)ext)[1] > end) return Fail(b);
		id[i] = FrameNode(ext + 12, ((uint32 *)ext)[1], &hier);
		ext += 12 + ((uint32 *)ext)[1];
		int up = frames[i].parent;
		if(up >= i || (i && up < 0)) return Fail(b);
		int ped = id[i] >= 0 ? PedBoneOf(id[i]) : -1;
		if(i && ped < 0){
			now[i] = now[up];
			bone[i] = bone[up];
			continue;
		}
		if(k > PED_BONES) return Fail(b);
		now[i] = k;
		bone[i] = Max(ped, 0);
		kept[k] = frames[i];
		kept[k++].parent = i ? now[up] : -1;
	}
	if(k != PED_BONES + 1 || !hier || ((int32 *)hier)[2] != n - 1) return Fail(b);
	b.nodes = n - 1;
	for(int i = 0; i < b.nodes; i++){
		b.nodeId[i] = ((int32 *)(hier + 20))[i*3];
		b.toPed[i] = -1;
		for(int f = 1; f < n; f++) if(id[f] == b.nodeId[i]) b.toPed[i] = bone[f];
		if(b.toPed[i] < 0) return Fail(b);
	}
	uint32 list = PutChunk(b, RW_FRAMELIST, version), st = PutChunk(b, RW_STRUCT, version);
	PutBytes(b, &k, 4);
	PutBytes(b, kept, k*sizeof(RwFileFrame));
	EndChunk(b, st);
	for(int i = 0; i < n; i++){
		int ped = i ? PedBoneOf(id[i]) : -1;
		if(i && ped < 0) continue;
		uint32 e = PutChunk(b, RW_EXTENSION, version);
		if(i){
			uint32 a = PutChunk(b, RW_HANIM, version);
			int32 node[3] = { 256, pedBones[ped].id, ped ? 0 : PED_BONES };	// the root's holds the list of them all
			PutBytes(b, node, sizeof(node));
			if(ped == 0){
				PutBytes(b, hier + 12, 8);	// its flags and key frame size
				for(int j = 0; j < PED_BONES; j++){
					int32 rec[3] = { pedBones[j].id, j, pedBones[j].flags };
					PutBytes(b, rec, sizeof(rec));
				}
			}
			EndChunk(b, a);
		}
		EndChunk(b, e);
	}
	EndChunk(b, list);
}

// the skin {bones, bones used, weights a vertex, 0; the used ones; 4 bone places a vertex; 4 weights a vertex; a matrix a bone; 12 bytes}
static void
CutSkin(CutBody &b, uint8 *p, uint32 size, uint32 version)
{
	uint32 bones = p[0], used = p[1], rest = 4 + used + bones*64 + 12;
	if(!used || (int)bones != b.nodes || size <= rest || (size - rest) % 20) return Fail(b);
	uint32 verts = (size - rest)/20;
	uint8 *at = p + 4 + used, *weights = at + verts*4, *mats = weights + verts*16;
	bool has[PED_BONES] = {};
	for(uint32 i = 0; i < used; i++){
		if(p[4 + i] >= bones) return Fail(b);
		has[b.toPed[p[4 + i]]] = true;
	}
	for(uint32 i = 0; i < verts*4; i++){
		if(at[i] >= bones) return Fail(b);
		at[i] = (uint8)b.toPed[at[i]];
	}
	uint8 head[4 + PED_BONES] = { PED_BONES, 0, p[2], p[3] };
	for(int i = 0; i < PED_BONES; i++) if(has[i] || i == 0) head[4 + head[1]++] = (uint8)i;
	uint32 c = PutChunk(b, RW_SKIN, version);
	PutBytes(b, head, 4 + head[1]);
	PutBytes(b, at, verts*20);
	for(int i = 0; i < PED_BONES; i++)
		for(int j = 0; j < b.nodes; j++) if(b.nodeId[j] == pedBones[i].cutId) PutBytes(b, mats + j*64, 64);
	PutBytes(b, mats + bones*64, 12);
	EndChunk(b, c);
}

static void
CutChunks(CutBody &b, uint8 *p, uint32 size)
{
	while(b.ok && size >= 12){
		uint32 type = ((uint32 *)p)[0], len = ((uint32 *)p)[1], version = ((uint32 *)p)[2];
		if(type == 0) return;	// the padding up to the sector's end
		if(len > size - 12) return Fail(b);
		uint8 *in = p + 12;
		if(type == RW_FRAMELIST) CutFrames(b, in, len, version);
		else if(type == RW_SKIN) CutSkin(b, in, len, version);
		else if(type == RW_CLUMP || type == RW_GEOMETRYLIST || type == RW_GEOMETRY || type == RW_EXTENSION){
			uint32 c = PutChunk(b, type, version);
			CutChunks(b, in, len);
			EndChunk(b, c);
		}else PutBytes(b, p, 12 + len);
		p = in + len;
		size -= 12 + len;
	}
}

static void
CutBodyToPed(uint8 *file, uint32 size, const char *name)
{
	CutBody b = {};
	b.out = (uint8 *)malloc(RW_CLUMP_FILE_MAX);
	b.ok = b.out != nil;
	CutChunks(b, file, size);
	if(b.ok && b.at <= size){
		memcpy(file, b.out, b.at);
		memset(file + b.at, 0, size - b.at);
	}
	printf("[COOP] ped model %s: a cutscene body, %s\n", name, b.ok ? "its bones made a ped's" : "its bones could not be read");
	free(b.out);
}

// CStreaming::ConvertBufferToObject: a file read from the disk becomes the model
typedef bool (*ConvertFn)(uint8 *, int);
static ConvertFn convertOrig;
bool IsAvatarModel(int mi);	// coop_avatar_model.cpp
static bool
ConvertHook(uint8 *file, int id)
{
	CBaseModelInfo *mi = id >= 0 && id < MODELINFOSIZE ? CModelInfo::GetModelInfo(id) : nil;
	if(file && mi && mi->GetModelType() == MITYPE_PED){
		uint32 size = CStreaming::Info(id).cdSize*2048;
		// a player's only: a cutscene loads the same files into its own ped slots and moves the face bones
		if(IsAvatarModel(id) && !_strnicmp(mi->GetModelName(), "cs", 2) && *(uint32 *)file == RW_CLUMP)
			CutBodyToPed(file, size, mi->GetModelName());
		ArmScan a = {};
		ScanPedFile(file, size, a);
		if(a.nodes && a.skin && a.skins == 1){
			for(int i = 0; i < ARM_BONES; i++) SwapBytes((uint8 *)&a.nodes[(ARM_L_AT + i)*3], (uint8 *)&a.nodes[(ARM_R_AT + i)*3], 4);
			SwapArmSkin(a.skin, a.verts);
			printf("[COOP] ped model %s: its arms were listed the wrong way round, put right\n", mi->GetModelName());
		}
	}
	return convertOrig(file, id);
}

// What the game's start-up runs through: CGame::Initialise runs the main script once (the menu start's hold sits in it).
void
GameStartupEngineHooks(void)
{
	void PoolHooks(void);	// sync.cpp
	PoolHooks();
	patch::Begin("script commands");
	// 0x44FBE0 CRunningScript::ProcessOneCommand; 0x463F00 CRunningScript::UpdateCompareFlag
	cmdOrig = (CmdFn)patch::Hook(FN_CRunningScript_ProcessOneCommand, CmdHook, 7);
	cmpOrig = (CmpFn)patch::Hook(FN_CRunningScript_UpdateCompareFlag, CmpHook, 7);
	patch::End();
	patch::Begin("player skins");
	skinsOrig = (SkinsFn)patch::Call(SITE_SkinsHook_call, SkinsHook);	// call to CStreaming::LoadCdDirectory in CStreaming::Init (0x4100A0)+0x683
	specialOrig = (SpecialFn)patch::Hook(FN_CStreaming_RequestSpecialModel, SpecialHook, 7);	// push ebx/esi/edi/ebp; sub esp,0x38
	convertOrig = (ConvertFn)patch::Hook(FN_CStreaming_ConvertBufferToObject, ConvertHook, 7);	// push ebx/esi/edi/ebp; sub esp,0x28
	patch::End();
}

// The rest, one feature each, at the first CGame::Process (game.cpp).
void GameVehHooks(void);	// veh.cpp
// A ped is of the interior it was made in (co-op's CPed constructor: the guest's interior during the pass around it), so each side draws,
// shoots and blasts only the peds of its own area (coop_game.cpp TagPedAreas, AreaLog). The original leaves CEntity's 0 (outdoors).
typedef CPed *(__fastcall *PedCtorFn)(CPed *, void *, uint32);
static PedCtorFn pedCtor;
// CEntity::m_area = CGame::currArea
static CPed *__fastcall
PedCtorHook(CPed *p, void *, uint32 type)
{
	pedCtor(p, nil, type);
	p->m_area = (int8)*(int32 *)ADDR_CGame_currArea;
	return p;
}

// The rules of co-op's engine for peds of another interior (coop_game.cpp): a shot or a blast of someone in one area passes a ped of another
// (CWorld::ProcessLineOfSightSectorList, TriggerExplosionSectorList), a ped of an interior this game does not show is not drawn
// (CRenderer::SetupEntityVisibility), and a population pass run in an interior counts and makes that interior's people only (AddToPopulation).
bool CoopPedSpotOutsideInterior(const CVector &q);
bool CoopPedCountsInArea(CPed *p);
static bool losSkip;
// CWorld::pIgnoreEntity
static bool __cdecl
LosSkipC(CEntity *e)
{
	return e == *(CEntity **)ADDR_CWorld_pIgnoreEntity || (coopShotArea >= 0 && CoopShotPasses(e));
}
// at 0x4D8D60 `cmp ebp,[pIgnoreEntity]`: equal also for a ped the shot passes (the je after skips it)
static __declspec(naked) void LosSkipStub(void) { __asm {
	pushad
	push ebp
	call LosSkipC
	add esp, 4
	mov losSkip, al
	popad
	cmp losSkip, 1
	ret } }
struct PtrNode { void *item; PtrNode *prev, *next; };
typedef void (__cdecl *BlastListFn)(PtrNode **, const CVector &, float, float, CEntity *, bool);
static BlastListFn blastList;
static void __cdecl
BlastListHook(PtrNode **list, const CVector &pos, float radius, float power, CEntity *creator, bool bombTimer)
{
	int was = coopShotArea;
	CoopShotBegin(creator);
	if(coopShotArea < 0){
		coopShotArea = was;
		blastList(list, pos, radius, power, creator, bombTimer);
		return;
	}
	// the list without the peds the blast passes (the exe walks item and next only)
	static PtrNode nodes[1024];
	int n = 0;
	for(PtrNode *k = *list; k && n < (int)ARRAY_SIZE(nodes); k = k->next)
		if(!CoopShotPasses((CEntity *)k->item)){
			nodes[n].item = k->item;
			nodes[n].prev = n ? &nodes[n-1] : nil;
			nodes[n].next = nil;
			if(n) nodes[n-1].next = &nodes[n];
			n++;
		}
	PtrNode *first = n ? &nodes[0] : nil;
	coopShotArea = was;
	blastList(&first, pos, radius, power, creator, bombTimer);	// (no blast inside another's list: the explosion's damage makes none)
}
typedef int (__cdecl *VisFn)(CEntity *);
static VisFn setupVis;
static int __cdecl VisHook(CEntity *e) { return CoopAreaHides(e) ? 0 : setupVis(e); }	// VIS_INVISIBLE
typedef bool (__cdecl *LosFn)(const CVector &, const CVector &, CColPoint &, CEntity *&, bool, bool, bool, bool, bool, bool, bool, bool);
static LosFn bulletLos;
static bool __cdecl BulletLos(const CVector &a, const CVector &b, CColPoint &cp, CEntity *&hit, bool b1, bool b2, bool b3, bool b4, bool b5,
	bool b6, bool b7, bool b8)
{	// CBulletInfo::Update: a sniper's bullet passes a ped of another interior too (its source is pIgnoreEntity then)
	CoopShotBegin(*(CEntity **)ADDR_CWorld_pIgnoreEntity);
	bool r = bulletLos(a, b, cp, hit, b1, b2, b3, b4, b5, b6, b7, b8);
	coopShotArea = -1;
	return r;
}
// CPopulation::ManagePopulation removes a ped far from FindPlayerCentreOfWorld (kept at [esp+0x6C]); co-op measures from the nearer player,
// or the pass around the guest (the stand-in its centre) culled the host's people and the host's pass the guest's (the mall held 2)
typedef CVector *(__cdecl *CentreFn)(int);
static CentreFn manageCentre;
static CVector manageFrom;
static CVector *__cdecl
ManageCentre(int id)
{
	CVector *c = manageCentre(id);
	manageFrom = *c;
	return c;
}
static bool manageGuestPed;	// the ped in hand is nearer the guest
static void __cdecl
ManageNearC(CPed *p, float *centre)
{
	CVector n = CCoop::NearestPlayer(p->GetPosition(), manageFrom);
	centre[0] = n.x;
	centre[1] = n.y;
	centre[2] = n.z;
	manageGuestPed = CCoop::IsHostLinked() && (n - manageFrom).MagnitudeSqr() > 0.01f;
}
static __declspec(naked) void ManageNearStub(void) { __asm {	// at 0x53DC10, the ped loop's `lea ebp,[ebx+0x34]; fldz` (ped in ebx)
	pushad
	lea eax, [esp + 0x6C + 0x24]
	push eax
	push ebx
	call ManageNearC
	add esp, 8
	popad
	lea ebp, [ebx + 0x34]
	fldz
	ret } }
// and its removal distances by the nearer player's speed (CCoop::PedDistMultiplier): the exe has PedCreationDistMultiplier in line three
// times per ped (15 FindPlayerVehicle calls, 0x53DC85..0x53DE66) and took the host's car, so with the host on foot peds 25-45 m ahead of a
// driving guest were removed in its view. For a ped nearer the guest those calls answer the guest's car
// coop_game.cpp
CVehicle *GameGuestCurVeh(void);
CVector GameGuestCoors(void);
typedef CVehicle *(__cdecl *PlayerVehFn)(void);
static PlayerVehFn playerVeh;
static CVehicle *__cdecl ManageVehC(void) { return manageGuestPed ? GameGuestCurVeh() : playerVeh(); }
// always on: a ped removed near the guest names why
typedef void (__cdecl *RemovePedFn)(CPed *);
static RemovePedFn removePed;
static void __cdecl RemovePedHook(CPed *p)
{
	if(p && CCoop::IsHostLinked() && !p->IsPlayer()){
		float dg = (p->GetPosition() - GameGuestCoors()).Magnitude2D();
		if(dg < 90.0f)
			printf("[COOP] ped %d removed %.0f m from the guest, %.0f m from me (from +0x%X): on my screen %d, on the guest's %d, faded %d, created by %d, guest's car %d\n",
				CPools::GetPedRef(p), dg, (p->GetPosition() - FindPlayerCoors()).Magnitude2D(),
				(unsigned)(uintptr_t)__builtin_return_address(0), p->GetIsOnScreen(), CCoop::OnGuestScreen(p, true), (int)p->bFadeOut,
				(int)p->CharCreatedBy, GameGuestCurVeh() != nil);
	}
	removePed(p);
}
// CCoop::LawCarCount / CopCount: apart, the police cars and cops nearer to the player of this pass count against its stars' limits
// (the world's counts kept a far guest's police away). The compares in GenerateOneRandomCar (0x426F35) and AddToPopulation (0x53BBBF cops,
// 0x53BBE7 cars) read these instead of CCarCtrl::NumLawEnforcerCars (0x978718) and CPopulation::ms_nNumCop (0x94DDCC)
static int32 lawCarsHere, copsHere;
static void LawCountsHere(void)
{
	CPlayerPed *p = FindPlayerPed();
	lawCarsHere = p && p->m_pWanted ? CCoop::LawCarCount(p->m_pWanted) : *(int32 *)ADDR_CCarCtrl_NumLawEnforcerCars;	// CCarCtrl::NumLawEnforcerCars
	copsHere = p && p->m_pWanted ? CCoop::CopCount(p->m_pWanted) : *(int32 *)ADDR_CPopulation_ms_nNumCop;
}
// the exe's out-of-view removal distances (CPopulation::ManagePopulation 0x694EB4, CCarCtrl::PossiblyRemoveVehicle 0x687138)
#define COOP_PED_OUT_OF_VIEW_M 25.0f
#define COOP_CAR_OUT_OF_VIEW_M 40.0f
// what the exe would still hold near the pass's player: inside either player's view, or nearer than its out-of-view distance (co-op keeps
// the rest too, and the population caps count only this)
static bool
SeenOrNear(CEntity *e, const CVector &centre, float nearM)
{
	return (e->GetPosition() - centre).MagnitudeSqr2D() < nearM * nearM || e->GetIsOnScreen() || CCoop::OnGuestScreen(e, true);
}
typedef void (__cdecl *AddPopFn)(float, float, float, float);
static AddPopFn addPop;
static void __cdecl
AddPopHook(float a, float b, float c, float d)
{	// two populated areas (the host's, the pass around the guest) share one count: while linked the pass counts the people of its own area
	CPedPool *pool = CPools::GetPedPool();
	// keep 10 slots free: a gang group takes up to 10 and a full pool made a nil ped
	if(pool->GetNoOfUsedSpaces() > pool->GetSize() - 10) return;
	LawCountsHere();
	if(!CCoop::IsLinked()){
		addPop(a, b, c, d);
		return;
	}
	CVector centre = *exe::FindPlayerCentreOfWorld(0);	// FindPlayerCentreOfWorld(PlayerInFocus): the stand-in during the pass
	int32 &total = *(int32 *)ADDR_CPopulation_ms_nTotalPeds, mine = 0, kept = 0;
	for(int i = pool->GetSize() - 1; i >= 0; i--){
		CPed *p = pool->GetSlot(i);
		if(!p || p->IsPlayer() || (p->GetPosition() - centre).MagnitudeSqr() >= COOP_POP_COUNT_M*COOP_POP_COUNT_M || !CoopPedCountsInArea(p)) continue;
		kept++;
		if(SeenOrNear(p, centre, COOP_PED_OUT_OF_VIEW_M)) mine++;
	}
	// a street keeps its people out of view (veh.cpp KeptNearPlayer): they count up to twice the game's cap
	if(kept >= 2 * *(int32 *)ADDR_CPopulation_MaxNumberOfPedsInUse) return;
	int8 area = *(int8 *)ADDR_CGame_currArea;	// CGame::currArea: the pass's
	// co-op AddToPopulation: linked, an interior holds its own 40 whatever the density (the mansion around a lone guest held 111, the
	// guest's mirror table overflowed)
	if(area != 0){
		int inside = 0;
		for(int i = pool->GetSize() - 1; i >= 0; i--){
			CPed *p = pool->GetSlot(i);
			if(p && !p->IsPlayer() && (uint8)p->m_area == (uint8)area && (p->GetPosition() - centre).MagnitudeSqr() < COOP_POP_COUNT_M*COOP_POP_COUNT_M)
				inside++;
		}
		if(inside >= 40) return;
	}
	int32 was = total;
	total = mine;
	static int popLog = -1;
	if(popLog < 0){
		const char *e = TestEnv("COOP_POPLOG");
		popLog = e && e[0] == '2';
	}
	// COOP_POPLOG=2: each ped made, by which pass
	uint32 before = popLog ? pool->GetNoOfUsedSpaces() : 0;
	static uint8 had[256 * 8];
	if(popLog) for(int i = 0; i < pool->GetSize() && i < 2048; i++) had[i] = pool->GetSlot(i) != nil;
	addPop(a, b, c, d);
	// 0x94AD28 CWorld::Players; 0xA10AFB CWorld::PlayerInFocus
	// 0x694DC0 CPopulation::PedDensityMultiplier; 0x694DC8 CPopulation::MaxNumberOfPedsInUse; 0x694DCC data, used by
	// CPopulation::AddToPopulation
	if(popLog){
		CVector pp;
		static uint32 said;
		uint32 now = NowMs();
		if(CCoop::PassPos(&pp) && CoopEveryAt(now, said, 2000)){
			uint8 *pl = (uint8 *)ADDR_CWorld_Players + *(uint8 *)ADDR_CWorld_PlayerInFocus * 0x170;
			printf("[COOP] pass peds: %d here (inside %d), road density %.2f, density %.2f, max %d interior %d, area %d\n",
				mine, area ? 0 : -1, *(float *)(pl + 0x12C), *(float *)ADDR_CPopulation_PedDensityMultiplier,
				*(int32 *)ADDR_CPopulation_MaxNumberOfPedsInUse, *(int32 *)ADDR_CPopulation_MaxNumberOfPedsInUseInterior, (int)area);
		}
	}
	if(popLog && pool->GetNoOfUsedSpaces() != before){
		CVector pp;
		bool pass = CCoop::PassPos(&pp);
		for(int i = 0; i < pool->GetSize() && i < 2048; i++){
			CPed *p = pool->GetSlot(i);
			if(!p || had[i]) continue;
			printf("[COOP] %s ped made at %.1f %.1f %.1f, %.1f m from its player, type %d, model %d, area %d\n",
				pass ? "pass" : "host", p->GetPosition().x, p->GetPosition().y, p->GetPosition().z, (p->GetPosition() - centre).Magnitude(),
				(int)p->m_nPedType, p->GetModelIndex(), (int)area);
		}
	}
	total = was + (total - mine);
}
// Cars the same way (co-op's GenerateOneRandomCar): linked, the random-car cap counts the random cars within 120 m of the pass's player,
// not the world's (the host's area filled it and a far guest drove through empty streets), and apart the cars-in-use cap (12, every
// random, parked, police and mission car) is twice the game's, one share for each player's area.
extern bool coopAudit;
static int32 maxCarsHere;	// GenerateOneRandomCar's cars-in-use compare reads this instead of CCarCtrl::MaxNumberOfCarsInUse (0x686FCC)
typedef void (__cdecl *OneCarFn)(void);
static OneCarFn oneCar;
static void __cdecl
OneCarHook(void)
{
	int32 &cap = *(int32 *)ADDR_GenerateEmergencyServicesCar_cap;	// data, used by CCarCtrl::GenerateEmergencyServicesCar
	maxCarsHere = CCoop::IsLinked() ? cap * CCoop::PlayerGroups() : cap;
	LawCountsHere();
	if(!CCoop::IsLinked()){
		oneCar();
		return;
	}
	CVector centre = *exe::FindPlayerCentreOfWorld(0);	// FindPlayerCentreOfWorld(PlayerInFocus): the stand-in during the pass
	int32 &total = *(int32 *)ADDR_CCarCtrl_NumRandomCars, mine = 0;
	CVehiclePool *pool = CPools::GetVehiclePool();
	int32 kept = 0;
	for(int i = pool->GetSize() - 1; i >= 0; i--){
		CVehicle *v = pool->GetSlot(i);
		if(!v || v->VehicleCreatedBy != RANDOM_VEHICLE || (v->GetPosition() - centre).MagnitudeSqr2D() >= COOP_POP_COUNT_M*COOP_POP_COUNT_M) continue;
		kept++;
		if(SeenOrNear(v, centre, COOP_CAR_OUT_OF_VIEW_M)) mine++;
	}
	// cars kept out of view (veh.cpp KeptNearPlayer) leave the count to the street in view, up to twice the cars-in-use cap; and the pool
	// keeps room for mission cars
	if(kept >= 2 * cap || pool->GetNoOfUsedSpaces() > pool->GetSize() - 20) return;
	// why the street has the cars it has
	if(coopAudit){
		static uint32 said;
		uint32 now = NowMs();
		if(CoopEveryAt(now, said, 5000)){
			printf("[COOP] random cars: density %.2f, %d random (%d within 120 m), cap %d (here %d), parked %d mission %d law %d, vehicle pool %d of %d\n",
				*(float *)ADDR_CCarCtrl_CarDensityMultiplier, total, mine, cap, maxCarsHere,
				*(int32 *)ADDR_CCarCtrl_NumParkedCars, *(int32 *)ADDR_CCarCtrl_NumMissionCars, *(int32 *)ADDR_CCarCtrl_NumLawEnforcerCars,
				pool->GetNoOfUsedSpaces(), pool->GetSize());
		}
	}
	int32 was = total;
	total = mine;	// the density compare reads it; the cars-in-use sum too, which then counts this area's random cars against maxCarsHere
	oneCar();
	total = was + (total - mine);
}
#define COOP_PED_VIEW_RADIUS_M 1.0f	// a standing ped, for the view test of its spot
typedef bool (__fastcall *PedCoorsFn)(void *, void *, float, float, float, float, float, float, CVector *, int *, int *, float *, void *);
static PedCoorsFn pedCoors;
static bool __fastcall
PedCoorsHook(void *paths, void *, float x, float y, float d1, float d2, float d3, float d4, CVector *out, int *n1, int *n2, float *at, void *cam)
{	// a pass run in an interior makes that interior's people only (the street outside is the other pass's)
	// the search walks the ped nodes 230 a call from a cursor kept across calls (0x7030D4): shared by the host's call and the pass's, each
	// saw every other stride for good and the guest's police station never came up (co-op gives the pass its own cursor)
	static int32 passCursor;
	CVector passAt;
	bool pass = CCoop::PassPos(&passAt);
	int32 &cursor = *(int32 *)ADDR_GeneratePedCreationCoors_cursor, hostCursor = cursor;	// data, used at 0x4377F0
	if(pass) cursor = passCursor;
	bool found = pedCoors(paths, nil, x, y, d1, d2, d3, d4, out, n1, n2, at, cam);
	if(pass){
		passCursor = cursor;
		cursor = hostCursor;
	}
	if(!found || CoopPedSpotOutsideInterior(*out)) return false;
	// d1 is the nearest the exe makes a ped in view of the player it makes it for (40 m, 10 m while it fills an empty street; out of view
	// from 15 m): a spot the other player sees nearer than that is refused
	return !CCoop::SpawnInOtherView(*out, COOP_PED_VIEW_RADIUS_M, d1);
}

// who changes the stand-in's wanted level (always on, the stand-in only: CCoop::WantedTrace) CWanted
typedef void (__fastcall *WantedFn)(CWanted *, void *, int32);
static WantedFn setWanted, setWantedNoDrop;
static void __fastcall
SetWantedHook(CWanted *w, void *, int32 l)
{
	CCoop::WantedTrace(w, "SetWantedLevel", l, __builtin_return_address(0));
	setWanted(w, nil, l);
}
static void __fastcall
SetWantedNoDropHook(CWanted *w, void *, int32 l)
{
	CCoop::WantedTrace(w, "SetWantedLevelNoDrop", l, __builtin_return_address(0));
	setWantedNoDrop(w, nil, l);
}

// CStreaming::Update loads the collision around the player; linked, the other player's ground loads too (AddCollisionNeededAtPosn(other,
// exact)): a host outside found no ground in the guest's police station, so its pass made no officer there, and far cars and peds fell through.
// The exe's second position wants the point 119 m inside a slot's box (0x6DBB88, read only by that test); the other player's takes any slot over it.
// There is one second position: the slots under the other guests are kept where the exe drops them.
// CColStore's ColDef box, at 8 in its 0x30 bytes
struct ColSlot {
	float left, top, right, bottom;
};
static RemoveModelFn colRemove;
static bool colKeep;	// not in a cutscene away from the player: every guest's ground waits a scene
static void __cdecl
ColRemoveHook(int32 id)
{
	// the first slot's id as the exe's own code has it: Open Limit Adjuster moves it (7885 in the plain game)
	int32 firstId = *(int32 *)SITE_CColStore_LoadCollision_firstId_operand;
	const ColSlot &s = *(const ColSlot *)(**(char ***)ADDR_CColStore_pool + (id - firstId)*0x30 + 8);	// 0xA0D8B4 CColStore's pool
	CoopPlace p;
	for(int i = 0; colKeep && CoopMultiMany() && i < CoopMultiCount(); i++){
		if(!CoopMultiPlace(i, p) || p.at.x < s.left || p.at.x > s.right || p.at.y < s.bottom || p.at.y > s.top) continue;
		CStreaming::RequestModel(id, 8);	// as the exe asks for the slots it keeps
		return;
	}
	colRemove(id);
}
typedef void (__cdecl *LoadColFn)(const CVector2D &);
static LoadColFn loadCol;
static void __cdecl
LoadColHook(const CVector2D &pos)
{
	uintptr_t from = (uintptr_t)__builtin_return_address(0);
	// 0x786D71 data, used at 0x62A380; 0x786D74 data, used at 0x62A380; 0x6DBB88 data, used at 0x62A380
	bool &second = *(bool *)ADDR_CColStore_LoadCollision_second;
	CVector2D &secondAt = *(CVector2D *)ADDR_CColStore_LoadCollision_secondAt;
	float &margin = *(float *)ADDR_CColStore_LoadCollision_margin;
	CVector other;
	bool update = from == SITE_CStreaming_Update_LoadCollision_1 || from == SITE_CStreaming_Update_LoadCollision_2;
	colKeep = false;
	// a cutscene away from the player: its floor and walls for the second player following the lead (the guest's ground waits a scene)
	if(update && !second && CCoop::CutsceneLeadAt(&other)){
		second = true;
		secondAt = CVector2D(other.x, other.y);
		margin = 0.0f;
		loadCol(pos);
		margin = -119.0f;
		return;
	}
	colKeep = update;
	// CStreaming::Update's two calls; a script's own second position wins
	if((from == SITE_CStreaming_Update_LoadCollision_1 || from == SITE_CStreaming_Update_LoadCollision_2) && !second && CCoop::OtherPlayerAt(&other)){
		second = true;
		secondAt = CVector2D(other.x, other.y);
		margin = 0.0f;
		loadCol(pos);
		margin = -119.0f;
		return;
	}
	// the host's RC car took the second position for the host's own body (0x40F015): the body stands by the car, inside the car's slots,
	// and the guest's ground was dropped for the whole drive (the cars and people round a guest away fell or froze)
	if((from == SITE_CStreaming_Update_LoadCollision_1 || from == SITE_CStreaming_Update_LoadCollision_2) && second
		&& CWorld::Players[0].m_pRemoteVehicle && (secondAt - pos).MagnitudeSqr() < COOP_RC_COLLISION_M*COOP_RC_COLLISION_M && CCoop::OtherPlayerAt(&other)){
		secondAt = CVector2D(other.x, other.y);
		margin = 0.0f;
		loadCol(pos);
		margin = -119.0f;
		return;
	}
	loadCol(pos);
}

void GameFixHooks(void);	// fixes.cpp
void AnimGuardHooks(void);	// animguard.cpp
void GameScriptMoreHooks(void);	// script.cpp
// --- a bullet's hit on an object (CCoop::GuestShotObject in CWeapon::DoBulletImpact, 0x5CEE60): the guest's own hit on a mirrored
// mission object goes to the host, the avatar's copy on the host does nothing. The sparks stay: for the call the object takes no push and
// no smash (CObject +0x174 m_fCollisionDamageMultiplier, +0x178 m_nCollisionDamageEffect)
typedef void (__thiscall *ImpactFn)(CWeapon *, CEntity *, CEntity *, CVector *, CVector *, void *, float, float);
static ImpactFn impact;
static void __fastcall ImpactHook(CWeapon *w, void *, CEntity *shooter, CEntity *victim, CVector *src, CVector *tgt, void *point, float ax,
	float ay)
{
	if(!victim || !victim->IsObject() || !CCoop::GuestShotObject(shooter, (CObject *)victim)){
		impact(w, shooter, victim, src, tgt, point, ax, ay);
		return;
	}
	float mult = ObjectCollisionDamageMultiplier(victim);
	uint8 eff = ((CObject *)victim)->m_nCollisionDamageEffect;
	ObjectCollisionDamageMultiplier(victim) = 100.0f;
	((CObject *)victim)->m_nCollisionDamageEffect = 0;
	impact(w, shooter, victim, src, tgt, point, ax, ay);
	ObjectCollisionDamageMultiplier(victim) = mult;
	((CObject *)victim)->m_nCollisionDamageEffect = eff;
}

// --- VC's own engine changes of co-op: tyres, photographs, remote grenades, the rider knocked off a bike, the peds a jack sends out,
// the deaths in an exploding or sinking car
// a tyre burst here is told to the game that owns the car's wheels (CCoop::TyreBurst in CAutomobile/CBike::BurstTyre, 0x5886A0/0x609F30,
// both vtable entries: the wheel statuses, CAutomobile's Damage +0x2A5 (4), CBike's +0x32C (2), before and after the call)
typedef void (__thiscall *TyreFn)(CVehicle *, uint8, bool);
static TyreFn carTyre, bikeTyre;
static void Tyres(CVehicle *v, TyreFn fn, int at, int n, uint8 t, bool f)
{
	uint8 was[4];
	memcpy(was, (char *)v + at, n);
	fn(v, t, f);
	for(int i = 0; i < n; i++) if(was[i] == 0 && ((uint8 *)v)[at + i] == 1) CCoop::TyreBurst(v, i);
}
static void __fastcall CarTyreHook(CVehicle *v, void *, uint8 t, bool f) { Tyres(v, carTyre, 0x2A5, 4, t, f); }
static void __fastcall BikeTyreHook(CVehicle *v, void *, uint8 t, bool f) { Tyres(v, bikeTyre, 0x32C, 2, t, f); }
// the camera photographed a ped (CCoop::PedPhotographed in CWeapon::TakePhotograph, 0x5CC450): the peds whose flag the call set
typedef bool (__thiscall *PhotoFn)(CWeapon *, CEntity *);
static PhotoFn photo;
static bool __fastcall PhotoHook(CWeapon *w, void *, CEntity *by)
{
	static uint8 had[256];
	CPedPool *pool = CPools::GetPedPool();
	int n = pool->GetSize() < 256 ? pool->GetSize() : 256;
	for(int i = 0; i < n; i++){
		CPed *p = pool->GetSlot(i);
		had[i] = p && p->bHasBeenPhotographed;
	}
	bool r = photo(w, by);
	for(int i = 0; i < n; i++){
		CPed *p = pool->GetSlot(i);
		if(p && !had[i] && p->bHasBeenPhotographed) CCoop::PedPhotographed(p);
	}
	return r;
}
// a detonator sets off its own player's remote grenades (CProjectileInfo::RemoveDetonatorProjectiles(by), 0x5C71D0, from CWorld::UseDetonator
// 0x4D42F0 at 0x4D4385): the others are out of use for the call. gaProjectileInfo 0x7DB888, 32 of 0x1C: type +0 (13: the remote grenade),
// source +4, in use +0xC
static void (__cdecl *useDetonator)(CEntity *);
static void (__cdecl *removeDet)(void);
static CEntity *detBy;
static void __cdecl
UseDetHook(CEntity *by)
{
	detBy = by;
	useDetonator(by);
	detBy = nil;
}
static void __cdecl RemoveDetHook(void)
{
	bool held[32] = {};
	if(CCoop::IsLinked()) for(int i = 0; i < 32; i++){
		CProjectileInfo *pi = (CProjectileInfo *)ADDR_gaProjectileInfo + i;
		if(ProjectileInfoInUse(pi) && pi->m_eWeaponType == WEAPONTYPE_DETONATOR_GRENADE && (CCoop::guestDetonates || detBy && pi->m_pSource != detBy)){
			held[i] = true;
			pi->m_bInUse = false;
		}
	}
	removeDet();
	for(int i = 0; i < 32; i++) if(held[i]) ((CProjectileInfo *)ADDR_gaProjectileInfo)[i].m_bInUse = true;
}
// the other player's avatar is a puppet: its own game decides whether the rider is thrown (CBike::KnockOffRider, 0x613920, `ret 10h`)
typedef void (__thiscall *KnockFn)(CVehicle *, int32, uint8, CPed *, bool);
static KnockFn knockOff;
void GameSendBikeKnock(int weapon, int dirBack);	// coop_game.cpp
static void __fastcall
KnockHook(CVehicle *b, void *, int32 weapon, uint8 dir, CPed *ped, bool back)
{
	// the avatar is spared: its own game throws its player from its copy of the bike instead
	if(ped && CCoop::IsProxy(ped)){
		// the host's cut channel goes one way: a guest's bike that threw the host's avatar tells the host by its own event
		if(CCoop::IsGuest()) GameSendBikeKnock(weapon, dir | (back ? 0x100 : 0));
		else CCoop::CutEvent(CUT_BIKE_KNOCK_RIDER, weapon, dir | (back ? 0x100 : 0), CPools::GetVehicleRef(b));
		return;
	}
	knockOff(b, weapon, dir, ped, back);
}

// the other game's bike threw its avatar rider: this game's player rides its copy as pillion, thrown the same way (its fall is
// its own game's, with the engine's anims and damage)
void
GameBikeKnockRider(const CutEv &e)
{
	CPed *me = FindPlayerPed();
	CVehicle *v = me ? me->m_pMyVehicle : nil;
	if(!me || !v || !v->IsBike() || !me->bInVehicle){
		printf("[COOP] the other player's bike knocked its rider: I ride no bike, dropped\n");
		return;
	}
	printf("[COOP] the other player's bike knocked its rider: mine falls with it\n");
	knockOff(v, e.a, (uint8)(e.id & 0xff), me, (e.id & 0x100) != 0);
}
// the peds a jack sends out of the car (CVehicle::MakeNonDraggedPedsLeaveVehicle, 0x5B3A30): a host ped's copy leaves when the host's does,
// the other player's avatar rides on, and so does the player when the jacker is the avatar. Those stay in for the call (bStayInCarOnJack)
typedef void (__thiscall *LeaveFn)(CVehicle *, CPed *, CPed *, void *, void *);
static LeaveFn leaveVeh;
static void __fastcall LeaveHook(CVehicle *v, void *, CPed *p1, CPed *p2, void *pl, void *cop)
{
	bool set[8] = {};
	if(CCoop::IsLinked()) for(int i = 0; i < 8; i++){
		CPed *p = v->pPassengers[i];
		if(p && p != p1 && !p->bStayInCarOnJack && (CCoop::IsMirrorPed(p) || CCoop::IsProxy(p) || p->IsPlayer() && CCoop::IsProxy(p2))){
			set[i] = true;
			p->bStayInCarOnJack = true;
		}
	}
	leaveVeh(v, p1, p2, pl, cop);
	for(int i = 0; i < 8; i++) if(set[i] && v->pPassengers[i]) v->pPassengers[i]->bStayInCarOnJack = false;
}
// the exe's player pulls the driver's door shut when it swings (CPlayerPed::ProcessControl, PED_DRIVING, its CDamageManager::GetDoorStatus
// (DOOR_FRONT_LEFT) call) from any seat: linked, a passenger player reached for the driver's door the other player left open when getting out,
// again and again (the other side's door angle kept it open, the stale-flag sweep took the flag the reach set). Linked, only the driver does;
// solo stays the exe's (host_exit_door_open)
typedef int (__thiscall *DoorStatusFn)(CDamageManager *, int);
static DoorStatusFn doorStatus;
static_assert(offsetof(CAutomobile, Damage) == 0x2A0, "the exe's Damage offset (add ecx,0x2A0 before the call)");
static int __fastcall DriverDoorStatus(CDamageManager *dm, void *, int door)
{
	int s = doorStatus(dm, door);
	if(s != DOOR_STATUS_SWINGING || !CCoop::IsLinked()) return s;
	CAutomobile *a = (CAutomobile *)((char *)dm - offsetof(CAutomobile, Damage));
	if(a->pDriver == (CPed *)CCoop::RealHostPed()) return s;
	static int32 said = -1;
	int32 h = CPools::GetVehicleRef(a);
	if(said != h){
		said = h;
		printf("[COOP] car %d: its driver's door swings, I ride as passenger and leave it be\n", h);
	}
	return 0;
}
// the deaths in a car that blows up or sinks (CVehicle::KillPedsInVehicle, 0x5B8560): the avatar is no kill here and not the engine's
// to delete: out of the seats for the call, then dead makes it (the host sees that death and its player dies in its own game:
// spared, the guest drove on in its blown car, guest_car_blown)
static void (__fastcall *killPeds)(CVehicle *);
static void __fastcall KillPedsHook(CVehicle *v)
{
	CPed *drv = v->pDriver, *pas[8];
	// an avatar still named by a seat of a car it does not sit in dies with that car wherever its player is: not aboard, out of the seat
	for(int i = 0; i < 8; i++){
		CPed *p = v->pPassengers[i];
		if(!p || !CCoop::IsProxy(p) || (p->bInVehicle && p->m_pMyVehicle == v)) continue;
		printf("[COOP] car %d blows up: the avatar in its seat %d does not sit there, spared\n", CPools::GetVehicleRef(v), i + 1);
		v->pPassengers[i] = nil;
	}
	memcpy(pas, v->pPassengers, sizeof(pas));
	if(drv && CCoop::IsProxy(drv)) v->pDriver = nil;
	for(int i = 0; i < 8; i++) if(pas[i] && CCoop::IsProxy(pas[i])) v->pPassengers[i] = nil;
	killPeds(v);
	// only the avatar's seats come back: the engine's deaths left their seats (dead peds removed from the car, or deleted), and a seat
	// written back to them held a ped no reference nils when it is deleted (a later area clear deleted it again: a crash)
	if(drv && CCoop::IsProxy(drv)) v->pDriver = drv;
	for(int i = 0; i < 8; i++) if(pas[i] && CCoop::IsProxy(pas[i])) v->pPassengers[i] = pas[i];
	CPed *seat[9] = { drv };
	memcpy(seat + 1, pas, sizeof(pas));
	for(CPed *p : seat) if(p && CCoop::IsProxy(p)){
		if(p->GetPedState() == PED_DRIVING) p->SetDead(); else p->SetDie();
	}
}

// RC cars (CCoop::RcGive/RcTake in CRemote::GivePlayerRemoteControlledCar 0x442020 / TakeRemoteControlledCarFromPlayer 0x441FA0): the guest gets one of its own
static void (__cdecl *rcGive)(float, float, float, float, uint16);
static void (__cdecl *rcTake)(bool);
static void __cdecl RcGiveHook(float x, float y, float z, float rot, uint16 model)
{
	rcGive(x, y, z, rot, model);
	CAutomobile *car = (CAutomobile *)CWorld::Players[CWorld::PlayerInFocus].m_pRemoteVehicle;
	if(car) CCoop::RcGive(car);
}
static void __cdecl
RcTakeHook(bool blowUp)
{
	CCoop::RcTake(blowUp);
	rcTake(blowUp);
}

// a police heli shot down: the crime is the player's who shot it (CCoop::HeliCulprit in CHeli::UpdateHelis). At 0x5AD242
// `mov eax,[ecx+0x94AD28]` (Players[PlayerInFocus].m_pPed) the slot is in ebp; ecx and edx are set again after
static CPed *__cdecl HeliCulpritC(int slot) { return CCoop::HeliCulprit(slot); }
static __declspec(naked) void HeliCulpritStub(void) { __asm {
	push ebp
	call HeliCulpritC
	add esp, 4
	ret } }

// each player's actions on the other side: heli kills, RC cars, tyres, photographs, grenades, the avatar in vehicles, mission objects, ground
static void
SideActionHooks(void)
{
	patch::Begin("police helis shot down by the guest");
	patch::CallAt(0x5AD242, HeliCulpritStub, "\x8B\x81\x28\xAD\x94\x00", 6);	// in CHeli::UpdateHelis (0x5ACDA0)+0x4A2
	patch::End();
	patch::Begin("RC cars");
	// 0x442020 CRemote::GivePlayerRemoteControlledCar; 0x441FA0 CRemote::TakeRemoteControlledCarFromPlayer
	rcGive = (void (__cdecl *)(float, float, float, float, uint16))patch::Hook(FN_CRemote_GivePlayerRemoteControlledCar, RcGiveHook, 9);
	rcTake = (void (__cdecl *)(bool))patch::Hook(FN_CRemote_TakeRemoteControlledCarFromPlayer, RcTakeHook, 7);
	patch::End();
	patch::Begin("tyre bursts");
	// 0x5886A0 unnamed function, slot 34 of the vtable CAutomobile::CAutomobile stores (0x69AD90); 0x609F30 unnamed function, slot 34 of
	// the vtable CBike::CBike stores (0x6D7B34)
	carTyre = (TyreFn)patch::Hook(0x5886A0, CarTyreHook, 5);
	bikeTyre = (TyreFn)patch::Hook(FN_unnamed_609F30, BikeTyreHook, 6);
	patch::End();
	patch::Begin("photographs");
	photo = (PhotoFn)patch::Hook(FN_CWeapon_TakePhotograph, PhotoHook, 7);	// CWeapon::TakePhotograph
	patch::End();
	patch::Begin("each player's remote grenades");
	// 0x4D42F0 CWorld::UseDetonator; 0x4D4385 call to 0x5C71D0 in CWorld::UseDetonator (0x4D42F0)+0x95
	useDetonator = (void (__cdecl *)(CEntity *))patch::Hook(FN_CWorld_UseDetonator, UseDetHook, 8);
	removeDet = (void (__cdecl *)(void))patch::Call(SITE_RemoveDetHook_call, RemoveDetHook);
	patch::End();
	patch::Begin("the avatar in vehicles");
	// 0x613920 CBike::KnockOffRider; 0x5B3A30 CVehicle::MakeNonDraggedPedsLeaveVehicle
	knockOff = (KnockFn)patch::Hook(FN_CBike_KnockOffRider, KnockHook, 10);
	leaveVeh = (LeaveFn)patch::Hook(FN_CVehicle_MakeNonDraggedPedsLeaveVehicle, LeaveHook, 10);
	killPeds = (void (__fastcall *)(CVehicle *))patch::Hook(FN_CVehicle_KillPedsInVehicle, KillPedsHook, 9);	// CVehicle::KillPedsInVehicle
	patch::End();
	patch::Begin("only the driver shuts the driver's door");
	// call to CDamageManager::GetDoorStatus in CPlayerPed::ProcessControl
	doorStatus = (DoorStatusFn)patch::Call(SITE_DriverDoorStatus_call, DriverDoorStatus);
	patch::End();
	patch::Begin("bullets on mission objects");
	impact = (ImpactFn)patch::Hook(FN_CWeapon_DoBulletImpact, ImpactHook, 10);	// CWeapon::DoBulletImpact
	patch::End();
	patch::Begin("the other player's ground");
	colRemove = (RemoveModelFn)patch::Call(0x62A667, ColRemoveHook);	// LoadCollision drops a slot: CStreaming::RemoveModel
	loadCol = (LoadColFn)patch::Hook(0x62A380, LoadColHook, 7);	// CColStore::LoadCollision
	patch::End();
}

// CObject::CObject(int, bool): every object is made by it, also one a mod makes with a call straight to ProcessOneCommand, past CmdHook
typedef CObject *(__fastcall *ObjCtorFn)(CObject *, void *, int, bool);
static ObjCtorFn objCtor;
static CObject *__fastcall
ObjCtorHook(CObject *o, void *, int model, bool create)
{
	GiveCollision(model);
	return objCtor(o, nil, model, create);
}

// interiors: peds, shots, blasts, drawing and the population by the area each player is in
static void
InteriorHooks(void)
{
	patch::Begin("interiors");
	pedCtor = (PedCtorFn)patch::Hook(FN_CPed_CPed, PedCtorHook, 9);	// CPed::CPed
	patch::CallAt(0x4D8D60, LosSkipStub, "\x3B\x2D\x58\x6E\x9B\x00", 6);	// CWorld::ProcessLineOfSightSectorList
	blastList = (BlastListFn)patch::Hook(FN_CWorld_TriggerExplosionSectorList, BlastListHook, 10);	// CWorld::TriggerExplosionSectorList
	setupVis = (VisFn)patch::Hook(0x4C7E70, VisHook, 7);	// CRenderer::SetupEntityVisibility
	bulletLos = (LosFn)patch::Call(0x5C3F8D, BulletLos);	// CBulletInfo::Update: CWorld::ProcessLineOfSight
	addPop = (AddPopFn)patch::Hook(FN_CPopulation_AddToPopulation, AddPopHook, 10);	// CPopulation::AddToPopulation
	oneCar = (OneCarFn)patch::Hook(FN_CCarCtrl_GenerateOneRandomCar, OneCarHook, 10);	// CCarCtrl::GenerateOneRandomCar
	patch::Pointer(0x426EF9, ADDR_GenerateEmergencyServicesCar_cap, &maxCarsHere);	// its cars-in-use compare
	// the law's limits
	patch::Pointer(0x426F37, ADDR_CCarCtrl_NumLawEnforcerCars, &lawCarsHere);
	patch::Pointer(SITE_copsHere_pointer, ADDR_CPopulation_ms_nNumCop, &copsHere);
	patch::Pointer(SITE_lawCarsHere_pointer, ADDR_CCarCtrl_NumLawEnforcerCars, &lawCarsHere);
	manageCentre = (CentreFn)patch::Call(0x53D6C7, ManageCentre);	// CPopulation::ManagePopulation: its centre
	patch::CallAt(0x53DC10, ManageNearStub, "\x8D\x6B\x34\xD9\xEE", 5);	// in CPopulation::ManagePopulation (0x53D690)+0x580
	removePed = (RemovePedFn)patch::Hook(FN_CPopulation_RemovePed, RemovePedHook, 5);	// CPopulation::RemovePed
	// 0x53DC85 call to FindPlayerVehicle in CPopulation::ManagePopulation (0x53D690)+0x5F5; 0x53DC92 call to FindPlayerVehicle in
	// CPopulation::ManagePopulation (0x53D690)+0x602; 0x53DC9E call to FindPlayerVehicle in CPopulation::ManagePopulation (0x53D690)+0x60E;
	// 0x53DCAE call to FindPlayerVehicle in CPopulation::ManagePopulation (0x53D690)+0x61E; 0x53DCBA call to FindPlayerVehicle in
	// CPopulation::ManagePopulation (0x53D690)+0x62A; 0x53DD62 call to FindPlayerVehicle in CPopulation::ManagePopulation (0x53D690)+0x6D2;
	// 0x53DD6F call to FindPlayerVehicle in CPopulation::ManagePopulation (0x53D690)+0x6DF; 0x53DD7B call to FindPlayerVehicle in
	// CPopulation::ManagePopulation (0x53D690)+0x6EB; 0x53DD8B call to FindPlayerVehicle in CPopulation::ManagePopulation (0x53D690)+0x6FB;
	// 0x53DD97 call to FindPlayerVehicle in CPopulation::ManagePopulation (0x53D690)+0x707; 0x53DE31 call to FindPlayerVehicle in
	// CPopulation::ManagePopulation (0x53D690)+0x7A1; 0x53DE3E call to FindPlayerVehicle in CPopulation::ManagePopulation (0x53D690)+0x7AE;
	// 0x53DE4A call to FindPlayerVehicle in CPopulation::ManagePopulation (0x53D690)+0x7BA; 0x53DE5A call to FindPlayerVehicle in
	// CPopulation::ManagePopulation (0x53D690)+0x7CA; 0x53DE66 call to FindPlayerVehicle in CPopulation::ManagePopulation (0x53D690)+0x7D6
	// and its removal distances by that player's speed
	// and each ped's distance from the nearer player
	// CPopulation::AddToPopulation
	{
		static const uint32 (&sites)[15] = SITES_CPopulation_AddToPopulation_calls;
		for(uint32 a : sites) playerVeh = (PlayerVehFn)patch::Call(a, ManageVehC);
	}
	pedCoors = (PedCoorsFn)patch::Call(0x53C2EE, PedCoorsHook);	// its CPathFind::GeneratePedCreationCoors
	patch::End();
}

// the wanted trace, whose shot it is, and the one-shot sound leak
static void
ShotHooks(void)
{
	patch::Begin("wanted trace");
	// 0x4D1FA0 CWanted::SetWantedLevel; 0x4D1F50 CWanted::SetWantedLevelNoDrop
	setWanted = (WantedFn)patch::Hook(FN_CWanted_SetWantedLevel, SetWantedHook, 5);
	setWantedNoDrop = (WantedFn)patch::Hook(FN_CWanted_SetWantedLevelNoDrop, SetWantedNoDropHook, 6);
	patch::End();
	GameVehHooks();
	patch::Begin("shots");	// whose shot it is, and the other player's avatar firing along its player's own line
	// 0x5D45E0 CWeapon::Fire; 0x5D44E0 CWeapon::FireFromCar
	fire = (FireFn)patch::Hook(FN_CWeapon_Fire, FireHook, 7);
	fireCar = (FireCarFn)patch::Hook(FN_CWeapon_FireFromCar, FireCarHook, 8);
	// 0x5D19FF call to CHeli::TestBulletCollision in CWeapon::FireInstantHit (0x5D1140)+0x8BF; 0x5D1CBC call to CHeli::TestBulletCollision
	// in CWeapon::FireInstantHit (0x5D1140)+0xB7C; 0x5D1EB8 call to CHeli::TestBulletCollision in CWeapon::FireInstantHit (0x5D1140)+0xD78;
	// 0x5CC21C call to CHeli::TestBulletCollision in CWeapon::FireM16_1stPerson (0x5CBFF0)+0x22C
	{
		static const uint32 (&hs)[4] = SITES_CHeli_TestBulletCollision_calls;
		for(uint32 h : hs) heliBullet = (HeliBulletFn)patch::Call(h, HeliBulletSite);
	}
	// 0x5D1140 CWeapon::FireInstantHit; 0x5CD340 CWeapon::FireShotgun
	fireInstant = (FireFn)patch::Hook(FN_CWeapon_FireInstantHit, FireInstantHook, 6);
	fireShotgun = (FireFn)patch::Hook(FN_CWeapon_FireShotgun, FireShotgunHook, 6);
	// 0x5CBFF0 CWeapon::FireM16_1stPerson; 0x5CB0A0 CWeapon::FireInstantHitFromCar
	fireM16 = (FireOneFn)patch::Hook(FN_CWeapon_FireM16_1stPerson, FireM16Hook, 7);
	fireCarInstant = (FireCarFn)patch::Hook(FN_CWeapon_FireInstantHitFromCar, FireCarInstantHook, 6);
	// 0x5CCF90 CWeapon::FireProjectile; 0x5CC730 CWeapon::FireSniper
	fireProj = (FireProjFn)patch::Hook(FN_CWeapon_FireProjectile, FireProjHook, 7);
	fireSniper = (FireOneFn)patch::Hook(FN_CWeapon_FireSniper, FireSniperHook, 5);
	PlaceLines<0>();
	melee = (MeleeFn)patch::Hook(FN_CWeapon_FireMelee, MeleeHook, 10);	// CWeapon::FireMelee
	patch::End();
	patch::Begin("fix: one-shot sound leak");
	createEntity = (EntityFn)patch::Call(0x5F9A25, OneShotEntity);	// call to 0x5F86E0 in cDMAudio::CreateOneShotScriptObject
	patch::End();
	patch::Begin("the other player's sounds");
	blowSound = (BlowSoundFn)patch::Hook(FN_unnamed_5525D0, BlowSoundHook, 6);
	frontEndSound = (FrontEndSoundFn)patch::Hook(FN_cDMAudio_PlayFrontEndSound, FrontEndSoundHook, 7);
	patch::End();
}

// the guest's vehicle on the host: a blank pad, its flying controls, its guns
static void
VehicleControlHooks(void)
{
	patch::Begin("vehicle controls");	// the guest's vehicle on the host reads a blank pad
	// the bike (a car keeps pad 0 and takes the guest's pedals after its step, AutoControlHook: pedals set before the step stalled the
	// guest's own AI-driven car, ride_guest_drives)
	patch::CallAt(0x60E515, CarInputs, "\x6A\x00\xFF\x53\x48", 5);
	// 0x5A030C in 0x5A0000+0x30C (an unnamed function a table points to); 0x5A031E call to CVehicle::DoFixedMachineGuns in 0x5A0000+0x31E
	// (an unnamed function a table points to)
	patch::CallAt(0x5A030C, BoatInputs, "\x6A\x00\xFF\x57\x48", 5);
	patch::Call(SITE_BoatGuns_call, BoatGuns);
	patch::End();
	patch::Begin("flying controls");
	flyOrig = (FlyFn)patch::Hook(FN_CVehicle_FlyingControl, FlyHook, 6);	// CVehicle::FlyingControl
	for(uint32 a : flySites) patch::Call(a, FlyPad);
	patch::End();
	patch::Begin("vehicle guns");	// the boat's guns: whose rounds, and the pair drawn on the other side
	fixedGuns = (GunsFn)patch::Hook(FN_CVehicle_FireFixedMachineGuns, FixedGunsHook, 5);	// CVehicle::FireFixedMachineGuns
	// 0x5C9004 call to FireOneInstantHitRound in CVehicle::FireFixedMachineGuns (0x5C8E40)+0x1C4; 0x5C9114 call to FireOneInstantHitRound
	// in CVehicle::FireFixedMachineGuns (0x5C8E40)+0x2D4
	oneRound = (RoundFn)patch::Call(0x5C9004, RoundHook);
	patch::Call(SITE_RoundHook_call, RoundHook);
	// call to cDMAudio::PlayOneShot in CVehicle::FireFixedMachineGuns (0x5C8E40)+0x2ED
	gunSound = (ShotSoundFn)patch::Call(0x5C912D, GunSoundHook);
	// 0x5C9DBE call to CPed::InflictDamage in FireOneInstantHitRound (0x5C9BB0)+0x20E; 0x5C9EFB call to CVehicle::InflictDamage in
	// FireOneInstantHitRound (0x5C9BB0)+0x34B
	roundPed = (PedDamageFn)patch::Call(0x5C9DBE, RoundPedHit);
	roundVeh = (VehDamageFn)patch::Call(SITE_RoundVehHit_call, RoundVehHit);
	patch::End();
}

// police helis and models, the passenger drive-by, pickups
static void
PolicePickupHooks(void)
{
	patch::Begin("police helis");
	patch::Call(0x5ACDB5, HelisNeeded);	// UpdateHelis: FindPlayerPed()->m_pWanted->NumOfHelisRequired()
	// GenerateHeli: where it is sent
	patch::Call(0x5ACB6A, HeliCoors);
	patch::Call(SITE_HeliCoors_call, HeliCoors);
	playerCoors = (CoorsFn)patch::Call(0x5AD455, HeliKeepCoors);	// UpdateHelis: the player under the sea sends them home
	heliRound = (RoundFn)patch::Call(0x5AED9C, HeliRound);	// CHeli::ProcessControl: its shot
	patch::End();
	patch::Begin("police models");
	// 0x408CF0 call to CWanted::AreSwatRequired in CStreaming::StreamVehiclesAndPeds (0x408C90)+0x60; 0x408DF3 call to
	// CWanted::AreFbiRequired in CStreaming::StreamVehiclesAndPeds (0x408C90)+0x163; 0x408F03 call to CWanted::AreArmyRequired in
	// CStreaming::StreamVehiclesAndPeds (0x408C90)+0x273
	patch::Call(0x408CF0, SwatNeeded);
	patch::Call(SITE_FbiNeeded_call, FbiNeeded);
	patch::Call(SITE_ArmyNeeded_call, ArmyNeeded);
	// "vehicle loaded: keep the ped" reads ours
	patch::Pointer(0x408D7D, ADDR_keepSwat_orig, &keepSwat);
	patch::Pointer(SITE_keepFbi_pointer, ADDR_keepFbi_orig, &keepFbi);
	patch::Pointer(SITE_keepArmy_pointer, ADDR_keepArmy_orig, &keepArmy);
	// 0x409083 call to CWanted::NumOfHelisRequired in CStreaming::StreamVehiclesAndPeds (0x408C90)+0x3F3; 0x409116 call to
	// CWanted::AreMiamiViceRequired in CStreaming::StreamVehiclesAndPeds (0x408C90)+0x486
	patch::Call(0x409083, HelisNeeded);
	patch::Call(SITE_ViceNeeded_call, ViceNeeded);
	for(uintptr_t at : SITES_CStreaming_StreamVehiclesAndPeds_viceCopRemove) viceRemove = (RemoveModelFn)patch::Call(at, ViceCopDeletable);
	patch::End();
	patch::Begin("passenger drive-by");
	// 0x5937E8 call to CAutomobile::DoDriveByShootings in 0x593030+0x7B8 (the function in slot 8 of the vtable CAutomobile::CAutomobile
	// stores); 0x60E8D6 call to CBike::DoDriveByShootings in 0x60E3E0+0x4F6 (the function in slot 8 of the vtable CBike::CBike stores);
	// 0x5A0332 call to CBoat::DoDriveByShootings in 0x5A0000+0x332 (an unnamed function a table points to)
	driveBy[0] = (VehFn)patch::Call(0x5937E8, DriveByAuto);
	driveBy[1] = (VehFn)patch::Call(SITE_DriveByBike_call, DriveByBike);
	driveBy[2] = (VehFn)patch::Call(SITE_DriveByBoat_call, DriveByBoat);
	patch::End();
	patch::Begin("pickups");
	// 0x441C52 call to CPickup::Update in CPickups::Update (0x441BB0)+0xA2; 0x441CCF call to CPickup::Update in CPickups::Update
	// (0x441BB0)+0x11F
	pickupUpdate[0] = (PickupFn)patch::Call(0x441C52, PickupHook0);
	pickupUpdate[1] = (PickupFn)patch::Call(SITE_PickupHook1_call, PickupHook1);
	patch::End();
}

void
GameOptionalEngineHooks(void)
{
	// The script command hook went in at DllMain (the main script runs before the first frame). A mod loaded after us that hooks the
	// same call (CRunningScript::Process's, 0x44FDB5) and calls the original cuts ours out: every script-side co-op call would be lost (no
	// guest locate, text, cutscene or mission end). Ours goes back in, around theirs.
	if(patch::Redirect(FN_CRunningScript_ProcessOneCommand) == (uintptr_t)CmdHook){
		patch::Begin("script commands, after the other mods");
		// call to CRunningScript::ProcessOneCommand in CRunningScript::ProcessOneCommand (0x44FBE0)+0x1D5
		if(uintptr_t was = patch::Retake(0x44FDB5, (void *)CmdHook)) cmdOrig = (CmdFn)was;
		patch::End();
	}
	patch::Begin("objects of a model without collision");
	objCtor = (ObjCtorFn)patch::Detour(FN_CObject_CObject, ObjCtorHook, 8);	// the entry: a mod may call it directly
	patch::End();
	GameFixHooks();
	AnimGuardHooks();
	GameScriptMoreHooks();
	// ui.cpp: the menu while linked
	{
		void GameMenuHooks(void);
		GameMenuHooks();
	}
	// ui.cpp: the CO-OP menu page
	{
		void GameMenuPageHooks(void);
		GameMenuPageHooks();
	}
	// sync.cpp: crimes, kills, saves, run-overs, blasts, ...
	{
		void GameSyncHooks(void);
		GameSyncHooks();
	}
	SideActionHooks();
	InteriorHooks();
	ShotHooks();
	VehicleControlHooks();
	PolicePickupHooks();
}
