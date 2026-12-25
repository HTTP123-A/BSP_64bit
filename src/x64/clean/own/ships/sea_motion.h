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
// the sea of a given Hs (m): period, length and slope as for the scene's own (ocean/sea_state.h feltOf: the Hs the picture shows)
inline Sea seaOfHs(float hsWanted, const SeaSettings& s) {
    const float hs = clampedTo(isFinite(hsWanted) ? hsWanted : 0.0f, 0.0f, 12.0f);
    if (!(hs > 0.05f)) return {0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    const float period = std::fmax(4.97f * std::sqrt(hs), 2.0f);
    const float length = kGravity * period * period / kTwoPi;
    return {hs, period, length, clampedTo(s.slopeShare * kPi * hs / length, 0.0f, 0.3f), kTwoPi / period};
}
inline Sea seaOf(float size, const SeaSettings& s) { return seaOfHs(size * s.hsPerSize, s); }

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

// ---- bow spray ([heel] spray=1 with sea=1, F2 step 4 of docs/proposals/sea_state_f2.md): the bow plunges into a head or bow sea fast enough to throw water.
//   v_b = -pitch rate x L/2          the pitch angle is positive bow up (heel.cpp): a bow that falls into the water has a negative rate
//   spray when r x v_b > 1.2 m/s, forward speed > 8 m/s, cos(mu) < -0.3 (head or bow sea) and 2 s of game time since the last spray of this ship.
//   r: how hard this one plunge is. The sea of F1 is one sine, so without r a ship sprays on every wave it meets (a Fletcher at 30 kn into
//   Hs 3 m every 4 s, one encounter period). A real sea is irregular: the plunges of a narrow-band sea have Rayleigh amplitudes (Longuet-Higgins
//   1952; Ochi 1964 used the same law for the chance of slamming and deck wetness per encounter: P = exp(-threshold^2 / mean square)). F1's sine
//   is a typical wave, not the significant one (its slope is 0.6 of the steepest, near the rms 0.71 of a sine), so r is drawn per plunge from
//   a Rayleigh law of mean square 1: P(r > x) = exp(-x^2), r = sqrt(-ln u). A Fletcher (bow 1.85 m/s in Hs 3 m) then
//   sprays on two of three plunges (1.2; it was 1.5 = half of them: next to nothing at Hs 2 .. 2.8 m), in a calm sea (0.1 m/s) never.
//   r is drawn when the bow starts down (v_b crosses 0) from a hash of the ship and the count of its plunges: for the picture only, no gameplay.
// The effect (heel.cpp startBowSprays, on the main step): at front x bowShare L on the water, only within 3 km of the camera, at most 16 alive at once.
struct SpraySettings {
    bool isOn = false;                                                       // [heel] spray=1 (needs sea=1)
    float leastBowSpeed = 1.2f;                                              // m/s down into the water
    float leastForward = 8.0f;                                               // m/s ahead
    float mostHeadingCos = -0.3f;                                            // a head or bow sea
    float leastGap = 2.0f;                                                   // s of game time between two sprays of one ship
    float bowShare = 0.48f;                                                  // the spray starts at front x this x L
    float reach = 3000.0f;                                                   // m from the camera
    float life = 2.5f;                                                       // s a started spray is counted alive (tools/sea/green_water_layer.py checks it)
};
constexpr int kMostSprays = 16;                                              // alive at once, all ships together
inline float bowSpeedOf(const Oscillator& pitch, float length) { return -pitch.rate * 0.5f * length; }
// every comparison is false for a broken number: no spray then. plunge: r of the plunge going on (1 = the sine itself)
inline bool spraysNow(const Oscillator& pitch, float length, float forwardSpeed, float headingCos, float sinceLast, const SpraySettings& s, float plunge = 1.0f) {
    return s.isOn && plunge * bowSpeedOf(pitch, length) > s.leastBowSpeed && forwardSpeed > s.leastForward && headingCos < s.mostHeadingCos &&
           sinceLast >= s.leastGap;
}
constexpr unsigned kSeedFactor = 2654435769u, kCountFactor = 2246822507u, kMixStart = 1779033703u;   // 2^32 / the golden ratio; murmur3's mixer; sqrt(2)
// a number in (0, 1] from a ship's seed and the count of its plunges (splitmix32-like mixing; the same on every machine)
inline float unitOf(unsigned seed, unsigned count) {
    unsigned x = seed * kSeedFactor + count * kCountFactor + kMixStart;
    x ^= x >> 16; x *= 0x7FEB352Du; x ^= x >> 15; x *= 0x846CA68Bu; x ^= x >> 16;
    return (static_cast<float>(x >> 8) + 1.0f) * (1.0f / 16777216.0f);
}
inline float rayleighOf(float unit) { return std::sqrt(-std::log(clampedTo(unit, 1e-7f, 1.0f))); }   // P(r > x) = exp(-x^2), mean square 1
// one ship's plunges: a new r whenever the bow starts down; returns the r of the plunge going on
struct Plunges {
    float lastBow = 0.0f, size = 1.0f;
    unsigned count = 0;
    float next(float bowSpeed, unsigned seed) {
        if (!(lastBow > 0.0f) && bowSpeed > 0.0f) size = rayleighOf(unitOf(seed, count++));
        lastBow = isFinite(bowSpeed) ? bowSpeed : 0.0f;
        return size;
    }
};
// the sprays alive: their start times (game time). take() gives a place when fewer than kMostSprays are younger than life; a clock that went back
// (a new mission) frees the place
struct SprayRoom {
    float started[kMostSprays] = {-1e9f, -1e9f, -1e9f, -1e9f, -1e9f, -1e9f, -1e9f, -1e9f, -1e9f, -1e9f, -1e9f, -1e9f, -1e9f, -1e9f, -1e9f, -1e9f};
    bool take(float now, float life) {
        if (!isFinite(now)) return false;
        for (float& t : started)
            if (!(now - t < life) || t > now) { t = now; return true; }
        return false;
    }
    int alive(float now, float life) const {
        int n = 0;
        for (float t : started) n += now - t < life && t <= now;
        return n;
    }
};
}  // namespace ships::sea
