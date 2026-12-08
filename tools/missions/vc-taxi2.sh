# VC TAXI_2 (mission script 73, TAXWAR2 "TAXIWA2"): a talk (three mission-audio lines, 4+4+6 s, skipped by button 16), then three cars (model 150, a ped 74 each) cruise at 17 from (-893,-653), (-978,-606), (-1059,-335)
# (ENSURE_PLAYER_HAS_DRIVE_BY_WEAPON $2 300, SET_PLAYER_CAN_DO_DRIVE_BY). A car hit (health < 1000) or the player in it makes it flee at 35; each car dead counts ($6678), 3 passes. The shortcut drop-off is -1020.8,191.1.
# The test destroys the three with hitcar (a ram; the guest's version is a hit event to the host).
scn_mission_taxi_2(){ VCONLY || return 0; mission_run TAXI_2 150 "COOP_STAGELOG=313,6678,6686,6692,6693,6694 COOP_STEPS=+1000:launch:73;~15000:tp:-960,-540,10;~3000:hitcar:3000:far;~2500:hitcar:3000:far;~2500:hitcar:3000:far"; }
_taxi2_ghits(){ local o="@cue:1:hitcar:3000:far:m=taxi;~2500:hitcar:3000:far:m=taxi;~2500:tp:-1040,-380,10" k; for k in $(seq 1 ${1:-6}); do o="$o;~2500:hitcar:3000:far:m=taxi"; done; printf %s "$o"; }	# the third car starts 250 m from the other two: the guest walks over to it
scn_mission_taxi_2_guest(){	# the guest wrecks taxis with its own hits (hit events to the host; traffic taxis take some, the mission's three are among them)
	VCONLY || return 0
	mission_run TAXI_2 150 "COOP_STAGELOG=313,6678,6686,6692,6693,6694 COOP_STEPS=+1000:launch:73;~15000:tp:-960,-540,10;~3000:cue:1" \
	    "COOP_STEPS=$(_taxi2_ghits 8)"
}
