# Throw-away (out of the suite, no command with a co-op rule only it runs): core/tools/asi-scn.sh tools/missions/spare/vc-bike1.sh
# Its helpers stay in tools/missions/vc-bike1.sh, loaded with the suite.
scn_mission_bike_1_guest(){	# the guest rides pillion on the host's Freeway through the race
	VCONLY || return 0
	mission_run BIKE_1 300 "COOP_STAGELOG=5134 COOP_STEPS=+1000:launch:53;~30000:spawn:freeway;~1000:enter:0;~300:cue:1;~2500:tp:-592.65,667.08,10.4;~4500:say:go$(_rep 18 "~1500:togv:5125,5126")" \
	    "COOP_STEPS=@cue:1:toother:0,3;~800:enter:1"
	EXPECT guest "test: step enter: "
}
