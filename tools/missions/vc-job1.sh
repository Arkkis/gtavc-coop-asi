# VC JOB_1 (mission script 67, ASSIN1 "Assassination: ASM1"): a phone talk (three mission-audio lines, ENTER skips), fade, then the target (ped model 15, armour 50, only damaged by the player) cruises in a car (model 178)
# from (121.1,-1443.6) at 32 and throws objects (model -186) from it, each one costs the counter $6304 (50 -> 0 fails); his death passes (ADD_NUMBER_OF_ASSASSINATIONS 1, $6306 1 = hunting).
# The target rides a moped (model 178 = pizzaboy, a seated ped is no mirror ped target): the guest hits the bike (hit event; the rider dies with it) or the ped when he is thrown off. Test: tp both near him once $6306 = 1 (~26 s after launch), kill him (the host: `kill`; the guest: its own hit events).
scn_mission_job_1(){ VCONLY || return 0; mission_run JOB_1 200 "COOP_STAGELOG=313,6303,6304,6305,6306 COOP_STEPS=+1000:launch:67;\$6306>=1:tp:121,-1420,10;~2500:kill:1:far:m=15"; }
scn_mission_job_1_guest(){ VCONLY || return 0
	mission_run JOB_1 200 "COOP_STAGELOG=313,6303,6304,6305,6306 COOP_STEPS=+1000:launch:67;\$6306>=1:cue:1" "COOP_STEPS=@cue:1:tp:121,-1420,10;~2500:hitcar:3000:far:m=pizzaboy;~2000:hitcar:3000:far:m=pizzaboy;~2000:kill:1:far:m=15"
}
# JOB_1 with a settings file in the host's scripts/ alone: the mod warning names it cut to its end ("~mySettingsName.ini"), and that '~'
# on screen made the exe's font read past the text: both games crashed under RenderScene as they were placed
scn_mission_job_1_mods_differ(){ VCONLY || return 0
	local d="$root/$SANDBOX/scn/files"; mkdir -p "$d"; [ -f "$d/mySettingsName.ini" ] || printf '[Settings]\nA=1\n' > "$d/mySettingsName.ini"
	local -x ASI_HEXTRA="$d/mySettingsName.ini" ASI_GEXTRA=
	scn_mission_job_1
	EXPECT host "mods: differ from the other game's: only here \[~mySettingsName.ini\], only there \[\]"
	EXPECT guest "mods: differ from the other game's: only here \[\], only there \[~mySettingsName.ini\]"
}
