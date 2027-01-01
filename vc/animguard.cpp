// animguard.cpp -- Vice City 1.0: an animation block that goes while somebody still plays from it. Own code.
//
// Most animations past the normal ones (STRIP, sunbathing, CPR, the weapons', the bikes') come in streamed blocks, and the exe counts only
// the models that need a block, never the peds playing from it. CStreaming::RemoveModel throws a block out without asking: an animation that
// runs on then reads freed key frames (crash at 0x40286E with a guest's copy dancing). Three parts:
//  - the hold: while linked, a block a ped plays from carries one reference of ours, so the memory-freeing code (which asks for the count)
//    passes it by. Looked at anew each frame, so a deleted ped or a swapped model needs no balancing.
//  - the net: as a block really goes, whoever asked, every animation playing from it is ended first. It never refuses: the memory is wanted.
//  - the start: an animation asked for from a block that is not loaded (a stripper's next dance after that) loads it there and then; the
//    exe takes it from the nil list (crash at 0x4056A3).
#include "engine.h"
#include "coop.h"
#include "coop_game.h"
#include "../core/src/patch.h"

typedef void (__cdecl *BlockFn)(int);
static BlockFn unloadOrig, unloadOrig2;
static void (__cdecl *unloadLastOrig)(void);
int32 AnimStreamBase(void);	// for own.cpp: the first block's streaming id
static const bool audit = TestEnv("COOP_AUDIT");
static bool held[256];	// a reference of ours on that block

// the tables where the exe's own code has them: Open Limit Adjuster can move them
static CAnimBlock *Block(int i) { return *(CAnimBlock **)SITE_RemoveAnimBlock_blocks_operand + i; }
static CAnimBlendHierarchy *Anims(void) { return *(CAnimBlendHierarchy **)SITE_RemoveAnimBlock_anims_operand; }
static int NumBlocks(void) { return *(int *)ADDR_CAnimManager_ms_numAnimBlocks; }
static int16 &Refs(CAnimBlock *b) { return *(int16 *)((char *)b + 0x16); }
int32 AnimStreamBase(void) { return *(int32 *)SITE_RemoveAnimBlockRef_firstId_operand; }

static bool
Plays(CAnimBlendAssociation *a, CAnimBlock *b)
{
	int i = a->hierarchy - Anims();
	return a->hierarchy && i >= b->firstIndex && i < b->firstIndex + b->numAnims;
}

// the clump of a ped or object that can hold animations, else nil
static RpClump *
AnimClump(CEntity *e)
{
	RwObject *o = e ? (RwObject *)e->m_rwObject : nil;
	if(!o || *(uint8 *)o != 2) return nil;	// rpCLUMP
	return *(void **)((char *)o + *(int *)ADDR_ClumpOffset) ? (RpClump *)o : nil;
}

// What the game runs when an animation ends (an attack over, a seat taken), for the ones the net ended: not inside the unload but on a
// later frame, as such a callback can start the next animation of the same block.
struct Ended {
	CAnimBlendAssociation a;	// a copy: the callbacks read it
	int32 ped;
};
static_assert(sizeof(CAnimBlendAssociation) == 0x3C, "the callback's argument is the last word");
static Ended ended[32];
static int numEnded;

static void
EndAnim(CPed *ped, CAnimBlendAssociation *a)
{
	if(ped && ped->m_pVehicleAnim == a) ped->m_pVehicleAnim = nil;
	if(ped && a->callbackType != CAnimBlendAssociation::CB_NONE && a->callback && numEnded < ARRAY_SIZE(ended)){
		Ended &e = ended[numEnded++];
		memcpy(&e.a, a, sizeof(e.a));
		e.ped = CPools::GetPedRef(ped);
	}
	(*(void (__thiscall ***)(CAnimBlendAssociation *, int))a)[0](a, 1);	// its destructor: off the clump, freed
}

// a ped with no whole-body animation left stands, sits or lies
static void
Rest(CPed *ped, RpClump *clump)
{
	for(CAnimBlendAssociation *a = RpAnimBlendClumpGetFirstAssociation(clump); a; a = RpAnimBlendGetNextAssociation(a))
		if(!(a->flags & ASSOC_PARTIAL)) return;
	AnimationId id = ped->DyingOrDead() ? ANIM_STD_KO_FRONT : ped->bInVehicle ? ANIM_STD_CAR_SIT : ANIM_STD_IDLE;
	CAnimBlendAssociation *a = CAnimManager::AddAnimation(clump, ASSOCGRP_STD, id);
	if(!a) return;
	a->blendAmount = 1.0f;
	if(id == ANIM_STD_KO_FRONT) a->SetCurrentTime(a->hierarchy->totalLength);
	if(id == ANIM_STD_CAR_SIT) ped->m_pVehicleAnim = a;
}

static int
EndAnimsOf(CEntity *e, CPed *ped, CAnimBlock *b, int logged)
{
	RpClump *clump = AnimClump(e);
	if(!clump) return 0;
	int n = 0;
	for(CAnimBlendAssociation *a = RpAnimBlendClumpGetFirstAssociation(clump), *next; a; a = next){
		next = RpAnimBlendGetNextAssociation(a);
		if(!Plays(a, b)) continue;
		if(logged + n < 8){	// a full dance floor plays thirty
			printf("[COOP] anim block %.20s goes while %s %d (model %d) plays %.24s: ended\n", b->name,
				!ped ? "object" : ped->IsPlayer() ? "player" : "ped", ped ? CPools::GetPedRef(ped) : CPools::GetObjectRef((CObject *)e),
				e->GetModelIndex(), a->hierarchy->name);
		}
		EndAnim(ped, a);
		n++;
	}
	if(n && ped) Rest(ped, clump);
	return n;
}

static void
BlockGoes(int block)
{
	if(block < 0 || block >= ARRAY_SIZE(held)) return;
	held[block] = false;	// the unload sets the count to zero
	CAnimBlock *b = Block(block);
	if(!b->isLoaded) return;
	int n = 0;
	for(int i = CPools::GetPedPool() ? CPools::GetPedPool()->GetSize() - 1 : -1; i >= 0; i--)
		if(CPed *p = CPools::GetPedPool()->GetSlot(i)){
			// its walk and stand are of this block: the normal ones, a walk begun later would come from nothing
			if(*(CAnimBlock **)&CAnimManager::GetAnimAssocGroups()[p->m_animGroup] == b) p->m_animGroup = ASSOCGRP_STD;
			n += EndAnimsOf(p, p, b, n);
		}
	for(int i = CPools::GetObjectPool() ? CPools::GetObjectPool()->GetSize() - 1 : -1; i >= 0; i--)
		if(CObject *o = CPools::GetObjectPool()->GetSlot(i)) n += EndAnimsOf(o, nil, b, n);
	if(n > 8) printf("[COOP] anim block %.20s: %d animations ended in all\n", b->name, n);
}
static void __cdecl
UnloadHook(int block)
{
	BlockGoes(block);
	unloadOrig(block);
}
static void __cdecl
UnloadHook2(int block)
{
	BlockGoes(block);
	unloadOrig2(block);
}
// the cutscene's own block, the last one: its objects are gone by now, anything else playing from it is not
static void __cdecl
UnloadLastHook(void)
{
	BlockGoes(NumBlocks() - 1);
	unloadLastOrig();
}

void
AnimGuardHold(int block)
{
	if(block < 0 || block >= ARRAY_SIZE(held) || held[block] || !Block(block)->isLoaded) return;
	Refs(Block(block))++;
	held[block] = true;
	if(audit) printf("[COOP] audit: anim block %.20s held, %d references\n", Block(block)->name, Refs(Block(block)));
}

static void
RunEnded(void)
{
	int n = numEnded;
	for(int i = 0; i < n; i++){	// one can end another and add to the list: that one next frame
		Ended e;
		memcpy(&e, &ended[i], sizeof(e));
		CPed *p = CPools::GetPed(e.ped);
		if(!p || !p->m_rwObject) continue;
		e.a.callback(&e.a, *(void **)((char *)&e.a + 0x38));
	}
	if(n) printf("[COOP] anim block gone: what follows %d of the ended animations has run\n", n);
	memmove(&ended[0], &ended[n], (numEnded - n) * sizeof(ended[0]));
	numEnded -= n;
}

// every frame: a reference of ours on each block a ped plays from, none on the others
void
AnimGuardFrame(bool linked)
{
	RunEnded();
	bool used[ARRAY_SIZE(held)];
	memset(used, 0, sizeof(used));
	int num = NumBlocks() < ARRAY_SIZE(held) ? NumBlocks() : ARRAY_SIZE(held);
	for(int i = linked ? CPools::GetPedPool()->GetSize() - 1 : -1; i >= 0; i--){
		RpClump *clump = AnimClump(CPools::GetPedPool()->GetSlot(i));
		if(!clump) continue;
		for(CAnimBlendAssociation *a = RpAnimBlendClumpGetFirstAssociation(clump); a; a = RpAnimBlendGetNextAssociation(a)){
			if(a->groupId == ASSOCGRP_STD) continue;	// never unloaded
			for(int k = 0; k < num; k++)
				if(Plays(a, Block(k))){
					used[k] = true;
					break;
				}
		}
	}
	for(int k = 0; k < num; k++){
		if(held[k] && Refs(Block(k)) <= 0) held[k] = false;	// a new game starts the counts again
		if(used[k]) AnimGuardHold(k);
		else if(held[k]){
			Refs(Block(k))--;
			held[k] = false;
			if(audit) printf("[COOP] audit: anim block %.20s let go, %d references\n", Block(k)->name, Refs(Block(k)));
		}
	}
}

static CAnimBlendAssociation *(__cdecl *addOrig)(RpClump *, int, int);
static CAnimBlendAssociation *(__cdecl *blendOrig)(RpClump *, int, int, float);
// the group's list is there: as ever. Else its block is loaded now; false if that failed, and the ped only stands
static bool
GroupReady(int group, int id)
{
	if(CAnimManager::GetAnimAssocGroups()[group].assocList) return true;
	const char *name = CAnimManager::GetAnimAssocDefinition(group)->blockName;
	CStreaming::RequestAnim(CAnimManager::GetAnimationBlockIndex(name), STREAMFLAGS_DEPENDENCY | STREAMFLAGS_PRIORITY);
	CStreaming::LoadAllRequestedModels(true);
	bool ok = CAnimManager::GetAnimAssocGroups()[group].assocList != nil;
	printf("[COOP] anim %d of group %d asked for without its block %.20s: %s\n", id, group, name, ok ? "loaded" : "NOT loaded, standing");
	return ok;
}
static CAnimBlendAssociation *__cdecl
AddHook(RpClump *clump, int group, int id)
{
	return GroupReady(group, id) ? addOrig(clump, group, id) : addOrig(clump, ASSOCGRP_STD, ANIM_STD_IDLE);
}
static CAnimBlendAssociation *__cdecl
BlendHook(RpClump *clump, int group, int id, float delta)
{
	return GroupReady(group, id) ? blendOrig(clump, group, id, delta) : blendOrig(clump, ASSOCGRP_STD, ANIM_STD_IDLE, delta);
}

void
AnimGuardHooks(void)
{
	// the two calls to CAnimManager::RemoveAnimBlock in CStreaming::RemoveModel, and the one to RemoveLastAnimFile as a cutscene's data goes
	patch::Begin("fix: animation block unloaded while it plays");
	unloadOrig = (BlockFn)patch::Call(SITE_RemoveAnimBlock_call_40D76F, UnloadHook);
	unloadOrig2 = (BlockFn)patch::Call(SITE_RemoveAnimBlock_call_40D87F, UnloadHook2);
	unloadLastOrig = (void (__cdecl *)(void))patch::Call(SITE_RemoveLastAnimFile_call, UnloadLastHook);
	patch::End();
	patch::Begin("fix: animation started without its block");
	*(void **)&addOrig = patch::Hook(FN_CAnimManager_AddAnimation, (void *)AddHook, 8);
	*(void **)&blendOrig = patch::Hook(FN_CAnimManager_BlendAnimation, (void *)BlendHook, 7);
	patch::End();
}
