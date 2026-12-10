# VC odd jobs with two players (GameOddJobCommand, coop_standin_game.inc; spare vehicles, coop_game.cpp oddJobVehicles).
# Pizza (92): the host on a pizza scooter at the first shop starts it; a second scooter is made beside it, the guest gets on and throws (look right + fire): the throw block runs for the guest too.
# Pizza scooters: a second PIZZABOY stands 2 m beside each of the four pizza generators while linked (ParkedBike), put there while both players are 50 m off; the guest rides it.
# Ice cream (83): the host in a Mr Whoopee with its jingle off starts it; the guest takes the van made beside it, plays its jingle and stands: customers (street peds put round it) are sent to the guest's van.
# an odd job ends with REGISTER_ODDJOB_MISSION_PASSED, not REGISTER_MISSION_PASSED: no "mission passed" line. _oddjob_run name secs final-stage-line host-env [guest-env]: done when $313 is back to 0.
_oddjob_run(){
	RUN -t $2 -d "host:$3" -h "COOP_MISSIONLOG=1 COOP_MISSIONPEDS=1 COOP_GOD=1 COOP_AUDIT=1 $4" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 ${5:-}"
	EXPECT host "$3"
	REJECT host "mission failed"
	REJECT guest "DESYNC"
	EXPECT guest "text from host"
}
# (above: shared by the spare odd-job files, tools/missions/spare/vc-heli1sc.sh, vc-carprk1.sh, vc-rcheli.sh)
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
# ... and the guest's own checkpoints count: its car moved onto the first one (-1289.0,1190.7 from the race start's line) once the race runs
scn_oddjob_bloodring(){ VCONLY || return 0; _arena_run 80 234; }
# Heli checkpoints (84): the host in a Maverick (on the airport runway: the pads are roofs, no room beside) starts it; a second Maverick stands a rotor's width beside it for the guest.
