# Vice City property purchases (BUYPRO1-4, CARBUY1, TAXCUT, BOATBY, LNKVBUY ... SKUMBUY): bought at the host's own pickup, the script runs the
# purchase (a cutscene for some), shows "<property> purchased" big and ends with no pass. Pass: the script ended on the host, the guest saw the big text.
_vc_buy(){	# script [host steps before the launch]
	VCONLY || return 0
	RUN -t 150 -d "host:mission finished:;guest:text from host: kind 1 style 5" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:${2:+$2;~500:}launch:$1" -g "COOP_GOD=1 COOP_AUDIT=1"
	EXPECT host "mission $1 launched"
	EXPECT host "mission finished:"
	EXPECT guest "text from host: kind 1 style 5"
	REJECT host "mission failed|SCRIPT DECODE FAULT"; REJECT guest "DESYNC|SCRIPT DECODE FAULT"
}
scn_buy_buypro1(){ _vc_buy 36; }
scn_buy_carbuy1(){ _vc_buy 37; }
scn_buy_buypro2(){ _vc_buy 38; }
scn_buy_taxcut(){ _vc_buy 40; }
scn_buy_buypro3(){ _vc_buy 41; }
scn_buy_boatby(){ _vc_buy 42; }
scn_buy_buypro4(){ _vc_buy 43; }
scn_buy_lnkvbuy(){ _vc_buy 45; }
scn_buy_hycobuy(){ _vc_buy 46; }
scn_buy_ochebuy(){ _vc_buy 47; }
scn_buy_washbuy(){ _vc_buy 48; }
scn_buy_vcptbuy(){ _vc_buy 49; }
scn_buy_skumbuy(){ _vc_buy 50; }
scn_buy_lnkvbuy_guest(){	# the guest buys the Links View apartment at its own pickup: the shared wallet pays, the host's script runs the purchase and the guest reads "purchased" (the teleport lands 0.8 m short of the pickup: a spot on it gets pushed out of touch range)
	VCONLY || return 0
	RUN -t 110 -d "host:mission finished:;guest:text from host: kind 1 style 5" -h "COOP_MISSIONLOG=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:money:20000" \
	    -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=+4000:tp:304.5,381,12.7,0;~4500:tp:304.5,375.5,12.7,0;~1500:key:l1:200;~2000:key:l1:200"
	EXPECT guest "property for .6000: buy pressed \(on a mission 0, money 20000\)"
	EXPECT host "wallet: guest -6000, balance 14000"
	EXPECT host "guest took pickup model 407"
	EXPECT host "mission finished: lnkvbuy"
	EXPECT guest "text from host: kind 1 style 5"
	REJECT host "mission failed|SCRIPT DECODE FAULT"; REJECT guest "DESYNC|SCRIPT DECODE FAULT"
}
