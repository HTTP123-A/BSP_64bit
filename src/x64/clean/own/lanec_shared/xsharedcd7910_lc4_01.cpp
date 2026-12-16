// xsharedcd7910_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd7910_lc4_calls.h"

namespace game::xsharedcd7910_lc4 {
namespace {
// CD7910
void function_CD7910() {
    if (g_F8D424 != 0) return;
    g_F8D424 = 1;
    g_F8D430 = kText_cShaderDataSource;
    exe::TypeInfo_InitializeRoot(game::exe::var::scene::rootTypeId);
    g_F8D42C = g_109DB84;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(0);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_F8D428 = value_4;
}

// CD79A0
void function_CD79A0() {
    const float global_E13068 = g_E13068;
    const float x = -0.0f - global_E13068;
    g_108D540 = x;
    g_108D544 = x;
    g_108D548 = x;
    g_108D54C = global_E13068;
    g_108D550 = x;
    g_108D554 = x;
    g_108D558 = x;
    g_108D55C = global_E13068;
    g_108D560 = x;
    g_108D564 = global_E13068;
    g_108D568 = global_E13068;
    g_108D56C = x;
    g_108D570 = x;
    g_108D574 = x;
    g_108D578 = global_E13068;
    g_108D57C = global_E13068;
    g_108D580 = x;
    g_108D584 = global_E13068;
    g_108D588 = x;
    g_108D58C = global_E13068;
    g_108D590 = global_E13068;
    g_108D594 = global_E13068;
    g_108D598 = global_E13068;
    g_108D59C = global_E13068;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD7910), "lanec_shared", "function_CD7910", GAME_STDCALL(function_CD7910)},
    {EXE_ROW(fn::shared::function_CD79A0), "lanec_shared", "function_CD79A0", GAME_STDCALL(function_CD79A0)},
};
const bool installed = install(rows);
}  // namespace
}
