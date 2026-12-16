// xscript869160e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript869160e_calls.h"

namespace game::xscript869160e {
namespace {
// 869160
s32 EffectSquareRumble_ReadLua(EffectSquareRumble* self, LuaObject* luaObject) {
    exe::EffectRumble_ReadLuaBase(self, luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    const bool boolean = exe::LuaObject_GetBoolean(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_MaxStart));
    self->field_2C = boolean;
    exe::LuaObject_Destruct(&luaObject2, boolean);
    self->field_30 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_MinMagnitude));
    exe::LuaObject_Destruct(&luaObject2, 0);
    self->field_34 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_MaxMagnitude));
    exe::LuaObject_Destruct(&luaObject2, 0);
    self->field_38 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_MinTime));
    exe::LuaObject_Destruct(&luaObject2, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    self->field_3C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_MaxTime));
    return exe::LuaObject_Destruct(&luaObject3, 0);
}

// 8694C0
s32 EffectSplash_ReadLua(EffectSplash* self, LuaObject* luaObject) {
    exe::EffectComponent_ReadLuaBase(self, luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    self->field_20 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Radius), 1.0f);
    exe::LuaObject_Destruct(&luaObject2, 0);
    self->field_24 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Amplitude), s32(floatBits(0.1f)));
    exe::LuaObject_Destruct(&luaObject2, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    self->field_28 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_Speed), 1.0f);
    return exe::LuaObject_Destruct(&luaObject3, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::EffectSquareRumble_ReadLua), "auto_script", "EffectSquareRumble_ReadLua", GAME_MEMBER(EffectSquareRumble_ReadLua)},
    {EXE_ROW(fn::script::EffectSplash_ReadLua), "auto_script", "EffectSplash_ReadLua", GAME_MEMBER(EffectSplash_ReadLua)},
};
const bool installed = install(rows);
}  // namespace
}
