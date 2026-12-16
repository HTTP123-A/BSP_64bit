// xsharedcd89f0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd89f0_lc4_calls.h"

namespace game::xsharedcd89f0_lc4 {
namespace {
// CD89F0
s32 function_CD89F0() {
    exe::LightningModelPool_Construct(game::exe::var::data::data_1090A68);
    return exe::function_BF6FF5(kFunction_CE1000);
}

// CD8A10
s32 function_CD8A10() {
    exe::RandomState_Seed(game::exe::var::data::data_E14748, 4357);
    return exe::function_BF6FF5(kFunction_CE1010);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD89F0), "lanec_shared", "function_CD89F0", GAME_STDCALL(function_CD89F0)},
    {EXE_ROW(fn::shared::function_CD8A10), "lanec_shared", "function_CD8A10", GAME_STDCALL(function_CD8A10)},
};
const bool installed = install(rows);
}  // namespace
}
