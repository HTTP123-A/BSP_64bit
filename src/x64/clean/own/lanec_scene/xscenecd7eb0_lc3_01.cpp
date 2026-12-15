// xscenecd7eb0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenecd7eb0_lc3_calls.h"

namespace game::xscenecd7eb0_lc3 {
namespace {
// CD7EB0
void ModelBase_InitializeStaticTypeDescriptor() {
    if (g_1090031 != 0) return;
    g_1090031 = 1;
    g_1090050 = kText_cDummy;
    exe::TypeInfo_Initialize3dNode(0x108FF90u);
    auto* typeId = g_108FF94.get();
    g_1090048 = g_108FF90;
    g_109004C.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_1090044 = value_4;
}

// CD7F00
s32 NativeModelPool_StaticInitialize() {
    exe::NativeModelPool_Construct(0x1090054u);
    return exe::function_BF6FF5(kFunction_NativeModelPool_StaticDestroy);
}

x32::Rep rows[] = {
    {0xCD7EB0, "lanec_scene", "ModelBase_InitializeStaticTypeDescriptor", GAME_STDCALL(ModelBase_InitializeStaticTypeDescriptor)},
    {0xCD7F00, "lanec_scene", "NativeModelPool_StaticInitialize", GAME_STDCALL(NativeModelPool_StaticInitialize)},
};
const bool installed = install(rows);
}  // namespace
}
