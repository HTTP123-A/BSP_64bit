// flat_fire.h - the flight of a shell from its real muzzle speed (ours, scale plan 21.12: one game mode, ranges = history x 0.62 shown km,
// 1 km shown = 500 m in the machine). No game memory: flight.cpp (deriveRange), gun_fire.h (createShot) and the offline test
// (tests/scale_fire) use the same numbers.
//
// The game threw every shell at 45 degrees with the speed that reaches its Range there (sqrt(Range * g)) and let time run faster
// (timeScale = V0 / that speed), so a shell at 10 km climbed 1.2 km. Flat fire keeps the given V0 and timeScale 1: the gun needs only
// the low elevation for the distance (gravityArc already takes the low root), the shell flies a low arc (Yamato 10 km: 13 s, 130 m).
// Drag is not modelled (the game has none in the air), so a shell could fly far beyond its Range: the elevation is held at the one that
// reaches the Range (clampedPitch), which keeps the Range of the table a real limit, as the 45-degree throw did.
#pragma once
#include <cmath>

namespace weapons::flat_fire {
constexpr float kG = 9.81f;                                                // shots_types.h kGravity
constexpr float kPi = 3.14159265f;

struct Derived { float speed, timeScale, range; bool flat; };
// The class fields after loading. givenSpeed = Lua Speed (V0), givenRange = Lua Range. A shell that cannot reach its Range even at
// 45 degrees with its V0 (V0^2 < Range g: arcade data with 300 m/s), or flat fire off, keeps the game's 45-degree throw.
inline Derived shellFlight(float givenSpeed, float givenRange, bool flatOn) {
    const float throwSpeed = std::sqrt(givenRange * kG);
    if (!flatOn || !(givenSpeed > 0.0f) || !(givenRange > 0.0f) || givenSpeed * givenSpeed < givenRange * kG)
        return {throwSpeed, givenSpeed / throwSpeed, givenRange, false};          // as the game: Range 0 gives inf / NaN
    return {givenSpeed, 1.0f, givenRange, true};
}
// a class derived as flat fire (the fields of a loaded ShotClass)
inline bool isFlat(float speed, float timeScale, float range) { return timeScale == 1.0f && range > 0.0f && speed * speed > range * kG; }

// the low elevation (radians) that lands at `distance` on flat water; < 0 when the speed does not get that far
inline float lowElevation(float speed, float distance) {
    if (!(speed > 0.0f)) return -1.0f;
    const float s = distance * kG / (speed * speed);
    return s > 1.0f ? -1.0f : 0.5f * std::asin(s < 0.0f ? 0.0f : s);
}
inline float secondsOfFlight(float speed, float elevation) { return 2.0f * speed * std::sin(elevation) / kG; }
inline float apexOf(float speed, float elevation) { const float up = speed * std::sin(elevation); return up * up / (2.0f * kG); }
inline float distanceAt(float speed, float elevation) { return speed * speed * std::sin(2.0f * elevation) / kG; }

// The elevation of a fired flat shell: at most the one that reaches its range (aim beyond the range lands at the range, as the
// 45-degree throw did). pitch in radians above the horizon.
inline float clampedPitch(float pitch, float speed, float range) {
    const float most = lowElevation(speed, range);
    return most >= 0.0f && pitch > most ? most : pitch;
}
// Another shell of the family (other V0) fired along an aim worked out for the loaded class: the elevation that lands at the same
// distance with the other speed (the crew's range table). Unchanged when either speed cannot reach it.
inline float repitched(float pitch, float aimSpeed, float shellSpeed) {
    if (!(pitch > 0.0f) || pitch >= kPi / 4 || aimSpeed == shellSpeed) return pitch;
    const float other = lowElevation(shellSpeed, distanceAt(aimSpeed, pitch));
    return other >= 0.0f ? other : pitch;
}
}  // namespace weapons::flat_fire
