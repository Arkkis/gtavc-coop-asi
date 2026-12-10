# PORN_2 (28) "Dildo Dodo": the Skimmer ($4406, -141.1,1030.4); six leaflet runs, each a start checkpoint (10 m any means, 3D) whose
# blip then moves to that run's end; $4414 counts the runs left (6 -> 0: passed). Fuel $4422 falls 1 per 5 s from 100; out of the plane 30 s fails.
_porn2_runs(){ local r s=""
	for r in -703,-1496,45/-872,-574,55 -601,660,44/-354.2,1088,47 -464.2,1459.3,40/-861.4,1084.8,54.5 \
		-872.8,805.8,35/-1070.8,88,35 -1130.2,-182.7,36/-1433.8,-807.1,45.5 -867.4,-343.2,40/-771.9,304.6,50.1; do
		s+=";~3000:tp:${r%/*};~3000:tp:${r#*/}"; done
	printf '%s' "$s"; }
scn_mission_porn_2(){ VCONLY || return 0
	mission_run PORN_2 300 "COOP_STAGELOG=4414,4422 COOP_STEPS=+1000:launch:28;~45000:tocar:skimmer;~1000:enter:0$(_porn2_runs)"
}
