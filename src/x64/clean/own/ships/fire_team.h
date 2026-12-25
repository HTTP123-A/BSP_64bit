// fire_team.h - damage-control hose teams at a ship's fires (owner 23.12: "a few fixed places on the ship; when there is a fire, water is
// sprayed like a hose onto that spot, with the hose line from the nearest hose connection"; Fletcher first, then the other classes, bigger
// ships a few more hoses: docs/proposals/fire_teams_plan.md). Rules only (plain C++, no game header): ships/deck_crew.cpp does the game side
// (module ship_deckcrew), the stations of each class are data (fire_team_classes.h, written from the ship's model by
// tools/mod/fire_team/stations.py), the looks are Effects rows kHoseRow / kSprayRow (tools/fx/fireteam/fireteam_layer.py), the offline test
// is tests/fire_team (run.py --plant).
//
// What the player sees, on a ship of a class in the table (VehicleClass id, class + 70h) that burns, within cull_m of the camera and among the
// ships nearest it (fire_ships):
//   a team of two sailors (the game's own deck figures: Idle posts the class got at mission load, hidden until needed) stands at the hose plug
//   (a fixed station on the main deck) and at the nozzle; a hose (a chain of 2 m dark strips, FireHoseSegment) lies along the deck from the
//   plug towards the fire with a little slack, rising the last 1.2 m to the nozzle; a spray of white water and mist (FireHoseSpray) plays from
//   the nozzle onto the fire. The fire goes out (or the plug's mount is destroyed, the ship sinks, leaves the cull): the spray stops, the hose
//   fades in a second (the strips are not made again), the two men go (their post is hidden again).
// Which fires: the game's own fire effects of the ship's damage sections (engine room / fuel / magazine fires: RepairTask 93AA90, the place
//   it attaches them at, noted by ships/repair.cpp setSectionEffect), and while the ship's fire pool burns (Repair +34h, 939F70) the model's
//   own fire point (aux "fire", fallback=1). Each fire is matched to the nearest fire point of the table (within kSnapM): its plugs, best first,
//   with the hose run checked offline against the deck (no hose through a deckhouse). A fire no table point is near: the nearest plug in
//   reach, a straight hose.
// How many: per ship min(the class's hoses, fire_hoses_most) at once (destroyer 2, heavy cruiser 4, carrier 5: the class table), one hose per
//   fire, one fire per hose; the plug of a hose is used by no other hose. Ships with hoses at once: fire_ships (at most kShipSets = 2: the class
//   has posts for two ships, each ship that gets hoses holds one set until it has none).
// Cost: hoses * (segments <= kMostSegments + 1 spray) looping effects per ship, at most 2 ships: 2 x 2 x 14 = 56 effects for two burning
//   destroyers; nothing per frame but the plan every look_s (0.5 s) per burning ship in the table.
// Never: a figure made by us (the posts are made once at mission load; the game makes and ends their figures), a change to the damage model
//   (spray_cut=0 by default: with spray_cut > 0 a sprayed fire loses spray_cut seconds of its pool per second and hose: flagged, not for MP).
// config/game/bsp_ultra.ini [crew]; a missing key = no fire team (the game as it was):
//   fire_teams=0|1, fire_cull_m (600), fire_ships (2), fire_hoses_most (6), fire_look_s (0.5), fire_fallback (1), fire_spray_cut (0),
//   fire_axis (2: the row of the effect matrix the hose / spray runs along: 0 right, 1 up, 2 front; a flight sets it if the strips stand up),
//   fire_delay_s (4: the team arrives this long after the fire is seen)
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); }

namespace fire_team {
struct P3 { float x, y, z; };
struct Station { float x, y, z, inboard; };                // a hose plug on the deck (model frame), inboard = +1 / -1 across
struct FireSpot { P3 at; int station[3]; float run[3]; };  // a fire point of the model, its plugs best first (-1 none), hose run from each
enum class Hull : uint8_t { kDD, kCL, kCA, kCV, kBB };
struct ClassTable {
    int id; const char* model; Hull hull; int hoses;
    const Station* stations; int stationCount;
    const FireSpot* fires; int fireCount;
    const P3* idle; int idleCount;                         // the class's own deck posts in the model (frame check)
    float halfBeam, zMin, zMax;
};

constexpr int kRowFirst = 1170, kHoseRow = 1170, kSprayRow = 1171, kRowLast = 1179;   // Effects rows: the fire teams' block 1170-1179 (kept_effects.h kEffectBlocks; B20.9: 1131/1132 were fire_fx's reserved rows)
// the rows by name (kept_effects.h keeps them loaded; tools/checks/kept_effects.py sees the asks here, as air_fx.h kEffectNames)
inline constexpr const char* kEffectNames[] = {"FireHoseSegment", "FireHoseSpray"};   // kHoseRow, kSprayRow
static_assert(kSprayRow == kHoseRow + 1 && sizeof kEffectNames / sizeof kEffectNames[0] == 2, "one name per row, in row order");
constexpr int kMostHoses = 6, kMostSegments = 16, kShipSets = 2, kMenPerHose = 2, kMostFires = 24;
constexpr float kSegmentM = 2.0f;                          // one hose strip (FireHoseSegment Length)
constexpr float kHoseWidthM = 0.07f;                       // 2.5 in fire hose ~ 70 mm across (the strip's Width)
constexpr float kStandoffM = 3.5f;                         // the nozzleman stands this far short of the fire
constexpr float kReachM = 25.0f;                           // plug to fire across the deck (a fire beyond: no hose)
constexpr float kSprayM = 12.0f;                           // nozzle to fire
constexpr float kSnapM = 8.0f;                             // a fire this near a fire point of the table is that point's fire
constexpr float kDeadMountM = 6.0f;                        // a destroyed mount this near a plug: the plug is gone

struct Settings {
    bool on = false;
    float cullM = 600.0f;
    int ships = 2;
    int hosesMost = 6;
    float lookS = 0.5f;
    bool fallback = true;
    float sprayCut = 0.0f;
    int axis = 2;
    float delayS = 4.0f;
};
inline Settings readSettings() {
    Settings s;
    s.on = ultra::IniInt("crew", "fire_teams", 0) != 0;
    s.cullM = std::clamp(ultra::IniFloat("crew", "fire_cull_m", s.cullM), 50.0f, 3000.0f);
    s.ships = std::clamp(ultra::IniInt("crew", "fire_ships", s.ships), 1, kShipSets);
    s.hosesMost = std::clamp(ultra::IniInt("crew", "fire_hoses_most", s.hosesMost), 1, kMostHoses);
    s.lookS = std::clamp(ultra::IniFloat("crew", "fire_look_s", s.lookS), 0.1f, 5.0f);
    s.fallback = ultra::IniInt("crew", "fire_fallback", 1) != 0;
    s.sprayCut = std::clamp(ultra::IniFloat("crew", "fire_spray_cut", s.sprayCut), 0.0f, 1.0f);
    s.axis = std::clamp(ultra::IniInt("crew", "fire_axis", s.axis), 0, 2);
    s.delayS = std::clamp(ultra::IniFloat("crew", "fire_delay_s", s.delayS), 0.0f, 60.0f);
    return s;
}
inline const Settings& settings() { static const Settings s = readSettings(); return s; }

struct Tuning {                                            // one switch per rule, for the offline plants
    bool capHoses = true;                                  // at most the class's hoses (and hoses_most) per ship
    bool cull = true;                                      // nothing beyond cull_m / past the nearest fire_ships
    bool stopWhenOut = true;                               // a fire that is out loses its hose
    bool reach = true;                                     // a fire beyond kReachM gets no hose
    bool oneHosePerPlug = true;
    bool deadPlug = true;                                  // no hose from a plug whose mount is destroyed
    bool classOnly = true;                                 // only classes in the table
    bool lastStripBack = true;                             // the last strip is laid from the nozzle back (none sticks out past it)
};
inline Tuning& tuning() { static Tuning t; return t; }

// ---- 1. the class: a table row, or none (a class not in the table is left as it was)
inline const ClassTable* classIn(const ClassTable* table, int count, int id) {
    for (int i = 0; i < count; ++i) if (table[i].id == id) return &table[i];
    return nullptr;
}
inline int hosesOf(const ClassTable& c, const Settings& s) {
    const int n = std::min(c.hoses, s.hosesMost);
    return tuning().capHoses ? std::clamp(n, 0, kMostHoses) : kMostHoses;
}
// the posts the class gets at mission load: kShipSets sets of hoses x 2 men
inline int postsOf(const ClassTable& c, const Settings& s) { return kShipSets * hosesOf(c, s) * kMenPerHose; }
struct PostRole { int set, hose, man; };                   // man 0 = plugman, 1 = nozzleman
inline PostRole roleOfPost(const ClassTable& c, const Settings& s, int k) {
    const int h = std::max(hosesOf(c, s), 1);
    return PostRole{k / (h * kMenPerHose), (k / kMenPerHose) % h, k % kMenPerHose};
}

// ---- 2. a ship gets hoses at all: within cull_m and among the fire_ships nearest the camera (of the ships that burn)
inline bool shipGetsHoses(const Settings& s, float distanceSq, int rank) {
    if (!s.on) return false;
    if (!tuning().cull) return true;
    return distanceSq <= s.cullM * s.cullM && rank < s.ships;
}

// ---- 3. fires and plugs
inline float flat(P3 a, P3 b) { return std::hypot(a.x - b.x, a.z - b.z); }
inline float dist3(P3 a, P3 b) { const float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z; return std::sqrt(x * x + y * y + z * z); }
struct Fire { P3 at; int key; };                           // key: 0.. = a table fire point, 100 + part = a section fire nowhere near one
inline int snap(const ClassTable& c, P3 at) {
    int best = -1; float d = kSnapM;
    for (int i = 0; i < c.fireCount; ++i) { const float e = dist3(at, c.fires[i].at); if (e < d) d = e, best = i; }
    return best;
}
struct Hose { bool on = false; int station = -1, key = -1; P3 fire{}; float run = 0.0f; float since = 0.0f; };
// the plugs a fire may be fought from, best first; run = the hose run along the deck
inline int plugsFor(const ClassTable& c, const Fire& f, int* station, float* run, int most) {
    int n = 0;
    if (f.key >= 0 && f.key < c.fireCount) {
        const FireSpot& spot = c.fires[f.key];
        for (int i = 0; i < 3 && n < most; ++i) if (spot.station[i] >= 0 && spot.station[i] < c.stationCount) station[n] = spot.station[i], run[n++] = spot.run[i];
        return n;
    }
    // no table point: the nearest plugs in reach, a straight hose to standoff short of the fire
    float d[3] = {1e9f, 1e9f, 1e9f}; int k[3] = {-1, -1, -1};
    for (int i = 0; i < c.stationCount; ++i) {
        const P3 p{c.stations[i].x, c.stations[i].y, c.stations[i].z};
        const float e = flat(p, f.at);
        if (tuning().reach && e > kReachM) continue;
        for (int j = 0; j < 3; ++j) if (e < d[j]) { for (int m = 2; m > j; --m) d[m] = d[m - 1], k[m] = k[m - 1]; d[j] = e; k[j] = i; break; }
    }
    for (int j = 0; j < 3 && n < most; ++j) if (k[j] >= 0) station[n] = k[j], run[n++] = std::max(d[j] - kStandoffM, 0.5f);
    return n;
}
// the hoses of a ship now, from the fires now: hoses whose fire burns on keep their plug; a new fire gets its best free plug that still
// stands; at most `cap` hoses. plugAlive[i]: plug i usable. Returns the hoses on.
inline int plan(const ClassTable& c, const Fire* fires, int fireCount, const bool* plugAlive, int cap, float now, Hose* hoses) {
    cap = std::clamp(cap, 0, kMostHoses);
    bool used[64] = {};
    bool fought[kMostFires] = {};
    int on = 0;
    for (int h = 0; h < kMostHoses; ++h) {
        Hose& x = hoses[h];
        if (!x.on) continue;
        int f = -1;
        for (int i = 0; i < fireCount && i < kMostFires; ++i) if (fires[i].key == x.key && !fought[i]) { f = i; break; }
        const bool plugOk = x.station >= 0 && x.station < c.stationCount && (!tuning().deadPlug || plugAlive[x.station]);
        if ((f < 0 && tuning().stopWhenOut) || !plugOk || (tuning().capHoses && on >= cap)) { x = Hose{}; continue; }
        if (f >= 0) { fought[f] = true; x.fire = fires[f].at; }
        if (x.station < 64) used[x.station] = true;
        ++on;
    }
    for (int i = 0; i < fireCount && i < kMostFires; ++i) {
        if (fought[i] || (tuning().capHoses && on >= cap)) continue;
        int st[3]; float run[3];
        const int n = plugsFor(c, fires[i], st, run, 3);
        for (int j = 0; j < n; ++j) {
            if (st[j] >= 64 || (tuning().oneHosePerPlug && used[st[j]]) || (tuning().deadPlug && !plugAlive[st[j]])) continue;
            const P3 p{c.stations[st[j]].x, c.stations[st[j]].y, c.stations[st[j]].z};
            if (tuning().reach && flat(p, fires[i].at) > kReachM) continue;
            int h = 0;
            while (h < kMostHoses && hoses[h].on) ++h;
            if (h == kMostHoses) break;
            hoses[h] = Hose{true, st[j], fires[i].key, fires[i].at, run[j], now};
            used[st[j]] = true; fought[i] = true; ++on;
            break;
        }
    }
    return on;
}

// ---- 4. the hose as it lies (tools/mod/fire_team/stations.py hose_line: the same numbers): from the plug (deck + 6 cm) straight towards the
// fire for `run` m with a slack bow to the side (0.06 x run, at most 0.6 m), the last 1.2 m up to the nozzle 1 m above the plug's deck.
// out[0] = the plug, out[n-1] = the nozzle; n - 1 chords of at most kSegmentM.
inline int hoseLine(const Station& s, P3 fire, float run, P3* out, int most) {
    const float dx = fire.x - s.x, dz = fire.z - s.z, dist = std::hypot(dx, dz);
    const float ux = dist > 1e-3f ? dx / dist : 0.0f, uz = dist > 1e-3f ? dz / dist : 1.0f;
    run = std::max(std::min(run, dist), std::min(kSegmentM, std::max(dist, 0.5f)));   // at least one strip long (unless the fire is nearer)
    const float sx = -uz, sz = ux, bow = std::min(0.6f, 0.06f * run);
    const float rise0 = std::max(run - 1.2f, 0.0f), rise = run - rise0;
    const int cap = std::max(most - 1, 1);
    int k = std::max(1, static_cast<int>(std::ceil(run / kSegmentM)));
    for (;; ++k) {                                         // as few chords as keep every chord within one strip
        k = std::min(k, cap);
        float longest = 0.0f;
        for (int i = 0; i <= k; ++i) {
            const float t = static_cast<float>(i) / static_cast<float>(k), along = run * t;
            const float lift = 0.06f + 0.94f * (rise > 1e-4f ? std::clamp((along - rise0) / rise, 0.0f, 1.0f) : 1.0f);
            const float off = bow * std::sin(3.14159265f * t);
            out[i] = P3{s.x + ux * along + sx * off, s.y + lift, s.z + uz * along + sz * off};
            if (i > 0) longest = std::max(longest, dist3(out[i - 1], out[i]));
        }
        if (longest <= kSegmentM || k == cap) break;
    }
    return k + 1;
}
// a strip: from `from` along `to - from`, kSegmentM long. The last strip is laid from the nozzle back, so no strip passes the nozzle.
struct Strip { P3 at, along; };
inline int strips(const P3* line, int n, Strip* out, int most) {
    int m = 0;
    for (int i = 0; i + 1 < n && m < most; ++i) {
        const bool last = tuning().lastStripBack && i + 2 == n;
        const P3 a = last ? line[i + 1] : line[i], b = last ? line[i] : line[i + 1];
        const float x = b.x - a.x, y = b.y - a.y, z = b.z - a.z, l = std::sqrt(x * x + y * y + z * z);
        if (!(l > 1e-4f)) continue;
        out[m++] = Strip{a, P3{x / l, y / l, z / l}};
    }
    return m;
}
// the spray: from the nozzle at the fire, aimed a little high (the stream falls ~1 m over 10 m)
inline Strip sprayOf(P3 nozzle, P3 fire) {
    const float d = dist3(nozzle, fire);
    float x = fire.x - nozzle.x, y = fire.y - nozzle.y + 0.1f * d, z = fire.z - nozzle.z;
    const float l = std::sqrt(x * x + y * y + z * z);
    if (l > 1e-4f) x /= l, y /= l, z /= l; else x = 0, y = 1, z = 0;
    return Strip{nozzle, P3{x, y, z}};
}

// ---- 5. places: a 64-byte place (rows right, up, front, place; row vectors), the front row = `dir` flattened (men stand upright)
inline void manPlace(P3 at, float fx, float fz, float* m) {
    float l = std::hypot(fx, fz);
    if (!(l > 1e-4f)) fx = 0.0f, fz = 1.0f, l = 1.0f;
    fx /= l; fz /= l;
    const float rows[16] = {fz, 0.0f, -fx, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, fx, 0.0f, fz, 0.0f, at.x, at.y, at.z, 1.0f};   // right = up x front
    for (int i = 0; i < 16; ++i) m[i] = rows[i];
}
// the two men of a hose: the plugman 0.6 m inboard of the plug facing along the hose, the nozzleman on the deck under the nozzle facing the fire
inline void menOf(const Station& s, const P3* line, int n, P3 fire, float* plugman, float* nozzleman) {
    const P3 a = line[0], b = line[std::min(1, n - 1)], nz = line[n - 1];
    manPlace(P3{s.x + 0.6f * s.inboard, s.y, s.z}, b.x - a.x, b.z - a.z, plugman);
    manPlace(P3{nz.x, s.y, nz.z}, fire.x - nz.x, fire.z - nz.z, nozzleman);
}
// an effect's frame: row `axis` = along, the others square to it
inline void effectFrame(const Strip& s, int axis, float* m) {
    const float a[3] = {s.along.x, s.along.y, s.along.z};
    float h[3] = {0.0f, 1.0f, 0.0f};                       // a helper not along a
    if (std::fabs(a[1]) > 0.9f) h[0] = 1.0f, h[1] = 0.0f;
    float b[3] = {a[1] * h[2] - a[2] * h[1], a[2] * h[0] - a[0] * h[2], a[0] * h[1] - a[1] * h[0]};
    const float lb = std::sqrt(b[0] * b[0] + b[1] * b[1] + b[2] * b[2]);
    for (float& v : b) v /= lb;
    const float c[3] = {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
    const float* rows[3];
    rows[axis] = a; rows[(axis + 1) % 3] = b; rows[(axis + 2) % 3] = c;
    for (int r = 0; r < 3; ++r) { m[4 * r] = rows[r][0]; m[4 * r + 1] = rows[r][1]; m[4 * r + 2] = rows[r][2]; m[4 * r + 3] = 0.0f; }
    m[12] = s.at.x; m[13] = s.at.y; m[14] = s.at.z; m[15] = 1.0f;
}

// ---- 6. the class's places are in the model frame: enough of its own posts stand on the model's idle points
inline bool frameMatches(const ClassTable& c, const P3* places, int count) {
    if (c.idleCount == 0) return true;                       // the model has no idle points (Iowa 1945): no frame to compare, the model frame is trusted
    int hit = 0;
    for (int i = 0; i < count; ++i)
        for (int j = 0; j < c.idleCount; ++j) if (dist3(places[i], c.idle[j]) < 0.3f) { ++hit; break; }
    return hit >= std::min(3, std::max(1, c.idleCount / 2));
}
}  // namespace fire_team
