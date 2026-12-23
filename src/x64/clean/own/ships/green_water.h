#pragma once
#include "sea_motion.h"

namespace ships::sea {
// State 3 ends at Hs 1.25 m. Longer hulls need a harder entry and recover more slowly.
struct GreenWater {
    float remaining = 0;
    float step(float dt, float hs, float length, float speed, float heading, float deck, float wave, float vertical) {
        remaining = std::fmax(0.0f, remaining - dt);
        if (!(hs > 1.25f && deck < wave && vertical < 0 && speed > 3 && heading < -0.15f && remaining <= 0)) return 0;
        const float size = clampedTo(length / 115.0f, 0.7f, 2.5f);
        const float impact = -vertical * clampedTo(speed / 15, 0.3f, 1.5f) * (hs / 3) * (-heading) / (size * size);
        if (!(impact > 0.65f)) return 0;
        remaining = 22 * size * clampedTo(3 / hs, 0.5f, 1.5f);
        return clampedTo(impact / 3, 0.25f, 1.0f);
    }
};
}
