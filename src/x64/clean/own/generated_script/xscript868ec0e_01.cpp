// xscript868ec0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript868ec0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript868ec0e {
namespace {
// 868EC0
void EffectRumble_ReadLuaBase(EffectSplash* self, LuaObject* luaObject) {
    exe::EffectComponent_ReadLuaBase(self, luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    const s32 integer = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_PowerType));
    self->field_20 = integer;
    exe::LuaObject_Destruct(&luaObject2, integer);
    self->field_24 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_TimeTotal));
    exe::LuaObject_Destruct(&luaObject2, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    self->field_28 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_Radius));
    exe::LuaObject_Destruct(&luaObject3, 0);
}

// 869010
s32 ConstantForceEventDefinition_Create(EffectConstRumble* self, s32 arg1) {
    auto* allocate2 = as<ConstantForceEvent>(allocate(32u));
    if (!allocate2) return 0;
    return exe::ConstantForceEvent_Construct(allocate2, self, arg1);
}

// 869080
s32 EffectSlopeRumble_ReadLua(EffectSlopeRumble* self, LuaObject* luaObject) {
    exe::EffectRumble_ReadLuaBase(self, luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    self->field_2C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_StartMagnitude));
    return exe::LuaObject_Destruct(&luaObject2, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_EffectRumble_ReadLuaBase), "auto_script", "EffectRumble_ReadLuaBase", GAME_MEMBER(EffectRumble_ReadLuaBase)},
    {EXE_ROW(fn::script::ConstantForceEventDefinition_Create), "auto_script", "ConstantForceEventDefinition_Create", GAME_MEMBER(ConstantForceEventDefinition_Create)},
    {EXE_ROW(fn::script::EffectSlopeRumble_ReadLua), "auto_script", "EffectSlopeRumble_ReadLua", GAME_MEMBER(EffectSlopeRumble_ReadLua)},
};
extern "C" const x32::Fn k3a_00868EC0 = GAME_MEMBER(EffectRumble_ReadLuaBase); extern "C" void k3_00868EC0(x32::Cpu& c) { k3a_00868EC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
