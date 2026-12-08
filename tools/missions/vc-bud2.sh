# VC BUD_2 (mission script 32, PROTEC2 "PROT2", Phil/Ken protection racket): BUD_2 cutscene (23 s, skipped on the host), the player at (-375.9,-544.6) with two friends (ped 111/112, in its group: SET_PLAYER_AS_LEADER,
# SET_CHAR_AS_PLAYER_FRIEND), a car (model 135) at (-345.3,-524.6); go to (240.9,-1241.8), two goons (models 91/92, armed) stand there; stand there to talk, the friends leave the group; then a car (197, the boot
# popped, three objects -120 stuffed in) with five goons at (346.8,-727.1) is hit: two escape cars (191) drive a waypoint route to (240.5,-1689.2) ... (CAR_GOTO_COORDINATES chain `$4633`/`$4634`); a timer $4635.
# (Test steps are discovered with COOP_STAGELOG on the variables below.)
scn_mission_bud_2(){ VCONLY || return 0; mission_run BUD_2 240 "COOP_STAGELOG=313,4629,4632,4633,4634,4636,4637,4638,4639 COOP_STEPS=+1000:launch:32;~30000:tp:-345,-530,-100;~1000:enter;~2000:tp:222,-1243,-100;~1500:exit;~2000:kill:2:far:m=91,92;~6000:tp:240.9,-1241.8,-100;~28000:tp:338,-738,-100;~3000:kill:5:far:m=91,92;~30000:kill:6:far:m=91,92"; }
scn_mission_bud_2_guest(){	# the host does the meeting (a guest's hits on the two goons raise the script's alarm branch, $4629 = 2: the talk never comes; the guest as the one standing at the point did not satisfy the locate either: not chased), the guest kills the five at the car park, the host the two fleeing drivers
	VCONLY || return 0
	mission_run BUD_2 240 "COOP_STAGELOG=313,4629,4632,4633,4634,4636,4637,4638,4639 COOP_STEPS=+1000:launch:32;~30000:tp:-345,-530,-100;~1000:enter;~2000:tp:222,-1243,-100;~1500:exit;~2000:kill:2:far:m=91,92;~6000:tp:240.9,-1241.8,-100;~28000:tp:338,-738,-100;~500:cue:1;~35000:kill:6:far:m=91,92" \
	    "COOP_STEPS=@cue:1:tp:335,-742,-100;~2500:kill:5:far:m=91,92:wait"
}
# The guest alone at the BUD_2 meeting marker did not satisfy LOCATE_STOPPED_PLAYER_ON_FOOT_3D: not a locate bug but the companion rule (CCoop::CompanionWithHostOnly): the two goons that follow the host
# (dgoonc, SET_PLAYER_AS_LEADER) with none following the guest mean the guest passes no script locate (`locates: the guest does not count while dgoonc rides with the host`, companion_with_host).
# The locate-stopped path itself (the five LOCATE_STOPPED_* loops of Script5.cpp use CCoop::PlayerCandidate: stopped = the guest's speed) is proven without a mission in vc_locate_stopped_guest:
scn_vc_locate_stopped_guest(){	# the guest walks 3 s alone, then stands: what a LOCATE_STOPPED check sees of it (PlayerCandidate, the one function all five loops ask) says moving, then stopped again
	VCONLY || return 0
	RUN -t 40 -d "host:locate: guest at [-0-9]+ [-0-9]+ [-0-9]+ inVeh 0 stopped 0;host:locate: guest at [-0-9]+ [-0-9]+ [-0-9]+ inVeh 0 stopped 1#4" -h "COOP_TESTLOCATE=1" -g "COOP_WALK=+3000"
	EXPECT host "locate: guest at [-0-9]+ [-0-9]+ [-0-9]+ inVeh 0 stopped 0"
	EXPECT host "locate: guest at [-0-9]+ [-0-9]+ [-0-9]+ inVeh 0 stopped 1" 3
}
