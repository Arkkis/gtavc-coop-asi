# BIKE_3 (55) "Hog Tied": Mitch's Angel (166, $5282) behind Ammu-Nation at -700.08,1300.14 among the gang (87/88): ridden back and stopped
# at the bar -596.63,658.2,10.06 (4 m). The gang there is shot first: its bikers jacked the host off the Angel.
scn_mission_bike_3(){ VCONLY || return 0
	mission_run BIKE_3 300 "COOP_STEPS=+1000:launch:55;~35000:tocar:angel;~500:kill:8:m=87,88;~1500:enter:0;~5000:tp:-596.63,658.2,10.5"
}
scn_mission_bike_3_guest(){	# the guest shoots the gang round Mitch's Angel; the host rides it back
	VCONLY || return 0
	mission_run BIKE_3 300 "COOP_STEPS=+1000:launch:55;~35000:cue:1;~7000:tocar:angel;~1500:enter:0;~5000:tp:-596.63,658.2,10.5" \
	    "COOP_STEPS=@cue:1:tp:-694,1300.14,11,0;~1500:kill:8:m=87,88;~2500:kill:8:m=87,88"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
