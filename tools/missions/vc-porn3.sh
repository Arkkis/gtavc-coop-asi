# (Standing on the roof, the box 448.6..477.3,14.8..45.5, z 29.4+, fails the mission at once: $4481 = 3; the guest is set down on the street.)
# VC PORN_3 (mission script 29, PORNO3 "PORN3"): 79 s cutscene PORN_3 (skipped on the host); the player (any car) leads Candy (ped 4456, walks to the car 139 at 18.8,961.6 and rides to 485.9,31.3 by AI)
# within 170 m (else POR3_21 fails), an arrival scene, then photographs the director's guard ($4455) with the camera weapon (36; HAS_CHAR_BEEN_PHOTOGRAPHED, counter $4497 to 3) past patrolling guards (route points).
_porn3_follow(){ local o="" k; for k in $(seq 1 ${1:-20}); do o="$o;~3500:follow:v=139"; done; printf %s "$o"; }
scn_mission_porn_3(){ VCONLY || return 0; mission_run PORN_3 400 "COOP_STAGELOG=313,4480,4481,4482,4486,4488,4489,4490,4492,4493,4494,4495,4496,4497 COOP_STEPS=+1000:launch:29;~8000:tp:-61.7,1012,-100;~1500:enter;\$4488>=4:pedtocar:m=109:v=139:seat=1$(_porn3_follow 37);~20000:photo:m=110;~2500:photo:m=110;~2500:photo:m=110;~6000:tp:-52.5,941.9,-100"; }
scn_mission_porn_3_guest(){	# the guest takes the three photographs (EV_PHOTO: its mirror ped is photographed, the host's director gets the flag the script reads); the host leads Candy and goes back at the end
	VCONLY || return 0
	mission_run PORN_3 400 "COOP_STAGELOG=313,4480,4481,4486,4492,4494,4495,4496,4497 COOP_STEPS=+1000:launch:29;~8000:tp:-61.7,1012,-100;~1500:enter;\$4488>=4:pedtocar:m=109:v=139:seat=1$(_porn3_follow 41);~5000:cue:1;~60000:tp:-52.5,941.9,-100" \
	    "COOP_STEPS=@cue:1:tp:486,31.3,11;~26000:photo:m=110;~2500:photo:m=110;~2500:photo:m=110"
	EXPECT host "the guest photographed ped"
}
