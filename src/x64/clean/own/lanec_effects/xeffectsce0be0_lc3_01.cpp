// xeffectsce0be0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsce0be0_lc3_calls.h"

namespace game::xeffectsce0be0_lc3 {
namespace {
// CE0BE0
s32 ParticleParameterPool_StaticDestroy() {
    return exe::Pool128x16_Destroy(game::exe::var::effects::curvePool);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::BSP_ParticleParameterPool_StaticDestroy), "lanec_effects", "ParticleParameterPool_StaticDestroy", GAME_STDCALL(ParticleParameterPool_StaticDestroy)},
};
const bool installed = install(rows);
}  // namespace
}
