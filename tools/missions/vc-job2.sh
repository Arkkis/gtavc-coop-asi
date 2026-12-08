# JOB_2 (68) Road Kill: wait at the blip in a car, Mrs. Dawson (53) leaves the Vice Point jewellers and drives off in her car
# (210); ram it until it burns (no weapon damage), then be 20 m clear before it blows.
scn_mission_job_2(){ VCONLY || return 0
	mission_run JOB_2 300 "COOP_STEPS=+1000:launch:68;~20000:spawn:sentinel;~1000:enter:0;~1000:toblip;~20000:hitcar:750:far;~300:road:450,203,11"
}
scn_mission_job_2_guest(){	# the host catches up with Mrs. Dawson's Comet, the guest rams it until it burns (its hit events); both get clear
	VCONLY || return 0
	mission_run JOB_2 300 "COOP_STEPS=+1000:launch:68;~20000:spawn:sentinel;~1000:enter:0;~1000:toblip;~20000:toped:m=53;~300:cue:1;~2500:road:450,203,11" \
	    "COOP_STEPS=@cue:1:toother:0,6;~1000:hitcar:750:m=comet;~300:road:440,190,11"
	EXPECT guest "test: step hitcar: mirror vehicle .*hit event to the host"
}
