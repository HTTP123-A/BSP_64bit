// xships848590e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships848590e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships848590e {
namespace {
// 848590
void function_848590(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_8482F0(arg1, arg2, arg3, arg2, arg2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_848590), "auto_ships", "function_848590", GAME_CDECL(function_848590)},
};
extern "C" const x32::Fn k3a_00848590 = GAME_CDECL(function_848590); extern "C" void k3_00848590(x32::Cpu& c) { k3a_00848590(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
