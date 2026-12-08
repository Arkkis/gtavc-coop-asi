# PORN_4 (30) G-spotlight: the guard's PCJ600 ($4517, -6.4,957.1); the lower office lift (-562.5,782.3,21.8, stopped) takes the bike up;
# the roof -528.2,774.5,98, then the rooftop course: $4525 counts it, 6 -> 24, each a 10-20 m any-means locate; at 25 on foot (stopped,
# 1 m) at the spotlight -355.6,990.8,44.4, the GSPOT cutscene, passed. Before 07:00 or it fails.
_porn4_course(){ local n=6 c s=""
	for c in -528.2,774.5,98 -526.2,886.2,71 -552.6,1074.7,53.4 -645.7,1129.7,30.1 -695.5,1130.3,33.6 -800.6,1141.7,26.6 -840.1,1194.3,17.7 -792.4,1299.2,28.9 -710.1,1302.5,21.6 -681.8,1338.8,25.3 -573.5,1365.4,17.6 -482,1355.7,25.7 -410.6,1364.8,30.7 -354.3,1385,28 -283.3,1401.7,28.3 -280.5,1335,28.1 -277.1,1274,28.9 -277.3,1216.3,43.6 -336.5,1047.8,39.7; do
		s+=";\$4525>=$n:tp:$c"; n=$((n + 1)); done
	printf '%s' "$s"; }
scn_mission_porn_4(){ VCONLY || return 0
	mission_run PORN_4 420 "COOP_STAGELOG=4525 COOP_STEPS=+1000:launch:30;~25000:tocar:pcj600;~1000:enter:0;~1500:tp:-562.5,782.3,21.8;~8000:tp:-528.2,774.5,98$(_porn4_course);\$4525>=25:exit;~2000:tp:-355.6,990.8,44.4"
}
scn_mission_porn_4_guest(){	# the guest rides pillion on the PCJ up the lift and over the rooftops
	VCONLY || return 0
	mission_run PORN_4 420 "COOP_STAGELOG=4525 COOP_STEPS=+1000:launch:30;~25000:tocar:pcj600;~1000:enter:0;~300:cue:1;~2500:tp:-562.5,782.3,21.8;~8000:tp:-528.2,774.5,98$(_porn4_course);\$4525>=25:exit;~2000:tp:-355.6,990.8,44.4" \
	    "COOP_STEPS=@cue:1:toother:0,3;~800:enter:1"
	EXPECT guest "test: step enter: "
}
