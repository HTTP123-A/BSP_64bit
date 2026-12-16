// xsharedcd8990_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd8990_lc4_calls.h"

namespace game::xsharedcd8990_lc4 {
namespace {
// CD8990
s32 function_CD8990() {
    exe::WaterdropsPool_Construct(game::exe::var::data::data_10909BC);
    return exe::function_BF6FF5(kFunction_CE0FD0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD8990), "lanec_shared", "function_CD8990", GAME_STDCALL(function_CD8990)},
};
const bool installed = install(rows);
}  // namespace
}
