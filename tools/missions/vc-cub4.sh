# CUB_4 (59) Trojan Voodoo: steal a Voodoo (142), pick Pepe up at the cafe, meet the Cubans (-1037.4,172.3), follow their
# Voodoos into the Haitian drug factory, park at the blip and get out, plant the three bombs, get clear before the 45 s timer.
scn_mission_cub_4(){ VCONLY || return 0
	mission_run CUB_4 480 "COOP_STEPS=+1000:launch:59;~25000:tocar:voodoo;~1000:enter:0;~1000:tp:-1167,-604,10.6,0;~10000:tp:-1037.4,172.3,10.2,0;~35000:tp:-1084.1,70.2,10.8,90;~15000:tp:-1112,70.5,10.4,90;~20000:tp:-1181.2,83.8,11.3,0;~3000:exit;~3000:tp:-1187.2,103,10.1;~3000:tp:-1180.2,81.2,10.1;~3000:tp:-1173.6,70.2,16.9;~3000:tp:-1000,90,10.5"
}
scn_mission_cub_4_guest(){	# the guest plants the three bombs in the factory (locates the guest satisfies); the host waits by the Voodoo
	VCONLY || return 0
	mission_run CUB_4 480 "COOP_STAGELOG=5694,5695 COOP_STEPS=+1000:launch:59;~25000:tocar:voodoo;~1000:enter:0;~1000:tp:-1167,-604,10.6,0;~10000:tp:-1037.4,172.3,10.2,0;~35000:tp:-1084.1,70.2,10.8,90;~15000:tp:-1112,70.5,10.4,90;~20000:tp:-1181.2,83.8,11.3,0;~3000:exit;~1000:cue:1;\$5694>=3:cue:2;~1000:tp:-1000,90,10.5" \
	    "COOP_STEPS=@cue:1:tp:-1187.2,103,10.1,0;~4500:tp:-1180.2,81.2,10.1,0;~4500:tp:-1173.6,70.2,16.9,0;~4500:tp:-1187.2,103,10.1,0;~4500:tp:-1180.2,81.2,10.1,0;~4500:tp:-1173.6,70.2,16.9,0;@cue:2:tp:-1000,94,10.5,0"
}
