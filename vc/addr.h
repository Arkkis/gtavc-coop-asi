// addr.h -- Vice City 1.0 exe: every address the plugin's code names, as a constant (own code, from the address tables
// vc/addr/*.tsv and the exe; the generated engine.h carries the functions that have a thunk).
//
// THE NAMING SCHEME (the GTA III plugin follows the same):
//   FN_<Class>_<Function>    the entry of an exe function (`::` becomes `_`; a function the tables do not name: FN_unnamed_<address>)
//   ADDR_<Class>_<member>    an exe global: .data/.bss/.rdata, a static member, a table, a flag (ADDR_<name> for a free variable)
//   SITE_<Function>_<what>   a place inside a function: the call, instruction or branch a hook or patch sits on
//   SITES_<Function>_<what>  an array of such places
// Where no table names the place: FN_unnamed_<hex>, SITE_unnamed_<fn hex>_plus<offset>, SITE_<hook>_call (the call that hook replaces;
// _<hex> when one hook has several), SITE_<variable>_pointer (the operand a patch::Pointer redirects to that variable) and
// ADDR_<variable>_orig (the global it pointed at). An overload set shares one table name, so each overload is named by hand.
// All are `constexpr uintptr_t`, sorted by address inside each group; the comment that stood behind a literal is on its
// definition. A name carries the exe's address, nothing else: a cast to a function or data type stays at the use. A hook
// site used once, inside its `patch::` call, with a trailing comment naming the function and instruction, keeps its literal.
// Values are 1.0's; a per-build pick (`A3`) is for when 1.1 and Steam become targets.
#pragma once
#include <stdint.h>

// Functions
constexpr uintptr_t FN_unnamed_401190 = 0x401190;	// hooked at its entry by GetAnimHook
constexpr uintptr_t FN_unnamed_4014D0 = 0x4014D0;	// the clump model of a name (the player's and "ig" special names too), nil none
constexpr uintptr_t FN_CAnimBlendAssociation_Init = 0x4018F0;	// (clump, hierarchy)
constexpr uintptr_t FN_CCutsceneMgr_SetCutsceneAnim = 0x4066A0;
constexpr uintptr_t FN_CCutsceneMgr_CreateCutsceneObject = 0x406760;
constexpr uintptr_t FN_RpAnimBlendClumpUpdateAnimations = 0x404690;	// RpAnimBlendClumpUpdateAnimations (renderware export)
constexpr uintptr_t FN_RpAnimBlendClumpRemoveAllAssociations = 0x4077B0;
constexpr uintptr_t FN_RpAnimBlendClumpInit = 0x407890;
constexpr uintptr_t FN_CdStreamThread = 0x408270;
constexpr uintptr_t FN_CdStreamSync = 0x4083D0;
constexpr uintptr_t FN_CStreaming_StreamVehiclesAndPeds = 0x408C90;
constexpr uintptr_t FN_CStreaming_StreamZoneModels = 0x40A050;
constexpr uintptr_t FN_CStreaming_RequestSpecialModel = 0x40AA60;	// hooked at its entry by SpecialHook
constexpr uintptr_t FN_CStreaming_SetModelTxdIsDeletable = 0x40ADF0;
constexpr uintptr_t FN_CStreaming_SetModelIsDeletable = 0x40AEA0;
constexpr uintptr_t FN_CStreaming_ConvertBufferToObject = 0x40C1E0;	// hooked at its entry by ConvertHook
constexpr uintptr_t FN_CStreaming_RequestModel = 0x40E310;
constexpr uintptr_t FN_CCarCtrl_SlowCarDownForPedsSectorList = 0x424C70;
constexpr uintptr_t FN_CCarCtrl_PossiblyRemoveVehicle = 0x426030;
constexpr uintptr_t FN_CCarCtrl_GenerateOneRandomCar = 0x426DB0;
constexpr uintptr_t FN_CDarkel_RegisterKillByPlayer = 0x429E90;
constexpr uintptr_t FN_CDarkel_Update = 0x42A650;
constexpr uintptr_t FN_unnamed_42AE70 = 0x42AE70;	// hooked at its entry by UpdateShortCutHook
constexpr uintptr_t FN_CGameLogic_ClearShortCut = 0x42B730;	// sdk CGameLogic.cpp:26
constexpr uintptr_t FN_CGarages_TriggerMessage = 0x42EDE0;
constexpr uintptr_t FN_CGarage_RefreshDoorPointers = 0x42EE90;
constexpr uintptr_t FN_CCollision_IsStoredPolyStillValidVerticalLine = 0x4114E0;
constexpr uintptr_t FN_CCollision_ProcessVerticalLine = 0x411B20;
constexpr uintptr_t FN_CGarages_AddOne = 0x434120;
constexpr uintptr_t FN_COnscreenTimerEntry_Process = 0x434DE0;
constexpr uintptr_t FN_CPhoneInfo_Update = 0x43C600;
constexpr uintptr_t FN_CPickup_Update = 0x440030;
constexpr uintptr_t FN_CPickups_RemovePickUp = 0x4417D0;	// CPickup::Update's next: its end
constexpr uintptr_t FN_CPickups_GivePlayerGoodiesWithPickUpMI = 0x43D910;
constexpr uintptr_t FN_CPickups_CreateSomeMoney = 0x43E180;	// the goodies function's next: its end
constexpr uintptr_t FN_CPed_CreateDeadPedWeaponPickups = 0x43DF30;
constexpr uintptr_t FN_CPed_CreateDeadPedMoney = 0x43E2C0;
constexpr uintptr_t FN_CRemote_TakeRemoteControlledCarFromPlayer = 0x441FA0;
constexpr uintptr_t FN_CRemote_GivePlayerRemoteControlledCar = 0x442020;
constexpr uintptr_t FN_CRunningScript_ProcessOneCommand = 0x44FBE0;
constexpr uintptr_t FN_CRunningScript_Process = 0x44FD70;
constexpr uintptr_t FN_CRunningScript_Init = 0x450CF0;
constexpr uintptr_t FN_CRunningScript_CollectParameters = 0x451010;
constexpr uintptr_t FN_CMissionCleanup_Process = 0x451550;
constexpr uintptr_t FN_CTheScripts_IsPlayerStopped = 0x45ED50;
constexpr uintptr_t FN_CRunningScript_UpdateCompareFlag = 0x463F00;
constexpr uintptr_t FN_CTrafficLights_DisplayActualLight = 0x463F90;
constexpr uintptr_t FN_CTrafficLights_LightForPeds = 0x465BE0;
constexpr uintptr_t FN_CCamera_GetCutSceneFinishTime = 0x46F77E;
constexpr uintptr_t FN_CCamera_FinishCutscene = 0x46FB3C;
constexpr uintptr_t FN_AtomicRemoveAnimFromSkinCB = 0x489750;
constexpr uintptr_t FN_CMenuManager_SwitchToNewScreen = 0x4983EF;
constexpr uintptr_t FN_CWanted_RegisterCrime_Immediately = 0x4D20B0;
constexpr uintptr_t FN_CObject_operator_new = 0x4E4070;
constexpr uintptr_t FN_CPed_operator_new = 0x50DA60;
constexpr uintptr_t FN_CPedPool_New = 0x50F000;	// the ped pool's own CPool::New
constexpr uintptr_t FN_CPlayerPed_ClearAdrenaline = 0x531CC0;
constexpr uintptr_t FN_CFont_SetDropShadowPosition = 0x54FF20;
constexpr uintptr_t FN_CVehicle_operator_new = 0x5BAB20;
constexpr uintptr_t FN_cAudioScriptObject_operator_new = 0x5F9470;
constexpr uintptr_t FN_cDMAudio_ReportCrime = 0x5F9AC0;
constexpr uintptr_t FN_CEventList_ReportCrimeForEvent = 0x489C80;
constexpr uintptr_t FN_CFireManager_StartFire_entity = 0x48EC30;	// StartFire(CEntity *target, CEntity *source, float, uint8)
constexpr uintptr_t FN_CMenuManager_SwitchMenuOnAndOff = 0x498E5F;
constexpr uintptr_t FN_CPad_ExitVehicleJustDown = 0x4AA870;
constexpr uintptr_t FN_CPad_GetExitVehicle = 0x4AA8F0;
constexpr uintptr_t FN_CPad_CarGunJustDown = 0x4AA9F0;
constexpr uintptr_t FN_CPad_GetLookBehindForCar = 0x4AAC30;
constexpr uintptr_t FN_CPad_GetLookRight = 0x4AAC60;
constexpr uintptr_t FN_CPad_GetLookLeft = 0x4AAC90;
constexpr uintptr_t FN_CPad_AddToPCCheatString = 0x4ABD20;
constexpr uintptr_t FN_CPad_UpdateMouse = 0x4AD820;	// thiscall
constexpr uintptr_t FN_CPlayerInfo_MakePlayerSafe = 0x4BBC10;
constexpr uintptr_t FN_FindPlayerCentreOfWorld = 0x4BC0A0;
constexpr uintptr_t FN_FindPlayerCentreOfWorld_NoSniperShift = 0x4BC020;
constexpr uintptr_t FN_FindPlayerPed = 0x4BC120;
constexpr uintptr_t FN_CPed_SetLookFlag_entity = 0x50BB70;	// the overload that takes a CEntity
constexpr uintptr_t FN_CPed_RestorePreviousState = 0x50C600;
constexpr uintptr_t FN_unnamed_4C32F0 = 0x4C32F0;	// hooked at its entry by TraceHook
constexpr uintptr_t FN_CWanted_AreArmyRequired = 0x4D1E20;
constexpr uintptr_t FN_CWanted_AreFbiRequired = 0x4D1E40;
constexpr uintptr_t FN_CWanted_AreSwatRequired = 0x4D1E60;
constexpr uintptr_t FN_CWanted_AreMiamiViceRequired = 0x4D1E80;
constexpr uintptr_t FN_CWanted_SetWantedLevelNoDrop = 0x4D1F50;
constexpr uintptr_t FN_CWanted_SetWantedLevel = 0x4D1FA0;
constexpr uintptr_t FN_CWorld_ClearExcitingStuffFromArea = 0x4D38F0;
constexpr uintptr_t FN_CWorld_UseDetonator = 0x4D42F0;
constexpr uintptr_t FN_CWorld_RemoveFallenPeds = 0x4D4A40;
constexpr uintptr_t FN_CWorld_FindObjectsKindaColliding = 0x4D6370;
constexpr uintptr_t FN_CWorld_TriggerExplosionSectorList = 0x4D7B90;
constexpr uintptr_t FN_CWorld_TriggerExplosion = 0x4D82D0;
constexpr uintptr_t FN_CTheZones_PointLiesWithinZone = 0x4DD750;
constexpr uintptr_t FN_CObject_ObjectDamage = 0x4E0990;
constexpr uintptr_t FN_CObject_CObject = 0x4E41B0;	// (int, bool)
constexpr uintptr_t FN_CCopPed_SetArrestPlayer = 0x4EB5F0;
constexpr uintptr_t FN_CCopPed_ProcessControl = 0x4ECCC0;	// slot 8 of the vtable CCopPed::CCopPed stores (0x691CE4)
constexpr uintptr_t FN_CEmergencyPed_ProcessControl = 0x4EE9C0;	// slot 8 of the vtable CEmergencyPed::CEmergencyPed stores (0x691D78)
constexpr uintptr_t FN_CPed_Dress = 0x4EEFD0;
constexpr uintptr_t FN_CPed_Undress = 0x4EF030;
constexpr uintptr_t FN_CPed_SetEvasiveDive = 0x4F6A20;
constexpr uintptr_t FN_CPed_SetEvasiveStep = 0x4F7170;
constexpr uintptr_t FN_CPed_SetFlee = 0x4FB820;
constexpr uintptr_t FN_CPed_ReplaceWeaponWhenExitingVehicle = 0x4FF5A0;
constexpr uintptr_t FN_CPed_CanBeDeletedEvenInVehicle = 0x4FFEC0;
constexpr uintptr_t FN_CPed_CanBeDeleted = 0x4FFEF0;
constexpr uintptr_t FN_CPed_ProcessControl = 0x505790;	// the base ProcessControl the cop, medic and player slots call first
constexpr uintptr_t FN_CPed_MoveHeadToLook = 0x50B700;
constexpr uintptr_t FN_CPed_RestartNonPartialAnims = 0x50CCF0;
constexpr uintptr_t FN_CPed_SetMoveAnim = 0x50CD50;
constexpr uintptr_t FN_CPed_OurPedCanSeeThisOne = 0x50D360;
constexpr uintptr_t FN_CPed_CPed = 0x50DC20;
constexpr uintptr_t FN_CPed_KillCharOnFootArmed = 0x50FFC0;
constexpr uintptr_t FN_CPed_GetNearestPassengerDoor = 0x515CE0;
constexpr uintptr_t FN_CPed_PedSetOutCarCB = 0x500C60;
constexpr uintptr_t FN_CPed_SetExitCar = 0x516C60;
constexpr uintptr_t FN_CPed_QuitEnteringCar = 0x5179D0;
constexpr uintptr_t FN_CPed_PedAnimStepOutCarCB = 0x5199F0;
constexpr uintptr_t FN_CPed_PedAnimAlignCB = 0x51B3A0;
constexpr uintptr_t FN_CPed_ReactToAttack = 0x51BDA0;
constexpr uintptr_t FN_CPed_ProcessObjective = 0x51CA70;
constexpr uintptr_t FN_CPed_UpdateFromLeader = 0x521070;
constexpr uintptr_t FN_CPed_SetObjective_eObjective_voidp = 0x521F10;	// CPed::SetObjective (eObjective, void *)
constexpr uintptr_t FN_CPed_DriveVehicle = 0x522AA0;
constexpr uintptr_t FN_CPed_KillPedWithCar = 0x523CD0;
constexpr uintptr_t FN_CPed_CollideWithPed = 0x524920;
constexpr uintptr_t FN_CPed_InflictDamage = 0x525B20;
constexpr uintptr_t FN_CPed_FightHitPed = 0x527800;
constexpr uintptr_t FN_CPed_FightStrike = 0x5282E0;
constexpr uintptr_t FN_CPlayerPed_GetPlayerInfoForThisPlayerPed = 0x531D40;
constexpr uintptr_t FN_CPlayerPed_MakeChangesForNewWeapon = 0x534450;
constexpr uintptr_t FN_CPlayerPed_ProcessControl = 0x537270;	// slot 8 of the vtable CPlayerPed::SetupPlayerPed stores (0x694D70)
constexpr uintptr_t FN_CPopulation_RemovePed = 0x53B160;
constexpr uintptr_t FN_CPopulation_AddToPopulation = 0x53BA80;
constexpr uintptr_t FN_CPopulation_ConvertToDummyObject = 0x53D290;
constexpr uintptr_t FN_CPopulation_ConvertToRealObject = 0x53D340;
constexpr uintptr_t FN_CFont_SetColor = 0x550170;
constexpr uintptr_t FN_CFont_PrintString = 0x551040;
constexpr uintptr_t FN_CFont_GetStringWidth = 0x550650;
constexpr uintptr_t FN_CFont_GetTextRect = 0x550720;
constexpr uintptr_t FN_CFont_GetNumberLines = 0x550C70;
constexpr uintptr_t FN_unnamed_5525D0 = 0x5525D0;	// plays a one-off blow sound at a position if the listener is near enough
		// (CPed::FightStrike 0x528373 and CWeapon::FireMelea 0x5D2DE4 call it for the local player's blows; at most one a second)
constexpr uintptr_t FN_unnamed_5539E0 = 0x5539E0;	// hooked at its entry by GlassBlastHook
constexpr uintptr_t FN_CGlass_WasGlassHitByBullet = 0x553AF0;
constexpr uintptr_t FN_unnamed_553BC0 = 0x553BC0;	// hooked at its entry by GlassSoftHook
constexpr uintptr_t FN_CGlass_WindowRespondsToCollision = 0x553C10;
constexpr uintptr_t FN_CHud_Draw = 0x557320;
constexpr uintptr_t FN_CHud_SetHelpMessage = 0x55BFC0;
constexpr uintptr_t FN_CPedModelInfo_AnimatePedColModelSkinnedWorld = 0x566060;
constexpr uintptr_t FN_unnamed_568DF0 = 0x568DF0;	// hooked at its entry by IndHook
constexpr uintptr_t FN_unnamed_56E6C0 = 0x56E6C0;	// unnamed function, called by CIniFile::LoadIniFile and CHeli::PreRenderAlways (a corona)
constexpr uintptr_t FN_C3dMarkers_PlaceMarker = 0x570340;
constexpr uintptr_t FN_CSprite_CalcScreenCoors = 0x5778B0;
constexpr uintptr_t FN_CSprite2d_Draw_rect_rgba = 0x578710;	// the member Draw(const CRect &, const CRGBA &)
constexpr uintptr_t FN_CVehicleModelInfo_GetMaximumNumberOfPassengersFromNumberOfDoors = 0x578A70;
constexpr uintptr_t FN_CAutomobile_FireTruckControl = 0x57AB30;
constexpr uintptr_t FN_CCullZones_PlayerNoRain = 0x57E0C0;	// bool (void); called by CTimeCycle::Update, CWeather::AddRain, CHeli::ProcessControl
constexpr uintptr_t FN_CHeli_PreRenderAlways = 0x5AF2E0;
constexpr uintptr_t FN_GetAnimHierarchyFromSkinClump = 0x57F250;
constexpr uintptr_t FN_CMessages_AddMessageWithString = 0x583220;
constexpr uintptr_t FN_CMessages_AddBigMessageWithNumber = 0x583350;
constexpr uintptr_t FN_CMessages_AddMessageWithNumber = 0x583560;
constexpr uintptr_t FN_CMessages_AddBigMessage = 0x584050;
constexpr uintptr_t FN_CMessages_AddMessageJumpQ = 0x584300;
constexpr uintptr_t FN_CMessages_AddMessage = 0x584410;
constexpr uintptr_t FN_CText_Get = 0x584F30;
constexpr uintptr_t FN_CAutomobile_PlaceOnRoadProperly = 0x586110;
constexpr uintptr_t FN_CAutomobile_TankControl = 0x5864C0;
constexpr uintptr_t FN_CAutomobile_VehicleDamage = 0x59B550;
constexpr uintptr_t FN_CAutomobile_OpenDoor = 0x59CF50;
constexpr uintptr_t FN_CAutomobile_HydraulicControl = 0x59D260;
constexpr uintptr_t FN_CCarGenerator_DoInternalProcessing = 0x5A71C0;
constexpr uintptr_t FN_CPlane_UpdatePlanes = 0x5B19D0;
constexpr uintptr_t FN_cTransmission_CalculateGearForSimpleCar = 0x5B2DC0;
constexpr uintptr_t FN_CVehicle_MakeNonDraggedPedsLeaveVehicle = 0x5B3A30;
constexpr uintptr_t FN_CVehicle_DoBladeCollision = 0x5B5030;
constexpr uintptr_t FN_CVehicle_FlyingControl = 0x5B54C0;
constexpr uintptr_t FN_CVehicle_IsLawEnforcementVehicle = 0x5B7D60;
constexpr uintptr_t FN_CVehicle_KillPedsInVehicle = 0x5B8560;
constexpr uintptr_t FN_CVehicle_InflictDamage = 0x5B9020;
constexpr uintptr_t FN_CVehicle_GetVehicleAppearance = 0x5BAA80;
constexpr uintptr_t FN_CExplosion_AddExplosion = 0x5C5720;
constexpr uintptr_t FN_unnamed_5C7E60 = 0x5C7E60;	// hooked at its entry by ShotHook
constexpr uintptr_t FN_CVehicle_FireFixedMachineGuns = 0x5C8E40;
constexpr uintptr_t FN_CVehicle_DoFixedMachineGuns = 0x5C9170;
constexpr uintptr_t FN_CWeapon_FireInstantHitFromCar = 0x5CB0A0;
constexpr uintptr_t FN_CWeapon_FireM16_1stPerson = 0x5CBFF0;
constexpr uintptr_t FN_CWeapon_TakePhotograph = 0x5CC450;
constexpr uintptr_t FN_CWeapon_FireSniper = 0x5CC730;
constexpr uintptr_t FN_CWeapon_FireProjectile = 0x5CCF90;
constexpr uintptr_t FN_CWeapon_FireShotgun = 0x5CD340;
constexpr uintptr_t FN_CWeapon_DoBulletImpact = 0x5CEE60;
constexpr uintptr_t FN_CWeapon_FireInstantHit = 0x5D1140;
constexpr uintptr_t FN_CWeapon_FireMelee = 0x5D2CE0;
constexpr uintptr_t FN_CWeapon_FireFromCar = 0x5D44E0;
constexpr uintptr_t FN_CWeapon_Fire = 0x5D45E0;
// cSampleManager's stream-playing test: reads the stream's handle (0x978668 + 4 * stream) and compares the stream API's state with 4, ret 4
constexpr uintptr_t FN_cSampleManager_IsStreamPlaying = 0x5D5CC0;
constexpr uintptr_t FN_cSampleManager_SetStreamedVolumeAndPan = 0x5D5D20;
constexpr uintptr_t FN_cSampleManager_GetStreamedFilePosition = 0x5D5E70;
constexpr uintptr_t FN_cSampleManager_StopStreamedFile = 0x5D5F80;
constexpr uintptr_t FN_cSampleManager_StartStreamedFile = 0x5D5FD0;
constexpr uintptr_t FN_cSampleManager_LoadPedComment = 0x5D6F00;	// hooked at its entry by PedCommentHook: thiscall (sample) -> bool, ret 4
constexpr uintptr_t FN_cSampleManager_ReacquireDigitalHandle = 0x5D7FF0;
constexpr uintptr_t FN_cSampleManager_ReleaseDigitalHandle = 0x5D8040;
constexpr uintptr_t FN_cPedComments_Process = 0x5DDB00;	// hooked at its entry by CommentsProcessHook: thiscall, this = cPedComments (0x792258)
constexpr uintptr_t FN_unnamed_5DDF10 = 0x5DDF10;	// hooked at its entry by CommentAddHook
constexpr uintptr_t FN_cAudioManager_ProcessPlayersVehicleEngine = 0x5F0EA0;
constexpr uintptr_t FN_cAudioManager_PlayerJustLeftCar = 0x5F2090;
constexpr uintptr_t FN_cAudioManager_ProcessVehicle = 0x5F5170;
constexpr uintptr_t FN_cAudioManager_ComputeVolume = 0x5F7A20;	// member of AudioManager with (type, maxDistance, distance)
constexpr uintptr_t FN_cAudioScriptObject_operator_delete = 0x5F9450;	// sdk cAudioScriptObject.cpp:20
constexpr uintptr_t FN_cDMAudio_ResetTimers = 0x5F98D0;	// DMAudio.ResetTimers(CTimer::m_snTimeInMilliseconds)
constexpr uintptr_t FN_cDMAudio_PlayFrontEndSound = 0x5F9960;	// cDMAudio::PlayFrontEndSound(uint16 sound, uint32 volume), DMAudio at 0xA10B8A
constexpr uintptr_t FN_cDMAudio_SetMusicFadeVol = 0x5F9C90;
constexpr uintptr_t FN_cDMAudio_SetEffectsFadeVol = 0x5F9CC0;
constexpr uintptr_t FN_cDMAudio_DestroyAllGameCreatedEntities = 0x5F9D80;
constexpr uintptr_t FN_cDMAudio_Service = 0x5F9E50;
constexpr uintptr_t FN_psCameraBeginUpdate = 0x602210;
constexpr uintptr_t FN_unnamed_609F30 = 0x609F30;	// hooked at its entry by BikeTyreHook
constexpr uintptr_t FN_CBike_KnockOffRider = 0x613920;
constexpr uintptr_t FN_C_PcSave_SaveSlot = 0x61D8B0;	// thiscall, one byte argument (ret 4); opens the file before it writes
constexpr uintptr_t FN_CWeaponModelInfo_GetWeaponInfo = 0x629C20;
constexpr uintptr_t FN_CColStore_RequestCollision = 0x62A140;	// its x and y
constexpr uintptr_t FN_CColStore_LoadCollision = 0x62A380;	// the slots round a point and round the second one
constexpr uintptr_t FN_RpClumpDestroy = 0x641430;
constexpr uintptr_t FN_unnamed_642B40 = 0x642B40;	// int (): how many video modes the display adapter in use has; the engine must be up
// (int out[4], int mode): width, height, depth and flags (1: full screen) of a video mode, returns out or nil; the engine must be up
constexpr uintptr_t FN_unnamed_642B70 = 0x642B70;
constexpr uintptr_t FN_unnamed_642F00 = 0x642F00;	// int (): takes an initialised but not opened engine down
constexpr uintptr_t FN_RwStreamOpen = 0x6459C0;
constexpr uintptr_t FN_RwFrameUpdateObjects = 0x644D00;
constexpr uintptr_t FN_RpHAnimHierarchyGetMatrixArray = 0x646370;
constexpr uintptr_t FN_RpHAnimIDGetIndex = 0x646390;
constexpr uintptr_t FN_RwV3dTransformPoints = 0x647160;
constexpr uintptr_t FN_RwCameraClear = 0x64A9D0;
constexpr uintptr_t FN_RwTexDictionaryFindNamedTexture = 0x64E060;

// Globals and data
constexpr uintptr_t ADDR_image_base = 0x400000;	// the 1.0 exe image base
constexpr uintptr_t ADDR_text_begin = 0x401000;	// the .text section starts here in the 1.0 exe
constexpr uintptr_t ADDR_entry_point_steam = 0x666BA0;	// the entry point of the Steam exe
constexpr uintptr_t ADDR_entry_point_10 = 0x667BF0;	// the entry point of the 1.0 exe, as plugin-sdk's GetGameVersion reads it
constexpr uintptr_t ADDR_entry_point_11 = 0x667C40;	// the entry point of the 1.1 exe
constexpr uintptr_t ADDR_text_end = 0x67E000;	// the .text section ends here in the 1.0 exe
constexpr uintptr_t ADDR_CAnimManager_ms_aAnimAssocDefinitions = 0x6857B0;
constexpr uintptr_t ADDR_CCutsceneMgr_ms_useCutsceneShadows = 0x685FC0;	// DISABLE_CUTSCENE_SHADOWS clears it (0x62EDA4)
constexpr uintptr_t ADDR_CCarCtrl_CarDensityMultiplier = 0x686FC8;	// the car density CCarCtrl::GenerateOneRandomCar reads
constexpr uintptr_t ADDR_GenerateEmergencyServicesCar_cap = 0x686FCC;	// data, used by CCarCtrl::GenerateEmergencyServicesCar
constexpr uintptr_t ADDR_closeCarLimit_orig = 0x687D00;	// the global the operand at 0x437ACA pointed at
constexpr uintptr_t ADDR_closePedLimit_orig = 0x687D04;	// the global the operand at 0x437AE7 pointed at
constexpr uintptr_t ADDR_CFileMgr_ms_rootDirName = 0x68BD50;
constexpr uintptr_t ADDR_MI_PICKUP_ADRENALINE = 0x68E924;
constexpr uintptr_t ADDR_MI_PICKUP_BODYARMOUR = 0x68E928;
constexpr uintptr_t ADDR_MI_PICKUP_HEALTH = 0x68E930;
constexpr uintptr_t ADDR_CTimer_m_snTimeInMillisecondsPauseMode = 0x691014;
constexpr uintptr_t ADDR_CCopPed_vtable = 0x691CE4;	// the vtable CCopPed::CCopPed stores
constexpr uintptr_t ADDR_CEmergencyPed_vtable = 0x691D78;	// the vtable CEmergencyPed::CEmergencyPed stores
constexpr uintptr_t ADDR_CPlayerPed_vtable = 0x694D70;	// the vtable CPlayerPed::SetupPlayerPed stores
constexpr uintptr_t ADDR_CPopulation_PedDensityMultiplier = 0x694DC0;
constexpr uintptr_t ADDR_CPopulation_MaxNumberOfPedsInUse = 0x694DC8;
constexpr uintptr_t ADDR_CPopulation_MaxNumberOfPedsInUseInterior = 0x694DCC;	// 24 in the exe
constexpr uintptr_t ADDR_ForegroundApp = 0x6D59FC;	// the focus flag the main loop tests (read at 0x5FFF82, 0x6004CE, 0x601096)
constexpr uintptr_t ADDR_aScreens = 0x6D8B70;
constexpr uintptr_t ADDR_CColStore_LoadCollision_margin = 0x6DBB88;	// data, used at 0x62A380
constexpr uintptr_t ADDR_gpReadInfo = 0x6F76FC;	// the read channels; nil until the game starts its reader thread
constexpr uintptr_t ADDR_CStreaming_islandLod1 = 0x6F7720;	// the model CStreaming::RequestBigBuildings requests for level 1
constexpr uintptr_t ADDR_CStreaming_islandLod2 = 0x6F7724;	// the model CStreaming::RequestBigBuildings requests for level 2
constexpr uintptr_t ADDR_CStreaming_StreamZoneModels_timeBeforeNextLoad = 0x6F775C;
constexpr uintptr_t ADDR_GeneratePedCreationCoors_cursor = 0x7030D4;	// data, used at 0x4377F0
constexpr uintptr_t ADDR_PhoneEnableControlsTimer = 0x7030E0;
constexpr uintptr_t ADDR_bDisplayingPhoneMessage = 0x7030E4;
constexpr uintptr_t ADDR_pPhoneDisplayingMessages = 0x7030E8;
constexpr uintptr_t ADDR_CPhoneInfo_bPickingUpPhone = 0x7030EC;
constexpr uintptr_t ADDR_CRadar_vec2DRadarOrigin = 0x704734;
constexpr uintptr_t ADDR_CRadar_cachedSin = 0x70483C;
constexpr uintptr_t ADDR_CRadar_cachedCos = 0x704840;
constexpr uintptr_t ADDR_CModelInfo_ms_pedModelStore = 0x75CA70;
constexpr uintptr_t ADDR_aShotInfos = 0x781710;
constexpr uintptr_t ADDR_CSetPieces_aSetPieces = 0x78A7D8;	// CSetPieces::Update (0x633F40): 0x38 bytes each, its type byte at +0
constexpr uintptr_t ADDR_videoModeToSet = 0x783EEC;	// the video mode the next start of the engine sets (0x600DA0)
constexpr uintptr_t ADDR_CColStore_LoadCollision_second = 0x786D71;	// data, used at 0x62A380
constexpr uintptr_t ADDR_CColStore_LoadCollision_secondAt = 0x786D74;	// data, used at 0x62A380
constexpr uintptr_t ADDR_rwEngine = 0x7870C0;	// pointer to the engine's own globals; its state at +0x14C, 0 when it is shut down
constexpr uintptr_t ADDR_CDarkel_shortCutStartOrient = 0x78BCD8;	// data, used by CDarkel::Init (the start heading of each short-cut spot)
constexpr uintptr_t ADDR_AudioManager = 0x78D718;
constexpr uintptr_t ADDR_cPedComments = 0x792258;	// AudioManager (0x78D718) + 0x4B40: the this of cPedComments::Add's caller at 0x5EB509 (add ebp, 0x4B40)
constexpr uintptr_t ADDR_CPopulation_ms_pPedGroups = 0x7D4120;
constexpr uintptr_t ADDR_ScriptParams = 0x7D7438;
constexpr uintptr_t ADDR_CGangs_Gang = 0x7D9250;
constexpr uintptr_t ADDR_gaProjectileInfo = 0x7DB888;
constexpr uintptr_t ADDR_TheCamera = 0x7E4688;
constexpr uintptr_t ADDR_ProcessCommands700To799_plane = 0x7E4F40;	// data, used by ProcessCommands700To799
constexpr uintptr_t ADDR_CCutsceneMgr_ms_cutsceneName = 0x7EFE08;
constexpr uintptr_t ADDR_CAnimManager_ms_aAnimations = 0x7F3D28;
constexpr uintptr_t ADDR_CFileMgr_ms_dirName = 0x7F9C18;
constexpr uintptr_t ADDR_CTheScripts_ScriptSphereArray = 0x811528;	// 16 of 0x18 bytes: in use, index, id, centre, radius
constexpr uintptr_t ADDR_CDarkel_shortCutStarts = 0x812138;	// the shortcut taxi's start points (CVector each), used by CDarkel::Init
constexpr uintptr_t ADDR_CGarages_aGarages = 0x812668;
constexpr uintptr_t ADDR_CTheScripts_ScriptSpace = 0x821280;
constexpr uintptr_t ADDR_CStreaming_ms_bIsPedFromPedGroupLoaded = 0x861000;	// bool[16]
constexpr uintptr_t ADDR_CStats_FavoriteRadioStationList = 0x862460;
constexpr uintptr_t ADDR_FrontEndMenuManager = 0x869630;	// CGame::Process: mov ecx, FrontEndMenuManager before CMenuManager::Process
constexpr uintptr_t ADDR_FrontEndMenuManager_videoMode = 0x86968C;	// int: the video mode in use, as the menu knows it
constexpr uintptr_t ADDR_FrontEndMenuManager_videoModeWanted = 0x869690;	// int: the one picked in the menu, set again at the next start
constexpr uintptr_t ADDR_CWanted_MaximumWantedLevel = 0x6910D8;
constexpr uintptr_t ADDR_CWanted_nMaximumWantedLevel = 0x6910DC;
constexpr uintptr_t ADDR_CVehicle_m_bDisableMouseSteering = 0x69C610;	// the menu's mouse steering, off when set
constexpr uintptr_t ADDR_CModelInfo_ms_modelInfoPtrs = 0x92D4C8;
constexpr uintptr_t ADDR_CTheScripts_InvisibilitySettingArray = 0x938208;
// float[6]: CHud::SetBigMessage (0x5565B0) takes no text while its style's is not 0; style 2's is set by the draw (0x55BA85),
// cleared only once the text is empty (0x55BCC0)
constexpr uintptr_t ADDR_CHud_BigMessageInUse = 0x938258;
constexpr uintptr_t ADDR_CCutsceneMgr_ms_pCutsceneObjects = 0x938288;
constexpr uintptr_t ADDR_CGarages_MessageIDString = 0x944090;	// data, used by CGarages::TriggerMessage
constexpr uintptr_t ADDR_CPickups_aPickUps = 0x945D30;	// 0x34 bytes each, m_nIndex at +0x24
constexpr uintptr_t ADDR_CWorld_Players = 0x94AD28;
constexpr uintptr_t ADDR_CWorld_Players_m_nTimeTankShotGun = 0x94AE0C;	// CWorld::Players+0xE4: the first player's CPlayerInfo::m_nTimeTankShotGun
constexpr uintptr_t ADDR_CPickups_aPickUpsCollected = 0x94AF48;	// int32[20]
constexpr uintptr_t ADDR_TheText = 0x94B220;
constexpr uintptr_t ADDR_CProjectileInfo_ms_apProjectile = 0x94B708;
constexpr uintptr_t ADDR_CPad_NewMouseControllerState = 0x94D788;	// buttons, then x and y at +8
constexpr uintptr_t ADDR_CStats_PedsKilledOfThisType = 0x94DB64;
constexpr uintptr_t ADDR_CPools_ms_pObjectPool = 0x94DBE0;
constexpr uintptr_t ADDR_shortCutDropOff = 0x94DD94;	// the mission's drop-off point for the shortcut taxi; data, used at 0x42AC10
constexpr uintptr_t ADDR_CPopulation_ms_nNumCop = 0x94DDCC;
constexpr uintptr_t ADDR_keepSwat_orig = 0x94EA1C;	// load state of the enforcer (CStreaming::ms_aInfoForModel+0xC4C)
constexpr uintptr_t ADDR_keepArmy_orig = 0x94EA94;	// load state of the rhino (CStreaming::ms_aInfoForModel+0xCC4)
constexpr uintptr_t ADDR_keepFbi_orig = 0x94EF08;	// load state of the fbiranch (CStreaming::ms_aInfoForModel+0x1138)
constexpr uintptr_t ADDR_CGarages_MessageNumberInString = 0x974BDC;	// data, used by CGarages::TriggerMessage
constexpr uintptr_t ADDR_CRadar_m_radarRange = 0x974BEC;
constexpr uintptr_t ADDR_CCarCtrl_LastTimeMiamiViceGenerated = 0x9751A8;
constexpr uintptr_t ADDR_nPedSlotSfx = 0x9751D0;	// int32[7]: the line each ped comment slot holds (cleared to 0x26D6 at 0x5D7893)
constexpr uintptr_t ADDR_shadowHeliTexture = 0x975218;	// CShadows::Init loads it
constexpr uintptr_t ADDR_CTheScripts_pActiveScripts = 0x975338;
constexpr uintptr_t ADDR_CWeather_Wind = 0x97533C;
constexpr uintptr_t ADDR_CStreaming_ms_numModelsRequested = 0x975354;
constexpr uintptr_t ADDR_CGarages_MessageNumberInString2 = 0x975358;	// data, used by CGarages::TriggerMessage
constexpr uintptr_t ADDR_mp3List = 0x9753E0;	// the first of the player's own MP3 files, nil with none
constexpr uintptr_t ADDR_CPopulation_NumMiamiViceCops = 0x9753FC;	// read at 0x40943B: the cycle's pair is asked for only while 0
constexpr uintptr_t ADDR_CDraw_ms_fNearClipZ = 0x978534;	// data, used by ProcessCommands700To799
constexpr uintptr_t ADDR_shortCutTaxi = 0x978568;	// data, used at 0x42AC10
constexpr uintptr_t ADDR_shortCutDestinationOrient = 0x978580;	// data, used at 0x42AC10
constexpr uintptr_t ADDR_CWorld_ms_bigBuildingsList = 0x9785FC;
constexpr uintptr_t ADDR_CCutsceneMgr_ms_cutsceneAssociations = 0x97867C;
constexpr uintptr_t ADDR_CDarkel_shortCutStartCount = 0x978710;	// how many start points the shortcut taxi has, used by CDarkel::Init
constexpr uintptr_t ADDR_CCarCtrl_NumLawEnforcerCars = 0x978718;
constexpr uintptr_t ADDR_CCarCtrl_NumMissionCars = 0x978734;	// data, used by CCarCtrl::UpdateCarCount
constexpr uintptr_t ADDR_CStats_PeopleKilledByPlayer = 0x978794;
constexpr uintptr_t ADDR_CCredits_CreditsStartTime = 0x9787E0;
constexpr uintptr_t ADDR_CGarages_MessageStartTime = 0x9787E8;	// data, used by CGarages::TriggerMessage
constexpr uintptr_t ADDR_CGame_currArea = 0x978810;
constexpr uintptr_t ADDR_shortCutStartOrient = 0x97882C;	// data, used at 0x42AC10
constexpr uintptr_t ADDR_CPools_ms_pTreadablePool = 0x978834;
constexpr uintptr_t ADDR_CCarCtrl_NumParkedCars = 0x978D88;
constexpr uintptr_t ADDR_shadowExplosionTexture = 0x978DB4;	// CShadows::Init loads it
constexpr uintptr_t ADDR_CStats_DaysPassed = 0x97F1F4;
constexpr uintptr_t ADDR_CStreaming_ms_currentPedGrp = 0x97F1F8;
constexpr uintptr_t ADDR_CPools_ms_pBuildingPool = 0x97F240;
constexpr uintptr_t ADDR_CPools_ms_pDummyPool = 0x97F25C;
constexpr uintptr_t ADDR_CPools_ms_pPedPool = 0x97F2AC;
constexpr uintptr_t ADDR_CStats_KillsSinceLastCheckpoint = 0x97F2E8;	// data, used by CDarkel::RegisterKillByPlayer
constexpr uintptr_t ADDR_shadowCarTexture = 0x97F2EC;	// CShadows::Init loads it
constexpr uintptr_t ADDR_CStreaming_ms_numPedsLoaded = 0x97F340;
constexpr uintptr_t ADDR_CFont_centre = 0x97F839;	// CFont's details: byte flags, then the line ends as floats
constexpr uintptr_t ADDR_CFont_rightJustify = 0x97F83A;
constexpr uintptr_t ADDR_CFont_wrapX = 0x97F84C;
constexpr uintptr_t ADDR_CFont_centreSize = 0x97F850;
constexpr uintptr_t ADDR_shortCutTimer = 0x983A08;	// data, used at 0x42AE20
constexpr uintptr_t ADDR_CRoadBlocks_InOrOut = 0x983A0C;	// bool[300]; data, used at 0x444150
constexpr uintptr_t ADDR_SampleManager = 0x983B90;	// cSampleManager: its sample table m_aSamples at +0x15C, 20 bytes a sample (offset, size, ...)
constexpr uintptr_t ADDR_shortCutStart = 0x9B48B8;	// data, used at 0x42AC10
constexpr uintptr_t ADDR_RsGlobal_quit = 0x9B48F0;	// RsGlobal (0x9B48D8)+0x18: WinMain leaves its loop when set
constexpr uintptr_t ADDR_ControlsManager = 0x9B491C;	// the keys of its actions from +0xFF8
constexpr uintptr_t ADDR_unnamed_9B5800 = 0x9B5800;	// 512 bytes the input audit prints as text
constexpr uintptr_t ADDR_gGameState = 0x9B5F08;	// WinMain's switch (0..9)
constexpr uintptr_t ADDR_CAnimManager_ms_aAnimAssocGroups = 0x9B5F0C;
constexpr uintptr_t ADDR_CGarages_MessageEndTime = 0x9B5F18;	// data, used by CGarages::TriggerMessage
constexpr uintptr_t ADDR_shadowPedTexture = 0x9B5F2C;	// CShadows::Init loads it
constexpr uintptr_t ADDR_CTheScripts_StoreVehicleIndex = 0x9B5F48;	// int32: the car a mission script stored last (0x444D4F), -1 none
constexpr uintptr_t ADDR_CStats_HeadsPopped = 0x9B6E38;
constexpr uintptr_t ADDR_CWorld_pIgnoreEntity = 0x9B6E58;
constexpr uintptr_t ADDR_CSetPieces_NumSetPieces = 0xA0CFF4;	// CSetPieces::Update (0x633F40) and AddOne (at most 0x60: 0x633FCF)
constexpr uintptr_t ADDR_nPedSlotSfxAddr = 0xA0D208;	// uint32[7]: where each ped comment slot's sound is (LoadPedComment 0x5D6F00)
constexpr uintptr_t ADDR_shortCutDropOffOrient = 0xA0D378;	// data, used at 0x42AC10
constexpr uintptr_t ADDR_CColStore_pool = 0xA0D8B4;	// CColStore's pool
constexpr uintptr_t ADDR_CPools_ms_pEntryInfoNodePool = 0xA0D8BC;
constexpr uintptr_t ADDR_shortCutDestination = 0xA0D8C0;	// data, used at 0x42AC10
constexpr uintptr_t ADDR_CCutsceneMgr_ms_cutsceneTimer = 0xA0D9CC;
constexpr uintptr_t ADDR_CPedType_ms_apPedType = 0xA0DA64;
constexpr uintptr_t ADDR_shadowBloodTexture = 0xA0DAC8;	// CShadows::Init loads it
constexpr uintptr_t ADDR_CPools_ms_pPtrNodePool = 0xA0FD38;
constexpr uintptr_t ADDR_CCarCtrl_MiamiViceCycle = 0xA0FD6C;
constexpr uintptr_t ADDR_CPools_ms_pVehiclePool = 0xA0FDE4;
constexpr uintptr_t ADDR_CCarCtrl_NumRandomCars = 0xA1029C;
constexpr uintptr_t ADDR_CDraw_ms_fFarClipZ = 0xA10678;	// data, used by ProcessCommands700To799
constexpr uintptr_t ADDR_CPopulation_ms_nTotalPeds = 0xA1069C;
constexpr uintptr_t ADDR_shadowHeadLightsTexture = 0xA1073C;	// CShadows::Init loads it
constexpr uintptr_t ADDR_CHud_Sprites = 0xA10744;	// 1.1 0xA1074C, Steam 0xA0F74C
constexpr uintptr_t ADDR_CStreaming_ms_loadedGangCars = 0xA1093E;
constexpr uintptr_t ADDR_CPad_KeyBoardCheatString = 0xA10942;
constexpr uintptr_t ADDR_CStreaming_ms_loadedGangs = 0xA1098A;
constexpr uintptr_t ADDR_CPickups_CollectedPickUpIndex = 0xA10A4A;
constexpr uintptr_t ADDR_CCutsceneMgr_ms_running = 0xA10AB2;
constexpr uintptr_t ADDR_CPad_m_bMapPadOneToPadTwo = 0xA10AE4;
constexpr uintptr_t ADDR_unnamed_A10AF3 = 0xA10AF3;	// the input audit prints it as the replay flag
constexpr uintptr_t ADDR_CReplay_Mode = 0xA10AF6;	// 0 recording, 1 playback
constexpr uintptr_t ADDR_CWorld_PlayerInFocus = 0xA10AFB;
constexpr uintptr_t ADDR_CRenderer_m_loadingPriority = 0xA10B41;
constexpr uintptr_t ADDR_shortCutState = 0xA10B4E;
constexpr uintptr_t ADDR_nCurrentPedSlot = 0xA10B52;	// uint8: the ped comment slot LoadPedComment fills next (0..6)
constexpr uintptr_t ADDR_CCutsceneMgr_ms_cutsceneProcessing = 0xA10B63;
constexpr uintptr_t ADDR_shortCutDropOffForMission = 0xA10B6D;	// a mission set a drop-off point; data, used at 0x42AC10
constexpr uintptr_t ADDR_CTheCarGenerators_ProcessCounter = 0xA10B74;
constexpr uintptr_t ADDR_CTheScripts_StoreVehicleWasRandom = 0xA10B89;	// bool: that car was traffic, freed to it again
constexpr uintptr_t ADDR_cDMAudio = 0xA10B8A;	// the audio frontend's this (plugin-sdk's DMAudio)
constexpr uintptr_t FN_CStats_GetPercentageProgress = 0x4CD907;	// float (): 0-100
constexpr uintptr_t ADDR_SlotStates = 0x811720;	// C_PcSave::PopulateSlotInfo: int32 per save slot, 0 good, 1 empty, 2 damaged
constexpr uintptr_t ADDR_SlotNames = 0x7DC148;	// the slots' names as the menu's slot rows draw them (0x61A610)
constexpr uintptr_t SIZE_SlotName = 0x208;	// from one slot's name to the next
constexpr uintptr_t ADDR_b_FoundRecentSavedGameWantToLoad = 0xA10B6E;	// CGame::InitialiseWhenRestarting loads the menu's slot when set
constexpr uintptr_t ADDR_CTheCarGenerators_GenerateEvenIfPlayerIsCloseCounter = 0xA10B91;	// nonzero: a car generator makes its car however near the player
constexpr uintptr_t ADDR_CCredits_bCreditsGoing = 0xA10B9C;	// data, used by CGame::Initialise

// Places inside functions
constexpr uintptr_t SITE_SkinsHook_call = 0x410723;	// the call SkinsHook replaces
constexpr uintptr_t SITE_AllFramesHook_call_40487C = 0x40487C;	// the call AllFramesHook replaces
constexpr uintptr_t SITE_AllFramesHook_call_40489E = 0x40489E;	// the call AllFramesHook replaces
constexpr uintptr_t SITE_CutSkipStub_call = 0x406331;	// the instruction CutSkipStub replaces
constexpr uintptr_t SITE_ReadDoneStub_call = 0x40839F;	// left = 0; if(waits), in CdStreamThread: the code ReadDoneStub replaces
constexpr uintptr_t SITE_ReadWaitStub_call = 0x408400;	// waits = 1; sleep, in CdStreamSync: the code ReadWaitStub replaces
constexpr uintptr_t SITE_FbiNeeded_call = 0x408DF3;	// the call FbiNeeded replaces
constexpr uintptr_t SITE_keepFbi_pointer = 0x408E8D;	// the operand that points at the global keepFbi replaces
constexpr uintptr_t SITE_ArmyNeeded_call = 0x408F03;	// the call ArmyNeeded replaces
constexpr uintptr_t SITE_keepArmy_pointer = 0x409001;	// the operand that points at the global keepArmy replaces
constexpr uintptr_t SITE_ViceNeeded_call = 0x409116;	// the call ViceNeeded replaces
constexpr uintptr_t SITE_CStreaming_RequestModel_loadState_operand = 0x40E32B;	// mov al, ms_aInfoForModel[..].m_loadState: the address in it
constexpr uintptr_t SITE_CPlayerInfo_Process_removeRemoteCar = 0x4BDD4E;	// bRemoveFromWorld set: what RemoteCarGoneStub replaces
constexpr uintptr_t SITE_RemoveAnimBlockRef_firstId_operand = 0x40496B;	// lea eax, [ecx + 7916]: the first animation block's streaming id
constexpr uintptr_t SITE_RemoveAnimBlock_blocks_operand = 0x40499B;	// add ebx, ms_aAnimBlocks
constexpr uintptr_t SITE_RemoveAnimBlock_anims_operand = 0x4049DA;	// add ecx, ms_aAnimations
constexpr uintptr_t SITE_RemoveAnimBlock_call_40D76F = 0x40D76F;	// the calls UnloadHook and UnloadHook2 replace, in CStreaming::RemoveModel
constexpr uintptr_t SITE_RemoveAnimBlock_call_40D87F = 0x40D87F;
constexpr uintptr_t SITE_RemoveLastAnimFile_call = 0x406AB5;	// the call UnloadLastHook replaces, in CCutsceneMgr::DeleteCutsceneData's body
constexpr uintptr_t FN_CAnimManager_AddAnimation = 0x4058B0;
constexpr uintptr_t FN_CAnimManager_BlendAnimation = 0x405640;
constexpr uintptr_t ADDR_CAnimManager_ms_numAnimBlocks = 0x94DDC4;
constexpr uintptr_t ADDR_ClumpOffset = 0x978798;	// where a clump keeps its animation data
constexpr uintptr_t SITE_CColStore_LoadCollision_firstId_operand = 0x62A662;	// lea eax, [ebx + 7885]: the first collision slot's streaming id
constexpr uintptr_t SITE_CStreaming_Update_LoadCollision_1 = 0x40F03A;	// CStreaming::Update's first call to LoadCollision
constexpr uintptr_t SITE_CStreaming_Update_LoadCollision_2 = 0x40F07C;	// CStreaming::Update's second call to LoadCollision
constexpr uintptr_t SITE_WeaveDistance_call_422D9E = 0x422D9E;	// the call WeaveDistance replaces
constexpr uintptr_t SITE_WeaveDistance_call_423271 = 0x423271;	// the call WeaveDistance replaces
constexpr uintptr_t SITE_RestartToDummy_call = 0x53D490;	// the call RestartToDummy replaces
constexpr uintptr_t SITE_OnScreenEither_call_426221 = 0x426221;	// the call OnScreenEither replaces
constexpr uintptr_t SITE_OnScreenEither_call_4262B5 = 0x4262B5;	// the call OnScreenEither replaces
constexpr uintptr_t SITE_ManCops_call = 0x426704;	// the call ManCops replaces
constexpr uintptr_t SITE_CloseHook_call = 0x42760F;	// the call CloseHook replaces
constexpr uintptr_t SITE_SpawnCollideHook_call = 0x428D1F;	// the call SpawnCollideHook replaces
constexpr uintptr_t SITE_GarageCarBack_call = 0x42DCA7;	// the call GarageCarBack replaces
constexpr uintptr_t SITE_GarageFixBike_call = 0x43127B;	// the call GarageFixBike replaces
constexpr uintptr_t SITE_closeCarLimit_pointer = 0x437ACA;	// the operand that points at the global closeCarLimit replaces
constexpr uintptr_t SITE_closePedLimit_pointer = 0x437AE7;	// the operand that points at the global closePedLimit replaces
constexpr uintptr_t SITE_PickupHook1_call = 0x441CCF;	// the call PickupHook1 replaces
constexpr uintptr_t SITE_RoadCarAdd_call = 0x443A42;	// the call RoadCarAdd replaces
constexpr uintptr_t SITE_FareZoneStub_call = 0x455F0C;	// the call FareZoneStub replaces
constexpr uintptr_t SITE_DeadStub_call = 0x460D40;	// the call DeadStub replaces
constexpr uintptr_t SITE_CGame_Process_UpdatePads_call = 0x4A4412;	// CGame::Process: call CPad::UpdatePads (its first call)
constexpr uintptr_t SITE_CGame_Process_Scripts_call = 0x4A4501;	// call to CTheScripts::Process in CGame::Process
constexpr uintptr_t IMM_HeliGlare_y = 0x5AF40B, IMM_HeliGlare_z = 0x5AF414;	// the 7.0f and 0.0f of the glare's offset in CHeli::PreRenderAlways
constexpr uintptr_t SITE_HelisDraw_call = 0x4CA250;	// call to CHeli::SpecialHeliPreRender in CRenderer::ConstructRenderList
constexpr uintptr_t SITE_CGame_Process_Helis_call = 0x4A451A;	// call to CHeli::UpdateHelis in CGame::Process
constexpr uintptr_t SITE_CGame_Process_SetPieces_call = 0x4A4538;	// a call in CGame::Process (the set pieces)
constexpr uintptr_t SITE_CGame_Process_CarGens_call = 0x4A459C;	// a call in CGame::Process (the car generators)
constexpr uintptr_t SITE_CGame_Process_Cranes_call = 0x4A45AA;	// call to CCranes::UpdateCranes in CGame::Process
constexpr uintptr_t SITE_CGame_Process_WorldProcess_call = 0x4A45C8;	// CGame::Process: call CWorld::Process
constexpr uintptr_t SITE_CGame_Process_RandomCars_call = 0x4A4651;	// call to CCarCtrl::GenerateRandomCars in CGame::Process
constexpr uintptr_t SITE_CGame_Process_RoadBlocks_call = 0x4A4656;	// a call in CGame::Process (the road blocks)
constexpr uintptr_t SITE_CGame_Process_RemoveDistantCars_call = 0x4A465B;	// call to CCarCtrl::RemoveDistantCars in CGame::Process (0x4A4410)+0x24B
constexpr uintptr_t SITE_ClearForRestartHook_call = 0x4A4803;	// the call ClearForRestartHook replaces
constexpr uintptr_t SITE_ShutDownWorldHook_call = 0x4A4A80;	// call to CWorld::ShutDown in CGame::ShutDown (0x4A49E0)+0xA0
constexpr uintptr_t SITE_EventHandler_Idle_call = 0x4A5BE0;	// the app's event handler: call Idle (0x4A5D80), a game frame
constexpr uintptr_t SITE_EventHandler_FrontendIdle_call = 0x4A5BF2;	// the app's event handler: call FrontendIdle
constexpr uintptr_t SITE_TimerBeat_call_4A5C6A = 0x4A5C6A;	// the call TimerBeat replaces
constexpr uintptr_t SITE_TimerBeat_call_4A5D87 = 0x4A5D87;	// the call TimerBeat replaces
constexpr uintptr_t SITE_Idle_GameProcess_call = 0x4A5DA0;	// Idle: call CGame::Process
constexpr uintptr_t SITE_NoMouse_call = 0x4AB6CA;	// the call NoMouse replaces
// CPad::UpdatePads: call CPad::UpdateMouse (0x4AD820), MouseFine's site (mouse.cpp; NoMouse's too, test only)
constexpr uintptr_t SITE_MouseFine_call = 0x4AB6CA;
constexpr uintptr_t ADDR_CPad_PCTempMouseControllerState_x = 0x7DD868;	// float x, y: what UpdateMouse made of the read (count * invert sign)
constexpr uintptr_t ADDR_CPad_NewMouseControllerState_x = 0x94D790;	// float x, y: copied from the temp at UpdateMouse's end
constexpr uintptr_t ADDR_MousePointerStateHelper = 0xA10A4C;	// bool invert x, bool invert y (UpdateMouse: only while the menu is shut)
constexpr uintptr_t ADDR_FrontEndMenuManager_m_bMenuActive = 0x869668;	// bool
constexpr uintptr_t SITE_MouseReadSmooth_call = 0x4AD86D;	// the call MouseReadSmooth replaces: CPad::UpdateMouse's call of _InputGetMouseState (0x5FF290)
constexpr uintptr_t SITE_ExitJustDownHook_call = 0x4BD730;	// the call ExitJustDownHook replaces (CPlayerInfo::Process, in a car)
constexpr uintptr_t SITE_ExitHeldHook_call = 0x4BD743;	// the call ExitHeldHook replaces (CPlayerInfo::Process)
// the 3200 (CEntryInfoNode pool size) pushed before CPools::Initialise (0x4C02A5) makes the pool
constexpr uintptr_t SITE_CPools_Initialise_entryInfoNodes_count = 0x4C02A6;
constexpr uintptr_t SITE_RemoveDetHook_call = 0x4D4385;	// the call RemoveDetHook replaces
constexpr uintptr_t SITE_AiStepEbp_call = 0x4D77C6;	// the instruction AiStepEbp replaces
constexpr uintptr_t SITE_SeekTargetStub_call = 0x4EB483;	// the instruction SeekTargetStub replaces
constexpr uintptr_t SITE_DriverPlayer_call = 0x4EC8B4;	// the call DriverPlayer replaces
constexpr uintptr_t SITE_SetDieHere_call = 0x505D38;	// the call SetDieHere replaces
constexpr uintptr_t SITE_PedDeleteRwObject_call = 0x50D8D0;	// the call PedDeleteRwObject replaces
constexpr uintptr_t SITE_GettingOutStub_call = 0x5181C0;	// the instruction GettingOutStub replaces
constexpr uintptr_t SITE_PointWantedStub_call = 0x51C49B;	// the instruction PointWantedStub replaces
constexpr uintptr_t SITE_VanDriverHook_call_51D0AB = 0x51D0AB;	// the call VanDriverHook replaces
constexpr uintptr_t SITE_VanDriverHook_call_51D146 = 0x51D146;	// the call VanDriverHook replaces
constexpr uintptr_t SITE_VanDriverHook_call_51E99E = 0x51E99E;	// the call VanDriverHook replaces
constexpr uintptr_t SITE_SolicitStub_call = 0x53123C;	// the instruction SolicitStub replaces
constexpr uintptr_t SITE_DriverDoorStatus_call = 0x53774E;	// the call DriverDoorStatus replaces
constexpr uintptr_t SITE_copsHere_pointer = 0x53BBC1;	// the operand that points at the global copsHere replaces
constexpr uintptr_t SITE_lawCarsHere_pointer = 0x53BBE9;	// the operand that points at the global lawCarsHere replaces
constexpr uintptr_t SITE_DummyRoomHook_call = 0x53D931;	// the call DummyRoomHook replaces
constexpr uintptr_t SITE_OnScreenEither_call_53DF04 = 0x53DF04;	// the call OnScreenEither replaces
constexpr uintptr_t SITE_MarkersHook_call = 0x55AB43;	// the call MarkersHook replaces
constexpr uintptr_t SITE_GunPad_call_57AB49 = 0x57AB49;	// the call GunPad replaces
constexpr uintptr_t SITE_FireSpray_call = 0x57AB51;	// the call FireSpray replaces
constexpr uintptr_t SITE_GunPad_call_57AB6A = 0x57AB6A;	// the call GunPad replaces
constexpr uintptr_t SITE_GunPad_call_57ABA6 = 0x57ABA6;	// the call GunPad replaces
constexpr uintptr_t SITE_SetMsgHook_call = 0x584634;	// the call SetMsgHook replaces
constexpr uintptr_t SITE_GunPad_call_5865B0 = 0x5865B0;	// the call GunPad replaces
constexpr uintptr_t SITE_GunPad_call_586675 = 0x586675;	// the call GunPad replaces
constexpr uintptr_t SITE_TankShot_call = 0x58667D;	// the call TankShot replaces
constexpr uintptr_t SITE_GunCar_call = 0x5868DC;	// the call GunCar replaces
constexpr uintptr_t SITE_GunCulprit_call = 0x5869AD;	// the call GunCulprit replaces
constexpr uintptr_t SITE_ActivateBombHook_call = 0x593C60;	// the call ActivateBombHook replaces
constexpr uintptr_t SITE_BlowUpPed_call = 0x5B7A08;	// the call BlowUpPed replaces
constexpr uintptr_t SITE_DetonatorStub_call = 0x431C3A;	// the call DetonatorStub replaces
constexpr uintptr_t SITE_ReportCrimeStub_call = 0x4D1973;	// the call ReportCrimeStub replaces
constexpr uintptr_t SITE_SteerZeroStub_call = 0x593FAA;	// the instruction SteerZeroStub replaces
constexpr uintptr_t SITE_HunterRocket_call = 0x5981D0;	// the call HunterRocket replaces
constexpr uintptr_t SITE_CarFireStub_call = 0x598C62;	// the instruction CarFireStub replaces
constexpr uintptr_t SITE_BoatGuns_call = 0x5A031E;	// the call BoatGuns replaces
constexpr uintptr_t SITE_DriveByBoat_call = 0x5A0332;	// the call DriveByBoat replaces
constexpr uintptr_t SITE_HeliCoors_call = 0x5ACC5E;	// the call HeliCoors replaces
constexpr uintptr_t SITE_RoundHook_call = 0x5C9114;	// the call RoundHook replaces
constexpr uintptr_t SITE_RoundVehHit_call = 0x5C9EFB;	// the call RoundVehHit replaces
constexpr uintptr_t SITE_Mp3ListStub_call = 0x5D61CA;	// the instruction Mp3ListStub replaces
constexpr uintptr_t SITE_HornStub_call = 0x5F05C0;	// the instruction HornStub replaces
constexpr uintptr_t SITE_AudioDoneHook_call = 0x5F97A1;	// the call AudioDoneHook replaces
constexpr uintptr_t SITE_ChangeStationHook_call = 0x5FB7D6;	// the call ChangeStationHook replaces
constexpr uintptr_t SITE_BikeLeanRider_call = 0x60FB7F;	// the instruction BikeLeanRiderStub replaces
constexpr uintptr_t SITE_BikeBrakeRider_call = 0x611A53;	// the instruction BikeBrakeRiderStub replaces
constexpr uintptr_t SITE_GuestLoadStub_call = 0x6004E7;	// WinMain after the idle event: cmp RsGlobal.quit, 0 (7 bytes), before the restart and load checks
constexpr uintptr_t SITE_VideoModeSafeHook_call = 0x601786;	// the call VideoModeSafeHook replaces, in the video mode change (0x601770): the engine is still up
constexpr uintptr_t SITE_VideoModeStartHook_call = 0x6017C6;	// the call VideoModeStartHook replaces: the engine started again in the new mode
constexpr uintptr_t SITE_VideoModeFailedHook_call = 0x601860;	// the call VideoModeFailedHook replaces: MessageBoxW, no video mode could be set
constexpr uintptr_t SITE_DriveByBike_call = 0x60E8D6;	// the call DriveByBike replaces
constexpr uintptr_t SITE_BikeLeanStub_call = 0x611D3D;	// the instruction BikeLeanStub replaces
constexpr uintptr_t SITE_ScanDangerHook_call = 0x6129F2;	// the call ScanDangerHook replaces
constexpr uintptr_t SITE_GenericSaveHook_call = 0x61D8FD;	// the call GenericSaveHook replaces

// the ones a naked stub names in its inline asm: enumerators (the assembler takes no constexpr variable)
enum : uintptr_t {
	FN_CPed_SetCarJack = 0x5188A0,
	ADDR_bCamLoaded = 0x6F7025,	// data, used by CCutsceneMgr::DeleteCutsceneData
	ADDR_CStreaming_Update_zoneFlag = 0x6F7758,	// data, used by CStreaming::Update
	ADDR_CTheScripts_ScriptParams_plusC = 0x7D7444,	// CTheScripts::ScriptParams+0xC, used by ProcessCommands400To499
	SITE_unnamed_401010_plusC2 = 0x4010D2,	// in 0x401010+0xC2 (an unnamed function)
	SITE_unnamed_401010_plusF0 = 0x401100,	// in 0x401010+0xF0 (an unnamed function)
	SITE_unnamed_405FC0_plus3E0 = 0x4063A0,	// in 0x405FC0+0x3E0 (an unnamed function a table points to)
	SITE_CEventList_RegisterEvent_resume = 0x48A25B,	// in CEventList::RegisterEvent
	SITE_CPhysical_ProcessCollisionSectorList_SimpleCar_plusF50 = 0x4B0230,	// in CPhysical::ProcessCollisionSectorList_SimpleCar (0x4AF2E0)+0xF50
	SITE_CPhysical_ProcessCollisionSectorList_plus27C0 = 0x4B3830,	// in CPhysical::ProcessCollisionSectorList (0x4B1070)+0x27C0
	SITE_CPed_SeekCar_plus9B9 = 0x4F5489,	// in CPed::SeekCar (0x4F4AD0)+0x9B9
	SITE_CPed_SetEvasiveDive_plus6F6 = 0x4F7116,	// in CPed::SetEvasiveDive (0x4F6A20)+0x6F6
	SITE_CPed_SetEvasiveDive_plus73F = 0x4F715F,	// in CPed::SetEvasiveDive (0x4F6A20)+0x73F
	SITE_CPlayerPed_SetNearbyPedsToInteractWithPlayer_plus2A5 = 0x531255,	// in CPlayerPed::SetNearbyPedsToInteractWithPlayer (0x530FB0)+0x2A5
	SITE_unnamed_593030_plus5C4F = 0x598C7F,	// in 0x593030+0x5C4F (the function in slot 8 of the vtable CAutomobile::CAutomobile stores)
	SITE_StartStreamedFile_noMp3 = 0x5D6102,	// in cSampleManager::StartStreamedFile: no MP3 to play, the first station instead
	SITE_unnamed_5F0500_plus140 = 0x5F0640,	// in 0x5F0500+0x140 (an unnamed function)
	ADDR_CTimer_m_snTimeInMilliseconds = 0x974B2C,
	ADDR_CWeather_InterpolationValue = 0x9787D8,
	ADDR_CCarCtrl_LastTimeLawEnforcerCreated = 0x9B6A88,
	ADDR_CStreaming_ms_disableStreaming = 0xA10B1E,	// SWITCH_STREAMING 0
	ADDR_CCutsceneMgr_ms_wasCutsceneSkipped = 0xA10B37,	// data, used by CCutsceneMgr::LoadCutsceneData
};

// the line-of-sight calls of the weapons: FireInstantHit one per branch (5), FireShotgun (the mouse camera's pellets,
// the others'), FireM16_1stPerson, FireInstantHitFromCar
constexpr uintptr_t SITES_CWeapon_ProcessLineOfSight_calls[] = {
	0x5D181C, 0x5D18BF, 0x5D1980, 0x5D1C83, 0x5D1E82, 0x5CDBEE, 0x5CDDA8, 0x5CC108,
	0x5CBB27 };

// the calls to CPad::GetPad in CVehicle::FlyingControl (0x5B54C0)
constexpr uintptr_t SITES_CVehicle_FlyingControl_GetPad_calls[] = {
	0x5B57E7, 0x5B5A7E, 0x5B5AA8, 0x5B5AD2, 0x5B5B1B, 0x5B5D9E, 0x5B5DB0, 0x5B616A,
	0x5B6190, 0x5B6A37, 0x5B6A49, 0x5B6E42, 0x5B6E6C, 0x5B6E98, 0x5B6EBE, 0x5B6EDB,
	0x5B6F24, 0x5B6F35, 0x5B6F5F, 0x5B6F85, 0x5B6FA2, 0x5B6FCC, 0x5B7015, 0x5B7041 };

// the calls in CPopulation::AddToPopulation that ManageVehC takes
constexpr uintptr_t SITES_CPopulation_AddToPopulation_calls[] = {
	0x53DC85, 0x53DC92, 0x53DC9E, 0x53DCAE, 0x53DCBA, 0x53DD62, 0x53DD6F, 0x53DD7B,
	0x53DD8B, 0x53DD97, 0x53DE31, 0x53DE3E, 0x53DE4A, 0x53DE5A, 0x53DE66 };

// the calls to CHeli::TestBulletCollision in CWeapon::FireInstantHit (3) and CWeapon::FireM16_1stPerson (1)
constexpr uintptr_t SITES_CHeli_TestBulletCollision_calls[] = {
	0x5D19FF, 0x5D1CBC, 0x5D1EB8, 0x5CC21C };

// the calls to CStreaming::RemoveModel in CStreaming::StreamVehiclesAndPeds (0x408C90) while the vice squad is required: the eight
// vice cops (97..104) in order, each made deletable before the cycle's pair is asked for again (0x409462..0x4094C2)
constexpr uintptr_t SITES_CStreaming_StreamVehiclesAndPeds_viceCopRemove[] = {
	0x409182, 0x4091E3, 0x409244, 0x4092A5, 0x409306, 0x409367, 0x4093C8, 0x409429 };

// the calls to CSprite2d::Draw2DPolygon in the unnamed function 0x4A212D (the menu background)
constexpr uintptr_t SITES_CSprite2d_Draw2DPolygon_calls[] = {
	0x4A2831, 0x4A292B, 0x4A2A34, 0x4A2DB9, 0x4A2EB3, 0x4A2FC2, 0x4A30D1 };

// the calls to CSprite2d::Draw (0x578710) in the unnamed function 0x4A212D (the menu background)
constexpr uintptr_t SITES_CSprite2d_Draw_calls[] = {
	0x4A272A, 0x4A2CB2 };


// the `jne` after `++m_allocPtr == m_size` in every pool's CPool::New
constexpr uintptr_t SITES_CPool_New_wrap_tests[] = {
	0x407F8F, 0x4080DF, 0x4171AF, 0x4878CF, 0x489C1F, 0x4C156F, 0x4E43DF, 0x50F00F, 0x5810EF, 0x5BB49F, 0x5F954F, 0x62AB6F };
constexpr uintptr_t FN_CCarCtrl_PickNextNodeToChaseCar = 0x4213A0;
constexpr uintptr_t SITE_ChaseZStub_call = 0x4213FF;	// the target z ChaseZStub writes
constexpr uintptr_t SITE_SpawnTestStub_call = 0x426DE2;	// the flag write SpawnTestStub replaces
constexpr uintptr_t SITE_SoundAtHook_call = 0x454F19;	// the call SoundAtHook replaces
constexpr uintptr_t SITE_modelFile_open = 0x48DB7B;	// call to RwStreamOpen in CFileLoader::LoadLevel (a MODELFILE line)
constexpr uintptr_t SITE_clumpFile_open = 0x48D72B;	// call to RwStreamOpen in CFileLoader::LoadClumpFile (a HIERFILE line)
constexpr uintptr_t SITE_markerFile_open = 0x48D7DA;	// call to RwStreamOpen in CFileLoader::LoadAtomicFile2Return (the marker models)
constexpr uintptr_t SITE_DetonatorPrice = 0x431C82;	// CGarages' bomb shop, past the host's detonator: the price
constexpr uintptr_t ADDR_CTimer_ms_fTimeScale = 0x97F264;
constexpr uintptr_t SITE_AdrOffEcx_call = 0x531CDC;	// in CPlayerPed::ClearAdrenaline (0x531CC0)
constexpr uintptr_t SITE_AdrOffEbp_call = 0x537096;	// in CPlayerPed::SetRealMoveAnim (0x536620)
constexpr uintptr_t SITE_AdrOnEbp_call = 0x5370D5;
constexpr uintptr_t SITE_AdrOffEbx_call = 0x53821E;	// in CPlayerPed::SetInitialState (0x5381F0)
