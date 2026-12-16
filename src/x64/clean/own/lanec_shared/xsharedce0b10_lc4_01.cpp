// xsharedce0b10_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce0b10_lc4_calls.h"

namespace game::xsharedce0b10_lc4 {
namespace {
// CE0B10
s32 function_CE0B10() {
    return exe::GuiModelPool_Destroy(game::exe::var::data::data_F8C09C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CE0B10), "lanec_shared", "function_CE0B10", GAME_STDCALL(function_CE0B10)},
};
const bool installed = install(rows);
}  // namespace
}
