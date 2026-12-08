# COK_4 (15) the yacht run: the jetty -378.5,-660 (16.5x11.5x8), cutscene, Lance ($135) and the Squalo ($64, 176);
# the yacht 324,604 (40 m) before the four Cuban speeders (@0-@3, 182, drivers 83), the talk, back to the jetty -366.6,-660.1; the speeders
# return ("take those boats out", each damaged by Lance's gun, weapon 27), then Diaz's 416,-76.1 (40 m) and the gunmen on the jetty.
scn_mission_cok_4(){ VCONLY || return 0
	mission_run COK_4 600 "COOP_STEPS=+1000:launch:15;~30000:toblip;~30000:tocar:squalo;~1000:enter:0;~2000:toblip;~30000:toblip;~20000:hitcar:3000:far:m=speeder;~3000:hitcar:3000:far:m=speeder;~3000:hitcar:3000:far:m=speeder;~3000:hitcar:3000:far:m=speeder;~5000:toblip;~20000:kill:4:far:m=83;~5000:kill:4:far:m=83"
}
scn_mission_cok_4_guest(){	# the guest rides in the Squalo to the yacht (the mission passes there: the speeders never come in a test run)
	VCONLY || return 0
	local HEALS_OK=1	# toblip warps the boat with the guest aboard: the guest's seat is left behind for a moment and the heal puts it back
	mission_run COK_4 600 "COOP_STEPS=+1000:launch:15;~30000:toblip;~30000:tocar:squalo;~1000:enter:0;~300:cue:1;~2000:toblip;~30000:toblip;~20000:toblip;~20000:kill:4:far:m=83;~5000:kill:4:far:m=83" \
	    "COOP_STEPS=@cue:1:toother:0,3;~800:enter:1"
	EXPECT guest "test: step enter: mirror vehicle .* seat 1"
}
