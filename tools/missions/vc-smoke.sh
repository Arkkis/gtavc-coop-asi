# Vice City story missions with no playthrough yet: the host launches the mission, the guest stands with it, 90 s of its opening
# (cutscene, spawns, the first objective). A crash, a heal, a desync, a decode fault or a failed mission fails it: a smoke test for sync gaps, not a playthrough.
_vc_smoke(){	# script [window s, default 90: shorter where idling fails the mission] [extra host steps before the launch]
	VCONLY || return 0
	RUN -t 130 -d "host:test: smoke_done" -h "COOP_MISSIONLOG=1 COOP_MISSIONPEDS=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:${3:+$3;~500:}launch:$1;~${2:-90}000:say:smoke_done" -g "COOP_GOD=1 COOP_AUDIT=1"
	EXPECT host "mission $1 launched"
	EXPECT host "test: smoke_done"
	REJECT host "mission failed|SCRIPT DECODE FAULT"
	REJECT guest "DESYNC|SCRIPT DECODE FAULT"
}
scn_smoke_col_3(){ _vc_smoke 9; }
scn_smoke_col_4(){ _vc_smoke 10; }
scn_smoke_col_5(){ _vc_smoke 11; }
scn_smoke_cok_4(){ _vc_smoke 15; }
scn_smoke_ass_1(){ _vc_smoke 16; }
scn_smoke_kent_1(){ _vc_smoke 17; }
scn_smoke_tex_1(){ _vc_smoke 18; }
scn_smoke_tex_3(){ _vc_smoke 19; }
scn_smoke_tex_2(){ _vc_smoke 20; }
scn_smoke_bank_1(){ _vc_smoke 21; }
scn_smoke_bank_2(){ _vc_smoke 22; }
scn_smoke_bank_4(){ _vc_smoke 24; }
scn_smoke_phil_1(){ _vc_smoke 25; }
scn_smoke_phil_2(){ _vc_smoke 26; }
scn_smoke_porn_1(){ _vc_smoke 27; }
scn_smoke_porn_2(){ _vc_smoke 28; }
scn_smoke_porn_4(){ _vc_smoke 30; }
scn_smoke_bud_1(){ _vc_smoke 31; }
scn_smoke_bud_3(){ _vc_smoke 33; }
scn_smoke_cnt_1(){ _vc_smoke 34; }
scn_smoke_cnt_2(){ _vc_smoke 35; }
scn_smoke_buypro1(){ _vc_smoke 36; }
scn_smoke_carbuy1(){ _vc_smoke 37; }
scn_smoke_buypro2(){ _vc_smoke 38; }
scn_smoke_taxcut(){ _vc_smoke 40; }
scn_smoke_buypro3(){ _vc_smoke 41; }
scn_smoke_boatby(){ _vc_smoke 42; }
scn_smoke_buypro4(){ _vc_smoke 43; }
scn_smoke_lnkvbuy(){ _vc_smoke 45; }
scn_smoke_hycobuy(){ _vc_smoke 46; }
scn_smoke_ochebuy(){ _vc_smoke 47; }
scn_smoke_washbuy(){ _vc_smoke 48; }
scn_smoke_vcptbuy(){ _vc_smoke 49; }
scn_smoke_skumbuy(){ _vc_smoke 50; }
scn_smoke_cap_1(){ _vc_smoke 51 90 "setglobal:642:1;~100:setglobal:633:1;~100:setglobal:612:1;~100:setglobal:623:1;~100:setglobal:607:1;~100:setglobal:628:1"; }	# the six businesses it taxes owned (none owned: all taxed already, failed at once)
scn_smoke_bike_1(){ _vc_smoke 53; }
scn_smoke_bike_3(){ _vc_smoke 55; }
scn_smoke_cub_2(){ _vc_smoke 57; }
scn_smoke_cub_3(){ _vc_smoke 58; }
scn_smoke_cub_4(){ _vc_smoke 59; }
scn_smoke_hat_1(){ _vc_smoke 60; }
scn_smoke_hat_2(){ _vc_smoke 61; }
scn_smoke_hat_3(){ _vc_smoke 62; }
scn_smoke_rock_1(){ _vc_smoke 63; }
scn_smoke_rock_2(){ _vc_smoke 64; }
scn_smoke_rock_3(){ _vc_smoke 65 40; }	# the limo standing still fails it after ~50 s
scn_smoke_job_2(){ _vc_smoke 68; }
scn_smoke_job_3(){ _vc_smoke 69; }
scn_smoke_job_4(){ _vc_smoke 70; }
scn_smoke_job_5(){ _vc_smoke 71; }
scn_smoke_taxi_1(){ _vc_smoke 72 40; }	# the 61 s fare timer (OUTTIME)
scn_smoke_taxi_3(){ _vc_smoke 74; }
