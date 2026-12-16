// xsharedcd87a0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd87a0_lc4_calls.h"

namespace game::xsharedcd87a0_lc4 {
namespace {
// CD87A0
s32 function_CD87A0() {
    return exe::function_BF6FF5(kFunction_CE0F50);
}

// CD8860
s32 function_CD8860() {
    return exe::function_BF6FF5(kFunction_CE0F60);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD87A0), "lanec_shared", "function_CD87A0", GAME_STDCALL(function_CD87A0)},
    {EXE_ROW(fn::shared::function_CD8860), "lanec_shared", "function_CD8860", GAME_STDCALL(function_CD8860)},
};
const bool installed = install(rows);
}  // namespace
}
