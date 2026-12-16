// xrendercd8080_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrendercd8080_lc3_calls.h"

namespace game::xrendercd8080_lc3 {
namespace {
// CD8080
s32 DirectionalLightPool_StaticInitialize() {
    exe::DirectionalLightPool_Construct(game::exe::var::render::directLights);
    return exe::function_BF6FF5(kFunction_DirectionalLightPool_AtExitDestroy);
}

// CD80A0
void TypeInfo_StaticInitialize_cLight() {
    if (g_109010D != 0) return;
    g_109010D = 1;
    g_1090198 = kText_cLight;
    exe::TypeInfo_Initialize3dNode(game::exe::var::describeType::base);
    auto* typeId = g_108FF94.get();
    g_1090190 = g_108FF90;
    g_1090194.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_109018C = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::DirectionalLightPool_StaticInitialize), "lanec_render", "DirectionalLightPool_StaticInitialize", GAME_STDCALL(DirectionalLightPool_StaticInitialize)},
    {EXE_ROW(fn::render::TypeInfo_StaticInitialize_cLight), "lanec_render", "TypeInfo_StaticInitialize_cLight", GAME_STDCALL(TypeInfo_StaticInitialize_cLight)},
};
const bool installed = install(rows);
}  // namespace
}
