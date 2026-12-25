// bomb_spread.h - how far bombs dropped level from a height fall beside the place aimed at (altitude2, DESIGN.md section 2). Pure rules, no
// game types (offline test: tests/bomb_dodge). Heights in metres of the machine (the altimeter shows twice as much).
// The game scatters every bomb a little by a random drift (Wind of the rack: a constant push, so the miss grows with the height). Ours goes on
// top, for level drops only: more scatter of each bomb, and the aim error of a computer crew, one for the whole stick of a plane.
// Below kLowest nothing changes, from kWhole on it counts whole. Who applies it: own/ai/bomb_dodge.cpp, when a rack lets a bomb go.
#pragma once
#include <algorithm>
#include <cmath>

namespace bomb_spread {
constexpr float kLowest = 650.0f, kWhole = 1500.0f;                          // metres: low drops stay the game's; squadrons hold 600 m within 25
constexpr float kGameBomb = 0.0135f, kBomb = 0.021f;                         // miss of one bomb, each axis, as a share of the height: the game's own (Wind 0.3), ours
constexpr float kCrew = 0.036f;                                              // the same for the aim of a veteran computer crew
constexpr float kMost = 2.5f;                                                // no miss beyond so many times the usual one
constexpr float kRing = 1.3f;                                                // the ring of the sight holds 57 % of the bombs: 1 - exp(-1.3 * 1.3 / 2)
constexpr float kGravityNow = 9.81f;
constexpr float kSteepest = 0.2f;                                            // a plane that sinks or climbs faster than this share of its speed does not bomb level
struct Miss { float x, z; };

inline float& strength() { static float s = 1.0f; return s; }                // [bomb_dodge] spread=: 0 = the game's scatter alone
inline float share(float height) { return std::clamp((height - kLowest) / (kWhole - kLowest), 0.0f, 1.0f); }
// metres: the circle round the impact mark that holds about 57 % of the bombs of a drop by hand. The sight draws it
inline float radiusAt(float heightMetres) {
    const float height = std::max(heightMetres, 0.0f), own = kBomb * share(height) * strength();
    return kRing * height * std::sqrt(kGameBomb * kGameBomb + own * own);
}
inline bool isLevelDrop(float height, float climb, float speed) { return height > kLowest && std::fabs(climb) <= kSteepest * speed; }
inline float secondsToFall(float height, float climb) {
    return height > 0.0f ? (climb + std::sqrt(climb * climb + 2.0f * kGravityNow * height)) / kGravityNow : 0.0f;
}
// two even numbers 0 .. 1 of the simulation's stream -> a miss with the usual bell shape, `usual` metres on each axis
inline Miss missOf(float usual, float a, float b) {
    const float distance = std::min(std::sqrt(-2.0f * std::log(std::max(a, 1e-6f))), kMost) * usual, angle = 6.2831853f * b;
    return {distance * std::cos(angle), distance * std::sin(angle)};
}
inline Miss ofBomb(float height, float a, float b) { return missOf(kBomb * share(height) * strength() * height, a, b); }
// skill: SKILL_STUN 0, SPNORMAL 1, SPVETERAN 2, MPNORMAL 3, MPVETERAN 4, ELITE 5. An elite crew aims as before (robots.lua gives it no error
// anywhere): a mission script that needs its bombers to hit sets that skill
inline float crewFactor(int skill) {
    constexpr float kBySkill[] = {1.5f, 1.2f, 1.0f, 1.0f, 0.75f, 0.0f};
    return kBySkill[std::clamp(skill, 0, 5)];
}
inline Miss ofCrew(float height, int skill, float strengthOfAim, float a, float b) { return missOf(kCrew * crewFactor(skill) * share(height) * strengthOfAim * height, a, b); }
// the push (metres per second, won each second) that carries a bomb so far aside until it lands: the way the game's own drift goes, so the bomb
// flies a clean curve, and the message to other machines and the saved bomb already hold it
inline Miss pushFor(const Miss& miss, float seconds) {
    const float k = seconds > 1.0f ? 2.0f / (seconds * seconds) : 0.0f;
    return {miss.x * k, miss.z * k};
}
}  // namespace bomb_spread
