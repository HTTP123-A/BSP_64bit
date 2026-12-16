// xeffectscbbbc0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectscbbbc0_lc2_calls.h"

namespace game::xeffectscbbbc0_lc2 {
namespace {
// CBBBC0
void Unwind_ParticleEmissionPopulationGuard(s32 extra) {
    exe::SystemSingletonGuard_Destroy(extra - 24);
}

// ---- functions whose arguments come in registers
void enter_CBBBC0(Cpu& c) { enterPrivate(c, 0, [&] { return Unwind_ParticleEmissionPopulationGuard(incoming<s32>(c.ebp)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::script::BSP_Unwind_ParticleEmissionPopulationGuard), "lanec_effects", "Unwind_ParticleEmissionPopulationGuard", enter_CBBBC0},
};
const bool installed = install(rows);
}  // namespace
}
