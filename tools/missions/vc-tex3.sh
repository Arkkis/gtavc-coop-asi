# VC TEX_3 "Demolition Man" (mission script 19, TEX3 text): the TOPFUN van (189, 226.915,-352.211; the loop WAITs at 2490) gives the RC helicopter
# ($3327, model 231 rcgoblin); after the help texts ($3391 = 1) four bombs (-124, at 229.852 -347.11/-344.028/-341.11/-338.11) are carried one at a time
# (the heli within 0.7 m of one lifts it) and dropped (fire, more than 1.2 m above ground) within 3.5 m of the four targets on the building's
# floors. The playthrough sets the heli down on each bomb, then 3 m over its target, and fires.
_tex3_bomb(){ echo "~1500:rcto:229.852,$1;~1200:rcto:$2;~800:fire;~3500:say:bomb"; }
scn_mission_tex_3(){ VCONLY || return 0
	mission_run TEX_3 300 "COOP_STEPS=+1000:launch:19;@2494:tp:224,-352.2,10,0;~1500:enter;\$3391>=1:say:remote;$(_tex3_bomb -347.11,10.1 97.574,-381.658,10.64);$(_tex3_bomb -344.028,10.15 156.549,-348.028,19.85);$(_tex3_bomb -341.11,10.56 88.147,-361.868,29.08);$(_tex3_bomb -338.11,10.46 140.008,-383.125,38.32)"
}
scn_mission_tex_3_guest(){	# the guest sits in the Top Fun van: the RC helicopter is its own, it carries and plants all four bombs; the host launches the mission and stands by
	VCONLY || return 0
	# the first drop is at x 99.2: over model 342 the bomb rests 0.2 m above the script's scoring box at 97.574 (see rc_bomb_guest)
	mission_run TEX_3 300 "COOP_STAGELOG=3391,3396,3397,3398,3399 COOP_STEPS=+1000:launch:19;@2494:tp:224,-356.2,10,0;~1000:cue:1;\$3391>=1:cue:2" \
	    "COOP_STEPS=@cue:1:tp:224,-352.2,10,0;~1500:enter;@cue:2:say:remote;$(_tex3_bomb -347.11,10.1 99.2,-381.7,12.5);$(_tex3_bomb -344.028,10.15 156.549,-348.028,19.85);$(_tex3_bomb -341.11,10.56 88.147,-361.868,29.08);$(_tex3_bomb -338.11,10.46 140.008,-383.125,38.32)"
	EXPECT guest "script gave me an RC car: host car [0-9]+ \\(model 231\\)"
	EXPECT host "RC bomb 3 dropped by the guest"
}
