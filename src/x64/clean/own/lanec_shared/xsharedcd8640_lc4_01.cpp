// xsharedcd8640_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd8640_lc4_calls.h"

namespace game::xsharedcd8640_lc4 {
namespace {
// CD8640
void function_CD8640() {
    if (g_1090428 != 0) return;
    g_1090428 = 1;
    g_1090438 = kText_cOptimizedMatrixAnimation;
    exe::InitializeSceneResource(game::exe::var::data::sceneResourceType);
    auto* typeId = g_1090214.get();
    g_1090430 = g_1090210;
    g_1090434.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_109042C = value_4;
}

// CD86E0
s32 function_CD86E0() {
    return exe::function_BF6FF5(kFunction_CE0F40);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD8640), "lanec_shared", "function_CD8640", GAME_STDCALL(function_CD8640)},
    {EXE_ROW(fn::shared::function_CD86E0), "lanec_shared", "function_CD86E0", GAME_STDCALL(function_CD86E0)},
};
const bool installed = install(rows);
}  // namespace
}
