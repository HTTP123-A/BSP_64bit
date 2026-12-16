// xscriptb65ef0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptb65ef0e_calls.h"

namespace game::xscriptb65ef0e {
namespace {
// B65EF0
s32 LuaStateOwner_DoBufferProtected(LuaStateOwner* self, s32 arg1, s32 arg2) {
    exe::function_A673D0(self->state);
    const s32 result = exe::function_A6A160(self->state, arg1, arg2, kText_DoBuffer);
    if (result == 0 && exe::function_A680E0(self->state, 0, -1, result) == 0) {
        exe::function_A673D0(self->state);
        return 0;
    }
    exe::function_A673D0(self->state);
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::runText), "auto_script", "LuaStateOwner_DoBufferProtected", GAME_MEMBER(LuaStateOwner_DoBufferProtected)},
};
const bool installed = install(rows);
}  // namespace
}
