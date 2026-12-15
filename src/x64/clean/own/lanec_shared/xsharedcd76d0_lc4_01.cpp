// xsharedcd76d0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd76d0_lc4_calls.h"

namespace game::xsharedcd76d0_lc4 {
namespace {
// CD76D0
s32 function_CD76D0() {
    exe::GuiClipBoxPool_Construct(0xF8C13Cu);
    return exe::function_BF6FF5(kFunction_CE0B30);
}

x32::Rep rows[] = {
    {0xCD76D0, "lanec_shared", "function_CD76D0", GAME_STDCALL(function_CD76D0)},
};
const bool installed = install(rows);
}  // namespace
}
