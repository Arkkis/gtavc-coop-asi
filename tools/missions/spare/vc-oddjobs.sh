# Throw-away (out of the suite, no command with a co-op rule only it runs): core/tools/asi-scn.sh tools/missions/spare/vc-oddjobs.sh
# Its helpers stay in tools/missions/vc-oddjobs.sh, loaded with the suite.
scn_oddjob_pizza_guest(){ VCONLY || return 0
	RUN -t 70 -d "host:pizza: the guest threw one" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:-904,808,-100;~800:spawn:pizzaboy:-904,812,0;~2000:enter;~2500:cue:1" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_STEPS=@cue:1:tp:-900,808,-100;~1500:enter:0:wait;~4000:key:lookright:1500;~300:fire;~1500:key:lookright:1500;~300:fire"
	EXPECT host "odd job 92 started by the host"
	EXPECT host "mission vehicle 178 for the other player made"
	EXPECT guest "test: step enter: mirror vehicle [0-9]+ model 178"
	EXPECT host "pizza: the guest threw one"
	REJECT host "mission failed|SCRIPT DECODE FAULT"
	REJECT guest "DESYNC"
}
scn_oddjob_pizza_parked(){ VCONLY || return 0
	RUN -t 70 -d "guest:test: step enter: mirror vehicle [0-9]+ model 178" -h "COOP_GOD=1 COOP_STEPS=+1000:tp:-904,747,-100;~500:cue:1;~8000:tp:-912,812,-100" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_STEPS=@cue:1:tp:-900,747,-100;~8000:tp:-906,816,-100;~2500:enter:0:wait"
	EXPECT host "second pizza scooter parked at -904.[0-9] 81[01].[0-9]"
	EXPECT guest "test: step enter: mirror vehicle [0-9]+ model 178"
	REJECT host "SCRIPT DECODE FAULT"
	REJECT guest "DESYNC"
}
scn_oddjob_rcheli_guestrc(){ VCONLY || return 0
	RUN -t 150 -d 'host:stage: \$8156 = 1 at wall' -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=313,8051,8052,8156 COOP_STEPS=+1000:tp:106,-1240,-100;~800:spawn:admiral:106,-1236,0;~500:cue:1;~2000:enter;~500:launch:93;\$8051>=1:cue:2" -g "COOP_GOD=1 COOP_GOD_RC=1 COOP_NOFOLLOW=1 COOP_STEPS=@cue:1:tp:104,-1238,-100;~500:enter:1;@cue:2:rcto:-1237,-1232,15;$_rcheli_gpts"
	EXPECT host "odd job 93 started by the host"
	EXPECT host 'stage: \$8156 = 1 at wall'
	EXPECT host "the car check at [0-9]+ passed for the guest"
	REJECT host "mission failed"
	REJECT guest "DESYNC"
}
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
scn_oddjob_hotring_checkpoint(){ VCONLY || return 0
	RUN -t 90 -d "host:hotring: the guest's checkpoint, next 2" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:-1105,1331,-100;~1500:launch:79;~200:cue:1" -g "COOP_GOD=1 COOP_STEPS=+30000:tp:-1289,1190.7,265.5"
	EXPECT host "hotring: the race starts, the guest races \\(laps 0, next checkpoint 1 at -1289.0 1190.7"
	EXPECT guest "test: step tp .* with the car"
	EXPECT host "hotring: the guest's checkpoint, next 2"
	REJECT host "hotring: the guest's lap 1 done"
	REJECT guest "DESYNC"
}
scn_oddjob_dirtring(){ VCONLY || return 0; _arena_run 81 198 ';~12000:enter:0:wait'; }	# Dirtring: the host walks to its bike (not warped onto it)
scn_oddjob_heli_spare(){ VCONLY || return 0
	RUN -t 60 -d "guest:test: step enter: mirror vehicle [0-9]+ model 217" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:-1700,-1250,-100;~800:spawn:maverick:-1690,-1250,0;~2000:enter;~500:launch:84;~200:cue:1" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_STEPS=@cue:1:tp:-1690,-1240,-100;~4000:enter:0:wait"
	EXPECT host "odd job 84 started by the host"
	EXPECT host "mission vehicle 217 for the other player made"
	EXPECT guest "test: step enter: mirror vehicle [0-9]+ model 217"
	REJECT host "mission failed"
	REJECT guest "DESYNC"
}
