#pragma once
#include <cmath>
#include <algorithm>

namespace fx::ship_wake {
struct Runout {
    float lastSpeed = 0, lastTime = 0;
    float sample(float speed, float now) {
        if (std::abs(speed) >= 1.f) {
            lastTime = now;
            return lastSpeed = speed;
        }
        const float t = (now - lastTime) / 2.5f;
        if (!lastSpeed || t < 0 || t >= 1) return lastSpeed = 0;
        // The renderer rejects packets below one metre per second.
        // Shed speed for half a second, then age the foam at the renderer floor.
        return std::copysign(1.f + (std::abs(lastSpeed)-1.f)*std::max(0.f,1.f-5*t), lastSpeed);
    }
};
}
