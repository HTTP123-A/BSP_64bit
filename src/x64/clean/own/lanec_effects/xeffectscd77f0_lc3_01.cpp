// xeffectscd77f0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectscd77f0_lc3_calls.h"

namespace game::xeffectscd77f0_lc3 {
namespace {
// CD77F0
s32 StaticNativeTracelinePool_Initialize() {
    exe::NativeTracelinePool_Construct(game::exe::var::data::data_F8C288);
    return exe::function_BF6FF5(kFunction_StaticNativeTracelinePool_DestroyAtExit);
}

// CD7830
s32 Static_InitializeParticleModelPool() {
    exe::NativeParticleModelPool_Construct(game::exe::var::effects::modelPool);
    return exe::function_BF6FF5(kFunction_Static_DestroyParticleModelPool);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::StaticNativeTracelinePool_Initialize), "lanec_effects", "StaticNativeTracelinePool_Initialize", GAME_STDCALL(StaticNativeTracelinePool_Initialize)},
    {EXE_ROW(fn::effects::Static_InitializeParticleModelPool), "lanec_effects", "Static_InitializeParticleModelPool", GAME_STDCALL(Static_InitializeParticleModelPool)},
};
const bool installed = install(rows);
}  // namespace
}
