// ui.cpp -- Vice City 1.0: what a player sees and types without test switches: the co-op HUD lines, the user files folder, the clipboard.
// The keys need no hook: the exe's keyboard handler fills CPad::TempKeyState, UpdatePads copies it to NewKeyState.
#include "engine.h"
#include "coop.h"
#include "../core/src/patch.h"
#include "../core/src/game.h"
#include "../core/shared/coop_transport.h"	// the net mtu's limits
#include "../core/shared/coop_update.h"	// CoopVersionIsPre: the update channel's default
#include <windows.h>
#include <string.h>
#include <stdio.h>

// mouse.cpp
int MouseSmoothingMs(void);
void MouseSmoothingSet(int ms);
// below: the SETTINGS page the CO-OP page's SETTINGS row opens
void GameSettingsMenuLoad(void);
void GameSettingsMenuNext(int option);
const char *GameSettingsMenuText(const char *key);
void GameSettingsMenuFrame(void);

typedef void (__cdecl *VoidFn)(void);
static VoidFn drawFonts;

// Render2dStuff (0x4A6190) ends ... CPad::PrintErrorMessage; CFont::DrawFonts (the call at 0x4A64F8): co-op draws CCoop::DrawHud between them.
static void __cdecl
DrawFontsHook(void)
{
	CCoop::DrawHud();
	drawFonts();
}

// this DLL's settings file, coopvc.ini beside it (the plugin's own sections and what the core reads)
static bool
GameIniPath(char *path, int size)
{
	HMODULE self;
	if(!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)GameIniPath, &self)
		|| !GetModuleFileNameA(self, path, size))
		return false;
	char *dot = strrchr(path, '.');
	if(!dot || dot + 5 > path + size) return false;
	memcpy(dot, ".ini", 5);
	return true;
}

// coopvc.ini [keys]: host, join, online (F1-F12, a letter or a digit) chat (the same, or empty), paste (one, with Ctrl); trainers and mod
// menus take F keys. No file, or a line missing or unreadable: the default. The menu's SETTINGS page changes them in play (below)
static const char *keyIniNames[5] = { "host", "join", "online", "paste", "chat" };	// the ini's [keys] names, CCoop::keys' order
void GameReadKeys(void)
{
	char path[MAX_PATH];
	if(!GameIniPath(path, sizeof(path))) return;
	for(int i = 0; i < 5; i++){
		char v[16];
		GetPrivateProfileStringA("keys", keyIniNames[i], "?", v, sizeof(v), path);
		if(!v[0] && i == 4) CCoop::keys[i] = 0;	// chat= with nothing after it: no chat here
		if(!v[0] || !strcmp(v, "?")) continue;
		CharUpperA(v);
		int f = v[0] == 'F' && v[1] ? atoi(v + 1) : 0;
		if(i != 3 && f >= 1 && f <= 12) CCoop::keys[i] = f;
		else if(!v[1] && ((v[0] >= 'A' && v[0] <= 'Z') || (v[0] >= '0' && v[0] <= '9'))) CCoop::keys[i] = v[0];
		else
			printf("[COOP] %s=%s in the ini is no key (F1-F12, a letter or a digit%s): the default stays\n",
				keyIniNames[i], v, i == 3 ? "; paste takes no F key" : "");
	}
	printf("[COOP] keys: host %s, join %s, online %s, paste Ctrl+%s, chat %s\n",
		CCoop::KeyName(0), CCoop::KeyName(1), CCoop::KeyName(2), CCoop::KeyName(3), CCoop::KeyName(4));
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
// FRAME RATE, PLAYER TAG, PLAYER NAME, SETTINGS, BACK.
// The rows lead back to the page itself, and CMenuManager::SwitchToNewScreen (0x4983EF, every row's page change) takes them there:
// from the main menu a co-op new game (CCoop::MenuStart 1, 2, 3), from the pause menu the running game's F9, F11, F10 (CCoop::MenuKey)
// and the menu closes. The page's way back is the row it was opened from (main or pause menu). A menu table another mod changed is left alone (logged).
#pragma pack(push, 1)
struct MenuRow { int16 action; char name[8]; int8 slot, target; uint16 x, y; uint8 align, pad; };
struct MenuPage { char name[8]; int8 prev, parent; MenuRow row[12]; };
#pragma pack(pop)
static_assert(sizeof(MenuPage) == 0xE2, "aScreens page");
static MenuPage *const menuPages = (MenuPage *)ADDR_aScreens;	// aScreens
static const int pageCoop = 22, pageSets = 25, pageMain = 29, pagePause = 32, pageQuit = 28, pageNone = 33, actChange = 4, actBack = 34;
typedef void (__thiscall *SwitchFn)(void *, int8);
static SwitchFn switchScreen;

// ---- HOST and HOST ONLINE from the main menu: the exe's load page 8 with NEW GAME after its slots, for this visit only. A slot goes on
// through the exe's own confirm (10) and loading (12) pages; the loaded game's first frame hosts it (GameMenuFrameEnd).
static const int pageLoad = 8, pageDelete = 9, pageLoadConfirm = 10, pageLoading = 12, pageSave = 15, saveSlots = 8, rowNewGame = saveSlots;
static int hostChoice;	// 1 HOST, 2 HOST ONLINE: the load page is the host's choice; 0 it is the game's own
static MenuPage loadPageKept;	// the game's own load page while hostChoice is set

// 1 or 2: the choice still open, taken. In a game's first frame that means a save was loaded from the page to host with
int
GameMenuHostLoads(void)
{
	int mode = hostChoice;
	if(mode) menuPages[pageLoad] = loadPageKept;
	hostChoice = 0;
	return mode;
}

// a save's completion percentage by the game's own sum, -1: the file is not laid out as the game's. The file is size-led blocks, the
// stats the 20th: its size, the stats' size, then CStats::SaveStats' fields (0x4CA9F7: progress made at 0x78, the total at 0x7C)
static int
SavePercentage(int slot)
{
	MakeValidSaveName(slot);
	FILE *f = fopen(ValidSaveName, "rb");
	if(!f) return -1;
	const uint32 statsBlock = 19, madeAt = 0x78;
	uint32 size = 0, head[2] = { 0, 0 };
	float progress[2] = { 0.0f, 0.0f };
	bool ok = true;
	for(uint32 i = 0; i < statsBlock && ok; i++)
		ok = fread(&size, sizeof(size), 1, f) == 1 && size < 0x40000 && fseek(f, size, SEEK_CUR) == 0;
	ok = ok && fread(head, sizeof(head), 1, f) == 1 && head[1] <= head[0] && head[1] >= madeAt + sizeof(progress)
		&& fseek(f, madeAt, SEEK_CUR) == 0 && fread(progress, sizeof(progress), 1, f) == 1;
	fclose(f);
	if(!ok || !(progress[0] >= 0.0f) || !(progress[1] > 0.0f && progress[1] < 10000.0f)) return -1;
	float made = CStats::ProgressMade, total = CStats::TotalProgressInGame;
	CStats::ProgressMade = progress[0];
	CStats::TotalProgressInGame = progress[1];
	int percent = (int)AsiFn<float (__cdecl *)()>(FN_CStats_GetPercentageProgress)();
	CStats::ProgressMade = made;
	CStats::TotalProgressInGame = total;
	return percent;
}

// the slots read again, each name (the last mission passed, from the save's head) with the percentage behind it
static void
ReadSaveSlots(void)
{
	PcSaveHelper.PopulateSlotInfo();
	for(int i = 0; i < saveSlots; i++){
		if(((int32 *)ADDR_SlotStates)[i] != 0) continue;	// empty or damaged
		int percent = SavePercentage(i);
		if(percent < 0) continue;
		wchar *name = (wchar *)(ADDR_SlotNames + i * SIZE_SlotName);
		int len = 0;
		while(name[len] && len < 24) len++;	// 24: the name in the save's head
		char text[16];
		snprintf(text, sizeof(text), " - %d%%", percent);
		for(int c = 0; c <= (int)strlen(text); c++) name[len + c] = (uint8)text[c];
	}
}

static void
OpenHostChoice(void *menu, int mode)
{
	MenuPage &p = menuPages[pageLoad];
	if(strcmp(p.name, "FET_LG") || p.row[saveSlots].action != actBack || p.row[saveSlots + 1].action || p.row[saveSlots + 1].name[0]){
		Log("[COOP] menu: the load page is not the original's (another mod changed it): HOST starts a new game");
		GameMenuCoopStart(mode);
		return;
	}
	loadPageKept = p;
	hostChoice = mode;
	snprintf(p.name, sizeof(p.name), "%s", mode == 2 ? "CO_ONLN" : "CO_HOST");
	p.prev = (int8)pageCoop;
	p.parent = (int8)(mode - 1);
	p.row[rowNewGame + 1] = p.row[rowNewGame];	// BACK
	MenuRow r = { (int16)actChange, "CO_NEW", 0, (int8)pageLoad, 0, 0, p.row[0].align, 0 };
	p.row[rowNewGame] = r;
	ReadSaveSlots();
	switchScreen(menu, pageLoad);
	MenuCurrOption(menu) = rowNewGame;
}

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

static const int rowName = 9;	// PLAYER NAME's row on the CO-OP page
static const int rowPlayers = 8;	// PLAYERS' row on the SETTINGS page

// game.cpp, after the menu's frame in the main menu and in the pause menu: the typing of the name or of the number of players holds its row
void
GameNameMenuFrame(void)
{
	if(!CCoop::NameTyping()) return;
	void *menu = (void *)ADDR_FrontEndMenuManager;
	bool players = CCoop::PlayersTyping();
	bool shown = MenuActiveFlag(menu) && MenuCurrScreen(menu) == (players ? pageSets : pageCoop);
	if(shown) MenuCurrOption(menu) = players ? rowPlayers : rowName;	// the arrow keys and the mouse move it
	CCoop::NameMenuFrame(shown);
}

static void __fastcall
SwitchScreenHook(void *menu, int, int8 to)
{
	if(CCoop::NameTyping()) return;	// Enter, Esc and the letters are the name's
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
	if(to == pageCoop && screen == pageCoop && option == 4){	// REPORT BUG: the crash handler's report window opens beside the game; the pause menu closes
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
	if(to == pageCoop && screen == pageCoop && option == 8){	// PLAYER TAG: on <-> off, the menu stays open (the row's text follows)
		CCoop::TagMenuNext();
		return;
	}
	if(to == pageCoop && screen == pageCoop && option == rowName){	// PLAYER NAME: typed into the row, the menu stays open
		CCoop::NameMenuPick();
		return;
	}
	if(to == pageSets && screen == pageSets){	// SETTINGS: the key rows arm their capture, the value rows cycle (below)
		GameSettingsMenuNext(option);
		return;
	}
	if(to == pageCoop && screen == pageCoop && option >= 0 && option < 3){
		bool mainMenu = MenuGameNotLoaded(menu);
		Log("[COOP] menu: CO-OP > %s from the %s menu",
			option == 0 ? "HOST" : option == 1 ? "HOST ONLINE" : "JOIN", mainMenu ? "main" : "pause");
		if(mainMenu && option < 2) OpenHostChoice(menu, option + 1);
		else if(mainMenu) GameMenuCoopStart(option + 1);
		else{
			CCoop::MenuKey(option == 0 ? 8 : option == 1 ? 10 : 9);
			MenuShutDownFrontEndRequested(menu) = true;	// back to the game
		}
		return;
	}
	if(hostChoice && to == pageLoad && screen == pageLoad && option == rowNewGame){
		Log("[COOP] menu: HOST > NEW GAME");
		GameMenuCoopStart(GameMenuHostLoads());
		return;
	}
	if(to == pageSets) GameSettingsMenuLoad();	// the rows' values, fresh from the ini
	if(to == pageCoop) menuPages[pageCoop].parent = (int8)option;	// back to the row it was opened from
	if(to == pageLoad || to == pageDelete || to == pageSave) ReadSaveSlots();
	switchScreen(menu, to);
	int32 now = MenuCurrScreen(menu);
	if(hostChoice && now != pageLoad && now != pageLoadConfirm && now != pageLoading) GameMenuHostLoads();	// left without a pick
}

// test only (COOP_MENUSTART, game.cpp): step 0 opens the page through the exe's SwitchToNewScreen and goes to the row, step 1 picks it the
// way the row's action does (HOST and HOST ONLINE: then NEW GAME on their page); false: no page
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
	else{
		sw(menu, pageCoop);
		if(hostChoice) sw(menu, pageLoad);
	}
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
		const char *rows[] = { "CO_HOST", "CO_ONLN", "CO_JOIN", "CO_DISC", "CO_BUG", "CO_SKIN", "CO_ONOF", "CO_FPS", "CO_TAG", "CO_NAME",
			"CO_SETS", "FEDS_TB" };
		const int back = ARRAY_SIZE(rows) - 1;
		for(int i = 0; i < (int)ARRAY_SIZE(rows); i++){
			c.row[i].action = i < back ? actChange : actBack;
			strcpy(c.row[i].name, rows[i]);
			c.row[i].target = i == back ? 0 : strcmp(rows[i], "CO_SETS") ? pageCoop : pageSets;	// SETTINGS leads to its page, BACK out
			c.row[i].align = 3;
		}
		c.row[0].x = 320;
		c.row[0].y = 76;	// higher than the exe's own row start (100), so all 12 rows fit; the rest stack under it
		MenuRow r = { (int16)actChange, "CO_MENU", 0, (int8)pageCoop, 0, 0, 3, 0 };
		InsertMenuRow(p[pageMain], 2, r);
		InsertMenuRow(p[pagePause], 6, r);
		p[pageQuit].parent = 7;	// the pause menu's Quit moved down a row (the main menu's rows back are the exe's own: 0, 1, 2)
		Log("[COOP] menu: CO-OP page in (main menu row 2, pause menu row 6)");
		// the SETTINGS page: the exe's spare load-failed page 25 (the PS2's, never shown on PC). No row targets it, no code pushes or
		// parents to it (23 and 24 are free the same way but completionist-vc.asi's checklist pages; 17 looked empty but is
		// the pause menu's SAVE GAME page: its number runs the save), 12 and 13 are the load and delete pages the same way
		MenuPage &s = p[pageSets];
		if(!strcmp(s.name, "FET_LG") && !strcmp(s.row[0].name, "FEC_LUN") && !strcmp(s.row[1].name, "FEDS_TB")){
			memset(&s, 0, sizeof(s));
			memcpy(s.name, "CO_SETS", 8);
			s.prev = (int8)pageCoop;
			s.parent = rowName + 1;	// a row, not a page: back on SETTINGS (a row past the page's last left none picked)
			static const char *srows[] = { "CO_KHOS", "CO_KJOI", "CO_KONL", "CO_KPAS", "CO_SMS", "CO_SMTU", "CO_SUPD", "CO_SCRP", "CO_PLRS",
				"CO_SREV", "CO_KCHA", "FEDS_TB" };
			const int sback = ARRAY_SIZE(srows) - 1;
			for(int i = 0; i < (int)ARRAY_SIZE(srows); i++){
				s.row[i].action = i < sback ? actChange : actBack;
				memcpy(s.row[i].name, srows[i], strlen(srows[i]) + 1);
				s.row[i].target = i == sback ? 0 : pageSets;
				s.row[i].align = 3;
			}
			s.row[0].x = 320;
			s.row[0].y = 76;	// all 12 rows fit, as on the CO-OP page
			Log("[COOP] menu: SETTINGS page in (CO-OP > SETTINGS)");
		}else{
			Log("[COOP] patch: the CO-OP SETTINGS page OFF: page 25 is not the original's spare page (another mod changed it)");
		}
	}
}

// ---- the SETTINGS page (CO-OP > SETTINGS, the exe's unused page 23, MENUPAGE_SAVE_FAILED: no code of 1.0 switches to it): the
// plugin's coopvc.ini settings in the menu. The key rows take the next key pressed and apply at once (CCoop::keys); MOUSE SMOOTHING
// applies at once (mouse.cpp); NET MTU is written to the ini and taken at the next host or join (WireLimit, read at each OpenSocket);
// UPDATES (off, or a channel) and CRASH REPORTS are written to the ini and taken at the next game start.
static const int smoothChoices[] = { 0, 8, 16, 24, 33 };	// milliseconds; 0 = off (16 the default: about a frame at 60 fps)
static const int mtuChoices[] = { 576, 900, 1200, 1472 };
static const char *keyRowNames[5] = { "CO_KHOS", "CO_KJOI", "CO_KONL", "CO_KPAS", "CO_KCHA" };	// CCoop::keys' order
static const char *keyRowTitles[5] = { "HOST", "JOIN", "ONLINE", "PASTE", "CHAT" };
static const int keyRowAt[5] = { 0, 1, 2, 3, 10 };	// their rows on the page
static int setsMtu;	// [net] mtu, as WireLimit clamps it
static bool setsNoCheck, setsDev, setsNoCrash;	// [update] check=off, [update] channel=dev, [crash] report=off
static int captureRow = -1;	// the key (of CCoop::keys) whose row waits for the next key pressed, -1 none
static uint32 captureRefusedAt;	// when the key pressed was another row's: the row says so for a moment

// the rows' values, fresh from the ini (the page was entered)
void
GameSettingsMenuLoad(void)
{
	char path[MAX_PATH];
	if(!GameIniPath(path, sizeof(path))) return;
	int mtu = GetPrivateProfileIntA("net", "mtu", COOP_WIRE_LIMIT, path);
	if(mtu < COOP_WIRE_LIMIT_MIN) mtu = COOP_WIRE_LIMIT_MIN;
	if(mtu > COOP_MAX_PACKET) mtu = COOP_MAX_PACKET;
	setsMtu = mtu;
	char v[16];
	GetPrivateProfileStringA("update", "check", "ask", v, sizeof(v), path);
	setsNoCheck = !_stricmp(v, "off");
	GetPrivateProfileStringA("update", "channel", CoopVersionIsPre(COOP_VERSION) ? "dev" : "stable", v, sizeof(v), path);
	setsDev = !_stricmp(v, "dev");
	GetPrivateProfileStringA("crash", "report", "ask", v, sizeof(v), path);
	setsNoCrash = !_stricmp(v, "off") || !_stricmp(v, "no");
}

// a row was pressed: the key rows arm their capture, the value rows cycle and write the ini
void
GameSettingsMenuNext(int option)
{
	for(int i = 0; i < 5; i++) if(option == keyRowAt[i]){	// a key row: GameSettingsMenuFrame takes the next key pressed
		captureRow = i;
		captureRefusedAt = 0;
		return;
	}
	if(option == 9){	// REVIVE: the host's, saved by coop.cpp as [coop] revive
		CCoop::ReviveMenuNext();
		return;
	}
	if(option == rowPlayers){	// PLAYERS: typed into the row, saved by coop_multi.cpp as [coop] players
		CCoop::PlayersMenuPick();
		return;
	}
	char path[MAX_PATH];
	if(!GameIniPath(path, sizeof(path))) return;
	char v[8];
	if(option == 4){	// MOUSE SMOOTHING
		int at = 0;
		for(int i = 0; i < (int)ARRAY_SIZE(smoothChoices); i++) if(smoothChoices[i] == MouseSmoothingMs()) at = i;
		int ms = smoothChoices[(at + 1) % ARRAY_SIZE(smoothChoices)];
		MouseSmoothingSet(ms);
		snprintf(v, sizeof(v), "%d", ms);
		WritePrivateProfileStringA("mouse", "smoothing", v, path);
		Log("[COOP] menu: settings: mouse smoothing %s", ms ? "on" : "off");
	}else if(option == 5){	// NET MTU
		int at = 0;
		for(int i = 0; i < (int)ARRAY_SIZE(mtuChoices); i++) if(mtuChoices[i] == setsMtu) at = i;
		setsMtu = mtuChoices[(at + 1) % ARRAY_SIZE(mtuChoices)];
		snprintf(v, sizeof(v), "%d", setsMtu);
		WritePrivateProfileStringA("net", "mtu", v, path);
		Log("[COOP] menu: settings: net mtu %d", setsMtu);
	}else if(option == 6){	// UPDATES: off, stable, dev (one row for both keys: the page is full)
		bool dev = !setsNoCheck && !setsDev;
		setsNoCheck = !setsNoCheck && setsDev;
		setsDev = dev;
		WritePrivateProfileStringA("update", "check", setsNoCheck ? "off" : "ask", path);
		WritePrivateProfileStringA("update", "channel", setsDev ? "dev" : "stable", path);
		Log("[COOP] menu: settings: update check %s, channel %s", setsNoCheck ? "off" : "ask", setsDev ? "dev" : "stable");
	}else if(option == 7){	// CRASH REPORTS
		setsNoCrash = !setsNoCrash;
		WritePrivateProfileStringA("crash", "report", setsNoCrash ? "off" : "ask", path);
		Log("[COOP] menu: settings: crash reports %s", setsNoCrash ? "off" : "ask");
	}
}

// the rows' texts (script.cpp's TextGetHook asks); nil: not one of this page's
const char *
GameSettingsMenuText(const char *key)
{
	static char txt[64];	// style-ok: function-static, the game keeps the returned text
	if(!strcmp(key, "CO_SETS")) return "SETTINGS";
	if(!strcmp(key, "CO_SMS")){
		int ms = MouseSmoothingMs();
		if(!ms) return "MOUSE SMOOTHING: OFF";
		snprintf(txt, sizeof(txt), "MOUSE SMOOTHING: %d MS", ms);
		return txt;
	}
	if(!strcmp(key, "CO_SMTU")){
		snprintf(txt, sizeof(txt), "NET MTU: %d", setsMtu);
		return txt;
	}
	if(!strcmp(key, "CO_SUPD")) return setsNoCheck ? "UPDATES: OFF" : setsDev ? "UPDATES: ASK, DEV" : "UPDATES: ASK, STABLE";
	if(!strcmp(key, "CO_PLRS")) return CCoop::PlayersMenuText();
	if(!strcmp(key, "CO_SCRP")) return setsNoCrash ? "CRASH REPORTS: OFF" : "CRASH REPORTS: ASK";
	if(!strcmp(key, "CO_SREV")) return CCoop::ReviveMenuText();
	for(int i = 0; i < 5; i++){
		if(strcmp(key, keyRowNames[i])) continue;
		if(captureRow == i)
			return captureRefusedAt && (int32)(NowMs() - captureRefusedAt) < 1500 ? "TAKEN BY ANOTHER ROW: PRESS ANOTHER KEY" : "PRESS A KEY";
		if(i == 3) snprintf(txt, sizeof(txt), "PASTE KEY: CTRL+%s", CCoop::KeyName(3));
		else snprintf(txt, sizeof(txt), "%s KEY: %s", keyRowTitles[i], CCoop::KeyName(i));
		return txt;
	}
	return nil;
}

// the frontend frames (game.cpp): the armed key row takes the next key pressed (F1-F12, a letter, a digit; Esc cancels). Enter is
// none of those, so the press that armed the row is never taken; the pad buttons pass it by the same way
void
GameSettingsMenuFrame(void)
{
	if(captureRow < 0) return;
	void *menu = (void *)ADDR_FrontEndMenuManager;
	if(MenuCurrScreen(menu) != pageSets || MenuCurrOption(menu) != keyRowAt[captureRow]){	// the page went away or another row was picked: forgotten
		captureRow = -1;
		return;
	}
	int f = 0, ch = 0;
	for(int i = 0; i < 12 && !f; i++) if(CPad::GetPad(0)->GetFJustDown(i)) f = i + 1;
	if(!f) for(int c = 'A'; c <= 'Z' && !ch; c++) if(CPad::NewKeyState.VK_KEYS[c] && !CPad::OldKeyState.VK_KEYS[c]) ch = c;
	if(!f && !ch) for(int c = '0'; c <= '9' && !ch; c++) if(CPad::NewKeyState.VK_KEYS[c] && !CPad::OldKeyState.VK_KEYS[c]) ch = c;
	if(!f && !ch && CPad::NewKeyState.VK_KEYS[0x1B] && !CPad::OldKeyState.VK_KEYS[0x1B]){
		captureRow = -1;
		Log("[COOP] menu: settings: key capture cancelled");
		return;
	}
	if(!f && !ch) return;
	if(captureRow == 3 && f) return;	// paste takes no F key (GameReadKeys): the row keeps waiting
	// host, join, online and chat on one key: the first of them always won (ReadyFrame) and the others could never be pressed. Paste is
	// Ctrl+ its key, so it may share one with them
	int want = f ? f : ch;
	for(int i = 0; i < 5 && captureRow != 3; i++){
		if(i == captureRow || i == 3 || CCoop::keys[i] != want) continue;
		captureRefusedAt = NowMs() | 1;
		Log("[COOP] menu: settings: %s refused for %s, the %s key has it", f ? "an F key" : "that key", keyIniNames[captureRow], keyIniNames[i]);
		return;
	}
	char v[8], path[MAX_PATH];
	if(f) snprintf(v, sizeof(v), "F%d", f);
	else snprintf(v, sizeof(v), "%c", ch);
	if(!GameIniPath(path, sizeof(path))){
		captureRow = -1;
		return;
	}
	CCoop::keys[captureRow] = (uint8)(f ? f : ch);
	WritePrivateProfileStringA("keys", keyIniNames[captureRow], v, path);
	Log("[COOP] menu: settings: %s key now %s", keyIniNames[captureRow], v);
	captureRow = -1;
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
	if(int mode = GameMenuHostLoads()) CCoop::HostLoadedGame(mode);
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
