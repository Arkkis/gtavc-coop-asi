# TAXI_3 (74) Cabmageddon: in a Kaufman cab go to Mercedes' pick-up (-1094,-1292) and honk, it is a trap: six rival cabs ram, survive
# the 61 s timer ($6685), then the leader's cab (188, driver 74) shows up: ram it under 250 health, he gets out armed, kill him. The leader drives a Zebra (188) at 2000 health; the rivals are 150s with the same driver model.
scn_mission_taxi_3(){ VCONLY || return 0
	mission_run TAXI_3 300 "COOP_STEPS=+1000:launch:74;~6000:spawn:kaufman;~1000:enter:0;~1000:tp:-1094,-1292,10.5,0;~2500:horn;~67500:tp:-1005,-1243.2,10.5,0;@4425:hitcar:1850:far:m=zebra;~4000:kill:6:m=74:wait"
}
scn_mission_taxi_3_guest(){	# the host rams the leader's Zebra, the guest shoots him when he gets out
	VCONLY || return 0
	mission_run TAXI_3 300 "COOP_STEPS=+1000:launch:74;~6000:spawn:kaufman;~1000:enter:0;~1000:tp:-1094,-1292,10.5,0;~2500:horn;~67500:tp:-1005,-1243.2,10.5,0;@4425:hitcar:1850:far:m=zebra;~300:cue:1" \
	    "COOP_STEPS=@cue:1:toother:0,6;~3000:kill:6:m=74:wait"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
