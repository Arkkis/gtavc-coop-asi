# VC COL_3 "Guardian Angels" (mission script 9, GENERA3 text). The pickup (Kruger) on the multistory carpark at 156.04,-1193.32,17.84 brings Lance
# (model 109, $2291, a follower); both stopped at the drop-off 457.65,-512.88,9.9 start the deal; the player on the roof blip 454.14,-503.94,16.92
# on foot; Cubans (83) arrive, then four waves of Haitians (85, 86) in cars; the last one steals Diaz's money in a car (198): killed, his briefcase
# is collected and brought to 462.85,-488.86. Fails: Lance, Diaz or a Cuban dead, the thief 300 m away, the player off the yard (13664).
# Stage triggers are $2360 (the deal: 2 drive, 7 roof, 8-17 waves, 18 the thief has the money: he must reach the yard alive at 17) and $2431 (the briefcase: 1 dropped, 2 collected); the main
# loop WAITs at 3112, so @ip past it never matches. Wave 12 waits for its car ($2372) dead or arrived: its crew killed on the way left it standing, so each round also burns the voodoo. Lance left over 50 m behind sets $2360 = 50 ("go and get him"), so the drive is a tpcrew.
_col3_waves(){ local n s=""	# waves 8-12, six rounds 1.8 s apart (4 s apart was too slow: the gang shot the defender $2295, model 110: GEN3_38) (13 and 14 pass by themselves); the thief (86 too, made at 15) must live to reach the yard, so no round runs from stage 15 on
	# wave 12 is five cars (voodoo, voodoo, burrito, burrito, voodoo), each made once the last is dead or there and 24 s on: 70 rounds; it passes once all 14 of its crew ($2320-$2333) are dead
	local r k; for n in 8 9 10 11 12; do g="&\$2360<15"; k=5; [ $n = 12 ] && k=70; s+=";\$2360>=$n$g:kill:6:far:m=85,86;~300$g:hitcar:6000:far:m=voodoo;~100$g:hitcar:6000:far:m=burrito"; for ((r = 0; r < k; r++)); do s+=";~1500$g:kill:6:far:m=85,86;~300$g:hitcar:6000:far:m=voodoo;~100$g:hitcar:6000:far:m=burrito"; done; done
	printf '%s' "$s"; }
scn_mission_col_3(){ VCONLY || return 0
	mission_run COL_3 540 "COOP_STAGELOG=2360,2431,2373,2457,2449,2416 COOP_STEPS=+1000:launch:9;@3112:tp:156.04,-1193.32,17.84,0;\$2360>=2:tpcrew:457.65,-514.4,9.9;~1500:tpped:457.65,-512.4,9.9:m=109;\$2360>=7:tp:454.14,-503.94,16.92,0;\$2360>=8:kill:6:far:m=85,86:wait$(_col3_waves);\$2360>=18:kill:1:far:m=86:wait;~4000:kill:1:far:m=86;\$2431>=1:topick:noweapon;\$2431>=2:tp:462.85,-488.86,10.1,0"
}
scn_mission_col_3_guest(){	# the guest waits in the yard and shoots the thief (out of his car: dragged, its hits the host's kill)
	VCONLY || return 0
	mission_run COL_3 540 "COOP_STAGELOG=2360,2431,2373,2457,2449,2416 COOP_STEPS=+1000:launch:9;@3112:tp:156.04,-1193.32,17.84,0;\$2360>=2:tpcrew:457.65,-514.4,9.9;~1500:tpped:457.65,-512.4,9.9:m=109;\$2360>=7:tp:454.14,-503.94,16.92,0;\$2360>=8:kill:6:far:m=85,86:wait$(_col3_waves);\$2360>=18:cue:1;\$2431>=1:topick:noweapon;\$2431>=2:tp:462.85,-488.86,10.1,0" \
	    "COOP_STEPS=@cue:1:tp:460,-500,10.1,0;~500:kill:1:far:m=86:seated:wait;~4000:kill:1:far:m=86:seated"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
