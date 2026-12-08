# JOB_5 (71) "Loose Ends": the deal on the Cherry Popper roof (-896..-879, -552..-505); the merchandise pickup ($6499) at -891.4,-516.9,29.2,
# then the airport helipad -1368.4,-1256,17.2 (5x5x4, stopped): passed. The guards (109/110) and the Cubans (87/88) are not required kills.
scn_mission_job_5(){ VCONLY || return 0
	mission_run JOB_5 300 "COOP_STEPS=+1000:launch:71;~30000:tp:-886,-530,28.4;~3000:kill:5:far:m=109,110,87,88;~3000:tp:-891.4,-516.9,29.2;~3000:tp:-1368.4,-1256,17.4"
}
scn_mission_job_5_guest(){	# the guest clears the roof and takes the merchandise; the host flies to the helipad
	VCONLY || return 0
	mission_run JOB_5 300 "COOP_STEPS=+1000:launch:71;~30000:cue:1;~4000:cue:2;~4000:cue:3;~5000:tp:-1368.4,-1256,17.4" \
	    "COOP_STEPS=@cue:1:tp:-886,-530,28.4;@cue:2:kill:5:far:m=109,110,87,88;@cue:3:tp:-891.4,-516.9,29.2"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
