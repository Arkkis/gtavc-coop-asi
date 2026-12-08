# JOB_4 (70) the mall courier hit: take the sniper rifle, watch the woman (56) walk down to the man (21) she asks the time
# ($6497 = 6 when she is at the bottom), kill her ($6410: her death drops the briefcase; the man $6408 dead fails it, ASM4_25), take the briefcase to Ammu-Nation Downtown on foot. The rifle (-1484.8,-807.8) is reached by a teleport: topick took a nearer pickup.
scn_mission_job_4(){ VCONLY || return 0
	mission_run JOB_4 420 "COOP_STAGELOG=6497,6418 COOP_STEPS=+1000:launch:70;~20000:tp:-1484.78,-807.8,14.9;\$6497>=6:say:met;~12000:toped:m=56;~500:kill:1:far:m=56;~2500:topick;~2000:tp:-676.241,1197.76,10.07"
}
scn_mission_job_4_guest(){	# the guest shoots the courier woman; the host takes her briefcase to Ammu-Nation
	VCONLY || return 0
	mission_run JOB_4 420 "COOP_STAGELOG=6497,6418 COOP_STEPS=+1000:launch:70;~20000:tp:-1484.78,-807.8,14.9;\$6497>=6:say:met;~12000:toped:m=56;~300:cue:1;~3500:topick;~2000:tp:-676.241,1197.76,10.07" \
	    "COOP_STEPS=@cue:1:toother:0,3;~1200:kill:1:far:m=56:wait"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
