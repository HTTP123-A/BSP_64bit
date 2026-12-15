// xscript888d20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript888d20e_calls.h"

namespace game::xscript888d20e {
namespace {
// 888D20
s32 LuaTable_GetPtrField(LuaTable* self) {
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    const s32 toUserdata = exe::LuaObject_ToUserdata(exe::LuaObject_GetByName(self, &luaObject, kText_Ptr));
    exe::LuaObject_Destruct(&luaObject, toUserdata);
    return toUserdata;
}

// 889560
void function_889560(s32 arg1, u32) {
    exe::free(arg1);
}

// 889610
void owned_block_release(s32* self) {
    const s32 value = *self;
    if (value != 0) {
        exe::free(value);
        *self = 0;
    }
}

x32::Rep rows[] = {
    {0x888D20, "auto_script", "LuaTable_GetPtrField", GAME_MEMBER(LuaTable_GetPtrField)},
    {0x889560, "auto_script", "function_889560", GAME_STDCALL(function_889560)},
    {0x889610, "auto_script", "owned_block_release", GAME_MEMBER(owned_block_release)},
};
const bool installed = install(rows);
}  // namespace
}
