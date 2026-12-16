// xscript88ba00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript88ba00e_calls.h"

namespace game::xscript88ba00e {
namespace {
// 88BA00
s32 lua_object_is_entity_or_vector3(LuaValue* self) {
    if (!exe::LuaValue_IsEntityHandle(self) && !exe::LuaObject_IsVector3Table(self)) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::lua_object_is_entity_or_vector3), "auto_script", "lua_object_is_entity_or_vector3", GAME_MEMBER(lua_object_is_entity_or_vector3)},
};
const bool installed = install(rows);
}  // namespace
}
