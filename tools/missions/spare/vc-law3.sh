# VC LAWYER3 "Jury Fury" (mission script 5, key LAW_3). Cutscene LAW_3, then two jurors to intimidate without killing (LAW3_7/_8): the first
# (model 16, $2147) sits in his car ($2159, model 175, 189.3,-1033; WAIT 3136 needs the player within 30 m), is got out by smashing the car
# (LAW3_9), runs; the second juror's car ($2166, model 135 at 536.4,217.4) is smashed up the same way (LAW3_20), then Ken's man (model 42) at 551.8,194.5.
scn_mission_law_3(){ VCONLY || return 0; mission_run LAW_3 260 "COOP_STEPS=+1000:launch:5;@2997:tp:195,-1025,10.4,0;~2000:hurtped:30:m=16;~7000:hitcar:350:melee:m=admiral;~6000:hitcar:350:melee:m=admiral;~12000:hitcar:350:melee:m=admiral;~12000:tp:545,208,13.8,0;~3000:hitcar:450:melee:m=sentinel"; }
