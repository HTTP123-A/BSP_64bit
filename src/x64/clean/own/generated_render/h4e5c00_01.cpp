// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h4e5c00_calls.h"

namespace game::h4e5c00 {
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
    {0x4E5C00, "auto_render", "Color_LinearizeRgbGamma22", GAME_MEMBER(Color_LinearizeRgbGamma22)},
};
const bool installed = install(rows);
}  // namespace
}
