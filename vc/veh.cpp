// veh.cpp -- Vice City 1.0: vehicles, garages and the law beside co-op (the CCoop calls in garages, cops, road blocks,
// cars), as III's iii/veh.cpp. Each block is one patch feature; addresses read from the exe (tools/asi-exe.py vc).
#include "engine.h"
#include "coop.h"
#include "coop_multi.h"
#include "../core/src/patch.h"
#include "coop_game.h"	// GameAdrenalineTimeScale
int CoreDescribePointer(unsigned long addr, char *out);	// core/src/core.cpp

// --- garages: none runs on the guest but the camera decision (Pay 'n' Spray); the host runs each one for the nearer player
// (CCoop::GarageBegin around the CGarage::Update call of CGarages::Update's loop), its messages then go to the guest, a respray
// tells the guest to fix its own copy of its car, a hideout does not store the guest's car (it counts as a mission car while the
// hideout stores and removes what stands inside)
static CGarage *const aGarages = (CGarage *)0x812668;	// CGarages::aGarages, 0xA8 each
typedef void (__thiscall *GarFn)(void *);
static GarFn garUpdate, fixCar, fixBike;
static CGarage *camGarage;	// the garage whose camera the guest last took (logged once a visit)
static void __fastcall GarageUpd(CGarage *g, void *)
{
	// the exe's garage camera decision is inside CGarage::Update's open case (0x430a8a..0x430b7b, switch on the state), which the
	// guest skips: its CGarages::Update prologue still clears TheCamera.pToGarageWeAreIn and bCamShouldBeOutisde every frame, so the
	// camera never came. The exe's own tests on the guest's player and car decide: the player entirely inside by 0.25 (0x6876fc,
	// IsEntityEntirelyInside3D) or the car within 0.5 of the bounds (0x687690); garage+0x1a clear guards the decision as the exe reads
	// it, and while the car is not far outside (IsEntityEntirelyOutside by 300.0, 0x687688) the exe also avoids first person
	if(CCoop::IsGuest()){
		CPed *me = FindPlayerPed();
		if(me && g->m_eGarageType == GARAGE_RESPRAY && *((uint8 *)g + 0x1a) == 0){
			CVehicle *car = FindPlayerVehicle();
			CVector *carPos = car ? (CVector *)((char *)car + 0x34) : nil;	// CEntity::GetPosition, in the matrix
			bool inside = carPos && carPos->x >= g->m_fInfX - 0.5f && carPos->x <= g->m_fSupX + 0.5f
				&& carPos->y >= g->m_fInfY - 0.5f && carPos->y <= g->m_fSupY + 0.5f;
			if(inside || g->IsEntityEntirelyInside3D(me, 0.25f)){
				TheCamera.pToGarageWeAreIn = g;
				CGarages::bCamShouldBeOutisde = true;
				if(car && !g->IsEntityEntirelyOutside(car, 300.0f))
					TheCamera.pToGarageWeAreInForHackAvoidFirstPerson = g;
				if(camGarage != g){
					camGarage = g;
					printf("[COOP] garage %d takes the camera\n", (int)(g - aGarages));
				}
			}
		}
		return;
	}
	float *f = (float *)((char *)g + 0x44);	// m_fInfX, m_fSupX, m_fInfY, m_fSupY
	bool forGuest = CCoop::GarageBegin(g - aGarages, (f[0] + f[1]) / 2.0f, (f[2] + f[3]) / 2.0f);
	// CGarages::TriggerMessage is in line in CGarage::Update (8 copies): a message it set for the guest is seen in the globals
	// (MessageIDString 0x944090, MessageStartTime 0x9787E8, MessageEndTime 0x9B5F18, MessageNumberInString/2 0x974BDC/0x975358)
	char id[8];
	uint32 st = 0, en = 0;
	int32 n1 = 0, n2 = 0;
	// 0x944090 data, used by CGarages::TriggerMessage; 0x9787E8 data, used by CGarages::TriggerMessage; 0x9B5F18 data, used by
	// CGarages::TriggerMessage; 0x974BDC data, used by CGarages::TriggerMessage; 0x975358 data, used by CGarages::TriggerMessage
	if(forGuest){
		memcpy(id, (void *)0x944090, 8);
		st = *(uint32 *)0x9787E8;
		en = *(uint32 *)0x9B5F18;
		n1 = *(int32 *)0x974BDC;
		n2 = *(int32 *)0x975358;
	}
	// m_eGarageType, m_eGarageState, m_pTarget
	uint8 type = *(uint8 *)g, was = *((uint8 *)g + 1);
	CVehicle *target = *(CVehicle **)((char *)g + 0x7C);
	garUpdate(g);
	// an import garage closed on its car (always on)
	if(((type >= 7 && type <= 10) || type == 22) && was == 2 && *((uint8 *)g + 1) == 0 && target)
		printf("[COOP] import garage type %d took model %d\n", type, target->GetModelIndex());
	if(forGuest){
		// 0x9787E8 data, used by CGarages::TriggerMessage; 0x9B5F18 data, used by CGarages::TriggerMessage
		uint32 st2 = *(uint32 *)0x9787E8, en2 = *(uint32 *)0x9B5F18;
		// 0x944090 data, used by CGarages::TriggerMessage; 0x974BDC data, used by CGarages::TriggerMessage; 0x975358 data, used by
		// CGarages::TriggerMessage
		if((st2 != st || en2 != en || memcmp(id, (void *)0x944090, 8))
			&& CCoop::GarageMessage((const char *)0x944090, *(int16 *)0x974BDC, (uint16)(en2 - st2), *(int16 *)0x975358)){
			// the host does not show it
			memcpy((void *)0x944090, id, 8);
			*(uint32 *)0x9787E8 = st;
			*(uint32 *)0x9B5F18 = en;
			*(int32 *)0x974BDC = n1;
			*(int32 *)0x975358 = n2;
		}
		CCoop::GarageEnd();
	}
}
extern int cutOnlyFor;	// coop_script.cpp
static void
GuestCarFixed(CVehicle *v)
{
	if(!CCoop::IsGuestCar(v)) return;
	cutOnlyFor = CoopMultiCur() + 1;
	CCoop::CutEvent(CUT_CAR_FIXED);
	cutOnlyFor = 0;
}
static void __fastcall
GarageFixCar(CVehicle *v, void *)
{
	fixCar(v);
	GuestCarFixed(v);
}
static void __fastcall
GarageFixBike(CVehicle *v, void *)
{
	fixBike(v);
	GuestCarFixed(v);
}
typedef void (__cdecl *GarMsgFn)(const char *, int16, uint16, int16);
static GarMsgFn garMsg;
static bool bombForGuest;	// CVehicle::ActivateBomb for the guest's car-gun press: its GA_12 line is the guest's (ActivateBomb(forGuest))
static void __cdecl GarageMsg(const char *text, int16 n1, uint16 time, int16 n2)
{
	if(bombForGuest){
		CCoop::TextToGuest(text, time);
		return;
	}
	if(!CCoop::GarageMessage(text, n1, time, n2)) garMsg(text, n1, time, n2);
}
// --- a car bomb armed by the car gun (CAutomobile::ProcessControl). The host's copy of the guest's car is "the player's" under the AI swap:
// the host's own press does not arm its bomb; the guest's press (CarGunPressed, counted in its packet) does, and the guest reads GA_12.
// At 0x593C51 `call CPad::CarGunJustDown` (pad in ecx, car in ebp), then `call CVehicle::ActivateBomb` at 0x593C60
static bool __cdecl CarGunC(CPad *pad, CVehicle *car)
{
	if(CCoop::GuestCarGun(car)){
		bombForGuest = true;
		return true;
	}
	if(CCoop::IsGuestCar(car) || !(pad->*AsiFn<bool (CPad::*)(void)>(FN_CPad_CarGunJustDown))()) return false;	// CPad::CarGunJustDown
	CCoop::CarGunPressed();
	return true;
}
static __declspec(naked) void CarGunStub(void) { __asm {
	push ebp
	push ecx
	call CarGunC
	add esp, 8
	ret } }
static void (__fastcall *activateBomb)(CVehicle *);
static void __fastcall
ActivateBombHook(CVehicle *v)
{
	activateBomb(v);
	bombForGuest = false;
}
// the blast's owner, `call FindPlayerPed` at 0x5B7A08 in CVehicle::ActivateBomb: the guest's timed bomb is its stand-in's
static CPed *__cdecl
BlowUpPed(void)
{
	return bombForGuest && CCoop::GuestStandIn() ? (CPed *)CCoop::GuestStandIn() : (CPed *)FindPlayerPed();
}
// --- the remote-bomb shop (garage type 4) with the guest as its customer: the detonator goes to the guest's own game. The exe gives it
// to FindPlayerPed() (the stand-in here) from 0x431C3A on; the guest's skips to 0x431C82, the price
static bool __cdecl
DetonatorForGuest(void)
{
	if(!CCoop::GuestStandIn() || FindPlayerPed() != (CPed *)CCoop::GuestStandIn()) return false;
	CCoop::CutEvent(CUT_GIVE_WEAPON, WEAPONTYPE_DETONATOR, 1);
	printf("[COOP] bomb shop: remote bomb fitted in the guest's car, detonator sent to the guest\n");
	return true;
}
static __declspec(naked) void DetonatorStub(void)
{
	__asm {
		call DetonatorForGuest
		test al, al
		jnz guest
		mov eax, FN_FindPlayerPed
		jmp eax
	guest:
		add esp, 4
		push SITE_DetonatorPrice
		ret
	}
}
// --- the guest's crimes on its own police scanner (CCoop::GuestCrimeReport in CWanted::ReportCrimeNow): the exe's call of
// DMAudio.ReportCrime(type, coors) at 0x4D1973, the CWanted in ebx
static void __cdecl
ReportCrime(CWanted *w, int type, CVector *pos, void *dm)
{
	if(!CCoop::GuestCrimeReport(w, type, *pos)) ((void (__thiscall *)(void *, int, CVector *))FN_cDMAudio_ReportCrime)(dm, type, pos);
}
static __declspec(naked) void ReportCrimeStub(void)
{
	__asm {
		push ecx
		push dword ptr [esp+12]
		push dword ptr [esp+12]
		push ebx
		call ReportCrime
		add esp, 16
		ret 8
	}
}
typedef void (__thiscall *StoreFn)(CGarage *, void *, int32);
static StoreFn garStore;
static void __fastcall GarageStore(CGarage *g, void *, void *cars, int32 max)
{
	CVehicle *gc = nil;
	uint8 was = 0;
	for(int i = CPools::GetVehiclePool()->GetSize(); i--;){
		CVehicle *v = CPools::GetVehiclePool()->GetSlot(i);
		if(v && CCoop::IsGuestCar(v)){
			gc = v;
			break;
		}
	}
	if(gc && gc->VehicleCreatedBy != MISSION_VEHICLE){
		was = gc->VehicleCreatedBy;
		gc->VehicleCreatedBy = MISSION_VEHICLE;
		printf("[COOP] hideout garage keeps the guest's car %d (not stored)\n", CPools::GetVehicleRef(gc));
	} else gc = nil;
	garStore(g, cars, max);
	if(gc) gc->VehicleCreatedBy = was;
	// CStoredCar: 0x28 each, the model first
	int n = 0;
	for(int i = 0; i < 4; i++) if(*(int32 *)((char *)cars + 0x28 * i)) n++;
	if(n) printf("[COOP] hideout garage (type %d) stored %d cars\n", *(uint8 *)g, n);	// co-op's line (always on)
}
typedef bool (__thiscall *RestoreFn)(CGarage *, void *);
static RestoreFn garRestore;
static CGarage *restoring;
static bool __fastcall
GarageRestore(CGarage *g, void *, void *cars)
{
	restoring = g;
	bool r = garRestore(g, cars);
	restoring = nil;
	return r;
}
typedef void (__cdecl *AddFn)(CEntity *);
static AddFn worldAdd;
static void __cdecl GarageCarBack(CEntity *e)
{
	worldAdd(e);
	if(restoring)
		printf("[COOP] hideout garage (type %d) put back car %d (model %d)\n",
			*(uint8 *)restoring, CPools::GetVehicleRef((CVehicle *)e), e->GetModelIndex());
}

// --- road blocks (CRoadBlocks). The second pass for the guest keeps its own in-or-out table (the exe's at 0x983A0C, 300 flags); a
// road block cop's target is never the hidden stand-in (the inlined FindPlayerPed at 0x443F61); a road block car made is logged.
// The exe's GenerateRoadBlocks is 0x444280 (CGame::Process calls it at 0x4A4656; 0x443E10, called by CCarCtrl::RemoveDistantCars, makes a road block
// car's cops; 0x44424C is its cops' Add)
static bool guestInOrOut[MULTI_MAX][300];
typedef void (__cdecl *VoidFn)(void);
static VoidFn roadOrig;
static void __cdecl RoadHook(void)
{
	// data, used at 0x444150
	CVector p;
	bool *io = (bool *)0x983A0C, mine[300];
	if(!CCoop::PassPos(&p)){
		roadOrig();
		return;
	}
	memcpy(mine, io, sizeof(mine));
	memcpy(io, guestInOrOut[CoopMultiCur()], sizeof(mine));
	roadOrig();
	memcpy(guestInOrOut[CoopMultiCur()], io, sizeof(mine));
	memcpy(io, mine, sizeof(mine));
}
static CPed *__cdecl RoadTarget(void) { return CCoop::AttackTarget(FindPlayerPed()); }
typedef void (__cdecl *AddFn)(CEntity *);
static AddFn roadAdd;
static void __cdecl RoadCarAdd(CEntity *e)
{
	roadAdd(e);
	char d[160] = "";
	if(CoreDescribePointer((unsigned long)e, d) && !strncmp(d, " = vehicle", 10)) CCoop::LawCarMade("road block car", (CVehicle *)e);
}
// a road block is manned for the player it stands near (CCarCtrl::RemoveDistantCars): the AI's player is swapped in while the exe
// reads the player's centre (call at 0x4266B0, car in ebx) and while it mans the car (GenerateRoadBlockCopsForCar, call at 0x426704)
typedef CVector *(__cdecl *CentreFn)(int);
static CentreFn centreOrig;
static void *centreRet;
static CVector *__cdecl
CentreC(CVehicle *v, int idx)
{
	CCoop::AiBegin(v);
	CVector *r = centreOrig(idx);
	CCoop::AiEnd();
	return r;
}
static __declspec(naked) void CentreStub(void) { __asm {
	pop eax
	mov dword ptr [centreRet], eax
	push ebx
	call CentreC
	add esp, 4
	jmp dword ptr [centreRet] } }
typedef void (__cdecl *ManFn)(CVehicle *, int);
static ManFn manCops;
// logged while the guest is the player (as co-op)
static void __cdecl
ManCops(CVehicle *v, int type)
{
	CCoop::AiBegin(v);
	manCops(v, type);
	CCoop::LawCarMade("road block manned, car", v);
	CCoop::AiEnd();
}
// a police car among the random cars (CCarCtrl::GenerateOneRandomCar, LastTimeLawEnforcerCreated set at 0x428ED2, car in ebp)
static void __cdecl PoliceCarC(CVehicle *v) { CCoop::LawCarMade("police car", v); }
static __declspec(naked) void PoliceCarStub(void) { __asm {
	mov eax, dword ptr ds:[0x974B2C]	// CTimer::m_snTimeInMilliseconds
	mov dword ptr ds:[0x9B6A88], eax	// CCarCtrl::LastTimeLawEnforcerCreated
	pushad
	push ebp
	call PoliceCarC
	add esp, 4
	popad
	ret } }

// --- the law and the guest: a cop leaving the world leaves the stand-in's pursuit list too (~CCopPed, before ClearPursuit: call at
// 0x4EDA3A); an arrest of the guest's avatar is the stand-in's (SetArrestPlayer 0x4EB5F0 is told the stand-in; ArrestPlayer reads its seek
// target at 0x4EB483, `mov esi,[ebx+0x3A4]`, cop in ebx)
typedef void (__thiscall *CopFn)(CCopPed *);
static CopFn clearPursuit;
static void __fastcall
CopGone(CCopPed *c)
{
	CCoop::CopDeleted(c);
	clearPursuit(c);
}
typedef void (__thiscall *ArrestFn)(CCopPed *, CPed *);
static ArrestFn arrestOrig;
static void __fastcall SetArrestHook(CCopPed *c, void *, CPed *p) { arrestOrig(c, CCoop::ArrestTarget(p)); }
static CPed *__cdecl ArrestC(CPed *p) { return CCoop::ArrestTarget(p); }
static __declspec(naked) void SeekTargetStub(void) { __asm {
	push ecx
	push edx
	push dword ptr [ebx + 0x3a4]
	call ArrestC
	add esp, 4
	mov esi, eax
	pop edx
	pop ecx
	ret } }

// --- door flags (CPed::SetEnterCar): flags left on a mirrored car by a copy's entry are no reason for a linked player to stand outside.
// SetEnterCar at 0x5181B5 / 0x5181C0: `movzx eax,[ebp+0x1ce|0x1cf]; and eax,esi` (the car's getting in / out flags against the door's), ped in ebx
static bool __cdecl LinkedPlayerC(CPed *p) { return p->IsPlayer() && CCoop::IsLinked(); }
static __declspec(naked) void GettingInStub(void) { __asm {
	push ecx
	push edx
	push ebx
	call LinkedPlayerC
	add esp, 4
	test al, al
	pop edx
	pop ecx
	jnz clear
	movzx eax, byte ptr [ebp + 0x1ce]
	and eax, esi
	ret
	clear: xor eax, eax
	ret } }
static __declspec(naked) void GettingOutStub(void) { __asm {
	push ecx
	push edx
	push ebx
	call LinkedPlayerC
	add esp, 4
	test al, al
	pop edx
	pop ecx
	jnz clear
	movzx eax, byte ptr [ebp + 0x1cf]
	and eax, esi
	ret
	clear: xor eax, eax
	ret } }

// --- the seat search (CPed::SeekCar). A full car whose player passenger is on its way out is waited at; a mirrored car is kept abandoned,
// and an abandoned car's driver is nobody to SeekCar's switch: a linked player at the driver's door jacks a mirror driver instead of sitting on it.
static bool __cdecl SeatFreedC(CVehicle *v) { return CCoop::SeatBeingFreed(v); }
static bool __cdecl JackC(CPed *p, CVehicle *v)
{
	return p->m_vehDoor == CAR_DOOR_LF && v->pDriver && p->IsPlayer() && CCoop::IsLinked() && CCoop::IsMirrorPed(v->pDriver)
		&& !v->pDriver->bDontDragMeOutCar;
}
// SeekCar at 0x4F4BE1: `mov al,[ebp+0x1d0]; mov cl,[ebp+0x1cc]; cmp cl,al` (seats against passengers), car in ebp: equal (ZF) only when nobody is leaving
static __declspec(naked) void SeatFullStub(void) { __asm {
	mov al, [ebp + 0x1d0]
	mov cl, [ebp + 0x1cc]
	cmp cl, al
	jne done
	pushad
	push ebp
	call SeatFreedC
	add esp, 4
	test al, al
	popad
	done: ret } }
// PedSetInCarCB's loop at 0x5003F0 sends each passenger out when someone takes the wheel (`push ebp; push 10h; call CPed::SetObjective`
// at 0x500427, passenger in ecx, car in ebp): the other player's avatar, a player and a host ped's mirror ride on (the
// co-op check in that loop; a mirror leaves when the host's ped does)
static void __cdecl PassengerOutC(CPed *p, CVehicle *v)
{
	if(p->IsPlayer() || CCoop::IsProxy(p) || CCoop::IsMirrorPed(p)) return;
	((void (__thiscall *)(CPed *, int, void *))FN_CPed_SetObjective_eObjective_voidp)(p, 16, v);	// OBJECTIVE_LEAVE_CAR
}
static __declspec(naked) void PassengerOutStub(void) { __asm {
	push ebp
	push ecx
	call PassengerOutC
	add esp, 8
	ret } }
// SeekCar's STATUS_ABANDONED case at 0x4F5285 (`cmp dword [ebp+0x29c],5`, the bike test), ped in ebx, car in ebp: a mirror driver is jacked
// (SetCarJack 0x5188A0) and the switch left (0x4F5489)
static __declspec(naked) void AbandonedStub(void) { __asm {
	pushad
	push ebp
	push ebx
	call JackC
	add esp, 8
	test al, al
	popad
	jnz jack
	cmp dword ptr [ebp + 0x29c], 5
	ret
	jack: add esp, 4
	push ebp
	mov ecx, ebx
	mov eax, FN_CPed_SetCarJack	// CPed::SetCarJack
	call eax
	mov eax, SITE_CPed_SeekCar_plus9B9	// in CPed::SeekCar (0x4F4AD0)+0x9B9
	jmp eax } }

// CPed::GetNearestPassengerDoor (0x515CE0): no door qualifying left a linked player (or a guest's copy of a ped the host already seated) at the
// car for good; the first free seat's door anyway (the exe has it in the function)
typedef bool (__thiscall *NearDoorFn)(CPed *, CVehicle *, CVector &);
static NearDoorFn nearDoor;
static bool __fastcall NearDoorHook(CPed *p, void *, CVehicle *v, CVector &pos)
{
	bool ok = nearDoor(p, v, pos);
	if(!ok && (p == FindPlayerPed() || CCoop::IsMirrorPed(p)) && CCoop::IsLinked()){
		int doors = ((CVehicleModelInfo *)CModelInfo::GetModelInfo(v->GetModelIndex()))->m_numDoors;
		int door = !v->pPassengers[0] ? CAR_DOOR_RF : doors == 4 && !v->pPassengers[1] ? CAR_DOOR_LR
			: doors == 4 && !v->pPassengers[2] ? CAR_DOOR_RR : 0;
		if(door){
			p->m_vehDoor = door;
			pos = CPed::GetPositionToOpenCarDoor(v, door);
			return true;
		}
	}
	return ok;
}

// CPed::PedAnimDoorCloseCB (0x51A0A0): the player takes the driver seat of a mirrored car through the passenger door: the mirrored driver, a copy
// of the host's ped, leaves only when told: told before the seat is given (the exe has it in the callback)
typedef void (__cdecl *DoorFn)(void *, void *);
static DoorFn doorClose;
static void __cdecl DoorCloseHook(void *anim, void *arg)
{
	CPed *ped = (CPed *)arg;
	CVehicle *v = ped->m_pMyVehicle;
	if(v && v->GetStatus() != STATUS_WRECKED && ped->EnteringCar() && !ped->DyingOrDead() && ped->m_vehDoor == CAR_DOOR_RF
		&& ped->m_objective == OBJECTIVE_ENTER_CAR_AS_DRIVER && v->pDriver && ped == FindPlayerPed()) CCoop::JackMirrorDriver(v);
	doorClose(anim, arg);
}

// --- the tank turret (CAutomobile::TankControl 0x5864C0) and the fire truck's cannon (FireTruckControl 0x57AB30), as III's: the exe works the gun of
// FindPlayerVehicle() with pad 0; here the gunner (CCoop::GunnerPad: the local player alone or riding along, or the guest, whose angles, shots
// and spray arrive as state) is "the player" for the call: the car test, the pad lookups, the shot and the culprit are replaced
static CVehicle *gunV;
static CPad *gunPad;
static CVehicle *__cdecl GunCar(void) { return gunV; }
static CPad *__cdecl GunPad(int) { return gunPad; }
static CEntity *__cdecl GunCulprit(void)
{
	CPlayerPed *si = gunPad == CPad::GetPad(1) ? CCoop::GuestStandIn() : nil;
	return si ? (CEntity *)si : (CEntity *)FindPlayerPed();
}
typedef bool (__thiscall *PadFn)(CPad *);
static PadFn tankJustDown, fireSpray;
// CPad::CarGunJustDown at 0x58667D: the guest's shot is a counter; on the guest the copy says "fired" and the host shoots
static int __fastcall TankShot(CPad *pad)
{
	// CPlayerInfo::m_nTimeTankShotGun of PlayerInFocus; CTimer's ms
	// (the exe's own CTimer clock, compared in the exe's form: it starts at 0 each game, not a NowMs time)
	uint32 &last = *(uint32 *)(0x94AE0C + 0x170 * *(uint8 *)ADDR_CWorld_PlayerInFocus), now = *(uint32 *)ADDR_CTimer_m_snTimeInMilliseconds;
	if(CCoop::IsMirror(gunV)){
		if(tankJustDown(pad) && now > last + 800){
			last = now;
			CCoop::GunFired();
		}
		return 0;
	}
	return pad == CPad::GetPad(1) ? CCoop::GuestGunShot(gunV) : tankJustDown(pad);
}
// CPad::GetCarGunFired at 0x57AB51
static int __fastcall
FireSpray(CPad *pad)
{
	return pad == CPad::GetPad(1) ? CCoop::GuestCannonOn(gunV) : fireSpray(pad);
}
typedef void (__fastcall *GunVFn)(CVehicle *);
static GunVFn tankOrig, fireOrig;
void SwapKeptPad(void);	// hooks.cpp
static void RunGun(GunVFn orig, CVehicle *v)
{
	// a gunner riding along: the car is not its to drive, so the car's step blanked pad 0 (AutoControlHook)
	SwapKeptPad();
	gunPad = CCoop::GunnerPad(v);
	bool mine = gunPad == CPad::GetPad(0);
	if(!mine) SwapKeptPad();
	gunV = gunPad ? v : nil;
	if(gunPad){
		CAutomobile *a = (CAutomobile *)v;
		CCoop::GuestGunAngles(v, &a->m_fCarGunLR, &a->m_fCarGunUD);
	}
	orig(v);
	if(mine) SwapKeptPad();
	gunV = nil;
	gunPad = nil;
}
static void __fastcall TankHook(CVehicle *v) { RunGun(tankOrig, v); }
static void __fastcall FireTruckHook(CVehicle *v) { RunGun(fireOrig, v); }

// CWaterCannon::PushPeds (0x57B2F0), called one frame in four for each jet: the exe looks only at peds inside the box round the jet's points,
// so a jet along a street (a box with no width) or over the heads of peds nearer than its end knocked nobody down. Here every ped within
// WATER_REACH of a point of the jet, on the side that runs the ped: a copy shows the fall its own side sends.
static const int WATER_POINTS = 16, WATER_FALL_MS = 2000;
static const float WATER_REACH = 2.24f, WATER_TOP_SPEED = 0.2f;
struct WaterJet	// CWaterCannon
{
	int32 id;
	int16 cur;
	uint32 madeAt;
	CVector pos[WATER_POINTS], speed[WATER_POINTS];
	bool used[WATER_POINTS];
};
static_assert(sizeof(WaterJet) == 0x19C, "WaterJet");

static void
WaterHit(CPed *p, const CVector &water)
{
	int dir = p->GetLocalDirection(CVector2D(-water.x, -water.y));
	p->bIsStanding = false;
	p->ApplyMoveForce(0.0f, 0.0f, 2.0f*CTimer::GetTimeStep());
	CVector &v = p->m_vecMoveSpeed;
	v.x = (v.x + 0.6f*water.x)*0.5f;
	v.y = (v.y + 0.6f*water.y)*0.5f;
	float speed = Sqrt(v.x*v.x + v.y*v.y);
	if(speed > WATER_TOP_SPEED){
		v.x *= WATER_TOP_SPEED/speed;
		v.y *= WATER_TOP_SPEED/speed;
	}
	p->SetFall(WATER_FALL_MS, (AnimationId)(ANIM_STD_HIGHIMPACT_FRONT + dir), 0);
}

static void __fastcall
WaterPush(WaterJet *jet)
{
	CPool<CPed,CPlayerPed> *pool = CPools::GetPedPool();
	for(int k = 0; k < pool->GetSize(); k++){
		CPed *p = pool->GetSlot(k);
		if(!p || p->bInVehicle || CCoop::IsMirrorPed(p) || CCoop::IsProxy(p)) continue;
		for(int i = 0; i < WATER_POINTS; i++){
			if(!jet->used[i] || (jet->pos[i] - p->GetPosition()).MagnitudeSqr() > WATER_REACH*WATER_REACH) continue;
			WaterHit(p, jet->speed[i]);
			break;
		}
	}
}

// CBike::ProcessControl, `m_fLeanLRAngle = m_fLeanLRAngle2` of a moving bike (0x611D3D, every lean branch meets there): a ridden bike placed from
// the other side's state keeps that side's lean (GameSetBikeLean); its own from the placed speeds leaned it hard for the smallest turn.
static void __cdecl
BikeLeanHold(CBike *b)
{
	float *lean = BikeLeanLR(b);
	lean[0] = lean[1];
	if(CCoop::IsMirror(b) && b->pDriver && b->pDriver != FindPlayerPed() && !b->bIsBeingPickedUp) lean[0] = lean[1] = b->m_coopLean;
}
static __declspec(naked) void BikeLeanStub(void) { __asm {
	pushad
	push ebp
	call BikeLeanHold
	add esp, 4
	popad
	ret
} }

// CPed::DriveVehicle (0x522AA0, from CPed::ProcessControl only): past the bike's own lean, a car's lean into turns and look back reversing are
// the player's alone (IsPlayer). co-op lets the avatar through too, as its player leans (avatar_lean): it is a player for the call.
typedef void (__thiscall *DriveFn)(CPed *);
static DriveFn driveVehicle;
static void __fastcall
DriveHook(CPed *p)
{
	if(!CCoop::IsProxy(p)){
		driveVehicle(p);
		return;
	}
	// PEDTYPE_PLAYER1
	uint32 type = p->m_nPedType;
	p->m_nPedType = 0;
	driveVehicle(p);
	p->m_nPedType = type;
}

// --- a car the guest sees stays (CCarCtrl::PossiblyRemoveVehicle 0x426030 reads the nearer player's centre and counts the guest's
// screen as on screen; the exe would remove cars behind the host's camera in front of the guest's).
// The car is kept while the function runs; its player centre call (0x4260CD) and its three on-screen calls (0x426119, 0x426221, 0x4262B5) ask both players.
typedef void (__cdecl *RemoveFn)(CVehicle *);
static RemoveFn removeOrig;
static CVehicle *removeVeh;
CVector GameGuestCoors(void);	// coop_game.cpp
static void __cdecl RemoveHook(CVehicle *v)
{
	bool linked = CCoop::IsHostLinked(), fade = v->bFadeOut;
	int32 ref = CPools::GetVehicleRef(v);
	CVector at = v->GetPosition();
	float dg = linked ? (at - GameGuestCoors()).Magnitude2D() : 999.0f;
	bool hostSees = linked && v->GetIsOnScreen(), guestSees = linked && CCoop::OnGuestScreen(v, true);
	removeVeh = v;
	removeOrig(v);
	removeVeh = nil;
	// always on: a car removed near the guest names why
	if(!linked || dg > 90.0f) return;
	CVehicle *still = CPools::GetVehicle(ref);
	if(!still)
		printf("[COOP] car %d removed %.0f m from the guest, %.0f m from me: on my screen %d, on the guest's %d\n",
			ref, dg, (at - FindPlayerCoors()).Magnitude2D(), hostSees, guestSees);
	else if(!fade && still->bFadeOut)
		printf("[COOP] car %d fades out %.0f m from the guest, %.0f m from me: on my screen %d, on the guest's %d\n",
			ref, dg, (at - FindPlayerCoors()).Magnitude2D(), hostSees, guestSees);
}
typedef bool (__thiscall *OnScrFn)(CEntity *);
static OnScrFn onScreen;
// host: inside either camera (false unlinked)
static bool __fastcall
OnScreenEither(CEntity *e)
{
	return onScreen(e) || CCoop::OnGuestScreen(e, true);
}
// host, linked: nothing is removed out of view near a player. The exe drops a car out of view past 40 m (a ped past 25 m, an abandoned car
// past 22 m, a wreck past 6.5 m): a player turning fast saw the street behind it empty. Linked, these calls answer "in view", so only the
// in-view distance from the nearer player (cars 120 m x GenerationDistMultiplier, peds 51-65 m) removes; the street's caps (hooks.cpp)
// count what is kept out of view only up to twice the game's
static bool __fastcall
KeptNearPlayer(CEntity *e)
{
	return CCoop::IsHostLinked() || onScreen(e);
}
static CentreFn removeCentre;
static CVector removeNear;
static CVector *__cdecl RemoveCentre(int idx)
{
	CVector *c = removeCentre(idx);
	if(!removeVeh) return c;
	removeNear = CCoop::NearestPlayer(removeVeh->GetPosition(), *c);
	return &removeNear;
}

// --- the guest's weather is the host's (CWeather::Update keeps InterpolationValue on the guest). The exe takes the blend from this
// game's clock and starts a new hour when it is below the last one: a guest clock a moment behind the host's would flip the weather every
// packet. At 0x57D5C5 (`fst st(1); fcomp [InterpolationValue]`, the new blend in st0)
// the guest's new blend becomes the host's value, so no new hour starts and the stored value stays the host's.
unsigned char guestWeather;	// set each frame by GameCoopBefore (coopframe.cpp)
static __declspec(naked) void WeatherBlendStub(void) { __asm {
	cmp byte ptr [guestWeather], 0
	je mine
	fstp st(0)
	fld dword ptr ds:[0x9787D8]	// CWeather::InterpolationValue
mine:
	fst st(1)
	fcomp dword ptr ds:[0x9787D8]	// CWeather::InterpolationValue
	ret } }

// the audit line co-op prints in CCarCtrl::SlowCarDownForPedsSectorList (0x424C70): the host's copy of the guest's car honking at a ped,
// what the danger scan sees of it (horn_peds_guest)
extern bool coopAudit;
// CCarCtrl::ScanForPedDanger (0x4255E0), called by the car's (0x599126) and the bike's (0x6129F2) ProcessControl after their horn code read
// the blank pad: the guest's horn goes on the host's copy first, so peds flee it (the horn code itself takes the guest's horn)
typedef void (__cdecl *ScanFn)(CVehicle *);
static ScanFn scanDanger;
static void __cdecl
ScanDangerHook(CVehicle *v)
{
	CCoop::GuestHornState(v);
	scanDanger(v);
}
typedef void (__cdecl *SlowPedsFn)(void *, CVehicle *, float, float, float, float, float *, float);
static SlowPedsFn slowPeds;
static void __cdecl
SlowPedsHook(void *lst, CVehicle *v, float x0, float y0, float x1, float y1, float *speed, float cur)
{
	if(coopAudit && v->m_nCarHornTimer && CCoop::IsGuestCar(v)){
		static uint32 said;
		static int saidPed = -1;
		for(void **node = *(void ***)lst; node; node = (void **)node[2]){	// CPtrNode: item, prev, next
			CPed *p = (CPed *)node[0];
			CVector to = p->GetPosition() - v->GetPosition();
			int pid = CPools::GetPedPool()->GetJustIndex_NoFreeAssert(p);
			uint32 now = CTimer::GetTimeInMilliseconds();
			if(pid != saidPed || (int32)(now - said) > 1000){
				said = now;
				saidPed = pid;
				printf("[COOP] horn scan: guest car copy vs ped %d: ahead %.1f m, aside %.1f m, ped state %d\n",
					pid, DotProduct(v->GetForward(), to), fabsf(DotProduct(v->GetRight(), to)), (int)p->m_nPedState);
			}
		}
	}
	slowPeds(lst, v, x0, y0, x1, y1, speed, cur);
}

// a guest's mirror keeps the host's steering (its front wheels, its driver's lean): CAutomobile::ProcessControl zeroes an unmanned car's
// m_fSteerAngle (+0x1EC) at 0x593FAA (`mov [ebp+0x1EC], 0`, car in ebp); co-op skips it for mirrors
static void __cdecl SteerZeroC(CVehicle *v) { if(!CCoop::IsMirror(v)) v->m_fSteerAngle = 0.0f; }
static __declspec(naked) void SteerZeroStub(void) { __asm {
	pushad
	push ebp
	call SteerZeroC
	add esp, 4
	popad
	ret } }

// mines: on the guest a mine its copy of a car touches does not explode; the host's does and its blast comes over (two explosions
// otherwise). CPickup::Update (0x440030) tests the armed mines' explode flag at 0x44036E (cmp byte [esp+8], 0; the pickup in esi,
// its object at +0x10); both armed types (10, 12) reach it (the type jump table at 0x6884C8). The flag is also set once the armed
// mine's timer (+0x1C, armed + 10 s) has run out: an armed mine blows up on its own then
static bool __cdecl MineGuest(char *pickup)
{
	if(!CCoop::IsGuest()) return true;
	static uint32 said;
	CVector *pos = (CVector *)(*(char **)(pickup + 0x10) + 0x34);
	uint32 now = CTimer::GetTimeInMilliseconds();
	if(!said || (int32)(now - said) > 2000){
		said = now;
		bool timedOut = (int32)(now - *(uint32 *)(pickup + 0x1C)) > 0;
		printf("[COOP] mine at %.0f %.0f %s here: the host's explodes, not this copy\n", pos->x, pos->y, timedOut ? "timed out" : "touched");
	}
	return false;
}
static __declspec(naked) void MineStub(void) { __asm {
	cmp byte ptr [esp+0xC], 0
	je done
	push eax
	push ecx
	push edx
	push esi
	call MineGuest
	add esp, 4
	test al, al
	jnz keep
	mov byte ptr [esp+0x18], 0
keep:
	pop edx
	pop ecx
	pop eax
done:
	cmp byte ptr [esp+0xC], 0
	ret } }

// --- a mirrored police heli: CHeli::ProcessControl (CHeli vtable slot 8) aims the searchlight near FindPlayerCoors and sends SWAT down
// ropes by its own dice. The guest's copy shows the host's light and ropes instead, and sends no SWAT: the host's men are mirror peds.
// A rope hangs while its m_aSwatState counts down (the step registers it under the heli each time) and falls when the count ends
#define HELI_LIGHT_X(h) (*(float *)((char *)(h) + 0x2C4))
#define HELI_LIGHT_Y(h) (*(float *)((char *)(h) + 0x2C8))
#define HELI_LIGHT_BRIGHT(h) (*(float *)((char *)(h) + 0x2DC))	// read by CHeli::PreRenderAlways
#define HELI_NUM_SWAT(h) (*(uint8 *)((char *)(h) + 0x2E3))	// m_numSwat: men still aboard
#define HELI_SWAT_STATE(h) ((uint8 *)(h) + 0x2E4)	// m_aSwatState[HELI_SWAT]
enum { HELI_SWAT = 4 };
typedef void (__thiscall *HeliFn)(CVehicle *);
static HeliFn heliControl;
void
GameHeliState(CVehicle *h, float &x, float &y, float &bright, uint8 &ropes)
{
	x = HELI_LIGHT_X(h);
	y = HELI_LIGHT_Y(h);
	bright = HELI_LIGHT_BRIGHT(h);
	for(int i = 0; i < HELI_SWAT; i++) if(HELI_SWAT_STATE(h)[i]) ropes |= 1 << i;
}
static void __fastcall
HeliControlHook(CVehicle *h, void *)
{
	if(!CCoop::IsMirror(h) || h->GetModelIndex() != MI_CHOPPER){
		heliControl(h);
		return;
	}
	float x = HELI_LIGHT_X(h), y = HELI_LIGHT_Y(h), bright = HELI_LIGHT_BRIGHT(h);
	uint8 ropes = CCoop::MirrorHeliRopes(h);
	HELI_NUM_SWAT(h) = 0;
	for(int i = 0; i < HELI_SWAT; i++){
		uint8 &left = HELI_SWAT_STATE(h)[i];
		if(ropes & 1 << i) left = 255;
		else if(left) left = 1;	// the host's fell: this step lets it go
	}
	heliControl(h);
	CCoop::MirrorHeliLight(h, x, y, bright);
	HELI_LIGHT_X(h) = x;
	HELI_LIGHT_Y(h) = y;
	HELI_LIGHT_BRIGHT(h) = bright;
}

// the exe draws the light (the spot on the ground, the glare at the nose) and the red tail light of the helis in CHeli::pHelis only, which
// UpdateHelis fills: the guest skips it, so its copies are drawn here
typedef void (__cdecl *HelisDrawFn)(void);
static HelisDrawFn helisDraw;
static CVehicle *litHeli;	// the copy whose light is on: logged once each time a light comes on
static void __cdecl
HelisDrawHook(void)
{
	helisDraw();
	if(!CCoop::IsGuest()) return;
	bool any = false;
	for(int i = CPools::GetVehiclePool()->GetSize(); i--;){
		CVehicle *h = CPools::GetVehiclePool()->GetSlot(i);
		if(!h || h->GetModelIndex() != MI_CHOPPER || !CCoop::IsMirror(h)) continue;
		((HeliFn)FN_CHeli_PreRenderAlways)(h);
		if(HELI_LIGHT_BRIGHT(h) < 0.5f) continue;
		any = true;
		if(litHeli == h) continue;
		litHeli = h;
		printf("[COOP] mirror police heli lights its searchlight, %.0f m from its target\n", (CVector2D(HELI_LIGHT_X(h), HELI_LIGHT_Y(h)) - CVector2D(h->GetPosition())).Magnitude());
	}
	if(!any) litHeli = nil;
}

// a damaged boat's fire and blow-up: CBoat::ProcessControl (0x59FE90, CBoat vtable 0x69B0B4 slot 8) takes them only within 200 m of the
// camera, measured from `mov edi,0x7E46B8` (TheCamera's position) at 0x5A068F; GameBoatBurnFrom picks the nearer of the two players'
// cameras. The x87 stack holds the three fldz of 0x5A0651 there: dropped around the call, pushed again
const CVector *GameBoatBurnFrom(CVehicle *boat);	// coop_game.cpp
static __declspec(naked) void BoatBurnStub(void) { __asm {
	fstp st(0)
	fstp st(0)
	fstp st(0)
	pushad
	push ebp
	call GameBoatBurnFrom
	add esp, 4
	mov [esp], eax	// pushad's edi
	popad
	lea ebx, [ebp + 0x34]
	fldz
	fldz
	fldz
	ret } }
// an abandoned boat over 150 m from FindPlayerCentreOfWorld_NoSniperShift (0x4BC020, called at 0x5A0416) is held still and skips the rest of
// CBoat::ProcessControl (fire, sinking); GameBoatParkFrom picks the nearer of the two players' centres
const CVector *GameBoatParkFrom(CVehicle *boat, const CVector *mine);	// coop_game.cpp
static const CVector *
BoatParkFrom(CVehicle *boat)
{
	return GameBoatParkFrom(boat, ((const CVector *(__cdecl *)(void))FN_FindPlayerCentreOfWorld_NoSniperShift)());
}
static __declspec(naked) void BoatParkStub(void) { __asm {
	push ebp
	call BoatParkFrom
	add esp, 4
	ret } }

// ---- the adrenaline pill (GameAdrenalineTimeScale): linked, the host alone sets the shared world's time
// scale; the guest's pill tells the host. The exe writes CTimer::ms_fTimeScale with a 10-byte mov at four places: each calls here
// instead (flags and registers kept: a compare before the mov is tested after it)
static void __cdecl
AdrSet(CPlayerPed *p, int on)
{
	if(GameAdrenalineTimeScale(p, on != 0)) *(float *)ADDR_CTimer_ms_fTimeScale = on ? 1.0f / 3 : 1.0f;
}
#define ADR_STUB(name, reg, on) static __declspec(naked) void name(void) { __asm { pushfd } __asm { pushad } \
	__asm { push on } __asm { push reg } __asm { call AdrSet } __asm { add esp, 8 } __asm { popad } __asm { popfd } __asm { ret } }
ADR_STUB(AdrOffEbp, ebp, 0)
ADR_STUB(AdrOnEbp, ebp, 1)
ADR_STUB(AdrOffEcx, ecx, 0)
ADR_STUB(AdrOffEbx, ebx, 0)

static void
VehControlHooks(void)
{
	patch::Begin("adrenaline time scale");
	patch::CallAt(SITE_AdrOffEcx_call, AdrOffEcx, "\xC7\x05\x64\xF2\x97\x00\x00\x00\x80\x3F", 10);
	patch::CallAt(SITE_AdrOffEbp_call, AdrOffEbp, "\xC7\x05\x64\xF2\x97\x00\x00\x00\x80\x3F", 10);
	patch::CallAt(SITE_AdrOnEbp_call, AdrOnEbp, "\xC7\x05\x64\xF2\x97\x00\xAB\xAA\xAA\x3E", 10);
	patch::CallAt(SITE_AdrOffEbx_call, AdrOffEbx, "\xC7\x05\x64\xF2\x97\x00\x00\x00\x80\x3F", 10);
	patch::End();
	patch::Begin("abandoned boats keep going near either player");
	// in CBoat::ProcessControl (0x59FE90)+0x586: call FindPlayerCentreOfWorld_NoSniperShift
	patch::CallAt(0x5A0416, BoatParkStub, "\xE8\x05\xBC\xF1\xFF", 5);
	patch::End();
	patch::Begin("damaged boats burn near either camera");
	// in CBoat::ProcessControl (0x59FE90)+0x7FC: lea ebx,[ebp+0x34]; mov edi,0x7E46B8
	patch::CallAt(0x5A068C, BoatBurnStub, "\x8D\x5D\x34\xBF\xB8\x46\x7E\x00", 8);
	patch::End();
	patch::Begin("mines: the host's explodes");
	patch::CallAt(0x44036E, MineStub, "\x80\x7C\x24\x08\x00", 5);	// in CPickup::Update (0x440030)+0x33E
	patch::End();
	// in 0x593030+0xF7A (the function in slot 8 of the vtable CAutomobile::CAutomobile stores)
	patch::Begin("mirror steering");
	patch::CallAt(SITE_SteerZeroStub_call, SteerZeroStub, "\xC7\x85\xEC\x01\x00\x00\x00\x00\x00\x00", 10);
	patch::End();
	// CCarCtrl::SlowCarDownForPedsSectorList
	patch::Begin("the guest's horn");
	slowPeds = (SlowPedsFn)patch::Hook(FN_CCarCtrl_SlowCarDownForPedsSectorList, SlowPedsHook, 7);
	// (coopAudit is read after the hooks go in: checked inside)
	scanDanger = (ScanFn)patch::Call(0x599126, ScanDangerHook);
	patch::Call(SITE_ScanDangerHook_call, ScanDangerHook);
	patch::End();
	patch::Begin("the guest's weather is the host's");
	patch::CallAt(0x57D5C5, WeatherBlendStub, "\xDD\xD1\xD8\x1D\xD8\x87\x97\x00", 8);	// in CWeather::Update (0x57D580)+0x45
	patch::End();
	patch::Begin("cars the guest sees stay");
	removeOrig = (RemoveFn)patch::Hook(FN_CCarCtrl_PossiblyRemoveVehicle, RemoveHook, 5);	// CCarCtrl::PossiblyRemoveVehicle
	// call to FindPlayerCentreOfWorld in CCarCtrl::PossiblyRemoveVehicle (0x426030)+0x9D
	removeCentre = (CentreFn)patch::Call(0x4260CD, RemoveCentre);
	// 0x426119 call to CEntity::GetIsOnScreen in CCarCtrl::PossiblyRemoveVehicle (0x426030)+0xE9; 0x426221 call to CEntity::GetIsOnScreen
	// in CCarCtrl::PossiblyRemoveVehicle (0x426030)+0x1F1; 0x4262B5 call to CEntity::GetIsOnScreen in CCarCtrl::PossiblyRemoveVehicle
	// (0x426030)+0x285
	// which distance applies: linked, the in-view one (KeptNearPlayer); the in-view car fades, the other goes at once
	onScreen = (OnScrFn)patch::Call(0x426119, KeptNearPlayer);
	patch::Call(SITE_OnScreenEither_call_426221, OnScreenEither);
	// an abandoned car (0x4262B5) and a wreck out of view
	patch::Call(SITE_OnScreenEither_call_4262B5, KeptNearPlayer);
	// 0x4263E7 call to CEntity::GetIsOnScreen in CCarCtrl::PossiblyRemoveVehicle (0x426030)+0x3B7
	patch::Call(0x4263E7, KeptNearPlayer);
	patch::End();
	// CPopulation::ManagePopulation: off the host's screen is not off the guest's (calls at 0x53D878, 0x53DF04)
	patch::Begin("peds the guest sees stay");
	// 0x53D878 call to CEntity::GetIsOnScreen in CPopulation::ManagePopulation (0x53D690)+0x1E8; 0x53DF04 call to CEntity::GetIsOnScreen in
	// CPopulation::ManagePopulation (0x53D690)+0x874
	patch::Call(0x53D878, OnScreenEither);
	// the ped out of view past 25 m: linked, kept (KeptNearPlayer)
	patch::Call(SITE_OnScreenEither_call_53DF04, KeptNearPlayer);
	patch::End();
	// in 0x611050+0xCED (an unnamed function a table points to)
	patch::Begin("mirror bike lean");
	patch::CallAt(SITE_BikeLeanStub_call, BikeLeanStub, "\xD9\x85\x70\x04\x00\x00\xD9\x9D\x6C\x04\x00\x00", 12);
	patch::End();
	patch::Begin("the avatar leans into turns");
	driveVehicle = (DriveFn)patch::Hook(FN_CPed_DriveVehicle, DriveHook, 6);	// CPed::DriveVehicle
	patch::End();
	patch::Begin("tank turret");
	// 0x5864C0 CAutomobile::TankControl; 0x58667D call to CPad::CarGunJustDown in CAutomobile::TankControl (0x5864C0)+0x1BD
	tankOrig = (GunVFn)patch::Hook(FN_CAutomobile_TankControl, TankHook, 10);
	tankJustDown = (PadFn)patch::Call(SITE_TankShot_call, TankShot);
	// 0x586575 call to FindPlayerVehicle in CAutomobile::TankControl (0x5864C0)+0xB5; 0x5868DC call to FindPlayerVehicle in
	// CAutomobile::TankControl (0x5864C0)+0x41C; 0x5865B0 call to CPad::GetPad in CAutomobile::TankControl (0x5864C0)+0xF0; 0x586675 call
	// to CPad::GetPad in CAutomobile::TankControl (0x5864C0)+0x1B5
	patch::Call(0x586575, GunCar);
	patch::Call(SITE_GunCar_call, GunCar);
	patch::Call(SITE_GunPad_call_5865B0, GunPad);
	patch::Call(SITE_GunPad_call_586675, GunPad);
	// 0x5868D6 call to FindPlayerPed in CAutomobile::TankControl (0x5864C0)+0x416; 0x5869AD call to FindPlayerPed in
	// CAutomobile::TankControl (0x5864C0)+0x4ED
	patch::Call(0x5868D6, GunCulprit);
	patch::Call(SITE_GunCulprit_call, GunCulprit);
	patch::End();
	patch::Begin("fire truck cannon");
	// 0x57AB30 CAutomobile::FireTruckControl; 0x57AB51 call to CPad::GetCarGunFired in CAutomobile::FireTruckControl (0x57AB30)+0x21
	fireOrig = (GunVFn)patch::Hook(FN_CAutomobile_FireTruckControl, FireTruckHook, 8);
	fireSpray = (PadFn)patch::Call(SITE_FireSpray_call, FireSpray);
	// 0x57BC9E call to CWaterCannon::PushPeds in CWaterCannon::Update_OncePerFrame (0x57BB90)+0x10E
	patch::Call(0x57BC9E, WaterPush);
	// 0x57AB3A call to FindPlayerVehicle in CAutomobile::FireTruckControl (0x57AB30)+0xA; 0x57AB49 call to CPad::GetPad in
	// CAutomobile::FireTruckControl (0x57AB30)+0x19; 0x57AB6A call to CPad::GetPad in CAutomobile::FireTruckControl (0x57AB30)+0x3A;
	// 0x57ABA6 call to CPad::GetPad in CAutomobile::FireTruckControl (0x57AB30)+0x76
	patch::Call(0x57AB3A, GunCar);
	patch::Call(SITE_GunPad_call_57AB49, GunPad);
	patch::Call(SITE_GunPad_call_57AB6A, GunPad);
	patch::Call(SITE_GunPad_call_57ABA6, GunPad);
	patch::End();
}

void
GameVehHooks(void)
{
	VehControlHooks();
	patch::Begin("seat search beside a linked player");
	doorClose = (DoorFn)patch::Hook(0x51A0A0, DoorCloseHook, 7);	// unnamed function, pushed (a callback) in 0x51A370
	nearDoor = (NearDoorFn)patch::Hook(FN_CPed_GetNearestPassengerDoor, NearDoorHook, 10);	// CPed::GetNearestPassengerDoor
	// in CPed::SeekCar (0x4F4AD0)+0x111
	patch::CallAt(0x4F4BE1, SeatFullStub, "\x8A\x85\xD0\x01\x00\x00\x8A\x8D\xCC\x01\x00\x00\x38\xC1", 14);
	patch::CallAt(0x4F5285, AbandonedStub, "\x83\xBD\x9C\x02\x00\x00\x05", 7);	// in CPed::SeekCar (0x4F4AD0)+0x7B5
	patch::CallAt(0x500427, PassengerOutStub, "\x55\x6A\x10\xE8\xE1\x1A\x02\x00", 8);	// in 0x4FFF30+0x4F7 (an unnamed function)
	patch::End();
	patch::Begin("door flags of mirrored cars");
	// 0x5181B5 in CPed::SetEnterCar (0x518080)+0x135; 0x5181C0 in CPed::SetEnterCar (0x518080)+0x140
	patch::CallAt(0x5181B5, GettingInStub, "\x0F\xB6\x85\xCE\x01\x00\x00\x21\xF0", 9);
	patch::CallAt(SITE_GettingOutStub_call, GettingOutStub, "\x0F\xB6\x85\xCF\x01\x00\x00\x21\xF0", 9);
	patch::End();
	patch::Begin("road blocks");
	// CRoadBlocks::CreateRoadBlockBetween2Points: CWorld::Add of the car
	roadOrig = (VoidFn)patch::Hook(0x444280, RoadHook, 10);
	roadAdd = (AddFn)patch::Call(SITE_RoadCarAdd_call, RoadCarAdd);
	// in 0x443E00+0x161 (the function in slot 37 of the vtable CAutomobile::CAutomobile stores)
	patch::CallAt(0x443F61, RoadTarget, "\x0F\xB6\x15\xFB\x0A\xA1\x00\x6B\xD2\x2E\x8B\x04\xD5\x28\xAD\x94\x00", 17);
	// 0x4266B0 call to FindPlayerCentreOfWorld in CCarCtrl::RemoveDistantCars (0x426640)+0x70; 0x426704 call to 0x443E10 in
	// CCarCtrl::RemoveDistantCars (0x426640)+0xC4
	centreOrig = (CentreFn)patch::Call(0x4266B0, CentreStub);
	manCops = (ManFn)patch::Call(SITE_ManCops_call, ManCops);
	patch::End();
	patch::Begin("mirror police heli searchlight");
	heliControl = (HeliFn)patch::Hook(0x5AD4F0, HeliControlHook, 10);	// CHeli::ProcessControl: push x4, sub esp, 1F0h (10 bytes)
	helisDraw = (HelisDrawFn)patch::Call(SITE_HelisDraw_call, HelisDrawHook);
	patch::End();
	// the exe draws the searchlight's glare 7 m ahead of the heli's middle, but its nose ends at 3.5 m: put it on the nose
	static const float glareY = 3.6f, glareZ = -0.3f;
	patch::Bytes(IMM_HeliGlare_y, &glareY, 4);
	patch::Bytes(IMM_HeliGlare_z, &glareZ, 4);
	patch::Begin("police");	// cops after either player, arrests of the guest
	// in 0x428A50+0x482 (an unnamed function a table points to)
	patch::CallAt(0x428ED2, PoliceCarStub, "\xA1\x2C\x4B\x97\x00\xA3\x88\x6A\x9B\x00", 10);
	// call to CCopPed::ClearPursuit in 0x4EDA10+0x2A (the function in slot 2 of the vtable CCopPed::CCopPed stores)
	clearPursuit = (CopFn)patch::Call(0x4EDA3A, CopGone);
	// 0x4EB5F0 CCopPed::SetArrestPlayer; 0x4EB483 in CCopPed::ArrestPlayer (0x4EB470)+0x13
	arrestOrig = (ArrestFn)patch::Hook(FN_CCopPed_SetArrestPlayer, SetArrestHook, 8);
	patch::CallAt(SITE_SeekTargetStub_call, SeekTargetStub, "\x8B\xB3\xA4\x03\x00\x00", 6);
	patch::End();
	patch::Begin("the guest's crimes on its police scanner");
	patch::Call(SITE_ReportCrimeStub_call, ReportCrimeStub);
	patch::End();
	patch::Begin("garages");
	garUpdate = (GarFn)patch::Call(0x43476B, GarageUpd);	// CGarages::Update: call CGarage::Update
	// CGarage::Update's respray: CAutomobile::Fix, CBike::Fix
	fixCar = (GarFn)patch::Call(0x43125E, GarageFixCar);
	fixBike = (GarFn)patch::Call(SITE_GarageFixBike_call, GarageFixBike);
	garMsg = (GarMsgFn)patch::Hook(FN_CGarages_TriggerMessage, GarageMsg, 7);	// CGarages::TriggerMessage
	// the car gun's bomb
	patch::Call(0x593C51, CarGunStub);
	activateBomb = (void (__fastcall *)(CVehicle *))patch::Call(SITE_ActivateBombHook_call, ActivateBombHook);
	patch::Call(SITE_BlowUpPed_call, BlowUpPed);
	patch::Call(SITE_DetonatorStub_call, DetonatorStub);
	garStore = (StoreFn)patch::Hook(0x42DCF0, GarageStore, 7);	// CGarage::StoreAndRemoveCarsForThisHideout
	// CGarage::RestoreCarsForThisHideout, its CWorld::Add
	garRestore = (RestoreFn)patch::Hook(0x42DC80, GarageRestore, 6);
	worldAdd = (AddFn)patch::Call(SITE_GarageCarBack_call, GarageCarBack);
	patch::End();
}
