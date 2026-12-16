// xsharedce0b60_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce0b60_lc4_calls.h"

namespace game::xsharedce0b60_lc4 {
namespace {
// CE0B60
s32 function_CE0B60() {
    return exe::BushGroupModelPool_Destroy(game::exe::var::bushGroupModelPool::pool);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CE0B60), "lanec_shared", "function_CE0B60", GAME_STDCALL(function_CE0B60)},
};
const bool installed = install(rows);
}  // namespace
}
