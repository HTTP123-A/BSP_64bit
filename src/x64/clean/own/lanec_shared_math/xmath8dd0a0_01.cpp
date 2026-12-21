// xmath8dd0a0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmath8dd0a0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout8dd0a0 {
namespace {
// 8FB8D0
s32 Math_SolveInterceptTime(Math* self, Vec3* to, float x1, Vec3* to2, float* to3, float* to4) {
    const float y = to2->y;
    const float x = to2->x;
    const float z = to2->z;
    const float x2 = y * y + x * x + z * z - x1 * x1;
    const float x3 = self->field_0 - to->x;
    const float x4 = self->field_4 - to->y;
    const float x5 = self->field_8 - to->z;
    const float x6 = z * x5 + y * x4 + x * x3;
    const float x7 = x5 * x5 + x3 * x3 + x4 * x4;
    if (0.0001f > x2 && x2 > -0.0001f) {
        if (0.0001f > x6 && x6 > -0.0001f) return 0;
        const float x8 = x7 / x6;
        if (!(0.0f > x8)) {
            *to3 = x8;
            return 1;
        }
        *to3 = 0.0f;
        return 1;
    }
    const float x9 = x6 * x6 - x2 * 4.0f * x7;
    if (0.0f > x9) return 0;
    const float x10 = std::sqrt(x9);
    const float x11 = x2 + x2;
    float x12{};
    if (x2 > 0.0f) {
        const float x13 = (x10 + x6) / x11;
        *to3 = x13;
        if (0.0f > x13) return 0;
        x12 = (x6 - x10) / x11;
        *to4 = x12;
    }
    else {
        const float x14 = (x6 - x10) / x11;
        *to3 = x14;
        if (0.0f > x14) return 0;
        x12 = (x6 + x10) / x11;
        *to4 = x12;
    }
    if (0.0f > x12) return 1;
    return 2;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::Math_SolveInterceptTime), "lanec_shared_math", "Math_SolveInterceptTime", GAME_REGISTERS(Math_SolveInterceptTime)},
};
const bool installed = install(rows);
}  // namespace
}
