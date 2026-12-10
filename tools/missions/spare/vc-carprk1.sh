# (The model is written "Stallion": MAPC maps the lower-case III name to the admiral.) The player must be in a Stallion (model 169; any other car fails after the intro with T4X4_F), the intro is a 9.5 s fixed-camera fly-over ($357 1..4, player control back at 4); 31 cones (model -193, dynamic objects) stand
# between the checkpoints: one knocked ($7891) fails the run (CONE_1).
# VC CARPRK1 (mission script 91, "Car park" time trial, CARPAR1): a car park on the roof at (106..148,-1250..-1146, z 31..36): needs the player in a car (STORE_CAR_PLAYER_IS_IN, doors locked), a ride in
# the elevated park, 5 corona checkpoints (LOCATE_PLAYER_IN_CAR_3D 2.5x2.5x3.5) at (108.8,-1228.8,33.7) (112.6,-1232.9,33.7) (140.3,-1209.5,31.5) (108.8,-1147.5,31.5) (131.5,-1182.9,31.5), each worth 12 s
# on an on-screen timer ($1615 = 12000), `$1607` counts them; 5 = REGISTER_ODDJOB_MISSION_PASSED (no "mission passed" line: _oddjob_run). The test tps the car point to point as `$1607` climbs.
_carprk1_pts(){ local o="" k=1 p; for p in 112.6,-1232.9,34.7 140.3,-1209.5,32.5 108.8,-1147.5,32.5 131.5,-1182.9,32.5; do o="$o;\$1607>=$k:$1:$p"; k=$((k+1)); done; printf %s "$o"; }
scn_mission_carprk1(){ VCONLY || return 0; _oddjob_run CARPRK1 120 'stage: \$1607 = 5 at wall' "COOP_STAGELOG=313,357,1607 COOP_STEPS=+1000:tp:106,-1240,-100;~800:spawn:Stallion:106,-1236,0;~2000:enter;~500:launch:91;\$357>=4:tp:108.8,-1228.8,34.7$(_carprk1_pts tp)"; }
scn_mission_carprk1_guest(){	# the guest drives it, the host stays on foot beside the entry
	VCONLY || return 0
	local HEALS_OK=1	# the car is warped between checkpoints (the host's avatar of the guest is left behind for a moment)
	_oddjob_run CARPRK1 120 'stage: \$1607 = 5 at wall' "COOP_STAGELOG=313,357,1607 COOP_STEPS=+1000:tp:106,-1240,-100;~800:spawn:Stallion:106,-1236,0;~500:cue:1;~3000:launch:91;\$357>=4:tpguest:108.8,-1228.8,34.7$(_carprk1_pts tpguest)" "COOP_STEPS=@cue:1:tp:104,-1238,-100;~500:enter"
}
