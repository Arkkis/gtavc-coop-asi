# VC LAWYER4 "Riot" (mission script 6, key LAW_4). Cutscene LAW_4, blip 299,-314.6,11.4 (WAIT 2437, 70x70x30): 21 workers (models 112/113, $2177-2197) round
# 299,-320 with police (model 91) and three vans (213) at 286.7,-302.1 / 312.2,-304.7 / 312.2,-300.7. The riot starts once 4+ workers are hurt ($2198 counts them,
# health <= 99: LAW4_13), then the vans are to be destroyed (LAW4_14: $2201-$2203).
scn_mission_law_4(){ VCONLY || return 0; mission_run LAW_4 240 "COOP_STEPS=+1000:launch:6;@2437:tp:299,-314.6,11.4,0;~6000:kill:6:far:m=112,113;~8000:hitcar:2000;~3000:hitcar:2000;~3000:hitcar:2000"; }
scn_mission_law_4_guest(){	# the guest walks into the compound, shoots six workers (hit events) and wrecks the three vans (a mirror car's hit event: the stand-in's blow)
	VCONLY || return 0
	mission_run LAW_4 260 "COOP_STEPS=+1000:launch:6;@2437:cue:1;~8000:cue:2;~8000:cue:3;~3000:cue:4;~3000:cue:5" \
	    "COOP_STEPS=@cue:1:tp:299,-314.6,11.4,0;@cue:2:kill:6:far:m=112,113;@cue:3:hitcar:2000;@cue:4:hitcar:2000;@cue:5:hitcar:2000"
	EXPECT guest "test: step hitcar: mirror vehicle .*hit event"
}
scn_special_slots_guest(){	# the NPC list's special-character table carries all 21 slots (4 a list, round): slots 7 and 18 loaded on the host with no cutscene event reach the guest
	VCONLY || return 0
	RUN -t 40 -d "guest:special character slot 18: .* requested from the host;guest:special character slot 7: .* requested" -h "COOP_STEPS=+3000:specialchar:7:csbj;~500:specialchar:18:csrich;~500:specialchar:5:cservra" -g "COOP_AUDIT=1"
	EXPECT host "test: step specialchar: slot 7 holds csbj"
	EXPECT guest "special character slot 7: csbj requested from the host"
	EXPECT guest "special character slot 18: csrich requested from the host"
	EXPECT guest "special character slot 5: cservra requested from the host"
	REJECT guest "DESYNC"
}
