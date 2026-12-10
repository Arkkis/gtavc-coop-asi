# VC FIN_1 (mission script 52, Keep Your Friends Close): cutscenes FIN (53 s) then FIN_2 (88 s) back to back, the second loaded right after the first's clear.
# Hand test 2026-11-03: the game hung in FIN_2. The cutscenes are kept on the host (COOP_KEEPCUTS) and must both end.
scn_fin1_cutscenes(){ VCONLY || return 0
	RUN -t 150 -h "COOP_KEEPCUTS=1 COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=124 COOP_STEPS=+1000:launch:52" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1"
	EXPECT host "cutscene FIN_2 started"
	REJECT guest "DESYNC"
}
# The hand session's way: COOP_SKIPINTRO without COOP_KEEPCUTS skips every cutscene of the host's; FIN_2 must still end.
scn_fin1_cutscenes_skipped(){ VCONLY || return 0
	RUN -t 90 -d 'host:cutscene FIN_2 started;host:stage: \$124 = [0-9]{5}' -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_STAGELOG=124 COOP_STEPS=+1000:launch:52" -g "COOP_GOD=1 COOP_NOFOLLOW=1"
	EXPECT host 'stage: \$124 = [0-9]{5}'
}
# Interiors are areas: the guest shows the host's area (2, the mansion) through the host's cutscene, and takes the mansion's
# from its floor when it stands inside (teleported in; the host's own mission puts the host there). The scene's end takes the guest to the
# host, into area 2 already: it is first put out on the street (area 0, 60 m from the host), then teleported in.
scn_fin1_area_guest(){ VCONLY || return 0
	RUN -t 90 -d "guest:area [0-9]+ -> 2 \\(the host's scene;guest:area [0-9]+ -> 2 \\(the floor" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_STEPS=+1000:launch:52" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_STEPS=+24000:tp:95,-780,11 COOP_TELEPORT2=-378.4,-582.1,25.3 COOP_TELEPORT2_AT=+30000"
	EXPECT guest "area [0-9]+ -> 2 \\(the host's scene"
	EXPECT guest "area [0-9]+ -> 2 \\(the floor"
	REJECT host "script area .* is the guest's"
}

# Mission select puts the host at the mission's contact, in its interior (FIN_1 had both players on the mansion's driveway), and the guest follows inside.
scn_fin1_menu_contact(){ VCONLY || return 0
	RUN -t 60 -d "host:starts at its contact;guest:area [0-9]+ -> 2" -h "COOP_GOD=1 COOP_STEPS=+1000:launchmenu:52" -g "COOP_GOD=1"
	EXPECT host "mission 52 starts at its contact -378.3 -579.8 24.5, area 2"
	EXPECT guest "area [0-9]+ -> 2"
	REJECT host "the host goes there first"
}

# The whole mission. Defend the safe (-378.5,-579.7: the mafia, 111/112, come for the money) for 60 s ($5018), the player at the safe then starts
# Lance's scene ($5019 0..5, control back at 5); the player on the roof (z > 35.9) jumps it to 17, Lance ($5017, 109) reaching -330.2,-576.4 puts
# him on the roof with six guards (18); his death sets -11; the player back at the safe 120 s in ($5024) starts Sonny's scene ($5025 = 9 after it):
# Sonny (110) and his men killed pass it. The main loop WAITs at 5438.
_fin1_rounds(){ local s="" r; for ((r = 0; r < $1; r++)); do s+=";~$2$3:kill:6:far:m=$4"; done; printf '%s' "$s"; }
# Fast path: the safe's 60 s defence ($5018) and the 120 s before Sonny ($5024) are deadlines on the game clock ($4811), set to 1 once
# the waves were shot at (setglobal); Sonny's men are shot until the script reaches the credits (&@24774), not for a fixed 40 s.
scn_mission_fin_1(){ VCONLY || return 0
	mission_run FIN_1 480 "COOP_STAGELOG=5019,5025 COOP_STEPS=+1000:launch:52;@5438:tp:-378.5,-581,25.3,0$(_fin1_rounds 5 2000 '&$5019<1' 111,112);~500&\$5019<1:setglobal:5018:1$(_fin1_rounds 30 2000 '&$5019<1' 111,112);\$5019>=5:tp:-345,-575,37,0;~1500:tpped:-330.2,-576.4,26.6:g=5017;\$5019>=18:kill:1:far:m=109:wait;~1000:kill:6:far:m=111,112;~3000:tp:-378.5,-581,25.3,0;~1000:setglobal:5024:1;\$5025>=9:kill:1:far:m=110:wait$(_fin1_rounds 20 2000 '&@24774' 111,112);@24774:cross$(_rep 30 "~1000&@99999:cross")"	# the end credits: cross skips them (STOP_CREDITS once $61 saw it up): pressed each second until the script ends
}
