// xscript6b8040e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6b8040e_calls.h"

namespace game::xscript6b8040e {
namespace {
// 6B8040
s32 LuaStack_ToIntegerLowWord(LuaStack* self, s32 arg1) {
    return s32(exe::lua_tonumber(self->field_4, arg1));
}

// 6B8060
s32 LuaStack_ToString(LuaStack* self, s32 arg1) {
    return exe::function_A67810(self->field_4, arg1, 0);
}

// 6B80A0
s32 LuaStack_ToUserdata(LuaStack* self, s32 arg1) {
    return exe::function_A67910(self->field_4, arg1);
}

x32::Rep rows[] = {
    {0x6B8040, "auto_script", "LuaStack_ToIntegerLowWord", GAME_MEMBER(LuaStack_ToIntegerLowWord)},
    {0x6B8060, "auto_script", "LuaStack_ToString", GAME_MEMBER(LuaStack_ToString)},
    {0x6B80A0, "auto_script", "LuaStack_ToUserdata", GAME_MEMBER(LuaStack_ToUserdata)},
};
const bool installed = install(rows);
}  // namespace
}
