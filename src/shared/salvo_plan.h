// salvo_plan.h - how many anti-ship missiles a target is worth and how a missile ship shares them out (owner 17/12 on B10.50:
// "a Burke dumps 4-6 missiles at one target"). One table, no game headers: the salvo fire control of the missile ships
// (modules/lua/include/lua_sys_auto.h SmartPickTargets, Ultra.SmartPickTargets) and the launcher gate of gun fire
// (own/weapons/gun_fire.h, missiles/missile_flight.cpp guidedBy) read it; tests/weapon_groups checks it offline.
//   wanted:    missiles per target by its kind (recon category) and health: DD 1; cruiser 2-3 at full health, 1-2 below half;
//              battleship 4-6; carrier like a battleship; small ships 1; forts 2.
//   leftToGuns: landing craft and torpedo boats (their class's Type) get none while a gun of the ship reaches them (owner 25.12); the player's ordered shot
//              and the ship he steers never ask.
//   committed: missiles of the same side already flying at it plus those planned in the salvos of the same side (shared plan).
//   fill:      best target first, it gets what it still needs before the next one gets any (look, pick, fire enough, move on).
//   in the air: a plane is worth 1 SAM, an incoming missile 2 (kAircraftNeed, kIncomingNeed); a plane with that many of the side's on the way is passed over
//              and the next one is taken (owner 25.12). Before only the per-ship cap held SAMs back: every ship sent its two at the same plane.
//   per ship:  at most kAntiShipPerShip anti-ship missiles and kSamPerShip SAMs guided at once.
// The hit-prediction rule stays: a target is only planned inside kAntiShipMargin x the missile's range (missile_reach.h: the same 0.85).
#pragma once
#include <cstring>

namespace msl::salvo {

struct Need { const char* category; const char* code; int band[4]; bool leftToGuns = false; };  // code: log name; missiles wanted at health >= 75 %, >= 50 %, >= 25 %, below
constexpr Need kNeed[] = {
    {"destroyer", "dd", {1, 1, 1, 1}},
    {"cruiser", "ca", {3, 2, 2, 1}},
    {"battleship", "bb", {6, 5, 4, 4}},
    {"mothership", "cv", {6, 5, 4, 4}},                                         // carriers: like a battleship
    {"cargo", "ap", {1, 1, 1, 1}},
    {"landingship", "lst", {1, 1, 1, 1}, true},
    {"torpedoboat", "pt", {1, 1, 1, 1}, true},
    {"landfort", "fort", {2, 2, 2, 1}},
};
constexpr int kUnknownNeed = 1;                                           // a category not in the table
constexpr int kAntiShipPerShip = 4;                                       // guided at once by one ship (owner: 4-6)
constexpr int kSamPerShip = 2;
constexpr double kAntiShipMargin = 0.85;                                  // planned only inside this share of the range
constexpr int kSamVehicles[] = {973, 997, 998};                           // Standard, 5V55R, the third ship SAM (parts/weapon_groups.h kSamMissiles)

// SAMs per flying target. 1 for a plane = the scripts' own rule (luaStandardAutoFire: one automatic SAM per group at a time) for a single plane; an
// incoming missile is small, fast and must not get through. A SAM that ended without a hit no longer counts, so the target gets the next one.
constexpr int kAircraftNeed = 1, kIncomingNeed = 2;
inline int wantedInAir(bool isMissile) { return isMissile ? kIncomingNeed : kAircraftNeed; }
// one missile in flight, as the shot list knows it (own/weapons/missiles/missile_flight.cpp committedOn), and whether it counts for this target
struct Flying {
    bool sam = false, born = false;                                       // born: its launch tick has chosen the target
    int target = 0, plane = 0, side = -1;                                 // plane: of a SAM, the one plane it flies at (target may be its squadron)
    double age = 0, life = 0;                                             // s since the launch, s it has fuel for (missile_reach.h; 0 = not known)
};
inline bool countsOn(const Flying& f, int target, int side, bool sam) {
    if (target == 0 || f.sam != sam || f.side != side) return false;
    if (!sam) return f.born && f.target == target;
    return f.plane == target && (f.life <= 0 || f.age <= f.life);          // out of fuel it only falls: no longer on its way
}
inline bool isSmall(const char* category) {
    for (const Need& n : kNeed)
        if (category && std::strcmp(n.category, category) == 0) return n.leftToGuns;
    return false;
}
// gunReaches: a gun of the ship that asks reaches the target (own/weapons/gun.h gunReaches)
inline int wanted(const char* category, double health, bool gunReaches = false) {
    if (gunReaches && isSmall(category)) return 0;
    const int band = health >= 0.75 ? 0 : health >= 0.5 ? 1 : health >= 0.25 ? 2 : 3;
    if (category)
        for (const Need& n : kNeed)
            if (std::strcmp(n.category, category) == 0) return n.band[band];
    return kUnknownNeed;
}
inline const char* code(const char* category) {                       // dd, ca, bb ... for the log ("?" when unknown)
    if (category)
        for (const Need& n : kNeed)
            if (std::strcmp(n.category, category) == 0) return n.code;
    return "?";
}
inline bool isSam(int vehicle) {
    for (int v : kSamVehicles)
        if (v == vehicle) return true;
    return false;
}
inline int perShip(bool sam) { return sam ? kSamPerShip : kAntiShipPerShip; }
// how many more a ship may guide now (never below 0)
inline int room(bool sam, int guided) { const int r = perShip(sam) - guided; return r > 0 ? r : 0; }

// may a ship's crew / AI launch an anti-ship missile now? (own/weapons/gun_fire.h shipHolds; the player's own trigger never asks)
//   guided: what the ship guides now; room: sum over the targets in reach of max(0, W - C); unborn: the side's missiles already launched
//   whose target is not chosen yet (still in the cell). A crew never launches just to have the missile redirected: no room = it holds.
inline bool mayLaunch(bool sam, int guided, int room, int unborn) {
    if (guided >= perShip(sam)) return false;
    return sam || room - unborn > 0;                                      // SAMs: only the per-ship cap
}

// The room of a ship is worked out only every 0.25 s; what the side is allowed to launch in between is taken off at once, so two launchers (or two
// ships) never fire for the same last place. need: room - unborn when it was worked out, grantedAt: the side's count of allowed launches then.
struct Share { int need = 0; unsigned grantedAt = 0; };
inline bool take(const Share& s, unsigned& granted) {
    if (s.need - static_cast<int>(granted - s.grantedAt) <= 0) return false;
    ++granted;
    return true;
}

// targets in score order (best first). take[i] = missiles planned at target i now; returns their sum (at most n).
struct Target { int wanted = 0, committed = 0; };
inline int fill(const Target* t, int count, int n, int* take) {
    int total = 0;
    for (int i = 0; i < count; ++i) {
        int k = t[i].wanted - t[i].committed;
        if (k < 0) k = 0;
        if (k > n - total) k = n - total;
        take[i] = k;
        total += k;
    }
    return total;
}

}  // namespace msl::salvo
