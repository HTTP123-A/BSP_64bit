// xscript95ca70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript95ca70e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript95ca70e {
namespace {
// 95CA70
void VehicleClassRegistry_ClearLuaClassTables() {
    struct { Object_1 part; u8 rest[16]; } local_{};
    Object_1& local = local_.part;
    local.field_4.address = 0;
    local.field_8 = 0;
    local.field_C = 0;
    exe::LuaObject_Destruct(&local.field_50, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(advance(g_E188A8.get(), 6668), &local.field_50), &local.field_28, kText_VehicleClass));
    exe::LuaObject_Construct(&local.field_14);
    exe::LuaObject_Construct(&local.field_3C);
    exe::LuaObject_IterateFirst(&local.field_28, &local.field_14, &local.field_3C);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    while (!exe::LuaObject_IsUnbound(&local.field_14)) {
        const bool isBoolean = exe::LuaObject_IsBoolean(exe::LuaObject_GetByName(&local.field_3C, &luaObject, kText_Got));
        exe::LuaObject_Destruct(&luaObject, isBoolean);
        if (!isBoolean) {
            local.field_10 = exe::LuaObject_GetInteger(&local.field_14);
            exe::function_442190(&local, &local.field_10);
        }
        exe::LuaObject_IterateNext(&local.field_28, &local.field_14, &local.field_3C);
    }
    auto* result = exe::function_415450(&local);
    u32 value = 0u;
    u32 local2[11]{};
    while (value < addressOf(result)) {
        auto* child_4 = local.field_4.get();
        checked::checkIndex<4>(&local, value);
        exe::String_FormatBuffer2A(local2, kText_VehicleClass_d_nil, *advance(child_4, s32(value * 4u)));
        exe::LuaMachine_RunString(g_E188A8->field_1A08->luaMachine_4, local2, 0, 0, 2);
        ++value;
        result = exe::function_415450(&local);
    }
    exe::LuaObject_Destruct(&local.field_28, exe::LuaObject_Destruct(&local.field_14, exe::LuaObject_Destruct(&local.field_3C, result)));
    auto* child_42 = local.field_4.get();
    if (child_42) exe::free(child_42);
}

// 95D510
void function_95D510(Object_5* self, u32, s32 arg2, u32 arg3, Object_6* object) {
    struct { Object_8 part; u8 rest[4]; } local_{};
    Object_8& local = local_.part;
    local.field_18.address = addressOf(self);
    exe::function_958F70(&local, object);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_4) / 20;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 20;
            value3 = value4;
        }
        if (u32(s32(maxItems(20)) - value3) < arg3) exe::function_747800();
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 20;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const u32 value7 = (value_8 - arg2) / 20;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 20;
                const s32 value9 = value_8 - value8;
                self->field_8 = exe::function_95D390(self, value9, value_8, value_8);
                exe::function_95A700(arg2, value9, value_8);
                exe::function_959120(arg2, value8 + arg2, &local);
            }
            else {
                const s32 value10 = arg3 * 20;
                exe::function_95D390(self, arg2, value_8, value10 + arg2);
                const s32 value_82 = self->field_8;
                const s32 value11 = (value_82 - arg2) / 20;
                exe::function_95C0F0(self, value_82, s32(arg3) - value11, &local);
                self->field_8 += value10;
                exe::function_959120(arg2, self->field_8 - value10, &local);
            }
        }
        else {
            const s32 value12 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(20)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
            s32 value13{};
            if (value_4 == 0) {
                value13 = 0;
            }
            else {
                const s32 value14 = (self->field_8 - value_4) / 20;
                value13 = value14;
            }
            if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_9525D0(self) + s32(arg3));
            }
            const s32 result = exe::function_744700(bad_alloc_std);
            const s32 value_42 = self->field_4;
            local.field_14 = 0;
            const s32 result2 = exe::function_95C0F0(self, exe::uninitialized_copy_14(value_42, arg2, result, self, result, at<s32>(&local, 20)), arg3, &local);
            const s32 value_83 = self->field_8;
            local.field_14 = 0;
            exe::uninitialized_copy_14(arg2, value_83, result2, self, result2, at<s32>(&local, 20));
            const s32 value_43 = self->field_4;
            s32 value15{};
            if (value_43 == 0) {
                value15 = 0;
            }
            else {
                const s32 value16 = (self->field_8 - value_43) / 20;
                value15 = value16;
            }
            const s32 value17 = s32(arg3) + value15;
            if (value_43 != 0) {
                exe::function_7480A0(value_43, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C = result + s32(addressOf(bad_alloc_std)) * 20;
            self->field_8 = result + value17 * 20;
            self->field_4 = result;
        }
    }
    local.field_8.destroy();
}

// 95D850
void function_95D850(Object_5* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, char* to, s32 arg6) {
    Object_6& local2 = argumentObject<Object_6>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_8 - value_4) / 20;
        value = value2;
    }
    if (value >= arg1) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            const u32 value3 = (value_8 - value_4) / 20;
            if (arg1 < value3) {
                checked::checkIteratorRange(u32(value_4), u32(value_8));
                const s32 value_42 = self->field_4;
                checked::checkIteratorRange(u32(value_42), at<u32>(self, 8));
                const s32 value4 = s32(u32(value_42) + arg1 * 20u);
                Object_10 local{};
                local.field_4 = value_42;
                checked::checkIteratorPoint(self, u32(value4));
                exe::function_95C090(self, &local, self, value4, self, value_8);
            }
        }
    }
    else {
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 20;
            value5 = value6;
        }
        const s32 value_82 = self->field_8;
        checked::checkIteratorRange(u32(value_4), u32(value_82));
        exe::function_95D510(self, self, value_82, s32(arg1) - value5, &local2);
    }
    local2.field_8.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_VehicleClassRegistry_ClearLuaClassTables), "auto_script", "VehicleClassRegistry_ClearLuaClassTables", GAME_STDCALL(VehicleClassRegistry_ClearLuaClassTables)},
    {EXE_ROW(fn::script::fn_95D510), "auto_script", "function_95D510", GAME_MEMBER(function_95D510)},
    {EXE_ROW(fn::script::fn_95D850), "auto_script", "function_95D850", GAME_MEMBER(function_95D850)},
};
extern "C" const x32::Fn k3a_0095CA70 = GAME_STDCALL(VehicleClassRegistry_ClearLuaClassTables); extern "C" void k3_0095CA70(x32::Cpu& c) { k3a_0095CA70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095D510 = GAME_MEMBER(function_95D510); extern "C" void k3_0095D510(x32::Cpu& c) { k3a_0095D510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095D850 = GAME_MEMBER(function_95D850); extern "C" void k3_0095D850(x32::Cpu& c) { k3a_0095D850(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
