// own.cpp -- Vice City 1.0: functions the shared files call that the exe has no function for (in line at every use, or a
// co-op addition), written over the exe's data. Each says where the original keeps what it touches.
#include "engine.h"
#include "coop.h"
#include "../core/src/game.h"
extern bool coopAudit;	// COOP_AUDIT, read once (coop.cpp)

void GameMenuNewGame(void);	// ui.cpp: the exe's in-line block of menu > New Game
void CMenuManager::DoSettingsBeforeStartingAGame(void) { GameMenuNewGame(); }
// m_bStartUpFrontEndRequested, after the shut-down flag at +0x11
void
CMenuManager::RequestFrontEndStartUp(void)
{
	AsiAt<bool>(this, 0x12) = true;
}

// the radar: the exe does these in line wherever it draws a blip (DrawEntityBlip 0x4C5170)
static CVector2D &RadarOrigin(void) { return *(CVector2D *)ADDR_CRadar_vec2DRadarOrigin; }	// CRadar::vec2DRadarOrigin
static float RadarRange(void) { return *(float *)0x974BEC; }	// CRadar::m_radarRange
static float RadarSin(void) { return *(float *)ADDR_CRadar_cachedSin; }	// CRadar::cachedSin
static float RadarCos(void) { return *(float *)ADDR_CRadar_cachedCos; }	// CRadar::cachedCos
void CRadar::TransformRealWorldPointToRadarSpace(CVector2D &out, const CVector2D &in)
{
	const float sn = RadarSin(), cs = RadarCos(), scale = 1.0f / RadarRange();
	const float dx = (in.x - RadarOrigin().x) * scale, dy = (in.y - RadarOrigin().y) * scale;
	out = CVector2D(cs * dx + sn * dy, cs * dy - sn * dx);	// the world offset turned by the camera heading
}
float CRadar::LimitRadarPoint(CVector2D &point)
{
	float dist = point.Magnitude();
	if(MenuMapActive(&FrontEndMenuManager)) return dist;	// the map page draws the whole map
	if(dist > 1.0f){
		point.x /= dist;
		point.y /= dist;
	}
	return dist;
}
void CRadar::TransformRadarPointToScreenSpace(CVector2D &out, const CVector2D &in)	// the HUD radar (co-op draws only there)
{
	float w = RsGlobal.width, h = RsGlobal.height;
	out.x = (in.x + 1.0f) * 0.5f * (w / 640.0f * 94.0f) + 40.0f;
	out.y = (1.0f - in.y) * 0.5f * (h / 448.0f * 76.0f) + h - h / 448.0f * (40.0f + 76.0f);
}

// small bodies the exe has in line at each use
CVector
CPhysical::GetSpeed(const CVector &r)
{
	return m_vecMoveSpeed + m_vecMoveFriction + CrossProduct(m_vecTurnFriction + m_vecTurnSpeed, r);
}
bool CModelInfo::IsHeliModel(int32 id)
{
	CBaseModelInfo *mi = GetModelInfo(id);
	return mi && mi->GetModelType() == MITYPE_VEHICLE && ((CVehicleModelInfo *)mi)->m_vehicleType == VEHICLE_TYPE_HELI;
}
float
CEntity::GetBoundRadius(void)
{
	return CModelInfo::GetModelInfo(GetModelIndex())->GetColModel()->boundingSphere.radius;
}
// CStreamingInfo: next, prev, load state, flags, next id, then the position at +0xC and the size at +0x10
bool
CStreamingInfo::GetCdPosnAndSize(uint32 &posn, uint32 &size)
{
	if(AsiAt<uint32>(this, 0x10) == 0) return false;
	posn = AsiAt<uint32>(this, 0xC);
	size = AsiAt<uint32>(this, 0x10);
	return true;
}
void
CStreamingInfo::SetCdPosnAndSize(uint32 posn, uint32 size)
{
	AsiAt<uint32>(this, 0xC) = posn;
	AsiAt<uint32>(this, 0x10) = size;
}
void CControllerState::Clear(void) { memset(this, 0, sizeof(*this)); }
static uint32
Dpb(uint32 v, int at, int bits, uint32 into)
{
	uint32 m = ((1u << bits) - 1) << at;
	return (into & ~m) | ((v << at) & m);
}
void
CDamageManager::SetPanelStatus(int32 panel, uint32 status)
{
	m_panelStatus = Dpb(status, panel * 4, 4, m_panelStatus);
}
void
CDamageManager::SetLightStatus(eLights light, uint32 status)
{
	m_lightStatus = Dpb(status, light * 2, 2, m_lightStatus);
}
wchar *CZone::GetTranslatedName(void) { return TheText.Get(name); }
// after four key/data arrays (8 bytes each) and three flag bytes
void
CText::GetNameOfLoadedMissionText(char *out)
{
	strcpy(out, &AsiAt<char>(this, 0x23));
}
CAnimBlendAssocGroup *CAnimManager::GetAssocGroup(int g) { return &GetAnimAssocGroups()[g]; }
void CPed::RemoveInCarAnims(void)
{
	for(CAnimBlendAssociation *a = RpAnimBlendClumpGetFirstAssociation(GetClump()); a; a = RpAnimBlendGetNextAssociation(a)){
		if(!(a->flags & 0x2000)) continue;	// ASSOC_DRIVING, new in VC
		a->flags |= ASSOC_DELETEFADEDOUT;
		a->blendDelta = -1000.0f;
	}
}
const CVector &CPlayerInfo::GetPos(void)	// the exe's (0x4BC2A0) returns a copy through a hidden pointer
{
	if(!m_pPed) return TheCamera.GetPosition();
	if(m_pPed->InVehicle()) return m_pPed->m_pMyVehicle->GetPosition();
	return m_pPed->GetPosition();
}
// CRunningScript: next at +0, prev at +4
static CRunningScript *&Next(CRunningScript *s) { return AsiAt<CRunningScript *>(s, 0); }
static CRunningScript *&Prev(CRunningScript *s) { return AsiAt<CRunningScript *>(s, 4); }
void
CRunningScript::AddScriptToList(CRunningScript **list)
{
	Next(this) = *list;
	Prev(this) = nil;
	if(*list) Prev(*list) = this;
	*list = this;
}
void
CRunningScript::RemoveScriptFromList(CRunningScript **list)
{
	if(Prev(this)) Next(Prev(this)) = Next(this); else *list = Next(this);
	if(Next(this)) Prev(Next(this)) = Prev(this);
}
// RpAnimBlendClumpRemoveAssociations
void
RpAnimBlendClumpRemoveAllAssociations(RpClump *clump)
{
	((void (__cdecl *)(RpClump *, uint32))FN_RpAnimBlendClumpRemoveAllAssociations)(clump, 0);
}
// GetAnimHierarchyFromSkinClump: a skinned clump carries one
bool
IsClumpSkinned(RpClump *clump)
{
	return ((void *(__cdecl *)(RpClump *))FN_GetAnimHierarchyFromSkinClump)(clump) != nil;
}
// m_attachment, m_hasRwMatrix (in line in the exe)
CMatrix::CMatrix(void) {
	AsiAt<void *>(this, 0x40) = nil;
	AsiAt<bool>(this, 0x44) = false;
}
CColPoint::CColPoint(void) {}

// variables the 1.0 exe does not have: no command sets them (FORCE_RAIN and IS_PLAYER_LIFTING_A_PHONE have no case in VC 1.0,
// the bomb shop time is III's), the car cap is a constant, there is no ini; the fast-time cheat's flag (0xA10AB3) is declared in a
// shared file, so ours is a variable of its own and the cheat does not carry over
bool gbFastTime;
static bool ownForceRain, ownPhoneMessage;
// co-op's menu sliders: the exe has none (0x6DBA00, once taken for the ped one, is the ped cap's no-rain factor, a 1.0 other code reads
// too)
static float ownCarMultiplier = 1.0f, ownPedMultiplier = 1.0f;
static int32 ownMaxCars = 12, ownBombTime;
bool &CWeather::bScriptsForceRain = ownForceRain;
bool &CPhoneInfo::bDisplayingPhoneMessage = ownPhoneMessage;
float &CIniFile::CarNumberMultiplier = ownCarMultiplier;
float &CIniFile::PedNumberMultiplier = ownPedMultiplier;
int32 &CCarCtrl::MaxNumberOfCarsInUse = ownMaxCars;
int32 &CStats::BestTimeBombDefusal = ownBombTime;

// streaming: an animation block is a streamed file after the models, texture and collision slots (7916 in VC); island LODs
// (CStreaming::islandLODbeach 0x6F7720, islandLODmainland 0x6F7724) as at the end of RequestBigBuildings (0x40E260)
static void RequestModelAt(int32 id, int32 flags) { ((void (__cdecl *)(int32, int32))FN_CStreaming_RequestModel)(id, flags); }
void CStreaming::RequestAnim(int32 id, int32 flags) { RequestModelAt(id + 7916, flags); }
void CStreaming::RemoveAnim(int32 id) { RemoveModel(id + 7916); }
void CStreaming::RequestIslands(eLevelName level)
{
	// level 1 and 2 as RequestBigBuildings compares them
	int32 lod = level == 1 ? *(int32 *)ADDR_CStreaming_islandLod1 : level == 2 ? *(int32 *)ADDR_CStreaming_islandLod2 : -1;
	if(lod != -1) RequestModelAt(lod, 1);	// BIGBUILDINGFLAGS
}
// the credits: START_CREDITS/STOP_CREDITS (0x609151) set these in line
// bCreditsGoing, CreditsStartTime = CTimer ms
void
CCredits::Start(void)
{
	*(bool *)0xA10B9C = true;
	*(uint32 *)0x9787E0 = *(uint32 *)ADDR_CTimer_m_snTimeInMilliseconds;
}
void CCredits::Stop(void) { *(bool *)0xA10B9C = false; }	// data, used by CGame::Initialise
// REMOVE_SPHERE (0x45A3E6) in line: the slot is the id's low half, its unique index the high half (0x450E50 is no lookup: called as one it
// popped the stack wrong and the guest jumped to the sphere's id, vc_area_peds_mall_host)
void CTheScripts::RemoveScriptSphere(int32 id)
{
	if(id == -1 || (id & 0xFFFF) >= 16) return;
	char *s = (char *)0x811528 + (id & 0xFFFF) * 0x18;	// ScriptSphereArray: in use, index, id, centre, radius
	if(*(uint16 *)(s + 2) != (uint32)id >> 16) return;
	*(bool *)s = false;
	*(uint32 *)(s + 4) = 0;
}

// ms_useCutsceneShadows (DISABLE_CUTSCENE_SHADOWS, 0x62EDA4)
void
CCutsceneMgr::DisableCutsceneShadows(void)
{
	*(bool *)ADDR_CCutsceneMgr_ms_useCutsceneShadows = false;
}
// 50 entries { type CLEANUP_UNUSED (0), id 0 }, then the count
void
CMissionCleanup::Init(void)
{
	memset(this, 0, 50 * 8 + 1);
}
// IS_PROJECTILE_IN_AREA has no case in VC 1.0; the guest's own check, over the exe's arrays
bool CProjectileInfo::IsProjectileInRange(float x1, float x2, float y1, float y2, float z1, float z2, bool remove)
{
	CProjectileInfo *info = (CProjectileInfo *)ADDR_gaProjectileInfo;	// gaProjectileInfo, 0x1C each
	CEntity **proj = (CEntity **)0x94B708;	// ms_apProjectile
	bool result = false;
	for(int i = 0; i < 32; i++){
		CProjectileInfo *p = (CProjectileInfo *)((char *)info + i * 0x1C);
		if(!AsiAt<bool>(p, 0xC)) continue;
		int32 w = AsiAt<int32>(p, 0);
		if(w != WEAPONTYPE_ROCKET && w != WEAPONTYPE_MOLOTOV && w != WEAPONTYPE_GRENADE) continue;
		const CVector &pos = proj[i]->GetPosition();
		if(pos.x >= x1 && pos.x <= x2 && pos.y >= y1 && pos.y <= y2 && pos.z >= z1 && pos.z <= z2){
			result = true;
			if(remove){
				AsiAt<bool>(p, 0xC) = false;
				CWorld::Remove(proj[i]);
				delete proj[i];
			}
		}
	}
	return result;
}
// VC has no pager and no GIVE_PLAYER_DETONATOR: III's replays of them never come
void CPager::AddMessage(wchar *, uint16, uint16, uint16) {}
void CPager::AddMessageWithNumber(wchar *, int32, int32, int32, int32, int32, int32, uint16, uint16, uint16) {}
void CGarages::GivePlayerDetonator(void) {}

// the sphere test the exe has in line (IS_POINT_ON_SCREEN 0x44B1D1): the camera matrix's RwMatrix (TheCamera+0x820), the near and
// far clip (CDraw 0x978534, 0xA10678), the four frustum normals (TheCamera+0x8B8, 0xC each)
static bool SphereVisible(const CVector &center, float radius, const void *rwm)
{
	CVector c;
	((void *(__cdecl *)(CVector *, const CVector *, int32, const void *))FN_RwV3dTransformPoints)(&c, &center, 1, rwm);	// RwV3dTransformPoints
	// 0x978534 data, used by ProcessCommands700To799; 0xA10678 data, used by ProcessCommands700To799
	if(c.y + radius < *(float *)0x978534 || c.y - radius > *(float *)0xA10678) return false;
	const float *n = (const float *)ADDR_ProcessCommands700To799_plane;	// data, used by ProcessCommands700To799
	return c.x * n[0] + c.y * n[1] <= radius && c.x * n[3] + c.y * n[4] <= radius && c.y * n[7] + c.z * n[8] <= radius
		&& c.y * n[10] + c.z * n[11] <= radius;
}
bool
CCamera::IsSphereVisible(const CVector &center, float radius, const CMatrix *mat)
{
	return SphereVisible(center, radius, mat);
}
bool
CCamera::IsSphereVisible(const CVector &center, float radius)
{
	return SphereVisible(center, radius, (char *)this + 0x820);
}

// Offsets below: the original's layout as asi-headers.py parses it from plugin-sdk; the exe agrees where it was read.
eWeaponType CPickups::WeaponForModel(int32 model)
{
	if(model == -1) return WEAPONTYPE_UNARMED;
	// MI_PICKUP_BODYARMOUR, _ADRENALINE: WEAPONTYPE_ARMOUR
	if(model == *(int16 *)ADDR_MI_PICKUP_BODYARMOUR || model == *(int16 *)ADDR_MI_PICKUP_ADRENALINE) return (eWeaponType)38;
	if(model == *(int16 *)ADDR_MI_PICKUP_HEALTH) return (eWeaponType)37;	// MI_PICKUP_HEALTH: WEAPONTYPE_HEALTH
	return (eWeaponType)((int (__thiscall *)(void *))FN_CWeaponModelInfo_GetWeaponInfo)(CModelInfo::GetModelInfo(model));	// CWeaponModelInfo::GetWeaponInfo
}
void CPickups::AddToCollectedPickupsArray(int32 index)
{
	// CollectedPickUpIndex; aPickUpsCollected 0x94AF48 (20), aPickUps 0x945D30 (0x34 each, m_nIndex at +0x24)
	int16 &n = *(int16 *)0xA10A4A;
	// 0x94AF48 CPickups::aPickUpsCollected; 0x945D30 CPickups::aPickUps
	((int32 *)0x94AF48)[n++] = index | (*(uint16 *)(0x945D30 + index * 0x34 + 0x24) << 16);
	if(n >= 20) n = 0;
}
void CPhysical::SetDamagedPieceRecord(uint16 piece, float impulse, CEntity *entity, CVector dir)
{
	AsiAt<uint16>(this, 0x118) = piece;
	AsiAt<float>(this, 0x104) = impulse;
	CEntity *&e = AsiAt<CEntity *>(this, 0x108);
	e = entity;
	entity->RegisterReference(&e);
	AsiAt<CVector>(this, 0x10C) = dir;
}
void CPed::ClearFlee(void)
{
	((void (__thiscall *)(CPed *))FN_CPed_RestorePreviousState)(this);	// RestorePreviousState
	AsiAt<uint8>(this, 0x14F) &= ~(1 << 5);	// bUsePedNodeSeek
	// m_chatTimer, m_fleeTimer
	AsiAt<uint32>(this, 0x540) = 0;
	AsiAt<uint32>(this, 0x3E8) = 0;
}
bool CGarage::IsPointInsideGarage(CVector pos, float margin)
{
	if(pos.z < AsiAt<float>(this, 0x24) - margin || pos.z > AsiAt<float>(this, 0x38) + margin) return false;
	float tx = pos.x - AsiAt<float>(this, 0x1C), ty = pos.y - AsiAt<float>(this, 0x20);
	float dp = AsiAt<float>(this, 0x28) * tx + AsiAt<float>(this, 0x2C) * ty;
	if(dp < -margin || AsiAt<float>(this, 0x3C) + margin < dp) return false;
	dp = AsiAt<float>(this, 0x30) * tx + AsiAt<float>(this, 0x34) * ty;
	return dp >= -margin && AsiAt<float>(this, 0x40) + margin >= dp;
}
void CPhoneInfo::SetPhoneMessage_Repeatedly(int phoneId, wchar *m1, wchar *m2, wchar *m3, wchar *m4, wchar *m5, wchar *m6)
{
	char *p = (char *)this + phoneId * 0x34;	// as SetPhoneMessage_JustOnce (0x43C430): messages at +0x14, state at +0x34
	// PHONE_STATE_MESSAGE_REMOVED
	if(!m1){
		AsiAt<int32>(p, 0x34) = 3;
		return;
	}
	wchar *m[6] = { m1, m2, m3, m4, m5, m6 };
	for(int i = 0; i < 6; i++) AsiAt<wchar *>(p, 0x14 + i * 4) = m[i];
	AsiAt<int32>(p, 0x34) = 5;	// PHONE_STATE_REPEATED_MESSAGE_SET
}
// SET_VISIBILITY_OF_CLOSEST_OBJECT_OF_TYPE (0x45D9EE) has it in line; InvisibilitySettingArray at 0x938208 (CTheScripts::Init zeroes it, 0x450C30), 20 entries
void CTheScripts::AddToInvisibilitySwapArray(CEntity *e, bool remove)
{
	CEntity **a = (CEntity **)0x938208;	// CTheScripts::InvisibilitySettingArray
	for(int i = 0; i < 20; i++) if(a[i] == e){
		if(remove) a[i] = nil;
		return;
	}
	if(remove) return;
	for(int i = 0; i < 20; i++) if(!a[i]){
		a[i] = e;
		return;
	}
}
void CGarage::UpdateCrusherAngle(void)
{
	((void (__thiscall *)(CGarage *, bool))FN_CGarage_RefreshDoorPointers)(this, false);	// RefreshDoorPointers
	CEntity *door = AsiAt<CEntity *>(this, 0x10);	// the crusher's moving door
	const float ang = TWOPI - AsiAt<float>(this, 0x54);	// its position is the angle it has swung
	// a rotation about x alone: right (1,0,0), up (0,c,sn), at (0,-sn,c)
	float *m = (float *)&door->GetMatrix(), c = cosf(ang), sn = sinf(ang);
	m[0] = 1.0f;
	m[1] = 0.0f;
	m[2] = 0.0f;
	m[4] = 0.0f;
	m[5] = c;
	m[6] = sn;
	m[8] = 0.0f;
	m[9] = -sn;
	m[10] = c;
	CMatrix &dm = door->GetMatrix();
	dm.UpdateRW();
	door->UpdateRwFrame();
}

// ADD_SPHERE (0x45A268) has it in line: ScriptSphereArray 0x811528, 16 of 0x18 (m_bInUse +0, m_Index +2, m_Id +4, centre +8, radius +0x14)
int32 CTheScripts::AddScriptSphere(int32 id, CVector pos, float radius)
{
	char *a = (char *)0x811528;	// CTheScripts::ScriptSphereArray
	int i;
	for(i = 0; i < 16; i++) if(!AsiAt<bool>(a, i * 0x18)) break;
	if(i == 16) return -1;
	char *s = a + i * 0x18;
	AsiAt<bool>(s, 0) = true;
	AsiAt<uint32>(s, 4) = id;
	AsiAt<CVector>(s, 8) = pos;
	AsiAt<float>(s, 0x14) = radius;
	uint16 &n = AsiAt<uint16>(s, 2);	// GetNewUniqueScriptSphereIndex
	n = n >= 0xFFFE ? 1 : n + 1;
	return (uint16)i | n << 16;
}
// the exe has these in line; co-op's phase is the shared clock as in co-op (CWeather::Wind 0x97533C)
uint8 CTrafficLights::LightForCars1(void)
{
	if(*(float *)0x97533C > 1.1f) return 0;	// CAR_LIGHTS_GREEN
	uint32 t = CCoop::SyncedMs() % 16384;
	return t < 5000 ? 0 : t < 6000 ? 1 : 2;
}
uint8 CTrafficLights::LightForCars2(void)
{
	if(*(float *)0x97533C > 1.1f) return 0;	// CWeather::Wind
	uint32 t = CCoop::SyncedMs() % 16384;
	return t < 6000 ? 2 : t < 11000 ? 0 : t < 12000 ? 1 : 2;
}
void CAutomobile::ResetSuspension(void)
{
	for(int i = 0; i < 4; i++){
		AsiAt<float>(this, 0x484 + i * 4) = 1.0f;
		AsiAt<float>(this, 0x4A4 + i * 4) = 0.0f;
		// spring ratio, wheel timer, rotation, state
		AsiAt<float>(this, 0x4D0 + i * 4) = 0.0f;
		AsiAt<int32>(this, 0x5CC + i * 4) = 0;
	}
}
static void KillAndFlag(CPed *p)
{
	((void (__cdecl *)(CPed *, eWeaponType))FN_CDarkel_RegisterKillByPlayer)(p, WEAPONTYPE_UNIDENTIFIED);	// CDarkel::RegisterKillByPlayer
	(*(void (__thiscall ***)(CPed *))p)[16](p);	// FlagToDestroyWhenNextProcessed: CEntity's vtable slot 16
}
void DestroyVehicleAndDriverAndPassengers(CVehicle *v)
{
	if(v->pDriver) KillAndFlag(v->pDriver);
	for(int i = 0; i < v->m_nNumMaxPassengers; i++) if(v->pPassengers[i]) KillAndFlag(v->pPassengers[i]);
	CWorld::Remove(v);
	delete v;
}
void CFireManager::SetScriptFireAudio(int16, bool) {}	// VC 1.0 has no command for it
CVector CPhysical::GetSpeed(void) { return GetSpeed(CVector(0.0f, 0.0f, 0.0f)); }

// The shortcut taxi for the guest (GameLogic.cpp) is in sync.cpp.

// WARP_PLAYER_FROM_CAR_TO_COORD's taking out: the exe has it in line
void WarpPlayerOutOfCar(CPlayerPed *ped)
{
	CPlayerPed &pl = *ped;
	CVehicle *veh = pl.m_pMyVehicle;
	if(pl.bInVehicle && veh){
		if(AsiAt<uint8>(veh, 0x1FA) & 2) AsiAt<uint8>(ped, 0x14E) |= 4;	// bIsBus: bRenderPedInCar
		if(veh->pDriver != ped)
			veh->RemovePassenger(ped);
		else{
			veh->RemoveDriver();
			veh->SetStatus(STATUS_ABANDONED);
			veh->bEngineOn = false;
			veh->AutoPilot.m_nCruiseSpeed = 0;
		}
	}
	pl.RemoveInCarAnims();
	pl.m_pMyVehicle = nil;
	pl.bInVehicle = false;
	pl.SetPedState(PED_IDLE);
	pl.bUsesCollision = true;
	pl.SetMoveSpeed(0.0f, 0.0f, 0.0f);
	((void (__thiscall *)(CPed *))FN_CPed_ReplaceWeaponWhenExitingVehicle)(ped);	// ReplaceWeaponWhenExitingVehicle
	CAnimBlendAssociation *sit = pl.m_pVehicleAnim;
	pl.m_pVehicleAnim = nil;
	if(sit) sit->blendDelta = -1000.0f;
	pl.SetMoveState(PEDMOVE_NONE);
	CAnimManager::BlendAnimation(pl.GetClump(), pl.m_animGroup, ANIM_STD_IDLE, 1000.0f);
	((void (__thiscall *)(CPed *))FN_CPed_RestartNonPartialAnims)(ped);	// RestartNonPartialAnims
	((void (__thiscall *)(cAudioManager *))FN_cAudioManager_PlayerJustLeftCar)(&AudioManager);	// PlayerJustLeftCar
}

// CCutsceneMgr::Update (0x406300..) has it in line where a cutscene is skipped; 0x46FB3C is CCamera::FinishCutscene
void CCutsceneMgr::FinishCutscene(void)
{
	*(bool *)0xA10B37 = true;	// ms_wasCutsceneSkipped
	if(*(bool *)0xA10AB2) CCoop::CutEvent(CUT_FINISH_CUTSCENE);	// ms_running
	if(*(bool *)ADDR_bCamLoaded){	// bCamLoaded
		// ms_cutsceneTimer = TheCamera.GetCutSceneFinishTime()
		*(float *)0xA0D9CC = ((uint32 (__thiscall *)(void *))FN_CCamera_GetCutSceneFinishTime)((void *)ADDR_TheCamera) * 0.001f;
		((void (__thiscall *)(void *))FN_CCamera_FinishCutscene)((void *)ADDR_TheCamera);	// TheCamera.FinishCutscene()
	}
	AsiAt<uint8>(FindPlayerPed(), 0x52) |= 4;	// bIsVisible
	// CWorld::Players[PlayerInFocus].MakePlayerSafe(false)
	((void (__thiscall *)(void *, bool))FN_CPlayerInfo_MakePlayerSafe)((char *)ADDR_CWorld_Players + 0x170 * *(uint8 *)ADDR_CWorld_PlayerInFocus, false);
}

// The exe has no CPlayerPed::MakeChangesForNewWeapon(int32 slot): its row (0x534450) is the eWeaponType one, which the slot one calls
void
CPlayerPed::MakeChangesForNewWeapon(int32 slot)
{
	// m_weapons[slot].m_eWeaponType
	if(slot != -1) ((void (__thiscall *)(CPlayerPed *, int))FN_CPlayerPed_MakeChangesForNewWeapon)(this, AsiAt<int32>(this, 0x408 + slot * 0x18));
}

// CShadows::StoreShadowToBeRendered by shadow texture: the exe has only the one taking the texture (0x56E6C0) calls it.
// Textures as CShadows::Init (0x56EDE0) loads them.
void
CShadows::StoreShadowToBeRendered(uint8 tex, CVector *pos, float fx, float fy, float sx, float sy, int16 intensity, uint8 r, uint8 g, uint8 b)
{
	// none, car, ped, explosion, heli, headlights, blood; type 1 dark, 2 additive
	static const struct {
		uint32 at;
		uint8 type;
	} t[] = { { 0, 0 }, { 0x97F2EC, 1 }, { 0x9B5F2C, 1 }, { 0x978DB4, 2 }, { 0x975218, 1 }, { 0xA1073C, 2 }, { 0xA0DAC8, 1 } };
	if(tex == 0 || tex >= 7) return;
	if(tex == 6){
		g = 150;
		b = 0;
	}
	// unnamed function, called by CIniFile::LoadIniFile and CHeli::PreRenderAlways
	((void (__cdecl *)(uint8, void *, CVector *, float, float, float, float, int16, uint8, uint8, uint8, float, bool, float, void *,
		bool))FN_unnamed_56E6C0)(t[tex].type,
		*(void **)t[tex].at, pos, fx, fy, sx, sy, intensity, r, g, b, 15.0f, false, 1.0f, nil, false);
}

// CWanted's law checks (exe functions the shared files do not name, so the generator made no thunk)
bool CWanted::AreSwatRequired(void) { return ((bool (__thiscall *)(CWanted *))FN_CWanted_AreSwatRequired)(this); }
// CWanted::AreFbiRequired
bool
CWanted::AreFbiRequired(void)
{
	return ((bool (__thiscall *)(CWanted *))FN_CWanted_AreFbiRequired)(this);
}
// CWanted::AreArmyRequired
bool
CWanted::AreArmyRequired(void)
{
	return ((bool (__thiscall *)(CWanted *))FN_CWanted_AreArmyRequired)(this);
}
// CWanted::AreMiamiViceRequired
bool
CWanted::AreMiamiViceRequired(void)
{
	return ((bool (__thiscall *)(CWanted *))FN_CWanted_AreMiamiViceRequired)(this);
}

// --- the radio: the guest tunes to its car's station and keeps the host's place in it (co-op bodies).
// cMusicManager (1.0): +0 initialised, +0x10 the tracks {length, position, last check} x 1224, +0x3984 frontend track,
// +0x3988 playing track, +0x3990 next track (offsets read from cMusicManager::Service, 0x5FC290)
template<class T> static T &MMf(cMusicManager *m, int off) { return *(T *)((char *)m + off); }
static uint32 *Track(cMusicManager *m, int s) { return (uint32 *)((char *)m + 0x10 + 12 * s); }
static void *const sampleMgr = (void *)0x983B90;	// data, used at 0x5D90D0
// cSampleManager's stream-playing test: reads the stream's handle (0x978668 + 4 * stream) and compares the stream API's state with 4, ret 4
static bool
StreamPlaying(void)
{
	return ((bool (__thiscall *)(void *, uint8))FN_cSampleManager_IsStreamPlaying)(sampleMgr, 0);
}
// GetStreamedFilePosition
static int32
StreamPos(void)
{
	return ((int32 (__thiscall *)(void *, uint8))FN_cSampleManager_GetStreamedFilePosition)(sampleMgr, 0);
}
static uint32 PauseNow(void) { return *(uint32 *)ADDR_CTimer_m_snTimeInMillisecondsPauseMode; }	// CTimer::m_snTimeInMillisecondsPauseMode
void cMusicManager::RetuneToCar(void)
{
	if(!MMf<bool>(this, 0)) return;
	CVehicle *v = FindPlayerVehicle();
	if(!v) return;
	// radio off
	uint8 st = v->m_nRadioStation;
	if(st >= 10) return;
	// ServiceTrack copies the frontend track into the next one every frame
	MMf<uint32>(this, 0x3984) = st;
	MMf<uint32>(this, 0x3990) = st;
	if(coopAudit) printf("[COOP] radio retuned to the car's station %d\n", st);
}
uint32 cMusicManager::RadioPosNow(uint8 station)	// the playing station's stream position; else the stored one moved on by the time since
{
	if(!MMf<bool>(this, 0) || station >= 10) return 0;
	if(MMf<uint32>(this, 0x3988) == station && StreamPlaying()) return StreamPos();
	uint32 *t = Track(this, station);
	return t[0] ? (t[1] + (PauseNow() - t[2])) % t[0] : 0;
}
void cMusicManager::SyncRadioPosition(uint8 station, uint32 pos)
{
	uint32 *t = Track(this, station), now = PauseNow();
	if(!MMf<bool>(this, 0) || station >= 10 || t[0] == 0) return;
	// the next start of this station begins where the host is
	pos %= t[0];
	t[1] = pos;
	t[2] = now;
	if(MMf<uint32>(this, 0x3988) != station || MMf<uint32>(this, 0x3990) != station || !FindPlayerVehicle() || !StreamPlaying()) return;
	int32 here = StreamPos(), len = t[0], off = (int32)(pos - here);
	if(off > len/2) off -= len;
	if(off < -len/2) off += len;
	// a lasting offset is sought away, once in 15 s at most
	static uint32 lastSeek[10];
	static int offCount[10];
	if(off > 1500 || off < -1500) offCount[station]++; else offCount[station] = 0;
	if(!offCount[station] && coopAudit){
		static uint32 lastOk;
		if(now - lastOk > 5000){
			lastOk = now;
			printf("[COOP] radio %d in step with the host (%d ms off)\n", station, off);
		}
	}
	if(offCount[station] < 2 || (lastSeek[station] && now - lastSeek[station] <= 15000)) return;
	lastSeek[station] = now;
	offCount[station] = 0;
	((void (__thiscall *)(void *, uint8))FN_cSampleManager_StopStreamedFile)(sampleMgr, 0);	// StopStreamedFile
	((bool (__thiscall *)(void *, uint32, uint32, uint8))FN_cSampleManager_StartStreamedFile)(sampleMgr, station, pos, 0);	// StartStreamedFile
	((void (__thiscall *)(void *, uint8, uint8, bool, uint8))FN_cSampleManager_SetStreamedVolumeAndPan)(sampleMgr, 100, 63, false, 0);
	printf("[COOP] radio %d re-seeked by %d ms to the host's position (stream said %d, host %u)\n", station, off, here, pos);
}

// a cutscene the host left (a link lost mid-cutscene): put the guest back in its game (co-op's body)
void CCutsceneMgr::ForceStop(void)
{
	if(ms_loaded) DeleteCutsceneData();
	ms_running = false;
	ms_loaded = false;
	ms_cutsceneProcessing = false;
	TheCamera.RestoreWithJumpCut();
	TheCamera.SetWideScreenOff();
	CPlayerPed *pp = FindPlayerPed();
	if(pp){
		CPlayerInfo &info = CWorld::Players[CWorld::PlayerInFocus];
		info.MakePlayerSafe(false);
		CPad *pad = CPad::GetPad(0);
		pad->SetEnablePlayerControls(PLAYERCONTROL_CUTSCENE);
		pp->bIsVisible = true;
	}
}

// the exe's CRemote::GivePlayerRemoteControlledCar (0x442020) has both halves in line: the car (to its CWorld::Add, 0x44212E), then the player
// put in it. The guest's own RC car is made and taken over with co-op's two halves
CAutomobile *CRemote::MakeRemoteCar(float x, float y, float z, float rot, uint16 model)
{
	CAutomobile *car = new CAutomobile(model, MISSION_VEHICLE);
	car->bIsLocked = true;
	bool found;
	z = car->GetDistanceFromCentreOfMassToBaseOfModel() + CWorld::FindGroundZFor3DCoord(x, y, z + 2.0f, &found);
	car->GetMatrix().SetRotateZOnly(rot);
	car->SetPosition(CVector(x, y, z));
	car->SetStatus(STATUS_PLAYER_REMOTE);
	CCarCtrl::JoinCarWithRoadSystem(car);
	// MISSION_NONE, TEMPACT_NONE, DRIVINGSTYLE_STOP_FOR_CARS
	car->AutoPilot.m_nCarMission = 0;
	car->AutoPilot.m_nTempAction = 0;
	car->AutoPilot.m_nDrivingStyle = 0;
	car->AutoPilot.m_nCruiseSpeed = 9;
	car->AutoPilot.m_fMaxTrafficSpeed = 9.0f;
	car->bEngineOn = true;
	CWorld::Add(car);
	return car;
}
void CRemote::PutPlayerInRemoteCar(CAutomobile *car)
{
	if(FindPlayerVehicle()) FindPlayerVehicle()->SetStatus(STATUS_PLAYER_DISABLED);
	CPlayerInfo &pl = CWorld::Players[CWorld::PlayerInFocus];
	pl.m_pRemoteVehicle = car;
	car->RegisterReference((CEntity **)&pl.m_pRemoteVehicle);
	int app = (car->*AsiFn<int (CVehicle::*)(void)>(FN_CVehicle_GetVehicleAppearance))();	// CVehicle::GetVehicleAppearance: 3 heli, 5 plane
	if(app == 3 || app == 5){
		TheCamera.TakeControl(car, CCam::MODE_CAM_ON_A_STRING, 1, CAMCONTROL_SCRIPT);	// INTERPOLATION
		TheCamera.SetZoomValueCamStringScript(0);
	}else
		TheCamera.TakeControl(car, 3, 1, CAMCONTROL_SCRIPT);	// MODE_BEHINDCAR
}
