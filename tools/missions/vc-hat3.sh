# HAT_3 (62) sniper: from the rooftop marker (-892.59,75.3,15.4) kill the ten Cubans (83/84) at the Haitian/Cuban stand-off
# below without being seen; the Haitians (85/86) are spared.
scn_mission_hat_3(){ VCONLY || return 0
	mission_run HAT_3 300 "COOP_STEPS=+1000:launch:62;~25000:tp:-892.59,75.3,15.4;~6000:kill:5:far:m=83,84$(for r in 1 2 3 4 5 6 7 8; do printf ";~3000:kill:5:far:m=83,84"; done)"	# nine rounds, as the guest's: the waves come as the Cubans fall, and three rounds at fixed times missed the third wave whenever the Haitians had killed nobody yet (10 fails in 13, 2026-11-16)
}
scn_mission_hat_3_guest(){	# the guest snipes from the rooftop (its kills are hit events applied as the host player); six more Cubans come once the first ones are down: nine rounds
	VCONLY || return 0
	mission_run HAT_3 300 "COOP_STEPS=+1000:launch:62;~25000:cue:1;~6000:cue:2" \
	    "COOP_STEPS=@cue:1:tp:-892.59,75.3,15.4;@cue:2:kill:5:far:m=83,84$(for r in 1 2 3 4 5 6 7 8; do printf ";~3000:kill:5:far:m=83,84"; done)"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
