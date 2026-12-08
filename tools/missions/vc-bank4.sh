# BANK_4 (24) The Job: the getaway car $4135 (model 150, 496.5,-84) with Phil (109) / Hilary (110) / Cam (111) aboard ($4192 = 1) to -833,-348
# (stopped, 4 m); on foot with Cam and Phil (leaders) to -894,-331.2 (loop WAIT 4903) and -896,-341 (WAIT 6036): the raid. Cam to the
# vault door -938.56,-351.5,16.8 (WAIT 10373, Cam within 1.5 m at 11190), down to -944.5,-341.58,6.3 (WAIT 11615, Cam -944.5,-344.12); The manager ($4122) is created only when the player walks through the door area -926.3..-929,-330..-327.7 (GOSUB 28472).
# the manager (56) fetched: -939.84,-351.73,6.23 (12483), -964,-337,14.6 (12602), back to -938.56,-351.5,16.8 with him (13221, 13550),
# to the vault (13879; he runs to -943.68,-343.47 himself); up again (15071, 15197), Phil's guard dies, -907.8,-345.87,12.4 (15665);
# SWAT (model 2, $4116 counts them), then $4214: 1 the pickup, 2 out at -900,-341,13.4. Outside the crew follow on foot (leaders):
# -879.57,-114.5 (WAIT 21424), -832.2,-901 with Phil within 3 m (21668), the garage -844.95,-901 (21936), inside its box.
_bank4_swat(){ _rep ${1:-12} "~3000:kill:6:far:m=2"; }
scn_mission_bank_4(){ VCONLY || return 0
	mission_run BANK_4 720 "COOP_STAGELOG=4192,4116,4214,4124 COOP_STEPS=+1000:launch:24;~22000:tp:494,-86,10.4,0;~1000:enter:0;\$4192>=1:tp:-833,-348,10.5;@4907:tpcrew:-894,-331.2,12.45;~300:godped:m=109,110,111;@6040:tpcrew:-896,-341,12.5;@10377:tp:-927.6,-328.8,13.2;~1500:tp:-938.56,-351.5,16.8;~1500:tpped:-938.56,-351.5,16.8:m=111;~300:tpped:-937.5,-351.5,16.8:m=109;@11619:tp:-944.5,-341.58,6.3;~1500:tpped:-944.5,-344.12,6.3:m=111;@12487:tp:-939.84,-351.73,6.23;@12606:tp:-964,-337,14.6;@13225:tpcrew:-938.56,-351.5,16.8;~1500:tpped:-938.56,-351.5,16.8:m=56;@13883:tpcrew:-944.5,-341.58,6.3;@15075:tp:-939.84,-351.73,6.23;@15201:tp:-922.3,-348.3,17.8;~3000:kill:3:far:m=91;~1500:kill:3:far:m=91;@15669:tp:-907.8,-345.87,12.4$(_bank4_swat);\$4214>=1:topick;\$4214>=2:tp:-900,-341,13.4;@21428:tpcrew:-879.57,-114.5,10.5;~1500:wanted:0;@21672:tpcrew:-832.2,-901,10.5;~1500:tpped:-832.2,-902,10.5:m=109;@21940:tpcrew:-844.95,-901,10.5"
}
scn_mission_bank_4_guest(){	# the guest holds off the SWAT in the bank (its hits are the host's kills)
	VCONLY || return 0
	mission_run BANK_4 720 "COOP_STAGELOG=4192,4116,4214,4124 COOP_STEPS=+1000:launch:24;~22000:tp:494,-86,10.4,0;~1000:enter:0;\$4192>=1:tp:-833,-348,10.5;@4907:tpcrew:-894,-331.2,12.45;~300:godped:m=109,110,111;@6040:tpcrew:-896,-341,12.5;@10377:tp:-927.6,-328.8,13.2;~1500:tp:-938.56,-351.5,16.8;~1500:tpped:-938.56,-351.5,16.8:m=111;~300:tpped:-937.5,-351.5,16.8:m=109;@11619:tp:-944.5,-341.58,6.3;~1500:tpped:-944.5,-344.12,6.3:m=111;@12487:tp:-939.84,-351.73,6.23;@12606:tp:-964,-337,14.6;@13225:tpcrew:-938.56,-351.5,16.8;~1500:tpped:-938.56,-351.5,16.8:m=56;@13883:tpcrew:-944.5,-341.58,6.3;@15075:tp:-939.84,-351.73,6.23;@15201:tp:-922.3,-348.3,17.8;~3000:kill:3:far:m=91;~1500:kill:3:far:m=91;@15669:tp:-907.8,-345.87,12.4;\$4116>=1:cue:1;\$4214>=1:topick;\$4214>=2:tp:-900,-341,13.4;@21428:tpcrew:-879.57,-114.5,10.5;~1500:wanted:0;@21672:tpcrew:-832.2,-901,10.5;~1500:tpped:-832.2,-902,10.5:m=109;@21940:tpcrew:-844.95,-901,10.5" \
	    "COOP_STEPS=@cue:1:tp:-905.8,-345.87,12.4,0;~1500:kill:6:far:m=2:wait$(_bank4_swat 20)"
	EXPECT guest "test: step kill: mirror ped .*hit events"
}
