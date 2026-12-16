// xsharedcd8270_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd8270_lc4_calls.h"

namespace game::xsharedcd8270_lc4 {
namespace {
// CD8270
void function_CD8270() {
    if (g_109020C != 0) return;
    g_109020C = 1;
    g_1090218 = kText_cSceneResource;
    exe::TypeInfo_InitializeRoot(game::exe::var::scene::rootTypeId);
    g_1090214.address = g_109DB84.address;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(0);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_1090210 = value_4;
}

// CD8390
void function_CD8390() {
    if (g_1090266 != 0) return;
    g_1090266 = 1;
    g_1090294 = kText_cCameraResource;
    exe::InitializeSceneResource(game::exe::var::data::sceneResourceType);
    auto* typeId = g_1090214.get();
    g_109028C = g_1090210;
    g_1090290.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_1090288 = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD8270), "lanec_shared", "function_CD8270", GAME_STDCALL(function_CD8270)},
    {EXE_ROW(fn::shared::function_CD8390), "lanec_shared", "function_CD8390", GAME_STDCALL(function_CD8390)},
};
const bool installed = install(rows);
}  // namespace
}
