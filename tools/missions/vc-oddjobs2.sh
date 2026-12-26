# VC side jobs played by the guest (its progress counts): each job is started, the guest does the job's part and the job's own pass or counter is checked.
# Checkpoint jobs move the guest's car onto the current checkpoint blip (host step tpguest:blip; the RC toys guest step rcto:blip).
_rep(){ local i s=""; for ((i = 0; i < $1; i++)); do s+=";$2"; done; printf '%s' "$s"; }
_oj_rejects(){ REJECT host "mission failed|SCRIPT DECODE FAULT"; REJECT guest "DESYNC"; }
# Heli checkpoints (85-87): the host on foot at the pad, the guest flies a Maverick through the checkpoints
_heli_guest(){	# name launch x,y,z
	local HEALS_OK=1	# warps of the guest's heli leave its avatar behind on the host: the adrift heal puts it back
	local x=${3%%,*} r=${3#*,}; local y=${r%%,*}
	RUN -t 200 -d "host:odd job passed \\(${1,,}\\)" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=7877 COOP_STEPS=+1000:tp:$x,$y,-100;~800:spawn:maverick:$((x + 9)),$y,0;~500:cue:1;~3000:launch:$2;~1500:tpguest:blip:wait$(_rep 26 '~1300:tpguest:blip')" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:$((x + 5)),$((y + 4)),-100;~500:enter:0:wait"
	EXPECT host "the player check at [0-9]+ passed for the guest|the car check at [0-9]+ passed for the guest"
	EXPECT host "odd job passed \\(${1,,}\\)"
	_oj_rejects
}
# Trial by Dirt (88): two Sanchez at the course, each player on one; the guest rides the checkpoints (2 laps of 19)
# Test Track (89): the guest in a Landstalker at the course starts it (BMXLOOP's model check passes for it) and drives the checkpoints (they count down)
# Cone Crazy-style boat run (96, COKERUN): two Squalos at the dock, the host in one starts it, the guest takes the 26 checkpoints in the other
# RC races (94 RC Bandit, 95 RC Baron): the guest drives/flies its own RC through the checkpoints
_rc_guest(){	# name launch x,y
	local x=${3%%,*} y=${3#*,}
	RUN -t 260 -d "host:odd job passed \\(${1,,}\\)" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:$x,$y,-100;~800:spawn:topfun:$x,$((y + 4)),0;~500:cue:1;~2000:enter;~500:launch:$2;~6000:cue:2" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:$((x - 2)),$((y + 2)),-100;~500:enter:1;@cue:2:rcto:blip:wait$(_rep 56 '~1300:rcto:blip')"
	EXPECT host "race: the guest reached its checkpoint 5"
	EXPECT host "odd job passed \\(${1,,}\\)"
	_oj_rejects
}
# the host drives its RC through the checkpoints, the guest's stays at the start: the host's count passes the race
# Paramedic (76): the guest in an ambulance starts it with the side-mission key, picks up the first patient and drops it at the hospital: level 2 ($6744; its saved count $6753 resets in that frame)
scn_oddjob_ambulance_guest(){ VCONLY || return 0
	# timed: with two patients $6786 (a copy of whichever patient the script ran last) never shows the carried one's state
	RUN -t 150 -d 'host:ambulance: level 2 back to 2 patients' -h "COOP_MISSIONLOG=1 COOP_MISSIONPEDS=1 COOP_AUDIT=1 COOP_GOTO=runway COOP_SPAWNCAR=+0 COOP_SPAWNAT=-1684,-1290,15,0 COOP_SPAWNMODEL=ambulan COOP_STAGELOG=6786,6744 COOP_STEPS=+500:launch:-1;\$6786>=1:tpguest:ped:d=6;~1500:tpguest:ped:d=6;~8000:tpguest:blip;~2000:tpguest:blip;~5000:tpguest:ped:d=6;~1500:tpguest:ped:d=6;~8000:tpguest:blip;~2000:tpguest:blip" -g "COOP_GOTO=runway,0,5 COOP_GOD=1 COOP_AUDIT=1 COOP_ENTERCAR=+2500 COOP_ENTERMODEL=ambulan COOP_MISSIONKEY=+8000"
	EXPECT host "side mission [0-9]+ started by the guest"
	EXPECT host 'stage: \$6786 = 3 at wall'
	EXPECT host "ambulance: level 1 has two patients"	# since 0.19.0: both are carried before level 2
	EXPECT host "ambulance: level 2 back to 2 patients"
	_oj_rejects
}
# Firefighter (77): the guest in a fire truck starts it, drives up to the burning car and puts it out with the cannon
# Bloodring (80): the guest's own checkpoint (a random coord blip) counts: its car put on it
# Dirtring (81): the guest's bike on the checkpoints (all 32 shown at once, the nearest taken each time)
# The Shootist (66): both players on the range stands, only the guest shoots: its hits score
# Pizza (92): the host starts it on its scooter, the guest takes the second one;
# the guest faces north on its scooter (the host's 8 m south of it, out of the throw's way: beside it the throw hit it and stopped 1.5 m out), the customer ($7966) is set down where its throw to the left lands (6 m west): its delivery counts ($8006, the job's deliveries)
# Ice cream (83): a customer sent to the guest's van buys one: the sale counts ($7855)
# Race (82, Sunshine Autos): the host picks the first race (cross), both cars on the grid, the host's stopped on the start;
# after the countdown only the guest's car goes through its own checkpoints (VcRaceCommand): its count passes the race. _host: only the host's car does.
scn_oddjob_race_guest(){ VCONLY || return 0
	RUN -t 200 -d "host:odd job passed \\(race\\)" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=7436 COOP_STEPS=+1000:money:1000;~200:tp:-970,-826,-100;~1500:launch:82;~3000:cross:300;~3000:tp:-1381.9,-776,-100;~1500:spawn:infernus:-1381.9,-781.25,270;~400:spawn:infernus:-1388,-781.25,270;~500:cue:1;~1500:enter;~3000:tpguest:blip:wait$(_rep 30 '~1300:tpguest:blip')" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:-1390,-777,-100;~800:enter:0:wait"
	EXPECT host "race: the guest reached its checkpoint 5"
	REJECT host "race: the host reached its checkpoint"
	EXPECT host "odd job passed \\(race\\)"
	_oj_rejects
}
# Paramedic (76), the host's own run with a guest linked: the host starts it, picks up the first patient and drops it at the hospital (level 2); the patient is the host's to carry
# Host-side runs of the checkpoint jobs with a guest linked and standing by: the host flies or rides the checkpoints itself
# (toblip:z: at the checkpoint's own height; skip: not the blip it stands on, the guest's own first checkpoint)
_heli_host(){	# name launch x,y,z
	local x=${3%%,*} r=${3#*,}; local y=${r%%,*}
	RUN -t 200 -d "host:odd job passed \\(${1,,}\\)" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=7877 COOP_STEPS=+1000:tp:$x,$y,-100;~800:spawn:maverick:$((x + 9)),$y,0;~1500:enter;~3000:launch:$2;~1500:toblip:wait:z$(_rep 26 '~1300:toblip:z')" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1"
	EXPECT host "odd job $2 started by the host"
	EXPECT host "odd job passed \\(${1,,}\\)"
	_oj_rejects
}
# The Shootist's range (66), the host shoots its own targets with a guest on the stand beside it: the score ($3968) passes 10 (it steps by more than one, so no single value is waited for)
scn_oddjob_range_host(){ VCONLY || return 0
	RUN -t 150 -d 'host:stage: \$3968 = 1[0-9] at wall' -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=3968 COOP_STEPS=+1000:tp:-665.6,1231.9,-100;~3500:launch:66;~25000:shootobj$(_rep 60 '~600:shootobj')" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=+1500:tp:-663,1233,-100"
	EXPECT host 'stage: \$3968 = 1[0-9] at wall'
	EXPECT host "test: shootobj: host shot mission object"
	_oj_rejects
}
# Pizza (92) and ice cream (83), the host's own delivery and sale with a guest linked and standing by
# Host-side runs of three more jobs, a guest linked and standing by.
# Firefighter (77): the host in a fire truck starts it, is set 10 m short of the burning car (tp:mcar) and puts it out
# RC Baron race (95): the host flies its plane through the checkpoints, the guest's stays at the start
# Checkpoint Charlie (96): the host takes the 26 checkpoints in its Squalo, the guest sits in the other at the dock (toblip:z: the water's height, not the bridge over the first checkpoint)
