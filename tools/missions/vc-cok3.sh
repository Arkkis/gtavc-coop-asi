# VC COK_3 (mission script 14, "BARON3" text): the Colonel's... Diaz's cutscene, then the player must take the fastest boat ($64, model 176, at -597.6,-1507.7 in the boatyard, a blip follows it; the docks hold armed guards)
# and bring it to the mansion (-378.5,-660,5.6) with three stars. Failing: the boat destroyed (COK3_7).
scn_mission_cok_3(){ VCONLY || return 0; mission_run COK_3 200 "COOP_STEPS=+1000:launch:14;~70000:tp:-600,-1500,6.5,0;~2000:enter:0;~4000:tp:-378.5,-660,6.5,0"; }
scn_mission_cok_3_guest(){	# the guest goes to the boatyard, takes the boat and sets it down at the mansion (its own warp 5 s after it got in, while the script still lowers the boat: the guest's own jump cancels the host warp in flight on both sides, coop_avatar.cpp PlaceGuestCar and coop_mirror.cpp Reconcile) (the locates and IS_PLAYER_IN_CAR count either player)
	VCONLY || return 0
	mission_run COK_3 260 "COOP_STEPS=+1000:launch:14;~70000:cue:1;~3000:cue:2;~5000:cue:3" \
	    "COOP_STEPS=@cue:1:tp:-600,-1500,6.5,0;@cue:2:enter:0;@cue:3:tp:-378.5,-660,6.5,0"
	EXPECT host "script check satisfied by the guest"
}
