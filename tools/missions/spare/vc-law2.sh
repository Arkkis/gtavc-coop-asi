# VC LAWYER2 "Back Alley Brawl" (mission script 4, key LAW_2). Cutscene LAW_2A, to the blip 491,-77.7,10.4 (WAIT 1510), cutscene LAW_2B,
# the brawl boss (model 111, $2125, health 100) at 433.7,-575.9 (WAIT 3857: kill him), his dropped pickup (WAIT 5416), cutscene LAW_2C, then
# the informant ($135, model 112) runs to a car ($26) and is driven to -53.7,-1482.9 (stopped) while three thugs (model 111) chase.
scn_mission_law_2(){ VCONLY || return 0; mission_run LAW_2 240 "COOP_STEPS=+1000:launch:4;@1510:tp:491,-77.7,10.4,0;@3857:toped:m=111;~1500:kill:1:m=111;@5416:topick;@7739:tocar;~1500:enter;@9348:tp:-53.7,-1482.9,10.4,0;~800:handbrake:4000;@11374:tp:242.6,-1265,10.4,0"; }
