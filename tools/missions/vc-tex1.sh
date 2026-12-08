# VC TEX_1 "Four Iron" (mission script 18, TEX1 text): the golf clothes at Jocksports (325.25,203.7,10.4, on foot), the Leaf Links entrance
# (100.6,251.25,20.73, stopped), then the target (model 62, $3166, blipped, his bodyguards 109/110 on caddies) killed on the course.
scn_mission_tex_1(){ VCONLY || return 0
	mission_run TEX_1 300 "COOP_STEPS=+1000:launch:18;\$3242>=1:tp:325.25,203.7,10.4,0;\$3242>=3:tp:100.6,251.25,20.73,0;\$3243>=2:kill:1:far:m=62:wait"
}
scn_mission_tex_1_guest(){	# the host dresses and drives in; the guest kills the target on the course
	VCONLY || return 0
	mission_run TEX_1 300 "COOP_STEPS=+1000:launch:18;\$3242>=1:tp:325.25,203.7,10.4,0;\$3242>=3:tp:100.6,251.25,20.73,0;\$3243>=2:tp:110,520,19,0;~500:cue:1;~6000:cue:2" \
	    "COOP_STEPS=@cue:1:tp:88,570,19,0;@cue:2:kill:1:far:m=62:wait"	# the target stands at 79,580 (out of the 90 m mirror range from the entrance)
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
