// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h59aa40_calls.h"

namespace game::h59aa40 {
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
    {0x59AA40, "auto_menu", "Math_PiecewiseLerp4", GAME_STDCALL(Math_PiecewiseLerp4)},
};
const bool installed = install(rows);
}  // namespace
}
