# PHIL_2 (26) "Boomshine Saigon": Phil ($4343, model 109) in his Patriot ($4342, -1097,334); the player in it, stopped within 7 m of
# the hospital -871.6,-469.5, Phil's lines, then stopped at the surgeon's -1183,-664.2: Phil walks in by himself, passed.
scn_mission_phil_2(){ VCONLY || return 0
	mission_run PHIL_2 300 "COOP_STEPS=+1000:launch:26;~30000:tocar:patriot;~1000:enter:0;~3000:tp:-871.6,-469.5,10.5,0;~25000:tp:-1183,-664.2,10.8,0"
}
scn_mission_phil_2_guest(){	# the guest drives Phil's Patriot (Phil boards the guest's car); the host's tpguest takes it to the hospital and the surgeon's
	VCONLY || return 0
	mission_run PHIL_2 300 "COOP_STEPS=+1000:launch:26;~30000:cue:1;~8000:tpguest:-871.6,-469.5,10.5,0;~25000:tpguest:-1183,-664.2,10.8,0" \
	    "COOP_STEPS=@cue:1:tocar:patriot;~1000:enter:0"
	EXPECT host "script check satisfied by the guest"
}
