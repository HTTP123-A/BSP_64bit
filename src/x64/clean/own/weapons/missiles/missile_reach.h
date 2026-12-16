// missile_reach.h - "fire only if it can hit" (owner 17/12 01:40: "if the plane is not yet inside 1.1x or 1.2x of the range, don't fire;
// a function that estimates it will hit inside the range, then fire"). B10.42: a Burke's SAMs went at a B6N formation 8.6 km out (the gun's
// range is the bullet's Range 18000, the missile's reach 7200), ran out of fuel and dived into the sea.
//
// One table, one row per ship missile, the numbers of smartweapons.lua (SmartMissile / SmartSamProfiles x SmartStandard):
//   speed:    m/s it flies at (SmartMissile cruise; SAM: SmartStandard.cruise 700 x profile speed);
//   lifetime: s it can fly (SAM flightTime; the anti-ship laws have no fuel: range / speed);
//   range:    m it can reach (SmartMissile range; SAM flightRange);
//   margin:   the share of the range it is fired at (owner: hold until range / 1.1..1.2). SAMs 0.9 = SmartStandard.acquireRange 6500 / 7200,
//             what luaStandardFindTarget already takes; anti-ship 0.85.
// The estimate: the target moves on at its velocity; the missile leaves after the slow cell / tube exit (cell_launch.h) and then flies at
// its speed. The first time t (<= lifetime) at which the missile can be where the target is gives the intercept; it is fired only when
// that point is inside margin x range. tools/msl_groups/flight_sim.cpp checks the table against smartweapons.lua and the estimate against
// the real flight (stepShot on the game's Lua).
// Users: gun.h crewAcceptsTarget (the gunnery AI of every launcher, the player's ship included), missile_flight.cpp (the player's own
// shot out of reach: "OUT OF RANGE"). No game headers here so the offline test runs the exact same code.
#pragma once
#include <cmath>
#include <cstdint>
#include "cell_launch.h"

namespace weapons::missile::reach {
struct Row { int32_t vehicle; float speed, lifetime, range, margin; };
constexpr float kAntiShipMargin = 0.85f;                                    // fire at 85 % of the range: range / 1.18
constexpr float kSamMargin = 6500.0f / 7200.0f;                             // SmartStandard.acquireRange / flightRange of the Standard (0.903)
inline constexpr Row kRows[] = {
    {970, 223.5f, 9000.0f / 223.5f, 9000.0f, kAntiShipMargin},             // Harpoon
    {972, 196.0f, 14000.0f / 196.0f, 14000.0f, kAntiShipMargin},           // Tomahawk
    {980, 350.0f, 12000.0f / 350.0f, 12000.0f, kAntiShipMargin},           // P-1000
    {981, 230.0f, 10000.0f / 230.0f, 10000.0f, kAntiShipMargin},           // YJ-18 (sprint 380 only in its last 4 km: not counted)
    {983, 340.0f, 12000.0f / 340.0f, 12000.0f, kAntiShipMargin},           // P-700
    {973, 700.0f * 0.90f, 20.0f, 7200.0f, kSamMargin},                     // Standard
    {997, 700.0f * 1.05f, 25.0f, 9000.0f, kSamMargin},                     // 5V55R
    {998, 700.0f * 0.98f, 22.0f, 8100.0f, kSamMargin},                     // 9M83
};
constexpr const Row* rowOf(int32_t vehicle) {
    for (const Row& r : kRows) if (r.vehicle == vehicle) return &r;
    return nullptr;
}

struct V { float x, y, z; };
struct Intercept { bool hits; float seconds, distance; };
// metres the missile has flown t seconds after the launch: the exit, then its speed
inline float flown(const Row& r, float t) {
    using namespace cell;
    if (t <= kCellExitSeconds) return (kCellExitStartSpeed + 0.5f * (kCellExitEndSpeed - kCellExitStartSpeed) * t / kCellExitSeconds) * t;
    const float exit = 0.5f * (kCellExitStartSpeed + kCellExitEndSpeed) * kCellExitSeconds;
    return exit + r.speed * (t - kCellExitSeconds);
}
// where and when a missile from `from` meets a target at `at` moving at `velocity` (straight line at its speed, no turns counted)
inline Intercept estimate(const Row& r, const V& from, const V& at, const V& velocity) {
    constexpr float kStep = 0.05f;                                          // the fixed step
    for (float t = 0.0f; t <= r.lifetime; t += kStep) {
        const float x = at.x + velocity.x * t - from.x, y = at.y + velocity.y * t - from.y, z = at.z + velocity.z * t - from.z;
        const float d = std::sqrt(x * x + y * y + z * z);
        if (flown(r, t) >= d) return Intercept{d <= r.margin * r.range, t, d};
    }
    return Intercept{false, r.lifetime, flown(r, r.lifetime)};
}
// the gate: a vehicle not in the table (a missile this file does not know) is not held back here
inline bool canHit(int32_t vehicle, const V& from, const V& at, const V& velocity) {
    const Row* const r = rowOf(vehicle);
    return r == nullptr || estimate(*r, from, at, velocity).hits;
}
}  // namespace weapons::missile::reach
