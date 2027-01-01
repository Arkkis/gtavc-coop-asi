// Vice City's part of coop_anim.cpp: the functions of the game contract (core/shared/coop_contract.h) for it, compiled on its own
#include "coop_internal.h"

int
GameWeaponAnimGroup(int weapon)
{
	// (bare hands too: a street ped's punch on the move is of the unarmed group)
	return weapon >= WEAPONTYPE_UNARMED && weapon < WEAPONTYPE_TOTALWEAPONS ? CWeaponInfo::GetWeaponInfo((eWeaponType)weapon)->m_AnimToPlay
		: -1;
}
int GameAssocGroup(CAnimBlendAssociation *a){ return a->groupId; }
// the scene groups: anims of their own ids a ped plays from a wait state (CPed::SetWaitState), no weapon's (lance shares sunbathe's ids: left out)
int
GameSceneAnimGroup(int id)
{
	static const int groups[] = { ASSOCGRP_MEDIC, ASSOCGRP_SUNBATHE, ASSOCGRP_RIOT, ASSOCGRP_STRIP };
	for(int g : groups){
		const AnimAssocDefinition &d = *CAnimManager::GetAnimAssocDefinition(g);
		for(int i = 0; i < d.numAnims; i++) if(d.animDescs[i].animId == id) return g;
	}
	return -1;
}
bool
GameGroupHasAnim(int group, int id)
{
	CAnimBlendAssocGroup *g = group >= 0 && group < NUM_ANIM_ASSOC_GROUPS ? &CAnimManager::GetAnimAssocGroups()[group] : nil;
	if(!g) return false;
	CAnimBlock *b = CAnimManager::GetAnimationBlock(CAnimManager::GetAnimAssocDefinition(group)->blockName);
	// streamed with its block (as SetAttack asks for it): next packet. An unloaded group has no assocList yet: asked before it (a dancer's
	// STRIP block was never asked for)
	if(b && !b->isLoaded){
		CStreaming::RequestAnim(CAnimManager::GetAnimationBlockIndex(b->name), STREAMFLAGS_DEPENDENCY);
		return false;
	}
	if(b) AnimGuardHold(CAnimManager::GetAnimationBlockIndex(b->name));	// the caller plays it now
	return g->assocList && id >= g->firstAnimId && id < g->firstAnimId + g->numAssociations;
}
