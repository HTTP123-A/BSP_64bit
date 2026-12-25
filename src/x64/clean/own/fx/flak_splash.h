// flak_splash.h - V6 (22.12): flak bursts and shell splashes by calibre, and what they may cost ([flak_splash] of bsp_ultra.ini).
// Pure numbers, no game: the game side is fx/flak_splash.cpp (module "flak_splash"), asked by the flak burst (weapons/shells.h burst, 70C210,
// the live owner in the 64-bit build is weapon_cpp, not src/game guns_aa.h) and by the water impact of a gun shell (weapons/shots/impact.cpp
// showImpact, kArtilleryShell .. kHeavyShell); the tables are read once per class load (weapons/racks/launch.cpp readFlakSplash).
//
// Which look: offline, tools/scale_release_stage/flaksplash_layer.py writes Effects rows kFirstEffect .. kLastEffect and two maps keyed like
// ShellTrails[id] (zz_shellflak_map.lua):
//   FlakBursts[id] = { Near = n, Far = n, Life = s, SizeM = m }                                      rows 1060-1073
//   Splashes[id]   = { Near = n, Far = n, Life = s, HeightM = h, RadiusM = r, Foam = 0..1, Dye = n }  near 1074-1078, far 1079-1083, dye 1084-1099
// A class without a row keeps the game's own effect (ExplAirEfx cls+2C, ExplWaterEfx cls+24).
//
// What it costs (visual_realism_1222.md rules 2-4):
//   LOD       camera within near_m machine metres (1 shown km = 500 m): the near row (a splash with Dye and dye=1: the dye row); within cull_m:
//             the far row; beyond cull_m nothing is started (counted "culled"; the damage of a burst is the same).
//   pools     two fixed pools (flak puffs, splash columns), at most flak_max / splash_max live at once (a slot lives its row's Life). When a pool is
//             full the OLDEST live one is ended (its parts are dropped at once: effect end 8673B0, gone from the picture) and its slot reused;
//             far ones take at most far_share of a pool, a far one over that share recycles the oldest far one. No allocation per burst.
//   handles   each slot keeps one user of its effect (the start returns the PointEffect, the game marks it released as before). At the end
//             of its Life the user is let go (the effect fades as the game's own would); a recycled one is ended first. A mission restart
//             (the game clock goes back) or a slot older than kStale lets go of every user it still has: no stale handle crosses a mission.
//   counters  started near / far, recycled, refused, culled, stock, missing, released, restart-freed per kind; a line every log_s and at exit.
//
// Plants (FLAK_SPLASH_PLANT, tests/fx/flak_splash.py: each must be caught):
//   1 no cap         every burst / splash gets a slot (live count above flak_max / splash_max)
//   2 no LOD cull    beyond cull_m the far row is started
//   3 stale slots    a mission restart (clock back) frees nothing: the old slots look live, their users are never let go
//   4 dye ignored    a splash with Dye gets the near row while dye=1
//   5 newest first   a full pool recycles the newest live one instead of the oldest
#pragma once
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <mutex>
#include <unordered_map>

#ifndef FLAK_SPLASH_PLANT
#define FLAK_SPLASH_PLANT 0
#endif

namespace flak_splash {
constexpr int kFirstEffect = 1060, kLastEffect = 1099;                // Effects rows of the layer (kept_effects.h feature range)
constexpr int kFirstFlakRow = 1060, kLastFlakRow = 1073;              // flak bursts by calibre and navy
constexpr int kFirstSplashRow = 1074, kLastSplashRow = 1083;          // splash columns near S/M/L/H/X (1074-1078), far (1079-1083)
constexpr int kFirstDyeRow = 1084, kLastDyeRow = 1099;                // dyed near columns
struct Settings {
    bool enabled = false;          // enabled (absent or 0 = the game's bursts and splashes; default off until its flight)
    float nearM = 3000.0f;         // near_m: machine metres
    float cullM = 16000.0f;        // cull_m: beyond it nothing is started
    int flakMax = 96;              // flak_max: live flak puffs
    int splashMax = 24;            // splash_max: live splash columns
    bool dye = true;               // dye: a splash with a Dye row shows it near the camera
    bool foam = true;              // foam: a splash with Foam > 0 seeds the sea's foam history (fx/splash_foam.h)
    float farShare = 0.5f;         // far_share: far ones take at most this share of a pool
    float logSeconds = 0.0f;       // log_s: a line of counts every so many seconds, 0 = only at exit
};
enum Kind : uint8_t { kFlak = 0, kSplash = 1, kKinds = 2 };
// one class: FlakBursts[id] (sizeM = SizeM, the rest 0) or Splashes[id]
struct Entry {
    int16_t nearRow = 0, farRow = 0, dyeRow = 0;                       // dyeRow 0 = none
    float life = 0.0f;                                                 // seconds a slot is held (the look's visible life)
    float sizeM = 0.0f;                                                // flak: puff size; splash: column height
    float radiusM = 0.0f, foam = 0.0f;                                 // splash: base radius, foam 0..1
};
inline bool inRows(int n, int first, int last) { return n >= first && n <= last; }
inline bool usable(Kind kind, const Entry& e) {
    if (!(e.life > 0.0f && e.life <= 60.0f) || !(e.sizeM >= 0.0f) || !(e.radiusM >= 0.0f) || !(e.foam >= 0.0f && e.foam <= 1.0f)) return false;
    if (kind == kFlak) return inRows(e.nearRow, kFirstFlakRow, kLastFlakRow) && inRows(e.farRow, kFirstFlakRow, kLastFlakRow) && e.dyeRow == 0;
    return inRows(e.nearRow, kFirstSplashRow, kLastSplashRow) && inRows(e.farRow, kFirstSplashRow, kLastSplashRow) &&
           (e.dyeRow == 0 || inRows(e.dyeRow, kFirstDyeRow, kLastDyeRow));
}

enum Lod : uint8_t { kNearLod = 0, kFarLod = 1, kNoLod = 2 };
inline Lod lodFor(const Settings& s, float cameraMetres) {
    if (cameraMetres <= s.nearM) return kNearLod;
#if FLAK_SPLASH_PLANT == 2
    return kFarLod;                                                    // plant: no cull
#endif
    if (cameraMetres <= s.cullM) return kFarLod;
    return kNoLod;
}
// the row of a started one
inline int rowFor(const Settings& s, Kind kind, const Entry& e, bool farOne) {
    if (farOne) return e.farRow;
#if FLAK_SPLASH_PLANT == 4
    return e.nearRow;                                                  // plant: dye ignored
#endif
    return kind == kSplash && s.dye && e.dyeRow != 0 ? e.dyeRow : e.nearRow;
}

// ---- the pools: fixed slots, each the start, end and effect user of one live burst / splash
constexpr int kMostSlots = 256;
constexpr float kStale = 90.0f;                                        // an end farther ahead than any life: a slot of an earlier mission
constexpr float kClockBack = 1.0f;                                     // the game clock went back this far: a new mission (or a load)
struct Slot { float start = 0.0f, end = 0.0f; uint32_t handle = 0, gen = 0; bool farOne = false; };
struct PoolState {
    Slot slots[kMostSlots];
    float lastNow = -1.0f;
    uint32_t nextGen = 0;
};
// users to let go outside the lock (the life is over, or a new mission): no end, the effect fades as the game's own
struct Released { uint32_t handles[kMostSlots]; int count = 0; int restart = 0; };
struct Admission {
    int slot = -1;                                                     // -1 = refused
    uint32_t gen = 0;                                                  // the slot's number of this admission (attach checks it)
    uint32_t victim = 0;                                               // the user of a recycled one: end it, then let go
    bool recycled = false;
    float victimStart = 0.0f;
};
inline bool isLive(const Slot& s, float now) {
#if FLAK_SPLASH_PLANT == 3
    return s.end > now;                                                // plant: slots of the last mission never come free
#else
    return s.end > now && s.end - now < kStale;
#endif
}
inline void freeSlot(Slot& s, Released& out) {
    if (s.handle != 0 && out.count < kMostSlots) out.handles[out.count++] = s.handle;
    s = Slot{s.start, 0.0f, 0u, s.gen, false};
}
inline void freeAll(PoolState& p, Released& out) {
    for (Slot& s : p.slots) if (s.end != 0.0f || s.handle != 0) { freeSlot(s, out); ++out.restart; }
}
// lets go of what is over (and of everything after a clock jump back) and finds a free slot, the oldest, the newest and the oldest far live one
struct Scan { int freeAt = -1, oldest = -1, oldestFar = -1, newest = -1, liveFar = 0; };
inline int capOf(int cap) {
    if (cap < 1) cap = 1;
    if (cap > kMostSlots) cap = kMostSlots;
#if FLAK_SPLASH_PLANT == 1
    cap = kMostSlots;                                                  // plant: no cap
#endif
    return cap;
}
inline Scan sweep(PoolState& p, int cap, float now, Released& out) {
#if FLAK_SPLASH_PLANT != 3
    if (p.lastNow >= 0.0f && now + kClockBack < p.lastNow) freeAll(p, out);   // the clock went back without a mission's end (forgetPool has done it then)
#endif
    p.lastNow = now;
    Scan c;
    for (int i = 0; i < kMostSlots; ++i) {
        Slot& s = p.slots[i];
        if (!isLive(s, now)) {
            if (s.end != 0.0f || s.handle != 0) freeSlot(s, out);       // its life is over (or stale): its user goes
            if (c.freeAt < 0 && i < cap) c.freeAt = i;
            continue;
        }
        if (i >= cap) continue;                                        // (cap is fixed per run; slots above it stay empty)
        if (c.oldest < 0 || s.start < p.slots[c.oldest].start) c.oldest = i;
        if (c.newest < 0 || s.start >= p.slots[c.newest].start) c.newest = i;
        if (s.farOne) { ++c.liveFar; if (c.oldestFar < 0 || s.start < p.slots[c.oldestFar].start) c.oldestFar = i; }
    }
    return c;
}
// gives the new one a slot: a free one, else the oldest live one (a far one over far_share: the oldest far one)
inline Admission admit(PoolState& p, int cap, float farShare, bool farOne, float now, float life, Released& out) {
    cap = capOf(cap);
    const Scan c = sweep(p, cap, now, out);
    Admission a;
    int at = c.freeAt;
    if (farOne && static_cast<float>(c.liveFar) >= farShare * static_cast<float>(cap)) {
        if (c.oldestFar < 0) return a;                                  // far_share 0: no far ones at all (refused)
        at = c.oldestFar;                                               // keep the rest of the pool for near ones
    } else if (at < 0) {
#if FLAK_SPLASH_PLANT == 5
        at = c.newest;                                                  // plant: the newest is recycled
#else
        at = c.oldest;
#endif
    }
    if (at < 0) return a;
    Slot& s = p.slots[at];
    if (isLive(s, now)) { a.recycled = true; a.victim = s.handle; a.victimStart = s.start; }
    s.start = now;
    s.end = now + life;
    s.handle = 0;
    s.farOne = farOne;
    s.gen = ++p.nextGen;
    a.slot = at;
    a.gen = s.gen;
    return a;
}
// the user of the effect just started for an admission; false: the slot was taken again meanwhile (the caller lets go of it)
inline bool attach(PoolState& p, int slot, uint32_t gen, uint32_t handle) {
    if (slot < 0 || slot >= kMostSlots || p.slots[slot].gen != gen || p.slots[slot].end == 0.0f) return false;
    p.slots[slot].handle = handle;
    return true;
}
// the effect could not start (its row is not loaded): the slot is free again
inline void abandon(PoolState& p, int slot, uint32_t gen) {
    if (slot < 0 || slot >= kMostSlots || p.slots[slot].gen != gen) return;
    p.slots[slot].end = 0.0f;
    p.slots[slot].handle = 0;
}
inline int liveIn(const PoolState& p, float now, const bool* farOnly = nullptr) {
    int n = 0;
    for (const Slot& s : p.slots) if (isLive(s, now) && (!farOnly || s.farOne == *farOnly)) ++n;
    return n;
}
inline int heldIn(const PoolState& p) {                                // users still kept
    int n = 0;
    for (const Slot& s : p.slots) n += s.handle != 0;
    return n;
}

// ---- the state: the tables by class address (game thread at class load), the pools and counters (whoever shows the burst / splash)
struct Counts { uint64_t startedNear = 0, startedFar = 0, recycled = 0, refused = 0, culled = 0, stock = 0, missing = 0, released = 0, restartFreed = 0; };
struct State {
    std::mutex lock;
    std::unordered_map<uint32_t, Entry> classes[kKinds];
    PoolState pools[kKinds];
    Counts n[kKinds];
    float lastLog = 0.0f;
};
inline State& state() { static State s; return s; }
inline void remember(Kind kind, uint32_t cls, const Entry& e) { std::lock_guard g(state().lock); state().classes[kind][cls] = e; }
inline void forgetClasses() { std::lock_guard g(state().lock); for (auto& table : state().classes) table.clear(); }
inline bool entryOf(Kind kind, uint32_t cls, Entry* out) {
    std::lock_guard g(state().lock);
    const auto& table = state().classes[kind];
    const auto it = table.find(cls);
    if (it == table.end()) { ++state().n[kind].stock; return false; }
    *out = it->second;
    return true;
}
struct Decision {
    int row = 0;                                                       // 0 = nothing to start (culled or refused)
    bool farOne = false;
    Admission admission;
};
// one burst / splash: which row, which slot, whose user to end; `out` gets the users to let go
inline Decision take(const Settings& s, Kind kind, const Entry& e, float cameraMetres, float now, Released& out) {
    State& st = state();
    std::lock_guard g(st.lock);
    Decision d;
    const Lod lod = lodFor(s, cameraMetres);
    if (lod == kNoLod) {                                               // nothing started; what is over is still let go
        sweep(st.pools[kind], capOf(kind == kFlak ? s.flakMax : s.splashMax), now, out);
        ++st.n[kind].culled;
    } else {
        d.farOne = lod == kFarLod;
        d.admission = admit(st.pools[kind], kind == kFlak ? s.flakMax : s.splashMax, s.farShare, d.farOne, now, e.life, out);
        if (d.admission.slot < 0) ++st.n[kind].refused;
        else {
            d.row = rowFor(s, kind, e, d.farOne);
            ++(d.farOne ? st.n[kind].startedFar : st.n[kind].startedNear);
            if (d.admission.recycled) ++st.n[kind].recycled;
        }
    }
    st.n[kind].released += static_cast<uint64_t>(out.count - out.restart);
    st.n[kind].restartFreed += static_cast<uint64_t>(out.restart);
    return d;
}
// the mission is over (shared/mission_end.h): no user of ours stays on an effect of it. The class tables stay: they are the exe's bullet classes
inline void forgetPool(Kind kind, Released& out) {
    State& st = state();
    std::lock_guard g(st.lock);
    freeAll(st.pools[kind], out);
    st.pools[kind].lastNow = -1.0f;
    st.n[kind].restartFreed += static_cast<uint64_t>(out.restart);
}
inline void attachTo(Kind kind, const Decision& d, uint32_t handle, bool* kept) {
    std::lock_guard g(state().lock);
    *kept = attach(state().pools[kind], d.admission.slot, d.admission.gen, handle);
}
inline void missing(Kind kind, const Decision& d) {
    std::lock_guard g(state().lock);
    abandon(state().pools[kind], d.admission.slot, d.admission.gen);
    ++state().n[kind].missing;
}
// a line of counts (caller holds the lock or is alone)
inline int line(char* out, size_t size, float now) {
    State& st = state();
    static const char* const kNames[kKinds] = {"flak", "splash"};
    int w = std::snprintf(out, size, "flak splash: t %.0f", now);
    for (int k = 0; k < kKinds && w > 0 && static_cast<size_t>(w) < size; ++k) {
        const Counts& c = st.n[k];
        w += std::snprintf(out + w, size - w, " | %s live %d held %d started %llu/%llu recycled %llu refused %llu culled %llu stock %llu missing %llu released %llu restart %llu",
                           kNames[k], liveIn(st.pools[k], now), heldIn(st.pools[k]), static_cast<unsigned long long>(c.startedNear),
                           static_cast<unsigned long long>(c.startedFar), static_cast<unsigned long long>(c.recycled), static_cast<unsigned long long>(c.refused),
                           static_cast<unsigned long long>(c.culled), static_cast<unsigned long long>(c.stock), static_cast<unsigned long long>(c.missing),
                           static_cast<unsigned long long>(c.released), static_cast<unsigned long long>(c.restartFreed));
    }
    return w;
}

// ---- the game side (fx/flak_splash.cpp): true = handled here (ours started, or culled), false = the game's own effect
bool showBurst(uint32_t cls, const float* place);
bool showSplash(uint32_t cls, const float* place, const float* along);
}  // namespace flak_splash
