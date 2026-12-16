// xscenecd7d30_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenecd7d30_lc3_calls.h"

namespace game::xscenecd7d30_lc3 {
namespace {
// CD7D30
void TypeInfo_StaticInitialize_c3dNode() {
    if (g_108FF54 != 0) return;
    g_108FF54 = 1;
    g_108FF98 = kText_c3dNode;
    exe::TypeInfo_InitializeRoot(game::exe::var::scene::rootTypeId);
    g_108FF94.address = g_109DB84.address;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(0);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_108FF90 = value_4;
}

// CD7D80
void TypeInfo_StaticInitialize_cCamera() {
    if (g_108FF9C != 0) return;
    g_108FF9C = 1;
    g_108FFAC = kText_cCamera;
    exe::TypeInfo_Initialize3dNode(game::exe::var::describeType::base);
    auto* typeId = g_108FF94.get();
    g_108FFA4 = g_108FF90;
    g_108FFA8.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_108FFA0 = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::TypeInfo_StaticInitialize_c3dNode), "lanec_scene", "TypeInfo_StaticInitialize_c3dNode", GAME_STDCALL(TypeInfo_StaticInitialize_c3dNode)},
    {EXE_ROW(fn::scene::TypeInfo_StaticInitialize_cCamera), "lanec_scene", "TypeInfo_StaticInitialize_cCamera", GAME_STDCALL(TypeInfo_StaticInitialize_cCamera)},
};
const bool installed = install(rows);
}  // namespace
}
