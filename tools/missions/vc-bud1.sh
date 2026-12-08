# BUD_1 (31) Protection Racket: five minutes to shatter the North Point Mall's 25 shop panes (HAS_GLASS_BEEN_SHATTERED_NEARBY, each
# shop's set counts once all of it is broken); every five broken adds a star; all broken ($4565 = 1) passes it.
# The shops are interior 4: the main script's mall door (448.8,999.9, 3.5 m) sets the area, a tp alone leaves the windows dummies (never "shattered").
scn_mission_bud_1(){ VCONLY || return 0
	mission_run BUD_1 300 "COOP_STEPS=+1000:launch:31;~30000:tp:448.8,999.9,18.4,0;~5000:tp:463,1002,18.5,0;~3000:glass:20;~2000:tp:462,1204,18.5,0;~3000:glass:20;~2000:tp:372,1217,18.5,0;~3000:glass:20;~2000:tp:362,1112,24.9,0;~3000:glass:20;~2000:tp:414,1031,24.9,0;~3000:glass:20;~2000:tp:414,1031,18.5,0;~3000:glass:20;~3000:wanted:0"
}
scn_mission_bud_1_guest(){	# the guest smashes the panes (EV_GLASS: the host breaks its own copy, HAS_GLASS_BEEN_SHATTERED_NEARBY); the host walks the mall beside it
	VCONLY || return 0
	mission_run BUD_1 300 "COOP_STEPS=+1000:launch:31;~30000:tp:448.8,999.9,18.4,0;~1000:cue:1;~4000:tp:465,1002,18.5,0;~3000:say:pane0;~2000:tp:464,1204,18.5,0;~3000:say:pane1;~2000:tp:374,1217,18.5,0;~3000:say:pane2;~2000:tp:364,1112,24.9,0;~3000:say:pane3;~2000:tp:416,1031,24.9,0;~3000:say:pane4;~2000:tp:416,1031,18.5,0;~3000:say:pane5;~3000:wanted:0" \
	    "COOP_STEPS=@cue:1:tp:449.8,999.9,18.4,0;~4000:tp:463,1002,18.5,0;~3000:glass:20;~2000:tp:462,1204,18.5,0;~3000:glass:20;~2000:tp:372,1217,18.5,0;~3000:glass:20;~2000:tp:362,1112,24.9,0;~3000:glass:20;~2000:tp:414,1031,24.9,0;~3000:glass:20;~2000:tp:414,1031,18.5,0;~3000:glass:20"
	EXPECT host "guest's window .* broken here too"
}
