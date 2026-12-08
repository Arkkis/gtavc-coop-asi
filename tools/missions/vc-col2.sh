# (the target is a courier: killed (in his car or on foot) before he reaches 264.7,1307.4 and is deleted: COL2_F4 fails it, his dropped chips are picked up, the blip is -245,-1360.8,7.1) VC COL_2 "Mall Shootout" (mission script 8, key COL_2; GENERA2 text). Cutscene COL_2, the target (model 110, @0) at 6.1,-937,15.1 in the mall with gunmen (model 109)
# who all hunt the player (WAIT 1954); killing the target passes it, otherwise he flees to a car (191) at 41.7,-897.1 and drives to 267.4,1287.9.
scn_mission_col_2(){ VCONLY || return 0; mission_run COL_2 330 "COOP_STEPS=+1000:launch:8;@1954:tp:3.35,-938.98,-100,0;~12000:kill:12:far:m=109;~10000:kill:12:far:m=109;~10000:kill:12:far:m=109;~2000:tp:60,-880,-100,0;\$2280>=8:tp:262,1300,-100,0;~2000:carto:266,1285,-100:m=191;~1500:kill:1:far:m=110:wait;~15000:logglobal:2278,2280,2273;~3000:topick;~6000:tp:-245,-1360.8,7.1,0"; }
scn_mission_col_2_guest(){	# the guest clears the mall, leaves it (the getaway starts), kills the courier in his car (run 2026-11-17 on the Mac pair: its hit events kill him now), takes the chips he drops and carries them to the last blip; the host only moves the getaway car
	VCONLY || return 0
	mission_run COL_2 360 "COOP_STEPS=+1000:launch:8;@1954:cue:1;~12000:cue:2;~10000:cue:2;~10000:cue:2;~2000:cue:3;~100:tp:60,-880,-100,0;\$2280>=8:cue:4;~2000:carto:266,1285,-100:m=191;~1500:cue:5;~16000:cue:6;~8000:cue:7" \
	    "COOP_STEPS=@cue:1:tp:3.35,-938.98,-100,0;@cue:2:kill:12:far:m=109;@cue:3:tp:60,-880,-100,0;@cue:4:tp:266,1293,-100,0;@cue:5:kill:1:far:m=110;~3000:kill:1:far:m=110;@cue:6:topick;@cue:7:tp:-245,-1360.8,7.1,0"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
