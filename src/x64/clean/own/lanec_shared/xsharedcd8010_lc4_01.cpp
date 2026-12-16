// xsharedcd8010_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd8010_lc4_calls.h"

namespace game::xsharedcd8010_lc4 {
namespace {
// CD8010
void function_CD8010() {
    if (g_109010C != 0) return;
    g_109010C = 1;
    g_1090118 = kText_cAmbientLight;
    exe::TypeInfo_InitializeRoot(game::exe::var::scene::rootTypeId);
    g_1090114 = g_109DB84;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(0);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_1090110 = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD8010), "lanec_shared", "function_CD8010", GAME_STDCALL(function_CD8010)},
};
const bool installed = install(rows);
}  // namespace
}
