# The security desk at the golf club takes the weapons of whoever walks onto it and lays them out for that player alone (throw-away)
scn_golf_guest(){
	RUN -t 70 -h "COOP_AUDIT=1 COOP_TELEPORT=95,-840,11,0" -g "COOP_TELEPORT=95,259,21,0 COOP_TELEPORT2=95,267.7,21,0 COOP_TELEPORT2_AT=900 COOP_GIVEWEAPON=400"
}
scn_golf_host(){
	RUN -t 70 -h "COOP_AUDIT=1 COOP_TELEPORT=95,259,21,0 COOP_TELEPORT2=95,267.7,21,0 COOP_TELEPORT2_AT=900 COOP_GIVEWEAPON=400" -g "COOP_TELEPORT=95,-840,11,0 COOP_GIVEWEAPON=400"
}
