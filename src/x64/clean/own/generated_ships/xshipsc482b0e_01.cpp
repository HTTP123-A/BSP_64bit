// xshipsc482b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshipsc482b0e_calls.h"

namespace game::xshipsc482b0e {
namespace {
// C482B0
Vec3* DYN_ConvexHull_NormalizeVector(Vec3* to, Vec3* to2) {
    const float y = to->y;
    const float x = to->x;
    const float z = to->z;
    float sqrtFloat = exe::Math_SqrtFloat(y * y + x * x + z * z);
    if (sqrtFloat == 0.0f) sqrtFloat = 0.1f;
    const float x2 = 1.0f / sqrtFloat;
    to2->x = x * x2;
    to2->y = x2 * to->y;
    to2->z = x2 * to->z;
    return to2;
}

// ---- functions whose arguments come in registers
void enter_C482B0(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_ConvexHull_NormalizeVector(incoming<Vec3*>(c.esi), incoming<Vec3*>(c.edi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::ships::DYN_ConvexHull_NormalizeVector_00C482B0), "auto_ships", "DYN_ConvexHull_NormalizeVector", enter_C482B0},
};
const bool installed = install(rows);
}  // namespace
}
