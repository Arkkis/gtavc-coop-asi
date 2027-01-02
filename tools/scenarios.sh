# Vice City scenarios for core/tools/asi-scn.sh, loaded after core/tools/scenarios.sh (the scenarios both games run, their helpers and the
# timing rules at its top; core/tools/scn-lib.sh with this repo's tools/scn-game.sh turns their III spots and names into VC's): the scenarios
# only Vice City runs (VCONLY, vc_ names), then the missions and side jobs (tools/missions/vc-*.sh) and the re-pointed ones (vc-repoint.sh).
scn_guest_jacks_npc_rider(){ VCONLY || return 0	# the guest jacks a car with an NPC driver and passenger: the passenger gets out on the host too (VC sends passengers out at a jack: the host's warp seat skipped that and it rode on with the guest; the guest's copy then got out alone and sat back, hand tests 2026-11-08)
	RUN -t 60 -d "guest:player state 50 -> 44;host:passenger ped [0-9]+ gets out;guest:mirror ped [0-9]+ gets out of car;guest:own car up#8" -h "COOP_SPAWNCAR=+0 COOP_SPAWNAT=1300,-868,15,0 COOP_SPAWNNPC=0 COOP_SPAWNRIDER=1" -g "COOP_TELEPORT=1296,-868,15,270 COOP_REALENTER=+8000 COOP_JACK=1 COOP_KEY=1 COOP_KEYSIDE=here COOP_HOLD=1"
	EXPECT host "steal: ped [0-9]+ pulled out of [0-9]+ \\(seat 0, door [0-9]+\\) by the guest's avatar"
	EXPECT host "the guest jacks [0-9]+: passenger ped [0-9]+ gets out in [0-9]+ ms"	# VC's jack rule, run on the host at the drag
	EXPECT guest "player state 50 -> 44"
	EXPECT guest "mirror ped [0-9]+ gets out of car [0-9]+ \\(host state 54\\)"
	REJECT guest "warped in: no entry seen \\(host state 44\\), my car"	# the guest's copy got out on its own and was seated again (hand test 2026-11-08)
}
scn_guest_jacks_npc_bike(){ VCONLY || return 0	# the guest knocks an NPC off its bike: the host's rider is pulled off at the same moment (it sat on until the guest sat, then stood beside the bike, hand test 2026-11-08)
	RUN -t 60 -d "guest:player state 50 -> 44;host:pulled out of .* by the guest's avatar;guest:own car up#8" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=pcj600 COOP_SPAWNAT=1300,-868,15,0 COOP_SPAWNNPC=0" -g "COOP_TELEPORT=1296,-868,15,270 COOP_REALENTER=+8000 COOP_JACK=1 COOP_KEY=1 COOP_KEYSIDE=here COOP_HOLD=1"
	EXPECT host "steal: ped [0-9]+ pulled out of [0-9]+ \\(seat 0, door [0-9]+\\) by the guest's avatar"
	REJECT host "the guest jacked ped [0-9]+: put out beside the car"
	EXPECT guest "player state 50 -> 44"
}
scn_vc_own_ped_attractor(){ VCONLY || return 0	# VC: a ped on its way to a cash machine (objective 40) is taken by the guest: the objective is dropped, its attractor being the host's (SetObjective read the nil one: the guest crashed twice in a hand test)
	RUN -t 40 -d "guest:test: owned ped [0-9]+ walked" -h "COOP_SPAWNPED=+1000 COOP_PEDFLEE=+2500 COOP_PEDTASK=obj:40 COOP_AUDIT=1" -g "COOP_OWNPED=+4000 COOP_OWNHOLD=1 COOP_AUDIT=1"
	EXPECT guest "owner: ped [0-9]+ goes on here: objective 40, [a-z ]+ -> objective 0,"
	REJECT guest "did not grant"
}
scn_own_ped_sunbathes(){ VCONLY || return 0	# a sunbather taken by the guest and given back lies on through both hand-offs (wait state 28)
	RUN -t 45 -d "host:test: task ped 3 s after its return" -h "COOP_SPAWNPED=+1000 COOP_PEDFLEE=+2500 COOP_CLOCK=12 COOP_SETWEATHER=0 COOP_SPAWNPEDMODEL=bmybe COOP_PEDTASK=wait:28 COOP_AUDIT=1" -g "COOP_OWNPED=+4000 COOP_OWNHOLD=1 COOP_AUDIT=1"
	EXPECT host "test: civilian given its task: waiting 28"
	EXPECT guest "test: owned ped [0-9]+ walked 0\\.[0-9] m, waiting 28"
	EXPECT host "test: task ped 3 s after its return: waiting 28, moved 0\\.[0-9] m since"
	REJECT host "event lost|refused to the guest|went silent"
	REJECT guest "did not grant"
}
scn_own_ped_sits(){ VCONLY || return 0	# ... and a seated one stays seated (wait state 24)
	RUN -t 45 -d "host:test: task ped 3 s after its return" -h "COOP_SPAWNPED=+1000 COOP_PEDFLEE=+2500 COOP_PEDTASK=wait:24 COOP_AUDIT=1" -g "COOP_OWNPED=+4000 COOP_OWNHOLD=1 COOP_AUDIT=1"
	EXPECT host "test: civilian given its task: waiting 24"
	EXPECT guest "test: owned ped [0-9]+ walked 0\\.[0-9] m, waiting 24"
	EXPECT host "test: task ped 3 s after its return: waiting 24, moved 0\\.[0-9] m since"
	REJECT host "event lost|refused to the guest|went silent"
	REJECT guest "did not grant"
}
scn_vc_pop_far_same_island(){ VCONLY || return 0	# Vice City: the host in Ocean Beach, the guest in Vice Point, 900 m up the same island
	RUN -t 90 -h "COOP_QUIET=0 COOP_CLOCK=13 COOP_GOTO=street COOP_POPLOG=1" -g "COOP_QUIET=0 COOP_NOFOLLOW=1 COOP_POPLOG=1 COOP_STEPS=+3000:tp:450,300,12"
	EXPECT host "$POP_BOTH [0-9]{3,4} m apart, linked 1" 3
	POP_FLOORS host street; POP_FLOORS guest vicepoint 0
	REJECT host "CRASH|DESYNC"; REJECT guest "CRASH|DESYNC"
}
scn_vc_pop_cities_apart(){ VCONLY || return 0	# Vice City: the host in Ocean Beach (the east island), the guest on a Little Havana street (the mainland)
	RUN -t 90 -h "COOP_QUIET=0 COOP_CLOCK=13 COOP_GOTO=street COOP_POPLOG=1" -g "COOP_QUIET=0 COOP_NOFOLLOW=1 COOP_POPLOG=1 COOP_STEPS=+3000:tp:-833,-348,10.5"
	EXPECT host "$POP_BOTH [0-9]{4} m apart, linked 1" 3
	POP_FLOORS host street; POP_FLOORS guest havana 0
	REJECT host "CRASH|DESYNC"; REJECT guest "CRASH|DESYNC"
}
# ---- Vice City only (bikes and the player helis): under the III tree these pass at once
# Written 2026-11-16; each passed once on the Mac as a hand-run pair (the old Mac runner, full time, no -d), never under the suite runner or lag.
scn_vc_perks_guest(){ VCONLY || return 0	# an odd job's reward (more health, fireproof) given to the host's player reaches the guest's as state
	RUN -t 50 -d "guest:player perks from the host: max health 150" -h "COOP_STEPS=+4000:perk"
	EXPECT host "test: step perk: max health 150, fireproof"
	EXPECT guest "player perks from the host: max health 150 \\(was 100\\), max armour 100 \\(was 100\\), perks 0x[0-9a-f]*[13579bdf] "
	REJECT guest "DESYNC"
}
scn_vc_player_hidden(){ VCONLY || return 0	# SET_PLAYER_VISIBLE 0 then 1: the guest's player is hidden and shown with the host's
	RUN -t 50 -d "guest:script: the player is visible" -h "COOP_STEPS=+4000:hide:1;~3000:hide:0"
	EXPECT guest "script: the player is hidden"
	EXPECT guest "script: the player is visible"
}
scn_vc_tyre_host_bursts_guests(){ VCONLY || return 0	# a tyre of the car the guest drives bursts on the host's copy: the guest's own car loses it (its wheel record put it back before)
	RUN -t 70 -d "guest:tyre 0 of my car burst on the host: burst here" -h "COOP_STEPS=+3000:spawn:admiral:103,-833;~12000:bursttyre:0" -g "COOP_STEPS=+6000:enter"
	EXPECT host "tyre 0 of the car the guest drives burst here: told to the guest"
	EXPECT guest "tyre 0 of my car burst on the host: burst here"
}
scn_vc_tyre_bike_host_bursts_guests(){ VCONLY || return 0	# the same on a bike: CBike::m_wheelStatus rides the damage record (GameBikeWheels) and the burst goes to the guest's own bike
	RUN -t 70 -d "guest:tyre 0 of my car burst on the host: burst here" -h "COOP_STEPS=+3000:spawn:pcj600:103,-833;~12000:bursttyre:0" -g "COOP_STEPS=+6000:enter"
	EXPECT host "tyre 0 of the car the guest drives burst here: told to the guest"
	EXPECT guest "tyre 0 of my car burst on the host: burst here"
}
scn_vc_cheats_shared(){ VCONLY || return 0	# a cheat either player types runs in both games (EV_GAME 2); a cheat's car is the host's, beside whoever typed it
	RUN -t 60 -d "host:cheat car beside the guest;guest:the other player's cheat runs here" -h "COOP_STEPS=+9000:cheat:THUGSTOOLS" -g "COOP_STEPS=+4000:cheat:ASPIRINE;~2000:cheat:PANZER;~1500:cheat:pad=4413LDRULDRU"	# the last: the health cheat on a controller
	EXPECT guest "my cheat goes to the other player" 3
	EXPECT host "the other player's cheat runs here" 3
	EXPECT host "cheat car beside the guest"
	EXPECT guest "the other player's cheat runs here"
	EXPECT host "my cheat goes to the other player"
}
scn_vc_story_stats_guest(){ VCONLY || return 0	# the host's story stats (stores, assassinations, odd-job levels...) are what the guest's stats page shows (MiscGame.gameStats)
	RUN -t 50 -d "guest:the host's story stats are on my stats page: 0 properties, 7 stores, 3 assassinations, vigilante level 12" -h "COOP_STEPS=+5000:storystats"
	EXPECT guest "the host's story stats are on my stats page: 0 properties, 7 stores, 3 assassinations, vigilante level 12"
}
scn_vc_drunk_radar_guest(){ VCONLY || return 0	# SET_PLAYER_DRUNKENNESS and DISPLAY_RADAR 0 reach the guest
	RUN -t 50 -d "guest:script radar hidden for the guest" -h "COOP_STEPS=+4000:drunk:60"
	EXPECT guest "script drunkenness 60 for the guest"
	EXPECT guest "script radar hidden for the guest"
}
scn_vc_asset_shared(){ VCONLY || return 0	# an asset's revenue is one amount: the guest's copy shows the host's, the guest collects it, the host's is emptied and the wallet paid once
	RUN -t 45 -d "host:test: pickup type [0-9]+ quantity 5000 revenue 0 " -h "COOP_STEPS=+3000:asset:500;~14000:listpicks" -g "COOP_AUDIT=1 COOP_STEPS=+7000:listpicks;~1500:takeasset;~5000:listpicks"
	EXPECT guest "test: pickup type [0-9]+ quantity 5000 revenue 500 "
	EXPECT guest "asset revenue 500 collected here"
	EXPECT host "guest emptied pickup model"
	EXPECT host "wallet: guest \\+500"
	EXPECT host "test: pickup type [0-9]+ quantity 5000 revenue 0 "
}
scn_vc_forsale_price(){ VCONLY || return 0	# a property's price over 65,535 reaches the guest whole (16 bits wrapped it)
	RUN -t 40 -d "guest:test: pickup type [0-9]+ quantity" -h "COOP_STEPS=+3000:forsale:120000" -g "COOP_STEPS=+8000:listpicks"
	EXPECT guest "test: pickup type [0-9]+ quantity 120000 "
}
scn_vc_counters_guest(){ VCONLY || return 0	# the second and third on-screen counters reach the guest
	RUN -t 40 -d "guest:test: counter 3 offset" -h "COOP_STEPS=+3000:counters" -g "COOP_STEPS=+7000:listcounters"
	EXPECT guest "mission counter 2 at 27952 from host"
	EXPECT guest "test: counter 2 offset 27952 value 7"
	EXPECT guest "test: counter 3 offset 29764 value 3"
}
scn_vc_teargas_guest(){ VCONLY || return 0	# the guest's tear gas canister is shown on the host
	RUN -t 40 -d "host:guest's projectile type [0-9]+ in flight shown" -g "COOP_STEPS=+4000:proj:teargas"
	EXPECT guest "test: step proj: tear gas"
	EXPECT host "guest's projectile type [0-9]+ in flight shown"
}
scn_vc_detonator_own(){ VCONLY || return 0	# each player has a remote grenade lying; the guest's detonator sets off the guest's only
	RUN -t 45 -d "host:test: [0-9]+ remote grenades of mine lie here;guest:test: [0-9]+ remote grenades of mine lie here" -h "COOP_GOD=1 COOP_STEPS=+4000:proj:remote;~9000:listproj" -g "COOP_GOD=1 COOP_STEPS=+4000:proj:remote;~4000:detonate;~5000:listproj"
	EXPECT host "guest's projectile type [0-9]+ in flight shown"
	EXPECT host "guest's explosion type"	# the guest's own went off (its game's detonator; the press did not reach the host as an avatar shot in this run: "the guest used its detonator" was not printed)
	EXPECT host "test: 1 remote grenades of mine lie here"
	EXPECT guest "test: 0 remote grenades of mine lie here"
}
scn_vc_holdup_guest(){ VCONLY || return 0	# the guest raises a pistol at the host's player: the store hold-up test (CCoop::GuestTargets) says no before, yes while it aims
	RUN -t 40 -d "host:test: step holdup: the guest holds a gun on me: 1" -h "COOP_STEPS=+2000:holdup;~8000:holdup" -g "COOP_AIM=+5000"
	EXPECT host "test: step holdup: the guest holds a gun on me: 0"
	EXPECT host "test: step holdup: the guest holds a gun on me: 1"
}
scn_vc_script_events_guest(){ VCONLY || return 0	# what the script sets for the player's screen and pad, applied on the guest (the events themselves: test step cut)
	RUN -t 40 -d "guest:script freezes the player: 0" -h "COOP_STEPS=+3000:cut:91:5;~500:cut:94:1;~500:cut:98:0:1;~500:cut:102:1;~500:cut:103:0;~500:cut:96;~500:cut:94:0;~500:cut:98:0:0;~500:cut:102:0"
	EXPECT guest "script drunk input delay 5 for the guest"
	EXPECT guest "script stadium flag 1 for the guest"
	EXPECT guest "script security camera overlay 1 for the guest"
	EXPECT guest "script freezes the player: 1 for the guest"
	EXPECT guest "script: the player drowns in water 0 for the guest"
	EXPECT guest "script cancels my restart override"
}
scn_vc_car_flags_guest(){ VCONLY || return 0	# FREEZE_CAR_POSITION, SET_CAR_HEAVY and SET_CAN_BURST_CAR_TYRES on the car the guest drives reach its own copy
	RUN -t 45 -d "guest:script car flag 6 value 1" -h "COOP_STEPS=+3000:spawn:admiral:103,-833;~9000:cut:63:7:1;~500:cut:63:8:1;~500:cut:63:7:0;~500:cut:63:11:1;~500:cut:63:12;~500:cut:63:13:1;~500:cut:63:13:0;~500:cut:63:6:1" -g "COOP_STEPS=+6000:enter"
	EXPECT guest "script car flag 7 value 1 for the car the guest drives"
	EXPECT guest "script car flag 8 value 1 for the car the guest drives"
	EXPECT guest "script car flag 6 value 1 for the car the guest drives"
	EXPECT guest "script car flag 11 value 1 for the car the guest drives"	# SET_HELI_STABILISER, DISARM_CAR_BOMB, FREEZE_CAR_POSITION_AND_DONT_LOAD_COLLISION
	EXPECT guest "script car flag 12 value 0 for the car the guest drives"
	EXPECT guest "script car flag 13 value 0 for the car the guest drives"
}
scn_vc_tyre_guest_bursts_hosts(){ VCONLY || return 0	# a tyre the guest bursts on its copy of a host car bursts on the host (the host's wheel record put it back)
	RUN -t 40 -d "host:guest burst tyre 1 of car" -h "COOP_STEPS=+3000:spawn:admiral:103,-833" -g "COOP_STEPS=+8000:gbursttyre:1"
	EXPECT guest "tyre 1 of mirror car [0-9]+ burst here: told to the host"
	EXPECT host "guest burst tyre 1 of car"
}
scn_vc_mall_colours_guest(){ VCONLY || return 0	# the guest alone in the mall gets the mall's colours (the script sets them for the host only)
	RUN -t 40 -d "guest:area 4: its own colours 5" -g "COOP_TELEPORT=449.7,990,18.6,0 COOP_WALK=+4000"
	EXPECT guest "door: into mall \\(area 0 -> 4\\)"
	EXPECT guest "area 4: its own colours 5 \\(the host is elsewhere\\)"
}
scn_vc_mall_door_host_near(){ VCONLY || return 0	# the guest walks into the mall with the host standing by the door outside: it keeps the mall's area (the walk through the door read as a warp beside the host and the guest took the host's area, the street drawn around it inside)
	RUN -t 40 -d "guest:door: 2 s later in area" -h "COOP_AUDIT=1 COOP_TELEPORT=451,990,17,0 COOP_WALK=+4000" -g "COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_TELEPORT=449.7,990,18.6,0 COOP_WALK=+4000"
	EXPECT guest "door: into mall \\(area 0 -> 4\\)"
	EXPECT guest "door: 2 s later in area 4 .*floor of area 4"
	REJECT guest "area 4 -> 0"
}
scn_follower_nearer(){ VCONLY || return 0	# a ped in the host's group (Mercedes in The Party) follows the nearer player: the host walks 40 m off, the guest stands by her; then the host comes back and the guest walks off
	RUN -t 60 -d "host:group: ped [0-9]+ \\(model 9\\) now follows the host" -h "COOP_GOTO=flat COOP_STEPS=+2000:spawnped:9;~1000:leader:m=9;~3000:tp:95,-800,-100;~8000:tp:101,-846,-100" -g "COOP_GOTO=flat,6,-3 COOP_STEPS=+18000:tp:101,-885,-100"
	EXPECT host "test: step leader: ped [0-9]+ follows the host"
	EXPECT host "group: ped [0-9]+ \\(model 9\\) now follows the guest's stand-in"
}
scn_blips_short_range(){	# the shop and garage icons are short range (shown only when near): the guest's copies stay so, every icon sat on its radar edge
	VCONLY || return 0
	RUN -t 40 -d "host:test: blip;guest:test: blip" -h "COOP_LISTBLIPS=+8000" -g "COOP_LISTBLIPS=+9000"
	EXPECT host "test: blip [0-9]+ .* short$"
	EXPECT guest "test: blip [0-9]+ .* short$"
}
scn_bike_guest_rides(){	# the guest rides a pcj600 for 10 s: the host places its copy from the guest's state, the bike leans there
	VCONLY || return 0
	RUN -t 50 -d "host:guest car placed from its state#8" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=pcj600 COOP_SPAWNAT=1300,-868,15,0 COOP_AUDIT=1" -g "COOP_ENTERCAR=+5000 COOP_DRIVE=1 COOP_DRIVEFROM=+9000 COOP_AUDIT=1"
	EXPECT host "guest took seat 0 of vehicle"
	EXPECT host "guest car placed from its state" 5
	EXPECT host "guest bike lean [-0-9.]+ wheel"
	REJECT host "guest left vehicle|DESYNC"
	REJECT guest "DESYNC"
}
scn_bike_host_rides(){	# the host rides a pcj600: mirrored on the guest, leaning
	VCONLY || return 0
	RUN -t 50 -d "guest:guest sees car pcj600 at .*driver player;guest:mirror bike lean#5" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=pcj600 COOP_SPAWNAT=1300,-868,15,0 COOP_HOSTWALK=+5000 COOP_FREECONTROLS=1 COOP_HOSTGAS=+14000 COOP_HOSTSTEER=sine,30 COOP_AUDIT=1" -g "COOP_AUDIT=1"
	EXPECT host "host in vehicle [0-9]+: driver 1"
	EXPECT guest "guest sees car pcj600 at .*driver player"
	EXPECT guest "mirror bike lean [-0-9.]+ drawn [-0-9.]+ wheel" 5
	REJECT guest "DESYNC"
}
scn_bike_lean_host(){	# the host rides a bike in turns with the guest pillion: both riders lean with the bike on both screens (2026-11-03)
	VCONLY || return 0
	RUN -t 40 -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=pcj600 COOP_SPAWNAT=1300,-868,15,0 COOP_HOSTWALK=+5000 COOP_FREECONTROLS=1 COOP_HOSTGAS=+14000 COOP_HOSTSTEER=sine,60 COOP_AUDIT=1 $(SHOT host +17000,10,12)" -g "COOP_REALENTER=+9000 COOP_KEY=1 COOP_KEYSIDE=here COOP_AUDIT=1 $(SHOT guest +17000,10,12)"
	EXPECT host "guest took seat 1 of vehicle"
	EXPECT guest "bike rider pillion me: lean -?0\.[2-9]"
	REJECT host "drawn off the bike's lean"
	REJECT guest "drawn off the bike's lean"
}
scn_bike_lean_guest(){	# the guest rides a bike in turns with the host pillion: both riders lean with the bike on both screens (2026-11-03)
	VCONLY || return 0
	RUN -t 40 -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=pcj600 COOP_SPAWNAT=1300,-868,15,0 COOP_HOSTENTER=+8000 COOP_FREECONTROLS=1 COOP_AUDIT=1" -g "COOP_ENTERCAR=+5000 COOP_DRIVE=1 COOP_DRIVEFROM=+11000 COOP_DRIVESTEER=60 COOP_AUDIT=1"
	EXPECT host "bike rider pillion me: lean -?0\.[1-9]"
	REJECT host "drawn off the bike's lean"
	REJECT guest "drawn off the bike's lean"
}
scn_bike_passenger(){	# one rides pillion, the other drives, both ways: nobody is put out, the seats are right
	VCONLY || return 0
	RUN -t 50 -d "host:guest took seat 1 of vehicle" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=pcj600 COOP_SPAWNAT=1300,-868,15,0 COOP_HOSTWALK=+5000 COOP_FREECONTROLS=1 COOP_HOSTGAS=+10000 COOP_AUDIT=1" -g "COOP_REALENTER=+9000 COOP_KEY=1 COOP_KEYSIDE=here COOP_AUDIT=1"
	EXPECT host "guest took seat 1 of vehicle"
	REJECT host "guest left vehicle|seated avatar adrift"
	REJECT guest "DESYNC"
	RUN -t 50 -d "guest:avatar sits|host:host vehicle [0-9]+ seat 1" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=pcj600 COOP_SPAWNAT=1300,-868,15,0 COOP_HOSTENTER=+8000 COOP_FREECONTROLS=1 COOP_AUDIT=1" -g "COOP_ENTERCAR=+5000 COOP_DRIVE=1 COOP_DRIVEFROM=+9000 COOP_AUDIT=1"
	EXPECT host "host vehicle [0-9]+ seat 1"
	REJECT host "guest left vehicle|seated avatar adrift"
	REJECT guest "DESYNC"
}
scn_bike_pillion_aim(){	# the guest rides pillion with an uzi and aims 60 degrees left and fires: its torso turns, the host's avatar copies the aim, the shots fly past both bikes' riders
	VCONLY || return 0
	RUN -t 50 -d "host:avatar shot passes#3;guest:pillion gun lines up;host:pillion gun lines up" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=pcj600 COOP_SPAWNAT=1300,-868,15,0 COOP_HOSTWALK=+5000 COOP_FREECONTROLS=1 COOP_AUDIT=1" -g "COOP_REALENTER=+9000 COOP_KEY=1 COOP_KEYSIDE=here COOP_GIVEWEAPON=+1000 COOP_PILLIONAIM=60 COOP_PILLIONFIRE=1 COOP_AUDIT=1"
	EXPECT guest "pillion aim on: 60 degrees off the nose"
	EXPECT host "avatar shot passes"
	EXPECT guest "pillion gun lines up with the aim \\(local\\)"
	EXPECT host "pillion gun lines up with the aim \\(avatar\\)"
	REJECT host "guest left vehicle|seated avatar adrift"
	REJECT guest "DESYNC|guest left vehicle"
}
scn_bike_exit_host(){	# the host gets on a parked pcj600 and off again: its avatar on the guest steps off beside the bike, never over it (hand test 2026-11-07)
	VCONLY || return 0
	RUN -t 45 -d "guest:exit pose avatar: .* moved (0\\.[4-9]|[1-9])" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=pcj600 COOP_SPAWNAT=1300,-868,15,0 COOP_HOSTWALK=+5000 COOP_HOSTEXIT=+12000 COOP_AUDIT=1 $(SHOT host +11800,3,30)" -g "COOP_TELEPORT=1305,-866.5,15,90 COOP_AUDIT=1 $(SHOT guest +11900,2,40)"
	EXPECT guest "avatar out at wall"
	EXPECT guest "exit pose avatar: .* moved (0\\.[4-9]|[1-9])"	# it steps off sideways as the host does (it stood on the seat spot: the host re-seated its own rider every frame)
	EXPECT host "exit pose player: .* moved (0\\.[4-9]|[1-9])"
}
scn_bike_pickup_guest(){	# the guest gets on a pcj600 lying on its side: it lifts the bike with the pick-up anim on both screens, the bike stands up as it does (hand test 2026-11-07: no anim, the bike stayed down)
	VCONLY || return 0
	RUN -t 45 -h "COOP_GOTO=flat COOP_SPAWNCAR=+2000 COOP_SPAWNMODEL=pcj600 COOP_BIKEFALL=+3000 COOP_BIKELOG=1 COOP_AUDIT=1" -g "COOP_GOTO=flat,-2,7 COOP_REALENTER=+8000 COOP_KEY=1 COOP_KEYSIDE=here COOP_BIKELOG=1 COOP_AUDIT=1"
	EXPECT host "the avatar lifts bike"
	EXPECT guest "bikelog: bike up.z 0\.[6-9][0-9] .*; me state 58 "	# upright while still getting on: the host's lift reaches the mirror
	EXPECT host "guest took seat 0 of vehicle"
}
scn_bike_knockoff_guest(){	# the guest rides into a parked car at speed: thrown off, the avatar leaves the bike on the host, no death, no heal
	VCONLY || return 0
	RUN -t 60 -d "host:avatar out at wall" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=pcj600 COOP_SPAWNAT=1300,-868,15,0 COOP_SPAWNAT2=1294,-840,15,0 COOP_SPAWNMODEL2=admiral COOP_AUDIT=1" -g "COOP_ENTERCAR=+5000 COOP_DRIVE=1 COOP_DRIVESTEER=0 COOP_DRIVEFROM=+8000 COOP_AUDIT=1"
	EXPECT guest "knocked off|player out at wall"
	EXPECT host "avatar out at wall"
	REJECT host "seated avatar adrift|guest respawned|the guest is dead"
}
_vc_bike_pcj="COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=pcj600 COOP_SPAWNAT=1300,-868,15,0 COOP_ENTERMODEL=pcj600 COOP_AUDIT=1"
scn_pillion_blast_seated(){	# the guest got off the pillion and sits in a car far away when the bike blows up: it lives (hand test 2026-12-27)
	VCONLY || return 0
	RUN -t 50 -d "host:test: endA;guest:test: endA" -h "$_vc_bike_pcj COOP_SPAWNAT2=95,-768,11,0 COOP_SPAWNMODEL2=admiral COOP_HOSTWALK=+4000 COOP_BLOWCAR=+23000 COOP_STEPS=+17000:exit;~3000:tp:95,-873,-100;+28000:say:endA" -g "COOP_REALENTER=+8000 COOP_KEY=1 COOP_KEYSIDE=here COOP_AUDIT=1 COOP_STEPS=+13500:exit;~2500:tp:98,-768,-100;~2500:enter:0;+28000:say:endA"
	EXPECT host "guest took seat 1 of vehicle"
	EXPECT host "guest took seat 0 of vehicle"
	EXPECT host "test: car blown up"
	REJECT host "guest.s avatar died"
	REJECT guest "killed in the host.s world"
	REJECT guest "DESYNC"
}
scn_pillion_blast_on(){	# the guest really sits on the pillion when the bike blows up: it dies
	VCONLY || return 0
	RUN -t 40 -d "host:test: endA;guest:test: endA" -h "$_vc_bike_pcj COOP_HOSTWALK=+4000 COOP_BLOWCAR=+14000 COOP_STEPS=+19000:say:endA" -g "COOP_REALENTER=+8000 COOP_KEY=1 COOP_KEYSIDE=here COOP_AUDIT=1 COOP_STEPS=+19000:say:endA"
	EXPECT host "guest took seat 1 of vehicle"
	EXPECT host "guest.s avatar died"
	EXPECT guest "killed in the host.s world"
}
scn_bike_steal_throttle(){	# the host takes the guest's bike while the guest holds the throttle: the guest gets off, the host stays on
	VCONLY || return 0
	RUN -t 45 -d "host:test: endB;guest:test: endB" -h "$_vc_bike_pcj COOP_STEPS=+9000:toother:1.3,0;~2000:say:KEY;~20:key:triangle:2500;~500:cue:1;+27000:say:endB" -g "COOP_REALENTER=+3000 COOP_KEY=1 COOP_KEYSIDE=here COOP_AUDIT=1 COOP_STEPS=@cue:1:drive:6000:100;+27000:say:endB"
	EXPECT host "guest took seat 0 of vehicle"
	EXPECT host "key held: stealing"
	EXPECT guest "pulled out of the vehicle by the host"
	REJECT guest "still in vehicle"
	REJECT guest "DESYNC"
}
scn_bike_steal(){	# the enter key held on a bike the other player rides: the rider is pulled off, the thief sits
	VCONLY || return 0
	RUN -t 55 -d "guest:steal: seated as driver;host:took seat 0 of vehicle" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=pcj600 COOP_SPAWNAT=1300,-868,15,0 COOP_HOSTWALK=+5000" -g "COOP_REALENTER=+10000 COOP_KEY=1 COOP_KEYSIDE=here COOP_HOLD=1"
	EXPECT guest "steal: seated as driver"
	EXPECT host "guest took seat 0 of vehicle"
	REJECT guest "DESYNC"
}
scn_heli_guest_flies(){	# the guest lifts a sparrow with the throttle: the host's copy follows it up, nothing drops through the ground
	VCONLY || return 0
	CPUS 6	# the rotor spins up per frame: at -j 8 the games ran too slowly to lift off within the time
	RUN -t 150 -d "host:guest vehicle at .* z (2[2-9]|[3-9][0-9])\\.;guest:own car up [0-9.]+ health [0-9]+ at [-0-9.]+ [-0-9.]+ (2[2-9]|[3-9][0-9])\\." -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=sparrow COOP_SPAWNAT=1300,-868,15,0 COOP_AUDIT=1" -g "COOP_ENTERCAR=+4000 COOP_ENTERMODEL=sparrow COOP_DRIVE=1 COOP_DRIVESTEER=0 COOP_DRIVEFROM=+8000 COOP_AUDIT=1"
	EXPECT guest "test: guest entered mirror vehicle"
	EXPECT host "guest vehicle at .* z (2[2-9]|[3-9][0-9])\."
	NEARCMP host "guest vehicle at [-0-9. ]+ z ([0-9.]+)" guest "own car up [0-9.]+ health [0-9]+ at [-0-9.]+ [-0-9.]+ ([0-9.]+)" 3.0
	REJECT guest "snapped|DESYNC"
}
scn_heli_host_flies(){	# the host lifts a sparrow: the guest's mirror follows it up
	VCONLY || return 0
	CPUS 6	# the rotor spins up per frame: at -j 8 the games ran too slowly to lift off within the time
	RUN -t 150 -d "guest:guest sees car sparrow at [-0-9]+ [-0-9]+ (1[8-9]|[2-9][0-9])" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=sparrow COOP_SPAWNAT=1300,-868,15,0 COOP_HOSTWALK=+4000 COOP_FREECONTROLS=1 COOP_HOSTGAS=+30000 COOP_AUDIT=1" -g "COOP_AUDIT=1"
	EXPECT host "host in vehicle [0-9]+: driver 1"
	EXPECT guest "guest sees car sparrow at [-0-9]+ [-0-9]+ (1[8-9]|[2-9][0-9])"
	REJECT guest "DESYNC"
}
scn_mall_guest(){	# the guest runs into the mall's north door on its own game (the script's door warp counted the guest and threw it back out): inside, area 4, and it stays; $1084 left 0 as in normal play (the door opens by the guest standing in its zone, BEACH3)
	VCONLY || return 0
	RUN -t 40 -d "guest:door: into mall" -g "COOP_TELEPORT=449.7,990,18.6,0 COOP_WALK=+4000"
	EXPECT guest "door: into mall \\(area 0 -> 4\\)"
	REJECT guest "door: out of"
	REJECT guest "area 4 -> 0"
}
scn_shop_guest(){	# the guest steps on Ammu-Nation's marker (AMMU1, beach): the shop's visit runs as the guest (its camera, menu keys, weapon; the shared wallet pays), cross buys, triangle leaves and gives its controls back
	VCONLY || return 0
	RUN -t 60 -d "host:shop ammu1: the guest.s visit ended" -h "COOP_QUIET=0 COOP_TELEPORT=-60,-1474,10,0" -g "COOP_QUIET=0 COOP_GIVEMONEY=20000 COOP_GIVEMONEY_AT=100 COOP_TELEPORT=-63.4,-1471.8,10,0 COOP_STEPS=+4000:tp:-63.4,-1481.8,9.4,180;~6000:cross:300;~4000:key:triangle:500"	# a jump of 20 m or more holds main-script checks until the guest moved 3 m: in by a short step
	EXPECT host "shop ammu1: the guest stepped on its marker"
	EXPECT guest "script weapon .* for the guest: given"
	EXPECT host "shop ammu1: the guest.s visit ended"
	REJECT host "controls held|the host's controls"
}
scn_shop_host(){	# the host shops at Ammu-Nation (AMMU1) with the guest beside it: the shop's camera, texts and the weapon the host buys are the host's alone
	VCONLY || return 0
	RUN -t 60 -d "host:test: step 2" -h "COOP_QUIET=0 COOP_GIVEMONEY=20000 COOP_TELEPORT=-63.4,-1471.8,10,0 COOP_STEPS=+4000:tp:-63.4,-1481.8,9.4,180;~6000:cross:300;~4000:key:triangle:500" -g "COOP_QUIET=0 COOP_TELEPORT=-60,-1474,10,0"
	REJECT guest "script weapon|script armour|script ammo"
	REJECT guest "controls held by the host"
	REJECT guest "cutscene replay [0-9]+: type 45 "	# the shop camera's interpolation (its fixed camera, 35/36, also comes once from the skipped intro)
	REJECT host "shop ammu1: the guest"
}
scn_shop_guest_mall(){	# the guest alone in the mall at Ammu-Nation's marker (AMMU2), the host in the beach Ammu-Nation (both shops at once: each on its own copy of their globals, or they deleted each other's keeper and guns): the shop runs for it though the host never entered the mall ($1003 is the host's door script's), the keeper is made and the visit is the guest's
	VCONLY || return 0
	RUN -t 110 -d "host:shop ammu2: the guest stepped on its marker" -h "COOP_AUTO_AFTER=40000 COOP_TELEPORT=-61,-1471.5,10.5,180 COOP_TELEPORT_AT=200" -g "COOP_TELEPORT=449.7,990,18.6,0 COOP_WALK=+4000 COOP_TELEPORT2=364.9,1044,18.2,0 COOP_TELEPORT2_AT=+12000 COOP_STEPS=+16000:tp:364.9,1050,18.2,0;~5000:tp:364.9,1055.7,18.2,0"	# a teleport holds main-script checks until the guest moved 3 m: 6 m to beside the marker (drawn there for 5 s), then onto it
	EXPECT guest "door: into mall \\(area 0 -> 4\\)"
	EXPECT host "shop ammu2: the guest stepped on its marker"
	EXPECT host "shop ammu[23]: its first copy starts unmade"	# the host links after its beach shop made the keeper: the other Ammu-Nations' copies named it and the mall one's setup deleted it (hand test 2026-11-08)
	REJECT host "shop ammu1: its marker is not drawn"	# the beach keeper alive (the marker waits for it)
	REJECT host "shop .*: made \\(keeper none"	# a shop that took its copy after another changed the globals lost its own keeper's handle: no marker (hand test 2026-11-08)
	EXPECT host "shop ammu1: its marker is drawn"
	REJECT guest "locate marker for .* drawn at"	# a draw-list slot that held the beach shop's marker drew the mall one there (hand test 2026-11-08: no mall markers until a visit)
	EXPECT guest "locate marker at 365 1056 18 in the host's draws"
}
scn_shop_guest_hard(){	# the guest in the mall's hardware store (HARD2): leaving puts it back on the marker; it steps off and on again, leaves at once, and once more (hand test 2026-11-08: the marker did not come back after a short visit)
	VCONLY || return 0
	RUN -t 100 -d "host:shop hard2: the guest stepped on its marker#3" -h "COOP_QUIET=0 COOP_TELEPORT=-61,-1471.5,10.5,180" -g "COOP_QUIET=0 COOP_GIVEMONEY=20000 COOP_TELEPORT=449.7,990,18.6,0 COOP_WALK=+4000 COOP_TELEPORT2=364.9,1074,18.2,0 COOP_TELEPORT2_AT=+12000 COOP_STEPS=+16000:tp:364.9,1078,18,0;~6000:key:triangle:500;~4000:tp:364.9,1074,18.2,0;~3000:tp:364.9,1078,18,0;~1700:key:triangle:300;~3000:tp:366,1083,18.2,0;~3000:tp:364.9,1078,18,0"
	EXPECT host "shop hard2: the guest's visit ended" 2
	EXPECT host "shop hard2: the guest stepped on its marker" 3
}
scn_mall_guest_peds(){	# the guest inside the mall at 13:00, the host outside its door: the host's pass around the guest makes the mall's shoppers (hand test 2026-11-07: interior peds only came with the host),
	VCONLY || return 0	# at most 40 there (at the density 2.4 the mall held 96, the guest's ped pool filled and its game crashed)
	RUN -t 90 -h "COOP_QUIET=0 COOP_CLOCK=13 COOP_SETGLOBAL=1084:1 COOP_POPLOG=1 COOP_TELEPORT=455,975,18,0" -g "COOP_QUIET=0 COOP_AUDIT=1 COOP_TELEPORT=449.7,990,18.6,0 COOP_WALK=+4000 COOP_TELEPORT2=410,1120,19.5,0 COOP_TELEPORT2_AT=+15000"
	EXPECT guest "door: into mall \\(area 0 -> 4\\)"
	EXPECT host "pop: .*guest 60 m (1[2-9]|2[0-9]|3[0-9]|4[0-6]),.*players [0-9]{3,} m apart, linked 1"	# the game's own interior cap (24 within 120 m) leaves about 15 within 60 m; 10-11 (the street outside) before the paths were on; counted once the guest is deep inside (by the door the host's street counts too)
	EXPECT host "pop: peds on foot within 60 m of the guest by type.* 5:[1-9]"	# shoppers (at night the mall's group is all criminals, VC's own pedgrp.dat)
	REJECT host "pop: .*guest 60 m (4[7-9]|[5-9][0-9]|1[0-9][0-9]),.*players [0-9]{3,} m apart"
	REJECT guest "no room for a mirror ped"
}
scn_mall_guest_car(){	# the guest inside the mall, the host far outside: the mall's Infernus (car generator 386 1227 19.4, always on) is made by the host's pass around the guest and reaches the guest
	VCONLY || return 0
	RUN -t 60 -h "COOP_QUIET=0 COOP_SETGLOBAL=1084:1 COOP_POPLOG=1" -g "COOP_QUIET=0 COOP_AUDIT=1 COOP_TELEPORT=449.7,990,18.6,0 COOP_WALK=+4000 COOP_TELEPORT2=400,1180,19.5,0 COOP_TELEPORT2_AT=+15000"
	EXPECT guest "door: into mall \\(area 0 -> 4\\)"
	EXPECT host "car generator at 386 1227 19: model 141 loaded 1, pass 1, area 4"	# never before: the pass only ran the even-numbered generators
}
scn_mall_host_peds(){	# the host inside the mall, the guest far outside: the pass around the guest switches the mall's ped paths off for its own area and back on, the host's shoppers stay
	VCONLY || return 0
	RUN -t 45 -h "COOP_QUIET=0 COOP_SETGLOBAL=1084:1 COOP_POPLOG=1 COOP_TELEPORT=449.7,990,18.6,0 COOP_WALK=+4000" -g "COOP_QUIET=0"
	EXPECT host "pop: .*host 60 m (1[5-9]|[2-9][0-9]).*linked 1"
}
scn_mall_guest_out(){	# the guest walks out of the mall's north door on its own game: outside, area 0, the street's buildings streamed in round it (hand test 2026-11-07: it did not really leave)
	VCONLY || return 0
	RUN -t 40 -d "guest:door: 2 s later in area 0" -h "COOP_SETGLOBAL=1084:1" -g "COOP_TELEPORT=449.7,990,18.6,0 COOP_WALK=+4000 COOP_TELEPORT2=448.3,1010,19.5,180 COOP_TELEPORT2_AT=+8000 COOP_WALK2=+9000 COOP_AUDIT=1"
	EXPECT guest "door: out of mall \\(area 4 -> 0\\)"
	EXPECT guest "door: 2 s later in area 0 at .*, floor of area 0, ([2-9][0-9]|[0-9]{3,}) buildings drawn"
	REJECT guest "^\\[COOP\\] area 0 -> 4"
}
scn_mall_guest_out_host_in(){	# the guest walks out of the mall while the host stays inside by the door: the guest stays outside, in area 0; the host's door fades stay on its screen, the guest fades at its own door
	VCONLY || return 0
	RUN -t 50 -d "guest:door: 2 s later in area 0" -h "COOP_AUDIT=1 COOP_SETGLOBAL=1084:1 COOP_TELEPORT=448.8,990,18.3,0 COOP_WALK=+2500 COOP_TELEPORT2=443,1012,19.5,0 COOP_TELEPORT2_AT=+9000" -g "COOP_TELEPORT2=448.3,1010,19.5,180 COOP_TELEPORT2_AT=+10000 COOP_WALK2=+11000 COOP_AUDIT=1"
	EXPECT host "door|area 4"
	EXPECT guest "door: out of mall \\(area 4 -> 0\\)"
	EXPECT guest "door: 2 s later in area 0 at .*, floor of area 0"
	EXPECT host "fade on the host.s screen only"
	REJECT guest "fade (in|out) from the host"
}
scn_strip_guest_out_mission(){	# the guest walks out of the Pole Position club while the host is on a mission ($313): the way out stays open (it took the way in's mission check too and never let the guest out, hand test 2026-11-07)
	VCONLY || return 0
	RUN -t 40 -d "guest:door: 2 s later in area 0" -h "COOP_SETGLOBAL=1084:1,999:1,313:1" -g "COOP_TELEPORT=84,-1452,10.5,220 COOP_TELEPORT2=90.5,-1459.5,10.5,205 COOP_TELEPORT2_AT=+6000 COOP_WALK2=+7000 COOP_AUDIT=1"
	EXPECT guest "^\\[COOP\\] area 0 -> 5"
	EXPECT guest "door: out of strip club \\(area 5 -> 0\\)"
	EXPECT guest "door: 2 s later in area 0 at .*, floor of area (0|13)"
}
scn_club_guest(){	# the guest walks into the Malibu alone: the host makes the club's crowd (the door script makes it only for the host player: no dancers, hand test 2026-11-08) and removes it when the guest walks out
	VCONLY || return 0
	RUN -t 50 -d "host:club crowd for the guest removed" -g "COOP_TELEPORT=493.1,-80.5,10.5,40 COOP_WALK=+4000 COOP_TELEPORT2=487.5,-74.3,10.5,220 COOP_TELEPORT2_AT=+16000 COOP_WALK2=+17000"
	EXPECT guest "door: into malibu \\(area 0 -> 17\\)"
	EXPECT host "club crowd for the guest made: 3[0-5] peds"
	EXPECT host "club crowd for the guest removed: the guest left the club"
	EXPECT guest "club: ([2-9][0-9]) of [0-9]+ peds on the floor dance"	# the copies dance too (their STRIP anims were never sent)
}
scn_hotel_guest_out(){	# the same through the Ocean View hotel's door (its ways in and out overlap: the area decides)
	VCONLY || return 0
	RUN -t 40 -d "guest:door: 2 s later in area 0" -h "COOP_SETGLOBAL=1084:1" -g "COOP_TELEPORT=238,-1277.3,11,90 COOP_WALK=+4000 COOP_TELEPORT2=223,-1277.3,12,270 COOP_TELEPORT2_AT=+8000 COOP_WALK2=+9000 COOP_AUDIT=1"
	EXPECT guest "door: into hotel \\(area 0 -> 1\\)"
	EXPECT guest "door: out of hotel \\(area 1 -> 0\\)"
	EXPECT guest "door: 2 s later in area 0 at .*, floor of area (0|13), ([2-9][0-9]|[0-9]{3,}) buildings drawn"
	REJECT guest "^\\[COOP\\] area 0 -> 1"
}
scn_cell_guest(){ VCONLY || return 0	# Tommy's cellphone rings (The Party done: $225) with the host 6 m away; the guest answers: the guest's player holds the phone, the call's lines are the guest's screen alone, the host hears it positional
	RUN -t 120 -d "guest:cellphone: the guest's call ends" -h "COOP_SETGLOBAL=225:1" -g "COOP_ANSWERCELL=1"
	EXPECT guest "test: answer key pressed"
	EXPECT host "cellphone: the guest presses answer"
	EXPECT host "cellphone: the guest answers"
	EXPECT guest "cellphone: the guest's call begins"
	EXPECT guest "cellphone: the guest's call ends"
	REJECT host "cellphone: the host answers"
}
scn_rc_both(){ VCONLY || return 0	# the script gives the host an RC helicopter: the guest gets its own, flies it on its game; both climb, each sees the other's (the host's copy of the guest's is placed from its state)
	RUN -f -t 60 -d "host:test: RC car [0-9]+ at .* (1[5-9]|[2-9][0-9])\\.[0-9] status#3;guest:test: RC car [0-9]+ at .* (1[5-9]|[2-9][0-9])\\.[0-9] status#3" -h "COOP_RCGIVE=+4000 COOP_RCFLY=+4500 COOP_RCFLYTO=18 COOP_AUDIT=1" -g "COOP_RCFLY=+4500 COOP_RCFLYTO=18 COOP_AUDIT=1"
	EXPECT host "RC car [0-9]+ \\(model [0-9]+\\) made for the guest"
	EXPECT guest "script gave me an RC car"
	EXPECT host "owner: car [0-9]+ \\(model [0-9]+, made by 2\\) -> guest \\(requested\\)"
	EXPECT guest "my RC car: [0-9]+"
	EXPECT host "test: RC car [0-9]+ \\(mine\\) at .* (1[5-9]|[2-9][0-9])\\.[0-9] status"
	EXPECT guest "test: RC car [0-9]+ \\(mine\\) at .* (1[5-9]|[2-9][0-9])\\.[0-9] status"
	EXPECT host "test: RC car [0-9]+ at .* (1[5-9]|[2-9][0-9])\\.[0-9] status"	# the guest's, placed from its state
	EXPECT guest "test: RC car [0-9]+ at .* (1[5-9]|[2-9][0-9])\\.[0-9] status"	# the host's mirror
	REJECT host "refused to the guest"
	grep -aq "the connection stalled" "$(LOG host)" "$(LOG guest)" || REJECT host "went silent"	# a game that stood still for a second (four pairs at once) loses the car by the rule; the lines above still want the guest's RC seen climbing
	REJECT guest "did not grant|is gone"
}
scn_clothes_host(){ VCONLY || return 0	# the host takes Rafael's clothes (COOP_CLOTHESSHOPS opens it as The Party does): its outfit alone changes, its screen alone shows "Clean Clothes!!" (hand test 2026-11-07)
	RUN -t 60 -d "host:help text for [0-9]: (Clean Clothes|When a Clothes Pickup)" -h "COOP_CLOTHESSHOPS=1 COOP_TELEPORT=97.5,-1133.6,10.4 COOP_TELEPORT_AT=+3000" -g "COOP_AUDIT=1"
	EXPECT host "clothes pickup taken by the host: its outfit only"
	EXPECT host "help text for 1: (Clean Clothes|When a Clothes Pickup)"
	REJECT host "help text for [02]: (Clean Clothes|When a Clothes Pickup)|cutscene event [0-9]+: type 15 a 0 id 0 name player2"
}
# Demolition Man (TEX_3, script 19): the host's script gives the host an RC helicopter with four bombs to carry to targets; the guest has its own RC (RcGive), picks bomb 1 up (state 9 on the host: the script's pick-up skips it) and drops it
# above the first target (the host sets state 2 and drops the object; the script scores it as its own: $3396 = 1).
scn_rc_rotor_guest(){ VCONLY || return 0	# the guest's RC rotor knocks and kills the host's peds as the host's own does (the host runs the blades of its copy; the guest's copies of the peds are mirrors): the RC put down on worker $3311 at 121.4,-371.6,7.6
	RUN -t 120 -d "guest:my RC car hits host ped#2" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:229,-340,-100;~500:cue:1;~3000:launch:19;\$3457>=1:tp:228,-348,-100;~800:enter:0:wait" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_RCBOMB=+1000 COOP_RCBOMB_DROP=121.4,-371.6,8.2 COOP_RCBOMB_LIFT=120 COOP_RCBOMB_PEDS=116.2,-348.2,16.8;160.1,-356.3,16.9;117.5,-348.1,16.8 COOP_STEPS=@cue:1:tp:231,-338,-100"
	EXPECT host "the guest.s RC rotor hits ped|guest hit applied to ped" 2
	EXPECT guest "my RC car hits host ped [0-9]+ .weapon [0-9]+" 2
	REJECT host "refused to the guest"
}
scn_rc_wreck_guest(){ VCONLY || return 0	# the guest's RC wrecked fails Demolition Man as the host's does (IS_CAR_DEAD on the host's RC reads the guest's too: TEX3_18): a worker's hit of 2000 on the host's copy
	RUN -t 120 -d "host:the host.s RC car taken" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_RCHIT=+1000 COOP_RCHIT_DMG=2000 COOP_STEPS=+1000:tp:229,-340,-100;~500:cue:1;~3000:launch:19;\$3457>=1:tp:228,-348,-100;~800:enter:0:wait" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_RCBOMB=+1000 COOP_RCBOMB_DROP=121.4,-371.6,8.2 COOP_RCBOMB_LIFT=120 COOP_STEPS=@cue:1:tp:231,-338,-100"
	EXPECT guest "my RC car hit on the host for 2000"
	EXPECT host "the guest.s RC car is wrecked: the host.s reads dead"
	EXPECT host "the host.s RC car taken"
}
scn_rc_workers_run_guest(){ VCONLY || return 0	# SERG3's workers run to the guest's RC put down 5 m beside them: the guest's copies run all the way in (stopped on the host while the run still carried them 1.5 m, they slid there)
	RUN -t 120 -d "guest:test: RC car onto the ped near 118 -348 17#1" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:229,-340,-100;~500:cue:1;~3000:launch:19;\$3457>=1:tp:228,-348,-100;~800:enter:0:wait" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_WORKERANIMS=1 COOP_RCBOMB=+1000 COOP_RCBOMB_DROP=121.4,-371.6,8.2 COOP_RCBOMB_LIFT=120 COOP_RCBOMB_PEDS=121.4,-371.6,7.6;160.1,-375.8,7.6;117.5,-348.1,16.8 COOP_RCBOMB_PEDOFS=5,0,0.5 COOP_STEPS=@cue:1:tp:231,-338,-100"
	EXPECT guest "workeranims guest ped [0-9]+ state [0-9]+ move 4 .*38/1@1.00" 3
	REJECT guest "workeranims guest ped [0-9]+ slides"
}
scn_rc_workers_guest(){ VCONLY || return 0	# SERG3's workers go for the guest's RC in their boxes, as the script sends them for the host's (worker $3311 with a hammer at 121.4,-371.6,7.6, box 7,7,6; COOP_RCHIT: a hammer hit on the host's copy reaches the guest)
	RUN -t 200 -d "guest:my RC car hit on the host for;guest:plays weapon anim;host:RC worker 3311 goes for the guest.s RC" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=3426 COOP_RCHIT=+1000 COOP_STEPS=+1000:tp:229,-340,-100;~500:cue:1;~3000:launch:19;\$3457>=1:tp:228,-348,-100;~800:enter:0:wait" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_RCBOMB=+1000 COOP_RCBOMB_PICK=229.9,-347.1 COOP_RCBOMB_DROP=121.4,-371.6,11 COOP_STEPS=@cue:1:tp:231,-338,-100"
	EXPECT host "RC worker 3311 goes for the guest's RC"
	EXPECT host "stage: \\\$3426 = 1"
	EXPECT host "the guest.s RC car hit here for"
	EXPECT guest "my RC car hit on the host for"
	EXPECT guest "mirror ped .* plays weapon anim"
	EXPECT guest "mirror ped [0-9]+ holds weapon 7 "
	EXPECT guest "mission text [Ss][Ee][Rr][Gg]3 loaded"	# the key as the script spells it (serg3)
	REJECT host "refused to the guest|went silent"
}
scn_rc_bomb_guest(){ VCONLY || return 0
	RUN -t 200 -d "host:RC bomb 0 dropped by the guest;host:stage: .3396 = 1" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=3392,3396,3457 COOP_STEPS=+1000:tp:229,-340,-100;~500:cue:1;~3000:launch:19;\$3457>=1:tp:228,-348,-100;~800:enter:0:wait" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_RCBOMB=+1000 COOP_RCBOMB_PICK=229.9,-347.1 COOP_RCBOMB_DROP=99.2,-381.7,12.5 COOP_STEPS=@cue:1:tp:231,-338,-100"
	EXPECT guest "script gave me an RC car"
	EXPECT guest "my RC car: [0-9]+"
	EXPECT host "RC bomb 0 picked up by the guest"
	EXPECT host "RC bomb 0 dropped by the guest"
	EXPECT host "RC bomb targets on the radar for the guest's bomb"
	EXPECT guest "world object dynamite carried under my RC car"
	EXPECT host "stage: \\\$3392 = 3"
	EXPECT host "stage: \\\$3396 = 1"
	REJECT host "refused to the guest|went silent"
}
# the same with the host flying: the script's own pick-up (state 1) and drop, with the guest's RC alive beside it
# Demolition Man, two carriers: the guest picks bomb 0 and carries it 15 s; meanwhile (6 s in) the host picks bomb 3 (the guest's carried bomb once read 9 to the script, whose pick-up waits for every other bomb free or planted) and the guest plants its own.
scn_rc_bomb_both(){ VCONLY || return 0
	RUN -t 200 -d "host:RC bomb 0 dropped by the guest;host:stage: \\\$3396 = 1" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=3392,3395,3396,3457 COOP_RCBOMB=+1000 COOP_RCBOMB_WAIT=6000 COOP_RCBOMB_HOLD=60000 COOP_RCBOMB_PICK=229.9,-338.1 COOP_RCBOMB_DROP=200,-338,30 COOP_STEPS=+1000:tp:229,-340,-100;~500:cue:1;~3000:launch:19;\$3457>=1:tp:228,-348,-100;~800:enter:0:wait" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_RCBOMB=+1000 COOP_RCBOMB_HOLD=15000 COOP_RCBOMB_PICK=229.9,-347.1 COOP_RCBOMB_DROP=99.2,-381.7,12.5 COOP_STEPS=@cue:1:tp:231,-338,-100"
	EXPECT host "RC bomb 0 picked up by the guest"
	EXPECT host "stage: \\\$3395 = 1"
	EXPECT host "RC bomb 0 dropped by the guest"
	EXPECT host "stage: \\\$3396 = 1"
	EXPECT guest "world object dynamite carried under car [0-9]+"
	EXPECT guest "world object dynamite carried under my RC car"
	REJECT host "refused to the guest|went silent"
}
scn_rc_bomb_host(){ VCONLY || return 0
	RUN -t 200 -d "host:stage: \\\$3396 = 1" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=3392,3396,3457 COOP_RCBOMB=+1000 COOP_RCBOMB_PICK=229.9,-347.1 COOP_RCBOMB_DROP=99.2,-381.7,14.5 COOP_STEPS=+1000:tp:229,-340,-100;~500:cue:1;~3000:launch:19;\$3457>=1:tp:228,-348,-100;~800:enter:0:wait" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:231,-338,-100"
	EXPECT guest "my RC car: [0-9]+"
	EXPECT host "stage: \\\$3392 = 1"
	EXPECT host "stage: \\\$3392 = 2"
	EXPECT host "stage: \\\$3396 = 1"
	EXPECT guest "world object dynamite carried under car [0-9]+"
	REJECT guest "carried under my RC car"
	REJECT host "refused to the guest|went silent"
}
# Hat Trick's RC plane (HAT_2, script 61): the guest's plane carries a bomb of its own and drops it into the target area (the host makes the object and hands it to the script as its dropped bomb: $5863 = 1, scored $5866)
scn_rc_plane_guest(){ VCONLY || return 0
	RUN -t 200 -d "host:RC plane bomb dropped by the guest" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=5863,5866,5882 COOP_STEPS=+1000:tp:-806,-158,-100;~500:cue:1;~3000:launch:61;~9000:tp:-806,-158,-100;~800:enter:0:wait" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_RCBOMB=+1000 COOP_RCBOMB_DROP=-523,-245,24 COOP_STEPS=@cue:1:tp:-804,-160,-100"
	EXPECT guest "my RC car: [0-9]+"
	EXPECT host "RC plane bomb made for the guest"
	EXPECT host "RC plane bomb dropped by the guest"
	EXPECT host "stage: \\\$5863 = 1"
	EXPECT host "stage: \\\$5866 = 1"
	REJECT host "refused to the guest|went silent"
}
# Demolition Man as played: the host holds the throttle in its own RC helicopter after the script's intro; it must climb (hand test 2026-11-05: "host cannot get the chopper up"), and the guest's camera must follow the guest's own RC, not the host's
scn_rc_demo_fly(){ VCONLY || return 0
	RUN -t 90 -d "host:test: RC car [0-9]+ \\(mine\\) at .* (1[5-9]|[2-9][0-9])\\.[0-9] status" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=3457 COOP_RCFLY=+1000 COOP_RCFLYMS=60000 COOP_STEPS=+1000:tp:229,-340,-100;~500:cue:1;~3000:launch:19;\$3457>=1:tp:228,-348,-100;~800:enter:0:wait" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:231,-338,-100"
	EXPECT host "test: RC car [0-9]+ \\(mine\\) at .* (1[5-9]|[2-9][0-9])\\.[0-9] status"
}
scn_rc_demo_guest_car(){ VCONLY || return 0	# as the hand test: the guest sits in the mission car, the host stands elsewhere and flies the RC the script gives it
	RUN -t 90 -d "host:test: RC car [0-9]+ \\(mine\\) at .* (1[5-9]|[2-9][0-9])\\.[0-9] status" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=3457 COOP_RCFLY=+1000 COOP_RCFLYMS=60000 COOP_STEPS=+1000:tp:200,-330,-100;~500:cue:1;~3000:launch:19;\$3457>=1:cue:2" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:2:tp:228,-348,-100;~800:enter:0:wait"
	EXPECT host "test: RC car [0-9]+ \\(mine\\) at .* (1[5-9]|[2-9][0-9])\\.[0-9] status"
}
scn_player_lines(){	# each player's own lines reach the other game: the avatar says the same sample where it stands, the other game's avatar says it where it stands
	VCONLY || return 0
	RUN -t 40 -d "guest:the avatar says line;host:the avatar says line" -h "COOP_GOTO=flat COOP_SAYLINE=+3000" -g "COOP_GOTO=flat,-2,7 COOP_SAYLINE=+6000"
	EXPECT guest "the avatar says line (869[4-9]|87[0-9][0-9]|8[89][0-9][0-9]|9[0-9]{3}), [0-9]+ m away"
	EXPECT host "the avatar says line (869[4-9]|87[0-9][0-9]|8[89][0-9][0-9]|9[0-9]{3}), [0-9]+ m away"
}
scn_wire_player_line(){	# the player line block (docs/WIRE.md in the core) with the feature on both sides: each player's line reaches the other game (the line as the audio reports it: a silent test game plays none)
	VCONLY || return 0
	RUN -t 40 -d "guest:the other player says line 8700;host:the other player says line 8701" -h "COOP_GOTO=flat COOP_SAYLINE=+3000 COOP_SAYLINE_SAMPLE=8700" -g "COOP_GOTO=flat,-2,7 COOP_SAYLINE=+6000 COOP_SAYLINE_SAMPLE=8701"
	EXPECT host "wire: protocol [0-9]+ here \\(from [0-9]+\\), [0-9]+ there \\(from [0-9]+\\): talking [0-9]+; features here [0-9a-f]{7}[13579bdf], there [0-9a-f]{7}[13579bdf], both [0-9a-f]{7}[13579bdf]"
	EXPECT guest "the other player says line 8700"
	EXPECT host "the other player says line 8701"
}
scn_wire_older_features(){	# two "different" builds link: the guest advertises one protocol newer that still speaks this one, and none of the optional features; both talk the host's protocol and the player line block goes neither way (wire_player_line is the same with it)
	VCONLY || return 0
	RUN -t 40 -d "guest:test: my player says a pain line;host:test: my player says a pain line" -h "COOP_GOTO=flat COOP_SAYLINE=+3000 COOP_SAYLINE_SAMPLE=8700" -g "COOP_GOTO=flat,-2,7 COOP_SAYLINE=+6000 COOP_SAYLINE_SAMPLE=8701 COOP_WIREPROTO=1,0 COOP_WIREFEATURES=0"
	EXPECT host "wire: protocol ([0-9]+) here \\(from [0-9]+\\), [0-9]+ there \\(from [0-9]+\\): talking [0-9]+; features here [0-9a-f]{7}[13579bdf], there 00000000, both 00000000"
	EXPECT guest "wire: protocol [0-9]+ here \\(from [0-9]+\\), [0-9]+ there \\(from [0-9]+\\): talking [0-9]+; features here 00000000, there [0-9a-f]{7}[13579bdf], both 00000000"
	EXPECT guest "guest entered host world"
	REJECT host "the other player says line|VERSION MISMATCH"
	REJECT guest "the other player says line|VERSION MISMATCH"
}
scn_wire_too_old(){	# a guest one protocol older than the host still speaks is refused as a version mismatch (the same message on screen), nothing links
	VCONLY || return 0
	RUN -t 45 -d "host:VERSION MISMATCH" -g "COOP_WIREPROTO=-1"
	EXPECT host "VERSION MISMATCH: protocol theirs [0-9]+ \\(speaks from [0-9]+\\), mine [0-9]+ \\(speaks from [0-9]+\\)"
	REJECT host "\[COOP\] linked"
	REJECT guest "\[COOP\] linked"
}
scn_vc_heli_crash_smoke(){ VCONLY || return 0	# MAKE_HELI_COME_CRASHING_DOWN: the guest's mirror of the heli smokes on its way down (NpcVeh.vflags 128)
	RUN -t 50 -d "guest:mirror heli [0-9]+ comes crashing down 1" -h "COOP_STEPS=+3000:spawn:maverick:103,-833,0,40;~2500:crashheli"
	EXPECT guest "mirror heli [0-9]+ comes crashing down 1"
}
scn_vc_info_zone_guest(){ VCONLY || return 0	# IS_PLAYER_IN_INFO_ZONE counts the guest: with the guest alone on the golf course the SECURI script opens the cart paths ($931)
	RUN -t 50 -d "host:test: global .931 = 1" -h "COOP_STEPS=+3000:logglobal:931;~9000:logglobal:931" -g "COOP_STEPS=+5000:tp:100,300,12"
	EXPECT host "test: global .931 = 0"
	EXPECT host "test: global .931 = 1"
}
scn_vc_kind_check_guest(){ VCONLY || return 0	# IS_PLAYER_IN_ANY_BOAT / _IN_FLYING_VEHICLE are asked of one player (RunKindCheck): of the guest in its boat while the host walks (the stunt polls hj 77376 and usj 80142 drop the pass), and with the host in a car too each every other pass, so the guest's boat does not end the host's stunt bonuses
	RUN -t 50 -d "host:what the player rides in, asked of the host at 77376: 0;host:what the player rides in, asked of the host at 80142: 0" -h "COOP_GOTO=water COOP_SPAWNCAR=+500 COOP_SPAWNMODEL=speeder COOP_SPAWNAT=47,-785,6,90 COOP_ENTERMODEL=admiral COOP_STEPS=+14000:spawn:admiral;~1500:enter" -g "COOP_GOTO=water,-4,-3 COOP_TELEPORT2=56,-793,10.5,90 COOP_TELEPORT2_AT=+1500 COOP_ENTERCAR=+3000 COOP_ENTERBOAT=1"
	EXPECT host "guest took seat 0 of vehicle"
	EXPECT host "hj: what the player rides in, asked of the guest at 77376: 1"
	EXPECT host "usj: what the player rides in, asked of the guest at 80142: 1"
	EXPECT host "hj: what the player rides in, asked of the host at 77376: 0"
	EXPECT host "usj: what the player rides in, asked of the host at 80142: 0"
	REJECT host "what the player rides in, asked of the host at [0-9]+: 1"
}
scn_vc_stinger_guest(){ VCONLY || return 0	# a cop's spike strip on the host: the guest sees its segments (the world list carries them, CoopWorldObjToo) and loses the tyres its car drives over it with (the host's strip bursts them on the host's copy, CCoop::TyreBurst tells the guest)
	RUN -t 60 -d "guest:tyre [0-3] of my car burst on the host: burst here" -h "COOP_STEPS=+3000:spawn:admiral:103,-833;~2000:stinger:98,-823,270" -g "COOP_STEPS=+6000:enter;~6000:drive:2500:100"
	EXPECT host "test: step stinger: cop at .* strip thrown"
	EXPECT guest "world object plc_stinger mirrored"
	EXPECT host "tyre [0-3] of the car the guest drives burst here: told to the guest"
	EXPECT guest "tyre [0-3] of my car burst on the host: burst here"
}
scn_vc_heli_pad_guest(){ VCONLY || return 0	# the guest sits at the stick of a Maverick, the host holds its accelerate key (the walk key): the step of the host's copy sees no keys (AutoControlHook), it stays on the ground with the guest's
	RUN -t 50 -d "host:test: step 2 .* cross 1 " -h "COOP_STEPS=+3000:spawn:maverick:103,-833;~9000:cross:4000;~5000:cross:1" -g "COOP_STEPS=+6000:enter"
	EXPECT host "test: step 1 .* cross 4000"
	EXPECT host "host has car maverick at 103 -833 10: .* status 0, .* driver player"
	REJECT host "host has car maverick at -?[0-9]+ -?[0-9]+ (1[2-9]|[2-9][0-9]):|DESYNC"
}
scn_vc_heli_pad_host(){ VCONLY || return 0	# the same the other way: the host at the stick, the guest's key does not fly the guest's copy
	RUN -t 50 -d "guest:test: step 1 .* cross 1 " -h "COOP_STEPS=+3000:spawn:maverick:103,-833;~2000:enter" -g "COOP_STEPS=+12000:cross:4000;~5000:cross:1"
	EXPECT guest "test: step 0 .* cross 4000"
	EXPECT guest "guest sees car maverick at 103 -833 10: .* status 0, .* driver player"
	REJECT guest "guest sees car maverick at -?[0-9]+ -?[0-9]+ (1[2-9]|[2-9][0-9]):|DESYNC"
}
scn_vc_bike_driveby_guest(){ VCONLY || return 0	# the guest rides a PCJ and fires its uzi to the right: its avatar at the handlebars on the host holds the gun and fires (GameAvatarRiderDriveBy)
	RUN -t 50 -d "host:avatar shot from its seat on vehicle [0-9]+#3" -h "COOP_STEPS=+3000:spawn:pcj600:103,-833" -g "COOP_STEPS=+6000:enter COOP_DRIVEBY=+12000"
	EXPECT host "avatar shot from its seat on vehicle [0-9]+"
	REJECT guest "avatar shot from its seat"
}
scn_vc_boat_driveby_guest(){ VCONLY || return 0	# the guest at a Speeder's wheel fires its uzi to the right: its avatar on the host leans out and fires
	RUN -t 50 -d "host:avatar shot from its seat on vehicle [0-9]+#3" -h "COOP_GOTO=water COOP_SPAWNCAR=+500 COOP_SPAWNMODEL=speeder COOP_SPAWNAT=47,-785,6,90" -g "COOP_GOTO=water,-4,-3 COOP_TELEPORT2=56,-793,10.5,90 COOP_TELEPORT2_AT=+1500 COOP_ENTERCAR=+3000 COOP_ENTERBOAT=1 COOP_DRIVEBY=+10000"
	EXPECT host "avatar shot from its seat on vehicle [0-9]+"
	REJECT guest "avatar shot from its seat"
}
scn_vc_law_guest_vice(){ VCONLY || return 0	# three stars on the guest beside a clean host: the vice squad's Cheetah comes for it (its models were asked for the host's stars alone); on the pavement beside the street (on the road the traffic stood beside the players on the road, the stuck cars filled the cap of 7 and no police car came); COOP_VICEDUE: the exe makes the first Cheetah only 2 min of game time into a game, the run passed when a police car happened to be made after that
	RUN -t 150 -d "host:police car [0-9]+ \\(vicechee\\) for the guest" -h "COOP_QUIET=0 COOP_VICEDUE=1 COOP_GOTO=street,9,-5 COOP_GUESTWANTED=+2000 COOP_GUESTWANTEDLEVEL=3 COOP_KEEPWANTED=1 COOP_COPLOG=1" -g "COOP_QUIET=0 COOP_GOTO=street,9,-1 COOP_KEEPWANTED=1 COOP_GOD=1"
	EXPECT host "police car [0-9]+ \\(vicechee\\) for the guest"
}
scn_vc_setpiece_guest(){ VCONLY || return 0	# the wanted guest on foot in the trigger of the script's first police set piece (two cop cars in an alley, 225..227 -1248..-1244), the host 420 m off: the host makes the ambush for it, the guest's game makes none
	RUN -t 60 -d "host:police set piece [0-9]+ \\(type 1\\) made for the guest" -h "COOP_QUIET=0 COOP_GUESTWANTED=+2000 COOP_GUESTWANTEDLEVEL=2 COOP_KEEPWANTED=1" -g "COOP_QUIET=0 COOP_KEEPWANTED=1 COOP_TELEPORT=226,-1246,11,0"
	EXPECT host "police set piece [0-9]+ \\(type 1\\) made for the guest"
	REJECT guest "police set piece"
}
scn_vc_hit_react_blade(){ VCONLY || return 0	# the host swings a katana (VC weapon 10) at the guest face to face: the guest's player defends, as for a fist (CoopWeaponIsMelee)
	RUN -t 30 -d "guest:hit [0-9]+ reaction: defend \\(weapon 10" -h "COOP_PUNCH=+3500 COOP_PUNCHUNTIL=+15000 COOP_PUNCHWEAPON=10" -g "COOP_TELEPORT=95,-838.9,11,180 COOP_TELEPORT_AT=+1500 COOP_VITALS=1"
	EXPECT guest "hit [0-9]+ reaction: defend \\(weapon 10"
}
scn_vc_hit_react_m60(){ VCONLY || return 0	# the host locks on to the guest 5 m off and fires an M60 (32): the guest's player flinches (CoopWeaponIsGun; free fire follows the camera, so the target button is held)
	RUN -t 30 -d "guest:hit [0-9]+ reaction: flinch \\(weapon 32" -h "COOP_PUNCH=+3500 COOP_PUNCHUNTIL=+15000 COOP_PUNCHWEAPON=32 COOP_PUNCHAVATAR=1 COOP_PUNCHHOLD=1 COOP_PUNCHFIGHT=1" -g "COOP_TELEPORT=95,-834,11,180 COOP_TELEPORT_AT=+1500 COOP_VITALS=1"
	EXPECT guest "hit [0-9]+ reaction: flinch \\(weapon 32"
}
scn_vc_replay_linked(){ VCONLY || return 0	# F1 while linked starts no replay (test step fkey)
	RUN -t 25 -d "host:replay key ignored" -h "COOP_STEPS=+3000:fkey:1"
	EXPECT host "replay key ignored: linked"
}
scn_vc_mirror_rotor(){ VCONLY || return 0	# a host Maverick with a pilot (test step pilot): its abandoned copy on the guest keeps its rotor turning
	RUN -t 30 -d "guest:heli .* keeps its rotor" -h "COOP_STEPS=+3000:spawn:maverick:103,-833;~2500:pilot"
	EXPECT host "step pilot: heli [0-9]+, driver 1"
	EXPECT guest "heli [0-9]+ \\(model [0-9]+\\) with a pilot keeps its rotor turning"
}
scn_vc_hydraulics_guest(){ VCONLY || return 0	# the guest drives a Voodoo: the host's copy leaves the hydraulics to the guest's game (its pad 0 worked them)
	RUN -t 30 -d "host:hydraulics of the other" -h "COOP_STEPS=+3000:spawn:voodoo:103,-833" -g "COOP_STEPS=+6000:enter;~3000:drive:3000:1"
	EXPECT host "hydraulics of the other player's car"
}
scn_vc_worldflags(){ VCONLY || return 0	# tonight's event, the riot's intensity, the leaflet and Debbie Harry flags of the host's story reach the guest (MiscGame.gameState[4..6]; test step worldflags)
	RUN -t 30 -d "guest:step worldflags: event 3 riot 7 leaflets 1 debbie 1" -h "COOP_STEPS=+3000:worldflags:3,7,3" -g "COOP_STEPS=+3000:worldflags;~4000:worldflags"
	EXPECT guest "step worldflags: event 3 riot 7 leaflets 1 debbie 1"
}
scn_vc_anchor_guest(){ VCONLY || return 0	# ANCHOR_BOAT of the boat the guest drives is applied on the guest's game (event 63 flag 9)
	RUN -t 40 -d "guest:script anchors my boat: 1" -h "COOP_GOTO=water COOP_SPAWNCAR=+500 COOP_SPAWNMODEL=speeder COOP_SPAWNAT=47,-785,6,90 COOP_STEPS=+9000:cut:63:9:1" -g "COOP_GOTO=water,-4,-3 COOP_TELEPORT2=56,-793,10.5,90 COOP_TELEPORT2_AT=+1500 COOP_ENTERCAR=+3000 COOP_ENTERBOAT=1"
	EXPECT guest "script anchors my boat: 1 \\(a boat 1\\)"
}
scn_vc_shop_corona(){ VCONLY || return 0	# DRAW_WEAPONSHOP_CORONA (the chopper checkpoints' light, HELI1SC started in a Maverick): the guest draws the host's checkpoint
	RUN -t 60 -d "guest:script corona from the host" -h "COOP_STEPS=+1000:tp:-649,818,-100;~800:spawn:maverick:-640,812,0;~2000:enter;~500:launch:84"
	EXPECT guest "script corona from the host at -649 818"
}
# a ped seated in a car fires (a drive-by gunner): the guest's copy in the mirror car fires too (EV_SEATSHOT)
scn_vc_seat_shot(){ VCONLY || return 0
	RUN -t 40 -d 'guest:seated mirror ped [0-9]+ fires' -h "COOP_AUDIT=1 COOP_GOD=1 COOP_STEPS=+3000:spawn:admiral:103,-833;~3000:seatfire;~1500:seatfire;~1000:seatfire;~1000:seatfire;~2000:seatfire;~2000:seatfire;~3000:seatfire"
	EXPECT host 'seated ped [0-9]+ fired weapon [0-9]+ from vehicle [0-9]+: sent'
	EXPECT guest 'seated mirror ped [0-9]+ fires weapon [0-9]+ from vehicle'
}
# the gun of a vehicle nobody plays (a script's Hunter gun, an AI Predator's pair) is drawn on the guest's copy (EV_GAME 4)
scn_vc_vehgun_hunter(){ VCONLY || return 0
	RUN -t 30 -d 'guest:fired its gun \(kind 0' -h "COOP_STEPS=+3000:spawn:hunter:103,-833;~2500:vehgun;~500:vehgun;~500:vehgun"
	EXPECT guest "the host's vehicle [0-9]+ \(model [0-9]+\) fired its gun \(kind 0"
}
scn_vc_vehgun_predator(){ VCONLY || return 0
	RUN -t 30 -d 'guest:fired its gun \(kind 1' -h "COOP_AUDIT=1 COOP_STEPS=+3000:spawn:predator:103,-833;~2500:vehgun;~500:vehgun;~500:vehgun"
	EXPECT host 'nobody plays fired its gun \(kind 1\): sent'
	EXPECT guest "the host's vehicle [0-9]+ \(model [0-9]+\) fired its gun \(kind 1"
}
# a host ped answering a mobile holds one on the guest too
scn_vc_ped_phone(){ VCONLY || return 0
	RUN -t 35 -d 'guest:is on the phone' -h "COOP_STEPS=+3000:spawnped:male01;~2500:pedphone" -g "COOP_AUDIT=1"
	EXPECT host 'step pedphone: ped [0-9]+'
	EXPECT guest 'mirror ped [0-9]+ is on the phone: one put in its hand'
}
# a prostitute beside the car the guest sits in: the guest's game takes her over, she comes to its window and gets in
scn_vc_hooker_guest(){ VCONLY || return 0
	RUN -t 60 -d 'guest:prostitute \(ped [0-9]+\) sits in my car' -h "COOP_STEPS=+2000:money:5000;~1000:spawn:admiral:103,-833;~9000:spawnped:hfypr:1:100,-833:random" -g "COOP_STEPS=+6000:enter"
	EXPECT guest 'prostitute \(ped [0-9]+\) near my car is the host.s: taken over'
	EXPECT guest 'prostitute \(ped [0-9]+\) sits in my car'
}
# a follower that went over to the guest (the nearer player) goes for the ped the guest fights
# (the guest punches that ped alone: its own follower stood nearer and took the blows)
scn_vc_follower_defends(){ VCONLY || return 0
	RUN -t 60 -d 'host:followers go for it' -h "COOP_STEPS=+3000:spawnped:male01:1:104,-830;~1500:leader;~4000:spawnped:bmybe:1:94,-833" -g "COOP_PUNCH=+10000 COOP_PUNCHMODEL=bmybe COOP_PUNCHLOG=1 COOP_GOD=1"
	EXPECT host "now follows the guest's stand-in"
	EXPECT host 'group: the guest fights ped [0-9]+: its followers go for it'
}
# texts of 128 characters and more reach the guest whole (packed as bytes in the same entry)
scn_vc_long_text(){ VCONLY || return 0
	RUN -t 30 -d 'guest:long text from the host: 184' -h "COOP_STEPS=+3000:helptext:HELP8_A;~6000:nowtext:ASM1_1"
	EXPECT host 'step helptext: HELP8_A, 149 characters'
	EXPECT guest 'long text from the host: 149 characters'
	EXPECT guest 'long text from the host: 184 characters'
}
# the avatar's chainsaw and minigun are heard (the puppet runs none of the player's own sound code)
scn_vc_chainsaw_sound(){ VCONLY || return 0
	RUN -t 35 -d 'host:chainsaw is heard: idling' -g "COOP_PUNCH=+5000 COOP_PUNCHWEAPON=11 COOP_PUNCHUNTIL=+10000"
	EXPECT host "the avatar's chainsaw is heard: idling"
	EXPECT host "the avatar's chainsaw is heard: cutting"
}
scn_vc_minigun_sound(){ VCONLY || return 0
	RUN -t 30 -d 'host:minigun is heard' -h "COOP_GOD=1" -g "COOP_PUNCH=+5000 COOP_PUNCHWEAPON=33 COOP_PUNCHHOLD=1 COOP_PUNCHUNTIL=+14000"
	EXPECT host "the avatar's minigun is heard: spin"
}
# a police heli after the guest: the guest's copy lights its searchlight and its gun is seen firing (EV_GAME 4 kind 2)
scn_vc_heli_gun_light(){ VCONLY || return 0
	RUN -t 110 -d 'guest:fired its gun \(kind 2;guest:mirror police heli lights its searchlight' -h "COOP_AUDIT=1 COOP_DROPMISSION=eight COOP_GUESTWANTED=+2000 COOP_GUESTWANTEDLEVEL=4 COOP_KEEPWANTED=1" -g "COOP_KEEPWANTED=1 COOP_GOD=1"
	EXPECT guest 'mirror police heli lights its searchlight'
	EXPECT host 'nobody plays fired its gun \(kind 2\): sent'
	EXPECT guest "the host's vehicle [0-9]+ \(model [0-9]+\) fired its gun \(kind 2"
}
# a SWAT man on a script's rope: the guest loads the SWAT model without stars of its own and hangs a rope for the copy
scn_vc_swat_rope(){ VCONLY || return 0
	RUN -t 40 -d 'guest:comes down a rope' -h "COOP_STEPS=+4000:swatrope:103,-836,30"
	EXPECT host 'step swatrope: made'
	EXPECT guest 'a copy waits for ped model [0-9]+: kept loading'
	EXPECT guest 'mirror ped [0-9]+ comes down a rope: one hung where it starts'
}
# a car's bonnet and boot stand open on the guest as on the host (in the gun angle fields of a car without a gun)
scn_vc_car_lids(){ VCONLY || return 0
	RUN -t 40 -d 'guest:its boot stands' -h "COOP_STEPS=+3000:spawn:admiral:103,-833;~2500:lid:bonnet;~2500:lid:boot:0.8"
	EXPECT guest 'mirror [0-9]+: its bonnet stands (0\.9|1\.0)[0-9] open as on the host'
	EXPECT guest 'mirror [0-9]+: its boot stands 0\.[78][0-9] open as on the host'
}
# a car the guest owns: its boot opened on the guest stands open on the host's copy (doors, lids and horn of an owned car)
scn_vc_owned_lid(){ VCONLY || return 0
	RUN -t 40 -d 'host:owned car [0-9]+: its boot stands' -h "COOP_SPAWNCAR=+0 COOP_SPAWNRANDOM=1" -g "COOP_OWNCAR=+4000 COOP_STEPS=+5500:lid:boot"
	EXPECT guest 'test: owning car'
	EXPECT host 'owned car [0-9]+: its boot stands (0\.9|1\.0)[0-9] open as on the guest'
}
# a script's big gun muzzle flash (ADD_BIG_GUN_FLASH) is drawn on the guest (the step sends it as the command does)
scn_vc_big_gun_flash(){ VCONLY || return 0
	RUN -t 30 -d "guest:script's big gun flash" -h "COOP_STEPS=+4000:bigflash"
	EXPECT host 'step bigflash at'
	EXPECT guest "script's big gun flash at [0-9]+ -8[0-9]+ [0-9]+ shown"
}
# a mission past COK_2 picked from the menu: the mainland opens with its car generators and the Malibu thread
scn_vc_select_mainland(){ VCONLY || return 0
	RUN -t 60 -d 'host:is past COK_2' -h "COOP_MENUMISSION=21@+3000"
	EXPECT host 'mission select: mission [0-9]+ is past COK_2, the mainland opened \(bridges, roads, restarts, 4 car generators, the Malibu thread\)'
}
scn_vc_paramedic_share(){ VCONLY || return 0	# both players in ambulances, the host's paramedic job: the guest's ambulance picks the patient up and drops it at the hospital (level 2), the job stays the host's
	# timed: with two patients $6786 (a copy of whichever patient the script ran last) never shows the carried one's state
	RUN -t 150 -d 'host:ambulance: level 2 back to 2 patients' -h "COOP_MISSIONLOG=1 COOP_MISSIONPEDS=1 COOP_AUDIT=1 COOP_GOD=1 COOP_GOTO=runway COOP_SPAWNCAR=+500 COOP_SPAWNMODEL=ambulan COOP_SPAWNAT2=-1690,-1270,15.5,0 COOP_SPAWNMODEL2=ambulan COOP_STAGELOG=6786,6744 COOP_MISSIONKEY=+7000 COOP_STEPS=+500:launch:-1;+3500:enter;\$6786>=1:tpguest:ped:d=6;~1500:tpguest:ped:d=6;~8000:tpguest:blip;~2000:tpguest:blip;~5000:tpguest:ped:d=6;~1500:tpguest:ped:d=6;~8000:tpguest:blip;~2000:tpguest:blip" -g "COOP_GOTO=runway,26,0 COOP_GOD=1 COOP_AUDIT=1 COOP_ENTERCAR=+3000 COOP_ENTERMODEL=ambulan"
	EXPECT host "side mission 11 started by the host"
	EXPECT host "ambulance: patient [0-9]+ carried by the guest"
	EXPECT host "ambulance: level 1 has two patients"	# since 0.19.0: both are carried before level 2
	EXPECT host "ambulance: level 2 back to 2 patients"
	REJECT host "took the job|player swap leaked|CRASH"
	REJECT guest "DESYNC|CRASH"
}
scn_vc_clothes_guest(){ VCONLY || return 0	# the guest takes Rafael's clothes: its outfit alone changes (the host sees its avatar re-dressed), the help text is the guest's
	RUN -t 60 -d "host:avatar re-dressed as player2" -h "COOP_CLOTHESSHOPS=1 COOP_AUDIT=1" -g "COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_TELEPORT=97.5,-1133.6,10.4 COOP_TELEPORT_AT=+3000"
	EXPECT host "clothes pickup taken by the guest: its outfit only"
	EXPECT host "help text for 2: (Clean Clothes|When a Clothes Pickup)"
	EXPECT host "avatar re-dressed as player2"
	REJECT host "help text for [01]: (Clean Clothes|When a Clothes Pickup)"
}
scn_vc_bribe_guest(){ VCONLY || return 0	# the guest, two stars, takes a police bribe: its wanted level (the host's stand-in's) drops to one, the host's stays
	RUN -t 45 -d "host:guest took pickup model" -h "COOP_AUDIT=1 COOP_DROPMISSION=eight COOP_GUESTWANTED=+2000 COOP_GUESTWANTEDLEVEL=2 COOP_KEEPWANTED=1 COOP_PICKSPAWN=+1000 COOP_PICKMODEL=bribe COOP_PICKAT=110,-833,10" -g "COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_STEPS=+6000:tp:110,-833,-100,0"
	EXPECT host "the guest is now wanted at level 2, the host at 0"
	EXPECT host "guest took pickup model [0-9]+ at 110 -833 [0-9]+ \\(guest wanted now 1\\)"
}
scn_vc_rampage_pickup_guest(){ VCONLY || return 0	# a real rampage pickup (Ocean Beach, 218.2,-1613.8) taken by the guest: the host's rampage script starts it and the guest gets the rampage (weapon, kills to make, time, text)
	RUN -t 50 -d "guest:rampage from the host: weapon [0-9]+, [0-9]+ kills" -h "COOP_AUDIT=1 COOP_MISSIONLOG=1" -g "COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_GOD=1 COOP_STEPS=+4000:tp:218.22,-1620,-100,0;~4000:tp:218.22,-1613.76,-100,0;~1500:tp:218.22,-1614.6,11.06,0"
	EXPECT host "guest took pickup model [0-9]+ at 218 -1614 11"
	EXPECT guest "rampage from the host: weapon [0-9]+, [0-9]+ kills, [0-9]+ ms left, text PAGE_00"
	REJECT guest "DESYNC|CRASH"
}
# The three shops no scenario visited (downtown Ammu-Nation AMMU3, the hardware stores HARD1 at Washington and HARD3 in Little Havana): the guest alone steps on the marker, presses buy, leaves
_vc_shop_visit(){	# key  start x,y,z  marker x,y,z
	RUN -t 70 -d "host:shop $1: the guest.s visit ended" -h "COOP_QUIET=0 COOP_GOD=1" -g "COOP_QUIET=0 COOP_GOD=1 COOP_NOFOLLOW=1 COOP_GIVEMONEY=20000 COOP_GIVEMONEY_AT=100 COOP_TELEPORT=$2,0 COOP_STEPS=+6000:tp:$3,180;~6000:cross:300;~4000:key:triangle:500"
	EXPECT host "shop $1: its marker is drawn"
	EXPECT host "shop $1: the guest stepped on its marker"
	EXPECT host "shop $1: the guest.s visit ended"
	REJECT host "controls held|the host's controls"
}
scn_vc_shop_ammu3_guest(){ VCONLY || return 0; _vc_shop_visit ammu3 -677,1213.6,11 -677,1205.6,10; }
scn_vc_shop_hard1_guest(){ VCONLY || return 0; _vc_shop_visit hard1 202.7,-482.1,11.1 202.7,-474.1,10.1; EXPECT guest "script weapon .* for the guest: given"; }
scn_vc_shop_hard3_guest(){ VCONLY || return 0; _vc_shop_visit hard3 -975.5,-693.2,11.3 -967.5,-693.2,10.3; EXPECT guest "script weapon .* for the guest: given"; }
# The guest takes a real photograph: the camera in hand, raised by the target button (first person camera mode), the shutter pressed; CWeapon::TakePhotograph's own
# view test picks the ped in the picture (six stand in a ring round the guest) and the host marks its ped (HAS_CHAR_BEEN_PHOTOGRAPHED). The `photo` step of PORN_3 skips that test.
scn_vc_photo_real_guest(){ VCONLY || return 0
	RUN -t 45 -d "host:the guest photographed ped" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+3000:spawnped:wfyri:6:99,-833" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=+5000:camera;~1000:key:r1:4000;~2000:camera;~200:key:circle:300"
	EXPECT guest "test: step camera: in hand \\(weapon 36\\), camera mode 46"
	EXPECT guest "guest photographed mirror ped"
	EXPECT host "the guest photographed ped"
}
# A unique stunt jump made (jump 1, the airport): the car is flung through the start locate at 33 m/s towards the script's fly-through point (new step `fling`);
# the USJ script counts it ($791 = 1, $795 = 1). By the host, and by the guest in its own car (the script's player checks pass for the guest).
_vc_usj_fling='fling:-1486,-1044.6,19.5:-26,2,19'
scn_vc_usj_made_host(){ VCONLY || return 0
	RUN -t 60 -d 'host:stage: \$791 = 1 at wall' -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=791,792,794,795 COOP_STEPS=+1000:tp:-1460,-1046,-100;~800:spawn:infernus:-1456,-1046,0;~2000:enter;~3000:$_vc_usj_fling" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1"
	EXPECT host "stunt jump by the host: time scale 0.30 not set"
	EXPECT host 'stage: \$795 = 1 at wall'
	EXPECT host 'stage: \$791 = 1 at wall'
}
scn_vc_usj_made_guest(){ VCONLY || return 0
	RUN -t 60 -d 'host:stage: \$791 = 1 at wall' -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=791,792,794,795 COOP_STEPS=+1000:tp:-1472,-1046,-100;~800:spawn:infernus:-1468,-1046,0;~500:cue:1" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:-1470,-1050,-100;~1500:enter;~3000:$_vc_usj_fling"
	EXPECT host "usj: the player check at -?[0-9]+ passed for the guest"
	EXPECT host "stunt jump by the guest"
	EXPECT host 'stage: \$795 = 1 at wall'
	EXPECT host 'stage: \$791 = 1 at wall'
}
# A real rampage passed by the guest's kills: the guest takes the Ocean Beach pickup (molotovs, 30 kills of models 87/88 in 2 min), the host spawns three rings of
# twelve such peds beside it and the guest kills each ring (hit events with the rampage's weapon): the host's count falls 30, 18, 6 and the rampage is passed on both sides.
scn_vc_rampage_pass_guest(){ VCONLY || return 0
	RUN -t 110 -d "guest:frenzy status 2 ;host:frenzy status 2 " -h "COOP_AUDIT=1 COOP_MISSIONLOG=1 COOP_FRENZYLOG=1 COOP_GOD=1 COOP_STEPS=+16000:spawnped:87:12:218,-1622;~9000:spawnped:87:12:218,-1622;~9000:spawnped:87:12:218,-1622" -g "COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_GOD=1 COOP_FRENZYLOG=1 COOP_STEPS=+4000:tp:218.22,-1620,-100,0;~4000:tp:218.22,-1613.76,-100,0;~1500:tp:218.22,-1614.6,11.06,0;+19000:kill:12:w=15;~9000:kill:12:w=15;~9000:kill:12:w=15"
	EXPECT guest "rampage from the host: weapon 15, 30 kills"
	EXPECT host "frenzy status 1 kills 18 left .*models 87 88"
	EXPECT host "frenzy status 2 "
	EXPECT guest "frenzy status 1 kills 6 "
	EXPECT guest "frenzy status 2 "
	REJECT guest "DESYNC|CRASH"
}
# A cellphone call after the first, answered by the guest: the first call marked done ($1156) and the second one's trigger set ($227: MOB_24A), the cellphone on ($225).
# The CELL script takes that call's branch and marks it done ($1142) when the guest's call ends.
scn_vc_cell_second_guest(){ VCONLY || return 0
	RUN -t 120 -d "guest:cellphone: the guest's call ends;host:stage: .1142 = 1" -h "COOP_AUDIT=1 COOP_STAGELOG=1142,1156 COOP_STEPS=+500:setglobal:1156:1;~10:setglobal:227:1;~10:setglobal:225:1" -g "COOP_AUDIT=1 COOP_ANSWERCELL=1"
	EXPECT host "cellphone: the guest answers"
	EXPECT guest "cellphone: the guest's call begins"
	EXPECT guest "cellphone: the guest's call ends"
	EXPECT host 'stage: \$1142 = 1 at wall'
	REJECT host "cellphone: the host answers"
}
# Every interior door of the main script (SHIT; the guest's table interiorDoors, coop_script_game.inc), by each player alone, in and out again: set down outside,
# then on the way in's spot, then on the way out's. The guest goes by its own game (GuestDoorFrame; the host's door script does not count it), the host by its script
# (line "script area a -> b"), the other player far off in area 0. The host's globals open every door ($1084), the bank ($251), the mansion's front
# ($1001) and the strip club ($999). A mall door is one sphere both ways: the half nearer the street goes in, the half nearer the mall out.
_vc_door_globals="COOP_SETGLOBAL=1084:1,251:1,1001:2,999:1"
_vc_door_guest(){	# name area outside in-spot out-spot
	RUN -t 45 -d "guest:door: out of $1" -h "COOP_AUDIT=1 $_vc_door_globals" -g "COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_GOD=1 COOP_STEPS=+4000:tp:$3;~3000:tp:$4;~8000:tp:$5"
	EXPECT guest "door: into $1 \\(area 0 -> $2\\)"
	EXPECT guest "door: 2 s later in area $2 "
	EXPECT guest "door: out of $1 \\(area $2 -> 0\\)"
	REJECT guest "DESYNC|CRASH"
	REJECT host "script area "	# the host's script stays out of it
}
_vc_door_host(){	# name area outside in-spot out-spot
	RUN -t 45 -d "host:script area $2 -> 0" -h "COOP_AUDIT=1 COOP_GOD=1 $_vc_door_globals COOP_STEPS=+4000:tp:$3;~3000:tp:$4;~8000:tp:$5" -g "COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_GOD=1"
	EXPECT host "script area 0 -> $2$"
	EXPECT host "script area $2 -> 0$"
	REJECT host "script area [0-9]+ is the guest's|DESYNC|CRASH"
	REJECT guest "door: (into|out of)|^\\[COOP\\] area 0 -> |DESYNC|CRASH"	# the guest, far off, stays on the main map
}
# Both through the same door: the host walks in, the guest after it (each by its own way), then the host walks out and the guest stays. Inside together each
# draws the other's avatar; apart (one inside, one out) neither does: peds are drawn in every area and the hotel's lobby lies on its own street's coordinates.
_vc_door_both(){	# name area outside in-spot out-spot
	RUN -t 60 -d "host:avatar hidden: its player is in area $2, I am in area 0" -h "COOP_AUDIT=1 COOP_GOD=1 $_vc_door_globals COOP_STEPS=+4000:tp:$3;~3000:tp:$4;~14000:tp:$5" -g "COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_GOD=1 COOP_STEPS=+10000:tp:$3;~3000:tp:$4"
	EXPECT host "script area 0 -> $2$"
	EXPECT guest "avatar hidden: its player is in area $2, I am in area 0"	# the host inside, the guest still out
	EXPECT guest "door: into $1 \\(area 0 -> $2\\)"
	EXPECT guest "avatar shown again: its player is in area $2, I am in area $2"
	EXPECT host "avatar shown again: its player is in area $2, I am in area $2"
	EXPECT host "script area $2 -> 0$"
	EXPECT host "avatar hidden: its player is in area $2, I am in area 0"	# the host out again, the guest still inside
	REJECT guest "door: out of|^\\[COOP\\] area $2 -> |DESYNC|CRASH"	# the guest stays inside, in its area
	REJECT host "script area [0-9]+ is the guest's|DESYNC|CRASH"
}
# An interior with no door (a mission's SET_AREA_VISIBLE and SET_PLAYER_COORDINATES: the concert hall, the three stadiums): the guest comes along with the host's
# warp and takes the host's area, and the main map again on the way back
_vc_warp_area(){	# area x,y,z
	VCONLY || return 0
	RUN -t 50 -d "guest:^.COOP. area $1 -> 0" -h "COOP_AUDIT=1 COOP_GOD=1 COOP_STEPS=+4000:area:$1;~100:tp:$2;~12000:area:0;~100:tp:95,-840,11" -g "COOP_AUDIT=1 COOP_GOD=1"
	EXPECT guest "^\\[COOP\\] area 0 -> $1 "
	EXPECT guest "avatar shown again: its player is in area $1, I am in area $1"
	EXPECT guest "^\\[COOP\\] area $1 -> 0 "
	REJECT guest "DESYNC|CRASH"
	REJECT host "DESYNC|CRASH"
}
scn_vc_warp_area_concert(){ _vc_warp_area 8 -924.115,1054.52,12.28; }	# Publicity Tour (mission 65)
# The people inside: an interior whose ped paths the door script switches on (the police station, the bank, the mansion; the mall and the Malibu have
# their own scenarios) at 13:00 with the street's life on. With the host inside its own population makes them; with the guest inside alone the host's
# pass around the guest does (its area, its paths: interiorPedRoads), and the guest gets the copies.
_vc_door_peds_guest(){	# name area outside in-spot out-spot
	RUN -t 75 -h "COOP_QUIET=0 COOP_CLOCK=13 COOP_POPLOG=2 COOP_AREALOG=1 COOP_AUDIT=1 $_vc_door_globals" -g "COOP_QUIET=0 COOP_AREALOG=1 COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_GOD=1 COOP_STEPS=+4000:tp:$3;~3000:tp:$4;~3000:cambehind"
	EXPECT guest "door: into $1 \\(area 0 -> $2\\)"
	EXPECT host "pass around the guest in its area $2, the host's is 0"
	EXPECT host "pop: .*guest 60 m [1-9]"
	# the interior's own people, on the guest's screen (the bank has none by day, with the host inside either: its people are the street's outside)
	[ "$2" != 3 ] && EXPECT guest "area: 0 peds of other interiors not drawn here.* [1-9][0-9]* of this interior drawn, I am in area $2"
	if [ "$2" = 12 ]; then	# the station is all police (the script's SET_ZONE_PED_INFO for the host; the pass sets it for a guest alone: 2-3 cops among 30 civilians before)
		# (how many depends on where the guest looks: they are made off its screen near it or on it 40 m out; 5-7 with the test guest's view, 26-31 with the host's)
		EXPECT host "pop: peds on foot within 60 m of the guest by type[^,]* 6:([4-9]|[1-9][0-9])"
		REJECT host "pop: peds on foot within 60 m of the guest by type 4:[0-9]+ 5:[0-9]+ 6:[0-3],"	# the street's people with a cop or two
		REJECT host "pass ped made at .* type [45], area 12"
	fi
	REJECT guest "no room for a mirror ped|DESYNC|CRASH"
}
_vc_door_peds_host(){
	RUN -t 75 -h "COOP_QUIET=0 COOP_CLOCK=13 COOP_POPLOG=2 COOP_AREALOG=1 COOP_AUDIT=1 COOP_GOD=1 $_vc_door_globals COOP_STEPS=+4000:tp:$3;~3000:tp:$4;~3000:cambehind" -g "COOP_QUIET=0 COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_GOD=1"
	EXPECT host "script area 0 -> $2$"
	EXPECT host "pop: .*host 60 m [1-9]"
	[ "$2" != 3 ] && EXPECT host "area: 0 peds of other interiors not drawn here.* [1-9][0-9]* of this interior drawn, I am in area $2"
	[ "$2" = 12 ] && EXPECT host "pop: peds on foot within 60 m of the host by type.* 6:(1[5-9]|[2-9][0-9])"
	:	# (the last line's status is the function's)
	REJECT guest "no room for a mirror ped|DESYNC|CRASH"
}
_vc_doors(){	# key: name area outside in-spot out-spot
	case $1 in
	strip) echo "strip club|5|97.7,-1472.2,9.7|95.3,-1468.3,9.5|92.23,-1463.1,9.5";;
	hotel) echo "hotel|1|238,-1277.3,11|226,-1277.3,11.5|231,-1277.3,11.5";;	# its boxes overlap (the area decides): in by the in box's own part, out by the out box's
	area11) echo "area 11|11|26.7,-1333,12|26.95,-1328.3,11.5|26.73,-1329.8,12";;	# the way in at street height: a hint of z 13 set the guest on the canopy (15.9), outside the spot
	malibu) echo "malibu|17|493.1,-82.4,9.8|491,-77.7,10.4|488.6,-75.4,10.4";;
	cafe) echo "cafe|7|-1170,-603,11|-1170,-609,11|-1170,-606.5,11";;
	downtown) echo "downtown|10|-667.8,1206,11|-667.85,1211.9,11|-667.8,1217.8,11";;
	bank) echo "bank|3|-890,-341,12.5|-896.5,-341,13.4|-900,-340.9,13.4";;
	mall1) echo "mall|4|449.7,992.2,17|449,997.9,17.5|448.6,1001.9,18";;
	mansion) echo "mansion front|2|-378,-546,17|-378.5,-556.5,19.5|-378.5,-552.5,19.5";;
	police) echo "police station|12|399.38,-468.6,10.7|395.88,-473.63,11.4|396.58,-471.69,11.4";;	# the script's angled areas, their middles
	esac
}
_vc_door(){ VCONLY || return 0; local IFS='|'; set -- $1 $(_vc_doors $2); unset IFS; _vc_door_$1 "$2" "$3" "$4" "$5" "$6"; }	# side key
scn_vc_door_malibu_guest(){ _vc_door guest malibu; }
scn_vc_door_malibu_host(){ _vc_door host malibu; }
scn_vc_door_malibu_both(){ _vc_door both malibu; }
scn_vc_door_host_guest_bike(){	# the host walks into the Ammu-Nation range while the guest rides a bike elsewhere: the door's "on a bike?" is the host's (the guest's was taken for it: deleted, the guest moved to the door, the host left on a black screen)
	VCONLY || return 0
	local IFS='|'; set -- $(_vc_doors downtown); unset IFS
	RUN -t 90 -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=pcj600 COOP_SPAWNAT=1300,-868,15,0 COOP_AUDIT=1 COOP_GOD=1 $_vc_door_globals COOP_STEPS=+18000:tp:$3;~3000:tp:$4" -g "COOP_ENTERCAR=+5000 COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_GOD=1"
	EXPECT host "guest took seat 0 of vehicle"
	EXPECT host "script area 0 -> $2$"
	EXPECT host "the host's own fade is over"
	REJECT host "its own check started this|the guest is the one in a car|guest left vehicle|the screen was black"
	REJECT guest "player out at wall|DESYNC|CRASH"
}
scn_vc_door_host_on_guest_bike(){	# the host rides in on the pillion of the guest's bike: both go in on foot and the bike stays at the door (the script would delete it)
	VCONLY || return 0
	local IFS='|'; set -- $(_vc_doors downtown); unset IFS
	# both get on in the street by the shop: a far warp of the bike threw them off before the ground was in. Then one hop into the way in's spot, along the wall
	RUN -t 90 -h "COOP_HOSTENTER=+17000 COOP_AUDIT=1 COOP_GOD=1 $_vc_door_globals COOP_STEPS=+1000:tp:-670,1190,11;~2000:spawn:pcj600:-666.2,1193,0,10.3;~500:cue:1;~24000:tpguest:-667.85,1210.9,11,90" -g "COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_GOD=1 COOP_STEPS=@cue:1:tp:-664,1190,11;~3000:enter:0:wait"
	EXPECT host "guest took seat 0 of vehicle"
	EXPECT host "host vehicle [0-9]+ seat 1 "
	EXPECT host "door: the guest's bike [0-9]+ is not deleted"
	EXPECT host "script area 0 -> $2$"
	EXPECT host "the host's own fade is over"
	REJECT host "its own check started this|the screen was black|CRASH"
	EXPECT guest "door: I leave my vehicle at the door"
	EXPECT guest "door: into $1 \(area 0 -> $2\)"
	REJECT guest "DESYNC|CRASH"
}
scn_vc_door_host_bike_guest_pillion(){	# ... and the guest on the pillion of the host's bike: the same
	VCONLY || return 0
	local IFS='|'; set -- $(_vc_doors downtown); unset IFS
	RUN -t 90 -h "COOP_HOSTWALK=+900000 COOP_AUDIT=1 COOP_GOD=1 $_vc_door_globals COOP_STEPS=+1000:tp:-670,1190,11;~2000:spawn:pcj600:-666.2,1193,0,10.3;~1000:enter:0;~1000:cue:1;~20000:tp:-667.85,1210.9,11,90" -g "COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_GOD=1 COOP_STEPS=@cue:1:tp:-664,1190,11;~3000:enter:1:wait"
	EXPECT host "guest took seat 1 of vehicle"
	EXPECT host "door: the guest's bike [0-9]+ is not deleted"
	EXPECT host "script area 0 -> $2$"
	EXPECT host "the host's own fade is over"
	EXPECT guest "door: into $1 \(area [0-9]+ -> $2\)"
	REJECT host "its own check started this|the screen was black|CRASH"
	REJECT guest "DESYNC|CRASH"
}
_ride_mall(){	# driver host|guest, the other aboard 0|1: a bike into the mall and out again
	VCONLY || return 0
	local hs gs hx="" in="fling:449.5,991,17.8:0,8,0" out="fling:448.5,1010,19:0,-8,0"
	hs="+1000:tp:447,972,12;~2500:spawn:pcj600:449.5,972,0,11.5;~500:cue:1"; gs="@cue:1:tp:452,972,12"
	if [ $1 = host ]; then
		hs="$hs;~1500:enter:0:wait;~16000:$in;~12000:$out"; hx="COOP_HOSTWALK=+900000"
		[ $2 = 1 ] && gs="$gs;~6000:enter:1:wait"
	else
		gs="$gs;~3000:enter:0:wait;~16000:$in;~12000:$out"
		[ $2 = 1 ] && hx="COOP_HOSTENTER=+14000"
	fi
	RUN -t 70 -h "$hx COOP_AUDIT=1 COOP_GOD=1 COOP_SETGLOBAL=1084:1,251:1,1001:2,999:1 COOP_STEPS=$hs" -g "COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_GOD=1 COOP_STEPS=$gs"
	if [ $1 = guest -o $2 = 1 ]; then EXPECT guest "door: into mall"; EXPECT guest "door: out of mall"; fi
	if [ $1 = host -o $2 = 1 ]; then EXPECT host "script area 0 -> 4$"; EXPECT host "script area 4 -> 0$"; fi
	[ $1$2 = guest1 ] && EXPECT host "door: in the guest's vehicle to" 2
	REJECT host "moves the host out|DESYNC|CRASH"
	REJECT guest "the host does not go|DESYNC|CRASH"
}
scn_ride_mall_guest(){ _ride_mall guest 0; }
scn_ride_mall_guest_host_pillion(){ _ride_mall guest 1; }
scn_ride_mall_host(){ _ride_mall host 0; }
scn_ride_mall_host_guest_pillion(){ _ride_mall host 1; }
scn_vc_contact_law1_guest(){	# the guest alone reaches Ken's contact (the main script's own thread LAW1, main.scm 45576): its fade out, the mission's fades and its end run through on both screens
	VCONLY || return 0
	RUN -t 230 -d "host:mission passed: LAW_1|mission failed" -h "COOP_MISSIONLOG=1 COOP_MISSIONPEDS=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:startscript:45576;@2246:tp:95.4,-1135.5,9.4,0;@3598:tp:-237,-1360.1,7.1,0;@10347:tpcrew:101.8,-1479.1,10.4,0" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=+5000:tp:113,-830,-100;~3000:tp:119.2,-826.9,9.7"
	EXPECT host "law1: mission launch, screen fade status 2"
	EXPECT guest "fade out from the host at wall"
	EXPECT guest "fade in from the host at wall"
	EXPECT host "mission passed: LAW_1"
	REJECT host "mission failed|mission launch refused|the screen was black|SCRIPT DECODE FAULT|CRASH"
	REJECT guest "DESYNC|SCRIPT DECODE FAULT|CRASH"
}
scn_vc_dark_ends(){	# a black screen on the host that no script ends: it fades back in by itself
	VCONLY || return 0
	RUN -t 60 -d "host:the screen was black for 1[0-9]+ ms" -h "COOP_AUDIT=1 COOP_STEPS=+5000:fadeout"
	EXPECT host "the screen was black for 1[0-9]+ ms with nothing to end it: it fades in$"
}
scn_vc_dark_esc(){	# ... and Esc brings it back at once, with the pause menu
	VCONLY || return 0
	RUN -t 60 -d "host:the pause menu opens" -h "COOP_AUDIT=1 COOP_STEPS=+5000:fadeout;~4000:esc"
	EXPECT host "the screen was black for [23][0-9]+ ms with nothing to end it: it fades in and the pause menu opens"
	REJECT host "the screen was black for 1[0-9][0-9][0-9][0-9] ms"
}
scn_vc_door_police_guest(){ _vc_door guest police; }
scn_vc_door_police_peds_guest(){ _vc_door peds_guest police; }
scn_vc_door_police_peds_host(){ _vc_door peds_host police; }
# The people of an interior belong to it: a player outside (or in another interior) does not see them and its shots pass them. $1 who is inside,
# $2 key: the other player stands at the door outside (the mall's shoppers walked in the empty shell, the station's police behind its wall)
_vc_area_peds(){
	VCONLY || return 0
	local IFS='|'; set -- $1 $(_vc_doors $2); unset IFS	# $1 side, $2 name, $3 area, $4 outside, $5 in-spot, $6 out-spot
	local in="+4000:tp:$4;~3000:tp:$5" out="+4000:tp:$4" env="COOP_QUIET=0 COOP_CLOCK=13 COOP_AREALOG=1 COOP_GOD=1"
	local inside=guest outside=host
	[ "$1" = host ] && { inside=host; outside=guest; }
	if [ "$1" = host ]; then
		RUN -t 60 -h "$env $_vc_door_globals COOP_STEPS=$in" -g "$env COOP_NOFOLLOW=1 COOP_STEPS=$out" -d "guest:area: [1-9][0-9]* peds of other interiors not drawn here.*I am in area 0;guest:area: a shot at ped"
	else
		RUN -t 60 -h "$env $_vc_door_globals COOP_STEPS=$out" -g "$env COOP_NOFOLLOW=1 COOP_STEPS=$in" -d "host:area: [1-9][0-9]* peds of other interiors not drawn here.*I am in area 0;host:area: a shot at ped"
	fi
	EXPECT $outside "area: [1-9][0-9]* peds of other interiors not drawn here \\(by area $3:[0-9]+\\).*I am in area 0"
	EXPECT $outside "area: a shot at ped [0-9]+ of area $3 from area 0 passes it \\(without the rule it stops at it\\)"
	EXPECT $inside "area: 0 peds of other interiors not drawn here.* [1-9][0-9]* of this interior drawn, I am in area $3"
	REJECT $outside "area: a shot at ped .* stops at it \\("
	EXPECT $outside "area: a blast of mine spares ped [0-9]+ of area $3"
	REJECT $outside "area: a blast of mine hurts"
	REJECT $inside "area: [1-9][0-9]* peds of other interiors not drawn here.*I am in area $3"
	REJECT guest "no room for a mirror ped|DESYNC|CRASH"
}
scn_vc_area_peds_police_host(){ _vc_area_peds host police; }
scn_vc_area_peds_police_guest(){ _vc_area_peds guest police; }
scn_vc_area_peds_mall_host(){ _vc_area_peds host mall1; }
scn_vc_area_peds_mall_guest(){ _vc_area_peds guest mall1; }
# The station past its lobby is out of bounds out of uniform: the script gives the host two stars there, the host gives the guest's level the same
scn_vc_police_wanted_guest(){
	VCONLY || return 0
	local IFS='|'; set -- $(_vc_doors police); unset IFS
	RUN -t 75 -h "COOP_QUIET=0 COOP_CLOCK=13 COOP_COPLOG=1 COOP_KEEPWANTED=1 $_vc_door_globals" -g "COOP_QUIET=0 COOP_COPLOG=1 COOP_KEEPWANTED=1 COOP_NOFOLLOW=1 COOP_STEPS=+4000:tp:$3;~3000:tp:$4;~20000:tp:384.0,-473.0,11.4" \
		-d "guest:cops: .* [1-9][0-9]* in pursuit.*my wanted level 2"
	EXPECT guest "cops: .* [1-9][0-9]* in pursuit.*my wanted level 2"	# and the station's officers (the guest's own to run) go for it
	REJECT guest "cops: .* [1-9][0-9]* in pursuit.*my wanted level 0"
	EXPECT guest "door: into police station"
	EXPECT host "police station: the guest is past the lobby out of uniform at 38[0-9]"
	EXPECT host "stand-in wanted: .* 2 "
	REJECT host "police station: the guest is past the lobby out of uniform at 39[0-9]"	# the lobby itself is free
}
# The interiors only cutscenes use (the lawyer's office 6, the film studio 9, the print works 18: no door, no player ever stands there): the host's
# script sets the area for the scene, the guest shows the host's area while the scene runs and its own floor's again after
_vc_cut_area(){	# area
	VCONLY || return 0
	RUN -t 45 -h "COOP_TESTCUT=+3000 COOP_AUDIT=1 COOP_STEPS=+2000:area:$1;~22000:area:0" -g "COOP_TESTCUT=+3000 COOP_AUDIT=1 COOP_NOFOLLOW=1" \
		-d "guest:^\\[COOP\\] area $1 -> 0 "
	EXPECT host "test: step area: 0 -> $1"
	EXPECT guest "cutscene replay [0-9]+: type 1 jb"
	EXPECT guest "^\\[COOP\\] area 0 -> $1 \\(the host's scene\\)"
	EXPECT guest "^\\[COOP\\] area $1 -> 0 \\(the floor I stand on\\)"	# (the scene ends with the host still in the area: the guest beside it takes it, then follows it out)
	REJECT guest "DESYNC|CRASH"
}
scn_vc_cut_area_lawyers(){ _vc_cut_area 6; }
# A hideout garage stores a car: the host buys El Swanko Casa (mission 44: its garage becomes a hideout one), a street car (spawn ...:street; a script's car is never stored)
# is parked inside, the player walks out and away (the door shuts: stored), comes back to the door (it opens: put back). By the host, and by the guest with the host away.
scn_vc_hideout_garage_host(){ VCONLY || return 0
	RUN -t 110 -d "host:hideout garage .type 16. put back car" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:money:200000;~500:launch:44;~25000:tp:440,650,-100;~800:spawn:infernus:440,654,0:street;~2000:enter;~2500:tp:454,638.4,11.5,0;~4000:exit;~4000:tp:440,655,-100;~3000:tp:300,500,-100;~8000:tp:440,640,-100;~3000:tp:447.5,638.4,-100" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1"
	EXPECT host "mission finished: buypro5"
	EXPECT host "hideout garage \\(type 16\\) stored 1 cars"
	EXPECT host "hideout garage \\(type 16\\) put back car [0-9]+ \\(model 141\\)"
	EXPECT guest "garage 15 state 0 -> 3"
}
scn_vc_hideout_garage_guest(){ VCONLY || return 0
	RUN -t 120 -d "host:hideout garage .type 16. put back car" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:money:200000;~500:launch:44;~25000:tp:440,650,-100;~800:spawn:infernus:440,654,0:street;~500:cue:1;~4000:tp:300,500,-100" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:438,652,-100;~2500:enter;~3500:tp:454,638.4,11.5,0;~4000:exit;~4000:tp:440,655,-100;~3000:tp:330,520,-100;~8000:tp:440,640,-100;~3000:tp:447.5,638.4,-100"
	EXPECT host "garage 15: the guest is its customer"
	EXPECT host "hideout garage \\(type 16\\) stored 1 cars"
	EXPECT host "hideout garage \\(type 16\\) put back car [0-9]+ \\(model 141\\)"
	REJECT host "hideout garage keeps the guest's car"
	REJECT guest "DESYNC|CRASH"
}
# The Sunshine Autos import list with a guest delivery: the host buys the showroom (mission 37: the garage becomes list 1's), a Stallion (on that list) stands in the yard,
# the guest drives it to the garage door (it opens for the guest), parks inside, gets out and walks out: the garage takes the car and the guest reads "delivered" (GA_13).
scn_vc_import_garage_guest(){ VCONLY || return 0
	RUN -t 120 -d "host:import garage type [0-9]+ took model;guest:garage message GA_13 from the host" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:money:200000;~500:launch:37;~30000:tp:-985,-830,7.5;~800:spawn:rancher:-980,-832,180,7.2:street;~500:cue:1;~4000:tp:-1100,-700,-100" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:-988,-832,7.5;~2500:enter;~3500:tp:-972,-837,7.2,180;~5000:tp:-972,-851.5,7,180;~3000:exit;~4000:tp:-972,-834,7.5"
	EXPECT host "mission finished: carbuy1"
	EXPECT host "garage 7: the guest is its customer"
	EXPECT host "import garage type 8 took model [0-9]+"
	EXPECT guest "garage 7 state 0 -> 3"
	EXPECT guest "garage message GA_13 from the host"
	REJECT guest "DESYNC|CRASH"
}
# Three old notes of root notes.txt (written for III), checked on VC.
# "the police helicopter never chases the guest on its own": the guest at four stars 2 km from a clean host gets its own heli
scn_vc_heli_for_guest(){ VCONLY || return 0
	RUN -t 90 -d "host:police by player: host cars [0-9]+ helis 0, guest cars [0-9]+ helis 1" -h "COOP_AUDIT=1 COOP_GUESTWANTED=+6000 COOP_GUESTWANTEDLEVEL=4 COOP_KEEPWANTED=1 COOP_COPLOG=1" -g "COOP_AUDIT=1 COOP_GOD=1 COOP_NOFOLLOW=1 COOP_KEEPWANTED=1 COOP_STEPS=+2000:tp:-670,1190,-100"
	EXPECT host "police heli made for the guest \\(its stars, the host is clean\\)"
	EXPECT host "police by player: host cars [0-9]+ helis 0, guest cars [0-9]+ helis 1"
}
# "the guest can drown standing on a boat in strong waves": the guest stands on the deck of the host's Tropic (the host on its roof) in a storm's waves for 20 s and lives.
# Not on a Reefer: its cabin roof and bow shed both players into the sea within seconds, the host too, waves or none (the water kills in VC).
scn_vc_boat_deck_waves_guest(){ VCONLY || return 0
	RUN -t 60 -d "guest:test: step where#2" -h "COOP_AUDIT=1 COOP_WIND=1 COOP_VITALS=1 COOP_VITALSFAST=1 COOP_STEPS=+2000:tp:-690,-300,-100;~500:spawn:tropic:-700,-300,0;~1500:tp:-700,-300,9;~4000:where;~500:cue:1;~20000:where" -g "COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_WIND=1 COOP_VITALS=1 COOP_VITALSFAST=1 COOP_STEPS=@cue:1:toother:0,-3;~3000:where;~17000:where"
	EXPECT guest "boat [-0-9. ]+ ped [-0-9. ]+ standing 1 surf 1"
	REJECT guest "vitals guest: health ([0-9]|[1-8][0-9]) "
	REJECT guest "my life 1 starts"
	REJECT host "guest died"
}
# "the guest can move in many mission cutscenes": the host's mission cutscene kept (not skipped), the guest's walk key held 3 s in it moves it nowhere (controls held),
# the same key after the cutscene does
scn_vc_cutscene_guest_still(){ VCONLY || return 0
	RUN -t 90 -d "guest:test: step where#4" -h "COOP_AUDIT=1 COOP_GOD=1 COOP_KEEPCUTS=1 COOP_STEPS=+3000:launch:19" -g "COOP_AUDIT=1 COOP_GOD=1 COOP_NOFOLLOW=1 COOP_STEPS=+10000:where;~200:key:left:3000;~3500:where;+55000:where;~200:key:left:2000;~2500:where"
	EXPECT guest "cutscene [Tt][Ee][Xx]_3 started"	# the guest's copy keeps the script's spelling (tex_3), the host's is upper case
	EXPECT guest "test: step where: at 26[67].[0-9] -23[45].[0-9] 12.[0-9], .* controls held 1" 2	# the mission moves the host to its start, the guest beside it goes along: 266.6 -234.5
	EXPECT guest "test: step where: at 26[0-9.]+ -2(3[7-9]|4[0-9])[0-9.]* .* controls held 0"
}
# The shortcut taxi after a failed mission, with both players: the host dies in TEX_3, the taxi waits at its hospital, the guest sits in the back,
# the host gets in by the key: the taxi takes both to the mission's start (the guest rides on with it until it gets out itself).
scn_vc_shortcut_taxi_both(){ VCONLY || return 0
	RUN -t 110 -d "host:shortcut taxi arrived;guest:test: step where#2" -h "COOP_AUDIT=1 COOP_MISSIONLOG=1 COOP_STEPS=+3000:launch:19;~14000:diehost;~28000:tocar;~300:where;~500:cue:1;~5000:key:triangle;~22000:where" -g "COOP_AUDIT=1 COOP_GOD=1 COOP_NOFOLLOW=1 COOP_STEPS=@cue:1:toother:2,2;~1500:enter:2;~2000:where;~22000:where"
	EXPECT host "shortcut taxi waits at -103 -948 10, its drop-off 253 -231 10"
	EXPECT host "shortcut taxi leaves with the player, 2 seats taken"
	EXPECT host "shortcut taxi arrived at 25[0-9] -22[0-9]"
	EXPECT guest "test: step where: at -10[0-9.]+ -94[0-9.]+ .* in vehicle 1"
	EXPECT guest "test: step where: at [23][0-9][0-9.]+ -[0-9.]+ .* in vehicle 1"	# rode along; the taxi drives on with a passenger still in it once the host is out
	REJECT guest "DESYNC|CRASH"
}
# The shortcut taxi for the guest: the guest dies in the host's TEX_3 (the mission fails), wakes at the hospital, the host makes a taxi there for it,
# the guest's enter key at it is a passenger entry, the taxi takes it to the mission's start and the guest gets out by itself.
scn_vc_shortcut_taxi_guest(){ VCONLY || return 0
	RUN -t 120 -d "guest:test: step where#2" -h "COOP_AUDIT=1 COOP_MISSIONLOG=1 COOP_GOD=1 COOP_HURTAVATAR=+18000 COOP_HURTDMG=2500 COOP_STEPS=+3000:launch:19" -g "COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_STEPS=+42000:tocar:kaufman;~2000:key:triangle;~22000:where;~8000:where"
	EXPECT host "mission failed"
	EXPECT host "shortcut taxi waits at -103 -948 10 for the guest, its drop-off 253 -231 10"
	EXPECT host "shortcut taxi leaves with the guest"
	EXPECT host "shortcut taxi arrived with the guest at 25[0-9] -2[23][0-9]"
	EXPECT guest "shortcut taxi: my enter key, a passenger entry"
	EXPECT guest "shortcut taxi: I ride"
	EXPECT guest "shortcut taxi: I get out"
	EXPECT guest "shortcut taxi: I am out"
	REJECT guest "shortcut taxi: my ride ended early"	# the ride began again while the guest was still getting out
	EXPECT guest "test: step where: at 25[0-9.]+ -22[0-9.]+ .* in vehicle 0, .* on ground 1"
	REJECT guest "my ride ended early|DESYNC|CRASH"
	REJECT host "shortcut taxi for the guest given up"
}
scn_vc_never_targetted_guest(){ VCONLY || return 0	# SET_CHAR_NEVER_TARGETTED reaches the guest's mirror of the ped (its auto-aim skips it too)
	RUN -t 50 -d "guest:mirror ped never targetted: 1" -h "COOP_STEPS=+3000:spawnped:bmost:1;~2500:notarget"
	EXPECT host "test: step notarget: set"
	EXPECT guest "mirror ped never targetted: 1"
}
scn_vc_hunter_host(){ VCONLY || return 0	# the host flies a Hunter: its rockets fly from the guest's copy (CoopPacket.vehRockets) and end without a second blast, its gun rounds are drawn there
	RUN -t 60 -d "guest:the host's vehicle [0-9]+ fired [0-9]+ rocket pair;guest:the other player's gunship fired" -h "COOP_STEPS=+3000:spawn:hunter:103,-833;~1500:enter;~7000:fire;~2000:gunship;~500:gunship"
	EXPECT guest "the host's vehicle [0-9]+ fired [0-9]+ rocket pair"
	EXPECT guest "the other player's gunship fired"
	REJECT guest "DESYNC"
}
scn_vc_hunter_guest(){ VCONLY || return 0	# the guest flies a Hunter: the host shows its rockets in flight (CoopProj) and its gun rounds
	RUN -t 60 -d "host:guest's projectile type [0-9]+ in flight shown;host:the other player's gunship fired" -h "COOP_STEPS=+3000:spawn:hunter:103,-833" -g "COOP_STEPS=+6000:enter;~7000:fire;~2000:gunship;~500:gunship"
	EXPECT host "guest's projectile type [0-9]+ in flight shown"
	EXPECT host "the other player's gunship fired"
}
scn_vc_stunt_guest(){ VCONLY || return 0	# the guest's wheelie result reaches the host's GET_WHEELIE_STATS (EV_GAME 1): the stunt bonus script pays it
	RUN -t 60 -d "host:script reads the guest's stunt: 0 6000 0" -h "COOP_STEPS=+3000:spawn:admiral:103,-833" -g "COOP_STEPS=+6000:enter;~7000:stunt:6000"	# (the HJ script polls only while a player sits in a car)
	EXPECT guest "my stunt goes to the host: two wheels 0 ms, wheelie 6000 ms"
	EXPECT host "script reads the guest's stunt: 0 6000 0"
}
scn_vc_throw_power(){ VCONLY || return 0	# the host throws a grenade at power 0.80: its avatar on the guest's screen throws as hard (CoopPacket.hidden bits 1-7; it threw at 0.3 and the grenade landed elsewhere)
	RUN -t 50 -d "guest:the avatar throws with power 0.80" -h "COOP_GOD=1 COOP_STEPS=+4000:throw:arm;~2000:throw:80" -g "COOP_GOD=1"
	EXPECT host "test: step throw: power 0.80 .thrown."
	EXPECT guest "the avatar throws with power 0.80"
}
scn_vc_alarm_guest(){ VCONLY || return 0	# the guest gets into a parked car with an armed alarm: the alarm goes off on the host and rings on the guest
	RUN -t 60 -d "guest:the alarm of [0-9]+ rings" -h "COOP_STEPS=+3000:spawn:admiral:103,-833;~1500:armalarm" -g "COOP_STEPS=+7000:enter"
	EXPECT host "the guest set off the alarm of vehicle"
	EXPECT guest "the alarm of [0-9]+ rings"
}
scn_vc_script_events2_guest(){ VCONLY || return 0	# more of what the script sets for the player, applied on the guest: rain, HUD flash, shut up, mood, announcement, drive-by gun, forward speed, health, weapons removed
	RUN -t 60 -d "guest:script flashes HUD item 0 for the guest" -h "COOP_STEPS=+3000:spawn:admiral:103,-833;~9000:cut:97:1;~400:cut:99:3;~400:cut:104:1;~400:cut:105:1:5000;~400:cut:100:0;~400:cut:101:60;~400:cut:63:10:500;~400:cut:59:80;~400:cut:58;~400:cut:97:0;~400:cut:104:0;~400:cut:99:0" -g "COOP_STEPS=+6000:enter"
	EXPECT guest "script forces rain 1 for the guest"
	EXPECT guest "script flashes HUD item 3 for the guest"
	EXPECT guest "script shuts the player up 1 for the guest"
	EXPECT guest "script mood 1 for 5000 ms for the guest"
	EXPECT guest "script radio announcement 0 for the guest"
	EXPECT guest "script drive-by weapon for the guest .60 rounds."
	EXPECT guest "script car flag 10 value 500 for the car the guest drives"
	EXPECT guest "script health 80 for the guest"
	EXPECT guest "script weapons removed for the guest"
}
scn_vc_mission_by_script(){ VCONLY || return 0	# a mission started by the main script's own LOAD_AND_LAUNCH_MISSION (a contact thread's launch, main.scm 45565: mission 2, then its loop), not the test's launch: another mod that picks the mission there (Rainbomizer's mission randomizer) does so on the host, the guest mirrors the one that runs
	# a mission runs in mission space (offset >= 0; the always-running subscripts print negative ones) and its cutscene plays for the guest
	RUN -t 60 -d "host:test: step startscript: thread;host:mission script [a-z0-9_]+ at [0-9];guest:cutscene [a-z0-9_]+ started" -h "COOP_AUDIT=1 COOP_MISSIONLOG=1 COOP_STEPS=+1000:startscript:${MBS_AT:-45565}" -g "COOP_AUDIT=1"
	EXPECT host "test: step startscript: thread at ${MBS_AT:-45565} started"
	EXPECT host "mission script [a-z0-9_]+ at [0-9]"
	EXPECT guest "cutscene [a-z0-9_]+ started"
	REJECT host "CRASH|SCRIPT DECODE FAULT"
	REJECT guest "CRASH"
}

# --- story missions, odd jobs and the rest: one file per mission in tools/missions/vc-<key>.sh
for _f in "$(dirname "${BASH_SOURCE[0]}")"/missions/*.sh; do [ -e "$_f" ] && source "$_f"; done; unset _f
# the Vice City versions wrap the scenarios of core/tools/scenarios.sh written for III places (see missions/vc-repoint.sh): again, after everything
[ -e "$(dirname "${BASH_SOURCE[0]}")/missions/vc-repoint.sh" ] && source "$(dirname "${BASH_SOURCE[0]}")/missions/vc-repoint.sh"

# ---- Street life against one player alone (the user: always traffic and people round both players, wherever they are; never more than a single
# player sees). POP_FLOORS (core/tools/scenarios.sh) checks each player's people on foot and moving traffic within 60 m against POP_FLOOR below:
# about two thirds of the median a solo game (RUN -s: the host's game alone) measured at the same spot, 13:00, the game's own amounts
# (gta3.ini absent: 0.6 of the exe's 25 street peds, 40 interior peds and 12 cars: 15, 24 and 7). A throw-away solo run at the spot (RUN -s) measures them again.
POP_FLOOR(){	# spot peds|moving
	local k="$1 $2"
	case $k in	# solo medians 2026-12-08 (peds/moving): shop 9/2, shop2 8/1, street 8/1, vicepoint 9/0.5, havana 4/3, hand 8/3, drive 7.5/1;
		# inside (4 runs each vary): mall 3-10, police station 6, bank 2-5, mansion 0-4, Malibu, hotel, strip club, cafe, downtown, area 11 none (no floor there)
	"shop peds") echo 5;; "shop moving") echo 1;;
	"shop2 peds"|"street peds"|"hand peds"|"drive peds") echo 4;;
	"vicepoint peds") echo 5;;
	"havana peds") echo 2;;	# moving traffic there and at the hand-test spot: some runs' median is 0, so no floor
	"in_mall1 peds") echo 3;; "in_police peds") echo 3;; "in_bank peds") echo 2;;	# the mansion: one player alone met 0 to 4, no floor
	*) ;;
	esac
}
_vc_pop_area(){ local IFS='|'; set -- $(_vc_doors $1); echo "$2"; }
_vc_pop_steps(){ local at=$1 IFS='|'; set -- $(_vc_doors $2); echo "+$at:tp:$3;~3000:tp:$4;~3000:cambehind"; }	# start-ms key: walk in by the door
scn_vc_pop_drive(){ VCONLY || return 0	# the guest drives through Ocean Beach, the host far off in Little Havana: traffic and people round the moving guest
	RUN -t 90 -h "COOP_QUIET=0 COOP_CLOCK=13 COOP_POPLOG=1 COOP_GOTO=street COOP_SPAWNCAR=+0 COOP_SPAWNAT=250,-590,11,330 COOP_SPAWNMODEL=taxi COOP_SPAWNONROAD=1 COOP_STEPS=+6000:tp:-833,-348,10.5" -g "COOP_QUIET=0 COOP_POPLOG=1 COOP_NOFOLLOW=1 COOP_GOTO=street COOP_ENTERCAR=+2500 COOP_ENTERMODEL=taxi COOP_AUTODRIVE=+5000 COOP_AUTOSPEED=20"
	EXPECT guest "test: the traffic AI drives my car"
	POP_FLOORS guest drive 0; POP_FLOORS host havana 0
}
# Interiors (the doors of _vc_doors): one player alone inside (solo), the host inside and the guest on the street, the reverse, both inside,
# each in another. The player that walked in is inside for the rest of the run (15 of its about 20 samples carry the interior's area: a walk
# that failed passed before), and an interior the game leaves empty (no ped in any stored run) stays empty: no street ped of either player
# leaks into it
_vc_pop_inside(){	# side key area
	local hl="pop near: host peds ([0-9]+) traffic [0-9]+ moving [0-9]+ area $3;"
	local gl="; guest peds ([0-9]+) traffic [0-9]+ moving [0-9]+ area $3,"
	local sl="pop seen: peds ([0-9]+) cars [0-9]+ moving [0-9]+ area $3\$"
	if [ $1 = host ]; then
		EXPECT host "$hl" 15
	else
		EXPECT host "$gl" 15
		EXPECT guest "$sl" 15
	fi
	# The Malibu with the host inside: 0 people of the club's area is normal. Its crowd (18 men, 17 women) is the door script's, made before the
	# area changes, so it is everyone's (area 0) and the area count never sees it; single-player has no walkers in the club beside it.
	# (A guest alone in there still gets about 11 walkers of the pass around it, which single-player lacks: not checked until that is fixed.)
	if [ $2 = malibu ] && [ $1 = host ]; then
		EXPECT host "pop: peds on foot within 60 m of the host by type 4:(1[89]|2[0-9]) 5:(1[7-9]|2[0-9])" 5
		MEDIANAFTER host "players? placed" 4 "$hl" le 0
	fi
	case $2 in strip|hotel|area11|cafe|downtown)
		if [ $1 = host ]; then
			MEDIANAFTER host "players? placed" 4 "$hl" le 0
		else
			MEDIANAFTER host "players? placed" 4 "$gl" le 0
			MEDIANAFTER guest "players? placed" 4 "$sl" le 0
		fi;;
	esac
}
_vc_pop_in(){ VCONLY || return 0	# mode key [key2]
	local a b h="COOP_QUIET=0 COOP_CLOCK=13 COOP_POPLOG=1 COOP_GOD=1 $_vc_door_globals" g="COOP_QUIET=0 COOP_POPLOG=1 COOP_NOFOLLOW=1 COOP_GOD=1"
	a=$(_vc_pop_area $2)
	case $1 in
	solo) RUN -s -t 90 -h "$h COOP_STEPS=$(_vc_pop_steps 4000 $2)"; POP_FLOORS host in_$2 $a; _vc_pop_inside host $2 $a;;
	host) RUN -t 90 -h "$h COOP_STEPS=$(_vc_pop_steps 4000 $2)" -g "$g COOP_GOTO=street"
		POP_FLOORS host in_$2 $a; POP_FLOORS guest street 0
		_vc_pop_inside host $2 $a;;
	guest) RUN -t 90 -h "$h COOP_GOTO=street" -g "$g COOP_STEPS=$(_vc_pop_steps 4000 $2)"
		POP_FLOORS host street 0; POP_FLOORS guest in_$2 $a
		_vc_pop_inside guest $2 $a;;
	both) RUN -t 90 -h "$h COOP_STEPS=$(_vc_pop_steps 4000 $2)" -g "$g COOP_STEPS=$(_vc_pop_steps 12000 $2)"
		POP_FLOORS host in_$2 $a; POP_FLOORS guest in_$2 $a
		_vc_pop_inside host $2 $a
		_vc_pop_inside guest $2 $a;;
	split) b=$(_vc_pop_area $3)
		RUN -t 90 -h "$h COOP_STEPS=$(_vc_pop_steps 4000 $2)" -g "$g COOP_STEPS=$(_vc_pop_steps 4000 $3)"
		POP_FLOORS host in_$2 $a; POP_FLOORS guest in_$3 $b
		_vc_pop_inside host $2 $a
		_vc_pop_inside guest $3 $b;;
	esac
	REJECT guest "no room for a mirror ped|DESYNC"
}
for _k in mall1 police bank malibu hotel strip mansion cafe downtown area11; do
	for _m in solo host guest both; do eval "scn_vc_pop_in_${_k}_${_m}(){ _vc_pop_in $_m $_k; }"; done
done; unset _k _m
scn_vc_pop_in_split_mall_police(){ _vc_pop_in split mall1 police; }
scn_vc_pop_in_split_malibu_bank(){ _vc_pop_in split malibu bank; }
# the extras' interface (core/docs/PLUGINS.md) with the sample extra beside co-op (core/sample/coopsample.c: core/tools/asi-build.sh sample):
# _plugin_sample both|host|guest puts it in those games; each that has it sends one event 3 s after the link
_plugin_sample(){
	local where=$1 s=$root/$BUILD/coopsample.asi
	[ -f "$s" ] || { FAIL "no $s: build it with core/tools/asi-build.sh sample"; return 0; }
	local -x ASI_HEXTRA= ASI_GEXTRA=
	[ "$where" = guest ] || ASI_HEXTRA=$s
	[ "$where" = host ] || ASI_GEXTRA=$s
	if [ "$where" = both ]; then
		RUN -t 40 -d "host:\\[coopsample\\] event in;guest:\\[coopsample\\] event in" -h "COOP_GOTO=flat COOPSAMPLE_EVENT=3000" -g "COOP_GOTO=flat,-2,7 COOPSAMPLE_EVENT=3000"
		local x; for x in host guest; do
			EXPECT $x "\\[COOP\\] plugins: coopsample.asi exports CoopPluginInit: called"
			EXPECT $x "\\[COOP\\] plugin coopsample registered as 0 \\(interface 1; feature bit 31, block tag 255, event kinds 255..255\\)"
			EXPECT $x "features here 8[0-9a-f]{7}, there 8[0-9a-f]{7}, both 8[0-9a-f]{7}"
			EXPECT $x "\\[COOP\\] plugin coopsample: the other player has it too"
			EXPECT $x "\\[coopsample\\] frame point 1 first seen"
			EXPECT $x "\\[coopsample\\] frame point 2 first seen"
			EXPECT $x "\\[coopsample\\] frame point 3 first seen"
			EXPECT $x "\\[coopsample\\] link event 1 \\(role [12], linked 0\\)"
			EXPECT $x "\\[coopsample\\] link event 2 \\(role [12], linked 1\\)"
			EXPECT $x "\\[coopsample\\] peer has me: 1 \\(players: local [0-9]+, other -?[0-9]+\\)"
			EXPECT $x "\\[coopsample\\] block in: [0-9]+ \\(4 bytes, 3 blocks so far\\)"
			EXPECT $x "\\[coopsample\\] event sent: 1"
			REJECT $x "mods: differ|VERSION MISMATCH|coopsample.*not sent|plugin coopsample refused"
		done
		EXPECT host "\\[coopsample\\] event in: kind 255: from guest at [0-9]+ \\(28 bytes\\)"
		EXPECT guest "\\[coopsample\\] event in: kind 255: from host at [0-9]+ \\(28 bytes\\)"
		return 0
	fi
	local has=host lacks=guest; [ "$where" = guest ] && { has=guest; lacks=host; }
	if [ "$where" = host ]; then
		RUN -t 40 -d "host:\\[coopsample\\] event sent;guest:mods: differ" -h "COOP_GOTO=flat COOPSAMPLE_EVENT=3000" -g "COOP_GOTO=flat,-2,7"
	else
		RUN -t 40 -d "guest:\\[coopsample\\] event sent;host:mods: differ" -h "COOP_GOTO=flat" -g "COOP_GOTO=flat,-2,7 COOPSAMPLE_EVENT=3000"
	fi
	EXPECT guest "guest entered host world"
	EXPECT $has "\\[COOP\\] plugin coopsample registered as 0"
	EXPECT $has "features here 8[0-9a-f]{7}, there 0[0-9a-f]{7}, both 0[0-9a-f]{7}"
	EXPECT $lacks "features here 0[0-9a-f]{7}, there 8[0-9a-f]{7}, both 0[0-9a-f]{7}"
	EXPECT $has "\\[COOP\\] plugin coopsample: the other player lacks it: nothing of it crosses the link"
	EXPECT $has "\\[coopsample\\] link event 2"
	EXPECT $has "\\[coopsample\\] peer has me: 0"
	EXPECT $has "\\[coopsample\\] event sent: 0"
	EXPECT $has "\\[COOP\\] plugin coopsample: event of kind 255 not sent: not linked with a player who has it"
	EXPECT $has "mods: differ from the other game's: only here \\[[^]]*coopsample.asi"
	EXPECT $lacks "mods: differ from the other game's: only here \\[[^]]*\\], only there \\[[^]]*coopsample.asi"
	EXPECT $lacks "\\[COOP\\] plugins: 0 extra\\(s\\) asked, 0 registered"
	REJECT $has "\\[coopsample\\] (block|event) in|peer has me: 1"
	REJECT $lacks "coopsample\\]|plugin coopsample|VERSION MISMATCH"
	REJECT $has "VERSION MISMATCH"
}
scn_plugin_sample_both(){ VCONLY || return 0; _plugin_sample both; }	# both run the sample: its block and event cross both ways
scn_plugin_sample_host(){ VCONLY || return 0; _plugin_sample host; }	# only the host has it: they link and play, it gets nothing, the mod warning names it
scn_plugin_sample_guest(){ VCONLY || return 0; _plugin_sample guest; }	# only the guest has it: the same the other way
# a linked guest writes no game save and loads no saved game, whoever asks: here as another mod would, through the exe's save function
# and by setting the menu's load flags; the link stays up, and no save file appears in the guest's User Files
scn_vc_guest_no_save(){ VCONLY || return 0
	RUN -t 50 -d "guest:test: still_linked" -h "COOP_GOTO=flat" \
		-g "COOP_GOTO=flat,-2,7 COOP_GUESTSAVE=+2000,7 COOP_GUESTLOADFLAGS=+6000,1 COOP_STEPS=+10000:say:still_linked"
	EXPECT guest "test: guest's save in slot 7 asked of the exe: not saved"
	EXPECT guest "guest: a game save in slot 7 refused while linked \(asked by "
	EXPECT guest "test: guest's load flags set for slot 1"
	EXPECT guest "guest: loading the saved game in slot 1 refused while linked \(asked by the menu's load flags"
	EXPECT guest "test: still_linked"
	REJECT host "link lost"
	REJECT guest "link lost"
	local f="$root/$SANDBOX/wine-join$ASI_SLOT/drive_c/users/$USER/Documents/$USERFILES/GTAVCsf7.b"
	[ ! -e "$f" ] || FAIL "guest: a save file was written: $f"
}
scn_upright_ground_ped(){	# a street ped of the host stands exactly in the plane of an upright triangle: the exe's ground check gives it a height that is no number; COOP_PATCHOFF=upright on the host shows it
	RUN -t 45 -d "host:the upright triangle is over" -h "COOP_GOTO=flat COOP_SPAWNPED=+2000 COOP_SPAWNPEDAT=98,-836,11 COOP_BADGROUND=+5000" -g "COOP_GOTO=flat,-2,7"
	EXPECT host "test: ped [0-9]+ stands in the plane of an upright triangle"
	EXPECT host "fix: ground hit of an upright triangle passed over \\(stood on\\)"
	EXPECT host "test: the upright triangle is over, ped at -?[0-9.]+ -?[0-9.]+ [0-9.]+$"
	REJECT host "went NaN|off the map|HANG|CRASH"
}
scn_upright_ground_kerb(){	# the guest stands on the road at Fort Baxter exactly in the plane of a kerb's upright side (the place of a real crash): the exe's ground check on the map gave a height that is no number; COOP_PATCHOFF=upright on the guest shows it
	RUN -t 60 -d "guest:my player held no longer" -h "COOP_TELEPORT=-1508.7,-329.4,14.7,0" -g "COOP_TELEPORT=-1511.7,-331.4,14.7,0 COOP_STANDAT=+12000 COOP_STANDPOS=-1510.74866,-331.390503,14.87"
	EXPECT guest "test: my player held at -1510.74866 -331.390503"
	EXPECT guest "fix: ground hit of an upright triangle passed over \\(model\\)"
	EXPECT guest "test: my player held no longer, at -1510.75 -331.39 1[0-9.]+$"
	REJECT guest "pose is no number|the camera had|HANG|CRASH"
}
scn_local_bike_driven(){	# local_car_driven with a pcj600: a bike a trainer made in the guest's game is a bike in the host's too, with the guest on it
	RUN -t 50 -d "guest:local car shared" -g "COOP_LOCALCAR=+1000 COOP_LOCALCAR_SIT=1 COOP_LOCALCAR_MODEL=191"
	EXPECT guest "test: local car shared 1 driven 1 ped shared 1"
	EXPECT host "guest car: vehicle [0-9]+ .model 191. made"
	EXPECT host "guest took seat 0 of vehicle"
}
