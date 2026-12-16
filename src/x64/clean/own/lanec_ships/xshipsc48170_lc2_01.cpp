// xshipsc48170_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshipsc48170_lc2_calls.h"

namespace game::xshipsc48170_lc2 {
namespace {
// C48170
Vec3* DYN_ConvexHull_TriangleNormal(DYN* self, Vec3* to, Vec3* to2, Vec3* to3) {
    const float x_0 = self->field_0;
    const float x_4 = self->field_4;
    const float x_8 = self->field_8;
    const float x = to2->z - x_8;
    const float x2 = x_4 - to->y;
    const float x3 = x_8 - to->z;
    const float x4 = to2->y - x_4;
    const float x5 = x * x2 - x3 * x4;
    const float x6 = to2->x - x_0;
    const float x7 = x_0 - to->x;
    const float x8 = x3 * x6 - x * x7;
    const float x9 = x4 * x7 - x6 * x2;
    const float sqrtFloat = exe::Math_SqrtFloat(x8 * x8 + x5 * x5 + x9 * x9);
    if (sqrtFloat == 0.0f) {
        to3->x = 1.0f;
        to3->y = 0.0f;
        to3->z = 0.0f;
        return to3;
    }
    const float x10 = 1.0f / sqrtFloat;
    to3->x = x5 * x10;
    to3->y = x8 * x10;
    to3->z = x10 * x9;
    return to3;
}

// ---- functions whose arguments come in registers
void enter_C48170(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_ConvexHull_TriangleNormal(incoming<DYN*>(c.ecx), incoming<Vec3*>(c.edx), incoming<Vec3*>(c.eax), incoming<Vec3*>(c.esi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::ships::DYN_ConvexHull_TriangleNormal_00C48170), "lanec_ships", "DYN_ConvexHull_TriangleNormal", enter_C48170},
};
const bool installed = install(rows);
}  // namespace
}
