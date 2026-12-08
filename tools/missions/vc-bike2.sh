# VC BIKE_2 (mission script 54, key BIKE_2, "BIKE2" text): cutscene BIKE_3 (misnamed; ~50 s), then the CHAOS METER: 121 s to fill it (BM2_1/BM2_2): every 25 points of the player's havoc (GET_HAVOC_CAUSED_BY_PLAYER: damage caused,
# kills, wrecks) add 5 % and reset the havoc (the meter loop WAITs at 1586: the cutscene length varies, 2-50 s, so the steps start there); 100 % passes (REGISTER_MISSION_PASSED), the timer running out fails (BM2_4). The test raises the havoc counter itself (`havoc:n`); in the guest variant the guest causes real
# damage (its kills are the stand-in's, counted on the host player's havoc).
_bike2_havoc(){ local o="" k; for k in $(seq 1 ${1:-26}); do o="$o;~1800:havoc:30"; done; printf %s "$o"; }
scn_mission_bike_2(){ VCONLY || return 0; mission_run BIKE_2 260 "COOP_STEPS=+1000:launch:54;@1586:havoc:30;~500:logglobal:5275,5277,5278$(_bike2_havoc 9);~500:logglobal:5275,5277,5278$(_bike2_havoc 9);~500:logglobal:5275,5277,5278$(_bike2_havoc 9);~1000:logglobal:5275,5276,5277,5278,5279,5280,5281"; }
_bike2_gkills(){ local o="@cue:1:kill:6:far:m=34" k; for k in $(seq 2 ${1:-8}); do o="$o;~1200:kill:6:far:m=34"; done; printf %s "$o"; }
scn_mission_bike_2_guest(){	# the guest causes the havoc that fills the first part of the meter: it kills eight peds the host set round the flat (its kills are the stand-in's, counted on the host player's havoc); the first meter reading must already be above 0; the host fills the rest
	VCONLY || return 0
	mission_run BIKE_2 260 "COOP_STEPS=+1000:launch:54;@1586:spawnped:bmost:8;~1500:cue:1;~10000:logglobal:5275,5277$(_bike2_havoc 24);~1000:logglobal:5275,5276,5281" \
	    "COOP_STEPS=$(_bike2_gkills 8)"
	EXPECT host "test: global .5275 = ([5-9]|[1-9][0-9])"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
