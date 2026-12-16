// xphysicsc321b0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc321b0_lc2_calls.h"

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
const bool installed = install(rows);
}  // namespace
}
