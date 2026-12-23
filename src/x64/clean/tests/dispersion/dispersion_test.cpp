// dispersion_test.cpp - [realism] range dispersion (own/weapons/dispersion.h) against the historical bands, and two plants that must fail.
// Shells: a 16"/14" gun, V0 730 m/s, vacuum flight; the 50 % zone along the line of fire (spread of the middle half of the falls) at 10 and
// 30 km real must lie in 60-110 m and 180-320 m (Iowa / Yamato range tables: 200-300 m at 25-30 km) and grow with the range.
// Torpedoes: the 50 % zone across the track after 2 and 8 km (unguided, gyro error only): 8 km in 100-200 m, 4x the 2 km one.
// The game's scale (k) multiplies every distance alike, so the zones are shares of the range: they hold at any k.
#define BSP_DISPERSION_NO_INI
#include "own/weapons/dispersion.h"
#include <cstdio>
#include <vector>
using namespace weapons::dispersion;
namespace {
constexpr float kGravity = 9.81f, kV0 = 730.0f;
constexpr int kShots = 40000;
float middleHalf(std::vector<float> v) {                                    // the 50 % zone: 75th minus 25th percentile
    std::sort(v.begin(), v.end());
    return v[v.size() * 3 / 4] - v[v.size() / 4];
}
float shellZone(const Settings& s, float range, bool flatPlant) {
    const float angle = 0.5f * std::asin(kGravity * range / (kV0 * kV0));
    std::vector<float> falls;
    for (int i = 0; i < kShots; ++i) {
        const float f = flatPlant ? 1.0f + s.shellSpeedSigma * normal(unitOf(mixed(i)), unitOf(mixed(i + 7)), 3.0f) * 10000.0f / range
                                  : shellSpeedFactor(s, bitsOf(float(i) * 0.37f), static_cast<uint32_t>(i % 4));
        const float v = kV0 * f;
        falls.push_back(v * v * std::sin(2.0f * angle) / kGravity);
    }
    return middleHalf(falls);
}
float torpedoZone(const Settings& s, float run) {
    std::vector<float> across;
    for (int i = 0; i < kShots; ++i) across.push_back(run * std::sin(torpedoGyroError(s, nextUnit(), nextUnit())));
    return middleHalf(across);
}
struct Verdict { bool ok; float near, far, torpedoNear, torpedoFar; };
Verdict judge(const Settings& s, bool flatPlant) {
    Verdict v{};
    v.near = shellZone(s, 10000.0f, flatPlant); v.far = shellZone(s, 30000.0f, flatPlant);
    v.torpedoNear = torpedoZone(s, 2000.0f); v.torpedoFar = torpedoZone(s, 8000.0f);
    v.ok = v.near >= 60.0f && v.near <= 110.0f && v.far >= 180.0f && v.far <= 320.0f && v.far > 2.5f * v.near &&
           v.torpedoFar >= 100.0f && v.torpedoFar <= 200.0f && v.torpedoFar > 3.5f * v.torpedoNear;
    return v;
}
}
int main() {
    int bad = 0;
    float sum = 0.0f, most = 0.0f;
    for (int i = 0; i < kShots; ++i) { const float f = shellSpeedFactor(kDefaults, bitsOf(float(i)), 0); sum += f; most = std::max(most, std::fabs(f - 1.0f)); }
    if (std::fabs(sum / kShots - 1.0f) > 0.0005f || most > kDefaults.shellSpeedSigma * kDefaults.mostSigmas + 1e-6f) { printf("FAIL speed factor: mean %.5f, most %.5f\n", sum / kShots, most); ++bad; }
    const Verdict d = judge(kDefaults, false);
    printf("shells 50%% zone along the line: 10 km %.0f m, 30 km %.0f m; torpedoes across: 2 km %.0f m, 8 km %.0f m\n", d.near, d.far, d.torpedoNear, d.torpedoFar);
    if (!d.ok) { printf("FAIL defaults outside the historical bands\n"); ++bad; }
    Settings off = kDefaults; off.isOn = false;                               // plant 1: no error at all (the game before)
    if (judge(off, false).ok) { printf("FAIL plant 1 (no dispersion) passed\n"); ++bad; }
    if (judge(kDefaults, true).ok) { printf("FAIL plant 2 (an error that does not grow with the range) passed\n"); ++bad; }
    printf(bad ? "realism dispersion: FAILED\n" : "realism dispersion: ok, 2 plants caught\n");
    return bad;
}
