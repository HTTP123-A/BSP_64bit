// xeffectsce0b70_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsce0b70_lc3_calls.h"

namespace game::xeffectsce0b70_lc3 {
namespace {
// CE0B90
s32 Static_DestroyParticleModelPool() {
    return exe::NativeParticleModelPool_Destroy(game::exe::var::effects::modelPool);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::models::BSP_Static_DestroyParticleModelPool), "lanec_effects", "Static_DestroyParticleModelPool", GAME_STDCALL(Static_DestroyParticleModelPool)},
};
const bool installed = install(rows);
}  // namespace
}
