// sonar_arc.h - the sweep of a WWII escort's searchlight sonar ([realism] sonar_arc, job J5 22.12; MOD docs/proposals/SUBMARINE_MODEL_1222.md 2.2).
// config/game/bsp_ultra.ini, section [realism]; a missing key = the game's (and sub_sensors') behaviour:
//   sonar_arc=1         against a submerged boat (only where [realism] sub_sensors already hunts: ships/detection.cpp, row "sensor" of 8048A0),
//                       a surface ship's sonar entries (RawType 2) work as two sets:
//                       - ACTIVE (the entry with an Angle: the arc ahead, +-45 deg in zz_realism_x_recon.lua): a searchlight set (QC, ASDIC 128/144,
//                         Type 93 / Type 3, QGA) does not hear the whole arc at once. Its beam steps stepDeg per ping across the arc and back;
//                         a boat in the arc and in range is found only when the beam has passed its bearing (+-beamHalfDeg). Once found the
//                         operator trains on it and HOLDS it at any bearing out of the baffles (the game's +-45 then no longer applies),
//                         until it leaves the range, enters the baffles or the blind zone, or the ship is too fast (sub_sensors). A lost boat
//                         has to be swept for again. A scanning set (post-war: QHB / SQS-4 and later; table Dist >= scanDist) pings all its arc
//                         at once: it finds the boat at the next ping and is blind only under blindLeast.
//                       - PASSIVE (the all-round entry, no Angle): the listening watch (hydrophone effect). Instant, every bearing but the baffles.
//                       - both: deaf in the baffles (+-baffleDeg astern: own wake and screws) and, for searchlight sets, inside the blind range
//                         of the beam's depression: k x depth / tan(vertHalfDeg), at least blindLeast (60 m = SonarBlind), at most blindMost (200 m).
//   sonar_arc_time=1    x on every sweep and ping time (balance: 0.5 = sweeps twice as fast)
// History (round): ASDIC / QC beam ~15-20 deg, swept 5 deg per ping on the 2,500 yd scale (interval 2 x 2,286 m / 1,500 m/s + ~0.3 s = 3.35 s),
// +-45 deg in ~60 s; lost contact at 150-300 yd as the escort ran over a deep boat (fixed beam, ~10 deg down); stern ~30 deg either side deaf.
// Scanning sets 1945+ (QHB, SQS-4): all bearings every ping, 10,000 yd scale (12.5 s). Times x k = 0.62 (project scale: way and time x k).
// The per pair memory lives here (observer, boat); times of the mission; a time before the last one = another mission: forgotten.
// This file reads no game memory and calls nothing of the game. Offline: tests/sub_realism/run.py --plant (arc_test.h).
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <mutex>
#include <unordered_map>

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); }

namespace sonar_arc {
struct Settings { bool on = false; float time = 1.0f; };
inline const Settings& settings() {
    static const Settings s = [] {
        Settings v;
        v.on = ultra::IniInt("realism", "sonar_arc", 0) != 0;
        v.time = std::clamp(ultra::IniFloat("realism", "sonar_arc_time", 1.0f), 0.1f, 4.0f);   // a typo cannot stop the sweep
        return v;
    }();
    return s;
}

constexpr float kPi = 3.14159265f, kDeg = kPi / 180.0f;
constexpr float kSound = 1500.0f;               // m/s in sea water
constexpr float kDeepFactor = 0.66f;            // the deep tables are x this (detection.py UNDERWATER)
constexpr float kGap = 5.0f;                    // seconds: a pair not looked at for longer starts its sweep again
// the numbers (one place, so that the offline plants can break them one at a time)
struct Tuning {
    float k = 0.62f;                            // project scale of way and tactical time
    float keySeconds = 0.3f;                    // key and recorder fly-back per ping
    float searchScale = 2286.0f;                // 2,500 yd: the searchlight search scale (real m)
    float scanScale = 9144.0f;                  // 10,000 yd: the scanning set search scale (real m)
    float stepDeg = 5.0f;                       // the beam's step per ping (RN / USN doctrine)
    float beamHalfDeg = 8.0f;                   // half the beam (QC ~16 deg)
    float baffleDeg = 30.0f;                    // deaf either side of the stern
    float vertHalfDeg = 10.0f;                  // the fixed beam's half height: a deep boat leaves it close in
    float blindMost = 200.0f;                   // engine m
    float blindLeast = 60.0f;                   // engine m: SonarBlind of sub_sensors (the scanning sets keep only that)
    float scanDist = 2000.0f;                   // table Dist of the arc entry vs a WWII boat at periscope depth: WWII <= 1,671, SQS-4 2,380, modern 3,839
    bool hold = true;                           // a found boat is held out of the arc
};
inline Tuning& tuning() { static Tuning t; return t; }

// one historical ping on a scale, in game seconds
inline float pingSeconds(float scaleMetres) { return tuning().k * settings().time * (2.0f * scaleMetres / kSound + tuning().keySeconds); }
// the set behind an entry: table Dist (as in Lua, not squared) of the arc entry, deep = the boat is in its deep table
inline bool isScanning(float tableDist, bool deep) { return tableDist / (deep ? kDeepFactor : 1.0f) >= tuning().scanDist; }
// seconds of one sweep across +-arc (one way)
inline float sweepSeconds(float arcHalfRad) { return std::max(1.0f, 2.0f * arcHalfRad / (tuning().stepDeg * kDeg)) * pingSeconds(tuning().searchScale); }
// engine metres inside which the beam misses a boat this deep (metres below the surface, > 0)
inline float blindMetres(float depth, bool scanning) {
    const Tuning& t = tuning();
    if (scanning || !(depth > 0.0f)) return t.blindLeast;
    return std::clamp(t.k * depth / std::tan(t.vertHalfDeg * kDeg), t.blindLeast, std::max(t.blindMost, t.blindLeast));
}
inline bool inBaffles(float rel) { return std::fabs(rel) > kPi - tuning().baffleDeg * kDeg; }   // rel: bearing off the bow, -pi .. pi; NaN: not

// the beam off the bow at time t: a triangle across -arc .. +arc, period 2 x sweep, started at phase (seconds)
inline float beamAt(float t, float arc, float sweep, float phase) {
    const float period = 2.0f * sweep;
    float u = std::fmod(t + phase, period);
    if (u < 0.0f) u += period;
    const float f = u < sweep ? u / sweep : 2.0f - u / sweep;               // 0 .. 1 .. 0
    return -arc + 2.0f * arc * f;
}
// did the beam pass within kBeamHalf of bearing rel between t0 and t1 (bearing taken as steady)?
inline bool beamPassed(float t0, float t1, float rel, float arc, float sweep, float phase) {
    const float half = tuning().beamHalfDeg * kDeg;
    if (!(std::fabs(rel) <= arc + half)) return false;
    if (t1 - t0 >= 2.0f * sweep) return true;
    float lo = 1e9f, hi = -1e9f;
    const float period = 2.0f * sweep;
    auto take = [&](float t) { const float b = beamAt(t, arc, sweep, phase); lo = std::min(lo, b); hi = std::max(hi, b); };
    take(t0);
    take(t1);
    // the turning points between (every sweep seconds from the phase)
    float k = std::ceil((t0 + phase) / sweep);
    for (float turn = k * sweep - phase; turn < t1 && turn - t0 < period + sweep; turn += sweep) if (turn > t0) take(turn);
    return rel >= lo - half && rel <= hi + half;
}

// one observer and one boat
struct Contact { float seen = -1e9f, searchFrom = -1e9f; bool held = false; };
struct Contacts { std::mutex lock; std::unordered_map<std::uint64_t, Contact> of; };
inline Contacts& contacts() { static Contacts c; return c; }
inline std::uint64_t pairOf(const void* observer, const void* boat) {
    return (std::uint64_t(reinterpret_cast<std::uintptr_t>(observer)) << 32) ^ std::uint64_t(reinterpret_cast<std::uintptr_t>(boat));
}
// a phase per escort, so that two escorts do not sweep in step
inline float phaseOf(const void* observer, float sweep) {
    const std::uint32_t h = std::uint32_t(reinterpret_cast<std::uintptr_t>(observer) * 2654435761u) >> 8;
    return float(h % 10000u) / 10000.0f * 2.0f * sweep;
}

// what the entry needs: arcHalf = its Angle (rad; <= 0 = all round, the passive watch), tableDist = sqrt of its Dist^2, deep = deep table
struct Look {
    float now = 0.0f;
    float rel = 0.0f;                           // bearing of the boat off the observer's bow, -pi .. pi
    float metres = 0.0f;                        // horizontal, true engine metres
    float depth = 0.0f;                         // metres of the boat below the surface
    float arcHalf = 0.0f;
    float tableDist = 0.0f;
    bool deep = false;
};
enum Heard : int { kDeaf = 0, kHeard = 1, kHeld = 2 };   // kHeld: the operator trains on it, the entry's angle no longer applies
// the pure rule on one pair's memory (the entry has already passed the game's range check and sub_sensors)
inline Heard hear(Contact& c, const Look& l, float phase) {
    if (l.now < c.seen) c = Contact{};                                      // another mission
    const bool fresh = l.now - c.seen <= kGap;
    c.seen = l.now;
    const bool scanning = isScanning(l.tableDist, l.deep);
    if (inBaffles(l.rel) || l.metres < blindMetres(l.depth, scanning)) { if (l.arcHalf > 0.0f) c.held = false; c.searchFrom = -1e9f; return kDeaf; }
    if (!(l.arcHalf > 0.0f)) return kHeard;                                 // the passive watch
    if (c.held && fresh && tuning().hold) return kHeld;
    c.held = false;
    if (!(std::fabs(l.rel) <= l.arcHalf)) { c.searchFrom = -1e9f; return kDeaf; }   // out of the arc: the game's angle
    const float from = fresh && c.searchFrom > -1e8f ? c.searchFrom : l.now;
    c.searchFrom = l.now;
    bool found;
    if (scanning) {                                                         // every ping covers the arc: a ping between from and now
        const float ping = pingSeconds(tuning().scanScale);
        found = std::floor((l.now + phase) / ping) > std::floor((from + phase) / ping) || l.now - from >= ping;
    } else {
        const float sweep = sweepSeconds(l.arcHalf);
        found = beamPassed(from, l.now, l.rel, l.arcHalf, sweep, phase);
    }
    if (!found) return kDeaf;
    c.held = true;
    return kHeld;
}
// the game part: the memory of this pair, locked
inline Heard hear(const void* observer, const void* boat, const Look& l) {
    std::lock_guard g(contacts().lock);
    Contact& c = contacts().of[pairOf(observer, boat)];
    const float phase = phaseOf(observer, isScanning(l.tableDist, l.deep) ? pingSeconds(tuning().scanScale) : sweepSeconds(std::max(l.arcHalf, kDeg)));
    return hear(c, l, phase);
}
}  // namespace sonar_arc
