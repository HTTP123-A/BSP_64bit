// xsharedcd89b0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd89b0_lc4_calls.h"

namespace game::xsharedcd89b0_lc4 {
namespace {
// CD89B0
s32 function_CD89B0() {
    exe::CloudRenderModelPool_Construct(game::exe::var::data::data_10909F4);
    return exe::function_BF6FF5(kFunction_CE0FE0);
}

// CD89D0
s32 function_CD89D0() {
    exe::CloudPlaneModelPool_Construct(game::exe::var::data::data_1090A2C);
    return exe::function_BF6FF5(kFunction_CE0FF0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD89B0), "lanec_shared", "function_CD89B0", GAME_STDCALL(function_CD89B0)},
    {EXE_ROW(fn::shared::function_CD89D0), "lanec_shared", "function_CD89D0", GAME_STDCALL(function_CD89D0)},
};
const bool installed = install(rows);
}  // namespace
}
