# CUB_2 (57) Cuban fight: pick the three Cubans up at Robina's Cafe in a four-seat car, drop them at the Little Haiti fight,
# kill the Haitians (the street, then the rooftop sniper), take the drug van (pony) back behind the cafe. The van (pony $5521) is made only after the last wave (the script then waits for the player in it at 15702).
scn_mission_cub_2(){ VCONLY || return 0
	mission_run CUB_2 420 "COOP_STEPS=+1000:launch:57;~30000:spawn:sentinel;~1000:enter:0;~1000:tp:-1166,-599.6,10.6,0;~12000:tp:-1072.6,70.3,11.2,90;~20000:exit;~2000:tp:-1112,72,10.5;~3000:kill:5:m=85;~4000:kill:5:m=85,86;~4000:kill:5:m=85,86;~6000:kill:1:far:m=86;~4000:tp:-1140,72,10.5;~4000:kill:8:m=85,86;~6000:kill:8:m=85,86;~8000:kill:8:m=85,86;@15702:tocar:pony;~1000:enter:0;~1500:tp:-1160,-605.9,10.7,0"
}
scn_mission_cub_2_guest(){	# the guest fights the Haitians in the street and on the roof; the host drives the van back
	VCONLY || return 0
	mission_run CUB_2 420 "COOP_STEPS=+1000:launch:57;~30000:spawn:sentinel;~1000:enter:0;~1000:tp:-1166,-599.6,10.6,0;~12000:tp:-1072.6,70.3,11.2,90;~20000:exit;~2000:tp:-1112,72,10.5;~300:cue:1;~20000:tp:-1140,72,10.5;~300:cue:2;@15702:tocar:pony;~1000:enter:0;~1500:tp:-1160,-605.9,10.7,0" \
	    "COOP_STEPS=@cue:1:tp:-1110,74,10.5,0;~2000:kill:5:m=85;~4000:kill:5:m=85,86;~4000:kill:5:m=85,86;~6000:kill:1:far:m=86;@cue:2:tp:-1138,74,10.5,0;~3000:kill:8:m=85,86;~6000:kill:8:m=85,86;~8000:kill:8:m=85,86"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
