// xsharedce0ab0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce0ab0_lc4_calls.h"

namespace game::xsharedce0ab0_lc4 {
namespace {
// CE0AB0
s32 function_CE0AB0() {
    return exe::GuiSectionPool_Destroy(game::exe::var::data::data_F8BEAC);
}

// CE0AC0
s32 function_CE0AC0() {
    return exe::GuiLinePool_Destroy(game::exe::var::menu::deleteLineValue);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CE0AB0), "lanec_shared", "function_CE0AB0", GAME_STDCALL(function_CE0AB0)},
    {EXE_ROW(fn::shared::fn_CE0AC0), "lanec_shared", "function_CE0AC0", GAME_STDCALL(function_CE0AC0)},
};
const bool installed = install(rows);
}  // namespace
}
