// xscenecd8550_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenecd8550_lc3_calls.h"

namespace game::xscenecd8550_lc3 {
namespace {
// CD8550
s32 MatrixIndexedModelPool_InitializeStatic() {
    exe::Mit_PoolAllocator_400_32_Construct(game::exe::var::scene::backValue2);
    return exe::function_BF6FF5(kFunction_MatrixIndexedModelPool_DestroyStatic);
}

// CD8570
void MatrixIndexedModelType_InitializeStatic() {
    if (g_1090341 != 0) return;
    g_1090341 = 1;
    g_10903D8 = kText_cMatrixIndexed3dObject;
    exe::TypeInfo_Initialize3dObject(game::exe::var::describeType::base2);
    auto* typeId = g_1090038.get();
    g_10903CC = g_1090034;
    g_10903D0.address = addressOf(typeId);
    g_10903D4 = g_109003C;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_10903C8 = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::MatrixIndexedModelPool_InitializeStatic), "lanec_scene", "MatrixIndexedModelPool_InitializeStatic", GAME_STDCALL(MatrixIndexedModelPool_InitializeStatic)},
    {EXE_ROW(fn::scene::MatrixIndexedModelType_InitializeStatic), "lanec_scene", "MatrixIndexedModelType_InitializeStatic", GAME_STDCALL(MatrixIndexedModelType_InitializeStatic)},
};
const bool installed = install(rows);
}  // namespace
}
