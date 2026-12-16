// xsharedcd7d00_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd7d00_lc4_calls.h"

namespace game::xsharedcd7d00_lc4 {
namespace {
// CD7D00
s32 function_CD7D00() {
    return exe::function_BF6FF5(kFunction_CE0D90);
}

// CD7DF0
void function_CD7DF0() {
    if (g_108FFE8 != 0) return;
    g_108FFE8 = 1;
    g_108FFF4 = kText_cMesh;
    exe::TypeInfo_InitializeRoot(game::exe::var::scene::rootTypeId);
    g_108FFF0 = g_109DB84;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(0);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_108FFEC = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD7D00), "lanec_shared", "function_CD7D00", GAME_STDCALL(function_CD7D00)},
    {EXE_ROW(fn::shared::function_CD7DF0), "lanec_shared", "function_CD7DF0", GAME_STDCALL(function_CD7DF0)},
};
const bool installed = install(rows);
}  // namespace
}
