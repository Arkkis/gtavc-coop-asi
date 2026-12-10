# Throw-away (out of the suite, no command with a co-op rule only it runs): core/tools/asi-scn.sh tools/missions/spare/vc-bank3.sh
# Its helpers stay in tools/missions/vc-bank3.sh, loaded with the suite.
scn_mission_bank_3_race(){	# the guest drives its own checkpoints in its own car, the host waits on the grid: passed on the guest's count
	VCONLY || return 0
	local HEALS_OK=1
	mission_run BANK_3 240 "$bank3_grid;~15000:tpguest:blip:wait$(_rep 20 "~1500:tpguest:blip")" "$bank3_guest"
	EXPECT host "race: the guest reached its checkpoint 18"
	REJECT host "race: the host reached its checkpoint"
}
