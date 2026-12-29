// sync.cpp -- Vice City 1.0: the CCoop calls in engine code the other files here did not take yet (crimes, kills, saves, restarts,
// run-overs, blasts, car hits, ...). Each block is one patch feature; addresses read from the exe (tools/asi-exe.py vc).
#include <unordered_map>
#include <intrin.h>
#include <windows.h>
#include "engine.h"
#include "coop.h"
#include "coop_multi.h"
#include "coop_game.h"
#include "coop_rules.h"	// the time compares on the NowMs clock (CoopEveryAt)
#include "../core/src/patch.h"
extern bool coopAudit;	// COOP_AUDIT, read once (coop.cpp)

// --- the guest's crimes (CEventList::RegisterEvent's end): a crime of the guest's avatar is the guest's (its wanted level on the
// stand-in), and one of the host's player while the stand-in is swapped in for a guest out of play is nobody's. At 0x48A23E the exe asks
// `criminal == FindPlayerPed()` before its ReportCrimeForEvent(type, ent, 0) (0x48A249..0x48A258); the stub does both and skips them
typedef void (__cdecl *ReportFn)(int, CEntity *, int);
static const ReportFn reportCrime = (ReportFn)FN_CEventList_ReportCrimeForEvent;
static void __cdecl EventTail(int type, CEntity *ent, CPed *criminal)
{
	if(criminal == FindPlayerPed()){ if(!CCoop::GuestCrimeBlocked(criminal)) reportCrime(type, ent, 0); }
	else CCoop::GuestCrime(criminal, type, (intptr)ent, false);
}
static __declspec(naked) void EventTailStub(void) { __asm {	// RegisterEvent's frame: type +0x1C, ent +0x24, criminal +0x28; here +4 (return) +0x20 (pushad)
	pushad
	push dword ptr [esp+0x24+0x28]
	push dword ptr [esp+0x28+0x24]
	push dword ptr [esp+0x2C+0x1C]
	call EventTail
	add esp, 12
	popad
	add esp, 4
	push SITE_CEventList_RegisterEvent_resume	// in CEventList::RegisterEvent
	ret } }

// --- the guest's kills (CDarkel::RegisterKillByPlayer): a rampage counts it, the host's stats do not (they are the guest's own)
typedef void (__cdecl *KillFn)(CPed *, int, int, int);
static KillFn killOrig;
static void __cdecl KillHook(CPed *victim, int weapon, int headshot, int x)
{
	// 0x978794 CStats::PeopleKilledByPlayer; 0x94DB64 CStats::PedsKilledOfThisType; 0x9B6E38 CStats::HeadsPopped; 0x97F2E8 data, used by
	// CDarkel::RegisterKillByPlayer
	int32 *const people = (int32 *)0x978794, *const types = (int32 *)0x94DB64, *const heads = (int32 *)0x9B6E38,
		*const since = (int32 *)0x97F2E8;
	int32 p = *people, h = *heads, s = *since, t[32];
	memcpy(t, types, sizeof(t));
	// a drive-by registers as weapon 42, which the exe counts for an Uzi rampage alone: the friend's counts for any submachine gun's
	if(CCoop::ApplyingGuestHit() && weapon == (int)COOP_WEAPON_UZI_DRIVEBY && CDarkel::WeaponType >= 22
		&& CDarkel::WeaponType <= 25)	// plugin-sdk: WEAPONTYPE_TEC9 to WEAPONTYPE_MP5
		weapon = CDarkel::WeaponType;
	killOrig(victim, weapon, headshot, x);
	if(CCoop::CreditGuestKill(victim, (headshot & 0xFF) != 0)){
		*people = p;
		*heads = h;
		*since = s;
		memcpy(types, t, sizeof(t));
	}
}

// --- a save (C_PcSave::SaveSlot after GenericSave): the guest keeps its own profile at that moment
typedef bool (__cdecl *GenSaveFn)(int);
static GenSaveFn genericSave;
static bool __cdecl
GenericSaveHook(int file)
{
	CCoop::BeforeGameSave();
	CCoop::SkinOffForSave(true);
	bool ok = genericSave(file);
	CCoop::SkinOffForSave(false);
	if(ok) CCoop::OnGameSaved();
	return ok;
}

// --- no game save or load for a linked guest (CCoop::GuestRefusesSave): at the exe's save function's entry, so a call from another mod
// is caught too (it opens the slot's file for writing before it saves: refused there, the file would be left empty), and where WinMain
// acts on the menu's restart and load flags, whoever set them
typedef char (__thiscall *SaveSlotFn)(void *, int);
// a refused save reads as one whose file could not be created: SAVESTATUS_ERR_SAVE_CREATE (plugin-sdk), the exe returning 0 then
enum { SAVE_REFUSED_CODE = 1 };
static SaveSlotFn saveSlot;
// who called: the module holding the return address, with the exe's own address
static void
CallerName(const void *ret, char *out, size_t size)
{
	HMODULE m;
	char path[MAX_PATH];
	if(!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)ret, &m)
		|| !GetModuleFileNameA(m, path, sizeof(path))){
		snprintf(out, size, "code at %p", ret);
		return;
	}
	const char *base = strrchr(path, '\\');
	if(m == GetModuleHandleA(nil)) snprintf(out, size, "the game at %p", ret);
	else snprintf(out, size, "%s", base ? base + 1 : path);
}
static char __fastcall
SaveSlotHook(void *helper, void *, int slot)
{
	char who[MAX_PATH];
	CallerName(_ReturnAddress(), who, sizeof(who));
	char what[48];
	snprintf(what, sizeof(what), "a game save in slot %d", (int8)slot + 1);
	if(!CCoop::GuestRefusesSave(what, who, true)) return saveSlot(helper, slot);
	PcSaveHelper.nErrorCode = (eSaveStatus)SAVE_REFUSED_CODE;
	return 0;
}
// WinMain restarts the game when the menu's m_bWantToRestart is set, loading the menu's slot when m_bWantToLoad or
// b_FoundRecentSavedGameWantToLoad is: a load is called off by clearing the three. Returns RsGlobal.quit for the compare it replaces
static int32 __cdecl
GuestLoadFlags(void)
{
	void *menu = (void *)ADDR_FrontEndMenuManager;
	bool &found = *(bool *)ADDR_b_FoundRecentSavedGameWantToLoad;
	if(MenuWantToLoad(menu) || found){
		char what[48];
		snprintf(what, sizeof(what), "loading the saved game in slot %d", FrontEndMenuManager.m_nCurrentSaveSlot + 1);
		if(CCoop::GuestRefusesSave(what, "the menu's load flags (the menu or another mod)")){
			MenuWantToLoad(menu) = false;
			MenuWantToRestart(menu) = false;
			found = false;
		}
	}
	return *(int32 *)ADDR_RsGlobal_quit;
}
static __declspec(naked) void GuestLoadStub(void) { __asm {	// the flags of the original cmp: test of the same value (popad keeps them)
	pushad
	call GuestLoadFlags
	test eax, eax
	popad
	ret } }

// --- a restart (CGame::ShutDownForRestart, before CWorld::ClearForRestart): the stand-in is not in the world, it goes now
typedef void (__cdecl *VoidFn)(void);
static VoidFn clearForRestart;
static void __cdecl
ClearForRestartHook(void)
{
	CCoop::BeforeRestart();
	clearForRestart();
}
// --- a quit (CGame::ShutDown, before CWorld::ShutDown): that deletes only what is in the world and the pools are freed without
// destructors, so the stand-in's clump was left to RwEngineStop, which freed its skin after the skin plugin had closed (host crash on
// quit, RwFreeListFree reading a nil list)
static VoidFn shutDownWorld;
static void __cdecl
ShutDownWorldHook(void)
{
	CCoop::BeforeRestart();
	shutDownWorld();
}

// --- run over (CPed::KillPedWithCar's top): a copy of a host ped is run over on the host (the guest's car sends the hit), a ped the
// guest owns falls here
typedef void (__thiscall *RunOverFn)(CPed *, CVehicle *, float);
static RunOverFn runOver;
static void __fastcall RunOverHook(CPed *p, void *, CVehicle *car, float impulse)
{
	if(CCoop::IsMirrorPed(p)){
		CCoop::GuestRanOver(p, car, impulse);
		return;
	}
	CCoop::OwnedPedRunOver(p, car, impulse);
	runOver(p, car, impulse);
}

// --- blasts (CWorld::TriggerExplosion): the guest's grenade on the host hurts as the guest
typedef void (__cdecl *BlastFn)(const CVector *, float, float, CEntity *, int);
static BlastFn blastOrig;
static void __cdecl BlastHook(const CVector *pos, float radius, float power, CEntity *creator, int bomb)
{
	bool guestBlast = CCoop::GuestBlastBegin(creator);
	blastOrig(pos, radius, power, creator, bomb);
	if(guestBlast) CCoop::GuestBlastEnd();
}

// --- the guest's fire deaths (CPed::InflictDamage): a ped burning from the guest's molotov or flame dies seconds later, the fire's
// source (the stand-in, FireSource) the culprit, outside the blast's player swap: the exe registers no kill by the player, and a
// rampage missed every one of the guest's burns (single player counts them: weapon 31 against a molotov frenzy is the exe's own rule)
typedef bool (__thiscall *InflictFn)(CPed *, CEntity *, eWeaponType, float, ePedPieceTypes, uint8);
static InflictFn inflictOrig;
static bool __fastcall InflictDamageHook(CPed *p, void *, CEntity *culprit, eWeaponType weapon, float damage, ePedPieceTypes piece, uint8 dir)
{
	bool asGuest = culprit && CCoop::GuestDamageBegin(culprit);
	bool r = inflictOrig(p, culprit, weapon, damage, piece, dir);
	if(asGuest) CCoop::GuestDamageEnd();
	return r;
}

// --- the car fire (CAutomobile::ProcessControl): only the side that owns the car blows it up after 5 s (the guest's copy of a host
// car blew up and paid out every frame). At 0x598C62 the exe loads the BlowUpCar call (`mov ecx,ebp; mov eax,[ebp+0x5A4]; mov ebx,[ecx]`)
// CFireManager::StartFire(target, source, ...): the guest's avatar setting a ped or car alight here starts the stand-in's fire (CCoop::FireSource),
// as the guest's own flame hits are; the avatar's fire would hurt nobody (its attacks are harmless) and credit no one
typedef void *(__thiscall *StartFireFn)(void *, CEntity *, CEntity *, float, uint8);
static StartFireFn startFireOrig;
static void *__fastcall StartFireHook(void *fm, void *, CEntity *target, CEntity *source, float strength, uint8 spread)
{
	return startFireOrig(fm, target, CCoop::FireSource(source), strength, spread);
}
static uint8 ownsFire;
static bool __cdecl OwnsFireC(CVehicle *v) { return CCoop::OwnsCarFire(v); }
static __declspec(naked) void CarFireStub(void) { __asm {
	pushad
	push ebp
	call OwnsFireC
	add esp, 4
	mov byte ptr [ownsFire], al
	popad
	cmp byte ptr [ownsFire], 0
	je skip
	mov ecx, ebp
	mov eax, dword ptr [ebp+0x5A4]
	mov ebx, dword ptr [ecx]
	ret
skip:
	add esp, 4
	push SITE_unnamed_593030_plus5C4F	// in 0x593030+0x5C4F (the function in slot 8 of the vtable CAutomobile::CAutomobile stores)
	ret } }

// --- Hunter rockets (CAutomobile::ProcessControl, after the pair's second FireProjectile at 0x5981D0): the other game flies the pair
typedef bool (__thiscall *ProjFn)(CWeapon *, CEntity *, CVector *, float);
static ProjFn hunterSecond;
static bool __fastcall HunterRocket(CWeapon *w, void *, CEntity *src, CVector *at, float power)
{
	bool r = hunterSecond(w, src, at, power);
	if(src && src->IsVehicle()) CCoop::VehRocketFired((CVehicle *)src);
	return r;
}

// --- windows (CGlass: WindowRespondsToCollision, ...SoftCollision, WasGlassHitByBullet, WindowRespondsToExplosion): one the guest
// cracks or breaks goes on the host too. The flags are compared around the outermost call (a bullet that breaks calls the collision one)
static int glassDepth;
struct GlassWas { bool on, broken, cracked; };
static GlassWas GlassBefore(CEntity *e)
{
	GlassWas w = {};
	if(e && e->IsObject()){
		w.on = true;
		w.broken = ((CObject *)e)->bGlassBroken;
		w.cracked = ((CObject *)e)->bGlassCracked;
	}
	glassDepth++;
	return w;
}
static void GlassAfter(CEntity *e, const GlassWas &w, const CVector &pt)
{
	if(--glassDepth > 0 || !w.on) return;
	CObject *o = (CObject *)e;
	if(!w.broken && o->bGlassBroken) CCoop::GlassChanged(e, 2, pt);
	else if(!w.cracked && o->bGlassCracked) CCoop::GlassChanged(e, 1, pt);
}
typedef void (__cdecl *GlassCollFn)(CEntity *, float, float, float, float, float, float, float, int);
static GlassCollFn glassColl;
typedef void (__cdecl *GlassSoftFn)(CEntity *, float);
static GlassSoftFn glassSoft;
typedef void (__cdecl *GlassPointFn)(CEntity *, float, float, float);
static GlassPointFn glassBullet, glassBlast;
static void __cdecl GlassCollHook(CEntity *e, float amount, float sx, float sy, float sz, float px, float py, float pz, int expl)
{ GlassWas w = GlassBefore(e); glassColl(e, amount, sx, sy, sz, px, py, pz, expl); GlassAfter(e, w, CVector(px, py, pz)); }
static void __cdecl GlassSoftHook(CEntity *e, float amount)
{ GlassWas w = GlassBefore(e); glassSoft(e, amount); GlassAfter(e, w, e->GetPosition()); }
static void __cdecl GlassBulletHook(CEntity *e, float x, float y, float z)
{ GlassWas w = GlassBefore(e); glassBullet(e, x, y, z); GlassAfter(e, w, CVector(x, y, z)); }
static void __cdecl GlassBlastHook(CEntity *e, float x, float y, float z)
{ GlassWas w = GlassBefore(e); glassBlast(e, x, y, z); GlassAfter(e, w, CVector(x, y, z)); }

// --- things smashed (CObject::ObjectDamage): on the guest only the host's result counts, except what the guest's own car runs into
typedef void (__thiscall *ObjDamageFn)(CObject *, float);
static ObjDamageFn objDamage;
static void __fastcall ObjDamageHook(CObject *o, void *, float amount)
{
	if(CCoop::IsGuest() && !CCoop::ApplyingObjects() && !CCoop::OwnCarMayBreak(o)) return;
	objDamage(o, amount);
}

// --- the guest's stars from the cops' own checks (CCoop::WantedOf): a cop the guest's car makes dive registers reckless driving and
// speeding (CPed::SetEvasiveDive, the driver's type check at 0x4F70FE and the two loads of the focus player's CWanted), a gun the guest's
// avatar points at a cop gives two stars (CPed::ReactToPointGun: IsPlayer at 0x51C492, m_pWanted at 0x51C49B), the guest in a cop car one
// (CCopPed::ProcessControl: IsPlayer at 0x4EC8A5, FindPlayerPed at 0x4EC8B4 for CPlayerPed::SetWantedLevelNoDrop)
static CWanted *diveWanted;
static CWanted *__cdecl WantedOfC(CPed *p) { return CCoop::WantedOf(p); }
static __declspec(naked) void DiveCheckStub(void) { __asm {	// eax: the car's driver
	pushad
	push eax
	call WantedOfC
	add esp, 4
	mov dword ptr [diveWanted], eax
	popad
	add esp, 4
	cmp dword ptr [diveWanted], 0
	je skip
	push SITE_CPed_SetEvasiveDive_plus6F6	// in CPed::SetEvasiveDive (0x4F6A20)+0x6F6
	ret
skip:
	push SITE_CPed_SetEvasiveDive_plus73F	// in CPed::SetEvasiveDive (0x4F6A20)+0x73F
	ret } }
static __declspec(naked) void DiveWantedStub(void) { __asm { mov ecx, dword ptr [diveWanted]
	ret } }
static __declspec(naked) void PointWantedStub(void) { __asm {	// esi: the ped pointing the gun; ecx gets its CWanted
	pushad
	push esi
	call WantedOfC
	add esp, 4
	mov dword ptr [esp+0x18], eax
	popad
	ret } }
static CPed *askedDriver;
static bool __fastcall
PlayerOrGuest(CPed *p, void *)
{
	askedDriver = p;
	return CCoop::WantedOf(p) != nil;
}
static CPlayerPed *__cdecl
DriverPlayer(void)
{
	return askedDriver && !askedDriver->IsPlayer() && CCoop::GuestStandIn() ? CCoop::GuestStandIn() : FindPlayerPed();
}

// --- peds fear the guest's avatar as they fear the player (CCoop::ThreatFlag in CPed::ScanForThreats): the exe reads
// CPedType::ms_apPedType[type]->m_flag in line; each read becomes the ped's own threat flag (the avatar's is the player's)
static uint32 threatTmp;
static uint32 __cdecl ThreatC(CPed *p) { return CCoop::ThreatFlag(p); }
static __declspec(naked) void ThreatShooterAnd(void) { __asm {	// 0x50BF6A: and eax, flag(edi)
	pushad
	push edi
	call ThreatC
	add esp, 4
	mov dword ptr [threatTmp], eax
	popad
	and eax, dword ptr [threatTmp]
	ret } }
static __declspec(naked) void ThreatShooterRet(void) { __asm {	// 0x50BFAE: eax = flag(edi)
	pushad
	push edi
	call ThreatC
	add esp, 4
	mov dword ptr [esp+0x1C], eax
	popad
	ret } }
static __declspec(naked) void ThreatNearPed(void) { __asm {	// 0x50C17C: ebp = flag(esi)
	pushad
	push esi
	call ThreatC
	add esp, 4
	mov dword ptr [esp+0x8], eax
	popad
	ret } }
static __declspec(naked) void ThreatDriver(void) { __asm {	// 0x50C498: ecx = flag(edi)
	pushad
	push edi
	call ThreatC
	add esp, 4
	mov dword ptr [esp+0x18], eax
	popad
	ret } }

// a ped of the street sees no mission ped as a threat unless it is of the player's type (0x50C154: cmp [eax+0x3D4], 0): the avatar and the
// stand-in count as that type, or no gang member of a rampage ever went for the guest
static uint32 __cdecl ThreatIsPlayerC(CPed *p) { return p->IsPlayer() || CCoop::ThreatFlag(p) == PED_FLAG_PLAYER1; }
static __declspec(naked) void ThreatMissionPed(void) { __asm {	// ZF set: a player (popad leaves the flags)
	pushad
	push eax
	call ThreatIsPlayerC
	add esp, 4
	cmp eax, 1
	popad
	ret } }

// --- whose screen a text is for (co-op tMessage::m_nCoopFor, CHud::m_HelpFor): a text is tagged with CCoop::TextFor() as it is added: 0
// both players, 1 this game only, 2 the guest only. The tag goes by the message's text (the exe moves messages between slots as its queue
// shifts): a text a script command added is that script's (the slots are compared around each command, CmdHook), any other this game's
// own (its WASTED, a cheat). The host draws no text tagged 2 (CMessages::Display's CHud::SetBigMessage 0x5845C4 and SetMessage 0x584634)
// and sends none tagged 1 (SendText)
static std::unordered_map<const void *, uint8> textOwner;
uint8 &AsiMessageFor(const void *m)
{
	const void *text = *(const void *const *)m;
	auto it = textOwner.find(text);
	if(it == textOwner.end()) it = textOwner.emplace(text, (uint8)1).first;
	return it->second;
}
// engine/inline.h: the co-op code's own adds
void
AsiTagText(const wchar *text, int bigStyle)
{
	if(text) textOwner[text] = bigStyle < 0 ? CCoop::TextFor() : CCoop::TextFor(bigStyle);
}
static const void *textWas[8 + 6*4];
static const void *
TextSlot(int i)
{
	return i < 8 ? CMessages::BriefMessages[i].m_pText : CMessages::BIGMessages[(i - 8) / 4].m_Stack[(i - 8) % 4].m_pText;
}
static uint32 blipWas[NUMRADARBLIPS];	// a blip slot's index and use, to see which ones a script command set (CCoop::BlipCreated)
static uint32
BlipKey(int i)
{
	sRadarTrace &t = CRadar::ms_RadarTrace[i];
	return t.m_bInUse ? 0x10000u | t.m_BlipIndex : 0;
}
void GameTextBefore(void)
{
	for(int i = 0; i < 8 + 6*4; i++) textWas[i] = TextSlot(i);
	for(int i = 0; i < NUMRADARBLIPS; i++) blipWas[i] = BlipKey(i);
}	// hooks.cpp CmdHook, around each script command
void GameTextAfter(void)
{
	for(int i = 0; i < 8 + 6*4; i++){
		const void *t = TextSlot(i);
		// (the guest's own taxi job's queue is the guest's as a whole: tagged by its text, the host's same line went blank here)
		if(t && t != textWas[i] && !CCoop::GuestTexts()) textOwner[t] = i < 8 ? CCoop::TextFor() : CCoop::TextFor((i - 8) / 4);
	}
	for(int i = 0; i < NUMRADARBLIPS; i++) if(BlipKey(i) && BlipKey(i) != blipWas[i]) CCoop::BlipCreated(i);
	GameTextBefore();	// tagged: a later call sees only what came after (hooks.cpp calls this around the inner command too)
}

void
GameTextsSwapped(void)
{
	for(int i = 0; i < 8 + 6*4; i++) textWas[i] = TextSlot(i);
}

// --- radar blips (CRadar::DrawBlips, Draw3dMarkers): the other driver's side-job blips (its fare, its destination) are neither on
// this radar nor marked in the world (out of use for the draw); on the guest a coordinate blip standing in for a car, ped or object the
// host marked with no copy here keeps its arrow
static bool blipHid[NUMRADARBLIPS];
static int blipHideDepth;	// the 3D markers' call runs inside the HUD's (VC): the inner pair must not forget what the outer hid
static void
HideBlips(void)
{
	if(blipHideDepth++) return;
	for(int i = 0; i < NUMRADARBLIPS; i++){
		sRadarTrace &t = CRadar::ms_RadarTrace[i];
		blipHid[i] = t.m_bInUse && CCoop::BlipHiddenHere(i);
		if(blipHid[i]) t.m_bInUse = false;
	}
}
static void
ShowBlips(void)
{
	if(--blipHideDepth) return;
	for(int i = 0; i < NUMRADARBLIPS; i++) if(blipHid[i]) CRadar::ms_RadarTrace[i].m_bInUse = true;
}
// a contact's icon and its cylinder: the engine shows neither on a mission (CTheScripts::IsPlayerOnAMission, asked in the radar's
// DrawCoordBlip and Draw3dMarkers): the guest's own taxi job hid the host's
static bool __cdecl OnMissionHere(void) { return CCoop::OnMissionFor(false); }
typedef void (__cdecl *VoidFn)(void);
static VoidFn hudDraw, draw3dMarkers, pauseMapBlips;
// CRadar::ShowRadarTraceWithHeight (0x4C32F0, every radar dot): the other player's is drawn as an arrow turned to its heading (CCoop::RadarTrace)
typedef void (__cdecl *TraceFn)(float, float, uint32, uint8, uint8, uint8, uint8, uint8);
static TraceFn traceOrig;
static void __cdecl TraceHook(float x, float y, uint32 size, uint8 r, uint8 g, uint8 b, uint8 a, uint8 mode)
{
	if(TheCamera.m_WideScreenOn || !CCoop::RadarTrace(x, y, r, g, b)) traceOrig(x, y, size, r, g, b, a, mode);
}
static void PillionCrosshair(void);
static void __cdecl HudDrawHook(void)	// also the side mission's clock: the guest's is the guest's (CCoop::HideTimer)
{
	// COnscreenTimer::m_bProcessed (the original's 0xF0: co-op's entries were 4 bytes short)
	bool &processed = *((bool *)&CUserDisplay::OnscnTimer + 0xF0);
	bool was = processed;
	if(was && CCoop::HideTimer()) processed = false;
	HideBlips();
	hudDraw();
	ShowBlips();
	processed = was;
	PillionCrosshair();
}
static void __cdecl PauseMapBlipsHook(void)
{
	HideBlips();
	pauseMapBlips();
	ShowBlips();
}
static void __cdecl MarkersHook(void)
{
	HideBlips();
	draw3dMarkers();
	ShowBlips();
	for(int i = 0; i < NUMRADARBLIPS; i++){
		sRadarTrace &t = CRadar::ms_RadarTrace[i];
		// BLIP_COORD; BLIP_DISPLAY_BOTH, _MARKER_ONLY
		if(!t.m_bInUse || blipHid[i] || t.m_eBlipType != 4 || (t.m_eBlipDisplay != 3 && t.m_eBlipDisplay != 1)) continue;
		int was = CCoop::BlipStandsFor(i);
		if(!was) continue;
		CVector pos = t.m_vecPos;
		pos.z += was == 1 ? 4.5f : was == 2 ? 3.0f : 2.5f;	// BLIP_CAR, BLIP_CHAR
		// C3dMarkers::PlaceMarker
		((void (__cdecl *)(uint32, uint16, CVector &, float, uint8, uint8, uint8, uint8, uint16, float, int16))FN_C3dMarkers_PlaceMarker)
			// MARKERTYPE_ARROW, the car blip colour
			(i | (t.m_BlipIndex << 16), 1, pos, was == 1 ? 2.5f : was == 2 ? 1.5f : 1.0f, 252, 138, 242, 255, 1024, 0.2f, 5);
	}
}
typedef void (__cdecl *SetBigFn)(wchar *, int);
static SetBigFn setBig;
typedef void (__cdecl *SetMsgFn)(wchar *);
static SetMsgFn setMsg;
static void __cdecl SetBigHook(wchar *s, int style)
{
	tMessage &m = CMessages::BIGMessages[style & 0xFFFF].m_Stack[0];
	// the guest's text (its stunt, its side mission): sent, not shown here
	bool blanked = !CCoop::IsGuest() && m.m_pText && m.m_nCoopFor >= 2;
	if(blanked) s[0] = 0;
	// style 2 (a place's name, a mission title): the exe takes no new text, not even the empty one that ends it, while the
	// shown one is in use, so a name that replaced another before the HUD took it stayed on screen for good (a door
	// left within 3 s: VCPD HQ under Washington Beach). A text other than the shown one frees the style first.
	// Only the exe's own texts free it: a new text over the shown one, or the empty one once the stack is empty. A guest's text blanked
	// here is neither (the host's own name or title on screen stays).
	if((style & 0xFFFF) == 2 && !blanked){
		wchar *shown = CHud::m_BigMessage[2];
		int i = 0;
		while(i < 127 && s[i] && s[i] == shown[i]) i++;
		if(s[i] != shown[i]) ((float *)ADDR_CHud_BigMessageInUse)[2] = 0.0f;
	}
	setBig(s, style);
}
static void __cdecl SetMsgHook(wchar *s)
{
	tMessage &m = CMessages::BriefMessages[0];
	if(!CCoop::IsGuest() && m.m_pText && m.m_nCoopFor >= 2) s[0] = 0;
	setMsg(s);
}
typedef void (__cdecl *HelpFn)(wchar *, int, int);
static HelpFn setHelp;
// SetHelpMessage: the raw text goes to the other screen (it names its own keys); its number moves on unless the same text
// is set again while it shows (a shop sets its help every frame: the other screen restarted it every frame)
static void HelpNote(const wchar *msg)
{
	bool same = msg && CHud::m_HelpMessage[0] && CHud::m_HelpFor == CCoop::TextFor();
	for(int i = 0; same && i < 255 && (msg[i] || CHud::m_HelpMessageRaw[i]); i++) same = msg[i] == CHud::m_HelpMessageRaw[i];
	if(!same) CHud::m_HelpSeq++;
	CHud::m_HelpFor = CCoop::TextFor();
	// whose screen (0 both, 1 host, 2 guest), as co-op
	if(CCoop::IsHostLinked() && msg && !same){
		char k[64];
		int j = 0;
		for(; j < 63 && msg[j]; j++) k[j] = (char)msg[j];
		k[j] = 0;
		printf("[COOP] help text for %d: %s\n", CHud::m_HelpFor, k);
	}
	int i = 0;
	for(; msg && i < 255 && msg[i]; i++) CHud::m_HelpMessageRaw[i] = msg[i];
	CHud::m_HelpMessageRaw[i] = 0;
}
static void __cdecl
SetHelpHook(wchar *msg, int quick, int forever)
{
	// the hundredth fare's reward (the script notes it in $373 after this text): one count and one reward for both, whoever drove it
	if(msg && CCoop::IsHostLinked() && CVehicle::bAllTaxisHaveNitro && GameScriptKnown() && !*CTheScripts::GetPointerToScriptVariable(373*4)
		&& (CCoop::GuestTaxiCommand() || CCoop::HostAloneCommand()))
		CCoop::textFor = 0;
	else if(CCoop::GuestHelp(msg, quick != 0)) return;
	HelpNote(msg);
	setHelp(msg, quick, forever);
}

// --- payphones (CPhoneInfo::Update): a phone the guest stands by rings for it however far the host's camera is, and the guest takes
// the call from the host's world: the messages are the guest's, no animation or lock on the host's player (the call's end skips the
// host's unlock). VC 1.0: bDisplayingPhoneMessage 0x7030E4, PhoneEnableControlsTimer 0x7030E0, pPhoneDisplayingMessages 0x7030E8,
// bPickingUpPhone 0x7030EC; CPhoneInfo: m_nScriptPhonesMax +4, m_aPhones +8 (0x34 each: pos, 6 messages, pickup start +0x24, entity
// +0x28, state +0x2C, visible +0x30)
typedef void (__thiscall *PhoneFn)(void *);
static PhoneFn phoneUpdate;
static bool guestCall;
static void __fastcall PhoneHook(void *info, void *)
{
	// 0x7030E4 bDisplayingPhoneMessage; 0x7030EC bPickingUpPhone; 0x7030E0 PhoneEnableControlsTimer; 0x7030E8 pPhoneDisplayingMessages
	uint8 &displaying = *(uint8 *)ADDR_bDisplayingPhoneMessage, &picking = *(uint8 *)ADDR_CPhoneInfo_bPickingUpPhone;
	uint32 &timer = *(uint32 *)ADDR_PhoneEnableControlsTimer;
	void *&shown = *(void **)ADDR_pPhoneDisplayingMessages;
	uint32 now = *(uint32 *)ADDR_CTimer_m_snTimeInMilliseconds;	// CTimer::m_snTimeInMilliseconds
	// (the exe's own CTimer clock, compared in the exe's form: it starts at 0 each game, not a NowMs time)
	// never locked the host's player
	if(guestCall && displaying && now > timer){
		guestCall = false;
		shown = nil;
		displaying = 0;
	}
	int n = *(int32 *)((char *)info + 4);
	char *phones = (char *)info + 8;
	for(int i = 0; i < n; i++){
		char *ph = phones + i*0x34;
		if(*(CEntity **)(ph + 0x28) && CCoop::GuestNear(*(CVector *)ph, 30.0f)) *(bool *)(ph + 0x30) = true;
	}
	phoneUpdate(info);
	if(picking || displaying) return;
	for(int i = 0; i < n; i++){
		char *ph = phones + i*0x34;
		CEntity *e = *(CEntity **)(ph + 0x28);
		int32 &state = *(int32 *)(ph + 0x2C);
		if(!e || !*(bool *)(ph + 0x30) || state < 4 || state > 6 || !CCoop::GuestAtPhone(*(CVector *)ph, e->GetForward())) continue;
		guestCall = true;
		printf("[COOP] the guest took the payphone call\n");
		uint32 total = 0;
		for(int m = 0; m < 6; m++){
			wchar *text = ((wchar **)(ph + 0xC))[m];
			if(!text) continue;
			((void (__cdecl *)(wchar *, uint32, uint16))FN_CMessages_AddMessage)(text, 3000, 0);	// CMessages::AddMessage
			textOwner[text] = 2;	// the caller's text
			total += 3000;
		}
		displaying = 1;
		shown = ph;
		timer = now + total;
		if(state == 4) state = 7;	// ONETIME_MESSAGE_SET -> STARTED
		// REPEATED_MESSAGE_STARTED
		else {
			state = 8;
			*(uint32 *)(ph + 0x24) = now;
		}
		break;
	}
}

// --- groups: a follower keeps following the nearer player (CCoop::FollowNearerPlayer, before CPed::UpdateFromLeader), and
// the guest's stand-in, which never fights itself, has its followers go for whom the guest fights (CCoop::LeaderTarget: the leader looks
// like attacking that ped for the call)
typedef void (__thiscall *PedFn)(CPed *);
static PedFn fromLeader;
static void __fastcall FromLeaderHook(CPed *p, void *)
{
	if(p->m_leader) CCoop::FollowNearerPlayer(p);
	CPed *ld = p->m_leader;
	CEntity *t = ld ? CCoop::LeaderTarget(ld) : nil;
	if(!t){
		fromLeader(p);
		return;
	}
	int32 state = ld->m_nPedState;
	CEntity *look = ld->m_pLookTarget;
	ld->m_nPedState = (decltype(ld->m_nPedState))PED_ATTACK;
	ld->m_pLookTarget = t;
	fromLeader(p);
	ld->m_nPedState = (decltype(ld->m_nPedState))state;
	ld->m_pLookTarget = look;
}

// --- a guest's mirror ped out of health (CPed::ProcessControl's SetDie at 0x505D38): its death is the host's; dying here every frame
// screamed every frame (CCoop::MirrorPedDiesHere gives it its health back)
typedef void (__thiscall *SetDieFn)(CPed *, int, float, float);
static SetDieFn setDie;
static void __fastcall SetDieHere(CPed *p, void *, int anim, float delta, float speed)
{
	if(CCoop::IsMirrorPed(p)){
		CCoop::MirrorPedDiesHere(p);
		p->m_fHealth = 100.0f;
		return;
	}
	setDie(p, anim, delta, speed);
}

// --- contacts neither side's physics should take (CCoop::SkipContact: the host's copy of the guest's car is drawn in the past; on the guest
// two things placed from the host). B's bUsesCollision test (+0x51 bit 0) in CPhysical::ProcessCollisionSectorList_SimpleCar (0x4AF445, A at
// [esp], skip to 0x4B0230) and ProcessCollisionSectorList (0x4B119B, A in ebx, B in ecx, next at 0x4B3830)
static bool __cdecl ContactOff(CEntity *a, CEntity *b) { return !(((uint8 *)b)[0x51] & 1) || CCoop::SkipContact(a, b); }
static __declspec(naked) void SimpleContactStub(void) { __asm {
	pushad
	push ebx
	push dword ptr [esp+0x28]	// A: [esp] at the site, past the return address, pushad and B
	call ContactOff
	add esp, 8
	test al, al
	popad
	jz on
	add esp, 4
	push SITE_CPhysical_ProcessCollisionSectorList_SimpleCar_plusF50	// in CPhysical::ProcessCollisionSectorList_SimpleCar (0x4AF2E0)+0xF50
on:	ret } }
static __declspec(naked) void ListContactStub(void) { __asm {
	pushad
	push ecx	// B
	push ebx	// A
	call ContactOff
	add esp, 8
	test al, al
	popad
	mov al, 1	// as the site leaves it
	jz on
	add esp, 4
	push SITE_CPhysical_ProcessCollisionSectorList_plus27C0	// in CPhysical::ProcessCollisionSectorList (0x4B1070)+0x27C0
on:	ret } }

// --- the guest's stand-in shares the host's player info slot (CPlayerPed::GetPlayerInfoForThisPlayerPed, 0x531D40)
typedef void *(__thiscall *InfoFn)(CPed *);
static InfoFn playerInfo;
// &CWorld::Players[0]
static void *__fastcall
PlayerInfoHook(CPed *p, void *)
{
	return CCoop::IsSensor(p) ? (void *)ADDR_CWorld_Players : playerInfo(p);
}

// --- a hooker by the guest's car (CPlayerPed::SetNearbyPedsToInteractWithPlayer: ped in ebx, its objective test at 0x53123C): on the guest
// the host's ped is taken over first (GameGuestSolicit), not given an objective here
// m_objective none
static bool __cdecl
SolicitHere(CPed *p)
{
	return !GameGuestSolicit(p) && *(int32 *)((char *)p + 0x164) == 0;
}
static __declspec(naked) void SolicitStub(void) { __asm {
	pushad
	push ebx
	call SolicitHere
	add esp, 4
	test al, al
	popad
	jnz on
	add esp, 4
	push SITE_CPlayerPed_SetNearbyPedsToInteractWithPlayer_plus2A5	// in CPlayerPed::SetNearbyPedsToInteractWithPlayer (0x530FB0)+0x2A5
on:	ret } }

// --- a random car is not made where the other player sees it nearer than its fade-in distance (CCarCtrl::GenerateOneRandomCar tests the
// camera of the player it makes the car for, CCoop::CarSpawnInOtherView the other's): its last collision test (CWorld::FindObjectsKindaColliding
// at 0x428D1F, on the new car's position) reports a hit
typedef void (__cdecl *KindaFn)(const CVector *, float, bool, int16 *, int16, CEntity **, bool, bool, bool, bool, bool);
static KindaFn kinda;
static void __cdecl SpawnCollideHook(const CVector *pos, float r, bool flat, int16 *n, int16 max, CEntity **list, bool b, bool v, bool p,
	bool o, bool d)
{
	kinda(pos, r, flat, n, max, list, b, v, p, o, d);
	if(*n == 0 && CCoop::CarSpawnInOtherView((CEntity *)((char *)pos - 0x34))) *n = 1;	// the car's matrix position
}

// --- the avatar's gait comes with its player's animation set (CPed::SetMoveAnim, 0x50CD50)
typedef void (__thiscall *MoveAnimFn)(CPed *);
static MoveAnimFn moveAnim;
static void __fastcall MoveAnimHook(CPed *p, void *) { if(!CCoop::AvatarPuppet(p)) moveAnim(p); }

// --- the guest's flamethrower (CShotInfo::Update, 0x5C7E60): a host ped's copy it reaches is set alight by the host (CCoop::GuestFlame
// sends it), not here: fireproof for the update. aShotInfos 0x781710, 100 of 0x2C: start +4, radius +0x1C, source +0x20, in use +0x28
typedef void (__cdecl *ShotFn)(void);
static ShotFn shotUpdate;
#define COOP_SPARED_MAX 64	// peds a blast spares at once (the guest's flame-proof ones)
static void __cdecl ShotHook(void)
{
	static CPed *spared[COOP_SPARED_MAX];
	static bool wasProof[COOP_SPARED_MAX];
	int n = 0;
	CPed *me = CCoop::IsGuest() ? FindPlayerPed() : nil;
	for(int i = 0; me && i < 100; i++){
		char *shot = (char *)ADDR_aShotInfos + i*0x2C;	// aShotInfos
		if(!shot[0x28] || *(CEntity **)(shot + 0x20) != me) continue;
		CVector start = *(CVector *)(shot + 4);
		float radius = *(float *)(shot + 0x1C);
		if(radius < 1.0f) radius = 1.0f;
		CPedPool *pool = CPools::GetPedPool();
		for(int j = pool->GetSize() - 1; j >= 0 && n < COOP_SPARED_MAX; j--){
			CPed *p = pool->GetSlot(j);
			// (a mirror may be fireproof already: GuestFlame first)
			if(!p || p == me || (p->GetPosition() - start).MagnitudeSqr() > 15.0f*15.0f) continue;
			bool spareDone = false;
			for(int k = 0; k < n; k++) spareDone |= spared[k] == p;
			if(spareDone) continue;
			if(CCoop::GuestFlame(p, me, (p->GetPosition() - start).MagnitudeSqr() < radius)){
				wasProof[n] = p->bFireProof;
				p->bFireProof = true;
				spared[n++] = p;
			}
		}
	}
	shotUpdate();
	for(int i = 0; i < n; i++) spared[i]->bFireProof = wasProof[i];
}

// --- shared cheats: a cheat either player types on the keyboard runs in both games (CCoop::CheatTyped
// sends what was typed, CPad::CoopReplayCheat runs it here). A look and the suicide are the typer's own, a car is the host's, made beside
// whoever typed it, and the host's blow-up-cars spares what the guest's game simulates (CCoop::CheatSparesCar). Controller cheats stay local.
// CPad::AddToPCCheatString 0x4ABD20, KeyBoardCheatString 0xA10942 (30, newest first)
typedef void (__thiscall *CheatFn)(void *, char);
static CheatFn pcCheat;
static void __fastcall PcCheatHook(void *pad, void *, char c)
{
	if(CCoop::NameTyping() || CCoop::SettingsTyping()) return;	// a player name with a cheat in it is no cheat
	char *kb = (char *)0xA10942;	// CPad::KeyBoardCheatString
	static bool chatted;	// style-ok: function-static, a chat line was typed since the last letter here
	if(CCoop::ChatOpen()){	// a chat line is text (GameLineCheat runs what is not)
		chatted = true;
		return;
	}
	if(chatted) memset(kb, ' ', 29);	// letters from before the line complete nothing after it
	chatted = false;
	char typed[30];
	typed[0] = c;
	memcpy(typed + 1, kb, 29);
	pcCheat(pad, c);
	if(kb[0] == ' ' && c != ' ') CCoop::CheatTyped(typed);	// a cheat matched (each one blanks the letter that completed it)
}
static const char *const allCheats[] = { "THUGSTOOLS", "PROFESSIONALTOOLS", "NUTTERTOOLS", "PRECIOUSPROTECTION", "ASPIRINE",
	"YOUWONTTAKEMEALIVE", "LEAVEMEALONE", "APLEASANTDAY", "ALOVELYDAY", "ABITDRIEG", "CATSANDDOGS", "CANTSEEATHING", "PANZER",
	"LIFEISPASSINGMEBY", "BIGBANG", "STILLLIKEDRESSINGUP", "FIGHTFIGHTFIGHT", "NOBODYLIKESME", "OURGODGIVENRIGHTTOBEARARMS", "ONSPEED",
	"BOOOOOORING", "WHEELSAREALLINEED", "COMEFLYWITHME", "GRIPISEVERYTHING", "CHASESTAT", "CHICKSWITHGUNS", "ICANTTAKEITANYMORE",
	"GREENLIGHT", "MIAMITRAFFIC", "AHAIRDRESSERSCAR", "IWANTITPAINTEDBLACK", "TRAVELINSTYLE", "THELASTRIDE", "ROCKANDROLLCAR",
	"RUBBISHCAR", "GETTHEREFAST", "BETTERTHANWALKING", "LOOKLIKELANCE", "IWANTBIGTITS", "MYSONISALAWYER", "ILOOKLIKEHILARY",
	"ROCKANDROLLMAN", "ONEARMEDBANDIT", "IDONTHAVETHEMONEYSONNY", "SEAWAYS", "LOADSOFLITTLETHINGS", "HOPINGIRL", "AIRSHIP",
	"FOXYLITTLETHING", "WELOVEOURDICK", "GETTHEREQUICKLY", "GETTHEREVERYFASTINDEED", "GETTHEREAMAZINGLYFAST", "FANNYMAGNET",
	"CHEATSHAVEBEENCRACKED", "CERTAINDEATH", "DEEPFRIEDMARSBARS", "PROGRAMMER" };	// every word the exe runs
bool
GameLineCheat(const char *line)
{
	char *kb = (char *)0xA10942;	// CPad::KeyBoardCheatString as it was when the chat opened: newest first, the chat's key in front
	char typed[30];	// and the line's letters in front of those
	int len = (int)strlen(line);
	if(len >= 29) return false;
	for(int i = 0; i < len; i++) typed[i] = line[len - 1 - i] & ~0x20;	// capitals
	memcpy(typed + len, kb, sizeof(typed) - len);
	for(const char *word : allCheats){
		int n = (int)strlen(word), k = 0;
		while(k < n && typed[k] == word[n - 1 - k]) k++;
		if(k < n || n <= len) continue;	// all of it in the line: that is text
		memcpy(kb, typed + 1, 29);
		pcCheat(CPad::GetPad(0), typed[0]);
		CCoop::CheatTyped(typed);
		return true;
	}
	return false;
}
static const char *const ownCheats[] = { "ICANTTAKEITANYMORE", "STILLLIKEDRESSINGUP", "CHEATSHAVEBEENCRACKED", "LOOKLIKELANCE", "MYSONISALAWYER",
	"LOOKLIKEHILARY", "ROCKANDROLLMAN", "WELOVEOURDICK", "ONEARMEDBANDIT", "IDONTHAVETHEMONEYSONNY",
	"FOXYLITTLETHING", "IWANTBIGTITS" };	// the suicide, the looks
void
CPad::CoopReplayCheat(const char *typed, bool buttons)
{
	if(buttons){
		printf("[COOP] the other player's controller cheat is not run here\n");
		return;
	}
	for(const char *own : ownCheats){
		int n = (int)strlen(own), k = 0;
		while(k < n && typed[k] == own[n - 1 - k]) k++;	// typed is newest first
		if(k == n){
			printf("[COOP] the other player's cheat %s is its own\n", own);
			return;
		}
	}
	char *kb = (char *)0xA10942;	// CPad::KeyBoardCheatString
	memcpy(kb, typed + 1, 29);
	kb[29] = 0;
	pcCheat(CPad::GetPad(0), typed[0]);
}
typedef void (__cdecl *VehCheatFn)(int);
static VehCheatFn vehCheat;
static void __cdecl VehCheatHook(int model)
{
	if(CCoop::IsGuest()){	// the world is the host's: the host's game makes the car, beside whoever typed it
		// 0x55BFC0 CHud::SetHelpMessage; 0x584F30 CText::Get; 0x94B220 TheText
		((void (__cdecl *)(wchar *, bool, bool))FN_CHud_SetHelpMessage)(((wchar *(__thiscall *)(void *, const char *))FN_CText_Get)((void *)0x94B220,
			"CHEAT1"),
			true, false);
		return;
	}
	vehCheat(model);
}
typedef CVector *(__cdecl *CoorsFn)(CVector *);
static CoorsFn playerCoors;
static CVector *__cdecl
CheatCoors(CVector *out)
{
	playerCoors(out);
	*out = CCoop::CheatSpot(*out);
	return out;
}
static bool __cdecl SparesCar(CVehicle *v) { return CCoop::CheatSparesCar(v); }
static __declspec(naked) void BlowUpStub(void) { __asm {
	pushad
	push ecx
	call SparesCar
	add esp, 4
	test al, al
	popad
	jnz spared
	push 0
	call dword ptr [edi+0x80]	// CVehicle::BlowUpCar(nil)
spared:	ret } }

// --- the players' spoken lines (co-op cAudioManager::SetupPedComments/ProcessPed, CCoop::PlayerSaid/AvatarLine): the local player's line goes
// to the other game, whose avatar says it where it stands; neither the avatar nor the host's stand-in for the guest says lines of its own.
// All through cPedComments::Add (0x5DDF10, the queue AudioManager.m_sPedComments at 0x792258): the comment's audio entity names its ped.
struct AsiPedComment { uint32 sample; int32 entity; CVector pos; float dist; uint8 volume; int8 timeout; uint8 pad[2]; };
typedef void (__thiscall *CommentAddFn)(void *, AsiPedComment *);
static CommentAddFn commentAdd;
static bool avatarSays;
static CEntity *CommentPed(const AsiPedComment *c)
{
	if(c->entity < 0 || c->entity >= 250) return nil;
	char *e = (char *)ADDR_AudioManager + 0x1F10 + c->entity*40;	// AudioManager.m_asAudioEntities[i]: type +0, entity +4
	CEntity *ent = *(int32 *)e == 0 ? *(CEntity **)(e + 4) : nil;	// AUDIOTYPE_PHYSICAL
	return ent && ent->IsPed() ? ent : nil;
}
static void __fastcall CommentAddHook(void *q, void *, AsiPedComment *c)
{
	// AudioManager (0x78D718) + 0x4B40: the this of cPedComments::Add's caller at 0x5EB509 (add ebp, 0x4B40)
	if(q == (void *)ADDR_cPedComments && !avatarSays && CCoop::IsLinked()){
		CEntity *p = CommentPed(c);
		// the avatar's lines come from the other game
		if(p && (CCoop::IsProxy(p) || ((CPed *)p)->IsPlayer() && p != FindPlayerPed())) return;
		if(p && p == FindPlayerPed()) CCoop::PlayerSaid(p, c->sample);
	}
	commentAdd(q, c);
}
// The speaker's skin's own voice for the player's lines (CCoop::VoiceOf/VoiceRead): cSampleManager::LoadPedComment reads the game's line
// into the slot it fills as ever, then the skin's line takes its place from a buffer of that slot's own, its size in the sample table
// until the line loads again. The speaker is the comment queue's first (what cPedComments::Process loads).
typedef bool (__thiscall *PedCommentFn)(void *, uint32);
static PedCommentFn pedCommentOrig;
enum { PLAYER_LINE_FIRST = 8694, PLAYER_LINE_LAST = 9940, PED_SLOTS = 7 };
static void *voiceBuf[PED_SLOTS];
static uint32 voiceCap[PED_SLOTS];
static uint32 gameSize[PLAYER_LINE_LAST - PLAYER_LINE_FIRST + 1];	// the game's own size of a line a skin's replaced (0: as the game's)
static CEntity *CommentSpeaker(uint32 sample)
{
	// cPedComments: the queues [2][20] (28 bytes each), the order lists [2][20] at +1120, the counts [2] at +1160, the active queue at +1162
	char *pc = (char *)ADDR_cPedComments;
	uint8 active = *(uint8 *)(pc + 1162);
	if(active > 1 || !*(uint8 *)(pc + 1160 + active)) return nil;
	const AsiPedComment *head = (const AsiPedComment *)pc + active*20 + *(uint8 *)(pc + 1120 + active*20);
	return head->sample == sample ? CommentPed(head) : nil;
}
static bool __fastcall PedCommentHook(void *sm, void *, uint32 n)
{
	bool line = n >= PLAYER_LINE_FIRST && n <= PLAYER_LINE_LAST;
	uint32 *entry = (uint32 *)((char *)sm + 0x15C + n*20);	// m_aSamples[n]: offset, size, ...
	if(line && gameSize[n - PLAYER_LINE_FIRST]){
		entry[1] = gameSize[n - PLAYER_LINE_FIRST];
		gameSize[n - PLAYER_LINE_FIRST] = 0;
	}
	uint8 slot = *(uint8 *)ADDR_nCurrentPedSlot;
	if(!pedCommentOrig(sm, n)) return false;
	if(!line || slot >= PED_SLOTS) return true;
	// one copy of the line loaded: another slot may hold it in the other voice
	int32 *slotSfx = (int32 *)ADDR_nPedSlotSfx;
	for(int i = 0; i < PED_SLOTS; i++) if(i != slot && slotSfx[i] == (int32)n) slotSfx[i] = -1;
	int voice = CCoop::VoiceOf(CommentSpeaker(n));
	int32 size = voice ? CCoop::VoiceRead(voice, n, &voiceBuf[slot], &voiceCap[slot]) : -1;
	if(size <= 0) return true;
	gameSize[n - PLAYER_LINE_FIRST] = entry[1];
	entry[1] = (uint32)size;
	((uint32 *)ADDR_nPedSlotSfxAddr)[slot] = (uint32)(uintptr_t)voiceBuf[slot];
	printf("[COOP] voice: line %u in the skin's voice (%d bytes)\n", n, size);
	return true;
}
// The PC game's hush after any comment said (cPedComments::Process 0x5DDB00: m_bDelay, this + 0x48B, loads nothing for 6 s) holds back
// the players' lines too, so they were all but never heard: with a player's line at the queue's head the hush is lifted.
// Queue at this: 2 x 20 comments of 28 bytes, order lists at +0x460 (20 each), counts at +0x488, the active queue +0x48A.
typedef void (__thiscall *CommentsProcessFn)(void *);
static CommentsProcessFn commentsProcess;
static void __fastcall CommentsProcessHook(void *q, void *)
{
	uint8 *b = (uint8 *)q;
	uint8 active = b[0x48A];
	if(active < 2 && b[0x488 + active]){
		uint8 first = b[0x460 + active*20];
		uint32 n = *(uint32 *)(b + (active*20 + first)*28);
		if(first < 20 && n >= PLAYER_LINE_FIRST && n <= PLAYER_LINE_LAST) b[0x48B] = 0;
	}
	commentsProcess(q);
}
static void AvatarSpeaks(void)
{
	int32 line = CCoop::AvatarLine();
	if(line < 0 || line > PLAYER_LINE_LAST) return;	// (from the wire: the player's lines end the sample table, one past would read outside it)
	CPedPool *pool = CPools::GetPedPool();
	for(int i = pool->GetSize() - 1; i >= 0; i--){
		CPed *p = pool->GetSlot(i);
		if(!p || !CCoop::IsProxy(p)) continue;
		int32 ent = *(int32 *)((char *)p + 0x64);	// m_audioEntityId
		if(ent < 0) return;
		AsiPedComment c = {};
		c.sample = line;
		c.entity = ent;
		c.pos = p->GetPosition();
		c.dist = (c.pos - TheCamera.GetPosition()).Magnitude();
		if(c.dist >= 40.0f) return;	// PED_COMMENT_MAX_DIST
		// ComputeVolume, PED_COMMENT_VOLUME
		c.volume = ((uint8 (__thiscall *)(void *, uint8, float, float))FN_cAudioManager_ComputeVolume)((void *)ADDR_AudioManager, 127, 40.0f, c.dist);
		c.timeout = 10;
		if(!c.volume) return;
		// the audio manager's comment queue, as above
		avatarSays = true;
		commentAdd((void *)ADDR_cPedComments, &c);
		avatarSays = false;
		printf("[COOP] the avatar says line %d, %.0f m away\n", line, c.dist);
		return;
	}
}

// --- the other player's avatar and the host's peds' mirrors step and dive away from nothing (CPed::SetEvasiveStep 0x4F7170 and
// SetEvasiveDive 0x4F6A20: CCoop::IsProxy/IsMirrorPed return early; the avatar moves only as its player does, a mirror as the host's ped);
// a guest-owned ped's evasion is logged (CCoop::OwnedPedEvades)
typedef void (__thiscall *EvadeFn)(CPed *, CPhysical *, uint8);
static EvadeFn evadeStep, evadeDive;
static void __fastcall
EvadeStepHook(CPed *p, void *, CPhysical *from, uint8 t)
{
	CCoop::OwnedPedEvades(p, from, "step");
	if(!CCoop::IsProxy(p) && !CCoop::IsMirrorPed(p)) evadeStep(p, from, t);
}
static void __fastcall
EvadeDiveHook(CPed *p, void *, CPhysical *from, uint8 t)
{
	CCoop::OwnedPedEvades(p, from, "dive");
	if(!CCoop::IsProxy(p) && !CCoop::IsMirrorPed(p)) evadeDive(p, from, t);
}

// --- the pillion's free aim (coop_game.cpp PillionAim, shared, runs here; the engine side is this): the aim IK (CPed::AimGun's two
// CPedIK::PointGunInDirection calls, 0x50B44A the player's, 0x50B478 the others': GameSeatAim before, SeatAimArm after, the avatar's
// pitch its player's), the mouse camera while riding pillion armed (co-op's Process_FollowCar_SA under CCoop::GunnerCam: here an orbit
// round the bike written over the string camera's result, CCam::Process called at 0x46C7A3), and the crosshair right of and above the rider
bool GamePillionCam(void);	// coop_game.cpp
void CoopLegsTurned(float a);	// coop_game.cpp
typedef bool (__thiscall *PointGunFn)(void *, float, float);
static PointGunFn pointGun;
static bool __fastcall PointGunHook(void *ik, void *, float yaw, float pitch)
{
	CPed *p = *(CPed **)ik;	// CPedIK::m_ped
	if(!p->IsPlayer() && CCoop::IsProxy(p)) pitch = CCoop::AvatarAimPitch();
	GameSeatAim(p, yaw, pitch);
	bool r = pointGun(ik, yaw, pitch);
	GameSeatAimArm(p);
	return r;
}
// the leg turn of a player walking aslant under the mouse camera: CPed::CalculateNewVelocity turns both thighs, the local player's alone
typedef RtQuat *(__cdecl *QuatTurnFn)(RtQuat *, const RwV3d *, float, int);
static QuatTurnFn legTurn;
static RtQuat *__cdecl LegTurnHook(RtQuat *q, const RwV3d *axis, float deg, int op)
{
	CoopLegsTurned(DEGTORAD(deg));
	return legTurn(q, axis, deg, op);
}
typedef void (__thiscall *CamProcFn)(CCam *);
static CamProcFn camProc;
static bool pcOn;
static CVehicle *aimCar;	// the car and side (GameSeatSide) of the last aim
static int aimSide;
static float pcRel, pcPitch;	// the camera's heading off the bike's nose (left positive), its pitch (down positive)
// the fire truck's cannon by mouse: the gunner's mouse turns it (within the exe's own up and down limits) and the camera looks along it.
// A driver aims while it sprays; a passenger from any move of its mouse. Let go, the view swings back behind the truck by itself
enum { HOSE_KEEP_DRIVER = 1000, HOSE_KEEP_PASSENGER = 3000 };	// ms the camera stays on the cannon after the last aim
constexpr float HOSE_UD_MIN = 0.05f, HOSE_UD_MAX = 0.3f;	// CAutomobile::FireTruckControl's own (0x699E40, 0x699E44)
static CVehicle *hoseCar;	// the truck whose cannon this player aims now
static uint32 hoseUntil;
static float hoseEase;	// 0..1: the turn onto the cannon's line, not a cut
bool CannonAimed(CVehicle *v) { return v && v == hoseCar; }
static bool HoseAims(CCam *c, CVehicle *v)
{
	if(!v || !CCoop::IsLinked() || v->GetModelIndex() != COOP_MODEL_FIRETRUCK || !CCoop::LocalWorksGun(v)) return false;
	CPad *pad = CPad::GetPad(0);
	if(pad->ArePlayerControlsDisabled() || CCutsceneMgr::IsRunning() || CCutsceneMgr::IsCutsceneProcessing()) return false;
	if(c->Mode != CCam::MODE_CAM_ON_A_STRING || !TheCamera.m_bLookingAtPlayer || TheCamera.pToGarageWeAreIn
	   || TheCamera.m_bWideScreenOn) return false;
	// the look keys keep their view (and a passenger's drive-by out of the window)
	typedef bool (__thiscall *LookFn)(CPad *);
	if(((LookFn)FN_CPad_GetLookLeft)(pad) || ((LookFn)FN_CPad_GetLookRight)(pad) || ((LookFn)FN_CPad_GetLookBehindForCar)(pad)) return false;
	bool drives = CCoop::LocalPlayerDrives(v);
	CMouseControllerState &m = CPad::NewMouseControllerState;
	float my = *(float *)((char *)&m + 0xC);	// up positive
	uint32 now = CTimer::GetTimeInMilliseconds();
	if(pad->GetCarGunFired() || (!drives && (m.x != 0.0f || my != 0.0f)))
		hoseUntil = now + (drives ? HOSE_KEEP_DRIVER : HOSE_KEEP_PASSENGER);
	else if(v != hoseCar) return false;
	return (int32)(hoseUntil - now) > 0;
}
static void HoseCam(CCam *c, CVehicle *v)
{
	if(!HoseAims(c, v)){
		if(hoseCar) printf("[COOP] cannon camera off\n");
		hoseCar = nil;
		return;
	}
	if(v != hoseCar){
		hoseEase = 0.0f;
		printf("[COOP] cannon camera on: the mouse aims the cannon\n");
	}
	hoseCar = v;
	hoseEase = Min(hoseEase + 0.04f*CTimer::GetTimeStep(), 1.0f);
	CAutomobile *a = (CAutomobile *)v;
	CMouseControllerState &m = CPad::NewMouseControllerState;
	float my = *(float *)((char *)&m + 0xC);	// up positive
	float k = 0.0025f*c->FOV/70.0f;
	a->m_fCarGunLR = CGeneral::LimitRadianAngle(a->m_fCarGunLR + m.x*k);	// right positive
	a->m_fCarGunUD = Clamp(a->m_fCarGunUD + my*k, HOSE_UD_MIN, HOSE_UD_MAX);
	float yaw = v->GetForward().Heading() - a->m_fCarGunLR;
	float was = c->Front.Heading();
	yaw = was + CGeneral::LimitRadianAngle(yaw - was)*hoseEase;
	float down = 0.35f - a->m_fCarGunUD;	// from above the truck, so the water's arc and where it lands are in view
	CVector front(-Sin(yaw)*Cos(down), Cos(yaw)*Cos(down), -Sin(down));
	CVector target = v->GetPosition() + CVector(0.0f, 0.0f, 2.2f);
	CVector src = target - front*9.0f;
	CColPoint cp;
	CEntity *hit = nil;
	CWorld::pIgnoreEntity = v;
	if(CWorld::ProcessLineOfSight(target, src, cp, hit, true, false, false, false, false, false, false, true))
		src = cp.point + front*0.3f;
	CWorld::pIgnoreEntity = nil;
	src = c->Source + (src - c->Source)*hoseEase;
	CVector right = CrossProduct(front, CVector(0.0f, 0.0f, 1.0f));
	right.Normalise();
	c->Front = front;
	c->Source = src;
	c->Up = CrossProduct(right, front);
	AsiAt<CVector>(c, 0x120) = src + front*20.0f;	// m_cvecTargetCoorsForFudgeInter, as the pillion's below
}
static void __fastcall CamProcHook(CCam *c, void *)
{
	camProc(c);
	CVehicle *v = FindPlayerVehicle();
	if(c != &TheCamera.Cams[TheCamera.ActiveCam] || !v || !GamePillionCam()){
		if(pcOn) printf("[COOP] pillion camera off\n");
		pcOn = false;
		if(c == &TheCamera.Cams[TheCamera.ActiveCam]) HoseCam(c, v);
		return;
	}
	hoseCar = nil;
	int side = GameSeatSide();
	if(!pcOn){
		// a car passenger looks out of its window, and at its next aim from the same seat where it last aimed
		if(!side || v != aimCar || side != aimSide){
			pcRel = side*HALFPI;
			pcPitch = 0.15f;
		}
		aimCar = v;
		aimSide = side;
		printf("[COOP] pillion camera on: the mouse turns it\n");
	}
	pcOn = true;
	CMouseControllerState &m = CPad::NewMouseControllerState;
	float my = *(float *)((char *)&m + 0xC);
	float k = 0.0025f*c->FOV/70.0f;
	// no aim behind the rider (PILLION_ARC, 135 degrees each side, shot at the edge beyond): the camera stops where the crosshair,
	// a little right of the middle, reaches that edge
	float chair = DEGTORAD((COOP_PILLION_CHAIR_X - 0.5f)*1.8f*0.5f*c->FOV*CDraw::GetAspectRatio());
	// a car window's arc (20 to 160 degrees off the nose on its side, SeatArc) likewise
	if(side > 0) pcRel = Clamp(pcRel - m.x*k, DEGTORAD(25.0f) + chair, DEGTORAD(155.0f) + chair);
	else if(side < 0) pcRel = Clamp(pcRel - m.x*k, DEGTORAD(-155.0f) + chair, DEGTORAD(-25.0f) + chair);
	else pcRel = Clamp(pcRel - m.x*k, DEGTORAD(-130.0f) + chair, DEGTORAD(130.0f) + chair);
	float pcYaw = v->GetForward().Heading() + pcRel;
	pcPitch = Clamp(pcPitch - my*k, -0.35f, 0.9f);	// down positive: the mouse up looks up
	CVector front(-Sin(pcYaw)*Cos(pcPitch), Cos(pcYaw)*Cos(pcPitch), -Sin(pcPitch));
	// above the rider's head: the crosshair, a little above the middle, clears it
	CVector target = v->GetPosition() + CVector(0.0f, 0.0f, 1.7f);
	CVector src = target - front*5.5f;
	CColPoint cp;
	CEntity *hit = nil;
	CWorld::pIgnoreEntity = v;
	if(CWorld::ProcessLineOfSight(target, src, cp, hit, true, false, false, false, false, false, false, true))
		src = cp.point + front*0.3f;
	CWorld::pIgnoreEntity = nil;
	CVector right = CrossProduct(front, CVector(0.0f, 0.0f, 1.0f));
	right.Normalise();
	c->Front = front;
	c->Source = src;
	c->Up = CrossProduct(right, front);
	// m_cvecTargetCoorsForFudgeInter: CCamera::Process looks there instead of Front when it moved the camera off a wall
	// (m_bMoveCamToAvoidGeom), and the string camera's was the bike, lower: the view sat below the aim
	AsiAt<CVector>(c, 0x120) = src + front*20.0f;
}
static void PillionCrosshair(void)
{
	if(!GamePillionAiming()) return;
	// drawn still at the aim's spot, not at the barrel's hit (the bike's bounce and the pose's sway move that): the shots go there while
	// the barrel is near it (GamePillionShotTarget). The audit below logs where the barrel hits
	float cx = SCREEN_WIDTH*COOP_PILLION_CHAIR_X, cy = SCREEN_HEIGHT*COOP_PILLION_CHAIR_Y;
	CPed *me = FindPlayerPed();
	CVector from = me->GetPosition() + CVector(0.0f, 0.0f, 0.5f), to;
	if(GamePillionShotTarget(me, from, to, 60.0f)){
		CColPoint cp;
		CEntity *hit = nil;
		CWorld::pIgnoreEntity = FindPlayerVehicle();
		if(CWorld::ProcessLineOfSight(from, to, cp, hit, true, true, false, true, false, false, false, true)) to = cp.point;
		CWorld::pIgnoreEntity = nil;
		RwV3d in = { to.x, to.y, to.z }, out;
		float w, h;
		// unnamed function, called by CClouds::Render and CParticle::Render and CPointLights::RenderFogEffect
		if(((bool (__cdecl *)(const RwV3d &, RwV3d *, float *, float *, bool))FN_CSprite_CalcScreenCoors)(in, &out, &w, &h, false)){
			static uint32 said;
			uint32 now = CTimer::GetTimeInMilliseconds();
			if(now - said > 1000){
				CCam &c = TheCamera.Cams[TheCamera.ActiveCam];
				CVector f = c.Source + c.Front*50.0f;
				RwV3d fi = { f.x, f.y, f.z }, fo;
				// unnamed function, called by CClouds::Render and CParticle::Render and CPointLights::RenderFogEffect
				((bool (__cdecl *)(const RwV3d &, RwV3d *, float *, float *, bool))FN_CSprite_CalcScreenCoors)(fi, &fo, &w, &h, false);
				printf("[COOP] pillion camera front on screen at %.2f %.2f, fov %.1f, aspect %.2f, screen %d %d\n",
					fo.x/SCREEN_WIDTH, fo.y/SCREEN_HEIGHT, c.FOV, CDraw::GetAspectRatio(), (int)SCREEN_WIDTH, (int)SCREEN_HEIGHT);
				said = now; printf("[COOP] pillion crosshair at %.2f %.2f of the screen (the aim's spot %.2f %.2f), %.0f m\n",
					out.x/SCREEN_WIDTH, out.y/SCREEN_HEIGHT, COOP_PILLION_CHAIR_X, COOP_PILLION_CHAIR_Y, (to - from).Magnitude()); }
		}
	}
	float hx = SCREEN_SCALE_X(32.0f*0.4f), hy = SCREEN_SCALE_Y(32.0f*0.4f);
	CRect r(cx - hx, cy - hy, cx + hx, cy + hy);
	CRGBA white(255, 255, 255, 255);
	// CHud::Sprites[HUD_SITEM16].Draw
	((void (__thiscall *)(void *, const CRect &, const CRGBA &))FN_CSprite2d_Draw_rect_rgba)((void *)(0xA10744 + 64*4), r, white);
}

// --- mirror peds and the avatar think nothing of their own (CCivilianPed/CCopPed/CEmergencyPed::ProcessControl, CPed::ProcessObjective,
// SetFlee, ReactToAttack): the host's ped (or the other player) moves them, their own AI walked them off while the network set them back
// (the guest's peds slid). CivilianAI's call (0x4EAD03) after IsPedInControl; the cop's and medic's ProcessControl through their vtable slot 8
// (0x691CE4 cop, 0x691D78 medic): CPed::ProcessControl only for a copy
static bool Puppet(CPed *p) { return CCoop::IsMirrorPed(p) || CCoop::IsProxy(p); }
typedef void (__thiscall *PedFn)(CPed *);
static PedFn civilianAI, copControl, medicControl;
static void __fastcall CivilianAIHook(CPed *p) { if(!Puppet(p)) civilianAI(p); }
// CPed::ProcessControl: the first call of the CCopPed (0x4ECCC0), CEmergencyPed (0x4EA510) and CPlayerPed (0x537270) ProcessControl slots
static void __fastcall
CopControlHook(CPed *p)
{
	if(CCoop::IsMirrorPed(p)) ((PedFn)FN_CPed_ProcessControl)(p); else copControl(p);
}
// CPed::ProcessControl: the first call of the CCopPed (0x4ECCC0), CEmergencyPed (0x4EA510) and CPlayerPed (0x537270) ProcessControl slots
static void __fastcall
MedicControlHook(CPed *p)
{
	if(CCoop::IsMirrorPed(p)) ((PedFn)FN_CPed_ProcessControl)(p); else medicControl(p);
}
// SetFlee(CEntity *, int) 0x4FB820, (const CVector2D &, int) 0x4FBA90
typedef void (__thiscall *FleeFn)(CPed *, const void *, int);
static FleeFn fleeEntity, fleeSpot;
static void __fastcall
FleeEntityHook(CPed *p, void *, const void *from, int t)
{
	if(!Puppet(p)) fleeEntity(p, from, t);
}
static void __fastcall FleeSpotHook(CPed *p, void *, const void *from, int t) { if(!Puppet(p)) fleeSpot(p, from, t); }
static PedFn processObjective;
static void __fastcall ObjectiveHook(CPed *p)
{
	if(!CCoop::IsGuest() && CCoop::IsMirrorPed(p)) return;	// the host's copy of a guest-run ped follows no order here
	// m_objective: only the car entries and exits the mirror code gives run (ENTER_CAR_AS_DRIVER/PASSENGER, LEAVE_CAR)
	int obj = p->m_objective;
	if(Puppet(p) && obj != 18 && obj != 17 && obj != 16) return;
	// a copy of a cop gets out when the host's does, not when its car's copy has come to rest
	CVehicle *still = nil;
	CVector speed;
	if(obj == 16 && CCoop::IsMirrorPed(p) && p->m_nPedType == PEDTYPE_COP && p->bInVehicle && p->m_pMyVehicle){
		still = p->m_pMyVehicle;
		speed = still->m_vecMoveSpeed;
		still->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
	}
	// the guest's avatar is a civilian by type only: a civilian script ped sent to drive the car it drives jacks it, as it would the player
	CPed *avatar = nil;
	CVehicle *car = p->m_carInObjective;
	// PEDTYPE_SPECIAL for the step
	if(car && car->pDriver && CCoop::IsProxy(car->pDriver) && car->pDriver->m_nPedType == p->m_nPedType){
		avatar = car->pDriver;
		avatar->m_nPedType = 21;
	}
	processObjective(p);
	if(avatar) avatar->m_nPedType = PEDTYPE_CIVMALE;
	if(still) still->m_vecMoveSpeed = speed;
}
// a copy of a ped getting out on the other side gets out here too: its car's speed and the room beside the door were judged there (CPed::SetExitCar)
static bool exitCopy;
typedef void (__thiscall *ExitCarFn)(CPed *, CVehicle *, uint32);
static ExitCarFn setExitCar;
static void __fastcall SetExitCarHook(CPed *p, void *, CVehicle *v, uint32 door)
{
	exitCopy = CCoop::IsGuest() && CCoop::IsMirrorPed(p);
	setExitCar(p, v, door);
	exitCopy = false;
}
typedef bool (__thiscall *CanExitFn)(CVehicle *, bool);
static CanExitFn canPedExitCar;
static bool __fastcall CanPedExitCarHook(CVehicle *v, void *, bool b) { return exitCopy || canPedExitCar(v, b); }
static __declspec(naked) void RoomStub(void) { __asm {	// at 0x516FA8, `call [edi+0x8c]`: CVehicle::IsRoomForPedToLeaveCar(door, nil)
	cmp exitCopy, 0
	jne yes
	jmp dword ptr [edi+0x8C]
yes:
	mov al, 1
	ret 8 } }
// the bus the guest drives collects fares too: its driver here is the avatar (ProcessObjective; IsDriver(player) at 0x51D50F)
typedef bool (__thiscall *IsDriverFn)(CVehicle *, CPed *);
static IsDriverFn busDriver;
static bool __fastcall
BusDriverHook(CVehicle *v, void *, CPed *player)
{
	return busDriver(v, player) || CCoop::IsHostLinked() && CCoop::IsPlayersCar(v);
}
// car entry's align step (CPed::PedAnimAlignCB 0x51B3A0): a copy of a ridden bike is jacked, not kicked up (the guest keeps its copies
// abandoned), and the avatar at a wheel is jacked the quick way, as a stranger is (it is a mission char)
typedef void (__cdecl *AnimCBFn)(void *, void *);
static AnimCBFn alignCB;
static void __cdecl AlignHook(void *assoc, void *arg)
{
	CPed *ped = (CPed *)arg;
	CVehicle *v = ped ? ped->m_pMyVehicle : nil;
	bool ridden = v && v->IsBike() && v->pDriver && CCoop::IsMirror(v) && v->GetStatus() == STATUS_ABANDONED;
	CPed *avatar = v && v->pDriver && CCoop::IsProxy(v->pDriver) ? v->pDriver : nil;
	uint8 was = avatar ? avatar->CharCreatedBy : 0;
	if(ridden) v->SetStatus(STATUS_PHYSICS);
	if(avatar) avatar->CharCreatedBy = 1;	// RANDOM_CHAR
	alignCB(assoc, arg);
	if(avatar) avatar->CharCreatedBy = was;
	if(ridden && v->GetStatus() == STATUS_PHYSICS) v->SetStatus(STATUS_ABANDONED);
}
typedef void (__thiscall *ReactFn)(CPed *, CEntity *);
static ReactFn reactToAttack;
static void __fastcall ReactHook(CPed *p, void *, CEntity *e) { if(!Puppet(p)) reactToAttack(p, e); }

// --- the avatar's minigun barrels (CPed::Render draws them for a CPlayerPed only: m_pMinigunTopAtomic): CPed::Render 0x4FE0F0 (slot 13 of every
// ped vtable), after it the avatar's MINIGUN2 (294) on its weapon's frame, turned as CPed::Render turns the player's, spun by AvatarMinigun's speed
float GameAvatarMinigunSpin(void);	// coop_game.cpp
typedef void (__thiscall *RenderFn)(CPed *);
static RenderFn pedRender;
static void *mgTop;
static float mgAngle;
static void __fastcall PedRenderHook(CPed *p)
{
	if(!p->m_rwObject) return;	// an undressed avatar seated on a bike has no clump while its model reloads
	pedRender(p);
	char *w = (char *)p->m_pWeaponModel;
	if(!w || p->m_wepModelID != 290 || !CCoop::IsProxy(p)) return;
	if(!mgTop){
		if(!CStreaming::HasModelLoaded(294)){
			CStreaming::RequestModel(294, STREAMFLAGS_DONT_REMOVE);
			return;
		}
		void *mi = CModelInfo::GetModelInfo(294);
		mgTop = ((void *(__thiscall *)(void *))(*(void ***)mi)[3])(mi);	// CreateInstance(void)
		if(!mgTop) return;
		printf("[COOP] the avatar's minigun barrels made\n");
	}
	// RwFrame modelling matrices: right, up, at, pos (4 floats each)
	float *M = (float *)(*(char **)(w + 4) + 0x10), *T = (float *)(*(char **)((char *)mgTop + 4) + 0x10);
	mgAngle += GameAvatarMinigunSpin() * CTimer::GetTimeStep();
	if(mgAngle > 6.2831853f) mgAngle -= 6.2831853f;
	// L = Rotate(4.477, -29.731, -1.064 degrees) * RotateX(spin), at (0.829, -0.001, 0.226) (CPed::Render's, vecTestTemp -1)
	float x = 4.477f*0.0174533f, y = -29.731f*0.0174533f, z = -1.064f*0.0174533f;
	float cX = cosf(x), sX = sinf(x), cY = cosf(y), sY = sinf(y), cZ = cosf(z), sZ = sinf(z);
	// CMatrix::SetRotate's columns
	float R[3][3] = { { cZ*cY - sZ*sX*sY, cZ*sX*sY + sZ*cY, -sY*cX }, { -sZ*cX, cZ*cX, sX },
		{ sZ*sX*cY + cZ*sY, sZ*sY - cZ*sX*cY, cX*cY } };
	float ca = cosf(mgAngle), sa = sinf(mgAngle);
	float S[3][3] = { { 1, 0, 0 }, { 0, ca, sa }, { 0, -sa, ca } };	// SetRotateX's columns
	float Lc[3][3];
	for(int c = 0; c < 3; c++) for(int r = 0; r < 3; r++) Lc[c][r] = R[0][r]*S[c][0] + R[1][r]*S[c][1] + R[2][r]*S[c][2];
	float off[3] = { 0.829f, -0.001f, 0.226f };
	for(int c = 0; c < 3; c++) for(int r = 0; r < 3; r++) T[c*4 + r] = M[r]*Lc[c][0] + M[4 + r]*Lc[c][1] + M[8 + r]*Lc[c][2];
	for(int r = 0; r < 3; r++) T[12 + r] = M[12 + r] + M[r]*off[0] + M[4 + r]*off[1] + M[8 + r]*off[2];
	((uint32 *)T)[3] = ((uint32 *)M)[3];	// the flags
	((void *(__cdecl *)(void *))FN_RwFrameUpdateObjects)(*(void **)((char *)mgTop + 4));	// RwFrameUpdateObjects
	(*(void *(__cdecl **)(void *))((char *)mgTop + 0x48))(mgTop);	// RpAtomicRender: its render callback
}

// --- wasted or busted, the clock runs on (CGameLogic::Update: its PassTime(720) left out while linked; both players share the clock).
// VC 1.0 has PassTime in line there: its two CClock::SetGameClock calls (0x42BD71 wasted, 0x42C155 busted)
typedef void (__cdecl *ClockFn)(uint8, uint8);
static ClockFn setGameClock;
static void __cdecl RespawnClockHook(uint8 h, uint8 m)
{
	if(CCoop::IsLinked()){	// the in-line PassTime counted a day already when the 12 hours crossed midnight (CStats::DaysPassed, 0x97F1F4)
		if(h < CClock::GetHours()) (*(int32 *)0x97F1F4)--;	// CStats::DaysPassed
		printf("[COOP] wasted or busted: the clock runs on (no 12 hours passed)\n");
		return;
	}
	setGameClock(h, m);
}

// --- the guest's world is the host's copy (CPed::CanBeDeleted*, CreateDeadPed*, CWorld::RemoveFallenPeds, COnscreenTimerEntry::Process,
// CDarkel::Update, CClock::Update), the host's copy of the guest's car is the guest's (CWorld::ClearExcitingStuffFromArea, CAutomobile::VehicleDamage,
// HydraulicControl), the guest's own player sits in for its stand-in (CPed::KillCharOnFootArmed, CTheScripts::IsPlayerStopped), and the lights and the
// airport's planes run off one clock (CTrafficLights, CPlane::UpdatePlanes: CCoop::SyncedMs)
typedef bool (__thiscall *BoolPedFn)(CPed *);
static BoolPedFn canBeDeleted, canBeDeletedInVeh;
static bool __fastcall CanBeDeletedHook(CPed *p) { return !CCoop::IsGuest() && canBeDeleted(p); }
static bool __fastcall CanBeDeletedInVehHook(CPed *p) { return !CCoop::IsGuest() && canBeDeletedInVeh(p); }
static PedFn deadPedMoney, deadPedWeapons;
static void __fastcall DeadPedMoneyHook(CPed *p) { if(!CCoop::IsGuest()) deadPedMoney(p); }
static void __fastcall DeadPedWeaponsHook(CPed *p) { if(!CCoop::IsGuest()) deadPedWeapons(p); }
typedef void (__cdecl *VoidFn)(void);
static VoidFn removeFallenPeds, updatePlanes;
static void __cdecl RemoveFallenPedsHook(void)
{
	if(!CCoop::IsGuest()){
		removeFallenPeds();
		return;
	}
	// a copy that fell through the map is put back on a path, never removed under the mirror table
	CPedPool *pool = CPools::GetPedPool();
	static CPed *kept[160];
	int n = 0;
	for(int i = pool->GetSize() - 1; i >= 0 && n < 160; i--){
		CPed *p = pool->GetSlot(i);
		if(p && p->CharCreatedBy == 1 && p->GetPosition().z < -100.0f){
			p->CharCreatedBy = 2;
			kept[n++] = p;
		}
	}
	removeFallenPeds();
	while(n) kept[--n]->CharCreatedBy = 1;
}
typedef void (__cdecl *ClearAreaFn)(const CVector &, float, uint8);
static ClearAreaFn clearExciting;
static void __cdecl ClearExcitingHook(const CVector &at, float r, uint8 b)
{
	CVehicle *keep = nil;
	uint8 was = 0;
	if(CCoop::IsHostLinked()){
		CVehiclePool *pool = CPools::GetVehiclePool();
		for(int i = pool->GetSize() - 1; i >= 0 && !keep; i--){
			CVehicle *v = pool->GetSlot(i);
			if(v && CCoop::IsGuestCar(v)) keep = v;
		}
		// MISSION_VEHICLE: a script's CLEAR_AREA leaves the guest's car alone, as the host's own
		if(keep){
			was = keep->VehicleCreatedBy;
			keep->VehicleCreatedBy = 2;
		}
	}
	// The host's wasted/busted restart clears the whole world (CGameLogic::Update: radius 4000 around the host): linked, the guest still
	// stands in it and saw every ped and car near it vanish. What is within the mirror range of the guest stays (made mission entities for
	// the call, as the guest's car above); a script's CLEAR_AREA (a small radius) clears as before
	static CPed *peds[256];	// style-ok: function-static, scratch, refilled every call
	static CVehicle *cars[256];	// style-ok: function-static, scratch, refilled every call
	static uint8 pedWas[256], carWas[256];	// style-ok: function-static, scratch, refilled every call
	int np = 0, nc = 0;
	if(CCoop::IsHostLinked() && r >= 1000.0f){
		CPedPool *pp = CPools::GetPedPool();
		for(int i = pp->GetSize() - 1; i >= 0 && np < 256; i--){
			CPed *p = pp->GetSlot(i);
			if(p && p->CharCreatedBy != 2 && CCoop::GuestNear(p->GetPosition(), 160.0f)){
				pedWas[np] = p->CharCreatedBy;
				p->CharCreatedBy = 2;
				peds[np++] = p;
			}
		}
		CVehiclePool *vp = CPools::GetVehiclePool();
		for(int i = vp->GetSize() - 1; i >= 0 && nc < 256; i--){
			CVehicle *v = vp->GetSlot(i);
			if(v && v->VehicleCreatedBy != 2 && CCoop::GuestNear(v->GetPosition(), 160.0f)){
				carWas[nc] = v->VehicleCreatedBy;
				v->VehicleCreatedBy = 2;
				cars[nc++] = v;
			}
		}
		printf("[COOP] restart clear: %d peds and %d cars near the guest kept\n", np, nc);	// always on
	}
	clearExciting(at, r, b);
	while(np){
		np--;
		peds[np]->CharCreatedBy = pedWas[np];
	}
	while(nc){
		nc--;
		cars[nc]->VehicleCreatedBy = carWas[nc];
	}
	if(keep) keep->VehicleCreatedBy = was;
}
typedef void (__thiscall *DamageFn)(CVehicle *, float, uint32);
static DamageFn vehicleDamage;
static void __fastcall VehicleDamageHook(CVehicle *v, void *, float impulse, uint32 piece)
{
	bool lift = CCoop::IsLinked() && v->bOnlyDamagedByPlayer && v->m_pDamageEntity && v->m_pDamageEntity != (CEntity *)FindPlayerVehicle()
		&& CCoop::IsPlayersCar(v->m_pDamageEntity);
	if(lift) v->bOnlyDamagedByPlayer = false;	// the guest's car counts as the player's
	vehicleDamage(v, impulse, piece);
	if(lift) v->bOnlyDamagedByPlayer = true;
}
typedef void (__thiscall *VehFn)(CVehicle *);
static VehFn hydraulics;
static void __fastcall HydraulicHook(CVehicle *v)
{
	if(!CCoop::IsLinked() || v->GetStatus() != STATUS_PLAYER || CCoop::LocalPlayerDrives(v)){
		hydraulics(v);
		return;
	}
	static uint32 said;
	if(!said || (int32)(CTimer::GetTimeInMilliseconds() - said) > 2000){
		said = CTimer::GetTimeInMilliseconds();
		printf("[COOP] hydraulics of the other player's car (model %d) are left to its driver's game\n", (int)v->GetModelIndex());
	}
	v->SetStatus(STATUS_PHYSICS);	// the other player's copy is not worked by this game's pad (its pose shows the bounce)
	hydraulics(v);
	v->SetStatus(STATUS_PLAYER);
}
typedef int32 (__thiscall *KillArmedFn)(CPed *, CVector &, CVector &, CVector &);
static KillArmedFn killArmed;
static int32 __fastcall KillArmedHook(CPed *p, void *, CVector &a, CVector &b, CVector &c)
{
	CPed *t = p->m_pedInObjective;
	CPlayerPed *si = t && CCoop::IsProxy(t) ? CCoop::GuestStandIn() : nil;
	if(si
		&& (p->m_nPedType == PEDTYPE_COP && si->m_pWanted->m_bIgnoredByCops || si->m_pWanted->m_bIgnoredByEveryone
			|| t->m_nPedState == PED_ARRESTED)){
		if(p->m_nPedState != PED_ARREST_PLAYER) p->SetIdle();	// the guest's ignore flags (SET_EVERYONE_IGNORE_PLAYER) are on its stand-in
		return 1;	// CANT_ATTACK
	}
	return killArmed(p, a, b, c);
}
typedef bool (__cdecl *StoppedFn)(CPlayerInfo *);
static StoppedFn playerStopped;
static bool __cdecl PlayerStoppedHook(CPlayerInfo *pi)
{
	CPed *p = pi->m_pPed;
	// no clump anims or physics of its own
	if(p && p == (CPed *)CCoop::GuestStandIn() && !p->bInVehicle)
		return p->m_nMoveState == PEDMOVE_NONE || p->m_nMoveState == PEDMOVE_STILL;
	return playerStopped(pi);
}
typedef void (__thiscall *TimerFn)(void *);
static TimerFn timerProcess;
static void __fastcall TimerProcessHook(void *e)
{
	int32 off = *(int32 *)e;
	if(!CCoop::IsGuest()){
		// the guest's taxi clock ticks here unseen, and its last seconds aloud: the exe beeps under 12 s, so it counts down from an hour more
		int32 *left = off && CCoop::HideTimer() ? CTheScripts::GetPointerToScriptVariable(off) : nil;
		if(!left || *left >= 13000){
			timerProcess(e);
			return;
		}
		enum { HOUR_MS = 3600000 };
		int32 was = *left;
		*left = was + HOUR_MS;
		timerProcess(e);
		*left -= HOUR_MS;
		if(*left > 0) return;
		*left = 0;	// run out: the exe ends the clock itself
		timerProcess(e);
		return;
	}
	// the host's value only (text packet); counting down here too ran ahead and the second flicked back
	static int32 lastSeconds = -1;
	if(!off){
		lastSeconds = -1;
		return;
	}
	int32 seconds = *CTheScripts::GetPointerToScriptVariable(off) / 1000;
	if(lastSeconds < 12 && seconds < lastSeconds && !TheCamera.m_WideScreenOn) DMAudio.PlayFrontEndSound(0xA7, seconds);	// SOUND_CLOCK_TICK
	lastSeconds = seconds;
}
static VoidFn darkelUpdate, clockUpdate;
static void __cdecl DarkelHook(void)
{
	// the host says when time is up
	if(CCoop::IsGuest() && CDarkel::Status == 1 && CDarkel::TimeLimit >= 0
		&& (int32)(CDarkel::TimeLimit - (CTimer::GetTimeInMilliseconds() - CDarkel::TimeOfFrenzyStart)) <= 0)
		return;
	darkelUpdate();
}
// the host's clock arrives with every state packet
static void __cdecl
ClockHook(void)
{
	if(!CCoop::IsGuest()) clockUpdate();
}
static void __cdecl UpdatePlanesHook(void)
{
	// the airport's planes fly in step on both games
	uint32 now = CTimer::m_snTimeInMilliseconds;
	CTimer::m_snTimeInMilliseconds = CCoop::SyncedMs();
	updatePlanes();
	CTimer::m_snTimeInMilliseconds = now;
}
typedef uint8 (__cdecl *LightFn)(void);
static LightFn lightForPeds;
static uint8 __cdecl LightForPedsHook(void)
{
	// one phase for both games
	uint32 now = CTimer::m_snTimeInMilliseconds;
	CTimer::m_snTimeInMilliseconds = CCoop::SyncedMs();
	uint8 r = lightForPeds();
	CTimer::m_snTimeInMilliseconds = now;
	return r;
}
typedef void (__cdecl *DisplayLightFn)(CEntity *);
static DisplayLightFn displayLight;
static void __cdecl DisplayLightHook(CEntity *e)
{
	// the lights the guest sees are the host's (its cars stop at them)
	uint32 now = CTimer::m_snTimeInMilliseconds;
	CTimer::m_snTimeInMilliseconds = CCoop::SyncedMs();
	displayLight(e);
	CTimer::m_snTimeInMilliseconds = now;
}

// --- the radio key is the driver's (co-op cMusicManager::ServiceGameMode): a linked passenger's press changes nothing (the call at 0x5FB7D6)
typedef bool (__thiscall *PadBoolFn)(CPad *);
static PadBoolFn changeStation;
static bool __fastcall ChangeStationHook(CPad *pad)
{
	bool down = changeStation(pad);
	static uint32 said;
	if(CCoop::IsLinked() && FindPlayerVehicle() && FindPlayerVehicle()->pDriver != FindPlayerPed()
		&& (!said || (int32)(CTimer::GetTimeInMilliseconds() - said) > 3000)){
		said = CTimer::GetTimeInMilliseconds();
		printf("[COOP] radio: key read as a passenger (down %d)\n", down);
	}
	if(down && CCoop::IsLinked() && FindPlayerVehicle() && FindPlayerVehicle()->pDriver != FindPlayerPed()){
		printf("[COOP] radio: only the driver changes the station\n");
		return false;
	}
	return down;
}
// --- an RC flown on foot (CPlayerPed::ProcessControl, CControllerConfigManager::AffectControllerStateOn_ButtonDown): linked, the van can be the
// other player's, so a player may fly its RC standing; its pad is the RC's (the ped stands still) and the driving keys apply
static bool
RcOnFoot(void)
{
	CPlayerPed *me = FindPlayerPed();
	return CCoop::IsLinked() && me && !me->bInVehicle && CWorld::Players[CWorld::PlayerInFocus].m_pRemoteVehicle;
}
static PedFn playerControl;
static void __fastcall PlayerControlHook(CPed *p)
{
	if(p != (CPed *)FindPlayerPed() || !RcOnFoot()){
		playerControl(p);
		return;
	}
	CPad *pad = CPad::GetPad(0);
	uint16 was = pad->DisablePlayerControls;
	pad->DisablePlayerControls |= 0x80;	// for the ped's own step only: the RC reads the pad in its own
	playerControl(p);
	pad->DisablePlayerControls = was;
}
typedef void (__thiscall *ButtonFn)(void *, int32, int32);
static ButtonFn buttonDown;
static void __fastcall ButtonDownHook(void *cm, void *, int32 button, int32 type)
{
	if(!RcOnFoot()){
		buttonDown(cm, button, type);
		return;
	}
	CPlayerPed *me = FindPlayerPed();
	CVehicle *rc = CWorld::Players[CWorld::PlayerInFocus].m_pRemoteVehicle;
	// "the player drives": the driving keys
	PedState st = me->m_nPedState;
	CVehicle *mine = me->m_pMyVehicle;
	me->bInVehicle = true;
	me->m_pMyVehicle = rc;
	me->m_nPedState = PED_DRIVING;
	buttonDown(cm, button, type);
	me->bInVehicle = false;
	me->m_pMyVehicle = mine;
	me->m_nPedState = st;
}

// --- the shortcut taxi for the guest (CoopGuestTaxi, UpdateShortCut, CoopGuestTaxiFrame). VC 1.0 has SetUpShortCut and the
// abandon checks in line; its CGameLogic statics are read here directly. Host: the guest back from a death or an arrest near a start point, with a
// mission drop-off set, gets the Kaufman cab (its taxi, UpdateShortCut 0x42AE70 run here while it is the guest's); guest: the ride on its own screen
#define SC_STATE (*(uint8 *)0xA10B4E)
#define SC_TAXI (*(CVehicle **)0x978568)	// data, used at 0x42AC10
#define SC_START (*(CVector *)0x9B48B8)	// data, used at 0x42AC10
#define SC_STARTO (*(float *)0x97882C)	// data, used at 0x42AC10
#define SC_DEST (*(CVector *)0xA0D8C0)	// data, used at 0x42AC10
#define SC_DESTO (*(float *)0x978580)	// data, used at 0x42AC10
#define SC_TIMER (*(uint32 *)0x983A08)	// data, used at 0x42AE20
#define SC_DROPOFF (*(uint8 *)0xA10B6D)	// data, used at 0x42AC10
static bool taxiForGuest, taxiGuestWasOut;
static uint32 taxiGuestBackAt;
static int32 coopGuestTaxiRef = -1, coopRideRef = -1;
static uint8 coopRide;
static CVector coopRideFrom;
static uint32 coopRideTimer;
// coop_game.cpp
bool GameGuestOutOfPlayNow(void);
CVector GameGuestCoors(void);
void GameGuestOwnFade(int ms);
bool GameIsGuestTaxi(CVehicle *v) { return taxiForGuest && v && v == SC_TAXI && SC_STATE != 0 && SC_STATE != 6; }
bool
GameIsGuestTaxiMirror(CVehicle *v)
{
	return CCoop::IsGuest() && v && coopGuestTaxiRef >= 0 && v == CPools::GetVehicle(coopGuestTaxiRef);
}
void GameGuestTaxiMirror(CVehicle *v, bool on)
{
	int32 ref = CPools::GetVehicleRef(v);
	if(on && ref != coopGuestTaxiRef){
		coopGuestTaxiRef = ref;
		printf("[COOP] shortcut taxi: mirror %d waits for me\n", CPools::GetVehiclePool()->GetIndex(v));
	}
	else if(!on && ref == coopGuestTaxiRef){
		coopGuestTaxiRef = -1;
		printf("[COOP] shortcut taxi: mirror %d is no taxi of mine any more\n", CPools::GetVehiclePool()->GetIndex(v));
	}
}
// CGameLogic::ClearShortCut (sdk CGameLogic.cpp:26)
static void
ClearShortCut(void)
{
	((void (__cdecl *)(void))FN_CGameLogic_ClearShortCut)();
	taxiForGuest = false;
}
static void CoopGuestTaxi(void)	// host: as AfterDeathArrestSetUpShortCutTaxi, for the guest where it came back
{
	if(!SC_DROPOFF || SC_STATE != 0){
		printf("[COOP] no shortcut taxi for the guest: drop-off point %d, taxi state %d\n", SC_DROPOFF, SC_STATE);
		return;
	}
	CVector at = GameGuestCoors();
	int best = -1;
	float dist = 999999.9f;
	// 0x978710 data, used by CDarkel::Init; 0x812138 data, used by CDarkel::Init
	for(int i = 0; i < *(int32 *)0x978710; i++){
		float d = (((CVector *)0x812138)[i] - at).Magnitude();
		if(d < dist){
			dist = d;
			best = i;
		}
	}
	if(best >= 0 && dist < 100.0f){
		ClearShortCut();
		// 0x812138 data, used by CDarkel::Init; 0x78BCD8 data, used by CDarkel::Init
		SC_START = ((CVector *)0x812138)[best];
		SC_STARTO = ((float *)ADDR_CDarkel_shortCutStartOrient)[best];
		// 0x94DD94 data, used at 0x42AC10; 0xA0D378 data, used at 0x42AC10
		SC_DEST = *(CVector *)0x94DD94;
		SC_DESTO = *(float *)0xA0D378;
		SC_STATE = 1;	// SHORTCUT_INIT
		CStreaming::RequestModel(216, 0);	// MI_KAUFMAN
		taxiForGuest = true;
		printf("[COOP] shortcut taxi for the guest at start point %d, %.0f m from it\n", best, dist);
	}
	SC_DROPOFF = 0;
}
static bool TaxiMessedWith(void)	// AbandonShortCutIfTaxiHasBeenMessedWith
{
	CVehicle *t = SC_TAXI;
	if(!t) return false;
	CPed *d = t->pDriver;
	// OBJECTIVE_LEAVE_CAR_AND_DIE
	return !d || d->DyingOrDead() || d->m_nPedState == PED_DRAG_FROM_CAR || d->m_nPedState == (PedState)32 || d->m_objective == 23
		|| t->m_fHealth < 250.0f || t->bRenderScorched;
}
static void CoopGuestTaxiFrame(void)	// guest, every frame: the ride as its own screen shows it
{
	CPlayerPed *me = FindPlayerPed();
	if(!me) return;
	uint32 now = CTimer::GetTimeInMilliseconds();
	if(coopRide == 0){
		CVehicle *t = coopGuestTaxiRef >= 0 ? CPools::GetVehicle(coopGuestTaxiRef) : nil;
		if(coopGuestTaxiRef >= 0 && !t) coopGuestTaxiRef = -1;
		if(t && me->bInVehicle && me->m_pMyVehicle == t && t->pDriver != me){
			coopRide = 1;
			coopRideRef = coopGuestTaxiRef;
			coopRideFrom = t->GetPosition();
			coopRideTimer = now + 15000;
			// FADE_OUT
			TheCamera.SetFadeColour(0, 0, 0);
			TheCamera.Fade(2.5f, 0);
			CMessages::AddBigMessage(TheText.Get("TAXI"), 4500, 1);
			printf("[COOP] shortcut taxi: I ride\n");
		}
		return;
	}
	CVehicle *v = CPools::GetVehicle(coopRideRef);
	GameGuestOwnFade(500);
	if(coopRide == 3){
		if(!v || !me->bInVehicle || me->m_pMyVehicle != v){
			if(coopGuestTaxiRef == coopRideRef) coopGuestTaxiRef = -1;
			coopRide = 0;
			printf("[COOP] shortcut taxi: I am out\n");
		}
		return;
	}
	if(!v || !me->bInVehicle || me->m_pMyVehicle != v || (coopRide == 1 && now > coopRideTimer)){
		// FADE_IN
		TheCamera.SetFadeColour(0, 0, 0);
		TheCamera.Fade(1.0f, 1);
		GameGuestOwnFade(1500);
		printf("[COOP] shortcut taxi: my ride ended early (taxi %d, state %d)\n", v != nil, coopRide);
		coopRide = 0;
	}else if(coopRide == 1){
		if((v->GetPosition() - coopRideFrom).Magnitude() > 60.0f){
			TheCamera.SetFadeColour(0, 0, 0);
			TheCamera.Fade(1.0f, 1);
			coopRideTimer = now + 1500;
			coopRide = 2;
			printf("[COOP] shortcut taxi: I arrived at %.0f %.0f %.0f\n", v->GetPosition().x, v->GetPosition().y, v->GetPosition().z);
		}
	}else if(now > coopRideTimer){
		me->SetObjective((eObjective)16, v);	// OBJECTIVE_LEAVE_CAR
		GameGuestOwnFade(1500);
		coopRide = 3;
		printf("[COOP] shortcut taxi: I get out\n");
	}
}
static VoidFn updateShortCut;
static void __cdecl UpdateShortCutHook(void)
{
	uint32 now = CTimer::GetTimeInMilliseconds();
	if(CCoop::IsGuest()){
		CoopGuestTaxiFrame();
		updateShortCut();
		return;
	}
	if(CCoop::IsHostLinked()){	// the guest came back from a death or an arrest: its taxi, 2 s on (its place has arrived by then)
		bool out = GameGuestOutOfPlayNow();
		if(taxiGuestWasOut && !out) taxiGuestBackAt = now + 2000;
		taxiGuestWasOut = out;
		if(taxiGuestBackAt && (int32)(now - taxiGuestBackAt) > 0){
			taxiGuestBackAt = 0;
			if(!out) CoopGuestTaxi();
		}
	}else{
		taxiGuestWasOut = false;
		taxiGuestBackAt = 0;
		if(taxiForGuest && SC_STATE == 0) taxiForGuest = false;
	}
	if(!taxiForGuest || SC_STATE == 0){	// the player's own taxi: the exe's, with co-op's lines
		taxiForGuest = taxiForGuest && SC_STATE != 0;
		uint8 was = SC_STATE;
		updateShortCut();
		uint8 now_ = SC_STATE;
		CVehicle *t = SC_TAXI;
		if(was == 1 && now_ == 2)
			printf("[COOP] shortcut taxi waits at %.0f %.0f %.0f, its drop-off %.0f %.0f %.0f\n",
				SC_START.x, SC_START.y, SC_START.z, SC_DEST.x, SC_DEST.y, SC_DEST.z);
		if(was == 3 && now_ == 4 && t) printf("[COOP] shortcut taxi leaves with the player, %d seats taken\n", (int)t->m_nNumPassengers);
		if(was == 5 && now_ == 6 && t)
			printf("[COOP] shortcut taxi arrived at %.0f %.0f %.0f\n", t->GetPosition().x, t->GetPosition().y, t->GetPosition().z);
		return;
	}
	CVehicle *t = SC_TAXI;
	switch(SC_STATE){
	case 1:
		updateShortCut();
		if(SC_STATE == 2)
			printf("[COOP] shortcut taxi waits at %.0f %.0f %.0f for the guest, its drop-off %.0f %.0f %.0f\n",
				SC_START.x, SC_START.y, SC_START.z, SC_DEST.x, SC_DEST.y, SC_DEST.z);
		return;
	case 2:
		if(t && CCoop::IsGuestCar(t)) SC_STATE = 3;	// the guest sat down in it (its own passenger entry)
		if(TaxiMessedWith()){
			ClearShortCut();
			return;
		}
		if(t && (GameGuestCoors() - t->GetPosition()).Magnitude() > 120.0f){
			ClearShortCut();
			return;
		}
		return;
	case 3:
		if(t && CCoop::IsGuestCar(t)){
			// AutoPilot TEMPACT_GOFORWARD; the guest's game fades its own screen
			AsiAt<uint8>(t, 0x157) = 8;
			AsiAt<uint32>(t, 0x158) = now + 2500;
			SC_STATE = 4;
			SC_TIMER = now + 3000;
			printf("[COOP] shortcut taxi leaves with the guest\n");
		}
		if(TaxiMessedWith()) ClearShortCut();
		return;
	case 4:
		if(t && (int32)(now - SC_TIMER) > 0){	// the host's own scene, clock and screen stay as they are
			((void (__cdecl *)(const CVector *))FN_CColStore_RequestCollision)(&SC_DEST);	// CColStore::RequestCollision (its x and y)
			CTheScripts::ClearSpaceForMissionEntity(SC_DEST, t);
			t->Teleport(SC_DEST);
			t->SetHeading(SC_DESTO * 0.0174533f);
			t->SetMoveSpeed(0.0f, 0.0f, 0.0f);
			t->SetTurnSpeed(0.0f, 0.0f, 0.0f);
			SC_TIMER = now + 1500;
			SC_STATE = 5;
		}
		return;
	case 5:
		if(t){	// held in place until the ground under it is loaded here
			// CAutomobile::PlaceOnRoadProperly
			if((int32)(now - SC_TIMER) > 0){
				t->SetPosition(SC_DEST);
				t->SetHeading(SC_DESTO * 0.0174533f);
				((void (__thiscall *)(CVehicle *))FN_CAutomobile_PlaceOnRoadProperly)(t);
			}
			else t->SetPosition(SC_DEST + CVector(0.0f, 0.0f, 0.6f));
			t->SetMoveSpeed(0.0f, 0.0f, 0.0f);
			t->SetTurnSpeed(0.0f, 0.0f, 0.0f);
		}
		if((int32)(now - SC_TIMER) > 0){
			CPlayerInfo &pi = CWorld::Players[CWorld::PlayerInFocus];
			pi.m_nMoney = Max(0, pi.m_nMoney - 9);	// SHORTCUT_TAXI_COST; the guest gets out in its own game
			SC_STATE = 6;
			if(t)
				printf("[COOP] shortcut taxi arrived with the guest at %.0f %.0f %.0f\n",
					t->GetPosition().x, t->GetPosition().y, t->GetPosition().z);
		}
		if(TaxiMessedWith()) ClearShortCut();
		return;
	case 6:
		// the exe finishes it: the host is not aboard
		if(!t || !CCoop::IsGuestCar(t)){
			updateShortCut();
			if(SC_STATE == 0) taxiForGuest = false;
			return;
		}
		if(TaxiMessedWith()) ClearShortCut();
		return;
	}
	updateShortCut();
}

// the ice cream van the guest drives sells here too: its driver is the avatar (the buyers' IsPlayer checks of the van's driver,
// OBJECTIVE_GOTO_ICE_CREAM_VAN_ON_FOOT and _WAIT_ON_FOOT_AT_ICE_CREAM_VAN, calls 0x51D0AB, 0x51D146, 0x51E99E)
typedef bool (__fastcall *IsPlayerFn)(CPed *, void *);
static IsPlayerFn isPlayerOrig;
uint32 NowMs(void);
static bool __fastcall VanDriverHook(CPed *d, void *) { return isPlayerOrig(d, nil) || CCoop::IsProxy(d); }

// --- once a frame, after CWorld::Process (coopframe.cpp GameCoopAfter). RC helis (CAutomobile::ProcessControl): the other player's RC
// (a copy here) keeps its rotor turning, and on the host the guest's RC rotor knocks and kills the host's peds as the host's own does (the
// guest's copies of them are mirrors): CVehicle::DoBladeCollision (0x5B5030) at its bonnet node (m_aCarNodes +0x394, CAR_BONNET 17)
void
GameSyncFrame(void)
{
	{	// a prostitute became my player's (CPlayerInfo::m_pHooker, +0xC8): co-op's line in PedSetInCarCB, where the exe sets it
		static int32 saidHookerRef = -1;
		CPed *h = *(CPed **)((char *)&CWorld::Players[CWorld::PlayerInFocus] + 0xC8);
		int32 ref = h ? CPools::GetPedRef(h) : -1;
		if(CCoop::IsLinked() && h && ref != saidHookerRef) printf("[COOP] a prostitute (ped %d) sits in my car\n", ref);
		saidHookerRef = ref;
	}
	if(!CCoop::IsLinked()) return;
	AvatarSpeaks();
	// CCarCtrl::LastTimeMiamiViceGenerated, CTimer::m_snTimeInMilliseconds
	// (the exe's own CTimer clock, compared in the exe's form: it starts at 0 each game, not a NowMs time)
	uint32 &viceLast = *(uint32 *)0x9751A8, now = *(uint32 *)ADDR_CTimer_m_snTimeInMilliseconds;
	// co-op (bug-fix, ChoosePoliceCarModel): no squad yet is not "one 2 min ago"; the exe waited 2 min of game time from a new game
	if(CCoop::IsHostLinked() && !viceLast) viceLast = now - 120001;
	if(coopAudit && GamePillionAiming()){	// the pillion's pose: its gun fires and lines up only once the pose stopped running
		static uint32 said;
		uint32 now = CTimer::GetTimeInMilliseconds();
		if(now - said > 1000){
			said = now;
			for(int id = 201; id <= 203; id++)
				if(CAnimBlendAssociation *a = RpAnimBlendClumpGetAssociation(FindPlayerPed()->GetClump(), id))
					printf("[COOP] pillion pose %d: flags %x time %.2f blend delta %.1f\n",
						id, (int)a->flags & 0xFFFF, a->currentTime, a->blendDelta);
		}
	}
	CVehiclePool *pool = CPools::GetVehiclePool();
	for(int i = pool->GetSize() - 1; i >= 0; i--){
		CVehicle *v = pool->GetSlot(i);
		if(!v) continue;
		float &rotor = *(float *)((char *)v + 0x4F4);	// CAutomobile::m_aWheelSpeed[1]
		// a host heli with a pilot (a script's, the AI's, or the remote player's) keeps its blades turning
		// (the other player's heli is STATUS_PLAYER here and on the host no mirror: its own driver test, LocalPlayerDrives, is enough)
		// (a mirror with an AI pilot is STATUS_ABANDONED: the exe switches its engine off between two lists)
		if(CCoop::IsLinked() && v->pDriver && v->IsRealHeli() && !CCoop::LocalPlayerDrives(v)
			&& (v->bEngineOn || (CCoop::IsMirror(v) && v->GetStatus() != STATUS_PLAYER))){
			static uint32 rotorSaid;
			if(CoopEveryAt(NowMs(), rotorSaid, 2000)){
				printf("[COOP] heli %d (model %d) with a pilot keeps its rotor turning\n",
					CPools::GetVehicleRef(v), (int)v->GetModelIndex());
			}
			if(rotor < 0.22f) rotor = 0.22f;
		}
		if(v->GetModelIndex() != 195 && v->GetModelIndex() != 231) continue;	// MI_RCRAIDER, MI_RCGOBLIN
		if(rotor < 0.22f) rotor = 0.22f;
		RwFrame *bonnet = *(RwFrame **)((char *)v + 0x394 + 17*4);
		if(!CCoop::IsHostLinked() || CoopRcOwner(v) < 0 || !bonnet) continue;
		CVector at = *(CVector *)((char *)bonnet + 0x40);	// its modelling matrix's position
		// ROTOR_TOP
		((bool (__thiscall *)(CVehicle *, CVector, CMatrix &, int16, float, float))FN_CVehicle_DoBladeCollision)(v, at, v->GetMatrix(), 3, 0.72f, 0.9f);
	}
}

// --- the guest's zone models (CStreaming::Update): a far guest's zone loads its own ped group, gangs and car classes, with its own
// record of what that pass loaded (shared, two zones alternated it every frame and each pass marked the other's models deletable); a host
// inside still streams them for a guest outside (CCoop::GuestOutdoorsOnly). The exe's block (0x40EEF2..0x40EF43) is the host's own:
// its conditions are read at its first test (zoneOk), the guest's pass runs where the block ends.
static bool zoneOk;
static void __cdecl ZoneConditions(void)
{
	// ms_disableStreaming, cutscene processing,
	// ms_numModelsRequested, CRenderer::m_loadingPriority, CReplay::Mode playback
	zoneOk = !*(bool *)0xA10B1E && !*(bool *)0xA10B63 && *(int32 *)0x975354 < 5 && !*(bool *)0xA10B41 && *(uint8 *)0xA10AF6 != 1
		&& (CGame::currArea == 0 || CCoop::GuestOutdoorsOnly());
}
static __declspec(naked) void ZoneCondStub(void) { __asm {
	pushad
	call ZoneConditions
	popad
	cmp byte ptr ds:[0xA10B1E], 0	// CStreaming::ms_disableStreaming
	ret } }
#define PED_GRP (*(int32 *)0x97F1F8)	// CStreaming::ms_currentPedGrp
#define PEDS_LOADED ((bool *)0x861000)	// ms_bIsPedFromPedGroupLoaded[16]
#define NUM_PEDS (*(int32 *)0x97F340)	// ms_numPedsLoaded
#define GANGS (*(uint16 *)0xA1098A)	// ms_loadedGangs
#define GANG_CARS (*(uint16 *)0xA1093E)	// ms_loadedGangCars
#define NEXT_LOAD (*(int32 *)0x6F775C)	// StreamZoneModels' timeBeforeNextLoad
// CStreaming::StreamZoneModels
static void
StreamZone(void)
{
	CVector at = FindPlayerCoors();
	((void (__cdecl *)(const CVector &))FN_CStreaming_StreamZoneModels)(at);
}
// 0x40AEA0 CStreaming::SetModelIsDeletable; 0x40ADF0 CStreaming::SetModelTxdIsDeletable
static void
Deletable(int32 mi)
{
	if(mi >= 0){
		((void (__cdecl *)(int32))FN_CStreaming_SetModelIsDeletable)(mi);
		((void (__cdecl *)(int32))FN_CStreaming_SetModelTxdIsDeletable)(mi);
	}
}
// CGangs::Gang[g]: vehicle, ped 1, ped 2
static int32
GangModel(int g, int k)
{
	return *(int32 *)(ADDR_CGangs_Gang + g*0x18 + k*4);
}
static void __cdecl GuestZonePass(void)
{
	if(!zoneOk) return;
	zoneOk = false;
	// the streamer's state for the guest's zone, kept across a relink: the pass's end below gives its models back and clears it (a link reset
	// would skip that)
	static int32 guestPedGrp = -1, guestNumPeds, guestTime;
	static uint16 guestGangs, guestGangCars;
	static bool guestPedsLoaded[16];
	bool hostOutdoors = CGame::currArea == 0;
	int32 hostGrp = PED_GRP, hostNumPeds = NUM_PEDS, hostTime = NEXT_LOAD;
	uint16 hostGangs = GANGS, hostGangCars = GANG_CARS;
	bool hostPedsLoaded[16];
	memcpy(hostPedsLoaded, PEDS_LOADED, 16);
	bool changed = false;
	if(CCoop::PassBegin()){
		PED_GRP = guestPedGrp;
		GANGS = guestGangs;
		GANG_CARS = guestGangCars;
		memcpy(PEDS_LOADED, guestPedsLoaded, 16);
		NUM_PEDS = guestNumPeds;
		NEXT_LOAD = guestTime;
		if(CGame::currArea == 0){	// the guest's area (PassBegin)
			StreamZone();
			((void (__cdecl *)(void))FN_CStreaming_StreamVehiclesAndPeds)();	// StreamVehiclesAndPeds
		}
		changed = PED_GRP != guestPedGrp || GANGS != guestGangs || GANG_CARS != guestGangCars;
		guestPedGrp = PED_GRP;
		guestGangs = GANGS;
		guestGangCars = GANG_CARS;
		memcpy(guestPedsLoaded, PEDS_LOADED, 16);
		guestNumPeds = NUM_PEDS;
		guestTime = NEXT_LOAD;
		CCoop::PassEnd();
	}else if(guestPedGrp != -1 || guestGangs || guestGangCars){	// the pass ended (the guest near again, or gone): its models may go
		for(int i = 0; guestPedGrp != -1 && i < 16; i++)
			Deletable(*(int32 *)(ADDR_CPopulation_ms_pPedGroups + guestPedGrp*0x40 + i*4));	// CPopulation::ms_pPedGroups
		for(int i = 0; i < 9; i++){	// NUM_GANGS
			if(guestGangs & 1<<i){
				Deletable(GangModel(i, 1));
				Deletable(GangModel(i, 2));
			}
			if(guestGangCars & 1<<i) Deletable(GangModel(i, 0));
		}
		guestPedGrp = -1;
		guestGangs = guestGangCars = 0;
		memset(guestPedsLoaded, 0, 16);
		guestNumPeds = guestTime = 0;
		changed = true;
	}
	if(changed){	// the host's own models asked for again: the guest's pass may have marked them deletable
		PED_GRP = -1;
		GANGS = GANG_CARS = 0;
		memset(PEDS_LOADED, 0, 16);
		NUM_PEDS = 0;
		NEXT_LOAD = 0;
		if(hostOutdoors) StreamZone();
	}else{
		PED_GRP = hostGrp;
		GANGS = hostGangs;
		GANG_CARS = hostGangCars;
		memcpy(PEDS_LOADED, hostPedsLoaded, 16);
		NUM_PEDS = hostNumPeds;
		NEXT_LOAD = hostTime;
	}
}
static __declspec(naked) void ZonePassStub(void) { __asm {
	pushad
	call GuestZonePass
	popad
	cmp byte ptr ds:[ADDR_CStreaming_Update_zoneFlag], 0	// data, used by CStreaming::Update
	ret } }

// a guest outside keeps its traffic's models while the host is inside (CStreaming::RemoveLeastUsedModel's vehicle test: the exe's
// currArea test at 0x40D69F takes the outdoor limit when CCoop::GuestOutdoorsOnly)
static bool __cdecl InsideLimit(void) { return CGame::currArea != 0 && !CCoop::GuestOutdoorsOnly(); }
static __declspec(naked) void VehLimitStub(void) { __asm {
	pushad
	call InsideLimit
	test al, al
	popad
	ret } }

// --- the horn of a mirrored car a player on the host holds (co-op cAudioManager::ProcessVehicleHorn, CCoop::HornHeld): it sounds as a player's
// horn, steady and without the AI's pattern. The exe's timer test (0x5F05C0, car in esi) goes straight to the sound (0x5F0640) when held.
static bool __cdecl HornHeldHere(CVehicle *v) { return CCoop::HornHeld(v); }
static __declspec(naked) void HornStub(void) { __asm {
	pushad
	push esi
	call HornHeldHere
	add esp, 4
	test al, al
	popad
	jz own
	add esp, 4
	push SITE_unnamed_5F0500_plus140	// in 0x5F0500+0x140 (an unnamed function)
	ret
own:	mov edx, dword ptr [esi+0x240]
	ret } }

// --- a player's jack goes on when the victim's copy was already put out by the host (CPed::PedAnimDoorOpenCB, CCoop::CopyAlreadyLeaving:
// the host drags its ped out at the start of the jack and the copy starts its exit here first). The exe's two "victim still driving" tests
// (0x51B674 right-hand door, 0x51B776 left; victim in ecx, the jacker in ebx) also pass for such a copy.
// PED_DRIVING
static bool __cdecl
DragRefused(CPed *jacker, CPed *victim)
{
	return *(int32 *)((char *)victim + 0x244) != 50 && !CCoop::CopyAlreadyLeaving(jacker, victim);
}
static __declspec(naked) void DragStub(void) { __asm {
	pushad
	push ecx
	push ebx
	call DragRefused
	add esp, 8
	test al, al
	popad
	ret } }

// the guest's crimes and kills count as its own; its profile and its stand-in at a save or restart
static void
GuestCreditHooks(void)
{
	patch::Begin("the guest's crimes");
	// call to FindPlayerPed in CEventList::RegisterEvent
	patch::CallAt(0x48A23E, EventTailStub, "\xE8\xDD\x1E\x03\x00\x39\x44\x24\x28\x75\x12", 11);
	patch::End();
	// CDarkel::RegisterKillByPlayer
	patch::Begin("the guest's kills");
	killOrig = (KillFn)patch::Hook(FN_CDarkel_RegisterKillByPlayer, KillHook, 8);
	patch::End();
	// call to 0x61C420 in C_PcSave::SaveSlot (0x61D8B0)+0x4D
	patch::Begin("the guest's profile at a save");
	genericSave = (GenSaveFn)patch::Call(SITE_GenericSaveHook_call, GenericSaveHook);
	patch::End();
	patch::Begin("no game save or load for the guest");
	saveSlot = (SaveSlotFn)patch::Detour(FN_C_PcSave_SaveSlot, SaveSlotHook, 5);	// movsx eax, byte [esp+4]
	patch::CallAt(SITE_GuestLoadStub_call, GuestLoadStub, "\x83\x3D\xF0\x48\x9B\x00\x00", 7);
	patch::End();
	// call to CWorld::ClearForRestart in CGame::ShutDownForRestart (0x4A47B0)+0x53
	patch::Begin("the stand-in at a restart");
	clearForRestart = (VoidFn)patch::Call(SITE_ClearForRestartHook_call, ClearForRestartHook);
	shutDownWorld = (VoidFn)patch::Call(SITE_ShutDownWorldHook_call, ShutDownWorldHook);
	patch::End();
}

// what the guest runs over, blows up, sets alight, shoots and breaks
static void
GuestDamageHooks(void)
{
	// CPed::KillPedWithCar
	patch::Begin("run over by the guest");
	runOver = (RunOverFn)patch::Hook(FN_CPed_KillPedWithCar, RunOverHook, 5);
	patch::End();
	// CWorld::TriggerExplosion
	patch::Begin("the guest's blasts");
	blastOrig = (BlastFn)patch::Hook(FN_CWorld_TriggerExplosion, BlastHook, 7);
	patch::End();
	// CPed::InflictDamage
	patch::Begin("the guest's fire deaths");
	inflictOrig = (InflictFn)patch::Hook(FN_CPed_InflictDamage, InflictDamageHook, 5);
	patch::End();
	patch::Begin("the guest's avatar's fires are the stand-in's");
	startFireOrig = (StartFireFn)patch::Hook(FN_CFireManager_StartFire_entity, StartFireHook, 7);
	patch::End();
	// in 0x593030+0x5C32 (the function in slot 8 of the vtable CAutomobile::CAutomobile stores)
	patch::Begin("car fires blow up on the owner's side");
	patch::CallAt(SITE_CarFireStub_call, CarFireStub, "\x89\xE9\x8B\x85\xA4\x05\x00\x00\x8B\x19", 10);
	patch::End();
	// call to CWeapon::FireProjectile in 0x593030+0x51A0 (the function in slot 8 of the vtable CAutomobile::CAutomobile stores)
	patch::Begin("Hunter rockets on both sides");
	hunterSecond = (ProjFn)patch::Call(SITE_HunterRocket_call, HunterRocket);
	patch::End();
	patch::Begin("windows the guest breaks");
	// 0x553C10 CGlass::WindowRespondsToCollision; 0x553BC0 unnamed function, called by CPhysical::ApplyCollision
	glassColl = (GlassCollFn)patch::Hook(FN_CGlass_WindowRespondsToCollision, GlassCollHook, 10);
	glassSoft = (GlassSoftFn)patch::Hook(FN_unnamed_553BC0, GlassSoftHook, 5);
	// 0x553AF0 CGlass::WasGlassHitByBullet; 0x5539E0 unnamed function, called by CWorld::TriggerExplosionSectorList
	glassBullet = (GlassPointFn)patch::Hook(FN_CGlass_WasGlassHitByBullet, GlassBulletHook, 5);
	glassBlast = (GlassPointFn)patch::Hook(FN_unnamed_5539E0, GlassBlastHook, 7);
	patch::End();
}

// the cops and every ped see the guest and its avatar as the player
static void
PedThreatHooks(void)
{
	patch::Begin("the cops and the guest's stars");
	patch::CallAt(0x4F70FE, DiveCheckStub, "\x83\xB8\xD4\x03\x00\x00\x00", 7);	// in CPed::SetEvasiveDive (0x4F6A20)+0x6DE
	// in CPed::SetEvasiveDive (0x4F6A20)+0x70B
	patch::CallAt(0x4F712B, DiveWantedStub, "\x8B\x04\xCD\x28\xAD\x94\x00\x8B\x88\xF4\x05\x00\x00", 13);
	// in CPed::SetEvasiveDive (0x4F6A20)+0x72D
	patch::CallAt(0x4F714D, DiveWantedStub, "\x8B\x04\xD5\x28\xAD\x94\x00\x8B\x88\xF4\x05\x00\x00", 13);
	// 0x51C492 call to CPed::IsPlayer in CPed::ReactToPointGun (0x51C1E0)+0x2B2; 0x51C49B in CPed::ReactToPointGun (0x51C1E0)+0x2BB
	patch::Call(0x51C492, PlayerOrGuest);
	patch::CallAt(SITE_PointWantedStub_call, PointWantedStub, "\x8B\x8E\xF4\x05\x00\x00", 6);
	// 0x4EC8A5 call to CPed::IsPlayer in CCopPed::CopAI (0x4EBC10)+0xC95; 0x4EC8B4 call to FindPlayerPed in CCopPed::CopAI (0x4EBC10)+0xCA4
	patch::Call(0x4EC8A5, PlayerOrGuest);
	patch::Call(SITE_DriverPlayer_call, DriverPlayer);
	patch::End();
	patch::Begin("peds fear the guest's avatar");
	patch::CallAt(0x50BF6A, ThreatShooterAnd, "\x8B\x14\xB5\x64\xDA\xA0\x00\x23\x02", 9);	// in CPed::ScanForThreats (0x50BE00)+0x16A
	patch::CallAt(0x50BFAE, ThreatShooterRet, "\x8B\x04\x9D\x64\xDA\xA0\x00\x8B\x00", 9);	// in CPed::ScanForThreats (0x50BE00)+0x1AE
	patch::CallAt(0x50C154, ThreatMissionPed, "\x83\xB8\xD4\x03\x00\x00\x00", 7);	// in CPed::ScanForThreats (0x50BE00)+0x354
	patch::CallAt(0x50C17C, ThreatNearPed, "\x8B\x04\xBD\x64\xDA\xA0\x00\x8B\x28", 9);	// in CPed::ScanForThreats (0x50BE00)+0x37C
	patch::CallAt(0x50C498, ThreatDriver, "\x8B\x04\x95\x64\xDA\xA0\x00\x8B\x08", 9);	// in CPed::ScanForThreats (0x50BE00)+0x698
	patch::End();
}

// texts, payphones and radar blips each go to the screen of their side
static void
ScreenSideHooks(void)
{
	patch::Begin("whose screen a text is for");
	// 0x5845C4 call to CHud::SetBigMessage in 0x584410+0x1B4 (an unnamed function); 0x584634 call to CHud::SetMessage in 0x584410+0x224 (an
	// unnamed function)
	setBig = (SetBigFn)patch::Call(0x5845C4, SetBigHook);
	setMsg = (SetMsgFn)patch::Call(SITE_SetMsgHook_call, SetMsgHook);
	setHelp = (HelpFn)patch::Hook(FN_CHud_SetHelpMessage, SetHelpHook, 7);	// CHud::SetHelpMessage
	patch::End();
	// CPhoneInfo::Update
	patch::Begin("payphones for the guest");
	phoneUpdate = (PhoneFn)patch::Hook(FN_CPhoneInfo_Update, PhoneHook, 7);
	patch::End();
	// 0x557320 CHud::Draw; 0x55AB43 call to 0x4C3F20 in 0x559B40+0x1003 (an unnamed function a table points to); 0x4C32F0
	// CRadar::ShowRadarTraceWithHeight (sdk CRadar.cpp:235)
	patch::Begin("radar blips by side");
	hudDraw = (VoidFn)patch::Hook(FN_CHud_Draw, HudDrawHook, 10);
	draw3dMarkers = (VoidFn)patch::Call(SITE_MarkersHook_call, MarkersHook);
	pauseMapBlips = (VoidFn)patch::Call(0x49B34C, PauseMapBlipsHook);	// call to CRadar::DrawBlips (0x4C4200) for the pause menu's map
	patch::Call(0x4C3F5C, OnMissionHere);	// CTheScripts::IsPlayerOnAMission in CRadar::Draw3dMarkers (0x4C3D80), a contact's cylinder
	patch::Call(0x4C5697, OnMissionHere);	// the same in CRadar::DrawCoordBlip (0x4C5680), a contact's icon
	traceOrig = (TraceFn)patch::Hook(FN_unnamed_4C32F0, TraceHook, 5);
	patch::End();
}

// which player peds follow, die for, collide with and solicit
static void
PedSideHooks(void)
{
	// CPed::UpdateFromLeader
	patch::Begin("groups follow the nearer player");
	fromLeader = (PedFn)patch::Hook(FN_CPed_UpdateFromLeader, FromLeaderHook, 7);
	patch::End();
	// call to CPed::SetDie in 0x505790+0x5A8 (an unnamed function)
	patch::Begin("mirror peds die on the host");
	setDie = (SetDieFn)patch::Call(SITE_SetDieHere_call, SetDieHere);
	patch::End();
	patch::Begin("contacts the other side decides");
	// in CPhysical::ProcessCollisionSectorList_SimpleCar (0x4AF2E0)+0x165
	patch::CallAt(0x4AF445, SimpleContactStub, "\x8A\x43\x51\x24\x01\x0F\x84\xE0\x0D\x00\x00", 11);
	// in CPhysical::ProcessCollisionSectorList (0x4B1070)+0x12B
	patch::CallAt(0x4B119B, ListContactStub, "\x8A\x49\x51\xB0\x01\x80\xE1\x01\x0F\x84\x87\x26\x00\x00", 14);
	patch::End();
	// CPlayerPed::GetPlayerInfoForThisPlayerPed
	patch::Begin("the stand-in's player info");
	playerInfo = (InfoFn)patch::Hook(FN_CPlayerPed_GetPlayerInfoForThisPlayerPed, PlayerInfoHook, 6);
	patch::End();
	// in CPlayerPed::SetNearbyPedsToInteractWithPlayer (0x530FB0)+0x28C
	patch::Begin("hookers for the guest");
	patch::CallAt(SITE_SolicitStub_call, SolicitStub, "\x83\xBB\x64\x01\x00\x00\x00\x75\x10", 9);
	patch::End();
}

// cars made out of view, the avatar's gait, the flamethrower, cheats, streaming, horns, jacks and the players' lines
static void
WorldSideHooks(void)
{
	// call to CWorld::FindObjectsKindaColliding in 0x428A50+0x2CF (an unnamed function a table points to)
	patch::Begin("no car made in the guest's view");
	kinda = (KindaFn)patch::Call(SITE_SpawnCollideHook_call, SpawnCollideHook);
	patch::End();
	// CPed::SetMoveAnim
	patch::Begin("the avatar's gait");
	moveAnim = (MoveAnimFn)patch::Hook(FN_CPed_SetMoveAnim, MoveAnimHook, 8);
	patch::End();
	// in 0x5C7E30+0x30 (an unnamed function a table points to)
	patch::Begin("the guest's flamethrower");
	shotUpdate = (ShotFn)patch::Hook(FN_unnamed_5C7E60, ShotHook, 7);
	patch::End();
	patch::Begin("shared cheats");
	pcCheat = (CheatFn)patch::Hook(FN_CPad_AddToPCCheatString, PcCheatHook, 7);	// CPad::AddToPCCheatString
	vehCheat = (VehCheatFn)patch::Hook(0x4AE8F0, VehCheatHook, 8);	// unnamed function, called by CPad::AddToPCCheatString
	playerCoors = (CoorsFn)patch::Call(0x4AE98C, CheatCoors);	// call to FindPlayerCoors in 0x4AE8F0+0x9C (an unnamed function)
	patch::CallAt(0x4AC220, BlowUpStub, "\x6A\x00\xFF\x97\x80\x00\x00\x00", 8);	// in CPad::AddToPCCheatString (0x4ABD20)+0x500
	patch::End();
	patch::Begin("the guest's zone models");
	patch::CallAt(0x40EEF2, ZoneCondStub, "\x80\x3D\x1E\x0B\xA1\x00\x00", 7);	// in CStreaming::Update (0x40EE80)+0x72
	patch::CallAt(0x40EF43, ZonePassStub, "\x80\x3D\x58\x77\x6F\x00\x00", 7);	// in CStreaming::Update (0x40EE80)+0xC3
	patch::CallAt(0x40D69F, VehLimitStub, "\x83\x3D\x10\x88\x97\x00\x00", 7);	// in CStreaming::RemoveLeastUsedModel (0x40D5A0)+0xFF
	patch::End();
	// in 0x5F0500+0xC0 (an unnamed function)
	patch::Begin("horns held on the host");
	patch::CallAt(SITE_HornStub_call, HornStub, "\x8B\x96\x40\x02\x00\x00", 6);
	patch::End();
	patch::Begin("jacks of a copy already leaving");
	patch::CallAt(0x51B674, DragStub, "\x83\xB9\x44\x02\x00\x00\x32", 7);	// in 0x51B4F0+0x184 (an unnamed function a table points to)
	patch::CallAt(0x51B776, DragStub, "\x83\xB9\x44\x02\x00\x00\x32", 7);	// in 0x51B4F0+0x286 (an unnamed function a table points to)
	patch::End();
	// cPedComments::Add: called with this = AudioManager + 0x4B40 at 0x5EB509
	patch::Begin("the players' lines");
	commentAdd = (CommentAddFn)patch::Hook(FN_unnamed_5DDF10, CommentAddHook, 5);
	patch::End();
	patch::Begin("skin voices");
	pedCommentOrig = (PedCommentFn)patch::Hook(FN_cSampleManager_LoadPedComment, PedCommentHook, 7);	// cmp byte [0xA10B76],0
	commentsProcess = (CommentsProcessFn)patch::Hook(FN_cPedComments_Process, CommentsProcessHook, 7);	// push ebx..ebp, sub esp,0x18
	patch::End();
}

// mirrors and the avatar have no mind of their own; the guest's world is the host's copy, its car the player's
static void
MirrorWorldHooks(void)
{
	patch::Begin("no mind of their own for mirrors and the avatar");
	// call to CCivilianPed::CivilianAI in 0x4EA510+0x7F3 (the function in slot 8 of the vtable CCivilianPed::CCivilianPed stores)
	civilianAI = (PedFn)patch::Call(0x4EAD03, CivilianAIHook);
	// 0x4ECCC0 unnamed function, slot 8 of the vtable CCopPed::CCopPed stores (0x691CE4); 0x691CE4 data, used by CCopPed::CCopPed
	copControl = (PedFn)FN_CCopPed_ProcessControl;
	patch::Pointer(ADDR_CCopPed_vtable + 8*4, FN_CCopPed_ProcessControl, CopControlHook);
	// 0x4EE9C0 unnamed function, slot 8 of the vtable CEmergencyPed::CEmergencyPed stores (0x691D78); 0x691D78 data, used by
	// CEmergencyPed::CEmergencyPed
	medicControl = (PedFn)FN_CEmergencyPed_ProcessControl;
	patch::Pointer(ADDR_CEmergencyPed_vtable + 8*4, FN_CEmergencyPed_ProcessControl, MedicControlHook);
	processObjective = (PedFn)patch::Hook(FN_CPed_ProcessObjective, ObjectiveHook, 6);	// CPed::ProcessObjective
	setExitCar = (ExitCarFn)patch::Hook(FN_CPed_SetExitCar, SetExitCarHook, 7);	// CPed::SetExitCar
	// call to CVehicle::CanPedExitCar in CPed::SetExitCar (0x516C60)+0x47
	canPedExitCar = (CanExitFn)patch::Call(0x516CA7, CanPedExitCarHook);
	patch::CallAt(0x516FA8, RoomStub, "\xFF\x97\x8C\x00\x00\x00", 6);	// in 0x516EF0+0xB8 (an unnamed function a table points to)
	// call to CVehicle::IsDriver in 0x51CF30+0x5DF (an unnamed function a table points to)
	busDriver = (IsDriverFn)patch::Call(0x51D50F, BusDriverHook);
	// unnamed function, called by CPed::SetEnterCar_AllClear and CPed::SetCarJack_AllClear, pushed (a callback) in
	// CPed::SetEnterCar_AllClear
	alignCB = (AnimCBFn)patch::Hook(0x51B3A0, AlignHook, 7);
	reactToAttack = (ReactFn)patch::Hook(FN_CPed_ReactToAttack, ReactHook, 5);	// CPed::ReactToAttack
	fleeEntity = (FleeFn)patch::Hook(FN_CPed_SetFlee, FleeEntityHook, 5);	// CPed::SetFlee
	fleeSpot = (FleeFn)patch::Hook(0x4FBA90, FleeSpotHook, 9);	// CPed::SetFlee (sdk CPed.cpp:893)
	patch::End();
	patch::Begin("the guest's world is the host's copy");
	canBeDeleted = (BoolPedFn)patch::Hook(FN_CPed_CanBeDeleted, CanBeDeletedHook, 7);	// CPed::CanBeDeleted
	canBeDeletedInVeh = (BoolPedFn)patch::Hook(FN_CPed_CanBeDeletedEvenInVehicle, CanBeDeletedInVehHook, 7);	// CPed::CanBeDeletedEvenInVehicle
	deadPedMoney = (PedFn)patch::Hook(FN_CPed_CreateDeadPedMoney, DeadPedMoneyHook, 7);	// CPed::CreateDeadPedMoney
	deadPedWeapons = (PedFn)patch::Hook(FN_CPed_CreateDeadPedWeaponPickups, DeadPedWeaponsHook, 6);	// CPed::CreateDeadPedWeaponPickups
	removeFallenPeds = (VoidFn)patch::Hook(FN_CWorld_RemoveFallenPeds, RemoveFallenPedsHook, 8);	// CWorld::RemoveFallenPeds
	timerProcess = (TimerFn)patch::Hook(FN_COnscreenTimerEntry_Process, TimerProcessHook, 6);	// COnscreenTimerEntry::Process
	darkelUpdate = (VoidFn)patch::Hook(FN_CDarkel_Update, DarkelHook, 7);	// CDarkel::Update
	clockUpdate = (VoidFn)patch::Call(0x4A44F7, ClockHook);	// call to CClock::Update in CGame::Process (0x4A4410)+0xE7
	patch::End();
	patch::Begin("the guest's car is the player's");
	clearExciting = (ClearAreaFn)patch::Hook(FN_CWorld_ClearExcitingStuffFromArea, ClearExcitingHook, 9);	// CWorld::ClearExcitingStuffFromArea
	vehicleDamage = (DamageFn)patch::Hook(FN_CAutomobile_VehicleDamage, VehicleDamageHook, 6);	// CAutomobile::VehicleDamage
	hydraulics = (VehFn)patch::Hook(FN_CAutomobile_HydraulicControl, HydraulicHook, 6);	// CAutomobile::HydraulicControl
	killArmed = (KillArmedFn)patch::Hook(FN_CPed_KillCharOnFootArmed, KillArmedHook, 6);	// CPed::KillCharOnFootArmed
	playerStopped = (StoppedFn)patch::Hook(FN_CTheScripts_IsPlayerStopped, PlayerStoppedHook, 5);	// CTheScripts::IsPlayerStopped
	patch::End();
}

// the guest's side jobs: the shortcut taxi, the ice cream van, the radio key, an RC flown on foot
static void
GuestJobHooks(void)
{
	// in 0x42AE20+0x50 (an unnamed function)
	patch::Begin("the shortcut taxi for the guest");
	updateShortCut = (VoidFn)patch::Hook(FN_unnamed_42AE70, UpdateShortCutHook, 7);
	patch::End();
	// 0x51D0AB call to CPed::IsPlayer in 0x51CF30+0x17B (an unnamed function a table points to); 0x51D146 call to CPed::IsPlayer in
	// 0x51CF30+0x216 (an unnamed function a table points to); 0x51E99E call to CPed::IsPlayer in 0x51E790+0x20E (an unnamed function a
	// table points to)
	patch::Begin("the guest's ice cream van sells");
	isPlayerOrig = (IsPlayerFn)patch::Call(SITE_VanDriverHook_call_51D0AB, VanDriverHook);
	patch::Call(SITE_VanDriverHook_call_51D146, VanDriverHook);
	patch::Call(SITE_VanDriverHook_call_51E99E, VanDriverHook);
	patch::End();
	// call to CPad::ChangeStationJustDown in 0x5FB650+0x186 (an unnamed function a table points to)
	patch::Begin("the radio key is the driver's");
	changeStation = (PadBoolFn)patch::Call(SITE_ChangeStationHook_call, ChangeStationHook);
	patch::End();
	patch::Begin("an RC flown on foot");
	// 0x537270 unnamed function, slot 8 of the vtable CPlayerPed::SetupPlayerPed and CPlayerPed::CPlayerPed stores (0x694D70); 0x694D70
	// data, used by CPlayerPed::SetupPlayerPed
	playerControl = (PedFn)FN_CPlayerPed_ProcessControl;
	patch::Pointer(ADDR_CPlayerPed_vtable + 32, FN_CPlayerPed_ProcessControl, PlayerControlHook);
	// CControllerConfigManager::AffectControllerStateOn_ButtonDown: ret 8, called by the controller manager (0x6184D6, 0x618593)
	buttonDown = (ButtonFn)patch::Hook(0x618EA0, ButtonDownHook, 7);
	patch::End();
}

// one clock for lights and planes, no time at a respawn, the avatar's and the pillion's guns, no evasion, things smashed on the guest
static void
SharedSightHooks(void)
{
	patch::Begin("lights and planes on one clock");
	updatePlanes = (VoidFn)patch::Hook(FN_CPlane_UpdatePlanes, UpdatePlanesHook, 7);	// CPlane::UpdatePlanes
	lightForPeds = (LightFn)patch::Hook(FN_CTrafficLights_LightForPeds, LightForPedsHook, 5);	// CTrafficLights::LightForPeds
	displayLight = (DisplayLightFn)patch::Hook(FN_CTrafficLights_DisplayActualLight, DisplayLightHook, 10);	// CTrafficLights::DisplayActualLight
	patch::End();
	patch::Begin("no time passes at a respawn");
	// call to CClock::SetGameClock in 0x42BBF0+0x181 (an unnamed function a table points to)
	setGameClock = (ClockFn)patch::Call(0x42BD71, RespawnClockHook);
	patch::Call(0x42C155, RespawnClockHook);	// call to CClock::SetGameClock in 0x42BBF0+0x565 (an unnamed function a table points to)
	patch::End();
	patch::Begin("the avatar's minigun barrels");
	// unnamed function, slot 13 of the vtable CCivilianPed::CCivilianPed stores (0x691BAC); slot 13 of the vtable CCopPed::CCopPed stores
	// (0x691CE4); slot 13 of the vtable CEmergencyPed::CEmergencyPed stores (0x691D78); slot 13 of the vtable CPed::CPed stores (0x69272C);
	// slot 13 of the vtable CCopPed::CCopPed stores (0x691CE4); slot 13 of the vtable CEmergencyPed::CEmergencyPed stores (0x691D78); slot
	// 13 of the vtable CPed::CPed stores (0x69272C)
	pedRender = (RenderFn)patch::Hook(0x4FE0F0, PedRenderHook, 5);
	patch::End();
	patch::Begin("no evasion for the avatar and mirrors");
	evadeStep = (EvadeFn)patch::Hook(FN_CPed_SetEvasiveStep, EvadeStepHook, 5);	// CPed::SetEvasiveStep
	evadeDive = (EvadeFn)patch::Hook(FN_CPed_SetEvasiveDive, EvadeDiveHook, 5);	// CPed::SetEvasiveDive
	patch::End();
	patch::Begin("the pillion's aim");
	pointGun = (PointGunFn)patch::Call(0x50B44A, PointGunHook);	// call to 0x52EC20 in CPed::AimGun (0x50B2C0)+0x18A
	patch::Call(0x50B478, PointGunHook);	// call to 0x52EC20 in CPed::AimGun (0x50B2C0)+0x1B8
	legTurn = (QuatTurnFn)patch::Call(0x50ABDC, LegTurnHook);	// call to RtQuatRotate in CPed::CalculateNewVelocity (0x50A640)+0x59C
	camProc = (CamProcFn)patch::Call(0x46C7A3, CamProcHook);	// call to 0x48351A in 0x46C58C+0x217 (an unnamed function)
	patch::End();
	// CObject::ObjectDamage
	patch::Begin("things smashed on the guest");
	objDamage = (ObjDamageFn)patch::Hook(FN_CObject_ObjectDamage, ObjDamageHook, 5);
	patch::End();
}

// --- the other player's vehicle motor audio: cAudioManager::ProcessVehicle (0x5F5170) shifts gears from speed and restores grounded wheel
// contact on remote cars/bikes; ProcessPlayersVehicleEngine (0x5F0EA0) uses CReplay::Mode = 1 (the vehicle's own m_fGasPedal/m_fBrakePedal
// instead of pad 0); ProcessHeli (0x5F3DB0) and ProcessBoatEngine (0x5EE210) do the same when FindPlayerVehicle returns null for them
// --- a gear out of range (CVehicle+0x208 m_nCurrentGear; cTransmission m_nNumberOfGears at +0x4A of the transmission, tHandlingData+0x34):
// cTransmission::CalculateDriveAcceleration (0x5B2E20) shifts and recurses until the gear's speeds fit, and past the gear table that
// never happens (a stack overflow). Gear 0 is reverse, 1..nNumberOfGears forward
void
GameGearGuard(CVehicle *v)
{
	if(!v || !v->m_pHandlingData || (!v->IsCar() && !v->IsBike())) return;
	uint8 *gear = (uint8 *)v + 0x208, top = *((uint8 *)v->m_pHandlingData + 0x34 + 0x4A);
	if(top > 5) top = 5;	// the table holds 6 gears
	if(*gear <= top) return;
	static std::unordered_map<int, bool> logged;
	int ref = CPools::GetVehicleRef(v);
	if(!logged[ref]){
		logged[ref] = true;
		printf("[COOP] car %d: gear %d out of range (max %d), set to %d\n", ref, (int)*gear, (int)top, (int)top);
	}
	*gear = top;
}

typedef void (__thiscall *ProcVehFn)(void *, CVehicle *);
typedef void (__thiscall *ProcPlayerEngFn)(void *, void *, CVehicle *);
typedef CVehicle *(__cdecl *FindPlayerVehFn)(void);
static ProcVehFn procVeh;
static ProcPlayerEngFn procPlayerEng;
static FindPlayerVehFn findPlayerVehOrig;
static void __fastcall
ProcVehHook(void *mgr, void *, CVehicle *v)
{
	bool isCar = v && v->IsCar() && !v->IsRealHeli() && !v->IsPlane();
	bool isBike = v && v->IsBike();
	if(!CCoop::IsLinked() || !v || v->GetStatus() != STATUS_PLAYER || CCoop::LocalPlayerDrives(v) || !v->bEngineOn || (!isCar && !isBike)){
		procVeh(mgr, v);
		return;
	}
	if(v->m_pHandlingData){
		// the exe's CalculateGearForSimpleCar (0x5B2DC0) has no top: past the top gear's shift-up speed it shifts up every frame (the
		// guest's Pizza Boy reached gear 8 on the host, and the host's CalculateDriveAcceleration then recursed until the stack ran out)
		float fwd = DotProduct(v->m_vecMoveSpeed, v->GetForward());
		GameGearGuard(v);
		((void (__thiscall *)(void *, float, uint8 *))FN_cTransmission_CalculateGearForSimpleCar)(
			(char *)v->m_pHandlingData + 0x34, fwd, (uint8 *)v + 0x208);
		uint8 *gear = (uint8 *)v + 0x208, top = *((uint8 *)v->m_pHandlingData + 0x34 + 0x4A);
		if(*gear > top) *gear = top;
	}
	uint8 *wheels = (uint8 *)v + (isBike ? 0x4DC : 0x5C4);
	if(Abs(v->m_vecMoveSpeed.z) < 0.15f && wheels[1] == 0){
		uint8 saved[3] = { wheels[0], wheels[1], wheels[2] };
		wheels[0] = isBike ? 2 : 4;
		wheels[1] = wheels[2] = isBike ? 1 : 2;
		procVeh(mgr, v);
		memcpy(wheels, saved, 3);
		return;
	}
	procVeh(mgr, v);
}
static void __fastcall
ProcPlayerEngHook(void *mgr, void *, void *params, CVehicle *v)
{
	if(!CCoop::IsLinked() || !v || CCoop::LocalPlayerDrives(v)){
		procPlayerEng(mgr, params, v);
		return;
	}
	uint8 &replayMode = *(uint8 *)ADDR_CReplay_Mode;
	uint8 wasReplay = replayMode;
	float wasBrake = v->m_fBrakePedal;
	if(v->m_fGasPedal < -0.05f && v->m_fBrakePedal <= 0.05f) v->m_fBrakePedal = -v->m_fGasPedal;
	replayMode = 1;
	procPlayerEng(mgr, params, v);
	replayMode = wasReplay;
	v->m_fBrakePedal = wasBrake;
}
static CVehicle *__cdecl
AudioDriverVehHook(void)
{
	CVehicle *v = findPlayerVehOrig();
	return v && CCoop::IsLinked() && !CCoop::LocalPlayerDrives(v) ? nil : v;
}
static void
VehAudioHooks(void)
{
	patch::Begin("the other player's vehicle audio");
	procVeh = (ProcVehFn)patch::Call(0x5F57EC, ProcVehHook);	// call to cAudioManager::ProcessVehicle in cAudioManager::ProcessPhysical
	procPlayerEng = (ProcPlayerEngFn)patch::Call(0x5F2194, ProcPlayerEngHook);	// call to cAudioManager::ProcessPlayersVehicleEngine in ProcessVehicleEngine
	findPlayerVehOrig = (FindPlayerVehFn)patch::Call(0x5F3E53, AudioDriverVehHook);	// call to FindPlayerVehicle in cAudioManager::ProcessHeli
	patch::Call(0x5EE390, AudioDriverVehHook);	// call to FindPlayerVehicle in cAudioManager::ProcessBoatEngine
	patch::End();
}

// The game's room for people and cars is its own 140 and 110. Every further player is a ped more, in a car of its own, on every machine:
// room for them on top of whatever size is asked for here (another mod's included), so that they take none from the city's
typedef void *(__fastcall *PoolFn)(void *, int, int, const char *);
static PoolFn pedPool, vehPool;
static void *__fastcall
PedPoolHook(void *pool, int edx, int size, const char *name)
{
	return pedPool(pool, edx, size + 2*MULTI_MAX, name);	// a player and a passenger or bodyguard
}
static void *__fastcall
VehPoolHook(void *pool, int edx, int size, const char *name)
{
	return vehPool(pool, edx, size + MULTI_MAX, name);
}

void
PoolHooks(void)	// hooks.cpp GameStartupEngineHooks: before the game makes its pools
{
	patch::Begin("room for more players");
	pedPool = (PoolFn)patch::Call(0x4C02CC, PedPoolHook);	// call to the ped pool's constructor in CPools::Initialise
	vehPool = (PoolFn)patch::Call(0x4C02EB, VehPoolHook);	// the vehicle pool's
	patch::End();
}

void
GameSyncHooks(void)	// hooks.cpp GameOptionalEngineHooks
{
	GuestCreditHooks();
	GuestDamageHooks();
	PedThreatHooks();
	ScreenSideHooks();
	PedSideHooks();
	WorldSideHooks();
	MirrorWorldHooks();
	GuestJobHooks();
	SharedSightHooks();
	VehAudioHooks();
}
