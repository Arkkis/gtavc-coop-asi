// Vice City's part of coop_npclist.cpp, included at its end (it sees that file's statics; prototypes in its prototype block)

// no trains
static bool
GameMirrorPedRide(MirrorPed *m, const NpcPed &np, CPed *ped, const CVector &pos)
{
	return false;
}
