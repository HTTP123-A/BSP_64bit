// xsharedcd8620_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd8620_lc4_calls.h"

namespace game::xsharedcd8620_lc4 {
namespace {
// CD8620
s32 function_CD8620() {
    exe::Mit_PoolAllocator_404_32_Construct(game::exe::var::scene::backValue4);
    return exe::function_BF6FF5(kFunction_CE0F30);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD8620), "lanec_shared", "function_CD8620", GAME_STDCALL(function_CD8620)},
};
const bool installed = install(rows);
}  // namespace
}
