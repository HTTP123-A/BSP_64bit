// xsharedcd77d0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd77d0_lc4_calls.h"

namespace game::xsharedcd77d0_lc4 {
namespace {
// CD77D0
s32 function_CD77D0() {
    exe::BushGroupModelPool_Construct(game::exe::var::bushGroupModelPool::pool);
    return exe::function_BF6FF5(kFunction_CE0B60);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD77D0), "lanec_shared", "function_CD77D0", GAME_STDCALL(function_CD77D0)},
};
const bool installed = install(rows);
}  // namespace
}
