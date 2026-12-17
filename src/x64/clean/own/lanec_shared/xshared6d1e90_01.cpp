// xshared6d1e90_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared6d1e90_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared6d1e90 {
namespace {
// 6D1E90
void unit_empty_hook() {

}

// 6D1EA0
void unit_empty_hook_006d1e90() {

}

// 6D1ED0
bool unit_false_hook(u32) {
    return false;
}

// 6D1EE0
s32 Unit_VSlot1D4_ReturnZero() {
    return 0;
}

// 6D1EF0
s32 ShipUnit_IsAliveAndActive_vt124(DummyTargetVehicle* self) {
    if (self->field_5C != 0 && self->field_5D == 0 && self->field_60 == 0 && self->field_5E == 0) return 1;
    return 0;
}

// 6D1F20
void UnitTick_NoOpFloat(u32) {

}

// 6D1F80
bool function_6D1F80(u32) {
    return false;
}

// 6D1F90
void Unit_VSlot1EC_Noop(u32) {

}

// 6D1FA0
bool Unit_ShowsOnMinimap_True() {
    return true;
}

// 6D2040
float AirField_GetHeading(AirField* self) {
    return float(std::atan2(double(self->field_94), double(self->field_9C)));
}

// 6D2A90
Vec3* AirField_GetWorldPosition(AirField* self, Vec3* to) {
    auto* usableHangarObject = exe::AirField_FindUsableHangarObject(self);
    if (usableHangarObject) {
        callVirtual(usableHangarObject, 49, {to});
        return to;
    }
    if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, usableHangarObject);
    to->x = self->field_FC;
    to->y = self->field_100;
    to->z = self->field_104;
    return to;
}

// 6D2EE0
Object_5* function_6D2EE0(Object_5* self, u32 arg1) {
    const s32 value_FC = self->field_FC;
    self->field_0 = kText_eN;
    if (value_FC != 0) exe::free(value_FC);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 6D3040
Object_7* AirFieldCollision_FillHitRecord(AirFieldCollision* self, Object_4* node, Object_7* record, Vector3f* point) {
    auto* entityPose_20 = self->entityPose_20.get();
    if (entityPose_20->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_20, node);
    Vec3 place{};
    exe::Vector3f_TransformAffinePoint(point, &place, &entityPose_20->world);
    record->field_8 = place.x;
    record->field_C = place.y;
    record->field_10 = place.z;
    record->field_30 = 11;
    record->field_34 = 0;
    return record;
}

// 6D30F0
bool function_6D30F0(u32, u32, u32) {
    return false;
}

// 6D3100
bool function_6D3100(u32, u32, u32) {
    return false;
}

// 6D3200
// to polish: 4 places without a name
void AirField_Update(AirField* self, s32 extra, float x1) {
    if (self->field_5D == 0) exe::AirOpsBlock_ForwardToTraffic08(&self->hangar, x1);
    auto* object_10 = g_E188A8.get();
    const s32 value = at<s32>(pointer<u8>(at<s32>(object_10, object_10->field_18EC * 4 + 6348)), 40);
    if (value == self->field_54) exe::Unit_UpdateOwnerHudState(self, extra, 1.0f);
}

// 6D3770
void AirFieldLockSingleton_Destruct(AirFieldLockSingleton* self) {
    self->field_0 = kTable_AirFieldLockSingleton;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    g_E19954 = 0;
    self->field_0 = kText_A;
}

// 6D44C0
s32 NetEntityCreateMessage_VSlot18_ReturnZero() {
    return 0;
}

// 6D7F80
MarkerInstance* function_6D7F80(MarkerInstance* self, u32 arg1) {
    self->owner04 = kTable_MarkerInstance;
    auto* phase1c = self->phase1c.get();
    if (phase1c) {
        callVirtual(phase1c, 1, {1});
        self->phase1c.address = 0;
    }
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 6D8870
Object_16* function_6D8870(Object_15* self, Object_16* outIterPair, u32* keyPtr) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_11 == 0) {
        const u32 keyPtr2 = *keyPtr;
        do {
            if (child_42->field_C >= keyPtr2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_11 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_17 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_17 local2{};
    Object_17* object{};
    if (child_4 != child_43 && *keyPtr >= child_4->field_C) {
        object = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object = &local2;
    }
    auto* child_44 = object->field_4.get();
    outIterPair->field_0.address = object->field_0.address;
    outIterPair->field_4.address = addressOf(child_44);
    return outIterPair;
}

// 6D9520
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_6D9520(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    eax = arg1;
    edx = arg3;
    word4 = ebp;
    ebp = arg4;
    word8 = esi;
    esi = ecx;
    ecx = arg2;
    wordC = edi;
    edi = esi + 0xC;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = eax;
    memory<u32>(esi + 4) = ecx;
    memory<u32>(esi + 8) = edx;
    memory<u32>(edi) = 0;
    memory<u32>(edi + 4) = 0;
    if (zero) goto at6D9577;
    eax = memory<u32>(ebp);
    word10 = 1;
    word14 = eax;
    ecx = edi;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_6D9520 + 0x3E);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at6D9577;
    ecx = memory<u32>(edi);
    edx = memory<u32>(ebp + 4);
    eax = memory<u32>(edi + 4);
    word10 = ecx;
    word14 = edx;
    word18 = eax;
    enter(c, entry - 0x18, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_6D9520 + 0x54);  // _memcpy
at6D9577:
    ecx = memory<u32>(ebp + 8);
    setLow(edx, part<u8>(arg5, 0));
    memory<u32>(edi + 8) = ecx;
    edi = wordC;
    memory<u8>(esi + 0x18) = u8(u8(edx));
    memory<u8>(esi + 0x19) = u8(0);
    eax = esi;
    esi = word8;
    ebp = word4;
    c.esp = entry + 0x18; return;
}

// 6DFD20
s32 SensorCategory_SurfaceShip() {
    return 1;
}

// 6DFD30
s32 function_6DFD30() {
    return 0;
}

// 6DFD50
SubmarineUnit* function_6DFD50(SubmarineUnit* self) {
    return self;
}

// 6DFD60
float UnitInstance_GetHullHeading(Battleship* self) {
    return self->field_1050;
}

// ---- functions whose arguments come in registers
void enter_6D3040(Cpu& c) { enterPrivate(c, 2, [&] { return AirFieldCollision_FillHitRecord(incoming<AirFieldCollision*>(c.ecx), incoming<Object_4*>(c.eax), incomingArgument<Object_7*>(c, 0), incomingArgument<Vector3f*>(c, 1)); }); }
void enter_6D3200(Cpu& c) { enterPrivate(c, 1, [&] { return AirField_Update(incoming<AirField*>(c.ecx), incoming<s32>(c.edi), incomingArgument<float>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::unit_empty_hook), "lanec_shared", "unit_empty_hook", GAME_STDCALL(unit_empty_hook)},
    {EXE_ROW(fn::shared::unit_empty_hook_006d1e90), "lanec_shared", "unit_empty_hook_006d1e90", GAME_STDCALL(unit_empty_hook_006d1e90)},
    {EXE_ROW(fn::shared::unit_false_hook), "lanec_shared", "unit_false_hook", GAME_STDCALL(unit_false_hook)},
    {EXE_ROW(fn::shared::Unit_VSlot1D4_ReturnZero), "lanec_shared", "Unit_VSlot1D4_ReturnZero", GAME_STDCALL(Unit_VSlot1D4_ReturnZero)},
    {EXE_ROW(fn::shared::ShipUnit_IsAliveAndActive_vt124), "lanec_shared", "ShipUnit_IsAliveAndActive_vt124", GAME_MEMBER(ShipUnit_IsAliveAndActive_vt124)},
    {EXE_ROW(fn::shared::UnitTick_NoOpFloat), "lanec_shared", "UnitTick_NoOpFloat", GAME_STDCALL(UnitTick_NoOpFloat)},
    {EXE_ROW(fn::shared::function_6D1F80), "lanec_shared", "function_6D1F80", GAME_STDCALL(function_6D1F80)},
    {EXE_ROW(fn::shared::Unit_VSlot1EC_Noop), "lanec_shared", "Unit_VSlot1EC_Noop", GAME_STDCALL(Unit_VSlot1EC_Noop)},
    {EXE_ROW(fn::shared::Unit_ShowsOnMinimap_True), "lanec_shared", "Unit_ShowsOnMinimap_True", GAME_STDCALL(Unit_ShowsOnMinimap_True)},
    {EXE_ROW(fn::shared::AirField_GetHeading), "lanec_shared", "AirField_GetHeading", GAME_MEMBER(AirField_GetHeading)},
    {EXE_ROW(fn::shared::AirField_GetWorldPosition), "lanec_shared", "AirField_GetWorldPosition", GAME_MEMBER(AirField_GetWorldPosition)},
    {EXE_ROW(fn::shared::function_6D2EE0), "lanec_shared", "function_6D2EE0", GAME_MEMBER(function_6D2EE0)},
    {s32(game::exe::fn::planes::BSP_AirFieldCollision_FillHitRecord), "lanec_shared", "AirFieldCollision_FillHitRecord", enter_6D3040},
    {EXE_ROW(fn::shared::function_6D30F0), "lanec_shared", "function_6D30F0", GAME_STDCALL(function_6D30F0)},
    {EXE_ROW(fn::shared::function_6D3100), "lanec_shared", "function_6D3100", GAME_STDCALL(function_6D3100)},
    {s32(game::exe::fn::planes::BSP_AirField_Update), "lanec_shared", "AirField_Update", enter_6D3200},
    {EXE_ROW(fn::shared::AirFieldLockSingleton_Destruct), "lanec_shared", "AirFieldLockSingleton_Destruct", GAME_MEMBER(AirFieldLockSingleton_Destruct)},
    {EXE_ROW(fn::shared::NetEntityCreateMessage_VSlot18_ReturnZero), "lanec_shared", "NetEntityCreateMessage_VSlot18_ReturnZero", GAME_STDCALL(NetEntityCreateMessage_VSlot18_ReturnZero)},
    {EXE_ROW(fn::shared::function_6D7F80), "lanec_shared", "function_6D7F80", GAME_MEMBER(function_6D7F80)},
    {EXE_ROW(fn::menu::fn_6D8870), "lanec_shared", "function_6D8870", GAME_MEMBER(function_6D8870)},
    {s32(game::exe::fn::shared::fn_6D9520), "lanec_shared", "sub_6D9520", enter_6D9520},
    {EXE_ROW(fn::shared::SensorCategory_SurfaceShip), "lanec_shared", "SensorCategory_SurfaceShip", GAME_STDCALL(SensorCategory_SurfaceShip)},
    {EXE_ROW(fn::shared::function_6DFD30), "lanec_shared", "function_6DFD30", GAME_STDCALL(function_6DFD30)},
    {EXE_ROW(fn::shared::function_6DFD50), "lanec_shared", "function_6DFD50", GAME_MEMBER(function_6DFD50)},
    {EXE_ROW(fn::shared::UnitInstance_GetHullHeading), "lanec_shared", "UnitInstance_GetHullHeading", GAME_MEMBER(UnitInstance_GetHullHeading)},
};
extern "C" const x32::Fn k3a_006D8870 = GAME_MEMBER(function_6D8870); extern "C" void k3_006D8870(x32::Cpu& c) { k3a_006D8870(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_006D9520 = &::game::xshared6d1e90::enter_6D9520; extern "C" void k3_006D9520(x32::Cpu& c) { k3a_006D9520(c); }   // K3 direct target (batch 6: adapter of this module)
