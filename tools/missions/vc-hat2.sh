# HAT_2 (61) the RC plane mission: sit in the Top Fun van (-808.9,-162.9), the RC baron (194) is given,
# fly it over the Cubans' three boats at the docks (-515..-534,-230) and drop bombs on each until all are wrecked.
# A bomb goes off on its first collision, 3 s after release, or in water ($5863 = 2 after its ADD_EXPLOSION).
_hat2_bomb(){ echo ";~1500:rcto:$1,12:hold=4000;~1500:fire;~150:rcto:-560,-190,25:hold=3000;~3000:say:bomb"; }	# held 6 m over the target, the bomb dropped, the plane moved clear at once (held still, it was the bomb's first touch: from 20 m the blast stayed up there, from 9.5 m it took the plane)
# after one bomb on each boat (the two smaller ones sink, the coast guard boat takes 36), the probe (hitcar:1) logs each one's health and the rest
# are wrecked as more bombs would (hitcar:3000)
# (the plane held clear meanwhile: let go, it fell into the water and the script took it); then the bombs on the dock's gunmen and their car,
# and the next plane the script hands out put into the water (left standing, it took 300 s to end and the mission to pass)
_hat2_sink(){
	local m o=";~300:rcto:-560,-190,25:hold=8000"
	for m in jetmax speeder coastg; do o="$o;~300:hitcar:1:far:m=$m"; done
	for m in jetmax speeder coastg; do o="$o;~1000:hitcar:3000:far:m=$m"; done
	printf %s "$o;~2000:say:dock$(_hat2_bomb -535.2,-233.1)$(_hat2_bomb -528.9,-237.9)$(_hat2_bomb -519.9,-242.8)$(_hat2_bomb -509.4,-237.8)$(_hat2_bomb -524.6,-251);~9000:rcto:-560,-190,5"; }
scn_mission_hat_2_guest(){	# the guest gets into the Top Fun van: the RC plane is its own, it bombs the three boats; the host only launches the mission and stands by the van
	VCONLY || return 0
	mission_run HAT_2 420 "COOP_STAGELOG=5868,5869,5863 COOP_STEPS=+1000:launch:61;~25000:tp:-806,-158,10.2,0;~1500:cue:1" \
	    "COOP_STEPS=@cue:1:toother:2,2;~1500:tocar;~1000:enter:0;~14000:say:remote$(_hat2_bomb -524.3,-227.6)$(_hat2_bomb -533.6,-230.5)$(_hat2_bomb -515,-230.6)$(_hat2_sink)"
	EXPECT guest "script gave me an RC car: host car [0-9]+ \\(model 194\\)"
}
