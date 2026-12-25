// rain_streaks.h - what falling rain looks like: thin faint streaks around the camera. No call of the game here (generated_effects/h8023b0_01.cpp
// draws them, tests/weather_fx/rain_streaks_test.cpp checks them offline).
// The game drew 100 mm wide pictures of a drop, in the scene file's own colour whatever the light, 51 times brighter while lightning is on: white
// teardrops. A real drop is 2-5 mm wide and is seen as a line, as long as it moves while the eye (or a film) looks. So here:
//   width    kWidth on the glass, never less than kLeastPixels on the screen: what is missing goes out of the opacity (no shimmer, no thick lines)
//   length   the way of the drop against the camera in kShutter seconds: wind, fall and the camera's own speed give direction and length
//   opacity  falls with the distance (the width in pixels, then kFadeFrom .. kFadeTo) and close to the glass
//   number   the scene file's RainDropNum x kMorePerDrop, times the weather's share of rain
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace rain_streaks {
struct V3 { float x, y, z; };
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 operator*(V3 a, float f) { return {a.x * f, a.y * f, a.z * f}; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float length(V3 a) { return std::sqrt(dot(a, a)); }

constexpr float kHalfBox = 18.0f, kAhead = 15.0f;                          // m: the drops live in a box that goes along with the camera, its middle in front of it
constexpr float kWidth = 0.007f, kLeastPixels = 1.8f;                      // the picture of a drop is soft: about half of this is seen
constexpr float kShutter = 1.0f / 30.0f, kShortest = 0.15f, kLongest = 1.6f;   // s, m, m
constexpr float kFall = 11.0f, kMostSlant = 1.2f;                          // m/s down; wind at most so many times the fall (scene files: 4 .. 200 m/s, only their direction is used)
constexpr float kNearest = 1.0f, kNearFull = 3.0f, kFadeFrom = 14.0f, kFadeTo = 32.0f;   // m in front of the camera
constexpr float kOpacity = 0.45f;
constexpr int kMorePerDrop = 6, kFewest = 300, kMost = 9000;               // 9000 x 4 corners: 16-bit indexes
constexpr float kCut = 250.0f;                                             // m/s: faster is a cut to another place, not a move

struct Drop { V3 place; float pace, gustX, gustZ, size; };
struct View { V3 eye, front; float focal, spread; };                       // focal: pixels of 1 m at 1 m; spread: tangent from the middle to a corner of the picture
struct Streak { V3 tail, way; float length, width, opacity; };             // way: unit, to the head; metres

inline int dropsFor(float sceneCount) { return std::clamp(static_cast<int>(sceneCount) * kMorePerDrop, kFewest, kMost); }
inline V3 windFor(V3 scene) {                                              // the scene's direction at the speed of real rain
    if (!(scene.y < -0.01f)) return {0.0f, -kFall, 0.0f};
    V3 v = scene * (kFall / -scene.y);
    const float across = std::sqrt(v.x * v.x + v.z * v.z), most = kMostSlant * kFall;
    if (across > most) { v.x *= most / across; v.z *= most / across; }
    return v;
}

struct Shower {
    std::vector<Drop> drops;
    V3 wind{0.0f, -kFall, 0.0f}, cameraSpeed{}, lastEye{};
    bool hasEye = false;

    void start(float sceneCount, V3 sceneWind, uint32_t seed = 1) {
        uint32_t state = seed * 2654435761u + 1u;
        const auto chance = [&](float from, float to) { state = state * 1664525u + 1013904223u; return from + (to - from) * static_cast<float>(state >> 8) / 16777216.0f; };
        wind = windFor(sceneWind);
        const float gust = 0.12f * kFall;
        drops.resize(static_cast<size_t>(dropsFor(sceneCount)));
        for (Drop& d : drops) {
            d.place = {chance(0.0f, 2 * kHalfBox), chance(0.0f, 2 * kHalfBox), chance(0.0f, 2 * kHalfBox)};
            d.pace = chance(0.8f, 1.15f); d.gustX = chance(-gust, gust); d.gustZ = chance(-gust, gust); d.size = chance(0.6f, 1.15f);
        }
        hasEye = false; cameraSpeed = {};
    }
    V3 speedOf(const Drop& d) const { return {wind.x * d.pace + d.gustX, wind.y * d.pace, wind.z * d.pace + d.gustZ}; }
    static float inBox(double at) { const double size = 2.0 * kHalfBox, r = at - size * std::floor(at / size); return static_cast<float>(r < size ? r : 0.0); }
    void step(float seconds, V3 eye) {
        if (seconds > 0.0f) {                                              // a paused game keeps its streaks as they are
            const V3 moved = hasEye ? (eye - lastEye) * (1.0f / seconds) : V3{};
            cameraSpeed = length(moved) < kCut ? cameraSpeed * 0.5f + moved * 0.5f : V3{};
            lastEye = eye; hasEye = true;
        }
        const float s = std::clamp(seconds, 0.0f, 0.1f);
        for (Drop& d : drops) { const V3 v = speedOf(d); d.place = {inBox(d.place.x + v.x * s), inBox(d.place.y + v.y * s), inBox(d.place.z + v.z * s)}; }
    }
    bool streak(const Drop& d, const View& view, Streak& out) const {      // false: not in the picture
        const V3 corner = view.eye + view.front * kAhead - V3{kHalfBox, kHalfBox, kHalfBox};
        const V3 at{corner.x + inBox(double(d.place.x) - corner.x), corner.y + inBox(double(d.place.y) - corner.y), corner.z + inBox(double(d.place.z) - corner.z)};
        const V3 to = at - view.eye;
        const float depth = dot(to, view.front);
        if (depth < kNearest || depth > kFadeTo) return false;
        const V3 seen = speedOf(d) - cameraSpeed;
        const float speed = length(seen), side = std::sqrt(std::max(dot(to, to) - depth * depth, 0.0f));
        if (!(speed > 0.01f)) return false;
        out.length = std::clamp(speed * kShutter, kShortest, kLongest);
        if (side > depth * view.spread + out.length) return false;
        const float real = kWidth * d.size, least = kLeastPixels * depth / view.focal;
        out.width = std::max(real, least);
        out.way = seen * (1.0f / speed);
        out.tail = at - out.way * out.length;
        const float close = std::clamp((depth - kNearest) / (kNearFull - kNearest), 0.0f, 1.0f), far = std::clamp((kFadeTo - depth) / (kFadeTo - kFadeFrom), 0.0f, 1.0f);
        out.opacity = kOpacity * real / out.width * close * far;
        return out.opacity > 1.0f / 255.0f;
    }
};

// ---- colour: a drop shows the sky around it, turned upside down: the scene's ambient light (and a little of its sun), so dark at night
constexpr float kOfSun = 0.12f, kOfAir = 1.0f, kInFlash = 1.5f, kPicture = 0.85f;   // kPicture: how bright the drop's picture itself is
struct Light { float shader; uint8_t red, green, blue; };                 // the shader multiplies the corner's colour by 1 + 50 x this number ("cLightningIntensity")
inline Light lightOf(const float air[3], float flash) {
    float c[3], most = 0.0f;
    for (int i = 0; i < 3; ++i) { c[i] = std::isfinite(air[i]) ? std::clamp(air[i], 0.0f, 4.0f) * kOfAir / kPicture * (1.0f + kInFlash * std::clamp(flash, 0.0f, 1.0f)) : 0.0f; most = std::max(most, c[i]); }
    if (!(most > 1e-4f)) return {(1e-4f - 1.0f) / 50.0f, 255, 255, 255};
    const auto byte = [most](float v) { return static_cast<uint8_t>(v / most * 255.0f + 0.5f); };
    return {(most - 1.0f) / 50.0f, byte(c[0]), byte(c[1]), byte(c[2])};
}
}  // namespace rain_streaks
