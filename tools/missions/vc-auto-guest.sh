# the guest plays the missions the objective chaser passes as the host (vc-auto.sh): the host only launches them and stands still
scn_autog_cok_4(){ _vc_auto_guest COK_4 15 kgcewxaf 240; }
scn_autog_phil_2(){ _vc_auto_guest PHIL_2 26 kgcewxaf 240; }
scn_autog_porn_2(){ _vc_auto_guest PORN_2 28 kgcewxaf 240; }
scn_autog_cnt_1(){ _vc_auto_guest CNT_1 34 kgcewxaf 240 "" '$4772>=1:tp:-1047.7,-298.2,10.8'; }	# the ship scene puts the host's player on the deck, and the script goes on once that player has left the ship (the guest leaving alone does not count: both must): the standing host is taken off
scn_autog_cap_1(){ _vc_auto_guest CAP_1 51 kgcewxaf 240 "setglobal:642:1;~100:setglobal:633:1;~100:setglobal:612:1;~100:setglobal:623:1;~100:setglobal:607:1;~100:setglobal:628:1"; }
scn_autog_hat_1(){ _vc_auto_guest HAT_1 60 kgcewxaf 240; }
scn_autog_rock_2(){ _vc_auto_guest ROCK_2 64 kgcewxaf 240; }
scn_autog_job_5(){ _vc_auto_guest JOB_5 71 kgcewxaf 240; }
