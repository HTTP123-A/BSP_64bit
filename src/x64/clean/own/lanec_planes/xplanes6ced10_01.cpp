// xplanes6ced10_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes6ced10_calls.h"

namespace game::xplanes6ced10 {
namespace {
// 6CED10
AirOpsSite* function_6CED10(AirOpsSite* self, u32 arg1) {
    const s32 value_14 = self->field_14;
    if (value_14 != 0) exe::free(value_14);
    exe::CallbackOwner_Destroy(self);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 6CEED0
void LandFollow_ObservedSlot04(MotherShipSite* self, Object_4* object) {
    auto* result = callVirtual<Observer*>(object, 1);
    if (result == self->observer_14.get()) {
        self->observer_14.address = 0;
        exe::Observer_UnregisterPair(result, self);
    }
}

// 6CEF40
ObserverMember* ObserverMember_SetTarget(ObserverMember* self, Observer* observer) {
    auto* observer_14 = self->observer_14.get();
    if (observer_14 != observer) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, self);
        self->observer_14.address = addressOf(observer);
        if (observer) exe::Observer_RegisterPair(observer, self);
    }
    return self;
}

// 6CF3F0
bool AirFieldSite_VSlot30_True() {
    return true;
}

// 6CF400
bool function_6CF400(u32) {
    return true;
}

// 6CFE30
void MotherShipSite_VSlot14_Noop(u32) {

}

// 6D0C70
void function_6D0C70() {

}

// 6D0E90
void AirFieldLockSingleton_ResetOnUnwind(AirFieldLockSingleton* self) {
    g_E19954 = 0;
    self->field_0 = kText_A;
}

// 6D15D0
SessionMessageRoot* function_6D15D0(SessionMessageRoot* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 6D1640
void Unit_VSlot1A8_Noop() {

}

// 6D18A0
MotherShip* function_6D18A0(MotherShip* self, u32 arg1) {
    self->table = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 6D18C0
BSP* function_6D18C0(BSP* self, u32 arg1) {
    self->model = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 6D18E0
MotherShip* function_6D18E0(MotherShip* self, u32 arg1) {
    self->table = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 6D1900
BSP* function_6D1900(BSP* self, u32 arg1) {
    self->model = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 6D1D20
s32 AirFieldClass_ReconCategory16() {
    return 16;
}

// 6D1D30
s32 SensorCategory_SurfaceAirfield() {
    return 1;
}

// 6D1D40
bool AirField_VSlotB4_True() {
    return true;
}

// 6D1D50
void air_field_ignore(u32) {

}

// 6D1D60
void AirField_ApplySyncMessage_Noop(u32) {

}

// 6D1DD0
void* Unit_VSlot60_Sub310(Battleship* self) {
    if (!self) return nullptr;
    return &self->field_310;
}

// 6D1DE0
s32 Unit_VSlot190_ReturnSix() {
    return 6;
}

// 6D1E00
bool function_6D1E00(u32, u32, u32) {
    return false;
}

// 6D1E10
bool function_6D1E10(u32, u32, u32) {
    return false;
}

// 6D1E30
s32 Unit_VSlot20_Get360(Battleship* self) {
    return self->field_360;
}

x32::Rep rows[] = {
    {0x6CED10, "lanec_planes", "function_6CED10", GAME_MEMBER(function_6CED10)},
    {0x6CEED0, "lanec_planes", "LandFollow_ObservedSlot04", GAME_MEMBER(LandFollow_ObservedSlot04)},
    {0x6CEF40, "lanec_planes", "ObserverMember_SetTarget", GAME_MEMBER(ObserverMember_SetTarget)},
    {0x6CF3F0, "lanec_planes", "AirFieldSite_VSlot30_True", GAME_STDCALL(AirFieldSite_VSlot30_True)},
    {0x6CF400, "lanec_planes", "function_6CF400", GAME_STDCALL(function_6CF400)},
    {0x6CFE30, "lanec_planes", "MotherShipSite_VSlot14_Noop", GAME_STDCALL(MotherShipSite_VSlot14_Noop)},
    {0x6D0C70, "lanec_planes", "function_6D0C70", GAME_STDCALL(function_6D0C70)},
    {0x6D0E90, "lanec_planes", "AirFieldLockSingleton_ResetOnUnwind", GAME_MEMBER(AirFieldLockSingleton_ResetOnUnwind)},
    {0x6D15D0, "lanec_planes", "function_6D15D0", GAME_MEMBER(function_6D15D0)},
    {0x6D1640, "lanec_planes", "Unit_VSlot1A8_Noop", GAME_STDCALL(Unit_VSlot1A8_Noop)},
    {0x6D18A0, "lanec_planes", "function_6D18A0", GAME_MEMBER(function_6D18A0)},
    {0x6D18C0, "lanec_planes", "function_6D18C0", GAME_MEMBER(function_6D18C0)},
    {0x6D18E0, "lanec_planes", "function_6D18E0", GAME_MEMBER(function_6D18E0)},
    {0x6D1900, "lanec_planes", "function_6D1900", GAME_MEMBER(function_6D1900)},
    {0x6D1D20, "lanec_planes", "AirFieldClass_ReconCategory16", GAME_STDCALL(AirFieldClass_ReconCategory16)},
    {0x6D1D30, "lanec_planes", "SensorCategory_SurfaceAirfield", GAME_STDCALL(SensorCategory_SurfaceAirfield)},
    {0x6D1D40, "lanec_planes", "AirField_VSlotB4_True", GAME_STDCALL(AirField_VSlotB4_True)},
    {0x6D1D50, "lanec_planes", "air_field_ignore", GAME_STDCALL(air_field_ignore)},
    {0x6D1D60, "lanec_planes", "AirField_ApplySyncMessage_Noop", GAME_STDCALL(AirField_ApplySyncMessage_Noop)},
    {0x6D1DD0, "lanec_planes", "Unit_VSlot60_Sub310", GAME_MEMBER(Unit_VSlot60_Sub310)},
    {0x6D1DE0, "lanec_planes", "Unit_VSlot190_ReturnSix", GAME_STDCALL(Unit_VSlot190_ReturnSix)},
    {0x6D1E00, "lanec_planes", "function_6D1E00", GAME_STDCALL(function_6D1E00)},
    {0x6D1E10, "lanec_planes", "function_6D1E10", GAME_STDCALL(function_6D1E10)},
    {0x6D1E30, "lanec_planes", "Unit_VSlot20_Get360", GAME_MEMBER(Unit_VSlot20_Get360)},
};
const bool installed = install(rows);
}  // namespace
}
