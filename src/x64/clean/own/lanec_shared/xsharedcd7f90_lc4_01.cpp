// xsharedcd7f90_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd7f90_lc4_calls.h"

namespace game::xsharedcd7f90_lc4 {
namespace {
// CD7F90
s32 function_CD7F90() {
    return exe::function_BF6FF5(kFunction_CE0E70);
}

// CD7FA0
void function_CD7FA0() {
    if (g_10900C5 != 0) return;
    g_10900C5 = 1;
    g_10900E8 = kText_c3dNodeAnimator;
    exe::TypeInfo_InitializeRoot(game::exe::var::scene::rootTypeId);
    g_10900E4 = g_109DB84;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(0);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_10900E0 = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD7F90), "lanec_shared", "function_CD7F90", GAME_STDCALL(function_CD7F90)},
    {EXE_ROW(fn::shared::function_CD7FA0), "lanec_shared", "function_CD7FA0", GAME_STDCALL(function_CD7FA0)},
};
const bool installed = install(rows);
}  // namespace
}
