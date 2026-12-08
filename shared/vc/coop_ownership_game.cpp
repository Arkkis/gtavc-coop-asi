// Vice City's part of coop_ownership.cpp: the functions of the game contract (core/shared/coop_contract.h) for it, compiled on its own
#include "coop_internal.h"

// a wait state whose anims come from a group of their own: only with its block loaded (CPed::SetWaitState blends it unasked: a sunbathe on a model
// without the block crashed in BlendAnimation). A beach model brings the block with it, so the copy of a real sunbather has it.
bool
GameWaitStateReady(int ws)
{
	int g = ws >= WAITSTATE_SUN_BATHE_PRE && ws <= WAITSTATE_SUN_BATHE_IDLE ? ASSOCGRP_SUNBATHE
		: ws == WAITSTATE_LANCESITTING ? ASSOCGRP_LANCE : -1;
	if(g < 0) return true;
	CAnimBlock *b = CAnimManager::GetAnimationBlock(CAnimManager::GetAnimAssocDefinition(g)->blockName);
	return b && b->isLoaded && CAnimManager::GetAnimAssocGroups()[g].assocList;
}
