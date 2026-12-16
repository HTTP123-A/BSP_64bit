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
    {EXE_ROW(fn::scene::function_42B9B0), "lanec_scene", "function_42B9B0", GAME_STDCALL(function_42B9B0)},
    {EXE_ROW(fn::scene::function_42B9C0), "lanec_scene", "function_42B9C0", GAME_STDCALL(function_42B9C0)},
    {EXE_ROW(fn::scene::function_42B9D0), "lanec_scene", "function_42B9D0", GAME_STDCALL(function_42B9D0)},
    {EXE_ROW(fn::scene::Entity_GetClassName), "lanec_scene", "Entity_GetClassName", GAME_MEMBER(Entity_GetClassName)},
    {EXE_ROW(fn::scene::function_42B9F0), "lanec_scene", "function_42B9F0", GAME_STDCALL(function_42B9F0)},
    {s32(game::exe::fn::other::BSP_Entity_GetHeading), "lanec_scene", "Entity_GetHeading", enter_42BA40},
    {EXE_ROW(fn::scene::CameraMover_GetDefaultExtent), "lanec_scene", "CameraMover_GetDefaultExtent", GAME_STDCALL(CameraMover_GetDefaultExtent)},
    {EXE_ROW(fn::scene::CameraMover_ReturnTen), "lanec_scene", "CameraMover_ReturnTen", GAME_STDCALL(CameraMover_ReturnTen)},
    {EXE_ROW(fn::scene::function_42BAA0), "lanec_scene", "function_42BAA0", GAME_STDCALL(function_42BAA0)},
    {EXE_ROW(fn::scene::function_42BAB0), "lanec_scene", "function_42BAB0", GAME_STDCALL(function_42BAB0)},
    {EXE_ROW(fn::scene::function_42BAC0), "lanec_scene", "function_42BAC0", GAME_STDCALL(function_42BAC0)},
    {EXE_ROW(fn::scene::CameraMover_ForwardToTargetSlotE8), "lanec_scene", "CameraMover_ForwardToTargetSlotE8", GAME_MEMBER(CameraMover_ForwardToTargetSlotE8)},
    {EXE_ROW(fn::scene::Entity_HitNotHandledStub), "lanec_scene", "Entity_HitNotHandledStub", GAME_STDCALL(Entity_HitNotHandledStub)},
    {EXE_ROW(fn::scene::function_42BB00), "lanec_scene", "function_42BB00", GAME_STDCALL(function_42BB00)},
    {EXE_ROW(fn::scene::function_42BB10), "lanec_scene", "function_42BB10", GAME_STDCALL(function_42BB10)},
    {EXE_ROW(fn::scene::Entity_AimOffsetStillValid_TrueStub), "lanec_scene", "Entity_AimOffsetStillValid_TrueStub", GAME_STDCALL(Entity_AimOffsetStillValid_TrueStub)},
    {EXE_ROW(fn::scene::function_42BB30), "lanec_scene", "function_42BB30", GAME_STDCALL(function_42BB30)},
    {EXE_ROW(fn::scene::ReturnFalseByte), "lanec_scene", "ReturnFalseByte", GAME_STDCALL(ReturnFalseByte)},
    {EXE_ROW(fn::scene::function_42BB50), "lanec_scene", "function_42BB50", GAME_STDCALL(function_42BB50)},
    {EXE_ROW(fn::scene::TickElement_PlaceStepPose_Stub), "lanec_scene", "TickElement_PlaceStepPose_Stub", GAME_STDCALL(TickElement_PlaceStepPose_Stub)},
    {EXE_ROW(fn::scene::TickElement_TickAdvance_Stub), "lanec_scene", "TickElement_TickAdvance_Stub", GAME_STDCALL(TickElement_TickAdvance_Stub)},
    {EXE_ROW(fn::scene::TickElement_CommitStepPose_Stub), "lanec_scene", "TickElement_CommitStepPose_Stub", GAME_STDCALL(TickElement_CommitStepPose_Stub)},
    {EXE_ROW(fn::scene::TickElement_UnusedSlot_Stub), "lanec_scene", "TickElement_UnusedSlot_Stub", GAME_STDCALL(TickElement_UnusedSlot_Stub)},
    {EXE_ROW(fn::scene::TickElement_Predicate_Stub), "lanec_scene", "TickElement_Predicate_Stub", GAME_STDCALL(TickElement_Predicate_Stub)},
    {EXE_ROW(fn::scene::ClassId4C_IsKindOf), "lanec_scene", "ClassId4C_IsKindOf", GAME_MEMBER(ClassId4C_IsKindOf)},
};
const bool installed = install(rows);
}  // namespace
}
