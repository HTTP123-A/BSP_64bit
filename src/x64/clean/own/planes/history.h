#pragma once
#include "own/shared/vectors.h"
#include <cstdint>
#include <cmath>

namespace game::planes {
struct Plane;
struct Follower {                                                            // a value that runs after the wanted one
    float value, low, high, rate, mostRate, acceleration;
    void step(float wanted, float seconds);
};
struct History {
    Matrix pose;
    Follower yaw, pitch, roll, power;
    Plane* plane;
    float time, speed;
    std::uint8_t isNew;

    // The game stores the sum of squares and the length before dividing.
    template<class T> void measureSpeed(float x, float y, float z, float seconds) {
        const float square = static_cast<float>((T(y) * y + T(x) * x) + T(z) * z);
        const float distance = square > 1e-10 ? static_cast<float>(std::sqrt(double(square))) : 0.0f;
        speed = static_cast<float>(T(distance) / seconds);
    }

    float advanceTime(float now) {
        if (time > 0.0f && now < time) {
            time = -1.0f;
            isNew = 1;
        }
        const float before = time;
        time = now;
        return before;
    }
};
const History& samplesOf(void* plane);
inline const History& samplesAt(std::uint32_t plane) { return samplesOf(reinterpret_cast<void*>(std::uintptr_t(plane))); }
void endHistory(void* plane);
}
