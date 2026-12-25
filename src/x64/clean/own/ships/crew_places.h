// crew_places.h - where the men of a ship stand and walk ([crew], owner 24.12: nobody floating, inside a wall or in a barrel). The places are
// written from each ship's own model by tools/mod/crew/places.py (crew_places_classes.h); the rules here say who stands where at a moment.
// Plain C++, no game header: ships/deck_crew.cpp does the game side, tests/crew_places/run.py --plant checks the rules.
//   mounts   round every gun mount a ring of kDirs places on the open deck; `free` = the directions where a man can stand (deck under his feet at
//            deckY, no wall, not over the side, outside what the mount sweeps when it turns). The crew stands behind the gun and goes round
//            with it: never within kBarrelClear of the barrels. No free place = no man (never a guessed one).
//   posts    the class's own "Idle" posts: right as they are, moved to the nearest right place, or left out
//   walks    paths on the open deck from one wall of the superstructure to another. In peace men walk to and fro; at the alarm they run to the
//            nearer end (the door) and are gone; after the stand-down they come out of a door again.
// Model frame: x to starboard, y up, z ahead, metres; y is the deck under the feet. Directions: k * 360 / kDirs degrees from ahead to starboard.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace crew_places {
constexpr int kDirs = 16, kMostCrew = 4, kMostWalks = 6;
constexpr float kPi = 3.14159265f, kTurn = 2.0f * kPi;
constexpr float kBarrelClear = 0.87f;                    // 50 degrees: no man this near the direction the barrels point to
constexpr float kApart = 0.70f;                          // m between two men of a mount at least

struct Mount { float x, y, z; float r, deckY; uint16_t free; };                // the slot in the model; the ring
struct Post { float x, y, z; float toX, toY, toZ; bool use; };                 // an own post of the class: as the model has it -> where it goes
struct Point { float x, y, z; };
struct Walk { int16_t first, count; };                                         // points of the path; both ends are doors
struct ClassTable {
    int id;                                              // VehicleClass number
    const char* model;
    bool japan;                                          // the uniform: by the navy of the class, not by who sails it in a mission
    const Mount* mounts; int mountCount;
    const Post* posts; int postCount;
    const Point* points;
    const Walk* walks; int walkCount;
};

// one switch per rule, for the offline plants and the planted flights ([crew] plant = the number, 0 none)
struct Tuning {
    bool clearOfBarrel = true;                           // 1
    bool ringOnly = true;                                // 2 only free places
    bool dryOnly = true;                                 // 3 nobody under water
    bool uprightOnly = true;                             // 4 nobody on a capsized ship
    bool runInside = true;                               // 5 the walkers go in at the alarm
    bool classUniform = true;                            // 6
    bool mountGone = true;                               // 7 no crew at a destroyed mount
    bool onDeck = true;                                  // 8 the height of the deck (planted: 1.2 m above it)
    bool knowsFigure = true;                             // 9 a new figure at an old address is put to its place
};
inline Tuning& tuning() { static Tuning t; return t; }
inline void plant(int n) {
    Tuning& t = tuning();
    bool* rule[] = {&t.clearOfBarrel, &t.ringOnly, &t.dryOnly, &t.uprightOnly, &t.runInside, &t.classUniform, &t.mountGone, &t.onDeck, &t.knowsFigure};
    if (n >= 1 && n <= 9) *rule[n - 1] = false;
}

inline float wrap(float a) { a = std::fmod(a, kTurn); return a > kPi ? a - kTurn : a <= -kPi ? a + kTurn : a; }
inline float towards(float a, float want, float most) { return wrap(a + std::clamp(wrap(want - a), -most, most)); }
inline float angleOf(int dir) { return wrap(kTurn * static_cast<float>(dir) / static_cast<float>(kDirs)); }

// ---- 1. the crew of a mount. `gun` = where the barrels point (0 = ahead, + to starboard). Gives the men's directions (the first `men` that find
// a place); returns how many. The gunner stands right behind the gun, the others beside him, each at the free place nearest to his own.
inline float ownPlace(float gun, int k) {                // planted fault 1: they stand before the barrels
    static const float kAfter[kMostCrew] = {0.0f, 0.9f, -0.9f, 1.6f};        // from right behind the gun
    return wrap(gun + (tuning().clearOfBarrel ? kPi : 0.0f) + kAfter[k & (kMostCrew - 1)]);
}
inline int crewOf(const Mount& m, float gun, int men, int* dirs) {
    int n = 0;
    uint32_t taken = 0;
    for (int k = 0; k < men && k < kMostCrew; ++k) {
        const float want = ownPlace(gun, k);
        int best = -1; float bestOff = 1e9f;
        for (int d = 0; d < kDirs; ++d) {
            if (tuning().ringOnly && !(m.free >> d & 1)) continue;
            if (taken >> d & 1) continue;
            const float a = angleOf(d);
            if (tuning().clearOfBarrel && std::fabs(wrap(a - gun)) < kBarrelClear) continue;
            bool close = false;
            for (int j = 0; j < n; ++j) close |= 2.0f * m.r * std::sin(0.5f * std::fabs(wrap(a - angleOf(dirs[j])))) < kApart;
            if (close) continue;
            const float off = std::fabs(wrap(a - want));
            if (off < bestOff - 1e-4f) bestOff = off, best = d;
        }
        if (best < 0) break;
        dirs[n++] = best; taken |= 1u << best;
    }
    return n;
}
struct Stand { float x, y, z, faceX, faceZ; };
inline float lift() { return tuning().onDeck ? 0.0f : 1.2f; }
inline Stand standAt(const Mount& m, float a) {          // on the ring in direction a, looking at the gun
    const float sx = std::sin(a), cz = std::cos(a);
    return Stand{m.x + m.r * sx, m.deckY + lift(), m.z + m.r * cz, -sx, -cz};
}
// does the figure the game shows now stand where we put our man last? The game takes a figure away and gives a later one the same address: known by
// its address alone the new one kept the place of the class, the middle of the mount (USN class 23, 24.12). real = its own place in the ship
inline bool stillThere(const Stand& put, const float* real) {
    return !tuning().knowsFigure || std::fabs(put.x - real[0]) + std::fabs(put.y - real[1]) + std::fabs(put.z - real[2]) < 0.01f;
}

inline bool isFree(const Mount& m, float a) { return !tuning().ringOnly || (m.free >> (static_cast<int>(std::lround(wrap(a) / kTurn * kDirs) + kDirs) % kDirs) & 1); }

// the crew of one mount from step to step. A man goes to a new place only when the barrels come near him or his place is far from behind the gun
// (kSlack), along the ring at `pace` m/s, never through the barrels; barrels that turn faster than he walks take him along. Where the ring has a gap
// between two free places (a wall, no deck) he does not go through it: he is at the other side at once.
constexpr float kSlack = 0.80f, kWarn = 0.12f;           // radians
struct Ring { float at[kMostCrew] = {}; int dirs[kMostCrew] = {}; bool moves[kMostCrew] = {}; int men = 0, asked = -1; };
inline void stepRing(Ring& r, const Mount& m, float gun, int men, float dt, float pace = 1.5f) {
    dt = std::clamp(dt, 0.0f, 0.5f);
    bool again = r.asked != men;
    for (int k = 0; k < r.men && !again; ++k) {
        const float a = angleOf(r.dirs[k]);
        again = (tuning().clearOfBarrel && std::fabs(wrap(a - gun)) < kBarrelClear + kWarn) || std::fabs(wrap(a - ownPlace(gun, k))) > kSlack;
    }
    if (again) {
        int dirs[kMostCrew] = {};
        const int n = crewOf(m, gun, men, dirs);
        for (int k = 0; k < n; ++k) { if (k >= r.men) r.at[k] = angleOf(dirs[k]); r.dirs[k] = dirs[k]; }
        r.men = n; r.asked = men;
    }
    const float most = pace * dt / std::max(0.5f, m.r);
    for (int k = 0; k < r.men; ++k) {
        const float to = angleOf(r.dirs[k]);
        float way = wrap(to - r.at[k]);
        const float barrel = wrap(gun - r.at[k]);
        if (way * barrel > 0.0f && std::fabs(barrel) < std::fabs(way)) way -= way > 0.0f ? kTurn : -kTurn;      // the barrels lie between: the other way round
        r.moves[k] = std::fabs(way) > 1e-3f;
        const float next = wrap(r.at[k] + std::clamp(way, -most, most));
        r.at[k] = !r.moves[k] ? to : isFree(m, next) ? next : to;
        const float off = wrap(r.at[k] - gun);
        if (tuning().clearOfBarrel && std::fabs(off) < kBarrelClear) {
            const float pushed = wrap(gun + (off < 0.0f ? -kBarrelClear : kBarrelClear));
            r.at[k] = isFree(m, pushed) ? pushed : to;
        }
    }
}

// ---- 2. a walker: `s` = metres along the path from its first point
struct Walker { float s = 0.0f; int way = 1; float rest = 0.0f; bool inside = false; bool started = false; };
struct Pace { float walk = 1.71f, run = 4.0f, restS = 3.0f; };                 // m/s: the game's walk (1.82 s loop); run_unarmed_matroz; the turn
inline float lengthOf(const Point* p, int n) {
    float l = 0.0f;
    for (int i = 1; i < n; ++i) l += std::sqrt((p[i].x - p[i - 1].x) * (p[i].x - p[i - 1].x) + (p[i].y - p[i - 1].y) * (p[i].y - p[i - 1].y) + (p[i].z - p[i - 1].z) * (p[i].z - p[i - 1].z));
    return l;
}
// one step of dt seconds; returns true while he is to be seen
inline bool step(Walker& w, float length, bool alert, float dt, float startShare, const Pace& pace) {
    if (!w.started) { w = Walker{}; w.started = true; w.inside = alert; w.s = startShare * length; }
    dt = std::clamp(dt, 0.0f, 0.5f);
    if (alert && tuning().runInside) {
        if (w.inside) return false;
        w.rest = 0.0f;
        w.way = w.s < 0.5f * length ? -1 : 1;
        w.s += static_cast<float>(w.way) * pace.run * dt;
        if (w.s <= 0.0f || w.s >= length) { w.s = std::clamp(w.s, 0.0f, length); w.inside = true; return false; }
        return true;
    }
    if (w.inside) { w.inside = false; w.rest = 0.0f; w.way = w.s < 0.5f * length ? 1 : -1; }      // out of the door he went in by
    if (w.rest > 0.0f) { w.rest -= dt; return true; }
    w.s += static_cast<float>(w.way) * pace.walk * dt;
    if (w.s <= 0.0f || w.s >= length) { w.s = std::clamp(w.s, 0.0f, length); w.way = -w.way; w.rest = pace.restS; }
    return true;
}
inline Stand walkerAt(const Point* p, int n, float s, int way) {
    int i = 1;
    float at = 0.0f, l = 0.0f;
    for (; i < n; ++i) {
        const float dx = p[i].x - p[i - 1].x, dy = p[i].y - p[i - 1].y, dz = p[i].z - p[i - 1].z;
        l = std::sqrt(dx * dx + dy * dy + dz * dz);
        if (at + l >= s || i == n - 1) break;
        at += l;
    }
    const Point &a = p[i - 1], &b = p[i];
    const float u = l > 1e-4f ? std::clamp((s - at) / l, 0.0f, 1.0f) : 0.0f, h = std::max(1e-4f, std::hypot(b.x - a.x, b.z - a.z)), f = static_cast<float>(way);
    return Stand{a.x + (b.x - a.x) * u, a.y + (b.y - a.y) * u + lift(), a.z + (b.z - a.z) * u, f * (b.x - a.x) / h, f * (b.z - a.z) / h};
}

// ---- 3. can a man be there at all: his feet above the sea, the ship not on her side. footY = the world height of his feet over the sea there
constexpr float kDryM = 0.35f, kUprightMin = 0.64f;                            // 50 degrees of list
inline bool canStand(float footY, float shipUpY) {
    if (tuning().dryOnly && !(footY > kDryM)) return false;
    return !tuning().uprightOnly || shipUpY > kUprightMin;
}

// ---- 4. the table entry for a place of the ship that runs: the mount / own post nearest to it, within `within` metres
template <class T> int nearestTo(const T* list, int n, float x, float y, float z, float within) {
    int best = -1; float d2 = within * within;
    for (int i = 0; i < n; ++i) {
        const float dx = list[i].x - x, dy = list[i].y - y, dz = list[i].z - z, d = dx * dx + dy * dy + dz * dz;
        if (d <= d2) d2 = d, best = i;
    }
    return best;
}
}  // namespace crew_places
