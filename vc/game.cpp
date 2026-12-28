// game.cpp -- Vice City: which gta-vc.exe this is, its addresses and the hooks in its frame. Addresses are the 1.0 exe's
// (vc/addr/*.tsv, checked with `tools/asi-exe.py vc`).
#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include "game.h"
#include "patch.h"
#include "addr.h"

enum { EXE_UNKNOWN, EXE_10, EXE_11, EXE_STEAM };
// the .text section's bounds in the 1.0 exe
// the pools the crash log names (core.cpp): where the pool pointer is, a slot's size. Entry sizes:
// the largest class each pool holds (CPlayerPed, CAutomobile, CCutsceneObject; dummies are CDummy, 0x68)
static const GamePool pools[] = {
	// 0x97F2AC CPools::ms_pPedPool; 0xA0FDE4 CPools::ms_pVehiclePool; 0x94DBE0 CPools::ms_pObjectPool; 0x97F25C CPools::ms_pDummyPool
	{ "ped", 0x97f2ac, 0x6D8 }, { "vehicle", 0xa0fde4, 0x5DC }, { "object", 0x94dbe0, 0x1A0 }, { "dummy", 0x97f25c, 0x68 },
	// 0x97F240 CPools::ms_pBuildingPool; 0x978834 CPools::ms_pTreadablePool; 0xA0FD38 CPools::ms_pPtrNodePool; 0xA0D8BC
	// CPools::ms_pEntryInfoNodePool
	{ "building", 0x97f240, 0x64 }, { "treadable", 0x978834, 0x64 }, { "ptrnode", 0xa0fd38, 0xC }, { "entryinfo", 0xa0d8bc, 0x14 } };

const GameInfo gameInfo = { "GTA Vice City", (int*)ADDR_gGameState, (int*)ADDR_ForegroundApp, { 2, 4 }, ADDR_text_begin, ADDR_text_end,
	// the entry point of 1.0, 1.1 and Steam, as plugin-sdk's GetGameVersion reads them (image base 0x400000)
	{ ADDR_entry_point_10 - ADDR_image_base, ADDR_entry_point_11 - ADDR_image_base, ADDR_entry_point_steam - ADDR_image_base },
	pools, sizeof(pools) / sizeof(*pools),
	"GTAVC.WidescreenFix.asi" };

const float *
GamePlayerPos(void)
{
	void *ped = ((void *(__cdecl*)(void))FN_FindPlayerPed)();
	return ped ? (float*)((char*)ped + 0x34) : nullptr;	// CPlaceable: the matrix's position
}

static void (__cdecl *gameProcess)(void);
static void (__cdecl *updatePads)(void);
static void (__cdecl *worldProcess)(void);
static void (__cdecl *frontendIdle)(void);

// coopframe.cpp
void GameCoopBefore(void);
void GameCoopAfter(void);
void GameCameraMend(void);
void GameCoopHooks(void);
void GameFrameCapHook(void);
int GameMenuFrameCap(void);
// hooks.cpp
void GameCoreEngineHooks(void);
void GameStartupEngineHooks(void);
void GameReadWaitHooks(void);	// fixes.cpp
void GameVideoModeHooks(void);	// fixes.cpp
void GameOptionalEngineHooks(void);
void GameUiHooks(void);	// ui.cpp
void GameMouseSmoothHook(void);	// mouse.cpp
void GameNoSoundHook(void);	// hooks.cpp, test only

// test only (COOP_NOMOUSE): CPad::UpdateMouse skipped, the desktop's pointer never turns the camera
static void __fastcall NoMouse(void *) {}

static void __cdecl
UpdatePadsHook(void)
{
	updatePads();
	GameCoopBefore();
}
static void __cdecl
WorldProcessHook(void)
{
	worldProcess();
	GameCoopAfter();
}

void GameNameMenuFrame(void);	// ui.cpp: the CO-OP page's PLAYER NAME row while it is typed into
static void __cdecl
GameProcessHook(void)
{
	// the rest of the hooks, once every plugin's DllMain has run: where we hook what another mod hooked, ours wraps theirs
	static bool late;
	if(!late){
		late = true;
		GameOptionalEngineHooks();
	}
	gameProcess();
	GameCameraMend();
	// ui.cpp: the pad back for the menu, what Idle draws behind it
	{
		void GameMenuFrameEnd(void);
		GameMenuFrameEnd();
	}
	GameNameMenuFrame();
	CoreFrame();
}

// the main menu at cap frames a second: WinMain has no limiter there, so the wait is here (a spin, as WinMain's own for a game frame)
static LARGE_INTEGER menuFreq;
static LONGLONG menuDue;	// when the next frame may start, in counter ticks
static void
MenuFrameWait(int cap)
{
	if(!cap || (!menuFreq.QuadPart && !QueryPerformanceFrequency(&menuFreq))) return;
	LONGLONG step = menuFreq.QuadPart/cap;
	LARGE_INTEGER t;
	QueryPerformanceCounter(&t);
	if(menuDue - t.QuadPart > step) menuDue = t.QuadPart;	// the rate was raised in the menu
	while(t.QuadPart < menuDue){
		Sleep(0);
		QueryPerformanceCounter(&t);
	}
	menuDue = (t.QuadPart - menuDue > step ? t.QuadPart : menuDue) + step;	// a late frame does not make the next ones hurry
}

static void __cdecl
FrontendIdleHook(void)
{
	MenuFrameWait(GameMenuFrameCap());
	frontendIdle();
	CoreMenuFrame();
	{
		void GameSettingsMenuFrame(void);	// ui.cpp: the SETTINGS page's key capture
		GameSettingsMenuFrame();
		GameNameMenuFrame();
	}
}

void GameBeatHooks(void);	// coopframe.cpp

bool
GameHooks(int build)
{
	if(build != EXE_10){
		Log("[COOP] no hooks placed: only the 1.0 exe has an address table");
		return false;
	}
	patch::Begin("core", true);
	gameProcess = (void (__cdecl*)(void))patch::Call(SITE_Idle_GameProcess_call, GameProcessHook);
	frontendIdle = (void (__cdecl*)(void))patch::Call(SITE_EventHandler_FrontendIdle_call, FrontendIdleHook);
	GameFrameCapHook();
	updatePads = (void (__cdecl*)(void))patch::Call(SITE_CGame_Process_UpdatePads_call, UpdatePadsHook);
	worldProcess = (void (__cdecl*)(void))patch::Call(SITE_CGame_Process_WorldProcess_call, WorldProcessHook);
	GameCoopHooks();
	GameCoreEngineHooks();
	GameUiHooks();
	if(!patch::End()){
		Log("[COOP] co-op is off: another mod's patches are in the way of its core (the lines above name each site)");
		return false;
	}
	GameStartupEngineHooks();
	GameReadWaitHooks();
	GameVideoModeHooks();
	GameBeatHooks();
	// the sector lists' entry nodes (CEntryInfoNode, 0x14 bytes each): 3200 in the exe, of which a game alone already uses about 2980; every
	// mirrored ped and car takes more, and an empty pool returned nil that CPhysical::Add wrote through (crash at 0x4BB1A2 with many mirror peds). Twice as
	// many, set before CPools::Initialise (0x4C02A5) makes the pool
	patch::Begin("more sector list nodes");
	patch::Pointer(SITE_CPools_Initialise_entryInfoNodes_count, 3200, (const void *)6400);
	patch::End();
	GameNoSoundHook();
	GameMouseSmoothHook();
	// CPad::UpdatePads: call CPad::UpdateMouse
	if(TestEnv("COOP_NOMOUSE")){
		patch::Begin("test: no mouse");
		patch::Call(SITE_NoMouse_call, NoMouse);
		patch::End();
	}
	return true;
}
