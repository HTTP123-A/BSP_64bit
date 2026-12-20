// xweapons72d7e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xweapons72d7e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons72d7e0e {
namespace {
// 72D7E0
void GunBase_InitDevice(TurningGunBase* self) {
    exe::DeviceEntity_PlaceInWorldLua(self);
    const s32 value_78 = self->field_3F4->field_78;
    if (value_78 <= 0) {
        self->field_3F0 = self->field_3C;
        return;
    }
    exe::NativeVector14_Resize(&self->field_3A8, value_78);
    exe::Gun_SelectFireMode(self, 0, 1);
    self->field_3F0 = self->field_3C;
}

// 72DC20
void function_72DC20() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 72DC90
void function_72DC90() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 72E430
void function_72E430(Object_6* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Object_7& local = argumentObject<Object_7>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_8 - value_4) / 20;
        value = value2;
    }
    if (value < arg1) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 20;
            value3 = value4;
        }
        const s32 value_8 = self->field_8;
        checked::checkIteratorRange(value_4, value_8);
        exe::STL_Vector_InsertN(self, self, value_8, s32(arg1) - value3, &local);
        return;
    }
    if (value_4 != 0) {
        const s32 value_82 = self->field_8;
        const u32 value5 = (value_82 - value_4) / 20;
        if (arg1 < value5) {
            checked::checkIteratorRange(value_4, value_82);
            const s32 value_42 = self->field_4;
            checked::checkIteratorRange(value_42, self->field_8);
            const s32 value6 = value_42 + s32(arg1 * 20);
            local.field_4 = value_42;
            checked::checkIteratorPoint(self, value6);
            exe::function_72D730(self, &local, self, value6, self, value_82);
        }
    }
}

// 7323E0
// to polish: 5 places without a name
void GunClassEffectRecord_Destruct(GunClassEffectRecord* self) {
    self->field_0 = kText_D;
    auto* pointEffect_38 = self->pointEffect_38.get();
    const s32 global_CE2220 = g_CE2220;
    if (pointEffect_38) {
        exe::PointEffect_StopChildren(pointEffect_38);
        pointEffect_38->field_9 = 1;
        auto* pointEffect_382 = self->pointEffect_38.get();
        if (pointEffect_382) {
            if (call<s32>(u32(global_CE2220), 0, {&pointEffect_382->field_4}) == 0) callVirtual(pointEffect_382, 0);
            self->pointEffect_38.address = 0;
        }
        self->pointEffect_38.address = 0;
    }
    auto* child_4 = self->field_3C.field_4.get();
    auto* object = &self->field_3C;
    u32 local[2]{};
    exe::function_441E50(object, local, object, *child_4, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* pointEffect_383 = self->pointEffect_38.get();
    if (pointEffect_383) {
        if (call<s32>(u32(global_CE2220), 0, {&pointEffect_383->field_4}) == 0) callVirtual(pointEffect_383, 0);
        self->pointEffect_38.address = 0;
    }
    auto* child_34 = self->field_34.get();
    if (child_34) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_34, 4)}) == 0) callVirtual(child_34, 0);
        self->field_34.address = 0;
    }
    auto* child_18 = self->field_18.get();
    if (child_18) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_18, 4)}) == 0) callVirtual(child_18, 0);
        self->field_18.address = 0;
    }
    auto* child_14 = self->field_14.get();
    if (child_14) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_14, 4)}) == 0) callVirtual(child_14, 0);
        self->field_14.address = 0;
    }
    auto* child_10 = self->field_10.get();
    if (child_10) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_10, 4)}) == 0) callVirtual(child_10, 0);
        self->field_10.address = 0;
    }
    auto* child_C = self->field_C.get();
    if (child_C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_C, 4)}) == 0) callVirtual(child_C, 0);
        self->field_C.address = 0;
    }
}

// 732560
Object_16* GunClass_CopyMuzzleOffsets(Object_16* object, u32, s32 i, u32, s32 arg5, s32 arg6, MSVC* msvc) {
    for (; i != arg5; i += 12) exe::MSVC_Vector12_PushBack(msvc, i);
    object->msvc_4.address = addressOf(msvc);
    object->field_0 = arg6;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::gun::init), "auto_weapons", "GunBase_InitDevice", GAME_MEMBER(GunBase_InitDevice)},
    {EXE_ROW(fn::weapons::function_72DC20), "auto_weapons", "function_72DC20", GAME_STDCALL(function_72DC20)},
    {EXE_ROW(fn::weapons::fn_72DC90), "auto_weapons", "function_72DC90", GAME_STDCALL(function_72DC90)},
    {EXE_ROW(fn::weapons::fn_72E430), "auto_weapons", "function_72E430", GAME_MEMBER(function_72E430)},
    {EXE_ROW(fn::weapons::GunClassEffectRecord_Destruct), "auto_weapons", "GunClassEffectRecord_Destruct", GAME_MEMBER(GunClassEffectRecord_Destruct)},
    {EXE_ROW(fn::weapons::BSP_GunClass_CopyMuzzleOffsets), "auto_weapons", "GunClass_CopyMuzzleOffsets", GAME_CDECL(GunClass_CopyMuzzleOffsets)},
};
extern "C" const x32::Fn k3a_0072D7E0 = GAME_MEMBER(GunBase_InitDevice); extern "C" void k3_0072D7E0(x32::Cpu& c) { k3a_0072D7E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0072DC90 = GAME_STDCALL(function_72DC90); extern "C" void k3_0072DC90(x32::Cpu& c) { k3a_0072DC90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0072E430 = GAME_MEMBER(function_72E430); extern "C" void k3_0072E430(x32::Cpu& c) { k3a_0072E430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00732560 = GAME_CDECL(GunClass_CopyMuzzleOffsets); extern "C" void k3_00732560(x32::Cpu& c) { k3a_00732560(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
