// xscriptb672f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptb672f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscriptb672f0e {
namespace {
// B672F0
void LuaObject_SetLStringAtIndex(LuaObject* self, s32 arg1, Object_2* object) {
    exe::lua_checkstack(self->words->field_4, 2);
    const float x = float(arg1);
    exe::function_A679D0(self->words->field_4, lowWord(x), highWord(x));
    const s32 value_0 = object->field_0;
    s32 value_4 = object->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_108FF2C;
    exe::function_A67A10(self->words->field_4, value_4, value_0);
    exe::function_A67E10(self->words->field_4, self->index);
}

// B673A0
void LuaObject_SetBoolean(LuaObject* self, Object_4* string8, s32 value) {
    exe::lua_checkstack(self->words->field_4, 2);
    const s32 value_0 = string8->field_0;
    s32 value_4 = string8->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_108FF2C;
    exe::function_A67A10(self->words->field_4, value_4, value_0);
    exe::function_A67BC0(self->words->field_4, u8(value));
    exe::function_A67E10(self->words->field_4, self->index);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::luaObject::setLStringAtIndex), "auto_script", "LuaObject_SetLStringAtIndex", GAME_MEMBER(LuaObject_SetLStringAtIndex)},
    {EXE_ROW(fn::lua::setBool), "auto_script", "LuaObject_SetBoolean", GAME_MEMBER(LuaObject_SetBoolean)},
};
extern "C" const x32::Fn k3a_00B672F0 = GAME_MEMBER(LuaObject_SetLStringAtIndex); extern "C" void k3_00B672F0(x32::Cpu& c) { k3a_00B672F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B673A0 = GAME_MEMBER(LuaObject_SetBoolean); extern "C" void k3_00B673A0(x32::Cpu& c) { k3a_00B673A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
