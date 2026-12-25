// missile_look.h - what a missile looks like in flight: how long its booster burns, how long it is, and the glow that keeps it in sight far away.
// Numbers and rules only, no game calls: tests/missile_look includes this file as it is, and the check of the effects layer (tools/scale_release_stage)
// reads kLooks for the boost seconds. missile_look.cpp uses the rules for the rockets of the game.
//
// Two effects per missile, both of its bullet class: TravelEfx = the look of the booster, TravelEfx2 = the look of the cruise. The first one is changed for the
// second one when the booster is out; a class without a second one keeps the first to the end.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace weapons::missile::look {
enum class Stage : uint8_t { None, Boost, Cruise };                         // None: the motor does not burn yet
enum class Flame : uint8_t { Dark, Turbojet, PlainRocket, AirToAir, Ramjet, Booster };   // how strong the fire at its tail is

inline constexpr float kToTheEnd = 1e9f;                                    // the motor burns as long as the missile flies: no second look
// boostSeconds: from the start of the motor. 0 = there is no booster, it flies on its cruise engine at once
struct Look { int32_t vehicle; float boostSeconds, metres; Flame boost, cruise; };
inline constexpr Look kLooks[] = {
    // from ships
    {970, 3.0f, 4.7f, Flame::Booster, Flame::Turbojet},                    // Harpoon
    {972, 6.0f, 6.3f, Flame::Booster, Flame::Turbojet},                    // Tomahawk
    {980, 5.0f, 11.7f, Flame::Booster, Flame::Ramjet},                     // P-1000
    {981, 5.0f, 8.2f, Flame::Booster, Flame::Turbojet},                    // YJ-18
    {983, 5.0f, 10.0f, Flame::Booster, Flame::Ramjet},                     // P-700
    {973, kToTheEnd, 4.7f, Flame::Booster, Flame::Booster},                // Standard
    {997, kToTheEnd, 7.3f, Flame::Booster, Flame::Booster},                // 5V55R
    {998, kToTheEnd, 7.5f, Flame::Booster, Flame::Booster},                // 9M83 (reserved)
    // still planes of the game (missile_kind.h "Left as"): from submarines, with 983 of the Typhoon; and AIM-54. Their fire is the EngineEfxes of the class
    {994, 2.2f, 8.2f, Flame::Booster, Flame::Turbojet},                    // Kalibr
    {995, 2.2f, 6.0f, Flame::Booster, Flame::Turbojet},                    // Granat
    {1026, kToTheEnd, 4.0f, Flame::AirToAir, Flame::AirToAir},             // AIM-54
    // from planes
    {1000, 0.0f, 6.3f, Flame::Turbojet, Flame::Turbojet},                  // AGM-109
    {1001, 0.0f, 6.0f, Flame::Turbojet, Flame::Turbojet},                  // Kh-55
    {1013, 0.0f, 6.3f, Flame::Turbojet, Flame::Turbojet},                  // AGM-109 (low85)
    {1014, 0.0f, 6.3f, Flame::Turbojet, Flame::Turbojet},                  // AGM-109 (low58)
    {1015, 0.0f, 6.0f, Flame::Turbojet, Flame::Turbojet},                  // Kh-55 (low61)
    {1010, kToTheEnd, 2.9f, Flame::AirToAir, Flame::AirToAir},             // AIM-9
    {1011, kToTheEnd, 4.2f, Flame::AirToAir, Flame::AirToAir},             // R-33
    {1029, kToTheEnd, 3.7f, Flame::AirToAir, Flame::AirToAir},             // AIM-120C
};
// a plain rocket (vehicle 0: HVAR, a barrage rocket) and a missile without a row here
inline constexpr Look kPlainRocket = {0, kToTheEnd, 1.8f, Flame::PlainRocket, Flame::PlainRocket};
inline constexpr Look kUnknownMissile = {-1, kToTheEnd, 5.0f, Flame::AirToAir, Flame::AirToAir};

constexpr const Look& lookOf(int32_t vehicle) {
    for (const Look& l : kLooks) if (l.vehicle == vehicle) return l;
    return vehicle == 0 ? kPlainRocket : kUnknownMissile;
}
constexpr bool fliesAsPlane(int32_t vehicle) { return vehicle == 994 || vehicle == 995 || vehicle == 983 || vehicle == 1026; }
constexpr float boostSecondsOf(int32_t vehicle) { return lookOf(vehicle).boostSeconds; }
constexpr float metresOf(int32_t vehicle) { return lookOf(vehicle).metres; }
constexpr float tailOf(float metres) { return -0.5f * metres; }            // along the nose, from the middle: a glow in the middle would cover the missile
// seconds below 0 (or not a number): the motor has not started
constexpr Stage stageOf(int32_t vehicle, float secondsSinceMotorStart) {
    if (!(secondsSinceMotorStart >= 0.0f)) return Stage::None;
    return secondsSinceMotorStart < boostSecondsOf(vehicle) ? Stage::Boost : Stage::Cruise;
}
constexpr Flame flameOf(int32_t vehicle, Stage stage) {
    if (stage == Stage::None) return Flame::Dark;
    return stage == Stage::Boost ? lookOf(vehicle).boost : lookOf(vehicle).cruise;
}
constexpr const char* nameOf(Stage stage) { return stage == Stage::Boost ? "boost" : stage == Stage::Cruise ? "cruise" : "none"; }

// ---- the glow. The flame of a Harpoon is a pixel wide at 1 km and gone at 3 km; a real one is seen much farther, because its light is far brighter than the
// sky behind it. A picture has no such range of brightness, so the light that a pixel cannot hold becomes size: the glow has the size of the flame while that is
// larger, and never less than leastPixels. What falls with the distance is its brightness, to a share that still shows.
struct Fire {
    float metres;                                                         // width of what glows
    float leastPixels;                                                     // in the picture, by day; the picture of the glow is soft, about this much of it is bright
    float day, night;                                                      // brightness close by, 0 .. 1. At night the eye is open: less is enough
    float halfAt;                                                          // metres: at this distance the falling part of the brightness is down to a half
};
constexpr Fire fireOf(Flame flame) {
    switch (flame) {
    case Flame::Turbojet: return {0.4f, 2.2f, 0.60f, 0.35f, 2500.0f};
    case Flame::PlainRocket: return {0.4f, 2.2f, 0.70f, 0.50f, 2500.0f};
    case Flame::AirToAir: return {0.6f, 2.8f, 0.85f, 0.65f, 4000.0f};
    case Flame::Ramjet: return {1.2f, 3.4f, 1.00f, 0.80f, 6000.0f};
    case Flame::Booster: return {1.6f, 4.0f, 1.00f, 0.90f, 8000.0f};
    default: return {0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
    }
}
inline constexpr float kLeastShare = 0.45f;                                // of the brightness, at any distance
inline constexpr float kNightPixels = 0.8f;                                // at night a point needs less size to be seen
struct Glow { float pixels = 0.0f, metres = 0.0f, brightness = 0.0f; };    // metres: the width in the world that covers these pixels there; brightness 0 = not drawn
// depth: metres in front of the camera; focal: pixels that 1 m covers at 1 m. Behind the camera, at distance 0, or with a number that is none: not drawn
inline Glow glowOf(Flame flame, float depth, float focal, bool night) {
    const Fire fire = fireOf(flame);
    if (!(depth > 0.0f) || !(focal > 0.0f) || !std::isfinite(depth) || !std::isfinite(focal) || !(fire.metres > 0.0f)) return {};
    constexpr float kClosest = 1.0f;                                      // m
    const float d = std::max(depth, kClosest);
    const float least = fire.leastPixels * (night ? kNightPixels : 1.0f);
    const float pixels = std::max(fire.metres * focal / d, least);
    const float share = kLeastShare + (1.0f - kLeastShare) / (1.0f + d / fire.halfAt);
    return {pixels, pixels * d / focal, (night ? fire.night : fire.day) * share};
}
// pixels that 1 m covers at 1 m, of a picture with so many lines; angle: from its lower to its upper edge, radians
inline float focalOf(int lines, float angle) {
    const float half = 0.5f * std::clamp(std::isfinite(angle) ? angle : 0.7f, 0.02f, 2.6f);
    return 0.5f * static_cast<float>(std::clamp(lines, 480, 8640)) / std::tan(half);
}
// ---- the haze. The game's particle shader (shaderfx/lights/particle_n0_s0.shfx) takes the haze at the place of a picture off its light, all of it at the end
// of the mission's haze (6.5 km in BSM03): a glow drawn there is black. So a glow that lies deeper is drawn on the same line of sight, but where the haze takes
// kMostHaze: the same place and size in the picture. What stands between the two places is mostly haze itself; behind land the glow stays where it is, and
// the depth of the picture hides it (missile_look.cpp isBehindLand). And it is made brighter by what the haze will take, as far as a colour goes.
struct Haze { float start = 0.0f, end = 0.0f, most = 0.0f; };              // metres, share. LensFog density at `end`; most 0 = none
inline constexpr float kMostHaze = 0.65f;
inline float hazeAt(const Haze& haze, float distance) {
    if (!(haze.most > 0.0f) || !(haze.end > haze.start)) return 0.0f;
    return std::min(haze.most, 1.0f) * std::clamp((distance - haze.start) / (haze.end - haze.start), 0.0f, 1.0f);
}
inline float drawnAt(const Haze& haze, float distance) {                   // metres from the camera, at the most `distance`
    if (hazeAt(haze, distance) <= kMostHaze) return distance;
    return std::min(distance, std::max(haze.start + (haze.end - haze.start) * (kMostHaze / std::min(haze.most, 1.0f)), 1.0f));
}
inline float throughHaze(float brightness, float share) { return std::min(brightness / (1.0f - std::clamp(share, 0.0f, kMostHaze)), 1.0f); }
// length of the model in the picture, seen from the side
inline float pixelsOf(float metres, float depth, float focal) {
    return depth > 0.0f && focal > 0.0f && std::isfinite(depth) && std::isfinite(focal) ? metres * focal / std::max(depth, 1.0f) : 0.0f;
}

// ---- the last level of detail of a mesh. "Size" there is 1 - what it covers of the picture: 0 fills it, 1 is a point. A mesh whose last level ends before 1 is not
// drawn at all when it is smaller than that: the missiles end at 0.94 .. 0.986, which hides a Harpoon of 5 m from about 100 m on, the game's own rockets and
// bombs at 0.99 .. 0.995. A missile is looked for at any distance, so its last level goes past the point.
inline constexpr float kLevelToThePoint = 2.0f;                            // above 1 also for the fade at the end of the last level (hot::fadeBySize)
inline constexpr bool endsTooEarly(float to) { return to < kLevelToThePoint; }
}  // namespace weapons::missile::look
