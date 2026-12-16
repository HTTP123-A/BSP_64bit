// xsharedcd83e0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd83e0_lc4_calls.h"

namespace game::xsharedcd83e0_lc4 {
namespace {
// CD83E0
s32 function_CD83E0() {
    return exe::function_BF6FF5(kFunction_CE0EE0);
}

// CD83F0
s32 function_CD83F0() {
    exe::Mit_PoolAllocator_480_32_Construct(game::exe::var::data::data_10902A8);
    return exe::function_BF6FF5(kFunction_CE0EF0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD83E0), "lanec_shared", "function_CD83E0", GAME_STDCALL(function_CD83E0)},
    {EXE_ROW(fn::shared::function_CD83F0), "lanec_shared", "function_CD83F0", GAME_STDCALL(function_CD83F0)},
};
const bool installed = install(rows);
}  // namespace
}
