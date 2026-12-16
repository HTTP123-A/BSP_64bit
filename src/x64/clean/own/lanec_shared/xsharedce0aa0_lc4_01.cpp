// xsharedce0aa0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce0aa0_lc4_calls.h"

namespace game::xsharedce0aa0_lc4 {
namespace {
// CE0AA0
s32 function_CE0AA0() {
    return exe::GuiCurvePool_Destroy(game::exe::var::data::data_F8BE5C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CE0AA0), "lanec_shared", "function_CE0AA0", GAME_STDCALL(function_CE0AA0)},
};
const bool installed = install(rows);
}  // namespace
}
