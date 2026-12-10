# VC LAWYER4 "Riot" (mission script 6, key LAW_4). Cutscene LAW_4, blip 299,-314.6,11.4 (WAIT 2437, 70x70x30): 21 workers (models 112/113, $2177-2197) round
# 299,-320 with police (model 91) and three vans (213) at 286.7,-302.1 / 312.2,-304.7 / 312.2,-300.7. The riot starts once 4+ workers are hurt ($2198 counts them,
# health <= 99: LAW4_13), then the vans are to be destroyed (LAW4_14: $2201-$2203).
scn_mission_law_4(){ VCONLY || return 0; mission_run LAW_4 240 "COOP_STEPS=+1000:launch:6;@2437:tp:299,-314.6,11.4,0;~6000:kill:6:far:m=112,113;~8000:hitcar:2000;~3000:hitcar:2000;~3000:hitcar:2000"; }
