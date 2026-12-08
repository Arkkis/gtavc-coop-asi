# VC KENT_1 "Death Row" (mission script 17, KPM1 text): Lance (111, @0) held in the junkyard at -1310.32,165.81,10.59 bleeding out ($2970
# counts his life down, his head bursts at 0): the player stopped on foot by him ($3117 = 1, the rescue cutscene), then Lance (a follower,
# $3118 = 3 once the player has control back) brought to the hospital -823.45,1162.13,10.06 and stopped there within 3 m. The guard by him ($2972) must die first ($2976).
scn_mission_kent_1(){ VCONLY || return 0
	mission_run KENT_1 300 "COOP_STEPS=+1000:launch:17;~15000:tp:-1309,165.8,10.6,0;~1500:kill:3:m=89;~3000:tp:-1309,165.8,10.6,0;\$3117>=1:say:rescued;\$3118>=3:tpcrew:-823.45,1160.5,10.06;~1500:tpped:-823.45,1162.13,10.06:m=111"
}
scn_mission_kent_1_guest(){	# the guest kills Lance's guards; the host rescues him and drives him to the hospital
	VCONLY || return 0
	mission_run KENT_1 300 "COOP_STEPS=+1000:launch:17;~13000:cue:1;~6000:tp:-1309,165.8,10.6,0;\$3117>=1:say:rescued;\$3118>=3:tpcrew:-823.45,1160.5,10.06;~1500:tpped:-823.45,1162.13,10.06:m=111" \
	    "COOP_STEPS=@cue:1:tp:-1300,165.8,10.6,0;~1500:kill:3:m=89:wait"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
