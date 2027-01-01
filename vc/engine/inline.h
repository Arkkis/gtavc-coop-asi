// inline.h -- Vice City: the engine functions the original exe has no copy of (its compiler put them in line at every use), written
// for this tree from the data layout. Own code. Included at the end of engine.h.
#pragma once
#include <stdlib.h>
#include <cmath>
#include <cstdlib>

#include "engine_inline.h"
#include "calls.h"
// the C library's, under the name the shared files use: this game's only
inline float Tan(float a) { return std::tan(a); }

// ---- CPlaceable, CEntity, CPhysical
inline CMatrix &CPlaceable::GetMatrix(void) { return m_matrix; }
inline const CVector &CPlaceable::GetPosition(void) { return m_matrix.GetPosition(); }
inline CVector &CPlaceable::GetRight(void) { return m_matrix.GetRight(); }
inline CVector &CPlaceable::GetForward(void) { return m_matrix.GetForward(); }
inline CVector &CPlaceable::GetUp(void) { return m_matrix.GetUp(); }
inline void CPlaceable::SetPosition(const CVector &pos) { m_matrix.GetPosition() = pos; }
inline void
CPlaceable::SetOrientation(float x, float y, float z)
{
	CVector pos = m_matrix.GetPosition();
	m_matrix.SetRotate(x, y, z);
	m_matrix.GetPosition() = pos;
}
inline int16 CEntity::GetModelIndex(void) const { return m_modelIndex; }
inline uint8 CEntity::GetStatus(void) const { return m_status; }
inline void CEntity::SetStatus(uint8 s) { m_status = s; }
inline bool CEntity::GetIsStatic(void) const { return bIsStatic; }
inline void CEntity::SetIsStatic(bool s) { bIsStatic = s; }
inline bool CEntity::IsBuilding(void) { return m_type == ENTITY_TYPE_BUILDING; }
inline bool CEntity::IsVehicle(void) { return m_type == ENTITY_TYPE_VEHICLE; }
inline bool CEntity::IsPed(void) { return m_type == ENTITY_TYPE_PED; }
inline bool CEntity::IsObject(void) { return m_type == ENTITY_TYPE_OBJECT; }
inline bool CEntity::IsDummy(void) { return m_type == ENTITY_TYPE_DUMMY; }
inline RpClump *CEntity::GetClump(void) { return (RpClump *)m_rwObject; }
inline CColModel *CBaseModelInfo::GetColModel(void) { return m_colModel; }
inline void
CBaseModelInfo::SetColModel(CColModel *col, bool owns)
{
	m_colModel = col;
	m_bOwnsColModel = owns;
}
inline char *CBaseModelInfo::GetModelName(void) { return m_name; }
inline void CBaseModelInfo::SetModelName(const char *name) { strcpy(m_name, name); }
inline uint8 CBaseModelInfo::GetModelType(void) const { return m_type; }
inline uint16 CBaseModelInfo::GetNumRefs(void) const { return m_refCount; }
// CModelInfo::ms_modelInfoPtrs
inline CBaseModelInfo *
AsiModelInfo(int id)
{
	return (*(CBaseModelInfo *(*)[1])ADDR_CModelInfo_ms_modelInfoPtrs)[id];
}
inline CColModel *CEntity::GetColModel(void) { return AsiModelInfo(m_modelIndex)->GetColModel(); }
inline bool IsPedModel(int16 id) { return AsiModelInfo(id)->GetModelType() == MITYPE_PED; }
inline bool IsGlass(int16 id)
{
	CBaseModelInfo *mi = AsiModelInfo(id);
	if(mi->GetModelType() != 1 && mi->GetModelType() != 3) return false;	// MITYPE_SIMPLE, MITYPE_TIME
	return (AsiAt<uint16>(mi, 0x42) & (3 << 13)) != 0;	// CSimpleModelInfo's flag word after m_alpha: m_isCodeGlass, m_isArtistGlass
}
inline const CVector &CPhysical::GetMoveSpeed(void) { return m_vecMoveSpeed; }
inline void CPhysical::SetMoveSpeed(const CVector &v) { m_vecMoveSpeed = v; }
inline void CPhysical::SetMoveSpeed(float x, float y, float z) { m_vecMoveSpeed = CVector(x, y, z); }
inline void CPhysical::SetTurnSpeed(float x, float y, float z) { m_vecTurnSpeed = CVector(x, y, z); }

// ---- CPed, CVehicle
inline PedState CPed::GetPedState(void) { return m_nPedState; }
inline void CPed::SetPedState(PedState s) { m_nPedState = s; }
inline bool CPed::DyingOrDead(void) { return m_nPedState == PED_DIE || m_nPedState == PED_DEAD; }
inline bool CPed::EnteringCar(void) { return m_nPedState == PED_ENTER_CAR || m_nPedState == PED_CARJACK; }
inline bool
CPed::OnGround(void)
{
	return m_nPedState == PED_FALL || m_nPedState == PED_DIE || m_nPedState == PED_DEAD;
}
inline bool CPed::InVehicle(void) { return bInVehicle && m_pMyVehicle; }
inline CWeapon &CPed::GetWeapon(uint8 n) { return m_weapons[n]; }
inline CWeapon *CPed::GetWeapon(void) { return &m_weapons[m_currentWeapon]; }
// the seat anim is freed with the model
inline void
CPed::DeleteRwObject(void)
{
	m_pVehicleAnim = nil;
	(this->*AsiFn<void (CPed::*)()>((uintptr_t)vtbl[6]))();
}
inline void
CPed::SetWeaponLockOnTarget(CEntity *target)
{
	m_pPointGunAt = target;
	if(target) target->RegisterReference(&m_pPointGunAt);
}
inline AnimationId
CPed::GetReloadAnim(CWeaponInfo *w)
{
	return w->IsFlagSet(WEAPONFLAG_RELOAD) ? ANIM_WEAPON_RELOAD : (AnimationId)0;
}
// a point of a body part into the world: VC's peds are skinned, the part is a bone of the clump's animation hierarchy
inline void CPed::TransformToNode(CVector &pos, int32 node)
{
	void *hier = exe::ClumpAnimHierarchyFn()(GetClump());
	int32 idx = exe::HAnimIDGetIndexFn()(hier, m_pFrames[node]->nodeID);
	RwMatrix *m = &exe::HAnimHierarchyGetMatrixArrayFn()(hier)[idx];
	CVector p = pos;
	pos.x = p.x * m->right.x + p.y * m->up.x + p.z * m->at.x + m->pos.x;
	pos.y = p.x * m->right.y + p.y * m->up.y + p.z * m->at.y + m->pos.y;
	pos.z = p.x * m->right.z + p.y * m->up.z + p.z * m->at.z + m->pos.z;
}
inline bool CVehicle::IsCar(void) { return m_vehType == VEHICLE_TYPE_CAR; }
inline bool CVehicle::IsBoat(void) { return m_vehType == VEHICLE_TYPE_BOAT; }
inline bool CVehicle::IsTrain(void) { return m_vehType == VEHICLE_TYPE_TRAIN; }
inline bool CVehicle::IsHeli(void) { return m_vehType == VEHICLE_TYPE_HELI; }
inline bool CVehicle::IsPlane(void) { return m_vehType == VEHICLE_TYPE_PLANE; }
inline bool CVehicle::IsBike(void) { return m_vehType == VEHICLE_TYPE_BIKE; }
inline bool
CVehicle::IsTaxi(void)
{
	return m_modelIndex == MI_TAXI || m_modelIndex == MI_CABBIE || m_modelIndex == MI_ZEBRA || m_modelIndex == MI_KAUFMAN;
}
inline CVehicleModelInfo *CVehicle::GetModelInfo(void) { return (CVehicleModelInfo *)AsiModelInfo(m_modelIndex); }
inline const CVector &
CVehicleModelInfo::GetFrontSeatPosn(void)
{
	return m_positions[m_vehicleType == VEHICLE_TYPE_BOAT ? BOAT_POS_FRONTSEAT : CAR_POS_FRONTSEAT];
}
// the CAR_DOOR_FLAG_ values
inline int8
GetCarDoorFlag(int32 node)
{
	return node == CAR_DOOR_LF ? 1 : node == CAR_DOOR_LR ? 2 : node == CAR_DOOR_RF ? 4 : node == CAR_DOOR_RR ? 8 : 0;
}

// ---- small classes
inline CVector CPathNode::GetPosition(void) { return CVector(GetX(), GetY(), GetZ()); }
inline uint16 CPathFind::ConnectedNode(int id) { return m_connections[id] & 0x3FFF; }
inline float CGarage::GetGarageCenterX(void) { return (m_fInfX + m_fSupX) / 2; }
inline float CGarage::GetGarageCenterY(void) { return (m_fInfY + m_fSupY) / 2; }
inline bool CGarage::IsUsed(void) { return m_eGarageType != 0; }
inline int32 CWanted::GetWantedLevel(void) { return m_nWantedLevel; }
inline bool CWanted::IsIgnored(void) { return m_bIgnoredByCops || m_bIgnoredByEveryone; }
inline bool CAnimBlendAssociation::IsRunning(void) { return (flags & 1) != 0; }
inline bool CAnimBlendAssociation::IsRepeating(void) { return (flags & 2) != 0; }
inline void CAnimBlendAssociation::SetRun(void) { flags |= 1; }
inline CRunningScript *CRunningScript::GetNext(void) const { return next; }
// the exe's CFont::SetColor takes a CRGBA* (as III's)
inline void CFont::SetColor(CRGBA col) { AsiFn<void (__cdecl *)(CRGBA *)>(A3(FN_CFont_SetColor, 0, 0))(&col); }
inline bool CPad::GetFJustDown(int n) { return NewKeyState.F[n] && !OldKeyState.F[n]; }
inline bool CPad::ArePlayerControlsDisabled(void) { return DisablePlayerControls != 0; }
inline void CPad::SetDisablePlayerControls(uint16 who) { DisablePlayerControls |= who; }
inline void CPad::SetEnablePlayerControls(uint16 who) { DisablePlayerControls &= ~who; }
// not used by the shared files' paths the guest runs; the exe resets each frame itself
inline void
intro_text_line::Reset(void)
{
	memset((void *)this, 0, sizeof(*this));
}

// ---- statics
inline uint8 CClock::GetHours(void) { return ms_nGameClockHours; }
inline uint8 CClock::GetMinutes(void) { return ms_nGameClockMinutes; }
inline int16 CClock::GetSeconds(void) { return ms_nGameClockSeconds; }
inline const uint32 &CTimer::GetFrameCounter(void) { return m_FrameCounter; }
// plugin-sdk types the global int: a plain return would bind a temporary
inline const uint32 &
CTimer::GetTimeInMilliseconds(void)
{
	return reinterpret_cast<const uint32 &>(m_snTimeInMilliseconds);
}
inline const float &CTimer::GetTimeScale(void) { return ms_fTimeScale; }
inline const float &CTimer::GetTimeStep(void) { return ms_fTimeStep; }
inline void CTimer::SetTimeScale(float s) { ms_fTimeScale = s; }
inline int32 CTimeCycle::GetSkyTopRed(void) { return m_nCurrentSkyTopRed; }
inline int32 CTimeCycle::GetSkyTopGreen(void) { return m_nCurrentSkyTopGreen; }
inline int32 CTimeCycle::GetSkyTopBlue(void) { return m_nCurrentSkyTopBlue; }
inline float CDraw::GetAspectRatio(void) { return ms_fAspectRatio; }
inline bool CCutsceneMgr::HasLoaded(void) { return ms_loaded; }
inline bool CCutsceneMgr::IsRunning(void) { return ms_running; }
inline bool CCutsceneMgr::IsCutsceneProcessing(void) { return ms_cutsceneProcessing; }
inline void CCutsceneMgr::StartCutsceneProcessing(void) { ms_cutsceneProcessing = true; }
inline void CCutsceneMgr::StopCutsceneProcessing(void) { ms_cutsceneProcessing = false; }
inline int32 CCutsceneMgr::GetNumCutsceneObjs(void) { return ms_numCutsceneObjs; }
inline void CCutsceneMgr::SetCutsceneOffset(const CVector &v) { ms_cutsceneOffset = v; }
inline char *CCutsceneMgr::GetCutsceneName(void) { return (char *)A3(ADDR_CCutsceneMgr_ms_cutsceneName, 0, 0); }	// ms_cutsceneName
// ms_pCutsceneObjects
inline CCutsceneObject *
CCutsceneMgr::GetCutsceneObject(int i)
{
	return (*(CCutsceneObject *(*)[1])ADDR_CCutsceneMgr_ms_pCutsceneObjects)[i];
}
// ms_bigBuildingsList
inline CPtrList &
CWorld::GetBigBuildingList(eLevelName level)
{
	return (*(CPtrList (*)[1])ADDR_CWorld_ms_bigBuildingsList)[level];
}
inline int CWorld::GetSectorIndexX(float x) { return (int)((x - WORLD_MIN_X) / SECTOR_SIZE_X); }
inline int CWorld::GetSectorIndexY(float y) { return (int)((y - WORLD_MIN_Y) / SECTOR_SIZE_Y); }
inline const char *CFileMgr::GetDirName(void) { return (const char *)A3(ADDR_CFileMgr_ms_dirName, 0, 0); }	// ms_dirName
inline char *CFileMgr::GetRootDirName(void) { return (char *)A3(ADDR_CFileMgr_ms_rootDirName, 0, 0); }	// ms_rootDirName
// ms_apPedType
inline uint32
CPedType::GetFlag(int type)
{
	return (*(CPedType *(*)[1])ADDR_CPedType_ms_apPedType)[type]->m_flag;
}
inline uint8 *AsiScriptSpace(void) { return (uint8 *)ADDR_CTheScripts_ScriptSpace; }
inline int32 *CTheScripts::GetPointerToScriptVariable(int32 off) { return (int32 *)(AsiScriptSpace() + off); }
// the script starts with a jump over its variables
inline int32
CTheScripts::GetSizeOfVariableSpace(void)
{
	return *(int32 *)(AsiScriptSpace() + 3);
}
inline int16
CTheScripts::Read2BytesFromScript(uint32 *ip)
{
	int16 v = *(int16 *)(AsiScriptSpace() + *ip);
	*ip += 2;
	return v;
}
inline int8
CTheScripts::Read1ByteFromScript(uint32 *ip)
{
	int8 v = *(int8 *)(AsiScriptSpace() + *ip);
	*ip += 1;
	return v;
}
inline CZone *CTheZones::GetPointerForNavigationZoneIndex(int i) { return i == -1 ? nil : &NavigationZoneArray[i]; }
// ms_aAnimAssocGroups
inline CAnimBlendAssocGroup *
CAnimManager::GetAnimAssocGroups(void)
{
	return *(CAnimBlendAssocGroup **)ADDR_CAnimManager_ms_aAnimAssocGroups;
}
inline const AnimAssocDefinition *
CAnimManager::GetAnimAssocDefinition(int g)
{
	return (const AnimAssocDefinition *)A3(ADDR_CAnimManager_ms_aAnimAssocDefinitions, 0, 0) + g;
}
// ms_aAnimations
inline CAnimBlendHierarchy *
CAnimManager::GetAnimation(int n)
{
	return (CAnimBlendHierarchy *)A3(ADDR_CAnimManager_ms_aAnimations, 0, 0) + n;
}
inline CPedPool *CPools::GetPedPool(void) { return ms_pPedPool; }
inline CVehiclePool *CPools::GetVehiclePool(void) { return ms_pVehiclePool; }
inline CObjectPool *CPools::GetObjectPool(void) { return ms_pObjectPool; }
inline CBuildingPool *CPools::GetBuildingPool(void) { return ms_pBuildingPool; }
inline CDummyPool *CPools::GetDummyPool(void) { return ms_pDummyPool; }
inline CTreadablePool *CPools::GetTreadablePool(void) { return ms_pTreadablePool; }
inline CCPtrNodePool *CPools::GetPtrNodePool(void) { return ms_pPtrNodePool; }
inline CEntryInfoNodePool *CPools::GetEntryInfoNodePool(void) { return ms_pEntryInfoNodePool; }
inline CAudioScriptObjectPool *CPools::GetAudioScriptObjectPool(void) { return ms_pAudioScriptObjectPool; }
inline int CTxdStore::GetNumFreeSlots(void) { return ms_pTxdPool->GetNoOfFreeSpaces(); }
// the loading record of a model (or STREAM_OFFSET_TXD + a texture dictionary): the table is where the exe's own code looks for it. A limit
// adjuster allocates a larger one and rewrites those operands; what stays at the old address never loads anything
inline CStreamingInfo &
CStreaming::Info(int32 id)
{
	uintptr_t loadStates = *(uintptr_t *)SITE_CStreaming_RequestModel_loadState_operand;
	return ((CStreamingInfo *)(loadStates - offsetof(CStreamingInfo, m_loadState)))[id];
}
inline bool CStreaming::HasModelLoaded(int id) { return Info(id).m_loadState == STREAMSTATE_LOADED; }
inline uint16 CGeneral::GetRandomNumber(void) { return rand() & 0xFFFF; }
inline float
CGeneral::GetRandomNumberInRange(float low, float high)
{
	return low + (high - low) * (rand() / (RAND_MAX + 1.0f));
}
inline int32
CGeneral::GetRandomNumberInRange(int32 low, int32 high)
{
	return low + (int32)((high - low) * (rand() / (RAND_MAX + 1.0f)));
}
inline bool CGeneral::faststrcmp(const char *a, const char *b) { return strcmp(a, b) != 0; }	// true: they differ
inline bool CGeneral::faststricmp(const char *a, const char *b) { return _stricmp(a, b) != 0; }

// ---- RenderWare 3.4 objects: the fields its header macros read
inline uint8 RwObjectGetType(const RwObject *o) { return AsiAt<uint8>(o, 0); }
inline RwFrame *RpClumpGetFrame(const RpClump *c) { return AsiAt<RwFrame *>(c, 4); }
inline RwFrame *RpAtomicGetFrame(const RpAtomic *a) { return AsiAt<RwFrame *>(a, 4); }
inline uint32 RpAtomicGetFlags(const RpAtomic *a) { return AsiAt<uint8>(a, 2); }
inline RpGeometry *RpAtomicGetGeometry(const RpAtomic *a) { return AsiAt<RpGeometry *>(a, 0x18); }
inline RwMatrix *RwFrameGetMatrix(RwFrame *f) { return &AsiAt<RwMatrix>(f, 0x10); }
inline RwRaster *RwCameraGetRaster(const RwCamera *c) { return AsiAt<RwRaster *>(c, 0x60); }
inline const RwV2d *RwCameraGetViewWindow(const RwCamera *c) { return &AsiAt<RwV2d>(c, 0x68); }
inline int32 RwRasterGetWidth(const RwRaster *r) { return AsiAt<int32>(r, 0xC); }
inline int32 RwRasterGetHeight(const RwRaster *r) { return AsiAt<int32>(r, 0x10); }
inline CBaseModelInfo *CModelInfo::GetModelInfo(int id) { return AsiModelInfo(id); }
inline void CPhysical::ApplyMoveForce(const CVector &j) { ApplyMoveForce(j.x, j.y, j.z); }
inline int32
CDamageManager::GetPanelStatus(uint32 panelstatus, int32 panel)
{
	return (panelstatus >> (panel * 4)) & 0xF;
}
inline bool CVehicle::IsRealHeli(void) { return !!(pHandling->Flags & HANDLING_IS_HELI); }
inline bool CWeaponInfo::IsFlagSet(uint32 flag) const { return (m_Flags & flag) != 0; }
inline uint16 CCarGenerator::GetUsesRemaining(void) { return m_nUsesRemaining; }
inline float CPathNode::GetX(void) { return x / 8.0f; }
inline float CPathNode::GetY(void) { return y / 8.0f; }
inline float CPathNode::GetZ(void) { return z / 8.0f; }
// virtual, slot 32 (the exe calls [vtbl+0x80]; plugin-sdk's 0x69CA74 is in .rdata: guest_car_blown crashed there)
inline void
CVehicle::BlowUpCar(CEntity *ent)
{
	((void (__thiscall *)(CVehicle *, CEntity *))(*(void ***)this)[32])(this, ent);
}
// : PLAYER1-4. The exe's (0x4F4930) is PLAYER1 only, so the stand-in (PLAYER2) was no player to the shared files (a test took it for a
// patient)
inline bool
CPed::IsPlayer(void) const
{
	return m_nPedType <= 3;
}

// --- a text the co-op code adds is tagged with its audience (CCoop::TextFor, sync.cpp AsiTagText): co-op's CMessages sets m_nCoopFor
// as it adds; the exe's own adds stay this game's own, a script command's are tagged around the command (GameTextAfter)
void AsiTagText(const wchar *text, int bigStyle);
inline void
CMessages::AddBigMessage(wchar *key, uint32 time, uint16 pos)
{
	AsiFn<void (__cdecl *)(wchar *, uint32, uint16)>(A3(FN_CMessages_AddBigMessage, 0, 0))(key, time, pos);
	AsiTagText(key, pos);
}
inline void
CMessages::AddBigMessageWithNumber(wchar *key, uint32 time, uint16 pos, int32 n1, int32 n2, int32 n3, int32 n4, int32 n5, int32 n6)
{
	AsiFn<void (__cdecl *)(wchar *, uint32, uint16, int32, int32, int32, int32, int32,
		int32)>(A3(FN_CMessages_AddBigMessageWithNumber, 0, 0))(key, time, pos, n1, n2, n3, n4, n5, n6);
	AsiTagText(key, pos);
}
inline void
CMessages::AddMessageJumpQ(wchar *key, uint32 time, uint16 pos)
{
	AsiFn<void (__cdecl *)(wchar *, uint32, uint16)>(A3(FN_CMessages_AddMessageJumpQ, 0, 0))(key, time, pos);
	AsiTagText(key, -1);
}
inline void
CMessages::AddMessageWithString(wchar *text, uint32 time, uint16 flag, wchar *str)
{
	AsiFn<void (__cdecl *)(wchar *, uint32, uint16, wchar *)>(A3(FN_CMessages_AddMessageWithString, 0, 0))(text, time, flag, str);
	AsiTagText(text, -1);
}
inline void
CMessages::AddMessageWithNumber(wchar *key, uint32 time, uint16 pos, int32 n1, int32 n2, int32 n3, int32 n4, int32 n5, int32 n6)
{
	AsiFn<void (__cdecl *)(wchar *, uint32, uint16, int32, int32, int32, int32, int32,
		int32)>(A3(FN_CMessages_AddMessageWithNumber, 0, 0))(key, time, pos, n1, n2, n3, n4, n5, n6);
	AsiTagText(key, -1);
}

// Fields of the 1.0 exe's classes the generated engine.h does not carry: one accessor per field, named for it (offsets: the exe's layout,
// the field names from plugin-sdk and the comments they replaced).
inline int32 &MenuCurrScreen(void *menu) { return AsiAt<int32>(menu, 0xF8); }	// CMenuManager::m_nCurrScreen
inline int32 &MenuCurrOption(void *menu) { return AsiAt<int32>(menu, 0x30); }	// CMenuManager::m_nCurrOption
inline bool &MenuGameNotLoaded(void *menu) { return AsiAt<bool>(menu, 0x6C); }	// CMenuManager::m_bGameNotLoaded
inline bool &MenuShutDownFrontEndRequested(void *menu) { return AsiAt<bool>(menu, 0x11); }	// CMenuManager::m_bShutDownFrontEndRequested
inline bool &MenuWantToRestart(void *menu) { return AsiAt<bool>(menu, 0x39); }	// CMenuManager::m_bWantToRestart (plugin-sdk)
inline bool &MenuWantToLoad(void *menu) { return AsiAt<bool>(menu, 0x3C); }	// CMenuManager::m_bWantToLoad (plugin-sdk)
inline bool &MenuActiveFlag(void *menu) { return AsiAt<bool>(menu, 0x38); }	// CMenuManager::m_bMenuActive
inline bool &MenuMapActive(void *menu) { return AsiAt<bool>(menu, 0x35); }	// CMenuManager::m_bMenuMapActive
inline uint16_t &PedNumNearPeds(void *ped) { return AsiAt<uint16_t>(ped, 0x594); }	// CPed::m_numNearPeds
inline CPed *&PedNearPed(void *ped, int i) { return AsiAt<CPed *>(ped, 0x56C + 4*i); }	// CPed::m_nearPeds[i]
inline int32 &VehicleType(void *veh) { return AsiAt<int32>(veh, 0x29C); }	// CVehicle::m_vehType (1: a boat)
inline float *BikeLeanLR(void *bike) { return &AsiAt<float>(bike, 0x46C); }	// CBike::m_fLeanLRAngle, m_fLeanLRAngle2
inline bool &MenuStartUpFrontEndRequested(void *menu) { return AsiAt<bool>(menu, 0x12); }	// CMenuManager::m_bStartUpFrontEndRequested
inline CControllerState &PadKeyState(void *pad) { return AsiAt<CControllerState>(pad, 0x6C); }	// CPad::PCTempKeyState
inline bool &CamLookingLeft(void *cam) { return AsiAt<bool>(cam, 8); }	// CCam::LookingLeft
inline bool &CamLookingRight(void *cam) { return AsiAt<bool>(cam, 9); }	// CCam::LookingRight
inline CVector &CamTargetCoorsForFudgeInter(void *cam) { return AsiAt<CVector>(cam, 0x120); }	// CCam::m_cvecTargetCoorsForFudgeInter
inline void PedRenderInCar(void *ped) { AsiAt<uint8>(ped, 0x14E) |= 4; }	// CPed::bRenderPedInCar set
inline void PedStopUsingNodeSeek(void *ped) { AsiAt<uint8>(ped, 0x14F) &= ~(1 << 5); }	// CPed::bUsePedNodeSeek cleared
inline uint32 &PlayerAdrenalineEnd(void *player) { return AsiAt<uint32>(player, 0x634); }	// CPlayerPed::m_nAdrenalineTime, game time
inline bool VehicleIsBus(const void *veh) { return AsiAt<uint8>(veh, 0x1FA) & 2; }	// CVehicle::bIsBus
inline uint32 &AutoPilotTempActionTime(void *autoPilot) { return AsiAt<uint32>(autoPilot, 0x30); }	// CAutoPilot::m_nTimeTempAction
inline float &AutomobileSpringRatio(void *car, int wheel) { return AsiAt<float>(car, 0x484 + 4*wheel); }	// CAutomobile::m_aSuspensionSpringRatio
inline float &AutomobileWheelTimer(void *car, int wheel) { return AsiAt<float>(car, 0x4A4 + 4*wheel); }	// CAutomobile::m_aWheelTimer
inline float &AutomobileWheelRotation(void *car, int wheel) { return AsiAt<float>(car, 0x4D0 + 4*wheel); }	// CAutomobile::m_aWheelRotation
inline int32 &AutomobileWheelState(void *car, int wheel) { return AsiAt<int32>(car, 0x5CC + 4*wheel); }	// CAutomobile::m_aWheelState
inline float &ObjectCollisionDamageMultiplier(void *object) { return AsiAt<float>(object, 0x174); }	// CObject::m_fCollisionDamageMultiplier
inline void *&MatrixAttachment(void *matrix) { return AsiAt<void *>(matrix, 0x40); }	// CMatrix::m_attachment
inline bool &MatrixHasRwMatrix(void *matrix) { return AsiAt<bool>(matrix, 0x44); }	// CMatrix::m_hasRwMatrix
inline CEntity *&GarageDoor2(void *garage) { return AsiAt<CEntity *>(garage, 0x10); }	// CGarage::m_pDoor2, after m_pDoor1
inline wchar *&PhoneMessage(void *phone, int i) { return AsiAt<wchar *>(phone, 0xC + 4*i); }	// CPhone::m_apMessages[i]
inline uint16 &ScriptSphereIndex(void *sphere) { return AsiAt<uint16>(sphere, 2); }	// script_sphere_struct::m_Index
inline uint32 &ScriptSphereId(void *sphere) { return AsiAt<uint32>(sphere, 4); }	// script_sphere_struct::m_Id
inline char *TextLoadedMissionName(void *text) { return &AsiAt<char>(text, 0x23); }	// CText: the loaded mission table's name, after four arrays and three flags
inline int16 &ModelTxdSlot(void *model) { return AsiAt<int16>(model, 0x26); }	// CBaseModelInfo::m_txdSlot
inline void *&TxdDictionary(void *txdDef) { return AsiAt<void *>(txdDef, 0); }	// TxdDef::texDict
inline int32 &PoolSize(void *pool) { return AsiAt<int32>(pool, 8); }	// CPool::m_size, after m_entries and m_flags
inline void *&AnimNodeAssociation(void *node) { return AsiAt<void *>(node, 0x18); }	// CAnimBlendNode::association
inline int16 &AnimAssocNumNodes(void *assoc) { return AsiAt<int16>(assoc, 0xC); }	// CAnimBlendAssociation::numNodes
inline void *&AnimAssocNodes(void *assoc) { return AsiAt<void *>(assoc, 0x10); }	// CAnimBlendAssociation::nodes
inline int &AnimClumpNumFrames(void *clumpData) { return AsiAt<int>(clumpData, 8); }	// CAnimBlendClumpData::numFrames
inline int32 &HAnimNumNodes(void *hier) { return AsiAt<int32>(hier, 4); }	// RpHAnimHierarchy::numNodes
inline uint8 *&HAnimCurrentAnim(void *hier) { return AsiAt<uint8 *>(hier, 0x20); }	// RpHAnimHierarchy::currentAnim
inline int &RwEngineStatus(void) { return AsiAt<int>(*(void **)ADDR_rwEngine, 0x14C); }	// RwGlobals::engineStatus
inline CRunningScript *&ScriptNext(void *script) { return AsiAt<CRunningScript *>(script, 0); }	// CRunningScript::m_pNext
inline CRunningScript *&ScriptPrev(void *script) { return AsiAt<CRunningScript *>(script, 4); }	// CRunningScript::m_pPrev
inline void PedStopKeepTryingToLook(void *ped) { AsiAt<uint8>(ped, 0x14C) &= ~0x20; }	// CPed::bKeepTryingToLook cleared
inline void PedFleeAfterExitingCar(void *ped) { AsiAt<uint8>(ped, 0x150) |= 0x80; }	// CPed::bFleeAfterExitingCar set
inline bool PedFleesAfterExit(void *ped) { return (AsiAt<uint8>(ped, 0x150) & 0x80) != 0; }	// CPed::bFleeAfterExitingCar
inline void PedFleesAfterExitSet(void *ped, bool on)
{
	uint8 &f = AsiAt<uint8>(ped, 0x150);
	f = on ? f | 0x80 : f & ~0x80;
}
// getting out it leaves the door open: that flag, or the one of a ped off to fight who jacked it (both read by CPed::PedAnimStepOutCarCB)
inline bool PedLeavesDoorOpen(void *ped) { return PedFleesAfterExit(ped) || (AsiAt<uint8>(ped, 0x152) & 0x40) != 0; }
inline uint8 &VehicleCurrentGear(void *veh) { return AsiAt<uint8>(veh, 0x208); }	// CVehicle::m_nCurrentGear
inline void *HandlingTransmission(void *handling) { return &AsiAt<uint8>(handling, 0x34); }	// tHandlingData::Transmission
inline uint8 &TransmissionNumGears(void *transmission) { return AsiAt<uint8>(transmission, 0x4A); }	// cTransmission::nNumberOfGears
inline uint32 &PhoneRepeatedMessagePickupStart(void *phone) { return AsiAt<uint32>(phone, 0x24); }	// CPhone::m_repeatedMessagePickupStart
inline CVector &ShotInfoStartPos(void *shot) { return AsiAt<CVector>(shot, 4); }	// CShotInfo::m_vecStartPos
inline float &ShotInfoRadius(void *shot) { return AsiAt<float>(shot, 0x1C); }	// CShotInfo::m_fRadius
inline CEntity *&ShotInfoSource(void *shot) { return AsiAt<CEntity *>(shot, 0x20); }	// CShotInfo::m_pSourceEntity
inline uint8 &ShotInfoInUse(void *shot) { return AsiAt<uint8>(shot, 0x28); }	// CShotInfo::m_bExist
inline uint8 &GarageCameraFollowsPlayer(void *garage) { return AsiAt<uint8>(garage, 0x1A); }	// CGarage::m_bCameraFollowsPlayer
inline int32 &StoredCarModel(void *cars, int i) { return AsiAt<int32>(cars, 0x28*i); }	// CStoredCar::m_nModelIndex of the i-th
inline int32 &CarGeneratorModel(void *gen) { return AsiAt<int32>(gen, 0); }	// CCarGenerator::m_nModelIndex
inline CVector &CarGeneratorPos(void *gen) { return AsiAt<CVector>(gen, 4); }	// CCarGenerator::m_vecPos
inline uint8 &PedCommentsFirst(void *comments, int queue) { return AsiAt<uint8>(comments, 1120 + 20*queue); }	// the speaker next in its order list
inline uint8 &PedCommentsCount(void *comments, int queue) { return AsiAt<uint8>(comments, 1160 + queue); }	// cPedComments::m_nPedCommentCount
inline uint8 &PedCommentsActiveQueue(void *comments) { return AsiAt<uint8>(comments, 1162); }	// cPedComments::m_nActiveQueue
inline uint32 *SampleManagerSample(void *mgr, uint32 n) { return &AsiAt<uint32>(mgr, 0x15C + 20*n); }	// cSampleManager::m_aSamples[n]
typedef void *(__cdecl *AtomicRenderFn)(void *);
inline AtomicRenderFn &RpAtomicRenderCallBack(void *atomic) { return AsiAt<AtomicRenderFn>(atomic, 0x48); }	// RpAtomic::renderCallBack
// cMusicManager (offsets read from cMusicManager::Service, 0x5FC290)
inline bool &MusicInitialised(void *music) { return AsiAt<bool>(music, 0); }	// cMusicManager::m_bIsInitialised
inline uint32 *MusicTrack(void *music, int s) { return &AsiAt<uint32>(music, 0x10 + 12*s); }	// m_aTracks[s]: length, position, last check
inline uint32 &MusicFrontendTrack(void *music) { return AsiAt<uint32>(music, 0x3984); }	// cMusicManager::m_nFrontendTrack
inline uint32 &MusicPlayingTrack(void *music) { return AsiAt<uint32>(music, 0x3988); }	// cMusicManager::m_nPlayingTrack
inline uint32 &MusicNextTrack(void *music) { return AsiAt<uint32>(music, 0x3990); }	// cMusicManager::m_nNextTrack
inline int16 &AnimBlockRefs(CAnimBlock *b) { return AsiAt<int16>(b, 0x16); }	// CAnimBlock::refCount
inline void *&AnimCallbackArg(CAnimBlendAssociation *a) { return AsiAt<void *>(a, 0x38); }	// CAnimBlendAssociation::callbackArg
inline float &MouseStateY(void *mouse) { return AsiAt<float>(mouse, 0xC); }	// CMouseControllerState::y, after x
inline CPed *&PlayerInfoHooker(void *info) { return AsiAt<CPed *>(info, 0xC8); }	// CPlayerInfo::m_pHooker
inline uint8 &ProjectileInfoInUse(void *info) { return AsiAt<uint8>(info, 0xC); }	// CProjectileInfo::m_bInUse as the exe tests it: any value but 0
// the weapon and the ped that last damaged this vehicle: what the scripts ask
inline uint8 &AsiVehDamageWeapon(CVehicle *v) { return AsiAt<uint8>(v, 0x234); }
inline CEntity *&AsiVehDamagedBy(CVehicle *v) { return AsiAt<CEntity *>(v, 0x238); }
// a blow or crash on a car: its dents, doors and health (impulse 0: the collision record's)
inline void AsiCarDamage(CVehicle *v, float impulse, uint32 piece)
{
	AsiFn<void (__thiscall *)(CVehicle *, float, uint32)>(FN_CAutomobile_VehicleDamage)(v, impulse, piece);
}
