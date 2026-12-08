# VC missions whose clock is halved while linked (HalfTimers, coop_game.cpp): each launched; the host's line names the halved timer. PCJ Playground (90) also makes the guest a PCJ beside the host's,
# which the guest gets on.
_half_run(){	# script-name launch-number host-steps [guest-env] [extra -d]
	RUN -t 60 -d "host:$1 timer halved for co-op${5:+;$5}" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=$3" -g "COOP_GOD=1 COOP_NOFOLLOW=1 ${4:-}"
	EXPECT host "$1 timer halved for co-op"
	REJECT guest "DESYNC"
}
scn_half_autocide(){ VCONLY || return 0; _half_run ASSIN3 69 "+1000:launch:69" "" "host:briefing ASM3_12 says"; EXPECT host "briefing ASM3_12 says 4 1/2 MINUTES"; }
scn_half_chaos(){ VCONLY || return 0; _half_run BIKE2 54 "+1000:launch:54"; }
scn_half_shakedown(){ VCONLY || return 0; _half_run PROTEC1 31 "+1000:launch:31" "" "host:briefing PRO1_13 says"; EXPECT host "briefing PRO1_13 says two and a half"; }
scn_half_pcj(){ VCONLY || return 0
	_half_run T4X4_1 90 "+1000:tp:452,-392,-100;~800:spawn:pcj600:455,-395,0;~500:cue:1;~2000:enter;~1500:launch:90" "COOP_STEPS=@cue:1:tp:460,-395,-100;~6000:enter:0:wait" "host:mission vehicle 191 for the other player made;guest:test: step enter: mirror vehicle"
	EXPECT host "best-time constant too"
	EXPECT host "T4X4_1 briefing says 60 seconds"
	EXPECT host "mission vehicle 191 for the other player made"
	EXPECT guest "test: step enter: mirror vehicle [0-9]+ model 191"
	REJECT host "SCRIPT DECODE FAULT"
}
scn_half_pcj_guest(){	# the guest on its PCJ starts PCJ Playground, the host on foot: STORE_CAR_PLAYER_IS_IN with nobody seated once broke the script (decode fault, host crash); the spare PCJ goes beside the guest's
	VCONLY || return 0
	_half_run T4X4_1 90 "+1000:tp:452,-392,-100;~800:spawn:pcj600:455,-395,0;~500:cue:1;~4000:launch:90" "COOP_STEPS=@cue:1:tp:457,-395,-100;~1500:enter:0:wait" "host:mission vehicle 191 for the other player made"
	EXPECT host "mission vehicle 191 for the other player made"
	REJECT host "SCRIPT DECODE FAULT|mission failed"
}
scn_half_pcj_guest_clock(){	# the guest alone rides PCJ Playground (the host on foot far off) and passes the first checkpoint: the clock starts and shows on the guest (hand test 2026-11-08: "guest doesn't see the timer")
	VCONLY || return 0
	RUN -t 60 -d "guest:mission timer 6456 counter" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=1607,1613 COOP_STEPS=+1000:tp:452,-392,-100;~800:spawn:pcj600:455,-395,0;~500:cue:1;~4000:launch:90;~6000:tpguest:460,-400.4,18:wait" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_STEPS=@cue:1:tp:457,-395,-100;~1500:enter:0:wait"
	EXPECT host "T4X4_1 timer halved for co-op"
	EXPECT guest "mission timer 6456 counter"
	REJECT host "SCRIPT DECODE FAULT|mission failed"
}
scn_half_pcj_parked(){	# both players come to PCJ Playground: a second PCJ stands beside the generator's (ParkedBike, put there while both were 50 m off); the guest gets on it, the host on one at the generator spot (the test spawns it: the generator had not made one yet), and the mission starts
	VCONLY || return 0
	RUN -t 90 -d "host:T4X4_1 timer halved for co-op;guest:test: step enter: mirror vehicle" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:570,-300,-100;~500:cue:1;~6000:spawn:pcj600:507.4,-308.8,0;~500:cue:2;~1500:tp:510,-311,14;~1000:enter:0:wait" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_STEPS=@cue:1:tp:575,-300,-100;@cue:2:tp:503,-309,14;~800:enter:0:wait"
	EXPECT host "second co-op playground PCJ parked"
	EXPECT guest "test: step enter: mirror vehicle [0-9]+ model 191"
	EXPECT host "T4X4_1 timer halved for co-op"
	REJECT host "SCRIPT DECODE FAULT|mission failed"
	REJECT guest "DESYNC"
}
