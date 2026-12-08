# VC BANK_1 "No Escape?" (mission script 21, BJM1 text): Cam (111, $3510) in the police station cells; the key card (-129) upstairs at
# 364.99,-472.46,14.1; the player stopped on foot at the door 407.9,-486.35 (a walk-through), then at the card door 385.13,-509,8 opens the cells ($3608 = 1, four stars); on foot within 4 m of Cam he
# joins ($3598 = 1); the heat lost; Cam (a follower) and the player stopped at his house -829.62,-898.8 within 3 m.
scn_mission_bank_1(){ VCONLY || return 0
	mission_run BANK_1 300 "COOP_STAGELOG=3606,3608,3598 COOP_STEPS=+1000:launch:21;~20000:tp:364.99,-470.5,14.1,0;~1000:topick;~2500:tp:407.9,-486.35,11.3,0;~12000:tp:385.13,-509,8.6,0;\$3608>=1:toped:m=111;\$3598>=1:wanted:0;~3000:tpcrew:-829.62,-901,10.11;~1500:tpped:-829.62,-898.8,10.11:m=111"
}
scn_mission_bank_1_guest(){	# the guest takes the key card upstairs (EV_TAKEN); the host opens the cells and walks Cam home
	VCONLY || return 0
	mission_run BANK_1 300 "COOP_STAGELOG=3606,3608,3598 COOP_STEPS=+1000:launch:21;~20000:cue:1;~5000:tp:407.9,-486.35,11.3,0;~12000:tp:385.13,-509,8.6,0;\$3608>=1:toped:m=111;\$3598>=1:wanted:0;~3000:tpcrew:-829.62,-901,10.11;~1500:tpped:-829.62,-898.8,10.11:m=111" \
	    "COOP_STEPS=@cue:1:tp:364.99,-470.5,14.1,0;~3000:topick:m=keycard"
	EXPECT guest "test: step topick: "
}
