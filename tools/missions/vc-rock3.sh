# ROCK_3 (65) Psycho Killer: drive Love Fist's limo (201) to the venue, the tape arms the bomb: the detonation bar ($6271,
# 100 = safe) falls whenever the limo goes under 26 m/s, and the band talks ($6291 lines) until the bottle bomb is found.
# The test holds the bar full every 500 ms (no straight road is long enough) and watches the rest play out.
_rock3_hold(){ local i s=""; for ((i = 0; i < $1; i++)); do s+=";~500:setglobal:6271:100.0"; done; printf '%s' "$s"; }
scn_mission_rock_3(){ VCONLY || return 0
	mission_run ROCK_3 480 "COOP_STAGELOG=6274,6291 COOP_STEPS=+1000:launch:65;~25000:tocar:lovefist;~1000:enter:0;~10000:tp:-870.933,1053.34,9.9,180;\$6283>=1:say:armed$(_rock3_hold 600)"
}
scn_mission_rock_3_guest(){	# the guest rides in the limo with the band while the host drives it to the venue
	VCONLY || return 0
	mission_run ROCK_3 480 "COOP_STAGELOG=6274,6291 COOP_STEPS=+1000:launch:65;~25000:tocar:lovefist;~1000:enter:0;~1500:cue:1;~6000:tp:-870.933,1053.34,9.9,180;\$6283>=1:say:armed$(_rock3_hold 600)" \
	    "COOP_STEPS=@cue:1:toother:0,4;~1000:enter:1"
	EXPECT guest "test: step enter: "
}
