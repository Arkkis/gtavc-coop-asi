# ROCK_1 (63) Love Juice: drive to the dealer (coordinate blip), he takes the money and runs ("Kill the dealer and get the
# drugs!"), kill him (47) and take his pickup, collect Mercedes (304.7,291.6) in the car, get her to the band (-867.8,1165.7). The dealer dies only after his scene ($6130 = 8): killed in it, the scene loop never ends.
scn_mission_rock_1(){ VCONLY || return 0
	mission_run ROCK_1 360 "COOP_STAGELOG=6130 COOP_STEPS=+1000:launch:63;~25000:spawn:sentinel;~1000:enter:0;~1000:toblip;~2500:horn;\$6130>=8:say:dealer_runs;~3000:toped:m=47;~500:kill:1:far:m=47;~1000:exit;~2500:topick:far;~2500:spawn:sentinel;~1000:enter:0;~2000:tp:304.747,291.581,15.238;~25000:tp:-867.8,1165.7,10.2"
}
scn_mission_rock_1_guest(){	# the guest kills the running dealer; the host takes the drugs and fetches Mercedes
	VCONLY || return 0
	mission_run ROCK_1 360 "COOP_STAGELOG=6130 COOP_STEPS=+1000:launch:63;~25000:spawn:sentinel;~1000:enter:0;~1000:toblip;~2500:horn;\$6130>=8:say:dealer_runs;~3000:toped:m=47;~300:cue:1;~3000:exit;~2500:topick:far;~2500:spawn:sentinel;~1000:enter:0;~2000:tp:304.747,291.581,15.238;~25000:tp:-867.8,1165.7,10.2" \
	    "COOP_STEPS=@cue:1:toother:0,4;~1200:kill:1:far:m=47:seated:wait"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
