// xrendercd80f0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrendercd80f0_lc3_calls.h"

namespace game::xrendercd80f0_lc3 {
namespace {
// CD80F0
void TypeInfo_StaticInitialize_cDirectionalLight() {
    if (g_109010E != 0) return;
    g_109010E = 1;
    g_10901AC = kText_cDirectionalLight;
    if (g_109010D == 0) {
        g_109010D = 1;
        g_1090198 = kText_cLight;
        exe::TypeInfo_Initialize3dNode(game::exe::var::describeType::base);
        auto* typeId = g_108FF94.get();
        g_1090190.address = g_108FF90.address;
        g_1090194.address = addressOf(typeId);
        auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
        const s32 value_4 = counterSingleton->field_4;
        counterSingleton->field_4 = value_4 + 1;
        g_109018C = value_4;
    }
    auto* typeId2 = g_1090190.get();
    g_10901A0 = g_109018C;
    g_10901A4.address = addressOf(typeId2);
    g_10901A8.address = g_1090194.address;
    auto* counterSingleton2 = exe::TypeId_GetCounterSingleton(typeId2);
    const s32 value_42 = counterSingleton2->field_4;
    counterSingleton2->field_4 = value_42 + 1;
    g_109019C = value_42;
}

// CD81A0
void TypeInfo_StaticInitialize_cPointLight() {
    if (g_109010F != 0) return;
    g_109010F = 1;
    g_10901C0 = kText_cPointLight;
    if (g_109010D == 0) {
        g_109010D = 1;
        g_1090198 = kText_cLight;
        exe::TypeInfo_Initialize3dNode(game::exe::var::describeType::base);
        auto* typeId = g_108FF94.get();
        g_1090190.address = g_108FF90.address;
        g_1090194.address = addressOf(typeId);
        auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
        const s32 value_4 = counterSingleton->field_4;
        counterSingleton->field_4 = value_4 + 1;
        g_109018C = value_4;
    }
    auto* typeId2 = g_1090190.get();
    g_10901B4 = g_109018C;
    g_10901B8.address = addressOf(typeId2);
    g_10901BC.address = g_1090194.address;
    auto* counterSingleton2 = exe::TypeId_GetCounterSingleton(typeId2);
    const s32 value_42 = counterSingleton2->field_4;
    counterSingleton2->field_4 = value_42 + 1;
    g_10901B0 = value_42;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::TypeInfo_StaticInitialize_cDirectionalLight), "lanec_render", "TypeInfo_StaticInitialize_cDirectionalLight", GAME_STDCALL(TypeInfo_StaticInitialize_cDirectionalLight)},
    {EXE_ROW(fn::render::TypeInfo_StaticInitialize_cPointLight), "lanec_render", "TypeInfo_StaticInitialize_cPointLight", GAME_STDCALL(TypeInfo_StaticInitialize_cPointLight)},
};
const bool installed = install(rows);
}  // namespace
}
