# Vice City versions of scenarios whose subject has a counterpart in VC with other places, scripts and names (tools/vc-absent-scenarios.txt lines marked "re-point:").
# VCWRAP name: scn_<name> stays what scenarios.sh defines for III and runs _vc_<name> in Vice City (not a scenario of its own: it would run
# twice). scenarios.sh sources this file twice (with the missions, and again at its end): a scenario defined after the first place is wrapped
# by the second.
VCWRAP(){
	declare -f scn_$1 >/dev/null || return 0
	declare -f _iii_$1 >/dev/null && return 0
	eval "_iii_$1() $(declare -f scn_$1 | tail -n +2)"
	eval "scn_$1(){ if [ \"\$gkey\" = vc ]; then _vc_$1; else _iii_$1; fi; }"
}

# a story mission started by the guest on foot moves the host to the contact (LAW_1: the lawyer's cutscene start), the host sitting in its own car on the road / riding in the guest's car
_vc_script_moves_host_driver(){ VCONLY || return 0;
	RUN -t 60 -d "host:the host leaves its car behind" -h "COOP_SPAWNCAR=+0 COOP_SPAWNAT=95,-833,11,0 COOP_HOSTWALK=+4000 COOP_STEPS=+12000:launch:3" -g "COOP_GOTO=shop"
	EXPECT host "script moves the host to -?[0-9]+ -?[0-9]+ .* where the guest stands on foot: the host leaves its car behind"
	REJECT host "script moves the host out of the guest's car"
}
VCWRAP script_moves_host_driver
_vc_script_moves_host_passenger(){ VCONLY || return 0;
	RUN -t 60 -d "host:script moves the host out of the guest's car" -h "COOP_SPAWNCAR=+0 COOP_SPAWNAT=95,-833,11,0 COOP_HOSTENTER=+4000 COOP_STEPS=+12000:launch:3" -g "COOP_ENTERCAR=+2500"
	EXPECT host "script moves the host out of the guest's car to -?[0-9]+ -?[0-9]+"
	REJECT host "guest car warped on the host"
	REJECT guest "DESYNC"
}
VCWRAP script_moves_host_passenger

# the guest wasted / busted during a story mission (LAW_1) fails it on the host, and the guest gets the fail text
_vc_mission_fail_guest_dies(){ VCONLY || return 0;
	RUN -t 100 -d "host:failed: the guest was wasted;guest:guest respawned" -h "COOP_STEPS=+500:launch:3 COOP_MISSIONLOG=1 COOP_HURTAVATAR=+40000 COOP_HURTDMG=2500" -g "COOP_VITALS=1 COOP_AUDIT=1"
	EXPECT host "mission 3 launched"
	EXPECT host "mission lawyer1 failed: the guest was wasted"
	EXPECT guest "guest respawned"
	REJECT host "CRASH"
}
VCWRAP mission_fail_guest_dies
_vc_mission_fail_guest_busted(){ VCONLY || return 0;
	RUN -t 100 -d "host:failed: the guest was busted;guest:guest respawned" -h "COOP_STEPS=+500:launch:3 COOP_MISSIONLOG=1 COOP_ARRESTGUEST=+40000" -g "COOP_VITALS=1 COOP_AUDIT=1"
	EXPECT host "mission 3 launched"
	EXPECT host "mission lawyer1 failed: the guest was busted"
	EXPECT guest "guest respawned"
	REJECT host "CRASH"
}
VCWRAP mission_fail_guest_busted

# a mission ped (here an ordinary ped made a mission one, as a companion) rides in the host's car while the guest drives another: the guest passes no script locate
_vc_companion_with_host(){ VCONLY || return 0;
	RUN -t 60 -d "host:locates: the guest does not count" -h "COOP_SPAWNCAR=+0 COOP_SPAWNAT=95,-833,11,0 COOP_SPAWNNPC=1 COOP_SPAWNAT2=107,-827,11,0 COOP_HOSTWALK=+2500 COOP_TESTLOCATE=1" -g "COOP_ENTERCAR=+4000"
	EXPECT host "test: guest counts for locates 1"
	EXPECT host "locates: the guest does not count while [A-Za-z0-9_]+ rides with the host"
	EXPECT host "test: guest counts for locates 0"
}
VCWRAP companion_with_host

# a cutscene (LAW_1A, the lawyer's) with a player seated in a car beside the contact
_vc_cutscene_guest_seated(){ VCONLY || return 0;
	RUN -t 130 -d "host:seated avatar shown again after the cutscene;guest:test: drove" -h "COOP_TELEPORT=119,-827,11,180 COOP_SPAWNCAR=+0 COOP_SPAWNAT=119,-835,11,180 COOP_KEEPCUTS=1 COOP_AUDIT=1 COOP_STEPS=+8000:launch:3;~15000:cutskip $(SHOT host +60000,45,3)" -g "COOP_TELEPORT=123,-835,11,90 COOP_ENTERCAR=+2500 COOP_STEPS=+14000:say:replaying;?ctl:drive:3000;~4000:say:drove"	# the kept cutscene plays 15 s, then the host skips it
	EXPECT host "seated avatar shown again after the cutscene"
	REJECT host "seated avatar adrift"
	REJECT host "seated avatar: .* ([3-9]|[1-9][0-9]+)\\.[0-9]+ m from the car"
	REJECT host "seated avatar: state [0-9]+ inVeh 1 visible 0"
}
VCWRAP cutscene_guest_seated

# the host sits in its car beside the contact when the guest starts LAW_1: the script moves the host out (its car stays), the cutscene plays, the host gets back into the car and drives off; its avatar on the guest rides along (VC's script leaves the car where it was; III's LM2 warps it into the hallway with the host)
_vc_cutscene_host_car_warped(){ VCONLY || return 0;
	RUN -t 130 -d "guest:seated avatar shown again after the cutscene;host:test: drove" -h "COOP_TELEPORT=119,-827,11,180 COOP_SPAWNCAR=+0 COOP_SPAWNAT=119,-835,11,180 COOP_KEEPCUTS=1 COOP_AUDIT=1 COOP_HOSTWALK=+2500 COOP_FREECONTROLS=1 COOP_STEPS=+8000:launchguest:3;~15000:cutskip;~2000:say:skipped;?ctl:enter:0;~2000:drive:2500;~4000:say:drove" -g "COOP_TELEPORT=123,-835,11,90 COOP_AUDIT=1 $(SHOT guest +60000,45,3)"
	EXPECT host "host at -?[0-9]+ -?[0-9]+ -?[0-9]+, vehicle [a-z]+"
	EXPECT host "test: step enter: vehicle [0-9]+ model [0-9]+ seat 0"	# back in its car after the cutscene
	EXPECT guest "the host sits in a car|host avatar sits in mirror"
	REJECT guest "seated avatar adrift"
	REJECT host "seated avatar adrift"
	REJECT guest "guest-side host avatar: seated but visible=0"
}
VCWRAP cutscene_host_car_warped

# the cutscene's player object animated under the outfit name a script left ("player2" in VC after a mission dressed it): it has a model on both sides
scn_cutscene_player_playerp(){ VCONLY || return 0;
	RUN -t 60 -d "host:cutscene LAW_1A started;guest:cutscene LAW_1A started" -h "COOP_KEEPCUTS=1 COOP_OUTFIT=+5900 COOP_STEPS=+6000:launchguest:3" -g "COOP_OUTFIT=+5900"
	EXPECT host "Associated anim [Cc][Ss][Pp][Ll][Aa][Yy] with model"
	EXPECT guest "Associated anim [Cc][Ss][Pp][Ll][Aa][Yy] with model"
	REJECT host "Cutscene anim [Cc][Ss][Pp][Ll][Aa][Yy] has no model here"
	REJECT guest "Cutscene anim [Cc][Ss][Pp][Ll][Aa][Yy] has no model here"
	REJECT host "CRASH"
	REJECT guest "CRASH"
}

# map objects the main script makes ($263/$264 at 11.7,963.2 / -11.9,884.1 near the Washington Beach end of the map): the host's copy deleted or moved before the guest sees it, or while linked
_vc_roadblock_gone_guest(){ VCONLY || return 0;	# the host deletes script object $263 before the guest joins: the guest's own copy (its held script made it too) goes with it
	RUN -t 45 -d "guest:world object [A-Za-z_0-9]+ at -?[0-9]+ -?[0-9]+ -?[0-9]+: not in the host's list" -h "COOP_DELOBJ=263"
	EXPECT host "test: object .263 \\([A-Za-z_0-9]+\\) at -?[0-9]+ -?[0-9]+ -?[0-9]+ deleted"
	EXPECT guest "world object [A-Za-z_0-9]+ at -?[0-9]+ -?[0-9]+ -?[0-9]+: not in the host's list, this game's own copy hidden"
}
VCWRAP roadblock_gone_guest
_vc_roadblock_gone_linked(){ VCONLY || return 0;
	RUN -t 45 -d "guest:world object [A-Za-z_0-9]+: gone from the host's list, this game's own copy hidden" -h "COOP_DELOBJ=263 COOP_DELOBJAT=+9000"
	EXPECT host "test: object .263 \\([A-Za-z_0-9]+\\) at -?[0-9]+ -?[0-9]+ -?[0-9]+ deleted"
	EXPECT guest "world object [A-Za-z_0-9]+: gone from the host's list, this game's own copy hidden"
}
VCWRAP roadblock_gone_linked
_vc_twin_object_moved(){ VCONLY || return 0;	# script object $263 is lifted 3 m on the host before the guest arrives: the guest's own copy moves up too, no second copy
	RUN -t 40 -d "guest:world object [A-Za-z_0-9]+: this game's own copy" -h "COOP_LIFTOBJ=263:3 COOP_WORLDLOG=1" -g "COOP_WORLDLOG=1"
	EXPECT host "test: object .263 \\([A-Za-z_0-9]+\\) lifted to"
	EXPECT guest "world object [A-Za-z_0-9]+: this game's own copy is 3\\.[0-9] m from the host's, moved there"
	REJECT guest "world object [A-Za-z_0-9]+ mirrored"
}
VCWRAP twin_object_moved
_vc_twin_gate_far(){ VCONLY || return 0;	# script object $264 (at -11.9,884.1) slid 7.5 m on the host before the guest saw it: the guest's own copy moves there, no second copy
	RUN -t 40 -d "guest:world object [A-Za-z_0-9]+: this game's own copy" -h "COOP_TELEPORT=-12,880,16,0 COOP_LIFTOBJ=264:7.5 COOP_WORLDLOG=1" -g "COOP_TELEPORT=-12,880,16,0 COOP_WORLDLOG=1"
	EXPECT host "test: object .264 \\([A-Za-z_0-9]+\\) lifted to"
	EXPECT guest "this game's own copy is 7\\.[0-9] m from the host's, moved there"
	REJECT guest "world object [A-Za-z_0-9]+ mirrored"
}
VCWRAP twin_gate_far


# VC's vigilante (script COPCAR, 78): the guest sits in a police car and presses the side-mission key; the script runs with the guest as the player and sets its first target (a criminal's car with a driver and a radar blip)
scn_vc_sidemission_vigilante(){ VCONLY || return 0;
	VCONLY || return 0
	RUN -t 90 -d "host:side mission 13 started by the guest;host:guest.s side mission copcar at" -h "COOP_STEPS=+500:launch:-1 COOP_SPAWNCAR=+0 COOP_SPAWNAT=95,-833,11,0 COOP_SPAWNMODEL=police COOP_MISSIONPEDS=1 COOP_MISSIONLOG=1 COOP_AUDIT=1" -g "COOP_ENTERCAR=+2500 COOP_MISSIONKEY=+8000 COOP_AUDIT=1"
	EXPECT host "side mission 13 started by the guest"
	EXPECT host "guest's side mission copcar at"
	EXPECT host "mission ped [0-9]+ model [0-9]+ state [0-9]+ objective [0-9]+ inVeh 1"	# the first criminal sits in his car
	REJECT host "player swap leaked|took the job"
	REJECT guest "DESYNC"
}
scn_vc_npc_bike_traffic(){ VCONLY || return 0;	# a traffic rider on a pcj600 cruises past the players: the guest's mirror bike leans as the host's does, moves along, and never goes NaN (the mirror bike is kinematic like cars; a NaN pose that appears inside the world step is mended before ProcessCollision)
	VCONLY || return 0
	RUN -t 60 -d "guest:mirror bike lean#8" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=pcj600 COOP_SPAWNAT=244,-585,11,330 COOP_SPAWNNPC=0 COOP_NPCDRIVE=15 COOP_GOTO=street COOP_AUDIT=1 COOP_TRUTHLOG=1" -g "COOP_GOTO=street COOP_AUDIT=1 COOP_TRUTHLOG=1"
	EXPECT guest "mirror bike lean [-0-9.]+ drawn [-0-9.]+ wheel" 8
	REJECT guest "mirror bike drawn lean .* off the host's"	# the guest's step worked out its own lean (hard for the smallest turn)
	REJECT guest "went NaN"
	REJECT host "went NaN"
	REJECT guest "DESYNC"
	local d; d=$(grep -a "MIRROR .* V " "$(LOG guest)" | grep -av " 1025 " | awk 'NR==1{mn=mx=$6} {if($6<mn)mn=$6; if($6>mx)mx=$6} END{print int(mx-mn)}')	# TRUTHLOG: the mirror bike's x along the run (vehicle 1025 is a parked street car)
	if [ "${d:-0}" -ge 10 ]; then echo "  ok   guest: the mirror bike moved $d m along x"; else echo "  FAIL guest: the mirror bike moved only ${d:-0} m (want >= 10)"; fails=$((fails+1)); fi
}

# the III spot's car would spawn on the car park's fire hydrant (95,-831; the host's physics broke it before the guest drove): the car 18 m south of the lamp post at 91,-838, facing it (a run-up as in III: a post 1.2 m off was hit at once and the one jerk window held only the impact)
_vc_breakables_guestcar(){ VCONLY || return 0;
	RUN -t 60 -d "guest:own car jerk" -h "COOP_SPAWNCAR=+0 COOP_SPAWNAT=91,-856,11,0" -g "COOP_ENTERCAR=+2500 COOP_RAMNEAREST=+5000 COOP_WORLDLOG=1 COOP_AUDIT=1"
	EXPECT guest "beside my car: may break here"
	EXPECT guest "test: ramming"
	EXPECT guest "breakable .* at .* flags [0-9]+"
	MEDIAN guest "own car jerk ([0-9.]+) m" le 0.08
}
VCWRAP breakables_guestcar

_vc_mirror_ped_boards_my_car(){ VCONLY || return 0;	# the mapped spot (95,-833) has an obstacle the test civilian ran against 6.5 m short of the car until the guest drove off; the breakables spot has a clear run
	RUN -t 80 -d "guest:my car seat [0-9]: mirror ped [0-9]+ sits#20;guest:frame dumped#3" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=admiral COOP_SPAWNAT=91,-856,11,0 COOP_SPAWNPED=+500 COOP_SPAWNPEDAT=87,-848,11 COOP_PEDENTERPASS=+8000 COOP_CAMAT=95.2,-856,12.3,91,-856,11.7 COOP_CAMAT_AT=+15000 $(SHOT host +18000,60,3)" -g "COOP_ENTERCAR=+2500 COOP_AUDIT=1 COOP_CAMSIDE=+15000 $(SHOT guest +18000,60,3) COOP_DRIVE=1 COOP_DRIVESTEER=60 COOP_DRIVEFROM=+26000"
	EXPECT host "test: civilian [0-9]+ seated in car [0-9]+ as passenger"
	EXPECT guest "my car seat [0-9]: mirror ped [0-9]+ sits .* veh anim 113\\)"
	EXPECT guest "my car seat [0-9]: mirror ped [0-9]+ sits .* drawn with 113@1\\.00\\(0\\.0[0-9]/0\\.57 stopped"
	REJECT guest "my car seat [0-9]: mirror ped [0-9]+ sits .* veh anim 111\\)"
	REJECT guest "my car seat 1: mirror ped [0-9]+ sits -[0-9.]+ right"
	REJECT guest "my car seat 1: mirror ped [0-9]+ sits [0-9.]+ right -?[0-9.]+ forward -[1-9]"
	EXPECT guest "mirror ped [0-9]+ walks to car [0-9]+ \\(passenger seat"
	EXPECT guest "mirror ped [0-9]+ model [0-9]+ seated in car [0-9]+ seat [1-3] after its get-in anim"
	REJECT guest "warped in: no entry seen \\(host state [0-9]+\\), my car|re-seated mirror ped|: unseated"
}
VCWRAP mirror_ped_boards_my_car

_vc_breakables_host_passenger(){ VCONLY || return 0;	# the breakables spot (the mapped one spawns the car on a hydrant); the guest stands 4 m east of the car, where -f puts it in III
	RUN -t 60 -d "guest:breakable .* flags;host:own car jerk" -h "COOP_SPAWNCAR=+0 COOP_SPAWNAT=91,-856,11,0 COOP_HOSTWALK=+2500 COOP_RAMNEAREST=+12000 COOP_FREECONTROLS=1 COOP_AUDIT=1" -g "COOP_TELEPORT2=95,-856,11,90 COOP_TELEPORT2_AT=+1000 COOP_REALENTER=+6000 COOP_KEY=1 COOP_KEYSIDE=here COOP_WORLDLOG=1 COOP_AUDIT=1"
	EXPECT host "guest says: veh [0-9]+ seat [1-3]"
	EXPECT host "test: ramming"
	EXPECT guest "breakable .* at .* flags [0-9]+"
	MEDIAN host "own car jerk ([0-9.]+) m" le 0.08
	MEDIAN guest "own car jerk ([0-9.]+) m" le 0.08
}
VCWRAP breakables_host_passenger

_vc_breakables_guest_passenger(){ VCONLY || return 0;
	RUN -t 60 -d "host:breakable\\|guest:own car jerk" -h "COOP_SPAWNCAR=+0 COOP_SPAWNAT=91,-856,11,0 COOP_HOSTENTER=+5000 COOP_AUDIT=1" -g "COOP_ENTERCAR=+2500 COOP_RAMNEAREST=+10000 COOP_WORLDLOG=1 COOP_AUDIT=1"
	EXPECT host "host vehicle [0-9]+ seat 1"
	EXPECT guest "test: ramming"
	EXPECT guest "breakable .* at .* flags [0-9]+"
	MEDIAN guest "own car jerk ([0-9.]+) m" le 0.08
	MEDIAN host "own car jerk ([0-9.]+) m" le 0.08
}
VCWRAP breakables_guest_passenger

_vc_boat(){ VCONLY || return 0;	# the boat on the bay west of the water spot's quay, facing away from it (the ring search's first wet point lay against the quay edge, the bow into it: full throttle crept 0.2 m/s)
	RUN -t 80 -d "host:guest vehicle at .* speed (0\.[1-9]|[1-9])" -h "COOP_GOTO=water COOP_SPAWNCAR=+500 COOP_SPAWNMODEL=speeder COOP_SPAWNAT=47,-785,6,90" -g "COOP_GOTO=water,-4,-3 COOP_TELEPORT2=56,-793,10.5,90 COOP_TELEPORT2_AT=+1500 COOP_ENTERCAR=+3000 COOP_ENTERBOAT=1 COOP_DRIVE=1 COOP_DRIVESTEER=0 COOP_DRIVEFROM=+5000"
	EXPECT guest "test: guest entered mirror vehicle"
	EXPECT host "guest took seat 0 of vehicle"
	EXPECT host "guest vehicle at .* speed (0\.[1-9]|[1-9])"
	REJECT guest "DESYNC"
}
VCWRAP boat

_vc_own_car(){ VCONLY || return 0;	# on the clear spot: the mapped car-park car stood against a kerb (a 0.3 shove rolled it 1.0 m, 1.5 1.8 m, 2.5 jumped it 150 m)
	RUN -t 40 -d "host:owner: car [0-9]+ .*-> host" -h "COOP_SPAWNCAR=+0 COOP_SPAWNRANDOM=1 COOP_SPAWNAT=91,-856,11,0 COOP_AUDIT=1" -g "COOP_TELEPORT2=95,-858,11,90 COOP_TELEPORT2_AT=+1000 COOP_OWNCAR=+4000 COOP_AUDIT=1"
	EXPECT host "owner: car [0-9]+ (\\(model [0-9]+, made by [0-9]+\\) )?-> guest \\(requested\\)"
	EXPECT guest "test: owned car [0-9]+ rolled ([1-9]|[1-9][0-9])\\.[0-9] m"
	EXPECT host "owner: car [0-9]+ -> host \\(given back\\): moved ([2-9]|[1-9][0-9])\\.[0-9] m while the guest had it"
	REJECT host "event lost|refused to the guest|went silent"
	REJECT guest "did not grant"
}
VCWRAP own_car

# the guest alone walks into the Ocean View hotel's save pickup (VC's save points are pickups, HAS_PICKUP_BEEN_COLLECTED, not a locate): no save menu, and the script's moves, holds and camera are the guest's
_vc_safehouse_save_guest(){ VCONLY || return 0;
	RUN -t 60 -d "guest:warped by the script to" -h "COOP_DROPMISSION=intro" -g "COOP_TELEPORT=213,-1273.5,11.5,270 COOP_WALK=+2000 COOP_TELEPORT2=219.3,-1273.5,11.5,270 COOP_TELEPORT2_AT=+5500"
	EXPECT host "save point reached by the guest: the host's save menu stays shut"
	EXPECT host "script holds the guest's controls"
	EXPECT host "script moves the guest to 220 -1276"
	EXPECT guest "warped by the script to 220 -1276"
	REJECT host "script moves the host"
	REJECT host "host was warped"
}
VCWRAP safehouse_save_guest

# the guest flies the host's Skimmer (VC has no Dodo) off the bay west of the water spot's quay: full throttle, stick pulled
# from top speed, it lifts off; the host's copy flies the same path (the water spot's quay itself is too short a run)
_vc_dodo(){ VCONLY || return 0;	# ends after 10 s of flight (the frame dumps that end III's never come here: the Skimmer flew on to the timeout, into the city)
	RUN -t 70 -d "host:guest vehicle at .* z (1[7-9]|[2-9][0-9])\\.#10" -h "COOP_GOTO=water COOP_SPAWNCAR=+500 COOP_SPAWNMODEL=skimmer COOP_SPAWNAT=47,-785,6,90" \
	    -g "COOP_GOTO=water,-4,-3 COOP_TELEPORT2=56,-793,10.5,90 COOP_TELEPORT2_AT=+1500 COOP_ENTERCAR=+2500 COOP_ENTERMODEL=skimmer COOP_ENTERBOAT=1 COOP_DRIVE=1 COOP_DRIVESTEER=0 COOP_DRIVEFROM=+3500 COOP_DRIVEPITCH=${DODOPITCH:-128} COOP_DRIVEPITCHFROM=${DODOFROM:-+11800} $(SHOT guest +11800,60,8)"
	EXPECT guest "test: guest entered mirror vehicle"
	EXPECT host "guest vehicle at .* z (1[7-9]|[2-9][0-9])\."
	MAXCMP host "guest vehicle at [-0-9. ]+ z ([0-9.]+)" guest "own car up [0-9.]+ health [0-9]+ at [-0-9.]+ [-0-9.]+ ([0-9.]+)" 2.0
}
VCWRAP dodo
