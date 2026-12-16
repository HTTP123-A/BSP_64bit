// xscenecd7e40_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenecd7e40_lc3_calls.h"

namespace game::xscenecd7e40_lc3 {
namespace {
// CD7E40
s32 MeshObjectPool_InitializeStatic() {
    exe::MeshObjectPool_Construct(game::exe::var::scene::meshPool);
    return exe::function_BF6FF5(kFunction_MeshObjectPool_DestroyStatic);
}

// CD7E60
void TypeInfo_StaticInitialize_c3dObject() {
    if (g_1090030 != 0) return;
    g_1090030 = 1;
    g_1090040 = kText_c3dObject;
    exe::TypeInfo_Initialize3dNode(game::exe::var::describeType::base);
    auto* typeId = g_108FF94.get();
    g_1090038 = g_108FF90;
    g_109003C.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_1090034 = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::MeshObjectPool_InitializeStatic), "lanec_scene", "MeshObjectPool_InitializeStatic", GAME_STDCALL(MeshObjectPool_InitializeStatic)},
    {EXE_ROW(fn::scene::TypeInfo_StaticInitialize_c3dObject), "lanec_scene", "TypeInfo_StaticInitialize_c3dObject", GAME_STDCALL(TypeInfo_StaticInitialize_c3dObject)},
};
const bool installed = install(rows);
}  // namespace
}
