# CUB_3 (58) Shakedown boat raid: meet Rico at the pier, he drives the boat to the Haitians' boats
# ($5625 = 4 when it is anchored and Tommy set aboard), kill the Haitians (85/86; the Cubans 87 dead fail it, CUB2_10), collect the
# first briefcase (the fight waits for the player to shoot: IS_PLAYER_SHOOTING, read only once Tommy stands aboard: a shot on the frame
# $5625 turns 4 was missed); the courier $5618 (88) carries the other two: killed he drops them ($5625 counts the cases), then two
# Haitians (85) come by boat, then walk the cases back to Robina's Cafe.
scn_mission_cub_3(){ VCONLY || return 0
	mission_run CUB_3 420 "COOP_STAGELOG=5625,5628 COOP_STEPS=+1000:launch:58;~25000:tp:-725.4,-1166.8,9.7;\$5625>=4:fire;~2500:fire;~2500:fire;~1500:kill:12:far:m=85,86;~6000:kill:12:far:m=85,86;~6000:topick;\$5625>=1:toped:m=88;~500:kill:1:far:m=88:wait;~2500:topick;~3000:topick;\$5625>=3:say:cases;~6000:kill:4:far:m=85,86:wait;~2000:tp:-1169.9,-607.8,10.6"
}
scn_mission_cub_3_guest(){	# the guest, set aboard beside the host once the boat lies still (6 s after $5625 turns 4: the boat still drifts before, a guest set down earlier sank beside it), opens fire (IS_PLAYER_SHOOTING counts its uzi, not fists: `arm`) and clears the Haitians; the host collects the cases (topick:m=335: a dead Haitian's cash lies nearer)
	VCONLY || return 0
	mission_run CUB_3 420 "COOP_STAGELOG=5625,5628 COOP_STEPS=+1000:launch:58;~25000:tp:-725.4,-1166.8,9.7;\$5625>=4:say:aboard;~6000:cue:1;~26000:topick:m=335;\$5625>=1:toped:m=88;~500:kill:1:far:m=88:wait;~2500:topick:m=335;~3000:topick:m=335;\$5625>=3:say:cases;~6000:kill:4:far:m=85,86:wait;~2000:tp:-1169.9,-607.8,10.6" \
	    "COOP_STEPS=@cue:1:toother:0.2,0.2;~500:arm;~3200:key:circle:1200;~2500:key:circle:1200;~2500:kill:12:far:m=85,86;~6000:kill:12:far:m=85,86"
	EXPECT guest "test: step kill: mirror ped .*hit events"
	EXPECT guest "test: step arm: an uzi in hand"
}
