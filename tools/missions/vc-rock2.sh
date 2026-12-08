# ROCK_2 (64) "Psycho Killer": the Love Fist limo ($6245, model 201, -862.2,1149.9) stopped at the signing -869.44,770.12 (6x4x8 box); the fans
# queue, the psycho ($6153, model 114, one of them: killed early fails it as "fans attacked") flees in a car (135) once the loop at 8537 runs;
# killing him passes it.
scn_mission_rock_2(){ VCONLY || return 0
	mission_run ROCK_2 360 "COOP_STEPS=+1000:launch:64;~25000:tocar:lovefist;~1000:enter:0;~1500:tp:-869.44,770.12,10.2,0;@8537:kill:1:far:m=114:wait;~6000:kill:1:far:m=114;~6000:kill:1:far:m=114"
}
scn_mission_rock_2_guest(){	# the host catches up with the fleeing psycho, the guest shoots him (dragged out of his car)
	VCONLY || return 0
	mission_run ROCK_2 360 "COOP_STEPS=+1000:launch:64;~25000:tocar:lovefist;~1000:enter:0;~1500:tp:-869.44,770.12,10.2,0;@8537:say:flees;~1500:toped:m=114;~300:cue:1;~8000:toped:m=114;~300:cue:2" \
	    "COOP_STEPS=@cue:1:toother:0,6;~1000:kill:1:far:m=114:seated:wait;@cue:2:toother:0,6;~1000:kill:1:far:m=114:seated:wait"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
