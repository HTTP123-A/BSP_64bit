// shell_trails.h - the trail of a gun round in flight by its kind (AP / APHE / SAP / HE) and its calibre and weight, and what it may cost
// ([shell_trails] of bsp_ultra.ini, owner 22.12: "hieu ung duoi lua cua AP / HE / APHE / AP-BC ... khac nhau do size dan, trong luong").
// Pure numbers, no game: the game side is weapons/shots/flight.cpp shellTrailKind (asked by the game's bullet_update_effects 6E7250 once per
// tracer round, src/game/weapons/weapon/src/weapon_proj.h) and racks/launch.cpp readTrail (the table, once per class load).
//
// Which look: offline, tools/scale_release_stage/shelltrail_layer.py classifies every bullet class (Shell.Kind, CalibreMm, MassKg of
// one_mode_shells.lua; AA bullets by their calibre; plane guns and rockets keep the game's trail) and writes ShellTrails[id] = { Near, Far,
// Life, Pool } plus Effects rows kFirstEffect .. kLastEffect (Type "Tracer", no particle files). The C++ only reads those numbers.
//
// What it costs (the AA visuals approach, aa_rules.h): a trail starts only for a round the game gives a tracer (the last of a salvo, or the AA
// rule's 1 in N), and then
//   LOD       camera within near_m: the near look (kind colour, width, smoke and fade by calibre); farther: the far look (8-10 long segments,
//             no smoke, a big head so it stays readable); beyond cull_m none, except the rounds of the player's own ship.
//   budget    two fixed pools (shells, AA), each at most shell_max / aa_max live trails (by the life the table gives: flight + fade, an
//             upper bound); far trails take at most far_share of a pool, so when it is full the far ones are refused first; far starts at
//             most far_per_s a second. A refused round flies and hits as before, without a trail.
//   own ship  a round the game marks near the player's ship (+5C, it would start TravelEfx2) gets the near look with that row's whoosh.
//   no allocation per round: fixed arrays, one lock, one lookup per tracer round (not per frame).
#pragma once
#include <cmath>
#include <cstdint>
#include <mutex>
#include <unordered_map>

namespace shell_trails {
struct Settings {
    bool enabled = false;        // enabled (absent = the game's trails)
    float nearM = 3000.0f;       // near_m: machine metres (1 shown km = 500 m)
    float cullM = 16000.0f;      // cull_m
    int shellMax = 120;          // shell_max: live gun shell trails
    int aaMax = 160;             // aa_max: live AA / flak trails
    float farShare = 0.5f;       // far_share of a pool
    float farPerSecond = 60.0f;  // far_per_s, 0 = no limit
    float logSeconds = 0.0f;     // log_s
};
constexpr int kFirstEffect = 957, kLastEffect = 1009;                 // Effects rows of the layer (kept_effects.h feature range)
inline bool isRow(int n) { return n >= kFirstEffect && n <= kLastEffect; }
enum Pool : uint8_t { kShells = 0, kAa = 1, kPools = 2 };
// ownRow: the near look with the whoosh of the class's TravelEfx2 (the game starts TravelEfx2 for rounds fired near the player's ship, makeShot
// 6E86BE); a class whose TravelEfx2 had no sound has ownRow = nearRow
struct Entry { int16_t nearRow = 0, farRow = 0, ownRow = 0; float life = 0.0f; Pool pool = kShells; };
inline bool usable(const Entry& e) { return isRow(e.nearRow) && isRow(e.farRow) && isRow(e.ownRow) && e.life > 0.0f && e.life <= 60.0f && e.pool < kPools; }

enum Lod : uint8_t { kNear = 0, kFar = 1, kNone = 2 };
inline Lod lodFor(const Settings& s, float cameraMetres, bool ownShip) {
#if SHELL_TRAILS_PLANT == 4
    return cameraMetres > s.nearM ? kNear : kFar;                  // plant: near and far swapped
#endif
    if (cameraMetres <= s.nearM) return kNear;
    if (cameraMetres <= s.cullM || ownShip) return kFar;
    return kNone;
}

// ---- the pools: the end time of each live trail
constexpr int kMostSlots = 512;
constexpr float kStale = 90.0f;                                 // an end farther ahead than any life: a slot of an earlier mission (game time restarted)
struct PoolState {
    float ends[kMostSlots] = {};
    bool far[kMostSlots] = {};
    int second = -1, farStarted = 0;
};
enum Verdict : uint8_t { kAdmitted = 0, kFull = 1, kFarFull = 2, kFarRate = 3 };
inline Verdict admit(PoolState& p, int cap, float farShare, float farPerSecond, bool far, float now, float life) {
    if (cap < 1) cap = 1;
    if (cap > kMostSlots) cap = kMostSlots;
#if SHELL_TRAILS_PLANT == 1
    cap = kMostSlots;                                              // plant: no cap
#endif
    const int s = static_cast<int>(std::floor(now));
    if (s != p.second) { p.second = s; p.farStarted = 0; }
    if (far && farPerSecond > 0.0f && static_cast<float>(p.farStarted) >= farPerSecond) return kFarRate;
    int free = -1, liveFar = 0;
    for (int i = 0; i < cap; ++i) {
        const float end = p.ends[i];
#if SHELL_TRAILS_PLANT == 3
        const bool live = end > now;                               // plant: slots of the last mission never come free
#else
        const bool live = end > now && end - now < kStale;
#endif
        if (live) { liveFar += p.far[i] ? 1 : 0; continue; }
        if (free < 0) free = i;
    }
    if (free < 0) return kFull;
#if SHELL_TRAILS_PLANT != 2
    if (far && static_cast<float>(liveFar) >= farShare * static_cast<float>(cap)) return kFarFull;   // keep the rest for near ones
#endif
    p.ends[free] = now + life;
    p.far[free] = far;
    if (far) ++p.farStarted;
    return kAdmitted;
}
inline int liveIn(const PoolState& p, float now, bool* farOnly = nullptr) {
    int n = 0;
    for (int i = 0; i < kMostSlots; ++i) if (p.ends[i] > now && p.ends[i] - now < kStale && (!farOnly || p.far[i] == *farOnly)) ++n;
    return n;
}

// ---- the state: the table by class address (game thread at class load), the pools (whoever runs the bullet's effects)
struct State {
    std::mutex lock;
    std::unordered_map<const void*, Entry> classes;                    // key: the bullet class (its object)
    PoolState pools[kPools];
    uint64_t started[kPools][2] = {}, refused[kPools][4] = {}, culled = 0, stock = 0;
    float lastLog = 0.0f;
};
inline State& state() { static State s; return s; }
inline void remember(const void* cls, const Entry& e) { std::lock_guard g(state().lock); state().classes[cls] = e; }
inline void forgetClasses() { std::lock_guard g(state().lock); state().classes.clear(); }
inline bool entryOf(const void* cls, Entry* out) {
    std::lock_guard g(state().lock);
    const auto it = state().classes.find(cls);
    if (it == state().classes.end()) { ++state().stock; return false; }
    *out = it->second;
    return true;
}
// one tracer round: may it start its trail, and which row; 0 = none (culled or refused)
inline int take(const Settings& s, const Entry& e, float cameraMetres, bool ownShip, float now) {
    const Lod lod = lodFor(s, cameraMetres, ownShip);
    std::lock_guard g(state().lock);
    State& st = state();
    if (lod == kNone) { ++st.culled; return 0; }
    const bool far = lod == kFar;
    const Verdict v = admit(st.pools[e.pool], e.pool == kAa ? s.aaMax : s.shellMax, s.farShare, s.farPerSecond, far, now, e.life);
    if (v != kAdmitted) { ++st.refused[e.pool][v]; return 0; }
    ++st.started[e.pool][far ? 1 : 0];
#if SHELL_TRAILS_PLANT == 5
    return far ? e.farRow : e.nearRow;                              // plant: the player's own rounds lose their whoosh
#else
    return far ? e.farRow : ownShip ? e.ownRow : e.nearRow;
#endif
}
}  // namespace shell_trails
