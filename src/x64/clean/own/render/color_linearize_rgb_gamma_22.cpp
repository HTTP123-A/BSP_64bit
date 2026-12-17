// by hand: fix_menu, 15.12.2026; the judge: proven
#include "color_linearize_rgb_gamma_22_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render_color_linearize_rgb_gamma_22 {
namespace {
// from the values of a screen to amounts of light
float linear(float value) { return value == 0.0f ? 0.0f : float(std::pow(std::fabs(double(value)), double(2.2f))); }

// 4E5C00
void Color_LinearizeRgbGamma22(Colour* colour) {
    colour->red = linear(colour->red);
    colour->green = linear(colour->green);
    colour->blue = linear(colour->blue);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_Color_LinearizeRgbGamma22), "render_color_linearize_rgb_gamma_22", "Color_LinearizeRgbGamma22", GAME_MEMBER(Color_LinearizeRgbGamma22)},
};
extern "C" const x32::Fn k3a_004E5C00 = GAME_MEMBER(Color_LinearizeRgbGamma22); extern "C" void k3_004E5C00(x32::Cpu& c) { k3a_004E5C00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
