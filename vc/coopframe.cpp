// coopframe.cpp -- Vice City: the shared co-op code's frame, called around the game's own (game.cpp's hook).
#include "engine.h"
#include "coop.h"
#include "../core/src/patch.h"
#include "../core/src/game.h"
#include "coop_plugins.h"	// PluginRole
#include "coop_rules.h"	// CoopMendNaNs
#include <string.h>
void CoopMultiProcess(void);	// EXPERIMENT, coop_multi.cpp: each guest in turn
void CoopMultiPostWorld(void);
void CoopMultiScriptsDone(void);

// CCoop::Init ran: the first start's call is here, a restart's after CStats::Init in CGame::Initialise or ReInitGameObjectVariables
static bool coopInited;
void
GameCoopBefore(void)
{
	if(!coopInited){
		coopInited = true;
		CCoop::Init();
		CCoop::ReadKeys();
		printf("[COOP] pools: %d peds, %d vehicles, %d objects\n",
			CPools::GetPedPool()->GetSize(), CPools::GetVehiclePool()->GetSize(), CPools::GetObjectPool()->GetSize());
	}
	// a co-op session runs on with its window in the background (core.cpp FocusKeep); what the player types meanwhile is for another
	// program, and a key held when the focus went would never be let go here
	CoreKeepRunning(PluginRole() != COOP_ROLE_NONE);
	if(CoreInBackground()){
		memset(&CPad::NewKeyState, 0, sizeof(CPad::NewKeyState));
		memset(&CPad::NewMouseControllerState, 0, sizeof(CPad::NewMouseControllerState));
		memset(&CPad::GetPad(0)->NewState, 0, sizeof(CPad::GetPad(0)->NewState));
	}
	CCoop::MissionPassedWatch();
	CoopMultiProcess();
	extern unsigned char guestWeather;
	guestWeather = CCoop::IsGuest();
}

// a game frame, the pause menu's too: WinMain's limiter reads the co-op framerate between frames, the frame itself (the menu's limiter row
// and what it saves) the player's own setting
static void (__cdecl *idle)(void *);
static void __cdecl
IdleHook(void *arg)
{
	CCoop::ApplyFrameCap(FrontEndMenuManager.m_PrefsFrameLimiter, false);
	idle(arg);
	CCoop::ApplyFrameCap(FrontEndMenuManager.m_PrefsFrameLimiter, true);
}

void
GameFrameCapHook(void)
{
	idle = (void (__cdecl*)(void *))patch::Call(SITE_EventHandler_Idle_call, IdleHook);
}

// before a main menu frame: the co-op framerate it runs at, 0 = uncapped
int
GameMenuFrameCap(void)
{
	CCoop::ApplyFrameCap(FrontEndMenuManager.m_PrefsFrameLimiter, false);	// back from a game: the menu has the player's own
	CCoop::FramerateLock();
	return CCoop::FrameCap();
}

void GameSyncFrame(void);	// sync.cpp
bool CoopDummyPoolFull(void);	// fixes.cpp
// After the game's frame, before it is drawn: the camera without NaN. It eases from its own last values, so a target that was no number
// for one frame stays in it for good; CStreaming::DeleteFarAwayRwObjects then counts sectors up from INT_MIN (the game stood still for 37 s)
// and CCoronas::Render's line of sight reads outside the sector array (the crash after).
static uint32 soundCamera[sizeof(CCamera)/sizeof(uint32)];
void
GameCameraMend(void)
{
	static uint32 saidAt;	// NowMs of the last log line
	static const bool off = TestEnv("COOP_NOPOSEHEAL") != nil;	// test switch: as before
	if(off) return;
	int mended = CoopMendNaNs((uint32*)&TheCamera, soundCamera, ARRAY_SIZE(soundCamera));
	uint32 now = NowMs();
	if(!mended || (saidAt && CoopElapsed(now, saidAt) < 1000)) return;
	saidAt = now;
	printf("[COOP] the camera had %d values that are no number: each back to its last sound one, at %.1f %.1f %.1f at wall %u\n", mended,
		TheCamera.GetPosition().x, TheCamera.GetPosition().y, TheCamera.GetPosition().z, (unsigned)now);
}

void
GameCoopAfter(void)
{
	GameSyncFrame();
	CoopMultiPostWorld();
}

// The calls of CGame::Process (1.0) guards: the guest runs no scripts, street life, traffic, helis, cranes or
// police set pieces of its own, a quiet test run no street life, and the host runs a second pass around a far guest.
typedef void (__cdecl *Fn)(void);
typedef void (__cdecl *FnB)(bool);
// Another mod's scripts (CLEO's .cs files) sit in the game's active list beside its own; the guest skips CTheScripts::Process, so it
// runs just those. VC's script array has no single operand to read (Init's loops are unrolled), so a mod's script is told by its
// code: the ip of a game script lies in CTheScripts::ScriptSpace (main + mission, 260,512 bytes), a mod's in the mod's own memory.
static void
GuestModScripts(void)
{
	int32 step = (int32)(CTimer::GetTimeStep() * 50.0f / 3.0f);
	for(uint8 *s = *(uint8 **)ADDR_CTheScripts_pActiveScripts, *next; s; s = next){	// CTheScripts::pActiveScripts; next at 0
		next = *(uint8 **)s;
		if(*(uint32 *)(s + 0x10) < 225512 + 35000) continue;	// m_nIp: a game script
		*(int32 *)(s + 0x70) += step;	// its two timers
		*(int32 *)(s + 0x74) += step;
		((void (__thiscall *)(void *))FN_CRunningScript_Process)(s);	// CRunningScript::Process
		if(next && !*(uint8 *)(next + 0x78)) break;	// m_bIsActive: the exe's loop stops there too
	}
}
static bool Street(void) { return !CCoop::IsGuest() && !CCoop::IsQuiet(); }
// the traffic of the pass around a guest outside while the host is inside (an interior's door set CCarCtrl::CarDensityMultiplier, 0x686FC8,
// to 0 for the host): the last outdoor density (CCarCtrl::OutdoorCarDensity, CCoop::PassOtherArea)
static float outdoorCars = 1.0f;
// data, used by CCarCtrl::GenerateOneRandomCar
static void
OutdoorCars(bool on)
{
	static float was;
	float &d = *(float *)ADDR_CCarCtrl_CarDensityMultiplier;
	if(on){
		was = d;
		if(CCoop::PassOtherArea()) d = outdoorCars;
	} else d = was;
}
// The exe's CSetPieces::Update (0x633F40) takes an eighth of the police set pieces a frame; one that makes its cop cars stamps the game
// time at +4 (0x633695). Each pass says which it made and for whom: the host's own, or the guest's while its stand-in is the player.
static const int SETPIECE_SIZE = 0x38;	// the exe's stride over ADDR_CSetPieces_aSetPieces
static const int SETPIECE_LAST_MADE = 4;	// uint32 game time its cars were last made
static const int MAX_SETPIECES = 0x60;	// CSetPieces::AddOne's limit
static void
SetPiecesPass(Fn orig, const char *forWhom)
{
	uint8 *piece = (uint8 *)ADDR_CSetPieces_aSetPieces;
	int n = Clamp(*(int32 *)ADDR_CSetPieces_NumSetPieces, 0, MAX_SETPIECES);
	uint32 made[MAX_SETPIECES];
	for(int i = 0; i < n; i++) made[i] = *(uint32 *)(piece + i*SETPIECE_SIZE + SETPIECE_LAST_MADE);
	orig();
	for(int i = 0; i < n; i++){
		if(*(uint32 *)(piece + i*SETPIECE_SIZE + SETPIECE_LAST_MADE) == made[i]) continue;
		CPlayerPed *p = FindPlayerPed();
		CVector at = FindPlayerCoors();
		printf("[COOP] police set piece %d (type %d) made for the %s at %.0f %.0f, wanted %d\n", i, piece[i*SETPIECE_SIZE], forWhom, at.x, at.y,
			p && p->m_pWanted ? p->m_pWanted->GetWantedLevel() : 0);
	}
}
// the host's pass, then the guest's with its stand-in as the player
static void
SetPiecesFrame(Fn orig)
{
	SetPiecesPass(orig, "player");
	if(!CCoop::SensorSwap(true)) return;
	SetPiecesPass(orig, "guest");
	CCoop::SensorSwap(false);
}
#define SITE(name, at, ...) static Fn name##Orig; static void __cdecl name(void) { Fn orig = name##Orig; __VA_ARGS__ }
#define SITES \
	X(Scripts, SITE_CGame_Process_Scripts_call, if(!CCoop::IsGuest()) orig(); else GuestModScripts(); CoopMultiScriptsDone(); CCoop::TextForScript(nil);) \
		/* call to CTheScripts::Process in CGame::Process */ \
	X(Helis, SITE_CGame_Process_Helis_call, if(!CCoop::IsGuest()) orig();) /* call to CHeli::UpdateHelis in CGame::Process */ \
	X(SetPieces, SITE_CGame_Process_SetPieces_call, if(!CCoop::IsGuest()) SetPiecesFrame(orig);) \
		/* a call in CGame::Process (the macro names it) */ \
	X(CarGens, SITE_CGame_Process_CarGens_call, if(Street() && !CCutsceneMgr::IsRunning()){ orig(); if(CCoop::PassBegin()){ \
		/* a call in CGame::Process (the macro names it) */ \
		uint8 &counter = *(uint8 *)ADDR_CTheCarGenerators_ProcessCounter, \
			&close = *(uint8 *)ADDR_CTheCarGenerators_GenerateEvenIfPlayerIsCloseCounter, c = counter, e = close; \
		/* ProcessCounter, GenerateEvenIfPlayerIsCloseCounter: the pass takes the same quarter as the host's call */ \
		counter = (c + 3) % 4; close = e ? e + 1 : 0; orig(); counter = c; close = e; CCoop::PassEnd(); } }) \
	X(Cranes, SITE_CGame_Process_Cranes_call, if(!CCoop::IsGuest()) orig();) /* call to CCranes::UpdateCranes in CGame::Process */ \
	X(RandomCars, SITE_CGame_Process_RandomCars_call, if(Street()){ if(*(float *)ADDR_CCarCtrl_CarDensityMultiplier > 0.0f) \
		outdoorCars = *(float *)ADDR_CCarCtrl_CarDensityMultiplier; orig(); \
		if(CCoop::PassBegin(true)){ OutdoorCars(true); orig(); OutdoorCars(false); CCoop::PassEnd(); } }) \
		/* call to CCarCtrl::GenerateRandomCars in CGame::Process; 0x686FC8: the car density CCarCtrl::GenerateOneRandomCar reads */ \
	X(RoadBlocks, SITE_CGame_Process_RoadBlocks_call, if(Street()){ orig(); if(CCoop::PassBegin(true)){ orig(); CCoop::PassEnd(); } }) \
		/* a call in CGame::Process (the macro names it) */ \
	X(RemoveDistantCars, SITE_CGame_Process_RemoveDistantCars_call, if(Street()) orig();)	// CGame::Process (0x4A4410)+0x24B
#define X SITE
SITES
#undef X
// CPopulation::Update(bool addPeds): two calls, one per branch of the frame-time test. The guest and a quiet run make the street
// objects around them real instead (ManageObjects); the host runs a second pass around a far guest with the same flag.
// The exe has no ManageObjects of its own: it is in line in ManagePopulation (0x53D690), which also removes peds (the guest's are
// the host's mirrors). This is its object half has it: street objects (lamp posts, bins) within 80 m of either player are
// real, so they collide and take the host's damage; farther ones go back to dummies where nothing stands. Temporary objects are the
// host's to remove.
static void
ManageObjects(void)
{
	int frame = CTimer::GetFrameCounter() & 31;
	const float *p = GamePlayerPos();
	if(!p) return;
	CVector me(p[0], p[1], p[2]);
	// 0x53D290 CPopulation::ConvertToDummyObject; 0x53D340 CPopulation::ConvertToRealObject
	auto toDummy = (void (__cdecl *)(CObject *))FN_CPopulation_ConvertToDummyObject;
	auto toReal = (void (__cdecl *)(CDummy *))FN_CPopulation_ConvertToRealObject;
	// CWorld::FindObjectsKindaColliding
	auto colliding = (void (__cdecl *)(const CVector &, float, bool, int16 *, int16, CEntity **, bool, bool, bool, bool,
		bool))FN_CWorld_FindObjectsKindaColliding;
	CObjectPool *objs = CPools::GetObjectPool();
	int n = objs->GetSize();
	for(int i = n * frame / 32; i < n * (frame + 1) / 32; i++){
		CObject *o = objs->GetSlot(i);
		if(!o || o->ObjectCreatedBy != 1) continue;	// GAME_OBJECT: a street object
		CVector at = o->m_objectMatrix.GetPosition();
		if((at - CCoop::NearestPlayer(at, me)).Magnitude() <= 80.0f
			|| (o->GetPosition() - CCoop::NearestPlayer(o->GetPosition(), me)).Magnitude() <= 80.0f)
			continue;
		int16 hits = 0;
		colliding(at, o->GetBoundRadius(), false, &hits, 2, nil, false, true, true, false, false);
		if(!hits && !CoopDummyPoolFull()) toDummy(o);	// the exe's ConvertToDummyObject takes a full pool's nil dummy
	}
	CDummyPool *dums = CPools::GetDummyPool();
	n = dums->GetSize();
	int8 area = *(int8 *)ADDR_CGame_currArea;	// CGame::currArea
	for(int i = n * frame / 32; i < n * (frame + 1) / 32; i++){
		CDummy *d = dums->GetSlot(i);
		// 13: AREA_EVERYWHERE
		if(d && (d->m_area == area || d->m_area == 13)
			&& (d->GetPosition() - CCoop::NearestPlayer(d->GetPosition(), me)).Magnitude() < 80.0f)
			toReal(d);
	}
}

static FnB popOrig[2];
// CPopulation::Update's ManagePopulation: removing is the normal pass's (co-op returns on PassPos), which knows both players; run in the
// pass around the guest (currArea and camera the guest's) it removed every ped of the host's interior
static void (__cdecl *managePop)(void);
static void __cdecl
ManagePop(void)
{
	CVector at;
	if(!CCoop::PassPos(&at)) managePop();
}
template<int I> static void __cdecl
Population(bool addPeds)
{
	if(!Street()){
		ManageObjects();
		return;
	}
	// an interior keeps the game's own cap linked (MaxNumberOfPedsInUseInterior, 24 at the default density): co-op's 40 put 22-28 people
	// round a player inside the police station or the mansion, where a single player meets 12-14 (vc_pop_in_*)
	popOrig[I](addPeds);
	if(CCoop::PassBegin()){
		popOrig[I](addPeds);
		CCoop::PassEnd();
	}
}

// the hang watch's heartbeat (asi/src/core.cpp): the two CTimer::Update calls of the main loop (Idle 0x4A5D87, FrontendIdle 0x4A5C6A);
// without it the watch never started (hang_report)
void CoreBeat(void);	// asi/src/game.h
static void (__cdecl *timerUpdate)(void);
static void __cdecl
TimerBeat(void)
{
	CoreBeat();
	timerUpdate();
}

// CCarGenerator::DoInternalProcessing makes its parked car when the player comes within 110 m of it (times the generation distance; from
// 90 m on, CCarGenerator::CheckIfWithinRangeOfAnyPlayers 0x5A6D00), in view or not: a generator the guest's pass reached stood its car a few
// metres ahead of the host. One the other player sees nearer than those 90 m waits (CCoop::SpawnInOtherView); the exe's own "even if the
// player is close" counter (a load, a mission's end) fills them all as it does alone.
// test only (COOP_POPLOG): a car generator near the player, or the guest in its pass, at each try
#define COOP_CARGEN_NEAR_M 90.0f	// the exe makes no parked car nearer its own player than this
#define COOP_CARGEN_VIEW_RADIUS_M 3.0f	// a parked car, for the view test of its spot
static const bool carGenLog = TestEnv("COOP_POPLOG") != nil;
static void (__fastcall *carGenOrig)(void *);
static void __fastcall CarGenHook(void *g)
{
	CVector at = *(CVector *)((uint8 *)g + 4);
	if(carGenLog){
		CVector pp;
		bool pass = CCoop::PassPos(&pp);
		int mi = *(int32 *)g;
		if(!pass) pp = FindPlayerCoors();
		if(mi >= 0 && (at - pp).Magnitude2D() < 120.0f)
			printf("[COOP] car generator at %.0f %.0f %.0f: model %d loaded %d, pass %d, area %d\n",
				at.x, at.y, at.z, mi, (int)CStreaming::HasModelLoaded(mi), (int)pass, CGame::currArea);
	}
	bool evenIfClose = *(uint8 *)ADDR_CTheCarGenerators_GenerateEvenIfPlayerIsCloseCounter != 0;
	if(!evenIfClose
	&& CCoop::SpawnInOtherView(at, COOP_CARGEN_VIEW_RADIUS_M, COOP_CARGEN_NEAR_M * TheCamera.GenerationDistMultiplier))
		return;
	carGenOrig(g);
}

// A new game or a loaded save calls CCoop::Init after CStats::Init does: without it the link would go on with the old
// game's avatar and mirror tables (UpdateProxy would read the freed avatar).
// ReInitGameObjectVariables (0x4A495D) is a load or a restart; CGame::Initialise (0x4A4ED3) the pause menu's New Game, whose first
// start's Init stays GameCoopBefore's
static Fn statsInit, statsInitFirst;
static void __cdecl
StatsInitThenCoop(void)
{
	statsInit();
	CCoop::Init();
}
static void __cdecl
StatsInitFirstThenCoop(void)
{
	statsInitFirst();
	if(coopInited) CCoop::Init();
}

void
GameCoopHooks(void)	// part of the core feature (game.cpp)
{
	statsInit = (Fn)patch::Call(0x4A495D, StatsInitThenCoop);	// call to CStats::Init in CGame::ReInitGameObjectVariables (0x4A4850)+0x10D
	statsInitFirst = (Fn)patch::Call(0x4A4ED3, StatsInitFirstThenCoop);	// call to CStats::Init in CGame::Initialise (0x4A4B10)+0x3C3
#define X(name, at, ...) name##Orig = (Fn)patch::Call(at, name);
	SITES
#undef X
	managePop = (void (__cdecl *)(void))patch::Call(0x53E600, ManagePop);	// CPopulation::Update: call ManagePopulation
	popOrig[0] = (FnB)patch::Call(0x4A456A, (void *)Population<0>);	// Update(true): a fast frame
	popOrig[1] = (FnB)patch::Call(0x4A4588, (void *)Population<1>);	// Update(false)
}

void
GameBeatHooks(void)	// own features, after the core's (game.cpp)
{
	// 0x4A5D87 call to CTimer::Update in Idle (0x4A5D80)+0x7; 0x4A5C6A call to CTimer::Update in FrontendIdle (0x4A5C60)+0xA
	patch::Begin("hang watch heartbeat");
	timerUpdate = (void (__cdecl *)(void))patch::Call(SITE_TimerBeat_call_4A5D87, TimerBeat);
	patch::Call(SITE_TimerBeat_call_4A5C6A, TimerBeat);
	patch::End();
	patch::Begin("car generators and the other player's view");
	carGenOrig = (void (__fastcall *)(void *))patch::Hook(FN_CCarGenerator_DoInternalProcessing, CarGenHook, 10);	// CCarGenerator::DoInternalProcessing
	patch::End();
}
