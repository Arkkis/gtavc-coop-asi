// ui.cpp -- Vice City 1.0: what a player sees and types without test switches: the co-op HUD lines, the user files folder, the clipboard.
// The keys need no hook: the exe's keyboard handler fills CPad::TempKeyState, UpdatePads copies it to NewKeyState.
#include "engine.h"
#include "coop.h"
#include "../core/src/patch.h"
#include "../core/src/game.h"
#include <windows.h>
#include <string.h>

typedef void (__cdecl *VoidFn)(void);
static VoidFn drawFonts;

// Render2dStuff (0x4A6190) ends ... CPad::PrintErrorMessage; CFont::DrawFonts (the call at 0x4A64F8): co-op draws CCoop::DrawHud between them.
static void __cdecl
DrawFontsHook(void)
{
	CCoop::DrawHud();
	drawFonts();
}

// coopvc.ini (the plugin's own name, .ini) beside the plugin: [keys] host, join, online (F1-F12, a letter or a digit) and paste (a letter or digit, with Ctrl);
// trainers and mod menus take F keys. No file, or a line missing or unreadable: the default
void GameReadKeys(void)
{
	char path[MAX_PATH];
	HMODULE self;
	if(!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)&GameReadKeys,
		&self)
		|| !GetModuleFileNameA(self, path, sizeof(path)))
		return;
	char *dot = strrchr(path, '.');
	if(!dot || dot + 5 > path + sizeof(path)) return;
	strcpy(dot, ".ini");
	static const char *names[4] = { "host", "join", "online", "paste" };
	for(int i = 0; i < 4; i++){
		char v[16];
		if(!GetPrivateProfileStringA("keys", names[i], "", v, sizeof(v), path)) continue;
		CharUpperA(v);
		int f = v[0] == 'F' && v[1] ? atoi(v + 1) : 0;
		if(i < 3 && f >= 1 && f <= 12) CCoop::keys[i] = f;
		else if(!v[1] && ((v[0] >= 'A' && v[0] <= 'Z') || (v[0] >= '0' && v[0] <= '9'))) CCoop::keys[i] = v[0];
		else
			printf("[COOP] %s=%s in the ini is no key (F1-F12, a letter or a digit%s): the default stays\n",
				names[i], v, i == 3 ? "; paste takes no F key" : "");
	}
	printf("[COOP] keys: host %s, join %s, online %s, paste Ctrl+%s\n",
		CCoop::KeyName(0), CCoop::KeyName(1), CCoop::KeyName(2), CCoop::KeyName(3));
}

// the HUD's scale beside the widescreen fix (core/src/coreui.cpp), at the screen's size
float AsiHudScaleX(void) { return CoreHudScaleX(RsGlobal.width, RsGlobal.height); }
float AsiHudScaleY(void) { return CoreHudScaleY(RsGlobal.width, RsGlobal.height); }

// ---- no replay while linked: F1 played this game's recording over the other player's world. CReplay::Update (0x624EC0, called
// from CGame::Process+0x1B3) records a frame in mode 0 and takes F1 (TriggerPlayback 0x6209E0), F2, F3; while linked it logs the
// ignored key and does not run: no recording either (co-op's frames outgrew III's record buffers, the same engine)
static VoidFn replayUpdate;
static void __cdecl
ReplayUpdateHook(void)
{
	// a replay already playing when the link came up runs to its end: skipped, it never ended and the game stayed in it
	if(CCoop::IsLinked() && *(uint8 *)ADDR_CReplay_Mode == 0){
		if(CPad::GetPad(0)->GetFJustDown(0)) printf("[COOP] replay key ignored: linked\n");
		return;
	}
	replayUpdate();
}

void
GameUiHooks(void)	// part of the core feature (game.cpp): the co-op HUD lines, the only way to see hosting and joining
{
	drawFonts = (VoidFn)patch::Call(0x4A64F8, DrawFontsHook);	// call to CFont::DrawFonts in Render2dStuff (0x4A6190)+0x368
	replayUpdate = (VoidFn)patch::Hook(0x624EC0, ReplayUpdateHook, 7);	// CReplay::Update: cmp byte [0xA10B63], 0 (7 bytes)
}

// menu > New Game: VC has no function of its own for it (CMenuManager::DoSettingsBeforeStartingAGame is in line in three menu
// handlers, e.g. at 0x49732D); this is that block: audio entities gone, front end shut down with a restart, fades and favourite radio
// cleared, the menu switched off, the audio timers reset.
// CCoop::MenuStart: menuPending, then DoSettingsBeforeStartingAGame (own.cpp: menu > New Game)
void
GameMenuCoopStart(int mode)
{
	CCoop::MenuStart(mode);
}

// ---- the CO-OP page of the menu. The main menu and the pause menu get a
// CO-OP row before Quit, leading to the exe's unused save page 22: HOST, HOST ONLINE, JOIN, DISCONNECT, REPORT BUG, PLAYER, CO-OP: ON/OFF,
// FRAME RATE, BACK.
// The rows lead back to the page itself, and CMenuManager::SwitchToNewScreen (0x4983EF, every row's page change) takes them there:
// from the main menu a co-op new game (CCoop::MenuStart 1, 2, 3), from the pause menu the running game's F9, F11, F10 (CCoop::MenuKey)
// and the menu closes. The page's way back is the row it was opened from (main or pause menu). A menu table another mod changed is left alone (logged).
#pragma pack(push, 1)
struct MenuRow { int16 action; char name[8]; int8 slot, target; uint16 x, y; uint8 align, pad; };
struct MenuPage { char name[8]; int8 prev, parent; MenuRow row[12]; };
#pragma pack(pop)
static_assert(sizeof(MenuPage) == 0xE2, "aScreens page");
static MenuPage *const menuPages = (MenuPage *)ADDR_aScreens;	// aScreens
static const int pageCoop = 22, pageMain = 29, pagePause = 32, pageQuit = 28, pageNone = 33, actChange = 4, actBack = 34;
typedef void (__thiscall *SwitchFn)(void *, int8);
static SwitchFn switchScreen;

static bool
InsertMenuRow(MenuPage &p, int at, const MenuRow &r)
{
	if(p.row[11].action || p.row[11].name[0]) return false;
	memmove(&p.row[at + 1], &p.row[at], (11 - at) * sizeof(MenuRow));
	p.row[at] = r;
	// the draw writes each row's place into the table the first time (0,0: under the row above); the menu was drawn once already
	for(int i = 1; i < 12; i++) p.row[i].x = p.row[i].y = 0;
	return true;
}

static void __fastcall
SwitchScreenHook(void *menu, int, int8 to)
{
	int32 screen = MenuCurrScreen(menu), option = MenuCurrOption(menu);
	if(to == pageCoop && screen == pageCoop && option == 3){	// DISCONNECT
		bool mainMenu = MenuGameNotLoaded(menu);
		Log("[COOP] menu: CO-OP > DISCONNECT from the %s menu", mainMenu ? "main" : "pause");
		CCoop::Disconnect();
		if(!mainMenu) MenuShutDownFrontEndRequested(menu) = true;
		return;
	}
	if(to == pageCoop && screen == pageCoop && option == 5){	// PLAYER: the next skin, the menu stays
		CCoop::SkinMenuNext();
		return;
	}
	if(to == pageCoop && screen == pageCoop && option == 4){	// REPORT BUG: from the pause menu the note box once the menu has closed
		bool mainMenu = MenuGameNotLoaded(menu);
		Log("[COOP] menu: CO-OP > REPORT BUG from the %s menu", mainMenu ? "main" : "pause");
		CCoop::ReportBug(!mainMenu);
		if(!mainMenu) MenuShutDownFrontEndRequested(menu) = true;
		return;
	}
	if(to == pageCoop && screen == pageCoop && option == 6){	// CO-OP: ON/OFF, the menu stays open (the row's text follows)
		Log("[COOP] menu: CO-OP > CO-OP %s", CCoop::off ? "ON" : "OFF");
		CCoop::SetOff(!CCoop::off);
		return;
	}
	if(to == pageCoop && screen == pageCoop && option == 7){	// FRAME RATE: 30 <-> 60, the menu stays open (the row's text follows)
		CCoop::FpsMenuNext();
		return;
	}
	if(to == pageCoop && screen == pageCoop && option >= 0 && option < 3){
		bool mainMenu = MenuGameNotLoaded(menu);
		Log("[COOP] menu: CO-OP > %s from the %s menu",
			option == 0 ? "HOST" : option == 1 ? "HOST ONLINE" : "JOIN", mainMenu ? "main" : "pause");
		if(mainMenu) GameMenuCoopStart(option + 1);
		else{
			CCoop::MenuKey(option == 0 ? 8 : option == 1 ? 10 : 9);
			MenuShutDownFrontEndRequested(menu) = true;	// back to the game
		}
		return;
	}
	if(to == pageCoop) menuPages[pageCoop].parent = (int8)option;	// back to the row it was opened from
	switchScreen(menu, to);
}

// test only (COOP_MENUSTART, game.cpp): step 0 opens the page through the exe's SwitchToNewScreen and goes to the row, step 1 picks it the
// way the row's action does; false: no page
bool
GameMenuPageTest(int mode, int step)
{
	if(!switchScreen) return false;
	void *menu = (void *)ADDR_FrontEndMenuManager;	// FrontEndMenuManager
	SwitchFn sw = (SwitchFn)patch::Redirect(0x4983EF);	// CMenuManager::SwitchToNewScreen (sdk CMenuManager.cpp:32)
	if(step == 0){
		sw(menu, pageCoop);
		MenuCurrOption(menu) = mode - 1;
		Log("[COOP] test: the CO-OP page opened on row %d", mode - 1);
	}
	else sw(menu, pageCoop);
	return true;
}

// game.cpp, the first front-end frame (the main menu is up before the other hooks go in), else hooks.cpp GameOptionalEngineHooks
void
GameMenuPageHooks(void)
{
	static bool tried;
	if(tried) return;
	tried = true;
	MenuPage *p = menuPages;
	if(strcmp(p[pageCoop].name, "FET_SG") || strcmp(p[pageCoop].row[0].name, "FED_LWR") || strcmp(p[pageMain].row[2].name, "FEP_QUI")
		|| strcmp(p[pagePause].row[6].name, "FEP_QUI")){
		Log("[COOP] patch: the CO-OP menu page OFF: the menu table is not the original's (another mod changed it)");
		return;
	}
	// script.cpp: the page's row texts
	void GameTextHooks(void);
	GameTextHooks();
	patch::Begin("the CO-OP menu page");
	switchScreen = (SwitchFn)patch::Hook(0x4983EF, SwitchScreenHook, 8);	// CMenuManager::SwitchToNewScreen (sdk CMenuManager.cpp:32)
	if(patch::End()){
		MenuPage &c = p[pageCoop];
		memset(&c, 0, sizeof(c));
		// back to NONE: the main or pause menu
		strcpy(c.name, "CO_MENU");
		c.prev = pageNone;
		c.parent = 2;
		const char *rows[] = { "CO_HOST", "CO_ONLN", "CO_JOIN", "CO_DISC", "CO_BUG", "CO_SKIN", "CO_ONOF", "CO_FPS", "FEDS_TB" };
		const int back = ARRAY_SIZE(rows) - 1;
		for(int i = 0; i < (int)ARRAY_SIZE(rows); i++){
			c.row[i].action = i < back ? actChange : actBack;
			strcpy(c.row[i].name, rows[i]);
			c.row[i].target = i < back ? pageCoop : 0;
			c.row[i].align = 3;
		}
		c.row[0].x = 320;
		c.row[0].y = 155;
		MenuRow r = { (int16)actChange, "CO_MENU", 0, (int8)pageCoop, 0, 0, 3, 0 };
		InsertMenuRow(p[pageMain], 2, r);
		InsertMenuRow(p[pagePause], 6, r);
		p[pageQuit].parent = 7;	// the pause menu's Quit moved down a row (the main menu's rows back are the exe's own: 0, 1, 2)
		Log("[COOP] menu: CO-OP page in (main menu row 2, pause menu row 6)");
	}
}

void
GameMenuNewGame(void)
{
	void *dma = (void *)0xA10B8A, *menu = (void *)ADDR_FrontEndMenuManager;	// 0xA10B8A DMAudio; 0x869630 FrontEndMenuManager
	((void (__thiscall *)(void *))FN_cDMAudio_DestroyAllGameCreatedEntities)(dma);	// DMAudio.DestroyAllGameCreatedEntities
	((void (__thiscall *)(void *))FN_cDMAudio_Service)(dma);	// DMAudio.Service
	// m_bShutDownFrontEndRequested, m_bWantToRestart
	MenuShutDownFrontEndRequested(menu) = true;
	AsiAt<bool>(menu, 0x39) = true;
	((void (__thiscall *)(void *, uint8))FN_cDMAudio_SetEffectsFadeVol)(dma, 0);	// SetEffectsFadeVol
	((void (__thiscall *)(void *, uint8))FN_cDMAudio_SetMusicFadeVol)(dma, 0);	// SetMusicFadeVol
	for(int i = 0; i < 10; i++) ((float *)0x862460)[i] = 0;	// CStats::FavoriteRadioStationList
	((void (__thiscall *)(void *))FN_CMenuManager_SwitchMenuOnAndOff)(menu);	// SwitchMenuOnAndOff
	((void (__thiscall *)(void *, uint32))FN_cDMAudio_ResetTimers)(dma, *(uint32 *)ADDR_CTimer_m_snTimeInMilliseconds);
}

// The pause menu while linked (do the same): the world goes on behind it, because the other player is
// still in it (a paused host stopped its world step and every mirror list: the guest's cars and peds expired), the keys and mouse that
// work the menu do not move the player (hidden from the world step after the menu's own Process, put back when CGame::Process ends: the
// next frame's "just pressed" needs them), and the world is drawn under a dimmed menu so both players see that the game runs on.
static unsigned char menuHidesWorld = 1;	// Idle's "menu active: draw no world" reads this byte instead of m_bMenuActive
static bool menuOverWorld;	// the menu is drawn over the running world: its background dimmed
static bool padHidden;
static unsigned char padNew[0x2A], padOld[0x2A];	// CControllerState (VC: 0x2A bytes), CPad::NewState at 0, OldState at 0x2A
static float mouseXY[2];
static const uintptr_t A_MOUSESTATE = 0x94D788;	// CPad::NewMouseControllerState: buttons, then x and y at +8
static bool MenuActive(void) { return MenuActiveFlag((void *)ADDR_FrontEndMenuManager); }

static void (__cdecl *timerUserPause)(void);
// menu switched on: CTimer::StartUserPause, not while linked
static void __cdecl
UserPauseHook(void)
{
	if(!CCoop::IsLinked()) timerUserPause();
}

// COOP_AUDIT, linked: what the world step is about to read of the player's input (after a host's load neither player moved, the
// controls enabled and a test's pad writes obeyed: the keys' way in is logged), each 5 s and at once (1/s) when keys are down and the
// pad says nothing
extern bool coopAudit;
static uint32 inputAuditLast, inputAuditLastStill;

static void
InputAudit(void)
{
	if(!coopAudit || !CCoop::IsLinked()) return;
	CPad *pad = CPad::GetPad(0);
	int down = 0, first = -1;
	for(int k = 0; k < 256; k++) if(CPad::NewKeyState.VK_KEYS[k]){
		down++;
		if(first < 0) first = k;
	}
	bool still = down && !pad->NewState.LeftStickX && !pad->NewState.LeftStickY;
	uint32 now = GetTickCount();
	if(!((int32)(now - inputAuditLast) > 5000 || (still && (int32)(now - inputAuditLastStill) > 1000))) return;
	inputAuditLast = now;
	if(still) inputAuditLastStill = now;
	Log("[COOP] input: keys down %d (first %d), stick %d %d, mouse x %.0f, key stick %d %d, replay flag %d, pad one to two %d, controls mask %d, mode %d, menu %d, foreground %d",
		down, first, pad->NewState.LeftStickX, pad->NewState.LeftStickY, CPad::NewMouseControllerState.x,
		AsiAt<int16>(pad, 0x6C), AsiAt<int16>(pad, 0x6E), *(uint8 *)0xA10AF3, *(uint8 *)0xA10AE4,
		pad->DisablePlayerControls, pad->Mode, (int)MenuActive(), (int)(GetForegroundWindow() != nil));
	char keys[200] = "";
	for(int a = 0; a < 12; a++) snprintf(keys + strlen(keys), sizeof(keys) - strlen(keys), " %d/%d", *(int *)(0x9B491C + 0xFF8 + a * 32),
		*(int *)(0x9B491C + 0xFF8 + a * 32 + 8));
	Log("[COOP] input: keys of the first actions%s", keys);
	char txt[513];
	for(int i = 0; i < 512; i++){
		char c = ((char *)0x9B5800)[i];
		txt[i] = c >= 32 && c < 127 ? c : '_';
	}
	txt[512] = 0;
	Log("[COOP] input: at 0x9B5800 %s", txt);
}

static void (__fastcall *menuProcess)(void *);
static void __fastcall
MenuProcessHook(void *menu)	// CGame::Process: FrontEndMenuManager.Process, then the world's step
{
	menuProcess(menu);
	InputAudit();
	padHidden = MenuActive() && CCoop::IsLinked();
	if(!padHidden) return;
	char *pad = (char *)CPad::GetPad(0);
	float *mouse = (float *)(A_MOUSESTATE + 8);
	memcpy(padNew, pad, 0x2A);
	memcpy(padOld, pad + 0x2A, 0x2A);
	mouseXY[0] = mouse[0];
	mouseXY[1] = mouse[1];
	memset(pad, 0, 0x2A);
	memset(pad + 0x2A, 0, 0x2A);
	mouse[0] = mouse[1] = 0.0f;
}

void
GameMenuFrameEnd(void)	// game.cpp, after CGame::Process: the pad back for the menu, and what Idle draws
{
	if(padHidden){
		char *pad = (char *)CPad::GetPad(0);
		float *mouse = (float *)(A_MOUSESTATE + 8);
		memcpy(pad, padNew, 0x2A);
		memcpy(pad + 0x2A, padOld, 0x2A);
		mouse[0] = mouseXY[0];
		mouse[1] = mouseXY[1];
		padHidden = false;
	}
	bool active = MenuActive();
	menuOverWorld = active && CCoop::IsLinked();
	menuHidesWorld = active && !menuOverWorld;
}

static CRGBA
Dim(const CRGBA &c, int a)
{
	CRGBA k = c;
	if(menuOverWorld) k.a = (uint8)(c.a * a / 255);
	return k;
}
static void (__cdecl *bgRect)(const CRect &, const CRGBA &);
// the black under everything
static void __cdecl
BgRectHook(const CRect &r, const CRGBA &c)
{
	bgRect(r, Dim(c, 80));
}
static void (__cdecl *bgPoly)(float, float, float, float, float, float, float, float, const CRGBA &);
// the black around the sliding picture
static void __cdecl
BgPolyHook(float a, float b, float c, float d, float e, float f, float g, float h, const CRGBA &col)
{
	bgPoly(a, b, c, d, e, f, g, h, Dim(col, 80));
}
static void (__fastcall *bgSprite)(void *, void *, const CRect &, const CRGBA &);
// the menu's picture
static void __fastcall
BgSpriteHook(void *s, void *, const CRect &r, const CRGBA &c)
{
	bgSprite(s, nil, r, Dim(c, 40));
}

void
GameMenuHooks(void)	// hooks.cpp GameOptionalEngineHooks
{
	patch::Begin("the world goes on behind the menu while linked");
	// the menu switched on: PcSaveHelper.PopulateSlotInfo, then StartUserPause
	timerUserPause = (void (__cdecl *)(void))patch::Call(0x4A3DF7, UserPauseHook);
	menuProcess = (void (__fastcall *)(void *))patch::Call(0x4A4433, MenuProcessHook);	// CGame::Process: FrontEndMenuManager.Process
	patch::Pointer(0x4A5E22, 0x869668, &menuHidesWorld);	// Idle: cmp byte [m_bMenuActive], 0 before the world's render
	patch::End();
	patch::Begin("the menu dimmed over the running world");
	bgRect = (void (__cdecl *)(const CRect &, const CRGBA &))patch::Call(0x4A21E0, BgRectHook);	// CMenuManager::DrawBackground
	// 0x4A2831 call to CSprite2d::Draw2DPolygon in 0x4A212D+0x704 (an unnamed function); 0x4A292B call to CSprite2d::Draw2DPolygon in
	// 0x4A212D+0x7FE (an unnamed function); 0x4A2A34 call to CSprite2d::Draw2DPolygon in 0x4A212D+0x907 (an unnamed function); 0x4A2DB9
	// call to CSprite2d::Draw2DPolygon in 0x4A212D+0xC8C (an unnamed function); 0x4A2EB3 call to CSprite2d::Draw2DPolygon in 0x4A212D+0xD86
	// (an unnamed function); 0x4A2FC2 call to CSprite2d::Draw2DPolygon in 0x4A212D+0xE95 (an unnamed function); 0x4A30D1 call to
	// CSprite2d::Draw2DPolygon in 0x4A212D+0xFA4 (an unnamed function)
	for(uintptr_t at : SITES_CSprite2d_Draw2DPolygon_calls)
		bgPoly = (void (__cdecl *)(float, float, float, float, float, float, float, float, const CRGBA &))patch::Call(at, BgPolyHook);
	// 0x4A272A call to 0x578710 in 0x4A212D+0x5FD (an unnamed function); 0x4A2CB2 call to 0x578710 in 0x4A212D+0xB85 (an unnamed function)
	for(uintptr_t at : SITES_CSprite2d_Draw_calls)
		bgSprite = (void (__fastcall *)(void *, void *, const CRect &, const CRGBA &))patch::Call(at, BgSpriteHook);
	patch::End();
}
