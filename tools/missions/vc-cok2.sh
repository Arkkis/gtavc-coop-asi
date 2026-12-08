# VC COK_2 (mission script 13, "BARON2" text): cutscene COK_2A, then Lance's helicopter (model 217, $2821, health 3000) flies the player (attached to it) over a war zone to Prawn Island: gunmen (models 87, 88) on roofs
# must be shot from the helicopter's door gun (the heli takes hits; "Heli Health" counter), then the player is set down on the roof (89.1,1084,39) and collects the money on it. The player is attached to the heli, so
# the script's own heli flight moves him; the test only shoots the gunmen (kill with far) and takes the pickup.
scn_mission_cok_2(){ VCONLY || return 0; mission_run COK_2 560 "COOP_STEPS=+1000:launch:13;@4393:say:waves$(_cok2_fast);@12315:kill:6:far:m=113:wait;~800:kill:6:far:m=88:wait;~800:kill:6:far:m=88:wait;@13374:kill:6:far:m=87:wait;~800:kill:6:far:m=88:wait;~2500:tp:68.7,1098.2,32.8,0"; }
# Fast path for the host's waves: each stage of the flight runs on TIMERB (no kill count ends one), so after each wave's shots the clock moves
# on 8 s (wake:8000) from the first wave's loop (4393) on, until the script reaches the roof (12315; &@12315 skips the rest). The guest's waves (guestgun) keep the real clock.
_cok2_fast(){ local o="" k; for k in $(seq 1 ${1:-30}); do o="$o;~2500&@12315:kill:6:far:m=87;~500&@12315:kill:6:far:m=88;~200&@12315:wake:8000"; done; printf %s "$o"; }
_cok2_kills(){ local o="" k; for k in $(seq 1 ${1:-10}); do o="$o;~9000:kill:6:far:m=87;~1500:kill:6:far:m=88"; done; printf %s "$o"; }
scn_mission_cok_2_guest(){	# the host shoots the waves from the heli; for the roof finale the guest stands on the roof, shoots the last gunmen (its hits are the stand-in's kills) and takes the money (EV_TAKEN: HAS_PICKUP_BEEN_COLLECTED)
	VCONLY || return 0
	mission_run COK_2 560 "COOP_STEPS=+1000:launch:13;@4393:say:waves$(_cok2_fast);@12315:cue:1;@13374:cue:2" \
	    "COOP_STEPS=@cue:1:tp:64,1095,33.5,0;~1500:kill:6:far:m=113:wait;~800:kill:6:far:m=88:wait;~800:kill:6:far:m=88:wait;@cue:2:kill:6:far:m=87:wait;~800:kill:6:far:m=88:wait;~2000:topick"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
scn_mission_cok_2_guestgun(){	# the guest rides the helicopter too (the script's ATTACH_CHAR_TO_CAR of the host is replayed for it: the other side, the same M60), shoots every wave, is set down beside the host and takes the money on the roof; the host shoots nothing
	VCONLY || return 0
	mission_run COK_2 560 "COOP_STEPS=+1000:launch:13;@12315:cue:1;@13374:cue:2" \
	    "COOP_STEPS=+40000:where$(_cok2_kills 20);@cue:1:kill:6:far:m=113:wait;~800:kill:6:far:m=88:wait;~800:kill:6:far:m=88:wait;@cue:2:kill:6:far:m=87:wait;~800:kill:6:far:m=88:wait;~2500:tp:64,1095,33.5,0;~1500:topick"
	EXPECT guest "attached to my copy of vehicle [0-9]+ on its other side"
	EXPECT guest "off the vehicle the host rode: beside the host"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
