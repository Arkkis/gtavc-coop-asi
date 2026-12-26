# VC missions whose clock is halved while linked (HalfTimers, coop_game.cpp): each launched; the host's line names the halved timer. PCJ Playground (90) keeps its two minutes and makes the guest a PCJ beside the host's,
# which the guest gets on.
_half_run(){	# script-name launch-number host-steps [guest-env] [extra -d]
	RUN -t 60 -d "host:$1 timer (halved|kept whole) for co-op${5:+;$5}" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=$3" -g "COOP_GOD=1 COOP_NOFOLLOW=1 ${4:-}"
	EXPECT host "$1 timer (halved|kept whole) for co-op"
	REJECT guest "DESYNC"
}
scn_half_pcj(){ VCONLY || return 0
	_half_run T4X4_1 90 "+1000:tp:452,-392,-100;~800:spawn:pcj600:455,-395,0;~500:cue:1;~2000:enter;~1500:launch:90" "COOP_STEPS=@cue:1:tp:460,-395,-100;~6000:enter:0:wait" "host:mission vehicle 191 for the other player made;guest:test: step enter: mirror vehicle"
	EXPECT host "T4X4_1 timer kept whole for co-op: 120000 ms"	# since 0.20.9
	EXPECT host "mission vehicle 191 for the other player made"
	EXPECT guest "test: step enter: mirror vehicle [0-9]+ model 191"
	REJECT host "SCRIPT DECODE FAULT"
}
