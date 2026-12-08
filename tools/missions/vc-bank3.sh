# VC BANK_3 (mission script 23, BANKJO3 "BANKJ3", Bank Job 3: the race against Hilary): cutscenes BANK_3A (60 s) and BANK_3B (24 s) (skipped on the host), the player and Hilary (ped 111 in car 206, cruise 45, only damaged by the player)
# each in a car (the player's: 135 at 483.2,-149.4), a talk through fixed cameras, then 18 checkpoints through Vice City ((479,-174.7) ... (517.6,-74.8), a coronas pair, LOCATE_PLAYER_IN_CAR_3D 6x6x6): `$4013` counts the player's,
# `$3997` Hilary's (the first to 18 wins: she must not), a timer ("R_TIME"), the roads in the race box switched off at the start and on at the end, a wanted level of 2 at a stage ($4088). The test sits in the car and
# sets it down on checkpoint k as `$4013` reaches k-1 (instant hops: Hilary, who drives, stays behind).
# Linked, the start waits for both players stopped at the grid, each in a vehicle (VcRaceCommand): a second Sentinel beside the player's for the guest.
bank3_grid='COOP_STAGELOG=313,4013,3997,4088 COOP_STEPS=+1000:launch:23;~25000:spawn:sentinel:487.4,-149.4,0;~300:cue:1'
bank3_guest='COOP_STEPS=@cue:1:tp:489.5,-147,-100;~800:enter:0:wait'
scn_mission_bank_3(){ VCONLY || return 0; mission_run BANK_3 240 "$bank3_grid;~15000:tp:479.06,-174.68,10.0;\$4013>=1:tp:477.68,-213.29,11.8;\$4013>=2:tp:458.74,-315.75,10.1;\$4013>=3:tp:418.92,-397.27,9.9;\$4013>=4:tp:230.78,-697.36,10.3;\$4013>=5:tp:71.23,-1006.72,10.3;\$4013>=6:tp:171.8,-1132.57,10.3;\$4013>=7:tp:160.03,-1331.92,10.3;\$4013>=8:tp:38.84,-1473.71,10.3;\$4013>=9:tp:-54.79,-1560.57,10.3;\$4013>=10:tp:-190.29,-1215.46,10.3;\$4013>=11:tp:-88.78,-936.21,10.3;\$4013>=12:tp:124.88,-800.59,10.3;\$4013>=13:tp:183.11,-496.49,10.9;\$4013>=14:tp:277.36,-176.64,11.3;\$4013>=15:tp:446.8,68.27,11.2;\$4013>=16:tp:489.63,67.13,11.0;\$4013>=17:tp:517.55,-74.78,10.6" "$bank3_guest"
	EXPECT host "race: the host reached its checkpoint 18"
	REJECT host "race: the guest reached its checkpoint"
}
scn_mission_bank_3_race(){	# the guest drives its own checkpoints in its own car, the host waits on the grid: passed on the guest's count
	VCONLY || return 0
	local HEALS_OK=1
	mission_run BANK_3 240 "$bank3_grid;~15000:tpguest:blip:wait$(_rep 20 "~1500:tpguest:blip")" "$bank3_guest"
	EXPECT host "race: the guest reached its checkpoint 18"
	REJECT host "race: the host reached its checkpoint"
}
scn_mission_bank_3_guest(){	# the guest rides along as passenger (host drives the hops): both players count for the checkpoints
	VCONLY || return 0
	local HEALS_OK=1	# the host warps the car 30-400 m a hop: its seated avatar of the guest is left behind for a moment and the heal puts it back
	mission_run BANK_3 240 "COOP_STAGELOG=313,4013,3997,4088 COOP_STEPS=+1000:launch:23;~25000:cue:1;~14000:tp:479.06,-174.68,10.0;\$4013>=1:tp:477.68,-213.29,11.8;\$4013>=2:tp:458.74,-315.75,10.1;\$4013>=3:tp:418.92,-397.27,9.9;\$4013>=4:tp:230.78,-697.36,10.3;\$4013>=5:tp:71.23,-1006.72,10.3;\$4013>=6:tp:171.8,-1132.57,10.3;\$4013>=7:tp:160.03,-1331.92,10.3;\$4013>=8:tp:38.84,-1473.71,10.3;\$4013>=9:tp:-54.79,-1560.57,10.3;\$4013>=10:tp:-190.29,-1215.46,10.3;\$4013>=11:tp:-88.78,-936.21,10.3;\$4013>=12:tp:124.88,-800.59,10.3;\$4013>=13:tp:183.11,-496.49,10.9;\$4013>=14:tp:277.36,-176.64,11.3;\$4013>=15:tp:446.8,68.27,11.2;\$4013>=16:tp:489.63,67.13,11.0;\$4013>=17:tp:517.55,-74.78,10.6" "COOP_ENTERMODEL=sentinel COOP_STEPS=@cue:1:enter:1:far"
}
