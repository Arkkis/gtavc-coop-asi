# HAT_1 (60) "Juju Scramble": three stashes (pickups $5719 at -1162.8,-19.1, $5747 at -995.9,-32.5, $5786 at -914.6,344.7, the later two
# with 61 s timers; $5824 counts them) the cops race to (each cop within 120 m of the player or the stash is lost); then back to the
# hideout blip on foot (2 m): passed. The stashes lie beyond topick's 60 m: straight teleports.
scn_mission_hat_1(){ VCONLY || return 0
	mission_run HAT_1 420 "COOP_STAGELOG=5824 COOP_STEPS=+1000:launch:60;~30000:tp:-1162.82,-19.06,16.14;\$5824>=1:say:stash1;~2000:tp:-995.87,-32.49,10.89;\$5824>=2:say:stash2;~2000:tp:-914.55,344.73,-100;\$5824>=3:say:stash3;~4000:toblip"
}
scn_mission_hat_1_guest(){	# the guest takes the three stashes (its pickup events); the host walks back to the hideout
	VCONLY || return 0
	mission_run HAT_1 420 "COOP_STAGELOG=5824 COOP_STEPS=+1000:launch:60;~30000:cue:1;\$5824>=1:cue:2;\$5824>=2:cue:3;\$5824>=3:say:stash3;~4000:toblip" \
	    "COOP_STEPS=@cue:1:tp:-1162.82,-19.06,16.14;@cue:2:tp:-995.87,-32.49,10.89;@cue:3:tp:-914.55,344.73,-100"
}
