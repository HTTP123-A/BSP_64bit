// xscene42b9b0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene42b9b0_calls.h"

namespace game::xscene42b9b0 {
namespace {
// 42B9B0
s32 function_42B9B0() {
    return 0;
}

// 42B9C0
bool function_42B9C0() {
    return false;
}

// 42B9D0
bool function_42B9D0() {
    return false;
}

// 42B9E0
s32 Entity_GetClassName(StationaryProp* self) {
    return table_E0CD80[self->field_C4];
}

// 42B9F0
s32 function_42B9F0() {
    return 0;
}

// 42BA40
float Entity_GetHeading(StationaryProp* self, s32 extra) {
    exe::EntityPose_RefreshWorld(self, extra);
    return -float(std::atan2(double(self->field_EC), double(self->field_F4)));
}

// 42BA70
Object_2* CameraMover_GetDefaultExtent(Object_2* object) {
    object->field_0 = 512.0f;
    object->field_4 = 384.0f;
    return object;
}

// 42BA90
float CameraMover_ReturnTen() {
    return 1e+01f;
}

// 42BAA0
void function_42BAA0() {

}

// 42BAB0
void function_42BAB0() {

}

// 42BAC0
bool function_42BAC0(u32, u32) {
    return false;
}

// 42BAD0
u8 CameraMover_ForwardToTargetSlotE8(StationaryProp* self) {
    if (!self->field_3C) return 0;
    return u8(callVirtual<s32>(self->field_3C.get(), 58));
}

// 42BAF0
bool Entity_HitNotHandledStub(u32) {
    return false;
}

// 42BB00
bool function_42BB00() {
    return false;
}

// 42BB10
bool function_42BB10(u32) {
    return false;
}

// 42BB20
bool Entity_AimOffsetStillValid_TrueStub(u32, u32, u32) {
    return true;
}

// 42BB30
s32 function_42BB30() {
    return 0;
}

// 42BB40
bool ReturnFalseByte() {
    return false;
}

// 42BB50
float function_42BB50() {
    return 1.0f;
}

// 42BB70
void TickElement_PlaceStepPose_Stub(u32) {

}

// 42BB80
void TickElement_TickAdvance_Stub(u32) {

}

// 42BB90
void TickElement_CommitStepPose_Stub() {

}

// 42BBA0
void TickElement_UnusedSlot_Stub(u32) {

}

// 42BBB0
bool TickElement_Predicate_Stub() {
    return false;
}

// 42C010
s32 ClassId4C_IsKindOf(CameraMover* self, s32 arg1) {
    if (arg1 != 76 && arg1 != 0 && arg1 != self->field_C4) return 0;
    return 1;
}

// ---- functions whose arguments come in registers
void enter_42BA40(Cpu& c) { enterPrivate(c, 0, [&] { return Entity_GetHeading(incoming<StationaryProp*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {0x42B9B0, "lanec_scene", "function_42B9B0", GAME_STDCALL(function_42B9B0)},
    {0x42B9C0, "lanec_scene", "function_42B9C0", GAME_STDCALL(function_42B9C0)},
    {0x42B9D0, "lanec_scene", "function_42B9D0", GAME_STDCALL(function_42B9D0)},
    {0x42B9E0, "lanec_scene", "Entity_GetClassName", GAME_MEMBER(Entity_GetClassName)},
    {0x42B9F0, "lanec_scene", "function_42B9F0", GAME_STDCALL(function_42B9F0)},
    {0x42BA40, "lanec_scene", "Entity_GetHeading", enter_42BA40},
    {0x42BA70, "lanec_scene", "CameraMover_GetDefaultExtent", GAME_STDCALL(CameraMover_GetDefaultExtent)},
    {0x42BA90, "lanec_scene", "CameraMover_ReturnTen", GAME_STDCALL(CameraMover_ReturnTen)},
    {0x42BAA0, "lanec_scene", "function_42BAA0", GAME_STDCALL(function_42BAA0)},
    {0x42BAB0, "lanec_scene", "function_42BAB0", GAME_STDCALL(function_42BAB0)},
    {0x42BAC0, "lanec_scene", "function_42BAC0", GAME_STDCALL(function_42BAC0)},
    {0x42BAD0, "lanec_scene", "CameraMover_ForwardToTargetSlotE8", GAME_MEMBER(CameraMover_ForwardToTargetSlotE8)},
    {0x42BAF0, "lanec_scene", "Entity_HitNotHandledStub", GAME_STDCALL(Entity_HitNotHandledStub)},
    {0x42BB00, "lanec_scene", "function_42BB00", GAME_STDCALL(function_42BB00)},
    {0x42BB10, "lanec_scene", "function_42BB10", GAME_STDCALL(function_42BB10)},
    {0x42BB20, "lanec_scene", "Entity_AimOffsetStillValid_TrueStub", GAME_STDCALL(Entity_AimOffsetStillValid_TrueStub)},
    {0x42BB30, "lanec_scene", "function_42BB30", GAME_STDCALL(function_42BB30)},
    {0x42BB40, "lanec_scene", "ReturnFalseByte", GAME_STDCALL(ReturnFalseByte)},
    {0x42BB50, "lanec_scene", "function_42BB50", GAME_STDCALL(function_42BB50)},
    {0x42BB70, "lanec_scene", "TickElement_PlaceStepPose_Stub", GAME_STDCALL(TickElement_PlaceStepPose_Stub)},
    {0x42BB80, "lanec_scene", "TickElement_TickAdvance_Stub", GAME_STDCALL(TickElement_TickAdvance_Stub)},
    {0x42BB90, "lanec_scene", "TickElement_CommitStepPose_Stub", GAME_STDCALL(TickElement_CommitStepPose_Stub)},
    {0x42BBA0, "lanec_scene", "TickElement_UnusedSlot_Stub", GAME_STDCALL(TickElement_UnusedSlot_Stub)},
    {0x42BBB0, "lanec_scene", "TickElement_Predicate_Stub", GAME_STDCALL(TickElement_Predicate_Stub)},
    {0x42C010, "lanec_scene", "ClassId4C_IsKindOf", GAME_MEMBER(ClassId4C_IsKindOf)},
};
const bool installed = install(rows);
}  // namespace
}
