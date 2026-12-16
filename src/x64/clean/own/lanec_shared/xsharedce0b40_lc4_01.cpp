// xsharedce0b40_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce0b40_lc4_calls.h"

namespace game::xsharedce0b40_lc4 {
namespace {
// CE0B40
s32 function_CE0B40() {
    return exe::GuiFrameBoxPool_Destroy(game::exe::var::data::data_F8C188);
}

// CE0B50
s32 function_CE0B50() {
    return exe::GuiAnimIconPool_Destroy(game::exe::var::data::data_F8C1D4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CE0B40), "lanec_shared", "function_CE0B40", GAME_STDCALL(function_CE0B40)},
    {EXE_ROW(fn::shared::fn_CE0B50), "lanec_shared", "function_CE0B50", GAME_STDCALL(function_CE0B50)},
};
const bool installed = install(rows);
}  // namespace
}
