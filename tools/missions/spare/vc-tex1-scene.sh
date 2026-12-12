# VC TEX_1 "Four Iron": the scripted scene at the Leaf Links entrance shows the target golfing 330 m off; the guest, at the entrance,
# sees his mirror while the host's script camera is on him (the list counts the script camera's surroundings as a cutscene's)
scn_mission_tex_1_scene(){
	VCONLY || return 0
	mission_run TEX_1 150 "COOP_STEPS=+1000:launch:18;\$3242>=1:tp:325.25,203.7,10.4,0;\$3242>=3:cue:1;~300:tp:100.6,251.25,20.73,0" \
	    "COOP_STEPS=@cue:1:tp:104,255,20.7,0;~200:kill:1:far:m=62:wait"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
