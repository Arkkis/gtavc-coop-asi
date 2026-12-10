# Throw-away (out of the suite, no command with a co-op rule only it runs): core/tools/asi-scn.sh tools/missions/spare/vc-oddjobs2.sh
# Its helpers stay in tools/missions/vc-oddjobs2.sh, loaded with the suite.
scn_oddjob_heli2_guest(){ VCONLY || return 0; _heli_guest HELI2SC 85 78,-1225,18; }
scn_oddjob_heli3_guest(){ VCONLY || return 0; _heli_guest HELI3SC 86 419,424,24; }
scn_oddjob_heli4_guest(){ VCONLY || return 0; _heli_guest HELI4SC 87 -884,236,15; }
scn_oddjob_bmx1_guest(){ VCONLY || return 0
	RUN -t 200 -d "host:odd job passed \\(bmx_1\\)" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=1745,1746 COOP_STEPS=+1000:tp:-425,1410,-100;~800:spawn:sanchez:-425,1414,0;~300:spawn:sanchez:-429,1414,0;~500:cue:1;~1500:enter;~3000:launch:88;~2000:tpguest:blip:wait$(_rep 42 '~1300:tpguest:blip')" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:-431,1410,-100;~800:enter:0:wait"
	EXPECT host "odd job passed \\(bmx_1\\)"
	_oj_rejects
}
scn_oddjob_bmx2_guest(){ VCONLY || return 0
	RUN -t 200 -d "host:odd job passed \\(bmx_2\\)" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:-425,1410,-100;~800:spawn:landstal:-425,1415,0;~500:cue:1;~5000:tpguest:blip:wait$(_rep 42 '~1300:tpguest:blip')" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:-430,1410,-100;~800:enter:0:wait"
	EXPECT host "odd job 89 started by the guest"
	EXPECT host "odd job passed \\(bmx_2\\)"
	_oj_rejects
}
scn_oddjob_cokerun_guest(){ VCONLY || return 0
	RUN -t 220 -d "host:odd job passed \\(cokerun\\)" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:-586,-1507,-100;~800:spawn:squalo:-586,-1500,0;~300:spawn:squalo:-578,-1500,0;~500:cue:1;~1500:enter;~3000:launch:96;~2000:tpguest:blip:wait$(_rep 30 '~1300:tpguest:blip')" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:-580,-1505,-100;~800:enter:0:wait"
	EXPECT host "odd job passed \\(cokerun\\)"
	_oj_rejects
}
scn_oddjob_rcrace_host(){ VCONLY || return 0
	RUN -t 260 -d "host:odd job passed \\(rcrace1\\)" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:718,701,-100;~800:spawn:topfun:718,705,0;~500:cue:1;~2000:enter;~500:launch:94;~6000:rcto:blip:wait$(_rep 56 '~1300:rcto:blip')" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:716,703,-100;~500:enter:1"
	EXPECT host "race: the host reached its checkpoint 5"
	REJECT host "race: the guest reached its checkpoint"
	EXPECT host "odd job passed \\(rcrace1\\)"
	_oj_rejects
}
scn_oddjob_rcrace_guest(){ VCONLY || return 0; _rc_guest RCRACE1 94 718,701; }
scn_oddjob_rcplane_guest(){ VCONLY || return 0; _rc_guest RCPLNE1 95 308,1255; }
scn_oddjob_firetruck_guest(){ VCONLY || return 0
	RUN -t 120 -d 'host:stage: \$6847 = 1 at wall' -h "COOP_STAGELOG=6847 COOP_MISSIONLOG=1 COOP_MISSIONPEDS=1 COOP_AUDIT=1 COOP_SPAWNCAR=+0 COOP_SPAWNAT=95,-833,11,0 COOP_SPAWNMODEL=firetruk COOP_STEPS=+500:launch:-1;+16000:tpguest:mcar:d=10;~1000:cue:1;~6000:tpguest:mcar:d=10;~1000:cue:2;~6000:tpguest:mcar:d=10;~1000:cue:3" -g "COOP_GOD=1 COOP_AUDIT=1 COOP_ENTERCAR=+2500 COOP_ENTERMODEL=firetruk COOP_MISSIONKEY=+8000 COOP_STEPS=@cue:1:key:circle:5000;@cue:2:key:circle:5000;@cue:3:key:circle:5000"
	EXPECT host "side mission [0-9]+ started by the guest"
	EXPECT host "test: step tpguest: script car"
	EXPECT host 'stage: \$6847 = 1 at wall'	# a fire put out (REGISTER_FIRE_EXTINGUISHED)
	_oj_rejects
}
scn_oddjob_bloodring_checkpoint(){ VCONLY || return 0
	RUN -t 90 -d "host:the player check at [0-9]+ passed for the guest" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=7196 COOP_STEPS=+1000:tp:-1105,1331,-100;~1500:launch:80;~200:cue:1;~14000:tpguest:blip:wait;~2000:tpguest:blip" -g "COOP_GOD=1"
	EXPECT guest "in the arena's car [0-9]+ \\(model 234\\)"
	EXPECT host "the player check at [0-9]+ passed for the guest"
	REJECT host "SCRIPT DECODE FAULT"; REJECT guest "DESYNC"
}
scn_oddjob_dirtring_checkpoint(){ VCONLY || return 0
	RUN -t 120 -d 'host:stage: \$7231 = 3 at wall' -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=7231 COOP_STEPS=+1000:tp:-1105,1331,-100;~1500:launch:81;~200:cue:1;~12000:enter:0:wait;~4000:tpguest:blip:wait$(_rep 6 '~1500:tpguest:blip')" -g "COOP_GOD=1"
	EXPECT host "the player check at [0-9]+ passed for the guest"
	EXPECT host 'stage: \$7231 = 3 at wall'
	REJECT host "SCRIPT DECODE FAULT"; REJECT guest "DESYNC"
}
scn_oddjob_range_guest(){ VCONLY || return 0
	RUN -t 150 -d 'host:stage: \$3968 = 5 at wall' -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=3968 COOP_STEPS=+1000:tp:-665.6,1231.9,-100;~500:cue:1;~3000:launch:66" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:-663,1233,-100;~25000:shootobj$(_rep 60 '~600:shootobj')"
	EXPECT host 'stage: \$3968 = 5 at wall'
	_oj_rejects
}
scn_oddjob_pizza_deliver_guest(){ VCONLY || return 0
	RUN -t 120 -d 'host:stage: \$8006 = 1 at wall' -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=7996,8006 COOP_STEPS=+1000:tp:-904,800,-100;~800:spawn:pizzaboy:-904,804,0;~2000:enter;~2500:cue:1;~4500:tpguest:-902,812,-100,0;~1500:tpped:-908,812,11.5:g=7966;~500:cue:2;~3000:listobj;~1000:tpped:-907,813,11.5:g=7966;~500:cue:3;~3000:listobj;~1000:tpped:-907,811,11.5:g=7966;~500:cue:4;~3000:listobj" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_STEPS=@cue:1:tp:-900,808,-100;~1500:enter:0:wait;@cue:2:key:lookleft:1200;~600:fire;@cue:3:key:lookleft:1200;~600:fire;@cue:4:key:lookleft:1200;~600:fire"
	EXPECT host "odd job 92 started by the host"
	EXPECT host "pizza: the guest threw one"
	EXPECT host 'stage: \$8006 = 1 at wall'
	_oj_rejects
}
scn_oddjob_icecream_sale_guest(){ VCONLY || return 0
	RUN -t 120 -d 'host:stage: \$7855 = 1 at wall' -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=7855 COOP_STEPS=+1000:tp:95,-840,-100;~800:spawn:mrwhoop:95,-836,0;~2000:enter;~500:launch:83;~1500:cue:1;~9000:spawnped:wfyri:4:99,-836:random" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_STEPS=@cue:1:tp:99,-840,-100;~1500:enter:0:wait;~3000:siren"
	EXPECT host "ice cream: a customer goes to the guest's van"
	EXPECT host 'stage: \$7855 = 1 at wall'
	_oj_rejects
}
scn_oddjob_race_host(){ VCONLY || return 0
	RUN -t 200 -d "host:odd job passed \\(race\\)" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=7436 COOP_STEPS=+1000:money:1000;~200:tp:-970,-826,-100;~1500:launch:82;~3000:cross:300;~3000:tp:-1381.9,-776,-100;~1500:spawn:infernus:-1381.9,-781.25,270;~400:spawn:infernus:-1388,-781.25,270;~500:cue:1;~1500:enter;~12000:say:go$(_rep 30 '~1300:togv:7483,7484,7485')" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:-1390,-777,-100;~800:enter:0:wait"
	EXPECT host "race: the host reached its checkpoint 5"
	REJECT host "race: the guest reached its checkpoint"
	EXPECT host "odd job passed \\(race\\)"
	_oj_rejects
}
scn_oddjob_ambulance_host(){ VCONLY || return 0
	RUN -t 150 -d 'host:stage: \$6744 = 2 at wall' -h "COOP_MISSIONLOG=1 COOP_MISSIONPEDS=1 COOP_AUDIT=1 COOP_GOD=1 COOP_GOTO=runway COOP_SPAWNCAR=+500 COOP_SPAWNMODEL=ambulan COOP_STAGELOG=6786,6744 COOP_MISSIONKEY=+7000 COOP_STEPS=+500:launch:-1;+3500:enter;\$6786>=1:toped:d=6;~1500:toped:d=6;\$6786>=3:toblip;~2000:toblip" -g "COOP_GOD=1 COOP_AUDIT=1"
	EXPECT host "side mission 11 started by the host"
	EXPECT host "ambulance: patient 0 carried by the host"
	EXPECT host 'stage: \$6744 = 2 at wall'
	REJECT host "player swap leaked"
	_oj_rejects
}
scn_oddjob_heli2_host(){ VCONLY || return 0; _heli_host HELI2SC 85 78,-1225,18; }
scn_oddjob_heli3_host(){ VCONLY || return 0; _heli_host HELI3SC 86 419,424,24; }
scn_oddjob_heli4_host(){ VCONLY || return 0; _heli_host HELI4SC 87 -884,236,15; }
scn_oddjob_bmx1_host(){ VCONLY || return 0
	RUN -t 200 -d "host:odd job passed \\(bmx_1\\)" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=1745,1746 COOP_STEPS=+1000:tp:-425,1410,-100;~800:spawn:sanchez:-425,1414,0;~1500:enter;~3000:launch:88;~2000:toblip:wait:z$(_rep 42 '~1300:toblip:z:skip')" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1"
	EXPECT host "odd job 88 started by the host"
	EXPECT host "odd job passed \\(bmx_1\\)"
	_oj_rejects
}
scn_oddjob_bmx2_host(){ VCONLY || return 0
	RUN -t 120 -d "host:odd job passed \\(bmx_2\\)" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:-425,1410,-100;~800:spawn:landstal:-425,1415,0;~1500:enter;~2000:launch:89;~3000:toblip:wait:z$(_rep 42 '~1300:toblip:z:skip')" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1"
	EXPECT host "odd job 89 started by the host"
	EXPECT host "odd job passed \\(bmx_2\\)"
	_oj_rejects
}
scn_oddjob_pizza_deliver_host(){ VCONLY || return 0
	RUN -t 120 -d 'host:stage: \$8006 = 1 at wall' -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=7996,8006 COOP_STEPS=+1000:tp:-904,808,-100;~800:spawn:pizzaboy:-904,812,0;~2000:enter;~8000:tpped:-910,812,11.5:g=7966;~500:key:lookleft:1200;~200:fire;~3000:tpped:-909,813,11.5:g=7966;~500:key:lookleft:1200;~200:fire;~3000:tpped:-909,811,11.5:g=7966;~500:key:lookleft:1200;~200:fire" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1"
	EXPECT host "odd job 92 started by the host"
	EXPECT host 'stage: \$8006 = 1 at wall'
	_oj_rejects
}
scn_oddjob_icecream_sale_host(){ VCONLY || return 0
	RUN -t 120 -d 'host:stage: \$7855 = 1 at wall' -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=7855 COOP_STEPS=+1000:tp:95,-840,-100;~800:spawn:mrwhoop:95,-836,0;~2000:enter;~500:launch:83;~4000:siren;~6000:spawnped:wfyri:4:91,-836:random" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1"
	EXPECT host "odd job 83 started by the host"
	EXPECT host 'stage: \$7855 = 1 at wall'
	_oj_rejects
}
scn_oddjob_firetruck_host(){ VCONLY || return 0
	RUN -t 120 -d 'host:stage: \$6847 = 1 at wall' -h "COOP_STAGELOG=6847 COOP_MISSIONLOG=1 COOP_MISSIONPEDS=1 COOP_AUDIT=1 COOP_GOD=1 COOP_SPAWNCAR=+500 COOP_SPAWNAT=95,-833,11,0 COOP_SPAWNMODEL=firetruk COOP_MISSIONKEY=+7000 COOP_STEPS=+500:launch:-1;+3500:enter;+16000:tp:mcar:d=10;~1000:key:circle:5000;~6000:tp:mcar:d=10;~1000:key:circle:5000;~6000:tp:mcar:d=10;~1000:key:circle:5000" -g "COOP_GOD=1 COOP_AUDIT=1 COOP_NOFOLLOW=1"
	EXPECT host "side mission [0-9]+ started by the host"
	EXPECT host "test: step tp: script car"
	EXPECT host 'stage: \$6847 = 1 at wall'
	_oj_rejects
}
scn_oddjob_rcplane_host(){ VCONLY || return 0
	RUN -t 260 -d "host:odd job passed \\(rcplne1\\)" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:308,1255,-100;~800:spawn:topfun:308,1259,0;~500:cue:1;~2000:enter;~500:launch:95;~6000:rcto:blip:wait$(_rep 56 '~1300:rcto:blip')" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:306,1257,-100;~500:enter:1"
	EXPECT host "race: the host reached its checkpoint 5"
	EXPECT host "odd job passed \\(rcplne1\\)"
	_oj_rejects
}
scn_oddjob_cokerun_host(){ VCONLY || return 0
	RUN -t 220 -d "host:odd job passed \\(cokerun\\)" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:-586,-1507,-100;~800:spawn:squalo:-586,-1500,0;~300:spawn:squalo:-578,-1500,0;~500:cue:1;~1500:enter;~3000:launch:96;~2000:toblip:wait:z$(_rep 30 '~1300:toblip:z')" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:-580,-1505,-100;~800:enter:0:wait"
	EXPECT host "odd job passed \\(cokerun\\)"
	_oj_rejects
}
