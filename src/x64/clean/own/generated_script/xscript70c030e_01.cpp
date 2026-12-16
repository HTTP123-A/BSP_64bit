// xscript70c030e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript70c030e_calls.h"

namespace game::xscript70c030e {
namespace {
// 70C030
s32 FlakBulletClass_ReadLuaFields(FlakBulletClass* self, LuaObject* luaObject) {
    exe::BulletClass_ReadLuaFields(self, luaObject);
    self->field_D4 = 0;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    const s32 integer = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_MinRange));
    self->field_58 = float(integer);
    return exe::LuaObject_Destruct(&luaObject2, integer);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::FlakBulletClass_ReadLuaFields), "auto_script", "FlakBulletClass_ReadLuaFields", GAME_MEMBER(FlakBulletClass_ReadLuaFields)},
};
const bool installed = install(rows);
}  // namespace
}
