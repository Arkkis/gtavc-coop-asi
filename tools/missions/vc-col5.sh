# COL_5 (11) the Colonel's yacht escort: the player rides the yacht while it sails its route; gunmen (12) on the
# shore and boats and Hunter helis (155) attack it; the marina stage waits for the Hunter $2689 and the gunmen's Marquis $2699 (214) wrecked. The test keeps clearing them every 5 s until the yacht gets away.
_col5_guard(){ local i s=""; for ((i = 0; i < $1; i++)); do s+=";~5000:kill:8:far:m=12;~300:hitcar:3000:far:m=hunter;~300:hitcar:3000:far:m=marquis"; done; printf '%s' "$s"; }
scn_mission_col_5(){ VCONLY || return 0
	mission_run COL_5 600 "COOP_STAGELOG=2798,2768,2792 COOP_STEPS=+1000:launch:11;~30000:say:aboard$(_col5_guard 105)"
}
scn_mission_col_5_guest(){	# the guest stands on the yacht beside the host and fights off the gunmen and helis (its hit events)
	VCONLY || return 0
	mission_run COL_5 600 "COOP_STAGELOG=2798,2768,2792 COOP_STEPS=+1000:launch:11;~30000:say:aboard;~300:cue:1$(_rep 105 '~5000:hitcar:3000:far:m=hunter;~300:hitcar:3000:far:m=marquis')" \
	    "COOP_STEPS=@cue:1:toother:0,2$(_rep 100 '~5000:kill:8:far:m=12:wait')"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
