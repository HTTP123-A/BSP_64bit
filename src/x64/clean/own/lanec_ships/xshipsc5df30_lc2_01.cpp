// xshipsc5df30_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshipsc5df30_lc2_calls.h"

namespace game::xshipsc5df30_lc2 {
namespace {
// C5DF30
DYN* DYN_ConvexHull_Construct(DYN* self, s32 arg1, s32 arg2) {
    self->field_0 = 0;
    self->field_4 = 0;
    exe::DYN_ConvexHull_Replace(self, arg1, arg2);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::DYN_ConvexHull_Construct_00C5DF30), "lanec_ships", "DYN_ConvexHull_Construct", GAME_MEMBER(DYN_ConvexHull_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
