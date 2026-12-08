# VC LAWYER3 "Jury Fury" (mission script 5, key LAW_3). Cutscene LAW_3, then two jurors to intimidate without killing (LAW3_7/_8): the first
# (model 16, $2147) sits in his car ($2159, model 175, 189.3,-1033; WAIT 3136 needs the player within 30 m), is got out by smashing the car
# (LAW3_9), runs; the second juror's car ($2166, model 135 at 536.4,217.4) is smashed up the same way (LAW3_20), then Ken's man (model 42) at 551.8,194.5.
scn_mission_law_3(){ VCONLY || return 0; mission_run LAW_3 260 "COOP_STEPS=+1000:launch:5;@2997:tp:195,-1025,10.4,0;~2000:hurtped:30:m=16;~7000:hitcar:350:melee:m=admiral;~6000:hitcar:350:melee:m=admiral;~12000:hitcar:350:melee:m=admiral;~12000:tp:545,208,13.8,0;~3000:hitcar:450:melee:m=sentinel"; }
scn_mission_law_3_guest(){	# the guest hammers both jurors' cars (hit events credited to the stand-in); the host only hurts the first juror so he runs for his car
	VCONLY || return 0
	mission_run LAW_3 330 "COOP_STEPS=+1000:launch:5;@2997:cue:1;~2500:hurtped:30:m=16;~7000:cue:2;~6000:cue:3;~12000:cue:4;~12000:cue:5;~3000:cue:6" \
	    "COOP_STEPS=@cue:1:tp:195,-1025,10.4,0;@cue:2:hitcar:350:melee:m=admiral;@cue:3:hitcar:350:melee:m=admiral;@cue:4:hitcar:350:melee:m=admiral;@cue:5:tp:545,208,13.8,0;@cue:6:hitcar:450:melee:m=sentinel"
	EXPECT guest "test: step hitcar: mirror vehicle .*hit event"
}
