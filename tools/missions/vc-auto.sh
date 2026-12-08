# Vice City story missions played by the objective chaser (the auto step, AutoPlay in cooptest_steps.cpp): the host launches the mission, then one player
# follows its radar blips (kill blipped peds, get into blipped cars, onto coordinate blips). _vc_auto: the host plays; _vc_auto_guest: the guest plays,
# the host stands where the mission started it. Pass: the mission passed. Any crash, heal, desync or decode fault fails it.
_vc_auto(){	# key script modes secs [host steps before the launch]
	VCONLY || return 0
	RUN -t $4 -d "host:mission passed|mission failed" -h "COOP_MISSIONLOG=1 COOP_MISSIONPEDS=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:${5:+$5;~500:}launch:$2;~3000:auto:$3" -g "COOP_GOD=1 COOP_AUDIT=1"
	EXPECT host "mission passed: $1"
	REJECT host "mission failed|SCRIPT DECODE FAULT"; REJECT guest "DESYNC|SCRIPT DECODE FAULT"
}
_vc_auto_guest(){	# key script modes secs [host steps before the launch] [host steps after it]
	VCONLY || return 0
	RUN -t $4 -d "host:mission passed|mission failed" -h "COOP_MISSIONLOG=1 COOP_MISSIONPEDS=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:${5:+$5;~500:}launch:$2;~500:cue:1${6:+;$6}" -g "COOP_GOD=1 COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_STEPS=@cue:1:auto:$3"
	EXPECT host "mission passed: $1"
	REJECT host "mission failed|SCRIPT DECODE FAULT"; REJECT guest "DESYNC|SCRIPT DECODE FAULT"
}
scn_auto_col_3(){ _vc_auto COL_3 9 kgcewxaf 240; }
scn_auto_col_4(){ _vc_auto COL_4 10 kgcewxaf 240; }
scn_auto_col_5(){ _vc_auto COL_5 11 kgcewxaf 240; }
scn_auto_cok_4(){ _vc_auto COK_4 15 kgcewxaf 240; }
scn_auto_ass_1(){ _vc_auto ASS_1 16 kgcewxaf 240; }
scn_auto_kent_1(){ _vc_auto KENT_1 17 kgcewxaf 240; }
scn_auto_tex_1(){ _vc_auto TEX_1 18 kgcewxaf 240; }
scn_auto_tex_3(){ _vc_auto TEX_3 19 kgcewxaf 240; }
scn_auto_tex_2(){ _vc_auto TEX_2 20 kgcewxaf 240; }
scn_auto_bank_1(){ _vc_auto BANK_1 21 kgcewxaf 240; }
scn_auto_bank_2(){ _vc_auto BANK_2 22 kgcewxaf 240; }
scn_auto_bank_4(){ _vc_auto BANK_4 24 kgcewxaf 240; }
scn_auto_phil_1(){ _vc_auto PHIL_1 25 kgcewxaf 240; }
scn_auto_phil_2(){ _vc_auto PHIL_2 26 kgcewxaf 240; }
scn_auto_porn_1(){ _vc_auto PORN_1 27 kgcewxaf 240; }
scn_auto_porn_2(){ _vc_auto PORN_2 28 kgcewxaf 240; }
scn_auto_porn_4(){ _vc_auto PORN_4 30 kgcewxaf 240; }
scn_auto_bud_1(){ _vc_auto BUD_1 31 kgcewxaf 240; }
scn_auto_bud_3(){ _vc_auto BUD_3 33 kgcewxaf 240; }
scn_auto_cnt_1(){ _vc_auto CNT_1 34 kgcewxaf 240; }
scn_auto_cnt_2(){ _vc_auto CNT_2 35 kgcewxaf 240; }
scn_auto_cap_1(){ _vc_auto CAP_1 51 kgcewxaf 240 "setglobal:642:1;~100:setglobal:633:1;~100:setglobal:612:1;~100:setglobal:623:1;~100:setglobal:607:1;~100:setglobal:628:1"; }
scn_auto_bike_1(){ _vc_auto BIKE_1 53 kgcewxaf 240; }
scn_auto_bike_3(){ _vc_auto BIKE_3 55 kgcewxaf 240; }
scn_auto_cub_2(){ _vc_auto CUB_2 57 kgcewxaf 240; }
scn_auto_cub_3(){ _vc_auto CUB_3 58 kgcewxaf 240; }
scn_auto_cub_4(){ _vc_auto CUB_4 59 kgcewxaf 240; }
scn_auto_hat_1(){ _vc_auto HAT_1 60 kgcewxaf 240; }
scn_auto_hat_2(){ _vc_auto HAT_2 61 kgcewxaf 240; }
scn_auto_hat_3(){ _vc_auto HAT_3 62 kgcewxaf 240; }
scn_auto_rock_1(){ _vc_auto ROCK_1 63 kgcewxaf 240; }
scn_auto_rock_2(){ _vc_auto ROCK_2 64 kgcewxaf 240; }
scn_auto_rock_3(){ _vc_auto ROCK_3 65 kgcewxaf 240; }
scn_auto_job_2(){ _vc_auto JOB_2 68 kgcewxaf 240; }
scn_auto_job_3(){ _vc_auto JOB_3 69 kgcewxaf 240; }
scn_auto_job_4(){ _vc_auto JOB_4 70 kgcewxaf 240; }
scn_auto_job_5(){ _vc_auto JOB_5 71 kgcewxaf 240; }
scn_auto_taxi_1(){ _vc_auto TAXI_1 72 kgcewxaf 240; }
scn_auto_taxi_3(){ _vc_auto TAXI_3 74 kgcewxaf 240; }
