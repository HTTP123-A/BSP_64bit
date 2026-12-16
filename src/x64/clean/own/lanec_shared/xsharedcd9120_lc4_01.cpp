// xsharedcd9120_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd9120_lc4_calls.h"

namespace game::xsharedcd9120_lc4 {
namespace {
// CD9120
void function_CD9120() {
    if (g_109E9C1 != 0) return;
    g_109E9C1 = 1;
    g_109E9E4 = kText_cShaderAnimTextureSource;
    if (g_109E9C0 == 0) {
        g_109E9C0 = 1;
        g_109E9D0 = kText_cShaderTextureSource;
        exe::TypeInfo_InitializeShaderDataSource(game::exe::var::data::sceneTypes);
        auto* typeId = g_F8D42C.get();
        g_109E9C8.address = g_F8D428.address;
        g_109E9CC.address = addressOf(typeId);
        auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
        const s32 value_4 = counterSingleton->field_4;
        counterSingleton->field_4 = value_4 + 1;
        g_109E9C4 = value_4;
    }
    auto* typeId2 = g_109E9C8.get();
    g_109E9D8 = g_109E9C4;
    g_109E9DC.address = addressOf(typeId2);
    g_109E9E0.address = g_109E9CC.address;
    auto* counterSingleton2 = exe::TypeId_GetCounterSingleton(typeId2);
    const s32 value_42 = counterSingleton2->field_4;
    counterSingleton2->field_4 = value_42 + 1;
    g_109E9D4 = value_42;
}

// CD91E0
void function_CD91E0() {
    const s32 global_109EA00 = g_109EA00;
    if (global_109EA00 != 0) exe::free(global_109EA00);
    g_109EA04 = 0;
    g_109EA08 = 0;
    g_109EA00 = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD9120), "lanec_shared", "function_CD9120", GAME_STDCALL(function_CD9120)},
    {EXE_ROW(fn::shared::fn_CD91E0), "lanec_shared", "function_CD91E0", GAME_STDCALL(function_CD91E0)},
};
const bool installed = install(rows);
}  // namespace
}
