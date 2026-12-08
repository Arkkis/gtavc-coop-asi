# VC odd jobs with two players (GameOddJobCommand, coop_standin_game.inc; spare vehicles, coop_game.cpp oddJobVehicles).
# Pizza (92): the host on a pizza scooter at the first shop starts it; a second scooter is made beside it, the guest gets on and throws (look right + fire): the throw block runs for the guest too.
scn_oddjob_pizza_guest(){ VCONLY || return 0
	RUN -t 70 -d "host:pizza: the guest threw one" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:-904,808,-100;~800:spawn:pizzaboy:-904,812,0;~2000:enter;~2500:cue:1" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_STEPS=@cue:1:tp:-900,808,-100;~1500:enter:0:wait;~4000:key:lookright:1500;~300:fire;~1500:key:lookright:1500;~300:fire"
	EXPECT host "odd job 92 started by the host"
	EXPECT host "mission vehicle 178 for the other player made"
	EXPECT guest "test: step enter: mirror vehicle [0-9]+ model 178"
	EXPECT host "pizza: the guest threw one"
	REJECT host "mission failed|SCRIPT DECODE FAULT"
	REJECT guest "DESYNC"
}
# Pizza scooters: a second PIZZABOY stands 2 m beside each of the four pizza generators while linked (ParkedBike), put there while both players are 50 m off; the guest rides it.
scn_oddjob_pizza_parked(){ VCONLY || return 0
	RUN -t 70 -d "guest:test: step enter: mirror vehicle [0-9]+ model 178" -h "COOP_GOD=1 COOP_STEPS=+1000:tp:-904,747,-100;~500:cue:1;~8000:tp:-912,812,-100" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_STEPS=@cue:1:tp:-900,747,-100;~8000:tp:-906,816,-100;~2500:enter:0:wait"
	EXPECT host "second pizza scooter parked at -904.[0-9] 81[01].[0-9]"
	EXPECT guest "test: step enter: mirror vehicle [0-9]+ model 178"
	REJECT host "SCRIPT DECODE FAULT"
	REJECT guest "DESYNC"
}
# Ice cream (83): the host in a Mr Whoopee with its jingle off starts it; the guest takes the van made beside it, plays its jingle and stands: customers (street peds put round it) are sent to the guest's van.
scn_oddjob_icecream_guest(){ VCONLY || return 0
	RUN -t 90 -d "host:ice cream: a customer goes to the guest's van" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:95,-840,-100;~800:spawn:mrwhoop:95,-836,0;~2000:enter;~500:launch:83;~1500:cue:1;~9000:spawnped:wfyri:4:99,-836:random" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_STEPS=@cue:1:tp:99,-840,-100;~1500:enter:0:wait;~3000:siren"
	EXPECT host "odd job 83 started by the host"
	EXPECT host "mission vehicle 153 for the other player made"
	EXPECT guest "test: step enter: mirror vehicle [0-9]+ model 153"
	EXPECT host "ice cream: a customer goes to the guest's van"
	REJECT host "mission failed|SCRIPT DECODE FAULT"
	REJECT guest "DESYNC"
}
# RC Raider (93): the guest flies its own RC helicopter through the 20 checkpoints, the host's stays at the start: the checkpoint checks on the host's RC are tried on the guest's.
_rcheli_gpts="~1300:rcto:-1290.8,-1253.5,21.4;~1300:rcto:-1369.8,-1256.4,18.2;~1300:rcto:-1482.5,-1254.7,14.9;~1300:rcto:-1573.5,-1239.7,21.8;~1300:rcto:-1785.9,-1343.8,16.0;~1300:rcto:-1793.3,-1248.5,22.1;~1300:rcto:-1689.2,-1103.1,14.0;~1300:rcto:-1774.5,-1060.9,15.0;~1300:rcto:-1793.9,-908.7,14.9;~1300:rcto:-1788.0,-884.2,42.3;~1300:rcto:-1646.7,-929.4,13.9;~1300:rcto:-1563.5,-814.6,16.2;~1300:rcto:-1514.8,-951.4,15.2;~1300:rcto:-1488.3,-892.7,26.2;~1300:rcto:-1355.3,-951.8,15.2;~1300:rcto:-1352.4,-751.1,25.8;~1300:rcto:-1240.3,-841.2,22.3;~1300:rcto:-1253.9,-1056.7,13.9;~1300:rcto:-1270.2,-1151.5,22.3;~1300:rcto:-1270.5,-1272.4,14.9"
scn_oddjob_rcheli_guestrc(){ VCONLY || return 0
	RUN -t 150 -d 'host:stage: \$8156 = 1 at wall' -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=313,8051,8052,8156 COOP_STEPS=+1000:tp:106,-1240,-100;~800:spawn:admiral:106,-1236,0;~500:cue:1;~2000:enter;~500:launch:93;\$8051>=1:cue:2" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_STEPS=@cue:1:tp:104,-1238,-100;~500:enter:1;@cue:2:rcto:-1237,-1232,15;$_rcheli_gpts"
	EXPECT host "odd job 93 started by the host"
	EXPECT host 'stage: \$8156 = 1 at wall'
	EXPECT host "the car check at [0-9]+ passed for the guest"
	REJECT host "mission failed"
	REJECT guest "DESYNC"
}
# The arenas (79 Hotring, 80 Bloodring, 81 Dirtring): the script warps the host into its car (Dirtring: the host gets on its bike) in the stadium; a second one of its model stands beside it and the guest, following the host there, gets in.
_arena_run(){	# launch-number model [host steps after the launch]
	RUN -t 90 -d "host:mission vehicle $2 for the other player made;guest:in the arena's car" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:-1105,1331,-100;~1500:launch:$1;~200:cue:1${3:-}" -g "COOP_GOD=1"
	EXPECT host "odd job $1 started by the host"
	EXPECT host "mission vehicle $2 for the other player made"
	EXPECT host "arena .*: the guest is told to sit in car"
	EXPECT guest "in the arena's car [0-9]+ \\(model $2\\)"
	REJECT host "SCRIPT DECODE FAULT"
	REJECT guest "DESYNC"
}
scn_oddjob_hotring(){ VCONLY || return 0; _arena_run 79 224; }
# Hotring for two: the guest sits in its car by itself, the race starts with the guest racing and its own laps and place shown; with
# COOP_OVALLAPS=12 the guest has done its laps at the start, so it finishes first and the race is won (the host's script passes it)
scn_oddjob_hotring_race(){ VCONLY || return 0
	RUN -t 120 -d "host:hotring: the guest won, the race is won;guest:hotring: my counters cleared" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_OVALLAPS=12 COOP_STEPS=+1000:tp:-1105,1331,-100;~1500:launch:79;~200:cue:1" -g "COOP_GOD=1"
	EXPECT guest "in the arena's car [0-9]+ \\(model 224\\)"
	EXPECT host "hotring: the race starts, the guest races"
	EXPECT guest "hotring: my car held at the start"
	EXPECT guest "hotring: my car let go"
	EXPECT guest "hotring: my laps and place shown"
	EXPECT host "hotring: the guest finishes in place 1"
	EXPECT host "hotring: the guest won, the race is won"
	EXPECT guest "hotring: my counters cleared"
	REJECT host "SCRIPT DECODE FAULT"
	REJECT guest "DESYNC"
}
# ... and the guest's own checkpoints count: its car moved onto the first one (-1289.0,1190.7 from the race start's line) once the race runs
scn_oddjob_hotring_checkpoint(){ VCONLY || return 0
	RUN -t 90 -d "host:hotring: the guest's checkpoint, next 2" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:-1105,1331,-100;~1500:launch:79;~200:cue:1" -g "COOP_GOD=1 COOP_STEPS=+30000:tp:-1289,1190.7,265.5"
	EXPECT host "hotring: the race starts, the guest races \\(laps 0, next checkpoint 1 at -1289.0 1190.7"
	EXPECT guest "test: step tp .* with the car"
	EXPECT host "hotring: the guest's checkpoint, next 2"
	REJECT host "hotring: the guest's lap 1 done"
	REJECT guest "DESYNC"
}
scn_oddjob_bloodring(){ VCONLY || return 0; _arena_run 80 234; }
scn_oddjob_dirtring(){ VCONLY || return 0; _arena_run 81 198 ';~12000:enter:0:wait'; }	# Dirtring: the host walks to its bike (not warped onto it)
# Heli checkpoints (84): the host in a Maverick (on the airport runway: the pads are roofs, no room beside) starts it; a second Maverick stands a rotor's width beside it for the guest.
scn_oddjob_heli_spare(){ VCONLY || return 0
	RUN -t 60 -d "guest:test: step enter: mirror vehicle [0-9]+ model 217" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:-1700,-1250,-100;~800:spawn:maverick:-1690,-1250,0;~2000:enter;~500:launch:84;~200:cue:1" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_STEPS=@cue:1:tp:-1690,-1240,-100;~4000:enter:0:wait"
	EXPECT host "odd job 84 started by the host"
	EXPECT host "mission vehicle 217 for the other player made"
	EXPECT guest "test: step enter: mirror vehicle [0-9]+ model 217"
	REJECT host "mission failed"
	REJECT guest "DESYNC"
}
