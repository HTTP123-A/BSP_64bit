// xsharedcd88b0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd88b0_lc4_calls.h"

namespace game::xsharedcd88b0_lc4 {
namespace {
// CD88B0
s32 function_CD88B0() {
    exe::RandomState_Seed(game::exe::var::ocean::dustRandomState, 4357);
    return exe::function_BF6FF5(kFunction_CE0F80);
}

// CD88F0
s32 function_CD88F0() {
    g_10904E8 = exe::PooledStringList_AllocateSentinel();
    g_10904EC = 0;
    return exe::function_BF6FF5(kFunction_CE0FA0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD88B0), "lanec_shared", "function_CD88B0", GAME_STDCALL(function_CD88B0)},
    {EXE_ROW(fn::shared::function_CD88F0), "lanec_shared", "function_CD88F0", GAME_STDCALL(function_CD88F0)},
};
const bool installed = install(rows);
}  // namespace
}
