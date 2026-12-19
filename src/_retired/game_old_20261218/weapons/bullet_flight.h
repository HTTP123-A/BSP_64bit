// bullet_flight.h - one fixed step of a bullet in free flight. Used by the worker (world_flight.cpp) and by BSP.exe, so both get the same numbers.
#pragma once

namespace weapon_cpp::flight {
constexpr float kStep = 0.05f, kFalls = 9.81f;                               // seconds, m/s²

inline float stepOf(float timeFactor) { return timeFactor * kStep; }
// Where it is at the end of the step. In water it goes straight
inline void place(float out[3], const float from[3], const float velocity[3], float dt, bool inWater, bool weightless) {
    for (int i = 0; i < 3; ++i) out[i] = from[i] + velocity[i] * dt;
    if (!inWater && !weightless) out[1] -= 0.5f * kFalls * dt * dt;
}
// Its velocity after the step: it falls, or the water stops it
inline void accelerate(float velocity[3], float dt, bool inWater, bool weightless) {
    if (inWater) for (int i = 0; i < 3; ++i) velocity[i] -= velocity[i] * dt;
    else if (!weightless) velocity[1] -= kFalls * dt;
}
}  // namespace weapon_cpp::flight
