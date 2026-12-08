# VC TEX_2 "Two Bit Hit" (mission script 20, SERG2 text): Cuban colours at the Little Havana shop (-1021.94,-428.68, on foot; the loop WAITs at
# 2274; it then waits at 2632 for the funeral parlour's collision, i.e. for the player to get there), then the Haitian gang lord (85, $3466, blipped, at -1046.9,71.3 by the funeral parlour; the main loop WAITs at 3941) shot while Haitians
# (85/86) within 15 m see the player in PLAYER5 ($3487, else "people have to WITNESS a Cuban"), then out of Little Haiti.
scn_mission_tex_2(){ VCONLY || return 0
	mission_run TEX_2 300 "COOP_STEPS=+1000:launch:20;@2278:tp:-1021.94,-428.68,10,0;@2632:tp:-1046.9,50,11,0;@3945:tp:-1046.9,76,11,0;~3000:kill:1:far:m=85:wait;~3000:tp:306,-235,12.3,0"
}
scn_mission_tex_2_guest(){	# the guest shoots the gang lord while the Haitians see the host in Cuban colours
	VCONLY || return 0
	mission_run TEX_2 300 "COOP_STEPS=+1000:launch:20;@2278:tp:-1021.94,-428.68,10,0;@2632:tp:-1046.9,50,11,0;@3945:tp:-1046.9,76,11,0;~300:cue:1;~6000:tp:306,-235,12.3,0" \
	    "COOP_STEPS=@cue:1:tp:-1044,76,11,0;~1500:kill:1:far:m=85:wait;~4500:tp:310,-235,12.3,0"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
