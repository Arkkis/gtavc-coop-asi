# VC COL_4 "Sir, Yes Sir!" (mission script 10, COL4 text): the army convoy drives the tank (162, $2470, blipped) through town; at -834.4,-634.9 its
# crew gets out (11798) and the tank can be taken ($2505 then, a self-destruct timer); the objective chaser does all that. Then, scripted here: the
# tank (the player in it: $2517 = 1, the blip moved to -1053.57, 4.6 m off the spot it checks) stopped at -1058.09,-478.05 ($2614 = 1), driven into the lockup -1043.66,-476.89 ($2614 = 2), left on foot out of the garage.
scn_mission_col_4(){ VCONLY || return 0
	mission_run COL_4 360 "COOP_STEPS=+1000:launch:10;~3000:auto:kgcewxaf;\$2517>=1:auto:off;~1500:tp:-1058.09,-478.05,11.3;\$2614>=1:tp:-1043.66,-476.89,12.04;\$2614>=2:exit;~3000:tp:-1066,-478,11.3,0"
}
scn_mission_col_4_guest(){	# the guest plays it all (the chaser takes the tank, then the lockup steps by the host's cues); the host launches it and stands still
	VCONLY || return 0
	mission_run COL_4 360 "COOP_STAGELOG=2517,2614 COOP_STEPS=+1000:launch:10;~3000:cue:1;\$2517>=1:cue:2;\$2614>=1:cue:3;\$2614>=2:cue:4" \
	    "COOP_STEPS=@cue:1:auto:kgcewxaf;@cue:2:auto:off;~1500:tp:-1058.09,-478.05,11.3;@cue:3:tp:-1043.66,-476.89,12.04;@cue:4:exit;~3000:tp:-1066,-478,11.3,0"
	EXPECT host 'stage: \$2614 = 2 at wall'
}
