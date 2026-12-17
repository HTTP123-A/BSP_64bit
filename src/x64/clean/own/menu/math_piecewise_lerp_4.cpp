// by hand: fix_menu, 15.12.2026; the judge: proven
#include "math_piecewise_lerp_4_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_math_piecewise_lerp_4 {
namespace {
// 59AA40
float Math_PiecewiseLerp4(float k0, float k1, float k2, float k3, float t) {
    const float x = float(double(t) - float(std::floor(double(t))));
    if (t > 3.999) return k3;
    if (t > 2.999) return x * k3 + (1.0f - x) * k2;
    const float x2 = 1.0f - x;
    if (!(t > 1.999)) return x * k1 + x2 * k0;
    return x * k2 + x2 * k1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Math_PiecewiseLerp4), "menu_math_piecewise_lerp_4", "Math_PiecewiseLerp4", GAME_STDCALL(Math_PiecewiseLerp4)},
};
extern "C" const x32::Fn k3a_0059AA40 = GAME_STDCALL(Math_PiecewiseLerp4); extern "C" void k3_0059AA40(x32::Cpu& c) { k3a_0059AA40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
