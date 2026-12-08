# VC COL_1 "Treacherous Swine" (mission script 7, key COL_1; GENERA1 text). Cutscene COL_1, blip 476.8,30.4,11 (area 474.8-476.5 x 27.3-33 z 11.3-14.3, WAIT 2793),
# the yacht party (peds at 466,38.2,32: $2251 the target followed by the player, two guards 89), then escort/lead to 398.3,-469.8,11.9 (WAIT 7437/7692) and the end blip 327.2,429.9,10.3.
scn_mission_col_1(){ VCONLY || return 0; mission_run COL_1 200 "COOP_STEPS=+1000:launch:7;@2793:tp:475.6,30.2,11.6,0;@6348:kill:1:far:m=109;@8575:spawn:admiral;~1000:enter;~1500:tp:327.2,429.9,10.3,0"; }
scn_mission_col_1_guest(){	# the guest walks to the yacht blip, shoots Gonzalez (hit events), gets into the host-made car and is taken to the Pay 'n' Spray by tpguest (the garage serves the guest)
	VCONLY || return 0
	mission_run COL_1 260 "COOP_STEPS=+1000:launch:7;@2793:cue:1;@6348:cue:2;@8575:spawn:admiral;~3000:cue:3;~4000:tpguest:327.2,429.9,10.3,0" \
	    "COOP_STEPS=@cue:1:tp:475.6,30.2,11.6,0;@cue:2:kill:1:far:m=109;@cue:3:enter"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
