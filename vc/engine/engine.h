// Written by tools/asi-headers.py from plugin-sdk (zlib licence, https://github.com/DK22Pac/plugin-sdk; altered: only what the
// shared co-op files use, their names beside plugin-sdk's) and vc/engine/engine.tsv (our own rows, checked against the exe).
// Do not edit. Laid out and addressed as the original gta-vc.exe.
//
// This is an altered version of plugin-sdk's game headers. plugin-sdk's licence:
// Copyright (c) 2013-2014 Dmitry K. <>
// Copyright (c) 2013-2014 fastman92 <>
// Copyright (c) 2014 LINK/2012 <dma_2012@hotmail.com>
//
// This software is provided 'as-is', without any express or implied
// warranty. In no event will the authors be held liable for any damages
// arising from the use of this software.
//
// Permission is granted to anyone to use this software for any purpose,
// including commercial applications, and to alter it and redistribute it
// freely, subject to the following restrictions:
//
//    1. The origin of this software must not be misrepresented; you must not
//    claim that you wrote the original software. If you use this software
//    in a product, an acknowledgment in the product documentation would be
//    appreciated but is not required.
//
//    2. Altered source versions must be plainly marked as such, and must not be
//    misrepresented as being the original software.
//
//    3. This notice may not be removed or altered from any source
//    distribution.
#pragma once
#include "base.h"

struct AnimAssocDefinition;
struct AnimAssocDesc;
struct AnimBlendFrameData;
struct C3dMarker;
struct C3dMarkers;
struct CAccident;
struct CAnimBlendAssocGroup;
struct CAnimBlendAssociation;
struct CAnimBlendHierarchy;
struct CAnimBlendSequence;
struct CAnimBlock;
struct CAnimManager;
struct CAutoPilot;
struct CAutomobile;
struct CBaseModelInfo;
struct CBike;
struct CBoat;
struct CBox;
struct CBuilding;
struct CBulletTraces;
struct CCam;
struct CCamera;
struct CCarAI;
struct CCarCtrl;
struct CCarGenerator;
struct CCivilianPed;
struct CClock;
struct CClumpModelInfo;
struct CColModel;
struct CColPoint;
struct CColSphere;
struct CCollision;
struct CControllerState;
struct CCopPed;
struct CCoronas;
struct CCrane;
struct CCranes;
struct CCredits;
struct CCrimeBeingQd;
struct CCutsceneMgr;
struct CCutsceneObject;
struct CDamageManager;
struct CDarkel;
struct CDirectory;
struct CDoor;
struct CDraw;
struct CDummy;
struct CDummyPed;
struct CEmergencyPed;
struct CEntity;
struct CEntryInfoList;
struct CEntryInfoNode;
struct CEventList;
struct CExplosion;
struct CFileMgr;
struct CFire;
struct CFireManager;
struct CFont;
struct CGame;
struct CGameLogic;
struct CGarage;
struct CGarages;
struct CGeneral;
struct CGlass;
struct CHeli;
struct CHud;
struct CKeyboardState;
struct CMatrix;
struct CMenuManager;
struct CMessages;
struct CMissionCleanup;
struct CModelInfo;
struct CMouseControllerState;
struct CObject;
struct COnscreenCounterEntry;
struct COnscreenTimer;
struct COnscreenTimerEntry;
struct CPad;
struct CPager;
struct CParticle;
struct CParticleObject;
struct CPathFind;
struct CPathNode;
struct CPed;
struct CPedIK;
struct CPedModelInfo;
struct CPedStats;
struct CPedType;
struct CPhone;
struct CPhoneInfo;
struct CPhysical;
struct CPickup;
struct CPickups;
struct CPlaceable;
struct CPlayerInfo;
struct CPlayerPed;
struct CPointLights;
struct CPools;
struct CPopulation;
struct CProjectile;
struct CProjectileInfo;
struct CPtrList;
struct CPtrNode;
struct CRadar;
struct CReference;
struct CReferences;
struct CRemote;
struct CRenderer;
struct CRestart;
struct CRopes;
struct CRubbish;
struct CRunningScript;
struct CScrollBar;
struct CShadows;
struct CShotInfo;
struct CSpecialFX;
struct CSphere;
struct CSprite2d;
struct CStats;
struct CStinger;
struct CStoredCollPoly;
struct CStreaming;
struct CStreamingInfo;
struct CText;
struct CTheCarGenerators;
struct CTheScripts;
struct CTheZones;
struct CTimeCycle;
struct CTimer;
struct CTrafficLights;
struct CTreadable;
struct CTxdStore;
struct CUserDisplay;
struct CVehicle;
struct CVehicleModelInfo;
struct CVisibilityPlugins;
struct CWanted;
struct CWaterCannon;
struct CWaterCannons;
struct CWaterLevel;
struct CWeapon;
struct CWeaponInfo;
struct CWeather;
struct CWorld;
struct CZone;
struct C_PcSave;
struct CoopScriptState;
struct GlobalScene;
struct RpAtomic;
struct RpClump;
struct RpHAnimHierarchy;
struct RpHAnimStdInterpFrame;
struct RsGlobalType;
struct RtQuat;
struct RwCamera;
struct RwFrame;
struct RwObject;
struct TxdDef;
struct cAudioCollision;
struct cAudioCollisionManager;
struct cAudioManager;
struct cAudioScriptObject;
struct cDMAudio;
struct cMusicManager;
struct intro_script_rectangle;
struct intro_text_line;
struct sRadarTrace;
struct script_sphere_struct;
struct tAudioEntity;
struct tBigMessage;
struct tBuildingSwap;
struct tHandlingData;
struct tMessage;
struct tSound;
struct tUsedObject;

enum { ASSOC_RUNNING = 1, ASSOC_REPEAT = 2, ASSOC_DELETEFADEDOUT = 4, ASSOC_FADEOUTWHENDONE = 8, ASSOC_PARTIAL = 16, ASSOC_MOVEMENT = 32, ASSOC_BLOCK = 2048, ASSOC_FRONTAL = 4096 };
enum { NUM_CHANNELS_GENERIC = 27 };
enum { KILLFRENZY_ONGOING = 1, KILLFRENZY_PASSED = 2 };
enum { TOTAL_COLLECTCARS_GARAGES = 4 };
enum { COUNTER_DISPLAY_NUMBER = 0 };
enum { PATH_CAR = 0, PATH_PED = 1 };
enum { ARGUMENT_GLOBALVAR = 2, ARGUMENT_LOCALVAR = 3 };
enum { NUM_LOCAL_VARS = 16 };
enum { SIZE_MISSION_SCRIPT = 35000, SIZE_MAIN_SCRIPT = 225512 };
enum { MAX_NUM_INTRO_RECTANGLES = 16, MAX_NUM_SCRIPT_SPHERES = 16, MAX_NUM_SCRIPT_SRPITES = 16, MAX_NUM_INVISIBILITY_SETTINGS = 20, MAX_NUM_BUILDING_SWAPS = 25, MAX_NUM_INTRO_TEXT_LINES = 48 };
enum { SCRIPT_TEXT_MAX_LENGTH = 100 };
enum { COMMAND_GOTO_IF_FALSE = 77, COMMAND_TERMINATE_THIS_SCRIPT = 78, COMMAND_CREATE_PLAYER = 83, COMMAND_IS_PLAYER_IN_AREA_2D = 86, COMMAND_IS_PLAYER_IN_AREA_3D = 87, COMMAND_IS_CAR_IN_AREA_2D = 176, COMMAND_IS_CAR_IN_AREA_3D = 177, COMMAND_MISSION_HAS_FINISHED = 216, COMMAND_STORE_CAR_PLAYER_IS_IN = 218, COMMAND_IS_PLAYER_IN_CAR = 220, COMMAND_IS_PLAYER_IN_MODEL = 222, COMMAND_IS_PLAYER_IN_ANY_CAR = 224, COMMAND_LOCATE_STOPPED_PLAYER_ON_FOOT_2D = 231, COMMAND_LOCATE_PLAYER_ANY_MEANS_CHAR_2D = 233, COMMAND_LOCATE_PLAYER_IN_CAR_CHAR_2D = 235, COMMAND_LOCATE_PLAYER_IN_CAR_3D = 247, COMMAND_LOCATE_STOPPED_PLAYER_ON_FOOT_3D = 249, COMMAND_LOCATE_PLAYER_ANY_MEANS_CHAR_3D = 251, COMMAND_LOCATE_PLAYER_IN_CAR_CHAR_3D = 253, COMMAND_IS_CAR_STOPPED_IN_AREA_2D = 427, COMMAND_IS_CAR_STOPPED_IN_AREA_3D = 428, COMMAND_LOCATE_CAR_2D = 429, COMMAND_LOCATE_STOPPED_CAR_2D = 430, COMMAND_LOCATE_CAR_3D = 431, COMMAND_LOCATE_STOPPED_CAR_3D = 432, COMMAND_STORE_CAR_PLAYER_IS_IN_NO_SAVE = 961, COMMAND_PRINT_HELP_FOREVER = 1298, COMMAND_SET_CHAR_OBJ_BUY_ICE_CREAM = 1408 };
enum { FADE_0 = 0, FADE_OUT = 0, FADE_IN = 1, FADE_2 = 2 };
enum { MOTION_BLUR_NONE = 0, MOTION_BLUR_SECURITY_CAM = 3, MOTION_BLUR_CUT_SCENE = 4, MOTION_BLUR_INTRO = 5, MOTION_BLUR_INTRO2 = 6, MOTION_BLUR_INTRO3 = 8, MOTION_BLUR_INTRO4 = 9 };
enum { JUMP_CUT = 2 };
enum { CAMCONTROL_SCRIPT = 1 };
enum { PLAYERCONTROL_ENABLED = 0, PLAYERCONTROL_GARAGE = 4, PLAYERCONTROL_UNK8 = 8, PLAYERCONTROL_UNK10 = 16, PLAYERCONTROL_PLAYERINFO = 32, PLAYERCONTROL_CUTSCENE = 128 };
enum { RADAR_TRACE_RED = 0 };
enum { STREAM_OFFSET_TXD = 6500, MAX_CDIMAGES = 8 };
enum { MI_PLAYER = 0, MI_COP = 1, MI_SWAT = 2, MI_FBI = 3, MI_ARMY = 4, MI_MEDIC = 5, MI_FIREMAN = 6, MI_MALE01 = 7, MI_SPECIAL01 = 109, MI_SPECIAL21 = 129, MI_FIRETRUCK = 137, MI_FBICAR = 147, MI_TAXI = 150, MI_MRWHOOP = 153, MI_HUNTER = 155, MI_POLICE = 156, MI_ENFORCER = 157, MI_PREDATOR = 160, MI_RHINO = 162, MI_BARRACKS = 163, MI_CHOPPER = 165, MI_CABBIE = 168, MI_STALLION = 169, MI_SEASPAR = 177, MI_PIZZABOY = 178, MI_AIRTRAIN = 180, MI_DEADDODO = 181, MI_REEFER = 183, MI_ZEBRA = 188, MI_PCJ600 = 191, MI_RCBARON = 194, MI_RCRAIDER = 195, MI_KAUFMAN = 216, MI_RCGOBLIN = 231, MI_VICECHEE = 236, MI_MOBILE = 258, MI_GRENADE = 270, MI_TEARGAS = 271, MI_MOLOTOV = 272, MI_MISSILE = 273, MI_UZI = 282 };
enum { GAME_OBJECT = 1, MISSION_OBJECT = 2, TEMP_OBJECT = 3, CONTROLLED_SUB_OBJECT = 5 };
enum { RANDOM_CHAR = 1, MISSION_CHAR = 2 };
enum { STAT_ONE_HIT_KNOCKDOWN = 32 };
enum { PED_FLAG_PLAYER1 = 1 };
enum { FONT_STANDARD = 1 };
enum { MARKERTYPE_ARROW = 1, MARKERTYPE_CYLINDER = 4 };
enum { WEATHER_SUNNY = 0, WEATHER_FOGGY = 3 };
enum { HANDLING_IS_HELI = 131072 };
enum { HELI_RANDOM0 = 0, HELI_RANDOM1 = 1, NUM_HELIS = 4 };
enum { RANDOM_VEHICLE = 1, MISSION_VEHICLE = 2, PARKED_VEHICLE = 3 };
enum { WEAPONFLAG_RELOAD = 32768 };
enum { WEAPONSLOT_SUBMACHINEGUN = 5, TOTAL_WEAPON_SLOTS = 10 };
enum AnimationId : int { ANIM_MAN_WALK_CIVI = 0, ANIM_STD_WALK = 0, ANIM_MAN_RUN_CIVI = 1, ANIM_STD_RUN = 1, ANIM_MAN_SPRINT_PANIC = 2, ANIM_STD_RUNFAST = 2, ANIM_MAN_IDLE_STANCE = 3, ANIM_STD_IDLE = 3, ANIM_MAN_IDLE_TIRED = 9, ANIM_STD_IDLE_TIRED = 9, ANIM_MAN_KO_SHOT_FRONT = 13, ANIM_STD_KO_FRONT = 13, ANIM_MAN_KO_SKID_FRONT = 25, ANIM_STD_HIGHIMPACT_FRONT = 25, ANIM_MAN_KO_SPIN_L = 28, ANIM_STD_HIGHIMPACT_RIGHT = 28, ANIM_MAN_SHOT_PARTIAL = 29, ANIM_STD_HITBYGUN_FRONT = 29, ANIM_MAN_FLOOR_HIT = 37, ANIM_STD_HIT_FLOOR = 37, ANIM_MAN_FLOOR_HIT_F = 43, ANIM_STD_HIT_FLOOR_FRONT = 43, ANIM_MAN_FIGHTIDLE = 45, ANIM_STD_FIGHT_IDLE = 45, ANIM_MAN_FIGHTPPUNCH = 56, ANIM_STD_PARTIAL_PUNCH = 56, ANIM_MAN_CAR_ALIGN_LHS = 74, ANIM_STD_CAR_ALIGN_DOOR_LHS = 74, ANIM_MAN_CAR_LSHUFFLE_RHS = 101, ANIM_STD_CAR_SHUFFLE_LO_RHS = 101, ANIM_MAN_CAR_SIT = 102, ANIM_STD_CAR_SIT = 102, ANIM_MAN_CAR_LSIT = 103, ANIM_STD_CAR_SIT_LO = 103, ANIM_MAN_CAR_SITP = 104, ANIM_STD_CAR_SIT_P = 104, ANIM_MAN_CAR_SITPLO = 105, ANIM_STD_CAR_SIT_P_LO = 105, ANIM_MAN_DRIVE_L = 106, ANIM_STD_CAR_DRIVE_LEFT = 106, ANIM_MAN_DRIVE_R = 107, ANIM_STD_CAR_DRIVE_RIGHT = 107, ANIM_MAN_DRIVEBY_L = 110, ANIM_STD_CAR_DRIVEBY_LEFT = 110, ANIM_MAN_DRIVEBY_R = 111, ANIM_STD_CAR_DRIVEBY_RIGHT = 111, ANIM_MAN_CAR_LB = 114, ANIM_STD_CAR_LOOKBEHIND = 114, ANIM_MAN_DRIVE_BOAT = 115, ANIM_STD_BOAT_DRIVE = 115, ANIM_MAN_BIKE_PICKUPR = 119, ANIM_STD_BIKE_PICKUP_LHS = 119, ANIM_MAN_BIKE_PICKUPL = 120, ANIM_STD_BIKE_PICKUP_RHS = 120, ANIM_MAN_BIKE_PULLUPR = 121, ANIM_STD_BIKE_PULLUP_LHS = 121, ANIM_MAN_BIKE_PULLUPL = 122, ANIM_STD_BIKE_PULLUP_RHS = 122, ANIM_MAN_FALL_FALL = 144, ANIM_STD_FALL = 144, ANIM_MAN_FALL_COLLAPSE = 147, ANIM_STD_FALL_COLLAPSE = 147, ANIM_MAN_HIT_WALL = 42, ANIM_STD_HIT_WALL = 42, ANIM_MAN_XPRESSSCRATCH = 152, ANIM_STD_XPRESS_SCRATCH = 152, ANIM_MAN_ROADCROSS = 153, ANIM_STD_ROADCROSS = 153, ANIM_MAN_TURN_180 = 154, ANIM_STD_TURN_180 = 154, ANIM_MAN_ARRESTGUN = 155, ANIM_STD_ARREST = 155, ANIM_MAN_DROWN = 156, ANIM_STD_DROWN = 156, ANIM_MAN_PHONE_IN = 164, ANIM_STD_PHONE_IN = 164, ANIM_MAN_PHONE_OUT = 165, ANIM_STD_PHONE_OUT = 165, ANIM_MAN_PHONE_TALK = 166, ANIM_STD_PHONE_TALK = 166, ANIM_MAN_ABSEIL = 172, ANIM_STD_ABSEIL = 172, ANIM_STD_NUM = 173, ANIM_STD_VAN_OPEN_DOOR_REAR_LHS = 174, ANIM_STD_VAN_GET_OUT_REAR_RHS = 181, ANIM_BIKE_RIDE = 187, ANIM_BIKE_JUMPON_LHS = 194, ANIM_BIKE_JUMPON_RHS = 195, ANIM_BIKE_DRIVEBY_LHS = 201, ANIM_BIKE_DRIVEBY_RHS = 202, ANIM_BIKE_DRIVEBY_FORWARD = 203, ANIM_BIKE_RIDE_P = 204, ANIM_MELEE_ATTACK = 205, ANIM_WEAPON_FIRE = 205, ANIM_WEAPON_RELOAD = 207, ANIM_MELEE_ATTACK_FINISH = 209 };
enum AssocGroupId : int { ANIM_GROUP_MAN = 0, ASSOCGRP_STD = 0, ANIM_GROUP_RIFLE = 19, ASSOCGRP_RIFLE = 19, ANIM_GROUP_M60 = 20, ASSOCGRP_M60 = 20, ANIM_GROUP_MEDIC = 24, ASSOCGRP_MEDIC = 24, ANIM_GROUP_SUNBATHE = 25, ASSOCGRP_SUNBATHE = 25, ANIM_GROUP_RIOT = 27, ASSOCGRP_RIOT = 27, ANIM_GROUP_STRIP = 28, ASSOCGRP_STRIP = 28, ANIM_GROUP_LANCE = 29, ASSOCGRP_LANCE = 29, ANIM_GROUP_PLAYER = 30, ASSOCGRP_PLAYER = 30, ANIM_GROUP_PLAYERROCKET = 31, ASSOCGRP_PLAYERROCKET = 31, NUM_ANIM_ASSOC_GROUPS = 61 };
enum AudioEntityHandle : int { AEHANDLE_NONE = -5 };
enum CollisionDamageEffect : int { DAMAGE_EFFECT_SMASH_COMPLETELY = 20 };
enum Config : int { NUM_WATERCANNONS = 3, NUM3DMARKERS = 32, NUM_GARAGES = 32, NUM_PROJECTILES = 32, NUM_FIRES = 40, NUMPHONES = 50, NUMRADARBLIPS = 75, NUM_CARGENS = 185, NUM_AUDIOENTITIES = 250, NUMPICKUPS = 336, MODELINFOSIZE = 6500 };
enum EmergencyPedState : int { EMERGENCY_PED_READY = 0 };
enum FightMoveHitLevel : int { HITLEVEL_MEDIUM = 3, HITLEVEL_HIGH = 4 };
enum ModelInfoType : int { MODEL_INFO_SIMPLE = 1, MITYPE_SIMPLE = 1, MODEL_INFO_VEHICLE = 6, MITYPE_VEHICLE = 6, MODEL_INFO_PED = 7, MITYPE_PED = 7 };
enum PedNode : int { PED_MID = 1, PED_HEAD = 2, PED_UPPERARMR = 4, PED_HANDR = 6, PED_UPPERLEGL = 7, PED_UPPERLEGR = 8, PED_NODE_MAX = 18 };
enum PedState : unsigned int { PEDSTATE_NONE = 0, PED_NONE = 0, PEDSTATE_IDLE = 1, PED_IDLE = 1, PEDSTATE_WANDER_PATH = 5, PED_WANDER_PATH = 5, PEDSTATE_SEEK_POSITION = 6, PED_SEEK_POS = 6, PEDSTATE_SEEK_ENTITY = 7, PED_SEEK_ENTITY = 7, PEDSTATE_FLEE_POSITION = 8, PED_FLEE_POS = 8, PEDSTATE_FLEE_ENTITY = 9, PED_FLEE_ENTITY = 9, PEDSTATE_FOLLOW_PATH = 11, PED_FOLLOW_PATH = 11, PEDSTATE_SNIPER_MODE = 12, PED_SNIPER_MODE = 12, PEDSTATE_ATTACK = 16, PED_ATTACK = 16, PEDSTATE_FIGHT = 17, PED_FIGHT = 17, PEDSTATE_CHAT = 20, PED_CHAT = 20, PEDSTATE_AIMGUN = 22, PED_AIM_GUN = 22, PEDSTATE_SEEK_CAR = 24, PED_SEEK_CAR = 24, PEDSTATE_INVESTIGATE = 30, PED_INVESTIGATE = 30, PEDSTATE_FALL = 42, PED_FALL = 42, PED_ARREST_PLAYER = 49, PEDSTATE_DRIVING = 50, PED_DRIVING = 50, PED_OPEN_DOOR = 53, PEDSTATE_DIE = 54, PED_DIE = 54, PEDSTATE_DEAD = 55, PED_DEAD = 55, PEDSTATE_CAR_JACK = 56, PED_CARJACK = 56, PED_DRAG_FROM_CAR = 57, PEDSTATE_ENTER_CAR = 58, PED_ENTER_CAR = 58, PED_STEAL_CAR = 59, PEDSTATE_EXIT_CAR = 60, PED_EXIT_CAR = 60, PED_ARRESTED = 62 };
enum PhoneState : int { PHONE_STATE_9 = 9 };
enum RwOpCombineType : int { rwCOMBINEPRECONCAT = 1, rwCOMBINEPOSTCONCAT = 2 };
enum StreamFlags : int { STREAMFLAGS_DONT_REMOVE = 1, GAME_REQUIRED = 2, STREAMFLAGS_SCRIPTOWNED = 2, MISSION_REQUIRED = 4, STREAMFLAGS_DEPENDENCY = 4, KEEP_IN_MEMORY = 8, STREAMFLAGS_PRIORITY = 8, PRIORITY_REQUEST = 16, STREAMFLAGS_NOFADE = 16 };
enum StreamLoadState : int { STREAMSTATE_LOADED = 1 };
enum eAreaName : int { AREA_MAIN_MAP = 0, AREA_MANSION = 2, AREA_BANK = 3, AREA_MALL = 4, AREA_POLICE_STATION = 12, AREA_EVERYWHERE = 13, AREA_MALIBU_CLUB = 17, AREA_PRINT_WORKS = 18 };
enum eAudioType : int { AUDIOTYPE_PHYSICAL = 0 };
enum eBlipDisplay : unsigned short { BLIP_DISPLAY_NEITHER = 0, BLIP_DISPLAY_BLIP_ONLY = 2, BLIP_DISPLAY_BOTH = 3 };
enum eBlipType : unsigned int { BLIP_NONE = 0, BLIP_CAR = 1, BLIP_CHAR = 2, BLIP_OBJECT = 3, BLIP_COORD = 4 };
enum eBoatPositions : int { BOAT_POS_FRONTSEAT = 0 };
enum eBombType : int { BOMB_DETONATED = 0, CARBOMB_NONE = 0, CARBOMB_TIMED = 1, CARBOMB_ONIGNITION = 2, BOMB_READY = 3, CARBOMB_REMOTE = 3, CARBOMB_TIMEDACTIVE = 4 };
enum eCarDrivingStyle : char { DRIVINGSTYLE_STOP_FOR_CARS = 0, DRIVINGSTYLE_AVOID_CARS = 2 };
enum eCarLock : int { CARLOCK_UNLOCKED = 1, CARLOCK_LOCKED = 2 };
enum eCarMission : char { MISSION_NONE = 0, MISSION_CRUISE = 1, MISSION_RAMPLAYER_FARAWAY = 2, MISSION_BLOCKPLAYER_HANDBRAKESTOP = 6, MISSION_GOTOCOORDS = 8, MISSION_GOTOCOORDS_STRAIGHT = 9, MISSION_GOTOCOORDS_ACCURATE = 12 };
enum eCarNodes : int { CAR_BUMP_FRONT = 7, CAR_BUMP_REAR = 8, CAR_WING_RF = 9, CAR_WING_RR = 10, CAR_DOOR_RF = 11, CAR_DOOR_RR = 12, CAR_WING_LF = 13, CAR_WING_LR = 14, CAR_DOOR_LF = 15, CAR_DOOR_LR = 16, CAR_BONNET = 17, CAR_BOOT = 18, CAR_WINDSCREEN = 19 };
enum eCarPositions : int { CAR_POS_FRONTSEAT = 2, CAR_POS_BACKSEAT = 3 };
enum eCarTempAction : char { TEMPACT_NONE = 0 };
enum eCopType : unsigned int { COP_TYPE_COP = 0, COP_STREET = 0, COP_TYPE_FBI = 1, COP_FBI = 1, COP_TYPE_SWAT1 = 2, COP_SWAT = 2, COP_TYPE_ARMY = 4, COP_ARMY = 4 };
enum eCrimeType : int { CRIME_NONE = 0, NUM_CRIME_TYPES = 20 };
enum eDoorStatus : int { DOOR_STATUS_SWINGING = 2, DOOR_STATUS_MISSING = 3 };
enum eDoors : int { BONNET = 0, DOOR_BONNET = 0, BOOT = 1, DOOR_BOOT = 1, DOOR_FRONT_LEFT = 2, DOOR_FRONT_RIGHT = 3, DOOR_REAR_LEFT = 4, DOOR_REAR_RIGHT = 5 };
enum eEntityStatus : int { STATUS_PLAYER = 0, STATUS_SIMPLE = 2, STATUS_PHYSICS = 3, STATUS_ABANDONED = 4, STATUS_WRECKED = 5, STATUS_PLAYER_REMOTE = 10, STATUS_PLAYER_DISABLED = 11 };
enum eEntityType : int { ENTITY_TYPE_BUILDING = 1, ENTITY_TYPE_VEHICLE = 2, ENTITY_TYPE_PED = 3, ENTITY_TYPE_OBJECT = 4, ENTITY_TYPE_DUMMY = 5 };
enum eEventEntity : int { EVENT_ENTITY_PED = 1 };
enum eEventType : int { EVENT_ASSAULT = 1, EVENT_ASSAULT_POLICE = 3, EVENT_STEAL_CAR = 8, EVENT_HIT_AND_RUN = 9, EVENT_HIT_AND_RUN_COP = 10, EVENT_SHOOT_PED = 11, EVENT_SHOOT_COP = 12, EVENT_EXPLOSION = 13 };
enum eExplosionType : int { EXPLOSION_GRENADE = 0, EXPLOSION_MOLOTOV = 1, EXPLOSION_ROCKET = 2, EXPLOSION_CAR = 3, EXPLOSION_HELI_BOMB = 11 };
enum eGameState : int { GS_PLAYING_GAME = 9 };
enum eGarageState : int { GS_FULLYCLOSED = 0, GS_OPENED = 1, GS_CLOSING = 2, GS_OPENING = 3, GS_OPENEDCONTAINSCAR = 4 };
enum eGarageType : int { GARAGE_NONE = 0, GARAGE_BOMBSHOP1 = 2, GARAGE_BOMBSHOP2 = 3, GARAGE_BOMBSHOP3 = 4, GARAGE_RESPRAY = 5, GARAGE_CRUSHER = 13, GARAGE_MISSION_KEEPCAR_REMAINCLOSED = 21 };
enum eLevelName : int { LEVEL_GENERIC = 0, NUM_LEVELS = 3 };
enum eLightStatus : int { LIGHT_STATUS_BROKEN = 1 };
enum eLights : int { LIGHT_FRONT_LEFT = 0, VEHLIGHT_FRONT_LEFT = 0 };
enum eMenuScreen : int { MENUPAGE_NEW_GAME_RELOAD = 7, MENUPAGE_CHOOSE_LOAD_SLOT = 8, MENUPAGE_LOAD_SLOT_CONFIRM = 10, MENUPAGE_LOADING_IN_PROGRESS = 12, MENUPAGE_PAUSE_MENU = 32 };
enum eMoveState : int { PEDMOVE_NONE = 0, PEDMOVE_STILL = 1, PEDMOVE_WALK = 2, PEDMOVE_JOG = 3, PEDMOVE_RUN = 4, PEDMOVE_SPRINT = 5 };
enum eMusicMode : int { MUSICMODE_FRONTEND = 0, MUSICMODE_GAME = 1, MUSICMODE_CUTSCENE = 2 };
enum eObjective : int { OBJECTIVE_NO_OBJ = 0, OBJECTIVE_NONE = 0, OBJECTIVE_WAIT_ON_FOOT = 1, OBJECTIVE_WAIT_ON_FOOT_FOR_COP = 2, OBJECTIVE_KILL_CHAR_ON_FOOT = 8, OBJECTIVE_KILL_CHAR_ANY_MEANS = 9, OBJECTIVE_FLEE_CHAR_ON_FOOT_TILL_SAFE = 10, OBJECTIVE_FLEE_CHAR_ON_FOOT_ALWAYS = 11, OBJECTIVE_GOTO_CHAR_ON_FOOT = 12, OBJECTIVE_GOTO_CHAR_ON_FOOT_WALKING = 13, OBJECTIVE_HASSLE_CHAR = 14, OBJECTIVE_FOLLOW_CHAR_IN_FORMATION = 15, OBJECTIVE_LEAVE_CAR = 16, OBJECTIVE_ENTER_CAR_AS_PASSENGER = 17, OBJECTIVE_ENTER_CAR_AS_DRIVER = 18, OBJECTIVE_DESTROY_CAR = 22, OBJECTIVE_GOTO_AREA_ON_FOOT = 24, OBJECTIVE_GUARD_ATTACK = 28, OBJECTIVE_SET_LEADER = 29, OBJECTIVE_SOLICIT_VEHICLE = 31, OBJECTIVE_BUY_ICECREAM = 34, OBJECTIVE_BUY_ICE_CREAM = 34, OBJECTIVE_MUG_CHAR = 37, OBJECTIVE_LV_CAR_DIE = 38, OBJECTIVE_LEAVE_CAR_AND_DIE = 38, OBJECTIVE_GOTO_SEAT = 39, OBJECTIVE_GOTO_SEAT_ON_FOOT = 39, OBJECTIVE_GOTO_ATM = 40, OBJECTIVE_GOTO_ATM_ON_FOOT = 40, OBJECTIVE_FLEE_CAR = 41, OBJECTIVE_GOTO_BUS_STOP = 43, OBJECTIVE_GOTO_BUS_STOP_ON_FOOT = 43, OBJECTIVE_GOTO_PIZZA = 44, OBJECTIVE_GOTO_PIZZA_ON_FOOT = 44, OBJECTIVE_GOTO_SHELTER = 45, OBJECTIVE_GOTO_SHELTER_ON_FOOT = 45, OBJECTIVE_AIM_GUN_AT = 46, OBJECTIVE_KILL_CHAR_ON_BOAT = 50, OBJECTIVE_SOLICIT_PED = 51, OBJECTIVE_SOLICIT_FOOT = 51, OBJECTIVE_GOTO_ICE_CREAM_VAN_FOOT = 53, OBJECTIVE_GOTO_ICE_CREAM_VAN_ON_FOOT = 53 };
enum ePanelStatus : int { PANEL_STATUS_SMASHED1 = 1, PANEL_STATUS_SMASHED2 = 2 };
enum ePanels : int { WING_FRONT_RIGHT = 1, VEHPANEL_FRONT_RIGHT = 1, BUMP_FRONT = 5, VEHBUMPER_FRONT = 5 };
enum eParticleObjectState : int { POBJECTSTATE_FREE = 3 };
enum eParticleObjectType : int { POBJECT_WALL_STEAM_SLOWMOTION = 3, POBJECT_DARK_SMOKE = 4, POBJECT_FIRE_HYDRANT = 5, POBJECT_SMALL_FIRE = 9, POBJECT_BIG_FIRE = 10, POBJECT_DRY_ICE = 11, POBJECT_DRY_ICE_SLOWMOTION = 12, POBJECT_SMOKE_TRAIL = 16, POBJECT_CATALINAS_SHOTGUNFLASH = 21 };
enum ePedPieceTypes : int { PEDPIECE_TORSO = 0, PEDPIECE_HEAD = 6 };
enum ePedStats : int {  };
enum ePedType : int { PEDTYPE_PLAYER2 = 1, PEDTYPE_CIVMALE = 4, PEDTYPE_CIVFEMALE = 5, PEDTYPE_COP = 6, PEDTYPE_GANG_BIKER = 12, PEDTYPE_GANG6 = 12, PEDTYPE_MEDIC = 16, PEDTYPE_EMERGENCY = 16, PEDTYPE_FIRE = 17, PEDTYPE_FIREMAN = 17, PEDTYPE_CRIMINAL = 18, PEDTYPE_PROSTITUTE = 20, NUM_PEDTYPES = 23 };
enum ePickupType : int { PICKUP_NONE = 0, PICKUP_IN_SHOP = 1, PICKUP_ON_STREET = 2, PICKUP_ONCE = 3, PICKUP_ONCE_TIMEOUT = 4, PICKUP_COLLECTABLE1 = 6, PICKUP_IN_SHOP_OUT_OF_STOCK = 7, PICKUP_FLOATINGPACKAGE_FLOATING = 14, PICKUP_ON_STREET_SLOW = 15, PICKUP_ASSET_REVENUE = 16, PICKUP_PROPERTY_FORSALE = 18 };
enum eRadarSprite : int { RADAR_SPRITE_NONE = 0, RADAR_SPRITE_COUNT = 40 };
enum eRadioStation : int { NUM_RADIOS = 10, RADIO_OFF = 10 };
enum eSaveStatus : unsigned int { SAVESTATUS_SUCCESSFUL = 0 };
enum eScriptSounds : int { SCRIPT_SOUND_PART_MISSION_COMPLETE = 1, SCRIPT_SOUND_RACE_START_3 = 7, SCRIPT_SOUND_RACE_START_2 = 8, SCRIPT_SOUND_RACE_START_1 = 9, SCRIPT_SOUND_RACE_START_GO = 10 };
enum eSfxSample : int { NO_SAMPLE = 9942 };
enum eSound : int { SOUND_WEAPON_CHAINSAW_IDLE = 52, SOUND_WEAPON_CHAINSAW_ATTACK = 53, SOUND_WEAPON_SHOT_FIRED = 55, SOUND_WEAPON_HIT_VEHICLE = 62, SOUND_RAMPAGE_FAILED = 97, SOUND_PED_DEATH = 103, SOUND_PED_DAMAGE = 104, SOUND_RACE_START_3 = 159, SOUND_RACE_START_2 = 160, SOUND_RACE_START_1 = 161, SOUND_RACE_START_GO = 162, SOUND_PART_MISSION_COMPLETE = 168, SOUND_WEAPON_MINIGUN_ATTACK = 190, SOUND_WEAPON_MINIGUN_2 = 191, SOUND_WEAPON_MINIGUN_3 = 192, SOUND_TOTAL_SOUNDS = 204, SOUND_NO_SOUND = 205 };
enum eStreamedSounds : int { STREAMED_SOUND_ANNOUNCE_BRIDGE_CLOSED = 25, STREAMED_SOUND_MISSION_COMPLETED = 101 };
enum eVehicleType : int { VEHICLE_AUTOMOBILE = 0, VEHICLE_TYPE_CAR = 0, VEHICLE_BOAT = 1, VEHICLE_TYPE_BOAT = 1, VEHICLE_TRAIN = 2, VEHICLE_TYPE_TRAIN = 2, VEHICLE_HELI = 3, VEHICLE_TYPE_HELI = 3, VEHICLE_PLANE = 4, VEHICLE_TYPE_PLANE = 4, VEHICLE_BIKE = 5, VEHICLE_TYPE_BIKE = 5 };
enum eWaitState : int { WAITSTATE_FALSE = 0, WAITSTATE_SUN_BATHE_PRE = 26, WAITSTATE_SUN_BATHE_IDLE = 28, WAITSTATE_STRIPPER = 32, WAITSTATE_LANCESITTING = 34, WAITSTATE_PLAYANIM_HANDSUP_SIMPLE = 35 };
enum eWastedBustedState : int { WBSTATE_PLAYING = 0 };
enum eWeaponFire : unsigned int { WEAPON_FIRE_MELEE = 0, WEAPON_FIRE_INSTANT_HIT = 1, WEAPON_FIRE_PROJECTILE = 2 };
enum eWeaponState : unsigned int { WEAPONSTATE_READY = 0, WEAPONSTATE_FIRING = 1, WEAPONSTATE_RELOADING = 2 };
enum eWeaponType : unsigned int { WEAPONTYPE_UNARMED = 0, WEAPONTYPE_BASEBALLBAT = 6, WEAPONTYPE_HAMMER = 7, WEAPONTYPE_CHAINSAW = 11, WEAPONTYPE_GRENADE = 12, WEAPONTYPE_DETONATOR_GRENADE = 13, WEAPONTYPE_TEARGAS = 14, WEAPONTYPE_MOLOTOV = 15, WEAPONTYPE_ROCKET = 16, WEAPONTYPE_PISTOL = 17, WEAPONTYPE_COLT45 = 17, WEAPONTYPE_SHOTGUN = 19, WEAPONTYPE_UZI = 23, WEAPONTYPE_M4 = 26, WEAPONTYPE_RUGER = 27, WEAPONTYPE_SNIPERRIFLE = 28, WEAPONTYPE_LASERSCOPE = 29, WEAPONTYPE_ROCKETLAUNCHER = 30, WEAPONTYPE_FLAMETHROWER = 31, WEAPONTYPE_M60 = 32, WEAPONTYPE_MINIGUN = 33, WEAPONTYPE_DETONATOR = 34, WEAPONTYPE_HELICANNON = 35, WEAPONTYPE_CAMERA = 36, WEAPONTYPE_PAD37 = 37, WEAPONTYPE_TOTALWEAPONS = 37, WEAPONTYPE_RAMMEDBYCAR = 39, WEAPONTYPE_RUNOVERBYCAR = 40, WEAPONTYPE_EXPLOSION = 41, WEAPONTYPE_DROWNING = 43, WEAPONTYPE_FALL = 44, WEAPONTYPE_UNIDENTIFIED = 45 };
enum eZoneType : int { ZONE_DEFAULT = 0, ZONE_INFO = 2 };
enum tParticleType : unsigned int { PARTICLE_TEARGAS = 23, MAX_PARTICLES = 83 };
typedef AnimationId emanAnimGroup;
typedef AssocGroupId eAnimGroup;
typedef PedState ePedState;
typedef StreamFlags eStreamingFlags;
typedef eBombType eBombState;

struct AnimAssocDefinition {
	union {
		char _size[0x18];
		struct { char _p1[0x4]; const char * blockName; };
		struct { char _p2[0xC]; int numAnims; };
		struct { char _p3[0xC]; int animsCount; };
		struct { char _p4[0x14]; AnimAssocDesc * animDescs; };
		struct { char _p5[0x14]; AnimAssocDesc * animDesc; };
	};
	AnimAssocDefinition() {}
};

struct AnimAssocDesc {
	union {
		char _size[0x8];
		struct { int32 animId; };
	};
	AnimAssocDesc() {}
};

struct AnimBlendFrameData {
	union {
		char _size[0x18];
		struct { char _p1[0x10]; RpHAnimStdInterpFrame * hanimFrame; };
		struct { char _p2[0x10]; RpHAnimStdInterpFrame * m_pFrame; };
		struct { char _p3[0x14]; int32 nodeID; };
		struct { char _p4[0x14]; int32 m_nNodeId; };
	};
	AnimBlendFrameData() {}
};

struct CMatrix {
	union {
		char _size[0x48];
		struct { float rx; };
		struct { char _p2[0x10]; float fx; };
		struct { char _p3[0x20]; float ux; };
		struct { char _p4[0x30]; float px; };
		struct { char _p5[0x34]; float py; };
		struct { char _p6[0x38]; float pz; };
	};
	CMatrix();
	auto GetForward() -> CVector &;
	auto GetForward() const -> const CVector &;
	auto GetPosition() -> CVector &;
	auto GetPosition() const -> const CVector &;
	auto GetRight() -> CVector &;
	auto GetRight() const -> const CVector &;
	auto GetUp() -> CVector &;
	auto GetUp() const -> const CVector &;
	auto SetRotate(float, float, float) -> void;
	auto SetRotateZ(float) -> void;
	auto SetRotateZOnly(float) -> void;
	auto SetUnity() -> void;
	auto Translate(const CVector &) -> void;
	auto Translate(float, float, float) -> void;
	auto UpdateRW() -> void;
	CMatrix(const CMatrix &o) { memcpy((void *)this, &o, 0x40); memset((char *)this + 0x40, 0, 8); }
	CMatrix &operator=(const CMatrix &o) { memcpy((void *)this, &o, 0x40); return *this; }
};

struct C3dMarker {
	union {
		char _size[0x78];
		struct { CMatrix m_Matrix; };
		struct { char _p2[0x48]; RpAtomic *m_pAtomic; };
		struct { char _p3[0x50]; unsigned short m_nType; };
		struct { char _p4[0x52]; bool m_bIsUsed; };
		struct { char _p5[0x54]; unsigned int m_nIdentifier; };
	};
	C3dMarker() {}
};

struct C3dMarkers {
	union {
		char _size[0x1];
	};
	static int &NumActiveMarkers;
	static C3dMarker (&m_aMarkerArray)[32];
	static auto PlaceMarkerSet(unsigned int, unsigned short, CVector &, float, unsigned char, unsigned char, unsigned char, unsigned char, unsigned short, float, short) -> void;
	C3dMarkers() {}
};

struct CAnimBlendAssocGroup {
	union {
		char _size[0x14];
		struct { char _p1[0x4]; CAnimBlendAssociation * assocList; };
		struct { char _p2[0x4]; CAnimBlendAssociation * m_pAssociations; };
		struct { char _p3[0x8]; int32 numAssociations; };
		struct { char _p4[0x8]; int32 m_nNumAnimations; };
		struct { char _p5[0xC]; int firstAnimId; };
		struct { char _p6[0xC]; int m_nIdOffset; };
	};
	auto GetAnimation(uint32) -> CAnimBlendAssociation *;
	CAnimBlendAssocGroup() {}
};

struct CAnimBlendAssociation {
	enum { CB_NONE = 0 };
	union {
		char _size[0x3C];
		struct { char _p1[0xE]; int16 groupId; };
		struct { char _p2[0xE]; int16 m_nAnimGroup; };
		struct { char _p3[0x14]; CAnimBlendHierarchy *hierarchy; };
		struct { char _p4[0x14]; CAnimBlendHierarchy *m_pHierarchy; };
		struct { char _p5[0x18]; float blendAmount; };
		struct { char _p6[0x18]; float m_fBlendAmount; };
		struct { char _p7[0x1C]; float blendDelta; };
		struct { char _p8[0x1C]; float m_fBlendDelta; };
		struct { char _p9[0x20]; float currentTime; };
		struct { char _p10[0x20]; float m_fCurrentTime; };
		struct { char _p11[0x24]; float speed; };
		struct { char _p12[0x24]; float m_fSpeed; };
		struct { char _p13[0x2C]; short animId; };
		struct { char _p14[0x2C]; short m_nAnimId; };
		struct { char _p15[0x2E]; int16 flags; };
		struct { char _p16[0x2E]; int16 m_nFlags; };
		struct { char _p17[0x30]; int32 callbackType; };
		struct { char _p18[0x30]; int32 m_nCallbackType; };
		struct { char _p19[0x34]; void (*callback)(CAnimBlendAssociation *, void *); };
		struct { char _p20[0x34]; void (*m_pCallbackFunc)(CAnimBlendAssociation *, void *); };
	};
	auto IsRepeating() -> bool;
	auto IsRunning() -> bool;
	auto SetCurrentTime(float) -> void;
	auto SetRun() -> void;
	CAnimBlendAssociation() {}
};

struct CAnimBlendHierarchy {
	union {
		char _size[0x28];
		struct { char name[24]; };
		struct { char _p2[0x20]; float totalLength; };
		struct { char _p3[0x18]; CAnimBlendSequence * sequences; };
		struct { char _p4[0x1C]; int16 numSequences; };
		struct { char _p5[0x1E]; uint8 compressed; };
	};
	CAnimBlendHierarchy() {}
};

struct CAnimBlendSequence {
	union {
		char _size[0x30];
		struct { char _p1[0x4]; int32 type; };
		struct { char _p2[0x20]; int32 numFrames; };
		struct { char _p3[0x28]; void * keyFrames; };
		struct { char _p4[0x2C]; void * keyFramesCompressed; };
	};
	CAnimBlendSequence() {}
};

struct CAnimBlock {
	union {
		char _size[0x20];
		struct { char name[20]; };
		struct { char _p2[0x14]; bool isLoaded; };
		struct { char _p3[0x14]; bool bLoaded; };
		struct { char _p4[0x18]; int firstIndex; };
		struct { char _p5[0x18]; int startAnimation; };
		struct { char _p6[0x1C]; int numAnims; };
		struct { char _p7[0x1C]; int animationCount; };
	};
	CAnimBlock() {}
};

struct CAnimManager {
	union {
		char _size[0x1];
	};
	static AnimAssocDefinition (&ms_aAnimAssocDefinitions)[61];
	static CAnimBlendAssocGroup *&ms_aAnimAssocGroups;
	static CAnimBlendHierarchy (&ms_aAnimations)[450];
	static auto AddAnimation(RpClump *, AssocGroupId, AnimationId) -> CAnimBlendAssociation *;
	static auto BlendAnimation(RpClump *, AssocGroupId, AnimationId, float) -> CAnimBlendAssociation *;
	static auto GetAnimAssocDefinition(int) -> const AnimAssocDefinition *;
	static auto GetAnimAssocGroups() -> CAnimBlendAssocGroup *;
	static auto GetAnimAssociation(AssocGroupId, AnimationId) -> CAnimBlendAssociation *;
	static auto GetAnimation(int32) -> CAnimBlendHierarchy *;
	static auto GetAnimationBlock(const char *) -> CAnimBlock *;
	static auto GetAnimationBlockIndex(const char *) -> int;
	static auto GetAssocGroup(int) -> CAnimBlendAssocGroup *;
	CAnimManager() {}
};

struct CAutoPilot {
	union {
		char _size[0x74];
		struct { int32 m_nCurrentRouteNode; };
		struct { int32 m_currentAddress; };
		struct { char _p3[0x4]; int32 m_nNextRouteNode; };
		struct { char _p4[0x4]; int32 m_startingRouteNode; };
		struct { char _p5[0x8]; int32 m_nPrevRouteNode; };
		struct { char _p6[0x8]; int32 m_PreviousRouteNode; };
		struct { char _p7[0x2D]; uint8 m_nDrivingStyle; };
		struct { char _p8[0x2E]; uint8 m_nCarMission; };
		struct { char _p9[0x2F]; uint8 m_nTempAction; };
		struct { char _p10[0x2F]; uint8 m_nAnimationId; };
		struct { char _p11[0x34]; float m_fMaxTrafficSpeed; };
		struct { char _p12[0x38]; unsigned char m_nCruiseSpeed; };
		struct { char _p13[0x40]; uint8 m_bSlowedDownBecauseOfCars : 1; };
		struct { char _p14[0x44]; CVector m_vecDestinationCoors; };
	};
	CAutoPilot() {}
};

struct CPlaceable {
	union {
		char _size[0x48];
		struct { CMatrix m_matrix; };
	};
	auto GetForward() -> CVector &;
	auto GetMatrix() -> CMatrix &;
	auto GetPosition() -> const CVector &;
	auto GetRight() -> CVector &;
	auto GetUp() -> CVector &;
	auto SetHeading(float) -> void;
	auto SetOrientation(float, float, float) -> void;
	auto SetPosition(const CVector &) -> void;
	CPlaceable() {}
};

struct CEntity : AsiVptr, CPlaceable {
	union {
		char _size[0x18];
		struct { RwObject * m_rwObject; };
		struct { char _p2[0x4]; unsigned char m_type : 3; };
		struct { char _p3[0x4]; unsigned char m_nType : 3; };
		struct { char _p4[0x4]; unsigned char : 3; unsigned char m_status : 5; };
		struct { char _p5[0x4]; unsigned char : 3; unsigned char m_nState : 5; };
		struct { char _p6[0x5]; unsigned char bUsesCollision : 1; };
		struct { char _p7[0x5]; unsigned char : 2; unsigned char bIsStatic : 1; };
		struct { char _p8[0x5]; unsigned char : 7; unsigned char bUseCollisionRecords : 1; };
		struct { char _p9[0x5]; unsigned char : 7; unsigned char bRecordCollisions : 1; };
		struct { char _p10[0x6]; unsigned char : 1; unsigned char bExplosionProof : 1; };
		struct { char _p11[0x6]; unsigned char : 2; unsigned char bIsVisible : 1; };
		struct { char _p12[0x6]; unsigned char : 4; unsigned char bRenderScorched : 1; };
		struct { char _p13[0x6]; unsigned char : 5; unsigned char bHasBlip : 1; };
		struct { char _p14[0x7]; unsigned char bRenderDamaged : 1; };
		struct { char _p15[0x7]; unsigned char bEntUFlag17 : 1; };
		struct { char _p16[0x7]; unsigned char : 1; unsigned char bBulletProof : 1; };
		struct { char _p17[0x7]; unsigned char : 2; unsigned char bFireProof : 1; };
		struct { char _p18[0x7]; unsigned char : 3; unsigned char bCollisionProof : 1; };
		struct { char _p19[0x7]; unsigned char : 4; unsigned char bMeleeProof : 1; };
		struct { char _p20[0x7]; unsigned char : 5; unsigned char bOnlyDamagedByPlayer : 1; };
		struct { char _p21[0x7]; unsigned char : 5; unsigned char bImmuneToNonPlayerDamage : 1; };
		struct { char _p22[0x7]; unsigned char : 7; unsigned char bRemoveFromWorld : 1; };
		struct { char _p23[0x8]; unsigned char : 4; unsigned char bDrawLast : 1; };
		struct { char _p24[0x8]; unsigned char : 4; unsigned char bEntUFlag29 : 1; };
		struct { char _p25[0x9]; unsigned char : 3; unsigned char bIsStaticWaitingForCollision : 1; };
		struct { char _p26[0x10]; short m_modelIndex; };
		struct { char _p27[0x10]; short m_nModelIndex; };
		struct { char _p28[0x13]; int8 m_area; };
		struct { char _p29[0x13]; int8 m_nAreaCode; };
		struct { char _p30[0x14]; CReference *m_pFirstReference; };
		struct { char _p31[0x14]; CReference *m_pFirstRef; };
	};
	auto CleanUpOldReference(CEntity **) -> void;
	auto GetBoundCentre() -> CVector;
	auto GetBoundRadius() -> float;
	auto GetBoundRect() -> CRect;
	auto GetClump() -> RpClump *;
	auto GetColModel() -> CColModel *;
	auto GetDistanceFromCentreOfMassToBaseOfModel() -> float;
	auto GetIsOnScreen() -> bool;
	auto GetIsStatic() const -> bool;
	auto GetIsTouching(const CVector &, float) -> bool;
	auto GetModelIndex() const -> int16;
	auto GetStatus() const -> uint8;
	auto IsBuilding() -> bool;
	auto IsDummy() -> bool;
	auto IsObject() -> bool;
	auto IsPed() -> bool;
	auto IsVehicle() -> bool;
	auto RegisterReference(CEntity **) -> void;
	auto SetIsStatic(bool) -> void;
	auto SetStatus(uint8) -> void;
	auto Teleport(CVector) -> void;
	auto UpdateRpHAnim() -> void;
	auto UpdateRwFrame() -> void;
	CEntity() {}
};

struct CEntryInfoList {
	union {
		char _size[0x4];
		struct { CEntryInfoNode *first; };
		struct { CEntryInfoNode *m_pLastEntry; };
	};
	CEntryInfoList() {}
};

struct CPhysical : CEntity {
	union {
		char _size[0xBC];
		struct { int32 m_audioEntityId; };
		struct { int32 m_nAudioEntityId; };
		struct { char _p3[0xC]; CVector m_vecMoveSpeed; };
		struct { char _p4[0x18]; CVector m_vecTurnSpeed; };
		struct { char _p5[0x24]; CVector m_vecMoveFriction; };
		struct { char _p6[0x24]; CVector m_vecFrictionMoveForce; };
		struct { char _p7[0x30]; CVector m_vecTurnFriction; };
		struct { char _p8[0x30]; CVector m_vecFrictionTurnForce; };
		struct { char _p9[0x54]; float m_fMass; };
		struct { char _p10[0x58]; float m_fTurnMass; };
		struct { char _p11[0x78]; CEntryInfoList m_entryInfoList; };
		struct { char _p12[0x78]; CEntryInfoList m_collisionList; };
		struct { char _p13[0x7C]; CPtrNode *m_movingListNode; };
		struct { char _p14[0x7C]; CPtrNode *m_pMovingListNode; };
		struct { char _p15[0x82]; unsigned char m_nCollisionRecords; };
		struct { char _p16[0x82]; unsigned char m_nNumCollisionRecords; };
		struct { char _p17[0x84]; CEntity *m_aCollisionRecords[6]; };
		struct { char _p18[0x84]; CEntity *m_apCollisionRecords[6]; };
		struct { char _p19[0x9C]; float m_fDistanceTravelled; };
		struct { char _p20[0x9C]; float m_fTotSpeed; };
		struct { char _p21[0xA0]; float m_fDamageImpulse; };
		struct { char _p22[0xA0]; float m_fCollisionPower; };
		struct { char _p23[0xA4]; CEntity * m_pDamageEntity; };
		struct { char _p24[0xA4]; CEntity * m_pPhysColliding; };
		struct { char _p25[0xA8]; CVector m_vecDamageNormal; };
		struct { char _p26[0xA8]; CVector m_vecCollisionPower; };
		struct { char _p27[0xB4]; int16 m_nDamagePieceType; };
		struct { char _p28[0xB4]; int16 m_wComponentCol; };
		struct { char _p29[0xB6]; uint8 bIsHeavy : 1; };
		struct { char _p30[0xB6]; uint8 : 1; uint8 bAffectedByGravity : 1; };
		struct { char _p31[0xB6]; uint8 : 2; uint8 bInfiniteMass : 1; };
		struct { char _p32[0xB6]; uint8 : 4; uint8 bIsInWater : 1; };
		struct { char _p33[0xB7]; uint8 bIsFrozen : 1; };
		struct { char _p34[0xB9]; int8 m_nZoneLevel; };
	};
	auto AddToMovingList() -> void;
	auto ApplyMoveForce(const CVector &) -> void;
	auto ApplyMoveForce(float, float, float) -> void;
	auto GetHasCollidedWith(CEntity *) -> bool;
	auto GetMoveSpeed() -> const CVector &;
	auto GetSpeed() -> CVector;
	auto GetSpeed(const CVector &) -> CVector;
	auto RemoveFromMovingList() -> void;
	auto SetDamagedPieceRecord(uint16, float, CEntity *, CVector) -> void;
	auto SetMoveSpeed(const CVector &) -> void;
	auto SetMoveSpeed(float, float, float) -> void;
	auto SetTurnSpeed(float, float, float) -> void;
	CPhysical() {}
};

struct CVehicle : CPhysical {
	ASI_MEMBERS_CVehicle
	union {
		char _size[0x180];
		struct { tHandlingData *pHandling; };
		struct { tHandlingData *m_pHandlingData; };
		struct { char _p3[0x8]; CAutoPilot AutoPilot; };
		struct { char _p4[0x8]; CAutoPilot m_autoPilot; };
		struct { char _p5[0x80]; unsigned char m_currentColour1; };
		struct { char _p6[0x80]; unsigned char m_nPrimaryColor; };
		struct { char _p7[0x81]; unsigned char m_currentColour2; };
		struct { char _p8[0x81]; unsigned char m_nSecondaryColor; };
		struct { char _p9[0x82]; char m_aExtras[2]; };
		struct { char _p10[0x82]; char m_anExtras[2]; };
		struct { char _p11[0x84]; short m_nAlarmState; };
		struct { char _p12[0x84]; short m_wWantedStarsOnEnter; };
		struct { char _p13[0x88]; CPed *pDriver; };
		struct { char _p14[0x88]; CPed *m_pDriver; };
		struct { char _p15[0x8C]; CPed *pPassengers[8]; };
		struct { char _p16[0x8C]; CPed *m_passengers[8]; };
		struct { char _p17[0xAC]; unsigned char m_nNumPassengers; };
		struct { char _p18[0xAD]; int8 m_nNumGettingIn; };
		struct { char _p19[0xAE]; int8 m_nGettingInFlags; };
		struct { char _p20[0xAF]; int8 m_nGettingOutFlags; };
		struct { char _p21[0xB0]; unsigned char m_nNumMaxPassengers; };
		struct { char _p22[0xB0]; unsigned char m_nMaxPassengers; };
		struct { char _p23[0xC8]; CFire *m_pCarFire; };
		struct { char _p24[0xC8]; CFire *m_pFire; };
		struct { char _p25[0xCC]; float m_fSteerAngle; };
		struct { char _p26[0xD0]; float m_fGasPedal; };
		struct { char _p27[0xD4]; float m_fBrakePedal; };
		struct { char _p28[0xD4]; float m_fBreakPedal; };
		struct { char _p29[0xD8]; unsigned char VehicleCreatedBy; };
		struct { char _p30[0xD8]; unsigned char m_nCreatedBy; };
		struct { char _p31[0xD9]; unsigned char bIsLawEnforcer : 1; };
		struct { char _p32[0xD9]; unsigned char b01 : 1; };
		struct { char _p33[0xD9]; unsigned char : 3; unsigned char bIsLocked : 1; };
		struct { char _p34[0xD9]; unsigned char : 4; unsigned char bEngineOn : 1; };
		struct { char _p35[0xD9]; unsigned char : 5; unsigned char bIsHandbrakeOn : 1; };
		struct { char _p36[0xD9]; unsigned char : 6; unsigned char bLightsOn : 1; };
		struct { char _p37[0xDB]; unsigned char bTakeLessDamage : 1; };
		struct { char _p38[0xDB]; unsigned char b17 : 1; };
		struct { char _p39[0xDB]; unsigned char : 1; unsigned char bIsDamaged : 1; };
		struct { char _p40[0xDB]; unsigned char : 2; unsigned char bHasBeenOwnedByPlayer : 1; };
		struct { char _p41[0xDB]; unsigned char : 2; unsigned char b19 : 1; };
		struct { char _p42[0xDB]; unsigned char : 3; unsigned char bFadeOut : 1; };
		struct { char _p43[0xDB]; unsigned char : 3; unsigned char b20 : 1; };
		struct { char _p44[0xDB]; unsigned char : 6; unsigned char bCanBeDamaged : 1; };
		struct { char _p45[0xDB]; unsigned char : 6; unsigned char b23 : 1; };
		struct { char _p46[0xDC]; unsigned char : 6; unsigned char bHeliMinimumTilt : 1; };
		struct { char _p47[0xDC]; unsigned char : 6; unsigned char b31 : 1; };
		struct { char _p48[0xDD]; unsigned char bIsDrowning : 1; };
		struct { char _p49[0xDD]; unsigned char b33 : 1; };
		struct { char _p50[0xDD]; unsigned char : 1; unsigned char bTyresDontBurst : 1; };
		struct { char _p51[0xDD]; unsigned char : 1; unsigned char bCarTiresInvulnerable : 1; };
		struct { char _p52[0xDE]; uint8 m_bombType : 3; };
		struct { char _p53[0xE0]; uint8 m_nAmmoInClip; };
		struct { char _p54[0xE4]; float m_fHealth; };
		struct { char _p55[0xF0]; CEntity * m_pBombRigger; };
		struct { char _p56[0xF0]; CEntity * field_210; };
		struct { char _p57[0xF8]; uint32 m_nGunFiringTime; };
		struct { char _p58[0xF8]; uint32 field_218; };
		struct { char _p59[0xFC]; uint32 m_nTimeOfDeath; };
		struct { char _p60[0x104]; CEntity * m_pBlowUpEntity; };
		struct { char _p61[0x104]; CEntity * field_224; };
		struct { char _p62[0x110]; eCarLock m_nDoorLock; };
		struct { char _p63[0x110]; eCarLock m_eDoorLock; };
		struct { char _p64[0x11C]; unsigned char m_nRadioStation; };
		struct { char _p65[0x120]; unsigned int m_nCarHornTimer; };
		struct { char _p66[0x120]; unsigned int m_bHornEnabled; };
		struct { char _p67[0x125]; bool m_bSirenOrAlarm; };
		struct { char _p68[0x125]; bool m_nSirenOrAlarm; };
		struct { char _p69[0x17C]; eVehicleType m_vehType; };
		struct { char _p70[0x17C]; eVehicleType m_nVehicleClass; };
	};
	static bool &bAllDodosCheat;
	static bool &bAllTaxisHaveNitro;
	static bool &bCheat3;
	static bool &bDisableRemoteDetonation;
	static bool &bDisableRemoteDetonationOnContact;
	static bool &bWheelsOnlyCheat;
	auto AddPassenger(CPed *) -> bool;
	auto AddPassenger(CPed *, unsigned char) -> bool;
	auto BlowUpCar(CEntity *) -> void;
	auto BurstTyre(unsigned char, bool) -> bool;
	auto CanPedExitCar(bool) -> bool;
	auto ChangeLawEnforcerState(unsigned char) -> void;
	auto FireFixedMachineGuns() -> void;
	auto GetModelInfo() -> CVehicleModelInfo *;
	static auto HeliDustGenerate(CEntity *, float, float, int) -> void;
	auto InflictDamage(CEntity *, eWeaponType, float, CVector = CVector (0.0f, 0.0f, 0.0f)) -> void;
	auto IsBike() -> bool;
	auto IsBoat() -> bool;
	auto IsCar() -> bool;
	auto IsHeli() -> bool;
	auto IsPlane() -> bool;
	auto IsRealHeli() -> bool;
	auto IsTaxi() -> bool;
	auto IsTrain() -> bool;
	auto MakeNonDraggedPedsLeaveVehicle(CPed *, CPed *, CPlayerPed *&, CCopPed *&) -> void;
	auto RemoveDriver() -> void;
	auto RemovePassenger(CPed *) -> void;
	CVehicle() {}
};

struct CDamageManager {
	union {
		char _size[0x18];
		struct { char _p1[0x4]; uint8 m_engineStatus; };
		struct { char _p2[0x5]; uint8 m_wheelStatus[4]; };
		struct { char _p3[0x9]; uint8 m_doorStatus[6]; };
		struct { char _p4[0x10]; uint32 m_lightStatus; };
		struct { char _p5[0x10]; uint32 uLightBits; };
		struct { char _p6[0x14]; uint32 m_panelStatus; };
		struct { char _p7[0x14]; uint32 uPanelBits; };
	};
	auto GetDoorStatus(int32) -> int32;
	auto GetLightStatus(eLights) -> unsigned int;
	auto GetPanelStatus(int32) -> int32;
	static auto GetPanelStatus(uint32, int32) -> int32;
	auto SetDoorStatus(int32, uint32) -> void;
	auto SetLightStatus(eLights, unsigned int) -> void;
	auto SetPanelStatus(int32, uint32) -> void;
	CDamageManager() {}
};

struct CDoor {
	union {
		char _size[0x24];
	};
	auto GetAngleOpenRatio() -> float;
	CDoor() {}
};

struct CAutomobile : CVehicle {
	union {
		char _size[0x33C];
		struct { CDamageManager Damage; };
		struct { CDamageManager m_carDamage; };
		struct { char _p3[0x1C]; CDoor Doors[6]; };
		struct { char _p4[0x1C]; CDoor m_aDoors[6]; };
		struct { char _p5[0xF4]; RwFrame *m_aCarNodes[20]; };
		struct { char _p6[0x250]; float m_aWheelSpeed[4]; };
		struct { char _p7[0x261]; uint8 bTaxiLight : 1; };
		struct { char _p8[0x261]; uint8 : 1; uint8 bFixedColour : 1; };
		struct { char _p9[0x261]; uint8 : 3; uint8 bWaterTight : 1; };
		struct { char _p10[0x261]; uint8 : 4; uint8 bNotDamagedUpsideDown : 1; };
		struct { char _p11[0x261]; uint8 : 5; uint8 bMoreResistantToDamage : 1; };
		struct { char _p12[0x262]; uint8 bHeliDestroyed : 1; };
		struct { char _p13[0x2C0]; float m_fFireBlowUpTimer; };
		struct { char _p14[0x304]; CEntity * m_pSetOnFireEntity; };
		struct { char _p15[0x310]; float m_fCarGunLR; };
		struct { char _p16[0x310]; float fSpecialWepRotH; };
		struct { char _p17[0x314]; float m_fCarGunUD; };
		struct { char _p18[0x314]; float fSpecialWepRotV; };
	};
	auto BlowUpCar(CEntity *) -> void;
	CAutomobile(int, unsigned char);
	auto Fix() -> void;
	auto IsDoorFullyOpen(eDoors) -> bool;
	auto IsDoorMissing(eDoors) -> bool;
	auto IsDoorReady(eDoors) -> bool;
	auto OpenDoor(int32, eDoors, float) -> void;
	auto ResetSuspension() -> void;
	auto SetBumperDamage(int32, ePanels, bool = false) -> void;
	auto SetDoorDamage(int32, eDoors, bool = false) -> void;
	auto SetPanelDamage(int32, ePanels, bool = false) -> void;
	CAutomobile() {}
};

struct CBaseModelInfo {
	union {
		char _size[0x28];
		void **vtbl;
		struct { char _p2[0x4]; char m_name[21]; };
		struct { char _p3[0x4]; char m_szName[21]; };
		struct { char _p4[0x19]; unsigned char m_type; };
		struct { char _p5[0x19]; unsigned char m_nType; };
		struct { char _p6[0x1B]; bool m_bOwnsColModel; };
		struct { char _p7[0x1B]; bool m_bDoWeOwnTheColModel; };
		struct { char _p8[0x1C]; CColModel *m_colModel; };
		struct { char _p9[0x1C]; CColModel *m_pColModel; };
		struct { char _p10[0x24]; unsigned short m_refCount; };
		struct { char _p11[0x24]; unsigned short m_nRefCount; };
	};
	auto GetColModel() -> CColModel *;
	auto GetModelName() -> char *;
	auto GetModelType() const -> uint8;
	auto GetNumRefs() const -> uint16;
	auto GetRwObject() -> RwObject *;
	auto SetColModel(CColModel *, bool = false) -> void;
	auto SetModelName(const char *) -> void;
	CBaseModelInfo() {}
};

struct CBike : CVehicle {
	float &Asi_m_coopLean() const;
	union {
		char _size[0x24C];
		struct { char _p1[0x20]; bool bLeanMatrixClean; };
		struct { char _p2[0x24]; CMatrix m_leanMatrix; };
		struct { char _p3[0x24]; CMatrix field_2C4; };
		struct { char _p4[0x88]; AssocGroupId m_bikeAnimType; };
		struct { char _p5[0x88]; AssocGroupId nBikeAnimGroup; };
		struct { char _p6[0x8C]; char m_wheelStatus[2]; };
		struct { char _p7[0x8C]; char tireStatus[2]; };
		struct { char _p8[0x1CC]; float m_fLeanLRAngle; };
		struct { char _p9[0x1CC]; float field_46C; };
		struct { char _p10[0x1D8]; float m_fPedLeanAmountLR; };
		struct { char _p11[0x1D8]; float field_478; };
		struct { char _p12[0x1E4]; uint8 : 3; uint8 bIsBeingPickedUp : 1; };
		struct { char _p13[0x1E4]; uint8 : 4; uint8 bIsStanding : 1; };
	};
	CBike(int, unsigned char);
	auto Fix() -> void;
	CBike() {}
};

struct CBoat : CVehicle {
	union {
		char _size[0x220];
		struct { char _p1[0x55]; bool m_bIsAnchored; };
		struct { char _p2[0x55]; bool field_2F5; };
	};
	auto BlowUpCar(CEntity *) -> void;
	CBoat(int, unsigned char);
	CBoat() {}
};

struct CBox {
	union {
		char _size[0x18];
		struct { CVector min; };
		struct { CVector m_vecMin; };
		struct { char _p3[0xC]; CVector max; };
		struct { char _p4[0xC]; CVector m_vecMax; };
	};
	CBox() {}
};

struct CBuilding : CEntity {
	auto ReplaceWithNewModel(int) -> void;
	CBuilding() {}
};

struct CBulletTraces {
	union {
		char _size[0x1];
	};
	static auto AddTrace(CVector *, CVector *, int, CEntity *) -> void;
	CBulletTraces() {}
};

struct CCam {
	enum { MODE_FOLLOW_PED = 4, MODE_FOLLOWPED = 4, MODE_FLYBY = 17, MODE_CAM_ON_A_STRING = 18 };
	union {
		char _size[0x1CC];
		struct { char _p1[0xC]; short Mode; };
		struct { char _p2[0xC]; short m_nCamMode; };
		struct { char _p3[0xAC]; float Alpha; };
		struct { char _p4[0xAC]; float m_fVerticalAngle; };
		struct { char _p5[0xB4]; float FOV; };
		struct { char _p6[0xB4]; float m_fFOV; };
		struct { char _p7[0xBC]; float Beta; };
		struct { char _p8[0xBC]; float m_fHorizontalAngle; };
		struct { char _p9[0x168]; CVector Front; };
		struct { char _p10[0x168]; CVector m_vecFront; };
		struct { char _p11[0x174]; CVector Source; };
		struct { char _p12[0x174]; CVector m_vecSource; };
		struct { char _p13[0x18C]; CVector Up; };
		struct { char _p14[0x18C]; CVector m_vecUp; };
	};
	auto Using3rdPersonMouseCam() -> bool;
	CCam() {}
};

struct CCamera : CPlaceable {
	ASI_MEMBERS_CCamera
	union {
		char _size[0x910];
		struct { char _p1[0x2]; bool m_bCamDirectlyBehind; };
		struct { char _p2[0xD]; bool m_bIgnoreFadingStuffForMusic; };
		struct { char _p3[0x13]; bool m_bLookingAtPlayer; };
		struct { char _p4[0x25]; bool m_WideScreenOn; };
		struct { char _p5[0x25]; bool m_bWideScreenOn; };
		struct { char _p6[0x2E]; unsigned char ActiveCam; };
		struct { char _p7[0x2E]; unsigned char m_nActiveCam; };
		struct { char _p8[0x68]; int m_BlurType; };
		struct { char _p9[0x68]; int m_nBlurType; };
		struct { char _p10[0x8C]; float CamFrontXNorm; };
		struct { char _p11[0x8C]; float m_fCamFrontXNorm; };
		struct { char _p12[0x90]; float CamFrontYNorm; };
		struct { char _p13[0x90]; float m_fCamFrontYNorm; };
		struct { char _p14[0xAC]; float GenerationDistMultiplier; };
		struct { char _p15[0xAC]; float m_fGenerationDistMultiplier; };
		struct { char _p16[0x140]; CCam Cams[3]; };
		struct { char _p17[0x140]; CCam m_asCams[3]; };
		struct { char _p18[0x6A4]; CGarage *pToGarageWeAreIn; };
		struct { char _p19[0x6A8]; CGarage *pToGarageWeAreInForHackAvoidFirstPerson; };
		struct { char _p20[0x7C8]; float * m_arrPathArray[4]; };
		struct { char _p21[0x7C8]; float * m_ArrPathArray[4]; };
		struct { char _p22[0x7D8]; CMatrix m_cameraMatrix; };
		struct { char _p23[0x7D8]; CMatrix m_CameraMatrix; };
		struct { char _p24[0x823]; bool m_bFading; };
		struct { char _p25[0x824]; bool m_bMusicFading; };
		struct { char _p26[0x8C8]; float m_fFLOATingFade; };
		struct { char _p27[0x8CC]; float m_fFLOATingFadeMusic; };
		struct { char _p28[0x8D0]; float m_fTimeToFadeOut; };
		struct { char _p29[0x8F8]; short m_iFadingDirection; };
		struct { char _p30[0x8F8]; short m_nFadingDirection; };
	};
	auto Fade(float, short) -> void;
	auto GetScreenFadeStatus() -> int32;
	auto IsSphereVisible(const CVector &, float) -> bool;
	auto IsSphereVisible(const CVector &, float, const CMatrix *) -> bool;
	auto Restore() -> void;
	auto RestoreWithJumpCut() -> void;
	auto SetCamPositionForFixedMode(const CVector &, const CVector &) -> void;
	auto SetCameraDirectlyBehindForFollowPed_CamOnAString() -> void;
	auto SetCameraDirectlyInFrontForFollowPed_CamOnAString() -> void;
	auto SetFadeColour(unsigned char, unsigned char, unsigned char) -> void;
	auto SetMotionBlur(int, int, int, int, int) -> void;
	auto SetNearClipScript(float) -> void;
	auto SetParametersForScriptInterpolation(float, float, int32) -> void;
	auto SetWideScreenOff() -> void;
	auto SetWideScreenOn() -> void;
	auto SetZoomValueCamStringScript(short) -> void;
	auto SetZoomValueFollowPedScript(short) -> void;
	auto TakeControl(CEntity *, short, short, int) -> void;
	auto TakeControlNoEntity(const CVector &, short, int) -> void;
	CCamera() {}
};

struct CCarAI {
	union {
		char _size[0x1];
	};
	static auto AddPoliceCarOccupants(CVehicle *) -> void;
	CCarAI() {}
};

struct CCarCtrl {
	union {
		char _size[0x1];
	};
	static uint32 &LastTimeLawEnforcerCreated;
	static int32 &NumLawEnforcerCars;
	static int32 &NumParkedCars;
	static int32 &NumRandomCars;
	static auto JoinCarWithRoadSystem(CVehicle *) -> void;
	static auto RegisterVehicleOfInterest(CVehicle *) -> void;
	static auto SwitchVehicleToRealPhysics(CVehicle *) -> void;
	CCarCtrl() {}
};

struct CCarGenerator {
	union {
		char _size[0x2C];
		struct { char _p1[0x28]; uint16 m_nUsesRemaining; };
		struct { char _p2[0x28]; uint16 m_nEnabled; };
		struct { char _p3[0x24]; int32 m_nVehicleHandle; };
		struct { char _p4[0x24]; int32 m_pVehicle; };
	};
	auto GetUsesRemaining() -> uint16;
	auto SwitchOn() -> void;
	CCarGenerator() {}
};

struct CPedIK {
	enum { GUN_POINTED_SUCCESSFULLY = 1, AIMS_WITH_ARM = 4 };
	union {
		char _size[0x28];
		struct { char _p1[0x24]; int32 m_flags; };
	};
	auto GetComponentPosition(RwV3d &, unsigned int) -> void;
	CPedIK() {}
};

struct CWeapon {
	union {
		char _size[0x18];
		struct { eWeaponType m_eWeaponType; };
		struct { char _p2[0x4]; eWeaponState m_eWeaponState; };
		struct { char _p3[0x8]; int32 m_nAmmoInClip; };
		struct { char _p4[0xC]; int32 m_nAmmoTotal; };
		struct { char _p5[0x10]; unsigned int m_nTimer; };
		struct { char _p6[0x10]; unsigned int m_nNextShotTime; };
	};
	static auto AddGunFlashBigGuns(CVector, CVector) -> void;
	auto AddGunshell(CEntity *, const CVector &, const CVector2D &, float) -> void;
	CWeapon(eWeaponType, int);
	auto Fire(CEntity *, CVector *) -> bool;
	auto FireProjectile(CEntity *, CVector *, float) -> bool;
	auto IsTypeMelee() -> bool;
	auto Update(int, CPed *) -> void;
	CWeapon() {}
};

struct CPed : CPhysical {
	ASI_MEMBERS_CPed
	union {
		char _size[0x4D4];
		struct { char _p1[0x2C]; unsigned char bIsStanding : 1; };
		struct { char _p2[0x2C]; unsigned char : 4; unsigned char bIsLooking : 1; };
		struct { char _p3[0x2C]; unsigned char : 7; unsigned char bIsAimingGun : 1; };
		struct { char _p4[0x2D]; unsigned char : 3; unsigned char bIsInTheAir : 1; };
		struct { char _p5[0x2D]; unsigned char : 4; unsigned char bIsLanding : 1; };
		struct { char _p6[0x2D]; unsigned char : 5; unsigned char bIsRunning : 1; };
		struct { char _p7[0x2D]; unsigned char : 7; unsigned char bVehEnterDoorIsBlocked : 1; };
		struct { char _p8[0x2D]; unsigned char : 7; unsigned char b16 : 1; };
		struct { char _p9[0x2E]; unsigned char bCanPedEnterSeekedCar : 1; };
		struct { char _p10[0x2E]; unsigned char : 1; unsigned char bRespondsToThreats : 1; };
		struct { char _p11[0x2E]; unsigned char : 3; unsigned char bChangedSeat : 1; };
		struct { char _p12[0x2E]; unsigned char : 3; unsigned char b20 : 1; };
		struct { char _p13[0x2E]; unsigned char : 5; unsigned char bBodyPartJustCameOff : 1; };
		struct { char _p14[0x2E]; unsigned char : 5; unsigned char bRemoveHead : 1; };
		struct { char _p15[0x2E]; unsigned char : 6; unsigned char bIsShooting : 1; };
		struct { char _p16[0x2E]; unsigned char : 6; unsigned char bFiringWeapon : 1; };
		struct { char _p17[0x2F]; unsigned char : 2; unsigned char bPedIsBleeding : 1; };
		struct { char _p18[0x2F]; unsigned char : 6; unsigned char bObjectiveCompleted : 1; };
		struct { char _p19[0x2F]; unsigned char : 6; unsigned char b31 : 1; };
		struct { char _p20[0x2F]; unsigned char : 7; unsigned char bScriptObjectiveCompleted : 1; };
		struct { char _p21[0x2F]; unsigned char : 7; unsigned char bHasObjectiveCompleted : 1; };
		struct { char _p22[0x30]; unsigned char bKindaStayInSamePlace : 1; };
		struct { char _p23[0x31]; unsigned char : 2; unsigned char bDontDragMeOutCar : 1; };
		struct { char _p24[0x31]; unsigned char : 2; unsigned char b43 : 1; };
		struct { char _p25[0x31]; unsigned char : 4; unsigned char bWillBeQuickJacked : 1; };
		struct { char _p26[0x31]; unsigned char : 4; unsigned char b45 : 1; };
		struct { char _p27[0x32]; unsigned char : 1; unsigned char bAllowMedicsToReviveMe : 1; };
		struct { char _p28[0x32]; unsigned char : 1; unsigned char b50 : 1; };
		struct { char _p29[0x32]; unsigned char : 7; unsigned char bFadeOut : 1; };
		struct { char _p30[0x33]; unsigned char : 7; unsigned char bChrisCriminal : 1; };
		struct { char _p31[0x33]; unsigned char : 7; unsigned char b64 : 1; };
		struct { char _p32[0x35]; unsigned char : 7; unsigned char bHasBeenPhotographed : 1; };
		struct { char _p33[0x36]; unsigned char : 1; unsigned char bDrownsInWater : 1; };
		struct { char _p34[0x36]; unsigned char : 3; unsigned char bHeldHostageInCar : 1; };
		struct { char _p35[0x36]; unsigned char : 3; unsigned char bUsingExitCarTimer : 1; };
		struct { char _p36[0x36]; unsigned char : 4; unsigned char bIsPlayerFriend : 1; };
		struct { char _p37[0x36]; unsigned char : 4; unsigned char bScriptPedIsPlayerAlly : 1; };
		struct { char _p38[0x36]; unsigned char : 7; unsigned char bStayInCarOnJack : 1; };
		struct { char _p39[0x37]; unsigned char : 1; unsigned char bDoomAim : 1; };
		struct { char _p40[0x37]; unsigned char : 2; unsigned char bCanBeShotInVehicle : 1; };
		struct { char _p41[0x38]; unsigned char bNeverEverTargetThisPed : 1; };
		struct { char _p42[0x38]; unsigned char b97 : 1; };
		struct { char _p43[0x40]; unsigned char CharCreatedBy; };
		struct { char _p44[0x40]; unsigned char m_nPedStatus; };
		struct { char _p45[0x44]; eObjective m_objective; };
		struct { char _p46[0x44]; eObjective m_nObjective; };
		struct { char _p47[0x48]; eObjective m_prevObjective; };
		struct { char _p48[0x48]; eObjective m_nPrevObjective; };
		struct { char _p49[0x4C]; CPed * m_pedInObjective; };
		struct { char _p50[0x4C]; CPed * m_pObjectiveEntity; };
		struct { char _p51[0x50]; CVehicle *m_carInObjective; };
		struct { char _p52[0x50]; CVehicle *m_pObjectiveVehicle; };
		struct { char _p53[0x54]; CVector m_nextRoutePointPos; };
		struct { char _p54[0x54]; CVector m_vecObjective; };
		struct { char _p55[0x64]; CPed *m_leader; };
		struct { char _p56[0x64]; CPed *m_pGangLeader; };
		struct { char _p57[0x6C]; unsigned int m_fearFlags; };
		struct { char _p58[0x6C]; unsigned int m_nFearFlags; };
		struct { char _p59[0x74]; CVector2D m_eventOrThreat; };
		struct { char _p60[0x74]; CVector2D m_EventOrThreatPos; };
		struct { char _p61[0x7C]; unsigned int m_eventType; };
		struct { char _p62[0x7C]; unsigned int m_nEventType; };
		struct { char _p63[0x84]; float m_fAngleToEvent; };
		struct { char _p64[0x88]; AnimBlendFrameData *m_pFrames[18]; };
		struct { char _p65[0x88]; AnimBlendFrameData *m_apFrames[18]; };
		struct { char _p66[0xD0]; RpAtomic *m_pWeaponModel; };
		struct { char _p67[0xD0]; RpAtomic *m_pCurWeaponAtomic; };
		struct { char _p68[0xD4]; AssocGroupId m_animGroup; };
		struct { char _p69[0xD4]; AssocGroupId m_nAnimGroupId; };
		struct { char _p70[0xD8]; CAnimBlendAssociation * m_pVehicleAnim; };
		struct { char _p71[0xF0]; CPedIK m_pedIK; };
		struct { char _p72[0xF0]; CPedIK m_PedIK; };
		struct { char _p73[0x124]; PedState m_nPedState; };
		struct { char _p74[0x124]; PedState m_ePedState; };
		struct { char _p75[0x128]; PedState m_nLastPedState; };
		struct { char _p76[0x128]; PedState m_eLastPedState; };
		struct { char _p77[0x12C]; eMoveState m_nMoveState; };
		struct { char _p78[0x12C]; eMoveState m_eMoveState; };
		struct { char _p79[0x130]; int32 m_nStoredMoveState; };
		struct { char _p80[0x130]; int32 m_eStoredMoveState; };
		struct { char _p81[0x138]; eWaitState m_nWaitState; };
		struct { char _p82[0x13C]; uint32 m_nWaitTimer; };
		struct { char _p83[0x214]; char m_nPathDir; };
		struct { char _p84[0x214]; char m_nPathState; };
		struct { char _p85[0x234]; float m_fHealth; };
		struct { char _p86[0x238]; float m_fArmour; };
		struct { char _p87[0x254]; float m_fRotationCur; };
		struct { char _p88[0x418]; int m_nGetUpTimer; };
		struct { char _p89[0x258]; float m_fRotationDest; };
		struct { char _p90[0x260]; unsigned short m_vehDoor; };
		struct { char _p91[0x260]; unsigned short m_nEnterType; };
		struct { char _p92[0x264]; CPhysical *m_pCurrentPhysSurface; };
		struct { char _p93[0x264]; CPhysical *m_pCurPhysSurface; };
		struct { char _p94[0x274]; CEntity *m_pCurSurface; };
		struct { char _p95[0x278]; CVector m_vecSeekPos; };
		struct { char _p96[0x278]; CVector vecSeekVehicle; };
		struct { char _p97[0x284]; CEntity *m_pSeekTarget; };
		struct { char _p98[0x288]; CVehicle *m_pMyVehicle; };
		struct { char _p99[0x288]; CVehicle *m_pVehicle; };
		struct { char _p100[0x28C]; bool bInVehicle; };
		struct { char _p101[0x28C]; bool m_bInVehicle; };
		struct { char _p102[0x290]; float m_distanceToCountSeekDone; };
		struct { char _p103[0x290]; float m_fSeatPrecisionX; };
		struct { char _p104[0x2B4]; uint32 m_nPedType; };
		struct { char _p105[0x2B8]; CPedStats *m_pedStats; };
		struct { char _p106[0x2B8]; CPedStats *m_pPedStats; };
		struct { char _p107[0x2C4]; CEntity *m_fleeFrom; };
		struct { char _p108[0x2C4]; CEntity *m_pFleeFrom; };
		struct { char _p109[0x2C8]; uint32 m_fleeTimer; };
		struct { char _p110[0x2C8]; uint32 m_nFleeTimer; };
		struct { char _p111[0x2D8]; CEntity * m_pCollidingEntity; };
		struct { char _p112[0x2D8]; CEntity * m_pVehicleColliding; };
		struct { char _p113[0x2E8]; CWeapon m_weapons[10]; };
		struct { char _p114[0x2E8]; CWeapon m_aWeapons[10]; };
		struct { char _p115[0x3D8]; eWeaponType m_storedWeapon; };
		struct { char _p116[0x3D8]; eWeaponType m_nAtchStoredWep; };
		struct { char _p117[0x3E4]; unsigned char m_currentWeapon; };
		struct { char _p118[0x3E4]; unsigned char m_nCurrentWeapon; };
		struct { char _p119[0x3E8]; CEntity *m_pPointGunAt; };
		struct { char _p120[0x404]; CFire *m_pFire; };
		struct { char _p121[0x404]; CFire *m_pPedFire; };
		struct { char _p122[0x408]; CEntity * m_pLookTarget; };
		struct { char _p123[0x408]; CEntity * m_pPedFight; };
		struct { char _p124[0x40C]; float m_fLookDirection; };
		struct { char _p125[0x410]; int m_wepModelID; };
		struct { char _p126[0x410]; int m_nWepModelID; };
		struct { char _p127[0x414]; uint32 m_leaveCarTimer; };
		struct { char _p128[0x414]; uint32 m_nLeaveCarTimer; };
		struct { char _p129[0x420]; uint32 m_chatTimer; };
		struct { char _p130[0x420]; uint32 m_nStandardTimer; };
		struct { char _p131[0x424]; uint32 m_attackTimer; };
		struct { char _p132[0x424]; uint32 m_nAttackTimer; };
		struct { char _p133[0x42C]; uint32 m_carJackTimer; };
		struct { char _p134[0x42C]; uint32 m_nHitRecoverTimer; };
		struct { char _p135[0x430]; uint32 m_objectiveTimer; };
		struct { char _p136[0x430]; uint32 m_nObjectiveTimer; };
		struct { char _p137[0x44A]; int8 m_bodyPartBleeding; };
		struct { char _p138[0x44A]; int8 m_nBodyPartBleeding; };
		struct { char _p139[0x478]; int8 m_lastWepDam; };
		struct { char _p140[0x478]; int8 m_nLastDamWep; };
		struct { char _p141[0x480]; CEntity *m_attachedTo; };
		struct { char _p142[0x480]; CEntity *m_pAttachedTo; };
		struct { char _p143[0x484]; CVector m_vecAttachOffset; };
		struct { char _p144[0x4B8]; uint16 m_lastQueuedSound; };
		struct { char _p145[0x4B8]; uint16 m_wTalkTypeLast; };
		struct { char _p146[0x4BA]; unsigned short m_queuedSound; };
		struct { char _p147[0x4BA]; unsigned short m_wTalkType; };
	};
	static bool &bNastyLimbsCheat;
	auto AddInCarAnims(CVehicle *, bool) -> int;
	auto AddWeaponModel(int) -> void;
	auto AttachPedToEntity(CEntity *, CVector, uint16, float, eWeaponType) -> void;
	auto ClearAimFlag() -> void;
	auto ClearAnswerMobile() -> void;
	auto ClearAttack() -> void;
	auto ClearAttackByRemovingAnim() -> void;
	auto ClearFlee() -> void;
	auto ClearFollowPath() -> void;
	auto ClearLookFlag() -> void;
	auto ClearObjective() -> void;
	auto ClearWeapons() -> void;
	auto DeleteRwObject() -> void;
	auto DettachPedFromEntity() -> void;
	auto DyingOrDead() -> bool;
	auto EnteringCar() -> bool;
	auto GetLocalDirection(const CVector2D &) -> int;
	auto GetPedState() -> PedState;
	static auto GetPositionToOpenCarDoor(CVehicle *, uint32) -> CVector;
	static auto GetReloadAnim(CWeaponInfo *) -> AnimationId;
	auto GetWeapon() -> CWeapon *;
	auto GetWeapon(uint8) -> CWeapon &;
	auto GetWeaponSlot(eWeaponType) -> int;
	auto GiveWeapon(eWeaponType, uint32, bool = true) -> int32;
	auto GrantAmmo(eWeaponType, unsigned int) -> void;
	auto InVehicle() -> bool;
	auto InflictDamage(CEntity *, eWeaponType, float, ePedPieceTypes, uint8) -> bool;
	auto IsPedInControl() -> bool;
	auto IsPlayer() const -> bool;
	auto KillPedWithCar(CVehicle *, float) -> void;
	auto OnGround() -> bool;
	auto PositionAttachedPed() -> void;
	auto ReactToAttack(CEntity *) -> void;
	auto ReactToPointGun(CEntity *) -> void;
	auto RemoveInCarAnims() -> void;
	auto RemoveWeaponModel(int) -> void;
	auto Say(unsigned short) -> void;
	auto SetAimFlag(float) -> void;
	auto SetAmmo(eWeaponType, unsigned int) -> void;
	auto SetAnswerMobile() -> void;
	auto SetBeingDraggedFromCar(CVehicle *, unsigned int, bool) -> void;
	auto SetCarJack(CVehicle *) -> void;
	auto SetChat(CEntity *, unsigned int) -> void;
	auto SetCurrentWeapon(eWeaponType) -> void;
	auto SetCurrentWeapon(int) -> void;
	auto SetDead() -> void;
	auto SetDie(AnimationId = ANIM_STD_KO_FRONT, float = 4.0f, float = 0.0f) -> void;
	auto SetDuck(uint32, bool = false) -> void;
	auto SetEvasiveDive(CPhysical *, unsigned char) -> void;
	auto SetExitCar(CVehicle *, unsigned int) -> void;
	auto SetFall(int, AnimationId, uint8) -> void;
	auto SetFlee(const CVector2D &, int) -> void;
	auto SetFlee(CEntity *, int) -> void;
	auto SetIdle() -> void;
	auto SetInvestigateEvent(eEventType, CVector2D, float, unsigned short, float) -> void;
	auto SetLeader(CEntity *) -> void;
	auto SetLookFlag(float, bool, bool = false) -> void;
	auto SetLookTimer(int) -> void;
	auto SetModelIndex(uint32) -> void;
	auto SetMoveAnim() -> void;
	auto SetMoveState(eMoveState) -> void;
	auto SetObjective(eObjective) -> void;
	auto SetObjective(eObjective, CVector) -> void;
	auto SetObjective(eObjective, void *) -> void;
	auto SetPedPositionInCar() -> void;
	auto SetPedState(PedState) -> void;
	auto SetPedStats(ePedStats) -> void;
	auto SetWaitState(eWaitState, void *) -> void;
	auto SetWanderPath(char) -> void;
	auto SetWeaponLockOnTarget(CEntity *) -> void;
	auto StartFightDefend(unsigned char, unsigned char, unsigned char) -> void;
	auto StopNonPartialAnims() -> void;
	auto Teleport(CVector) -> void;
	auto TransformToNode(CVector &, int32) -> void;
	auto WarpPedIntoCar(CVehicle *) -> void;
	CPed() {}
};

struct CCivilianPed : CPed {
	union {
		char _size[0x54];
	};
	CCivilianPed(ePedType, unsigned int);
	CCivilianPed() {}
};

struct CClock {
	union {
		char _size[0x1];
	};
	static unsigned char &ms_nGameClockHours;
	static unsigned char &ms_nGameClockMinutes;
	static unsigned short &ms_nGameClockSeconds;
	static auto GetHours() -> uint8;
	static auto GetMinutes() -> uint8;
	static auto GetSeconds() -> int16;
	static auto SetGameClock(unsigned char, unsigned char) -> void;
	CClock() {}
};

struct CClumpModelInfo : CBaseModelInfo {
	union {
		char _size[0x8];
	};
	CClumpModelInfo() {}
};

struct CSphere {
	union {
		char _size[0x10];
		struct { CVector center; };
		struct { CVector m_vecCenter; };
		struct { char _p3[0xC]; float radius; };
		struct { char _p4[0xC]; float m_fRadius; };
	};
	CSphere() {}
};

struct CColModel {
	union {
		char _size[0x4C];
		struct { CSphere boundingSphere; };
		struct { CSphere m_colSphere; };
		struct { char _p3[0x10]; CBox boundingBox; };
		struct { char _p4[0x10]; CBox m_boundBox; };
		struct { char _p5[0x28]; int16 numSpheres; };
		struct { char _p6[0x28]; int16 m_nNumSpheres; };
		struct { char _p7[0x34]; CColSphere *spheres; };
		struct { char _p8[0x34]; CColSphere *m_pSpheres; };
	};
	CColModel() {}
};

struct CColPoint {
	union {
		char _size[0x28];
		struct { CVector point; };
		struct { CVector m_vecPoint; };
	};
	CColPoint();
};

struct CColSphere : CSphere {
	CColSphere() {}
};

struct CCollision {
	union {
		char _size[0x1];
	};
	static eLevelName &ms_collisionInMemory;
	static auto SortOutCollisionAfterLoad() -> void;
	CCollision() {}
};

struct CControllerState {
	union {
		char _size[0x2A];
		struct { short LeftStickX; };
		struct { char _p2[0x2]; short LeftStickY; };
		struct { char _p3[0x4]; short RightStickX; };
		struct { char _p4[0x8]; short LeftShoulder1; };
		struct { char _p5[0xA]; short LeftShoulder2; };
		struct { char _p6[0xC]; short RightShoulder1; };
		struct { char _p7[0xE]; short RightShoulder2; };
		struct { char _p8[0x14]; short DPadLeft; };
		struct { char _p9[0x16]; short DPadRight; };
		struct { char _p10[0x1C]; short Square; };
		struct { char _p11[0x1C]; short ButtonSquare; };
		struct { char _p12[0x1E]; short Triangle; };
		struct { char _p13[0x1E]; short ButtonTriangle; };
		struct { char _p14[0x20]; short Cross; };
		struct { char _p15[0x20]; short ButtonCross; };
		struct { char _p16[0x22]; short Circle; };
		struct { char _p17[0x22]; short ButtonCircle; };
		struct { char _p18[0x24]; short LeftShock; };
		struct { char _p19[0x24]; short ShockButtonL; };
		struct { char _p20[0x26]; short RightShock; };
		struct { char _p21[0x26]; short ShockButtonR; };
	};
	auto Clear() -> void;
	CControllerState() {}
};

struct CCopPed : CPed {
	union {
		char _size[0x38];
		struct { char _p1[0x8]; bool m_bIsInPursuit; };
		struct { char _p2[0x8]; bool field_5FC; };
		struct { char _p3[0x9]; bool m_bIsDisabledCop; };
		struct { char _p4[0x9]; bool field_5FD; };
		struct { char _p5[0xE]; bool m_bZoneDisabled; };
		struct { char _p6[0xE]; bool field_602; };
		struct { char _p7[0x18]; bool m_bThrowsSpikeTrap; };
		struct { char _p8[0x18]; bool bThrowsSpikeTrap; };
		struct { char _p9[0x2C]; CStinger *m_pStinger; };
	};
	CCopPed(eCopType, int32 = 0);
	auto ClearPursuit() -> void;
	auto SetArrestPlayer(CPed *) -> void;
	CCopPed() {}
};

struct CCoronas {
	union {
		char _size[0x1];
	};
	static auto RegisterCorona(uint32, uint8, uint8, uint8, uint8, const CVector &, float, float, unsigned char, int8, uint8, uint8, uint8, float, bool = false, float = 1.5f) -> void;
	CCoronas() {}
};

struct CCrane {
	union {
		char _size[0x7C];
		struct { char _p1[0x6C]; CVehicle * m_pVehiclePickedUp; };
		struct { char _p2[0x75]; uint8 m_nCraneState; };
		struct { char _p3[0x77]; bool m_bIsCrusher; };
	};
	CCrane() {}
};

struct CCranes {
	union {
		char _size[0x1];
	};
	static int32 &NumCranes;
	static CCrane (&aCranes)[8];
	CCranes() {}
};

struct CCredits {
	union {
		char _size[0x1];
	};
	static auto Start() -> void;
	static auto Stop() -> void;
	CCredits() {}
};

struct CCrimeBeingQd {
	union {
		char _size[0x1C];
		struct { eCrimeType m_nType; };
		struct { eCrimeType m_nCrimeType; };
	};
	CCrimeBeingQd() {}
};

struct CCutsceneMgr {
	union {
		char _size[0x1];
	};
	static uint32 &ms_cutsceneLoadStatus;
	static char (&ms_cutsceneName)[8];
	static CVector &ms_cutsceneOffset;
	static bool &ms_cutsceneProcessing;
	static bool &ms_loaded;
	static int &ms_numCutsceneObjs;
	static CCutsceneObject *(&ms_pCutsceneObjects)[50];
	static bool &ms_running;
	static bool &ms_useCutsceneShadows;
	static auto AttachObjectToBone(CObject *, CObject *, int) -> void;
	static auto AttachObjectToFrame(CObject *, CEntity *, const char *) -> void;
	static auto AttachObjectToParent(CObject *, CEntity *) -> void;
	static auto CoopEnsureAnim(const char *) -> void;
	static auto CreateCutsceneObject(int) -> CCutsceneObject *;
	static auto DeleteCutsceneData() -> void;
	static auto DisableCutsceneShadows() -> void;
	static auto FinishCutscene() -> void;
	static auto ForceStop() -> void;
	static auto GetCutsceneName() -> char *;
	static auto GetCutsceneObject(int) -> CCutsceneObject *;
	static auto GetCutsceneTimeInMilleseconds() -> int;
	static auto GetNumCutsceneObjs() -> int;
	static auto HasLoaded() -> bool;
	static auto IsCutsceneProcessing() -> bool;
	static auto IsRunning() -> bool;
	static auto LoadAnimationUncompressed(const char *) -> void;
	static auto LoadCutsceneData(const char *) -> void;
	static auto SetCutsceneAnim(const char *, CObject *) -> void;
	static auto SetCutsceneAnimToLoop(const char *) -> void;
	static auto SetCutsceneOffset(const CVector &) -> void;
	static auto StartCutsceneProcessing() -> void;
	static auto StopCutsceneProcessing() -> void;
	CCutsceneMgr() {}
};

struct CObject : CPhysical {
	ASI_MEMBERS_CObject
	union {
		char _size[0x74];
		struct { CMatrix m_objectMatrix; };
		struct { CMatrix m_matDummyInitial; };
		struct { char _p3[0x48]; float m_fUprootLimit; };
		struct { char _p4[0x48]; float m_fAttachForce; };
		struct { char _p5[0x4C]; int8 ObjectCreatedBy; };
		struct { char _p6[0x4C]; int8 m_nObjectType; };
		struct { char _p7[0x4D]; unsigned char bIsPickup : 1; };
		struct { char _p8[0x4D]; unsigned char : 4; unsigned char bGlassCracked : 1; };
		struct { char _p9[0x4D]; unsigned char : 5; unsigned char bGlassBroken : 1; };
		struct { char _p10[0x4D]; unsigned char : 6; unsigned char bHasBeenDamaged : 1; };
		struct { char _p11[0x58]; unsigned char m_nCollisionDamageEffect; };
		struct { char _p12[0x58]; unsigned char m_CollisionDamageType; };
		struct { char _p13[0x6C]; CEntity * m_pCollidingEntity; };
		struct { char _p14[0x6C]; CEntity * m_pContactPhysical; };
	};
	CObject(int, bool);
	auto ObjectDamage(float) -> void;
	CObject() {}
};

struct CCutsceneObject : CObject {
	union {
		char _size[0xC];
	};
	CCutsceneObject() {}
};

struct CDarkel {
	union {
		char _size[0x1];
	};
	static int &KillsNeeded;
	static int &ModelToKill;
	static int &ModelToKill2;
	static int &ModelToKill3;
	static int &ModelToKill4;
	static short &Status;
	static int &TimeLimit;
	static int &TimeOfFrenzyStart;
	static int &WeaponType;
	static char &bNeedHeadShot;
	static bool &bProperKillFrenzy;
	static bool &bStandardSoundAndMessages;
	static auto FrenzyOnGoing() -> bool;
	static auto ResetOnPlayerDeath() -> void;
	static auto StartFrenzy(eWeaponType, int, unsigned short, int, unsigned short *, int, int, int, bool, bool) -> void;
	CDarkel() {}
};

struct CDirectory {
	struct DirectoryInfo {
		union {
			char _size[0x20];
			struct { unsigned int offset; };
			struct { unsigned int m_nOffset; };
			struct { char _p3[0x4]; unsigned int size; };
			struct { char _p4[0x4]; unsigned int m_nSize; };
			struct { char _p5[0x8]; char name[24]; };
			struct { char _p6[0x8]; char m_szName[24]; };
		};
		DirectoryInfo() {}
	};
	union {
		char _size[0xC];
		struct { char _p1[0x4]; int32 maxEntries; };
		struct { char _p2[0x4]; int32 m_nCapacity; };
		struct { char _p3[0x8]; int32 numEntries; };
		struct { char _p4[0x8]; int32 m_nNumEntries; };
	};
	auto AddItem(const CDirectory::DirectoryInfo &) -> void;
	auto FindItem(const char *, uint32 &, uint32 &) -> bool;
	CDirectory() {}
};

struct CDraw {
	union {
		char _size[0x1];
	};
	static unsigned char &FadeBlue;
	static unsigned char &FadeGreen;
	static unsigned char &FadeRed;
	static unsigned char &FadeValue;
	static float &ms_fAspectRatio;
	static auto GetAspectRatio() -> float;
	CDraw() {}
};

struct CDummy : CEntity {
	union {
		char _size[0x4];
	};
	CDummy() {}
};

struct CDummyPed : CDummy {
	union {
		char _size[0x8];
	};
	CDummyPed() {}
};

struct CEmergencyPed : CPed {
	union {
		char _size[0x18];
		struct { char _p1[0x4]; EmergencyPedState m_nEmergencyPedState; };
		struct { char _p2[0x4]; EmergencyPedState field_5F8; };
		struct { char _p3[0x8]; CAccident * m_pAttendedAccident; };
		struct { char _p4[0x8]; CAccident * field_5FC; };
		struct { char _p5[0xC]; CFire * m_pAttendedFire; };
		struct { char _p6[0xC]; CFire * field_600; };
	};
	CEmergencyPed(unsigned int);
	CEmergencyPed() {}
};

struct CEntryInfoNode {
	union {
		char _size[0x14];
	};
	CEntryInfoNode() {}
};

struct CEventList {
	union {
		char _size[0x1];
	};
	static auto RegisterEvent(eEventType, eEventEntity, CEntity *, CPed *, int32) -> void;
	static auto ReportCrimeForEvent(eEventType, intptr, bool) -> void;
	CEventList() {}
};

struct CExplosion {
	union {
		char _size[0x38];
	};
	static auto AddExplosion(CEntity *, CEntity *, eExplosionType, const CVector &, uint32, bool = true) -> bool;
	CExplosion() {}
};

struct CFileMgr {
	union {
		char _size[0x1];
	};
	static char (&ms_dirName)[128];
	static char (&ms_rootDirName)[128];
	static auto ChangeDir(const char *) -> void;
	static auto CloseFile(int) -> int;
	static auto GetDirName() -> const char *;
	static auto GetRootDirName() -> char *;
	static auto OpenFile(const char *, const char *) -> int;
	static auto Read(int, const char *, ssize_t) -> size_t;
	static auto Seek(int, int, int) -> bool;
	static auto SetDir(const char *) -> void;
	CFileMgr() {}
};

struct CFire {
	union {
		char _size[0x30];
		struct { bool m_bIsOngoing; };
		struct { bool m_bActive; };
		struct { char _p3[0x4]; CVector m_vecPos; };
		struct { char _p4[0x4]; CVector m_vecPosition; };
		struct { char _p5[0x10]; CEntity *m_pEntity; };
		struct { char _p6[0x10]; CEntity *m_pEntityTarget; };
		struct { char _p7[0x14]; CEntity *m_pSource; };
		struct { char _p8[0x14]; CEntity *m_pEntityCreator; };
		struct { char _p9[0x18]; unsigned int m_nExtinguishTime; };
		struct { char _p10[0x18]; unsigned int m_nTimeToBurn; };
		struct { char _p11[0x24]; float m_fStrength; };
		struct { char _p12[0x24]; float m_fParticleSize; };
	};
	auto Extinguish() -> void;
	CFire() {}
};

struct CFireManager {
	union {
		char _size[0xAE4];
		struct { char _p1[0x4]; CFire m_aFires[40]; };
	};
	auto SetScriptFireAudio(int16, bool) -> void;
	auto StartFire(CVector, float, uint8) -> void;
	auto StartFire(CEntity *, CEntity *, float, uint8) -> CFire *;
	CFireManager() {}
};

struct CFont {
	union {
		char _size[0x1];
	};
	static auto GetStringWidth(wchar *, bool) -> float;
	static auto PrintString(float, float, wchar *) -> void;
	static auto SetBackgroundOff() -> void;
	static auto SetCentreOff() -> void;
	static auto SetCentreOn() -> void;
	static auto SetCentreSize(float) -> void;
	static auto SetColor(CRGBA) -> void;
	static auto SetFontStyle(short) -> void;
	static auto SetJustifyOff() -> void;
	static auto SetPropOn() -> void;
	static auto SetRightJustifyOff() -> void;
	static auto SetScale(float, float) -> void;
	CFont() {}
};

struct CGame {
	union {
		char _size[0x1];
	};
	static int &currArea;
	static eLevelName &currLevel;
	static bool &playingIntro;
	CGame() {}
};

struct CGameLogic {
	union {
		char _size[0x1];
	};
	static auto RestorePlayerStuffDuringResurrection(CPlayerPed *, CVector, float) -> void;
	CGameLogic() {}
};

struct CGarage {
	union {
		char _size[0xA8];
		struct { uint8 m_eGarageType; };
		struct { char _p2[0x1]; uint8 m_eGarageState; };
		struct { char _p3[0x8]; int32 m_nTargetModelIndex; };
		struct { char _p4[0xC]; CEntity * m_pDoor1; };
		struct { char _p5[0x19]; bool m_bRotatedDoor; };
		struct { char _p6[0x1C]; CVector2D m_vecCorner1; };
		struct { char _p7[0x24]; float m_fInfZ; };
		struct { char _p8[0x28]; CVector2D m_vDir1; };
		struct { char _p9[0x30]; CVector2D m_vDir2; };
		struct { char _p10[0x38]; float m_fSupZ; };
		struct { char _p11[0x3C]; float m_fDir1Len; };
		struct { char _p12[0x40]; float m_fDir2Len; };
		struct { char _p13[0x44]; float m_fInfX; };
		struct { char _p14[0x48]; float m_fSupX; };
		struct { char _p15[0x4C]; float m_fInfY; };
		struct { char _p16[0x50]; float m_fSupY; };
		struct { char _p17[0x54]; float m_fDoorPos; };
		struct { char _p18[0x58]; float m_fDoorHeight; };
		struct { char _p19[0x6C]; float m_fDoor1Z; };
		struct { char _p20[0x7C]; CVehicle * m_pTarget; };
	};
	auto GetGarageCenterX() -> float;
	auto GetGarageCenterY() -> float;
	auto IsAnyOtherCarTouchingGarage(CVehicle *) -> bool;
	auto IsEntityEntirelyInside3D(CEntity *, float) -> bool;
	auto IsEntityEntirelyOutside(CEntity *, float) -> bool;
	auto IsPointInsideGarage(CVector, float) -> bool;
	auto IsUsed() -> bool;
	auto UpdateCrusherAngle() -> void;
	auto UpdateDoorsHeight() -> void;
	CGarage() {}
};

struct CGarages {
	union {
		char _size[0x1];
	};
	static int32 (&CarTypesCollected)[4];
	static uint32 &NumGarages;
	static CGarage (&aGarages)[32];
	static bool &bCamShouldBeOutisde;
	static auto AddOne(float, float, float, float, float, float, float, float, uint8, int32) -> int16;
	static auto ChangeGarageType(int16, uint8, int32) -> void;
	static auto GivePlayerDetonator() -> void;
	static auto SetTargetCarForMissonGarage(int16, CVehicle *) -> void;
	static auto TriggerMessage(const char *, int16, uint16, int16) -> void;
	CGarages() {}
};

struct CGeneral {
	union {
		char _size[0x1];
	};
	static auto GetATanOfXY(float, float) -> float;
	static auto GetRadianAngleBetweenPoints(float, float, float, float) -> float;
	static auto GetRandomNumber() -> uint16;
	static auto GetRandomNumberInRange(int32, int32) -> int32;
	static auto GetRandomNumberInRange(float, float) -> float;
	static auto LimitRadianAngle(float) -> float;
	static auto faststrcmp(const char *, const char *) -> bool;
	static auto faststricmp(const char *, const char *) -> bool;
	CGeneral() {}
};

struct CGlass {
	union {
		char _size[0x1];
	};
	static auto WasGlassHitByBullet(CEntity *, CVector) -> void;
	static auto WindowRespondsToCollision(CEntity *, float, CVector, CVector, bool) -> void;
	CGlass() {}
};

struct CHeli : CVehicle {
	union {
		char _size[0xC0];
		struct { char _p1[0x20]; char m_heliStatus; };
		struct { char _p2[0x20]; char m_nHeliState; };
		struct { char _p3[0x84]; uint32 m_nBulletDamage; };
		struct { char _p4[0x84]; uint32 m_nDamagePoints; };
	};
	static CHeli *(&pHelis)[4];
	CHeli(int, unsigned char);
	static auto TestBulletCollision(CVector *, CVector *, CVector *, int) -> bool;
	static auto TestRocketCollision(CVector *) -> bool;
	CHeli() {}
};

struct CHud {
	union {
		char _size[0x1];
	};
	static wchar (&m_BigMessage)[6][128];
	static uint8 &m_HelpFor;
	static wchar (&m_HelpMessage)[256];
	static bool &m_HelpMessageDisplayForever;
	static bool &m_HelpMessageQuick;
	static wchar (&m_HelpMessageRaw)[256];
	static uint32 &m_HelpSeq;
	static bool &m_HideRadar;
	static short &m_ItemToFlash;
	static auto SetHelpMessage(wchar *, bool, bool = false) -> void;
	CHud() {}
};

struct CKeyboardState {
	union {
		char _size[0x270];
		struct { short F[12]; };
		struct { short FKeys[12]; };
		struct { char _p3[0x18]; short VK_KEYS[256]; };
		struct { char _p4[0x18]; short standardKeys[256]; };
		struct { char _p5[0x218]; short ESC; };
		struct { char _p6[0x218]; short esc; };
		struct { char _p7[0x22A]; short LEFT; };
		struct { char _p8[0x22A]; short left; };
		struct { char _p9[0x22C]; short RIGHT; };
		struct { char _p10[0x22C]; short right; };
		struct { char _p11[0x23C]; short ENTER; };
		struct { char _p12[0x23C]; short enter; };
		struct { char _p13[0x254]; short BACKSP; };
		struct { char _p14[0x254]; short back; };
		struct { char _p15[0x25A]; short EXTENTER; };
		struct { char _p16[0x25A]; short extenter; };
		struct { char _p17[0x25C]; short LSHIFT; };
		struct { char _p18[0x25C]; short lshift; };
		struct { char _p19[0x25E]; short RSHIFT; };
		struct { char _p20[0x25E]; short rshift; };
		struct { char _p21[0x262]; short LCTRL; };
		struct { char _p22[0x262]; short lctrl; };
		struct { char _p23[0x264]; short RCTRL; };
		struct { char _p24[0x264]; short rctrl; };
	};
	CKeyboardState() {}
};

struct CMenuManager {
	enum {  };
	ASI_MEMBERS_CMenuManager
	union {
		char _size[0x684];
		struct { char _p1[0x1C]; float m_PrefsLOD; };
		struct { char _p2[0x1C]; float m_fPrefsLOD; };
		struct { char _p3[0x22]; int8 m_PrefsUseWideScreen; };
		struct { char _p4[0x22]; int8 m_bPrefsUseWideScreen; };
		struct { char _p5[0x25]; int8 m_PrefsFrameLimiter; };
		struct { char _p6[0x25]; int8 m_bPrefsFrameLimiter; };
		struct { char _p7[0x30]; int m_nCurrOption; };
		struct { char _p8[0x30]; int m_nCurrentMenuEntry; };
		struct { char _p9[0x35]; bool m_bMenuMapActive; };
		struct { char _p10[0x35]; bool m_bDrawRadarOrMap; };
		struct { char _p11[0x38]; bool m_bMenuActive; };
		struct { char _p12[0xF8]; int m_nCurrScreen; };
		struct { char _p13[0xF8]; int m_nCurrentMenuPage; };
		struct { char _p14[0x100]; int m_nCurrSaveSlot; };
		struct { char _p15[0x100]; int m_nCurrentSaveSlot; };
	};
	auto DoSettingsBeforeStartingAGame() -> void;
	auto RequestFrontEndStartUp() -> void;
	CMenuManager() {}
};

struct tMessage {
	uint8 &Asi_m_nCoopFor() const;
	union {
		char _size[0x2C];
		struct { wchar * m_pText; };
		struct { char _p2[0x4]; uint16 m_nFlag; };
		struct { char _p3[0x8]; uint32 m_nTime; };
		struct { char _p4[0xC]; uint32 m_nStartTime; };
		struct { char _p5[0x10]; int32 m_nNumber[6]; };
		struct { char _p6[0x28]; wchar * m_pString; };
	};
	tMessage() {}
};

struct tBigMessage {
	union {
		char _size[0xB0];
		struct { tMessage m_Stack[4]; };
	};
	tBigMessage() {}
};

struct CMessages {
	union {
		char _size[0x1];
	};
	static tBigMessage (&BIGMessages)[6];
	static tMessage (&BriefMessages)[8];
	static auto AddBigMessage(wchar *, uint32, uint16) -> void;
	static auto AddBigMessageWithNumber(wchar *, uint32, uint16, int32, int32, int32, int32, int32, int32) -> void;
	static auto AddMessageJumpQ(wchar *, uint32, uint16) -> void;
	static auto AddMessageWithNumber(wchar *, uint32, uint16, int32, int32, int32, int32, int32, int32) -> void;
	static auto AddMessageWithString(wchar *, uint32, uint16, wchar *) -> void;
	static auto ClearSmallMessagesOnly() -> void;
	static auto ClearThisBigPrint(wchar *) -> void;
	static auto WideStringCopy(wchar *, wchar *, uint16) -> void;
	CMessages() {}
};

struct CMissionCleanup {
	union {
		char _size[0x194];
	};
	auto Init() -> void;
	auto Process() -> void;
	CMissionCleanup() {}
};

struct CModelInfo {
	union {
		char _size[0x1];
	};
	static CBaseModelInfo *(&ms_modelInfoPtrs)[6500];
	static auto AddPedModel(int) -> CPedModelInfo *;
	static auto GetModelInfo(const char *, int *) -> CBaseModelInfo *;
	static auto GetModelInfo(int) -> CBaseModelInfo *;
	static auto IsBikeModel(int) -> bool;
	static auto IsBoatModel(int) -> bool;
	static auto IsHeliModel(int) -> bool;
	CModelInfo() {}
};

struct CMouseControllerState {
	union {
		char _size[0x10];
		struct { bool LMB; };
		struct { bool lmb; };
		struct { char _p3[0x1]; bool RMB; };
		struct { char _p4[0x1]; bool rmb; };
		struct { char _p5[0x3]; bool WHEELUP; };
		struct { char _p6[0x3]; bool wheelUp; };
		struct { char _p7[0x4]; bool WHEELDN; };
		struct { char _p8[0x4]; bool wheelDown; };
		struct { char _p9[0x8]; float x; };
	};
	CMouseControllerState() {}
};

struct COnscreenCounterEntry {
	union {
		char _size[0x3C];
		struct { unsigned int m_nCounterOffset; };
		struct { unsigned int m_nVarId; };
		struct { char _p3[0x4]; char m_aCounterText[10]; };
		struct { char _p4[0x4]; char m_acDescriptionTextKey[10]; };
		struct { char _p5[0xE]; unsigned short m_nType; };
	};
	COnscreenCounterEntry() {}
};

struct COnscreenTimerEntry {
	union {
		char _size[0x3C];
		struct { unsigned int m_nClockOffset; };
		struct { unsigned int m_nVarId; };
		struct { char _p3[0x4]; char m_aClockText[10]; };
		struct { char _p4[0x4]; char m_acDescriptionTextKey[10]; };
	};
	COnscreenTimerEntry() {}
};

struct COnscreenTimer {
	union {
		char _size[0xF4];
		struct { COnscreenTimerEntry m_sClocks[1]; };
		struct { COnscreenTimerEntry m_aClocks[1]; };
		struct { char _p3[0x3C]; COnscreenCounterEntry m_sCounters[3]; };
		struct { char _p4[0x3C]; COnscreenCounterEntry m_aCounters[3]; };
		struct { char _p5[0xF1]; bool m_bDisabled; };
		struct { char _p6[0xF1]; bool m_bTimerFeezed; };
	};
	auto AddClock(unsigned int, char *, bool) -> void;
	auto AddCounter(unsigned int, unsigned short, char *, unsigned short) -> void;
	auto ClearCounter(unsigned int) -> void;
	auto Init() -> void;
	auto Process() -> void;
	COnscreenTimer(const COnscreenTimer &o) { memcpy((void *)this, &o, sizeof(*this)); }
	COnscreenTimer &operator=(const COnscreenTimer &o) { memcpy((void *)this, &o, sizeof(*this)); return *this; }
	COnscreenTimer() {}
};

struct CPad {
	enum { DRUNK_STEERING_BUFFER_SIZE = 10 };
	ASI_MEMBERS_CPad
	union {
		char _size[0x114];
		struct { CControllerState NewState; };
		struct { char _p2[0x2A]; CControllerState OldState; };
		struct { char _p3[0xEC]; short Mode; };
		struct { char _p4[0xF0]; uint16 DisablePlayerControls; };
		struct { char _p5[0xF3]; char bHornHistory[5]; };
		struct { char _p6[0xF8]; uint8 iCurrHornHistory; };
		struct { char _p7[0xFA]; char bApplyBrakes; };
	};
	static CKeyboardState &NewKeyState;
	static CMouseControllerState &NewMouseControllerState;
	static CKeyboardState &OldKeyState;
	auto AddToPCCheatString(char) -> void;
	auto ArePlayerControlsDisabled() -> bool;
	static auto CoopReplayCheat(const char *, bool = false) -> void;
	auto GetAccelerate() -> short;
	auto GetBrake() -> short;
	auto GetCarGunFired() -> bool;
	auto GetCarGunLeftRight() -> short;
	auto GetCarGunUpDown() -> short;
	auto GetExitVehicle() -> bool;
	auto GetFJustDown(int32) -> bool;
	auto GetHorn() -> bool;
	static auto GetPad(int) -> CPad *;
	auto GetTarget() -> bool;
	auto SetDisablePlayerControls(uint16) -> void;
	auto SetDrunkInputDelay(int) -> void;
	auto SetEnablePlayerControls(uint16) -> void;
	auto StartShake(short, unsigned char) -> void;
	CPad() {}
};

struct CPager {
	union {
		char _size[0x1];
	};
	auto AddMessage(wchar *, uint16, uint16, uint16) -> void;
	auto AddMessageWithNumber(wchar *, int32, int32, int32, int32, int32, int32, uint16, uint16, uint16) -> void;
	CPager() {}
};

struct CParticle {
	union {
		char _size[0x58];
	};
	static auto AddParticle(tParticleType, const CVector &, const CVector &, CEntity * = nil, float = 0.0f, int32 = 0, int32 = 0, int32 = 0, int32 = 0) -> CParticle *;
	CParticle() {}
};

struct CParticleObject : CPlaceable {
	union {
		char _size[0x3C];
		struct { char _p1[0xC]; uint32 m_nRemoveTimer; };
		struct { char _p2[0x10]; eParticleObjectType m_Type; };
		struct { char _p3[0x1C]; uint16 m_nState; };
		struct { char _p4[0x20]; CVector m_vecTarget; };
		struct { char _p5[0x30]; float m_fSize; };
		struct { char _p6[0x34]; CRGBA m_Color; };
		struct { char _p7[0x38]; uint8 m_bRemove; };
	};
	static auto AddObject(uint16, const CVector &, const CVector &, float, uint32, const RwRGBA &, uint8) -> CParticleObject *;
	static auto AddObject(uint16, const CVector &, uint8) -> CParticleObject *;
	auto RemoveObject() -> void;
	CParticleObject() {}
};

struct CPathNode {
	union {
		char _size[0x14];
		struct { char _p1[0x4]; short x; };
		struct { char _p2[0x4]; short m_wPosX; };
		struct { char _p3[0x6]; short y; };
		struct { char _p4[0x6]; short m_wPosY; };
		struct { char _p5[0x8]; short z; };
		struct { char _p6[0x8]; short m_wPosZ; };
		struct { char _p7[0xC]; short firstLink; };
		struct { char _p8[0xC]; short field_C; };
		struct { char _p9[0x10]; uint8 numLinks : 4; };
		struct { char _p10[0x10]; uint8 : 5; uint8 bDisabled : 1; };
	};
	auto GetPosition() -> CVector;
	auto GetX() -> float;
	auto GetY() -> float;
	auto GetZ() -> float;
	CPathNode() {}
};

struct CPathFind {
	union {
		char _size[0x5600C];
		struct { CPathNode m_pathNodes[9650]; };
		struct { char _p2[0x3A980]; uint16 m_connections[20400]; };
		struct { char _p3[0x537F0]; int32 m_numPathNodes; };
		struct { char _p4[0x537F4]; int32 m_numCarPathNodes; };
	};
	auto ConnectedNode(int) -> uint16;
	auto FindNodeClosestToCoors(CVector, uint8, float, bool = false, bool = false, bool = false, bool = false) -> int32;
	auto FindNodeOrientationForCarPlacement(int32) -> float;
	auto SwitchPedRoadsOffInArea(float, float, float, float, float, float, bool) -> void;
	auto SwitchRoadsOffInArea(float, float, float, float, float, float, bool) -> void;
	CPathFind() {}
};

struct CPedModelInfo : CClumpModelInfo {
	union {
		char _size[0x18];
		struct { unsigned int m_animGroup; };
		struct { unsigned int m_nAnigGroupId; };
		struct { char _p3[0x4]; ePedType m_pedType; };
		struct { char _p4[0x4]; ePedType m_nPedType; };
		struct { char _p5[0x8]; ePedStats m_pedStatType; };
		struct { char _p6[0x8]; ePedStats m_nPedStatType; };
		struct { char _p7[0xC]; unsigned int m_carsCanDrive; };
		struct { char _p8[0xC]; unsigned int m_nCarsCanDriveMask; };
	};
	CPedModelInfo() {}
};

struct CPedStats {
	union {
		char _size[0x34];
		struct { char _p1[0x30]; int16 m_flags; };
	};
	CPedStats() {}
};

struct CPedType {
	union {
		char _size[0x20];
		struct { uint32 m_flag; };
		struct { uint32 m_Type; };
	};
	static CPedType *(&ms_apPedType)[23];
	static auto GetFlag(int) -> uint32;
	CPedType() {}
};

struct CPhone {
	union {
		char _size[0x34];
		struct { CVector m_vecPos; };
		struct { char _p2[0x28]; CEntity * m_pEntity; };
		struct { char _p3[0x2C]; PhoneState m_nState; };
		struct { char _p4[0x30]; bool m_visibleToCam; };
		struct { char _p5[0x30]; bool m_bPlayerIsClose; };
	};
	CPhone(const CPhone &o) { memcpy((void *)this, &o, sizeof(*this)); }
	CPhone &operator=(const CPhone &o) { memcpy((void *)this, &o, sizeof(*this)); return *this; }
	CPhone() {}
};

struct CPhoneInfo {
	union {
		char _size[0xA30];
		struct { int m_nMax; };
		struct { int m_nTotalPhones; };
		struct { char _p3[0x4]; int m_nScriptPhonesMax; };
		struct { char _p4[0x4]; int m_nFirstFreeIndex; };
		struct { char _p5[0x8]; CPhone m_aPhones[50]; };
	};
	static bool &bDisplayingPhoneMessage;
	static bool &bPickingUpPhone;
	auto GrabPhone(float, float) -> int;
	auto SetPhoneMessage_Repeatedly(int, wchar *, wchar *, wchar *, wchar *, wchar *, wchar *) -> void;
	CPhoneInfo() {}
};

struct CPickup {
	union {
		char _size[0x34];
		struct { CVector m_vecPos; };
		struct { CVector vecPos; };
		struct { char _p3[0xC]; float m_fRevenue; };
		struct { char _p4[0xC]; float fStandProximity; };
		struct { char _p5[0x10]; CObject * m_pObject; };
		struct { char _p6[0x10]; CObject * pObject; };
		struct { char _p7[0x18]; unsigned int m_nQuantity; };
		struct { char _p8[0x18]; unsigned int dwPickupQuantity; };
		struct { char _p9[0x1C]; uint32 m_nTimer; };
		struct { char _p10[0x1C]; uint32 nTimer; };
		struct { char _p11[0x20]; unsigned short m_nMoneySpeed; };
		struct { char _p12[0x20]; unsigned short wMoneySpeed; };
		struct { char _p13[0x22]; short m_eModelIndex; };
		struct { char _p14[0x22]; short nModelId; };
		struct { char _p15[0x24]; unsigned short m_nIndex; };
		struct { char _p16[0x24]; unsigned short wUniqueId; };
		struct { char _p17[0x2E]; unsigned char m_eType; };
		struct { char _p18[0x2E]; unsigned char bPickupType; };
		struct { char _p19[0x2F]; bool m_bRemoved; };
		struct { char _p20[0x2F]; bool bRemoved; };
	};
	CPickup() {}
};

struct CPickups {
	union {
		char _size[0x1];
	};
	static CPickup (&aPickUps)[336];
	static auto AddToCollectedPickupsArray(int32) -> void;
	static auto GenerateNewOne(CVector, uint32, uint8, uint32, uint32 = 0, bool = false, char * = nil) -> int32;
	static auto ModelForWeapon(eWeaponType) -> int;
	static auto RemovePickUp(int) -> void;
	static auto WeaponForModel(int32) -> eWeaponType;
	CPickups() {}
};

struct CPlayerInfo {
	union {
		char _size[0x170];
		struct { CPlayerPed *m_pPed; };
		struct { char _p2[0x4]; CVehicle *m_pRemoteVehicle; };
		struct { char _p3[0xA0]; int m_nMoney; };
		struct { char _p4[0xA4]; int m_nVisibleMoney; };
		struct { char _p5[0xA4]; int m_nDisplayMoney; };
		struct { char _p6[0xA8]; int m_nCollectedPackages; };
		struct { char _p7[0xA8]; int m_nCollectablesCollected; };
		struct { char _p8[0xAC]; int m_nTotalPackages; };
		struct { char _p9[0xAC]; int m_nCollectablesTotal; };
		struct { char _p10[0xCC]; int8 m_WBState; };
		struct { char _p11[0xCC]; int8 m_nPlayerState; };
		struct { char _p12[0xD4]; bool m_bInRemoteMode; };
		struct { char _p13[0xD4]; bool m_bFadeAfterRemoteVehicleExplosion; };
		struct { char _p14[0x110]; int m_nLastTimeCarSpentOnTwoWheels; };
		struct { char _p15[0x110]; int field_110; };
		struct { char _p16[0x114]; float m_nLastDistanceCarTravelledOnTwoWheels; };
		struct { char _p17[0x114]; float field_114; };
		struct { char _p18[0x118]; int m_nLastTimeSpentOnWheelie; };
		struct { char _p19[0x118]; int field_118; };
		struct { char _p20[0x11C]; float m_nLastDistanceTravelledOnWheelie; };
		struct { char _p21[0x11C]; float field_11C; };
		struct { char _p22[0x120]; int m_nLastTimeSpentOnStoppie; };
		struct { char _p23[0x120]; int field_120; };
		struct { char _p24[0x124]; float m_nLastDistanceTravelledOnStoppie; };
		struct { char _p25[0x124]; float field_124; };
		struct { char _p26[0x138]; uint32 m_nHavocLevel; };
		struct { char _p27[0x138]; uint32 field_138; };
		struct { char _p28[0x140]; bool m_bInfiniteSprint; };
		struct { char _p29[0x141]; bool m_bFastReload; };
		struct { char _p30[0x142]; bool m_bFireproof; };
		struct { char _p31[0x142]; bool m_bFireProof; };
		struct { char _p32[0x143]; unsigned char m_nMaxHealth; };
		struct { char _p33[0x144]; unsigned char m_nMaxArmour; };
		struct { char _p34[0x145]; bool m_bGetOutOfJailFree; };
		struct { char _p35[0x146]; bool m_bGetOutOfHospitalFree; };
		struct { char _p36[0x147]; bool m_bDriveByAllowed; };
		struct { char _p37[0x147]; bool m_bCanDoDriveBy; };
	};
	auto BlowUpRCBuggy(bool) -> void;
	auto GetPos() -> const CVector &;
	auto MakePlayerSafe(bool) -> void;
	CPlayerInfo() {}
};

struct CPlayerPed : CPed {
	union {
		char _size[0xE4];
		struct { CWanted *m_pWanted; };
		struct { char _p2[0x4]; CCopPed *m_pArrestingCop; };
		struct { char _p3[0x8]; float m_fMoveSpeed; };
		struct { char _p4[0x18]; int8 m_nSelectedWepSlot; };
		struct { char _p5[0x20]; uint32 m_nHitAnimDelayTimer; };
		struct { char _p6[0x20]; uint32 m_nShotDelay; };
		struct { char _p7[0x24]; float m_fAttackButtonCounter; };
		struct { char _p8[0x28]; bool m_bHaveTargetSelected; };
		struct { char _p9[0x44]; unsigned char m_nDrunkenness; };
		struct { char _p10[0x45]; unsigned char m_nFadeDrunkenness; };
		struct { char _p11[0x47]; bool m_bAdrenalineActive; };
		struct { char _p12[0x47]; bool m_bAdrenaline; };
		struct { char _p13[0x49]; bool m_bCanBeDamaged; };
		struct { char _p14[0x49]; bool m_bDrunkVisualsWearOff; };
		struct { char _p15[0xCC]; float m_fFPSMoveHeading; };
	};
	CPlayerPed();
	auto MakeChangesForNewWeapon(int) -> void;
	auto SetWantedLevel(int) -> void;
	auto SetWantedLevelNoDrop(int) -> void;
};

struct CPointLights {
	union {
		char _size[0x1];
	};
	static auto AddLight(unsigned char, CVector, CVector, float, float, float, float, unsigned char, bool) -> void;
	CPointLights() {}
};

struct CPools {
	union {
		char _size[0x1];
	};
	static CPool<cAudioScriptObject> *&ms_pAudioScriptObjectPool;
	static CPool<CBuilding> *&ms_pBuildingPool;
	static CDummyPool *&ms_pDummyPool;
	static CPool<CEntryInfoNode> *&ms_pEntryInfoNodePool;
	static CPool<CObject, CCutsceneObject> *&ms_pObjectPool;
	static CPool<CPed, CPlayerPed> *&ms_pPedPool;
	static CPool<CPtrNode> *&ms_pPtrNodePool;
	static CPool<CTreadable> *&ms_pTreadablePool;
	static CPool<CVehicle, CAutomobile> *&ms_pVehiclePool;
	static auto GetAudioScriptObjectPool() -> CAudioScriptObjectPool *;
	static auto GetBuildingPool() -> CBuildingPool *;
	static auto GetDummyPool() -> CDummyPool *;
	static auto GetEntryInfoNodePool() -> CEntryInfoNodePool *;
	static auto GetObject(int) -> CObject *;
	static auto GetObjectPool() -> CObjectPool *;
	static auto GetObjectRef(CObject *) -> int;
	static auto GetPed(int) -> CPed *;
	static auto GetPedPool() -> CPedPool *;
	static auto GetPedRef(CPed *) -> int;
	static auto GetPtrNodePool() -> CCPtrNodePool *;
	static auto GetTreadablePool() -> CTreadablePool *;
	static auto GetVehicle(int) -> CVehicle *;
	static auto GetVehiclePool() -> CVehiclePool *;
	static auto GetVehicleRef(CVehicle *) -> int;
	CPools() {}
};

struct CPopulation {
	union {
		char _size[0x1];
	};
	static unsigned int &ms_nNumCop;
	static unsigned int &ms_nTotalMissionPeds;
	static auto AddPed(ePedType, uint32, const CVector &, int32 = 0) -> CPed *;
	static auto RemovePed(CPed *) -> void;
	CPopulation() {}
};

struct CProjectile : CObject {
	CProjectile() {}
};

struct CProjectileInfo {
	union {
		char _size[0x1C];
		struct { eWeaponType m_eWeaponType; };
		struct { eWeaponType nWeaponId; };
		struct { char _p3[0x4]; CEntity *m_pSource; };
		struct { char _p4[0x4]; CEntity *pSource; };
		struct { char _p5[0xC]; bool m_bInUse; };
		struct { char _p6[0xC]; bool bInUse; };
	};
	static CProjectile * (&ms_apProjectile)[32];
	static auto AddProjectile(CEntity *, eWeaponType, CVector, float) -> bool;
	static auto GetProjectileInfo(int) -> CProjectileInfo *;
	static auto IsProjectileInRange(float, float, float, float, float, float, bool) -> bool;
	CProjectileInfo() {}
};

struct CPtrList {
	union {
		char _size[0x4];
	};
	CPtrList() {}
};

struct CPtrNode {
	union {
		char _size[0xC];
	};
	CPtrNode() {}
};

struct CRadar {
	union {
		char _size[0x1];
	};
	static CSprite2d &CentreSprite;
	static sRadarTrace (&ms_RadarTrace)[75];
	static auto ChangeBlipBrightness(int, int) -> void;
	static auto ChangeBlipColour(int32, int32) -> void;
	static auto ChangeBlipScale(int, int) -> void;
	static auto ClearBlip(int) -> void;
	static auto GetActualBlipArrayIndex(int) -> int;
	static auto LimitRadarPoint(CVector2D &) -> float;
	static auto SetCoordBlip(eBlipType, CVector, uint32, eBlipDisplay) -> int32;
	static auto SetEntityBlip(eBlipType, int32, uint32, eBlipDisplay) -> int32;
	static auto SetShortRangeCoordBlip(eBlipType, CVector, uint32, eBlipDisplay) -> int32;
	static auto TransformRadarPointToScreenSpace(CVector2D &, const CVector2D &) -> void;
	static auto TransformRealWorldPointToRadarSpace(CVector2D &, const CVector2D &) -> void;
	CRadar() {}
};

struct CReference {
	union {
		char _size[0x8];
		struct { CReference * next; };
		struct { char _p2[0x4]; CEntity ** pentity; };
	};
	CReference() {}
};

struct CReferences {
	union {
		char _size[0x1];
	};
	static CReference *&pEmptyList;
	CReferences() {}
};

struct CRemote {
	union {
		char _size[0x1];
	};
	static auto GivePlayerRemoteControlledCar(float, float, float, float, uint16) -> void;
	static auto MakeRemoteCar(float, float, float, float, uint16) -> CAutomobile *;
	static auto PutPlayerInRemoteCar(CAutomobile *) -> void;
	static auto TakeRemoteControlledCarFromPlayer(bool = true) -> void;
	CRemote() {}
};

struct CRenderer {
	union {
		char _size[0x1];
	};
	static float &ms_lodDistScale;
	CRenderer() {}
};

struct CRestart {
	union {
		char _size[0x1];
	};
	static float (&HospitalRestartHeadings)[8];
	static CVector (&HospitalRestartPoints)[8];
	static unsigned short &NumberOfHospitalRestarts;
	static unsigned short &NumberOfPoliceRestarts;
	static unsigned char &OverrideHospitalLevel;
	static unsigned char &OverridePoliceStationLevel;
	static float (&PoliceRestartHeadings)[8];
	static CVector (&PoliceRestartPoints)[8];
	static auto AddHospitalRestartPoint(const CVector &, float) -> void;
	static auto AddPoliceRestartPoint(const CVector &, float) -> void;
	static auto CancelOverrideRestart() -> void;
	static auto OverrideNextRestart(const CVector &, float) -> void;
	CRestart() {}
};

struct CRopes {
	union {
		char _size[0x1];
	};
	static auto CreateRopeWithSwatComingDown(CVector) -> bool;
	static auto RegisterRope(uintptr, CVector, bool) -> bool;
	CRopes() {}
};

struct CRubbish {
	union {
		char _size[0x1];
	};
	static auto SetVisibility(bool) -> void;
	CRubbish() {}
};

struct CRunningScript {
	CoopScriptState &Asi_m_coop() const;
	union {
		char _size[0x88];
		struct { CRunningScript *next; };
		struct { CRunningScript *m_pNext; };
		struct { char _p3[0x8]; char m_abScriptName[8]; };
		struct { char _p4[0x8]; char m_szName[8]; };
		struct { char _p5[0x10]; uint32 m_nIp; };
		struct { char _p6[0x14]; int m_anStack[6]; };
		struct { char _p7[0x2C]; unsigned short m_nStackPointer; };
		struct { char _p8[0x2C]; unsigned short m_nSP; };
		struct { char _p9[0x30]; int32 m_anLocalVariables[18]; };
		struct { char _p10[0x78]; bool m_bIsActive; };
		struct { char _p11[0x79]; bool m_bCondResult; };
		struct { char _p12[0x7A]; bool m_bIsMissionScript; };
		struct { char _p13[0x7A]; bool m_bUseMissionCleanup; };
		struct { char _p14[0x7C]; uint32 m_nWakeTime; };
		struct { char _p15[0x80]; unsigned short m_nAndOrState; };
		struct { char _p16[0x80]; unsigned short m_nLogicalOp; };
		struct { char _p17[0x82]; bool m_bNotFlag; };
		struct { char _p18[0x85]; bool m_bMissionFlag; };
		struct { char _p19[0x85]; bool m_bIsMission; };
	};
	auto AddScriptToList(CRunningScript **) -> void;
	CRunningScript();
	auto CollectParameters(uint32 *, int16) -> void;
	auto GetNext() const -> CRunningScript *;
	auto ProcessOneCommand() -> char;
	auto ProcessOneCommandInner() -> int8;
	auto RemoveScriptFromList(CRunningScript **) -> void;
};

struct CScrollBar {
	union {
		char _size[0x60];
	};
	static int &TonightsEvent;
	CScrollBar() {}
};

struct CShadows {
	union {
		char _size[0x1];
	};
	static auto StoreShadowToBeRendered(uint8, CVector *, float, float, float, float, int16, uint8, uint8, uint8) -> void;
	CShadows() {}
};

struct CShotInfo {
	union {
		char _size[0x2C];
	};
	static auto AddShot(CEntity *, eWeaponType, CVector, CVector) -> bool;
	CShotInfo() {}
};

struct CSpecialFX {
	union {
		char _size[0x1];
	};
	static bool &bLiftCam;
	static bool &bVideoCam;
	CSpecialFX() {}
};

struct CSprite2d {
	union {
		char _size[0x4];
	};
	auto Delete() -> void;
	auto Draw(float, float, float, float, float, float, float, float, const CRGBA &) -> void;
	static auto Draw2DPolygon(float, float, float, float, float, float, float, float, const CRGBA &) -> void;
	static auto DrawRect(const CRect &, const CRGBA &) -> void;
	auto SetTexture(const char *) -> void;
	CSprite2d() {}
};

struct CStats {
	enum { TOTAL_BEST_POSITIONS = 1, TOTAL_HIGHEST_SCORES = 5, TOTAL_PROPERTIES = 15, TOTAL_FASTEST_TIMES = 23 };
	union {
		char _size[0x1];
	};
	static float &Assassinations;
	static float &AutoPaintingBudget;
	static int (&BestPositions)[1];
	static int32 &BestTimeBombDefusal;
	static int &BloodRingKills;
	static int &BloodRingTime;
	static int &CommercialPassed;
	static int &CriminalsCaught;
	static int &DaysPassed;
	static float &FashionBudget;
	static int (&FastestTimes)[23];
	static int &FiresExtinguished;
	static float &GarbagePickups;
	static int &HeadsPopped;
	static int &HighestLevelAmbulanceMission;
	static int &HighestLevelFireMission;
	static int &HighestLevelVigilanteMission;
	static int (&HighestScores)[5];
	static float &IceCreamSold;
	static int &IndustrialPassed;
	static char (&LastMissionPassedName)[8];
	static int &LivesSavedWithAmbulance;
	static float &LoanSharks;
	static int &MissionsGiven;
	static int &MissionsPassed;
	static int &MoneyMadeWithTaxi;
	static float &MovieStunts;
	static int &NoMoreHurricanes;
	static int &NumPropertyOwned;
	static int &NumberKillFrenziesPassed;
	static int &NumberOfUniqueJumpsFound;
	static int &PamphletMissionPassed;
	static int &PassengersDroppedOffWithTaxi;
	static int (&PedsKilledOfThisType)[23];
	static int &PeopleKilledByPlayer;
	static int &PhotosTaken;
	static float &PizzasDelivered;
	static float &ProgressMade;
	static float &PropertyBudget;
	static bool (&PropertyOwned)[15];
	static int &SafeHouseVisits;
	static float &ShootingRank;
	static float &StoresKnockedOff;
	static int &SuburbanPassed;
	static float &TopShootingRangeScore;
	static int &TotalNumberKillFrenzies;
	static int &TotalNumberMissions;
	static int &TotalNumberOfUniqueJumps;
	static float &TotalProgressInGame;
	static float &WeaponBudget;
	static auto LoadStats(unsigned char *, unsigned int) -> void;
	static auto SaveStats(unsigned char *, unsigned int *) -> void;
	CStats() {}
};

struct CStinger {
	union {
		char _size[0x234];
		struct { bool bIsDeployed; };
	};
	auto Deploy(CPed *) -> void;
	CStinger() {}
};

struct CStoredCollPoly {
	union {
		char _size[0x28];
	};
	CStoredCollPoly() {}
};

struct CStreaming {
	union {
		char _size[0x1];
	};
	static size_t &ms_memoryAvailable;
	static size_t &ms_memoryUsed;
	static CDirectory *&ms_pExtraObjectsDir;
	static int &ms_streamingBufferSize;
	static auto HasModelLoaded(int32) -> bool;
	static auto Info(int32) -> CStreamingInfo &;
	static auto HasSpecialCharLoaded(int) -> bool;
	static auto LoadAllRequestedModels(bool) -> void;
	static auto LoadScene(const CVector &) -> void;
	static auto LoadSceneCollision(const CVector &) -> void;
	static auto RemoveAnim(int32) -> void;
	static auto RemoveBuildingsNotInArea(int) -> char;
	static auto RemoveModel(int) -> void;
	static auto RemoveUnusedBigBuildings(eLevelName) -> void;
	static auto RemoveUnusedBuildings(eLevelName) -> void;
	static auto RequestAnim(int32, int32) -> void;
	static auto RequestIslands(eLevelName) -> void;
	static auto RequestModel(int, int) -> void;
	static auto RequestSpecialChar(int, const char *, int) -> void;
	static auto RequestSpecialModel(int32, const char *, int32) -> void;
	static auto SetMissionDoesntRequireModel(int) -> void;
	static auto SetMissionDoesntRequireSpecialChar(int) -> void;
	CStreaming() {}
};

struct CStreamingInfo {
	union {
		char _size[0x14];
		struct { char _p1[0x8]; unsigned char m_loadState; };
		struct { char _p2[0x8]; unsigned char m_nLoadState; };
		struct { char _p3[0x9]; unsigned char m_flags; };
		struct { char _p4[0x9]; unsigned char m_nFlags; };
		struct { char _p5[0xC]; unsigned int cdPosn; };
		struct { char _p6[0xC]; unsigned int m_nCdPosn; };
		struct { char _p7[0x10]; unsigned int cdSize; };
		struct { char _p8[0x10]; unsigned int m_nCdSize; };
	};
	auto GetCdPosnAndSize(uint32 &, uint32 &) -> bool;
	auto SetCdPosnAndSize(uint32, uint32) -> void;
	CStreamingInfo() {}
};

struct CText {
	union {
		char _size[0x468];
	};
	auto Get(const char *) -> wchar *;
	auto GetNameOfLoadedMissionText(char *) -> void;
	auto LoadMissionText(char *) -> void;
	CText() {}
};

struct CTheCarGenerators {
	union {
		char _size[0x1];
	};
	static CCarGenerator (&CarGeneratorArray)[185];
	CTheCarGenerators() {}
};

struct tBuildingSwap {
	union {
		char _size[0xC];
		struct { CBuilding * m_pBuilding; };
		struct { char _p2[0x4]; int32 m_nNewModel; };
		struct { char _p3[0x8]; int32 m_nOldModel; };
	};
	tBuildingSwap() {}
};

struct script_sphere_struct {
	union {
		char _size[0x18];
		struct { bool m_bInUse; };
		struct { char _p2[0x8]; CVector m_vecCenter; };
		struct { char _p3[0x14]; float m_fRadius; };
	};
	script_sphere_struct() {}
};

struct tUsedObject {
	union {
		char _size[0x1C];
		struct { char _p1[0x18]; int32 index; };
	};
	tUsedObject() {}
};

struct CTheScripts {
	union {
		char _size[0x1];
	};
	static tBuildingSwap (&BuildingSwapArray)[25];
	static uint8 &FailCurrentMission;
	static intro_script_rectangle (&IntroRectangles)[16];
	static intro_text_line (&IntroTextLines)[48];
	static CEntity * (&InvisibilitySettingArray)[20];
	static CMissionCleanup &MissionCleanUp;
	static int32 (&MultiScriptArray)[120];
	static unsigned short &NumberOfIntroRectanglesThisFrame;
	static uint32 &OnAMissionFlag;
	static uint8 &RiotIntensity;
	static unsigned char (&ScriptSpace)[260512];
	static script_sphere_struct (&ScriptSphereArray)[16];
	static CSprite2d (&ScriptSprites)[16];
	static tUsedObject (&UsedObjectArray)[220];
	static bool &bAlreadyRunningAMissionScript;
	static bool &bPlayerHasMetDebbieHarry;
	static bool &bPlayerIsInTheStatium;
	static CRunningScript *&pActiveScripts;
	static CRunningScript *&pIdleScripts;
	static auto AddScriptSphere(int32, CVector, float) -> int32;
	static auto AddToBuildingSwapArray(CBuilding *, int32, int32) -> void;
	static auto AddToInvisibilitySwapArray(CEntity *, bool) -> void;
	static auto ClearSpaceForMissionEntity(const CVector &, CEntity *) -> void;
	static auto DrawScriptSpheres() -> void;
	static auto GetPointerToScriptVariable(int32) -> int32 *;
	static auto GetSizeOfVariableSpace() -> int32;
	static auto HighlightImportantArea(uint32, float, float, float, float, float) -> void;
	static auto IsPlayerOnAMission() -> bool;
	static auto IsPlayerStopped(CPlayerInfo *) -> bool;
	static auto Read1ByteFromScript(uint32 *) -> int8;
	static auto Read2BytesFromScript(uint32 *) -> int16;
	static auto Read4BytesFromScript(uint32 *) -> int32;
	static auto RemoveScriptSphere(int32) -> void;
	static auto RemoveThisPed(CPed *) -> void;
	static auto StartNewScript(uint32) -> CRunningScript *;
	CTheScripts() {}
};

struct CTheZones {
	union {
		char _size[0x1];
	};
	static CZone (&NavigationZoneArray)[20];
	static eLevelName &m_CurrLevel;
	static auto FindNextZoneByLabelAndReturnIndex(char *, eZoneType) -> short;
	static auto FindSmallestNavigationZoneForPosition(const CVector *, bool, bool) -> CZone *;
	static auto FindZoneByLabelAndReturnIndex(char *, eZoneType) -> short;
	static auto GetLevelFromPosition(const CVector *) -> eLevelName;
	static auto GetNavigationZone(uint16) -> CZone *;
	static auto GetPointerForNavigationZoneIndex(ssize_t) -> CZone *;
	static auto PointLiesWithinZone(const CVector *, CZone *) -> bool;
	static auto SetZonePedInfo(uint16, uint8, int16, int16, int16, int16, int16, int16, int16, int16, int16, int16, int16) -> void;
	CTheZones() {}
};

struct CTimeCycle {
	union {
		char _size[0x1];
	};
	static int32 &m_ExtraColour;
	static int32 &m_bExtraColourOn;
	static int32 &m_nCurrentSkyTopBlue;
	static int32 &m_nCurrentSkyTopGreen;
	static int32 &m_nCurrentSkyTopRed;
	static auto GetSkyTopBlue() -> int32;
	static auto GetSkyTopGreen() -> int32;
	static auto GetSkyTopRed() -> int32;
	static auto StartExtraColour(int32, bool) -> void;
	static auto StopExtraColour(bool) -> void;
	CTimeCycle() {}
};

struct CTimer {
	union {
		char _size[0x1];
	};
	static unsigned int &m_FrameCounter;
	static int &m_snTimeInMilliseconds;
	static float &ms_fTimeScale;
	static float &ms_fTimeStep;
	static auto GetFrameCounter() -> const uint32 &;
	static auto GetTimeInMilliseconds() -> const uint32 &;
	static auto GetTimeScale() -> const float &;
	static auto GetTimeStep() -> const float &;
	static auto Resume() -> void;
	static auto SetTimeScale(float) -> void;
	static auto Stop() -> void;
	static auto Suspend() -> void;
	static auto StartUserPause() -> void;
	static auto EndUserPause() -> void;
	static auto Update() -> void;
	CTimer() {}
};

struct CTrafficLights {
	union {
		char _size[0x1];
	};
	static auto LightForCars1() -> uint8;
	static auto LightForCars2() -> uint8;
	static auto LightForPeds() -> uint8;
	CTrafficLights() {}
};

struct CTreadable : CBuilding {
	CTreadable() {}
};

struct CTxdStore {
	union {
		char _size[0x1];
	};
	static CPool<TxdDef> *&ms_pTxdPool;
	static auto AddRef(int) -> TxdDef *;
	static auto AddTxdSlot(const char *) -> int;
	static auto FindTxdSlot(const char *) -> int;
	static auto GetNumFreeSlots() -> int32;
	static auto LoadTxd(int, const char *) -> bool;
	static auto PopCurrentTxd() -> void;
	static auto PushCurrentTxd() -> void;
	static auto RemoveTxd(int) -> void;
	static auto SetCurrentTxd(int) -> void;
	CTxdStore() {}
};

struct CUserDisplay {
	union {
		char _size[0x1];
	};
	static COnscreenTimer &OnscnTimer;
	static CPager &Pager;
	CUserDisplay() {}
};

struct CVehicleModelInfo : CClumpModelInfo {
	union {
		char _size[0x144];
		struct { char _p1[0xC]; int32 m_vehicleType; };
		struct { char _p2[0xC]; int32 m_nVehicleType; };
		struct { char _p3[0x18]; int8 m_numDoors; };
		struct { char _p4[0x18]; int8 m_nNumDoors; };
		struct { char _p5[0x20]; CVector m_positions[5]; };
		struct { char _p6[0x20]; CVector m_avDummyPos[5]; };
	};
	auto GetFrontSeatPosn() -> const CVector &;
	static auto GetMaximumNumberOfPassengersFromNumberOfDoors(int) -> int;
	static auto SetComponentsToUse(int8, int8) -> void;
	CVehicleModelInfo() {}
};

struct CVisibilityPlugins {
	union {
		char _size[0x1];
	};
	static auto GetClumpAlpha(RpClump *) -> int;
	static auto SetClumpAlpha(RpClump *, int) -> void;
	CVisibilityPlugins() {}
};

struct CWanted {
	ASI_MEMBERS_CWanted
	union {
		char _size[0x210];
		struct { int32 m_nChaos; };
		struct { int32 m_nChaosLevel; };
		struct { char _p3[0x14]; float m_fCrimeSensitivity; };
		struct { char _p4[0x14]; float m_fMultiplier; };
		struct { char _p5[0x18]; unsigned char m_CurrentCops; };
		struct { char _p6[0x18]; unsigned char m_nCopsInPursuit; };
		struct { char _p7[0x1C]; int16 m_RoadblockDensity; };
		struct { char _p8[0x1C]; int16 m_nChanceOnRoadBlock; };
		struct { char _p9[0x1E]; uint8 m_bIgnoredByCops : 1; };
		struct { char _p10[0x1E]; uint8 : 1; uint8 m_bIgnoredByEveryone : 1; };
		struct { char _p11[0x1E]; uint8 : 2; uint8 m_bSwatRequired : 1; };
		struct { char _p12[0x1E]; uint8 : 3; uint8 m_bFbiRequired : 1; };
		struct { char _p13[0x1E]; uint8 : 4; uint8 m_bArmyRequired : 1; };
		struct { char _p14[0x20]; int32 m_nWantedLevel; };
		struct { char _p15[0x28]; CCrimeBeingQd m_aCrimes[16]; };
		struct { char _p16[0x28]; CCrimeBeingQd m_asCrimesBeingQd[16]; };
		struct { char _p17[0x1E8]; CCopPed *m_pCops[10]; };
		struct { char _p18[0x1E8]; CCopPed *m_apCopsInPursuit[10]; };
	};
	auto GetWantedLevel() -> int32;
	auto IsIgnored() -> bool;
	auto NumOfHelisRequired() -> int32;
	auto Reset() -> void;
	static auto SetMaximumWantedLevel(int) -> void;
	auto Update() -> void;
	CWanted() {}
};

struct CWaterCannon {
	enum { NUM_SEGMENTPOINTS = 16 };
	union {
		char _size[0x19C];
		struct { int32 m_nId; };
		struct { int32 m_pCreator; };
		struct { char _p3[0x18C]; unsigned char m_abUsed[16]; };
		struct { char _p4[0x18C]; unsigned char m_anSectionState[16]; };
	};
	CWaterCannon() {}
};

struct CWaterCannons {
	union {
		char _size[0x1];
	};
	static CWaterCannon (&aCannons)[3];
	static auto UpdateOne(unsigned int, CVector *, CVector *) -> void;
	CWaterCannons() {}
};

struct CWaterLevel {
	union {
		char _size[0x1];
	};
	static auto GetWaterLevel(float, float, float, float *, bool) -> bool;
	static auto GetWaterLevelNoWaves(float, float, float, float *) -> bool;
	CWaterLevel() {}
};

struct CWeaponInfo {
	union {
		char _size[0x64];
		struct { eWeaponFire m_eWeaponFire; };
		struct { char _p2[0x4]; float m_fRange; };
		struct { char _p3[0xC]; unsigned int m_nReload; };
		struct { char _p4[0x10]; int32 m_nAmountofAmmunition; };
		struct { char _p5[0x28]; CVector m_vecFireOffset; };
		struct { char _p6[0x34]; AssocGroupId m_AnimToPlay; };
		struct { char _p7[0x34]; AssocGroupId m_nAnimToPlay; };
		struct { char _p8[0x54]; int m_nModelId; };
		struct { char _p9[0x58]; int m_nModel2Id; };
		struct { char _p10[0x5C]; uint32 m_Flags; };
		struct { char _p11[0x60]; unsigned int m_nWeaponSlot; };
		struct { char _p12[0x60]; unsigned int m_WeaponSlot; };
	};
	static auto GetWeaponInfo(eWeaponType) -> CWeaponInfo *;
	auto IsFlagSet(uint32) const -> bool;
	CWeaponInfo() {}
};

struct CWeather {
	union {
		char _size[0x1];
	};
	static float &CloudCoverage;
	static float &Foggyness;
	static float &InterpolationValue;
	static bool &LightningBurst;
	static uint32 &LightningDuration;
	static bool &LightningFlash;
	static int &LightningFlashLastChange;
	static int &LightningStart;
	static short &NewWeatherType;
	static short &OldWeatherType;
	static float &Rain;
	static float &WetRoads;
	static int &WhenToPlayLightningSound;
	static float &Wind;
	static bool &bScriptsForceRain;
	static auto ForceWeatherNow(short) -> void;
	CWeather() {}
};

struct CWorld {
	union {
		char _size[0x1];
	};
	static unsigned char &PlayerInFocus;
	static CPlayerInfo (&Players)[1];
	static bool &bIncludeDeadPeds;
	static bool &bProcessCutsceneOnly;
	static CPtrList (&ms_bigBuildingsList)[3];
	static CEntity *&pIgnoreEntity;
	static auto Add(CEntity *) -> void;
	static auto ClearCarsFromArea(float, float, float, float, float, float) -> void;
	static auto ClearExcitingStuffFromArea(const CVector &, float, bool) -> void;
	static auto FindGroundZFor3DCoord(float, float, float, bool *) -> float;
	static auto FindGroundZForCoord(float, float) -> float;
	static auto FindObjectsOfTypeInRange(unsigned int, const CVector &, float, bool, short *, short, CEntity **, bool, bool, bool, bool, bool) -> void;
	static auto FindObjectsOfTypeInRangeSectorList(unsigned int, CPtrList &, const CVector &, float, bool, short *, short, CEntity **) -> void;
	static auto GetBigBuildingList(eLevelName) -> CPtrList &;
	static auto GetIsLineOfSightClear(const CVector &, const CVector &, bool, bool, bool, bool, bool, bool, bool = false) -> bool;
	static auto GetSectorIndexX(float) -> int;
	static auto GetSectorIndexY(float) -> int;
	static auto GetSectorX(float) -> float;
	static auto GetSectorY(float) -> float;
	static auto ProcessLineOfSight(const CVector &, const CVector &, CColPoint &, CEntity *&, bool, bool, bool, bool, bool, bool, bool = false, bool = false) -> bool;
	static auto ProcessVerticalLine(const CVector &, float, CColPoint &, CEntity *&, bool, bool, bool, bool, bool, bool, CStoredCollPoly *) -> bool;
	static auto Remove(CEntity *) -> void;
	static auto RemoveReferencesToDeletedObject(CEntity *) -> void;
	static auto SetPedsChoking(float, float, float, float, CEntity *) -> void;
	static auto StopAllLawEnforcersInTheirTracks() -> void;
	static auto TestSphereAgainstWorld(CVector, float, CEntity *, bool, bool, bool, bool, bool, bool) -> CEntity *;
	static auto UseDetonator(CEntity *) -> void;
	CWorld() {}
};

struct CZone {
	union {
		char _size[0x38];
		struct { char name[8]; };
	};
	auto GetTranslatedName() -> wchar *;
	CZone() {}
};

struct C_PcSave {
	union {
		char _size[0x4];
		struct { eSaveStatus nErrorCode; };
	};
	auto PopulateSlotInfo() -> void;
	auto SaveSlot(int) -> char;
	C_PcSave() {}
};

struct CoopScriptState {
	union {
		char _size[0x10];
		struct { uint8 player; };
		struct { char _p2[0x1]; uint8 car; };
		struct { char _p3[0x2]; bool stuntTurn; };
		struct { char _pg[0x3]; uint8 guestNo; };	// whose context it runs in (coop_multi.cpp), 0 the first guest
		struct { char _p4[0x4]; uint32 guestOnlyIp; };
		struct { char _p5[0x8]; uint32 guestOnlyFrame; };
		struct { char _p6[0xC]; bool guestLocate; };
		struct { char _p7[0xD]; bool sceneStart; };
	};
	CoopScriptState() {}
};

struct GlobalScene {
	union {
		char _size[0x8];
		struct { char _p1[0x4]; RwCamera *camera; };
		struct { char _p2[0x4]; RwCamera *m_pCamera; };
	};
	GlobalScene() {}
};

struct RtQuat {
	union {
		char _size[0x10];
		struct { RwV3d imag; };
		struct { char _p2[0xC]; RwReal real; };
	};
	RtQuat(const RtQuat &o) { memcpy((void *)this, &o, sizeof(*this)); }
	RtQuat &operator=(const RtQuat &o) { memcpy((void *)this, &o, sizeof(*this)); return *this; }
	RtQuat() {}
};

struct RpHAnimStdInterpFrame {
	union {
		char _size[0x24];
		struct { char _p1[0x8]; RtQuat q; };
	};
	RpHAnimStdInterpFrame() {}
};

struct RsGlobalType {
	union {
		char _size[0x44];
		struct { char _p1[0x4]; RwInt32 width; };
		struct { char _p2[0x8]; RwInt32 height; };
		struct { char _p3[0xC]; RwInt32 maximumWidth; };
		struct { char _p4[0xC]; RwInt32 screenWidth; };
		struct { char _p5[0x10]; RwInt32 maximumHeight; };
		struct { char _p6[0x10]; RwInt32 screenHeight; };
		struct { char _p7[0x14]; RwInt32 maxFPS; };
	};
	RsGlobalType() {}
};

struct TxdDef {
	union {
		char _size[0x1C];
	};
	TxdDef() {}
};

struct cAudioCollision {
	union {
		char _size[0x28];
		struct { CEntity * m_pEntity1; };
		struct { char _p2[0x4]; CEntity * m_pEntity2; };
		struct { char _p3[0x10]; float m_fIntensity2; };
		struct { char _p4[0x14]; CVector m_vecPosition; };
	};
	cAudioCollision() {}
};

struct cAudioCollisionManager {
	union {
		char _size[0x354];
		struct { char _p1[0x190]; cAudioCollision m_asCollisions2[10]; };
	};
	cAudioCollisionManager() {}
};

struct tSound {
	union {
		char _size[0x5C];
		struct { int m_nEntityIndex; };
		struct { char _p2[0x8]; unsigned int m_nSampleIndex; };
		struct { char _p3[0x18]; unsigned char m_nVolume; };
		struct { char _p4[0x20]; unsigned int m_nLoopCount; };
		struct { char _p5[0x3C]; CVector m_vecPos; };
	};
	tSound() {}
};

struct tAudioEntity {
	union {
		char _size[0x28];
		struct { eAudioType m_nType; };
		struct { char _p2[0x4]; void * m_pEntity; };
	};
	tAudioEntity() {}
};

struct cAudioManager {
	union {
		char _size[0x5558];
		struct { char _p1[0x14F0]; tSound m_asActiveSamples[27]; };
		struct { char _p2[0x1F10]; tAudioEntity m_asAudioEntities[250]; };
		struct { char _p3[0x51A0]; cAudioCollisionManager m_sCollisionManager; };
	};
	cAudioManager() {}
};

struct cAudioScriptObject {
	ASI_MEMBERS_cAudioScriptObject
	union {
		char _size[0x14];
		struct { int16 AudioId; };
		struct { int16 m_nEventId; };
		struct { char _p3[0x4]; CVector Posn; };
		struct { char _p4[0x4]; CVector m_vecPosition; };
		struct { char _p5[0x10]; int AudioEntity; };
		struct { char _p6[0x10]; int m_nStatusIndex; };
	};
	cAudioScriptObject();
};

struct cDMAudio {
	union {
		char _size[0x1];
	};
	auto ChangeMusicMode(uint8) -> void;
	auto ClearMissionAudio(unsigned char) -> void;
	auto CreateLoopingScriptObject(cAudioScriptObject *) -> int32;
	auto CreateOneShotScriptObject(cAudioScriptObject *) -> void;
	auto DestroyLoopingScriptObject(int32) -> void;
	auto IsAudioInitialised() -> bool8;
	auto PlayFrontEndSound(unsigned short, unsigned int) -> void;
	auto PlayFrontEndTrack(uint32, bool8) -> void;
	auto PlayLoadedMissionAudio(unsigned char) -> void;
	auto PlayOneShot(int, unsigned short, float) -> void;
	auto PlayPreloadedCutSceneMusic() -> void;
	auto PlayRadioAnnouncement(uint32) -> void;
	auto PlaySuspectLastSeen(float, float, float) -> void;
	auto PreloadMissionAudio(unsigned char, const char *) -> void;
	auto ReportCrime(eCrimeType, const CVector &) -> void;
	auto SetEffectsFadeVol(unsigned char) -> void;
	auto SetMissionAudioLocation(uint8, float, float, float) -> void;
	auto SetMusicFadeVol(unsigned char) -> void;
	auto SetPlayersMood(uint8, uint32) -> void;
	auto SetRadioChannel(uint32, int32) -> void;
	auto ShutUpPlayerTalking(bool8) -> void;
	auto StopCutSceneMusic() -> void;
	cDMAudio() {}
};

struct cMusicManager {
	union {
		char _size[0x39CC];
	};
	auto RadioPosNow(uint8) -> uint32;
	auto RetuneToCar() -> void;
	auto SyncRadioPosition(uint8, uint32) -> void;
	cMusicManager() {}
};

struct intro_script_rectangle {
	union {
		char _size[0x18];
		struct { bool m_bIsUsed; };
		struct { bool isUsed; };
		struct { char _p3[0x1]; bool m_bBeforeFade; };
		struct { char _p4[0x1]; bool drawBeforeFade; };
		struct { char _p5[0x2]; short m_nTextureId; };
		struct { char _p6[0x2]; short spriteIdx; };
		struct { char _p7[0x4]; CRect m_sRect; };
		struct { char _p8[0x4]; CRect rect; };
		struct { char _p9[0x14]; CRGBA m_sColor; };
		struct { char _p10[0x14]; CRGBA color; };
	};
	intro_script_rectangle() {}
};

struct intro_text_line {
	union {
		char _size[0xF4];
		struct { float m_fScaleX; };
		struct { float letterWidth; };
		struct { char _p3[0x4]; float m_fScaleY; };
		struct { char _p4[0x4]; float letterHeight; };
		struct { char _p5[0x8]; CRGBA m_sColor; };
		struct { char _p6[0x8]; CRGBA color; };
		struct { char _p7[0xC]; bool m_bJustify; };
		struct { char _p8[0xC]; bool justify; };
		struct { char _p9[0xD]; bool m_bCentered; };
		struct { char _p10[0xD]; bool centered; };
		struct { char _p11[0xE]; bool m_bBackground; };
		struct { char _p12[0xE]; bool withBackground; };
		struct { char _p13[0xF]; bool m_bBackgroundOnly; };
		struct { char _p14[0xF]; bool backgroundOnly; };
		struct { char _p15[0x10]; float m_fWrapX; };
		struct { char _p16[0x10]; float wrapWidth; };
		struct { char _p17[0x14]; float m_fCenterSize; };
		struct { char _p18[0x14]; float centerWidth; };
		struct { char _p19[0x18]; CRGBA m_sBackgroundColor; };
		struct { char _p20[0x18]; CRGBA backgroundBoxColor; };
		struct { char _p21[0x1C]; bool m_bTextProportional; };
		struct { char _p22[0x1C]; bool proportional; };
		struct { char _p23[0x1D]; bool m_bTextBeforeFade; };
		struct { char _p24[0x1D]; bool drawBeforeFade; };
		struct { char _p25[0x1E]; bool m_bRightJustify; };
		struct { char _p26[0x1E]; bool rightJustify; };
		struct { char _p27[0x20]; int m_nFont; };
		struct { char _p28[0x20]; int font; };
		struct { char _p29[0x24]; float m_fAtX; };
		struct { char _p30[0x24]; float xPosition; };
		struct { char _p31[0x28]; float m_fAtY; };
		struct { char _p32[0x28]; float yPosition; };
		struct { char _p33[0x2C]; wchar m_Text[100]; };
		struct { char _p34[0x2C]; wchar text[100]; };
	};
	auto Reset() -> void;
	intro_text_line() {}
};

struct sRadarTrace {
	union {
		char _size[0x38];
		struct { unsigned int m_nColor; };
		struct { unsigned int m_nColour; };
		struct { char _p3[0x4]; unsigned int m_eBlipType; };
		struct { char _p4[0x4]; unsigned int m_nBlipType; };
		struct { char _p5[0x8]; int m_nEntityHandle; };
		struct { char _p6[0xC]; CVector m_vec2DPos; };
		struct { char _p7[0x18]; CVector m_vecPos; };
		struct { char _p8[0x24]; unsigned short m_BlipIndex; };
		struct { char _p9[0x24]; unsigned short m_nBlipIndex; };
		struct { char _p10[0x26]; bool m_bDim; };
		struct { char _p11[0x27]; bool m_bInUse; };
		struct { char _p12[0x28]; bool m_bShortRange; };
		struct { char _p13[0x2C]; float m_Radius; };
		struct { char _p14[0x2C]; float m_fSphereRadius; };
		struct { char _p15[0x30]; int16 m_wScale; };
		struct { char _p16[0x30]; int16 m_nBlipSize; };
		struct { char _p17[0x32]; unsigned short m_eBlipDisplay; };
		struct { char _p18[0x32]; unsigned short m_nBlipDisplay; };
		struct { char _p19[0x34]; unsigned short m_eRadarSprite; };
		struct { char _p20[0x34]; unsigned short m_nRadarSprite; };
	};
	sRadarTrace() {}
};

struct tHandlingData {
	union {
		char _size[0xDC];
		struct { char _p1[0x4]; float fMass; };
		struct { char _p2[0xC]; float fTurnMass; };
		struct { char _p3[0xCC]; unsigned int Flags; };
		struct { char _p4[0xCC]; unsigned int uFlags; };
	};
	tHandlingData() {}
};

typedef AnimAssocDefinition CAnimationStyleDescriptor;
typedef GlobalScene CScene;
typedef intro_script_rectangle tScriptRectangle;
typedef intro_text_line tScriptText;
typedef sRadarTrace tRadarTrace;

static_assert(offsetof(AnimAssocDefinition, blockName) == 0x4, "AnimAssocDefinition::blockName");
static_assert(sizeof(((AnimAssocDefinition *)0)->blockName) == 4, "AnimAssocDefinition::blockName: plugin-sdk's size");
static_assert(offsetof(AnimAssocDefinition, numAnims) == 0xC, "AnimAssocDefinition::numAnims");
static_assert(offsetof(AnimAssocDefinition, animsCount) == 0xC, "AnimAssocDefinition::animsCount");
static_assert(offsetof(AnimAssocDefinition, animDescs) == 0x14, "AnimAssocDefinition::animDescs");
static_assert(sizeof(((AnimAssocDefinition *)0)->animDescs) == 4, "AnimAssocDefinition::animDescs: plugin-sdk's size");
static_assert(offsetof(AnimAssocDefinition, animDesc) == 0x14, "AnimAssocDefinition::animDesc");
static_assert(sizeof(((AnimAssocDefinition *)0)->animDesc) == 4, "AnimAssocDefinition::animDesc: plugin-sdk's size");
static_assert(sizeof(AnimAssocDefinition) == 0x18, "AnimAssocDefinition");
static_assert(offsetof(AnimAssocDesc, animId) == 0x0, "AnimAssocDesc::animId");
static_assert(sizeof(AnimAssocDesc) == 0x8, "AnimAssocDesc");
static_assert(offsetof(AnimBlendFrameData, hanimFrame) == 0x10, "AnimBlendFrameData::hanimFrame");
static_assert(sizeof(((AnimBlendFrameData *)0)->hanimFrame) == 4, "AnimBlendFrameData::hanimFrame: plugin-sdk's size");
static_assert(offsetof(AnimBlendFrameData, m_pFrame) == 0x10, "AnimBlendFrameData::m_pFrame");
static_assert(sizeof(((AnimBlendFrameData *)0)->m_pFrame) == 4, "AnimBlendFrameData::m_pFrame: plugin-sdk's size");
static_assert(offsetof(AnimBlendFrameData, nodeID) == 0x14, "AnimBlendFrameData::nodeID");
static_assert(sizeof(((AnimBlendFrameData *)0)->nodeID) == 4, "AnimBlendFrameData::nodeID: plugin-sdk's size");
static_assert(offsetof(AnimBlendFrameData, m_nNodeId) == 0x14, "AnimBlendFrameData::m_nNodeId");
static_assert(sizeof(((AnimBlendFrameData *)0)->m_nNodeId) == 4, "AnimBlendFrameData::m_nNodeId: plugin-sdk's size");
static_assert(sizeof(AnimBlendFrameData) == 0x18, "AnimBlendFrameData");
static_assert(offsetof(CMatrix, rx) == 0x0, "CMatrix::rx");
static_assert(offsetof(CMatrix, fx) == 0x10, "CMatrix::fx");
static_assert(offsetof(CMatrix, ux) == 0x20, "CMatrix::ux");
static_assert(offsetof(CMatrix, px) == 0x30, "CMatrix::px");
static_assert(offsetof(CMatrix, py) == 0x34, "CMatrix::py");
static_assert(offsetof(CMatrix, pz) == 0x38, "CMatrix::pz");
static_assert(sizeof(CMatrix) == 0x48, "CMatrix");
static_assert(offsetof(C3dMarker, m_Matrix) == 0x0, "C3dMarker::m_Matrix");
static_assert(offsetof(C3dMarker, m_pAtomic) == 0x48, "C3dMarker::m_pAtomic");
static_assert(offsetof(C3dMarker, m_nType) == 0x50, "C3dMarker::m_nType");
static_assert(offsetof(C3dMarker, m_bIsUsed) == 0x52, "C3dMarker::m_bIsUsed");
static_assert(offsetof(C3dMarker, m_nIdentifier) == 0x54, "C3dMarker::m_nIdentifier");
static_assert(sizeof(C3dMarker) == 0x78, "C3dMarker");
static_assert(sizeof(C3dMarkers) == 0x1, "C3dMarkers");
static_assert(offsetof(CAnimBlendAssocGroup, assocList) == 0x4, "CAnimBlendAssocGroup::assocList");
static_assert(sizeof(((CAnimBlendAssocGroup *)0)->assocList) == 4, "CAnimBlendAssocGroup::assocList: plugin-sdk's size");
static_assert(offsetof(CAnimBlendAssocGroup, m_pAssociations) == 0x4, "CAnimBlendAssocGroup::m_pAssociations");
static_assert(sizeof(((CAnimBlendAssocGroup *)0)->m_pAssociations) == 4, "CAnimBlendAssocGroup::m_pAssociations: plugin-sdk's size");
static_assert(offsetof(CAnimBlendAssocGroup, numAssociations) == 0x8, "CAnimBlendAssocGroup::numAssociations");
static_assert(sizeof(((CAnimBlendAssocGroup *)0)->numAssociations) == 4, "CAnimBlendAssocGroup::numAssociations: plugin-sdk's size");
static_assert(offsetof(CAnimBlendAssocGroup, m_nNumAnimations) == 0x8, "CAnimBlendAssocGroup::m_nNumAnimations");
static_assert(sizeof(((CAnimBlendAssocGroup *)0)->m_nNumAnimations) == 4, "CAnimBlendAssocGroup::m_nNumAnimations: plugin-sdk's size");
static_assert(offsetof(CAnimBlendAssocGroup, firstAnimId) == 0xC, "CAnimBlendAssocGroup::firstAnimId");
static_assert(offsetof(CAnimBlendAssocGroup, m_nIdOffset) == 0xC, "CAnimBlendAssocGroup::m_nIdOffset");
static_assert(sizeof(CAnimBlendAssocGroup) == 0x14, "CAnimBlendAssocGroup");
static_assert(offsetof(CAnimBlendAssociation, groupId) == 0xE, "CAnimBlendAssociation::groupId");
static_assert(sizeof(((CAnimBlendAssociation *)0)->groupId) == 2, "CAnimBlendAssociation::groupId: plugin-sdk's size");
static_assert(offsetof(CAnimBlendAssociation, m_nAnimGroup) == 0xE, "CAnimBlendAssociation::m_nAnimGroup");
static_assert(sizeof(((CAnimBlendAssociation *)0)->m_nAnimGroup) == 2, "CAnimBlendAssociation::m_nAnimGroup: plugin-sdk's size");
static_assert(offsetof(CAnimBlendAssociation, hierarchy) == 0x14, "CAnimBlendAssociation::hierarchy");
static_assert(offsetof(CAnimBlendAssociation, m_pHierarchy) == 0x14, "CAnimBlendAssociation::m_pHierarchy");
static_assert(offsetof(CAnimBlendAssociation, blendAmount) == 0x18, "CAnimBlendAssociation::blendAmount");
static_assert(offsetof(CAnimBlendAssociation, m_fBlendAmount) == 0x18, "CAnimBlendAssociation::m_fBlendAmount");
static_assert(offsetof(CAnimBlendAssociation, blendDelta) == 0x1C, "CAnimBlendAssociation::blendDelta");
static_assert(offsetof(CAnimBlendAssociation, m_fBlendDelta) == 0x1C, "CAnimBlendAssociation::m_fBlendDelta");
static_assert(offsetof(CAnimBlendAssociation, currentTime) == 0x20, "CAnimBlendAssociation::currentTime");
static_assert(offsetof(CAnimBlendAssociation, m_fCurrentTime) == 0x20, "CAnimBlendAssociation::m_fCurrentTime");
static_assert(offsetof(CAnimBlendAssociation, speed) == 0x24, "CAnimBlendAssociation::speed");
static_assert(offsetof(CAnimBlendAssociation, m_fSpeed) == 0x24, "CAnimBlendAssociation::m_fSpeed");
static_assert(offsetof(CAnimBlendAssociation, animId) == 0x2C, "CAnimBlendAssociation::animId");
static_assert(offsetof(CAnimBlendAssociation, m_nAnimId) == 0x2C, "CAnimBlendAssociation::m_nAnimId");
static_assert(offsetof(CAnimBlendAssociation, flags) == 0x2E, "CAnimBlendAssociation::flags");
static_assert(sizeof(((CAnimBlendAssociation *)0)->flags) == 2, "CAnimBlendAssociation::flags: plugin-sdk's size");
static_assert(offsetof(CAnimBlendAssociation, m_nFlags) == 0x2E, "CAnimBlendAssociation::m_nFlags");
static_assert(sizeof(((CAnimBlendAssociation *)0)->m_nFlags) == 2, "CAnimBlendAssociation::m_nFlags: plugin-sdk's size");
static_assert(offsetof(CAnimBlendAssociation, callbackType) == 0x30, "CAnimBlendAssociation::callbackType");
static_assert(sizeof(((CAnimBlendAssociation *)0)->callbackType) == 4, "CAnimBlendAssociation::callbackType: plugin-sdk's size");
static_assert(offsetof(CAnimBlendAssociation, m_nCallbackType) == 0x30, "CAnimBlendAssociation::m_nCallbackType");
static_assert(sizeof(((CAnimBlendAssociation *)0)->m_nCallbackType) == 4, "CAnimBlendAssociation::m_nCallbackType: plugin-sdk's size");
static_assert(offsetof(CAnimBlendAssociation, callback) == 0x34, "CAnimBlendAssociation::callback");
static_assert(offsetof(CAnimBlendAssociation, m_pCallbackFunc) == 0x34, "CAnimBlendAssociation::m_pCallbackFunc");
static_assert(sizeof(CAnimBlendAssociation) == 0x3C, "CAnimBlendAssociation");
static_assert(offsetof(CAnimBlendHierarchy, name) == 0x0, "CAnimBlendHierarchy::name");
static_assert(offsetof(CAnimBlendHierarchy, totalLength) == 0x20, "CAnimBlendHierarchy::totalLength");
static_assert(offsetof(CAnimBlendHierarchy, sequences) == 0x18, "CAnimBlendHierarchy::sequences");
static_assert(offsetof(CAnimBlendHierarchy, numSequences) == 0x1C, "CAnimBlendHierarchy::numSequences");
static_assert(offsetof(CAnimBlendHierarchy, compressed) == 0x1E, "CAnimBlendHierarchy::compressed");
static_assert(sizeof(CAnimBlendHierarchy) == 0x28, "CAnimBlendHierarchy");
static_assert(offsetof(CAnimBlendSequence, type) == 0x4, "CAnimBlendSequence::type");
static_assert(offsetof(CAnimBlendSequence, numFrames) == 0x20, "CAnimBlendSequence::numFrames");
static_assert(offsetof(CAnimBlendSequence, keyFrames) == 0x28, "CAnimBlendSequence::keyFrames");
static_assert(offsetof(CAnimBlendSequence, keyFramesCompressed) == 0x2C, "CAnimBlendSequence::keyFramesCompressed");
static_assert(sizeof(CAnimBlendSequence) == 0x30, "CAnimBlendSequence");
static_assert(offsetof(CAnimBlock, name) == 0x0, "CAnimBlock::name");
static_assert(offsetof(CAnimBlock, isLoaded) == 0x14, "CAnimBlock::isLoaded");
static_assert(sizeof(((CAnimBlock *)0)->isLoaded) == 1, "CAnimBlock::isLoaded: plugin-sdk's size");
static_assert(offsetof(CAnimBlock, bLoaded) == 0x14, "CAnimBlock::bLoaded");
static_assert(sizeof(((CAnimBlock *)0)->bLoaded) == 1, "CAnimBlock::bLoaded: plugin-sdk's size");
static_assert(offsetof(CAnimBlock, firstIndex) == 0x18, "CAnimBlock::firstIndex");
static_assert(offsetof(CAnimBlock, startAnimation) == 0x18, "CAnimBlock::startAnimation");
static_assert(offsetof(CAnimBlock, numAnims) == 0x1C, "CAnimBlock::numAnims");
static_assert(offsetof(CAnimBlock, animationCount) == 0x1C, "CAnimBlock::animationCount");
static_assert(sizeof(CAnimBlock) == 0x20, "CAnimBlock");
static_assert(sizeof(CAnimManager) == 0x1, "CAnimManager");
static_assert(offsetof(CAutoPilot, m_nCurrentRouteNode) == 0x0, "CAutoPilot::m_nCurrentRouteNode");
static_assert(sizeof(((CAutoPilot *)0)->m_nCurrentRouteNode) == 4, "CAutoPilot::m_nCurrentRouteNode: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_currentAddress) == 0x0, "CAutoPilot::m_currentAddress");
static_assert(sizeof(((CAutoPilot *)0)->m_currentAddress) == 4, "CAutoPilot::m_currentAddress: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_nNextRouteNode) == 0x4, "CAutoPilot::m_nNextRouteNode");
static_assert(sizeof(((CAutoPilot *)0)->m_nNextRouteNode) == 4, "CAutoPilot::m_nNextRouteNode: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_startingRouteNode) == 0x4, "CAutoPilot::m_startingRouteNode");
static_assert(sizeof(((CAutoPilot *)0)->m_startingRouteNode) == 4, "CAutoPilot::m_startingRouteNode: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_nPrevRouteNode) == 0x8, "CAutoPilot::m_nPrevRouteNode");
static_assert(sizeof(((CAutoPilot *)0)->m_nPrevRouteNode) == 4, "CAutoPilot::m_nPrevRouteNode: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_PreviousRouteNode) == 0x8, "CAutoPilot::m_PreviousRouteNode");
static_assert(sizeof(((CAutoPilot *)0)->m_PreviousRouteNode) == 4, "CAutoPilot::m_PreviousRouteNode: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_nDrivingStyle) == 0x2D, "CAutoPilot::m_nDrivingStyle");
static_assert(sizeof(((CAutoPilot *)0)->m_nDrivingStyle) == 1, "CAutoPilot::m_nDrivingStyle: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_nCarMission) == 0x2E, "CAutoPilot::m_nCarMission");
static_assert(sizeof(((CAutoPilot *)0)->m_nCarMission) == 1, "CAutoPilot::m_nCarMission: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_nTempAction) == 0x2F, "CAutoPilot::m_nTempAction");
static_assert(sizeof(((CAutoPilot *)0)->m_nTempAction) == 1, "CAutoPilot::m_nTempAction: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_nAnimationId) == 0x2F, "CAutoPilot::m_nAnimationId");
static_assert(sizeof(((CAutoPilot *)0)->m_nAnimationId) == 1, "CAutoPilot::m_nAnimationId: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_fMaxTrafficSpeed) == 0x34, "CAutoPilot::m_fMaxTrafficSpeed");
static_assert(offsetof(CAutoPilot, m_nCruiseSpeed) == 0x38, "CAutoPilot::m_nCruiseSpeed");
static_assert(offsetof(CAutoPilot, m_vecDestinationCoors) == 0x44, "CAutoPilot::m_vecDestinationCoors");
static_assert(sizeof(CAutoPilot) == 0x74, "CAutoPilot");
static_assert(offsetof(CPlaceable, m_matrix) == 0x0, "CPlaceable::m_matrix");
static_assert(sizeof(CPlaceable) == 0x48, "CPlaceable");
static_assert(offsetof(CEntity, m_rwObject) == 0x4C, "CEntity::m_rwObject");
static_assert(offsetof(CEntity, m_modelIndex) == 0x5C, "CEntity::m_modelIndex");
static_assert(offsetof(CEntity, m_nModelIndex) == 0x5C, "CEntity::m_nModelIndex");
static_assert(offsetof(CEntity, m_area) == 0x5F, "CEntity::m_area");
static_assert(sizeof(((CEntity *)0)->m_area) == 1, "CEntity::m_area: plugin-sdk's size");
static_assert(offsetof(CEntity, m_nAreaCode) == 0x5F, "CEntity::m_nAreaCode");
static_assert(sizeof(((CEntity *)0)->m_nAreaCode) == 1, "CEntity::m_nAreaCode: plugin-sdk's size");
static_assert(offsetof(CEntity, m_pFirstReference) == 0x60, "CEntity::m_pFirstReference");
static_assert(offsetof(CEntity, m_pFirstRef) == 0x60, "CEntity::m_pFirstRef");
static_assert(sizeof(CEntity) == 0x64, "CEntity");
static_assert(offsetof(CPhysical, m_audioEntityId) == 0x64, "CPhysical::m_audioEntityId");
static_assert(sizeof(((CPhysical *)0)->m_audioEntityId) == 4, "CPhysical::m_audioEntityId: plugin-sdk's size");
static_assert(offsetof(CPhysical, m_nAudioEntityId) == 0x64, "CPhysical::m_nAudioEntityId");
static_assert(sizeof(((CPhysical *)0)->m_nAudioEntityId) == 4, "CPhysical::m_nAudioEntityId: plugin-sdk's size");
static_assert(offsetof(CPhysical, m_vecMoveSpeed) == 0x70, "CPhysical::m_vecMoveSpeed");
static_assert(offsetof(CPhysical, m_vecTurnSpeed) == 0x7C, "CPhysical::m_vecTurnSpeed");
static_assert(offsetof(CPhysical, m_vecMoveFriction) == 0x88, "CPhysical::m_vecMoveFriction");
static_assert(offsetof(CPhysical, m_vecFrictionMoveForce) == 0x88, "CPhysical::m_vecFrictionMoveForce");
static_assert(offsetof(CPhysical, m_vecTurnFriction) == 0x94, "CPhysical::m_vecTurnFriction");
static_assert(offsetof(CPhysical, m_vecFrictionTurnForce) == 0x94, "CPhysical::m_vecFrictionTurnForce");
static_assert(offsetof(CPhysical, m_fMass) == 0xB8, "CPhysical::m_fMass");
static_assert(offsetof(CPhysical, m_fTurnMass) == 0xBC, "CPhysical::m_fTurnMass");
static_assert(offsetof(CEntryInfoList, first) == 0x0, "CEntryInfoList::first");
static_assert(offsetof(CEntryInfoList, m_pLastEntry) == 0x0, "CEntryInfoList::m_pLastEntry");
static_assert(sizeof(CEntryInfoList) == 0x4, "CEntryInfoList");
static_assert(offsetof(CPhysical, m_entryInfoList) == 0xDC, "CPhysical::m_entryInfoList");
static_assert(offsetof(CPhysical, m_collisionList) == 0xDC, "CPhysical::m_collisionList");
static_assert(offsetof(CPhysical, m_movingListNode) == 0xE0, "CPhysical::m_movingListNode");
static_assert(offsetof(CPhysical, m_pMovingListNode) == 0xE0, "CPhysical::m_pMovingListNode");
static_assert(offsetof(CPhysical, m_nCollisionRecords) == 0xE6, "CPhysical::m_nCollisionRecords");
static_assert(offsetof(CPhysical, m_nNumCollisionRecords) == 0xE6, "CPhysical::m_nNumCollisionRecords");
static_assert(offsetof(CPhysical, m_aCollisionRecords) == 0xE8, "CPhysical::m_aCollisionRecords");
static_assert(offsetof(CPhysical, m_apCollisionRecords) == 0xE8, "CPhysical::m_apCollisionRecords");
static_assert(offsetof(CPhysical, m_fDistanceTravelled) == 0x100, "CPhysical::m_fDistanceTravelled");
static_assert(offsetof(CPhysical, m_fTotSpeed) == 0x100, "CPhysical::m_fTotSpeed");
static_assert(offsetof(CPhysical, m_fDamageImpulse) == 0x104, "CPhysical::m_fDamageImpulse");
static_assert(offsetof(CPhysical, m_fCollisionPower) == 0x104, "CPhysical::m_fCollisionPower");
static_assert(offsetof(CPhysical, m_pDamageEntity) == 0x108, "CPhysical::m_pDamageEntity");
static_assert(sizeof(((CPhysical *)0)->m_pDamageEntity) == 4, "CPhysical::m_pDamageEntity: plugin-sdk's size");
static_assert(offsetof(CPhysical, m_pPhysColliding) == 0x108, "CPhysical::m_pPhysColliding");
static_assert(sizeof(((CPhysical *)0)->m_pPhysColliding) == 4, "CPhysical::m_pPhysColliding: plugin-sdk's size");
static_assert(offsetof(CPhysical, m_vecDamageNormal) == 0x10C, "CPhysical::m_vecDamageNormal");
static_assert(offsetof(CPhysical, m_vecCollisionPower) == 0x10C, "CPhysical::m_vecCollisionPower");
static_assert(offsetof(CPhysical, m_nDamagePieceType) == 0x118, "CPhysical::m_nDamagePieceType");
static_assert(sizeof(((CPhysical *)0)->m_nDamagePieceType) == 2, "CPhysical::m_nDamagePieceType: plugin-sdk's size");
static_assert(offsetof(CPhysical, m_wComponentCol) == 0x118, "CPhysical::m_wComponentCol");
static_assert(sizeof(((CPhysical *)0)->m_wComponentCol) == 2, "CPhysical::m_wComponentCol: plugin-sdk's size");
static_assert(offsetof(CPhysical, m_nZoneLevel) == 0x11D, "CPhysical::m_nZoneLevel");
static_assert(sizeof(((CPhysical *)0)->m_nZoneLevel) == 1, "CPhysical::m_nZoneLevel: plugin-sdk's size");
static_assert(sizeof(CPhysical) == 0x120, "CPhysical");
static_assert(offsetof(CVehicle, pHandling) == 0x120, "CVehicle::pHandling");
static_assert(offsetof(CVehicle, m_pHandlingData) == 0x120, "CVehicle::m_pHandlingData");
static_assert(offsetof(CVehicle, AutoPilot) == 0x128, "CVehicle::AutoPilot");
static_assert(offsetof(CVehicle, m_autoPilot) == 0x128, "CVehicle::m_autoPilot");
static_assert(offsetof(CVehicle, m_currentColour1) == 0x1A0, "CVehicle::m_currentColour1");
static_assert(offsetof(CVehicle, m_nPrimaryColor) == 0x1A0, "CVehicle::m_nPrimaryColor");
static_assert(offsetof(CVehicle, m_currentColour2) == 0x1A1, "CVehicle::m_currentColour2");
static_assert(offsetof(CVehicle, m_nSecondaryColor) == 0x1A1, "CVehicle::m_nSecondaryColor");
static_assert(offsetof(CVehicle, m_aExtras) == 0x1A2, "CVehicle::m_aExtras");
static_assert(offsetof(CVehicle, m_anExtras) == 0x1A2, "CVehicle::m_anExtras");
static_assert(offsetof(CVehicle, m_nAlarmState) == 0x1A4, "CVehicle::m_nAlarmState");
static_assert(offsetof(CVehicle, m_wWantedStarsOnEnter) == 0x1A4, "CVehicle::m_wWantedStarsOnEnter");
static_assert(offsetof(CVehicle, pDriver) == 0x1A8, "CVehicle::pDriver");
static_assert(offsetof(CVehicle, m_pDriver) == 0x1A8, "CVehicle::m_pDriver");
static_assert(offsetof(CVehicle, pPassengers) == 0x1AC, "CVehicle::pPassengers");
static_assert(offsetof(CVehicle, m_passengers) == 0x1AC, "CVehicle::m_passengers");
static_assert(offsetof(CVehicle, m_nNumPassengers) == 0x1CC, "CVehicle::m_nNumPassengers");
static_assert(offsetof(CVehicle, m_nNumGettingIn) == 0x1CD, "CVehicle::m_nNumGettingIn");
static_assert(sizeof(((CVehicle *)0)->m_nNumGettingIn) == 1, "CVehicle::m_nNumGettingIn: plugin-sdk's size");
static_assert(offsetof(CVehicle, m_nGettingInFlags) == 0x1CE, "CVehicle::m_nGettingInFlags");
static_assert(sizeof(((CVehicle *)0)->m_nGettingInFlags) == 1, "CVehicle::m_nGettingInFlags: plugin-sdk's size");
static_assert(offsetof(CVehicle, m_nGettingOutFlags) == 0x1CF, "CVehicle::m_nGettingOutFlags");
static_assert(sizeof(((CVehicle *)0)->m_nGettingOutFlags) == 1, "CVehicle::m_nGettingOutFlags: plugin-sdk's size");
static_assert(offsetof(CVehicle, m_nNumMaxPassengers) == 0x1D0, "CVehicle::m_nNumMaxPassengers");
static_assert(offsetof(CVehicle, m_nMaxPassengers) == 0x1D0, "CVehicle::m_nMaxPassengers");
static_assert(offsetof(CVehicle, m_pCarFire) == 0x1E8, "CVehicle::m_pCarFire");
static_assert(offsetof(CVehicle, m_pFire) == 0x1E8, "CVehicle::m_pFire");
static_assert(offsetof(CVehicle, m_fSteerAngle) == 0x1EC, "CVehicle::m_fSteerAngle");
static_assert(offsetof(CVehicle, m_fGasPedal) == 0x1F0, "CVehicle::m_fGasPedal");
static_assert(offsetof(CVehicle, m_fBrakePedal) == 0x1F4, "CVehicle::m_fBrakePedal");
static_assert(offsetof(CVehicle, m_fBreakPedal) == 0x1F4, "CVehicle::m_fBreakPedal");
static_assert(offsetof(CVehicle, VehicleCreatedBy) == 0x1F8, "CVehicle::VehicleCreatedBy");
static_assert(offsetof(CVehicle, m_nCreatedBy) == 0x1F8, "CVehicle::m_nCreatedBy");
static_assert(offsetof(CVehicle, m_nAmmoInClip) == 0x200, "CVehicle::m_nAmmoInClip");
static_assert(offsetof(CVehicle, m_fHealth) == 0x204, "CVehicle::m_fHealth");
static_assert(offsetof(CVehicle, m_pBombRigger) == 0x210, "CVehicle::m_pBombRigger");
static_assert(sizeof(((CVehicle *)0)->m_pBombRigger) == 4, "CVehicle::m_pBombRigger: plugin-sdk's size");
static_assert(offsetof(CVehicle, field_210) == 0x210, "CVehicle::field_210");
static_assert(sizeof(((CVehicle *)0)->field_210) == 4, "CVehicle::field_210: plugin-sdk's size");
static_assert(offsetof(CVehicle, m_nGunFiringTime) == 0x218, "CVehicle::m_nGunFiringTime");
static_assert(sizeof(((CVehicle *)0)->m_nGunFiringTime) == 4, "CVehicle::m_nGunFiringTime: plugin-sdk's size");
static_assert(offsetof(CVehicle, field_218) == 0x218, "CVehicle::field_218");
static_assert(sizeof(((CVehicle *)0)->field_218) == 4, "CVehicle::field_218: plugin-sdk's size");
static_assert(offsetof(CVehicle, m_nTimeOfDeath) == 0x21C, "CVehicle::m_nTimeOfDeath");
static_assert(sizeof(((CVehicle *)0)->m_nTimeOfDeath) == 4, "CVehicle::m_nTimeOfDeath: plugin-sdk's size");
static_assert(offsetof(CVehicle, m_pBlowUpEntity) == 0x224, "CVehicle::m_pBlowUpEntity");
static_assert(sizeof(((CVehicle *)0)->m_pBlowUpEntity) == 4, "CVehicle::m_pBlowUpEntity: plugin-sdk's size");
static_assert(offsetof(CVehicle, field_224) == 0x224, "CVehicle::field_224");
static_assert(sizeof(((CVehicle *)0)->field_224) == 4, "CVehicle::field_224: plugin-sdk's size");
static_assert(offsetof(CVehicle, m_nDoorLock) == 0x230, "CVehicle::m_nDoorLock");
static_assert(sizeof(((CVehicle *)0)->m_nDoorLock) == 4, "CVehicle::m_nDoorLock: plugin-sdk's size");
static_assert(offsetof(CVehicle, m_eDoorLock) == 0x230, "CVehicle::m_eDoorLock");
static_assert(sizeof(((CVehicle *)0)->m_eDoorLock) == 4, "CVehicle::m_eDoorLock: plugin-sdk's size");
static_assert(offsetof(CVehicle, m_nRadioStation) == 0x23C, "CVehicle::m_nRadioStation");
static_assert(offsetof(CVehicle, m_nCarHornTimer) == 0x240, "CVehicle::m_nCarHornTimer");
static_assert(offsetof(CVehicle, m_bHornEnabled) == 0x240, "CVehicle::m_bHornEnabled");
static_assert(offsetof(CVehicle, m_bSirenOrAlarm) == 0x245, "CVehicle::m_bSirenOrAlarm");
static_assert(sizeof(((CVehicle *)0)->m_bSirenOrAlarm) == 1, "CVehicle::m_bSirenOrAlarm: plugin-sdk's size");
static_assert(offsetof(CVehicle, m_nSirenOrAlarm) == 0x245, "CVehicle::m_nSirenOrAlarm");
static_assert(sizeof(((CVehicle *)0)->m_nSirenOrAlarm) == 1, "CVehicle::m_nSirenOrAlarm: plugin-sdk's size");
static_assert(offsetof(CVehicle, m_vehType) == 0x29C, "CVehicle::m_vehType");
static_assert(sizeof(((CVehicle *)0)->m_vehType) == 4, "CVehicle::m_vehType: plugin-sdk's size");
static_assert(offsetof(CVehicle, m_nVehicleClass) == 0x29C, "CVehicle::m_nVehicleClass");
static_assert(sizeof(((CVehicle *)0)->m_nVehicleClass) == 4, "CVehicle::m_nVehicleClass: plugin-sdk's size");
static_assert(sizeof(CVehicle) == 0x2A0, "CVehicle");
static_assert(offsetof(CDamageManager, m_engineStatus) == 0x4, "CDamageManager::m_engineStatus");
static_assert(offsetof(CDamageManager, m_wheelStatus) == 0x5, "CDamageManager::m_wheelStatus");
static_assert(offsetof(CDamageManager, m_doorStatus) == 0x9, "CDamageManager::m_doorStatus");
static_assert(offsetof(CDamageManager, m_lightStatus) == 0x10, "CDamageManager::m_lightStatus");
static_assert(sizeof(((CDamageManager *)0)->m_lightStatus) == 4, "CDamageManager::m_lightStatus: plugin-sdk's size");
static_assert(offsetof(CDamageManager, uLightBits) == 0x10, "CDamageManager::uLightBits");
static_assert(sizeof(((CDamageManager *)0)->uLightBits) == 4, "CDamageManager::uLightBits: plugin-sdk's size");
static_assert(offsetof(CDamageManager, m_panelStatus) == 0x14, "CDamageManager::m_panelStatus");
static_assert(sizeof(((CDamageManager *)0)->m_panelStatus) == 4, "CDamageManager::m_panelStatus: plugin-sdk's size");
static_assert(offsetof(CDamageManager, uPanelBits) == 0x14, "CDamageManager::uPanelBits");
static_assert(sizeof(((CDamageManager *)0)->uPanelBits) == 4, "CDamageManager::uPanelBits: plugin-sdk's size");
static_assert(sizeof(CDamageManager) == 0x18, "CDamageManager");
static_assert(offsetof(CAutomobile, Damage) == 0x2A0, "CAutomobile::Damage");
static_assert(offsetof(CAutomobile, m_carDamage) == 0x2A0, "CAutomobile::m_carDamage");
static_assert(sizeof(CDoor) == 0x24, "CDoor");
static_assert(offsetof(CAutomobile, Doors) == 0x2BC, "CAutomobile::Doors");
static_assert(offsetof(CAutomobile, m_aDoors) == 0x2BC, "CAutomobile::m_aDoors");
static_assert(offsetof(CAutomobile, m_aCarNodes) == 0x394, "CAutomobile::m_aCarNodes");
static_assert(offsetof(CAutomobile, m_aWheelSpeed) == 0x4F0, "CAutomobile::m_aWheelSpeed");
static_assert(offsetof(CAutomobile, m_fFireBlowUpTimer) == 0x560, "CAutomobile::m_fFireBlowUpTimer");
static_assert(offsetof(CAutomobile, m_pSetOnFireEntity) == 0x5A4, "CAutomobile::m_pSetOnFireEntity");
static_assert(offsetof(CAutomobile, m_fCarGunLR) == 0x5B0, "CAutomobile::m_fCarGunLR");
static_assert(sizeof(((CAutomobile *)0)->m_fCarGunLR) == 4, "CAutomobile::m_fCarGunLR: plugin-sdk's size");
static_assert(offsetof(CAutomobile, fSpecialWepRotH) == 0x5B0, "CAutomobile::fSpecialWepRotH");
static_assert(sizeof(((CAutomobile *)0)->fSpecialWepRotH) == 4, "CAutomobile::fSpecialWepRotH: plugin-sdk's size");
static_assert(offsetof(CAutomobile, m_fCarGunUD) == 0x5B4, "CAutomobile::m_fCarGunUD");
static_assert(sizeof(((CAutomobile *)0)->m_fCarGunUD) == 4, "CAutomobile::m_fCarGunUD: plugin-sdk's size");
static_assert(offsetof(CAutomobile, fSpecialWepRotV) == 0x5B4, "CAutomobile::fSpecialWepRotV");
static_assert(sizeof(((CAutomobile *)0)->fSpecialWepRotV) == 4, "CAutomobile::fSpecialWepRotV: plugin-sdk's size");
static_assert(sizeof(CAutomobile) == 0x5DC, "CAutomobile");
static_assert(offsetof(CBaseModelInfo, m_name) == 0x4, "CBaseModelInfo::m_name");
static_assert(offsetof(CBaseModelInfo, m_szName) == 0x4, "CBaseModelInfo::m_szName");
static_assert(offsetof(CBaseModelInfo, m_type) == 0x19, "CBaseModelInfo::m_type");
static_assert(offsetof(CBaseModelInfo, m_nType) == 0x19, "CBaseModelInfo::m_nType");
static_assert(offsetof(CBaseModelInfo, m_bOwnsColModel) == 0x1B, "CBaseModelInfo::m_bOwnsColModel");
static_assert(offsetof(CBaseModelInfo, m_bDoWeOwnTheColModel) == 0x1B, "CBaseModelInfo::m_bDoWeOwnTheColModel");
static_assert(offsetof(CBaseModelInfo, m_colModel) == 0x1C, "CBaseModelInfo::m_colModel");
static_assert(offsetof(CBaseModelInfo, m_pColModel) == 0x1C, "CBaseModelInfo::m_pColModel");
static_assert(offsetof(CBaseModelInfo, m_refCount) == 0x24, "CBaseModelInfo::m_refCount");
static_assert(offsetof(CBaseModelInfo, m_nRefCount) == 0x24, "CBaseModelInfo::m_nRefCount");
static_assert(sizeof(CBaseModelInfo) == 0x28, "CBaseModelInfo");
static_assert(offsetof(CBike, bLeanMatrixClean) == 0x2C0, "CBike::bLeanMatrixClean");
static_assert(offsetof(CBike, m_leanMatrix) == 0x2C4, "CBike::m_leanMatrix");
static_assert(offsetof(CBike, field_2C4) == 0x2C4, "CBike::field_2C4");
static_assert(offsetof(CBike, m_bikeAnimType) == 0x328, "CBike::m_bikeAnimType");
static_assert(sizeof(((CBike *)0)->m_bikeAnimType) == 4, "CBike::m_bikeAnimType: plugin-sdk's size");
static_assert(offsetof(CBike, nBikeAnimGroup) == 0x328, "CBike::nBikeAnimGroup");
static_assert(sizeof(((CBike *)0)->nBikeAnimGroup) == 4, "CBike::nBikeAnimGroup: plugin-sdk's size");
static_assert(offsetof(CBike, m_wheelStatus) == 0x32C, "CBike::m_wheelStatus");
static_assert(offsetof(CBike, tireStatus) == 0x32C, "CBike::tireStatus");
static_assert(offsetof(CBike, m_fLeanLRAngle) == 0x46C, "CBike::m_fLeanLRAngle");
static_assert(sizeof(((CBike *)0)->m_fLeanLRAngle) == 4, "CBike::m_fLeanLRAngle: plugin-sdk's size");
static_assert(offsetof(CBike, field_46C) == 0x46C, "CBike::field_46C");
static_assert(sizeof(((CBike *)0)->field_46C) == 4, "CBike::field_46C: plugin-sdk's size");
static_assert(offsetof(CBike, m_fPedLeanAmountLR) == 0x478, "CBike::m_fPedLeanAmountLR");
static_assert(sizeof(((CBike *)0)->m_fPedLeanAmountLR) == 4, "CBike::m_fPedLeanAmountLR: plugin-sdk's size");
static_assert(offsetof(CBike, field_478) == 0x478, "CBike::field_478");
static_assert(sizeof(((CBike *)0)->field_478) == 4, "CBike::field_478: plugin-sdk's size");
static_assert(sizeof(CBike) == 0x4EC, "CBike");
static_assert(offsetof(CBoat, m_bIsAnchored) == 0x2F5, "CBoat::m_bIsAnchored");
static_assert(sizeof(((CBoat *)0)->m_bIsAnchored) == 1, "CBoat::m_bIsAnchored: plugin-sdk's size");
static_assert(offsetof(CBoat, field_2F5) == 0x2F5, "CBoat::field_2F5");
static_assert(sizeof(((CBoat *)0)->field_2F5) == 1, "CBoat::field_2F5: plugin-sdk's size");
static_assert(sizeof(CBoat) == 0x4C0, "CBoat");
static_assert(offsetof(CBox, min) == 0x0, "CBox::min");
static_assert(offsetof(CBox, m_vecMin) == 0x0, "CBox::m_vecMin");
static_assert(offsetof(CBox, max) == 0xC, "CBox::max");
static_assert(offsetof(CBox, m_vecMax) == 0xC, "CBox::m_vecMax");
static_assert(sizeof(CBox) == 0x18, "CBox");
static_assert(sizeof(CBuilding) == 0x64, "CBuilding");
static_assert(sizeof(CBulletTraces) == 0x1, "CBulletTraces");
static_assert(offsetof(CCam, Mode) == 0xC, "CCam::Mode");
static_assert(offsetof(CCam, m_nCamMode) == 0xC, "CCam::m_nCamMode");
static_assert(offsetof(CCam, Alpha) == 0xAC, "CCam::Alpha");
static_assert(offsetof(CCam, m_fVerticalAngle) == 0xAC, "CCam::m_fVerticalAngle");
static_assert(offsetof(CCam, FOV) == 0xB4, "CCam::FOV");
static_assert(offsetof(CCam, m_fFOV) == 0xB4, "CCam::m_fFOV");
static_assert(offsetof(CCam, Beta) == 0xBC, "CCam::Beta");
static_assert(offsetof(CCam, m_fHorizontalAngle) == 0xBC, "CCam::m_fHorizontalAngle");
static_assert(offsetof(CCam, Front) == 0x168, "CCam::Front");
static_assert(offsetof(CCam, m_vecFront) == 0x168, "CCam::m_vecFront");
static_assert(offsetof(CCam, Source) == 0x174, "CCam::Source");
static_assert(offsetof(CCam, m_vecSource) == 0x174, "CCam::m_vecSource");
static_assert(offsetof(CCam, Up) == 0x18C, "CCam::Up");
static_assert(offsetof(CCam, m_vecUp) == 0x18C, "CCam::m_vecUp");
static_assert(sizeof(CCam) == 0x1CC, "CCam");
static_assert(offsetof(CCamera, m_bCamDirectlyBehind) == 0x4A, "CCamera::m_bCamDirectlyBehind");
static_assert(offsetof(CCamera, m_bIgnoreFadingStuffForMusic) == 0x55, "CCamera::m_bIgnoreFadingStuffForMusic");
static_assert(offsetof(CCamera, m_bLookingAtPlayer) == 0x5B, "CCamera::m_bLookingAtPlayer");
static_assert(offsetof(CCamera, m_WideScreenOn) == 0x6D, "CCamera::m_WideScreenOn");
static_assert(offsetof(CCamera, m_bWideScreenOn) == 0x6D, "CCamera::m_bWideScreenOn");
static_assert(offsetof(CCamera, ActiveCam) == 0x76, "CCamera::ActiveCam");
static_assert(offsetof(CCamera, m_nActiveCam) == 0x76, "CCamera::m_nActiveCam");
static_assert(offsetof(CCamera, m_BlurType) == 0xB0, "CCamera::m_BlurType");
static_assert(offsetof(CCamera, m_nBlurType) == 0xB0, "CCamera::m_nBlurType");
static_assert(offsetof(CCamera, CamFrontXNorm) == 0xD4, "CCamera::CamFrontXNorm");
static_assert(offsetof(CCamera, m_fCamFrontXNorm) == 0xD4, "CCamera::m_fCamFrontXNorm");
static_assert(offsetof(CCamera, CamFrontYNorm) == 0xD8, "CCamera::CamFrontYNorm");
static_assert(offsetof(CCamera, m_fCamFrontYNorm) == 0xD8, "CCamera::m_fCamFrontYNorm");
static_assert(offsetof(CCamera, GenerationDistMultiplier) == 0xF4, "CCamera::GenerationDistMultiplier");
static_assert(offsetof(CCamera, m_fGenerationDistMultiplier) == 0xF4, "CCamera::m_fGenerationDistMultiplier");
static_assert(offsetof(CCamera, Cams) == 0x188, "CCamera::Cams");
static_assert(offsetof(CCamera, m_asCams) == 0x188, "CCamera::m_asCams");
static_assert(offsetof(CCamera, pToGarageWeAreIn) == 0x6EC, "CCamera::pToGarageWeAreIn");
static_assert(offsetof(CCamera, pToGarageWeAreInForHackAvoidFirstPerson) == 0x6F0, "CCamera::pToGarageWeAreInForHackAvoidFirstPerson");
static_assert(offsetof(CCamera, m_arrPathArray) == 0x810, "CCamera::m_arrPathArray");
static_assert(sizeof(((CCamera *)0)->m_arrPathArray) == 16, "CCamera::m_arrPathArray: plugin-sdk's size");
static_assert(offsetof(CCamera, m_ArrPathArray) == 0x810, "CCamera::m_ArrPathArray");
static_assert(sizeof(((CCamera *)0)->m_ArrPathArray) == 16, "CCamera::m_ArrPathArray: plugin-sdk's size");
static_assert(offsetof(CCamera, m_cameraMatrix) == 0x820, "CCamera::m_cameraMatrix");
static_assert(offsetof(CCamera, m_CameraMatrix) == 0x820, "CCamera::m_CameraMatrix");
static_assert(offsetof(CCamera, m_bFading) == 0x86B, "CCamera::m_bFading");
static_assert(offsetof(CCamera, m_bMusicFading) == 0x86C, "CCamera::m_bMusicFading");
static_assert(offsetof(CCamera, m_fFLOATingFade) == 0x910, "CCamera::m_fFLOATingFade");
static_assert(offsetof(CCamera, m_fFLOATingFadeMusic) == 0x914, "CCamera::m_fFLOATingFadeMusic");
static_assert(offsetof(CCamera, m_fTimeToFadeOut) == 0x918, "CCamera::m_fTimeToFadeOut");
static_assert(offsetof(CCamera, m_iFadingDirection) == 0x940, "CCamera::m_iFadingDirection");
static_assert(offsetof(CCamera, m_nFadingDirection) == 0x940, "CCamera::m_nFadingDirection");
static_assert(sizeof(CCamera) == 0x958, "CCamera");
static_assert(sizeof(CCarAI) == 0x1, "CCarAI");
static_assert(sizeof(CCarCtrl) == 0x1, "CCarCtrl");
static_assert(offsetof(CCarGenerator, m_nUsesRemaining) == 0x28, "CCarGenerator::m_nUsesRemaining");
static_assert(sizeof(((CCarGenerator *)0)->m_nUsesRemaining) == 2, "CCarGenerator::m_nUsesRemaining: plugin-sdk's size");
static_assert(offsetof(CCarGenerator, m_nEnabled) == 0x28, "CCarGenerator::m_nEnabled");
static_assert(sizeof(((CCarGenerator *)0)->m_nEnabled) == 2, "CCarGenerator::m_nEnabled: plugin-sdk's size");
static_assert(offsetof(CCarGenerator, m_nVehicleHandle) == 0x24, "CCarGenerator::m_nVehicleHandle");
static_assert(sizeof(((CCarGenerator *)0)->m_nVehicleHandle) == 4, "CCarGenerator::m_nVehicleHandle: plugin-sdk's size");
static_assert(offsetof(CCarGenerator, m_pVehicle) == 0x24, "CCarGenerator::m_pVehicle");
static_assert(sizeof(((CCarGenerator *)0)->m_pVehicle) == 4, "CCarGenerator::m_pVehicle: plugin-sdk's size");
static_assert(sizeof(CCarGenerator) == 0x2C, "CCarGenerator");
static_assert(offsetof(CPed, CharCreatedBy) == 0x160, "CPed::CharCreatedBy");
static_assert(offsetof(CPed, m_nPedStatus) == 0x160, "CPed::m_nPedStatus");
static_assert(offsetof(CPed, m_objective) == 0x164, "CPed::m_objective");
static_assert(offsetof(CPed, m_nObjective) == 0x164, "CPed::m_nObjective");
static_assert(offsetof(CPed, m_prevObjective) == 0x168, "CPed::m_prevObjective");
static_assert(offsetof(CPed, m_nPrevObjective) == 0x168, "CPed::m_nPrevObjective");
static_assert(offsetof(CPed, m_pedInObjective) == 0x16C, "CPed::m_pedInObjective");
static_assert(sizeof(((CPed *)0)->m_pedInObjective) == 4, "CPed::m_pedInObjective: plugin-sdk's size");
static_assert(offsetof(CPed, m_pObjectiveEntity) == 0x16C, "CPed::m_pObjectiveEntity");
static_assert(sizeof(((CPed *)0)->m_pObjectiveEntity) == 4, "CPed::m_pObjectiveEntity: plugin-sdk's size");
static_assert(offsetof(CPed, m_carInObjective) == 0x170, "CPed::m_carInObjective");
static_assert(offsetof(CPed, m_pObjectiveVehicle) == 0x170, "CPed::m_pObjectiveVehicle");
static_assert(offsetof(CPed, m_nextRoutePointPos) == 0x174, "CPed::m_nextRoutePointPos");
static_assert(offsetof(CPed, m_vecObjective) == 0x174, "CPed::m_vecObjective");
static_assert(offsetof(CPed, m_leader) == 0x184, "CPed::m_leader");
static_assert(offsetof(CPed, m_pGangLeader) == 0x184, "CPed::m_pGangLeader");
static_assert(offsetof(CPed, m_fearFlags) == 0x18C, "CPed::m_fearFlags");
static_assert(offsetof(CPed, m_nFearFlags) == 0x18C, "CPed::m_nFearFlags");
static_assert(offsetof(CPed, m_eventOrThreat) == 0x194, "CPed::m_eventOrThreat");
static_assert(offsetof(CPed, m_EventOrThreatPos) == 0x194, "CPed::m_EventOrThreatPos");
static_assert(offsetof(CPed, m_eventType) == 0x19C, "CPed::m_eventType");
static_assert(offsetof(CPed, m_nEventType) == 0x19C, "CPed::m_nEventType");
static_assert(offsetof(CPed, m_fAngleToEvent) == 0x1A4, "CPed::m_fAngleToEvent");
static_assert(offsetof(CPed, m_pFrames) == 0x1A8, "CPed::m_pFrames");
static_assert(offsetof(CPed, m_apFrames) == 0x1A8, "CPed::m_apFrames");
static_assert(offsetof(CPed, m_pWeaponModel) == 0x1F0, "CPed::m_pWeaponModel");
static_assert(offsetof(CPed, m_pCurWeaponAtomic) == 0x1F0, "CPed::m_pCurWeaponAtomic");
static_assert(offsetof(CPed, m_animGroup) == 0x1F4, "CPed::m_animGroup");
static_assert(sizeof(((CPed *)0)->m_animGroup) == 4, "CPed::m_animGroup: plugin-sdk's size");
static_assert(offsetof(CPed, m_nAnimGroupId) == 0x1F4, "CPed::m_nAnimGroupId");
static_assert(sizeof(((CPed *)0)->m_nAnimGroupId) == 4, "CPed::m_nAnimGroupId: plugin-sdk's size");
static_assert(offsetof(CPed, m_pVehicleAnim) == 0x1F8, "CPed::m_pVehicleAnim");
static_assert(sizeof(((CPed *)0)->m_pVehicleAnim) == 4, "CPed::m_pVehicleAnim: plugin-sdk's size");
static_assert(offsetof(CPedIK, m_flags) == 0x24, "CPedIK::m_flags");
static_assert(sizeof(CPedIK) == 0x28, "CPedIK");
static_assert(offsetof(CPed, m_pedIK) == 0x210, "CPed::m_pedIK");
static_assert(offsetof(CPed, m_PedIK) == 0x210, "CPed::m_PedIK");
static_assert(offsetof(CPed, m_nPedState) == 0x244, "CPed::m_nPedState");
static_assert(offsetof(CPed, m_ePedState) == 0x244, "CPed::m_ePedState");
static_assert(offsetof(CPed, m_nLastPedState) == 0x248, "CPed::m_nLastPedState");
static_assert(offsetof(CPed, m_eLastPedState) == 0x248, "CPed::m_eLastPedState");
static_assert(offsetof(CPed, m_nMoveState) == 0x24C, "CPed::m_nMoveState");
static_assert(offsetof(CPed, m_eMoveState) == 0x24C, "CPed::m_eMoveState");
static_assert(offsetof(CPed, m_nStoredMoveState) == 0x250, "CPed::m_nStoredMoveState");
static_assert(sizeof(((CPed *)0)->m_nStoredMoveState) == 4, "CPed::m_nStoredMoveState: plugin-sdk's size");
static_assert(offsetof(CPed, m_eStoredMoveState) == 0x250, "CPed::m_eStoredMoveState");
static_assert(sizeof(((CPed *)0)->m_eStoredMoveState) == 4, "CPed::m_eStoredMoveState: plugin-sdk's size");
static_assert(offsetof(CPed, m_nWaitState) == 0x258, "CPed::m_nWaitState");
static_assert(sizeof(((CPed *)0)->m_nWaitState) == 4, "CPed::m_nWaitState: plugin-sdk's size");
static_assert(offsetof(CPed, m_nWaitTimer) == 0x25C, "CPed::m_nWaitTimer");
static_assert(sizeof(((CPed *)0)->m_nWaitTimer) == 4, "CPed::m_nWaitTimer: plugin-sdk's size");
static_assert(offsetof(CPed, m_nPathDir) == 0x334, "CPed::m_nPathDir");
static_assert(offsetof(CPed, m_nPathState) == 0x334, "CPed::m_nPathState");
static_assert(offsetof(CPed, m_fHealth) == 0x354, "CPed::m_fHealth");
static_assert(offsetof(CPed, m_fArmour) == 0x358, "CPed::m_fArmour");
static_assert(offsetof(CPed, m_fRotationCur) == 0x374, "CPed::m_fRotationCur");
static_assert(offsetof(CPed, m_nGetUpTimer) == 0x538, "CPed::m_nGetUpTimer");
static_assert(offsetof(CPed, m_fRotationDest) == 0x378, "CPed::m_fRotationDest");
static_assert(offsetof(CPed, m_vehDoor) == 0x380, "CPed::m_vehDoor");
static_assert(offsetof(CPed, m_nEnterType) == 0x380, "CPed::m_nEnterType");
static_assert(offsetof(CPed, m_pCurrentPhysSurface) == 0x384, "CPed::m_pCurrentPhysSurface");
static_assert(offsetof(CPed, m_pCurPhysSurface) == 0x384, "CPed::m_pCurPhysSurface");
static_assert(offsetof(CPed, m_pCurSurface) == 0x394, "CPed::m_pCurSurface");
static_assert(offsetof(CPed, m_vecSeekPos) == 0x398, "CPed::m_vecSeekPos");
static_assert(offsetof(CPed, vecSeekVehicle) == 0x398, "CPed::vecSeekVehicle");
static_assert(offsetof(CPed, m_pSeekTarget) == 0x3A4, "CPed::m_pSeekTarget");
static_assert(offsetof(CPed, m_pMyVehicle) == 0x3A8, "CPed::m_pMyVehicle");
static_assert(offsetof(CPed, m_pVehicle) == 0x3A8, "CPed::m_pVehicle");
static_assert(offsetof(CPed, bInVehicle) == 0x3AC, "CPed::bInVehicle");
static_assert(offsetof(CPed, m_bInVehicle) == 0x3AC, "CPed::m_bInVehicle");
static_assert(offsetof(CPed, m_distanceToCountSeekDone) == 0x3B0, "CPed::m_distanceToCountSeekDone");
static_assert(offsetof(CPed, m_fSeatPrecisionX) == 0x3B0, "CPed::m_fSeatPrecisionX");
static_assert(offsetof(CPed, m_nPedType) == 0x3D4, "CPed::m_nPedType");
static_assert(sizeof(((CPed *)0)->m_nPedType) == 4, "CPed::m_nPedType: plugin-sdk's size");
static_assert(offsetof(CPed, m_pedStats) == 0x3D8, "CPed::m_pedStats");
static_assert(offsetof(CPed, m_pPedStats) == 0x3D8, "CPed::m_pPedStats");
static_assert(offsetof(CPed, m_fleeFrom) == 0x3E4, "CPed::m_fleeFrom");
static_assert(offsetof(CPed, m_pFleeFrom) == 0x3E4, "CPed::m_pFleeFrom");
static_assert(offsetof(CPed, m_fleeTimer) == 0x3E8, "CPed::m_fleeTimer");
static_assert(sizeof(((CPed *)0)->m_fleeTimer) == 4, "CPed::m_fleeTimer: plugin-sdk's size");
static_assert(offsetof(CPed, m_nFleeTimer) == 0x3E8, "CPed::m_nFleeTimer");
static_assert(sizeof(((CPed *)0)->m_nFleeTimer) == 4, "CPed::m_nFleeTimer: plugin-sdk's size");
static_assert(offsetof(CPed, m_pCollidingEntity) == 0x3F8, "CPed::m_pCollidingEntity");
static_assert(sizeof(((CPed *)0)->m_pCollidingEntity) == 4, "CPed::m_pCollidingEntity: plugin-sdk's size");
static_assert(offsetof(CPed, m_pVehicleColliding) == 0x3F8, "CPed::m_pVehicleColliding");
static_assert(sizeof(((CPed *)0)->m_pVehicleColliding) == 4, "CPed::m_pVehicleColliding: plugin-sdk's size");
static_assert(offsetof(CWeapon, m_eWeaponType) == 0x0, "CWeapon::m_eWeaponType");
static_assert(offsetof(CWeapon, m_eWeaponState) == 0x4, "CWeapon::m_eWeaponState");
static_assert(offsetof(CWeapon, m_nAmmoInClip) == 0x8, "CWeapon::m_nAmmoInClip");
static_assert(sizeof(((CWeapon *)0)->m_nAmmoInClip) == 4, "CWeapon::m_nAmmoInClip: plugin-sdk's size");
static_assert(offsetof(CWeapon, m_nAmmoTotal) == 0xC, "CWeapon::m_nAmmoTotal");
static_assert(sizeof(((CWeapon *)0)->m_nAmmoTotal) == 4, "CWeapon::m_nAmmoTotal: plugin-sdk's size");
static_assert(offsetof(CWeapon, m_nTimer) == 0x10, "CWeapon::m_nTimer");
static_assert(offsetof(CWeapon, m_nNextShotTime) == 0x10, "CWeapon::m_nNextShotTime");
static_assert(sizeof(CWeapon) == 0x18, "CWeapon");
static_assert(offsetof(CPed, m_weapons) == 0x408, "CPed::m_weapons");
static_assert(offsetof(CPed, m_aWeapons) == 0x408, "CPed::m_aWeapons");
static_assert(offsetof(CPed, m_storedWeapon) == 0x4F8, "CPed::m_storedWeapon");
static_assert(sizeof(((CPed *)0)->m_storedWeapon) == 4, "CPed::m_storedWeapon: plugin-sdk's size");
static_assert(offsetof(CPed, m_nAtchStoredWep) == 0x4F8, "CPed::m_nAtchStoredWep");
static_assert(sizeof(((CPed *)0)->m_nAtchStoredWep) == 4, "CPed::m_nAtchStoredWep: plugin-sdk's size");
static_assert(offsetof(CPed, m_currentWeapon) == 0x504, "CPed::m_currentWeapon");
static_assert(offsetof(CPed, m_nCurrentWeapon) == 0x504, "CPed::m_nCurrentWeapon");
static_assert(offsetof(CPed, m_pPointGunAt) == 0x508, "CPed::m_pPointGunAt");
static_assert(offsetof(CPed, m_pFire) == 0x524, "CPed::m_pFire");
static_assert(offsetof(CPed, m_pPedFire) == 0x524, "CPed::m_pPedFire");
static_assert(offsetof(CPed, m_pLookTarget) == 0x528, "CPed::m_pLookTarget");
static_assert(sizeof(((CPed *)0)->m_pLookTarget) == 4, "CPed::m_pLookTarget: plugin-sdk's size");
static_assert(offsetof(CPed, m_pPedFight) == 0x528, "CPed::m_pPedFight");
static_assert(sizeof(((CPed *)0)->m_pPedFight) == 4, "CPed::m_pPedFight: plugin-sdk's size");
static_assert(offsetof(CPed, m_fLookDirection) == 0x52C, "CPed::m_fLookDirection");
static_assert(offsetof(CPed, m_wepModelID) == 0x530, "CPed::m_wepModelID");
static_assert(offsetof(CPed, m_nWepModelID) == 0x530, "CPed::m_nWepModelID");
static_assert(offsetof(CPed, m_leaveCarTimer) == 0x534, "CPed::m_leaveCarTimer");
static_assert(sizeof(((CPed *)0)->m_leaveCarTimer) == 4, "CPed::m_leaveCarTimer: plugin-sdk's size");
static_assert(offsetof(CPed, m_nLeaveCarTimer) == 0x534, "CPed::m_nLeaveCarTimer");
static_assert(sizeof(((CPed *)0)->m_nLeaveCarTimer) == 4, "CPed::m_nLeaveCarTimer: plugin-sdk's size");
static_assert(offsetof(CPed, m_chatTimer) == 0x540, "CPed::m_chatTimer");
static_assert(sizeof(((CPed *)0)->m_chatTimer) == 4, "CPed::m_chatTimer: plugin-sdk's size");
static_assert(offsetof(CPed, m_nStandardTimer) == 0x540, "CPed::m_nStandardTimer");
static_assert(sizeof(((CPed *)0)->m_nStandardTimer) == 4, "CPed::m_nStandardTimer: plugin-sdk's size");
static_assert(offsetof(CPed, m_attackTimer) == 0x544, "CPed::m_attackTimer");
static_assert(sizeof(((CPed *)0)->m_attackTimer) == 4, "CPed::m_attackTimer: plugin-sdk's size");
static_assert(offsetof(CPed, m_nAttackTimer) == 0x544, "CPed::m_nAttackTimer");
static_assert(sizeof(((CPed *)0)->m_nAttackTimer) == 4, "CPed::m_nAttackTimer: plugin-sdk's size");
static_assert(offsetof(CPed, m_carJackTimer) == 0x54C, "CPed::m_carJackTimer");
static_assert(sizeof(((CPed *)0)->m_carJackTimer) == 4, "CPed::m_carJackTimer: plugin-sdk's size");
static_assert(offsetof(CPed, m_nHitRecoverTimer) == 0x54C, "CPed::m_nHitRecoverTimer");
static_assert(sizeof(((CPed *)0)->m_nHitRecoverTimer) == 4, "CPed::m_nHitRecoverTimer: plugin-sdk's size");
static_assert(offsetof(CPed, m_objectiveTimer) == 0x550, "CPed::m_objectiveTimer");
static_assert(sizeof(((CPed *)0)->m_objectiveTimer) == 4, "CPed::m_objectiveTimer: plugin-sdk's size");
static_assert(offsetof(CPed, m_nObjectiveTimer) == 0x550, "CPed::m_nObjectiveTimer");
static_assert(sizeof(((CPed *)0)->m_nObjectiveTimer) == 4, "CPed::m_nObjectiveTimer: plugin-sdk's size");
static_assert(offsetof(CPed, m_bodyPartBleeding) == 0x56A, "CPed::m_bodyPartBleeding");
static_assert(sizeof(((CPed *)0)->m_bodyPartBleeding) == 1, "CPed::m_bodyPartBleeding: plugin-sdk's size");
static_assert(offsetof(CPed, m_nBodyPartBleeding) == 0x56A, "CPed::m_nBodyPartBleeding");
static_assert(sizeof(((CPed *)0)->m_nBodyPartBleeding) == 1, "CPed::m_nBodyPartBleeding: plugin-sdk's size");
static_assert(offsetof(CPed, m_lastWepDam) == 0x598, "CPed::m_lastWepDam");
static_assert(sizeof(((CPed *)0)->m_lastWepDam) == 1, "CPed::m_lastWepDam: plugin-sdk's size");
static_assert(offsetof(CPed, m_nLastDamWep) == 0x598, "CPed::m_nLastDamWep");
static_assert(sizeof(((CPed *)0)->m_nLastDamWep) == 1, "CPed::m_nLastDamWep: plugin-sdk's size");
static_assert(offsetof(CPed, m_attachedTo) == 0x5A0, "CPed::m_attachedTo");
static_assert(offsetof(CPed, m_pAttachedTo) == 0x5A0, "CPed::m_pAttachedTo");
static_assert(offsetof(CPed, m_vecAttachOffset) == 0x5A4, "CPed::m_vecAttachOffset");
static_assert(offsetof(CPed, m_lastQueuedSound) == 0x5D8, "CPed::m_lastQueuedSound");
static_assert(sizeof(((CPed *)0)->m_lastQueuedSound) == 2, "CPed::m_lastQueuedSound: plugin-sdk's size");
static_assert(offsetof(CPed, m_wTalkTypeLast) == 0x5D8, "CPed::m_wTalkTypeLast");
static_assert(sizeof(((CPed *)0)->m_wTalkTypeLast) == 2, "CPed::m_wTalkTypeLast: plugin-sdk's size");
static_assert(offsetof(CPed, m_queuedSound) == 0x5DA, "CPed::m_queuedSound");
static_assert(offsetof(CPed, m_wTalkType) == 0x5DA, "CPed::m_wTalkType");
static_assert(sizeof(CPed) == 0x5F4, "CPed");
static_assert(sizeof(CCivilianPed) == 0x648, "CCivilianPed");
static_assert(sizeof(CClock) == 0x1, "CClock");
static_assert(sizeof(CClumpModelInfo) == 0x30, "CClumpModelInfo");
static_assert(offsetof(CSphere, center) == 0x0, "CSphere::center");
static_assert(offsetof(CSphere, m_vecCenter) == 0x0, "CSphere::m_vecCenter");
static_assert(offsetof(CSphere, radius) == 0xC, "CSphere::radius");
static_assert(offsetof(CSphere, m_fRadius) == 0xC, "CSphere::m_fRadius");
static_assert(sizeof(CSphere) == 0x10, "CSphere");
static_assert(offsetof(CColModel, boundingSphere) == 0x0, "CColModel::boundingSphere");
static_assert(sizeof(((CColModel *)0)->boundingSphere) == 16, "CColModel::boundingSphere: plugin-sdk's size");
static_assert(offsetof(CColModel, m_colSphere) == 0x0, "CColModel::m_colSphere");
static_assert(sizeof(((CColModel *)0)->m_colSphere) == 16, "CColModel::m_colSphere: plugin-sdk's size");
static_assert(offsetof(CColModel, boundingBox) == 0x10, "CColModel::boundingBox");
static_assert(offsetof(CColModel, m_boundBox) == 0x10, "CColModel::m_boundBox");
static_assert(offsetof(CColModel, numSpheres) == 0x28, "CColModel::numSpheres");
static_assert(sizeof(((CColModel *)0)->numSpheres) == 2, "CColModel::numSpheres: plugin-sdk's size");
static_assert(offsetof(CColModel, m_nNumSpheres) == 0x28, "CColModel::m_nNumSpheres");
static_assert(sizeof(((CColModel *)0)->m_nNumSpheres) == 2, "CColModel::m_nNumSpheres: plugin-sdk's size");
static_assert(offsetof(CColModel, spheres) == 0x34, "CColModel::spheres");
static_assert(offsetof(CColModel, m_pSpheres) == 0x34, "CColModel::m_pSpheres");
static_assert(sizeof(CColModel) == 0x4C, "CColModel");
static_assert(offsetof(CColPoint, point) == 0x0, "CColPoint::point");
static_assert(offsetof(CColPoint, m_vecPoint) == 0x0, "CColPoint::m_vecPoint");
static_assert(sizeof(CColPoint) == 0x28, "CColPoint");
static_assert(sizeof(CColSphere) == 0x10, "CColSphere");
static_assert(sizeof(CCollision) == 0x1, "CCollision");
static_assert(offsetof(CControllerState, LeftStickX) == 0x0, "CControllerState::LeftStickX");
static_assert(offsetof(CControllerState, LeftStickY) == 0x2, "CControllerState::LeftStickY");
static_assert(offsetof(CControllerState, RightStickX) == 0x4, "CControllerState::RightStickX");
static_assert(offsetof(CControllerState, LeftShoulder1) == 0x8, "CControllerState::LeftShoulder1");
static_assert(offsetof(CControllerState, LeftShoulder2) == 0xA, "CControllerState::LeftShoulder2");
static_assert(offsetof(CControllerState, RightShoulder1) == 0xC, "CControllerState::RightShoulder1");
static_assert(offsetof(CControllerState, RightShoulder2) == 0xE, "CControllerState::RightShoulder2");
static_assert(offsetof(CControllerState, DPadLeft) == 0x14, "CControllerState::DPadLeft");
static_assert(offsetof(CControllerState, DPadRight) == 0x16, "CControllerState::DPadRight");
static_assert(offsetof(CControllerState, Square) == 0x1C, "CControllerState::Square");
static_assert(offsetof(CControllerState, ButtonSquare) == 0x1C, "CControllerState::ButtonSquare");
static_assert(offsetof(CControllerState, Triangle) == 0x1E, "CControllerState::Triangle");
static_assert(offsetof(CControllerState, ButtonTriangle) == 0x1E, "CControllerState::ButtonTriangle");
static_assert(offsetof(CControllerState, Cross) == 0x20, "CControllerState::Cross");
static_assert(offsetof(CControllerState, ButtonCross) == 0x20, "CControllerState::ButtonCross");
static_assert(offsetof(CControllerState, Circle) == 0x22, "CControllerState::Circle");
static_assert(offsetof(CControllerState, ButtonCircle) == 0x22, "CControllerState::ButtonCircle");
static_assert(offsetof(CControllerState, LeftShock) == 0x24, "CControllerState::LeftShock");
static_assert(offsetof(CControllerState, ShockButtonL) == 0x24, "CControllerState::ShockButtonL");
static_assert(offsetof(CControllerState, RightShock) == 0x26, "CControllerState::RightShock");
static_assert(offsetof(CControllerState, ShockButtonR) == 0x26, "CControllerState::ShockButtonR");
static_assert(sizeof(CControllerState) == 0x2A, "CControllerState");
static_assert(offsetof(CCopPed, m_bIsInPursuit) == 0x5FC, "CCopPed::m_bIsInPursuit");
static_assert(sizeof(((CCopPed *)0)->m_bIsInPursuit) == 1, "CCopPed::m_bIsInPursuit: plugin-sdk's size");
static_assert(offsetof(CCopPed, field_5FC) == 0x5FC, "CCopPed::field_5FC");
static_assert(sizeof(((CCopPed *)0)->field_5FC) == 1, "CCopPed::field_5FC: plugin-sdk's size");
static_assert(offsetof(CCopPed, m_bIsDisabledCop) == 0x5FD, "CCopPed::m_bIsDisabledCop");
static_assert(sizeof(((CCopPed *)0)->m_bIsDisabledCop) == 1, "CCopPed::m_bIsDisabledCop: plugin-sdk's size");
static_assert(offsetof(CCopPed, field_5FD) == 0x5FD, "CCopPed::field_5FD");
static_assert(sizeof(((CCopPed *)0)->field_5FD) == 1, "CCopPed::field_5FD: plugin-sdk's size");
static_assert(offsetof(CCopPed, m_bZoneDisabled) == 0x602, "CCopPed::m_bZoneDisabled");
static_assert(sizeof(((CCopPed *)0)->m_bZoneDisabled) == 1, "CCopPed::m_bZoneDisabled: plugin-sdk's size");
static_assert(offsetof(CCopPed, field_602) == 0x602, "CCopPed::field_602");
static_assert(sizeof(((CCopPed *)0)->field_602) == 1, "CCopPed::field_602: plugin-sdk's size");
static_assert(offsetof(CCopPed, m_bThrowsSpikeTrap) == 0x60C, "CCopPed::m_bThrowsSpikeTrap");
static_assert(offsetof(CCopPed, bThrowsSpikeTrap) == 0x60C, "CCopPed::bThrowsSpikeTrap");
static_assert(offsetof(CCopPed, m_pStinger) == 0x620, "CCopPed::m_pStinger");
static_assert(sizeof(CCopPed) == 0x62C, "CCopPed");
static_assert(sizeof(CCoronas) == 0x1, "CCoronas");
static_assert(offsetof(CCrane, m_pVehiclePickedUp) == 0x6C, "CCrane::m_pVehiclePickedUp");
static_assert(offsetof(CCrane, m_nCraneState) == 0x75, "CCrane::m_nCraneState");
static_assert(offsetof(CCrane, m_bIsCrusher) == 0x77, "CCrane::m_bIsCrusher");
static_assert(sizeof(CCrane) == 0x7C, "CCrane");
static_assert(sizeof(CCranes) == 0x1, "CCranes");
static_assert(sizeof(CCredits) == 0x1, "CCredits");
static_assert(offsetof(CCrimeBeingQd, m_nType) == 0x0, "CCrimeBeingQd::m_nType");
static_assert(offsetof(CCrimeBeingQd, m_nCrimeType) == 0x0, "CCrimeBeingQd::m_nCrimeType");
static_assert(sizeof(CCrimeBeingQd) == 0x1C, "CCrimeBeingQd");
static_assert(sizeof(CCutsceneMgr) == 0x1, "CCutsceneMgr");
static_assert(offsetof(CObject, m_objectMatrix) == 0x120, "CObject::m_objectMatrix");
static_assert(offsetof(CObject, m_matDummyInitial) == 0x120, "CObject::m_matDummyInitial");
static_assert(offsetof(CObject, m_fUprootLimit) == 0x168, "CObject::m_fUprootLimit");
static_assert(offsetof(CObject, m_fAttachForce) == 0x168, "CObject::m_fAttachForce");
static_assert(offsetof(CObject, ObjectCreatedBy) == 0x16C, "CObject::ObjectCreatedBy");
static_assert(sizeof(((CObject *)0)->ObjectCreatedBy) == 1, "CObject::ObjectCreatedBy: plugin-sdk's size");
static_assert(offsetof(CObject, m_nObjectType) == 0x16C, "CObject::m_nObjectType");
static_assert(sizeof(((CObject *)0)->m_nObjectType) == 1, "CObject::m_nObjectType: plugin-sdk's size");
static_assert(offsetof(CObject, m_nCollisionDamageEffect) == 0x178, "CObject::m_nCollisionDamageEffect");
static_assert(offsetof(CObject, m_CollisionDamageType) == 0x178, "CObject::m_CollisionDamageType");
static_assert(offsetof(CObject, m_pCollidingEntity) == 0x18C, "CObject::m_pCollidingEntity");
static_assert(sizeof(((CObject *)0)->m_pCollidingEntity) == 4, "CObject::m_pCollidingEntity: plugin-sdk's size");
static_assert(offsetof(CObject, m_pContactPhysical) == 0x18C, "CObject::m_pContactPhysical");
static_assert(sizeof(((CObject *)0)->m_pContactPhysical) == 4, "CObject::m_pContactPhysical: plugin-sdk's size");
static_assert(sizeof(CObject) == 0x194, "CObject");
static_assert(sizeof(CCutsceneObject) == 0x1A0, "CCutsceneObject");
static_assert(sizeof(CDarkel) == 0x1, "CDarkel");
static_assert(offsetof(CDirectory::DirectoryInfo, offset) == 0x0, "CDirectory::DirectoryInfo::offset");
static_assert(offsetof(CDirectory::DirectoryInfo, m_nOffset) == 0x0, "CDirectory::DirectoryInfo::m_nOffset");
static_assert(offsetof(CDirectory::DirectoryInfo, size) == 0x4, "CDirectory::DirectoryInfo::size");
static_assert(offsetof(CDirectory::DirectoryInfo, m_nSize) == 0x4, "CDirectory::DirectoryInfo::m_nSize");
static_assert(offsetof(CDirectory::DirectoryInfo, name) == 0x8, "CDirectory::DirectoryInfo::name");
static_assert(offsetof(CDirectory::DirectoryInfo, m_szName) == 0x8, "CDirectory::DirectoryInfo::m_szName");
static_assert(sizeof(CDirectory::DirectoryInfo) == 0x20, "CDirectory::DirectoryInfo");
static_assert(offsetof(CDirectory, maxEntries) == 0x4, "CDirectory::maxEntries");
static_assert(sizeof(((CDirectory *)0)->maxEntries) == 4, "CDirectory::maxEntries: plugin-sdk's size");
static_assert(offsetof(CDirectory, m_nCapacity) == 0x4, "CDirectory::m_nCapacity");
static_assert(sizeof(((CDirectory *)0)->m_nCapacity) == 4, "CDirectory::m_nCapacity: plugin-sdk's size");
static_assert(offsetof(CDirectory, numEntries) == 0x8, "CDirectory::numEntries");
static_assert(sizeof(((CDirectory *)0)->numEntries) == 4, "CDirectory::numEntries: plugin-sdk's size");
static_assert(offsetof(CDirectory, m_nNumEntries) == 0x8, "CDirectory::m_nNumEntries");
static_assert(sizeof(((CDirectory *)0)->m_nNumEntries) == 4, "CDirectory::m_nNumEntries: plugin-sdk's size");
static_assert(sizeof(CDirectory) == 0xC, "CDirectory");
static_assert(sizeof(CDraw) == 0x1, "CDraw");
static_assert(sizeof(CDummy) == 0x68, "CDummy");
static_assert(sizeof(CDummyPed) == 0x70, "CDummyPed");
static_assert(offsetof(CEmergencyPed, m_nEmergencyPedState) == 0x5F8, "CEmergencyPed::m_nEmergencyPedState");
static_assert(sizeof(((CEmergencyPed *)0)->m_nEmergencyPedState) == 4, "CEmergencyPed::m_nEmergencyPedState: plugin-sdk's size");
static_assert(offsetof(CEmergencyPed, field_5F8) == 0x5F8, "CEmergencyPed::field_5F8");
static_assert(sizeof(((CEmergencyPed *)0)->field_5F8) == 4, "CEmergencyPed::field_5F8: plugin-sdk's size");
static_assert(offsetof(CEmergencyPed, m_pAttendedAccident) == 0x5FC, "CEmergencyPed::m_pAttendedAccident");
static_assert(sizeof(((CEmergencyPed *)0)->m_pAttendedAccident) == 4, "CEmergencyPed::m_pAttendedAccident: plugin-sdk's size");
static_assert(offsetof(CEmergencyPed, field_5FC) == 0x5FC, "CEmergencyPed::field_5FC");
static_assert(sizeof(((CEmergencyPed *)0)->field_5FC) == 4, "CEmergencyPed::field_5FC: plugin-sdk's size");
static_assert(offsetof(CEmergencyPed, m_pAttendedFire) == 0x600, "CEmergencyPed::m_pAttendedFire");
static_assert(sizeof(((CEmergencyPed *)0)->m_pAttendedFire) == 4, "CEmergencyPed::m_pAttendedFire: plugin-sdk's size");
static_assert(offsetof(CEmergencyPed, field_600) == 0x600, "CEmergencyPed::field_600");
static_assert(sizeof(((CEmergencyPed *)0)->field_600) == 4, "CEmergencyPed::field_600: plugin-sdk's size");
static_assert(sizeof(CEmergencyPed) == 0x60C, "CEmergencyPed");
static_assert(sizeof(CEntryInfoNode) == 0x14, "CEntryInfoNode");
static_assert(sizeof(CEventList) == 0x1, "CEventList");
static_assert(sizeof(CExplosion) == 0x38, "CExplosion");
static_assert(sizeof(CFileMgr) == 0x1, "CFileMgr");
static_assert(offsetof(CFire, m_bIsOngoing) == 0x0, "CFire::m_bIsOngoing");
static_assert(offsetof(CFire, m_bActive) == 0x0, "CFire::m_bActive");
static_assert(offsetof(CFire, m_vecPos) == 0x4, "CFire::m_vecPos");
static_assert(offsetof(CFire, m_vecPosition) == 0x4, "CFire::m_vecPosition");
static_assert(offsetof(CFire, m_pEntity) == 0x10, "CFire::m_pEntity");
static_assert(offsetof(CFire, m_pEntityTarget) == 0x10, "CFire::m_pEntityTarget");
static_assert(offsetof(CFire, m_pSource) == 0x14, "CFire::m_pSource");
static_assert(offsetof(CFire, m_pEntityCreator) == 0x14, "CFire::m_pEntityCreator");
static_assert(offsetof(CFire, m_nExtinguishTime) == 0x18, "CFire::m_nExtinguishTime");
static_assert(offsetof(CFire, m_nTimeToBurn) == 0x18, "CFire::m_nTimeToBurn");
static_assert(offsetof(CFire, m_fStrength) == 0x24, "CFire::m_fStrength");
static_assert(offsetof(CFire, m_fParticleSize) == 0x24, "CFire::m_fParticleSize");
static_assert(sizeof(CFire) == 0x30, "CFire");
static_assert(offsetof(CFireManager, m_aFires) == 0x4, "CFireManager::m_aFires");
static_assert(sizeof(CFireManager) == 0xAE4, "CFireManager");
static_assert(sizeof(CFont) == 0x1, "CFont");
static_assert(sizeof(CGame) == 0x1, "CGame");
static_assert(sizeof(CGameLogic) == 0x1, "CGameLogic");
static_assert(offsetof(CGarage, m_eGarageType) == 0x0, "CGarage::m_eGarageType");
static_assert(offsetof(CGarage, m_eGarageState) == 0x1, "CGarage::m_eGarageState");
static_assert(offsetof(CGarage, m_nTargetModelIndex) == 0x8, "CGarage::m_nTargetModelIndex");
static_assert(offsetof(CGarage, m_pDoor1) == 0xC, "CGarage::m_pDoor1");
static_assert(offsetof(CGarage, m_bRotatedDoor) == 0x19, "CGarage::m_bRotatedDoor");
static_assert(offsetof(CGarage, m_vecCorner1) == 0x1C, "CGarage::m_vecCorner1");
static_assert(offsetof(CGarage, m_fInfZ) == 0x24, "CGarage::m_fInfZ");
static_assert(offsetof(CGarage, m_vDir1) == 0x28, "CGarage::m_vDir1");
static_assert(offsetof(CGarage, m_vDir2) == 0x30, "CGarage::m_vDir2");
static_assert(offsetof(CGarage, m_fSupZ) == 0x38, "CGarage::m_fSupZ");
static_assert(offsetof(CGarage, m_fDir1Len) == 0x3C, "CGarage::m_fDir1Len");
static_assert(offsetof(CGarage, m_fDir2Len) == 0x40, "CGarage::m_fDir2Len");
static_assert(offsetof(CGarage, m_fInfX) == 0x44, "CGarage::m_fInfX");
static_assert(offsetof(CGarage, m_fSupX) == 0x48, "CGarage::m_fSupX");
static_assert(offsetof(CGarage, m_fInfY) == 0x4C, "CGarage::m_fInfY");
static_assert(offsetof(CGarage, m_fSupY) == 0x50, "CGarage::m_fSupY");
static_assert(offsetof(CGarage, m_fDoorPos) == 0x54, "CGarage::m_fDoorPos");
static_assert(offsetof(CGarage, m_fDoorHeight) == 0x58, "CGarage::m_fDoorHeight");
static_assert(offsetof(CGarage, m_fDoor1Z) == 0x6C, "CGarage::m_fDoor1Z");
static_assert(offsetof(CGarage, m_pTarget) == 0x7C, "CGarage::m_pTarget");
static_assert(sizeof(CGarage) == 0xA8, "CGarage");
static_assert(sizeof(CGarages) == 0x1, "CGarages");
static_assert(sizeof(CGeneral) == 0x1, "CGeneral");
static_assert(sizeof(CGlass) == 0x1, "CGlass");
static_assert(offsetof(CHeli, m_heliStatus) == 0x2C0, "CHeli::m_heliStatus");
static_assert(offsetof(CHeli, m_nHeliState) == 0x2C0, "CHeli::m_nHeliState");
static_assert(offsetof(CHeli, m_nBulletDamage) == 0x324, "CHeli::m_nBulletDamage");
static_assert(sizeof(((CHeli *)0)->m_nBulletDamage) == 4, "CHeli::m_nBulletDamage: plugin-sdk's size");
static_assert(offsetof(CHeli, m_nDamagePoints) == 0x324, "CHeli::m_nDamagePoints");
static_assert(sizeof(((CHeli *)0)->m_nDamagePoints) == 4, "CHeli::m_nDamagePoints: plugin-sdk's size");
static_assert(sizeof(CHeli) == 0x360, "CHeli");
static_assert(sizeof(CHud) == 0x1, "CHud");
static_assert(offsetof(CKeyboardState, F) == 0x0, "CKeyboardState::F");
static_assert(offsetof(CKeyboardState, FKeys) == 0x0, "CKeyboardState::FKeys");
static_assert(offsetof(CKeyboardState, VK_KEYS) == 0x18, "CKeyboardState::VK_KEYS");
static_assert(offsetof(CKeyboardState, standardKeys) == 0x18, "CKeyboardState::standardKeys");
static_assert(offsetof(CKeyboardState, ESC) == 0x218, "CKeyboardState::ESC");
static_assert(offsetof(CKeyboardState, esc) == 0x218, "CKeyboardState::esc");
static_assert(offsetof(CKeyboardState, LEFT) == 0x22A, "CKeyboardState::LEFT");
static_assert(offsetof(CKeyboardState, left) == 0x22A, "CKeyboardState::left");
static_assert(offsetof(CKeyboardState, RIGHT) == 0x22C, "CKeyboardState::RIGHT");
static_assert(offsetof(CKeyboardState, right) == 0x22C, "CKeyboardState::right");
static_assert(offsetof(CKeyboardState, ENTER) == 0x23C, "CKeyboardState::ENTER");
static_assert(offsetof(CKeyboardState, enter) == 0x23C, "CKeyboardState::enter");
static_assert(offsetof(CKeyboardState, BACKSP) == 0x254, "CKeyboardState::BACKSP");
static_assert(offsetof(CKeyboardState, back) == 0x254, "CKeyboardState::back");
static_assert(offsetof(CKeyboardState, EXTENTER) == 0x25A, "CKeyboardState::EXTENTER");
static_assert(offsetof(CKeyboardState, extenter) == 0x25A, "CKeyboardState::extenter");
static_assert(offsetof(CKeyboardState, LSHIFT) == 0x25C, "CKeyboardState::LSHIFT");
static_assert(offsetof(CKeyboardState, lshift) == 0x25C, "CKeyboardState::lshift");
static_assert(offsetof(CKeyboardState, RSHIFT) == 0x25E, "CKeyboardState::RSHIFT");
static_assert(offsetof(CKeyboardState, rshift) == 0x25E, "CKeyboardState::rshift");
static_assert(offsetof(CKeyboardState, LCTRL) == 0x262, "CKeyboardState::LCTRL");
static_assert(offsetof(CKeyboardState, lctrl) == 0x262, "CKeyboardState::lctrl");
static_assert(offsetof(CKeyboardState, RCTRL) == 0x264, "CKeyboardState::RCTRL");
static_assert(offsetof(CKeyboardState, rctrl) == 0x264, "CKeyboardState::rctrl");
static_assert(sizeof(CKeyboardState) == 0x270, "CKeyboardState");
static_assert(offsetof(CMenuManager, m_PrefsLOD) == 0x1C, "CMenuManager::m_PrefsLOD");
static_assert(offsetof(CMenuManager, m_fPrefsLOD) == 0x1C, "CMenuManager::m_fPrefsLOD");
static_assert(offsetof(CMenuManager, m_PrefsUseWideScreen) == 0x22, "CMenuManager::m_PrefsUseWideScreen");
static_assert(sizeof(((CMenuManager *)0)->m_PrefsUseWideScreen) == 1, "CMenuManager::m_PrefsUseWideScreen: plugin-sdk's size");
static_assert(offsetof(CMenuManager, m_bPrefsUseWideScreen) == 0x22, "CMenuManager::m_bPrefsUseWideScreen");
static_assert(sizeof(((CMenuManager *)0)->m_bPrefsUseWideScreen) == 1, "CMenuManager::m_bPrefsUseWideScreen: plugin-sdk's size");
static_assert(offsetof(CMenuManager, m_PrefsFrameLimiter) == 0x25, "CMenuManager::m_PrefsFrameLimiter");
static_assert(sizeof(((CMenuManager *)0)->m_PrefsFrameLimiter) == 1, "CMenuManager::m_PrefsFrameLimiter: plugin-sdk's size");
static_assert(offsetof(CMenuManager, m_bPrefsFrameLimiter) == 0x25, "CMenuManager::m_bPrefsFrameLimiter");
static_assert(sizeof(((CMenuManager *)0)->m_bPrefsFrameLimiter) == 1, "CMenuManager::m_bPrefsFrameLimiter: plugin-sdk's size");
static_assert(offsetof(CMenuManager, m_nCurrOption) == 0x30, "CMenuManager::m_nCurrOption");
static_assert(offsetof(CMenuManager, m_nCurrentMenuEntry) == 0x30, "CMenuManager::m_nCurrentMenuEntry");
static_assert(offsetof(CMenuManager, m_bMenuMapActive) == 0x35, "CMenuManager::m_bMenuMapActive");
static_assert(offsetof(CMenuManager, m_bDrawRadarOrMap) == 0x35, "CMenuManager::m_bDrawRadarOrMap");
static_assert(offsetof(CMenuManager, m_bMenuActive) == 0x38, "CMenuManager::m_bMenuActive");
static_assert(offsetof(CMenuManager, m_nCurrScreen) == 0xF8, "CMenuManager::m_nCurrScreen");
static_assert(offsetof(CMenuManager, m_nCurrentMenuPage) == 0xF8, "CMenuManager::m_nCurrentMenuPage");
static_assert(offsetof(CMenuManager, m_nCurrSaveSlot) == 0x100, "CMenuManager::m_nCurrSaveSlot");
static_assert(offsetof(CMenuManager, m_nCurrentSaveSlot) == 0x100, "CMenuManager::m_nCurrentSaveSlot");
static_assert(sizeof(CMenuManager) == 0x684, "CMenuManager");
static_assert(offsetof(tMessage, m_pText) == 0x0, "tMessage::m_pText");
static_assert(offsetof(tMessage, m_nFlag) == 0x4, "tMessage::m_nFlag");
static_assert(offsetof(tMessage, m_nTime) == 0x8, "tMessage::m_nTime");
static_assert(offsetof(tMessage, m_nStartTime) == 0xC, "tMessage::m_nStartTime");
static_assert(offsetof(tMessage, m_nNumber) == 0x10, "tMessage::m_nNumber");
static_assert(offsetof(tMessage, m_pString) == 0x28, "tMessage::m_pString");
static_assert(sizeof(tMessage) == 0x2C, "tMessage");
static_assert(offsetof(tBigMessage, m_Stack) == 0x0, "tBigMessage::m_Stack");
static_assert(sizeof(tBigMessage) == 0xB0, "tBigMessage");
static_assert(sizeof(CMessages) == 0x1, "CMessages");
static_assert(sizeof(CMissionCleanup) == 0x194, "CMissionCleanup");
static_assert(sizeof(CModelInfo) == 0x1, "CModelInfo");
static_assert(offsetof(CMouseControllerState, LMB) == 0x0, "CMouseControllerState::LMB");
static_assert(sizeof(((CMouseControllerState *)0)->LMB) == 1, "CMouseControllerState::LMB: plugin-sdk's size");
static_assert(offsetof(CMouseControllerState, lmb) == 0x0, "CMouseControllerState::lmb");
static_assert(sizeof(((CMouseControllerState *)0)->lmb) == 1, "CMouseControllerState::lmb: plugin-sdk's size");
static_assert(offsetof(CMouseControllerState, RMB) == 0x1, "CMouseControllerState::RMB");
static_assert(sizeof(((CMouseControllerState *)0)->RMB) == 1, "CMouseControllerState::RMB: plugin-sdk's size");
static_assert(offsetof(CMouseControllerState, rmb) == 0x1, "CMouseControllerState::rmb");
static_assert(sizeof(((CMouseControllerState *)0)->rmb) == 1, "CMouseControllerState::rmb: plugin-sdk's size");
static_assert(offsetof(CMouseControllerState, WHEELUP) == 0x3, "CMouseControllerState::WHEELUP");
static_assert(sizeof(((CMouseControllerState *)0)->WHEELUP) == 1, "CMouseControllerState::WHEELUP: plugin-sdk's size");
static_assert(offsetof(CMouseControllerState, wheelUp) == 0x3, "CMouseControllerState::wheelUp");
static_assert(sizeof(((CMouseControllerState *)0)->wheelUp) == 1, "CMouseControllerState::wheelUp: plugin-sdk's size");
static_assert(offsetof(CMouseControllerState, WHEELDN) == 0x4, "CMouseControllerState::WHEELDN");
static_assert(sizeof(((CMouseControllerState *)0)->WHEELDN) == 1, "CMouseControllerState::WHEELDN: plugin-sdk's size");
static_assert(offsetof(CMouseControllerState, wheelDown) == 0x4, "CMouseControllerState::wheelDown");
static_assert(sizeof(((CMouseControllerState *)0)->wheelDown) == 1, "CMouseControllerState::wheelDown: plugin-sdk's size");
static_assert(offsetof(CMouseControllerState, x) == 0x8, "CMouseControllerState::x");
static_assert(sizeof(CMouseControllerState) == 0x10, "CMouseControllerState");
static_assert(offsetof(COnscreenCounterEntry, m_nCounterOffset) == 0x0, "COnscreenCounterEntry::m_nCounterOffset");
static_assert(offsetof(COnscreenCounterEntry, m_nVarId) == 0x0, "COnscreenCounterEntry::m_nVarId");
static_assert(offsetof(COnscreenCounterEntry, m_aCounterText) == 0x4, "COnscreenCounterEntry::m_aCounterText");
static_assert(offsetof(COnscreenCounterEntry, m_acDescriptionTextKey) == 0x4, "COnscreenCounterEntry::m_acDescriptionTextKey");
static_assert(offsetof(COnscreenCounterEntry, m_nType) == 0xE, "COnscreenCounterEntry::m_nType");
static_assert(sizeof(COnscreenCounterEntry) == 0x3C, "COnscreenCounterEntry");
static_assert(offsetof(COnscreenTimerEntry, m_nClockOffset) == 0x0, "COnscreenTimerEntry::m_nClockOffset");
static_assert(offsetof(COnscreenTimerEntry, m_nVarId) == 0x0, "COnscreenTimerEntry::m_nVarId");
static_assert(offsetof(COnscreenTimerEntry, m_aClockText) == 0x4, "COnscreenTimerEntry::m_aClockText");
static_assert(offsetof(COnscreenTimerEntry, m_acDescriptionTextKey) == 0x4, "COnscreenTimerEntry::m_acDescriptionTextKey");
static_assert(sizeof(COnscreenTimerEntry) == 0x3C, "COnscreenTimerEntry");
static_assert(offsetof(COnscreenTimer, m_sClocks) == 0x0, "COnscreenTimer::m_sClocks");
static_assert(offsetof(COnscreenTimer, m_aClocks) == 0x0, "COnscreenTimer::m_aClocks");
static_assert(offsetof(COnscreenTimer, m_sCounters) == 0x3C, "COnscreenTimer::m_sCounters");
static_assert(offsetof(COnscreenTimer, m_aCounters) == 0x3C, "COnscreenTimer::m_aCounters");
static_assert(offsetof(COnscreenTimer, m_bDisabled) == 0xF1, "COnscreenTimer::m_bDisabled");
static_assert(offsetof(COnscreenTimer, m_bTimerFeezed) == 0xF1, "COnscreenTimer::m_bTimerFeezed");
static_assert(sizeof(COnscreenTimer) == 0xF4, "COnscreenTimer");
static_assert(offsetof(CPad, NewState) == 0x0, "CPad::NewState");
static_assert(offsetof(CPad, OldState) == 0x2A, "CPad::OldState");
static_assert(offsetof(CPad, Mode) == 0xEC, "CPad::Mode");
static_assert(offsetof(CPad, DisablePlayerControls) == 0xF0, "CPad::DisablePlayerControls");
static_assert(sizeof(((CPad *)0)->DisablePlayerControls) == 2, "CPad::DisablePlayerControls: plugin-sdk's size");
static_assert(offsetof(CPad, bHornHistory) == 0xF3, "CPad::bHornHistory");
static_assert(offsetof(CPad, iCurrHornHistory) == 0xF8, "CPad::iCurrHornHistory");
static_assert(sizeof(((CPad *)0)->iCurrHornHistory) == 1, "CPad::iCurrHornHistory: plugin-sdk's size");
static_assert(offsetof(CPad, bApplyBrakes) == 0xFA, "CPad::bApplyBrakes");
static_assert(sizeof(CPad) == 0x114, "CPad");
static_assert(sizeof(CPager) == 0x1, "CPager");
static_assert(sizeof(CParticle) == 0x58, "CParticle");
static_assert(offsetof(CParticleObject, m_nRemoveTimer) == 0x54, "CParticleObject::m_nRemoveTimer");
static_assert(offsetof(CParticleObject, m_Type) == 0x58, "CParticleObject::m_Type");
static_assert(offsetof(CParticleObject, m_nState) == 0x64, "CParticleObject::m_nState");
static_assert(offsetof(CParticleObject, m_vecTarget) == 0x68, "CParticleObject::m_vecTarget");
static_assert(offsetof(CParticleObject, m_fSize) == 0x78, "CParticleObject::m_fSize");
static_assert(offsetof(CParticleObject, m_Color) == 0x7C, "CParticleObject::m_Color");
static_assert(offsetof(CParticleObject, m_bRemove) == 0x80, "CParticleObject::m_bRemove");
static_assert(sizeof(CParticleObject) == 0x84, "CParticleObject");
static_assert(offsetof(CPathNode, x) == 0x4, "CPathNode::x");
static_assert(offsetof(CPathNode, m_wPosX) == 0x4, "CPathNode::m_wPosX");
static_assert(offsetof(CPathNode, y) == 0x6, "CPathNode::y");
static_assert(offsetof(CPathNode, m_wPosY) == 0x6, "CPathNode::m_wPosY");
static_assert(offsetof(CPathNode, z) == 0x8, "CPathNode::z");
static_assert(offsetof(CPathNode, m_wPosZ) == 0x8, "CPathNode::m_wPosZ");
static_assert(offsetof(CPathNode, firstLink) == 0xC, "CPathNode::firstLink");
static_assert(offsetof(CPathNode, field_C) == 0xC, "CPathNode::field_C");
static_assert(sizeof(CPathNode) == 0x14, "CPathNode");
static_assert(offsetof(CPathFind, m_pathNodes) == 0x0, "CPathFind::m_pathNodes");
static_assert(offsetof(CPathFind, m_connections) == 0x3A980, "CPathFind::m_connections");
static_assert(offsetof(CPathFind, m_numPathNodes) == 0x537F0, "CPathFind::m_numPathNodes");
static_assert(offsetof(CPathFind, m_numCarPathNodes) == 0x537F4, "CPathFind::m_numCarPathNodes");
static_assert(sizeof(CPathFind) == 0x5600C, "CPathFind");
static_assert(offsetof(CPedModelInfo, m_animGroup) == 0x30, "CPedModelInfo::m_animGroup");
static_assert(offsetof(CPedModelInfo, m_nAnigGroupId) == 0x30, "CPedModelInfo::m_nAnigGroupId");
static_assert(offsetof(CPedModelInfo, m_pedType) == 0x34, "CPedModelInfo::m_pedType");
static_assert(sizeof(((CPedModelInfo *)0)->m_pedType) == 4, "CPedModelInfo::m_pedType: plugin-sdk's size");
static_assert(offsetof(CPedModelInfo, m_nPedType) == 0x34, "CPedModelInfo::m_nPedType");
static_assert(sizeof(((CPedModelInfo *)0)->m_nPedType) == 4, "CPedModelInfo::m_nPedType: plugin-sdk's size");
static_assert(offsetof(CPedModelInfo, m_pedStatType) == 0x38, "CPedModelInfo::m_pedStatType");
static_assert(sizeof(((CPedModelInfo *)0)->m_pedStatType) == 4, "CPedModelInfo::m_pedStatType: plugin-sdk's size");
static_assert(offsetof(CPedModelInfo, m_nPedStatType) == 0x38, "CPedModelInfo::m_nPedStatType");
static_assert(sizeof(((CPedModelInfo *)0)->m_nPedStatType) == 4, "CPedModelInfo::m_nPedStatType: plugin-sdk's size");
static_assert(offsetof(CPedModelInfo, m_carsCanDrive) == 0x3C, "CPedModelInfo::m_carsCanDrive");
static_assert(offsetof(CPedModelInfo, m_nCarsCanDriveMask) == 0x3C, "CPedModelInfo::m_nCarsCanDriveMask");
static_assert(sizeof(CPedModelInfo) == 0x48, "CPedModelInfo");
static_assert(offsetof(CPedStats, m_flags) == 0x30, "CPedStats::m_flags");
static_assert(sizeof(CPedStats) == 0x34, "CPedStats");
static_assert(offsetof(CPedType, m_flag) == 0x0, "CPedType::m_flag");
static_assert(sizeof(((CPedType *)0)->m_flag) == 4, "CPedType::m_flag: plugin-sdk's size");
static_assert(offsetof(CPedType, m_Type) == 0x0, "CPedType::m_Type");
static_assert(sizeof(((CPedType *)0)->m_Type) == 4, "CPedType::m_Type: plugin-sdk's size");
static_assert(sizeof(CPedType) == 0x20, "CPedType");
static_assert(offsetof(CPhone, m_vecPos) == 0x0, "CPhone::m_vecPos");
static_assert(offsetof(CPhone, m_pEntity) == 0x28, "CPhone::m_pEntity");
static_assert(sizeof(((CPhone *)0)->m_pEntity) == 4, "CPhone::m_pEntity: plugin-sdk's size");
static_assert(offsetof(CPhone, m_nState) == 0x2C, "CPhone::m_nState");
static_assert(sizeof(((CPhone *)0)->m_nState) == 4, "CPhone::m_nState: plugin-sdk's size");
static_assert(offsetof(CPhone, m_visibleToCam) == 0x30, "CPhone::m_visibleToCam");
static_assert(sizeof(((CPhone *)0)->m_visibleToCam) == 1, "CPhone::m_visibleToCam: plugin-sdk's size");
static_assert(offsetof(CPhone, m_bPlayerIsClose) == 0x30, "CPhone::m_bPlayerIsClose");
static_assert(sizeof(((CPhone *)0)->m_bPlayerIsClose) == 1, "CPhone::m_bPlayerIsClose: plugin-sdk's size");
static_assert(sizeof(CPhone) == 0x34, "CPhone");
static_assert(offsetof(CPhoneInfo, m_nMax) == 0x0, "CPhoneInfo::m_nMax");
static_assert(offsetof(CPhoneInfo, m_nTotalPhones) == 0x0, "CPhoneInfo::m_nTotalPhones");
static_assert(offsetof(CPhoneInfo, m_nScriptPhonesMax) == 0x4, "CPhoneInfo::m_nScriptPhonesMax");
static_assert(offsetof(CPhoneInfo, m_nFirstFreeIndex) == 0x4, "CPhoneInfo::m_nFirstFreeIndex");
static_assert(offsetof(CPhoneInfo, m_aPhones) == 0x8, "CPhoneInfo::m_aPhones");
static_assert(sizeof(CPhoneInfo) == 0xA30, "CPhoneInfo");
static_assert(offsetof(CPickup, m_vecPos) == 0x0, "CPickup::m_vecPos");
static_assert(offsetof(CPickup, vecPos) == 0x0, "CPickup::vecPos");
static_assert(offsetof(CPickup, m_fRevenue) == 0xC, "CPickup::m_fRevenue");
static_assert(offsetof(CPickup, fStandProximity) == 0xC, "CPickup::fStandProximity");
static_assert(offsetof(CPickup, m_pObject) == 0x10, "CPickup::m_pObject");
static_assert(sizeof(((CPickup *)0)->m_pObject) == 4, "CPickup::m_pObject: plugin-sdk's size");
static_assert(offsetof(CPickup, pObject) == 0x10, "CPickup::pObject");
static_assert(sizeof(((CPickup *)0)->pObject) == 4, "CPickup::pObject: plugin-sdk's size");
static_assert(offsetof(CPickup, m_nQuantity) == 0x18, "CPickup::m_nQuantity");
static_assert(offsetof(CPickup, dwPickupQuantity) == 0x18, "CPickup::dwPickupQuantity");
static_assert(offsetof(CPickup, m_nTimer) == 0x1C, "CPickup::m_nTimer");
static_assert(sizeof(((CPickup *)0)->m_nTimer) == 4, "CPickup::m_nTimer: plugin-sdk's size");
static_assert(offsetof(CPickup, nTimer) == 0x1C, "CPickup::nTimer");
static_assert(sizeof(((CPickup *)0)->nTimer) == 4, "CPickup::nTimer: plugin-sdk's size");
static_assert(offsetof(CPickup, m_nMoneySpeed) == 0x20, "CPickup::m_nMoneySpeed");
static_assert(offsetof(CPickup, wMoneySpeed) == 0x20, "CPickup::wMoneySpeed");
static_assert(offsetof(CPickup, m_eModelIndex) == 0x22, "CPickup::m_eModelIndex");
static_assert(offsetof(CPickup, nModelId) == 0x22, "CPickup::nModelId");
static_assert(offsetof(CPickup, m_nIndex) == 0x24, "CPickup::m_nIndex");
static_assert(offsetof(CPickup, wUniqueId) == 0x24, "CPickup::wUniqueId");
static_assert(offsetof(CPickup, m_eType) == 0x2E, "CPickup::m_eType");
static_assert(offsetof(CPickup, bPickupType) == 0x2E, "CPickup::bPickupType");
static_assert(offsetof(CPickup, m_bRemoved) == 0x2F, "CPickup::m_bRemoved");
static_assert(offsetof(CPickup, bRemoved) == 0x2F, "CPickup::bRemoved");
static_assert(sizeof(CPickup) == 0x34, "CPickup");
static_assert(sizeof(CPickups) == 0x1, "CPickups");
static_assert(offsetof(CPlayerInfo, m_pPed) == 0x0, "CPlayerInfo::m_pPed");
static_assert(offsetof(CPlayerInfo, m_pRemoteVehicle) == 0x4, "CPlayerInfo::m_pRemoteVehicle");
static_assert(offsetof(CPlayerInfo, m_nMoney) == 0xA0, "CPlayerInfo::m_nMoney");
static_assert(offsetof(CPlayerInfo, m_nVisibleMoney) == 0xA4, "CPlayerInfo::m_nVisibleMoney");
static_assert(offsetof(CPlayerInfo, m_nDisplayMoney) == 0xA4, "CPlayerInfo::m_nDisplayMoney");
static_assert(offsetof(CPlayerInfo, m_nCollectedPackages) == 0xA8, "CPlayerInfo::m_nCollectedPackages");
static_assert(offsetof(CPlayerInfo, m_nCollectablesCollected) == 0xA8, "CPlayerInfo::m_nCollectablesCollected");
static_assert(offsetof(CPlayerInfo, m_nTotalPackages) == 0xAC, "CPlayerInfo::m_nTotalPackages");
static_assert(offsetof(CPlayerInfo, m_nCollectablesTotal) == 0xAC, "CPlayerInfo::m_nCollectablesTotal");
static_assert(offsetof(CPlayerInfo, m_WBState) == 0xCC, "CPlayerInfo::m_WBState");
static_assert(sizeof(((CPlayerInfo *)0)->m_WBState) == 1, "CPlayerInfo::m_WBState: plugin-sdk's size");
static_assert(offsetof(CPlayerInfo, m_nPlayerState) == 0xCC, "CPlayerInfo::m_nPlayerState");
static_assert(sizeof(((CPlayerInfo *)0)->m_nPlayerState) == 1, "CPlayerInfo::m_nPlayerState: plugin-sdk's size");
static_assert(offsetof(CPlayerInfo, m_bInRemoteMode) == 0xD4, "CPlayerInfo::m_bInRemoteMode");
static_assert(offsetof(CPlayerInfo, m_bFadeAfterRemoteVehicleExplosion) == 0xD4, "CPlayerInfo::m_bFadeAfterRemoteVehicleExplosion");
static_assert(offsetof(CPlayerInfo, m_nLastTimeCarSpentOnTwoWheels) == 0x110, "CPlayerInfo::m_nLastTimeCarSpentOnTwoWheels");
static_assert(offsetof(CPlayerInfo, field_110) == 0x110, "CPlayerInfo::field_110");
static_assert(offsetof(CPlayerInfo, m_nLastDistanceCarTravelledOnTwoWheels) == 0x114, "CPlayerInfo::m_nLastDistanceCarTravelledOnTwoWheels");
static_assert(offsetof(CPlayerInfo, field_114) == 0x114, "CPlayerInfo::field_114");
static_assert(offsetof(CPlayerInfo, m_nLastTimeSpentOnWheelie) == 0x118, "CPlayerInfo::m_nLastTimeSpentOnWheelie");
static_assert(offsetof(CPlayerInfo, field_118) == 0x118, "CPlayerInfo::field_118");
static_assert(offsetof(CPlayerInfo, m_nLastDistanceTravelledOnWheelie) == 0x11C, "CPlayerInfo::m_nLastDistanceTravelledOnWheelie");
static_assert(offsetof(CPlayerInfo, field_11C) == 0x11C, "CPlayerInfo::field_11C");
static_assert(offsetof(CPlayerInfo, m_nLastTimeSpentOnStoppie) == 0x120, "CPlayerInfo::m_nLastTimeSpentOnStoppie");
static_assert(offsetof(CPlayerInfo, field_120) == 0x120, "CPlayerInfo::field_120");
static_assert(offsetof(CPlayerInfo, m_nLastDistanceTravelledOnStoppie) == 0x124, "CPlayerInfo::m_nLastDistanceTravelledOnStoppie");
static_assert(offsetof(CPlayerInfo, field_124) == 0x124, "CPlayerInfo::field_124");
static_assert(offsetof(CPlayerInfo, m_nHavocLevel) == 0x138, "CPlayerInfo::m_nHavocLevel");
static_assert(sizeof(((CPlayerInfo *)0)->m_nHavocLevel) == 4, "CPlayerInfo::m_nHavocLevel: plugin-sdk's size");
static_assert(offsetof(CPlayerInfo, field_138) == 0x138, "CPlayerInfo::field_138");
static_assert(sizeof(((CPlayerInfo *)0)->field_138) == 4, "CPlayerInfo::field_138: plugin-sdk's size");
static_assert(offsetof(CPlayerInfo, m_bInfiniteSprint) == 0x140, "CPlayerInfo::m_bInfiniteSprint");
static_assert(offsetof(CPlayerInfo, m_bFastReload) == 0x141, "CPlayerInfo::m_bFastReload");
static_assert(offsetof(CPlayerInfo, m_bFireproof) == 0x142, "CPlayerInfo::m_bFireproof");
static_assert(offsetof(CPlayerInfo, m_bFireProof) == 0x142, "CPlayerInfo::m_bFireProof");
static_assert(offsetof(CPlayerInfo, m_nMaxHealth) == 0x143, "CPlayerInfo::m_nMaxHealth");
static_assert(offsetof(CPlayerInfo, m_nMaxArmour) == 0x144, "CPlayerInfo::m_nMaxArmour");
static_assert(offsetof(CPlayerInfo, m_bGetOutOfJailFree) == 0x145, "CPlayerInfo::m_bGetOutOfJailFree");
static_assert(offsetof(CPlayerInfo, m_bGetOutOfHospitalFree) == 0x146, "CPlayerInfo::m_bGetOutOfHospitalFree");
static_assert(offsetof(CPlayerInfo, m_bDriveByAllowed) == 0x147, "CPlayerInfo::m_bDriveByAllowed");
static_assert(offsetof(CPlayerInfo, m_bCanDoDriveBy) == 0x147, "CPlayerInfo::m_bCanDoDriveBy");
static_assert(sizeof(CPlayerInfo) == 0x170, "CPlayerInfo");
static_assert(offsetof(CPlayerPed, m_pWanted) == 0x5F4, "CPlayerPed::m_pWanted");
static_assert(offsetof(CPlayerPed, m_pArrestingCop) == 0x5F8, "CPlayerPed::m_pArrestingCop");
static_assert(offsetof(CPlayerPed, m_fMoveSpeed) == 0x5FC, "CPlayerPed::m_fMoveSpeed");
static_assert(offsetof(CPlayerPed, m_nSelectedWepSlot) == 0x60C, "CPlayerPed::m_nSelectedWepSlot");
static_assert(sizeof(((CPlayerPed *)0)->m_nSelectedWepSlot) == 1, "CPlayerPed::m_nSelectedWepSlot: plugin-sdk's size");
static_assert(offsetof(CPlayerPed, m_nHitAnimDelayTimer) == 0x614, "CPlayerPed::m_nHitAnimDelayTimer");
static_assert(sizeof(((CPlayerPed *)0)->m_nHitAnimDelayTimer) == 4, "CPlayerPed::m_nHitAnimDelayTimer: plugin-sdk's size");
static_assert(offsetof(CPlayerPed, m_nShotDelay) == 0x614, "CPlayerPed::m_nShotDelay");
static_assert(sizeof(((CPlayerPed *)0)->m_nShotDelay) == 4, "CPlayerPed::m_nShotDelay: plugin-sdk's size");
static_assert(offsetof(CPlayerPed, m_fAttackButtonCounter) == 0x618, "CPlayerPed::m_fAttackButtonCounter");
static_assert(offsetof(CPlayerPed, m_bHaveTargetSelected) == 0x61C, "CPlayerPed::m_bHaveTargetSelected");
static_assert(offsetof(CPlayerPed, m_nDrunkenness) == 0x638, "CPlayerPed::m_nDrunkenness");
static_assert(offsetof(CPlayerPed, m_nFadeDrunkenness) == 0x639, "CPlayerPed::m_nFadeDrunkenness");
static_assert(offsetof(CPlayerPed, m_bAdrenalineActive) == 0x63B, "CPlayerPed::m_bAdrenalineActive");
static_assert(offsetof(CPlayerPed, m_bAdrenaline) == 0x63B, "CPlayerPed::m_bAdrenaline");
static_assert(offsetof(CPlayerPed, m_bCanBeDamaged) == 0x63D, "CPlayerPed::m_bCanBeDamaged");
static_assert(offsetof(CPlayerPed, m_bDrunkVisualsWearOff) == 0x63D, "CPlayerPed::m_bDrunkVisualsWearOff");
static_assert(offsetof(CPlayerPed, m_fFPSMoveHeading) == 0x6C0, "CPlayerPed::m_fFPSMoveHeading");
static_assert(sizeof(CPlayerPed) == 0x6D8, "CPlayerPed");
static_assert(sizeof(CPointLights) == 0x1, "CPointLights");
static_assert(sizeof(CPools) == 0x1, "CPools");
static_assert(sizeof(CPopulation) == 0x1, "CPopulation");
static_assert(sizeof(CProjectile) == 0x194, "CProjectile");
static_assert(offsetof(CProjectileInfo, m_eWeaponType) == 0x0, "CProjectileInfo::m_eWeaponType");
static_assert(sizeof(((CProjectileInfo *)0)->m_eWeaponType) == 4, "CProjectileInfo::m_eWeaponType: plugin-sdk's size");
static_assert(offsetof(CProjectileInfo, nWeaponId) == 0x0, "CProjectileInfo::nWeaponId");
static_assert(sizeof(((CProjectileInfo *)0)->nWeaponId) == 4, "CProjectileInfo::nWeaponId: plugin-sdk's size");
static_assert(offsetof(CProjectileInfo, m_pSource) == 0x4, "CProjectileInfo::m_pSource");
static_assert(offsetof(CProjectileInfo, pSource) == 0x4, "CProjectileInfo::pSource");
static_assert(offsetof(CProjectileInfo, m_bInUse) == 0xC, "CProjectileInfo::m_bInUse");
static_assert(offsetof(CProjectileInfo, bInUse) == 0xC, "CProjectileInfo::bInUse");
static_assert(sizeof(CProjectileInfo) == 0x1C, "CProjectileInfo");
static_assert(sizeof(CPtrList) == 0x4, "CPtrList");
static_assert(sizeof(CPtrNode) == 0xC, "CPtrNode");
static_assert(sizeof(CRadar) == 0x1, "CRadar");
static_assert(offsetof(CReference, next) == 0x0, "CReference::next");
static_assert(offsetof(CReference, pentity) == 0x4, "CReference::pentity");
static_assert(sizeof(CReference) == 0x8, "CReference");
static_assert(sizeof(CReferences) == 0x1, "CReferences");
static_assert(sizeof(CRemote) == 0x1, "CRemote");
static_assert(sizeof(CRenderer) == 0x1, "CRenderer");
static_assert(sizeof(CRestart) == 0x1, "CRestart");
static_assert(sizeof(CRopes) == 0x1, "CRopes");
static_assert(sizeof(CRubbish) == 0x1, "CRubbish");
static_assert(offsetof(CRunningScript, next) == 0x0, "CRunningScript::next");
static_assert(offsetof(CRunningScript, m_pNext) == 0x0, "CRunningScript::m_pNext");
static_assert(offsetof(CRunningScript, m_abScriptName) == 0x8, "CRunningScript::m_abScriptName");
static_assert(offsetof(CRunningScript, m_szName) == 0x8, "CRunningScript::m_szName");
static_assert(offsetof(CRunningScript, m_nIp) == 0x10, "CRunningScript::m_nIp");
static_assert(sizeof(((CRunningScript *)0)->m_nIp) == 4, "CRunningScript::m_nIp: plugin-sdk's size");
static_assert(offsetof(CRunningScript, m_anStack) == 0x14, "CRunningScript::m_anStack");
static_assert(offsetof(CRunningScript, m_nStackPointer) == 0x2C, "CRunningScript::m_nStackPointer");
static_assert(offsetof(CRunningScript, m_nSP) == 0x2C, "CRunningScript::m_nSP");
static_assert(offsetof(CRunningScript, m_anLocalVariables) == 0x30, "CRunningScript::m_anLocalVariables");
static_assert(offsetof(CRunningScript, m_bIsActive) == 0x78, "CRunningScript::m_bIsActive");
static_assert(offsetof(CRunningScript, m_bCondResult) == 0x79, "CRunningScript::m_bCondResult");
static_assert(offsetof(CRunningScript, m_bIsMissionScript) == 0x7A, "CRunningScript::m_bIsMissionScript");
static_assert(offsetof(CRunningScript, m_bUseMissionCleanup) == 0x7A, "CRunningScript::m_bUseMissionCleanup");
static_assert(offsetof(CRunningScript, m_nWakeTime) == 0x7C, "CRunningScript::m_nWakeTime");
static_assert(sizeof(((CRunningScript *)0)->m_nWakeTime) == 4, "CRunningScript::m_nWakeTime: plugin-sdk's size");
static_assert(offsetof(CRunningScript, m_nAndOrState) == 0x80, "CRunningScript::m_nAndOrState");
static_assert(offsetof(CRunningScript, m_nLogicalOp) == 0x80, "CRunningScript::m_nLogicalOp");
static_assert(offsetof(CRunningScript, m_bNotFlag) == 0x82, "CRunningScript::m_bNotFlag");
static_assert(offsetof(CRunningScript, m_bMissionFlag) == 0x85, "CRunningScript::m_bMissionFlag");
static_assert(offsetof(CRunningScript, m_bIsMission) == 0x85, "CRunningScript::m_bIsMission");
static_assert(sizeof(CRunningScript) == 0x88, "CRunningScript");
static_assert(sizeof(CScrollBar) == 0x60, "CScrollBar");
static_assert(sizeof(CShadows) == 0x1, "CShadows");
static_assert(sizeof(CShotInfo) == 0x2C, "CShotInfo");
static_assert(sizeof(CSpecialFX) == 0x1, "CSpecialFX");
static_assert(sizeof(CSprite2d) == 0x4, "CSprite2d");
static_assert(sizeof(CStats) == 0x1, "CStats");
static_assert(offsetof(CStinger, bIsDeployed) == 0x0, "CStinger::bIsDeployed");
static_assert(sizeof(CStinger) == 0x234, "CStinger");
static_assert(sizeof(CStoredCollPoly) == 0x28, "CStoredCollPoly");
static_assert(sizeof(CStreaming) == 0x1, "CStreaming");
static_assert(offsetof(CStreamingInfo, m_loadState) == 0x8, "CStreamingInfo::m_loadState");
static_assert(offsetof(CStreamingInfo, m_nLoadState) == 0x8, "CStreamingInfo::m_nLoadState");
static_assert(offsetof(CStreamingInfo, m_flags) == 0x9, "CStreamingInfo::m_flags");
static_assert(offsetof(CStreamingInfo, m_nFlags) == 0x9, "CStreamingInfo::m_nFlags");
static_assert(offsetof(CStreamingInfo, cdPosn) == 0xC, "CStreamingInfo::cdPosn");
static_assert(offsetof(CStreamingInfo, m_nCdPosn) == 0xC, "CStreamingInfo::m_nCdPosn");
static_assert(offsetof(CStreamingInfo, cdSize) == 0x10, "CStreamingInfo::cdSize");
static_assert(offsetof(CStreamingInfo, m_nCdSize) == 0x10, "CStreamingInfo::m_nCdSize");
static_assert(sizeof(CStreamingInfo) == 0x14, "CStreamingInfo");
static_assert(sizeof(CText) == 0x468, "CText");
static_assert(sizeof(CTheCarGenerators) == 0x1, "CTheCarGenerators");
static_assert(offsetof(tBuildingSwap, m_pBuilding) == 0x0, "tBuildingSwap::m_pBuilding");
static_assert(offsetof(tBuildingSwap, m_nNewModel) == 0x4, "tBuildingSwap::m_nNewModel");
static_assert(offsetof(tBuildingSwap, m_nOldModel) == 0x8, "tBuildingSwap::m_nOldModel");
static_assert(sizeof(tBuildingSwap) == 0xC, "tBuildingSwap");
static_assert(offsetof(script_sphere_struct, m_bInUse) == 0x0, "script_sphere_struct::m_bInUse");
static_assert(offsetof(script_sphere_struct, m_vecCenter) == 0x8, "script_sphere_struct::m_vecCenter");
static_assert(offsetof(script_sphere_struct, m_fRadius) == 0x14, "script_sphere_struct::m_fRadius");
static_assert(sizeof(script_sphere_struct) == 0x18, "script_sphere_struct");
static_assert(offsetof(tUsedObject, index) == 0x18, "tUsedObject::index");
static_assert(sizeof(tUsedObject) == 0x1C, "tUsedObject");
static_assert(sizeof(CTheScripts) == 0x1, "CTheScripts");
static_assert(sizeof(CTheZones) == 0x1, "CTheZones");
static_assert(sizeof(CTimeCycle) == 0x1, "CTimeCycle");
static_assert(sizeof(CTimer) == 0x1, "CTimer");
static_assert(sizeof(CTrafficLights) == 0x1, "CTrafficLights");
static_assert(sizeof(CTreadable) == 0x64, "CTreadable");
static_assert(sizeof(CTxdStore) == 0x1, "CTxdStore");
static_assert(sizeof(CUserDisplay) == 0x1, "CUserDisplay");
static_assert(offsetof(CVehicleModelInfo, m_vehicleType) == 0x3C, "CVehicleModelInfo::m_vehicleType");
static_assert(sizeof(((CVehicleModelInfo *)0)->m_vehicleType) == 4, "CVehicleModelInfo::m_vehicleType: plugin-sdk's size");
static_assert(offsetof(CVehicleModelInfo, m_nVehicleType) == 0x3C, "CVehicleModelInfo::m_nVehicleType");
static_assert(sizeof(((CVehicleModelInfo *)0)->m_nVehicleType) == 4, "CVehicleModelInfo::m_nVehicleType: plugin-sdk's size");
static_assert(offsetof(CVehicleModelInfo, m_numDoors) == 0x48, "CVehicleModelInfo::m_numDoors");
static_assert(sizeof(((CVehicleModelInfo *)0)->m_numDoors) == 1, "CVehicleModelInfo::m_numDoors: plugin-sdk's size");
static_assert(offsetof(CVehicleModelInfo, m_nNumDoors) == 0x48, "CVehicleModelInfo::m_nNumDoors");
static_assert(sizeof(((CVehicleModelInfo *)0)->m_nNumDoors) == 1, "CVehicleModelInfo::m_nNumDoors: plugin-sdk's size");
static_assert(offsetof(CVehicleModelInfo, m_positions) == 0x50, "CVehicleModelInfo::m_positions");
static_assert(offsetof(CVehicleModelInfo, m_avDummyPos) == 0x50, "CVehicleModelInfo::m_avDummyPos");
static_assert(sizeof(CVehicleModelInfo) == 0x174, "CVehicleModelInfo");
static_assert(sizeof(CVisibilityPlugins) == 0x1, "CVisibilityPlugins");
static_assert(offsetof(CWanted, m_nChaos) == 0x0, "CWanted::m_nChaos");
static_assert(sizeof(((CWanted *)0)->m_nChaos) == 4, "CWanted::m_nChaos: plugin-sdk's size");
static_assert(offsetof(CWanted, m_nChaosLevel) == 0x0, "CWanted::m_nChaosLevel");
static_assert(sizeof(((CWanted *)0)->m_nChaosLevel) == 4, "CWanted::m_nChaosLevel: plugin-sdk's size");
static_assert(offsetof(CWanted, m_fCrimeSensitivity) == 0x14, "CWanted::m_fCrimeSensitivity");
static_assert(offsetof(CWanted, m_fMultiplier) == 0x14, "CWanted::m_fMultiplier");
static_assert(offsetof(CWanted, m_CurrentCops) == 0x18, "CWanted::m_CurrentCops");
static_assert(offsetof(CWanted, m_nCopsInPursuit) == 0x18, "CWanted::m_nCopsInPursuit");
static_assert(offsetof(CWanted, m_RoadblockDensity) == 0x1C, "CWanted::m_RoadblockDensity");
static_assert(sizeof(((CWanted *)0)->m_RoadblockDensity) == 2, "CWanted::m_RoadblockDensity: plugin-sdk's size");
static_assert(offsetof(CWanted, m_nChanceOnRoadBlock) == 0x1C, "CWanted::m_nChanceOnRoadBlock");
static_assert(sizeof(((CWanted *)0)->m_nChanceOnRoadBlock) == 2, "CWanted::m_nChanceOnRoadBlock: plugin-sdk's size");
static_assert(offsetof(CWanted, m_nWantedLevel) == 0x20, "CWanted::m_nWantedLevel");
static_assert(sizeof(((CWanted *)0)->m_nWantedLevel) == 4, "CWanted::m_nWantedLevel: plugin-sdk's size");
static_assert(offsetof(CWanted, m_aCrimes) == 0x28, "CWanted::m_aCrimes");
static_assert(offsetof(CWanted, m_asCrimesBeingQd) == 0x28, "CWanted::m_asCrimesBeingQd");
static_assert(offsetof(CWanted, m_pCops) == 0x1E8, "CWanted::m_pCops");
static_assert(offsetof(CWanted, m_apCopsInPursuit) == 0x1E8, "CWanted::m_apCopsInPursuit");
static_assert(sizeof(CWanted) == 0x210, "CWanted");
static_assert(offsetof(CWaterCannon, m_nId) == 0x0, "CWaterCannon::m_nId");
static_assert(sizeof(((CWaterCannon *)0)->m_nId) == 4, "CWaterCannon::m_nId: plugin-sdk's size");
static_assert(offsetof(CWaterCannon, m_pCreator) == 0x0, "CWaterCannon::m_pCreator");
static_assert(sizeof(((CWaterCannon *)0)->m_pCreator) == 4, "CWaterCannon::m_pCreator: plugin-sdk's size");
static_assert(offsetof(CWaterCannon, m_abUsed) == 0x18C, "CWaterCannon::m_abUsed");
static_assert(offsetof(CWaterCannon, m_anSectionState) == 0x18C, "CWaterCannon::m_anSectionState");
static_assert(sizeof(CWaterCannon) == 0x19C, "CWaterCannon");
static_assert(sizeof(CWaterCannons) == 0x1, "CWaterCannons");
static_assert(sizeof(CWaterLevel) == 0x1, "CWaterLevel");
static_assert(offsetof(CWeaponInfo, m_eWeaponFire) == 0x0, "CWeaponInfo::m_eWeaponFire");
static_assert(offsetof(CWeaponInfo, m_fRange) == 0x4, "CWeaponInfo::m_fRange");
static_assert(offsetof(CWeaponInfo, m_nReload) == 0xC, "CWeaponInfo::m_nReload");
static_assert(offsetof(CWeaponInfo, m_nAmountofAmmunition) == 0x10, "CWeaponInfo::m_nAmountofAmmunition");
static_assert(sizeof(((CWeaponInfo *)0)->m_nAmountofAmmunition) == 4, "CWeaponInfo::m_nAmountofAmmunition: plugin-sdk's size");
static_assert(offsetof(CWeaponInfo, m_vecFireOffset) == 0x28, "CWeaponInfo::m_vecFireOffset");
static_assert(offsetof(CWeaponInfo, m_AnimToPlay) == 0x34, "CWeaponInfo::m_AnimToPlay");
static_assert(sizeof(((CWeaponInfo *)0)->m_AnimToPlay) == 4, "CWeaponInfo::m_AnimToPlay: plugin-sdk's size");
static_assert(offsetof(CWeaponInfo, m_nAnimToPlay) == 0x34, "CWeaponInfo::m_nAnimToPlay");
static_assert(sizeof(((CWeaponInfo *)0)->m_nAnimToPlay) == 4, "CWeaponInfo::m_nAnimToPlay: plugin-sdk's size");
static_assert(offsetof(CWeaponInfo, m_nModelId) == 0x54, "CWeaponInfo::m_nModelId");
static_assert(offsetof(CWeaponInfo, m_nModel2Id) == 0x58, "CWeaponInfo::m_nModel2Id");
static_assert(offsetof(CWeaponInfo, m_Flags) == 0x5C, "CWeaponInfo::m_Flags");
static_assert(offsetof(CWeaponInfo, m_nWeaponSlot) == 0x60, "CWeaponInfo::m_nWeaponSlot");
static_assert(offsetof(CWeaponInfo, m_WeaponSlot) == 0x60, "CWeaponInfo::m_WeaponSlot");
static_assert(sizeof(CWeaponInfo) == 0x64, "CWeaponInfo");
static_assert(sizeof(CWeather) == 0x1, "CWeather");
static_assert(sizeof(CWorld) == 0x1, "CWorld");
static_assert(offsetof(CZone, name) == 0x0, "CZone::name");
static_assert(sizeof(CZone) == 0x38, "CZone");
static_assert(offsetof(C_PcSave, nErrorCode) == 0x0, "C_PcSave::nErrorCode");
static_assert(sizeof(C_PcSave) == 0x4, "C_PcSave");
static_assert(offsetof(CoopScriptState, player) == 0x0, "CoopScriptState::player");
static_assert(offsetof(CoopScriptState, car) == 0x1, "CoopScriptState::car");
static_assert(offsetof(CoopScriptState, stuntTurn) == 0x2, "CoopScriptState::stuntTurn");
static_assert(offsetof(CoopScriptState, guestOnlyIp) == 0x4, "CoopScriptState::guestOnlyIp");
static_assert(offsetof(CoopScriptState, guestOnlyFrame) == 0x8, "CoopScriptState::guestOnlyFrame");
static_assert(offsetof(CoopScriptState, guestLocate) == 0xC, "CoopScriptState::guestLocate");
static_assert(offsetof(CoopScriptState, sceneStart) == 0xD, "CoopScriptState::sceneStart");
static_assert(sizeof(CoopScriptState) == 0x10, "CoopScriptState");
static_assert(offsetof(GlobalScene, camera) == 0x4, "GlobalScene::camera");
static_assert(offsetof(GlobalScene, m_pCamera) == 0x4, "GlobalScene::m_pCamera");
static_assert(sizeof(GlobalScene) == 0x8, "GlobalScene");
static_assert(offsetof(RtQuat, imag) == 0x0, "RtQuat::imag");
static_assert(sizeof(((RtQuat *)0)->imag) == 12, "RtQuat::imag: plugin-sdk's size");
static_assert(offsetof(RtQuat, real) == 0xC, "RtQuat::real");
static_assert(sizeof(RtQuat) == 0x10, "RtQuat");
static_assert(offsetof(RpHAnimStdInterpFrame, q) == 0x8, "RpHAnimStdInterpFrame::q");
static_assert(sizeof(RpHAnimStdInterpFrame) == 0x24, "RpHAnimStdInterpFrame");
static_assert(offsetof(RsGlobalType, width) == 0x4, "RsGlobalType::width");
static_assert(offsetof(RsGlobalType, height) == 0x8, "RsGlobalType::height");
static_assert(offsetof(RsGlobalType, maximumWidth) == 0xC, "RsGlobalType::maximumWidth");
static_assert(offsetof(RsGlobalType, screenWidth) == 0xC, "RsGlobalType::screenWidth");
static_assert(offsetof(RsGlobalType, maximumHeight) == 0x10, "RsGlobalType::maximumHeight");
static_assert(offsetof(RsGlobalType, screenHeight) == 0x10, "RsGlobalType::screenHeight");
static_assert(offsetof(RsGlobalType, maxFPS) == 0x14, "RsGlobalType::maxFPS");
static_assert(sizeof(RsGlobalType) == 0x44, "RsGlobalType");
static_assert(sizeof(TxdDef) == 0x1C, "TxdDef");
static_assert(offsetof(cAudioCollision, m_pEntity1) == 0x0, "cAudioCollision::m_pEntity1");
static_assert(offsetof(cAudioCollision, m_pEntity2) == 0x4, "cAudioCollision::m_pEntity2");
static_assert(offsetof(cAudioCollision, m_fIntensity2) == 0x10, "cAudioCollision::m_fIntensity2");
static_assert(offsetof(cAudioCollision, m_vecPosition) == 0x14, "cAudioCollision::m_vecPosition");
static_assert(sizeof(cAudioCollision) == 0x28, "cAudioCollision");
static_assert(offsetof(cAudioCollisionManager, m_asCollisions2) == 0x190, "cAudioCollisionManager::m_asCollisions2");
static_assert(sizeof(cAudioCollisionManager) == 0x354, "cAudioCollisionManager");
static_assert(offsetof(tSound, m_nEntityIndex) == 0x0, "tSound::m_nEntityIndex");
static_assert(offsetof(tSound, m_nSampleIndex) == 0x8, "tSound::m_nSampleIndex");
static_assert(offsetof(tSound, m_nVolume) == 0x18, "tSound::m_nVolume");
static_assert(offsetof(tSound, m_nLoopCount) == 0x20, "tSound::m_nLoopCount");
static_assert(offsetof(tSound, m_vecPos) == 0x3C, "tSound::m_vecPos");
static_assert(sizeof(tSound) == 0x5C, "tSound");
static_assert(offsetof(cAudioManager, m_asActiveSamples) == 0x14F0, "cAudioManager::m_asActiveSamples");
static_assert(offsetof(tAudioEntity, m_nType) == 0x0, "tAudioEntity::m_nType");
static_assert(offsetof(tAudioEntity, m_pEntity) == 0x4, "tAudioEntity::m_pEntity");
static_assert(sizeof(tAudioEntity) == 0x28, "tAudioEntity");
static_assert(offsetof(cAudioManager, m_asAudioEntities) == 0x1F10, "cAudioManager::m_asAudioEntities");
static_assert(offsetof(cAudioManager, m_sCollisionManager) == 0x51A0, "cAudioManager::m_sCollisionManager");
static_assert(sizeof(cAudioManager) == 0x5558, "cAudioManager");
static_assert(offsetof(cAudioScriptObject, AudioId) == 0x0, "cAudioScriptObject::AudioId");
static_assert(sizeof(((cAudioScriptObject *)0)->AudioId) == 2, "cAudioScriptObject::AudioId: plugin-sdk's size");
static_assert(offsetof(cAudioScriptObject, m_nEventId) == 0x0, "cAudioScriptObject::m_nEventId");
static_assert(sizeof(((cAudioScriptObject *)0)->m_nEventId) == 2, "cAudioScriptObject::m_nEventId: plugin-sdk's size");
static_assert(offsetof(cAudioScriptObject, Posn) == 0x4, "cAudioScriptObject::Posn");
static_assert(offsetof(cAudioScriptObject, m_vecPosition) == 0x4, "cAudioScriptObject::m_vecPosition");
static_assert(offsetof(cAudioScriptObject, AudioEntity) == 0x10, "cAudioScriptObject::AudioEntity");
static_assert(offsetof(cAudioScriptObject, m_nStatusIndex) == 0x10, "cAudioScriptObject::m_nStatusIndex");
static_assert(sizeof(cAudioScriptObject) == 0x14, "cAudioScriptObject");
static_assert(sizeof(cDMAudio) == 0x1, "cDMAudio");
static_assert(sizeof(cMusicManager) == 0x39CC, "cMusicManager");
static_assert(offsetof(intro_script_rectangle, m_bIsUsed) == 0x0, "intro_script_rectangle::m_bIsUsed");
static_assert(offsetof(intro_script_rectangle, isUsed) == 0x0, "intro_script_rectangle::isUsed");
static_assert(offsetof(intro_script_rectangle, m_bBeforeFade) == 0x1, "intro_script_rectangle::m_bBeforeFade");
static_assert(offsetof(intro_script_rectangle, drawBeforeFade) == 0x1, "intro_script_rectangle::drawBeforeFade");
static_assert(offsetof(intro_script_rectangle, m_nTextureId) == 0x2, "intro_script_rectangle::m_nTextureId");
static_assert(offsetof(intro_script_rectangle, spriteIdx) == 0x2, "intro_script_rectangle::spriteIdx");
static_assert(offsetof(intro_script_rectangle, m_sRect) == 0x4, "intro_script_rectangle::m_sRect");
static_assert(offsetof(intro_script_rectangle, rect) == 0x4, "intro_script_rectangle::rect");
static_assert(offsetof(intro_script_rectangle, m_sColor) == 0x14, "intro_script_rectangle::m_sColor");
static_assert(offsetof(intro_script_rectangle, color) == 0x14, "intro_script_rectangle::color");
static_assert(sizeof(intro_script_rectangle) == 0x18, "intro_script_rectangle");
static_assert(offsetof(intro_text_line, m_fScaleX) == 0x0, "intro_text_line::m_fScaleX");
static_assert(offsetof(intro_text_line, letterWidth) == 0x0, "intro_text_line::letterWidth");
static_assert(offsetof(intro_text_line, m_fScaleY) == 0x4, "intro_text_line::m_fScaleY");
static_assert(offsetof(intro_text_line, letterHeight) == 0x4, "intro_text_line::letterHeight");
static_assert(offsetof(intro_text_line, m_sColor) == 0x8, "intro_text_line::m_sColor");
static_assert(offsetof(intro_text_line, color) == 0x8, "intro_text_line::color");
static_assert(offsetof(intro_text_line, m_bJustify) == 0xC, "intro_text_line::m_bJustify");
static_assert(offsetof(intro_text_line, justify) == 0xC, "intro_text_line::justify");
static_assert(offsetof(intro_text_line, m_bCentered) == 0xD, "intro_text_line::m_bCentered");
static_assert(offsetof(intro_text_line, centered) == 0xD, "intro_text_line::centered");
static_assert(offsetof(intro_text_line, m_bBackground) == 0xE, "intro_text_line::m_bBackground");
static_assert(offsetof(intro_text_line, withBackground) == 0xE, "intro_text_line::withBackground");
static_assert(offsetof(intro_text_line, m_bBackgroundOnly) == 0xF, "intro_text_line::m_bBackgroundOnly");
static_assert(offsetof(intro_text_line, backgroundOnly) == 0xF, "intro_text_line::backgroundOnly");
static_assert(offsetof(intro_text_line, m_fWrapX) == 0x10, "intro_text_line::m_fWrapX");
static_assert(offsetof(intro_text_line, wrapWidth) == 0x10, "intro_text_line::wrapWidth");
static_assert(offsetof(intro_text_line, m_fCenterSize) == 0x14, "intro_text_line::m_fCenterSize");
static_assert(offsetof(intro_text_line, centerWidth) == 0x14, "intro_text_line::centerWidth");
static_assert(offsetof(intro_text_line, m_sBackgroundColor) == 0x18, "intro_text_line::m_sBackgroundColor");
static_assert(offsetof(intro_text_line, backgroundBoxColor) == 0x18, "intro_text_line::backgroundBoxColor");
static_assert(offsetof(intro_text_line, m_bTextProportional) == 0x1C, "intro_text_line::m_bTextProportional");
static_assert(offsetof(intro_text_line, proportional) == 0x1C, "intro_text_line::proportional");
static_assert(offsetof(intro_text_line, m_bTextBeforeFade) == 0x1D, "intro_text_line::m_bTextBeforeFade");
static_assert(offsetof(intro_text_line, drawBeforeFade) == 0x1D, "intro_text_line::drawBeforeFade");
static_assert(offsetof(intro_text_line, m_bRightJustify) == 0x1E, "intro_text_line::m_bRightJustify");
static_assert(offsetof(intro_text_line, rightJustify) == 0x1E, "intro_text_line::rightJustify");
static_assert(offsetof(intro_text_line, m_nFont) == 0x20, "intro_text_line::m_nFont");
static_assert(offsetof(intro_text_line, font) == 0x20, "intro_text_line::font");
static_assert(offsetof(intro_text_line, m_fAtX) == 0x24, "intro_text_line::m_fAtX");
static_assert(offsetof(intro_text_line, xPosition) == 0x24, "intro_text_line::xPosition");
static_assert(offsetof(intro_text_line, m_fAtY) == 0x28, "intro_text_line::m_fAtY");
static_assert(offsetof(intro_text_line, yPosition) == 0x28, "intro_text_line::yPosition");
static_assert(offsetof(intro_text_line, m_Text) == 0x2C, "intro_text_line::m_Text");
static_assert(offsetof(intro_text_line, text) == 0x2C, "intro_text_line::text");
static_assert(sizeof(intro_text_line) == 0xF4, "intro_text_line");
static_assert(offsetof(sRadarTrace, m_nColor) == 0x0, "sRadarTrace::m_nColor");
static_assert(offsetof(sRadarTrace, m_nColour) == 0x0, "sRadarTrace::m_nColour");
static_assert(offsetof(sRadarTrace, m_eBlipType) == 0x4, "sRadarTrace::m_eBlipType");
static_assert(offsetof(sRadarTrace, m_nBlipType) == 0x4, "sRadarTrace::m_nBlipType");
static_assert(offsetof(sRadarTrace, m_nEntityHandle) == 0x8, "sRadarTrace::m_nEntityHandle");
static_assert(offsetof(sRadarTrace, m_vec2DPos) == 0xC, "sRadarTrace::m_vec2DPos");
static_assert(offsetof(sRadarTrace, m_vecPos) == 0x18, "sRadarTrace::m_vecPos");
static_assert(offsetof(sRadarTrace, m_BlipIndex) == 0x24, "sRadarTrace::m_BlipIndex");
static_assert(offsetof(sRadarTrace, m_nBlipIndex) == 0x24, "sRadarTrace::m_nBlipIndex");
static_assert(offsetof(sRadarTrace, m_bDim) == 0x26, "sRadarTrace::m_bDim");
static_assert(offsetof(sRadarTrace, m_bInUse) == 0x27, "sRadarTrace::m_bInUse");
static_assert(sizeof(((sRadarTrace *)0)->m_bInUse) == 1, "sRadarTrace::m_bInUse: plugin-sdk's size");
static_assert(offsetof(sRadarTrace, m_bShortRange) == 0x28, "sRadarTrace::m_bShortRange");
static_assert(offsetof(sRadarTrace, m_Radius) == 0x2C, "sRadarTrace::m_Radius");
static_assert(offsetof(sRadarTrace, m_fSphereRadius) == 0x2C, "sRadarTrace::m_fSphereRadius");
static_assert(offsetof(sRadarTrace, m_wScale) == 0x30, "sRadarTrace::m_wScale");
static_assert(sizeof(((sRadarTrace *)0)->m_wScale) == 2, "sRadarTrace::m_wScale: plugin-sdk's size");
static_assert(offsetof(sRadarTrace, m_nBlipSize) == 0x30, "sRadarTrace::m_nBlipSize");
static_assert(sizeof(((sRadarTrace *)0)->m_nBlipSize) == 2, "sRadarTrace::m_nBlipSize: plugin-sdk's size");
static_assert(offsetof(sRadarTrace, m_eBlipDisplay) == 0x32, "sRadarTrace::m_eBlipDisplay");
static_assert(offsetof(sRadarTrace, m_nBlipDisplay) == 0x32, "sRadarTrace::m_nBlipDisplay");
static_assert(offsetof(sRadarTrace, m_eRadarSprite) == 0x34, "sRadarTrace::m_eRadarSprite");
static_assert(offsetof(sRadarTrace, m_nRadarSprite) == 0x34, "sRadarTrace::m_nRadarSprite");
static_assert(sizeof(sRadarTrace) == 0x38, "sRadarTrace");
static_assert(offsetof(tHandlingData, fMass) == 0x4, "tHandlingData::fMass");
static_assert(offsetof(tHandlingData, fTurnMass) == 0xC, "tHandlingData::fTurnMass");
static_assert(offsetof(tHandlingData, Flags) == 0xCC, "tHandlingData::Flags");
static_assert(offsetof(tHandlingData, uFlags) == 0xCC, "tHandlingData::uFlags");
static_assert(sizeof(tHandlingData) == 0xDC, "tHandlingData");

inline void CMatrix::SetRotate(float x, float y, float z) { return (this->*AsiFn<void (CMatrix::*)(float, float, float)>(A3(0x4df240, 0, 0)))(x, y, z); }
inline void CMatrix::SetRotateZ(float angle) { return (this->*AsiFn<void (CMatrix::*)(float)>(A3(0x4df3b0, 0, 0)))(angle); }
inline void CMatrix::SetRotateZOnly(float angle) { return (this->*AsiFn<void (CMatrix::*)(float)>(A3(0x4df590, 0, 0)))(angle); }
inline void CMatrix::SetUnity() { return (this->*AsiFn<void (CMatrix::*)()>(A3(0x4df7c0, 0, 0)))(); }
inline void CMatrix::UpdateRW() { return (this->*AsiFn<void (CMatrix::*)()>(A3(0x4df8f0, 0, 0)))(); }
inline int &C3dMarkers::NumActiveMarkers = *(int *)A3(0x978e10, 0, 0);
inline C3dMarker (&C3dMarkers::m_aMarkerArray)[32] = *(C3dMarker (*)[32])A3(0x814018, 0x814020, 0x813020);
inline void C3dMarkers::PlaceMarkerSet(unsigned int id, unsigned short type, CVector &pos, float size, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned short pulsePeriod, float pulseFraction, short rotateRate) { return AsiFn<void (__cdecl *)(unsigned int, unsigned short, CVector &, float, unsigned char, unsigned char, unsigned char, unsigned char, unsigned short, float, short)>(A3(0x570270, 0, 0))(id, type, pos, size, r, g, b, a, pulsePeriod, pulseFraction, rotateRate); }
inline CAnimBlendAssociation *CAnimBlendAssocGroup::GetAnimation(uint32 a0) { return (this->*AsiFn<CAnimBlendAssociation *(CAnimBlendAssocGroup::*)(uint32)>(A3(0x401180, 0, 0)))(a0); }
inline void CAnimBlendAssociation::SetCurrentTime(float a0) { return (this->*AsiFn<void (CAnimBlendAssociation::*)(float)>(A3(0x401770, 0, 0)))(a0); }
inline AnimAssocDefinition (&CAnimManager::ms_aAnimAssocDefinitions)[61] = *(AnimAssocDefinition (*)[61])A3(0x6857b0, 0, 0);
inline CAnimBlendAssocGroup *&CAnimManager::ms_aAnimAssocGroups = *(CAnimBlendAssocGroup **)A3(0x9b5f0c, 0, 0);
inline CAnimBlendHierarchy (&CAnimManager::ms_aAnimations)[450] = *(CAnimBlendHierarchy (*)[450])A3(0x7f3d28, 0, 0);
inline CAnimBlendAssociation *CAnimManager::AddAnimation(RpClump * a0, AssocGroupId a1, AnimationId a2) { return AsiFn<CAnimBlendAssociation *(__cdecl *)(RpClump *, AssocGroupId, AnimationId)>(A3(0x4058b0, 0, 0))(a0, a1, a2); }
inline CAnimBlendAssociation *CAnimManager::BlendAnimation(RpClump * a0, AssocGroupId a1, AnimationId a2, float a3) { return AsiFn<CAnimBlendAssociation *(__cdecl *)(RpClump *, AssocGroupId, AnimationId, float)>(A3(0x405640, 0, 0))(a0, a1, a2, a3); }
inline CAnimBlendAssociation *CAnimManager::GetAnimAssociation(AssocGroupId a0, AnimationId a1) { return AsiFn<CAnimBlendAssociation *(__cdecl *)(AssocGroupId, AnimationId)>(A3(0x405960, 0, 0))(a0, a1); }
inline CAnimBlock *CAnimManager::GetAnimationBlock(const char *name) { return AsiFn<CAnimBlock *(__cdecl *)(const char *)>(A3(0x405a50, 0, 0))(name); }
inline int CAnimManager::GetAnimationBlockIndex(const char *name) { return AsiFn<int (__cdecl *)(const char *)>(A3(0x4059e0, 0, 0))(name); }
inline void CPlaceable::SetHeading(float heading) { return (this->*AsiFn<void (CPlaceable::*)(float)>(A3(0x4bba80, 0, 0)))(heading); }
inline void CEntity::CleanUpOldReference(CEntity **pEntity) { return (this->*AsiFn<void (CEntity::*)(CEntity **)>(A3(0x4c6a80, 0, 0)))(pEntity); }
inline CVector CEntity::GetBoundCentre() { return (this->*AsiFn<CVector (CEntity::*)()>(A3(0x4893d0, 0, 0)))(); }
inline CRect CEntity::GetBoundRect() { return (this->*AsiFn<CRect (CEntity::*)()>((uintptr_t)vtbl[7]))(); }
inline float CEntity::GetDistanceFromCentreOfMassToBaseOfModel() { return (this->*AsiFn<float (CEntity::*)()>(A3(0x487d10, 0, 0)))(); }
inline bool CEntity::GetIsOnScreen() { return (this->*AsiFn<bool (CEntity::*)()>(A3(0x4885d0, 0, 0)))(); }
inline bool CEntity::GetIsTouching(const CVector &posn, float radius) { return (this->*AsiFn<bool (CEntity::*)(const CVector &, float)>(A3(0x488740, 0, 0)))(posn, radius); }
inline void CEntity::RegisterReference(CEntity **pEntity) { return (this->*AsiFn<void (CEntity::*)(CEntity **)>(A3(0x4c6ac0, 0, 0)))(pEntity); }
inline void CEntity::Teleport(CVector posn) { return (this->*AsiFn<void (CEntity::*)(CVector)>((uintptr_t)vtbl[11]))(posn); }
inline void CEntity::UpdateRpHAnim() { return (this->*AsiFn<void (CEntity::*)()>(A3(0x489330, 0, 0)))(); }
inline void CEntity::UpdateRwFrame() { return (this->*AsiFn<void (CEntity::*)()>(A3(0x489360, 0, 0)))(); }
inline void CPhysical::AddToMovingList() { return (this->*AsiFn<void (CPhysical::*)()>(A3(0x4bae90, 0, 0)))(); }
inline void CPhysical::ApplyMoveForce(float x, float y, float z) { return (this->*AsiFn<void (CPhysical::*)(float, float, float)>(A3(0x4badc0, 0, 0)))(x, y, z); }
inline bool CPhysical::GetHasCollidedWith(CEntity *entity) { return (this->*AsiFn<bool (CPhysical::*)(CEntity *)>(A3(0x4b9010, 0, 0)))(entity); }
inline void CPhysical::RemoveFromMovingList() { return (this->*AsiFn<void (CPhysical::*)()>(A3(0x4bae30, 0, 0)))(); }
inline bool &CVehicle::bAllDodosCheat = *(bool *)A3(0xa10b28, 0, 0);
inline bool &CVehicle::bAllTaxisHaveNitro = *(bool *)A3(0xa10b3a, 0, 0);
inline bool &CVehicle::bCheat3 = *(bool *)A3(0xa10b0f, 0, 0);
inline bool &CVehicle::bDisableRemoteDetonation = *(bool *)A3(0xa10aba, 0, 0);
inline bool &CVehicle::bDisableRemoteDetonationOnContact = *(bool *)A3(0xa10b1a, 0, 0);
inline bool &CVehicle::bWheelsOnlyCheat = *(bool *)A3(0xa10b30, 0, 0);
inline bool CVehicle::AddPassenger(CPed *passenger) { return (this->*AsiFn<bool (CVehicle::*)(CPed *)>(A3(0x5b8e60, 0, 0)))(passenger); }
inline bool CVehicle::AddPassenger(CPed *passenger, unsigned char seatNumber) { return (this->*AsiFn<bool (CVehicle::*)(CPed *, unsigned char)>(A3(0x5b8d50, 0, 0)))(passenger, seatNumber); }
inline bool CVehicle::BurstTyre(unsigned char tyreComponentId, bool bPhysicalEffect) { return (this->*AsiFn<bool (CVehicle::*)(unsigned char, bool)>((uintptr_t)vtbl[34]))(tyreComponentId, bPhysicalEffect); }
inline bool CVehicle::CanPedExitCar(bool arg0) { return (this->*AsiFn<bool (CVehicle::*)(bool)>(A3(0x5b8180, 0, 0)))(arg0); }
inline void CVehicle::ChangeLawEnforcerState(unsigned char state) { return (this->*AsiFn<void (CVehicle::*)(unsigned char)>(A3(0x5b7d90, 0, 0)))(state); }
inline void CVehicle::FireFixedMachineGuns() { return (this->*AsiFn<void (CVehicle::*)()>(A3(0x5c8e40, 0, 0)))(); }
inline void CVehicle::HeliDustGenerate(CEntity *arg0, float arg1, float arg2, int arg3) { return AsiFn<void (__cdecl *)(CEntity *, float, float, int)>(A3(0x5b3250, 0, 0))(arg0, arg1, arg2, arg3); }
inline void CVehicle::InflictDamage(CEntity * a0, eWeaponType a1, float a2, CVector a3) { return (this->*AsiFn<void (CVehicle::*)(CEntity *, eWeaponType, float, CVector)>(A3(0x5b9020, 0, 0)))(a0, a1, a2, a3); }
inline void CVehicle::MakeNonDraggedPedsLeaveVehicle(CPed *arg0, CPed *arg1, CPlayerPed *&arg2, CCopPed *&arg3) { return (this->*AsiFn<void (CVehicle::*)(CPed *, CPed *, CPlayerPed *&, CCopPed *&)>(A3(0x5b3a30, 0, 0)))(arg0, arg1, arg2, arg3); }
inline void CVehicle::RemoveDriver() { return (this->*AsiFn<void (CVehicle::*)()>(A3(0x5b8920, 0, 0)))(); }
inline void CVehicle::RemovePassenger(CPed *passenger) { return (this->*AsiFn<void (CVehicle::*)(CPed *)>(A3(0x5b8ce0, 0, 0)))(passenger); }
inline int32 CDamageManager::GetDoorStatus(int32 a0) { return (this->*AsiFn<int32 (CDamageManager::*)(int32)>(A3(0x5a9810, 0, 0)))(a0); }
inline unsigned int CDamageManager::GetLightStatus(eLights light) { return (this->*AsiFn<unsigned int (CDamageManager::*)(eLights)>(A3(0x5a9870, 0, 0)))(light); }
inline int32 CDamageManager::GetPanelStatus(int32 a0) { return (this->*AsiFn<int32 (CDamageManager::*)(int32)>(A3(0x5a9850, 0, 0)))(a0); }
inline void CDamageManager::SetDoorStatus(int32 a0, uint32 a1) { return (this->*AsiFn<void (CDamageManager::*)(int32, uint32)>(A3(0x5a9820, 0, 0)))(a0, a1); }
inline float CDoor::GetAngleOpenRatio() { return (this->*AsiFn<float (CDoor::*)()>(A3(0x5a9af0, 0, 0)))(); }
inline void CAutomobile::BlowUpCar(CEntity * a0) { return (this->*AsiFn<void (CAutomobile::*)(CEntity *)>((uintptr_t)vtbl[32]))(a0); }
inline CAutomobile::CAutomobile(int modelIndex, unsigned char createdBy) { (this->*AsiFn<void (CAutomobile::*)(int, unsigned char)>(A3(0x59e620, 0, 0)))(modelIndex, createdBy); }
inline void CAutomobile::Fix() { return (this->*AsiFn<void (CAutomobile::*)()>(A3(0x588530, 0, 0)))(); }
inline bool CAutomobile::IsDoorFullyOpen(eDoors a0) { return (this->*AsiFn<bool (CAutomobile::*)(eDoors)>((uintptr_t)vtbl[25]))(a0); }
inline bool CAutomobile::IsDoorMissing(eDoors a0) { return (this->*AsiFn<bool (CAutomobile::*)(eDoors)>((uintptr_t)vtbl[27]))(a0); }
inline bool CAutomobile::IsDoorReady(eDoors a0) { return (this->*AsiFn<bool (CAutomobile::*)(eDoors)>((uintptr_t)vtbl[24]))(a0); }
inline void CAutomobile::OpenDoor(int32 a0, eDoors a1, float a2) { return (this->*AsiFn<void (CAutomobile::*)(int32, eDoors, float)>((uintptr_t)vtbl[22]))(a0, a1, a2); }
inline void CAutomobile::SetBumperDamage(int32 a0, ePanels a1, bool a2) { return (this->*AsiFn<void (CAutomobile::*)(int32, ePanels, bool)>(A3(0x59b370, 0, 0)))(a0, a1, a2); }
inline void CAutomobile::SetDoorDamage(int32 a0, eDoors a1, bool a2) { return (this->*AsiFn<void (CAutomobile::*)(int32, eDoors, bool)>(A3(0x59b150, 0, 0)))(a0, a1, a2); }
inline void CAutomobile::SetPanelDamage(int32 a0, ePanels a1, bool a2) { return (this->*AsiFn<void (CAutomobile::*)(int32, ePanels, bool)>(A3(0x59b2a0, 0, 0)))(a0, a1, a2); }
inline RwObject *CBaseModelInfo::GetRwObject() { return (this->*AsiFn<RwObject *(CBaseModelInfo::*)()>((uintptr_t)vtbl[5]))(); }
inline float &CBike::Asi_m_coopLean() const { return AsiSide<float, 66>(this); }
inline CBike::CBike(int modelIndex, unsigned char createdBy) { (this->*AsiFn<void (CBike::*)(int, unsigned char)>(A3(0x615740, 0, 0)))(modelIndex, createdBy); }
inline void CBike::Fix() { return (this->*AsiFn<void (CBike::*)()>(A3(0x609f00, 0, 0)))(); }
inline void CBoat::BlowUpCar(CEntity * a0) { return (this->*AsiFn<void (CBoat::*)(CEntity *)>((uintptr_t)vtbl[32]))(a0); }
inline CBoat::CBoat(int modelIndex, unsigned char createdBy) { (this->*AsiFn<void (CBoat::*)(int, unsigned char)>(A3(0x5a6470, 0, 0)))(modelIndex, createdBy); }
inline void CBuilding::ReplaceWithNewModel(int modelIndex) { return (this->*AsiFn<void (CBuilding::*)(int)>(A3(0x407db0, 0, 0)))(modelIndex); }
inline void CBulletTraces::AddTrace(CVector *origin, CVector *target, int weaponType, CEntity *entity) { return AsiFn<void (__cdecl *)(CVector *, CVector *, int, CEntity *)>(A3(0x573d40, 0x573d60, 0x573c30))(origin, target, weaponType, entity); }
inline bool CCam::Using3rdPersonMouseCam() { return (this->*AsiFn<bool (CCam::*)()>(A3(0x4758b0, 0, 0)))(); }
inline void CCamera::Fade(float timeToFade, short FadingDirection) { return (this->*AsiFn<void (CCamera::*)(float, short)>(A3(0x46fbcb, 0, 0)))(timeToFade, FadingDirection); }
inline int32 CCamera::GetScreenFadeStatus() { return (this->*AsiFn<int32 (CCamera::*)()>(A3(0x46f737, 0, 0)))(); }
inline void CCamera::Restore() { return (this->*AsiFn<void (CCamera::*)()>(A3(0x46bc7d, 0, 0)))(); }
inline void CCamera::RestoreWithJumpCut() { return (this->*AsiFn<void (CCamera::*)()>(A3(0x46bb24, 0, 0)))(); }
inline void CCamera::SetCamPositionForFixedMode(const CVector &vecFixedModeSource, const CVector &vecFixedModeUpOffSet) { return (this->*AsiFn<void (CCamera::*)(const CVector &, const CVector &)>(A3(0x46ba72, 0, 0)))(vecFixedModeSource, vecFixedModeUpOffSet); }
inline void CCamera::SetCameraDirectlyBehindForFollowPed_CamOnAString() { return (this->*AsiFn<void (CCamera::*)()>(A3(0x46bade, 0, 0)))(); }
inline void CCamera::SetCameraDirectlyInFrontForFollowPed_CamOnAString() { return (this->*AsiFn<void (CCamera::*)()>(A3(0x46bab9, 0, 0)))(); }
inline void CCamera::SetFadeColour(unsigned char red, unsigned char green, unsigned char blue) { return (this->*AsiFn<void (CCamera::*)(unsigned char, unsigned char, unsigned char)>(A3(0x46ba35, 0, 0)))(red, green, blue); }
inline void CCamera::SetMotionBlur(int red, int green, int blue, int motionblur, int blurtype) { return (this->*AsiFn<void (CCamera::*)(int, int, int, int, int)>(A3(0x46ba00, 0, 0)))(red, green, blue, motionblur, blurtype); }
inline void CCamera::SetNearClipScript(float fNearClipScript) { return (this->*AsiFn<void (CCamera::*)(float)>(A3(0x46b9e2, 0, 0)))(fNearClipScript); }
inline void CCamera::SetParametersForScriptInterpolation(float a0, float a1, int32 a2) { return (this->*AsiFn<void (CCamera::*)(float, float, int32)>(A3(0x46b8ae, 0, 0)))(a0, a1, a2); }
inline void CCamera::SetWideScreenOff() { return (this->*AsiFn<void (CCamera::*)()>(A3(0x46b863, 0, 0)))(); }
inline void CCamera::SetWideScreenOn() { return (this->*AsiFn<void (CCamera::*)()>(A3(0x46b875, 0, 0)))(); }
inline void CCamera::SetZoomValueCamStringScript(short mode) { return (this->*AsiFn<void (CCamera::*)(short)>(A3(0x46b743, 0, 0)))(mode); }
inline void CCamera::SetZoomValueFollowPedScript(short mode) { return (this->*AsiFn<void (CCamera::*)(short)>(A3(0x46b817, 0, 0)))(mode); }
inline void CCamera::TakeControl(CEntity *pEntity, short mode, short TypeOfSwitch, int WhoIsInControlOfTheCamera) { return (this->*AsiFn<void (CCamera::*)(CEntity *, short, short, int)>(A3(0x46a4f8, 0, 0)))(pEntity, mode, TypeOfSwitch, WhoIsInControlOfTheCamera); }
inline void CCamera::TakeControlNoEntity(const CVector &vecFixedModeVector, short TypeOfSwitch, int WhoIsInControlOfTheCamera) { return (this->*AsiFn<void (CCamera::*)(const CVector &, short, int)>(A3(0x46a494, 0, 0)))(vecFixedModeVector, TypeOfSwitch, WhoIsInControlOfTheCamera); }
inline void CCarAI::AddPoliceCarOccupants(CVehicle *vehicle) { return AsiFn<void (__cdecl *)(CVehicle *)>(A3(0x419bb0, 0x419bb0, 0))(vehicle); }
inline uint32 &CCarCtrl::LastTimeLawEnforcerCreated = *(uint32 *)A3(0x9b6a88, 0, 0);
inline int32 &CCarCtrl::NumLawEnforcerCars = *(int32 *)A3(0x978718, 0, 0);
inline int32 &CCarCtrl::NumParkedCars = *(int32 *)A3(0x978d88, 0, 0);
inline int32 &CCarCtrl::NumRandomCars = *(int32 *)A3(0xa1029c, 0, 0);
inline void CCarCtrl::JoinCarWithRoadSystem(CVehicle *vehicle) { return AsiFn<void (__cdecl *)(CVehicle *)>(A3(0x41d000, 0, 0))(vehicle); }
inline void CCarCtrl::RegisterVehicleOfInterest(CVehicle *vehicle) { return AsiFn<void (__cdecl *)(CVehicle *)>(A3(0x41d370, 0, 0))(vehicle); }
inline void CCarCtrl::SwitchVehicleToRealPhysics(CVehicle *vehicle) { return AsiFn<void (__cdecl *)(CVehicle *)>(A3(0x41d2d0, 0, 0))(vehicle); }
inline void CCarGenerator::SwitchOn() { return (this->*AsiFn<void (CCarGenerator::*)()>(A3(0x5a7650, 0, 0)))(); }
inline void CPedIK::GetComponentPosition(RwV3d &returnedPos, unsigned int boneIndex) { return (this->*AsiFn<void (CPedIK::*)(RwV3d &, unsigned int)>(A3(0x52f9b0, 0, 0)))(returnedPos, boneIndex); }
inline void CWeapon::AddGunFlashBigGuns(CVector vecStart, CVector vecEnd) { return AsiFn<void (__cdecl *)(CVector, CVector)>(A3(0x5d0740, 0, 0))(vecStart, vecEnd); }
inline void CWeapon::AddGunshell(CEntity *pFiringEntity, const CVector &veSourcePos, const CVector2D &vecDirection, float fSize) { return (this->*AsiFn<void (CWeapon::*)(CEntity *, const CVector &, const CVector2D &, float)>(A3(0x5d0560, 0, 0)))(pFiringEntity, veSourcePos, vecDirection, fSize); }
inline CWeapon::CWeapon(eWeaponType type, int nAmmoTotal) { (this->*AsiFn<void (CWeapon::*)(eWeaponType, int)>(A3(0x5d4e20, 0, 0)))(type, nAmmoTotal); }
inline bool CWeapon::Fire(CEntity *pFiringEntity, CVector *vecSourcePos) { return (this->*AsiFn<bool (CWeapon::*)(CEntity *, CVector *)>(A3(0x5d45e0, 0, 0)))(pFiringEntity, vecSourcePos); }
inline bool CWeapon::FireProjectile(CEntity *pFiringEntity, CVector *vecSourcePos, float fForce) { return (this->*AsiFn<bool (CWeapon::*)(CEntity *, CVector *, float)>(A3(0x5ccf90, 0, 0)))(pFiringEntity, vecSourcePos, fForce); }
inline bool CWeapon::IsTypeMelee() { return (this->*AsiFn<bool (CWeapon::*)()>(A3(0x5c9b90, 0, 0)))(); }
inline void CWeapon::Update(int nAudioEntityId, CPed *pPed) { return (this->*AsiFn<void (CWeapon::*)(int, CPed *)>(A3(0x5ca0b0, 0, 0)))(nAudioEntityId, pPed); }
inline bool &CPed::bNastyLimbsCheat = *(bool *)A3(0xa10b10, 0, 0);
inline int CPed::AddInCarAnims(CVehicle *vehicle, bool arg1) { return (this->*AsiFn<int (CPed::*)(CVehicle *, bool)>(A3(0x512520, 0, 0)))(vehicle, arg1); }
inline void CPed::AddWeaponModel(int modelIndex) { return (this->*AsiFn<void (CPed::*)(int)>(A3(0x4ffe40, 0, 0)))(modelIndex); }
inline void CPed::AttachPedToEntity(CEntity * a0, CVector a1, uint16 a2, float a3, eWeaponType a4) { return (this->*AsiFn<void (CPed::*)(CEntity *, CVector, uint16, float, eWeaponType)>(A3(0x4ef490, 0, 0)))(a0, a1, a2, a3, a4); }
inline void CPed::ClearAimFlag() { return (this->*AsiFn<void (CPed::*)()>(A3(0x50b4a0, 0, 0)))(); }
inline void CPed::ClearAnswerMobile() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4f58c0, 0, 0)))(); }
inline void CPed::ClearAttack() { return (this->*AsiFn<void (CPed::*)()>(A3(0x52d120, 0, 0)))(); }
inline void CPed::ClearAttackByRemovingAnim() { return (this->*AsiFn<void (CPed::*)()>(A3(0x52cf70, 0, 0)))(); }
inline void CPed::ClearFollowPath() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4f7920, 0, 0)))(); }
inline void CPed::ClearLookFlag() { return (this->*AsiFn<void (CPed::*)()>(A3(0x50b9c0, 0, 0)))(); }
inline void CPed::ClearObjective() { return (this->*AsiFn<void (CPed::*)()>(A3(0x521720, 0, 0)))(); }
inline void CPed::ClearWeapons() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4ff740, 0, 0)))(); }
inline void CPed::DettachPedFromEntity() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4ef370, 0, 0)))(); }
inline int CPed::GetLocalDirection(const CVector2D &arg0) { return (this->*AsiFn<int (CPed::*)(const CVector2D &)>(A3(0x5035f0, 0, 0)))(arg0); }
inline CVector CPed::GetPositionToOpenCarDoor(CVehicle * a0, uint32 a1) { return AsiFn<CVector (__cdecl *)(CVehicle *, uint32)>(A3(0x5164d0, 0, 0))(a0, a1); }
inline int CPed::GetWeaponSlot(eWeaponType weaponType) { return (this->*AsiFn<int (CPed::*)(eWeaponType)>(A3(0x4ffa10, 0, 0)))(weaponType); }
inline int32 CPed::GiveWeapon(eWeaponType a0, uint32 a1, bool a2) { return (this->*AsiFn<int32 (CPed::*)(eWeaponType, uint32, bool)>(A3(0x4ffa30, 0, 0)))(a0, a1, a2); }
inline void CPed::GrantAmmo(eWeaponType weaponType, unsigned int ammo) { return (this->*AsiFn<void (CPed::*)(eWeaponType, unsigned int)>(A3(0x4ff840, 0, 0)))(weaponType, ammo); }
inline bool CPed::InflictDamage(CEntity * a0, eWeaponType a1, float a2, ePedPieceTypes a3, uint8 a4) { return (this->*AsiFn<bool (CPed::*)(CEntity *, eWeaponType, float, ePedPieceTypes, uint8)>(A3(0x525b20, 0, 0)))(a0, a1, a2, a3, a4); }
inline bool CPed::IsPedInControl() { return (this->*AsiFn<bool (CPed::*)()>(A3(0x501950, 0, 0)))(); }
inline void CPed::KillPedWithCar(CVehicle *vehicle, float arg1) { return (this->*AsiFn<void (CPed::*)(CVehicle *, float)>(A3(0x523cd0, 0, 0)))(vehicle, arg1); }
inline void CPed::PositionAttachedPed() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4ef0a0, 0, 0)))(); }
inline void CPed::ReactToAttack(CEntity *entity) { return (this->*AsiFn<void (CPed::*)(CEntity *)>(A3(0x51bda0, 0, 0)))(entity); }
inline void CPed::ReactToPointGun(CEntity *entity) { return (this->*AsiFn<void (CPed::*)(CEntity *)>(A3(0x51c1e0, 0, 0)))(entity); }
inline void CPed::RemoveWeaponModel(int modelIndex) { return (this->*AsiFn<void (CPed::*)(int)>(A3(0x4ffd80, 0, 0)))(modelIndex); }
inline void CPed::Say(unsigned short arg0) { return (this->*AsiFn<void (CPed::*)(unsigned short)>(A3(0x5226b0, 0, 0)))(arg0); }
inline void CPed::SetAimFlag(float heading) { return (this->*AsiFn<void (CPed::*)(float)>(A3(0x50b5b0, 0, 0)))(heading); }
inline void CPed::SetAmmo(eWeaponType weaponType, unsigned int ammo) { return (this->*AsiFn<void (CPed::*)(eWeaponType, unsigned int)>(A3(0x4ff780, 0, 0)))(weaponType, ammo); }
inline void CPed::SetAnswerMobile() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4f59c0, 0, 0)))(); }
inline void CPed::SetBeingDraggedFromCar(CVehicle *vehicle, unsigned int arg1, bool arg2) { return (this->*AsiFn<void (CPed::*)(CVehicle *, unsigned int, bool)>(A3(0x518430, 0, 0)))(vehicle, arg1, arg2); }
inline void CPed::SetCarJack(CVehicle *vehicle) { return (this->*AsiFn<void (CPed::*)(CVehicle *)>(A3(0x5188a0, 0, 0)))(vehicle); }
inline void CPed::SetChat(CEntity *entity, unsigned int arg1) { return (this->*AsiFn<void (CPed::*)(CEntity *, unsigned int)>(A3(0x4f6220, 0, 0)))(entity, arg1); }
inline void CPed::SetCurrentWeapon(eWeaponType weaponType) { return (this->*AsiFn<void (CPed::*)(eWeaponType)>(A3(0x4ff8e0, 0, 0)))(weaponType); }
inline void CPed::SetCurrentWeapon(int slot) { return (this->*AsiFn<void (CPed::*)(int)>(A3(0x4ff900, 0, 0)))(slot); }
inline void CPed::SetDead() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4f6430, 0, 0)))(); }
inline void CPed::SetDie(AnimationId a0, float a1, float a2) { return (this->*AsiFn<void (CPed::*)(AnimationId, float, float)>(A3(0x4f65c0, 0, 0)))(a0, a1, a2); }
inline void CPed::SetDuck(uint32 a0, bool a1) { return (this->*AsiFn<void (CPed::*)(uint32, bool)>(A3(0x512c10, 0, 0)))(a0, a1); }
inline void CPed::SetEvasiveDive(CPhysical *arg0, unsigned char arg1) { return (this->*AsiFn<void (CPed::*)(CPhysical *, unsigned char)>(A3(0x4f6a20, 0, 0)))(arg0, arg1); }
inline void CPed::SetExitCar(CVehicle *vehicle, unsigned int arg1) { return (this->*AsiFn<void (CPed::*)(CVehicle *, unsigned int)>(A3(0x516c60, 0, 0)))(vehicle, arg1); }
inline void CPed::SetFall(int a0, AnimationId a1, uint8 a2) { return (this->*AsiFn<void (CPed::*)(int, AnimationId, uint8)>(A3(0x4fd9f0, 0, 0)))(a0, a1, a2); }
inline void CPed::SetFlee(const CVector2D &arg0, int arg1) { return (this->*AsiFn<void (CPed::*)(const CVector2D &, int)>(A3(0x4fba90, 0, 0)))(arg0, arg1); }
inline void CPed::SetFlee(CEntity *arg0, int arg1) { return (this->*AsiFn<void (CPed::*)(CEntity *, int)>(A3(0x4fb820, 0, 0)))(arg0, arg1); }
inline void CPed::SetIdle() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4fdfd0, 0, 0)))(); }
inline void CPed::SetInvestigateEvent(eEventType eventType, CVector2D arg1, float arg2, unsigned short arg3, float arg4) { return (this->*AsiFn<void (CPed::*)(eEventType, CVector2D, float, unsigned short, float)>(A3(0x527490, 0, 0)))(eventType, arg1, arg2, arg3, arg4); }
inline void CPed::SetLeader(CEntity * a0) { return (this->*AsiFn<void (CPed::*)(CEntity *)>(A3(0x4f07d0, 0, 0)))(a0); }
inline void CPed::SetLookFlag(float a0, bool a1, bool a2) { return (this->*AsiFn<void (CPed::*)(float, bool, bool)>(A3(0x50bc40, 0, 0)))(a0, a1, a2); }
inline void CPed::SetLookTimer(int a0) { return (this->*AsiFn<void (CPed::*)(int)>(A3(0x4fcaf0, 0, 0)))(a0); }
inline void CPed::SetModelIndex(uint32 a0) { return (this->*AsiFn<void (CPed::*)(uint32)>((uintptr_t)vtbl[3]))(a0); }
inline void CPed::SetMoveAnim() { return (this->*AsiFn<void (CPed::*)()>(A3(0x50cd50, 0, 0)))(); }
inline void CPed::SetMoveState(eMoveState moveState) { return (this->*AsiFn<void (CPed::*)(eMoveState)>(A3(0x50d110, 0, 0)))(moveState); }
inline void CPed::SetObjective(eObjective objective) { return (this->*AsiFn<void (CPed::*)(eObjective)>(A3(0x5224b0, 0, 0)))(objective); }
inline void CPed::SetObjective(eObjective objective, CVector arg1) { return (this->*AsiFn<void (CPed::*)(eObjective, CVector)>(A3(0x521840, 0, 0)))(objective, arg1); }
inline void CPed::SetObjective(eObjective objective, void *arg1) { return (this->*AsiFn<void (CPed::*)(eObjective, void *)>(A3(0x521f10, 0, 0)))(objective, arg1); }
inline void CPed::SetPedPositionInCar() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4f42f0, 0, 0)))(); }
inline void CPed::SetPedStats(ePedStats statsType) { return (this->*AsiFn<void (CPed::*)(ePedStats)>(A3(0x50d8e0, 0, 0)))(statsType); }
inline void CPed::SetWaitState(eWaitState waitState, void *arg1) { return (this->*AsiFn<void (CPed::*)(eWaitState, void *)>(A3(0x4f28a0, 0, 0)))(waitState, arg1); }
inline void CPed::SetWanderPath(char arg0) { return (this->*AsiFn<void (CPed::*)(char)>(A3(0x4facc0, 0, 0)))(arg0); }
inline void CPed::StartFightDefend(unsigned char arg0, unsigned char arg1, unsigned char arg2) { return (this->*AsiFn<void (CPed::*)(unsigned char, unsigned char, unsigned char)>(A3(0x52a340, 0, 0)))(arg0, arg1, arg2); }
inline void CPed::StopNonPartialAnims() { return (this->*AsiFn<void (CPed::*)()>(A3(0x50cd20, 0, 0)))(); }
inline void CPed::Teleport(CVector a0) { return (this->*AsiFn<void (CPed::*)(CVector)>((uintptr_t)vtbl[11]))(a0); }
inline void CPed::WarpPedIntoCar(CVehicle *vehicle) { return (this->*AsiFn<void (CPed::*)(CVehicle *)>(A3(0x4ef8b0, 0, 0)))(vehicle); }
inline CCivilianPed::CCivilianPed(ePedType pedType, unsigned int modelIndex) { (this->*AsiFn<void (CCivilianPed::*)(ePedType, unsigned int)>(A3(0x4eae00, 0, 0)))(pedType, modelIndex); }
inline unsigned char &CClock::ms_nGameClockHours = *(unsigned char *)A3(0xa10b6b, 0xa10b74, 0xa0fb75);
inline unsigned char &CClock::ms_nGameClockMinutes = *(unsigned char *)A3(0xa10b92, 0xa10b9b, 0xa0fb9c);
inline unsigned short &CClock::ms_nGameClockSeconds = *(unsigned short *)A3(0xa10a3c, 0xa10a44, 0xa0fa44);
inline void CClock::SetGameClock(unsigned char hours, unsigned char minutes) { return AsiFn<void (__cdecl *)(unsigned char, unsigned char)>(A3(0x487160, 0x487160, 0x487040))(hours, minutes); }
inline eLevelName &CCollision::ms_collisionInMemory = *(eLevelName *)A3(0x9b6cec, 0, 0);
inline void CCollision::SortOutCollisionAfterLoad() { return AsiFn<void (__cdecl *)()>(A3(0x4167f0, 0, 0))(); }
inline CCopPed::CCopPed(eCopType a0, int32 a1) { (this->*AsiFn<void (CCopPed::*)(eCopType, int32)>(A3(0x4ed720, 0, 0)))(a0, a1); }
inline void CCopPed::ClearPursuit() { return (this->*AsiFn<void (CCopPed::*)()>(A3(0x4eb770, 0, 0)))(); }
inline void CCopPed::SetArrestPlayer(CPed *ped) { return (this->*AsiFn<void (CCopPed::*)(CPed *)>(A3(0x4eb5f0, 0, 0)))(ped); }
inline void CCoronas::RegisterCorona(uint32 a0, uint8 a1, uint8 a2, uint8 a3, uint8 a4, const CVector & a5, float a6, float a7, unsigned char a8, int8 a9, uint8 a10, uint8 a11, uint8 a12, float a13, bool a14, float a15) { return AsiFn<void (__cdecl *)(uint32, uint8, uint8, uint8, uint8, const CVector &, float, float, unsigned char, int8, uint8, uint8, uint8, float, bool, float)>(A3(0x5427a0, 0, 0))(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15); }
inline int32 &CCranes::NumCranes = *(int32 *)A3(0x974c34, 0, 0);
inline CCrane (&CCranes::aCranes)[8] = *(CCrane (*)[8])A3(0x7e4040, 0, 0);
inline uint32 &CCutsceneMgr::ms_cutsceneLoadStatus = *(uint32 *)A3(0xa1068c, 0, 0);
inline char (&CCutsceneMgr::ms_cutsceneName)[8] = *(char (*)[8])A3(0x7efe08, 0, 0);
inline CVector &CCutsceneMgr::ms_cutsceneOffset = *(CVector *)A3(0x97f24c, 0, 0);
inline bool &CCutsceneMgr::ms_cutsceneProcessing = *(bool *)A3(0xa10b63, 0, 0);
inline bool &CCutsceneMgr::ms_loaded = *(bool *)A3(0xa10b51, 0, 0);
inline int &CCutsceneMgr::ms_numCutsceneObjs = *(int *)A3(0xa0fc74, 0, 0);
inline CCutsceneObject *(&CCutsceneMgr::ms_pCutsceneObjects)[50] = *(CCutsceneObject *(*)[50])A3(0x938288, 0, 0);
inline bool &CCutsceneMgr::ms_running = *(bool *)A3(0xa10ab2, 0, 0);
inline void CCutsceneMgr::AttachObjectToBone(CObject * a0, CObject * a1, int a2) { return AsiFn<void (__cdecl *)(CObject *, CObject *, int)>(A3(0x406610, 0, 0))(a0, a1, a2); }
inline void CCutsceneMgr::AttachObjectToFrame(CObject * a0, CEntity * a1, const char * a2) { return AsiFn<void (__cdecl *)(CObject *, CEntity *, const char *)>(A3(0x406580, 0, 0))(a0, a1, a2); }
inline void CCutsceneMgr::AttachObjectToParent(CObject * a0, CEntity * a1) { return AsiFn<void (__cdecl *)(CObject *, CEntity *)>(A3(0x406530, 0, 0))(a0, a1); }
inline CCutsceneObject *CCutsceneMgr::CreateCutsceneObject(int a0) { return AsiFn<CCutsceneObject *(__cdecl *)(int)>(A3(0x406760, 0, 0))(a0); }
inline void CCutsceneMgr::DeleteCutsceneData() { return AsiFn<void (__cdecl *)()>(A3(0x4069d0, 0, 0))(); }
inline int CCutsceneMgr::GetCutsceneTimeInMilleseconds() { return AsiFn<int (__cdecl *)()>(A3(0x405f60, 0, 0))(); }
inline void CCutsceneMgr::LoadAnimationUncompressed(const char * a0) { return AsiFn<void (__cdecl *)(const char *)>(A3(0x407060, 0, 0))(a0); }
inline void CCutsceneMgr::LoadCutsceneData(const char * a0) { return AsiFn<void (__cdecl *)(const char *)>(A3(0x406d30, 0, 0))(a0); }
inline void CCutsceneMgr::SetCutsceneAnim(const char * a0, CObject * a1) { return AsiFn<void (__cdecl *)(const char *, CObject *)>(A3(0x4066a0, 0, 0))(a0, a1); }
inline void CCutsceneMgr::SetCutsceneAnimToLoop(const char * a0) { return AsiFn<void (__cdecl *)(const char *)>(A3(0x406680, 0, 0))(a0); }
inline CObject::CObject(int modelId, bool arg1) { (this->*AsiFn<void (CObject::*)(int, bool)>(A3(0x4e41b0, 0, 0)))(modelId, arg1); }
inline void CObject::ObjectDamage(float damage) { return (this->*AsiFn<void (CObject::*)(float)>(A3(0x4e0990, 0, 0)))(damage); }
inline int &CDarkel::KillsNeeded = *(int *)A3(0x978628, 0, 0);
inline int &CDarkel::ModelToKill = *(int *)A3(0x97f2c8, 0, 0);
inline int &CDarkel::ModelToKill2 = *(int *)A3(0x974b24, 0, 0);
inline int &CDarkel::ModelToKill3 = *(int *)A3(0x974b20, 0, 0);
inline int &CDarkel::ModelToKill4 = *(int *)A3(0x974b14, 0, 0);
inline short &CDarkel::Status = *(short *)A3(0xa10a72, 0, 0);
inline int &CDarkel::TimeLimit = *(int *)A3(0x974be0, 0, 0);
inline int &CDarkel::TimeOfFrenzyStart = *(int *)A3(0xa0fde0, 0, 0);
inline int &CDarkel::WeaponType = *(int *)A3(0xa10244, 0, 0);
inline char &CDarkel::bNeedHeadShot = *(char *)A3(0xa10b94, 0, 0);
inline bool &CDarkel::bProperKillFrenzy = *(bool *)A3(0xa10b55, 0, 0);
inline bool &CDarkel::bStandardSoundAndMessages = *(bool *)A3(0xa10b80, 0, 0);
inline bool CDarkel::FrenzyOnGoing() { return AsiFn<bool (__cdecl *)()>(A3(0x429fc0, 0, 0))(); }
inline void CDarkel::ResetOnPlayerDeath() { return AsiFn<void (__cdecl *)()>(A3(0x429f90, 0, 0))(); }
inline void CDarkel::StartFrenzy(eWeaponType weaponType, int arg1, unsigned short arg2, int arg3, unsigned short *arg4, int arg5, int arg6, int arg7, bool arg8, bool arg9) { return AsiFn<void (__cdecl *)(eWeaponType, int, unsigned short, int, unsigned short *, int, int, int, bool, bool)>(A3(0x429b60, 0, 0))(weaponType, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9); }
inline void CDirectory::AddItem(const CDirectory::DirectoryInfo & a0) { return (this->*AsiFn<void (CDirectory::*)(const CDirectory::DirectoryInfo &)>(A3(0x4873f0, 0, 0)))(a0); }
inline bool CDirectory::FindItem(const char * a0, uint32 & a1, uint32 & a2) { return (this->*AsiFn<bool (CDirectory::*)(const char *, uint32 &, uint32 &)>(A3(0x487220, 0, 0)))(a0, a1, a2); }
inline unsigned char &CDraw::FadeBlue = *(unsigned char *)A3(0xa10aed, 0, 0);
inline unsigned char &CDraw::FadeGreen = *(unsigned char *)A3(0xa10b21, 0, 0);
inline unsigned char &CDraw::FadeRed = *(unsigned char *)A3(0xa10b4b, 0, 0);
inline unsigned char &CDraw::FadeValue = *(unsigned char *)A3(0xa10b16, 0, 0);
inline float &CDraw::ms_fAspectRatio = *(float *)A3(0x94dd38, 0, 0);
inline CEmergencyPed::CEmergencyPed(unsigned int emergencyType) { (this->*AsiFn<void (CEmergencyPed::*)(unsigned int)>(A3(0x4eeb40, 0, 0)))(emergencyType); }
inline void CEventList::RegisterEvent(eEventType a0, eEventEntity a1, CEntity * a2, CPed * a3, int32 a4) { return AsiFn<void (__cdecl *)(eEventType, eEventEntity, CEntity *, CPed *, int32)>(A3(0x48a0d0, 0, 0))(a0, a1, a2, a3, a4); }
inline void CEventList::ReportCrimeForEvent(eEventType a0, intptr a1, bool a2) { return AsiFn<void (__cdecl *)(eEventType, intptr, bool)>(A3(0x489c80, 0, 0))(a0, a1, a2); }
inline bool CExplosion::AddExplosion(CEntity * a0, CEntity * a1, eExplosionType a2, const CVector & a3, uint32 a4, bool a5) { return AsiFn<bool (__cdecl *)(CEntity *, CEntity *, eExplosionType, const CVector &, uint32, bool)>(A3(0x5c5720, 0, 0))(a0, a1, a2, a3, a4, a5); }
inline char (&CFileMgr::ms_dirName)[128] = *(char (*)[128])A3(0x7f9c18, 0, 0);
inline char (&CFileMgr::ms_rootDirName)[128] = *(char (*)[128])A3(0x68bd50, 0, 0);
inline void CFileMgr::ChangeDir(const char *dir) { return AsiFn<void (__cdecl *)(const char *)>(A3(0x48e090, 0, 0))(dir); }
inline int CFileMgr::CloseFile(int fileHandle) { return AsiFn<int (__cdecl *)(int)>(A3(0x48dea0, 0, 0))(fileHandle); }
inline int CFileMgr::OpenFile(const char *filepath, const char *mode) { return AsiFn<int (__cdecl *)(const char *, const char *)>(A3(0x48df90, 0, 0))(filepath, mode); }
inline size_t CFileMgr::Read(int a0, const char * a1, ssize_t a2) { return AsiFn<size_t (__cdecl *)(int, const char *, ssize_t)>(A3(0x48df50, 0, 0))(a0, a1, a2); }
inline bool CFileMgr::Seek(int fileHandle, int offset, int origin) { return AsiFn<bool (__cdecl *)(int, int, int)>(A3(0x48dee0, 0, 0))(fileHandle, offset, origin); }
inline void CFileMgr::SetDir(const char *dir) { return AsiFn<void (__cdecl *)(const char *)>(A3(0x48e030, 0, 0))(dir); }
inline void CFire::Extinguish() { return (this->*AsiFn<void (CFire::*)()>(A3(0x48e5d0, 0, 0)))(); }
inline void CFireManager::StartFire(CVector a0, float a1, uint8 a2) { return (this->*AsiFn<void (CFireManager::*)(CVector, float, uint8)>(A3(0x48efe0, 0, 0)))(a0, a1, a2); }
inline CFire *CFireManager::StartFire(CEntity * a0, CEntity * a1, float a2, uint8 a3) { return (this->*AsiFn<CFire *(CFireManager::*)(CEntity *, CEntity *, float, uint8)>(A3(0x48ec30, 0, 0)))(a0, a1, a2, a3); }
inline float CFont::GetStringWidth(wchar * a0, bool a1) { return AsiFn<float (__cdecl *)(wchar *, bool)>(A3(0x550650, 0, 0))(a0, a1); }
inline void CFont::PrintString(float a0, float a1, wchar * a2) { return AsiFn<void (__cdecl *)(float, float, wchar *)>(A3(0x551040, 0, 0))(a0, a1, a2); }
inline void CFont::SetBackgroundOff() { return AsiFn<void (__cdecl *)()>(A3(0x5500d0, 0, 0))(); }
inline void CFont::SetCentreOff() { return AsiFn<void (__cdecl *)()>(A3(0x550110, 0, 0))(); }
inline void CFont::SetCentreOn() { return AsiFn<void (__cdecl *)()>(A3(0x550120, 0, 0))(); }
inline void CFont::SetCentreSize(float size) { return AsiFn<void (__cdecl *)(float)>(A3(0x5500f0, 0, 0))(size); }
inline void CFont::SetFontStyle(short style) { return AsiFn<void (__cdecl *)(short)>(A3(0x54ffe0, 0, 0))(style); }
inline void CFont::SetJustifyOff() { return AsiFn<void (__cdecl *)()>(A3(0x550140, 0, 0))(); }
inline void CFont::SetPropOn() { return AsiFn<void (__cdecl *)()>(A3(0x550020, 0, 0))(); }
inline void CFont::SetRightJustifyOff() { return AsiFn<void (__cdecl *)()>(A3(0x550040, 0, 0))(); }
inline void CFont::SetScale(float width, float height) { return AsiFn<void (__cdecl *)(float, float)>(A3(0x550230, 0, 0))(width, height); }
inline int &CGame::currArea = *(int *)A3(0x978810, 0x978818, 0x977818);
inline eLevelName &CGame::currLevel = *(eLevelName *)A3(0xa0d9ac, 0xa0d9b4, 0xa0c9b4);
inline bool &CGame::playingIntro = *(bool *)A3(0xa10b8d, 0xa10b96, 0xa0fb97);
inline void CGameLogic::RestorePlayerStuffDuringResurrection(CPlayerPed *arg1, CVector arg2, float arg3) { return AsiFn<void (__cdecl *)(CPlayerPed *, CVector, float)>(A3(0x42b900, 0, 0))(arg1, arg2, arg3); }
inline bool CGarage::IsAnyOtherCarTouchingGarage(CVehicle * a0) { return (this->*AsiFn<bool (CGarage::*)(CVehicle *)>(A3(0x42f8c0, 0, 0)))(a0); }
inline bool CGarage::IsEntityEntirelyInside3D(CEntity * a0, float a1) { return (this->*AsiFn<bool (CGarage::*)(CEntity *, float)>(A3(0x430630, 0, 0)))(a0, a1); }
inline bool CGarage::IsEntityEntirelyOutside(CEntity * a0, float a1) { return (this->*AsiFn<bool (CGarage::*)(CEntity *, float)>(A3(0x430430, 0, 0)))(a0, a1); }
inline void CGarage::UpdateDoorsHeight() { return (this->*AsiFn<void (CGarage::*)()>(A3(0x42f030, 0, 0)))(); }
inline int32 (&CGarages::CarTypesCollected)[4] = *(int32 (*)[4])A3(0x7d52f8, 0, 0);
inline uint32 &CGarages::NumGarages = *(uint32 *)A3(0x978da4, 0, 0);
inline CGarage (&CGarages::aGarages)[32] = *(CGarage (*)[32])A3(0x812668, 0, 0);
inline bool &CGarages::bCamShouldBeOutisde = *(bool *)A3(0xa10b77, 0, 0);
inline int16 CGarages::AddOne(float a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7, uint8 a8, int32 a9) { return AsiFn<int16 (__cdecl *)(float, float, float, float, float, float, float, float, uint8, int32)>(A3(0x434120, 0, 0))(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9); }
inline void CGarages::ChangeGarageType(int16 a0, uint8 a1, int32 a2) { return AsiFn<void (__cdecl *)(int16, uint8, int32)>(A3(0x4340f0, 0, 0))(a0, a1, a2); }
inline void CGarages::SetTargetCarForMissonGarage(int16 a0, CVehicle * a1) { return AsiFn<void (__cdecl *)(int16, CVehicle *)>(A3(0x42ed70, 0, 0))(a0, a1); }
inline void CGarages::TriggerMessage(const char * a0, int16 a1, uint16 a2, int16 a3) { return AsiFn<void (__cdecl *)(const char *, int16, uint16, int16)>(A3(0x42ede0, 0, 0))(a0, a1, a2, a3); }
inline float CGeneral::GetATanOfXY(float x, float y) { return AsiFn<float (__cdecl *)(float, float)>(A3(0x4a55e0, 0x4a5600, 0x4a54b0))(x, y); }
inline float CGeneral::GetRadianAngleBetweenPoints(float x1, float y1, float x2, float y2) { return AsiFn<float (__cdecl *)(float, float, float, float)>(A3(0x4a58e0, 0x4a5900, 0x4a57b0))(x1, y1, x2, y2); }
inline float CGeneral::LimitRadianAngle(float angle) { return AsiFn<float (__cdecl *)(float)>(A3(0x4a57f0, 0x4a5810, 0x4a56c0))(angle); }
inline void CGlass::WasGlassHitByBullet(CEntity * a0, CVector a1) { return AsiFn<void (__cdecl *)(CEntity *, CVector)>(A3(0x553af0, 0, 0))(a0, a1); }
inline void CGlass::WindowRespondsToCollision(CEntity * a0, float a1, CVector a2, CVector a3, bool a4) { return AsiFn<void (__cdecl *)(CEntity *, float, CVector, CVector, bool)>(A3(0x553c10, 0, 0))(a0, a1, a2, a3, a4); }
inline CHeli *(&CHeli::pHelis)[4] = *(CHeli *(*)[4])A3(0x813d10, 0, 0);
inline CHeli::CHeli(int modelIndex, unsigned char createdBy) { (this->*AsiFn<void (CHeli::*)(int, unsigned char)>(A3(0x5af7f0, 0, 0)))(modelIndex, createdBy); }
inline bool CHeli::TestBulletCollision(CVector *arg0, CVector *arg1, CVector *arg2, int arg3) { return AsiFn<bool (__cdecl *)(CVector *, CVector *, CVector *, int)>(A3(0x5ac6c0, 0, 0))(arg0, arg1, arg2, arg3); }
inline bool CHeli::TestRocketCollision(CVector *arg0) { return AsiFn<bool (__cdecl *)(CVector *)>(A3(0x5ac9a0, 0, 0))(arg0); }
inline wchar (&CHud::m_BigMessage)[6][128] = *(wchar (*)[6][128])A3(0x78cf00, 0x78cf08, 0x78bf08);
inline wchar (&CHud::m_HelpMessage)[256] = *(wchar (*)[256])A3(0x939028, 0x939030, 0x938030);
inline bool &CHud::m_HelpMessageDisplayForever = *(bool *)A3(0xa10b17, 0xa10b1f, 0xa0fb1f);
inline bool &CHud::m_HelpMessageQuick = *(bool *)A3(0xa10ab4, 0xa10abc, 0xa0fabc);
inline bool &CHud::m_HideRadar = *(bool *)A3(0xa10ab6, 0, 0);
inline short &CHud::m_ItemToFlash = *(short *)A3(0xa10a44, 0xa10a4c, 0xa0fa4c);
inline void CHud::SetHelpMessage(wchar * a0, bool a1, bool a2) { return AsiFn<void (__cdecl *)(wchar *, bool, bool)>(A3(0x55bfc0, 0x55bfe0, 0x55beb0))(a0, a1, a2); }
uint8 &AsiMessageFor(const void *);
inline uint8 &tMessage::Asi_m_nCoopFor() const { return AsiMessageFor(this); }
inline tBigMessage (&CMessages::BIGMessages)[6] = *(tBigMessage (*)[6])A3(0x861010, 0, 0);
inline tMessage (&CMessages::BriefMessages)[8] = *(tMessage (*)[8])A3(0x9458d0, 0, 0);
inline void CMessages::ClearSmallMessagesOnly() { return AsiFn<void (__cdecl *)()>(A3(0x584130, 0, 0))(); }
inline void CMessages::ClearThisBigPrint(wchar * a0) { return AsiFn<void (__cdecl *)(wchar *)>(A3(0x582cf0, 0, 0))(a0); }
inline void CMessages::WideStringCopy(wchar * a0, wchar * a1, uint16 a2) { return AsiFn<void (__cdecl *)(wchar *, wchar *, uint16)>(A3(0x584940, 0, 0))(a0, a1, a2); }
inline void CMissionCleanup::Process() { return (this->*AsiFn<void (CMissionCleanup::*)()>(A3(0x451550, 0, 0)))(); }
inline CBaseModelInfo *(&CModelInfo::ms_modelInfoPtrs)[6500] = *(CBaseModelInfo *(*)[6500])A3(0x92d4c8, 0, 0);
inline CPedModelInfo *CModelInfo::AddPedModel(int index) { return AsiFn<CPedModelInfo *(__cdecl *)(int)>(A3(0x55f580, 0, 0))(index); }
inline CBaseModelInfo *CModelInfo::GetModelInfo(const char *name, int *index) { return AsiFn<CBaseModelInfo *(__cdecl *)(const char *, int *)>(A3(0x55f7d0, 0, 0))(name, index); }
inline bool CModelInfo::IsBikeModel(int index) { return AsiFn<bool (__cdecl *)(int)>(A3(0x55f4e0, 0, 0))(index); }
inline bool CModelInfo::IsBoatModel(int index) { return AsiFn<bool (__cdecl *)(int)>(A3(0x55f540, 0, 0))(index); }
inline void COnscreenTimer::AddClock(unsigned int arg0, char *arg1, bool arg2) { return (this->*AsiFn<void (COnscreenTimer::*)(unsigned int, char *, bool)>(A3(0x434b30, 0, 0)))(arg0, arg1, arg2); }
inline void COnscreenTimer::AddCounter(unsigned int arg0, unsigned short arg1, char *arg2, unsigned short arg3) { return (this->*AsiFn<void (COnscreenTimer::*)(unsigned int, unsigned short, char *, unsigned short)>(A3(0x434ae0, 0, 0)))(arg0, arg1, arg2, arg3); }
inline void COnscreenTimer::ClearCounter(unsigned int arg0) { return (this->*AsiFn<void (COnscreenTimer::*)(unsigned int)>(A3(0x434a60, 0, 0)))(arg0); }
inline void COnscreenTimer::Init() { return (this->*AsiFn<void (COnscreenTimer::*)()>(A3(0x434ce0, 0, 0)))(); }
inline void COnscreenTimer::Process() { return (this->*AsiFn<void (COnscreenTimer::*)()>(A3(0x434b90, 0, 0)))(); }
inline CKeyboardState &CPad::NewKeyState = *(CKeyboardState *)A3(0x7d15a8, 0x7d15b0, 0x7d05b0);
inline CMouseControllerState &CPad::NewMouseControllerState = *(CMouseControllerState *)A3(0x94d788, 0x94d790, 0x94c790);
inline CKeyboardState &CPad::OldKeyState = *(CKeyboardState *)A3(0x7ddb88, 0x7ddb90, 0x7dcb90);
inline void CPad::AddToPCCheatString(char character) { return (this->*AsiFn<void (CPad::*)(char)>(A3(0x4abd20, 0x4abd40, 0x4abbf0)))(character); }
inline short CPad::GetAccelerate() { return (this->*AsiFn<short (CPad::*)()>(A3(0x4aa760, 0x4aa780, 0x4aa630)))(); }
inline short CPad::GetBrake() { return (this->*AsiFn<short (CPad::*)()>(A3(0x4aa960, 0x4aa980, 0x4aa830)))(); }
inline bool CPad::GetCarGunFired() { return (this->*AsiFn<bool (CPad::*)()>(A3(0x4aaa60, 0x4aaa80, 0x4aa930)))(); }
inline short CPad::GetCarGunLeftRight() { return (this->*AsiFn<short (CPad::*)()>(A3(0x4aaeb0, 0x4aaed0, 0x4aad80)))(); }
inline short CPad::GetCarGunUpDown() { return (this->*AsiFn<short (CPad::*)()>(A3(0x4aaf00, 0x4aaf20, 0x4aadd0)))(); }
inline bool CPad::GetExitVehicle() { return (this->*AsiFn<bool (CPad::*)()>(A3(0x4aa8f0, 0x4aa910, 0x4aa7c0)))(); }
inline bool CPad::GetHorn() { return (this->*AsiFn<bool (CPad::*)()>(A3(0x4aab60, 0x4aab80, 0x4aaa30)))(); }
inline CPad *CPad::GetPad(int padNumber) { return AsiFn<CPad *(__cdecl *)(int)>(A3(0x4ab060, 0x4ab080, 0x4aaf30))(padNumber); }
inline bool CPad::GetTarget() { return (this->*AsiFn<bool (CPad::*)()>(A3(0x4aa4d0, 0x4aa4f0, 0x4aa3a0)))(); }
inline void CPad::SetDrunkInputDelay(int bEnable) { return (this->*AsiFn<void (CPad::*)(int)>(A3(0x4ad340, 0x4ad360, 0x4ad210)))(bEnable); }
inline void CPad::StartShake(short duration, unsigned char frequency) { return (this->*AsiFn<void (CPad::*)(short, unsigned char)>(A3(0x4ad2e0, 0x4ad300, 0x4ad1b0)))(duration, frequency); }
inline CParticle *CParticle::AddParticle(tParticleType a0, const CVector & a1, const CVector & a2, CEntity * a3, float a4, int32 a5, int32 a6, int32 a7, int32 a8) { return AsiFn<CParticle *(__cdecl *)(tParticleType, const CVector &, const CVector &, CEntity *, float, int32, int32, int32, int32)>(A3(0x5648f0, 0x564910, 0x5647e0))(a0, a1, a2, a3, a4, a5, a6, a7, a8); }
inline CParticleObject *CParticleObject::AddObject(uint16 a0, const CVector & a1, const CVector & a2, float a3, uint32 a4, const RwRGBA & a5, uint8 a6) { return AsiFn<CParticleObject *(__cdecl *)(uint16, const CVector &, const CVector &, float, uint32, const RwRGBA &, uint8)>(A3(0x4e8480, 0, 0))(a0, a1, a2, a3, a4, a5, a6); }
inline CParticleObject *CParticleObject::AddObject(uint16 a0, const CVector & a1, uint8 a2) { return AsiFn<CParticleObject *(__cdecl *)(uint16, const CVector &, uint8)>(A3(0x4e8920, 0, 0))(a0, a1, a2); }
inline void CParticleObject::RemoveObject() { return (this->*AsiFn<void (CParticleObject::*)()>(A3(0x4e8440, 0, 0)))(); }
inline int32 CPathFind::FindNodeClosestToCoors(CVector a0, uint8 a1, float a2, bool a3, bool a4, bool a5, bool a6) { return (this->*AsiFn<int32 (CPathFind::*)(CVector, uint8, float, bool, bool, bool, bool)>(A3(0x437150, 0, 0)))(a0, a1, a2, a3, a4, a5, a6); }
inline float CPathFind::FindNodeOrientationForCarPlacement(int32 a0) { return (this->*AsiFn<float (CPathFind::*)(int32)>(A3(0x436870, 0, 0)))(a0); }
inline void CPathFind::SwitchPedRoadsOffInArea(float a0, float a1, float a2, float a3, float a4, float a5, bool a6) { return (this->*AsiFn<void (CPathFind::*)(float, float, float, float, float, float, bool)>(A3(0x435980, 0, 0)))(a0, a1, a2, a3, a4, a5, a6); }
inline void CPathFind::SwitchRoadsOffInArea(float a0, float a1, float a2, float a3, float a4, float a5, bool a6) { return (this->*AsiFn<void (CPathFind::*)(float, float, float, float, float, float, bool)>(A3(0x435ae0, 0, 0)))(a0, a1, a2, a3, a4, a5, a6); }
inline CPedType *(&CPedType::ms_apPedType)[23] = *(CPedType *(*)[23])A3(0xa0da64, 0, 0);
inline bool &CPhoneInfo::bPickingUpPhone = *(bool *)A3(0x7030ec, 0, 0);
inline int CPhoneInfo::GrabPhone(float x, float y) { return (this->*AsiFn<int (CPhoneInfo::*)(float, float)>(A3(0x43c490, 0x43c490, 0)))(x, y); }
inline CPickup (&CPickups::aPickUps)[336] = *(CPickup (*)[336])A3(0x945d30, 0, 0);
inline int32 CPickups::GenerateNewOne(CVector a0, uint32 a1, uint8 a2, uint32 a3, uint32 a4, bool a5, char * a6) { return AsiFn<int32 (__cdecl *)(CVector, uint32, uint8, uint32, uint32, bool, char *)>(A3(0x4418c0, 0, 0))(a0, a1, a2, a3, a4, a5, a6); }
inline int CPickups::ModelForWeapon(eWeaponType weaponType) { return AsiFn<int (__cdecl *)(eWeaponType)>(A3(0x4418b0, 0, 0))(weaponType); }
inline void CPickups::RemovePickUp(int handle) { return AsiFn<void (__cdecl *)(int)>(A3(0x4417d0, 0, 0))(handle); }
inline void CPlayerInfo::BlowUpRCBuggy(bool blowUp) { return (this->*AsiFn<void (CPlayerInfo::*)(bool)>(A3(0x4bbbc0, 0, 0)))(blowUp); }
inline void CPlayerInfo::MakePlayerSafe(bool safe) { return (this->*AsiFn<void (CPlayerInfo::*)(bool)>(A3(0x4bbc10, 0, 0)))(safe); }
inline CPlayerPed::CPlayerPed() { (this->*AsiFn<void (CPlayerPed::*)()>(A3(0x5384b0, 0, 0)))(); }
inline void CPlayerPed::SetWantedLevel(int level) { return (this->*AsiFn<void (CPlayerPed::*)(int)>(A3(0x532090, 0, 0)))(level); }
inline void CPlayerPed::SetWantedLevelNoDrop(int level) { return (this->*AsiFn<void (CPlayerPed::*)(int)>(A3(0x532070, 0, 0)))(level); }
inline void CPointLights::AddLight(unsigned char lightType, CVector point, CVector direction, float range, float red, float green, float blue, unsigned char fogType, bool generateExtraShadows) { return AsiFn<void (__cdecl *)(unsigned char, CVector, CVector, float, float, float, float, unsigned char, bool)>(A3(0x567700, 0x567720, 0x5675f0))(lightType, point, direction, range, red, green, blue, fogType, generateExtraShadows); }
inline CPool<cAudioScriptObject> *&CPools::ms_pAudioScriptObjectPool = *(CPool<cAudioScriptObject> **)A3(0x978778, 0x978780, 0x977780);
inline CPool<CBuilding> *&CPools::ms_pBuildingPool = *(CPool<CBuilding> **)A3(0x97f240, 0x97f248, 0x97e248);
inline CDummyPool *&CPools::ms_pDummyPool = *(CDummyPool **)A3(0x97f25c, 0x97f264, 0x97e264);
inline CPool<CEntryInfoNode> *&CPools::ms_pEntryInfoNodePool = *(CPool<CEntryInfoNode> **)A3(0xa0d8bc, 0xa0d8c4, 0xa0c8c4);
inline CPool<CObject, CCutsceneObject> *&CPools::ms_pObjectPool = *(CPool<CObject, CCutsceneObject> **)A3(0x94dbe0, 0x94dbe8, 0x94cbe8);
inline CPool<CPed, CPlayerPed> *&CPools::ms_pPedPool = *(CPool<CPed, CPlayerPed> **)A3(0x97f2ac, 0x97f2b4, 0x97e2b4);
inline CPool<CPtrNode> *&CPools::ms_pPtrNodePool = *(CPool<CPtrNode> **)A3(0xa0fd38, 0xa0fd40, 0xa0ed40);
inline CPool<CTreadable> *&CPools::ms_pTreadablePool = *(CPool<CTreadable> **)A3(0x978834, 0x97883c, 0x97783c);
inline CPool<CVehicle, CAutomobile> *&CPools::ms_pVehiclePool = *(CPool<CVehicle, CAutomobile> **)A3(0xa0fde4, 0xa0fdec, 0xa0edec);
inline CObject *CPools::GetObject(int handle) { return AsiFn<CObject *(__cdecl *)(int)>(A3(0x4bff80, 0x4bffa0, 0x4bfe50))(handle); }
inline int CPools::GetObjectRef(CObject *object) { return AsiFn<int (__cdecl *)(CObject *)>(A3(0x4bffa0, 0x4bffc0, 0x4bfe70))(object); }
inline CPed *CPools::GetPed(int handle) { return AsiFn<CPed *(__cdecl *)(int)>(A3(0x4c0000, 0x4c0020, 0x4bfed0))(handle); }
inline int CPools::GetPedRef(CPed *ped) { return AsiFn<int (__cdecl *)(CPed *)>(A3(0x4c0020, 0x4c0040, 0x4bfef0))(ped); }
inline CVehicle *CPools::GetVehicle(int handle) { return AsiFn<CVehicle *(__cdecl *)(int)>(A3(0x4bffc0, 0x4bffe0, 0x4bfe90))(handle); }
inline int CPools::GetVehicleRef(CVehicle *vehicle) { return AsiFn<int (__cdecl *)(CVehicle *)>(A3(0x4bffe0, 0x4c0000, 0x4bfeb0))(vehicle); }
inline unsigned int &CPopulation::ms_nNumCop = *(unsigned int *)A3(0x94ddcc, 0, 0);
inline unsigned int &CPopulation::ms_nTotalMissionPeds = *(unsigned int *)A3(0x9b5f70, 0, 0);
inline CPed *CPopulation::AddPed(ePedType a0, uint32 a1, const CVector & a2, int32 a3) { return AsiFn<CPed *(__cdecl *)(ePedType, uint32, const CVector &, int32)>(A3(0x53b600, 0, 0))(a0, a1, a2, a3); }
inline void CPopulation::RemovePed(CPed *ped) { return AsiFn<void (__cdecl *)(CPed *)>(A3(0x53b160, 0, 0))(ped); }
inline CProjectile * (&CProjectileInfo::ms_apProjectile)[32] = *(CProjectile * (*)[32])A3(0x94b708, 0, 0);
inline bool CProjectileInfo::AddProjectile(CEntity *pEntity, eWeaponType weapontype, CVector posn, float fPower) { return AsiFn<bool (__cdecl *)(CEntity *, eWeaponType, CVector, float)>(A3(0x5c7250, 0, 0))(pEntity, weapontype, posn, fPower); }
inline CProjectileInfo *CProjectileInfo::GetProjectileInfo(int ProjIndex) { return AsiFn<CProjectileInfo *(__cdecl *)(int)>(A3(0x5c7bf0, 0, 0))(ProjIndex); }
inline CSprite2d &CRadar::CentreSprite = *(CSprite2d *)A3(0x9b6e08, 0, 0);
inline sRadarTrace (&CRadar::ms_RadarTrace)[75] = *(sRadarTrace (*)[75])A3(0x7d7d38, 0, 0);
inline void CRadar::ChangeBlipBrightness(int i, int bright) { return AsiFn<void (__cdecl *)(int, int)>(A3(0x4c38b0, 0, 0))(i, bright); }
inline void CRadar::ChangeBlipColour(int32 a0, int32 a1) { return AsiFn<void (__cdecl *)(int32, int32)>(A3(0x4c3930, 0, 0))(a0, a1); }
inline void CRadar::ChangeBlipScale(int i, int scale) { return AsiFn<void (__cdecl *)(int, int)>(A3(0x4c3840, 0, 0))(i, scale); }
inline void CRadar::ClearBlip(int i) { return AsiFn<void (__cdecl *)(int)>(A3(0x4c3990, 0, 0))(i); }
inline int CRadar::GetActualBlipArrayIndex(int i) { return AsiFn<int (__cdecl *)(int)>(A3(0x4c5d70, 0, 0))(i); }
inline int32 CRadar::SetCoordBlip(eBlipType a0, CVector a1, uint32 a2, eBlipDisplay a3) { return AsiFn<int32 (__cdecl *)(eBlipType, CVector, uint32, eBlipDisplay)>(A3(0x4c3c80, 0, 0))(a0, a1, a2, a3); }
inline int32 CRadar::SetEntityBlip(eBlipType a0, int32 a1, uint32 a2, eBlipDisplay a3) { return AsiFn<int32 (__cdecl *)(eBlipType, int32, uint32, eBlipDisplay)>(A3(0x4c3b40, 0, 0))(a0, a1, a2, a3); }
inline int32 CRadar::SetShortRangeCoordBlip(eBlipType a0, CVector a1, uint32 a2, eBlipDisplay a3) { return AsiFn<int32 (__cdecl *)(eBlipType, CVector, uint32, eBlipDisplay)>(A3(0x4c3c00, 0, 0))(a0, a1, a2, a3); }
inline CReference *&CReferences::pEmptyList = *(CReference **)A3(0x9786b0, 0, 0);
inline void CRemote::GivePlayerRemoteControlledCar(float a0, float a1, float a2, float a3, uint16 a4) { return AsiFn<void (__cdecl *)(float, float, float, float, uint16)>(A3(0x442020, 0, 0))(a0, a1, a2, a3, a4); }
inline void CRemote::TakeRemoteControlledCarFromPlayer(bool a0) { return AsiFn<void (__cdecl *)(bool)>(A3(0x441fa0, 0, 0))(a0); }
inline float &CRenderer::ms_lodDistScale = *(float *)A3(0x690220, 0, 0);
inline float (&CRestart::HospitalRestartHeadings)[8] = *(float (*)[8])A3(0x7dd740, 0, 0);
inline CVector (&CRestart::HospitalRestartPoints)[8] = *(CVector (*)[8])A3(0x94b930, 0, 0);
inline unsigned short &CRestart::NumberOfHospitalRestarts = *(unsigned short *)A3(0xa10972, 0, 0);
inline unsigned short &CRestart::NumberOfPoliceRestarts = *(unsigned short *)A3(0xa10970, 0, 0);
inline unsigned char &CRestart::OverrideHospitalLevel = *(unsigned char *)A3(0xa10ae6, 0, 0);
inline unsigned char &CRestart::OverridePoliceStationLevel = *(unsigned char *)A3(0xa10aea, 0, 0);
inline float (&CRestart::PoliceRestartHeadings)[8] = *(float (*)[8])A3(0x7dd720, 0, 0);
inline CVector (&CRestart::PoliceRestartPoints)[8] = *(CVector (*)[8])A3(0x933b00, 0, 0);
inline void CRestart::AddHospitalRestartPoint(const CVector &point, float angle) { return AsiFn<void (__cdecl *)(const CVector &, float)>(A3(0x443010, 0, 0))(point, angle); }
inline void CRestart::AddPoliceRestartPoint(const CVector &point, float angle) { return AsiFn<void (__cdecl *)(const CVector &, float)>(A3(0x442fc0, 0, 0))(point, angle); }
inline void CRestart::CancelOverrideRestart() { return AsiFn<void (__cdecl *)()>(A3(0x4429d0, 0, 0))(); }
inline void CRestart::OverrideNextRestart(const CVector &point, float angle) { return AsiFn<void (__cdecl *)(const CVector &, float)>(A3(0x4429e0, 0, 0))(point, angle); }
inline bool CRopes::CreateRopeWithSwatComingDown(CVector a0) { return AsiFn<bool (__cdecl *)(CVector)>(A3(0x632550, 0, 0))(a0); }
inline bool CRopes::RegisterRope(uintptr a0, CVector a1, bool a2) { return AsiFn<bool (__cdecl *)(uintptr, CVector, bool)>(A3(0x632db0, 0, 0))(a0, a1, a2); }
inline void CRubbish::SetVisibility(bool bVisibility) { return AsiFn<void (__cdecl *)(bool)>(A3(0x567af0, 0x567b10, 0x5679e0))(bVisibility); }
inline CoopScriptState &CRunningScript::Asi_m_coop() const { return AsiSide<CoopScriptState, 387>(this); }
inline void CRunningScript::CollectParameters(uint32 * a0, int16 a1) { return (this->*AsiFn<void (CRunningScript::*)(uint32 *, int16)>(A3(0x451010, 0, 0)))(a0, a1); }
inline char CRunningScript::ProcessOneCommand() { return (this->*AsiFn<char (CRunningScript::*)()>(A3(0x44fbe0, 0, 0)))(); }
inline int &CScrollBar::TonightsEvent = *(int *)A3(0x978554, 0, 0);
inline bool CShotInfo::AddShot(CEntity *creator, eWeaponType weaponType, CVector origin, CVector target) { return AsiFn<bool (__cdecl *)(CEntity *, eWeaponType, CVector, CVector)>(A3(0x5c8110, 0, 0))(creator, weaponType, origin, target); }
inline bool &CSpecialFX::bLiftCam = *(bool *)A3(0xa10b68, 0, 0);
inline bool &CSpecialFX::bVideoCam = *(bool *)A3(0xa10b69, 0, 0);
inline void CSprite2d::Delete() { return (this->*AsiFn<void (CSprite2d::*)()>(A3(0x578a20, 0, 0)))(); }
inline void CSprite2d::Draw(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, const CRGBA &color) { return (this->*AsiFn<void (CSprite2d::*)(float, float, float, float, float, float, float, float, const CRGBA &)>(A3(0x5785d0, 0, 0)))(x1, y1, x2, y2, x3, y3, x4, y4, color); }
inline void CSprite2d::Draw2DPolygon(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, const CRGBA &color) { return AsiFn<void (__cdecl *)(float, float, float, float, float, float, float, float, const CRGBA &)>(A3(0x578520, 0, 0))(x1, y1, x2, y2, x3, y3, x4, y4, color); }
inline void CSprite2d::DrawRect(const CRect &rect, const CRGBA &color) { return AsiFn<void (__cdecl *)(const CRect &, const CRGBA &)>(A3(0x577b00, 0, 0))(rect, color); }
inline void CSprite2d::SetTexture(const char * a0) { return (this->*AsiFn<void (CSprite2d::*)(const char *)>(A3(0x5789e0, 0, 0)))(a0); }
inline float &CStats::Assassinations = *(float *)A3(0xa10918, 0, 0);
inline float &CStats::AutoPaintingBudget = *(float *)A3(0xa10298, 0, 0);
inline int (&CStats::BestPositions)[1] = *(int (*)[1])A3(0xa0fd80, 0, 0);
inline int &CStats::BloodRingKills = *(int *)A3(0x9b6e54, 0, 0);
inline int &CStats::BloodRingTime = *(int *)A3(0xa0d2e0, 0, 0);
inline int &CStats::CommercialPassed = *(int *)A3(0x9b489c, 0, 0);
inline int &CStats::CriminalsCaught = *(int *)A3(0x9787b4, 0, 0);
inline int &CStats::DaysPassed = *(int *)A3(0x97f1f4, 0, 0);
inline float &CStats::FashionBudget = *(float *)A3(0xa0d068, 0, 0);
inline int (&CStats::FastestTimes)[23] = *(int (*)[23])A3(0x974b80, 0, 0);
inline int &CStats::FiresExtinguished = *(int *)A3(0x9b6a84, 0, 0);
inline float &CStats::GarbagePickups = *(float *)A3(0x974c00, 0, 0);
inline int &CStats::HeadsPopped = *(int *)A3(0x9b6e38, 0, 0);
inline int &CStats::HighestLevelAmbulanceMission = *(int *)A3(0x978db8, 0, 0);
inline int &CStats::HighestLevelFireMission = *(int *)A3(0x975310, 0, 0);
inline int &CStats::HighestLevelVigilanteMission = *(int *)A3(0x94dd60, 0, 0);
inline int (&CStats::HighestScores)[5] = *(int (*)[5])A3(0x9b6e20, 0, 0);
inline float &CStats::IceCreamSold = *(float *)A3(0x975390, 0, 0);
inline int &CStats::IndustrialPassed = *(int *)A3(0x9751f4, 0, 0);
inline char (&CStats::LastMissionPassedName)[8] = *(char (*)[8])A3(0x7e9d78, 0, 0);
inline int &CStats::LivesSavedWithAmbulance = *(int *)A3(0x9b5ea8, 0, 0);
inline float &CStats::LoanSharks = *(float *)A3(0x974c28, 0, 0);
inline int &CStats::MissionsGiven = *(int *)A3(0xa1023c, 0, 0);
inline int &CStats::MissionsPassed = *(int *)A3(0xa0d224, 0, 0);
inline int &CStats::MoneyMadeWithTaxi = *(int *)A3(0xa0d9c8, 0, 0);
inline float &CStats::MovieStunts = *(float *)A3(0xa0fc8c, 0, 0);
inline int &CStats::NoMoreHurricanes = *(int *)A3(0xa0fcac, 0, 0);
inline int &CStats::NumPropertyOwned = *(int *)A3(0x978e08, 0, 0);
inline int &CStats::NumberKillFrenziesPassed = *(int *)A3(0x974c08, 0, 0);
inline int &CStats::NumberOfUniqueJumpsFound = *(int *)A3(0x974b48, 0, 0);
inline int &CStats::PamphletMissionPassed = *(int *)A3(0x97f348, 0, 0);
inline int &CStats::PassengersDroppedOffWithTaxi = *(int *)A3(0xa0d1dc, 0, 0);
inline int (&CStats::PedsKilledOfThisType)[23] = *(int (*)[23])A3(0x94db64, 0, 0);
inline int &CStats::PeopleKilledByPlayer = *(int *)A3(0x978794, 0, 0);
inline int &CStats::PhotosTaken = *(int *)A3(0x97f21c, 0, 0);
inline float &CStats::PizzasDelivered = *(float *)A3(0x978780, 0, 0);
inline float &CStats::ProgressMade = *(float *)A3(0x9b6cdc, 0, 0);
inline float &CStats::PropertyBudget = *(float *)A3(0x9b48b0, 0, 0);
inline bool (&CStats::PropertyOwned)[15] = *(bool (*)[15])A3(0xa10afd, 0, 0);
inline int &CStats::SafeHouseVisits = *(int *)A3(0xa0d228, 0, 0);
inline float &CStats::ShootingRank = *(float *)A3(0x974b08, 0, 0);
inline float &CStats::StoresKnockedOff = *(float *)A3(0x97f898, 0, 0);
inline int &CStats::SuburbanPassed = *(int *)A3(0x978a0c, 0, 0);
inline float &CStats::TopShootingRangeScore = *(float *)A3(0xa0d8a4, 0, 0);
inline int &CStats::TotalNumberKillFrenzies = *(int *)A3(0x974c0c, 0, 0);
inline int &CStats::TotalNumberMissions = *(int *)A3(0x974bf0, 0, 0);
inline int &CStats::TotalNumberOfUniqueJumps = *(int *)A3(0x978530, 0, 0);
inline float &CStats::TotalProgressInGame = *(float *)A3(0x974b0c, 0, 0);
inline float &CStats::WeaponBudget = *(float *)A3(0xa0fdcc, 0, 0);
inline void CStats::LoadStats(unsigned char *bufferPointer, unsigned int structSize) { return AsiFn<void (__cdecl *)(unsigned char *, unsigned int)>(A3(0x4ca5bb, 0, 0))(bufferPointer, structSize); }
inline void CStats::SaveStats(unsigned char *bufferPointer, unsigned int *structSize) { return AsiFn<void (__cdecl *)(unsigned char *, unsigned int *)>(A3(0x4ca9f7, 0, 0))(bufferPointer, structSize); }
inline void CStinger::Deploy(CPed *pPed) { return (this->*AsiFn<void (CStinger::*)(CPed *)>(A3(0x628ef0, 0, 0)))(pPed); }
inline size_t &CStreaming::ms_memoryAvailable = *(size_t *)A3(0x94dd54, 0, 0);
inline size_t &CStreaming::ms_memoryUsed = *(size_t *)A3(0xa0cfdc, 0, 0);
inline CDirectory *&CStreaming::ms_pExtraObjectsDir = *(CDirectory **)A3(0xa10730, 0, 0);
inline int &CStreaming::ms_streamingBufferSize = *(int *)A3(0xa0fc90, 0, 0);
inline bool CStreaming::HasSpecialCharLoaded(int SpecialSlotID) { return AsiFn<bool (__cdecl *)(int)>(A3(0x409a10, 0, 0))(SpecialSlotID); }
inline void CStreaming::LoadAllRequestedModels(bool bOnlyPriorityRequests) { return AsiFn<void (__cdecl *)(bool)>(A3(0x40b5f0, 0, 0))(bOnlyPriorityRequests); }
inline void CStreaming::LoadScene(const CVector & a0) { return AsiFn<void (__cdecl *)(const CVector &)>(A3(0x40af60, 0, 0))(a0); }
inline void CStreaming::LoadSceneCollision(const CVector & a0) { return AsiFn<void (__cdecl *)(const CVector &)>(A3(0x40af30, 0, 0))(a0); }
inline char CStreaming::RemoveBuildingsNotInArea(int LevelID) { return AsiFn<char (__cdecl *)(int)>(A3(0x40daa0, 0, 0))(LevelID); }
inline void CStreaming::RemoveModel(int modelIndex) { return AsiFn<void (__cdecl *)(int)>(A3(0x40d6e0, 0, 0))(modelIndex); }
inline void CStreaming::RemoveUnusedBigBuildings(eLevelName a0) { return AsiFn<void (__cdecl *)(eLevelName)>(A3(0x40d9b0, 0, 0))(a0); }
inline void CStreaming::RemoveUnusedBuildings(eLevelName a0) { return AsiFn<void (__cdecl *)(eLevelName)>(A3(0x40df80, 0, 0))(a0); }
inline void CStreaming::RequestModel(int modelIndex, int Streamingflags) { return AsiFn<void (__cdecl *)(int, int)>(A3(0x40e310, 0, 0))(modelIndex, Streamingflags); }
inline void CStreaming::RequestSpecialChar(int SpecialSlotID, const char *Name, int streamingFlags) { return AsiFn<void (__cdecl *)(int, const char *, int)>(A3(0x409a30, 0, 0))(SpecialSlotID, Name, streamingFlags); }
inline void CStreaming::RequestSpecialModel(int32 a0, const char * a1, int32 a2) { return AsiFn<void (__cdecl *)(int32, const char *, int32)>(A3(0x40aa60, 0, 0))(a0, a1, a2); }
inline void CStreaming::SetMissionDoesntRequireModel(int modelIndex) { return AsiFn<void (__cdecl *)(int)>(A3(0x40ad60, 0, 0))(modelIndex); }
inline void CStreaming::SetMissionDoesntRequireSpecialChar(int SpecialSlotID) { return AsiFn<void (__cdecl *)(int)>(A3(0x409970, 0, 0))(SpecialSlotID); }
inline wchar *CText::Get(const char *key) { return (this->*AsiFn<wchar *(CText::*)(const char *)>(A3(0x584f30, 0, 0)))(key); }
inline void CText::LoadMissionText(char * a0) { return (this->*AsiFn<void (CText::*)(char *)>(A3(0x585150, 0, 0)))(a0); }
inline CCarGenerator (&CTheCarGenerators::CarGeneratorArray)[185] = *(CCarGenerator (*)[185])A3(0xa0dc94, 0, 0);
inline tBuildingSwap (&CTheScripts::BuildingSwapArray)[25] = *(tBuildingSwap (*)[25])A3(0x94dbe8, 0, 0);
inline uint8 &CTheScripts::FailCurrentMission = *(uint8 *)A3(0xa10ada, 0, 0);
inline intro_script_rectangle (&CTheScripts::IntroRectangles)[16] = *(intro_script_rectangle (*)[16])A3(0x813df0, 0x813df8, 0x812df8);
inline intro_text_line (&CTheScripts::IntroTextLines)[48] = *(intro_text_line (*)[48])A3(0x7f0ea0, 0x7f0ea8, 0x7efea8);
inline CEntity * (&CTheScripts::InvisibilitySettingArray)[20] = *(CEntity * (*)[20])A3(0x938208, 0, 0);
inline CMissionCleanup &CTheScripts::MissionCleanUp = *(CMissionCleanup *)A3(0x97f060, 0, 0);
inline int32 (&CTheScripts::MultiScriptArray)[120] = *(int32 (*)[120])A3(0x7dbed8, 0, 0);
inline unsigned short &CTheScripts::NumberOfIntroRectanglesThisFrame = *(unsigned short *)A3(0xa10960, 0xa10968, 0xa0f968);
inline uint32 &CTheScripts::OnAMissionFlag = *(uint32 *)A3(0x978748, 0, 0);
inline uint8 &CTheScripts::RiotIntensity = *(uint8 *)A3(0xa10b3e, 0, 0);
inline unsigned char (&CTheScripts::ScriptSpace)[260512] = *(unsigned char (*)[260512])A3(0x821280, 0x821288, 0x820288);
inline script_sphere_struct (&CTheScripts::ScriptSphereArray)[16] = *(script_sphere_struct (*)[16])A3(0x811528, 0, 0);
inline CSprite2d (&CTheScripts::ScriptSprites)[16] = *(CSprite2d (*)[16])A3(0x8117e8, 0x8117f0, 0x8107f0);
inline tUsedObject (&CTheScripts::UsedObjectArray)[220] = *(tUsedObject (*)[220])A3(0x7d1dc8, 0, 0);
inline bool &CTheScripts::bAlreadyRunningAMissionScript = *(bool *)A3(0xa10b7a, 0, 0);
inline bool &CTheScripts::bPlayerHasMetDebbieHarry = *(bool *)A3(0xa10b7f, 0, 0);
inline bool &CTheScripts::bPlayerIsInTheStatium = *(bool *)A3(0xa10b15, 0, 0);
inline CRunningScript *&CTheScripts::pActiveScripts = *(CRunningScript **)A3(0x975338, 0, 0);
inline CRunningScript *&CTheScripts::pIdleScripts = *(CRunningScript **)A3(0xa0fddc, 0, 0);
inline void CTheScripts::AddToBuildingSwapArray(CBuilding * a0, int32 a1, int32 a2) { return AsiFn<void (__cdecl *)(CBuilding *, int32, int32)>(A3(0x458d90, 0, 0))(a0, a1, a2); }
inline void CTheScripts::ClearSpaceForMissionEntity(const CVector &position, CEntity *entity) { return AsiFn<void (__cdecl *)(const CVector &, CEntity *)>(A3(0x45f180, 0, 0))(position, entity); }
inline void CTheScripts::DrawScriptSpheres() { return AsiFn<void (__cdecl *)()>(A3(0x458e50, 0x458e50, 0x458d30))(); }
inline void CTheScripts::HighlightImportantArea(uint32 a0, float a1, float a2, float a3, float a4, float a5) { return AsiFn<void (__cdecl *)(uint32, float, float, float, float, float)>(A3(0x45f080, 0, 0))(a0, a1, a2, a3, a4, a5); }
inline bool CTheScripts::IsPlayerOnAMission() { return AsiFn<bool (__cdecl *)()>(A3(0x44fe30, 0x44fe30, 0x44fd40))(); }
inline bool CTheScripts::IsPlayerStopped(CPlayerInfo *pPlayerIfo) { return AsiFn<bool (__cdecl *)(CPlayerInfo *)>(A3(0x45ed50, 0x45ed50, 0x45ec30))(pPlayerIfo); }
inline void CTheScripts::RemoveThisPed(CPed *pPed) { return AsiFn<void (__cdecl *)(CPed *)>(A3(0x45ec70, 0x45ec70, 0x45eb50))(pPed); }
inline CRunningScript *CTheScripts::StartNewScript(uint32 a0) { return AsiFn<CRunningScript *(__cdecl *)(uint32)>(A3(0x450270, 0x450270, 0x450180))(a0); }
inline CZone (&CTheZones::NavigationZoneArray)[20] = *(CZone (*)[20])A3(0x94b990, 0, 0);
inline eLevelName &CTheZones::m_CurrLevel = *(eLevelName *)A3(0xa0d9ac, 0, 0);
inline short CTheZones::FindNextZoneByLabelAndReturnIndex(char *name, eZoneType type) { return AsiFn<short (__cdecl *)(char *, eZoneType)>(A3(0x4dd4a0, 0, 0))(name, type); }
inline CZone *CTheZones::FindSmallestNavigationZoneForPosition(const CVector *pPoint, bool findDef, bool findNavig) { return AsiFn<CZone *(__cdecl *)(const CVector *, bool, bool)>(A3(0x4dd060, 0, 0))(pPoint, findDef, findNavig); }
inline short CTheZones::FindZoneByLabelAndReturnIndex(char *name, eZoneType type) { return AsiFn<short (__cdecl *)(char *, eZoneType)>(A3(0x4dd5f0, 0, 0))(name, type); }
inline eLevelName CTheZones::GetLevelFromPosition(const CVector *pPoint) { return AsiFn<eLevelName (__cdecl *)(const CVector *)>(A3(0x4dd300, 0, 0))(pPoint); }
inline CZone *CTheZones::GetNavigationZone(uint16 a0) { return AsiFn<CZone *(__cdecl *)(uint16)>(A3(0x4dcc20, 0, 0))(a0); }
inline bool CTheZones::PointLiesWithinZone(const CVector *pPoint, CZone *pZone) { return AsiFn<bool (__cdecl *)(const CVector *, CZone *)>(A3(0x4dd750, 0, 0))(pPoint, pZone); }
inline void CTheZones::SetZonePedInfo(uint16 a0, uint8 a1, int16 a2, int16 a3, int16 a4, int16 a5, int16 a6, int16 a7, int16 a8, int16 a9, int16 a10, int16 a11, int16 a12) { return AsiFn<void (__cdecl *)(uint16, uint8, int16, int16, int16, int16, int16, int16, int16, int16, int16, int16, int16)>(A3(0x4dcc70, 0, 0))(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12); }
inline int32 &CTimeCycle::m_ExtraColour = *(int32 *)A3(0x9786ac, 0, 0);
inline int32 &CTimeCycle::m_bExtraColourOn = *(int32 *)A3(0x975394, 0, 0);
inline int32 &CTimeCycle::m_nCurrentSkyTopBlue = *(int32 *)A3(0x978d1c, 0, 0);
inline int32 &CTimeCycle::m_nCurrentSkyTopGreen = *(int32 *)A3(0xa0fd70, 0, 0);
inline int32 &CTimeCycle::m_nCurrentSkyTopRed = *(int32 *)A3(0xa0ce98, 0, 0);
inline void CTimeCycle::StartExtraColour(int32 a0, bool a1) { return AsiFn<void (__cdecl *)(int32, bool)>(A3(0x4cea00, 0, 0))(a0, a1); }
inline void CTimeCycle::StopExtraColour(bool arg1) { return AsiFn<void (__cdecl *)(bool)>(A3(0x4ce9e0, 0x4cea00, 0x4ce8a0))(arg1); }
inline unsigned int &CTimer::m_FrameCounter = *(unsigned int *)A3(0xa0d898, 0xa0d8a0, 0xa0c8a0);
inline int &CTimer::m_snTimeInMilliseconds = *(int *)A3(0x974b2c, 0x974b34, 0x973b34);
inline float &CTimer::ms_fTimeScale = *(float *)A3(0x97f264, 0x97f26c, 0x97e26c);
inline float &CTimer::ms_fTimeStep = *(float *)A3(0x975424, 0x97542c, 0x97442c);
inline void CTimer::Resume() { return AsiFn<void (__cdecl *)()>(A3(0x4d0e50, 0x4d0e70, 0x4d0d10))(); }
inline void CTimer::Stop() { return AsiFn<void (__cdecl *)()>(A3(0x4d0db0, 0x4d0dd0, 0x4d0c70))(); }
inline void CTimer::Suspend() { return AsiFn<void (__cdecl *)()>(A3(0x4d0ed0, 0x4d0ef0, 0x4d0d90))(); }
inline void CTimer::StartUserPause() { return AsiFn<void (__cdecl *)()>(A3(0x4d0da0, 0x4d0dc0, 0x4d0c60))(); }
inline void CTimer::EndUserPause() { return AsiFn<void (__cdecl *)()>(A3(0x4d0d90, 0x4d0db0, 0x4d0c50))(); }
inline void CTimer::Update() { return AsiFn<void (__cdecl *)()>(A3(0x4d0f30, 0x4d0f50, 0x4d0df0))(); }
inline uint8 CTrafficLights::LightForPeds() { return AsiFn<uint8 (__cdecl *)()>(A3(0x465be0, 0x465be0, 0x465ac0))(); }
inline CPool<TxdDef> *&CTxdStore::ms_pTxdPool = *(CPool<TxdDef> **)A3(0x9b6a4c, 0, 0);
inline TxdDef *CTxdStore::AddRef(int index) { return AsiFn<TxdDef *(__cdecl *)(int)>(A3(0x580a60, 0, 0))(index); }
inline int CTxdStore::AddTxdSlot(const char *name) { return AsiFn<int (__cdecl *)(const char *)>(A3(0x580f00, 0, 0))(name); }
inline int CTxdStore::FindTxdSlot(const char *name) { return AsiFn<int (__cdecl *)(const char *)>(A3(0x580d70, 0, 0))(name); }
inline bool CTxdStore::LoadTxd(int index, const char *filename) { return AsiFn<bool (__cdecl *)(int, const char *)>(A3(0x580cd0, 0, 0))(index, filename); }
inline void CTxdStore::PopCurrentTxd() { return AsiFn<void (__cdecl *)()>(A3(0x580aa0, 0, 0))(); }
inline void CTxdStore::PushCurrentTxd() { return AsiFn<void (__cdecl *)()>(A3(0x580ac0, 0, 0))(); }
inline void CTxdStore::RemoveTxd(int index) { return AsiFn<void (__cdecl *)(int)>(A3(0x580b10, 0, 0))(index); }
inline void CTxdStore::SetCurrentTxd(int index) { return AsiFn<void (__cdecl *)(int)>(A3(0x580ad0, 0, 0))(index); }
inline COnscreenTimer &CUserDisplay::OnscnTimer = *(COnscreenTimer *)A3(0x9b6cf8, 0, 0);
inline CPager &CUserDisplay::Pager = *(CPager *)A3(0x978aa8, 0, 0);
inline int CVehicleModelInfo::GetMaximumNumberOfPassengersFromNumberOfDoors(int modelId) { return AsiFn<int (__cdecl *)(int)>(A3(0x578a70, 0, 0))(modelId); }
inline void CVehicleModelInfo::SetComponentsToUse(int8 a0, int8 a1) { return AsiFn<void (__cdecl *)(int8, int8)>(A3(0x42e150, 0, 0))(a0, a1); }
inline int CVisibilityPlugins::GetClumpAlpha(RpClump * a0) { return AsiFn<int (__cdecl *)(RpClump *)>(A3(0x5814f0, 0, 0))(a0); }
inline void CVisibilityPlugins::SetClumpAlpha(RpClump * a0, int a1) { return AsiFn<void (__cdecl *)(RpClump *, int)>(A3(0x581500, 0, 0))(a0, a1); }
inline int32 CWanted::NumOfHelisRequired() { return (this->*AsiFn<int32 (CWanted::*)()>(A3(0x4d1de0, 0, 0)))(); }
inline void CWanted::Reset() { return (this->*AsiFn<void (CWanted::*)()>(A3(0x4d2420, 0, 0)))(); }
inline void CWanted::SetMaximumWantedLevel(int level) { return AsiFn<void (__cdecl *)(int)>(A3(0x4d1e90, 0, 0))(level); }
inline void CWanted::Update() { return (this->*AsiFn<void (CWanted::*)()>(A3(0x4d2260, 0, 0)))(); }
inline CWaterCannon (&CWaterCannons::aCannons)[3] = *(CWaterCannon (*)[3])A3(0x97f34c, 0, 0);
inline void CWaterCannons::UpdateOne(unsigned int pCar, CVector *posn, CVector *moveSpeed) { return AsiFn<void (__cdecl *)(unsigned int, CVector *, CVector *)>(A3(0x57b160, 0, 0))(pCar, posn, moveSpeed); }
inline bool CWaterLevel::GetWaterLevel(float a0, float a1, float a2, float * a3, bool a4) { return AsiFn<bool (__cdecl *)(float, float, float, float *, bool)>(A3(0x5c2c80, 0, 0))(a0, a1, a2, a3, a4); }
inline bool CWaterLevel::GetWaterLevelNoWaves(float a0, float a1, float a2, float * a3) { return AsiFn<bool (__cdecl *)(float, float, float, float *)>(A3(0x5c2be0, 0, 0))(a0, a1, a2, a3); }
inline CWeaponInfo *CWeaponInfo::GetWeaponInfo(eWeaponType weaponType) { return AsiFn<CWeaponInfo *(__cdecl *)(eWeaponType)>(A3(0x5d5710, 0, 0))(weaponType); }
inline float &CWeather::CloudCoverage = *(float *)A3(0x974be8, 0, 0);
inline float &CWeather::Foggyness = *(float *)A3(0x94ddc0, 0, 0);
inline float &CWeather::InterpolationValue = *(float *)A3(0x9787d8, 0, 0);
inline bool &CWeather::LightningBurst = *(bool *)A3(0xa10b72, 0, 0);
inline uint32 &CWeather::LightningDuration = *(uint32 *)A3(0xa0cfe8, 0, 0);
inline bool &CWeather::LightningFlash = *(bool *)A3(0xa10b67, 0, 0);
inline int &CWeather::LightningFlashLastChange = *(int *)A3(0x975350, 0, 0);
inline int &CWeather::LightningStart = *(int *)A3(0x9b5f84, 0, 0);
inline short &CWeather::NewWeatherType = *(short *)A3(0xa10a2e, 0, 0);
inline short &CWeather::OldWeatherType = *(short *)A3(0xa10aaa, 0, 0);
inline float &CWeather::Rain = *(float *)A3(0x975340, 0, 0);
inline float &CWeather::WetRoads = *(float *)A3(0x9b6a9c, 0, 0);
inline int &CWeather::WhenToPlayLightningSound = *(int *)A3(0x9b5eac, 0, 0);
inline float &CWeather::Wind = *(float *)A3(0x97533c, 0, 0);
inline void CWeather::ForceWeatherNow(short weather) { return AsiFn<void (__cdecl *)(short)>(A3(0x57d550, 0, 0))(weather); }
inline unsigned char &CWorld::PlayerInFocus = *(unsigned char *)A3(0xa10afb, 0, 0);
inline CPlayerInfo (&CWorld::Players)[1] = *(CPlayerInfo (*)[1])A3(0x94ad28, 0, 0);
inline bool &CWorld::bIncludeDeadPeds = *(bool *)A3(0xa10b4a, 0, 0);
inline bool &CWorld::bProcessCutsceneOnly = *(bool *)A3(0xa10b48, 0, 0);
inline CPtrList (&CWorld::ms_bigBuildingsList)[3] = *(CPtrList (*)[3])A3(0x9785fc, 0, 0);
inline CEntity *&CWorld::pIgnoreEntity = *(CEntity **)A3(0x9b6e58, 0, 0);
inline void CWorld::Add(CEntity *entity) { return AsiFn<void (__cdecl *)(CEntity *)>(A3(0x4db3f0, 0, 0))(entity); }
inline void CWorld::ClearCarsFromArea(float x1, float y1, float z1, float x2, float y2, float z2) { return AsiFn<void (__cdecl *)(float, float, float, float, float, float)>(A3(0x4d3700, 0, 0))(x1, y1, z1, x2, y2, z2); }
inline void CWorld::ClearExcitingStuffFromArea(const CVector & a0, float a1, bool a2) { return AsiFn<void (__cdecl *)(const CVector &, float, bool)>(A3(0x4d38f0, 0, 0))(a0, a1, a2); }
inline float CWorld::FindGroundZFor3DCoord(float x, float y, float z, bool *outResult) { return AsiFn<float (__cdecl *)(float, float, float, bool *)>(A3(0x4d53a0, 0, 0))(x, y, z, outResult); }
inline float CWorld::FindGroundZForCoord(float x, float y) { return AsiFn<float (__cdecl *)(float, float)>(A3(0x4d5540, 0, 0))(x, y); }
inline void CWorld::FindObjectsOfTypeInRange(unsigned int modelId, const CVector &point, float radius, bool b2D, short *outCount, short maxCount, CEntity **outEntities, bool buildings, bool vehicles, bool peds, bool objects, bool dummies) { return AsiFn<void (__cdecl *)(unsigned int, const CVector &, float, bool, short *, short, CEntity **, bool, bool, bool, bool, bool)>(A3(0x4d6770, 0, 0))(modelId, point, radius, b2D, outCount, maxCount, outEntities, buildings, vehicles, peds, objects, dummies); }
inline void CWorld::FindObjectsOfTypeInRangeSectorList(unsigned int modelId, CPtrList &list, const CVector &point, float radius, bool b2D, short *outCount, short maxCount, CEntity **outEntities) { return AsiFn<void (__cdecl *)(unsigned int, CPtrList &, const CVector &, float, bool, short *, short, CEntity **)>(A3(0x4d66a0, 0, 0))(modelId, list, point, radius, b2D, outCount, maxCount, outEntities); }
inline bool CWorld::GetIsLineOfSightClear(const CVector & a0, const CVector & a1, bool a2, bool a3, bool a4, bool a5, bool a6, bool a7, bool a8) { return AsiFn<bool (__cdecl *)(const CVector &, const CVector &, bool, bool, bool, bool, bool, bool, bool)>(A3(0x4da560, 0, 0))(a0, a1, a2, a3, a4, a5, a6, a7, a8); }
inline bool CWorld::ProcessLineOfSight(const CVector & a0, const CVector & a1, CColPoint & a2, CEntity *& a3, bool a4, bool a5, bool a6, bool a7, bool a8, bool a9, bool a10, bool a11) { return AsiFn<bool (__cdecl *)(const CVector &, const CVector &, CColPoint &, CEntity *&, bool, bool, bool, bool, bool, bool, bool, bool)>(A3(0x4d92d0, 0, 0))(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11); }
inline bool CWorld::ProcessVerticalLine(const CVector &origin, float distance, CColPoint &outColPoint, CEntity *&outEntity, bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool doSeeThroughCheck, CStoredCollPoly *outCollPoly) { return AsiFn<bool (__cdecl *)(const CVector &, float, CColPoint &, CEntity *&, bool, bool, bool, bool, bool, bool, CStoredCollPoly *)>(A3(0x4d8b00, 0, 0))(origin, distance, outColPoint, outEntity, buildings, vehicles, peds, objects, dummies, doSeeThroughCheck, outCollPoly); }
inline void CWorld::Remove(CEntity *entity) { return AsiFn<void (__cdecl *)(CEntity *)>(A3(0x4db310, 0, 0))(entity); }
inline void CWorld::RemoveReferencesToDeletedObject(CEntity *entity) { return AsiFn<void (__cdecl *)(CEntity *)>(A3(0x4d5090, 0, 0))(entity); }
inline void CWorld::SetPedsChoking(float x, float y, float z, float radius, CEntity *gasCreator) { return AsiFn<void (__cdecl *)(float, float, float, float, CEntity *)>(A3(0x4d4d90, 0, 0))(x, y, z, radius, gasCreator); }
inline void CWorld::StopAllLawEnforcersInTheirTracks() { return AsiFn<void (__cdecl *)()>(A3(0x4d25b0, 0, 0))(); }
inline CEntity *CWorld::TestSphereAgainstWorld(CVector sphereCenter, float sphereRadius, CEntity *ignoreEntity, bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool doSeeThroughCheck) { return AsiFn<CEntity *(__cdecl *)(CVector, float, CEntity *, bool, bool, bool, bool, bool, bool)>(A3(0x4d3f40, 0, 0))(sphereCenter, sphereRadius, ignoreEntity, buildings, vehicles, peds, objects, dummies, doSeeThroughCheck); }
inline void CWorld::UseDetonator(CEntity *creator) { return AsiFn<void (__cdecl *)(CEntity *)>(A3(0x4d42f0, 0, 0))(creator); }
inline void C_PcSave::PopulateSlotInfo() { return (this->*AsiFn<void (C_PcSave::*)()>(A3(0x61d4a0, 0x61d480, 0x61d0e0)))(); }
inline char C_PcSave::SaveSlot(int slot) { return (this->*AsiFn<char (C_PcSave::*)(int)>(A3(0x61d8b0, 0x61d890, 0x61d4f0)))(slot); }
inline cAudioScriptObject::cAudioScriptObject() { (this->*AsiFn<void (cAudioScriptObject::*)()>(A3(0x5f94b0, 0x5f94d0, 0x5f9110)))(); }
inline void cDMAudio::ChangeMusicMode(uint8 a0) { return (this->*AsiFn<void (cDMAudio::*)(uint8)>(A3(0x5f98b0, 0, 0)))(a0); }
inline void cDMAudio::ClearMissionAudio(unsigned char slot) { return (this->*AsiFn<void (cDMAudio::*)(unsigned char)>(A3(0x5f9770, 0, 0)))(slot); }
inline int32 cDMAudio::CreateLoopingScriptObject(cAudioScriptObject * a0) { return (this->*AsiFn<int32 (cDMAudio::*)(cAudioScriptObject *)>(A3(0x5f9a80, 0, 0)))(a0); }
inline void cDMAudio::CreateOneShotScriptObject(cAudioScriptObject * a0) { return (this->*AsiFn<void (cDMAudio::*)(cAudioScriptObject *)>(A3(0x5f9a10, 0, 0)))(a0); }
inline void cDMAudio::DestroyLoopingScriptObject(int32 a0) { return (this->*AsiFn<void (cDMAudio::*)(int32)>(A3(0x5f9a60, 0, 0)))(a0); }
inline bool8 cDMAudio::IsAudioInitialised() { return (this->*AsiFn<bool8 (cDMAudio::*)()>(A3(0x5f9af0, 0, 0)))(); }
inline void cDMAudio::PlayFrontEndSound(unsigned short frontend, unsigned int volume) { return (this->*AsiFn<void (cDMAudio::*)(unsigned short, unsigned int)>(A3(0x5f9960, 0, 0)))(frontend, volume); }
inline void cDMAudio::PlayFrontEndTrack(uint32 a0, bool8 a1) { return (this->*AsiFn<void (cDMAudio::*)(uint32, bool8)>(A3(0x5f9910, 0, 0)))(a0, a1); }
inline void cDMAudio::PlayLoadedMissionAudio(unsigned char slot) { return (this->*AsiFn<void (cDMAudio::*)(unsigned char)>(A3(0x5f97b0, 0, 0)))(slot); }
inline void cDMAudio::PlayOneShot(int audioEntity, unsigned short shot, float volume) { return (this->*AsiFn<void (cDMAudio::*)(int, unsigned short, float)>(A3(0x5f9da0, 0, 0)))(audioEntity, shot, volume); }
inline void cDMAudio::PlayPreloadedCutSceneMusic() { return (this->*AsiFn<void (cDMAudio::*)()>(A3(0x5f9870, 0, 0)))(); }
inline void cDMAudio::PlayRadioAnnouncement(uint32 a0) { return (this->*AsiFn<void (cDMAudio::*)(uint32)>(A3(0x5f9940, 0, 0)))(a0); }
inline void cDMAudio::PlaySuspectLastSeen(float a0, float a1, float a2) { return (this->*AsiFn<void (cDMAudio::*)(float, float, float)>(A3(0x5f99e0, 0, 0)))(a0, a1, a2); }
inline void cDMAudio::PreloadMissionAudio(unsigned char slot, const char *missionAudio) { return (this->*AsiFn<void (cDMAudio::*)(unsigned char, const char *)>(A3(0x5f9820, 0, 0)))(slot, missionAudio); }
inline void cDMAudio::ReportCrime(eCrimeType a0, const CVector & a1) { return (this->*AsiFn<void (cDMAudio::*)(eCrimeType, const CVector &)>(A3(0x5f9ac0, 0, 0)))(a0, a1); }
inline void cDMAudio::SetEffectsFadeVol(unsigned char volume) { return (this->*AsiFn<void (cDMAudio::*)(unsigned char)>(A3(0x5f9cc0, 0, 0)))(volume); }
inline void cDMAudio::SetMissionAudioLocation(uint8 a0, float a1, float a2, float a3) { return (this->*AsiFn<void (cDMAudio::*)(uint8, float, float, float)>(A3(0x5f97d0, 0, 0)))(a0, a1, a2, a3); }
inline void cDMAudio::SetMusicFadeVol(unsigned char volume) { return (this->*AsiFn<void (cDMAudio::*)(unsigned char)>(A3(0x5f9c90, 0, 0)))(volume); }
inline void cDMAudio::SetPlayersMood(uint8 a0, uint32 a1) { return (this->*AsiFn<void (cDMAudio::*)(uint8, uint32)>(A3(0x5f9620, 0, 0)))(a0, a1); }
inline void cDMAudio::SetRadioChannel(uint32 a0, int32 a1) { return (this->*AsiFn<void (cDMAudio::*)(uint32, int32)>(A3(0x5f9700, 0, 0)))(a0, a1); }
inline void cDMAudio::ShutUpPlayerTalking(bool8 a0) { return (this->*AsiFn<void (cDMAudio::*)(bool8)>(A3(0x5f9600, 0, 0)))(a0); }
inline void cDMAudio::StopCutSceneMusic() { return (this->*AsiFn<void (cDMAudio::*)()>(A3(0x5f9850, 0, 0)))(); }

inline cAudioManager &AudioManager = *(cAudioManager *)A3(0x78d718, 0, 0);
inline cDMAudio &DMAudio = *(cDMAudio *)A3(0xa10b8a, 0, 0);
inline CMenuManager &FrontEndMenuManager = *(CMenuManager *)A3(0x869630, 0, 0);
inline int16 &MI_BIN = *(int16 *)A3(0x68e880, 0, 0);
inline int16 &MI_MONEY = *(int16 *)A3(0x68e8ac, 0, 0);
inline int16 &MI_PICKUP_ADRENALINE = *(int16 *)A3(0x68e924, 0, 0);
inline int16 &MI_PICKUP_BODYARMOUR = *(int16 *)A3(0x68e928, 0, 0);
inline int16 &MI_PICKUP_BRIBE = *(int16 *)A3(0x68e938, 0, 0);
inline int16 &MI_PICKUP_CLOTHES = *(int16 *)A3(0x68e954, 0, 0);
inline int16 &MI_PICKUP_HEALTH = *(int16 *)A3(0x68e930, 0, 0);
inline int16 &MI_PICKUP_PROPERTY_FORSALE = *(int16 *)A3(0x68e950, 0, 0);
inline int16 &MI_PICKUP_REVENUE = *(int16 *)A3(0x68e944, 0, 0);
inline int16 &MI_PLC_STINGER = *(int16 *)A3(0x68e9b0, 0, 0);
inline cMusicManager &MusicManager = *(cMusicManager *)A3(0x980038, 0, 0);
inline C_PcSave &PcSaveHelper = *(C_PcSave *)A3(0x9753c4, 0x9753cc, 0x9743cc);
inline RsGlobalType &RsGlobal = *(RsGlobalType *)A3(0x9b48d8, 0, 0);
inline GlobalScene &Scene = *(GlobalScene *)A3(0x8100b8, 0, 0);
inline int32 (&ScriptParams)[32] = *(int32 (*)[32])A3(0x7d7438, 0, 0);
inline CCamera &TheCamera = *(CCamera *)A3(0x7e4688, 0, 0);
inline CPathFind &ThePaths = *(CPathFind *)A3(0x9b6e5c, 0, 0);
inline CText &TheText = *(CText *)A3(0x94b220, 0, 0);
inline char (&ValidSaveName)[260] = *(char (*)[260])A3(0x978428, 0, 0);
inline CFireManager &gFireManager = *(CFireManager *)A3(0x97f8a0, 0, 0);
inline int &gGameState = *(int *)A3(0x9b5f08, 0, 0);
inline CParticleObject (&gPObjectArray)[70] = *(CParticleObject (*)[70])A3(0x705584, 0, 0);
inline CPhoneInfo &gPhoneInfo = *(CPhoneInfo *)A3(0x817cf0, 0, 0);
inline CProjectileInfo (&gaProjectileInfo)[32] = *(CProjectileInfo (*)[32])A3(0x7db888, 0, 0);
extern RpHAnimHierarchy *hier;
extern int32 idx;
extern RwMatrix *mats;
extern CVector pos;
extern int8 retval;
extern uint32 tmp;
inline CVector &vecHunterGunPos = *(CVector *)A3(0xa0fc80, 0, 0);
inline CVector &vecHunterRocketPos = *(CVector *)A3(0xa0dc84, 0, 0);
inline CVector &vecSeaSparrowGunPos = *(CVector *)A3(0x974b54, 0, 0);
inline int32 &gNumImages = *(int32 *)A3(0x6f76c8, 0, 0);
uint8 &AsiMessageFor(const void * a0);
inline void AsciiToUnicode(const char *str_ascii, wchar *str_unicode) { return AsiFn<void (__cdecl *)(const char *, wchar *)>(A3(0x552500, 0, 0))(str_ascii, str_unicode); }
inline void CamShakeNoPos(CCamera * a0, float a1) { return AsiFn<void (__cdecl *)(CCamera *, float)>(A3(0x470062, 0, 0))(a0, a1); }
inline bool CheckSlotDataValid(int slot) { return AsiFn<bool (__cdecl *)(int)>(A3(0x61a6c0, 0, 0))(slot); }
void CoopTracePedState(CPed * a0, int a1, void * a2);
void DestroyVehicleAndDriverAndPassengers(CVehicle * a0);
inline CVector FindPlayerCoors() { return AsiFn<CVector (__cdecl *)()>(A3(0x4bc240, 0, 0))(); }
inline float FindPlayerHeading() { return AsiFn<float (__cdecl *)()>(A3(0x4bbf70, 0, 0))(); }
inline CPlayerPed *FindPlayerPed() { return AsiFn<CPlayerPed *(__cdecl *)()>(A3(0x4bc120, 0, 0))(); }
inline CVector &FindPlayerSpeed() { return AsiFn<CVector &(__cdecl *)()>(A3(0x4bc210, 0, 0))(); }
inline CVehicle *FindPlayerTrain() { return AsiFn<CVehicle *(__cdecl *)()>(A3(0x4bc140, 0, 0))(); }
inline CVehicle *FindPlayerVehicle() { return AsiFn<CVehicle *(__cdecl *)()>(A3(0x4bc1e0, 0, 0))(); }
inline void FireOneInstantHitRound(CVector *vecStart, CVector *vecEnd, int nDamage) { return AsiFn<void (__cdecl *)(CVector *, CVector *, int)>(A3(0x5c9bb0, 0, 0))(vecStart, vecEnd, nDamage); }
inline RpHAnimHierarchy *GetAnimHierarchyFromSkinClump(RpClump * a0) { return AsiFn<RpHAnimHierarchy *(__cdecl *)(RpClump *)>(A3(0x57f250, 0, 0))(a0); }
inline RpAtomic *GetFirstAtomic(RpClump *clump) { return AsiFn<RpAtomic *(__cdecl *)(RpClump *)>(A3(0x57f980, 0, 0))(clump); }
inline CMatrix Invert(const CMatrix &in) { return AsiFn<CMatrix (__cdecl *)(const CMatrix &)>(A3(0x4de9c0, 0, 0))(in); }
bool IsClumpSkinned(RpClump * a0);
bool IsPlayerCheckCommand(int32 a0);
bool IsPlayerKindCommand(int32 a0);
inline void MakeValidSaveName(int32 a0) { return AsiFn<void (__cdecl *)(int32)>(A3(0x61a630, 0, 0))(a0); }
inline CAnimBlendAssociation *RpAnimBlendClumpGetAssociation(RpClump *clump, unsigned int animId) { return AsiFn<CAnimBlendAssociation *(__cdecl *)(RpClump *, unsigned int)>(A3(0x407780, 0, 0))(clump, animId); }
inline CAnimBlendAssociation *RpAnimBlendClumpGetFirstAssociation(RpClump *clump) { return AsiFn<CAnimBlendAssociation *(__cdecl *)(RpClump *)>(A3(0x402e20, 0, 0))(clump); }
void RpAnimBlendClumpRemoveAllAssociations(RpClump *clump);
inline CAnimBlendAssociation *RpAnimBlendGetNextAssociation(CAnimBlendAssociation *association) { return AsiFn<CAnimBlendAssociation *(__cdecl *)(CAnimBlendAssociation *)>(A3(0x4075d0, 0, 0))(association); }
inline RpClump *RpClumpForAllAtomics(RpClump *clump, RpAtomic *(*callback)(RpAtomic *, void *), void *pData) { return AsiFn<RpClump *(__cdecl *)(RpClump *, RpAtomic *(*)(RpAtomic *, void *), void *)>(A3(0x640d00, 0, 0))(clump, callback, pData); }
inline RwMatrix *RpHAnimHierarchyGetMatrixArray(RpHAnimHierarchy *hierarchy) { return AsiFn<RwMatrix *(__cdecl *)(RpHAnimHierarchy *)>(A3(0x646370, 0, 0))(hierarchy); }
inline RwInt32 RpHAnimIDGetIndex(RpHAnimHierarchy *hierarchy, RwInt32 ID) { return AsiFn<RwInt32 (__cdecl *)(RpHAnimHierarchy *, RwInt32)>(A3(0x646390, 0, 0))(hierarchy, ID); }
inline RtQuat *RtQuatRotate(RtQuat *quat, const RwV3d *axis, RwReal angle, RwOpCombineType combineOp) { return AsiFn<RtQuat *(__cdecl *)(RtQuat *, const RwV3d *, RwReal, RwOpCombineType)>(A3(0x65abd0, 0, 0))(quat, axis, angle, combineOp); }
inline RwMatrix *RwFrameGetLTM(RwFrame *frame) { return AsiFn<RwMatrix *(__cdecl *)(RwFrame *)>(A3(0x644d80, 0, 0))(frame); }
inline RwV3d *RwV3dTransformPoints(RwV3d *pointsOut, const RwV3d *pointsIn, RwInt32 numPoints, const RwMatrix *matrix) { return AsiFn<RwV3d *(__cdecl *)(RwV3d *, const RwV3d *, RwInt32, const RwMatrix *)>(A3(0x647160, 0, 0))(pointsOut, pointsIn, numPoints, matrix); }
void ScriptEnterCarAsDriver(CPed * a0, CVehicle * a1);
void ScriptEnterCarAsPassenger(CPed * a0, CVehicle * a1);
void *__builtin_return_address(unsigned int a0);
int _stricmp(const char * a0, const char * a1);
int _strnicmp(const char * a0, const char * a1, size_t a2);
uint32 ldb(uint32 a0, uint32 a1, uint32 a2);
int myrand();
inline void mysrand(unsigned int a0) { return AsiFn<void (__cdecl *)(unsigned int)>(A3(0x649a30, 0, 0))(a0); }
CVector operator*(const CMatrix &m, const CVector &v);
inline bool CdStreamAddImage(const char * a0) { return AsiFn<bool (__cdecl *)(const char *)>(A3(0x4081e0, 0, 0))(a0); }

#define m_coopLean Asi_m_coopLean()
#define m_nCoopFor Asi_m_nCoopFor()
#define m_coop Asi_m_coop()

#include "inline.h"
