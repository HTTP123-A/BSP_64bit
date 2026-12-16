// xshipsc51740_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshipsc51740_lc2_calls.h"

namespace game::xshipsc51740_lc2 {
namespace {
// C51740
s32 DYN_ConvexHull_PointAboveTriangle(DYN* self, s32 extra, Vec3* to, float x1) {
    Vec3* p = pointer<Vec3>(extra + self->field_0 * 12);
    DYN* dyn = pointer<DYN>(extra + self->field_4 * 12);
    Vec3 place{};
    exe::DYN_ConvexHull_TriangleNormal(dyn, p, extra + self->field_8 * 12, &place);
    const float x = place.z * (to->z - p->z);
    const float x2 = (to->x - p->x) * place.x + place.y * (to->y - p->y) + x;
    if (!(x2 > x1)) return 0;
    return 1;
}

// ---- functions whose arguments come in registers
void enter_C51740(Cpu& c) { enterPrivate(c, 1, [&] { return DYN_ConvexHull_PointAboveTriangle(incoming<DYN*>(c.ecx), incoming<s32>(c.edx), incoming<Vec3*>(c.ebx), incomingArgument<float>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::ships::DYN_ConvexHull_PointAboveTriangle_00C51740), "lanec_ships", "DYN_ConvexHull_PointAboveTriangle", enter_C51740},
};
const bool installed = install(rows);
}  // namespace
}
