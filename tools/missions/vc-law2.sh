# VC LAWYER2 "Back Alley Brawl" (mission script 4, key LAW_2). Cutscene LAW_2A, to the blip 491,-77.7,10.4 (WAIT 1510), cutscene LAW_2B,
# the brawl boss (model 111, $2125, health 100) at 433.7,-575.9 (WAIT 3857: kill him), his dropped pickup (WAIT 5416), cutscene LAW_2C, then
# the informant ($135, model 112) runs to a car ($26) and is driven to -53.7,-1482.9 (stopped) while three thugs (model 111) chase.
scn_mission_law_2(){ VCONLY || return 0; mission_run LAW_2 240 "COOP_STEPS=+1000:launch:4;@1510:tp:491,-77.7,10.4,0;@3857:toped:m=111;~1500:kill:1:m=111;@5416:topick;@7739:tocar;~1500:enter;@9348:tp:-53.7,-1482.9,10.4,0;~800:handbrake:4000;@11374:tp:242.6,-1265,10.4,0"; }
scn_mission_law_2_guest(){	# the guest fights the boss (its blows are hit events), takes his drop (EV_TAKEN), gets into the informant's car and is taken to both drop-offs by the host's tpguest
	VCONLY || return 0
	mission_run LAW_2 260 "COOP_STEPS=+1000:launch:4;@1510:cue:1;@3857:cue:2;@5416:say:boss_dropped;~2500:cue:3;@7739:cue:4;~4000:cue:5;@9348:tpguest:-53.7,-1482.9,10.4,0;~800:cue:6;@11374:tpguest:242.6,-1265,10.4,0" \
	    "COOP_STEPS=@cue:1:tp:491,-77.7,10.4,0;@cue:2:tp:434.7,-575.9,10.7,0;~2500:kill:1:m=111;@cue:3:topick;@cue:4:tp:429.0,-654.4,10.6,0;@cue:5:tp:429.0,-654.4,10.6,0;~500:enter;@cue:6:handbrake:4000"
	EXPECT guest "test: step kill: mirror ped .*hit events"
	EXPECT host "a script drives the guest's car"	# the hotel scene: the host's AI drives the guest's car into the fixed camera's view
	EXPECT guest "my car is driven by the host's script"
	EXPECT host "script sends the player out of car .*it gets out too"
}
