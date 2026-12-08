// base.h -- hand-written half of the ASI tree's engine declarations (engine.h, written by tools/asi-headers.py, is the other):
// basic types, the macros the shared co-op files use, the call helper, the maths classes and the pool template. A class
// defined here is left out of engine.h. Own code.
#pragma once
#include <stdint.h>
#include <stddef.h>
#include "../addr.h"
#include <string.h>
#include <math.h>
#include <unordered_map>

#define A3(v10, v11, steam) (v10)	// honey: 1.0 only; a per-build pick when 1.1 and Steam become targets
// An address of the exe as a callable: a function pointer, or a member function pointer (which gives the method's own ABI,
// hidden return pointer included).
// A function our Hook took at its callers is reached through the hook here too, as an entry detour would have it (patch::Redirect).
namespace patch { uintptr_t Redirect(uintptr_t fn); }
// A class with two bases (AsiVptr and CPlaceable) has 8-byte member pointers in the MSVC ABI: the function, then a `this` adjustment, 0 here
// (the exe's method takes the object as its own class has it). 16 bytes is a class not defined yet.
template<class F> inline F
AsiFn(uintptr_t a)
{
	static_assert(sizeof(F) == sizeof(a) || sizeof(F) == 8, "member pointer of an incomplete class");
	a = patch::Redirect(a);
	F f;
	memset(&f, 0, sizeof(f));
	memcpy(&f, &a, sizeof(a));
	return f;
}
// a field this repo added to an engine class: the original object has no room for it, so it is kept beside it, by the object's address
template<class T, int N> inline T &AsiSide(const void *o) { static std::unordered_map<const void *, T> m; return m[o]; }

#include "engine_base.h"
// Constants below: provenance. World size and sector counts, MAP_Z_LOW_LIMIT: plugin-sdk plugin_vc/game_vc/CWorld.h.
#define NUMSECTORS_X 80
#define NUMSECTORS_Y 80
#define SECTOR_SIZE_X 50.0f
#define SECTOR_SIZE_Y 50.0f
#define WORLD_MIN_X (-2400.0f)
#define WORLD_MIN_Y (-2000.0f)
#define WORLD_MAX_X (WORLD_MIN_X + NUMSECTORS_X * SECTOR_SIZE_X)
#define WORLD_MAX_Y (WORLD_MIN_Y + NUMSECTORS_Y * SECTOR_SIZE_Y)
#define MAP_Z_LOW_LIMIT -100.0f
#define METERS_PER_SECOND_TO_GAME_SPEED 0.02f
#define GAME_SPEED_TO_CARAI_SPEED 60.0f
// CD sector size (2048 bytes, the streaming unit of CdStream). SLOT_COUNT: save slots, the exe loops 0..7 in C_PcSave::PopulateSlotInfo
// (0x61D4A0: `cmp eax, 8`).
// NUM_RESTART_POINTS: CRestart's hospital/police arrays hold 8 (plugin-sdk CRestart.h). NUMAUDIOCOLLISIONS: the same two queues of 10 as
// III (cAudioCollisionManager, the layout of engine.tsv's +0x190; used only by a log loop).
// GAME_SPEED_TO_CARAI_SPEED: SET_CAR_FORWARD_SPEED (handler 0x630AAF) multiplies by [0x6DBFB0] = 1/60.
#define CDSTREAM_SECTOR_SIZE 2048
#define SLOT_COUNT 8
#define NUM_RESTART_POINTS 8
#define NUMAUDIOCOLLISIONS 10
// The script-sphere cylinder, as the exe draws it: CTheScripts::DrawScriptSpheres (0x458E50) calls the marker-set function 0x570270 with
// the colour bytes at 0x689CA8 (252, 138, 242), alpha 0xE4 = 228,
// period 0x800 and fraction [0x689CB0] = 0.1f.
#define SPHERE_MARKER_R 252
#define SPHERE_MARKER_G 138
#define SPHERE_MARKER_B 242
#define SPHERE_MARKER_A 228
#define SPHERE_MARKER_PULSE_PERIOD 2048
#define SPHERE_MARKER_PULSE_FRACTION 0.1f
#define SCREEN_WIDTH (static_cast<float>(RsGlobal.width))
#define SCREEN_HEIGHT (static_cast<float>(RsGlobal.height))
// the HUD's own scale: 1, 1 in the plain exe; beside the widescreen fix its 4:3 proportions and HudWidthScale/HudHeightScale (ui.cpp)
float AsiHudScaleX(void);
float AsiHudScaleY(void);
#define SCREEN_SCALE_X(a) ((a) * SCREEN_WIDTH / 640.0f * AsiHudScaleX())
#define SCREEN_SCALE_Y(a) ((a) * SCREEN_HEIGHT / 448.0f * AsiHudScaleY())

// The game's object pools: a slot's flag byte is its id in the low 7 bits and "free" in the top one; a handle is slot << 8 | flags.
// A slot's size: the largest class a pool holds names it, except where the exe sized the pool otherwise. VC 1.0's dummy pool
// holds CDummy (stride 0x68, ManagePopulation's loop at 0x53DB04), not co-op's CDummyPed (0x70): every slot past 0 was read 8 bytes
// further per slot, and the quiet run's ManageObjects made garbage "dummies" real (crash after the intro skip).
template<class T, class U> struct AsiPoolEntry { typedef U type; };
template<> struct AsiPoolEntry<struct CDummy, struct CDummyPed> { typedef CDummy type; };
template<class T, class U_ = T> struct CPool {
	typedef typename AsiPoolEntry<T, U_>::type U;
	U *m_entries; uint8 *m_flags; int32 m_size; int32 m_allocPtr;
	int GetSize() const { return m_size; }
	bool GetIsFree(int i) const { return (m_flags[i] & 0x80) != 0; }
	T *GetSlot(int i) { return GetIsFree(i) ? nil : (T *)&m_entries[i]; }
	T *GetAt(int handle) { int i = handle >> 8; return i >= 0 && i < m_size && m_flags[i] == (handle & 0xFF) ? (T *)&m_entries[i] : nil; }
	int GetJustIndex_NoFreeAssert(T *e) { return (int)((U *)e - m_entries); }
	int GetJustIndex(T *e) { return GetJustIndex_NoFreeAssert(e); }
	int GetIndex(T *e) { int i = GetJustIndex_NoFreeAssert(e); return i << 8 | m_flags[i]; }
	int GetNoOfUsedSpaces() const { int n = 0; for(int i = 0; i < m_size; i++) n += !GetIsFree(i); return n; }
	int GetNoOfFreeSpaces() const { return m_size - GetNoOfUsedSpaces(); }
};
struct CObject;
struct CCutsceneObject;
struct CPed;
struct CPlayerPed;
struct CVehicle;
struct CAutomobile;
struct cAudioScriptObject;
struct CBuilding;
struct CDummy;
struct CDummyPed;
struct CEntryInfoNode;
struct CPtrNode;
struct CTreadable;
// each pool's entry type and its biggest class, as the exe sizes its slots
typedef CPool<CObject, CCutsceneObject> CObjectPool;
typedef CPool<CPed, CPlayerPed> CPedPool;
typedef CPool<CVehicle, CAutomobile> CVehiclePool;
typedef CPool<cAudioScriptObject> CAudioScriptObjectPool;
typedef CPool<CBuilding> CBuildingPool;
typedef CPool<CDummy, CDummyPed> CDummyPool;
typedef CPool<CEntryInfoNode> CEntryInfoNodePool;
typedef CPool<CPtrNode> CCPtrNodePool;
typedef CPool<CTreadable> CTreadablePool;

// NUMBIGMESSAGES: CMessages::BIGMessages (0x861010) ends at 0x861430, 6 entries of 0xB0 (the next global starts there, CGame save block at
// 0x4CED50). MAX_PARTICLEOBJECTS: the exe's particle-object pool,
// initialised at 0x4E49E0 (array at 0x705584, 70 entries of 0x84 bytes). Default ped/car counts: the exe's initial
// CPopulation::MaxNumberOfPedsInUse (0x694DC8) = 25 and CCarCtrl::MaxNumberOfCarsInUse (0x686FCC) = 12.
// rpCLUMP: RenderWare's object type for a clump (plugin-sdk rw/rpworld.h). METERS_PER_SECOND_TO_GAME_SPEED: one game speed unit is a
// distance per timestep of 20 ms (1/50 s).
#define NUMBIGMESSAGES 6
#define MAX_PARTICLEOBJECTS (70)
#define DEFAULT_MAX_NUMBER_OF_PEDS (25.0f)
#define DEFAULT_MAX_NUMBER_OF_CARS (12.0f)
#define rpCLUMP 2

// What the original game does not have and the shared files name. The values say what the original does.
// Island loading: the original keeps one island's collision in memory (LOW). Keeping every island's (MEDIUM) is not built yet.
// Entities live in the exe's pools: `new` is the exe's own allocator for the class (in VC 1.0 each is `mov ecx, pool; call CPool::New; ret`:
// CPed 0x50DA60, CVehicle 0x5BAB20, CObject 0x4E4070), and `delete` is the object's own deleting destructor, which runs the exe's
// destructor and gives the pool slot back. The destructor these headers declare is empty, so nothing runs twice. VC 1.0's entity
// vtable is Add, Remove, then the deleting destructor (entry 2; III's is entry 0): entry 0 was Add, called with a stray argument,
// and the guest's join crashed deleting its own cars.
#define ASI_POOLED(newAt) \
	static void *operator new(size_t n) { return AsiFn<void *(__cdecl *)(size_t)>(newAt)(n); } \
	static void operator delete(void *p) { ((*(void (__thiscall ***)(void *, int))p)[2])(p, 1); }
// the vtable pointer of a class whose base has none (asi-headers.py: MSVC puts it first, CEntity: vtable at 0, CPlaceable at 4)
struct AsiVptr { void **vtbl; };
#define ASI_MEMBERS_CPed ASI_POOLED(A3(0x50DA60, 0, 0))
#define ASI_MEMBERS_CVehicle ASI_POOLED(A3(0x5BAB20, 0, 0))
#define ASI_MEMBERS_CObject ASI_POOLED(A3(0x4E4070, 0, 0))
#define ASI_MEMBERS_CCamera static inline bool bFreeCam = false;	// co-op's FREE_CAM: the original has no free camera
// co-op's GTA_PS2_STUFF controller cheats (missing.cpp): the PC original reads keyboard cheats only
#define ASI_MEMBERS_CPad void AddToCheatString(char c);
#define ASI_MEMBERS_CMenuManager enum { ISLAND_LOADING_LOW, ISLAND_LOADING_MEDIUM, ISLAND_LOADING_HIGH }; \
	static inline int8 m_PrefsIslandLoading = ISLAND_LOADING_LOW;
#define ISLAND_LOADING_IS(p) if(CMenuManager::m_PrefsIslandLoading == CMenuManager::ISLAND_LOADING_##p)
#define ISLAND_LOADING_ISNT(p) if(CMenuManager::m_PrefsIslandLoading != CMenuManager::ISLAND_LOADING_##p)
// the law model checks hooks.cpp hands CCoop::LawRequired (own.cpp: calls into the exe)
#define ASI_MEMBERS_CWanted bool AreSwatRequired(void); bool AreFbiRequired(void); bool AreArmyRequired(void); \
	bool AreMiamiViceRequired(void);
// the exe's pool: the audio manager frees a played one-shot object there (one from the DLL's heap corrupted it, sounds)
#define ASI_MEMBERS_cAudioScriptObject static void *operator new(size_t) { return ((void *(__cdecl *)(void))0x5F9470)(); } \
	static void operator delete(void *p) { ((void (__cdecl *)(void *))FN_cAudioScriptObject_operator_delete)(p); }
