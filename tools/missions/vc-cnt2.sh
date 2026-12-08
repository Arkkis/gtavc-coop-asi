# CNT_2 (35) "The Plates" (counterfeit plates): the courier (21, $4800) flies in by helicopter ($4791) to the docks -683.1,-1567 ($4812 = 5 once
# landed); killed there he drops the plates (-120, $4792; $4823 = 2), collected ($4823 = 4) and brought to the print works $474-$476
# (-1062.6,-278.8,11, 1.5 m).
# Killed in a vehicle ($4823 = 1) the plates are lost (CNT2_04): the kill waits for him on foot ($4819 >= 2, running to -973.9,317.3, plus 3 s: $4823 drops to 0 only on a frame the script sees him out of the car).
# Fast path (the flights and drives are not the test): the helicopter ($4791) is set down at its first mark over the docks, and the
# courier's car ($4788), once he drives off ($4812 = 9), at the print works' arrival point (LOCATE_CAR_2D -971.656,322.116, 3 m), the host 30 m off.
_cnt2_fast(){ printf '%s' "~2000:say:launched;?ctl:tp:-700,-1600,11.5,0;~500:carto:-652,-1588,40:g=4791;\$4812>=9:tp:-940,322,-100,0;~2000:carto:-971.6,322.1,-100:g=4788"; }
scn_mission_cnt_2(){ VCONLY || return 0
	mission_run CNT_2 420 "COOP_STAGELOG=4812,4823,4819 COOP_STEPS=+1000:launch:35;$(_cnt2_fast);\$4819>=2:say:on_foot;~3000:toped:m=21;~500:kill:1:far:m=21:wait;\$4823>=2:topick;\$4823>=4:wanted:0;~500:tp:-1062.6,-278.8,11.4,0"
}
scn_mission_cnt_2_guest(){	# the guest kills the courier on foot and takes the plates (EV_TAKEN); the host brings them in
	VCONLY || return 0
	mission_run CNT_2 420 "COOP_STAGELOG=4812,4823,4819 COOP_STEPS=+1000:launch:35;$(_cnt2_fast);\$4819>=2:say:on_foot;~3000:toped:m=21;~300:cue:1;\$4823>=2:cue:2;\$4823>=4:wanted:0;~500:tp:-1062.6,-278.8,11.4,0" \
	    "COOP_STEPS=@cue:1:toother;~1200:kill:1:far:m=21:wait;@cue:2:topick:m=briefcase"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
