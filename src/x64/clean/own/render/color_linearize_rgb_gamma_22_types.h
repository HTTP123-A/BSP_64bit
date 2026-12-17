#pragma once
#include "../auto/auto_support.h"

namespace game::render_color_linearize_rgb_gamma_22 {
#pragma pack(push, 1)
struct Colour {
    float red, green, blue;
};
static_assert(sizeof(Colour) == 0xC);
#pragma pack(pop)
}
