# VC COK_1 (mission script 12, "BARON1" text): cutscene, then to the thief's flat (380.3,247.4,10; WAIT 1828), look through his window (the player at 391.6,251.2,14: WAIT 1995),
# the thief (model 113, $0 health 600) runs over the roofs: the player must stand at 374.3,265.5,23.5 (WAIT 3017), then follow him on foot (60 s limit, he waits for the player within 10 m of 355.1,423.7,20.6),
# the thief gets into a car ($2816, model 154) at 375.5,471.4 and drives to 34.9,1086.8 by waypoints (541.1,482.6) (527.9,974.9) (455.1,1285.5) (266.2,1139.9); the player must stay within 180 m
# of him (TEX1_5 fails it) and must not kill him (COK1_9). Passed when both are within 20 m of 34.9,1086.8 (cutscene, WAIT 8609).
_cok1_follow(){ local o="" k; for k in $(seq 1 ${1:-30}); do o="$o;~3000:follow:m=113:v=154"; done; printf %s "$o"; }
scn_mission_cok_1(){ VCONLY || return 0; mission_run COK_1 330 "COOP_STEPS=+1000:launch:12;@1828:tp:380.3,247.4,10.4,0;@1995:tp:391.6,251.2,14.5,0;@3017:tp:374.3,265.5,23.5,0;~18000:tp:355.1,423.7,20.6,0;~25000:spawn:admiral:372,468,0;~1500:tp:373,466,11,0;~1000:enter:0$(_cok1_follow 40)"; }
scn_mission_cok_1_guest(){	# the guest satisfies the script's locates: the host stands on the roof mark (a char locate); the guest meets the thief at the foot-chase mark and is the one at the end point (the host follows him in the car and stays 140 m from the end)
	VCONLY || return 0
	mission_run COK_1 330 "COOP_STEPS=+1000:launch:12;@1828:tp:380.3,247.4,10.4,0;@1995:tp:391.6,251.2,14.5,0;@3017:tp:374.3,265.5,23.5,0;~18000:cue:2;~25000:spawn:admiral:372,468,0;~1500:tp:373,466,11,0;~1000:enter:0$(_cok1_follow 32);~100:cue:3" \
	    "COOP_STEPS=@cue:2:tp:355.1,423.7,20.6,0;@cue:3:tp:34.9,1086.8,15,0"
	EXPECT host "script check satisfied by the guest"
}
scn_mission_cok_1_guestroof(){	# the guest alone does the roof stage too (its three marks are char locates on the player's ped, $3: the guest counts since 2026-11-17), the host waits at the start and only drives the car chase
	VCONLY || return 0
	mission_run COK_1 330 "COOP_STEPS=+1000:launch:12;@1828:cue:1;@1995:cue:2;@3017:cue:3;~18000:cue:4;~25000:spawn:admiral:372,468,0;~1500:tp:373,466,11,0;~1000:enter:0$(_cok1_follow 32);~100:cue:5" \
	    "COOP_STEPS=@cue:1:tp:380.3,247.4,10.4,0;@cue:2:tp:391.6,251.2,14.5,0;@cue:3:tp:374.3,265.5,23.5,0;@cue:4:tp:355.1,423.7,20.6,0;@cue:5:tp:34.9,1086.8,15,0"
	EXPECT host "char locate on the player's ped satisfied by the guest"
}
