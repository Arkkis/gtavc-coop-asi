// Vice City only parts of the test hooks: its COOP_STEPS verbs and COOP_* hooks (their rows in cooptest_game.h) and the game functions
// the shared test files call (coop_contract.h). A test build only (coop_test.h).
#include "coop_internal.h"
#include "coop_test_access.h"
#include "cooptest_internal.h"
#include "cooptest_game.h"
#include "WaterLevel.h"
#include "Remote.h"
#include "Stinger.h"
#include "TrafficLights.h"
#include "Fluff.h"
#include "opcodes.h"
namespace CoopTest {


// perk (host): what INCREASE_PLAYER_MAX_HEALTH 50 and MAKE_PLAYER_FIRE_PROOF give the player (the guest gets it as state,
// ApplyPlayerPerks)
void
Step_perk(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CPlayerInfo &pi = CWorld::Players[CWorld::PlayerInFocus];
	pi.m_nMaxHealth += 50;
	pi.m_pPed->m_fHealth = pi.m_nMaxHealth;
	pi.m_bFireproof = true;
	printf("[COOP] test: step perk: max health %d, fireproof\n", (int)pi.m_nMaxHealth);
}

// cambehind (either side): the camera behind this player (what a pass makes depends on the view)
void
Step_cambehind(CPed *me, const char *verb, char *args)
{
	TheCamera.SetCameraDirectlyBehindForFollowPed_CamOnAString();
	printf("[COOP] test: step cambehind\n");
}

// area:N (host): as a mission's SET_AREA_VISIBLE N before it moves the player into an interior with no door (the stadiums, the concert
// hall)
void
Step_area(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	int a = atoi(args);
	printf("[COOP] test: step area: %d -> %d\n", (int)CGame::currArea, a);
	CGame::currArea = a;
	CStreaming::RemoveBuildingsNotInArea(a);
}

// jump:off (host): the running mission script goes on at its offset off (a scene later in the mission, without playing up to it);
// jump:main:off: it calls the main script's routine at off
void
Step_jump(CPed *me, const char *verb, char *args)
{
	CRunningScript *m = MissionScript();
	if(!isHost || !m){
		printf("[COOP] test: step jump: no mission script\n");
		return;
	}
	if(!strncmp(args, "main:", 5)){
		if(m->m_nStackPointer >= ARRAY_SIZE(m->m_anStack)) return;
		m->m_anStack[m->m_nStackPointer++] = m->m_nIp;
		m->m_nIp = atoi(args + 5);
	}else
		m->m_nIp = SIZE_MAIN_SCRIPT + atoi(args);
	m->m_nWakeTime = 0;
}

// bursttyre:w (host): tyre w of the car the guest drives bursts on the host's copy, as a bullet or a spike strip does it
void
Step_bursttyre(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CVehicle *v = GuestCar();
	if(v) v->BurstTyre(atoi(args), true);
	printf("[COOP] test: step bursttyre: %s\n", v ? "burst" : "the guest drives nothing");
}

// drunk:n (host): as SET_PLAYER_DRUNKENNESS 0 n, and the radar off as DISPLAY_RADAR 0
void
Step_drunk(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	FindPlayerPed()->m_nDrunkenness = atoi(args);
	FindPlayerPed()->m_nFadeDrunkenness = 0;
	CCoop::CutEvent(CUT_DRUNKENNESS, atoi(args));
	CHud::m_HideRadar = true;
	CCoop::CutEvent(CUT_RADAR, 1);
	printf("[COOP] test: step drunk: %d, radar hidden\n", atoi(args));
}

// asset:n (host): an asset's revenue pickup 3 m east of the host holding $n (no rate: the test's amount stays)
void
Step_asset(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CVector at = me->GetPosition() + CVector(3.0f, 0.0f, 0.0f);
	int32 h = CPickups::GenerateNewOne(at, MI_PICKUP_REVENUE, PICKUP_ASSET_REVENUE, 5000, 0);
	if(h >= 0) CPickups::aPickUps[(uint16)h].m_fRevenue = atoi(args);
	printf("[COOP] test: step asset: $%d at %.1f %.1f %.1f (%s)\n", atoi(args), at.x, at.y, at.z, h >= 0 ? "made" : "no slot");
}

// forsale:price (host): a property's for-sale pickup 3 m west of the host at that price
void
Step_forsale(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CVector at = me->GetPosition() + CVector(-3.0f, 0.0f, 0.0f);
	int32 h = CPickups::GenerateNewOne(at, MI_PICKUP_PROPERTY_FORSALE, PICKUP_PROPERTY_FORSALE, atoi(args), 0, false, (char*)"PROP_3");
	printf("[COOP] test: step forsale: $%d at %.1f %.1f %.1f (%s)\n", atoi(args), at.x, at.y, at.z, h >= 0 ? "made" : "no slot");
}

// listpicks (either side): the asset and property pickups within 40 m, as this game has them
void
Step_listpicks(CPed *me, const char *verb, char *args)
{
	for(int i = 0; i < NUMPICKUPS; i++){
		CPickup &k = CPickups::aPickUps[i];
		if(k.m_eType != PICKUP_ASSET_REVENUE && k.m_eType != PICKUP_PROPERTY_FORSALE) continue;
		if((k.m_vecPos - me->GetPosition()).Magnitude() > 40.0f) continue;
		printf("[COOP] test: pickup type %d quantity %u revenue %d at %.1f %.1f\n",
			(int)k.m_eType, (unsigned)k.m_nQuantity, (int)k.m_fRevenue, k.m_vecPos.x, k.m_vecPos.y);
	}
}

// takeasset (either side): this player steps onto the nearest asset pickup
void
Step_takeasset(CPed *me, const char *verb, char *args)
{
	float bd = 1.0e9f;
	CVector at;
	for(int i = 0; i < NUMPICKUPS; i++){
		CPickup &k = CPickups::aPickUps[i];
		if(k.m_eType != PICKUP_ASSET_REVENUE) continue;
		float d = (k.m_vecPos - me->GetPosition()).MagnitudeSqr();
		if(d < bd){
			bd = d;
			at = k.m_vecPos;
		}
	}
	if(bd < 1.0e9f) me->Teleport(at);
	printf("[COOP] test: step takeasset: %s\n", bd < 1.0e9f ? "on it" : "none here");
}

// counters (host): the second and third on-screen counters shown (DISPLAY_NTH_ONSCREEN_COUNTER_WITH_STRING), values 7 and 3
void
Step_counters(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	*CTheScripts::GetPointerToScriptVariable(6988*4) = 7;
	*CTheScripts::GetPointerToScriptVariable(7441*4) = 3;
	CUserDisplay::OnscnTimer.AddCounter(6988*4, COUNTER_DISPLAY_NUMBER, (char*)"HOTR_06", 1);
	CUserDisplay::OnscnTimer.AddCounter(7441*4, COUNTER_DISPLAY_NUMBER, (char*)"HOTR_09", 2);
	printf("[COOP] test: step counters: 2 and 3 shown\n");
}

// listcounters (either side)
void
Step_listcounters(CPed *me, const char *verb, char *args)
{
	for(int i = 0; i < 3; i++)
		printf("[COOP] test: counter %d offset %u value %d\n",
			i + 1, (unsigned)CUserDisplay::OnscnTimer.m_sCounters[i].m_nCounterOffset,
			CUserDisplay::OnscnTimer.m_sCounters[i].m_nCounterOffset
				? *CTheScripts::GetPointerToScriptVariable(CUserDisplay::OnscnTimer.m_sCounters[i].m_nCounterOffset)
				: 0);
}

// proj:teargas|remote (either side): this player's tear gas canister or remote grenade lands 4 m ahead; remote also gives the detonator
void
Step_proj(CPed *me, const char *verb, char *args)
{
	bool gas = !strcmp(args, "teargas");
	CVector at = me->GetPosition() + me->GetForward()*4.0f;
	CProjectileInfo::AddProjectile(me, gas ? WEAPONTYPE_TEARGAS : WEAPONTYPE_DETONATOR_GRENADE, at, 0.0f);
	if(!gas){
		int mi = CWeaponInfo::GetWeaponInfo(WEAPONTYPE_DETONATOR)->m_nModelId;
		if(mi > 0 && !CStreaming::HasModelLoaded(mi)){
			CStreaming::RequestModel(mi, STREAMFLAGS_DONT_REMOVE);
			CStreaming::LoadAllRequestedModels(false);
		}
		TestGiveWeapon(me, WEAPONTYPE_DETONATOR, 1);
		WeaponInHand(me, WEAPONTYPE_DETONATOR);
	}
	printf("[COOP] test: step proj: %s at %.1f %.1f %.1f\n", gas ? "tear gas" : "remote grenade", at.x, at.y, at.z);
}

// throw:p (either side): this player throws a grenade with power p hundredths, through CWeapon::Fire as a held and released key does
void
Step_throw(CPed *me, const char *verb, char *args)
{
	int mi = CWeaponInfo::GetWeaponInfo(WEAPONTYPE_GRENADE)->m_nModelId;
	if(mi > 0 && !CStreaming::HasModelLoaded(mi)){
		CStreaming::RequestModel(mi, STREAMFLAGS_DONT_REMOVE);
		CStreaming::LoadAllRequestedModels(false);
	}
	TestGiveWeapon(me, WEAPONTYPE_GRENADE, 5);
	WeaponInHand(me, WEAPONTYPE_GRENADE);
	// throw:arm first: the avatar must hold the grenade before the shot counts
	if(!strcmp(args, "arm")){
		printf("[COOP] test: step throw: grenades in hand\n");
		return;
	}
	((CPlayerPed*)me)->m_fAttackButtonCounter = atoi(args)/100.0f/0.0375f;
	CVector src = me->GetPosition() + CVector(0.0f, 0.0f, 1.0f);
	bool ok = me->GetWeapon()->Fire(me, &src);
	((CPlayerPed*)me)->m_fAttackButtonCounter = 0.0f;
	printf("[COOP] test: step throw: power %.2f (%s)\n", atoi(args)/100.0f, ok ? "thrown" : "not fired");
}

// avweapon[:N] (either side): N takes weapon N in hand first; what the other player's avatar holds here: its weapon and the model in its hand
void
Step_avweapon(CPed *me, const char *verb, char *args)
{
	int w = atoi(args);	// avweapon:N: this player takes weapon N in hand first
	if(w > 0){
		CStreaming::RequestModel(CWeaponInfo::GetWeaponInfo((eWeaponType)w)->m_nModelId, 0);
		CStreaming::LoadAllRequestedModels(false);
		TestGiveWeapon(FindPlayerPed(), (eWeaponType)w, 50);
		TestInHand(FindPlayerPed(), w);
	}
	if(!proxy) return;
	printf("[COOP] test: step avweapon: avatar weapon %d, model in hand %d (%s) at %.1f %.1f %.1f\n", (int)proxy->GetWeapon()->m_eWeaponType,
		proxy->m_pWeaponModel ? proxy->m_wepModelID : -1, proxy->m_pWeaponModel ? "shown" : "none", proxy->GetPosition().x,
		proxy->GetPosition().y, proxy->GetPosition().z);
}

// listproj (either side): this player's own remote grenades still lying
void
Step_listproj(CPed *me, const char *verb, char *args)
{
	int n = 0;
	for(int i = 0; i < NUM_PROJECTILES; i++)
		if(gaProjectileInfo[i].m_bInUse && gaProjectileInfo[i].m_eWeaponType == WEAPONTYPE_DETONATOR_GRENADE
			&& gaProjectileInfo[i].m_pSource == me)
			n++;
	printf("[COOP] test: %d remote grenades of mine lie here\n", n);
}

// holdup (host): is the guest holding a gun on the host's player, as IS_PLAYER_TARGETTING_CHAR would ask of a clerk (40 asks: the check
// counts its way up as the script's does)
void
Step_holdup(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	bool yes = false;
	for(int i = 0; i < 40; i++) yes |= GameGuestTargets(me);
	printf("[COOP] test: step holdup: the guest holds a gun on me: %d (aim bit %d, weapon %d, aim yaw %.2f)\n",
		(int)yes, (int)!!(remote.act & COOP_ACT_AIM), remote.weapon, remote.aimYaw);
}

// cut:type[:a[:id]] (host): that cut event goes to the guest, as the script command's hook sends it
void
Step_cut(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	int t = 0, a = 0, id = 0;
	sscanf(args, "%d:%d:%d", &t, &a, &id);
	NoTestScript noScript;
	CCoop::CutEvent(t, a, id);
	printf("[COOP] test: step cut: event %d a %d id %d\n", t, a, id);
}

// gbursttyre:w (guest): tyre w of the nearest host car's copy bursts here, as the guest's bullet does it
void
Step_gbursttyre(CPed *me, const char *verb, char *args)
{
	if(isHost) return;
	CVehicle *best = nil;
	float bd = 900.0f;
	for(int i = 0; i < COOP_MIRROR_VEHS; i++){
		CVehicle *v = guest.mirrorVehs[i].veh;
		if(!v || v == FindPlayerVehicle()) continue;
		float d = (v->GetPosition() - me->GetPosition()).MagnitudeSqr();
		if(d < bd){
			bd = d;
			best = v;
		}
	}
	if(best) best->BurstTyre(atoi(args), true);
	printf("[COOP] test: step gbursttyre: %s\n", best ? "burst" : "no host car near");
}

// crashheli (host): the nearest heli comes crashing down, as MAKE_HELI_COME_CRASHING_DOWN
void
Step_crashheli(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CVehicle *best = nil;
	float bd = 1e12f;
	CPool<CVehicle,CAutomobile> *vp = CPools::GetVehiclePool();	// (CVehiclePool)
	for(int i = 0; i < vp->GetSize(); i++){
		CVehicle *v = vp->GetSlot(i);
		if(!v || !v->IsCar() || !v->IsRealHeli()) continue;
		float d = (v->GetPosition() - me->GetPosition()).MagnitudeSqr();
		if(d < bd){
			bd = d;
			best = v;
		}
	}
	if(best) ((CAutomobile*)best)->bHeliDestroyed = true;
	printf("[COOP] test: step crashheli: %s\n", best ? "falling" : "no heli");
}

// notarget (host): the nearest script ped is never targetted, as SET_CHAR_NEVER_TARGETTED
void
Step_notarget(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CPed *pp = nil;
	float bd = 1e12f;
	CPool<CPed,CPlayerPed> *pool = CPools::GetPedPool();
	for(int i = 0; i < pool->GetSize(); i++){
		CPed *p = pool->GetSlot(i);
		if(!p || p->IsPlayer() || p == proxy || p->CharCreatedBy != MISSION_CHAR) continue;
		float d = (p->GetPosition() - me->GetPosition()).MagnitudeSqr();
		if(d < bd){
			bd = d;
			pp = p;
		}
	}
	if(pp) pp->bNeverEverTargetThisPed = true;
	printf("[COOP] test: step notarget: %s\n", pp ? "set" : "no script ped");
}

// gunship (either side): the vehicle this player flies counts one round of its fixed gun, as the Hunter's or Sea Sparrow's gun does
// when the handbrake key fires it
void
Step_gunship(CPed *me, const char *verb, char *args)
{
	CVehicle *v = FindPlayerVehicle();
	if(v) CCoop::BoatGunFired(v);
	printf("[COOP] test: step gunship: %s\n", v ? "one round" : "on foot");
}

// stunt:ms (guest): its player's last wheelie lasted ms over 50 m, as CPlayerInfo::Process leaves it for GET_WHEELIE_STATS
void
Step_stunt(CPed *me, const char *verb, char *args)
{
	CPlayerInfo &spi = CWorld::Players[CWorld::PlayerInFocus];
	spi.m_nLastTimeSpentOnWheelie = atoi(args);
	spi.m_nLastDistanceTravelledOnWheelie = 50.0f;
	printf("[COOP] test: step stunt: wheelie %d ms\n", atoi(args));
}

// storystats (host): three of the story's stats change, as a robbed store, a hit and a vigilante level would change them
void
Step_storystats(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CStats::StoresKnockedOff = 7.0f;
	CStats::Assassinations = 3.0f;
	CStats::HighestLevelVigilanteMission = 12;
	printf("[COOP] test: step storystats: 7 stores, 3 assassinations, vigilante level 12\n");
}

// havoc:n (host): the player's havoc counter (BIKE_2's chaos meter reads it) rises by n, as damage the player causes would
void
Step_havoc(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CWorld::Players[CWorld::PlayerInFocus].m_nHavocLevel += atoi(args);
	printf("[COOP] test: step havoc: now %d\n", (int)CWorld::Players[CWorld::PlayerInFocus].m_nHavocLevel);
}

// worldflags[:event,riot,flags] (host with arguments: sets tonight's event, the riot's intensity, 1 = leaflets 2 = met Debbie Harry;
// either side: prints them)
void
Step_worldflags(CPed *me, const char *verb, char *args)
{
	int ev, riot, fl;
	if(isHost && sscanf(args, "%d,%d,%d", &ev, &riot, &fl) == 3){
		CScrollBar::TonightsEvent = ev;
		CTheScripts::RiotIntensity = riot;
		CStats::PamphletMissionPassed = fl & 1;
		CTheScripts::bPlayerHasMetDebbieHarry = (fl & 2) != 0;
	}
	printf("[COOP] test: step worldflags: event %d riot %d leaflets %d debbie %d\n",
		(int)CScrollBar::TonightsEvent, (int)CTheScripts::RiotIntensity, (int)CStats::PamphletMissionPassed,
		(int)CTheScripts::bPlayerHasMetDebbieHarry);
}

// garagewire (either side): every garage packed for the wire and built again from it (as a guest with no garages of its own builds it),
// compared with the original
void
Step_garagewire(CPed *me, const char *verb, char *args)
{
	int used = 0, rotated = 0;
	float worst = 0.0f, worstZ = 0.0f;
	int worstAt = -1;
	for(int i = 0; i < (int)CGarages::NumGarages && CGarages::NumGarages < NUM_GARAGES; i++){
		CGarage &o = CGarages::aGarages[i];
		if(!o.IsUsed()) continue;
		float box[6];
		uint8 pad = 0;
		GameGarageWire(o, box, &pad);
		uint32 before = CGarages::NumGarages;
		GameAddGarage(box, pad, o.m_eGarageType, o.m_nTargetModelIndex);
		if(CGarages::NumGarages == before) continue;
		CGarage &c = CGarages::aGarages[before];
		used++;
		if(Abs(o.m_vDir1.x) > 0.01f && Abs(o.m_vDir1.y) > 0.01f) rotated++;
		CVector2D a3 = o.m_vecCorner1 + o.m_vDir2*o.m_fDir2Len, b3 = c.m_vecCorner1 + c.m_vDir2*c.m_fDir2Len;
		float e = Max(Max((o.m_vecCorner1 - c.m_vecCorner1).Magnitude(), (a3 - b3).Magnitude()),
			Max(Abs(o.m_fDir1Len - c.m_fDir1Len),
				Max(Max(Abs(o.m_fInfX - c.m_fInfX), Abs(o.m_fSupX - c.m_fSupX)),
					Max(Abs(o.m_fInfY - c.m_fInfY), Abs(o.m_fSupY - c.m_fSupY)))));
		if(e > 0.05f)
			printf("[COOP] test: garagewire %d type %d: c1 %.2f %.2f dir1 %.3f %.3f len %.2f dir2 %.3f %.3f len %.2f x %.1f..%.1f y %.1f..%.1f -> c1 %.2f %.2f dir1 %.3f %.3f len %.2f dir2 %.3f %.3f len %.2f x %.1f..%.1f y %.1f..%.1f (error %.2f)\n",
				i, (int)o.m_eGarageType, o.m_vecCorner1.x, o.m_vecCorner1.y, o.m_vDir1.x, o.m_vDir1.y, o.m_fDir1Len, o.m_vDir2.x,
				o.m_vDir2.y, o.m_fDir2Len, o.m_fInfX, o.m_fSupX, o.m_fInfY, o.m_fSupY, c.m_vecCorner1.x, c.m_vecCorner1.y, c.m_vDir1.x,
				c.m_vDir1.y, c.m_fDir1Len, c.m_vDir2.x, c.m_vDir2.y, c.m_fDir2Len, c.m_fInfX, c.m_fSupX, c.m_fInfY, c.m_fSupY, e);
		if(e > worst){
			worst = e;
			worstAt = i;
		}
		worstZ = Max(worstZ, Max(Abs(o.m_fInfZ - c.m_fInfZ), Abs(o.m_fSupZ - c.m_fSupZ)));
		CGarages::NumGarages = before;
	}
	printf("[COOP] test: step garagewire: %d garages (%d rotated) rebuilt from the wire, worst corner error %.3f m (garage %d), worst height error %.3f m\n",
		used, rotated, worst, worstAt, worstZ);
}

// vehgun (host): the nearest vehicle nobody drives fires its gun: a Predator its fixed pair (the engine's own call), any other as a
// script's FIRE_HUNTER_GUN reports it
void
Step_vehgun(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CVehicle *sv = nil;
	float sd = 1e12f;
	for(int i = 0; i < CPools::GetVehiclePool()->GetSize(); i++){
		CVehicle *v = CPools::GetVehiclePool()->GetSlot(i);
		if(v && v != FindPlayerVehicle() && !(v->pDriver && (v->pDriver->IsPlayer() || CCoop::IsProxy(v->pDriver)))){
			float d = (v->GetPosition() - FindPlayerCoors()).MagnitudeSqr();
			if(d < sd){
				sd = d;
				sv = v;
			}
		}
	}
	if(sv && sv->GetModelIndex() == MI_PREDATOR){
		sv->m_nAmmoInClip = 20;
		sv->m_nGunFiringTime = 0;
		sv->FireFixedMachineGuns();
	}
	else if(sv) CCoop::VehGunFired(sv, 0, nil);
	printf("[COOP] test: step vehgun: vehicle %d model %d\n",
		sv ? CPools::GetVehiclePool()->GetIndex(sv) : -1, sv ? sv->GetModelIndex() : -1);
}

// bigflash (host): a big gun's muzzle flash 5 m north of the host, as ADD_BIG_GUN_FLASH draws one, sent as that command sends it
void
Step_bigflash(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CVector from = FindPlayerCoors() + CVector(0.0f, 5.0f, 1.0f), to = from + CVector(0.0f, 10.0f, 0.0f);
	CWeapon::AddGunFlashBigGuns(from, to);
	CCoop::CutEvent(CUT_BIG_GUN_FLASH, 0, 0, 0, &from, nil, &to);
	printf("[COOP] test: step bigflash at %.0f %.0f %.0f\n", from.x, from.y, from.z);
}

// swatrope:x,y,z (host): a SWAT man comes down a rope there, as CREATE_SWAT_ROPE makes one
void
Step_swatrope(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CVector at(0.0f, 0.0f, 0.0f);
	sscanf(args, "%f,%f,%f", &at.x, &at.y, &at.z);
	if(!CStreaming::HasModelLoaded(MI_SWAT)){
		CStreaming::RequestModel(MI_SWAT, STREAMFLAGS_DONT_REMOVE);
		CStreaming::LoadAllRequestedModels(false);
	}
	printf("[COOP] test: step swatrope: %s at %.0f %.0f %.0f\n",
		CRopes::CreateRopeWithSwatComingDown(at) ? "made" : "refused", at.x, at.y, at.z);
}

// pedphone (host): the nearest ped on foot answers a mobile, as SET_CHAR_ANSWERING_MOBILE makes it
void
Step_pedphone(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CPed *sp = nil;
	float sd = 1e12f;
	for(int i = 0; i < CPools::GetPedPool()->GetSize(); i++){
		CPed *q = CPools::GetPedPool()->GetSlot(i);
		if(q && !q->IsPlayer() && !CCoop::IsProxy(q) && !q->bInVehicle){
			float d = (q->GetPosition() - FindPlayerCoors()).MagnitudeSqr();
			if(d < sd){
				sd = d;
				sp = q;
			}
		}
	}
	if(sp) sp->SetAnswerMobile();
	printf("[COOP] test: step pedphone: ped %d\n", sp ? CPools::GetPedRef(sp) : -1);
}

// synced (either side): the clock the airport's planes and the traffic lights run off, against the box's wall clock (the same
// difference on both games = in step)
void
Step_synced(CPed *me, const char *verb, char *args)
{
	printf("[COOP] test: step synced: synced ms %u less wall %u = %d, lights %d %d %d\n",
		CCoop::SyncedMs(), NowMs(), (int32)(CCoop::SyncedMs() - NowMs()), (int)CTrafficLights::LightForCars1(),
		(int)CTrafficLights::LightForCars2(), (int)CTrafficLights::LightForPeds());
}

// pilot (host): the nearest helicopter gets a driver, as a script's or the AI's has
void
Step_pilot(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CVehicle *hv = nil;
	float hd = 1e12f;
	for(int i = 0; i < CPools::GetVehiclePool()->GetSize(); i++){
		CVehicle *v = CPools::GetVehiclePool()->GetSlot(i);
		if(v && v->IsCar() && ((CAutomobile*)v)->IsRealHeli()){
			float d = (v->GetPosition() - FindPlayerCoors()).MagnitudeSqr();
			if(d < hd){
				hd = d;
				hv = v;
			}
		}
	}
	if(hv && !hv->pDriver){
		CPed *pp = CPopulation::AddPed(PEDTYPE_COP, COP_STREET, hv->GetPosition() + CVector(2.0f, 0.0f, 1.0f));
		if(pp){
			pp->CharCreatedBy = MISSION_CHAR;
			WarpSeat(pp, hv, 0);
		}
	}
	printf("[COOP] test: step pilot: heli %d, driver %d\n",
		hv ? CPools::GetVehiclePool()->GetIndex(hv) : -1, hv && hv->pDriver ? 1 : 0);
}

// stinger:x,y,heading (host): a street cop set down there lays its spike strip along its heading (11 m), as ProcessStingerCop does
// before a fleeing car
void
Step_stinger(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	float sx, sy, sh = 0.0f;
	if(sscanf(args, "%f,%f,%f", &sx, &sy, &sh) < 2){
		printf("[COOP] test: step stinger: needs x,y[,heading]\n");
		return;
	}
	CStreaming::RequestModel(MI_COP, 0);
	CStreaming::LoadAllRequestedModels(false);
	CVector at(sx, sy, CWorld::FindGroundZForCoord(sx, sy) + 1.0f);
	CCopPed *cop = (CCopPed*)CPopulation::AddPed(PEDTYPE_COP, COP_STREET, at);
	if(!cop){
		printf("[COOP] test: step stinger: no cop\n");
		return;
	}
	cop->CharCreatedBy = MISSION_CHAR;
	cop->SetHeading(DEGTORAD(sh));
	cop->m_fRotationCur = cop->m_fRotationDest = DEGTORAD(sh);
	cop->m_bThrowsSpikeTrap = true;
	cop->m_pStinger->Deploy(cop);
	printf("[COOP] test: step stinger: cop at %.1f %.1f %.1f, strip %s\n",
		at.x, at.y, at.z, cop->m_pStinger->bIsDeployed ? "thrown" : "NOT thrown");
}

// camera (either side): the camera with 36 shots in this player's hand (then key:r1 raises it and key:circle takes the photograph:
// CWeapon::TakePhotograph's own view test)
void
Step_camera(CPed *me, const char *verb, char *args)
{
	CPlayerPed *w = FindPlayerPed();
	int mi = CWeaponInfo::GetWeaponInfo(WEAPONTYPE_CAMERA)->m_nModelId;
	if(mi > 0 && !CStreaming::HasModelLoaded(mi)){
		CStreaming::RequestModel(mi, STREAMFLAGS_DONT_REMOVE);
		CStreaming::LoadAllRequestedModels(false);
	}
	TestGiveWeapon(w, WEAPONTYPE_CAMERA, 36);
	TestInHand(w, WEAPONTYPE_CAMERA);
	printf("[COOP] test: step camera: in hand (weapon %d), camera mode %d; current slot %d selected %d, slot %d holds %d ammo %d\n",
		(int)w->GetWeapon()->m_eWeaponType, (int)TheCamera.Cams[TheCamera.ActiveCam].Mode, (int)w->m_currentWeapon,
		(int)w->m_nSelectedWepSlot, w->GetWeaponSlot(WEAPONTYPE_CAMERA),
		(int)w->m_weapons[w->GetWeaponSlot(WEAPONTYPE_CAMERA)].m_eWeaponType,
		(int)w->m_weapons[w->GetWeaponSlot(WEAPONTYPE_CAMERA)].m_nAmmoTotal);
}

// photo[:m=model] (either side): the nearest ped of that model (the nearest script ped without m=) is photographed as
// CWeapon::TakePhotograph marks it (the camera's own view test is not run: no first person camera in a test); a guest tells the host
void
Step_photo(CPed *me, const char *verb, char *args)
{
	const char *pm = strstr(args, "m=");
	int want = pm ? atoi(pm + 2) : -1;
	CPed *pp = nil;
	float bd = 1e12f;
	CPool<CPed,CPlayerPed> *pool = CPools::GetPedPool();
	for(int i = 0; i < pool->GetSize(); i++){
		CPed *p = pool->GetSlot(i);
		if(!p || p->IsPlayer() || p == proxy || p->m_fHealth <= 0.0f || (want >= 0 && p->GetModelIndex() != want)
			|| (want < 0 && p->CharCreatedBy != MISSION_CHAR))
			continue;
		if(!isHost && !FindMirrorPed(p)) continue;
		float d = (p->GetPosition() - me->GetPosition()).MagnitudeSqr();
		if(d < bd){
			bd = d;
			pp = p;
		}
	}
	if(!pp){
		printf("[COOP] test: step photo: no ped\n");
		return;
	}
	pp->bHasBeenPhotographed = true;
	CCoop::PedPhotographed(pp);
	printf("[COOP] test: step photo: ped %d (model %d) photographed\n", pool->GetIndex(pp), pp->GetModelIndex());
}


bool
GameShootPlane(CPed *me, char *args, CVector &at, float &dist)
{
	printf("[COOP] test: step shoot: no drug plane in this game\n");
	return false;
}
bool GamePlaneRocketTest(CVector *at) { return false; }
void GameShotFired(bool heli, char *args) {}
void
GameTestWatch(void)
{
	for(int i = 0; i < scriptOrderN; i++){	// the scriptdriver/scriptpassenger steps' peds: once seated in the car they were ordered into
		if(scriptOrder[i].done) continue;
		CPed *p = CPools::GetPed(scriptOrder[i].ped);
		CVehicle *v = CPools::GetVehicle(scriptOrder[i].veh);
		if(!p || !v){
			scriptOrder[i].done = true;
			printf("[COOP] test: scriptorder: ped or car %d is gone\n", scriptOrder[i].veh);
			continue;
		}
		if(!p->bInVehicle || p->m_pMyVehicle != v) continue;
		int seat = -1;
		if(v->pDriver == p) seat = 0;
		for(int s = 0; s < (int)ARRAY_SIZE(v->pPassengers); s++) if(v->pPassengers[s] == p) seat = s + 1;
		scriptOrder[i].done = true;
		printf("[COOP] test: scriptorder: %s %d sits in car %d %s (seat %d), driver %s\n",
			scriptOrder[i].host ? "the host" : "script ped", CPools::GetPedPool()->GetIndex(p), HandleOfVehicle(v),
			seat == 0 ? "as driver" : "as passenger", seat,
			!v->pDriver ? "nobody" : v->pDriver == proxy ? "the guest" : v->pDriver->IsPlayer() ? "the host" : "a ped");
	}
}
bool GameSpotFix(const char *name, CVector &to) { return false; }

void
GameDropMissionCleanup(void)
{
	// VC's intro mission starts with the player riding in Ken's car; the placements want it on foot
	if(FindPlayerPed() && FindPlayerPed()->InVehicle()){
		CVehicle *kens = FindPlayerPed()->m_pMyVehicle;
		::WarpPlayerOutOfCar(FindPlayerPed());
		if(kens) DestroyVehicleAndDriverAndPassengers(kens);
	}
}

int
GameTestCivModel(void)	// an ordinary ped model (a special model in a seat left the ped's animation list garbage)
{
	int npModel = -1;
	CModelInfo::GetModelInfo("bmost", &npModel);
	CStreaming::RequestModel(npModel, STREAMFLAGS_DEPENDENCY);
	return npModel;
}

void
GameGarageShape(CGarage &g, CVector2D &mid, CVector2D &along, float &l1, float &l2)	// VC garages are rotated rectangles
{
	mid = g.m_vecCorner1 + g.m_vDir1*(g.m_fDir1Len*0.5f) + g.m_vDir2*(g.m_fDir2Len*0.5f);
	l1 = g.m_fDir1Len;
	l2 = g.m_fDir2Len;
	along = l1 >= l2 ? g.m_vDir1 : g.m_vDir2;
}

// (a boat made as a CAutomobile read wheels it has none of; a helicopter made as a CAutomobile wrote its suspension lines into the shared
// ped collision model; a bike is a CBike)
CVehicle *
GameNewVehicle(int model, uint8 createdBy)
{
	if(CModelInfo::IsHeliModel(model)) return new CHeli(model, createdBy);
	if(CModelInfo::IsBikeModel(model)) return new CBike(model, createdBy);
	if(CModelInfo::IsBoatModel(model)) return new CBoat(model, createdBy);
	return new CAutomobile(model, createdBy);
}
bool GameFlyableHeli(int model) { return true; }


// COOP_BADGROUND=<frame>: for a second the triangle the test's ped (COOP_SPAWNPED) remembers standing on (CPed+0x120, three corners and a valid
// byte at +0x24) is an upright one whose plane goes exactly through the ped: the exe's ground check divides 0 by 0 on it and says the ped
// stands at a height that is no number. Not a player's: the exe asks that triangle only for peds of another type than the first player's, and
// only while the ped's distance from it (+0x148) is short
bool
Hook_COOP_BADGROUND(void)
{
	enum { STORED_TRIANGLE = 0x120, STORED_TRIANGLE_VALID = 0x144, STORED_TRIANGLE_DISTANCE = 0x148, LASTS_FRAMES = 30 };
	CPed *ped = TestPed();
	int from = EnvFrame("COOP_BADGROUND");
	if(!getenv("COOP_BADGROUND") || !ped || ped->bInVehicle || frames < from || frames >= from + LASTS_FRAMES) return false;
	CVector p = ped->GetPosition(), *corner = &AsiAt<CVector>(ped, STORED_TRIANGLE);
	corner[0] = CVector(p.x, p.y - 2.0f, p.z - 3.0f);
	corner[1] = CVector(p.x, p.y + 2.0f, p.z - 3.0f);
	corner[2] = CVector(p.x, p.y, p.z + 3.0f);
	AsiAt<bool>(ped, STORED_TRIANGLE_VALID) = true;
	AsiAt<float>(ped, STORED_TRIANGLE_DISTANCE) = 0.0f;
	ped->m_vecMoveSpeed.z = -0.02f;	// the exe asks for no ground under a ped that does not move at all
	if(frames == from) printf("[COOP] test: ped %d stands in the plane of an upright triangle at %.2f %.2f %.2f\n", CPools::GetPedRef(ped), p.x, p.y, p.z);
	if(frames == from + LASTS_FRAMES - 1) printf("[COOP] test: the upright triangle is over, ped at %.2f %.2f %.2f\n", p.x, p.y, p.z);
	return false;
}

// COOP_STANDAT=<frame>, COOP_STANDPOS=x,y,z: for two seconds my player is held at exactly this x and y (every bit counts: one float further the
// exe's ground check is right again); z is set once, after that the ground check decides it
bool
Hook_COOP_STANDAT(void)
{
	enum { LASTS_FRAMES = 60 };
	CPed *me = FindPlayerPed();
	const char *pos = getenv("COOP_STANDPOS");
	int from = EnvFrame("COOP_STANDAT");
	float x, y, z;
	if(!getenv("COOP_STANDAT") || !pos || !me || me->bInVehicle || frames < from || frames >= from + LASTS_FRAMES) return false;
	if(sscanf(pos, "%f,%f,%f", &x, &y, &z) != 3) return false;
	CVector was = me->GetPosition();
	if(frames == from) printf("[COOP] test: my player held at %.9g %.9g\n", x, y);
	if(frames == from + LASTS_FRAMES - 1) printf("[COOP] test: my player held no longer, at %.2f %.2f %.2f\n", was.x, was.y, was.z);
	if(was.z != was.z) return false;	// without the fix: the game goes on with what its ground check gave
	me->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
	me->GetMatrix().GetPosition() = CVector(x, y, frames == from ? z : was.z);
	return false;
}

// test only (a linked guest): COOP_GUESTSAVE=<when>[,slot] calls the exe's save function as another mod would (default slot 7);
// COOP_GUESTLOADFLAGS=<when>[,slot] sets the menu's load flags as another mod would (slot 1). Both are to be refused (GuestRefusesSave)
static int
TestSlot(const char *name, int fallback)
{
	const char *comma = strchr(getenv(name), ',');
	return comma ? atoi(comma + 1) : fallback;
}
bool
Hook_COOP_GUESTSAVE(void)
{
	if(!getenv("COOP_GUESTSAVE") || TestHost() || !guest.guestActive || frames != EnvFrame("COOP_GUESTSAVE")) return false;
	int slot = TestSlot("COOP_GUESTSAVE", 7);
	CFileMgr::SetDir("");
	bool ok = GameSaveSlot(slot - 1);
	printf("[COOP] test: guest's save in slot %d asked of the exe: %s (error %d)\n", slot, ok ? "saved" : "not saved",
		(int)PcSaveHelper.nErrorCode);
	return false;
}
bool
Hook_COOP_GUESTLOADFLAGS(void)
{
	if(!getenv("COOP_GUESTLOADFLAGS") || TestHost() || !guest.guestActive || frames != EnvFrame("COOP_GUESTLOADFLAGS")) return false;
	int slot = TestSlot("COOP_GUESTLOADFLAGS", 1);
	void *menu = &FrontEndMenuManager;
	FrontEndMenuManager.m_nCurrentSaveSlot = slot - 1;
	*(bool *)ADDR_b_FoundRecentSavedGameWantToLoad = true;
	MenuWantToLoad(menu) = true;
	MenuWantToRestart(menu) = true;
	printf("[COOP] test: guest's load flags set for slot %d\n", slot);
	return false;
}

bool
Hook_COOP_ANSWERCELL(void)
{
	// test only (guest): the answer key held 20 frames once the cellphone's "ANSWER" help shows here (the guest takes the call)
	static int held;
	if(!getenv("COOP_ANSWERCELL") || !guest.guestActive || held >= 20) return false;
	if(!held){
		const wchar *want = TheText.Get("ANSWER");
		int i = 0;
		while(want[i] && want[i] != '~' && CHud::m_HelpMessage[i] == want[i]) i++;
		if(i < 5 || (want[i] && want[i] != '~')) return false;	// up to the key token, which the help shows substituted
		printf("[COOP] test: answer key pressed\n");
	}
	held++;
	CPad::GetPad(0)->NewState.LeftShoulder1 = 255;
	return false;
}

bool
Hook_COOP_RCGIVE(void)
{
	static bool done;
	// test only (host): the script's GIVE_REMOTE_CONTROLLED_MODEL_TO_PLAYER, the model from COOP_RCMODEL (default the RC goblin) 10 m ahead
	// of the player
	if(getenv("COOP_RCGIVE") && isHost && !done && coopState == COOP_LINKED && haveRemote && frames >= EnvFrame("COOP_RCGIVE")
		&& FindPlayerPed()){
		done = true;
		CVector p = FindPlayerCoors() + FindPlayerPed()->GetForward()*10.0f;
		int mdl = getenv("COOP_RCMODEL") ? atoi(getenv("COOP_RCMODEL")) : MI_RCGOBLIN;
		// the script loads it first
		CStreaming::RequestModel(mdl, STREAMFLAGS_DONT_REMOVE);
		CStreaming::LoadAllRequestedModels(false);
		CRemote::GivePlayerRemoteControlledCar(p.x, p.y, p.z + 1.0f, 0.0f, mdl);
		printf("[COOP] test: the host's RC car given\n");
	}
	return false;
}

bool
Hook_COOP_RCFLY(void)
{
	// test only (both sides): in an RC car hold the throttle for COOP_RCFLYMS ms (default 3000: it climbs), then let go; once a second
	// every RC car this game knows is logged
	if(!getenv("COOP_RCFLY") || frames < EnvFrame("COOP_RCFLY") || !(isHost || guest.guestActive)) return false;
	CPlayerInfo &pl = CWorld::Players[0];
	static uint32 from, said;
	uint32 now = NowMs();
	if(pl.m_pRemoteVehicle && !pl.m_bInRemoteMode){
		if(!from) from = now;
		// COOP_RCFLYTO=<z>: instead the throttle is held while the car is below that height, for at most RC_CLIMB_MAX_MS (a host at 38 fps
		// climbed 4 m in the 3 s the guest climbed 12 m)
		const int32 RC_CLIMB_MAX_MS = 20000;
		bool climb = getenv("COOP_RCFLYTO")
			? pl.m_pRemoteVehicle->GetPosition().z < atof(getenv("COOP_RCFLYTO")) && (int32)(now - from) < RC_CLIMB_MAX_MS
			: (int32)(now - from) < (getenv("COOP_RCFLYMS") ? atoi(getenv("COOP_RCFLYMS")) : 3000);
		if(climb) CPad::GetPad(0)->NewState.Cross = 255;
		// COOP_RCFIRE: the fire button, a tap every 3 s after the climb
		if(getenv("COOP_RCFIRE") && (int32)(now - from) > 4000 && (frames % 90) < 3) CPad::GetPad(0)->NewState.Circle = 255;
	}
	if(CoopEveryAt(now, said, 1000)){
		for(int i = 0; i < CPools::GetVehiclePool()->GetSize(); i++){
			CVehicle *v = CPools::GetVehiclePool()->GetSlot(i);
			if(v && (v->GetModelIndex() == MI_RCGOBLIN || v->GetModelIndex() == MI_RCRAIDER || v->GetModelIndex() == MI_RCBARON))
				printf("[COOP] test: RC car %d%s at %.1f %.1f %.1f status %d\n",
					CPools::GetVehicleRef(v), v == pl.m_pRemoteVehicle ? " (mine)" : "", v->GetPosition().x, v->GetPosition().y,
					v->GetPosition().z, v->GetStatus());
		}
	}
	return false;
}

bool
Hook_COOP_RCHIT(void)
{
	// test only (host): SERG3's worker $3311 hits the guest's RC copy for 50 with its hammer, once (the hit goes to the guest)
	if(!getenv("COOP_RCHIT") || !isHost || frames < EnvFrame("COOP_RCHIT") || !host.game.rcRef) return false;
	static bool done;
	CVehicle *v = CPools::GetVehicle(host.game.rcRef);
	CPed *p = CPools::GetPedPool()->GetAt(*(int32*)&CTheScripts::ScriptSpace[3311*4]);
	// (a wreck: once the script's RC stage runs, $3391)
	// (the guest has taken its RC by then, and brought it to the worker: the worker's copy is on the guest's list)
	if(done || !v || !p || (int32)(NowMs() - host.game.rcMadeAt) < 8000 || (p->m_carInObjective != v && !getenv("COOP_RCHIT_DMG"))
		|| (getenv("COOP_RCHIT_DMG") && *(int32*)&CTheScripts::ScriptSpace[3391*4] != 1))
		return false;
	done = true;
	// COOP_RCHIT_DMG: another damage (2000 wrecks it)
	v->InflictDamage(p, WEAPONTYPE_HAMMER, getenv("COOP_RCHIT_DMG") ? atof(getenv("COOP_RCHIT_DMG")) : 50.0f, v->GetPosition());
	int g = CWeaponInfo::GetWeaponInfo(p->GetWeapon()->m_eWeaponType)->m_AnimToPlay;
	// its swing, as SetAttack starts it (the guest's copy plays it)
	if(p->m_rwObject) CAnimManager::BlendAnimation(p->GetClump(), (AssocGroupId)g, ANIM_MELEE_ATTACK, 8.0f);
	printf("[COOP] test: worker hit the guest's RC copy (weapon %d)\n", p->GetWeapon()->m_eWeaponType);
	return false;
}

static void
WorkerAnimLine(CPed *p, int id, const char *side)
{
	char buf[400];
	int n = 0;
	for(CAnimBlendAssociation *a = RpAnimBlendClumpGetFirstAssociation(p->GetClump()); a && n < 360; a = RpAnimBlendGetNextAssociation(a))
		if(a->blendAmount > 0.05f || a->blendDelta > 0.0f)
			n += snprintf(buf + n, sizeof(buf) - n, " %d/%d@%.2f(%.2f%s%s)", a->groupId, a->animId, a->blendAmount, a->currentTime,
				(a->flags & ASSOC_MOVEMENT) ? "m" : "", (a->flags & ASSOC_PARTIAL) ? "p" : "");
	buf[n] = 0;
	printf("[COOP] workeranims %s ped %d state %d move %d speed %.2f at %.1f %.1f:%s\n",
		side, id, p->m_nPedState, p->m_nMoveState, p->m_vecMoveSpeed.Magnitude2D()*50.0f, p->GetPosition().x, p->GetPosition().y,
		n ? buf : " none");
}

bool
Hook_COOP_WORKERANIMS(void)
{
	// trace (both sides, Demolition Man): every 250 ms each armed worker's whole anim list, host's own and the guest's copy
	if(!getenv("COOP_WORKERANIMS")) return false;
	static uint32 last;
	if(last && (int32)(NowMs() - last) < 250) return false;
	last = NowMs();
	if(isHost){
		for(int g = 3311; g <= 3318; g++){
			CPed *p = CPools::GetPedPool()->GetAt(*(int32*)&CTheScripts::ScriptSpace[g*4]);
			if(p && p->m_rwObject && !p->DyingOrDead()) WorkerAnimLine(p, CPools::GetPedPool()->GetIndex(p), "host");
		}
	}else if(guest.guestActive){
		for(int i = 0; i < COOP_MIRROR_PEDS; i++){
			MirrorPed &m = guest.mirrorPeds[i];
			if(!m.ped || !m.ped->m_rwObject || m.weapon <= 0 || m.ped->DyingOrDead()) continue;
			WorkerAnimLine(m.ped, m.id, "guest");
			// moved over 0.3 m in 250 ms with no walk or run drawn: it slides
			static struct { int32 id; CVector at; } was[COOP_MIRROR_PEDS];
			float gaitBlend = 0.0f;
			for(int g = ANIM_STD_WALK; g <= ANIM_STD_RUNFAST; g++)
				if(CAnimBlendAssociation *a = RpAnimBlendClumpGetAssociation(m.ped->GetClump(), g))
					gaitBlend = Max(gaitBlend, a->blendAmount);
			if(was[i].id == m.id && (m.ped->GetPosition() - was[i].at).Magnitude2D() > 0.3f && gaitBlend < 0.5f)
				printf("[COOP] workeranims guest ped %d slides %.1f m with no gait drawn\n",
					m.id, (m.ped->GetPosition() - was[i].at).Magnitude2D());
			was[i].id = m.id;
			was[i].at = m.ped->GetPosition();
		}
	}
	return false;
}

bool
Hook_COOP_RCBOMB(void)
{
	// test only (both sides, Demolition Man): the RC car goes onto the bomb at COOP_RCBOMB_PICK=x,y (nearest object within 3 m), 1.5 s
	// later above COOP_RCBOMB_DROP=x,y,z, and the fire button is pressed there
	if(!getenv("COOP_RCBOMB") || frames < EnvFrame("COOP_RCBOMB") || !(isHost || guest.guestActive)) return false;
	CPlayerInfo &pl = CWorld::Players[0];
	CVehicle *rc = pl.m_pRemoteVehicle;
	static uint32 t0;
	static int phase;
	static bool said;
	uint32 now = NowMs();
	// the script's intro holds the pad until the RC is flown
	if(!rc || pl.m_bInRemoteMode || CPad::GetPad(0)->ArePlayerControlsDisabled()) return false;
	float px, py, dx, dy, dz;
	// no pick-up spot: the plane's bomb is carried from the start (HAT_2)
	bool pick = getenv("COOP_RCBOMB_PICK") && sscanf(getenv("COOP_RCBOMB_PICK"), "%f,%f", &px, &py) == 2;
	if(sscanf(getenv("COOP_RCBOMB_DROP") ? getenv("COOP_RCBOMB_DROP") : "", "%f,%f,%f", &dx, &dy, &dz) != 3) return false;
	// COOP_RCBOMB_WAIT=ms after the RC is first flyable (both sides' hooks pass the intro at the same moment)
	static uint32 ready;
	if(!ready) ready = now;
	if(getenv("COOP_RCBOMB_WAIT") && (int32)(now - ready) < atoi(getenv("COOP_RCBOMB_WAIT"))) return false;
	if(phase == 0 && !pick){
		t0 = now;
		phase = 1;
	}
	if(phase == 0){
		CObject *best = nil;
		float bd = 3.0f;
		for(int i = 0; i < CPools::GetObjectPool()->GetSize(); i++){
			CObject *o = CPools::GetObjectPool()->GetSlot(i);
			if(!o) continue;
			float d = (CVector2D(o->GetPosition()) - CVector2D(px, py)).Magnitude();
			if(d < bd){
				bd = d;
				best = o;
			}
		}
		if(!best) return false;
		rc->Teleport(best->GetPosition());
		rc->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
		printf("[COOP] test: RC car onto the bomb at %.1f %.1f %.1f\n",
			best->GetPosition().x, best->GetPosition().y, best->GetPosition().z);
		t0 = now;
		phase = 1;
	// COOP_RCBOMB_HOLD=ms carried before the drop
	}else if(phase == 1 && (int32)(now - t0) > (getenv("COOP_RCBOMB_HOLD") ? atoi(getenv("COOP_RCBOMB_HOLD")) : 1500)){
		rc->Teleport(CVector(dx, dy, dz));
		rc->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
		printf("[COOP] test: RC car above the target\n");
		t0 = now;
		phase = 2;
	}else if(phase == 2){
		CPad::GetPad(0)->NewState.Cross = getenv("COOP_RCBOMB_LIFT") ? atoi(getenv("COOP_RCBOMB_LIFT"))
			: 255;	/* hold the RC up (COOP_RCBOMB_LIFT=0..255: the throttle, a hover below full) */
		// COOP_RCBOMB_PEDS=x,y,z;x,y,z..: then onto the head of the ped nearest each spot (within 6 m), 3 s apart, the rotor through it
		static int nextSpot;
		static uint32 spotAt;
		const char *sl = getenv("COOP_RCBOMB_PEDS");
		if(sl && spotAt) CPad::GetPad(0)->NewState.Cross = 0;	// no lift over a ped: it climbed clear of their heads
		if(sl && (!spotAt || (int32)(now - spotAt) > 3000)){
			const char *c = sl;
			for(int i = 0; i < nextSpot && c; i++){
				c = strchr(c, ';');
				if(c) c++;
			}
			float sx, sy, sz;
			if(c && sscanf(c, "%f,%f,%f", &sx, &sy, &sz) == 3){
				spotAt = now;
				nextSpot++;
				CPed *best = nil;
				float bd = 6.0f;
				for(int i = 0; i < CPools::GetPedPool()->GetSize(); i++){
					CPed *p = CPools::GetPedPool()->GetSlot(i);
					if(!p || p->IsPlayer() || p->m_fHealth <= 0.0f) continue;
					float d = (p->GetPosition() - CVector(sx, sy, sz)).Magnitude();
					if(d < bd){
						bd = d;
						best = p;
					}
				}
				CVector ofs(0.0f, 0.0f, 0.3f);	// COOP_RCBOMB_PEDOFS=dx,dy,dz: beside the ped instead (it runs to the RC)
				if(getenv("COOP_RCBOMB_PEDOFS")) sscanf(getenv("COOP_RCBOMB_PEDOFS"), "%f,%f,%f", &ofs.x, &ofs.y, &ofs.z);
				if(best){
					rc->Teleport(best->GetPosition() + ofs);
					rc->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
				}
				printf("[COOP] test: RC car onto the ped near %.0f %.0f %.0f (%s)\n", sx, sy, sz, best ? "found" : "none");
			}
		}
		if((int32)(now - t0) > 250 && (int32)(now - t0) < 900){
			CPad::GetPad(0)->NewState.Circle = 255;
			if(!said){
				said = true;
				printf("[COOP] test: fire pressed\n");
			}
		}
	}
	return false;
}

bool
Hook_COOP_MANYBLIPS(void)
{
	// test only (host): N short-range coord blips in a grid, past what one misc packet carries
	if(getenv("COOP_MANYBLIPS") && frames == EnvFrame("COOP_MANYBLIPS_AT")){
		int n = atoi(getenv("COOP_MANYBLIPS"));
		for(int i = 0; i < n; i++){
			int idx = CRadar::SetShortRangeCoordBlip(BLIP_COORD, CVector(-1000.0f + (i%10)*150.0f, -1500.0f + (i/10)*150.0f, 10.0f), 3,
				BLIP_DISPLAY_BOTH);
			if(idx >= 0) CRadar::ChangeBlipScale(idx, 2);
		}
		printf("[COOP] test: %d blips added\n", n);
	}
	return false;
}




bool
Hook_COOP_NODEPROBE(void)
{
	// test only: path nodes round the player, or round each x,y of COOP_NODEPROBE_AT=x,y;x,y;... (the car maker wants enabled nodes in a
	// ring 80-140 m out)
	if(getenv("COOP_NODEPROBE") && frames == EnvFrame("COOP_NODEPROBE") && FindPlayerPed()){
		const char *at = getenv("COOP_NODEPROBE_AT");
		for(;;){
			CVector pp = FindPlayerPed()->GetPosition();
			float ax, ay;
			int used = 0;
			if(at && sscanf(at, " %f,%f%n", &ax, &ay, &used) == 2){
				at += used;
				if(*at == ';') at++;
				pp = CVector(ax, ay, 10.0f);
			}
			else if(at) break;
			int cn = 0, dn = 0, ring = 0, pn = 0;
			for(int i = 0; i < ThePaths.m_numCarPathNodes; i++){
				float d = (ThePaths.m_pathNodes[i].GetPosition() - pp).Magnitude2D();
				if(d < 120.0f){
					cn++;
					if(ThePaths.m_pathNodes[i].bDisabled) dn++;
				}
				if(d > 80.0f && d < 140.0f && !ThePaths.m_pathNodes[i].bDisabled) ring++;
			}
			for(int i = ThePaths.m_numCarPathNodes; i < ThePaths.m_numPathNodes; i++)
				if((ThePaths.m_pathNodes[i].GetPosition() - pp).Magnitude2D() < 60.0f) pn++;
			int nc = ThePaths.FindNodeClosestToCoors(pp, PATH_CAR, 100.0f);
			float hd = 0.0f;
			if(nc >= 0 && ThePaths.m_pathNodes[nc].numLinks > 0){
				CVector d = ThePaths.m_pathNodes[ThePaths.ConnectedNode(ThePaths.m_pathNodes[nc].firstLink)].GetPosition()
					- ThePaths.m_pathNodes[nc].GetPosition();
				hd = RADTODEG(CGeneral::GetATanOfXY(d.x, d.y) - HALFPI);
			}
			printf("[COOP] nodeprobe: at %.0f %.0f: %d car nodes within 120 m (%d disabled), %d enabled in the 80-140 m ring, %d ped nodes within 60 m; nearest car node %.1f m at %.1f %.1f, road heading %.0f\n",
				pp.x, pp.y, cn, dn, ring, pn, nc >= 0 ? (ThePaths.m_pathNodes[nc].GetPosition() - pp).Magnitude2D() : -1.0f,
				nc >= 0 ? ThePaths.m_pathNodes[nc].GetPosition().x : 0.0f, nc >= 0 ? ThePaths.m_pathNodes[nc].GetPosition().y : 0.0f, hd);
			if(!at) break;
		}
	}
	return false;
}

bool
Hook_COOP_WATERPROBE(void)
{
	// test only: where the player stands and the nearest open water (the boat spawn's own test), by ring
	if(getenv("COOP_WATERPROBE") && frames == EnvFrame("COOP_WATERPROBE") && FindPlayerPed()){
		CVector pp = FindPlayerPed()->GetPosition();
		printf("[COOP] waterprobe: player at %.1f %.1f %.1f\n", pp.x, pp.y, pp.z);
		for(float r = 5.0f; r <= 300.0f; r += 5.0f)
			for(int a = 0; a < 32; a++){
				CVector q = pp + CVector(Cos(a*PI/16.0f)*r, Sin(a*PI/16.0f)*r, 0.0f);
				float w;
				bool ground;
				if(!CWaterLevel::GetWaterLevelNoWaves(q.x, q.y, q.z, &w)) continue;
				float gz = CWorld::FindGroundZFor3DCoord(q.x, q.y, w + 30.0f, &ground);
				
				if(ground && gz > w - 2.0f) continue;
				printf("[COOP] waterprobe: open water %.0f m away at %.1f %.1f, level %.1f\n", r, q.x, q.y, w);
				return false;
			}
		printf("[COOP] waterprobe: no open water within 300 m\n");
	}
	return false;
}


// test only: the clothes pickups the third mission (The Party) opens: the Ocean View hotel's (PLAYER) and Rafael's (PLAYER2), as its script
// does
bool
Hook_COOP_CLOTHESSHOPS(void)
{
	static bool done;
	if(done || !CTheScripts::pActiveScripts) return false;
	done = true;
	static const struct {
		float x, y, z;
		int shop, handle, open;
	} shops[] = { { 226.4f, -1265.6f, 20.1f, 1, 1284, 1277 }, { 97.5f, -1133.6f, 10.4f, 2, 1285, 1265 } };
	for(const auto &c : shops){
		*CTheScripts::GetPointerToScriptVariable(c.handle*4) = CPickups::GenerateNewOne(CVector(c.x, c.y, c.z), MI_PICKUP_CLOTHES,
			PICKUP_ON_STREET, c.shop);
		*CTheScripts::GetPointerToScriptVariable(c.open*4) = 1;
	}
	printf("[COOP] test: clothes pickups open at the Ocean View hotel and Rafael's\n");
	return false;
}

bool
Hook_COOP_BIKEFALL(void)
{
	static bool felled;
	// test only: every empty bike within 30 m of the host laid on its left side
	if(!getenv("COOP_BIKEFALL") || felled || !isHost || frames < EnvFrame("COOP_BIKEFALL") || !FindPlayerPed()) return false;
	felled = true;
	for(int i = 0; i < CPools::GetVehiclePool()->GetSize(); i++){
		CVehicle *v = CPools::GetVehiclePool()->GetSlot(i);
		if(!v || !v->IsBike() || v->pDriver || (v->GetPosition() - FindPlayerPed()->GetPosition()).Magnitude() > 30.0f) continue;
		CMatrix &m = v->GetMatrix();
		CVector f = m.GetForward();
		f.z = 0.0f;
		f.Normalise();
		m.GetRight() = CVector(0.0f, 0.0f, 1.0f);
		m.GetForward() = f;
		m.GetUp() = CrossProduct(m.GetRight(), f);
		m.GetPosition().z += 0.3f;
		v->SetMoveSpeed(0.0f, 0.0f, 0.0f);
		printf("[COOP] test: bike laid on its side at %.1f %.1f %.1f\n", m.GetPosition().x, m.GetPosition().y, m.GetPosition().z);
	}
	return false;
}

bool
Hook_COOP_BIKEKNOCK(void)
{
	static bool knocked;
	// test only: the avatar pillion of the host's bike thrown the way CBike::KnockOffRider would, through the exe's entry (the
	// plugin's hook spares it and tells its own game)
	if(!getenv("COOP_BIKEKNOCK") || knocked || !isHost || frames < EnvFrame("COOP_BIKEKNOCK") || !FindPlayerPed()) return false;
	knocked = true;
	CVehicle *v = FindPlayerVehicle();
	if(!v || !v->IsBike() || !proxy || proxy->m_pMyVehicle != v){
		printf("[COOP] test: bike knock: no bike under me or no avatar riding it\n");
		return false;
	}
	exe::BikeKnockOffRider(v, 39, 0, proxy, false);	// CBike::KnockOffRider, RAMMEDBYCAR
	printf("[COOP] test: bike knock on the avatar\n");
	return false;
}

bool
Hook_COOP_MELEEBLOW(void)
{
	static bool blown;
	// test only: the exe's one-off blow sound at the host's feet, through its hooked entry (the plugin forwards it as an event)
	if(!getenv("COOP_MELEEBLOW") || blown || !isHost || frames < EnvFrame("COOP_MELEEBLOW") || !FindPlayerPed()) return false;
	blown = true;
	const CVector &p = FindPlayerPed()->GetPosition();
	exe::PlayBlowSound(p.x, p.y, p.z, 20.0f);
	printf("[COOP] test: blow sound at the host's feet\n");
	return false;
}

bool
Hook_COOP_VEHAUDIO(void)
{
	static uint32 at;
	// test only: the audio manager's per-entity block (manager 0x78D718, params 0x28 a piece from +0x1F10) of my car and of a
	// mirror car near me, against the same for mine: what differs when the exe makes no engine sound for the mirror
	if(!getenv("COOP_VEHAUDIO") || (at && (int32)(NowMs() - at) < 1000) || !FindPlayerPed()) return false;
	at = NowMs();
	CVehicle *mine = FindPlayerVehicle();
	CVehicle *mirror = nil, *traffic = nil;
	float bd = 30.0f;
	for(int i = 0; i < CPools::GetVehiclePool()->GetSize() && !mirror; i++){
		CVehicle *v = CPools::GetVehiclePool()->GetSlot(i);
		if(!v || v == mine) continue;
		float d = (v->GetPosition() - FindPlayerPed()->GetPosition()).Magnitude();
		if(FindMirrorVeh(v)){
			if(d < bd){
				bd = d;
				mirror = v;
			}
		}else if(!traffic && d < 30.0f) traffic = v;
	}
	for(int k = 0; k < 3; k++){
		CVehicle *v = k == 0 ? mine : k == 1 ? mirror : traffic;
		if(!v) continue;
		int id = v->m_audioEntityId;
		uint32 *blk = id >= 0 ? (uint32 *)&((cAudioManager *)ADDR_AudioManager)->m_asAudioEntities[id] : nil;
		uint8 gear = VehicleCurrentGear(v);
		printf("[COOP] test: %s car %d model %d status %d eng %d gear %u gas %.2f spd %.2f audio %d blk %08x %08x %08x %08x %08x %08x\n",
			k == 0 ? "my" : k == 1 ? "mirror" : "traffic", CPools::GetVehicleRef(v), v->GetModelIndex(), v->GetStatus(),
			(int)v->bEngineOn, (unsigned)gear, v->m_fGasPedal, v->m_vecMoveSpeed.Magnitude(), id,
			blk ? blk[0] : 0, blk ? blk[1] : 0, blk ? blk[2] : 0, blk ? blk[3] : 0, blk ? blk[4] : 0, blk ? blk[5] : 0);
	}
	return false;
}

bool
Hook_COOP_BIKELOG(void)
{
	static uint32 at;
	// test only: the nearest bike's lean, and the anim of whoever gets on it, 4 times a second
	if(!getenv("COOP_BIKELOG") || (at && (int32)(NowMs() - at) < 250)) return false;
	at = NowMs();
	CPed *me = FindPlayerPed();
	if(!me) return false;
	CVehicle *b = nil;
	float bd = 30.0f;
	for(int i = 0; i < CPools::GetVehiclePool()->GetSize(); i++){
		CVehicle *v = CPools::GetVehiclePool()->GetSlot(i);
		if(v && v->IsBike() && (v->GetPosition() - me->GetPosition()).Magnitude() < bd){
			bd = (v->GetPosition() - me->GetPosition()).Magnitude();
			b = v;
		}
	}
	if(!b) return false;
	CPed *peds[2] = { me, proxy };
	char who[2][96] = { "", "" };
	for(int k = 0; k < 2; k++){
		CPed *p = peds[k];
		if(!p) continue;
		CAnimBlendAssociation *a = p->m_pVehicleAnim;
		sprintf(who[k], "state %d anim %d at %.2f", p->m_nPedState, a ? a->animId : -1, a ? a->currentTime : 0.0f);
	}
	printf("[COOP] bikelog: bike up.z %.2f right.z %.2f pickedup %d status %d mirror %d; me %s; avatar %s\n",
		b->GetUp().z, b->GetRight().z, (int)((CBike*)b)->bIsBeingPickedUp, b->GetStatus(), FindMirrorVeh(b) != nil, who[0], who[1]);
	return false;
}

// faceped / lookped / stoplook / removesound (host): TURN_PLAYER_TO_FACE_CHAR and PLAYER_LOOK_AT_CHAR_ALWAYS with the nearest script
// ped, STOP_PLAYER_LOOKING, and REMOVE_SOUND of a handle no command made, run by a script thread of its own (no mission may be on)
void
Step_faceped(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	bool face = verb[0] == 'f', look = verb[0] == 'l';
	CPed *pp = face || look ? NearestMissionPedTo(me->GetPosition(), -1) : nil;
	if((face || look) && !pp){
		if(!stepRetrying) printf("[COOP] test: step %s: no script ped (tried again for 8 s)\n", verb);
		stepRetry = true;
		return;
	}
	int op = face ? OP_TURN_PLAYER_TO_FACE_CHAR : look ? OP_PLAYER_LOOK_AT_CHAR_ALWAYS : verb[0] == 's' ? OP_STOP_PLAYER_LOOKING
		: OP_REMOVE_SOUND;
	int32 ref = pp ? CPools::GetPedRef(pp) : 0x7FFFFF;
	uint8 code[16], *c = code;
	*c++ = (uint8)op;
	*c++ = (uint8)(op >> 8);
	if(op != OP_REMOVE_SOUND){	// player 0
		*c++ = 4;
		*c++ = 0;
	}
	if(op != OP_STOP_PLAYER_LOOKING){
		*c++ = 1;
		memcpy(c, &ref, 4);
		c += 4;
	}
	*c++ = 0x4E;	// the thread ends
	*c++ = 0;
	memcpy((uint8 *)&CTheScripts::ScriptSpace[SIZE_MAIN_SCRIPT], code, sizeof(code));
	CTheScripts::StartNewScript(SIZE_MAIN_SCRIPT);
	printf("[COOP] test: step %s: script thread started, ped %d\n", verb, pp ? ref : -1);
}

// fullpool (host): the ped pool's own CPool::New on a pool of four slots with no memory behind it: more objects than fit
void
Step_fullpool(CPed *me, const char *verb, char *args)
{
	uint8 flags[16];
	memset(flags, 0x80, sizeof(flags));	// all free, the ones behind the pool's end too
	struct {
		void *entries;
		uint8 *flags;
		int32 size, alloc;
	} pool = { nil, flags, 4, -1 };
	int got = 0;
	for(int i = 0; i < 10; i++) if(exe::PedPoolNew(&pool) || i == 0) got++;
	int past = 0;
	for(int i = 4; i < 16; i++) past += flags[i] != 0x80;
	printf("[COOP] test: step fullpool: 10 asked of a pool of 4: %d slots behind its end handed out, next %d\n", past, pool.alloc);
}

// animunload:block (either side): that animation block (STRIP, a weapon's) thrown out by the
// streaming whoever plays from it, as the game's own removal by a script or a cutscene does
void
Step_animunload(CPed *me, const char *verb, char *args)
{
	CAnimBlock *b = CAnimManager::GetAnimationBlock(args);
	if(!b) return;
	int playing = 0;
	for(int i = CPools::GetPedPool()->GetSize() - 1; i >= 0; i--){
		CPed *p = CPools::GetPedPool()->GetSlot(i);
		if(!p || !p->GetClump()) continue;
		for(CAnimBlendAssociation *a = RpAnimBlendClumpGetFirstAssociation(p->GetClump()); a; a = RpAnimBlendGetNextAssociation(a)){
			int idx = a->hierarchy - CAnimManager::GetAnimation(0);
			if(idx >= b->firstIndex && idx < b->firstIndex + b->numAnims) playing++;
		}
	}
	if(!playing){	// as soon as somebody plays from it
		if(!stepRetrying) printf("[COOP] test: step animunload: nobody plays from %s (tried again for 8 s)\n", args);
		stepRetry = true;
		return;
	}
	printf("[COOP] test: step animunload: %s thrown out with %d animations playing from it, %d references\n", args, playing, *(int16*)((char*)b + 0x16));
	CStreaming::RemoveAnim(CAnimManager::GetAnimationBlockIndex(args));
	printf("[COOP] test: step animunload: %s %s\n", args, b->isLoaded ? "STILL LOADED" : "gone");
}

// stepout / aligndoor (host): the anim callbacks of a passenger of the test car: a fleeing one whose step out ended with no door anim, and
// a ped at the car whose door is none
void
Step_stepout(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CPed *pp = nil;
	for(int i = 0; TestCar() && i < 8 && !pp; i++) pp = TestCar()->pPassengers[i];
	if(!pp){
		if(!stepRetrying) printf("[COOP] test: step %s: no passenger in the test car (tried again for 8 s)\n", verb);
		stepRetry = true;
		return;
	}
	if(verb[0] == 's'){
		pp->m_pVehicleAnim = nil;
		pp->m_nPedState = PED_EXIT_CAR;
		pp->m_vehDoor = 11;	// the right front door
		PedFleeAfterExitingCar(pp);	// as 0x519CA0 reads it
		exe::PedPedAnimStepOutCarCB(nil, pp);
	}else{
		pp->m_nPedState = PED_ENTER_CAR;
		pp->m_vehDoor = 5;
		exe::PedPedAnimAlignCB(nil, pp);
	}
	printf("[COOP] test: step %s: ped %d now state %d, %s\n", verb, CPools::GetPedRef(pp), pp->m_nPedState,
		pp->bInVehicle ? "in the car" : "out of the car");
}

// what the other game's hooks of the same names do (shared/iii/cooptest_game.inc)
bool
Hook_COOP_TESTGUESTCRIME(void)
{
	// test only: a crime of the guest's, registered on its stand-in as its hit events do
	if(getenv("COOP_TESTGUESTCRIME") && isHost && host.sensor && host.sensor->m_pWanted && frames == EnvFrame("COOP_TESTGUESTCRIME")){
		CVector at = host.sensor->GetPosition();
		// RegisterCrime_Immediately, CRIME_HIT_COP
		exe::WantedRegisterCrimeImmediately(
			host.sensor->m_pWanted, 3, at, 0x7E57C0DE, false);
		printf("[COOP] test: the guest's crime registered on its stand-in (wanted %d)\n", host.sensor->m_pWanted->GetWantedLevel());
	}
	return false;
}

bool
Hook_COOP_TESTADRENALINE(void)
{
	static bool taken, cleared;
	if(!getenv("COOP_TESTADRENALINE") || !(isHost ? coopState == COOP_LINKED : guest.guestActive) || !FindPlayerPed()) return false;
	// test only (either side): this player takes an adrenaline pill, as its pickup gives it
	if(!taken && frames >= EnvFrame("COOP_TESTADRENALINE")){
		taken = true;
		exe::PickupsGivePlayerGoodiesWithPickUpMI(COOP_MODEL_PICKUP_ADRENALINE, 0);
		printf("[COOP] test: %s took adrenaline (time scale %.2f)\n", isHost ? "host" : "guest", CTimer::GetTimeScale());
	}
	// ... and loses it at that moment, as getting into a car does (ClearAdrenaline)
	if(taken && !cleared && getenv("COOP_TESTADRENALINEOFF") && frames >= EnvFrame("COOP_TESTADRENALINEOFF")){
		cleared = true;
		exe::PlayerPedClearAdrenaline(FindPlayerPed());
		printf("[COOP] test: %s adrenaline cleared\n", isHost ? "host" : "guest");
	}
	return false;
}

// VC streams collision by area
void
GameLoadCollisionAt(float x, float y)
{
	CStreaming::LoadSceneCollision(CVector(x, y, 0.0f));
}

}	// namespace CoopTest
