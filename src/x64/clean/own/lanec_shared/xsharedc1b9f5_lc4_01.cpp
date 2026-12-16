// xsharedc1b9f5_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedc1b9f5_lc4_calls.h"

namespace game::xsharedc1b9f5_lc4 {
namespace {
// C1B9F5
void function_C1B9F5() {
    exe::unlock(1);
}

// CC8970
s32 function_CC8970() {
    return exe::function_BF6FF5(kFunction_CD91E0);
}

// CC8980
s32 function_CC8980() {
    exe::Mit_PoolAllocator_36_128_Construct();
    return exe::function_BF6FF5(kFunction_CD9220);
}

// CC89A0
s32 function_CC89A0() {
    call(imported(kImport_InitializeCriticalSectionAndSpinCount), 0, {game::exe::var::data::data_109ECD8, 10000});
    return exe::function_BF6FF5(kFunction_CD9230);
}

// CC89E0
s32 function_CC89E0() {
    return exe::DYN_ProfileTimer_CalibrateFrequency();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_C1B9F5), "lanec_shared", "function_C1B9F5", GAME_STDCALL(function_C1B9F5)},
    {EXE_ROW(fn::shared::function_CC8970), "lanec_shared", "function_CC8970", GAME_STDCALL(function_CC8970)},
    {EXE_ROW(fn::shared::function_CC8980), "lanec_shared", "function_CC8980", GAME_STDCALL(function_CC8980)},
    {EXE_ROW(fn::shared::function_CC89A0), "lanec_shared", "function_CC89A0", GAME_STDCALL(function_CC89A0)},
    {EXE_ROW(fn::shared::function_CC89E0), "lanec_shared", "function_CC89E0", GAME_STDCALL(function_CC89E0)},
};
const bool installed = install(rows);
}  // namespace
}
