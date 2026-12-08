# JOB_3 (69) the hit list (9 min): Mike Griffin (61) on the billboard, Dick Tanner (91) in his
# DBP car, Marcus Hammond and Franco Carter (27) by the Vice Point jewellers, Nick Kong (82) on his boat, Charlie Dilson (109) on
# his bike. The test stands off each one (out of spotting range) and kills it.
_job3_hit(){ echo ";~3000:road:$1;~5000:kill:$2:far:m=$3"; }
scn_mission_job_3(){ VCONLY || return 0
	mission_run JOB_3 480 "COOP_STEPS=+1000:launch:69;~20000:say:start$(_job3_hit -52,-845,11 1 61)$(_job3_hit 353,-690,10.5 1 91)$(_job3_hit 406,170,11 2 27)$(_job3_hit 36,-620,10 1 82)$(_job3_hit 31,-1340,10 1 109)"
}
_job3_ghit(){ echo ";~3000:${5:-road}:$2${5:+,0};~5000:kill:$3:far:m=$4:seated:wait"; }	# Nick Kong (82) stands on his boat at 39,-666: the nearest road node is 139 m off, out of mirror range, so a tp onto the boat (36,-620 is water: the guest drifted off)	# :wait: a target spawns some seconds after the guest arrives
scn_mission_job_3_guest(){	# the guest makes the five hits (its kills are hit events applied as the host player); the host waits at the phone
	VCONLY || return 0
	mission_run JOB_3 480 "COOP_STEPS=+1000:launch:69" \
	    "COOP_STEPS=+21000:say:start$(_job3_ghit 1 -52,-845,11 1 61)$(_job3_ghit 2 353,-690,10.5 1 91)$(_job3_ghit 3 406,170,11 2 27)$(_job3_ghit 4 41,-660,8 1 82 tp)$(_job3_ghit 5 31,-1340,10 1 109)"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
