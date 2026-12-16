// xsharedcd9220_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd9220_lc4_calls.h"

namespace game::xsharedcd9220_lc4 {
namespace {
// CD9220
s32 function_CD9220() {
    return exe::Mit_PoolAllocator_36_128_DestroyGlobal();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CD9220), "lanec_shared", "function_CD9220", GAME_STDCALL(function_CD9220)},
};
const bool installed = install(rows);
}  // namespace
}
