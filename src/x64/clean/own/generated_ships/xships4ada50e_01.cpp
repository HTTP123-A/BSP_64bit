// xships4ada50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships4ada50e_calls.h"

namespace game::xships4ada50e {
namespace {
// 4ADA50
s32 function_4ADA50(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::function_4AD5E0(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::function_4ADA50), "auto_ships", "function_4ADA50", GAME_STDCALL(function_4ADA50)},
};
const bool installed = install(rows);
}  // namespace
}
