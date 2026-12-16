// xsharedcd8f40_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd8f40_lc4_calls.h"

namespace game::xsharedcd8f40_lc4 {
namespace {
// CD8F40
void function_CD8F40() {
    if (g_109DB54 != 0) return;
    g_109DB54 = 1;
    g_109DB60 = kText_cFile;
    exe::TypeInfo_InitializeRoot(game::exe::var::scene::rootTypeId);
    g_109DB5C = g_109DB84;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(0);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_109DB58 = value_4;
}

// CD8F90
void function_CD8F90(TypeId* self) {
    if (g_109DB80 != 0) return;
    g_109DB80 = 1;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(self);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_109DB84 = value_4;
    g_109DB88 = kText_cRoot;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD8F40), "lanec_shared", "function_CD8F40", GAME_STDCALL(function_CD8F40)},
    {EXE_ROW(fn::shared::function_CD8F90), "lanec_shared", "function_CD8F90", GAME_MEMBER(function_CD8F90)},
};
const bool installed = install(rows);
}  // namespace
}
