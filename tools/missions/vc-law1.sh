# VC LAWYER1 "The Party" (mission script 3, key LAW_1; offsets from tools/scmdec.py + tools/vc.json). Cutscene LAW_1A, the player walks
# to the blip 95.4,-1135.5,9.4 (WAIT 2246), a scripted Ken scene, then to the party at -237,-1360.1,7.1 (WAIT 3598), cutscene LAW_1B, and a
# follower ped (model 111, $2099, SET_PLAYER_AS_LEADER) who must be taken to 101.8,-1479.1,10.4 (WAIT 10347, player stopped there too).
scn_mission_law_1(){ VCONLY || return 0; mission_run LAW_1 200 "COOP_STEPS=+1000:launch:3;@2246:tp:95.4,-1135.5,9.4,0;@3598:tp:-237,-1360.1,7.1,0;@10347:tpcrew:101.8,-1479.1,10.4,0"; }
scn_mission_law_1_guest(){	# the guest walks to every marker (either player counts) and takes the follower (SET_PLAYER_AS_LEADER goes to the nearer player: the guest stands on the ped's spot) to the end
	VCONLY || return 0
	mission_run LAW_1 260 "COOP_STEPS=+1000:launch:3;@2246:cue:1;@3598:cue:2;@4376:cue:3;@10347:cue:4;~1500:tpped:101.8,-1479.1,10.4:m=111" \
	    "COOP_STEPS=@cue:1:tp:95.4,-1135.5,9.4,0;@cue:2:tp:-237,-1360.1,7.1,0;@cue:3:tp:-244.5,-1362.1,7.1,0;@cue:4:tp:101.8,-1479.1,10.4,0"
}
