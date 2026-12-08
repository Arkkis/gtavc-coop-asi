# BUD_3 (33) "Cop Land" (PRO3): two stars, the lock-up at 457,332 (player and Lance $135, model 109, in the area 448-466,
# 325-339); the two cops it creates out of sight ($4645/$4646, flagged $4691/$4692) walked in make $4681 = 2: the tie-up cutscene,
# uniforms, $4680 = 1 then 2 (the mall cops made). The bomb on foot at the Tarbrush cafe 468,1005.9,18.1 (1 m), out of the area
# 398-459,1002-1095, then back to the estate -378.2,-549.8,17.6 stopped on foot with Lance.
scn_mission_bud_3(){ VCONLY || return 0
	mission_run BUD_3 480 "COOP_KEEPWANTED=1 COOP_STAGELOG=4681,4680,4691,4692,4685,w COOP_STEPS=+1000:launch:33;~55000:wanted:2;~500:tp:457,330,10,180;~1500:tpped:457,333,10.5:m=109;\$4691>=1:tpped:456,331,10.5:g=4645;\$4692>=1:tpped:460,331,10.5:g=4646;\$4680>=2:wanted:0;~3000:tpcrew:466,1003,18.5;~2000:tp:468,1005.9,18.5,0;~6000:tpcrew:470,950,18.5;~8000:wanted:0;~500:tpcrew:-378.2,-547,17.6;~2000:tp:-378.2,-549.8,17.6,0"
}
scn_mission_bud_3_guest(){	# the guest plants the bomb at the cafe (LOCATE_PLAYER_ON_FOOT_3D satisfied by the guest): the host steps away so Phil follows the guest (a companion with the host only blocks the guest's locates)
	VCONLY || return 0
	mission_run BUD_3 480 "COOP_KEEPWANTED=1 COOP_STAGELOG=4681,4680,4691,4692,4685,w COOP_STEPS=+1000:launch:33;~55000:wanted:2;~500:tp:457,330,10,180;~1500:tpped:457,333,10.5:m=109;\$4691>=1:tpped:456,331,10.5:g=4645;\$4692>=1:tpped:460,331,10.5:g=4646;\$4680>=2:wanted:0;~3000:tpcrew:466,1003,18.5;~500:cue:1;~1500:tp:466,975,18.5,0;\$4680>=3:say:planted;~1500:tp:470,950,18.5,0;~1000:tpped:472,952,18.5:m=110;~300:cue:2;~8000:wanted:0;~500:tpcrew:-378.2,-547,17.6;~2000:tp:-378.2,-549.8,17.6,0" \
	    "COOP_STEPS=@cue:1:tp:468,1005.9,18.5,0;@cue:2:tp:472,950,18.5,0"
	EXPECT host "script check satisfied by the guest"
}
