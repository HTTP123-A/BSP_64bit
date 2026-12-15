// xscenecd82c0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenecd82c0_lc3_calls.h"

namespace game::xscenecd82c0_lc3 {
namespace {
// CD82C0
void UnknownResourceTypeTokens_StartupEntry() {
    exe::FallbackResourceType_InitializeDescriptor(0x109021Cu);
}

// CD82D0
s32 InitializeStaticNativeHierarchyPool() {
    exe::NativeMaterialParameterPool_Construct(0x109022Cu);
    return exe::function_BF6FF5(kFunction_DestroyStaticNativeHierarchyPool);
}

x32::Rep rows[] = {
    {0xCD82C0, "lanec_scene", "UnknownResourceTypeTokens_StartupEntry", GAME_STDCALL(UnknownResourceTypeTokens_StartupEntry)},
    {0xCD82D0, "lanec_scene", "InitializeStaticNativeHierarchyPool", GAME_STDCALL(InitializeStaticNativeHierarchyPool)},
};
const bool installed = install(rows);
}  // namespace
}
