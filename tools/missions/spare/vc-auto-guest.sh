# The one Vice City story mission still played by the objective chaser (the auto step, AutoPlay in cooptest_steps.cpp): the host launches it
# and stands where the mission started it, the guest follows its radar blips (kill blipped peds, get into blipped cars, onto coordinate
# blips). Every other mission the chaser passed has a scripted mission_<key> and mission_<key>_guest scenario with the same checks; PORN_2
# has no guest-played one.
_vc_auto_guest(){	# key script modes secs [host steps before the launch] [host steps after it]
	VCONLY || return 0
	RUN -t $4 -d "host:mission passed|mission failed" \
	    -h "COOP_MISSIONLOG=1 COOP_MISSIONPEDS=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:${5:+$5;~500:}launch:$2;~500:cue:1${6:+;$6}" \
	    -g "COOP_GOD=1 COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_STEPS=@cue:1:auto:$3"
	EXPECT host "mission passed: $1"
	REJECT host "mission failed|SCRIPT DECODE FAULT"; REJECT guest "DESYNC|SCRIPT DECODE FAULT"
}
scn_autog_porn_2(){ _vc_auto_guest PORN_2 28 kgcewxaf 240; }
