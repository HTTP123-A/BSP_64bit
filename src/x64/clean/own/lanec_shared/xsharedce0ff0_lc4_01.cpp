// xsharedce0ff0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce0ff0_lc4_calls.h"

namespace game::xsharedce0ff0_lc4 {
namespace {
// CE0FF0
s32 function_CE0FF0() {
    return exe::CloudPlaneModelPool_Destroy(0x1090A2Cu);
}

// CE1000
s32 function_CE1000() {
    return exe::LightningModelPool_Destroy(0x1090A68u);
}

x32::Rep rows[] = {
    {0xCE0FF0, "lanec_shared", "function_CE0FF0", GAME_STDCALL(function_CE0FF0)},
    {0xCE1000, "lanec_shared", "function_CE1000", GAME_STDCALL(function_CE1000)},
};
const bool installed = install(rows);
}  // namespace
}
