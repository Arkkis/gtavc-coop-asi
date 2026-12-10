# VC BUYPRO5 (mission script 44): a property purchase cutscene, no player action: fade, the player set at 428.4,609.0,11.7, a fixed camera, "NBMNBUY" with the price $661, SET_PROPERTY_AS_OWNED 10,
# the garage $663 changed to type 16, fade back, MISSION_HAS_FINISHED. It never calls REGISTER_MISSION_PASSED, so no "mission passed": the end is `$313` (the mission flag) back to 0 and
# "guest marker hold ... (mission ended)". Stages via COOP_STAGELOG ($313 mission flag, $1798/$1303 set at the purchase).
_prop_run(){	# script-name script-number secs [guest steps]
	RUN -t $3 -d "host:stage: \\\$313 = 0 at wall.*\\n?;host:mission ended" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STAGELOG=313,1798,1303 ${PROP_HENV:-} COOP_STEPS=+1000:launch:$2" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 ${4:-}"
	EXPECT host "mission $2 launched"
	[ -n "${PROP_NOBUY:-}" ] || EXPECT host "stage: \\\$1303 = 1 at wall"
	EXPECT host "(mission ended)"
	REJECT host "mission failed"
	REJECT guest "DESYNC"
	EXPECT guest "text from host"
}
scn_mission_buypro_5(){ VCONLY || return 0; _prop_run BUYPRO5 44 90; }
scn_mission_buypro_5_guest(){ VCONLY || return 0; _prop_run BUYPRO5 44 90 "COOP_STEPS=+9000:tp:428,600,11.7,0"; }
# VC ICECUT (mission script 39, the ice cream factory purchase): an 81 s cutscene ICE_1 (CSPLAY, CSMAUDE, MCANE attached to a bone, 26 subtitle lines), the ice cream van at -877.9,-562.5, a purchase
# ($609 spent, SET_PROPERTY_AS_OWNED 3, SWITCH_CAR_GENERATOR $1841, zone ped info ICCREAM, ped roads on). Same end as BUYPRO5 (MISSION_HAS_FINISHED).
scn_mission_icecut(){ VCONLY || return 0; PROP_NOBUY=1 PROP_HENV="COOP_KEEPCUTS=1" _prop_run ICECUT 39 170; }
scn_mission_icecut_guest(){ VCONLY || return 0; PROP_NOBUY=1 PROP_HENV="COOP_KEEPCUTS=1" _prop_run ICECUT 39 170 "COOP_STEPS=+9000:tp:-873,-570,10.2,0"; }
