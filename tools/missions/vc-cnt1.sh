# CNT_1 (34) "Spilling the Beans": Kent Paul at the Malibu 491,-77.7,10.4 (3 m: the CNT_1B cutscene), the shipping officer's spot on the
# Libertine Lines boat -686.85,-1245.43,30.14 (on foot, 0.5 m; the boat's guards, Triads 91/92), then stopped at the print works -1052.58,-282.01.
scn_mission_cnt_1(){ VCONLY || return 0
	mission_run CNT_1 360 "COOP_STEPS=+1000:launch:34;~30000:tp:491,-77.7,10.4,0;~25000:tp:-686.85,-1245.43,30.6,0;~15000:tp:-1052.58,-282.01,10.6,0"
}
scn_mission_cnt_1_guest(){	# the guest meets Kent Paul (an either-player locate); the host finds the shipping officer (the scene after that locate walks GET_PLAYER_CHAR, the host's ped, to him: a guest there left the host walking from across the map) and ends at the print works
	VCONLY || return 0
	mission_run CNT_1 360 "COOP_STEPS=+1000:launch:34;~30000:cue:1;~25000:tp:-686.85,-1245.43,30.6,0;~15000:tp:-1052.58,-282.01,10.6,0" \
	    "COOP_STEPS=@cue:1:tp:491,-77.7,10.4,0"
	EXPECT host "script check satisfied by the guest"
}
