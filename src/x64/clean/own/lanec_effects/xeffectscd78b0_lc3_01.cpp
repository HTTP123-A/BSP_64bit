// xeffectscd78b0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectscd78b0_lc3_calls.h"

namespace game::xeffectscd78b0_lc3 {
namespace {
// CD78B0
s32 ParticleParameterPool_StaticInitialize() {
    exe::Pool128x16_Construct(game::exe::var::effects::curvePool);
    return exe::function_BF6FF5(kFunction_ParticleParameterPool_StaticDestroy);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::ParticleParameterPool_StaticInitialize), "lanec_effects", "ParticleParameterPool_StaticInitialize", GAME_STDCALL(ParticleParameterPool_StaticInitialize)},
};
const bool installed = install(rows);
}  // namespace
}
