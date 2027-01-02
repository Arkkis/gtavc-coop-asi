// Vice City's part of coop_sidejob.cpp: the functions of the game contract (core/shared/coop_contract.h) for it, compiled on its own
#include "coop_internal.h"
#include "coop_multi.h"
#include "opcodes.h"
// distances (metres)
#define COOP_RACE_START_M 10.0f	// a standing vehicle within this of the race's start is at it
#define COOP_KEEPER_M 30.0f	// a shopkeeper further than this from the shop's marker is another shop's

// a shared job (taxi, paramedic) the partner could take now: it drives a taxi (the owner's ambulance model) and nobody rides in or
// walks to the owner's car. The partner's car, or nil
static CVehicle *
PartnerCar(void)
{
	// (no caller reaches this in a job any more: a taxi driver runs a job of its own, and the paramedic's patients are shared,
	// RunParamedicCommand below; kept for a paramedic script that is not AMBULAN)
	if(host.sideNum != 11 || !host.sideCarVar || CCoop::sideMission2) return nil;
	CVehicle *own = CPools::GetVehiclePool()->GetAt(*host.sideCarVar);
	CVehicle *other = host.sideOwnerGuest ? HostDrives() : GuestDrives();
	if(!own || !other || other == own) return nil;
	if(host.sideNum == 14 ? !other->IsTaxi() : other->GetModelIndex() != own->GetModelIndex()) return nil;
	if(own->m_nNumPassengers > 0) return nil;	// a fare or patient aboard: the owner's job
	for(int i = CPools::GetPedPool()->GetSize() - 1; i >= 0; i--){	// one on its way in
		CPed *p = CPools::GetPedPool()->GetSlot(i);
		if(p && p->m_carInObjective == own && !p->bInVehicle && !p->IsPlayer() && p != proxy
			&& (p->m_objective == OBJECTIVE_ENTER_CAR_AS_PASSENGER || p->m_objective == OBJECTIVE_ENTER_CAR_AS_DRIVER))
			return nil;
	}
	return other;
}

// a shared job's locate on a fare or patient that the owner failed: may the partner try it?
bool
CCoop::SideTryPartner(int cmd)
{
	if(!GuestCheckFailed()) return false;
	if(cmd != COMMAND_LOCATE_PLAYER_IN_CAR_CHAR_2D && cmd != COMMAND_LOCATE_PLAYER_IN_CAR_CHAR_3D &&
	   cmd != COMMAND_LOCATE_PLAYER_ANY_MEANS_CHAR_2D && cmd != COMMAND_LOCATE_PLAYER_ANY_MEANS_CHAR_3D) return false;
	return PartnerCar() != nil;
}

bool
CCoop::SideFareCentre(CVector *pos)
{
	if(!host.inSide || host.sideNum != 14) return false;
	CVehicle *other = PartnerCar();
	if(other && (host.game.fareTurn = !host.game.fareTurn)) *pos = other->GetPosition();
	return true;
}

void
CCoop::SideSwitchOwner(void)
{
	CVehicle *own = CPools::GetVehiclePool()->GetAt(*host.sideCarVar);
	CVehicle *other = host.sideOwnerGuest ? HostDrives() : GuestDrives();
	if(!other) return;
	host.sideOwnerGuest = !host.sideOwnerGuest;
	*host.sideCarVar = CPools::GetVehiclePool()->GetIndex(other);
	if(own && own->IsCar() && other->IsCar()){	// the script's taxi light goes with the job
		((CAutomobile*)other)->bTaxiLight = ((CAutomobile*)own)->bTaxiLight;
		((CAutomobile*)own)->bTaxiLight = false;
	}
	guestMissionHold = false;
	host.sideMask = 0;
	printf("[COOP] side mission %d: the %s took the job (car %d)\n", host.sideNum, host.sideOwnerGuest ? "guest" : "host", *host.sideCarVar);
}

// VC's interiors: the script SHIT warps the player through every interior door (mall, Malibu, strip club, mansion...). Counting the guest
// there warped it in by the either-player check and straight back out (the stand-in still stood in the door's locate, which is also the
// exit's): the guest never got into the mall. The guest's own game walks it through the doors (GuestDoorFrame); the script is the host's.
bool
CCoop::DoorScript(void)
{
	CRunningScript *s = (CRunningScript*)runningScript;
	if(!s) return false;
	const char *n = s->m_abScriptName;
	return (n[0]|32) == 's' && (n[1]|32) == 'h' && (n[2]|32) == 'i' && (n[3]|32) == 't' && n[4] == 0;
}

// Paramedic (AMBULAN, mission 76) with two ambulances: the patients are shared, as in III. VC's script runs one subroutine
// (PARA_SUB..PARA_SUBEND) for each of its twelve patients, called from twelve sites 82 bytes apart, with the patient's ped, state and
// blip copied into $6785-7: the patient is told by the return address. Whoever passes the pick-up locate first (state 1,
// LOCATE_PLAYER_IN_CAR_CHAR_3D, the owner tried first) carries that patient, and its subroutine runs as that player with the script's
// car $6741 and damage baseline $6746 swapped to that player's. The level's count and timer are one. The owner leaving its ambulance
// still ends the job for both.
enum {
	PARA_SUB = 7618,
	PARA_SUBEND = 8557,
	PARA_RETURN = 6182,
	PARA_STEP = 82,
	PARA_PATIENTS = 12,
	PARA_CAR = 6741,
	PARA_HEALTH = 6746,
	PARA_STATE = 6786
};

static struct {
	int8 carrier[PARA_PATIENTS];	// 0 nobody yet, 1 host, 2 guest
	int32 car[2], health[2];
} para;


static void
ParaReset(void)
{
	memset(&para, 0, sizeof(para));
	para.car[0] = para.car[1] = -1;
	para.health[0] = para.health[1] = 1000;
}

// the partner's ambulance (the owner's model), remembered while it drives one
static void
ParaSeeCars(void)
{
	CVehicle *own = CPools::GetVehiclePool()->GetAt(CoopScriptVar(PARA_CAR));
	if(!own) return;
	CVehicle *v[2] = { HostDrives(), GuestDrives() };
	for(int k = 0; k < 2; k++)
		if(v[k] && v[k]->GetModelIndex() == own->GetModelIndex()) para.car[k] = CPools::GetVehiclePool()->GetIndex(v[k]);
}

static int8
ParaRunAs(CRunningScript *s, const CommandStart &at, int who, bool retry)
{
	bool partner = (who == 2) != host.sideOwnerGuest;
	int32 &car = CoopScriptVar(PARA_CAR), &hp = CoopScriptVar(PARA_HEALTH);
	int32 ownCar = car, ownHp = hp;
	if(partner){
		car = para.car[who-1];
		hp = para.health[who-1];
	}
	int8 r;
	if(retry){
		CCoop::SideBegin(partner);
		r = RetryCommand(s, at);
	}else{
		CCoop::CompareBegin();
		CCoop::SideBegin(partner);
		r = s->ProcessOneCommandInner();
	}
	CCoop::SideEnd();
	if(partner){
		para.health[who-1] = hp;
		if(car >= 0) para.car[who-1] = car;
		car = ownCar;
		hp = ownHp;
	}
	return r;
}

// this job's level 1 got its second patient here: only then is level 2's count put back (not in single player)
static bool raised;

static int8
RunParamedicCommand(CRunningScript *s, const CommandStart &at, int32 cmd)
{
	int owner = host.sideOwnerGuest ? 2 : 1, other = 3 - owner;
	int32 off = at.ip - SIZE_MAIN_SCRIPT;
	int p = -1;
	if(off >= PARA_SUB && off <= PARA_SUBEND && s->m_nStackPointer > 0){
		int32 ret = (int32)s->m_anStack[s->m_nStackPointer - 1] - SIZE_MAIN_SCRIPT - PARA_RETURN;
		if(ret >= 0 && ret % PARA_STEP == 0 && ret / PARA_STEP < PARA_PATIENTS) p = ret / PARA_STEP;
	}
	ParaSeeCars();
	// two patients on level 1 while linked (main.scm makes level N's N patients from 774, $6744 the count, $6743 the ones made, $6756 the
	// level): each player has one to carry from the start. Level 1 then needs both; level 2 is back to two ($6744 went 2 -> 3 at the
	// level's end), so the twelve patient slots still last the twelve levels. The reward (level squared x 50) is the level's
	if(off == 774 && CoopScriptVar(6743) == 0){
		int32 &count = CoopScriptVar(6744), level = CoopScriptVar(6756);
		if(level == 1 && count == 1){	// a new job's first level, as main.scm made it
			raised = CCoop::IsHostLinked();
			if(raised){
				count = 2;
				printf("[COOP] ambulance: level 1 has two patients (linked)\n");	// always on
			}
		}else if(raised && level >= 2 && count == level + 1){
			raised = false;
			count = level;
			printf("[COOP] ambulance: level %d back to %d patients\n", level, level);	// always on
		}
	}
	int who = owner;
	if(p >= 0){
		if(off == PARA_SUB && CoopScriptVar(PARA_STATE) <= 1) para.carrier[p] = 0;	// waiting or done: anyone's again
		// the partner's ambulance is gone: the patient is the owner's to answer for
		if(para.carrier[p] == other && !CPools::GetVehiclePool()->GetAt(para.car[other-1])){
			printf("[COOP] ambulance: patient %d's carrier lost its ambulance\n", p);
			para.carrier[p] = owner;
		}
		if(para.carrier[p]) who = para.carrier[p];
	}
	int8 r = ParaRunAs(s, at, who, false);
	if(p >= 0 && who == owner && !para.carrier[p] && cmd == COMMAND_LOCATE_PLAYER_IN_CAR_CHAR_3D && CoopScriptVar(PARA_STATE) == 1
		&& CCoop::GuestCheckFailed() && (other == 1 ? HostDrives() : GuestDrives()) && CPools::GetVehiclePool()->GetAt(para.car[other-1])){
		r = ParaRunAs(s, at, other, true);
		if(!CCoop::GuestCheckFailed()){
			para.carrier[p] = other;
			printf("[COOP] ambulance: patient %d carried by the %s\n", p, other == 2 ? "guest" : "host");
		}
	}else if(p >= 0 && cmd == COMMAND_LOCATE_PLAYER_IN_CAR_CHAR_3D && CoopScriptVar(PARA_STATE) == 1 && !CCoop::GuestCheckFailed()
		&& !para.carrier[p]){
		para.carrier[p] = owner;
		printf("[COOP] ambulance: patient %d carried by the %s\n", p, owner == 2 ? "guest" : "host");
	}
	return r;
}

void GameSideReset(void){ ParaReset(); }
int
GameSideCarrier(void)
{
	int r = 0;
	for(int p = 0; p < PARA_PATIENTS; p++) if(para.carrier[p] > 0) r |= para.carrier[p];
	return r;
}

// the pizza run's count on the guest's screen is its own
int32
GameGuestCounter(uint32 off, int32 value)
{
	const CRunningScript *job = (const CRunningScript*)host.oddJob;
	bool pizzas = off == 8008*4 && job && strcasecmp(job->m_abScriptName, "PIZZA") == 0;
	return pizzas && host.game.ojPass != 2 ? host.game.ojPizzas : value;
}

// ---------------------------------------------------------------- odd jobs (79-96) with two players
static void VrBegin(int n);
enum { PIZZA_START = 6 };	// the guest's own pizzas at the job's start, as the script gives the host
static void VrGuestLine(const wchar *text, uint32 ms = 100);
static bool pizzaTwo;	// Pizza: level 1 was made two customers (PizzaCommand)
static bool vrStory;	// the armed script is a story mission with a race in it (BIKE1, BANKJO3): only the race runs its own way
// (a job's start: no pass of the last one left open)
bool
GameOddJob(int n)
{
	if(!GameScriptKnown()) return false;
	host.game.ojPass = 0;
	pizzaTwo = false;
	host.game.ojPizzas = PIZZA_START;
	memset(host.game.ojSlotAt, 0, sizeof(host.game.ojSlotAt));
	// Cone Crazy (CARPRK1) clears nothing: the main script's car park code filled the roof ($5028) for the guest up there (its area
	// checks pass for either player), so its parked cars stand in the course. The script's own roof box; $5028 stays set, or the
	// roof is filled again. A seated guest's car is kept (its avatar is a mission char)
	if(n == 91 && CCoop::IsHostLinked()){
		CWorld::ClearCarsFromArea(104.5f, -1236.6f, 29.9f, 158.3f, -1142.1f, 36.8f);
		printf("[COOP] Cone Crazy: the car park roof's parked cars cleared (linked: the guest's presence filled it)\n");	// always on
	}
	VrBegin(n);
	vrStory = n == 23 || n == 53;
	return (n >= 79 && n <= 96) || vrStory;
}

static CVehicle *
DrivesModel(bool guestSide, int model)
{
	CVehicle *v = guestSide ? (host.sensor ? GuestDrives() : nil) : HostDrives();
	return v && v->GetModelIndex() == model ? v : nil;
}

// a car check on the host's RC car or a player's car that failed: again on the other player's (the guest's RC toy reaches RC Raider's
// checkpoints, the RC races' gates); the script's variable holds the other car for the retry only
static int8
OddJobCarCheck(CRunningScript *s, const CommandStart &at)
{
	CCoop::CompareBegin();
	int8 r = s->ProcessOneCommandInner();
	if(!CCoop::GuestCheckFailed()) return r;
	uint32 ip = at.ip + 2;
	uint8 type = CTheScripts::Read1ByteFromScript(&ip);
	if(type != ARGUMENT_GLOBALVAR && type != ARGUMENT_LOCALVAR) return r;
	uint16 off = CTheScripts::Read2BytesFromScript(&ip);
	int32 *var = type == ARGUMENT_GLOBALVAR ? (int32*)&CTheScripts::ScriptSpace[off] : &s->m_anLocalVariables[off];
	CVehicle *v = CPools::GetVehiclePool()->GetAt(*var), *other = nil;
	if(!v) return r;
	CVehicle *cars[MULTI_MAX];
	int n = 0;
	if(v == CWorld::Players[0].m_pRemoteVehicle){
		for(int i = 0; i < MULTI_MAX; i++) if(CoopRcOf(i)) cars[n++] = CoopRcOf(i);
	}else if(v == HostDrives()){
		if(GuestDrives()) cars[n++] = GuestDrives();
	}else if(v == GuestDrives()){
		if(HostDrives()) cars[n++] = HostDrives();
	}
	int32 was = *var;
	bool tried = false;
	for(int i = 0; i < n && !(tried && CCoop::GuestCheckPassed()); i++){
		if(cars[i]->GetStatus() == STATUS_WRECKED) continue;
		other = cars[i];
		*var = CPools::GetVehiclePool()->GetIndex(other);
		r = RetryCommand(s, at);
		*var = was;
		tried = true;
	}
	if(!tried) return r;
	if(CCoop::GuestCheckPassed() && coopAudit)
		printf("[COOP] odd job %s: the car check at %d passed for the %s\n",
			s->m_abScriptName, (int)(at.ip - SIZE_MAIN_SCRIPT), other == HostDrives() ? "host" : "guest");
	return r;
}

// a block of the job's code run once per player, its vehicle variable naming that player's vehicle and, for the guest, the guest's
// stand-in as the player (and its keys: CCoop::guestButtons)
static int8
OddJobPassCommand(CRunningScript *s)
{
	if(host.game.ojPass != 2) return s->ProcessOneCommandInner();
	PlayerPush(host.sensor, PS_PED);
	CCoop::guestButtons = true;
	int8 r = s->ProcessOneCommandInner();
	CCoop::guestButtons = false;
	PlayerPop();
	return r;
}

static void
OddJobPassBegin(int pass, int32 *var, CVehicle *v)
{
	host.game.ojPass = pass;
	host.game.ojVar = *var;
	if(coopAudit) printf("[COOP] odd job pass %d begins (vehicle %d)\n", pass, v ? CPools::GetVehicleRef(v) : -1);
	if(v) *var = CPools::GetVehiclePool()->GetIndex(v);
}

static void
OddJobPassEnd(int32 *var)
{
	*var = host.game.ojVar;
	host.game.ojPass = 0;
}

// Ice cream (ICECRE1): the customer search (mission 830-1595: IS_PLAYER_STOPPED, the jingle on in van $7831, customers within 20 m of
// the player sent to buy at $7831) runs as one player each time, in turn when both drive a Mr Whoopee with the jingle on: customers
// come to the guest's van too. The four customer slots, the count and the score are the job's, shared.
static bool
IceCreamCommand(CRunningScript *s, const CommandStart &at, int32 cmd, int8 *r)
{
	int ip = at.ip - SIZE_MAIN_SCRIPT;
	int32 *van = CTheScripts::GetPointerToScriptVariable(7831*4);
	if(host.game.ojPass == 0){
		if(ip != 830) return false;
		CVehicle *hv = DrivesModel(false, MI_MRWHOOP), *gv = DrivesModel(true, MI_MRWHOOP);
		if(hv && !hv->m_bSirenOrAlarm) hv = nil;
		if(gv && !gv->m_bSirenOrAlarm) gv = nil;
		bool guestTurn = gv && (!hv || (host.game.ojTurn = !host.game.ojTurn));
		if(guestTurn) OddJobPassBegin(2, van, gv);
		else if(hv) OddJobPassBegin(1, van, hv);
		else return false;
	}
	*r = OddJobPassCommand(s);
	// always on
	if(host.game.ojPass == 2 && cmd == COMMAND_SET_CHAR_OBJ_BUY_ICE_CREAM) printf("[COOP] ice cream: a customer goes to the guest's van\n");
	int now = s->m_nIp - SIZE_MAIN_SCRIPT;
	if(now < 830 || now >= 1595) OddJobPassEnd(van);
	return true;
}

// Pizza's stock: the job keeps one count ($8008, on both screens, filled for both by either player's visit to the shop). Linked, it is the
// host's and the guest has its own (host.game.ojPizzas, swapped in for its throw pass): a visit fills only the visitor's, and a player who
// is out gets the way back to the shop on its own map and screen, while the other goes on
enum {
	PIZZA_FULL = 6,
	PIZZA_VAR = 8008,
	PIZZA_THROWN = 8009,	// the throw key's latch
	PIZZA_SHOP = 8036,	// the shop's x, y, z
	PIZZA_ALL_DONE = 8007,	// 1: every customer of the level served, both are sent to the shop by the script
	PIZZA_OUT_SAID = 123,	// 1: the script is in its own "out of pizzas" state (begun before the link)
	PIZZA_SLOTS = 7976	// the six thrown pizzas (objects) the customers look at, each named by the count it was thrown at
};
static int32 pizzaBlip[2] = { -1, -1 };	// the way back to the shop, the host's and the guest's

static void
PizzaMarker(int who, bool on)	// who 0 the host, 1 the guest
{
	int32 &blip = pizzaBlip[who];
	if(on == (blip != -1)) return;
	if(!on){
		CRadar::ClearBlip(blip);
		blip = -1;
		return;
	}
	float *shop = (float*)CTheScripts::GetPointerToScriptVariable(PIZZA_SHOP*4);
	blip = CRadar::SetCoordBlip(BLIP_COORD, CVector(shop[0], shop[1], shop[2]), 5, BLIP_DISPLAY_BOTH);
	CRadar::ChangeBlipScale(blip, 3);
	int8 was = host.drawOwner;
	host.drawOwner = who + 1;
	CCoop::BlipCreated(CRadar::GetActualBlipArrayIndex(blip));
	host.drawOwner = was;
	printf("[COOP] pizza: the %s is out of pizzas: the shop is on its map\n", who ? "guest" : "host");	// always on
}

void
GamePizzaOver(void)
{
	for(int who = 0; who < 2; who++) PizzaMarker(who, false);
}

// the player stands still at the shop on a pizza scooter, as the script's own check asks (LOCATE_STOPPED_PLAYER_IN_CAR_3D, 5 m)
static bool
AtPizzaShop(int who)
{
	const float reach = 5.0f;	// metres
	CVehicle *v = DrivesModel(who == 1, MI_PIZZABOY);
	if(!v || v->m_vecMoveSpeed.MagnitudeSqr() >= 0.0001f) return false;
	float *shop = (float*)CTheScripts::GetPointerToScriptVariable(PIZZA_SHOP*4);
	CVector d = v->GetPosition() - CVector(shop[0], shop[1], shop[2]);
	return Abs(d.x) <= reach && Abs(d.y) <= reach && Abs(d.z) <= reach;
}

// once a round of the job's loop: who stands at the shop is filled up, who is out is shown the way
static void
PizzaStockRound(void)
{
	bool scripts = CoopScriptVar(PIZZA_ALL_DONE) != 0 || CoopScriptVar(PIZZA_OUT_SAID) != 0;	// the script sends both there itself
	int32 *stock[2] = { &CoopScriptVar(PIZZA_VAR), &host.game.ojPizzas };
	for(int who = 0; who < 2; who++){
		if(!scripts && *stock[who] < PIZZA_FULL && AtPizzaShop(who)){
			*stock[who] = PIZZA_FULL;
			printf("[COOP] pizza: the %s fetched pizzas (host %d, guest %d)\n", who ? "guest" : "host", *stock[0], *stock[1]);	// always on
		}
		bool out = !scripts && *stock[who] <= 0 && DrivesModel(who == 1, MI_PIZZABOY);
		if(out && pizzaBlip[who] == -1){
			if(who) VrGuestLine(TheText.Get("PIZ1_02"), 5000);
			else{
				CCoop::textFor = 1;
				CMessages::AddMessageJumpQ(TheText.Get("PIZ1_02"), 5000, 1);
			}
		}
		// (off its scooter for a moment: the marker stays)
		if(out || *stock[who] > 0 || scripts) PizzaMarker(who, out);
	}
}

// the commands of the job's loop that read or fill the one count; true: the command was run here
static bool
PizzaStockCommand(CRunningScript *s, int ip, int8 *r)
{
	int32 &hosts = CoopScriptVar(PIZZA_VAR);
	switch(ip){
	case 1095:	// the loop's WAIT
		PizzaStockRound();
		return false;
	case 1833: case 2512:{	// any pizzas left? none sends both back and takes the customers off both maps: each player is sent alone here
		if(CoopScriptVar(PIZZA_OUT_SAID) != 0) return false;
		int32 was = hosts;
		hosts = 1;
		*r = s->ProcessOneCommandInner();
		hosts = was;
		return true;
	}
	case 1287: case 2296: case 2452:{	// a visit fills the count: the visitor's alone
		bool at[2] = { AtPizzaShop(0), AtPizzaShop(1) };
		if(!at[0] && !at[1]) at[s->m_coop.player == 2] = true;
		int32 was = hosts;
		*r = s->ProcessOneCommandInner();
		if(!at[0]) hosts = was;
		if(at[1]) host.game.ojPizzas = PIZZA_FULL;
		printf("[COOP] pizza: filled for %s (host %d, guest %d)\n",	// always on
			at[0] && at[1] ? "both" : at[1] ? "the guest" : "the host", hosts, host.game.ojPizzas);
		return true;
	}
	}
	return false;
}

// the guest's latch and count in for its throw pass, and back out
static void
PizzaSwap(void)
{
	int32 &thrown = CoopScriptVar(PIZZA_THROWN), &count = CoopScriptVar(PIZZA_VAR);
	int32 t = thrown;
	thrown = host.game.ojThrown;
	host.game.ojThrown = t;
	t = count;
	count = host.game.ojPizzas;
	host.game.ojPizzas = t;
}

// a thrown pizza goes into the slot of its thrower's count: the other player's, thrown at the same count and still in the air, moves to the
// slot used longest ago (else its customer never saw it)
static void
PizzaSlotKept(int slot, int32 was)
{
	const uint32 flightMs = 8000;
	uint32 now = NowMs();
	uint32 *at = host.game.ojSlotAt;
	bool flying = at[slot] && (int32)(now - at[slot]) < (int32)flightMs;
	uint32 wasAt = at[slot];
	at[slot] = now;
	if(!flying || was == CoopScriptVar(PIZZA_SLOTS + slot)) return;
	int oldest = -1;
	for(int i = 0; i < PIZZA_FULL; i++){
		if(i == slot) continue;
		if(oldest < 0 || !at[i] || (at[oldest] && (int32)(at[i] - at[oldest]) < 0)) oldest = i;
	}
	CoopScriptVar(PIZZA_SLOTS + oldest) = was;
	at[oldest] = wasAt;
}

// Pizza (PIZZA): the throw (mission 6055-6582, GOSUBbed from the delivery loop: in scooter $7965, look left or right with fire throws
// one of the pizzas $8008 from the scooter, latch $8009) runs for the host, then again for the guest on its own pizza scooter with
// its keys, its own latch and its own pizzas
static bool
PizzaCommand(CRunningScript *s, const CommandStart &at, int32 cmd, int8 *r)
{
	int ip = at.ip - SIZE_MAIN_SCRIPT;
	int32 *scooter = CTheScripts::GetPointerToScriptVariable(7965*4);
	// two customers on level 1 while linked (the level's customers are made from 1355: $7994 the count, which is also the level, $7995
	// the ones made): each player has one to deliver to from the start. Level 2 is back to two ($7994 went 2 -> 3 at the level's end),
	// so the job still ends after level 10's ten
	if(ip == 1355 && *CTheScripts::GetPointerToScriptVariable(7995*4) == 0){
		int32 &count = *CTheScripts::GetPointerToScriptVariable(7994*4);
		if(count == 1 && CCoop::IsHostLinked()){
			count = 2;
			pizzaTwo = true;
			printf("[COOP] pizza: level 1 has two customers (linked)\n");	// always on
		}else if(pizzaTwo && count == 3){
			count = 2;
			pizzaTwo = false;
			printf("[COOP] pizza: level 2 back to two customers\n");	// always on
		}
	}
	if(host.game.ojPass == 0){
		if(ip != 6055) return PizzaStockCommand(s, ip, r);
		OddJobPassBegin(1, scooter, DrivesModel(false, MI_PIZZABOY));
	}else if(ip == 6582){
		bool guestPass = host.game.ojPass == 2;
		OddJobPassEnd(scooter);
		// the command at the block's end as usual
		if(guestPass){
			PizzaSwap();
			return false;
		}
		CVehicle *gv = DrivesModel(true, MI_PIZZABOY);
		bool fire = (remote.act & COOP_ACT_FIRE) != 0;
		// always on: a throw the guest tried, and what it had (one that worked prints "the guest threw one")
		if(fire && !host.game.ojFireSeen){
			CVehicle *rv = host.sensor ? GuestDrives() : nil;
			printf("[COOP] pizza: the guest presses fire: look left %d right %d, its vehicle model %d%s, pizzas %d, its latch %d\n",
				(remote.act & COOP_ACT_LEFT) != 0, (remote.act & COOP_ACT_RIGHT) != 0, rv ? rv->GetModelIndex() : -1,
				gv ? "" : " (no pizza scooter: no throw)", host.game.ojPizzas, host.game.ojThrown);
		}
		host.game.ojFireSeen = fire;
		if(!gv) return false;
		OddJobPassBegin(2, scooter, gv);	// the host's pass ended: the guest's, on its own scooter
		PizzaSwap();
		s->m_nIp = SIZE_MAIN_SCRIPT + 6055;
		*r = 0;
		return true;
	}
	int32 left = *CTheScripts::GetPointerToScriptVariable(8008*4);
	// the thrown pizza's object into a slot (SET_VAR_INT_TO_VAR_INT, a global first)
	static const int SET_VAR_INT_TO_VAR_INT = 0x84;
	int slot = -1;
	if(cmd == SET_VAR_INT_TO_VAR_INT){
		uint32 arg = at.ip + 3;	// behind the command and the argument's type
		slot = (uint16)CTheScripts::Read2BytesFromScript(&arg)/4 - PIZZA_SLOTS;
	}
	bool slots = slot >= 0 && slot < PIZZA_FULL;
	int32 was = slots ? CoopScriptVar(PIZZA_SLOTS + slot) : 0;
	*r = OddJobPassCommand(s);
	if(slots) PizzaSlotKept(slot, was);
	// always on
	if(host.game.ojPass == 2 && *CTheScripts::GetPointerToScriptVariable(8008*4) < left)
		printf("[COOP] pizza: the guest threw one (%d left)\n", *CTheScripts::GetPointerToScriptVariable(8008*4));
	return true;
}

// Hotring: the host's checkpoint is the host's alone (the guest's laps are counted in HotringFrame, coop_game.cpp); at the end checks (14651,
// after every opponent was compared) the guest ahead of the host is one place more for the host, and the guest's finish ends the race:
// won when the guest won, else the better of the two places once the host finishes
static bool
OvalCommand(CRunningScript *s, const CommandStart &at, int32 cmd, int8 *r)
{
	int ip = (int)(at.ip - SIZE_MAIN_SCRIPT);
	if(ip == 4611 && cmd == COMMAND_LOCATE_PLAYER_IN_CAR_3D){
		*r = s->ProcessOneCommandInner();
		return true;
	}
	// ($6999: the finish was shown)
	if(ip != 14651 || !host.game.raceOn || *CTheScripts::GetPointerToScriptVariable(6999*4) != 0) return false;
	int32 &laps = *CTheScripts::GetPointerToScriptVariable(6988*4), &place = *CTheScripts::GetPointerToScriptVariable(7441*4),
		hostProg = *CTheScripts::GetPointerToScriptVariable(6989*4);
	CVector2D tgt(*(float*)CTheScripts::GetPointerToScriptVariable(7483*4), *(float*)CTheScripts::GetPointerToScriptVariable(7484*4));
	if(host.game.raceFin || host.game.raceProg > hostProg
		|| (host.game.raceProg == hostProg && host.game.raceHostGap < (CVector2D(FindPlayerCoors()) - tgt).Magnitude()))
		place++;
	// always on
	if(host.game.raceFin == 1 && laps < 12){
		laps = 12;
		place = 1;
		printf("[COOP] hotring: the guest won, the race is won\n");
	}
	// always on
	else if(laps >= 12 && host.game.raceFin && host.game.raceFin < place){
		printf("[COOP] hotring: the host finishes %d, the guest's place %d counts\n", place, host.game.raceFin);
		place = host.game.raceFin;
	}
	else if(laps >= 12) printf("[COOP] hotring: the host finishes in place %d\n", place);	// always on
	return false;
}

// The races with two racers: the street races (RACE), the RC car and plane races, Alloy Wheels of Steel (BIKE1) and The Driver (BANKJO3).
// They share one skeleton: a start check, the making of the first checkpoint blips, and a loop with the player's part (the checkpoint
// locate, the count, the next checkpoint and its blips), the racers' parts and the place text with the corona. The first blips, the
// player's part and the place part each run twice a frame, as the host and then as the guest, with the player's variables swapped for
// the guest's copy (and the RC races' car variable naming the guest's RC toy); texts, coronas and blips of a turn are that player's
// alone. The place counts the racers and the other player. A street start waits for both players stopped at the marker, each in a
// vehicle. Either player passing the last checkpoint passes; a racer doing it first still fails.
struct VcRace {
	int8 mission;
	int32 start; int16 startVar;	// the start's stopped-in-marker check and its point (0: none, the RC races)
	int32 blips, blipsEnd, turn, locate, turnEnd, place, placeEnd;
	int16 placeVar, carVar, cars[3], counts[3];	// (carVar: the RC car the checks name, 0 the player's own vehicle)
	int16 vars[10];	// checkpoints passed, this checkpoint's xyz, the next one's, their two blips, one more
};
static const VcRace vcRaces[] = {
	{ 82, 16621, 7504, 17286, 17469, 17568, 17572, 17845, 20797, 21014, 7441, 0, { 7418, 7419, 7420 }, { 7437, 7438, 7439 },
		{ 7436, 7483, 7484, 7485, 7486, 7487, 7488, 7431, 7432, 7448 } },
	{ 94, 0, 0, 2979, 3145, 3286, 3306, 3526, 4402, 4611, 8228, 8219, { 8214, 8215, 8216 }, { 8224, 8225, 8226 },
		{ 8223, 8187, 8188, 8189, 8190, 8191, 8192, 8208, 8209, 0 } },
	{ 95, 0, 0, 2356, 2529, 2676, 2696, 2924, 3698, 3907, 8473, 8464, { 8459, 8460, 8461 }, { 8469, 8470, 8471 },
		{ 8468, 8431, 8432, 8433, 8434, 8435, 8436, 8453, 8454, 0 } },
	{ 53, 3064, 5131, 4765, 4938, 5273, 5277, 5531, 6740, 6949, 5252, 0, { 5144, 5156, 5169 }, { 5145, 5157, 5170 },
		{ 5134, 5125, 5126, 5127, 5128, 5129, 5130, 5247, 5248, 0 } },
	{ 23, 3475, 4007, 4364, 4489, 5149, 5153, 5390, 5954, 6099, 4086, 0, { 3996, 0, 0 }, { 3997, 0, 0 },
		{ 4013, 4010, 4011, 4012, 4014, 4015, 4016, 4081, 4082, 0 } },
};
static struct {
	const VcRace *r;
	bool on;	// the guest's copy is set up
	int8 turn;	// whose turn runs: 1 host, 2 guest
	int32 other[10];	// the variables of the player whose turn it is not
	int32 carKeep;	// the host's RC car while the variable names the guest's
	uint16 sp;	// the script's stack depth in the part running (deeper: a subroutine of the part)
	uint32 saidAt;
} vr;


static CVehicle *
VrVeh(int who)
{
	if(vr.r->carVar)
		return who == 2 ? (host.game.rcRef ? CPools::GetVehicle(host.game.rcRef) : nil) : (CVehicle*)CWorld::Players[0].m_pRemoteVehicle;
	// (any seat: a player riding with the other races with it)
	if(who == 2) return GuestCar();
	CPlayerPed *me = CCoop::RealHostPed();
	return me && me->bInVehicle ? me->m_pMyVehicle : nil;
}

static void
VrSwap(void)
{
	const VcRace *R = vr.r;
	for(int i = 0; i < 10; i++) if(R->vars[i]){
		int32 &v = CoopScriptVar(R->vars[i]);
		int32 t = v;
		v = vr.other[i];
		vr.other[i] = t;
	}
	if(R->carVar){
		int32 &c = CoopScriptVar(R->carVar);
		if(vr.turn == 1){
			CVehicle *v = VrVeh(2);
			vr.carKeep = c;
			c = v ? CPools::GetVehiclePool()->GetIndex(v) : -1;
		}
		else c = vr.carKeep;
	}
	vr.turn = 3 - vr.turn;
}

static void
VrEnd(void)
{
	if(vr.r && vr.turn == 2) VrSwap();
	if(vr.on){
		CRadar::ClearBlip(vr.other[7]);
		CRadar::ClearBlip(vr.other[8]);
	}
	memset(&vr, 0, sizeof(vr));
	vr.turn = 1;
}

static void
VrBegin(int n)
{
	VrEnd();
	for(int i = 0; i < (int)ARRAY_SIZE(vcRaces); i++) if(vcRaces[i].mission == n) vr.r = &vcRaces[i];
}

// who's place, 0 first: the racers and the other player with more checkpoints, or as many and nearer to this one's next
static int
VrPlace(int who)
{
	const VcRace *R = vr.r;
	CVector to(*(float*)&CoopScriptVar(R->vars[1]), *(float*)&CoopScriptVar(R->vars[2]), 0.0f);
	int mine = CoopScriptVar(R->vars[0]), place = 0;
	CVehicle *v = VrVeh(who);
	CVector me = v ? v->GetPosition() : who == 2 ? host.sensor->GetPosition() : FindPlayerCoors();
	float d = (me - to).Magnitude2D();
	for(int i = 0; i < 3; i++){
		if(!R->cars[i]) continue;
		v = CPools::GetVehiclePool()->GetAt(CoopScriptVar(R->cars[i]));
		int n = CoopScriptVar(R->counts[i]);
		if(v && v->GetStatus() != STATUS_WRECKED && (n != mine ? n > mine : (v->GetPosition() - to).Magnitude2D() < d)) place++;
	}
	v = VrVeh(3 - who);
	if(vr.on && v && (vr.other[0] != mine ? vr.other[0] > mine : (v->GetPosition() - to).Magnitude2D() < d)) place++;
	return place;
}

static bool
VrAtStart(int who)
{
	CVehicle *v = VrVeh(who);
	CVector to(*(float*)&CoopScriptVar(vr.r->startVar), *(float*)&CoopScriptVar(vr.r->startVar + 1), 0.0f);
	return v && v->GetMoveSpeed().MagnitudeSqr() < sq(0.02f) && (v->GetPosition() - to).Magnitude2D() < COOP_RACE_START_M;
}

static void
VrGuestLine(const wchar *text, uint32 ms)
{
	host.guestNow.text = text;
	host.guestNow.time = ms;
	host.guestNow.flag = 1;
	host.guestNow.start = CTimer::GetTimeInMilliseconds();
}

static bool
VcRaceCommand(CRunningScript *s, const CommandStart &at, int32 cmd, int8 *r)
{
	const VcRace *R = vr.r;
	int32 off = at.ip - SIZE_MAIN_SCRIPT;
	if(cmd == COMMAND_MISSION_HAS_FINISHED){
		VrEnd();
		return false;
	}
	if(R->start && off == R->start){	// the script's marker for one player, the other stopped beside it
		*r = RunPlayerCheck(s, at);
		bool a = VrAtStart(1), b = VrAtStart(2);
		if(!s->m_bCondResult && !(a && b)){
			s->m_bCondResult = true;
			if(CoopEvery(vr.saidAt, 3000)){
				CCoop::textFor = 0;
				CMessages::AddMessageJumpQ(TheText.Get("CO_RACE1"), 3500, 1);
				CVehicle *gv = VrVeh(2);
				printf("[COOP] race: the start waits for both players at the marker (host %d, guest %d; marker %.1f %.1f, guest car %d at %.1f %.1f speed %.3f)\n",
					a, b, *(float*)&CoopScriptVar(vr.r->startVar), *(float*)&CoopScriptVar(vr.r->startVar + 1), host.guestCurVeh,
					gv ? gv->GetPosition().x : 0.0f, gv ? gv->GetPosition().y : 0.0f, gv ? gv->GetMoveSpeed().Magnitude() : -1.0f);
			}
		}
		return true;
	}
	bool inTurn = off >= R->turn && off < R->turnEnd;
	if(off == R->blips || off == R->turn || off == R->place) vr.sp = s->m_nStackPointer;
	bool in = (off >= R->blips && off < R->blipsEnd) || inTurn || (off >= R->place && off < R->placeEnd)
		|| (vr.turn == 2 && s->m_nStackPointer > vr.sp);
	if(vr.turn == 2 && !in){	// the guest's turn is over (or it won: the pass is run with the host's variables back)
		VrSwap();
		// it left by a jump: its last checkpoint. What the script does next reads the count (BANKJO3 plays its closing line only at the
		// full count and waits for it to end)
		if(off != R->blipsEnd && off != R->turnEnd && off != R->placeEnd) CoopScriptVar(R->vars[0]) = vr.other[0];
		return false;
	}
	if(off == R->blipsEnd || off == R->turnEnd || off == R->placeEnd){	// the host's turn is over: the same again as the guest
		if(R->carVar && !VrVeh(2)) return false;
		if(!vr.on){	// (linked mid-race: the guest goes on from the host's checkpoint, its blips come with its first one)
			vr.on = true;
			for(int i = 0; i < 10; i++) vr.other[i] = off != R->blipsEnd && R->vars[i] ? CoopScriptVar(R->vars[i]) : 0;
			vr.other[7] = vr.other[8] = -1;
		}
		VrSwap();
		s->m_nIp = SIZE_MAIN_SCRIPT + (off == R->blipsEnd ? R->blips : off == R->turnEnd ? R->turn : R->place);
		*r = 0;
		return true;
	}
	if(!in) return false;
	if(off == R->place){	// the place is counted here; the guest's text is its own line, a place the script has no text for is said here
		static const char *const names[] = { "FIRST", "SECOND", "THIRD", "FOURTH", "CO_5TH" };
		int place = VrPlace(vr.turn);
		CoopScriptVar(R->placeVar) = vr.turn == 2 ? 99 : place;
		if(vr.turn == 2) VrGuestLine(TheText.Get(names[place]));
		else if(place > (R->cars[1] ? 3 : 1)){
			CCoop::textFor = 1;
			CMessages::AddMessageJumpQ(TheText.Get(names[place]), 100, 1);
		}
	}
	host.drawOwner = CCoop::textFor = vr.turn;
	// the guest's checks: the guest's stand-in as the player
	bool swapped = vr.turn == 2 && !R->carVar && inTurn && CCoop::SensorSwap(true);
	*r = s->ProcessOneCommandInner();
	if(swapped) CCoop::SensorSwap(false);
	if(off == R->locate){
		if(vr.turn == 2 && !R->carVar && !swapped) s->m_bCondResult = false;
		if(s->m_bCondResult)
			printf("[COOP] race: the %s reached its checkpoint %d\n", vr.turn == 2 ? "guest" : "host", CoopScriptVar(R->vars[0]) + 1);
	}
	host.drawOwner = 0;
	return true;
}

bool
GameOddJobCommand(CRunningScript *s, const CommandStart &at, int32 cmd, int8 *r)
{
	if(!host.sensor) return false;
	// the race picker's prompt: the screen of the player who walked in
	if(cmd == COMMAND_PRINT_HELP_FOREVER) CCoop::textFor = host.oddJobByGuest ? 2 : 1;
	if(vr.r && VcRaceCommand(s, at, cmd, r)) return true;
	if(vrStory) return false;
	const char *n = s->m_abScriptName;
	if(strcasecmp(n, "ICECRE1") == 0 && IceCreamCommand(s, at, cmd, r)) return true;
	if(strcasecmp(n, "PIZZA") == 0 && PizzaCommand(s, at, cmd, r)) return true;
	if(strcasecmp(n, "OVALRNG") == 0 && OvalCommand(s, at, cmd, r)) return true;
	switch(cmd){
	case COMMAND_LOCATE_CAR_2D: case COMMAND_LOCATE_CAR_3D: case COMMAND_LOCATE_STOPPED_CAR_2D: case COMMAND_LOCATE_STOPPED_CAR_3D:
	case COMMAND_IS_CAR_IN_AREA_2D: case COMMAND_IS_CAR_IN_AREA_3D: case COMMAND_IS_CAR_STOPPED_IN_AREA_2D:
	case COMMAND_IS_CAR_STOPPED_IN_AREA_3D:
		*r = OddJobCarCheck(s, at);
		return true;
	// the job's car is the host's when it drives one (the stunt scripts' alternation would store the guest's every other call)
	case COMMAND_STORE_CAR_PLAYER_IS_IN_NO_SAVE:
		if(!FindPlayerVehicle()) return false;
		*r = s->ProcessOneCommandInner();
		return true;
	}
	return false;
}

// the shops (RunShopCommand): the Ammu-Nations and hardware stores, $3 the player's ped. The mall's two (AMMU2, HARD2) run only while $1003
// is 1, which the mall door's script (SHIT) sets for the host walking in: a guest in the mall counts too (no keeper, no marker for it before)
static const char *const shopNames[] = { "ammu1", "ammu2", "ammu3", "hard1", "hard2", "hard3" };
static int
ShopIndex(CRunningScript *s)
{
	if(!GameScriptKnown()) return -1;
	for(int i = 0; i < (int)ARRAY_SIZE(shopNames); i++) if(strcmp(s->m_abScriptName, shopNames[i]) == 0) return i;
	return -1;
}

bool
GameShopScript(CRunningScript *s, int16 *charVar)
{
	*charVar = 3;
	return ShopIndex(s) >= 0;
}

// The six shops keep their state in the same globals ($842 keeper and stock made, $853 the keeper, $889-893 the guns on the wall, the menu's
// picks...): solo only the shop where the player is runs. Linked, the host's shop and the guest's run at once and each would delete and remake
// the other's keeper and guns, over and over. Each shop runs on its own copy of them, all taken from the globals when the first of them
// runs after a game start (one at a time: a shop that ran later would take a copy the earlier one had already changed); the globals hold
// the copy of the shop that ran last. A shop's first copy keeps the "made" flag, keeper and wall guns only when the keeper the globals
// name stands at this shop: a shop first run when the guest walks in would otherwise take another shop's keeper, and its setup's
// DELETE_CHAR would delete it.
#define SHOP_VAR_FIRST 842
#define SHOP_VAR_LAST 907
static struct { bool have; int32 v[SHOP_VAR_LAST - SHOP_VAR_FIRST + 1]; } shopVars[ARRAY_SIZE(shopNames)];
// what the story has put on sale: the missions set each beside their own passed flag, the shops only read it
static const struct { int16 stock, passed; } shopStock[] = {
	{ 867, 226 }, { 904, 227 }, { 905, 229 }, { 902, 230 }, { 903, 231 }, { 868, 235 }, { 874, 235 }, { 847, 236 }, { 855, 239 }, { 906, 239 },
	{ 907, 239 }, { 856, 266 }, { 848, 267 },
};
// not the shops' own: the stock above, $859 the clock the robberies read too, $864/$865 and $896-898 a robbery's sound and money spot
static bool
ShopVarShared(int n)
{
	for(auto &st : shopStock) if(st.stock == n) return true;
	return n == 859 || n == 864 || n == 865 || (n >= 896 && n <= 898);
}

bool
GameShopEntry(CRunningScript *s, int32 cmd)
{
	return cmd == COMMAND_LOCATE_STOPPED_PLAYER_ON_FOOT_3D || cmd == COMMAND_LOCATE_STOPPED_PLAYER_ON_FOOT_2D;
}
bool GameShopVisitOn(CRunningScript *s){ return CCoop::guestOnlyHold; }

void
GameShopReset(void)
{
	for(auto &sv : shopVars) sv.have = false;
}

void
GameShopCommand(CRunningScript *s, bool begin)
{
	// $1003 from one command's begin to its end (scratch)
	static int32 mallWas = -1;
	int32 *mall = CTheScripts::GetPointerToScriptVariable(1003*4);
	int i = ShopIndex(s);
	if(i < 0) return;
	if(!begin){
		if(mallWas >= 0) *mall = mallWas;
		mallWas = -1;
		// always on: a shop made or cleared (its keeper and wall guns), and whether it made the keeper (not within 30 s of its last
		// cleanup: $857, $860)
		{
			int m = i < 3 ? 842 : 843, k = i < 3 ? 853 : 854;
			int32 madeNow = *CTheScripts::GetPointerToScriptVariable(m*4), madeWas = shopVars[i].v[m - SHOP_VAR_FIRST];
			if(isHost && coopState == COOP_LINKED && madeNow != madeWas)
				printf("[COOP] shop %s: %s (keeper %s, $857 %d, $860 %d, clock %d)\n", shopNames[i], madeNow ? "made" : "cleared",
					CPools::GetPedPool()->GetAt(*CTheScripts::GetPointerToScriptVariable(k*4)) ? "alive" : "none",
					*CTheScripts::GetPointerToScriptVariable(857*4), *CTheScripts::GetPointerToScriptVariable(860*4),
					*CTheScripts::GetPointerToScriptVariable(859*4));
		}
		for(int n = SHOP_VAR_FIRST; n <= SHOP_VAR_LAST; n++)
			if(!ShopVarShared(n)) shopVars[i].v[n - SHOP_VAR_FIRST] = *CTheScripts::GetPointerToScriptVariable(n*4);
		return;
	}
	// the first shop to run after a game start: every shop's copy from the same globals, then each keeps only what is its own
	if(!shopVars[i].have){
		// a save of an earlier version: its shops' copies had put the stock back to none
		for(auto &st : shopStock){
			int32 *stock = CTheScripts::GetPointerToScriptVariable(st.stock*4);
			if(*stock || !*CTheScripts::GetPointerToScriptVariable(st.passed*4)) continue;
			*stock = 1;
			// always on
			printf("[COOP] shops: $%d on sale, its mission ($%d) is passed\n", st.stock, st.passed);
		}
		static const CVector markers[] = { CVector(-63.4f, -1481.8f, 9.4f), CVector(364.9f, 1055.7f, 18.2f), CVector(-677.0f, 1205.6f, 10.0f),
			CVector(202.7f, -474.1f, 10.1f), CVector(364.9f, 1078.0f, 18.0f), CVector(-967.5f, -693.2f, 10.3f) };
		for(int j = 0; j < (int)ARRAY_SIZE(shopVars); j++){
			int32 *v = shopVars[j].v;
			for(int n = SHOP_VAR_FIRST; n <= SHOP_VAR_LAST; n++) v[n - SHOP_VAR_FIRST] = *CTheScripts::GetPointerToScriptVariable(n*4);
			// Ammu-Nations: $842 and keeper $853; hardware stores: $843 and $854
			int32 &made = v[(j < 3 ? 842 : 843) - SHOP_VAR_FIRST], &keeperVar = v[(j < 3 ? 853 : 854) - SHOP_VAR_FIRST];
			CPed *keeper = CPools::GetPedPool()->GetAt(keeperVar);
			// not this shop's: start unmade, naming no keeper or wall gun
			if(!keeper || (keeper->GetPosition() - markers[j]).Magnitude() > COOP_KEEPER_M){
				// always on
				if(made || keeper)
					printf("[COOP] shop %s: its first copy starts unmade (the globals' keeper is another shop's)\n", shopNames[j]);
				made = 0;
				keeperVar = -1;	// a nil handle: the setup's DELETE_CHAR deleted the other shop's keeper
				for(int n = (j < 3 ? 889 : 875); n <= (j < 3 ? 895 : 879); n++) v[n - SHOP_VAR_FIRST] = -1;
			}
			shopVars[j].have = true;
		}
	}
	for(int n = SHOP_VAR_FIRST; n <= SHOP_VAR_LAST; n++)
		if(!ShopVarShared(n)) *CTheScripts::GetPointerToScriptVariable(n*4) = shopVars[i].v[n - SHOP_VAR_FIRST];
	// ammu2, hard2
	if(*mall != 1 && remote.area == AREA_MALL && (i == 1 || i == 4)){
		mallWas = *mall;
		*mall = 1;
	}
}
bool
GameSideCommand(CRunningScript *s, const CommandStart &at, int32 cmd, int8 *r)
{
	// the paramedic's patients are shared (RunParamedicCommand)
	if(host.sideNum != 11 || strcmp(s->m_abScriptName, "ambulan") != 0) return false;
	*r = RunParamedicCommand(s, at, cmd);
	return true;
}

// the extra taxi destinations, 20 for each of the TAXI script's two lists (TaxiDestination in coop_standin.cpp): the script draws 1-15
// into $372 and takes the mainland list (MFARE1-2, WFARE3-15) while the player is in DTOWN, A_PORT, JUNKY, DOCKS, HAVANA or HAITI, else the
// beach list (FARE1-15); the drop-off is a point $6725-$6727 the taxi stops within 4 m of (LOCATE_STOPPED_PLAYER_IN_CAR_3D 4 4 4), the
// kerb lane beside each place, its z 1 m over the ground. Boxes here are that point +-4 m. No car gets into Leaf Links (the way in is the
// metal detector), so its three are on the roads round it
static const TaxiDest taxiDests[COOP_TAXI_REGIONS][COOP_TAXI_EXTRAS] = {
	{	// the mainland
		{ -937.3f, -284.9f, 9.5f, 14.5f, 4.0f, 4.0f, "El Banco Corrupto Grande", "in Little Havana" },
		{ -833.1f, -565.6f, 10.6f, 15.6f, 4.0f, 4.0f, "Cherry Popper Ice Cream", "in Little Havana" },
		{ -1009.3f, -416.6f, 9.7f, 14.7f, 4.0f, 4.0f, "Cafe Robina", "in Little Havana" },
		{ -1092.1f, -293.6f, 10.1f, 15.1f, 4.0f, 4.0f, "The Print Works", "in Little Havana" },
		{ -812.2f, -771.2f, 10.6f, 15.6f, 4.0f, 4.0f, "The Hotel", "in Little Havana" },
		{ -1009.6f, 304.0f, 10.1f, 15.1f, 4.0f, 4.0f, "Phil's Place", "in Little Haiti" },
		{ -1235.3f, 7.1f, 10.4f, 15.4f, 4.0f, 4.0f, "The Car Crusher", "at the Junk Yard" },
		{ -885.8f, 202.2f, 8.2f, 13.2f, 4.0f, 4.0f, "The Shopping Center", "in Little Haiti" },
		{ -866.4f, 1306.5f, 10.2f, 15.2f, 4.0f, 4.0f, "The Hyman Condo", "in Downtown" },
		{ -678.9f, 1389.4f, 10.9f, 15.9f, 4.0f, 4.0f, "The Bowling Alley", "in Downtown" },
		{ -985.2f, -1409.9f, 10.6f, 15.6f, 4.0f, 4.0f, "The Fuel Depot", "in Viceport" },
		{ -687.3f, 1082.1f, 10.2f, 15.2f, 4.0f, 4.0f, "The Hotel", "in Downtown" },
		{ -1604.8f, -1003.0f, 13.8f, 18.8f, 4.0f, 4.0f, "The Control Tower", "at Escobar International" },
		{ -1806.9f, -783.1f, 6.7f, 11.7f, 4.0f, 4.0f, "The Fire Station", "at Escobar International" },
		{ -1193.4f, -1075.9f, 13.7f, 18.7f, 4.0f, 4.0f, "The Flight School", "at Escobar International" },
		{ -1197.8f, -977.5f, 13.7f, 18.7f, 4.0f, 4.0f, "The Car Park", "at Escobar International" },
		{ -1390.6f, -1315.2f, 13.8f, 18.8f, 4.0f, 4.0f, "The Cargo Hangars", "at Escobar International" },
		{ -1697.4f, -313.4f, 13.7f, 18.7f, 4.0f, 4.0f, "Fort Baxter Air Base", "at Escobar International" },
		{ -696.9f, -1480.8f, 10.2f, 15.2f, 4.0f, 4.0f, "The Boatyard", "in Viceport" },
		{ -920.4f, -1249.8f, 10.6f, 15.6f, 4.0f, 4.0f, "Pay 'n' Spray", "in Viceport" },
	},
	{	// the beach
		{ -175.2f, -1113.0f, 9.3f, 14.3f, 4.0f, 4.0f, "The Ocean Beach Hotel", "in Ocean Beach" },
		{ 76.2f, -1066.9f, 9.3f, 14.3f, 4.0f, 4.0f, "The Car Wash", "in Ocean Beach" },
		{ 149.5f, -1370.9f, 9.2f, 14.2f, 4.0f, 4.0f, "Rosenberg's Office", "in Ocean Beach" },
		{ 204.8f, -1234.9f, 9.6f, 14.6f, 4.0f, 4.0f, "The News Cafe", "in Ocean Beach" },
		{ -25.5f, -1269.4f, 9.3f, 14.3f, 4.0f, 4.0f, "Pay 'n' Spray", "in Ocean Beach" },
		{ 43.6f, -899.2f, 9.4f, 14.4f, 4.0f, 4.0f, "The Washington Mall", "in Washington Beach" },
		{ 223.8f, -739.5f, 9.2f, 14.2f, 4.0f, 4.0f, "The Basketball Courts", "in Washington Beach" },
		{ 172.9f, -586.9f, 13.2f, 18.2f, 4.0f, 4.0f, "The Hotel", "in Washington Beach" },
		{ 321.8f, -329.8f, 10.8f, 15.8f, 4.0f, 4.0f, "The Depot", "in Vice Point" },
		{ 325.3f, 417.2f, 10.1f, 15.1f, 4.0f, 4.0f, "Pay 'n' Spray", "in Vice Point" },
		{ 159.0f, 245.0f, 18.1f, 23.1f, 4.0f, 4.0f, "The Tennis Courts", "at Leaf Links" },
		{ 217.5f, 1235.1f, 16.2f, 21.2f, 4.0f, 4.0f, "The Beach Hotel", "in Vice Point" },
		{ 516.0f, 1267.6f, 15.7f, 20.7f, 4.0f, 4.0f, "The North Hotel", "in Vice Point" },
		{ 55.8f, 198.6f, 18.1f, 23.1f, 4.0f, 4.0f, "The Country Club", "at Leaf Links" },
		{ 264.6f, 350.0f, 10.1f, 15.1f, 4.0f, 4.0f, "The Golf Course", "at Leaf Links" },
		{ 11.4f, 912.5f, 9.7f, 14.7f, 4.0f, 4.0f, "The Film Studios", "on Prawn Island" },
		{ 28.6f, 1100.3f, 15.0f, 20.0f, 4.0f, 4.0f, "The Mansion", "on Prawn Island" },
		{ -388.9f, -484.0f, 10.0f, 15.0f, 4.0f, 4.0f, "The Estate Gates", "on Starfish Island" },
		{ -560.0f, -483.4f, 10.0f, 15.0f, 4.0f, 4.0f, "The Villas", "on Starfish Island" },
		{ -177.4f, -468.0f, 10.1f, 15.1f, 4.0f, 4.0f, "The East Gate", "on Starfish Island" },
	},
};
static const float taxiVanillaCentre[COOP_TAXI_REGIONS][15][3] = {	// the vanilla points, to keep two jobs off the same one
	{ { -679.1f, 1193.5f, 9.4f }, { -1457.7f, -825.1f, 13.1f }, { -1009.0f, -880.9f, 11.9f }, { -1018.4f, 195.9f, 10.1f },
		{ -971.2f, -677.2f, 10.4f },
	{ -600.6f, 667.3f, 9.9f },
	{ -865.6f, -677.0f, 10.0f },
	{ -661.7f, 755.7f, 9.8f },
	{ -800.4f, 1167.8f, 9.6f },
	{ -871.9f, -467.2f, 9.8f },
	{ -1024.6f, 1332.8f, 7.4f },
	{ -1064.6f, 84.0f, 10.2f },
	{ -878.6f, 795.7f, 10.0f },
	{ -745.0f, -1264.0f, 10.1f },
	{ -850.6f, -92.4f, 10.1f } },
	{ { 100.7f, -1476.8f, 9.4f }, { 505.8f, -93.9f, 9.4f }, { -244.7f, -1301.8f, 6.9f }, { -53.5f, -1481.7f, 8.1f },
		{ 201.6f, -491.7f, 10.3f },
	{ 483.3f, 1124.3f, 15.4f },
	{ 394.8f, 203.8f, 9.9f },
	{ 482.3f, -1218.7f, 9.7f },
	{ 600.0f, -618.2f, 11.2f },
	{ 736.2f, 493.1f, 10.9f },
	{ -99.7f, -975.7f, 9.4f },
	{ 431.1f, 705.3f, 10.4f },
	{ 403.9f, -467.5f, 9.1f },
	{ 520.7f, 507.5f, 10.1f },
	{ 433.0f, 68.1f, 10.0f } },
};
void
GameSwapStoredCar(int32 &handle, bool &wasTraffic)
{
	int32 &index = *(int32*)ADDR_CTheScripts_StoreVehicleIndex;
	bool &random = *(bool*)ADDR_CTheScripts_StoreVehicleWasRandom;
	int32 h = index;
	bool was = random;
	index = handle;
	random = wasTraffic;
	handle = h;
	wasTraffic = was;
}
const TaxiDest &GameTaxiDest(int region, int k){ return taxiDests[region][k]; }
bool
GameTaxiDestOpen(int region, int k)	// Starfish Island's gates: the east one opens with $1157 (after COL_3), the west one with $236 (COK_2 passed)
{
	if(region != 1 || (k != 17 && k != 18)) return true;	// The Estate Gates, The Villas; The East Gate is outside its gate
	return *(int32*)CTheScripts::GetPointerToScriptVariable(1157*4) || *(int32*)CTheScripts::GetPointerToScriptVariable(236*4);
}
int
GameTaxiRegion(int lo, int hi)	// the script's own zone test, on its player ($2 = player 0: the job's owner while a side mission runs)
{
	if(lo != 1 || hi != 16 || !GameScriptKnown()) return -1;
	static const char *mainland[] = { "DTOWN", "A_PORT", "JUNKY", "DOCKS", "HAVANA", "HAITI" };
	CVector pos = CWorld::Players[0].GetPos();
	for(int i = 0; i < (int)ARRAY_SIZE(mainland); i++){
		int z = CTheZones::FindZoneByLabelAndReturnIndex((char*)mainland[i], ZONE_DEFAULT);
		if(z != -1 && CTheZones::PointLiesWithinZone(&pos, CTheZones::GetNavigationZone(z))) return 0;
	}
	return 1;
}
const float *GameTaxiVanilla(int region, int lo, int r){ return taxiVanillaCentre[region][r]; }
void
GameTaxiSetArea(const TaxiDest &d)	// the point $6725-$6727
{
	float v[3] = { d.x, d.y, d.zlo + 1.0f };
	for(int k = 0; k < 3; k++) memcpy(CTheScripts::GetPointerToScriptVariable((6725 + k)*4), &v[k], 4);
}
void
CCoop::TaxiDropArea(float *box)	// the drop-off point the taxi job set, as a box +-4 m
{
	float v[3];
	for(int k = 0; k < 3; k++) memcpy(&v[k], CTheScripts::GetPointerToScriptVariable((6725 + k)*4), 4);
	box[0] = v[0] - 4.0f;
	box[1] = v[1] - 4.0f;
	box[2] = v[2] - 4.0f;
	box[3] = v[0] + 4.0f;
	box[4] = v[1] + 4.0f;
	box[5] = v[2] + 4.0f;
}

// none in Vice City
bool
GameOnePlayerCommand(CRunningScript *s, const CommandStart &at, int32 cmd, int8 *r)
{
	// another main.scm: its side jobs run with the host as the player only, so the guest's car starts none (a job the guest started would
	// find the host in no such car and fail at once, again and again)
	if((cmd != OP_IS_PLAYER_IN_MODEL && cmd != OP_IS_PLAYER_IN_TAXI) || GameScriptKnown()) return false;
	*r = s->ProcessOneCommandInner();
	return true;
}
