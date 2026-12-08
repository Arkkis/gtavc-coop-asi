# PHIL_1 (25) Gun Runner: four Waltons (208) $4226-4229 each drop their crate once the truck's health is under 970
# (or the crate is hit); the crate smashed shows a weapon pickup, the four taken ($4287 = 4) ask for the trucks dead (IS_CAR_DEAD all four).
# Bikers (faggio) come as backup at $4287 = 2. Per truck: beside it, a ram, the crate wrecked, its pickup, the truck blown.
_phil1_truck(){ echo ";~1500:tocar:walton;~500:hitcar:100:m=walton;~2500:hitobj;~2000:topick;~1500:hitcar:5000:far:m=walton"; }
scn_mission_phil_1(){ VCONLY || return 0
	mission_run PHIL_1 420 "COOP_STAGELOG=4287 COOP_STEPS=+1000:launch:25;~25000:say:trucks$(_phil1_truck)$(_phil1_truck)$(_phil1_truck)$(_phil1_truck)"
}
scn_mission_phil_1_guest(){	# per truck: the host rams it and takes the crate's gun, the guest blows the truck up (its hit event)
	VCONLY || return 0
	mission_run PHIL_1 420 "COOP_STAGELOG=4287 COOP_STEPS=+1000:launch:25;~25000:say:trucks$(for c in 1 2 3 4; do printf ';~1500:tocar:walton;~500:hitcar:100:m=walton;~2500:hitobj;~2000:topick;~300:cue:%s;~3500:say:truck' $c; done)" \
	    "COOP_STEPS=$(for c in 1 2 3 4; do printf '@cue:%s:toother:0,6;~1000:hitcar:5000:m=walton;' $c; done)"
	EXPECT guest "test: step hitcar: mirror vehicle .*hit event to the host"
}
