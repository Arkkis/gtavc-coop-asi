# TAXI_1 (72) V.I.P.: in a Kaufman cab reach the Starfish Island pick-up inside the 61 s fare timer; a rival cab (150) takes the
# V.I.P. (69): ram it under 500 health so he gets out, pull up by him, he gets in, drop him stopped at -1438.1,-833.6. The pick-up wants the horn pressed. One hit only: a wrecked cab keeps him in it.
scn_mission_taxi_1(){ VCONLY || return 0
	mission_run TAXI_1 300 "COOP_STEPS=+1000:launch:72;~6000:spawn:kaufman;~1000:enter:0;~1000:tp:-576.7,-480.1,10.8,0;~2500:horn;~11500:hitcar:600:far;~4000:toped:m=69;~8000:tp:-1438.1,-833.6,11.3,0"
}
scn_mission_taxi_1_guest(){	# the guest rides in the cab; the V.I.P. boards a cab with the guest in the back
	VCONLY || return 0
	mission_run TAXI_1 300 "COOP_STEPS=+1000:launch:72;~6000:spawn:kaufman;~1000:enter:0;~300:cue:1;~2500:tp:-576.7,-480.1,10.8,0;~2500:horn;~11500:hitcar:600:far;~4000:toped:m=69;~8000:tp:-1438.1,-833.6,11.3,0" \
	    "COOP_STEPS=@cue:1:toother:0,4;~800:enter:1"
	EXPECT guest "test: step enter: "
}
scn_mission_taxi_1_guestdrives(){	# the guest drives the cab, the host stays on foot: the fare timer's pick-up, the horn, the V.I.P. boarding and the drop all count the guest's cab (the host rams the rival cab by the test step)
	VCONLY || return 0
	mission_run TAXI_1 300 "COOP_STEPS=+1000:launch:72;~6000:spawn:kaufman;~1500:cue:1;~5000:tpguest:-576.7,-480.1,10.8,0;~2500:cue:2;~11500:hitcar:600:far;~4000:tpguest:ped:m=69:d=3;~8000:tpguest:-1438.1,-833.6,11.3,0" \
	    "COOP_STEPS=@cue:1:toother:0,4;~800:enter:0;@cue:2:horn"
	EXPECT guest "test: step enter: "
	EXPECT host "script check satisfied by the guest"
}
