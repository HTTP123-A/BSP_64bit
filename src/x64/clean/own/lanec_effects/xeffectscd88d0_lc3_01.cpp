// xeffectscd88d0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectscd88d0_lc3_calls.h"

namespace game::xeffectscd88d0_lc3 {
namespace {
// CD88D0
s32 Static_InitializeTracerPool() {
    exe::NativeTracerPool_Construct(game::exe::var::data::data_109049C);
    return exe::function_BF6FF5(kFunction_Static_DestroyTracerPool);
}

// CD9010
s32 Static_InitializePhysicalProviderPool() {
    exe::NativePhysicalProviderPool_Construct(game::exe::var::physicalProviderPool::pool);
    return exe::function_BF6FF5(kFunction_Static_DestroyPhysicalProviderPool);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::Static_InitializeTracerPool), "lanec_effects", "Static_InitializeTracerPool", GAME_STDCALL(Static_InitializeTracerPool)},
    {EXE_ROW(fn::effects::Static_InitializePhysicalProviderPool), "lanec_effects", "Static_InitializePhysicalProviderPool", GAME_STDCALL(Static_InitializePhysicalProviderPool)},
};
const bool installed = install(rows);
}  // namespace
}
