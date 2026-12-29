// calls.h -- Vice City: the exe's own functions called straight at their addresses, one inline wrapper each, named after the function
// (addr.h's FN_ name without the C and the underscores). A thunk of engine.h goes through patch::Redirect, so past a hook of ours at the
// function's callers; the ones here do not, but for the last group. Own code. Included by inline.h.
#pragma once
namespace exe {
inline void RunningScriptProcess(void *script) { ((void (__thiscall *)(void *))FN_CRunningScript_Process)(script); }
inline void RunningScriptCollectParameters(CRunningScript *script, uint32 *ip, int16 count)
{
	((void (__thiscall *)(CRunningScript *, uint32 *, int16))FN_CRunningScript_CollectParameters)(script, ip, count);
}
// 3 heli, 5 plane
inline int VehicleGetVehicleAppearance(CVehicle *veh)
{
	return ((int (__thiscall *)(CVehicle *))FN_CVehicle_GetVehicleAppearance)(veh);
}
inline bool VehicleIsLawEnforcementVehicle(CVehicle *veh) { return ((bool (__thiscall *)(CVehicle *))FN_CVehicle_IsLawEnforcementVehicle)(veh); }
inline void VehicleDoFixedMachineGuns(CVehicle *veh) { ((void (__thiscall *)(CVehicle *))FN_CVehicle_DoFixedMachineGuns)(veh); }
inline bool VehicleDoBladeCollision(CVehicle *veh, CVector pos, CMatrix &matrix, int16 rotor, float radius, float damage)
{
	return ((bool (__thiscall *)(CVehicle *, CVector, CMatrix &, int16, float, float))FN_CVehicle_DoBladeCollision)(veh, pos, matrix,
		rotor, radius, damage);
}
inline bool PedOurPedCanSeeThisOne(CPed *ped, CEntity *target, bool shootingCheck)
{
	return ((bool (__thiscall *)(CPed *, CEntity *, bool))FN_CPed_OurPedCanSeeThisOne)(ped, target, shootingCheck);
}
inline void PedSetLookFlagEntity(CPed *ped, CEntity *target, bool keepLooking, bool cancelPrevious)
{
	((void (__thiscall *)(CPed *, CEntity *, bool, bool))FN_CPed_SetLookFlag_entity)(ped, target, keepLooking, cancelPrevious);
}
inline void PedRestorePreviousState(CPed *ped) { ((void (__thiscall *)(CPed *))FN_CPed_RestorePreviousState)(ped); }
inline void PedSetObjective(CPed *ped, int objective, void *target)
{
	((void (__thiscall *)(CPed *, int, void *))FN_CPed_SetObjective_eObjective_voidp)(ped, objective, target);
}
inline void PedQuitEnteringCar(void *ped) { ((void (__thiscall *)(void *))FN_CPed_QuitEnteringCar)(ped); }
inline void PedPedSetOutCarCB(CAnimBlendAssociation *assoc, void *ped)
{
	((void (__cdecl *)(CAnimBlendAssociation *, void *))FN_CPed_PedSetOutCarCB)(assoc, ped);
}
inline void PedReplaceWeaponWhenExitingVehicle(CPed *ped) { ((void (__thiscall *)(CPed *))FN_CPed_ReplaceWeaponWhenExitingVehicle)(ped); }
inline void PedRestartNonPartialAnims(CPed *ped) { ((void (__thiscall *)(CPed *))FN_CPed_RestartNonPartialAnims)(ped); }
inline void PedProcessControl(CPed *ped) { ((void (__thiscall *)(CPed *))FN_CPed_ProcessControl)(ped); }
inline void PedPedAnimStepOutCarCB(void *assoc, void *ped) { ((void (__cdecl *)(void *, void *))FN_CPed_PedAnimStepOutCarCB)(assoc, ped); }
inline void PedPedAnimAlignCB(void *assoc, void *ped) { ((void (__cdecl *)(void *, void *))FN_CPed_PedAnimAlignCB)(assoc, ped); }
inline bool TheZonesPointLiesWithinZone(CVector *pos, void *zone)
{
	return ((bool (__cdecl *)(CVector *, void *))FN_CTheZones_PointLiesWithinZone)(pos, zone);
}
inline void DMAudioReportCrime(void *audio, int crime, CVector *pos)
{
	((void (__thiscall *)(void *, int, CVector *))FN_cDMAudio_ReportCrime)(audio, crime, pos);
}
inline void DMAudioPlayFrontEndSound(void *audio, uint16 sound, uint32 volume)
{
	((void (__thiscall *)(void *, uint16, uint32))FN_cDMAudio_PlayFrontEndSound)(audio, sound, volume);
}
inline void DMAudioDestroyAllGameCreatedEntities(void *audio) { ((void (__thiscall *)(void *))FN_cDMAudio_DestroyAllGameCreatedEntities)(audio); }
inline void DMAudioService(void *audio) { ((void (__thiscall *)(void *))FN_cDMAudio_Service)(audio); }
inline void DMAudioSetEffectsFadeVol(void *audio, uint8 volume)
{
	((void (__thiscall *)(void *, uint8))FN_cDMAudio_SetEffectsFadeVol)(audio, volume);
}
inline void DMAudioSetMusicFadeVol(void *audio, uint8 volume) { ((void (__thiscall *)(void *, uint8))FN_cDMAudio_SetMusicFadeVol)(audio, volume); }
inline void DMAudioResetTimers(void *audio, uint32 time) { ((void (__thiscall *)(void *, uint32))FN_cDMAudio_ResetTimers)(audio, time); }
inline CVector *FindPlayerCentreOfWorld(int player) { return ((CVector *(__cdecl *)(int))FN_FindPlayerCentreOfWorld)(player); }
inline const CVector *FindPlayerCentreOfWorldNoSniperShift(void)
{
	return ((const CVector *(__cdecl *)(void))FN_FindPlayerCentreOfWorld_NoSniperShift)();
}
// the player's and the "ig" special names too; nil for none
inline CBaseModelInfo *ClumpModelOfName(const char *name)
{
	return ((CBaseModelInfo *(__cdecl *)(const char *))FN_unnamed_4014D0)(name);
}
inline void RpAnimBlendClumpInit(RpClump *clump) { ((void (__cdecl *)(RpClump *))FN_RpAnimBlendClumpInit)(clump); }
inline void RpAnimBlendClumpRemoveAllAssociations(RpClump *clump, uint32 flags)
{
	((void (__cdecl *)(RpClump *, uint32))FN_RpAnimBlendClumpRemoveAllAssociations)(clump, flags);
}
inline void RpAnimBlendClumpUpdateAnimations(RpClump *clump, float time, bool onScreen)
{
	((void (__cdecl *)(RpClump *, float, bool))FN_RpAnimBlendClumpUpdateAnimations)(clump, time, onScreen);
}
inline int RpClumpDestroy(RpClump *clump) { return ((int (__cdecl *)(RpClump *))FN_RpClumpDestroy)(clump); }
inline void AnimBlendAssociationInit(void *assoc, RpClump *clump, uintptr_t hierarchy)
{
	((void (__thiscall *)(void *, RpClump *, uintptr_t))FN_CAnimBlendAssociation_Init)(assoc, clump, hierarchy);
}
inline void *ClumpAnimHierarchy(RpClump *clump) { return ((void *(__cdecl *)(RpClump *))FN_GetAnimHierarchyFromSkinClump)(clump); }
inline void *TransformPoints(CVector *out, const CVector *in, int32 count, const void *matrix)
{
	return ((void *(__cdecl *)(CVector *, const CVector *, int32, const void *))FN_RwV3dTransformPoints)(out, in, count, matrix);
}
inline void *RwFrameUpdateObjects(void *frame) { return ((void *(__cdecl *)(void *))FN_RwFrameUpdateObjects)(frame); }
inline int NumVideoModes(void) { return ((int (__cdecl *)(void))FN_unnamed_642B40)(); }	// of the display adapter in use; the engine must be up
inline int *VideoModeInfo(int *info, int mode) { return ((int *(__cdecl *)(int *, int))FN_unnamed_642B70)(info, mode); }
inline int EngineTerm(void) { return ((int (__cdecl *)(void))FN_unnamed_642F00)(); }	// takes an initialised but not opened engine down
inline void StreamingRequestModel(int32 model, int32 flags) { ((void (__cdecl *)(int32, int32))FN_CStreaming_RequestModel)(model, flags); }
inline void StreamingStreamZoneModels(const CVector &pos) { ((void (__cdecl *)(const CVector &))FN_CStreaming_StreamZoneModels)(pos); }
inline void StreamingSetModelIsDeletable(int32 model) { ((void (__cdecl *)(int32))FN_CStreaming_SetModelIsDeletable)(model); }
inline void StreamingSetModelTxdIsDeletable(int32 model) { ((void (__cdecl *)(int32))FN_CStreaming_SetModelTxdIsDeletable)(model); }
inline void StreamingStreamVehiclesAndPeds(void) { ((void (__cdecl *)(void))FN_CStreaming_StreamVehiclesAndPeds)(); }
inline int WeaponModelInfoGetWeaponInfo(void *modelInfo) { return ((int (__thiscall *)(void *))FN_CWeaponModelInfo_GetWeaponInfo)(modelInfo); }
inline void GarageRefreshDoorPointers(CGarage *garage, bool create)
{
	((void (__thiscall *)(CGarage *, bool))FN_CGarage_RefreshDoorPointers)(garage, create);
}
inline void DarkelRegisterKillByPlayer(CPed *victim, eWeaponType weapon)
{
	((void (__cdecl *)(CPed *, eWeaponType))FN_CDarkel_RegisterKillByPlayer)(victim, weapon);
}
inline void AudioManagerPlayerJustLeftCar(cAudioManager *audio) { ((void (__thiscall *)(cAudioManager *))FN_cAudioManager_PlayerJustLeftCar)(audio); }
inline uint8 AudioManagerComputeVolume(void *audio, uint8 volume, float range, float distance)
{
	return ((uint8 (__thiscall *)(void *, uint8, float, float))FN_cAudioManager_ComputeVolume)(audio, volume, range, distance);
}
inline uint32 CameraGetCutSceneFinishTime(void *camera) { return ((uint32 (__thiscall *)(void *))FN_CCamera_GetCutSceneFinishTime)(camera); }
inline void CameraFinishCutscene(void *camera) { ((void (__thiscall *)(void *))FN_CCamera_FinishCutscene)(camera); }
inline void PlayerInfoMakePlayerSafe(void *player, bool safe) { ((void (__thiscall *)(void *, bool))FN_CPlayerInfo_MakePlayerSafe)(player, safe); }
inline void PlayerPedMakeChangesForNewWeapon(CPlayerPed *ped, int weapon)
{
	((void (__thiscall *)(CPlayerPed *, int))FN_CPlayerPed_MakeChangesForNewWeapon)(ped, weapon);
}
inline void PlayerPedClearAdrenaline(CPlayerPed *ped) { ((void (__thiscall *)(CPlayerPed *))FN_CPlayerPed_ClearAdrenaline)(ped); }
inline void StoreShadowOfTexture(uint8 type, void *texture, CVector *pos, float frontX, float frontY, float sideX, float sideY,
		int16 intensity, uint8 r, uint8 g, uint8 b, float zDistance, bool drawOnWater, float scale, void *polyBunch, bool drawOnBuildings)
{
	((void (__cdecl *)(uint8, void *, CVector *, float, float, float, float, int16, uint8, uint8, uint8, float, bool, float, void *,
		bool))FN_unnamed_56E6C0)(type, texture, pos, frontX, frontY, sideX, sideY, intensity, r, g, b, zDistance, drawOnWater, scale,
		polyBunch, drawOnBuildings);
}
inline bool WantedAreSwatRequired(CWanted *wanted) { return ((bool (__thiscall *)(CWanted *))FN_CWanted_AreSwatRequired)(wanted); }
inline bool WantedAreFbiRequired(CWanted *wanted) { return ((bool (__thiscall *)(CWanted *))FN_CWanted_AreFbiRequired)(wanted); }
inline bool WantedAreArmyRequired(CWanted *wanted) { return ((bool (__thiscall *)(CWanted *))FN_CWanted_AreArmyRequired)(wanted); }
inline bool WantedAreMiamiViceRequired(CWanted *wanted) { return ((bool (__thiscall *)(CWanted *))FN_CWanted_AreMiamiViceRequired)(wanted); }
inline void WantedRegisterCrimeImmediately(CWanted *wanted, int crime, const CVector &pos, uint32 id, bool policeDontCare)
{
	((void (__thiscall *)(CWanted *, int, const CVector &, uint32, bool))FN_CWanted_RegisterCrime_Immediately)(wanted, crime, pos, id,
		policeDontCare);
}
inline bool SampleManagerIsStreamPlaying(void *sampleMgr, uint8 stream)
{
	return ((bool (__thiscall *)(void *, uint8))FN_cSampleManager_IsStreamPlaying)(sampleMgr, stream);
}
inline int32 SampleManagerGetStreamedFilePosition(void *sampleMgr, uint8 stream)
{
	return ((int32 (__thiscall *)(void *, uint8))FN_cSampleManager_GetStreamedFilePosition)(sampleMgr, stream);
}
inline void SampleManagerStopStreamedFile(void *sampleMgr, uint8 stream)
{
	((void (__thiscall *)(void *, uint8))FN_cSampleManager_StopStreamedFile)(sampleMgr, stream);
}
inline bool SampleManagerStartStreamedFile(void *sampleMgr, uint32 file, uint32 pos, uint8 stream)
{
	return ((bool (__thiscall *)(void *, uint32, uint32, uint8))FN_cSampleManager_StartStreamedFile)(sampleMgr, file, pos, stream);
}
inline void SampleManagerSetStreamedVolumeAndPan(void *sampleMgr, uint8 volume, uint8 pan, bool effect, uint8 stream)
{
	((void (__thiscall *)(void *, uint8, uint8, bool, uint8))FN_cSampleManager_SetStreamedVolumeAndPan)(sampleMgr, volume, pan, effect, stream);
}
inline uint8 *PedModelInfoAnimatePedColModelSkinnedWorld(void *modelInfo, RpClump *clump)
{
	return ((uint8 *(__thiscall *)(void *, RpClump *))FN_CPedModelInfo_AnimatePedColModelSkinnedWorld)(modelInfo, clump);
}
inline bool PadGetExitVehicle(CPad *pad) { return ((bool (__thiscall *)(CPad *))FN_CPad_GetExitVehicle)(pad); }
inline bool PadExitVehicleJustDown(CPad *pad) { return ((bool (__thiscall *)(CPad *))FN_CPad_ExitVehicleJustDown)(pad); }
inline bool PadGetLookLeft(CPad *pad) { return ((bool (__thiscall *)(CPad *))FN_CPad_GetLookLeft)(pad); }
inline bool PadGetLookRight(CPad *pad) { return ((bool (__thiscall *)(CPad *))FN_CPad_GetLookRight)(pad); }
inline bool PadGetLookBehindForCar(CPad *pad) { return ((bool (__thiscall *)(CPad *))FN_CPad_GetLookBehindForCar)(pad); }
inline void MenuManagerSwitchMenuOnAndOff(void *menu) { ((void (__thiscall *)(void *))FN_CMenuManager_SwitchMenuOnAndOff)(menu); }
inline void PopulationConvertToDummyObject(CObject *object) { ((void (__cdecl *)(CObject *))FN_CPopulation_ConvertToDummyObject)(object); }
inline void PopulationConvertToRealObject(CDummy *dummy) { ((void (__cdecl *)(CDummy *))FN_CPopulation_ConvertToRealObject)(dummy); }
inline void WorldFindObjectsKindaColliding(const CVector &pos, float radius, bool only2D, int16 *count, int16 max, CEntity **out,
		bool buildings, bool vehicles, bool peds, bool objects, bool dummies)
{
	((void (__cdecl *)(const CVector &, float, bool, int16 *, int16, CEntity **, bool, bool, bool, bool,
		bool))FN_CWorld_FindObjectsKindaColliding)(pos, radius, only2D, count, max, out, buildings, vehicles, peds, objects, dummies);
}
inline void C3dMarkersPlaceMarker(uint32 id, uint16 type, CVector &pos, float size, uint8 r, uint8 g, uint8 b, uint8 a,
		uint16 pulsePeriod, float pulseFraction, int16 rotateRate)
{
	((void (__cdecl *)(uint32, uint16, CVector &, float, uint8, uint8, uint8, uint8, uint16, float, int16))FN_C3dMarkers_PlaceMarker)(id,
		type, pos, size, r, g, b, a, pulsePeriod, pulseFraction, rotateRate);
}
inline void MessagesAddMessage(wchar *text, uint32 time, uint16 flag)
{
	((void (__cdecl *)(wchar *, uint32, uint16))FN_CMessages_AddMessage)(text, time, flag);
}
inline void HudSetHelpMessage(wchar *text, bool quick, bool keep)
{
	((void (__cdecl *)(wchar *, bool, bool))FN_CHud_SetHelpMessage)(text, quick, keep);
}
inline wchar *TextGet(void *text, const char *key) { return ((wchar *(__thiscall *)(void *, const char *))FN_CText_Get)(text, key); }
inline bool SpriteCalcScreenCoors(const RwV3d &in, RwV3d *out, float *w, float *h, bool farClip)
{
	return ((bool (__cdecl *)(const RwV3d &, RwV3d *, float *, float *, bool))FN_CSprite_CalcScreenCoors)(in, out, w, h, farClip);
}
inline void SpriteDraw(void *sprite, const CRect &rect, const CRGBA &colour)
{
	((void (__thiscall *)(void *, const CRect &, const CRGBA &))FN_CSprite2d_Draw_rect_rgba)(sprite, rect, colour);
}
inline void GameLogicClearShortCut(void) { ((void (__cdecl *)(void))FN_CGameLogic_ClearShortCut)(); }
inline void ColStoreRequestCollision(const CVector *pos) { ((void (__cdecl *)(const CVector *))FN_CColStore_RequestCollision)(pos); }
inline void ColStoreLoadCollision(const CVector2D &pos) { ((void (__cdecl *)(const CVector2D &))FN_CColStore_LoadCollision)(pos); }
inline void AutomobilePlaceOnRoadProperly(CVehicle *veh) { ((void (__thiscall *)(CVehicle *))FN_CAutomobile_PlaceOnRoadProperly)(veh); }
inline void TransmissionCalculateGearForSimpleCar(void *transmission, float speed, uint8 *gear)
{
	((void (__thiscall *)(void *, float, uint8 *))FN_cTransmission_CalculateGearForSimpleCar)(transmission, speed, gear);
}
inline void HeliPreRenderAlways(CVehicle *heli) { ((void (__thiscall *)(CVehicle *))FN_CHeli_PreRenderAlways)(heli); }
inline void BikeKnockOffRider(CVehicle *bike, int32 weapon, uint8 direction, CPed *rider, bool bySomething)
{
	((void (__thiscall *)(CVehicle *, int32, uint8, CPed *, bool))FN_CBike_KnockOffRider)(bike, weapon, direction, rider, bySomething);
}
// with its own listener-distance check and one-a-second throttle
inline void PlayBlowSound(float x, float y, float z, float volume)
{
	((void (__cdecl *)(float, float, float, float))FN_unnamed_5525D0)(x, y, z, volume);
}
inline void *PedPoolNew(void *pool) { return ((void *(__thiscall *)(void *))FN_CPedPool_New)(pool); }
inline bool PickupsGivePlayerGoodiesWithPickUpMI(uint16 model, int player)
{
	return ((bool (__cdecl *)(uint16, int))FN_CPickups_GivePlayerGoodiesWithPickUpMI)(model, player);
}
inline void AudioScriptObjectDelete(void *object) { ((void (__cdecl *)(void *))FN_cAudioScriptObject_operator_delete)(object); }

// ---- through patch::Redirect, as the exe's callers reach them (our hooks at the callers included)
// Where the caller must look the address up before it works out the arguments, there is a ...Fn that gives the function itself.
inline auto RunningScriptUpdateCompareFlagFn(void) { return AsiFn<void (CRunningScript::*)(bool flag)>(FN_CRunningScript_UpdateCompareFlag); }
inline void RunningScriptUpdateCompareFlag(CRunningScript *script, bool flag) { (script->*RunningScriptUpdateCompareFlagFn())(flag); }
inline bool PadCarGunJustDown(CPad *pad) { return (pad->*AsiFn<bool (CPad::*)(void)>(FN_CPad_CarGunJustDown))(); }
inline int VehicleGetVehicleAppearanceHooked(CVehicle *veh)	// 3 heli, 5 plane
{
	return (veh->*AsiFn<int (CVehicle::*)(void)>(FN_CVehicle_GetVehicleAppearance))();
}
inline void FontSetDropShadowPosition(int16 pos) { AsiFn<void (__cdecl *)(int16)>(FN_CFont_SetDropShadowPosition)(pos); }
inline bool SpriteCalcScreenCoorsHooked(const RwV3d &in, RwV3d *out, float *w, float *h, bool farClip)
{
	return AsiFn<bool (__cdecl *)(const RwV3d &, RwV3d *, float *, float *, bool)>(FN_CSprite_CalcScreenCoors)(in, out, w, h, farClip);
}
inline float StatsGetPercentageProgress(void) { return AsiFn<float (__cdecl *)()>(FN_CStats_GetPercentageProgress)(); }
inline auto TexDictionaryFindNamedTextureFn(void)
{
	return AsiFn<void *(__cdecl *)(void *dict, const char *name)>(FN_RwTexDictionaryFindNamedTexture);
}
inline auto ClumpAnimHierarchyFn(void) { return AsiFn<void *(__cdecl *)(RpClump *)>(FN_GetAnimHierarchyFromSkinClump); }
inline auto HAnimIDGetIndexFn(void) { return AsiFn<int32 (__cdecl *)(void *hier, int32 id)>(FN_RpHAnimIDGetIndex); }
inline auto HAnimHierarchyGetMatrixArrayFn(void) { return AsiFn<RwMatrix *(__cdecl *)(void *hier)>(FN_RpHAnimHierarchyGetMatrixArray); }
} // namespace exe
