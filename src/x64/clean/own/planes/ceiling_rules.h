// ceiling_rules.h - how high each class of plane flies: the rules, from plain values (design: ops/altitude/DESIGN.md section 1, 25.12).
// All heights are machine metres; the altitude gauge shows twice as much (own/menu/shown_altitude.h).
// The numbers: planes/ceilings.tsv -> ceilings_table.h (tools/altitude/ceilings_table.py --write). The game side: ceilings.h (ceilingOf) and
// ceilings.cpp (the pilots' orders). Offline: tests/ceilings/run.py --plant.
#pragma once
#include <algorithm>
#include <cmath>

namespace ceilings {
struct Row { int number; float ceiling, cruise, attack; };                  // number = the class; cruise / attack 0 = as the game's planeglobals.lua
#include "ceilings_table.h"

constexpr float kJet = 5000.0f;                                             // a class that is not in the table and has jet engines (missiles are such planes)
constexpr float kUnder = 100.0f;                                            // the pilots stay this far under the ceiling (the game's 1400 under 1500)
constexpr float kOverTarget = 150.0f;                                       // a fighter may climb this far above the plane it fights

inline const Row* rowOf(int number) {
    const Row* const end = kRows + sizeof kRows / sizeof kRows[0];
    const Row* const row = std::lower_bound(kRows, end, number, [](const Row& r, int n) { return r.number < n; });
    return row != end && row->number == number ? row : nullptr;
}
// general = Dynamics.Ceiling of planeglobals.lua: what a class gets that nobody knows
inline float ceilingFor(int number, bool jetEngines, float general) {
    const Row* const row = rowOf(number);
    return row ? row->ceiling : jetEngines ? kJet : general;
}
// the altimeter's needle: full at this height (the game's 1600 for its ceiling of 1500)
inline float dialTop(float ceiling) { return ceiling + kUnder; }

// ---- what the pilot of one plane reads in the game's settings while he thinks
enum class Task { kOther, kDogfight, kLowAttack };                          // kLowAttack: strafing, rockets - the height of the run stays the game's
struct Orders {                                                             // the fields of PlaneGlobals that differ by class
    float ceiling;
    float smallTravel, largeTravel, retreat;                                // MoveTo small / large, General.CruisingAlt
    float bombCruise, bombDrop, bombDistance;                               // LevelBomb.CruisingAlt / DropAlt / AttackDist
};
// a bomb from higher up flies farther and the plane needs longer to settle: the run starts farther out, as the fall time grows
inline float attackDistance(float general, float generalDrop, float drop) {
    return generalDrop > 0.0f && drop > generalDrop ? general * std::sqrt(drop / generalDrop) : general;
}
inline Orders ordersFor(int number, bool jetEngines, const Orders& general, Task task) {
    Orders o = general;
    o.ceiling = ceilingFor(number, jetEngines, general.ceiling);
    if (task == Task::kLowAttack) o.ceiling = std::min(o.ceiling, general.ceiling);
    const Row* const row = rowOf(number);
    if (!row) return o;
    if (row->cruise > 0.0f) o.smallTravel = o.largeTravel = o.retreat = o.bombCruise = row->cruise;
    if (row->attack > 0.0f) {
        o.bombDrop = row->attack;
        o.bombDistance = attackDistance(general.bombDistance, general.bombDrop, row->attack);
    }
    return o;
}
// a dogfight: how high the pilot may climb. travel = the squadron's height, target = the height of the plane he fights.
// Up to the target, never down with it; under the ceiling. A script's fixed height (fixed) is an order and stays.
inline float fightHeight(float travel, float target, float ceiling, bool fixed) {
    if (fixed) return travel;
    return std::max(travel, std::min(target + kOverTarget, ceiling - kUnder));
}
// the ceiling he reads then: his height and kUnder more, as the game's 1500 over 1400 (its manoeuvres climb toward it)
inline float fightCeiling(float height, float ceiling, float general) { return std::min(ceiling, std::max(general, height + kUnder)); }

// ---- outside the pilots' turn
// the player picks a place on the map: the game sends the squadron there 300 m under the ceiling. The class's cruise height is wanted
inline float orderCeiling(int number, float general) {
    const Row* const row = rowOf(number);
    return row && row->cruise > 0.0f ? std::max(std::min(general, row->ceiling), row->cruise + 300.0f) : general;
}
// a squadron that comes into the world in the air starts 100 .. 300 m above the ceiling of the settings: above its cruise height, not lower than before
inline float launchHeight(int number, float general) {
    const Row* const row = rowOf(number);
    return row ? std::max(general, row->cruise) : general;
}
}  // namespace ceilings
