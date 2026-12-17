// xphysicsc321b0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc321b0_lc2_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xphysicsc321b0_lc2 {
namespace {
// C321B0
// to polish: 2 places without a name
void Dyn_Profiler_ResetCounterTree(Dyn* self) {
    auto* child_4 = self->field_4.get();
    if (child_4 != advance(child_4, self->field_8 * 4)) {
        do {
            exe::Dyn_Profiler_ResetCounterTree(child_4->dyn_0);
            child_4 = advance(child_4, 4);
        } while (child_4 != advance(self->field_4.get(), self->field_8 * 4));
    }
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::Dyn_Profiler_ResetCounterTree), "lanec_physics", "Dyn_Profiler_ResetCounterTree", GAME_MEMBER(Dyn_Profiler_ResetCounterTree)},
};
extern "C" const x32::Fn k3a_00C321B0 = GAME_MEMBER(Dyn_Profiler_ResetCounterTree); extern "C" void k3_00C321B0(x32::Cpu& c) { k3a_00C321B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
