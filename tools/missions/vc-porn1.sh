# PORN_1 (27) Recruitment Drive: on foot to -448.3,1324.6 (loop WAIT 2240); Candy (109) arrives, talk within 2 m (WAIT 3328); her pimp (73)
# killed; back on foot to -448.3,1326.6 (WAIT 6335), Candy joins; with her (8 m) on foot to Mercedes at -900.8,796 (WAIT 6946); both to the
# studio -65,934.1 (5 m, player and girls; loop WAIT 8665); they walk in to -75.25,930.9.
scn_mission_porn_1(){ VCONLY || return 0
	mission_run PORN_1 420 "COOP_STEPS=+1000:launch:27;@2244:tp:-448.3,1324.6,10.7,0;@3332:toped:m=109;~6000:kill:1:far:m=73:wait;@6339:tp:-448.3,1326.6,10.7,0;@6950:tpcrew:-900.8,796,10.3;@8669:tpcrew:-65,934.1,10.3"
}
scn_mission_porn_1_guest(){	# the guest kills Candy's pimp
	VCONLY || return 0
	mission_run PORN_1 420 "COOP_STEPS=+1000:launch:27;@2244:tp:-448.3,1324.6,10.7,0;@3332:toped:m=109;~300:cue:1;@6339:tp:-448.3,1326.6,10.7,0;@6950:tpped:-447,1326.6,10.7:m=109;~300:tpcrew:-900.8,796,10.3;@8669:tpcrew:-65,934.1,10.3" \
	    "COOP_STEPS=@cue:1:toother:0,3;~6000:kill:1:far:m=73:wait"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
