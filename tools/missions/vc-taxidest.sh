# VC's 40 extra taxi destinations (taxiDests in shared/vc/coop_standin_game.inc): the TAXI script's two lists of 15, mainland and beach, each drawn with 20 more. TAXIDEST_RUN (scenarios.sh) delivers a real fare to each.
scn_taxi_dest_mainland(){ VCONLY || return 0; TAXIDEST_RUN 0 -991,-545,10 -991,-538,10,0; }	# Little Havana: the draw takes the mainland list there
scn_taxi_dest_beach(){ VCONLY || return 0; TAXIDEST_RUN 1 95,-840,11 95,-833,11,0; }	# the Ocean Beach car park
