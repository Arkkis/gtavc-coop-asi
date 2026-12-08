# VC ASS_1 "Rub Out" (mission script 16, ASS1 text): Lance (113, $135, the player's follower) and Tommy at the mansion; Diaz (112, @0, health
# 1000) on the top floor. The route: the player at the gate -345.6,-559.4,26, then player and Lance together at -442.6,-574.9,11.8,
# -370.1,-596.4,9.5, the player at -338.5,-578.7,11.6, both at -336,-570.8,18.5 and 27.5; the 8384 loop then takes Diaz's death to the end
# (10371: the shootout cutscene, passed), the player inside the top floor -360.8..-396,-564..-580.5.
_ass1_both(){ echo ";~6000:tp:$1,0;~300:kill:5:m=89,90;~300:tpped:$1:g=135"; }	# the guards near each spot go first: they shot Lance (\$135) dead at the first one (11-10)
scn_mission_ass_1(){ VCONLY || return 0
	mission_run ASS_1 300 "COOP_STEPS=+1000:launch:16;~25000:tp:-345.6,-559.4,26,0$(_ass1_both -442.6,-574.9,11.8)$(_ass1_both -370.1,-596.4,9.5);~6000:tp:-338.5,-578.7,11.6,0$(_ass1_both -336,-570.8,18.5)$(_ass1_both -336,-570.8,27.5);~6000:tp:-378,-572,25.5,0;~1000:kill:1:far:m=112:wait"
}
scn_mission_ass_1_guest(){	# the guest shoots Diaz on the top floor (its hits are the host's kill)
	VCONLY || return 0
	mission_run ASS_1 300 "COOP_STEPS=+1000:launch:16;~25000:tp:-345.6,-559.4,26,0$(_ass1_both -442.6,-574.9,11.8)$(_ass1_both -370.1,-596.4,9.5);~6000:tp:-338.5,-578.7,11.6,0$(_ass1_both -336,-570.8,18.5)$(_ass1_both -336,-570.8,27.5);~6000:tp:-378,-572,25.5,0;~500:cue:1" \
	    "COOP_STEPS=@cue:1:tp:-376,-572,25.5,0;~1500:kill:1:far:m=112:wait"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
