// xeffectsc85608_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsc85608_lc2_calls.h"

namespace game::xeffectsc85608_lc2 {
namespace {
// C85608
void Unwind_ParticlePopulationLockAllocation(Object_1* object) {
    exe::free(at<s32>(object, -24));
}

// ---- functions whose arguments come in registers
void enter_C85608(Cpu& c) { enterPrivate(c, 0, [&] { return Unwind_ParticlePopulationLockAllocation(incoming<Object_1*>(c.ebp)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::effects::BSP_Unwind_ParticlePopulationLockAllocation), "lanec_effects", "Unwind_ParticlePopulationLockAllocation", enter_C85608},
};
const bool installed = install(rows);
}  // namespace
}
