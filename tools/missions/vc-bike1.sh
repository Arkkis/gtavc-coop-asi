# BIKE_1 (53) "Alloy Wheels of Steel": on a Freeway (193) or Angel (166) stopped on the starting grid $5131-$5133 (-592.65,667.08,9.91,
# 2 m), the countdown, then the 18 checkpoints ($5125/$5126, 6 m; $5134 counts them) ahead of the three bikers.
# Linked, the start waits for both players stopped at the grid, each on a vehicle (VcRaceCommand): a second Freeway beside the grid for the guest.
bike1_grid='+1000:launch:53;~30000:spawn:freeway;~1000:enter:0;~1000:tp:-592.65,667.08,10.4;~500:spawn:freeway:-592.65,669.8,90;~300:cue:1'
bike1_guest='COOP_STEPS=@cue:1:tp:-592.65,672,-100;~800:enter:0:wait'
scn_mission_bike_1(){ VCONLY || return 0
	mission_run BIKE_1 300 "COOP_STAGELOG=5134 COOP_STEPS=$bike1_grid;@5266:say:go$(_rep 18 "~1500:togv:5125,5126")" "$bike1_guest"
	EXPECT host "race: the host reached its checkpoint 18"
	REJECT host "race: the guest reached its checkpoint"
}
scn_mission_bike_1_race(){	# the guest rides its own checkpoints on its own Freeway, the host waits on the grid: passed on the guest's count
	VCONLY || return 0
	mission_run BIKE_1 300 "COOP_STAGELOG=5134 COOP_STEPS=$bike1_grid" "$bike1_guest;~4000:toblip:wait$(_rep 20 "~1500:toblip")"	# (its own hops: the host warping the guest's bike threw its rider on one hop or another)
	EXPECT host "race: the guest reached its checkpoint 18"
	REJECT host "race: the host reached its checkpoint"
}
scn_mission_bike_1_guest(){	# the guest rides pillion on the host's Freeway through the race
	VCONLY || return 0
	mission_run BIKE_1 300 "COOP_STAGELOG=5134 COOP_STEPS=+1000:launch:53;~30000:spawn:freeway;~1000:enter:0;~300:cue:1;~2500:tp:-592.65,667.08,10.4;~4500:say:go$(_rep 18 "~1500:togv:5125,5126")" \
	    "COOP_STEPS=@cue:1:toother:0,3;~800:enter:1"
	EXPECT guest "test: step enter: "
}
