// dispersion.h - [realism] range dispersion of unguided shots (owner 22.12: "ngu loi hay dan khi ban xa nen co ti le trat cao hon").
// What the game already does: a shell leaves the barrel inside a cone (Ammunition::scatter = "Throw" of deviceclasses.lua, BB 0.015 rad,
// gun_fire.h scattered()), so its miss across the line of fire grows with the range, and the elevation part of the cone moves the fall along
// the line most at flat angles and hardly at all near 45 degrees. Torpedoes have no error at all: the fan of the tubes only (tubeAngle).
// Ours, on top (no game random number is drawn, so the rest of the simulation keeps its numbers):
//   shells       the muzzle speed of each shell is off by a normal error (sigma shell_speed_sigma, 0.3 %: worn barrels, powder temperature,
//                shell weight - the main source of the long axis of a real salvo). The range goes with V0^2, so the fall moves by 2 x that
//                share of the range: a 50 % zone of 1.349 x 2 x 0.003 = 0.81 % of the range along the line (30 km real: 243 m, Iowa/Yamato
//                tables 200-300 m), growing with the range at every angle. Drawn from the shell's synced cone numbers (scatterTurn,
//                scatterOut), so every computer of a network game gets the same speed.
//   torpedoes    unguided ones only (ShotClass::homingYawRate 0): a gyro error of the heading (sigma torpedo_gyro_sigma_deg, 0.75 deg: about
//                +-1.5 deg for 95 %), so the miss across the track grows with the run: 1 km -> 13 m sigma, 8 km -> 105 m.
//                The speed error of +-3 % is not here: the swim speed is read from the class by the exe's water step (vcall 102) each step.
//   bombs, depth charges, guided missiles, homing torpedoes, bullets and flak: unchanged.
// All errors are clamped to +-3 sigma. [realism] dispersion=0 = the game as before.
#pragma once
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); }

namespace weapons::dispersion {
struct Settings {
    bool isOn;
    float shellSpeedSigma;                 // share of the muzzle speed
    float torpedoGyroSigmaDegrees;
    float mostSigmas;
};
constexpr Settings kDefaults{true, 0.003f, 0.75f, 3.0f};
constexpr float kRadiansPerDegree = 0.017453293f;
constexpr float kTwoPi = 6.2831853f;
constexpr uint32_t kGoldenStep = 2654435769u;                                // 2^32 / golden ratio: spreads neighbouring seeds
constexpr uint32_t kStreamStart = 1831565813u;

inline uint32_t mixed(uint32_t x) {                                            // a hash of 32 bits (lowbias32): equal inputs, equal outputs everywhere
    x ^= x >> 16; x *= 0x7FEB352Du; x ^= x >> 15; x *= 0x846CA68Bu; x ^= x >> 16;
    return x;
}
inline float unitOf(uint32_t bits) { return (static_cast<float>(bits >> 8) + 0.5f) * (1.0f / 16777216.0f); }   // (0, 1)
inline uint32_t bitsOf(float f) { uint32_t b; std::memcpy(&b, &f, sizeof b); return b; }
// a normal number from two uniform ones in (0, 1) (Box-Muller), clamped to +-most
inline float normal(float u1, float u2, float most) {
    const float z = std::sqrt(-2.0f * std::log(u1)) * std::cos(kTwoPi * u2);
    return std::clamp(z, -most, most);
}
// the factor of a shell's muzzle speed, from numbers every computer has (the cone of the shot)
inline float shellSpeedFactor(const Settings& s, uint32_t seedA, uint32_t seedB) {
    if (!s.isOn || s.shellSpeedSigma <= 0.0f) return 1.0f;
    const uint32_t h = mixed(seedA ^ mixed(seedB + kGoldenStep));
    return 1.0f + s.shellSpeedSigma * normal(unitOf(h), unitOf(mixed(h)), s.mostSigmas);
}
// the heading error of an unguided torpedo, radians
inline float torpedoGyroError(const Settings& s, float u1, float u2) {
    return s.isOn && s.torpedoGyroSigmaDegrees > 0.0f ? s.torpedoGyroSigmaDegrees * kRadiansPerDegree * normal(u1, u2, s.mostSigmas) : 0.0f;
}
// our own number stream for the torpedoes (made by the host only: gun_fire.h isMadeByHost)
inline float nextUnit() {
    // Host authority does not serialize gun jobs. Each draw advances the stream once.
    static std::atomic<uint32_t> state{kStreamStart};
    uint32_t prior = state.load(std::memory_order_relaxed), next;
    do {
        next = mixed(prior + kGoldenStep);
    } while (!state.compare_exchange_weak(prior, next, std::memory_order_relaxed));
    return unitOf(next);
}
#ifndef BSP_DISPERSION_NO_INI
inline const Settings& settings() {                                            // [realism] of bsp_ultra.ini, once
    static const Settings s = [] {
        Settings r = kDefaults;
        r.isOn = ultra::IniInt("realism", "dispersion", 1) != 0;
        r.shellSpeedSigma = std::clamp(ultra::IniFloat("realism", "shell_speed_sigma", r.shellSpeedSigma), 0.0f, 0.05f);
        r.torpedoGyroSigmaDegrees = std::clamp(ultra::IniFloat("realism", "torpedo_gyro_sigma_deg", r.torpedoGyroSigmaDegrees), 0.0f, 5.0f);
        return r;
    }();
    return s;
}
#endif
}  // namespace weapons::dispersion
