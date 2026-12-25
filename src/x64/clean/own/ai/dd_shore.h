// dd_shore.h - ours ([ddshore], 23./24.12): destroyers bombard the shore. Every US / IJN destroyer gun is a dual-purpose mount (DeviceClass
// Function LIGHTARTILLERYFLAK = 6): shells for ships and the shore, flak for planes. What the game does, and what is ours:
//   1. The gunnery AI (UnitGunneryAi_Tick 864FE0) offers a gun the targets its ship sees. The gun refuses one out of range, out of its arc, or - only
//      machine guns, flak and dual-purpose mounts are asked this (729560) - with ground on the straight line from the muzzle to 5 m above the
//      target. An 8 or 6 inch gun is never asked. Ours: when that line meets ground, a dual-purpose gun with a target on land looks along the way
//      its shell flies (shellClears): over a low ridge it may fire, into a hill it may not. A friend on the line stops it as before.
//   2. A target that the captain has ordered comes before all others. Ours: a dual-purpose gun of a ship ordered to fire at the shore still takes the
//      planes that attack first (planeAttacks, pickTarget) and goes back to the shore after them.
//   3. trace=1: per target on land and per 30 s how often guns asked, why they refused, and the shells fired (Tally).
// No game headers here: tests/dd_shore/run.py drives it without the game.
#pragma once
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include "own/weapons/aa/aa_rules.h"
#include "own/weapons/scale_fire.h"   // ultra::IniInt and its stand-in for builds without the settings reader

namespace x32 { void glog(const char* format, ...); }

namespace ddshore {
struct Settings {
    bool enabled = true;
    bool trace = false;
    float planeSeconds = 60.0f;                                              // a plane that can be over the ship within this time attacks
};
inline const Settings& settings() {
    static const Settings s = [] {
        Settings v;
        int (*volatile keepInt)(const char*, const char*, int) = &scale_fire_no_int;
        float (*volatile keepFloat)(const char*, const char*, float) = &scale_fire_no_float;
        (void)keepInt; (void)keepFloat;
        v.enabled = ultra::IniInt("ddshore", "enabled", 1) != 0;
        v.trace = ultra::IniInt("ddshore", "trace", 0) != 0;
        const float seconds = ultra::IniFloat("ddshore", "plane_seconds", v.planeSeconds);
        if (seconds >= 0.0f && seconds <= 600.0f) v.planeSeconds = seconds;
        return v;
    }();
    return s;
}

// ---- a target on land: forts and headquarters (27), coast guns (69), airfields (70). is(kind) = the target's isKindOf
enum : int32_t { kFort = 27, kCoastGun = 69, kAirfield = 70 };
template <class IsKind> bool isOnLand(IsKind is) { return is(kFort) || is(kCoastGun) || is(kAirfield); }

// ---- 1. the way of the shell: the low arc without air, as the crew lays the gun (weapons/aiming.h gravityArc)
struct Place { double x, y, z; };
inline constexpr double kStep = 50.0;                                        // m between two looks at the ground
inline constexpr double kClearance = 3.0, kClearanceGrows = 0.01;            // m over the ground: a shell of the salvo flies a little lower; less near the target, where all come down
inline constexpr double kEmplacement = 75.0;                                 // m around the target: its own mound does not hide it
// ground(x, z, height) = false where there is none (open sea)
template <class Ground> bool shellClears(Ground ground, const Place& from, const Place& to, double speed, double gravity) {
    const double dx = to.x - from.x, dz = to.z - from.z, way = std::sqrt(dx * dx + dz * dz);
    if (!(way > kEmplacement)) return true;
    const double drop = gravity * way * way / (2.0 * speed * speed), inner = way * way - 4.0 * drop * (drop + to.y - from.y);
    if (!(inner >= 0.0)) return false;                                       // the shell does not get there
    const double slope = (way - std::sqrt(inner)) / (2.0 * drop), bend = drop / (way * way) * (1.0 + slope * slope);
    for (double s = kStep; s < way - kEmplacement; s += kStep) {
        double height = 0.0;
        if (!ground(from.x + dx * s / way, from.z + dz * s / way, height) || height <= 0.0) continue;
        if (height + std::fmin(kClearance, kClearanceGrows * (way - s)) > from.y + s * slope - bend * s * s) return false;
    }
    return true;
}

// ---- 2. planes first
inline bool planeAttacks(const Settings& s, bool isPlane, float secondsToArrive) { return isPlane && secondsToArrive <= s.planeSeconds; }
// The choice of one gun as aafire::pickTarget; the first `attackers` of the candidates are the planes that attack: while the gun can bear on one of
// them it takes nothing else, even when enough other guns are on it
template <class Accepts> int pickTarget(int count, int attackers, Accepts accepts, const int* engaged, int cap, bool noCap) {
    const int plane = attackers > 0 ? aafire::pickTarget(attackers, accepts, engaged, cap, noCap) : -1;
    return plane >= 0 ? plane : aafire::pickTarget(count, accepts, engaged, cap, noCap);
}

// ---- 3. the trace: counts, not samples (the first trace wrote the first 80 lines of each place: all from before the ships were in range)
enum Event : int32_t { kTooFar, kHidden, kAsked, kOutOfRange, kOutOfArc, kNoFreeLine, kOverRidge, kOrdered, kPlaneFirst, kShot, kEvents };
class Tally {
    static constexpr int kTargets = 24;
    struct Row { std::atomic<uint32_t> target{0}, count[kEvents]{}; };
    Row rows[kTargets];
    std::atomic<float> last{0.0f};
    Row* rowOf(uint32_t target) {
        for (Row& r : rows) {
            uint32_t was = r.target.load();
            if (was == target || (was == 0 && (r.target.compare_exchange_strong(was, target) || was == target))) return &r;
        }
        return nullptr;
    }
public:
    void clear() {
        last = 0.0f;
        for (auto& row : rows) {
            row.target = 0;
            for (auto& count : row.count) count = 0;
        }
    }
    void add(uint32_t target, Event e) { if (Row* const r = rowOf(target)) r->count[e].fetch_add(1); }
    uint32_t of(uint32_t target, Event e) { Row* const r = rowOf(target); return r ? r->count[e].load() : 0; }
    template <class Write> void report(float now, Write write) {             // sums since the start, every 30 s of the game
        float before = last.load();
        if (now >= before && now - before < 30.0f) return;
        if (!last.compare_exchange_strong(before, now)) return;
        for (Row& r : rows) {
            if (r.target.load() == 0) break;
            uint32_t n[kEvents];
            for (int i = 0; i < kEvents; ++i) n[i] = r.count[i].load();
            char line[320];
            std::snprintf(line, sizeof line, "ddshore: t %.0f target %08X ships: too far %u hidden %u | guns: asked %u range %u arc %u line %u over ridge %u ordered %u plane first %u | shots %u",
                          now, r.target.load(), n[kTooFar], n[kHidden], n[kAsked], n[kOutOfRange], n[kOutOfArc], n[kNoFreeLine], n[kOverRidge], n[kOrdered], n[kPlaneFirst], n[kShot]);
            write(line);
        }
    }
};
inline Tally& tally() {
    static Tally t;
    return t;
}
inline void count(const void* target, Event e) { if (settings().trace) tally().add(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(target)), e); }
inline void report(float now) { if (settings().trace) tally().report(now, [](const char* line) { x32::glog("%s", line); }); }
}  // namespace ddshore
