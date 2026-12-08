# BANK_2 (22) The Shootist: on foot to the Downtown Ammu-Nation (blip -667.8,1221), cutscene, then three range rounds
# (121/61/61 s timers; targets scored by HAS_OBJECT_BEEN_DAMAGED) at the stand, round two's mark -664.73,1269.09 (loop WAIT 13726),
# round three's -677.75,1272.03 (WAIT 19259), then talk to Phil at -651.18,1260.08 (WAIT 25079). Passed if the total $3968 beats Phil's $3988.
# The host's shootobj damages the nearest target as its bullet would; the exit door (-667.8,1210, 3 m) fails it.
# Fast path (the waits are not the test): $109 set (the tutorial already seen) lets cross skip the range talk before each round, a round ends
# by its clock set to 0.5 s (timer) after a few seconds of shots, round three shoots until the total passes Phil's (66), the score texts are woken.
_bank2_shoot(){ _rep $1 "~${2:-700}${3:-}:shootobj"; }
_bank2_host(){	# $1: round three's steps
	printf '%s' "COOP_STEPS=+1000:launch:22;~1500:setglobal:109:1;?ctl:tp:-667.8,1221,10.5,0;@6954:cross:600;@9206:shootobj$(_bank2_shoot 30 500);~300:timer:500;@13730:tp:-664.73,1269.09,9.81,0;@14248:cross:600;@15210:shootobj$(_bank2_shoot 30 400);~300:timer:500;@19263:tp:-677.75,1272.03,9.81,0;@19646:cross:600;$1;~300:timer:500;@24403:wake;@24544:wake;@24804:wake;@25079:tp:-651.18,1260.08,9.82,0"
}
scn_mission_bank_2(){ VCONLY || return 0
	mission_run BANK_2 420 "COOP_STAGELOG=3968,3988 $(_bank2_host "@20453:shootobj$(_bank2_shoot 120 400 '&$3968<66')")"
}
scn_mission_bank_2_guest(){	# the guest shoots round three at the range (its bullets on the mirrored targets: HAS_OBJECT_BEEN_DAMAGED)
	VCONLY || return 0
	mission_run BANK_2 420 "COOP_STAGELOG=3968,3988 $(_bank2_host "@20453:cue:1$(_rep 120 '~400&$3968<66:say:round3')")" \
	    "COOP_STEPS=@cue:1:tp:-676.5,1272.03,9.81,0;~700:shootobj$(_bank2_shoot 100 400)"
}
