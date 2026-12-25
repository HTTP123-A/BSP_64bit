// fire_fx.h - burning oil on the sea and tall smoke columns of burning ships ([fire_fx] of bsp_ultra.ini, ideas 1 and 2 of
// MOD/docs/proposals/ideas_other_games_1222.md, visual_realism_1222.md "Fires and flooding visible"). Pure numbers, no game: the game side is
// fx/fire_fx.cpp (module "fire_fx"), called once per fixed step from scene/step_jobs.cpp; the looks are Effects rows kFirstEffect ..
// kLastEffect written by tools/fx/fire/fire_layer.py from kLooks below (one source for the C++ budget and the .pes files).
//
// What the player sees
//   smoke column  a ship whose fire pool (Repair +34h, 939F70; B20.7 damage model: at most fire_cap fires) is not empty sends up a dark column:
//                 1 fire 300 m, 2 fires 550 m, 3+ fires 800 m (small ships x0.7), rising at 5 + 2 x fires m/s and carried down the wind:
//                 a puff at height h stands where the base was h / rise seconds ago, moved by wind x kWindShare for that time, so the column
//                 leans down the wind and trails behind a moving ship. No fire, no column (a sinking ship keeps its column while it burns).
//   oil fire      a ship that starts to sink leaves an oil patch where it went down (burning when it burned within kRecentFireS), and a
//                 ship that keeps heavy_fires fires for kHeavyHoldS leaks a burning patch every kLeakEveryS. A patch spreads to its
//                 radius in a few minutes (r = rMax (1 - e^(-t / kSpreadS))), drifts with 3 % of the wind (the oil-spill rule of thumb),
//                 burns burn_s seconds (patchy flames + low dark smoke) and its dull, slightly iridescent film fades kFilmAfterS later.
//
// What it costs (budget: 0.4 ms on a GTX 1650 at 1080p with 5 burning ships, worst case; tests/fx/fire_fx_test.cpp checks it)
//   caps          quality 0..2 (Low / Medium / High of the Video menu): patches, burning patches, columns, puffs per column near / far,
//                 beat of a column near / far (Caps).
//   LOD           camera within near_m machine metres (1 shown km = 500 m): base + near + top puffs (kLooks 1120-1122); within cull_m: a few big
//                 far puffs (1123, impostor-like); beyond: nothing. Burning patches: flames near, one far smoke sprite (1130) to cull_m.
//   fill guard    a puff is not started where the camera would be inside it (distance < guard x its last size), and the screen area of the
//                 puffs alive (soft sprite coverage kCoverage, each at its last size seen from the camera now) is kept under fill_screens
//                 screens: full screens of blended pixels. The camera moves (a plane through a column): every plan ends at once the puffs it
//                 came into and, while the screen is over fill_screens, the puff that costs most (trim). 1 screen at 1080p = 2.07 Mpix; a GTX 1650 blends ~8 Gpix/s of soft particles
//                 (rgba16f, depth read: kGtx1650PixPerS), so Medium's 1.5 screens = 0.39 ms. The particles are drawn at full resolution
//                 by the game's particle pass; a half-resolution target would let 4x the screens for the same time (budgetMs halfRes).
//   handles       every start is a one-shot effect that would end by itself (84B6F0 marks it released); the game side keeps one user on it
//                 so a trim can end it, and lets go at the end of kLooks[row].lifeS or when the clock goes back (a new mission).
//
// Plants (tests/fx/fire_fx.py: each must be caught by the test)
//   1 no patch cap     every trigger makes a patch (live patches above the cap)
//   2 smoke no fire    a ship without fire gets a column
//   3 bend upwind      the column leans against the wind
//   4 no fill guard    the screen guard is off (worst case over 0.4 ms)
//   5 no LOD cull      beyond cull_m puffs are started
//   6 never out        a patch burns for ever
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>

#ifdef FIRE_FX_TEST
namespace fire_fx { inline int g_plant = 0; }
#define FIRE_FX_PLANTED(n) (::fire_fx::g_plant == (n))
#else
#define FIRE_FX_PLANTED(n) false
#endif

namespace fire_fx {
constexpr int kFirstEffect = 1120, kLastEffect = 1130;               // Effects rows of the layer (kept_effects.h feature range); 1131-1139 reserved for it, not asked for (B20.9)
enum Row : int {
    kColumnBase = 1120, kColumnNear = 1121, kColumnTop = 1122, kColumnFar = 1123,
    kFilmS = 1124, kFilmM = 1125, kFilmL = 1126, kFlamesS = 1127, kFlamesM = 1128, kFlamesL = 1129, kOilSmokeFar = 1130,
};
// the looks, the contract with the layer (fire_layer.py reads this table): name, seconds a particle lives, size at birth and at the end
// (metres), peak alpha, flat (a floating film on the water, seen at a slant: kFlatShare of its area counts for the fill guard)
struct Look { int row; const char* name; float lifeS, size0, size1, alpha; bool flat; };
inline constexpr Look kLooks[] = {
    {kColumnBase, "FireColumnBase", 10.0f, 25.0f, 60.0f, 0.85f, false},
    {kColumnNear, "FireColumnNear", 14.0f, 60.0f, 130.0f, 0.70f, false},
    {kColumnTop, "FireColumnTop", 18.0f, 110.0f, 240.0f, 0.55f, false},
    {kColumnFar, "FireColumnFar", 20.0f, 170.0f, 330.0f, 0.60f, false},
    {kFilmS, "OilFilmS", 60.0f, 14.0f, 22.0f, 0.50f, true},
    {kFilmM, "OilFilmM", 60.0f, 30.0f, 46.0f, 0.50f, true},
    {kFilmL, "OilFilmL", 60.0f, 55.0f, 85.0f, 0.50f, true},
    {kFlamesS, "OilFlamesS", 7.0f, 5.0f, 16.0f, 0.80f, false},
    {kFlamesM, "OilFlamesM", 7.0f, 6.0f, 22.0f, 0.80f, false},
    {kFlamesL, "OilFlamesL", 7.0f, 7.0f, 28.0f, 0.80f, false},
    {kOilSmokeFar, "OilSmokeFar", 16.0f, 60.0f, 140.0f, 0.60f, false},
};
constexpr int kLookCount = static_cast<int>(sizeof(kLooks) / sizeof(kLooks[0]));
inline const Look* lookOf(int row) {
    for (const Look& l : kLooks) if (l.row == row) return &l;
    return nullptr;
}
constexpr float kFlameRadius[3] = {8.0f, 18.0f, 34.0f};              // the area of a flames row (S, M, L): the layer's emitter Radius
constexpr float kCoverage = 0.6f;                                    // share of a soft smoke sprite's square that is not empty
constexpr float kFlatShare = 0.3f;                                   // a film on the water seen at a slant
constexpr float kWindShare = 0.7f;                                   // the column moves with this share of the wind
constexpr float kOilDrift = 0.03f;                                   // oil drifts with 3 % of the wind
constexpr float kSpreadS = 60.0f;                                    // a patch is at 95 % of its radius after 3 kSpreadS
constexpr float kFilmAfterS = 150.0f;                                // the film stays this long after the fire is out
constexpr float kRecentFireS = 90.0f;                                // a ship that burned this recently leaves a burning patch when it sinks
constexpr float kHeavyHoldS = 30.0f, kLeakEveryS = 90.0f;            // heavy fire: held this long, then a burning patch every so often
constexpr float kFilmEveryS = 20.0f, kFlamesEveryS = 3.0f, kFarSmokeEveryS = 8.0f;
constexpr float kHistoryEveryS = 5.0f;                               // a column remembers where its base was every 5 s
constexpr float kPlanEveryS = 0.25f;                                 // the plan runs 4 times a second of game time
constexpr double kGtx1650PixPerS = 8.0e9;                            // blended soft-particle pixels per second (rgba16f + depth read)
constexpr double kScreenPix1080 = 1920.0 * 1080.0;

struct Settings {
    bool oilFire = true;           // oil_fire: patches of burning oil
    bool smokeColumn = true;       // smoke_column: columns of burning ships
    int quality = 1;               // quality: 0 Low (GTX 1650), 1 Medium, 2 High (RTX 3080)
    float oneFireS = 40.0f;        // one_fire_s: seconds of fire in the pool that count as one fire
    int heavyFires = 3;            // heavy_fires: this many fires at once leak burning oil
    float burnS = 240.0f;          // burn_s: a patch burns this long
    float nearM = 3000.0f;         // near_m: machine metres; full columns and flames within
    float cullM = 14000.0f;        // cull_m: nothing beyond (28 shown km)
    float fovDeg = 60.0f;          // fov_deg: vertical field of view assumed by the fill guard
    float logSeconds = 60.0f;      // log_s: a line of counts every so many seconds of game time (0 = only at exit)
};
struct Caps { int patches, burning, columns, puffsNear, puffsFar; float beatNear, beatFar, fillScreens, guard; };
inline Caps capsOf(int quality) {
    static constexpr Caps k[3] = {
        {4, 2, 3, 5, 3, 4.0f, 7.0f, 1.0f, 1.2f},     // Low: GTX 1650 at 1080p, 0.26 ms of fill at most
        {8, 4, 5, 7, 4, 3.5f, 6.0f, 1.5f, 1.0f},     // Medium: 0.39 ms on a GTX 1650
        {12, 6, 8, 8, 4, 3.0f, 5.0f, 3.0f, 0.8f},    // High: RTX 3080 (~4x the fill of a 1650): ~0.2 ms
    };
    return k[std::clamp(quality, 0, 2)];
}
// the most the fill guard lets through, in ms: screens x pixels / rate (halfRes: a quarter of the pixels)
inline double budgetMs(float screens, double pixPerS = kGtx1650PixPerS, double screenPix = kScreenPix1080, bool halfRes = false) {
    return screens * screenPix * (halfRes ? 0.25 : 1.0) / pixPerS * 1000.0;
}

struct V3 { float x, y, z; };
inline float flatDistance(float ax, float az, float bx, float bz) { return std::sqrt((ax - bx) * (ax - bx) + (az - bz) * (az - bz)); }
inline float distance(const V3& a, const V3& b) { return std::sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z)); }

// the wind on the water: way (unit, x and z) and speed m/s
struct Wind { float x = 1.0f, z = 0.0f, speed = 6.0f; };
// the waves run with the wind (sea_state runCosine / runSine); speed from the sea the ships feel (Pierson-Moskowitz Hs = 0.0246 U^2)
inline Wind windOf(float cosine, float sine, bool known, float hs, float fallbackSpeed) {
    Wind w;
    const float n = std::sqrt(cosine * cosine + sine * sine);
    if (known && n > 1e-3f) w.x = cosine / n, w.z = sine / n;
    else w.x = 0.7071068f, w.z = 0.7071068f;
    w.speed = hs > 0.05f ? std::clamp(std::sqrt(hs / 0.0246f), 2.0f, 20.0f) : std::clamp(fallbackSpeed, 0.0f, 20.0f);
    return w;
}

// ---- a ship as the game side sees it, once per plan
struct ShipView {
    uintptr_t key;                 // the unit's address
    V3 place;                      // x, z of the ship, y of the water there
    float fireS;                   // seconds of fire in the pool (0: none)
    float massT;
    bool sinking;                  // sinkingSeconds > 0
};
inline int firesOf(float fireS, float oneFireS) {
    if (!(fireS > 0.0f)) return 0;
    return std::clamp(static_cast<int>(std::ceil(fireS / std::max(1.0f, oneFireS))), 1, 3);
}
inline float columnHeight(int fires, float massT) {
    static constexpr float k[4] = {0.0f, 300.0f, 550.0f, 800.0f};
    return k[std::clamp(fires, 0, 3)] * (massT < 1000.0f ? 0.7f : 1.0f);
}
inline float riseOf(int fires) { return 5.0f + 2.0f * static_cast<float>(std::clamp(fires, 1, 3)); }

// ---- the puffs alive (for the fill guard): row, place, birth, the game's handle of its effect (0: none yet)
struct Puff { int row = 0; V3 at{}; float born = 0; uint32_t handle = 0; bool live = false; };
constexpr int kMostPuffs = 256;

// ---- what the game side does after a plan: start these (and give the handle to puffs[slot]), end these at once (the camera came too close or
// the screen is too full: Effect::end, then let go), let go of these (their life is over, the effect ended by itself)
struct Start { int row; V3 at; int slot; };
constexpr int kMostStarts = 128;
struct Starts {
    Start items[kMostStarts];
    int count = 0;
    uint32_t ends[kMostPuffs], releases[kMostPuffs];
    int endCount = 0, releaseCount = 0;
    void add(int row, const V3& at, int slot) { if (count < kMostStarts) items[count++] = {row, at, slot}; }
    void end(uint32_t h) { if (h && endCount < kMostPuffs) ends[endCount++] = h; }
    void toLetGo(uint32_t h) { if (h && releaseCount < kMostPuffs) releases[releaseCount++] = h; }   // fire_fx.cpp letGo()s it (our list, no game heap)
};

// ---- an oil patch
struct Patch {
    bool live = false, burning = false;
    float x = 0, z = 0, y = 0, born = 0, burnUntil = 0, endAt = 0, rMax = 0;
    float lastFilm = -1e9f, lastFlames = -1e9f, lastFar = -1e9f;
};
constexpr int kMostPatches = 16;
inline float patchRadius(const Patch& p, float now) { return p.rMax * (1.0f - std::exp(-std::max(0.0f, now - p.born) / kSpreadS)); }
inline float patchSize(float massT) { return std::clamp(12.0f + 0.0008f * massT, 15.0f, 45.0f); }   // destroyer 2,000 t 15 m, battleship 40,000 t 44 m

// ---- a ship we keep an eye on
constexpr int kHistory = 24;                                          // x kHistoryEveryS = 120 s of base places
struct Note {
    uintptr_t key = 0;
    float lastSeen = -1e9f, heavySince = -1.0f, lastLeak = -1e9f, lastFire = -1e9f;
    bool sinkNoted = false;
    float lastBeat = -1e9f, lastFarBeat = -1e9f, lastSample = -1e9f;
    float hx[kHistory] = {}, hz[kHistory] = {}, ht[kHistory] = {};
    int hn = 0, hHead = 0;
    void sample(float now, float x, float z) {
        if (now - lastSample < kHistoryEveryS && hn > 0) return;
        lastSample = now;
        hHead = (hHead + 1) % kHistory;
        hx[hHead] = x, hz[hHead] = z, ht[hHead] = now;
        hn = std::min(hn + 1, kHistory);
    }
    // where the base was `age` seconds ago (the newest sample not younger than that; the oldest one when the history is shorter)
    void baseAt(float now, float age, float x, float z, float* ox, float* oz) const {
        *ox = x, *oz = z;
        if (age < kHistoryEveryS * 0.5f || hn == 0) return;
        for (int i = 0; i < hn; ++i) {
            const int k = (hHead - i + kHistory) % kHistory;
            *ox = hx[k], *oz = hz[k];
            if (now - ht[k] >= age) return;
        }
    }
};
constexpr int kMostNotes = 96;

struct Counts { int32_t started[kLastEffect - kFirstEffect + 1] = {}; int32_t guarded = 0, filled = 0, culled = 0, patches = 0, refusedPatches = 0, columnsDropped = 0, trimmed = 0; };

struct State {
    Patch patches[kMostPatches];
    Note notes[kMostNotes];
    Puff puffs[kMostPuffs];
    int puffCount = 0;                                                // live ones
    float lastPlan = -1e9f, lastNow = -1e9f;
    Counts counts;
};

// ---- the fill guard: share of a screen of blended pixels of a sprite `size` metres at `metres` from the camera
inline float screenShare(float size, float metres, float fovDeg, bool flat) {
    const float t = std::tan(0.5f * fovDeg * 3.14159265f / 180.0f);
    const float hPart = size / (2.0f * std::max(metres, 1.0f) * t);      // of the screen height
    const float wPart = hPart * (1080.0f / 1920.0f);                        // of the screen width (16:9)
    return std::min(hPart, 1.0f) * std::min(wPart, 1.0f) * kCoverage * (flat ? kFlatShare : 1.0f);
}
inline float puffShare(const Puff& p, const V3& eye, float fovDeg) {
    const Look* l = lookOf(p.row);
    return l ? screenShare(l->size1, distance(p.at, eye), fovDeg, l->flat) : 0.0f;
}

inline void forget(State& s, float now, Starts& out) {               // puffs past their life: let go of their effects
    s.puffCount = 0;
    for (Puff& p : s.puffs) {
        if (!p.live) continue;
        const Look* l = lookOf(p.row);
        if (l && now - p.born < l->lifeS && now >= p.born) { ++s.puffCount; continue; }
        out.toLetGo(p.handle);
        p = Puff{};
    }
}
inline float liveShare(const State& s, const V3& eye, float fovDeg) {
    float sum = 0.0f;
    for (const Puff& p : s.puffs) if (p.live) sum += puffShare(p, eye, fovDeg);
    return sum;
}
// the camera moves: a puff it came into is ended, and while the screen holds more than fill_screens the puff that costs most is ended
inline void trim(State& s, const Settings& set, const Caps& caps, const V3& eye, float* share, Starts& out) {
    if (FIRE_FX_PLANTED(4)) return;
    for (Puff& p : s.puffs) {
        if (!p.live) continue;
        const Look* l = lookOf(p.row);
        if (!l || l->flat || distance(p.at, eye) >= caps.guard * l->size1) continue;
        *share -= puffShare(p, eye, set.fovDeg);
        out.end(p.handle);
        p = Puff{};
        --s.puffCount, ++s.counts.trimmed;
    }
    while (*share > caps.fillScreens && s.puffCount > 0) {
        Puff* worst = nullptr; float most = -1.0f;
        for (Puff& p : s.puffs) if (p.live) { const float a = puffShare(p, eye, set.fovDeg); if (a > most) most = a, worst = &p; }
        if (!worst) break;
        *share -= most;
        out.end(worst->handle);
        *worst = Puff{};
        --s.puffCount, ++s.counts.trimmed;
    }
    if (*share < 0.0f) *share = 0.0f;
}
// one puff through the guard: false = not started (camera inside it, the fill budget full, or beyond cull)
inline bool admit(State& s, const Settings& set, const Caps& caps, const V3& eye, int row, const V3& at, float now, float* share, Starts& out) {
    const Look* l = lookOf(row);
    if (!l) return false;
    const float d = distance(at, eye);
    if (d > set.cullM + l->size1 && !FIRE_FX_PLANTED(5)) { ++s.counts.culled; return false; }
    const bool guardOn = !FIRE_FX_PLANTED(4);
    if (guardOn && !l->flat && d < caps.guard * l->size1) { ++s.counts.guarded; return false; }
    const float add = screenShare(l->size1, d, set.fovDeg, l->flat);
    if (guardOn && *share + add > caps.fillScreens) { ++s.counts.filled; return false; }
    int slot = -1;
    for (int i = 0; i < kMostPuffs && slot < 0; ++i) if (!s.puffs[i].live) slot = i;
    if (slot < 0 || out.count >= kMostStarts) { ++s.counts.filled; return false; }
    *share += add;
    s.puffs[slot] = Puff{row, at, now, 0u, true};
    ++s.puffCount;
    ++s.counts.started[row - kFirstEffect];
    out.add(row, at, slot);
    return true;
}

inline Note* noteOf(State& s, uintptr_t key, float now) {
    Note* free = nullptr; Note* oldest = &s.notes[0];
    for (Note& n : s.notes) {
        if (n.key == key) return &n;
        if (!free && n.key == 0) free = &n;
        if (n.lastSeen < oldest->lastSeen) oldest = &n;
    }
    Note* n = free ? free : oldest;
    *n = Note{};
    n->key = key;
    n->lastSeen = now;
    return n;
}

// a new patch: when full, a patch that does not burn is replaced first, then the oldest; burning ones above the cap start without fire
inline bool addPatch(State& s, const Caps& caps, const Settings& set, float x, float y, float z, float rMax, bool burning, float now) {
    int live = 0, burningNow = 0;
    Patch* slot = nullptr;
    for (Patch& p : s.patches) {
        if (p.live) { ++live; burningNow += p.burning && now < p.burnUntil; }
        else if (!slot) slot = &p;
    }
    const int cap = FIRE_FX_PLANTED(1) ? kMostPatches : std::min(caps.patches, kMostPatches);
    if (live >= cap || !slot) {
        Patch* victim = nullptr;
        for (Patch& p : s.patches) if (p.live && !(p.burning && now < p.burnUntil) && (!victim || p.born < victim->born)) victim = &p;
        if (!victim) for (Patch& p : s.patches) if (p.live && (!victim || p.born < victim->born)) victim = &p;
        if (!victim || live < cap) { ++s.counts.refusedPatches; return false; }
        if (victim->burning && now < victim->burnUntil) --burningNow;
        slot = victim;
    }
    Patch p;
    p.live = true;
    p.burning = burning && burningNow < caps.burning;
    p.x = x, p.y = y, p.z = z, p.born = now, p.rMax = rMax;
    p.burnUntil = p.burning ? now + set.burnS : now;
    p.endAt = p.burnUntil + kFilmAfterS;
    if (FIRE_FX_PLANTED(6)) p.burnUntil = p.endAt = 1e30f;
    *slot = p;
    ++s.counts.patches;
    return true;
}

// the puffs of one column this beat. Rows: the lowest a base puff, above 60 % of the height top puffs, between them near puffs; far: big puffs
inline void columnPuffs(State& s, const Settings& set, const Caps& caps, const Note& n, const ShipView& v, const Wind& w, const V3& eye, bool near,
                        float now, float* share, Starts& out) {
    const int fires = firesOf(v.fireS, set.oneFireS);
    const float height = columnHeight(fires, v.massT), rise = riseOf(fires);
    const int k = near ? caps.puffsNear : caps.puffsFar;
    const float sign = FIRE_FX_PLANTED(3) ? -1.0f : 1.0f;
    for (int i = 0; i < k; ++i) {
        const float h = near && i == 0 ? 15.0f : height * (static_cast<float>(i) + (near ? 0.0f : 0.5f)) / static_cast<float>(k) + (near ? 15.0f : 0.0f);
        const float age = h / rise;
        float bx, bz;
        n.baseAt(now, age, v.place.x, v.place.z, &bx, &bz);
        const float drift = sign * w.speed * kWindShare * age;
        const V3 at{bx + w.x * drift, v.place.y + h, bz + w.z * drift};
        const int row = !near ? kColumnFar : i == 0 ? kColumnBase : h > 0.6f * height ? kColumnTop : kColumnNear;
        admit(s, set, caps, eye, row, at, now, share, out);
    }
}

// the mission is over (mission_end.h): its effects go, nothing of it stays
inline void forgetAll(State& s, Starts& out) {
    out.count = out.endCount = out.releaseCount = 0;
    for (const Puff& p : s.puffs) if (p.live) out.toLetGo(p.handle);
    s = State{};
}

// the whole plan of one moment: ships (with or without fire), the camera, the wind. Returns the effects to start (at most kMostStarts)
inline void plan(State& s, const Settings& set, const ShipView* ships, int count, const V3& eye, const Wind& w, float now, Starts& out) {
    out.count = out.endCount = out.releaseCount = 0;
    if (now < s.lastNow - 1.0f) forgetAll(s, out);                     // the clock went back without a mission's end (its own forgetAll has emptied the state then)
    const float dt = s.lastNow > -1e8f ? std::clamp(now - s.lastNow, 0.0f, 5.0f) : 0.0f;
    s.lastNow = now;
    if (now - s.lastPlan < kPlanEveryS) return;
    s.lastPlan = now;
    const Caps caps = capsOf(set.quality);
    forget(s, now, out);
    float share = liveShare(s, eye, set.fovDeg);
    trim(s, set, caps, eye, &share, out);
    // ships: notes, triggers, the burning ones by distance
    int order[kMostNotes]; float dist[kMostNotes]; int burning = 0;
    for (int i = 0; i < count && i < kMostNotes; ++i) {
        const ShipView& v = ships[i];
        Note& n = *noteOf(s, v.key, now);
        if (now - n.lastSeen > 1.0f) n.heavySince = -1.0f;              // not in the last plans (the game side passes burning / sinking ships)
        n.lastSeen = now;
        n.sample(now, v.place.x, v.place.z);
        const int fires = firesOf(v.fireS, set.oneFireS);
        if (fires > 0) n.lastFire = now;
        if (set.oilFire) {
            if (v.sinking && !n.sinkNoted) {
                n.sinkNoted = true;
                addPatch(s, caps, set, v.place.x, v.place.y, v.place.z, patchSize(v.massT), now - n.lastFire <= kRecentFireS, now);
            }
            const bool heavy = !v.sinking && fires >= set.heavyFires && v.fireS >= (set.heavyFires - 0.5f) * set.oneFireS;
            if (!heavy) n.heavySince = -1.0f;
            else if (n.heavySince < 0.0f) n.heavySince = now;
            else if (now - n.heavySince >= kHeavyHoldS && now - n.lastLeak >= kLeakEveryS) {
                n.lastLeak = now;
                addPatch(s, caps, set, v.place.x, v.place.y, v.place.z, 0.5f * patchSize(v.massT), true, now);
            }
        }
        const bool smokes = FIRE_FX_PLANTED(2) || fires > 0;
        if (set.smokeColumn && smokes) { order[burning] = i; dist[burning] = flatDistance(v.place.x, v.place.z, eye.x, eye.z); ++burning; }
    }
    // columns: the nearest burning ships, at most caps.columns
    for (int a = 1; a < burning; ++a)
        for (int b = a; b > 0 && dist[b] < dist[b - 1]; --b) std::swap(dist[b], dist[b - 1]), std::swap(order[b], order[b - 1]);
    if (burning > caps.columns) s.counts.columnsDropped += burning - caps.columns;
    for (int c = 0; c < std::min(burning, caps.columns); ++c) {
        const ShipView& v = ships[order[c]];
        Note& n = *noteOf(s, v.key, now);
        const bool near = dist[c] <= set.nearM;
        if (!near && dist[c] > set.cullM && !FIRE_FX_PLANTED(5)) { ++s.counts.culled; continue; }
        float& last = near ? n.lastBeat : n.lastFarBeat;
        if (now - last < (near ? caps.beatNear : caps.beatFar)) continue;
        last = now;
        columnPuffs(s, set, caps, n, v, w, eye, near, now, &share, out);
    }
    // patches: drift, film, flames, far smoke, the end
    for (Patch& p : s.patches) {
        if (!p.live) continue;
        if (now >= p.endAt) { p.live = false; continue; }
        p.x += w.x * w.speed * kOilDrift * dt, p.z += w.z * w.speed * kOilDrift * dt;
        const float r = patchRadius(p, now), d = flatDistance(p.x, p.z, eye.x, eye.z);
        const int band = r < 15.0f ? 0 : r < 32.0f ? 1 : 2;
        const V3 at{p.x, p.y, p.z};
        if (now - p.lastFilm >= kFilmEveryS && now < p.endAt - 0.5f * kFilmEveryS) { p.lastFilm = now; admit(s, set, caps, eye, kFilmS + band, at, now, &share, out); }
        if (!(p.burning && now < p.burnUntil)) continue;
        if (d <= set.nearM) {
            if (now - p.lastFlames >= kFlamesEveryS) { p.lastFlames = now; admit(s, set, caps, eye, kFlamesS + band, at, now, &share, out); }
        } else if (now - p.lastFar >= kFarSmokeEveryS) {
            p.lastFar = now;
            admit(s, set, caps, eye, kOilSmokeFar, V3{p.x, p.y + 40.0f, p.z}, now, &share, out);
        }
    }
}

inline int livePatches(const State& s, float now, int* burning = nullptr) {
    int n = 0, b = 0;
    for (const Patch& p : s.patches) if (p.live) { ++n; b += p.burning && now < p.burnUntil; }
    if (burning) *burning = b;
    return n;
}
inline void line(const State& s, char* text, size_t size, float now) {
    const Counts& c = s.counts;
    int burning = 0;
    const int patches = livePatches(s, now, &burning);
    int32_t column = 0, oil = 0;
    for (int r = kColumnBase; r <= kColumnFar; ++r) column += c.started[r - kFirstEffect];
    for (int r = kFilmS; r <= kOilSmokeFar; ++r) oil += c.started[r - kFirstEffect];
    std::snprintf(text, size, "fire fx at %.0f s: patches %d live (%d burning), %d made, %d refused; puffs alive %d, started column %d / oil %d; "
                  "guarded %d, over fill %d, ended early %d, culled %d, columns over cap %d", now, patches, burning, c.patches, c.refusedPatches, s.puffCount,
                  column, oil, c.guarded, c.filled, c.trimmed, c.culled, c.columnsDropped);
}
}  // namespace fire_fx
