// xsharedcd8410_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd8410_lc4_calls.h"

namespace game::xsharedcd8410_lc4 {
namespace {
// CD8410
void function_CD8410() {
    if (g_10902E0 != 0) return;
    g_10902E0 = 1;
    g_10902F0 = kText_cGroupParamsResource;
    exe::InitializeSceneResource(game::exe::var::data::sceneResourceType);
    auto* typeId = g_1090214.get();
    g_10902E8 = g_1090210;
    g_10902EC.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_10902E4 = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD8410), "lanec_shared", "function_CD8410", GAME_STDCALL(function_CD8410)},
};
const bool installed = install(rows);
}  // namespace
}
