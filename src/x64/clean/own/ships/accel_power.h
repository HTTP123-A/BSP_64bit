// accel_power.h - J3 (owner 21/12 18:44, NEW_FEATURES F4): a ship gains and loses speed by its displacement, shaft power and hull form, the rule
// alone (no game memory). Used by hydro.cpp drive (0x92D300) with [realism] accel_power=1 and by tests/accel_power (offline speed curves).
//
//   u = v / V (V = the class's top speed in the game), t in game seconds, tau = F x m' V_h / T  (F = 0.31: tactical times = history x 0.31,
//   the same rule as MOD realism_stage zz_realism_ships.lua; m' = 1.08 x full-load tonnes (surge added mass); T = eta P / V_h, eta 0.55)
//   du/dt = (thrust(u) - drag(u)) / tau
//     thrust ahead, full power:  min(bollard, 1 / u)          constant power, at most `bollard` x the thrust at full speed (torque limit)
//     thrust easing (player):    p_aim / max(u, 1 / bollard)  p_aim = aim x drag(aim): the power that holds the speed ordered -> coasts down
//     thrust astern:             -astern                      engines reversed (also when moving astern and asked for more astern)
//     no engine (jammed, dead):  0                            drifts on the water's drag
//     drag(u) = c1 u + c2 u^2 + c3 u^3, c1 + c2 + c3 = 1 (drag = full-speed thrust at V): c3 = wave share by Froude number (a destroyer
//               at Fn 0.55 meets a steep wall near its top speed, a battleship at Fn 0.28 hardly), 0 for planing boats and submerged boats
// Speeds are clamped at the speed ordered (as the game's step towards it). The AI keeps the game's braking as a floor (the class's
// Retardation, with the crew's assist): its avoidance plans a stop on v^2 / (2 x Retardation) (ship_avoidance.cpp turnSpeed at +508h), so an
// AI ship never stops later than before. Only the player's ship coasts on a small cut of the throttle.
// Only + - * / sqrt and compares: the same result on every machine.
#pragma once
#include <cstdint>

namespace accel_power {

enum Hull : int { kDisplacement = 0, kPlaning = 1, kSubmarine = 2 };
struct ClassPower { int id; float tonnes, shp, kn, length; Hull hull; float subTonnes, subShp, subKn; };   // accel_power_table.h

struct Tune {
    bool isOn = false;
    bool coasts = true;        // the player's ship eases its power (coasts) on a cut of at most coastGap; off: as the AI
    int log = 0;               // 1: the player's ship, 2: every ship
    float timeF = 0.31f;       // game time = real time x this (realism.py F = K x E = 0.62 x 0.5)
    float eta = 0.55f;         // propulsive efficiency
    float addedMass = 1.08f;   // m' / m in surge
    float bollard = 1.6f;      // thrust at a standstill / thrust at full speed
    float astern = 0.63f;      // astern thrust / thrust at full speed: braking from low speed is at least the realism Retardation (1 / 1.59 tau)
    float linear = 0.08f;      // c1: share of the drag linear in the speed (displacement hulls)
    float planingLinear = 0.25f;
    float waveMost = 0.5f;     // c3 at Fn >= 0.55
    float coastGap = 0.5f;     // a cut of more than this share of V (or to below stopBand): engines astern
    float stopBand = 0.1f;
};

struct Fit { float tau = 0, c1 = 0, c2 = 1, c3 = 0; };                       // tau in game seconds; the drag shape
inline float Clamp(float x, float a, float b) { return x < a ? a : (x > b ? b : x); }
inline float Sqrt(float x) {                                                // Newton on float: no CRT, the same everywhere (x > 0)
    if (!(x > 0.0f)) return 0.0f;
    float r = x > 1.0f ? x * 0.5f : 1.0f;
    for (int i = 0; i < 40; ++i) r = 0.5f * (r + x / r);
    return r;
}
constexpr float kKnot = 0.514444f, kHp = 745.7f, kGravity = 9.81f;
constexpr float kT90Constant = 1.4722f;                                     // atanh(0.9) of realism.py (constant thrust): MaxAccel = V / (F x 1.4722 tau)

inline Fit shapeOf(float tau, float froude, Hull hull, bool submerged, const Tune& t) {
    Fit f;
    f.tau = tau;
    if (hull == kPlaning) { f.c1 = t.planingLinear; f.c3 = 0.0f; }
    else { f.c1 = t.linear; f.c3 = submerged ? 0.0f : Clamp((froude - 0.25f) / 0.30f, 0.0f, 1.0f) * t.waveMost; }
    f.c2 = 1.0f - f.c1 - f.c3;
    return f;
}
// tonnes, shaft hp, top knots (history), length m -> the fit. 0 tau: no data
inline Fit fitOf(float tonnes, float shp, float kn, float length, Hull hull, bool submerged, const Tune& t) {
    if (!(tonnes > 0.0f) || !(shp > 0.0f) || !(kn > 0.0f)) return {};
    const float v = kn * kKnot, mass = t.addedMass * tonnes * 1000.0f, thrust = t.eta * shp * kHp / v;
    const float froude = length > 0.0f ? v / Sqrt(kGravity * length) : 0.3f;
    return shapeOf(t.timeF * mass * v / thrust, froude, hull, submerged, t);
}
// a class without a row: tau from the game's own MaxAccel (the realism data put V / (F x 1.4722 tau) there), Fn from the game's length
inline Fit fitOfClass(float topSpeed, float speedingUp, float length, Hull hull, const Tune& t) {
    if (!(topSpeed > 0.1f) || !(speedingUp > 0.0f)) return {};
    const float froude = length > 0.0f ? topSpeed / Sqrt(kGravity * length) : 0.3f;
    return shapeOf(Clamp(topSpeed / (kT90Constant * speedingUp), 0.5f, 400.0f), froude, hull, false, t);
}

inline float drag(const Fit& f, float u) {
    const float a = u < 0.0f ? -u : u, d = a * (f.c1 + a * (f.c2 + a * f.c3));
    return u < 0.0f ? -d : d;
}
inline float thrustAhead(float u, const Tune& t) { return u * t.bollard > 1.0f ? 1.0f / u : t.bollard; }

enum Mode : int { kAhead, kEase, kAstern, kDrift, kHold };
constexpr const char* kModeNames[] = {"ahead", "ease", "astern", "drift", "hold"};
// what the engine room does: u now, aim ordered (both / V)
inline Mode modeOf(float u, float aim, bool engineRuns, bool coasts, const Tune& t) {
    if (!engineRuns) return kDrift;
    if (u == aim) return kHold;
    if (u < aim) return kAhead;                                              // more ahead (or less astern): ahead engines
    if (u <= 0.0f) return kAstern;                                           // more astern
    if (coasts && aim >= t.stopBand && u - aim <= t.coastGap) return kEase;
    return kAstern;
}
inline float thrustOf(Mode m, const Fit& f, float u, float aim, const Tune& t) {
    switch (m) {
    case kAhead: return thrustAhead(u, t);
    case kEase: { const float hold = aim * drag(f, aim), lever = u * t.bollard > 1.0f ? u : 1.0f / t.bollard; return hold / lever; }
    case kAstern: return -t.astern;
    default: return 0.0f;
    }
}
// du/dt (per game second)
inline float rate(Mode m, const Fit& f, float u, float aim, const Tune& t) { return (thrustOf(m, f, u, aim, t) - drag(f, u)) / f.tau; }

// one step: v m/s now, aim m/s ordered, V m/s top (> 0), floor m/s^2 the AI's braking floor (0: none). Returns the new speed.
inline float step(const Fit& f, float v, float aim, float top, float seconds, bool engineRuns, bool coasts, float floor, const Tune& t, Mode* used = nullptr) {
    if (!(f.tau > 0.0f) || !(top > 0.0f) || !(seconds > 0.0f)) { if (used) *used = kHold; return aim; }
    const float most = 0.1f * f.tau;                                         // explicit steps of at most tau / 10
    int n = 1;
    while (n < 16 && seconds / static_cast<float>(n) > most) ++n;
    const float dt = seconds / static_cast<float>(n);
    Mode mode = kHold;
    for (int i = 0; i < n; ++i) {
        const float u = v / top, ua = aim / top;
        mode = modeOf(u, ua, engineRuns, coasts, t);
        if (mode == kHold) break;
        float a = rate(mode, f, u, ua, t) * top;                             // m/s^2
        const bool wantsLess = v > aim;
        if (floor > 0.0f && engineRuns) {                                    // the AI: never brakes less than the game did
            if (wantsLess && a > -floor) a = -floor;
            if (!wantsLess && v < 0.0f && a < floor) a = floor;
        }
        const float next = v + a * dt;
        if (wantsLess ? next <= aim : next >= aim) {                         // reached what was ordered (never beyond it)
            if (wantsLess ? a < 0.0f : a > 0.0f) { v = aim; break; }
        }
        v = next;
    }
    if (used) *used = mode;
    return v;
}

// the water's along-hull drag of the game's hull elements (waterForces 9329C0) acts on the speed this drive set: a share of it is given back
// so that the engine model alone decides the speed along the hull; more than `most` (a collision, the shore) is not given back
inline float baseSpeed(float now, float setLast, float most) {
    const float lost = setLast >= 0.0f ? setLast - now : now - setLast;     // the drag takes speed off either way (ahead or astern)
    if (!(lost > 0.0f) || !(most > 0.0f)) return now;
    const float back = lost < most ? lost : most;
    return setLast >= 0.0f ? now + back : now - back;
}

}  // namespace accel_power
