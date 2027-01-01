// fixes.cpp -- Vice City 1.0: the fixes of vanilla engine bugs co-op runs into, as patches of the exe. Own code. What III has and
// VC does not need: the anim update already stops at 11 associations (0x40471B), FindKeyFrame already holds the
// last frame, PositionPedOutOfCollision has no grid search. The 10 free ped slots are AddPopHook's (hooks.cpp).
#include "engine.h"
#include "coop.h"
#include "coop_game.h"
#include "../core/src/game.h"	// Log
#include "../core/src/patch.h"
#include "../core/src/readwait.h"
#include "../core/src/soundback.h"
#include "../core/src/modelfile.h"
#include "../core/src/textguard.h"
#include "coop_rules.h"	// CoopHeightOnLine
#include "coop_transport.h"	// NowMs
#include <intrin.h>
#include <algorithm>

// 1. CPed::DeleteRwObject (0x50D8D0, slot 6 of every ped vtable) is `call CEntity::DeleteRwObject; ret`: the clump goes and with it the seat anim
// m_pVehicleAnim (+0x1F8) that the ped keeps pointing at (a seated player re-dressed by a mission start, the avatar's undress, a replayed
// UNDRESS_CHAR; leaving the car then wrote through it).
typedef void (__thiscall *EntFn)(CEntity *);
static EntFn entDeleteRw;
static void __fastcall
PedDeleteRwObject(CPed *p)
{
	p->m_pVehicleAnim = nil;
	entDeleteRw(p);
}

// 2. CPed::MoveHeadToLook (0x50B700): a look target that is a ped with no model (the avatar undressed by a script's outfit swap) has no bones;
// the exe goes on to read them and crashes. m_pLookTarget (+0x528).
typedef void (__thiscall *PedFn)(CPed *);
static PedFn moveHead;
static void __fastcall
MoveHeadHook(CPed *ped)
{
	CEntity *t = ped->m_pLookTarget;
	if(t && t->IsPed() && !t->m_rwObject){
		ped->ClearLookFlag();
		return;
	}
	moveHead(ped);
}

// 3. RpAnimBlendClumpUpdateAnimations (0x404690) passes its node list to the keyframe update (0x404600) and the frame callbacks (ForAllFrames,
// 0x401B90) whatever it holds, and those read the first node before looking for the list's end: a clump whose every animation faded out and was
// deleted in this very update has an empty list (co-op sets anims directly on mirrors and the avatar; crash at 0x403ED2).
// co-op's loops test first. Empty: the bones stay as they are.
// Both also walk every bone of the character, while an animation has a node only for each bone of the model it was made for (24 for a normal
// ped): a replaced model or a scene's (up to 53 bones) playing a normal animation read past the nodes' end (crash at 0x40438D). The walk ends
// with the shortest animation's nodes; the bones past it stay as they are.
struct UpdateData { int foobar; void *nodes[12]; };
typedef void (__cdecl *KeyFn)(void *, UpdateData *, int);
static KeyFn keyframes;
typedef void (__thiscall *AllFn)(void *, void *, UpdateData *);
static AllFn allFrames;
static int
BonesWithNodes(UpdateData *d, int bones)
{
	int n = bones;
	for(int i = 0; i < 12 && d->nodes[i]; i++){
		void *assoc = AnimNodeAssociation(d->nodes[i]);
		if(AnimAssocNumNodes(assoc) < n) n = AnimAssocNumNodes(assoc);
	}
	static bool said;
	if(n < bones && !said){
		said = true;
		printf("[COOP] anim: a character with %d bones plays an animation made for %d (a replaced model?): the rest stay still\n", bones, n);
	}
	return n;
}
static void __cdecl KeyframesHook(void *frames, UpdateData *d, int n) { if(d->nodes[0]) keyframes(frames, d, BonesWithNodes(d, n)); }
static void __fastcall
AllFramesHook(void *clump, void *, void *cb, UpdateData *d)
{
	if(!d->nodes[0]) return;
	int &numFrames = AnimClumpNumFrames(clump);
	int bones = numFrames;
	numFrames = BonesWithNodes(d, bones);
	allFrames(clump, cb, d);
	numFrames = bones;
}

// 4. CCarCtrl::GenerateOneRandomCar asks CPathFind::TestCoorsCloseness (0x437A40) for a road route between the player and the new car's spot;
// the exe's call (0x42760F) passes the spot as the target, so the search runs from the player to the spot, and co-op's from the spot to the player.
// One-way roads make the two differ: the exe kept the cars driving away from the player, and its last test (a new car must come toward the
// player) deleted them; at the shop spot 210 of 211 such cars went and the street stayed empty (ram_traffic_guest). Swapped to co-op's order.
// The limits (150 m by road for a car, 100 m for a ped, 0x687D00/04) are the values the community bug-fix patches use, times
// TheCamera.GenerationDistMultiplier:
// the exe scales the distance it spawns at by that but not the limit.
static float closeCarLimit = 150.0f, closePedLimit = 100.0f;
typedef bool (__thiscall *CloseFn)(void *, CVector, uint8, CVector);
static CloseFn closeOrig;
static bool __fastcall
CloseHook(void *paths, int, CVector spot, uint8 type, CVector player)
{
	float mult = TheCamera.GenerationDistMultiplier;
	// set at every street car's try: the ped generator's calls read the last
	closeCarLimit = 150.0f*mult;
	closePedLimit = 100.0f*mult;
	return closeOrig(paths, player, type, spot);
}

// 5. A cutscene anim slot without its animation (its model not loaded here) has no hierarchy: nil, or (in The Party's cutscene, law_1b,
// slot of wfyg1) a stale word of the heap. The exe's CAnimBlendAssocGroup::GetAnimation(name) (0x401190) read the name through it, and
// CCutsceneMgr::SetCutsceneAnim (0x4066A0) takes the lookup's copy unchecked (guest crash 0x401212 from 0x4066CC). Own body for the lookup
// (the III plugin's GetAnimHook); a hierarchy counts only inside CAnimManager::ms_aAnimations, and an anim not found is not set.
static uintptr_t animLo = ADDR_CAnimManager_ms_aAnimations, animHi = ADDR_CAnimManager_ms_aAnimations + sizeof CAnimManager::ms_aAnimations;
static void *__fastcall GetAnimHook(int *g, void *, const char *name)
{
	for(int i = 0; i < g[2]; i++){
		CAnimBlendAssociation *a = (CAnimBlendAssociation *)g[1] + i;
		uintptr_t h = (uintptr_t)a->hierarchy;
		if(h >= animLo && h < animHi && !_stricmp((const char *)h, name)) return a;
	}
	return nil;
}
// CopyAnimation(name) (0x401050), which SetCutsceneAnim calls after the lookup, walks the same slots: at 0x401086 (`mov ebp,[edi+eax+0x14];
// jmp 0x4010D2`, the slot's hierarchy, whose name it compares) a hierarchy outside the table goes to the next slot (0x401100) (crash at
// 0x4010D2)
static __declspec(naked) void CopySlotStub(void) { __asm {
	add esp, 4
	mov ebp, [edi + eax + 0x14]
	cmp ebp, animLo
	jb next
	cmp ebp, animHi
	jae next
	push SITE_unnamed_401010_plusC2	// in 0x401010+0xC2 (an unnamed function)
	ret
next:
	push SITE_unnamed_401010_plusF0	// in 0x401010+0xF0 (an unnamed function)
	ret } }
// The scene's group gets a slot's anim only when the model of that name is in memory as the scene loads (0x401380). The host's script has the
// two street women of The Party (wfyg1, wfyg2) loaded by then, the guest has them first with their object: the slot is filled now, as 0x401380 does
void CCutsceneMgr::CoopEnsureAnim(const char *name)
{
	int *g = (int *)ADDR_CCutsceneMgr_ms_cutsceneAssociations;	// CAnimBlendAssocGroup: anim block, slots, their count, first id, group id
	if(!g[0] || !g[1] || GetAnimHook(g, nil, name)) return;
	CAnimBlock *block = (CAnimBlock *)g[0];
	int first = block->firstIndex, n = block->numAnims;
	for(int i = 0; i < n && i < g[2]; i++){
		uintptr_t h = animLo + (first + i)*sizeof(CAnimBlendHierarchy);
		if(h < animLo || h >= animHi || _stricmp((const char *)h, name)) continue;
		CBaseModelInfo *mi = exe::ClumpModelOfName(name);
		if(!mi || !mi->GetRwObject()) return;
		RpClump *clump = ((RpClump *(__thiscall *)(CBaseModelInfo *))mi->vtbl[3])(mi);	// CreateInstance
		if(!clump) return;
		CAnimBlendAssociation *a = (CAnimBlendAssociation *)g[1] + i;
		exe::RpAnimBlendClumpInit(clump);
		exe::AnimBlendAssociationInit(a, clump, h);
		if(IsClumpSkinned(clump)) RpClumpForAllAtomics(clump, (RpAtomic *(*)(RpAtomic *, void *))FN_AtomicRemoveAnimFromSkinCB, nil);
		exe::RpClumpDestroy(clump);
		a->animId = (int16)(i + *(int16 *)&g[3]);
		a->groupId = *(int16 *)&g[4];
		printf("[COOP] cutscene anim %s: its model came after the scene, its slot filled now\n", name);
		return;
	}
}
typedef void (__cdecl *CutAnimFn)(const char *, void *);
static CutAnimFn cutAnimOrig;
static void __cdecl CutAnimHook(const char *name, void *obj)
{
	if(GetAnimHook((int *)ADDR_CCutsceneMgr_ms_cutsceneAssociations, nil, name)) cutAnimOrig(name, obj);
	else printf("[COOP] cutscene anim %s not here: its object keeps no anim\n", name);
}

// The exe's ManagePopulation turns a far street object back into a dummy without checking the dummy pool's New (0x53D954): a full pool gives a nil
// dummy and its matrix write crashes. Its room test (0x53D931) now
// also says "no room" while the dummy pool is full: the object stays real until a slot frees.
typedef void (__cdecl *KindaFn)(const CVector &, float, bool, int16 *, int16, CEntity **, bool, bool, bool, bool, bool);
static KindaFn kindaOrig;
bool CoopDummyPoolFull(void)
{
	CDummyPool *d = CPools::GetDummyPool();
	if(!d || d->GetNoOfFreeSpaces() > 0) return false;
	static uint32 said;
	// always on
	if(!said || (int32)(CTimer::GetTimeInMilliseconds() - said) > 10000){
		said = CTimer::GetTimeInMilliseconds();
		printf("[COOP] dummy pool full (%d): street objects stay real\n", d->GetSize());
	}
	return true;
}
static void __cdecl DummyRoomHook(const CVector &at, float r, bool a, int16 *n, int16 max, CEntity **e, bool b0, bool b1, bool b2, bool b3,
	bool b4)
{
	kindaOrig(at, r, a, n, max, e, b0, b1, b2, b3, b4);
	if(*n == 0 && CoopDummyPoolFull()) *n = 1;
}

// A restart or load turns every object back into a dummy (CPopulation::ConvertAllObjectsToDummyObjects 0x53D430), loose car parts too, and
// takes a full pool's nil dummy the same way (the crash). Few slots are spare, and those of the parts never came free again: a loose part is
// deleted here, a street object stays real while the pool is full.
typedef bool (__thiscall *CanDeleteFn)(CObject *);
static CanDeleteFn canDeleteOrig;
static bool __fastcall
RestartToDummy(CObject *o)
{
	if(!canDeleteOrig(o)) return false;
	if(o->ObjectCreatedBy == TEMP_OBJECT){
		CWorld::Remove(o);
		CWorld::RemoveReferencesToDeletedObject(o);
		delete o;
		return false;
	}
	return !CoopDummyPoolFull();
}

// 4. CGarages::AddOne (0x434120) never checks NumGarages >= NUM_GARAGES: past 32 it writes aGarages over CHeli::pHelis (0x813D10).
typedef int16 (__cdecl *AddGarageFn)(float, float, float, float, float, float, float, float, uint8, int32);
static AddGarageFn addGarage;
static int16 __cdecl
AddGarageHook(float x1, float y1, float z1, float x2, float y2, float x3, float y3, float z2, uint8 type, int32 target)
{
	if(CGarages::NumGarages >= NUM_GARAGES){
		printf("[COOP] fix: CGarages::AddOne refused at %u garages (table full)\n", (unsigned)CGarages::NumGarages);
		return NUM_GARAGES - 1;
	}
	return addGarage(x1, y1, z1, x2, y2, x3, y3, z2, type, target);
}

// 5. An AI car steering round peds and objects (CCarCtrl::WeaveThroughPedsSectorList 0x4230F0, WeaveThroughObjectsSectorList 0x422B00) divides
// by the distance to each: one exactly at the car's centre gives an endless angle, and the loop that brings it into range never ends (the
// game froze). The exe's version for cars passes over anything nearer than 1 m; here the distance is never less than that.
static float __cdecl
WeaveDistance(float sqr)
{
	return sqr > 1.0f ? sqrtf(sqr) : 1.0f;
}

// 6. The ground under a ped or wheel (a vertical line against a triangle, CCollision 0x4114E0 for the one it stood on last and 0x411B20
// for a model's) is worked out as a share of the line, divided by how steep the triangle is to it. Exactly in the plane of an upright
// triangle that is 0/0 or x/0, and with Direct3D's 24-bit FPU nearly so gives any height at all: the exe says "hit" with a height that is no
// number, or metres off the line, and writes it into the ped (the guest's camera took the NaN over: a freeze of 37 s, then a crash).
// A hit whose height is not on the line is no hit.
struct StoredTriangle {	// CStoredCollPoly
	CVector verts[3];
	bool valid;
	char pad[3];
};
static_assert(sizeof(StoredTriangle) == 0x28, "CStoredCollPoly");
typedef bool (__cdecl *StoredGroundFn)(const CVector *, float, CColPoint *, StoredTriangle *);
typedef bool (__cdecl *ModelGroundFn)(const float *, void *, void *, CColPoint *, float *, bool, bool, StoredTriangle *);
static StoredGroundFn storedGround;
static ModelGroundFn modelGround;

static void
SayGroundMiss(const char *which, float x, float y, float z, float hit)
{
	static uint32 saidAt;
	uint32 now = NowMs();
	if(saidAt && CoopElapsed(now, saidAt) < 10000) return;
	saidAt = now;
	printf("[COOP] fix: ground hit of an upright triangle passed over (%s) at %.2f %.2f %.2f: its height came out as %.2f\n", which, x, y, z, hit);
}

static bool __cdecl
StoredGroundHook(const CVector *from, float zEnd, CColPoint *hit, StoredTriangle *tri)
{
	if(!storedGround(from, zEnd, hit, tri)) return false;
	if(CoopHeightOnLine(hit->point.z, from->z, zEnd)) return true;
	SayGroundMiss("stood on", from->x, from->y, from->z, hit->point.z);
	tri->valid = false;	// as the exe leaves it at a miss: the caller goes on to the models
	return false;
}

// line: a CColLine, its start at 0 and its end at 0x10
static bool __cdecl
ModelGroundHook(const float *line, void *mat, void *model, CColPoint *hit, float *nearest, bool ignoreSeeThrough, bool arg7, StoredTriangle *tri)
{
	CColPoint hitWas = *hit;
	float nearestWas = *nearest;
	StoredTriangle triWas;
	if(tri) triWas = *tri;
	if(!modelGround(line, mat, model, hit, nearest, ignoreSeeThrough, arg7, tri)) return false;
	if(CoopHeightOnLine(hit->point.z, line[2], line[6])) return true;
	SayGroundMiss("model", line[0], line[1], line[2], hit->point.z);
	// the nearest hit so far stays the one found before this model
	*hit = hitWas;
	*nearest = nearestWas;
	if(tri) *tri = triWas;
	return false;
}

// 7. The game's wait for a file read (CdStreamSync 0x4083D0) and the end of a read in the reader thread (CdStreamThread 0x408270) can
// miss each other, and the game then stands still for good while loading (core/src/readwait.h). In before the game makes the reader
// thread: DllMain runs ahead of the exe's own start, and with a reader already there the code could be running while it changes, so the
// fix stays out then.
void
GameReadWaitHooks(void)
{
	if(*(void **)ADDR_gpReadInfo){
		Log("[COOP] patch: fix: lost wake-up of a file read OFF: the game's reader thread already runs");
		return;
	}
	ReadWaitInit();
	patch::Begin("fix: lost wake-up of a file read");
	// the code round the two sites that they rely on: another mod's own cure of the same fault turns this one off
	patch::Untouched(FN_CdStreamSync, SITE_ReadWaitStub_call - FN_CdStreamSync);
	patch::Untouched(SITE_ReadWaitStub_call + 16, 10);	// busy = 0; return status
	patch::Untouched(FN_CdStreamThread, SITE_ReadDoneStub_call - FN_CdStreamThread);
	patch::Untouched(SITE_ReadDoneStub_call + 11, 20);	// je; ReleaseSemaphore; busy = 0
	patch::CallAt(SITE_ReadWaitStub_call, ReadWaitStub, "\xC6\x43\x0D\x01\x8B\x43\x14\x6A\xFF\x50\xFF\x15\xEC\x23\x6F\x00", 16);
	patch::CallAt(SITE_ReadDoneStub_call, ReadDoneStub, "\xC7\x43\x04\x00\x00\x00\x00\x80\x7B\x0D\x00", 11);
	patch::End();
}

// 8. The video mode change (0x601770) shuts the engine down and starts it in the new mode. When the display refuses that mode the exe asks
// to quit and shows a message, with no camera left, and whatever still draws then (WindowedMode 1.x clears the camera after the change)
// crashes. The engine is started in another mode instead: 640x480 full screen, the one the exe itself takes at its first start, in 32 then
// 16 bits, the desktop's own size, the refused one once more (a refusal can pass), then every other full screen mode, the smallest first.
// With none of them the game ends right after the exe's message.
enum { VIDEOMODE_EXCLUSIVE = 1, VIDEOMODES_MAX = 128, ENGINE_DOWN = 0, ENGINE_INITIALISED = 1 };
struct SafeMode {
	int id, width, height, depth;
};
static SafeMode safeModes[VIDEOMODES_MAX];
static int numSafeModes, videoModesListed;
typedef int (__cdecl *GetAdapterFn)(void);
static GetAdapterFn getAdapter;

// the order they are tried in: lower is earlier
static int
SafeModeRank(const SafeMode &m, int refused, int deskWidth, int deskHeight)
{
	if(m.width == 640 && m.height == 480) return m.depth == 32 ? 0 : 1;
	if(m.width == deskWidth && m.height == deskHeight && m.depth == 32) return 2;
	if(m.id == refused) return 3;
	return m.depth == 32 ? 4 : 5;
}

// the refused mode is known, and the engine is down: only the order is left to make
static void
OrderSafeModes(int refused)
{
	DEVMODEA desk = {};
	desk.dmSize = sizeof(desk);
	if(!EnumDisplaySettingsA(nullptr, ENUM_REGISTRY_SETTINGS, &desk)) desk.dmPelsWidth = desk.dmPelsHeight = 0;
	int width = desk.dmPelsWidth, height = desk.dmPelsHeight;
	std::stable_sort(safeModes, safeModes + numSafeModes, [=](const SafeMode &a, const SafeMode &b){
		int ra = SafeModeRank(a, refused, width, height), rb = SafeModeRank(b, refused, width, height);
		return ra != rb ? ra < rb : a.width*a.height < b.width*b.height;
	});
}

// the engine is still up here: only now can it list the modes
static int __cdecl
VideoModeSafeHook(void)
{
	videoModesListed = exe::NumVideoModes();
	numSafeModes = 0;
	for(int i = 0; i < videoModesListed && numSafeModes < VIDEOMODES_MAX; i++){
		int mode[4];	// width, height, depth, flags
		if(!exe::VideoModeInfo(mode, i)) continue;
		if(mode[3] & VIDEOMODE_EXCLUSIVE) safeModes[numSafeModes++] = { i, mode[0], mode[1], mode[2] };
	}
	return getAdapter();
}

typedef int (__cdecl *RsEventFn)(int event, void *param);
static RsEventFn rsEvent;
static int __cdecl
VideoModeStartHook(int event, void *window)
{
	int *mode = (int *)ADDR_videoModeToSet;
	int refused = *mode;
	int ok = rsEvent(event, window);
	if(ok) return ok;
	Log("[COOP] video mode %d could not be set; the display lists %d modes, %d of them full screen", refused, videoModesListed, numSafeModes);
	OrderSafeModes(refused);
	if(numSafeModes == 0 || safeModes[0].width != 640 || safeModes[0].height != 480) Log("[COOP] no 640x480 full screen mode among them");
	for(int i = 0; i < numSafeModes; i++){
		const SafeMode &m = safeModes[i];
		// a start that failed early leaves the engine initialised, and the next start would refuse that
		int state = RwEngineStatus();
		if(state == ENGINE_INITIALISED){
			exe::EngineTerm();
			state = RwEngineStatus();
		}
		// one that came up and failed later cannot be started over
		if(state != ENGINE_DOWN){
			Log("[COOP] no other video mode tried: the engine is still up (state %d)", state);
			break;
		}
		*mode = m.id;
		ok = rsEvent(event, window);
		Log("[COOP] video mode %d (%dx%d, %d bits): %s", m.id, m.width, m.height, m.depth, ok ? "set instead" : "could not be set either");
		if(!ok) continue;
		*(int *)ADDR_FrontEndMenuManager_videoMode = *(int *)ADDR_FrontEndMenuManager_videoModeWanted = m.id;
		return ok;
	}
	return 0;	// the exe's own message, then VideoModeFailedHook ends the game
}

typedef int (WINAPI *MessageBoxFn)(HWND, LPCWSTR, LPCWSTR, UINT);
static MessageBoxFn videoModeMessage;
static int WINAPI
VideoModeFailedHook(HWND window, LPCWSTR text, LPCWSTR title, UINT type)
{
	Log("[COOP] no video mode could be set: the game shows its message and ends");
	videoModeMessage(window, text, title, type);
	Log("[COOP] process exits normally");	// ExitProcess skips the atexit line
	ExitProcess(0);	// going back would draw and shut down with no engine
}

// the message lets window messages through, and other mods may draw on those: a clear with no camera is a failed one
typedef void *(__cdecl *CameraClearFn)(void *camera, void *colour, int flags);
static CameraClearFn cameraClear;
static void *__cdecl
CameraClearHook(void *camera, void *colour, int flags)
{
	return camera ? cameraClear(camera, colour, flags) : nil;
}

// from DllMain: the mode can change before the first frame
void
GameVideoModeHooks(void)
{
	patch::Begin("fix: video mode the display refuses");
	getAdapter = (GetAdapterFn)patch::Call(SITE_VideoModeSafeHook_call, VideoModeSafeHook);
	rsEvent = (RsEventFn)patch::Call(SITE_VideoModeStartHook_call, VideoModeStartHook);
	videoModeMessage = (MessageBoxFn)patch::Call(SITE_VideoModeFailedHook_call, (const void *)VideoModeFailedHook);
	patch::End();
	// of its own: another mod at this entry must not cost the fallback. Detour, as mods call the address itself
	patch::Begin("fix: clear with no camera");
	cameraClear = (CameraClearFn)patch::Detour(FN_RwCameraClear, (const void *)CameraClearHook, 9);
	patch::End();
}

// 9. The radio's MP3 station with no MP3 files on this machine (the other player picked it, or the files are gone): starting it from its beginning
// falls back to the first station, starting it part way in (0x5D61CA) walks the empty list and reads through nil. Same fallback there.
static __declspec(naked) void Mp3ListStub(void) { __asm {
	mov edi, ds:[ADDR_mp3List]
	test edi, edi
	jz none
	ret
none:
	add esp, 4
	push SITE_StartStreamedFile_noMp3
	ret } }

// 10. A bike's PreRender (0x60E3E0) and its control (0x611050) ask for the lean animations of the rider's clump (+0x4C), and a rider undressed by
// a script's outfit swap has none: no rider for that frame.
static __declspec(naked) void BikeLeanRiderStub(void) { __asm {
	mov edi, [ebp + 0x1A8]
	test edi, edi
	jz done
	cmp dword ptr [edi + 0x4C], 0
	jne done
	xor edi, edi
done:
	ret } }
static __declspec(naked) void BikeBrakeRiderStub(void) { __asm {
	mov ebx, [ebp + 0x1A8]
	test ebx, ebx
	jz done
	cmp dword ptr [ebx + 0x4C], 0
	jne done
	xor ebx, ebx
done:
	ret } }

// 11. CPed::Dress (0x4EEFD0) takes for granted that the model CPed::Undress asked for is in memory. With a mod loader in the streaming the player's
// outfit may not have come in, and the ped then gets no clump, which the exe reads at once. It is loaded here, else the outfit worn before.
static char wornOutfit[24];
typedef void (__thiscall *UndressFn)(CPed *, const char *);
static UndressFn undress;
static void __fastcall
UndressHook(CPed *ped, int, const char *name)
{
	if(ped->IsPlayer() && CStreaming::HasModelLoaded(COOP_MODEL_PLAYER))
		snprintf(wornOutfit, sizeof(wornOutfit), "%s", CModelInfo::GetModelInfo(COOP_MODEL_PLAYER)->GetModelName());
	undress(ped, name);
}
static bool
ModelReady(int model)
{
	return CStreaming::HasModelLoaded(model) && CModelInfo::GetModelInfo(model)->GetRwObject();
}
static PedFn dress;
static void __fastcall
DressHook(CPed *ped)
{
	int model = ped->m_modelIndex;
	if(model >= 0 && !ModelReady(model)){
		char asked[24];
		snprintf(asked, sizeof(asked), "%s", CModelInfo::GetModelInfo(model)->GetModelName());
		CStreaming::RequestModel(model, STREAMFLAGS_DONT_REMOVE | GAME_REQUIRED);
		CStreaming::LoadAllRequestedModels(false);
		bool ready = ModelReady(model);
		Log("[COOP] the outfit %s was not loaded when it was put on: %s", asked, ready ? "loaded now" : "it does not load");
		if(!ready && model == COOP_MODEL_PLAYER && wornOutfit[0]){
			CStreaming::RequestSpecialModel(model, wornOutfit, STREAMFLAGS_DONT_REMOVE | GAME_REQUIRED);
			CStreaming::LoadAllRequestedModels(false);
			Log("[COOP] the outfit worn before, %s: %s", wornOutfit, ModelReady(model) ? "put on instead" : "does not load either");
		}
	}
	dress(ped);
}

// 12. CFont::GetNumberLines (0x550C70) and CFont::GetTextRect (0x550720), used for text with a background, start a new line for a word that does
// not fit, over and over for one wider than a whole line: the game froze. The line is made wide enough for the widest word while they count.
static float
WidestWord(wchar *text)
{
	float widest = 0.0f;
	while(*text){
		widest = std::max(widest, CFont::GetStringWidth(text, false));
		while(*text && *text != ' '){
			if(*text == '~'){	// a token, ~ to ~
				text++;
				while(*text && *text != '~') text++;
				if(!*text) return widest;
			}
			text++;
		}
		if(*text) text++;
	}
	return widest;
}
struct WideLine {
	float *limit, was;
	WideLine(float start, wchar *text)
	{
		limit = (float *)(*(bool *)ADDR_CFont_centre ? ADDR_CFont_centreSize : ADDR_CFont_wrapX);
		was = *limit;
		float needed = start + WidestWord(text);
		if(needed > was) *limit = needed + 1.0f;	// 1: the exe adds the letters up in another order
	}
	~WideLine() { *limit = was; }
};
typedef int (__cdecl *NumberLinesFn)(float x, float y, wchar *text);
static NumberLinesFn numberLines;
static int __cdecl
NumberLinesHook(float x, float y, wchar *text)
{
	TextGuard guard((uint16_t *&)text, "GetNumberLines", _ReturnAddress());
	WideLine wide(*(bool *)ADDR_CFont_centre || *(bool *)ADDR_CFont_rightJustify ? 0.0f : x, text);
	return numberLines(x, y, text);
}
typedef void (__cdecl *TextRectFn)(void *rect, float x, float y, wchar *text);
static TextRectFn textRect;
static void __cdecl
TextRectHook(void *rect, float x, float y, wchar *text)
{
	TextGuard guard((uint16_t *&)text, "GetTextRect", _ReturnAddress());
	WideLine wide(*(bool *)ADDR_CFont_centre ? 0.0f : x, text);
	textRect(rect, x, y, text);
}

// REMOVE_SOUND (0x454EF7) looks its handle up in the audio script object pool unchecked (GetAt 0x454FC0): a handle that was never made
// (a global no command had set yet) has its index past the pool and is read through. Outside the pool it is no object: the exe then
// says so and goes on, as it does for a sound already gone.
typedef void *(__thiscall *SoundAtFn)(void *, int32);
static SoundAtFn soundAt;
static void *__fastcall
SoundAtHook(void *pool, void *, int32 handle)
{
	if(handle < 0 || (handle >> 8) >= PoolSize(pool)){
		printf("[COOP] REMOVE_SOUND of handle %d (0x%X): no such sound object, skipped\n", handle, (unsigned)handle);
		return nil;
	}
	return soundAt(pool, handle);
}

// CPed::PedAnimStepOutCarCB (0x5199F0, an anim callback: reached by pointer, so hooked at its entry): a ped that flees after getting out
// starts no door anim (0x519DA0) and never gets PedSetOutCarCB when it has none: it stays in PED_EXIT_CAR in its seat.
typedef void (__cdecl *AnimCbFn)(CAnimBlendAssociation *, void *);
static AnimCbFn stepOutCB;
static void __cdecl
StepOutHook(CAnimBlendAssociation *a, void *arg)
{
	CPed *ped = (CPed *)arg;
	// a copy of a ped that leaves the door open there: so does it, but only for this call (the flag would have it flee by itself after)
	bool open = CCoop::IsLinked() && ped && CCoop::CopyLeavesDoorOpen(ped) && !PedFleesAfterExit(ped);
	if(open) PedFleesAfterExitSet(ped, true);
	stepOutCB(a, arg);
	if(open) PedFleesAfterExitSet(ped, false);
	if(CCoop::IsLinked() && ped && ped->m_nPedState == PED_EXIT_CAR && ped->bInVehicle
		&& (!ped->m_pVehicleAnim || ped->m_pVehicleAnim == a)){
		printf("[COOP] ped %d stepped out of its car with no door anim (it flees): set out of the car\n", CPools::GetPedRef(ped));
		exe::PedPedSetOutCarCB(nil, ped);
	}
}

// CPed::PedAnimAlignCB (0x51B3A0): a ped at a car (not a bike) whose m_vehDoor is no door (11, 12, 15, 16; 19 is set too) asks for the
// door's state with an uninitialised door index: it quits entering instead
static AnimCbFn alignCB;
static void __cdecl
AlignHook(CAnimBlendAssociation *a, void *arg)
{
	CPed *ped = (CPed *)arg;
	CVehicle *veh = ped->m_pMyVehicle;
	int door = ped->m_vehDoor, state = ped->m_nPedState;
	if(veh && veh->m_vehType != VEHICLE_TYPE_BIKE && (state == PED_ENTER_CAR || state == PED_CARJACK)
		&& door != 11 && door != 12 && door != 15 && door != 16 && door != 19){
		static int said;
		if(said++ < 10)
			printf("[COOP] ped %d (model %d, state %d) aligned to a car door with enter type %d: quits entering\n",
				CPools::GetPedRef(ped), ped->GetModelIndex(), state, door);
		if(a) a->blendDelta = -1000.0f;
		exe::PedQuitEnteringCar(ped);
		return;
	}
	alignCB(a, arg);
}

// CAutomobile::OpenDoor (0x59CF50) turns the door's frame without a look: a car whose model has not got that door (a car without doors whose
// status no longer says missing, a mod's car) read a null frame as a ped got out (crash at 0x4DFB30)
typedef void (__thiscall *OpenDoorFn)(CAutomobile *, int, int, float);
static OpenDoorFn openDoor;
static void __fastcall
OpenDoorHook(CAutomobile *a, int, int component, int door, float ratio)
{
	if(component < 0 || component >= (int)ARRAY_SIZE(a->m_aCarNodes) || !a->m_aCarNodes[component]) return;
	openDoor(a, component, door, ratio);
}

// CPool::New (every pool's copy): `if(++m_allocPtr == m_size)` leaves m_allocPtr at m_size when the pool is full, and the next New counts
// past the end for good: it hands out slots of the memory behind the pool. The test's `jne` turned `jl` (signed) makes it `>=`.
static const uintptr_t (&poolNewWrap)[12] = SITES_CPool_New_wrap_tests;

// CCarCtrl::GenerateOneRandomCar's "test for collision" flag ([esp+0x14]) is not set on the path of a player high up (0x427029): the stack's
// left-over byte decided whether the new street car was tested. Cleared where the function clears the flag beside it ([esp+0x18]).
static __declspec(naked) void SpawnTestStub(void) { __asm {
	mov byte ptr [esp+0x1C], 0
	mov byte ptr [esp+0x18], 0
	ret } }

// CCarCtrl::PickNextNodeToChaseCar (0x4213A0) searches the route to a target at height 0: on a bridge or a ramp the chaser took the road
// below. The height is the target car's, or the player's when there is none.
typedef void (__cdecl *ChaseFn)(CVehicle *, float, float, CVehicle *);
static ChaseFn chaseOrig;
static float chaseZ;
static void __cdecl
ChaseHook(CVehicle *v, float x, float y, CVehicle *target)
{
	chaseZ = target ? target->GetPosition().z : FindPlayerCoors().z;
	chaseOrig(v, x, y, target);
}
static __declspec(naked) void ChaseZStub(void) { __asm {
	push eax
	mov eax, chaseZ
	mov [esp+0x8C+8], eax
	pop eax
	ret } }

// CPlayerInfo::Process, 2 s after a script took the remote car back: it marks the car for removal through m_pRemoteVehicle (ecx) without
// asking whether it still exists. A car removed in between has cleared that pointer. What the code replaced left in al is not read.
static __declspec(naked) void RemoteCarGoneStub(void) { __asm {
	test ecx, ecx
	jz gone
	or byte ptr [ecx+0x53], 0x80	// bRemoveFromWorld
gone:
	ret } }

// The loader reads default.dat before the game's first frame: in with the patches DllMain makes.
void
GameModelFileHooks(void)
{
	static const char *const needed[] = { "AIR_VLO", "WHEELS", nullptr };
	static const ModelFileSites sites = { SITE_modelFile_open, SITE_clumpFile_open, SITE_markerFile_open, FN_RwStreamOpen };
	ModelFileHooks(sites, needed);
}

void
GameFixHooks(void)
{
	SoundBackHooks(FN_cSampleManager_ReleaseDigitalHandle, 11, FN_cSampleManager_ReacquireDigitalHandle, FN_psCameraBeginUpdate);
	// 0x42760F call to 0x437A40 in CCarCtrl::GenerateOneRandomCar (0x426DB0)+0x85F; 0x437ACA in 0x4377F0+0x2DA (an unnamed function);
	// 0x687D00 data, used at 0x4377F0; 0x437AE7 in 0x4377F0+0x2F7 (an unnamed function); 0x687D04 data, used at 0x4377F0
	patch::Begin("fix: street car spawn route test");
	closeOrig = (CloseFn)patch::Call(SITE_CloseHook_call, CloseHook);
	patch::Pointer(SITE_closeCarLimit_pointer, ADDR_closeCarLimit_orig, &closeCarLimit);
	patch::Pointer(SITE_closePedLimit_pointer, ADDR_closePedLimit_orig, &closePedLimit);
	patch::End();
	// call to CWorld::FindObjectsKindaColliding in CPopulation::ManagePopulation (0x53D690)+0x2A1
	patch::Begin("fix: dummy pool full");
	kindaOrig = (KindaFn)patch::Call(SITE_DummyRoomHook_call, DummyRoomHook);
	canDeleteOrig = (CanDeleteFn)patch::Call(SITE_RestartToDummy_call, RestartToDummy);	// the call to CObject::CanBeDeleted
	patch::End();
	// unnamed function, slot 6 of the vtable CCivilianPed::CCivilianPed stores (0x691BAC); slot 6 of the vtable CCopPed::CCopPed stores
	// (0x691CE4); slot 6 of the vtable CEmergencyPed::CEmergencyPed stores (0x691D78); slot 6 of the vtable CPed::CPed stores (0x69272C);
	// slot 6 of the vtable CCopPed::CCopPed stores (0x691CE4); slot 6 of the vtable CEmergencyPed::CEmergencyPed stores (0x691D78); slot 6
	// of the vtable CPed::CPed stores (0x69272C)
	patch::Begin("fix: seat anim of a deleted ped model");
	entDeleteRw = (EntFn)patch::Call(SITE_PedDeleteRwObject_call, PedDeleteRwObject);
	patch::End();
	// CPed::MoveHeadToLook
	patch::Begin("fix: head turn to a ped without a model");
	moveHead = (PedFn)patch::Hook(FN_CPed_MoveHeadToLook, MoveHeadHook, 6);
	patch::End();
	patch::Begin("fix: anim update with no animation left");
	// 0x40484B call to 0x404600 in 0x404690+0x1BB (an unnamed function); 0x40487C call to 0x401B90 in 0x404690+0x1EC (an unnamed function);
	// 0x40489E call to 0x401B90 in 0x404690+0x20E (an unnamed function)
	keyframes = (KeyFn)patch::Call(0x40484B, KeyframesHook);
	allFrames = (AllFn)patch::Call(SITE_AllFramesHook_call_40487C, AllFramesHook);
	patch::Call(SITE_AllFramesHook_call_40489E, AllFramesHook);
	patch::End();
	// 0x401190 unnamed function, called by CAnimManager::AddAnimation and CCutsceneMgr::SetCutsceneAnimToLoop and
	// CCutsceneMgr::SetCutsceneAnim; 0x4066A0 CCutsceneMgr::SetCutsceneAnim
	patch::Begin("fix: cutscene anim without its animation");
	patch::Jump(FN_unnamed_401190, GetAnimHook);
	cutAnimOrig = (CutAnimFn)patch::Hook(FN_CCutsceneMgr_SetCutsceneAnim, CutAnimHook, 5);
	// in 0x401010+0x76 (an unnamed function)
	patch::CallAt(0x401086, CopySlotStub, "\x8B\x6C\x07\x14\xEB\x46", 6);
	patch::End();
	patch::Begin("fix: garage table bounds");
	addGarage = (AddGarageFn)patch::Hook(FN_CGarages_AddOne, AddGarageHook, 8);
	patch::End();
	// the calls to 0x422FC0 (a square root) in the two functions
	patch::Begin("fix: steering round a ped or object at the car's centre");
	patch::Call(SITE_WeaveDistance_call_422D9E, WeaveDistance);
	patch::Call(SITE_WeaveDistance_call_423271, WeaveDistance);
	patch::End();
	patch::Begin("fix: ground hit of an upright triangle");
	storedGround = (StoredGroundFn)patch::Hook(FN_CCollision_IsStoredPolyStillValidVerticalLine, StoredGroundHook, 10);
	modelGround = (ModelGroundFn)patch::Hook(FN_CCollision_ProcessVerticalLine, ModelGroundHook, 7);
	patch::End();
	patch::Begin("fix: MP3 station without MP3 files");
	patch::CallAt(SITE_Mp3ListStub_call, Mp3ListStub, "\x8B\x3D\xE0\x53\x97\x00", 6);
	patch::End();
	patch::Begin("fix: bike rider without a model");
	patch::CallAt(SITE_BikeLeanRider_call, BikeLeanRiderStub, "\x8B\xBD\xA8\x01\x00\x00", 6);
	patch::CallAt(SITE_BikeBrakeRider_call, BikeBrakeRiderStub, "\x8B\x9D\xA8\x01\x00\x00", 6);
	patch::End();
	patch::Begin("fix: outfit put on before it is loaded");
	undress = (UndressFn)patch::Hook(FN_CPed_Undress, UndressHook, 6);
	dress = (PedFn)patch::Hook(FN_CPed_Dress, DressHook, 8);
	patch::End();
	patch::Begin("fix: text with a word wider than its line");
	numberLines = (NumberLinesFn)patch::Hook(FN_CFont_GetNumberLines, NumberLinesHook, 5);
	textRect = (TextRectFn)patch::Hook(FN_CFont_GetTextRect, TextRectHook, 6);
	patch::End();
	static const TextGuardSites textSites = { FN_CFont_PrintString, 7, FN_CFont_GetStringWidth, 6 };
	TextGuardHooks(textSites);
	patch::Begin("fix: full pool overrun");
	for(uintptr_t at : poolNewWrap) if(*(uint8 *)at == 0x75 && *(uint8 *)(at - 2) == 0x39 && patch::Untouched(at, 1)){
		static const uint8 jl = 0x7C;
		patch::Bytes(at, &jl, 1);
	}
	patch::End();
	patch::Begin("fix: remote car gone before its end");
	patch::CallAt(SITE_CPlayerInfo_Process_removeRemoteCar, RemoteCarGoneStub, "\x8A\x41\x53\x24\x7F\x0C\x80\x88\x41\x53", 10);
	patch::End();
	patch::Begin("fix: REMOVE_SOUND of a handle never made");
	soundAt = (SoundAtFn)patch::Call(SITE_SoundAtHook_call, SoundAtHook);
	patch::End();
	patch::Begin("fix: fleeing ped stuck getting out");
	stepOutCB = (AnimCbFn)patch::Detour(FN_CPed_PedAnimStepOutCarCB, StepOutHook, 7);
	patch::End();
	patch::Begin("fix: car door that is none");
	alignCB = (AnimCbFn)patch::Detour(FN_CPed_PedAnimAlignCB, AlignHook, 7);
	patch::End();
	patch::Begin("fix: door the car has not got");
	openDoor = (OpenDoorFn)patch::Hook(FN_CAutomobile_OpenDoor, OpenDoorHook, 6);
	patch::End();
	patch::Begin("fix: street car spawn collision test");
	patch::CallAt(SITE_SpawnTestStub_call, SpawnTestStub, "\xC6\x44\x24\x18\x00", 5);
	patch::End();
	patch::Begin("chase route height");
	chaseOrig = (ChaseFn)patch::Hook(FN_CCarCtrl_PickNextNodeToChaseCar, ChaseHook, 10);
	patch::CallAt(SITE_ChaseZStub_call, ChaseZStub, "\xC7\x84\x24\x8C\x00\x00\x00\x00\x00\x00\x00", 11);
	patch::End();
}
