// xsharedcd8890_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd8890_lc4_calls.h"

namespace game::xsharedcd8890_lc4 {
namespace {
// CD8890
s32 function_CD8890() {
    exe::RandomState_Seed(game::exe::var::ocean::randomState, 4357);
    return exe::function_BF6FF5(kFunction_CE0F70);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD8890), "lanec_shared", "function_CD8890", GAME_STDCALL(function_CD8890)},
};
const bool installed = install(rows);
}  // namespace
}
