// missing.cpp -- what the shared co-op files call and this tree has not built yet: engine functions the co-op code needs that
// the original exe has none of and exe functions whose address is not in the tables yet. Each says so once in the log
// and does nothing. A line leaves this file when the real thing exists; an empty file is the goal.
#include "engine.h"
#include "../core/src/game.h"
#include "coop_missing.inc"
// engine additions the shared files call; none is in the exe
CRunningScript::CRunningScript(void) { NOTBUILT("CRunningScript::CRunningScript (a test hook's fake script)"); }
void ScriptCancelOverrideRestart(void) { NOTBUILT("ScriptCancelOverrideRestart"); }
void ScriptEnablePlayerControlCamera(void) { NOTBUILT("ScriptEnablePlayerControlCamera"); }
void ScriptEnterCarAsDriver(CPed *, CVehicle *) { NOTBUILT("ScriptEnterCarAsDriver"); }
void ScriptEnterCarAsPassenger(CPed *, CVehicle *) { NOTBUILT("ScriptEnterCarAsPassenger"); }
void ScriptOverrideNextRestart(CVector, float) { NOTBUILT("ScriptOverrideNextRestart"); }
void ScriptPlayerFacesChar(CPed *, CPed *) { NOTBUILT("ScriptPlayerFacesChar"); }
void ScriptPlayerLooksAtChar(CPed *, CPed *) { NOTBUILT("ScriptPlayerLooksAtChar"); }
void ScriptPlayerStopsLooking(CPed *) { NOTBUILT("ScriptPlayerStopsLooking"); }
void ScriptRestartCriticalMission(CVector, float) { NOTBUILT("ScriptRestartCriticalMission"); }
void ScriptWarpPlayerFromCarToCoord(int, CVector) { NOTBUILT("ScriptWarpPlayerFromCarToCoord"); }
// Vice City: co-op additions the original has no copy of
void CCutsceneMgr::CoopEnsureAnim(const char *) { NOTBUILT("CCutsceneMgr::CoopEnsureAnim"); }
