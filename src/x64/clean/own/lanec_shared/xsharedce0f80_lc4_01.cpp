// xsharedce0f80_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce0f80_lc4_calls.h"

namespace game::xsharedce0f80_lc4 {
namespace {
// CE0F80
void function_CE0F80() {

}

// CE0FD0
s32 function_CE0FD0() {
    return exe::WaterdropsPool_Destroy(game::exe::var::data::data_10909BC);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CE0F80), "lanec_shared", "function_CE0F80", GAME_STDCALL(function_CE0F80)},
    {EXE_ROW(fn::shared::fn_CE0FD0), "lanec_shared", "function_CE0FD0", GAME_STDCALL(function_CE0FD0)},
};
const bool installed = install(rows);
}  // namespace
}
