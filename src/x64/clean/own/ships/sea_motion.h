// sea_motion.h - how a ship rolls and pitches in the sea of the mission (HEEL2 with [heel] sea=1, feature F1 of docs/proposals/NEW_FEATURES_1222.md).
// Pure numbers: heel.cpp feeds them, tests/ships/sea_motion_test.cpp checks them. Replaces the exe patch WAVEROLL for the water forces, which rolled
// every ship with the same 8 s roll and 6.3 s pitch on the computer's clock (pause and 2x speed did not touch it) and ignored hull and heading.
//
//   The sea    size  = WaveHeight x 0.005 x sqrt(choppiness x 2/3), x 1.5 in rain        WAVEROLL's own measure, without its calm cut
//              Hs    = hs_per_size x size                                                 scenes: WaveHeight 50..250 (500 in three), choppiness
//                                                                                         1.3..3.8 -> Hs about 0.5..2.5 m, at most ~6 m (Beaufort 3..7)
//              Tp    = 4.97 sqrt(Hs)          Pierson-Moskowitz peak period (Hs = 0.21 U^2/g, Tp = 7.14 U/g)
//              Lw    = g Tp^2 / (2 pi)        deep-water wave length
//              slope = share pi Hs / Lw       the wave slope a hull feels (share 0.6 of the steepest)
//              The waves run along the wind of the ocean spectrum (ocean/sea_state.h; unknown: taken as quartering).
//   One ship   we    = |w - w^2 V cos(mu) / g|, at least 0.2 w     encounter frequency; mu between the heading and the run of the waves
//              roll  forcing = slope sqrt(0.15 + 0.85 sin^2 mu) / (1 + (2B/Lw)^2)    a wide hull in short waves feels less of them
//              pitch forcing = slope sqrt(0.15 + 0.85 cos^2 mu) / (1 + (L/Lw)^2)     a long hull in short waves feels much less
//              angle'' = wn^2 (forcing sin(phase) - angle) - 2 zeta wn angle'          wn: own period (roll: IMO in heel.cpp; pitch 0.5 sqrt(L))
//              Near we = wn the angle grows to forcing / (2 zeta): a Fletcher (roll 9.6 s) in Hs 4 m beam seas rolls ~9 deg, Iowa (13 s) ~2 deg.
//   Only + - * / and sqrt: the same numbers on every machine and every x87 setting.
#pragma once
#include <cmath>

namespace ships::sea {
constexpr float kPi = 3.14159265f, kTwoPi = 6.28318531f, kGravity = 9.81f, kDegree = kPi / 180.0f;

struct SeaSettings {                                                         // [heel] of bsp_ultra.ini (heel.cpp reads them)
    bool isOn = false;                                                       // sea=1
    float hsPerSize = 1.2f;                                                  // sea_hs: metres of Hs per unit of WAVEROLL's size
    float slopeShare = 0.6f;                                                 // sea_slope
    float scale = 1.0f;                                                      // sea_scale: times both forcings
    float rollZeta = 0.15f, pitchZeta = 0.35f;                               // sea_zeta_roll, sea_zeta_pitch (bilge keels, real hulls: 0.05..0.2 / 0.3..0.5)
    float mostRollDegrees = 20.0f, mostPitchDegrees = 6.0f;                  // sea_most_roll, sea_most_pitch
};

inline float clampedTo(float x, float low, float high) { return x < low ? low : (x > high ? high : x); }
inline bool isFinite(float x) { return x == x && x - x == 0.0f; }

// sine of any angle that wrapPhase has brought to [-pi, pi]; error below 4e-6
inline float sineOf(float x) {
    x = clampedTo(x, -kPi, kPi);
    if (x > 0.5f * kPi) x = kPi - x;
    else if (x < -0.5f * kPi) x = -kPi - x;
    const float x2 = x * x;
    return x * (1.0f - x2 / 6.0f * (1.0f - x2 / 20.0f * (1.0f - x2 / 42.0f * (1.0f - x2 / 72.0f))));
}
inline float wrapPhase(float p) {
    if (!isFinite(p) || std::fabs(p) > 1.0e4f) return 0.0f;                 // broken: start the wave again
    while (p > kPi) p -= kTwoPi;
    while (p < -kPi) p += kTwoPi;
    return p;
}

// ---- the sea of the mission
struct Sea { float hs, period, length, slope, frequency; };                 // m, s, m, rad, rad/s; hs 0 = flat
inline float sizeOf(float waveHeight, float choppiness, bool isRaining) {
    if (!isFinite(waveHeight) || !isFinite(choppiness)) return 0.0f;
    float size = std::fmax(waveHeight, 0.0f) * 0.005f * std::sqrt(std::fmax(choppiness, 0.0f) * 0.6666667f);
    if (isRaining) size *= 1.5f;
    return size;
}
inline Sea seaOf(float size, const SeaSettings& s) {
    const float hs = clampedTo(size * s.hsPerSize, 0.0f, 12.0f);
    if (!(hs > 0.05f)) return {0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    const float period = std::fmax(4.97f * std::sqrt(hs), 2.0f);
    const float length = kGravity * period * period / kTwoPi;
    return {hs, period, length, clampedTo(s.slopeShare * kPi * hs / length, 0.0f, 0.3f), kTwoPi / period};
}

// ---- what one ship feels: amplitudes of the two angles (rad) and how fast the waves meet it
struct Forcing { float roll, pitch, frequency; };
// headingCos: cos(mu), mu between the ship's heading and the run of the waves (1 = following sea, -1 = head sea)
inline Forcing forcingOf(const Sea& sea, float beam, float length, float forwardSpeed, float headingCos, float scale) {
    if (!(sea.hs > 0.0f) || !(sea.length > 0.0f)) return {0.0f, 0.0f, 0.0f};
    const float c = clampedTo(isFinite(headingCos) ? headingCos : 0.0f, -1.0f, 1.0f), c2 = c * c;
    const float v = clampedTo(isFinite(forwardSpeed) ? forwardSpeed : 0.0f, -30.0f, 40.0f);
    const float w = sea.frequency;
    const float met = std::fabs(w - w * w * v * c / kGravity);
    const float b = 2.0f * std::fmax(beam, 0.5f) / sea.length, l = std::fmax(length, 2.0f) / sea.length;
    const float roll = sea.slope * std::sqrt(0.15f + 0.85f * (1.0f - c2)) / (1.0f + b * b);
    const float pitch = sea.slope * std::sqrt(0.15f + 0.85f * c2) / (1.0f + l * l);
    return {roll * scale, pitch * scale, std::fmax(met, 0.2f * w)};
}
inline float pitchPeriodOf(float length) { return clampedTo(0.5f * std::sqrt(std::fmax(length, 1.0f)), 2.0f, 12.0f); }

// ---- one angle that the waves drive (semi-implicit Euler; steps of at most 0.05 s, so stable for own periods of 2 s and more)
struct Oscillator { float angle, rate, phase; };
inline void step(Oscillator& o, float forcing, float natural, float zeta, float met, float seconds, float most) {
    if (!(seconds > 0.0f) || !isFinite(seconds)) return;
    const int parts = seconds > 0.05f ? static_cast<int>(clampedTo(seconds / 0.05f + 0.999f, 1.0f, 20.0f)) : 1;
    const float dt = seconds / static_cast<float>(parts);
    for (int i = 0; i < parts; ++i) {
        o.phase = wrapPhase(o.phase + met * dt);
        o.rate += (natural * natural * (forcing * sineOf(o.phase) - o.angle) - 2.0f * zeta * natural * o.rate) * dt;
        o.angle += o.rate * dt;
        if (o.angle > most) { o.angle = most; o.rate = std::fmin(o.rate, 0.0f); }
        if (o.angle < -most) { o.angle = -most; o.rate = std::fmax(o.rate, 0.0f); }
    }
    if (!isFinite(o.angle) || !isFinite(o.rate)) o = {0.0f, 0.0f, 0.0f};
}
}  // namespace ships::sea
