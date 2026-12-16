// xscriptb662f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptb662f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscriptb662f0e {
namespace {
// B662F0
u8 LuaReference_GetBooleanOrDefault(LuaReference* self, s32 arg1) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0 && value_4 == 2 && exe::function_A675A0(self->field_0->field_4, self->field_8) == 1) {
        return exe::function_A677E0(self->field_0->field_4, self->field_8) != 0;
    }
    return u8(arg1);
}

// B66330
float LuaReference_GetFloatOrDefault(LuaReference* self, float fallback) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0 && value_4 == 2 && exe::function_A675A0(self->field_0->field_4, self->field_8) == 3) {
        return exe::lua_tonumber(self->field_0->field_4, self->field_8);
    }
    return fallback;
}

// B66380
s32 LuaReference_GetIntegerOrDefault(LuaReference* self, s32 fallback) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0 && value_4 == 2 && exe::function_A675A0(self->field_0->field_4, self->field_8) == 3) {
        return s32(exe::lua_tonumber(self->field_0->field_4, self->field_8));
    }
    return fallback;
}

// B66420
bool LuaObject_IsUnbound(Object_3* object) {
    return object->field_4 == 0;
}

// B667D0
void LuaFundamentals_DestroySingletonBase(LuaFundamentals* self) {
    g_108FF1C = 0;
    self->vtable00 = kText_A;
}

// B66B80
LuaFundamentals* LuaFundamentals_ScalarDeletingDestructor(LuaFundamentals* self, u32 arg1) {
    self->vtable00 = kTable_LuaFundamentals;
    const s32 value_4 = self->field_4;
    if (value_4 != 0) {
        exe::free(value_4);
        self->field_4 = 0;
    }
    g_108FF1C = 0;
    self->vtable00 = kText_A;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaReference_GetBooleanOrDefault), "auto_script", "LuaReference_GetBooleanOrDefault", GAME_MEMBER(LuaReference_GetBooleanOrDefault)},
    {EXE_ROW(fn::luaReference::getFloatOrDefault), "auto_script", "LuaReference_GetFloatOrDefault", GAME_MEMBER(LuaReference_GetFloatOrDefault)},
    {EXE_ROW(fn::luaReference::getIntegerOrDefault), "auto_script", "LuaReference_GetIntegerOrDefault", GAME_MEMBER(LuaReference_GetIntegerOrDefault)},
    {EXE_ROW(fn::mission::pairsOver), "auto_script", "LuaObject_IsUnbound", GAME_STDCALL(LuaObject_IsUnbound)},
    {EXE_ROW(fn::script::LuaFundamentals_DestroySingletonBase), "auto_script", "LuaFundamentals_DestroySingletonBase", GAME_MEMBER(LuaFundamentals_DestroySingletonBase)},
    {EXE_ROW(fn::script::LuaFundamentals_ScalarDeletingDestructor), "auto_script", "LuaFundamentals_ScalarDeletingDestructor", GAME_MEMBER(LuaFundamentals_ScalarDeletingDestructor)},
};
extern "C" const x32::Fn k3a_00B662F0 = GAME_MEMBER(LuaReference_GetBooleanOrDefault); extern "C" void k3_00B662F0(x32::Cpu& c) { k3a_00B662F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B66330 = GAME_MEMBER(LuaReference_GetFloatOrDefault); extern "C" void k3_00B66330(x32::Cpu& c) { k3a_00B66330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B66380 = GAME_MEMBER(LuaReference_GetIntegerOrDefault); extern "C" void k3_00B66380(x32::Cpu& c) { k3a_00B66380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B66420 = GAME_STDCALL(LuaObject_IsUnbound); extern "C" void k3_00B66420(x32::Cpu& c) { k3a_00B66420(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
