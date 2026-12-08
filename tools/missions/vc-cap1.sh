# CAP_1 (51) "Cap the Collector": three Mafia collector cars (198, driver 109, passenger 110) in turn tax Tommy's businesses; kill both
# in each (a live passenger picks up the dead driver's take). Needs the six taxed businesses owned (else all taxed already: failed at once).
scn_mission_cap_1(){ VCONLY || return 0
	mission_run CAP_1 400 "COOP_STEPS=+1000:setglobal:642:1;~100:setglobal:633:1;~100:setglobal:612:1;~100:setglobal:623:1;~100:setglobal:607:1;~100:setglobal:628:1;~500:launch:51;~30000:kill:2:far:m=109,110:wait;~6000:kill:2:far:m=109,110:wait;~6000:kill:2:far:m=109,110:wait"
}
scn_mission_cap_1_guest(){	# the host catches up with each collector car, the guest shoots its crew (dragged out, its hits the host's kills)
	VCONLY || return 0
	mission_run CAP_1 400 "COOP_STEPS=+1000:setglobal:642:1;~100:setglobal:633:1;~100:setglobal:612:1;~100:setglobal:623:1;~100:setglobal:607:1;~100:setglobal:628:1;~500:launch:51;~30000:toped:m=109;~300:cue:1;~12000:toped:m=109;~300:cue:2;~12000:toped:m=109;~300:cue:3" \
	    "COOP_STEPS=$(for c in 1 2 3; do printf '@cue:%s:toother;~1200:kill:2:far:m=109,110:seated:wait;~5000:kill:2:far:m=109,110:seated;' $c; done)"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
