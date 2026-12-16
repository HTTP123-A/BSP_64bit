// xships748fe0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships748fe0e_calls.h"

namespace game::xships748fe0e {
namespace {
// 748FE0
s32 function_748FE0() {
    return 27;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::function_748FE0), "auto_ships", "function_748FE0", GAME_STDCALL(function_748FE0)},
};
const bool installed = install(rows);
}  // namespace
}
