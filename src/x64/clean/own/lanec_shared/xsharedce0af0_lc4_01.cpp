// xsharedce0af0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce0af0_lc4_calls.h"

namespace game::xsharedce0af0_lc4 {
namespace {
// CE0AF0
s32 function_CE0AF0() {
    return exe::GuiScrollbarPool_Destroy(game::exe::var::data::data_F8C004);
}

// CE0B00
s32 function_CE0B00() {
    return exe::GuiGridPool_Destroy(game::exe::var::data::data_F8C050);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CE0AF0), "lanec_shared", "function_CE0AF0", GAME_STDCALL(function_CE0AF0)},
    {EXE_ROW(fn::shared::fn_CE0B00), "lanec_shared", "function_CE0B00", GAME_STDCALL(function_CE0B00)},
};
const bool installed = install(rows);
}  // namespace
}
