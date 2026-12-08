// Vice City's part of coop_npclist.cpp: the functions of the game contract (core/shared/coop_contract.h) for it, compiled on its own
#include "coop_internal.h"

// no trains
bool
GameMirrorPedRide(MirrorPed *m, const NpcPed &np, CPed *ped, const CVector &pos)
{
	return false;
}
