// xscenecd7960_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenecd7960_lc3_calls.h"

namespace game::xscenecd7960_lc3 {
namespace {
// CD7960
s32 Static_InitializeHardwareLayoutTree() {
    auto* allocateSentinel = exe::HardwareLayoutTree_AllocateSentinel();
    g_108D534.address = addressOf(allocateSentinel);
    allocateSentinel->field_25 = 1;
    auto* object_1 = g_108D534.get();
    object_1->field_4.address = addressOf(object_1);
    auto* object_12 = g_108D534.get();
    object_12->field_0.address = addressOf(object_12);
    auto* object_13 = g_108D534.get();
    object_13->field_8.address = addressOf(object_13);
    g_108D538 = 0;
    return exe::function_BF6FF5(kFunction_Static_DestroyHardwareLayoutTree);
}

// CD7B60
s32 D3D9Texture2DPool_StaticInitialize() {
    exe::D3D9Texture2DPool_Construct(0x108DB38u);
    return exe::function_BF6FF5(kFunction_D3D9Texture2DPool_StaticDestroy);
}

x32::Rep rows[] = {
    {0xCD7960, "lanec_scene", "Static_InitializeHardwareLayoutTree", GAME_STDCALL(Static_InitializeHardwareLayoutTree)},
    {0xCD7B60, "lanec_scene", "D3D9Texture2DPool_StaticInitialize", GAME_STDCALL(D3D9Texture2DPool_StaticInitialize)},
};
const bool installed = install(rows);
}  // namespace
}
