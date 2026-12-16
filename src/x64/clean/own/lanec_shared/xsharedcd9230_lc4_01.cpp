// xsharedcd9230_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd9230_lc4_calls.h"

namespace game::xsharedcd9230_lc4 {
namespace {
// CD9230
s32 function_CD9230() {
    return call<s32>(imported(kImport_DeleteCriticalSection), 0, {game::exe::var::data::data_109ECD8});
}

// CD9250
s32 function_CD9250() {
    return exe::Mit_PoolAllocator_20_128_DestroyGlobal();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CD9230), "lanec_shared", "function_CD9230", GAME_STDCALL(function_CD9230)},
    {EXE_ROW(fn::shared::fn_CD9250), "lanec_shared", "function_CD9250", GAME_STDCALL(function_CD9250)},
};
const bool installed = install(rows);
}  // namespace
}
