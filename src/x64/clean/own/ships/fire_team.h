// fire_team.h - damage-control hose teams at a ship's fires (owner 23.12: "a few fixed places on the ship; when there is a fire, water is
// sprayed like a hose onto that spot, with the hose line from the nearest hose connection"; Fletcher first, then the other classes, bigger
// ships a few more hoses: docs/proposals/fire_teams_plan.md). Rules only (plain C++, no game header): ships/deck_crew.cpp does the game side
// (module ship_deckcrew), the stations of each class are data (fire_team_classes.h, written from the ship's model by
// tools/mod/fire_team/stations.py), the looks are Effects rows kHoseRow / kStreamRow / kSplashRow (tools/fx/fireteam/fireteam_layer.py), the offline test
// is tests/fire_team (run.py --plant).
//
// What the player sees, on a ship of a class in the table (VehicleClass id, class + 70h) that burns, within cull_m of the camera and among the
// ships nearest it (fire_ships):
//   a team of two sailors (the game's own deck figures: Idle posts the class got at mission load, hidden until needed) stands at the hydrant
//   (a fixed place on the deck, on a carrier on the catwalk beside the flight deck) and at the nozzle; a hose (a chain of 2 m dark strips,
//   FireHoseSegment) lies along the deck from the hydrant with a little slack, rising the last 1.2 m to the nozzle; a white stream flies
//   from the nozzle in an arc (a chain of 3 m pieces, FireHoseStream) and ends in splash and mist (FireHoseSplash) where it lands. The fire goes out (or the hydrant's mount is destroyed, the ship sinks, leaves the
//   cull): the spray stops, the hose fades in a second (the strips are not made again), the two men go (their post is hidden again).
// Which fires: the game's own fire effects of the ship's damage sections (engine room / fuel / magazine fires: RepairTask 93AA90, the place
//   it attaches them at, noted by ships/repair.cpp setSectionEffect), and while the ship's fire pool burns (Repair +34h, 939F70) the model's
//   own fire point (aux "fire", fallback=1). Fires near one fire point of the table (kSnapM) are one fire.
// Which hydrant, for a fire at a fire point of the table: the first usable one of the point's list (Water, waterFor). stations.py writes the list from
//   the ship model: for each hydrant the hose and the arc whose water gets nearest to the fire WITHOUT passing through the ship (the stream ends at
//   the first thing it meets), the list in order of waterCost: metres from the hydrant to the fire + kMissCost x metres the water ends short of the
//   fire + kFarCost for a long stream. So a near hydrant with a free line comes first, then one with a lob over the obstacle, and a hydrant whose
//   stream stops at the wrong side of a deckhouse last. A lookup: nothing is traced while the game runs.
// Which hydrant, for a fire near no point of the table: plugFor, at run time: the NEAREST free hydrant that still stands, within kReachM of the fire, from which a hose can be laid
//   so that the nozzle comes within kSprayM of it (layFor: over the free runs of the hydrant in 32 directions, checked offline against the
//   deck: no hose through a deckhouse, past a step or a deck's edge). A fire no hydrant gets at like that (a bridge top, a tower, a deck with
//   its hydrants shot away) is fought from the nearest one within kFarM, the hose laid as near as it comes, the stream aimed at it (what stands
//   between is not known there).
// How many: per ship min(the class's hoses, fire_hoses_most) at once (destroyer 2, cruiser 4-6, battleship / carrier 8-12: the class table);
//   every fire gets one hose before any gets a second, at most hosesPerFire (destroyer 1, cruiser 2, bigger 3); a hydrant feeds one hose.
//   Ships with hoses at once: fire_ships (at most kShipSets = 2: the class has posts for two ships, each ship that gets hoses holds one set
//   until it has none); all ships together at most fire_hoses_total (12), the nearest ship first (hosesLeft).
// Cost: the plan every look_s (0.5 s) per burning ship in the table, nothing per frame; looping effects at most fire_hoses_total x
//   kMostEffects, as laid some 8-12 per hose: 100-150 for 12 hoses.
// The water works (owner 24.12: "water sprayed into the fire and the fire gets smaller"), fire_shrink=1: while a stream gets at a fire, the flames of
//   THAT fire are drawn smaller and smaller, 1 -> fire_shrink_to in fire_shrink_s under one good stream (shareAfter: more hoses faster, a far or
//   poor stream half as fast, a stream that ends more than kNoWaterM short does nothing); no water: they grow back over fire_regrow_s. The game
//   ends the fire as before. Only the picture: effects/flame_share.h draws the fire's particles closer to its foot and smaller; no damage, no
//   random number, no message changes (safe in multiplayer, every player sees his own hoses).
// What burns there: the section fire effect (engine room 66: a flame that stays; fuel tank 76 / 138: a big fire). A magazine's (67) is only an
//   explosion, and at the fallback fire point the game shows nothing at all: fire_flame=1 puts the class's own fuel tank fire there while a team
//   can see it (one effect per fire), or the hoses would spray a bare deck.
// Never: a figure made by us (the posts are made once at mission load; the game makes and ends their figures), a change to the damage model
//   (spray_cut=0 by default: with spray_cut > 0 a sprayed fire loses spray_cut seconds of its pool per second and hose: flagged, not for MP).
// config/game/bsp_ultra.ini [crew]; a missing key = no fire team (the game as it was):
//   fire_teams=0|1, fire_cull_m (600), fire_ships (2), fire_hoses_most (12), fire_hoses_total (12), fire_look_s (0.5), fire_fallback (1),
//   fire_spray_cut (0), fire_delay_s (4: the team arrives this long after the fire is seen), fire_shrink (0), fire_shrink_s (30),
//   fire_shrink_to (0.3), fire_regrow_s (60), fire_flame (0)
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); }

namespace fire_team {
struct P3 { float x, y, z; };
// a hydrant (model frame): its foot (x, y, z); inboard = +1 / -1 across; the hose lies on the deck at height `lay` from `lip` m inboard on (a
// carrier's catwalk: up over the flight deck's edge; lip 0, lay = y elsewhere), the deck rising `sheer` m per m ahead; free = 32 letters, the
// length a hose can lie straight in direction k * 11.25 degrees from ahead to starboard, in half metres (0-9, A-Z = 10-35, a-s = 36-54)
struct Station { float x, y, z, inboard, lip, lay, sheer, bow; const char* free; };
enum class Hull : uint8_t { kDD, kCL, kCA, kCV, kBB };
// water on a fire point from one hydrant (written by stations.py from the ship model): the hose runs `run` m in direction dir (k * 11.25 degrees),
// the stream leaves its nozzle and ends at (x, y, z) cm: on the fire, or at the first thing it meets; lob cm = how high its middle stands over the
// straight line (more over an obstacle)
struct Water { uint8_t station, dir, run, kind; int16_t x, y, z, lob; };
constexpr int kWaterFar = 1, kWaterPoor = 2;               // kind: a long stream or a far hydrant; ends more than kPoorM further from the fire than the best one
struct ClassTable {
    int id; const char* model; Hull hull; int hoses;
    const Station* stations; int stationCount;
    const P3* fires; int fireCount;                        // the model's fire points
    const Water* water; const uint16_t* waterAt;           // fire point j: water[waterAt[j]] .. water[waterAt[j + 1] - 1], the best first
    const P3* idle; int idleCount;                         // the class's own deck posts in the model (frame check)
    float halfBeam, zMin, zMax;
};

constexpr int kRowFirst = 1170, kHoseRow = 1170, kStreamRow = 1172, kSplashRow = 1173, kRowLast = 1179;   // 1171: the one-piece spray of B20.9-B20.11, not used again. Effects rows: the fire teams' block 1170-1179 (kept_effects.h kEffectBlocks; B20.9: 1131/1132 were fire_fx's reserved rows)
// the rows by name (kept_effects.h keeps them loaded; tools/checks/kept_effects.py sees the asks here, as air_fx.h kEffectNames)
inline constexpr const char* kEffectNames[] = {"FireHoseSegment", "FireHoseStream", "FireHoseSplash"};   // kHoseRow, kStreamRow, kSplashRow
constexpr int kConeAxis = 1;                               // the row of an effect's frame its cones blow along: up (effects/particle_births.cpp startFromCone: cos on y)
constexpr int kMostHoses = 12, kMostSegments = 16, kShipSets = 2, kMenPerHose = 2, kMostFires = 24, kMostStations = 64, kDirs = 32;
constexpr int kMostPieces = 12, kMostEffects = kMostSegments + kMostPieces + 1;
constexpr float kSegmentM = 2.0f;                          // one hose strip (FireHoseSegment Length)
constexpr float kStreamM = 3.0f;                           // one piece of the stream (FireHoseStream), and the shortest stream
constexpr float kStreamMost = kStreamM * kMostPieces;      // the longest one along its arc
constexpr float kFlatLob = 0.05f;                          // the flattest stream: its middle this part of the distance over the straight line (16 m/s over 10 m)
constexpr float kMissCost = 3.0f, kFarCost = 8.0f, kPoorM = 5.0f;   // waterCost, kWaterPoor
constexpr float kHoseWidthM = 0.07f;                       // 2.5 in fire hose ~ 70 mm across (the strip's Width)
constexpr float kStandoffM = 3.5f;                         // the nozzleman stands this far short of the fire
constexpr float kRunMost = 27.0f;                          // the longest hose: two 50 ft lengths less the slack (stations.py RUN_MAX)
constexpr float kReachM = 25.0f;                           // hydrant to fire across the deck
constexpr float kSprayM = 12.0f;                           // nozzle to fire
constexpr float kFarM = 32.0f, kFarSprayM = 30.0f;         // the same when nothing nearer gets at the fire (the stream falls short of a tower)
constexpr float kNearM = 2.5f;                             // no man nearer the fire than this
constexpr float kSnapM = 8.0f;                             // a fire this near a fire point of the table is that point's fire
constexpr float kDeadMountM = 6.0f;                        // a destroyed mount this near a plug: the plug is gone
constexpr float kNoWaterM = 12.0f;                         // a stream that ends this far from the fire does not work on it
constexpr int kMagazineFire = 67, kFuelTank = 6;           // the Effects row of a magazine's fire: an explosion, no flame stays; the damage part (DamageSection) of the fuel tank

struct Settings {
    bool on = false;
    float cullM = 600.0f;
    int ships = 2;
    int hosesMost = 12;
    int hosesTotal = 12;
    float lookS = 0.5f;
    bool fallback = true;
    float sprayCut = 0.0f;
    float delayS = 4.0f;
    bool shrink = false;
    float shrinkS = 30.0f, shrinkTo = 0.3f, regrowS = 60.0f;
    bool flame = false;
};
inline Settings readSettings() {
    Settings s;
    s.on = ultra::IniInt("crew", "fire_teams", 0) != 0;
    s.cullM = std::clamp(ultra::IniFloat("crew", "fire_cull_m", s.cullM), 50.0f, 3000.0f);
    s.ships = std::clamp(ultra::IniInt("crew", "fire_ships", s.ships), 1, kShipSets);
    s.hosesMost = std::clamp(ultra::IniInt("crew", "fire_hoses_most", s.hosesMost), 1, kMostHoses);
    s.hosesTotal = std::clamp(ultra::IniInt("crew", "fire_hoses_total", s.hosesTotal), 1, kShipSets * kMostHoses);
    s.lookS = std::clamp(ultra::IniFloat("crew", "fire_look_s", s.lookS), 0.1f, 5.0f);
    s.fallback = ultra::IniInt("crew", "fire_fallback", 1) != 0;
    s.sprayCut = std::clamp(ultra::IniFloat("crew", "fire_spray_cut", s.sprayCut), 0.0f, 1.0f);
    s.delayS = std::clamp(ultra::IniFloat("crew", "fire_delay_s", s.delayS), 0.0f, 60.0f);
    s.shrink = ultra::IniInt("crew", "fire_shrink", 0) != 0;
    s.shrinkS = std::clamp(ultra::IniFloat("crew", "fire_shrink_s", s.shrinkS), 2.0f, 600.0f);
    s.shrinkTo = std::clamp(ultra::IniFloat("crew", "fire_shrink_to", s.shrinkTo), 0.05f, 1.0f);
    s.regrowS = std::clamp(ultra::IniFloat("crew", "fire_regrow_s", s.regrowS), 2.0f, 600.0f);
    s.flame = ultra::IniInt("crew", "fire_flame", 0) != 0;
    return s;
}
inline const Settings& settings() { static const Settings s = readSettings(); return s; }

struct Tuning {                                            // one switch per rule, for the offline plants
    bool capHoses = true;                                  // at most the class's hoses (and hoses_most) per ship
    bool cull = true;                                      // nothing beyond cull_m / past the nearest fire_ships
    bool stopWhenOut = true;                               // a fire that is out loses its hose
    bool reach = true;                                     // a fire beyond kReachM (kFarM) gets no hose
    bool nearest = true;                                   // the nearest hydrant, not just any in reach
    bool freeRun = true;                                   // a hose lies only where the deck is free
    bool far = true;                                       // a fire nothing gets at is fought from the nearest hydrant in kFarM
    bool oneEach = true;                                   // every fire has a hose before any has two
    bool total = true;                                     // fire_hoses_total over all ships, the nearest first
    bool oneHosePerPlug = true;
    bool deadPlug = true;                                  // no hose from a plug whose mount is destroyed
    bool classOnly = true;                                 // only classes in the table
    bool lastStripBack = true;                             // the last strip is laid from the nozzle back (none sticks out past it)
    bool shrinks = true;                                   // a fire under water gets smaller
    bool regrows = true;                                   // and grows back without it
    bool floor = true;                                     // never below fire_shrink_to (the game puts it out, not we)
    bool moreFaster = true;                                // more water, faster
    bool poorSlower = true;                                // a far or poor stream works half as fast, one that falls short not at all
    bool ownFireOnly = true;                               // the water on one fire does nothing for another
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
    for (int i = 0; i < c.fireCount; ++i) { const float e = dist3(at, c.fires[i]); if (e < d) d = e, best = i; }
    return best;
}
inline P3 baseOf(const Station& s) { return P3{s.x + s.inboard * s.lip, s.lay, s.z}; }   // where the hose begins to lie on the deck
inline int riserStrips(const Station& s) {                // the strips a catwalk hydrant's hose needs up to the flight deck
    return s.lip > 0.0f ? std::max(1, static_cast<int>(std::ceil(std::hypot(s.lip, s.lay - s.y) / kSegmentM))) : 0;
}
inline float metresOf(char c) { return 0.5f * static_cast<float>(c <= '9' ? c - '0' : c <= 'Z' ? c - 'A' + 10 : c - 'a' + 36); }
inline float freeRun(const Station& s, int k) { return tuning().freeRun ? std::min(metresOf(s.free[k]), kRunMost) : kRunMost; }
// how a hose lies from a hydrant for a fire: straight along (ux, uz) for run m; reach = nozzle to fire (aim: a fire under the deck is
// fought on the deck above it)
struct Lay { float ux = 0.0f, uz = 1.0f, run = 0.0f, reach = 1e9f; P3 aim{}; bool ok = false; P3 end{}; float lob = 0.0f; };   // end, lob: the stream
inline P3 nozzleOf(const Station& s, float ux, float uz, float run) {
    const P3 b = baseOf(s);
    return P3{b.x + ux * run, s.lay + s.sheer * uz * run + 1.0f, b.z + uz * run};
}
inline P3 aimOf(const Station& s, P3 fire) { return P3{fire.x, std::max(fire.y, s.lay + 0.3f), fire.z}; }
inline Lay layFor(const Station& s, P3 fire) {
    Lay best;
    best.aim = best.end = aimOf(s, fire);
    float least = 1e9f;
    for (int k = 0; k < kDirs; ++k) {
        const float a = 6.28318531f * static_cast<float>(k) / static_cast<float>(kDirs), ux = std::sin(a), uz = std::cos(a);
        const float most = std::min(freeRun(s, k), 1.75f * static_cast<float>(kMostSegments - riserStrips(s)));   // no longer than its strips (1.75: the last one also rises 0.94 m to the nozzle)
        for (float run = kSegmentM; run <= most + 1e-3f; run += 1.0f) {        // at least one strip long
            const P3 n = nozzleOf(s, ux, uz, run);
            if (flat(n, best.aim) < kNearM) continue;
            const float reach = dist3(n, best.aim), cost = std::max(0.0f, reach - kStandoffM) + 0.15f * run;
            if (cost < least) least = cost, best.ux = ux, best.uz = uz, best.run = run, best.reach = reach, best.ok = true;
        }
    }
    if (best.ok) best.lob = kFlatLob * flat(nozzleOf(s, best.ux, best.uz, best.run), best.end);
    return best;
}
struct Hose { bool on = false, far = false; int station = -1, key = -1; P3 fire{}; Lay lay{}; float since = 0.0f; };
// the nearest usable hydrant for a fire (-1 none) and how its hose lies. far: the second try, when no hydrant gets at it properly
inline int plugFor(const ClassTable& c, P3 fire, const bool* usable, bool far, Lay& lay) {
    const float most = far ? kFarM : kReachM, spray = far ? kFarSprayM : kSprayM;
    bool tried[kMostStations] = {};
    for (;;) {
        int k = -1; float d = tuning().nearest ? 1e9f : -1.0f;
        for (int i = 0; i < c.stationCount && i < kMostStations; ++i) {
            if (tried[i] || !usable[i]) continue;
            const float e = flat(baseOf(c.stations[i]), fire);
            if (tuning().reach && e > most) continue;
            if (tuning().nearest ? e < d : e > d) d = e, k = i;
        }
        if (k < 0) return -1;
        tried[k] = true;
        lay = layFor(c.stations[k], fire);
        if (lay.ok && (lay.reach <= spray || !tuning().reach)) return k;
    }
}
// a hose and stream of the table (a fire at fire point j)
inline Lay layOf(const ClassTable& c, int j, const Water& w) {
    const Station& s = c.stations[w.station];
    const float a = 6.28318531f * static_cast<float>(w.dir) / static_cast<float>(kDirs);
    Lay l;
    l.ux = std::sin(a); l.uz = std::cos(a); l.run = static_cast<float>(w.run);
    l.aim = aimOf(s, c.fires[j]);
    l.end = P3{0.01f * static_cast<float>(w.x), 0.01f * static_cast<float>(w.y), 0.01f * static_cast<float>(w.z)};
    l.lob = 0.01f * static_cast<float>(w.lob);
    l.reach = dist3(nozzleOf(s, l.ux, l.uz, l.run), l.end);
    l.ok = true;
    return l;
}
// how dear water is (the order of a fire point's list)
inline float waterCost(const ClassTable& c, int j, const Water& w) {
    const Lay l = layOf(c, j, w);
    return flat(baseOf(c.stations[w.station]), c.fires[j]) + kMissCost * dist3(l.end, l.aim) + ((w.kind & kWaterFar) != 0 ? kFarCost : 0.0f);
}
// the first usable hydrant of fire point j's list (-1 none) for its nth hose (1 = the first): a second hose only where its water gets there too, a
// third not from afar
inline int waterFor(const ClassTable& c, int j, const bool* usable, int nth, Lay& lay, bool& far) {
    int k = -1;
    for (int i = c.waterAt[j]; i < c.waterAt[j + 1]; ++i) {
        const Water& w = c.water[i];
        const bool isFar = (w.kind & kWaterFar) != 0;
        if (!usable[w.station] || (isFar && (nth > 2 || !tuning().far)) || ((w.kind & kWaterPoor) != 0 && nth > 1)) continue;
        k = w.station; lay = layOf(c, j, w); far = isFar;
        if (tuning().nearest) break;                       // a plant: the last one
    }
    return k;
}
inline int hosesPerFire(const ClassTable& c) { return c.hull == Hull::kDD ? 1 : c.hull == Hull::kCL || c.hull == Hull::kCA ? 2 : 3; }
// what a ship may have of the hoses of all ships: its class's, less what the ships nearer the camera hold
inline int hosesLeft(int hosesOfClass, int onNearerShips, const Settings& s) {
    return tuning().total ? std::clamp(s.hosesTotal - onNearerShips, 0, hosesOfClass) : hosesOfClass;
}
// the hoses of a ship now, from the fires now: a hose whose fire burns on keeps its hydrant; every fire gets the nearest free hydrant that still
// stands, then a second (third) hose while there are any; at most `cap` hoses, a fire without one takes the place of another's second.
// plugAlive[i]: hydrant i usable. Returns the hoses on.
inline int plan(const ClassTable& c, const Fire* fires, int fireCount, const bool* plugAlive, int cap, float now, Hose* hoses) {
    cap = tuning().capHoses ? std::clamp(cap, 0, kMostHoses) : kMostHoses;
    fireCount = std::min(fireCount, kMostFires);
    bool usable[kMostStations];
    for (int i = 0; i < kMostStations; ++i) usable[i] = i < c.stationCount && (!tuning().deadPlug || plugAlive[i]);
    int fought[kMostFires] = {}, fireOf[kMostHoses], on = 0;
    const int per = hosesPerFire(c);
    for (int h = 0; h < kMostHoses; ++h) {
        Hose& x = hoses[h];
        fireOf[h] = -1;
        if (!x.on) continue;
        for (int i = 0; i < fireCount; ++i) if (fires[i].key == x.key) { fireOf[h] = i; break; }
        const bool plugOk = x.station >= 0 && x.station < kMostStations && usable[x.station];
        if ((fireOf[h] < 0 && tuning().stopWhenOut) || !plugOk) { x = Hose{}; fireOf[h] = -1; continue; }
        if (fireOf[h] >= 0) ++fought[fireOf[h]];
        if (tuning().oneHosePerPlug) usable[x.station] = false;
        ++on;
    }
    const auto dropOne = [&](int least) {                  // the last hose of the fire that has the most, if it has `least`
        int worst = -1;
        for (int h = kMostHoses - 1; h >= 0; --h) {
            if (!hoses[h].on) continue;
            const int n = fireOf[h] < 0 ? kMostHoses : fought[fireOf[h]];
            if (n >= least && (worst < 0 || n > (fireOf[worst] < 0 ? kMostHoses : fought[fireOf[worst]]))) worst = h;
        }
        if (worst < 0) return false;
        if (fireOf[worst] >= 0) --fought[fireOf[worst]];
        usable[hoses[worst].station] = !tuning().deadPlug || plugAlive[hoses[worst].station];
        hoses[worst] = Hose{}; fireOf[worst] = -1; --on;
        return true;
    };
    while (on > cap && dropOne(0)) {}
    const auto fight = [&](int i, bool far) {
        Lay lay;
        const bool listed = fires[i].key >= 0 && fires[i].key < c.fireCount;
        if (listed && far) return false;                   // its list had the far ones too
        const int k = listed ? waterFor(c, fires[i].key, usable, fought[i] + 1, lay, far) : plugFor(c, fires[i].at, usable, far, lay);
        if (k < 0 || (on >= cap && (fought[i] > 0 || !dropOne(2)))) return false;
        int h = 0;
        while (h < kMostHoses && hoses[h].on) ++h;
        if (h == kMostHoses) return false;
        hoses[h] = Hose{true, far, k, fires[i].key, lay.aim, lay, now};
        if (tuning().oneHosePerPlug) usable[k] = false;
        fireOf[h] = i; ++fought[i]; ++on;
        return true;
    };
    if (tuning().oneEach)
        for (int i = 0; i < fireCount; ++i) if (fought[i] == 0 && !fight(i, false) && tuning().far && fought[i] == 0) fight(i, true);
    for (int n = 1; n <= per; ++n)
        for (int i = 0; i < fireCount && on < cap; ++i) {
            if (tuning().oneEach) { if (fought[i] == n - 1 && n > 1 && !fight(i, false) && n == 2 && tuning().far) fight(i, true); }   // two at a tower
            else while (fought[i] < per && on < cap && fight(i, false)) {}
        }
    return on;
}

// ---- 3b. the water works: how big a fire is drawn (1 = as the game has it)
// what a stream does for its fire: 1 a good one, 0.5 a far one or one that ends more than kPoorM from it, 0 none
inline float waterOf(const Hose& h) {
    if (!h.on) return 0.0f;
    if (!tuning().poorSlower) return 1.0f;
    const float miss = dist3(h.lay.end, h.fire);
    return miss > kNoWaterM ? 0.0f : h.far || miss > kPoorM ? 0.5f : 1.0f;
}
inline float waterOn(const Hose* hoses, int key) {
    float water = 0.0f;
    for (int h = 0; h < kMostHoses; ++h) if (hoses[h].key == key || !tuning().ownFireOnly) water += waterOf(hoses[h]);
    return water;
}
// dt seconds later: straight down to shrinkTo in shrinkS under water 1 (2 hoses 1.5 times, 3 hoses twice as fast), straight back up in regrowS
inline float shareAfter(float share, float water, float dt, const Settings& s) {
    const float way = 1.0f - s.shrinkTo;
    if (water > 0.0f) {
        if (!tuning().shrinks) return share;
        const float pace = water <= 1.0f || !tuning().moreFaster ? std::min(water, 1.0f) : 0.5f + 0.5f * water;
        share -= way * pace * dt / s.shrinkS;
        return tuning().floor ? std::max(share, s.shrinkTo) : share;
    }
    return tuning().regrows ? std::min(share + way * dt / s.regrowS, 1.0f) : share;
}
// where a flame of ours stands: at the fire, on the deck over it (the deck of the nearest hydrant)
inline P3 onDeck(const ClassTable& c, P3 fire) {
    int nearest = 0;
    for (int i = 1; i < c.stationCount; ++i) if (flat(baseOf(c.stations[i]), fire) < flat(baseOf(c.stations[nearest]), fire)) nearest = i;
    return c.stationCount > 0 ? aimOf(c.stations[nearest], fire) : fire;
}

// ---- 4. the hose as it lies: from the hydrant (deck + 6 cm; on a carrier's catwalk first up over the edge of the flight deck) along the deck for
// lay.run m with a slack bow to the side (0.06 x run, at most s.bow = 0.6 m, 0.1 m on a narrow side deck: stations.py keeps the free runs clear of it), the last 1.2 m up to the
// nozzle 1 m above the deck. out[0] = the hydrant, out[n-1] = the nozzle; chords of at most kSegmentM.
inline int hoseLine(const Station& s, const Lay& lay, P3* out, int most) {
    int n = 0;
    const P3 b = baseOf(s), foot{s.x, s.y + 0.06f, s.z};
    if (s.lip > 0.0f) {
        const P3 top{b.x, s.lay + 0.06f, b.z};
        const int k = riserStrips(s);
        for (int i = 0; i < k && n < most - 2; ++i) {
            const float t = static_cast<float>(i) / static_cast<float>(k);
            out[n++] = P3{foot.x + (top.x - foot.x) * t, foot.y + (top.y - foot.y) * t, foot.z};
        }
    }
    const float run = lay.run, sx = -lay.uz, sz = lay.ux, bow = std::min(s.bow, 0.06f * run);
    const float rise0 = std::max(run - 1.2f, 0.0f), rise = run - rise0;
    const int cap = std::max(most - n - 1, 1);
    int k = std::max(1, static_cast<int>(std::ceil(run / kSegmentM)));
    for (;; ++k) {                                         // as few chords as keep every chord within one strip
        k = std::min(k, cap);
        float longest = 0.0f;
        for (int i = 0; i <= k; ++i) {
            const float t = static_cast<float>(i) / static_cast<float>(k), along = run * t;
            const float lift = 0.06f + 0.94f * (rise > 1e-4f ? std::clamp((along - rise0) / rise, 0.0f, 1.0f) : 1.0f);
            const float off = bow * std::sin(3.14159265f * t);
            out[n + i] = P3{b.x + lay.ux * along + sx * off, s.lay + s.sheer * lay.uz * along + lift, b.z + lay.uz * along + sz * off};
            if (i > 0) longest = std::max(longest, dist3(out[n + i - 1], out[n + i]));
        }
        if (longest <= kSegmentM || k == cap) break;
    }
    return n + k + 1;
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
// the stream: from the nozzle to its end in an arc, `lob` m over the straight line at its middle (what it does under gravity at one speed); share 0 .. 1
inline P3 streamAt(P3 nozzle, P3 end, float lob, float share) {
    return P3{nozzle.x + (end.x - nozzle.x) * share, nozzle.y + (end.y - nozzle.y) * share + 4.0f * lob * share * (1.0f - share), nozzle.z + (end.z - nozzle.z) * share};
}
// its pieces, each a straight kStreamM along the arc: the first at the nozzle, the last ends where the stream ends, the others between (they overlap)
inline int pieces(P3 nozzle, P3 end, float lob, Strip* out, int most) {
    constexpr int kSteps = 96;
    P3 at[kSteps + 1]; float way[kSteps + 1] = {};
    for (int i = 0; i <= kSteps; ++i) {
        at[i] = streamAt(nozzle, end, lob, static_cast<float>(i) / static_cast<float>(kSteps));
        if (i > 0) way[i] = way[i - 1] + dist3(at[i - 1], at[i]);
    }
    const float length = way[kSteps];
    if (!(length > 1e-3f) || most < 1) return 0;
    const auto along = [&](float metres) {
        int i = 1;
        while (i < kSteps && way[i] < metres) ++i;
        const float t = std::clamp((metres - way[i - 1]) / std::max(way[i] - way[i - 1], 1e-6f), 0.0f, 1.0f);
        return P3{at[i - 1].x + (at[i].x - at[i - 1].x) * t, at[i - 1].y + (at[i].y - at[i - 1].y) * t, at[i - 1].z + (at[i].z - at[i - 1].z) * t};
    };
    const int n = std::clamp(static_cast<int>(std::ceil(length / kStreamM)), 1, most);
    for (int k = 0; k < n; ++k) {
        const float from = n > 1 ? std::max(length - kStreamM, 0.0f) * static_cast<float>(k) / static_cast<float>(n - 1) : 0.0f;
        const P3 a = along(from), b = along(std::min(from + kStreamM, length));
        const float l = std::max(dist3(a, b), 1e-6f);
        out[k] = Strip{a, P3{(b.x - a.x) / l, (b.y - a.y) / l, (b.z - a.z) / l}};
    }
    return n;
}
inline Strip splashAt(P3 end) { return Strip{end, P3{0.0f, 1.0f, 0.0f}}; }   // it flies up from where the stream lands

// ---- 5. places: a 64-byte place (rows right, up, front, place; row vectors), the front row = `dir` flattened (men stand upright)
inline void manPlace(P3 at, float fx, float fz, float* m) {
    float l = std::hypot(fx, fz);
    if (!(l > 1e-4f)) fx = 0.0f, fz = 1.0f, l = 1.0f;
    fx /= l; fz /= l;
    const float rows[16] = {fz, 0.0f, -fx, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, fx, 0.0f, fz, 0.0f, at.x, at.y, at.z, 1.0f};   // right = up x front
    for (int i = 0; i < 16; ++i) m[i] = rows[i];
}
// the two men of a hose: the plugman beside the hydrant (0.6 m inboard of it, on a catwalk astern of it) facing along the hose, the nozzleman on
// the deck under the nozzle facing the fire
constexpr float kPlugmanM = 0.6f;
inline P3 plugmanAt(const Station& s) { return s.lip > 0.0f ? P3{s.x, s.y, s.z - kPlugmanM} : P3{s.x + kPlugmanM * s.inboard, s.y, s.z}; }
inline void menOf(const Station& s, const P3* line, int n, P3 fire, float* plugman, float* nozzleman) {
    const P3 a = line[0], b = line[std::min(1, n - 1)], nz = line[n - 1];
    manPlace(plugmanAt(s), b.x - a.x, b.z - a.z, plugman);
    manPlace(P3{nz.x, nz.y - 1.0f, nz.z}, fire.x - nz.x, fire.z - nz.z, nozzleman);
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
