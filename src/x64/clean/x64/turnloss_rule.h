// turnloss_rule.h : speed loss in turns, the rule alone (no game memory). Design: BSP_Source docs\proposals\turn_speed_loss.md part 2.
// Used by x64\turnloss.inc (inside AxialHook of shipphys, [shipphys] mode=replace) and by tests\turnloss_test.cpp (offline numbers).
//   c        = clamp(0.10 + 2 B/L, 0.15, 0.40) * k_type * c_scale        share of speed lost in a steady full-rudder turn
//   q        = clamp(yaw rate now / yaw rate at full rudder, 0, 1)
//   f_tgt    = 1 - min(c q^2 + drift sin(beta)^2, max_loss)
//   f       <- f + (f_tgt - f) * x / (1 + x),  x = dt / tau              tau_in when losing, tau_out = 1.5 tau_in when recovering
//   target'  = max(target * f, floor)  (target < floor: unchanged)
// Only + - * / and compares: the same result on every machine (no exp, no CRT).
#pragma once
#include <cstdint>

namespace turnloss {

// unit kind ids of 0x746B90 (the same as shipphys UnitType / HEEL2)
enum : uint32_t { kDD = 7, kSS = 8, kCV = 9, kCruiser = 0x0A, kCargo = 0x0B, kLS = 0x0C, kBB = 0x0D, kPT = 0x0E };

struct Tune {
    float c_scale = 1.0f;     // multiplies every c (0.5 mild, 1 default, 1.25 heavy)
    float drift = 0.0f;       // d: weight of sin(drift angle)^2
    float pt = 0.4f;          // k_type torpedo boat
    float cargo = 1.1f;       // k_type cargo / landing ship
    float sub = 0.8f;         // k_type submarine
    float floor = 3.0f;       // m/s: never aims below this, no loss below this target
    float max_loss = 0.6f;
    float tau_ratio = 1.5f;   // tau_out / tau_in
};

struct Ship { float c = 0, tau_in = 3, tau_out = 4.5f; };

inline float Clamp(float x, float a, float b) { return x < a ? a : (x > b ? b : x); }

inline float KType(uint32_t kind, const Tune& t) {
    switch (kind) {
    case kPT: return t.pt;
    case kCargo: case kLS: return t.cargo;
    case kSS: return t.sub;
    default: return 1.0f;
    }
}

// L length m (cls+0xA0), B beam m (cls+0xA4), top speed m/s (cls+0x500)
inline Ship ShipOf(float L, float B, float top, uint32_t kind, const Tune& t) {
    Ship s;
    if (!(L > 1.0f) || !(B > 0.0f) || !(top > 0.1f)) { s.c = 0; return s; }   // no data: no loss
    s.c = Clamp(0.10f + 2.0f * B / L, 0.15f, 0.40f) * KType(kind, t) * t.c_scale;
    s.tau_in = Clamp(0.8f * L / top, 3.0f, 15.0f);
    s.tau_out = t.tau_ratio * s.tau_in;
    return s;
}

// q: share of a hard turn (0..1); sinb2: sin(drift angle)^2; returns the new factor f
inline float Step(float f, const Ship& s, float q, float sinb2, float dt, const Tune& t) {
    if (!(f > 0.0f && f <= 1.0f)) f = 1.0f;                                        // NaN / first use
    q = Clamp(q, 0.0f, 1.0f);
    float loss = s.c * q * q + t.drift * Clamp(sinb2, 0.0f, 1.0f);
    if (loss > t.max_loss) loss = t.max_loss;
    const float ft = 1.0f - loss;
    const float tau = ft < f ? s.tau_in : s.tau_out;
    const float x = dt > 0.0f ? dt / tau : 0.0f;
    return f + (ft - f) * (x / (1.0f + x));
}

inline float Target(float target, float f, const Tune& t) {
    if (!(target >= t.floor)) return target;          // slow, astern, NaN: as it was
    const float e = target * f;
    return e > t.floor ? e : t.floor;
}

}  // namespace turnloss
