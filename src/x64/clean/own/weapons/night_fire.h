// night_fire.h - ours ([realism] night_fire=1): from how far does a computer ship open fire on a ship at night? (25.12.2026, Ultra I2)
// Without it the guns of a computer ship fired at any target that anybody of its side saw, to the whole range of the guns: in Cape Esperance (USN08) the first shells
// fell at 22 to 27 km of history, in most real night actions at 5 km or less. The rule, the same for both sides:
//   by sight   its own lookouts must see the target, and a gun is laid only on what stands out clearly: at most Sight x the distance from which this ship sees
//              this target now (ships/detection.h sightMetres: night, weather, lookouts, the size of the target; star shells, searchlights, the flash of the
//              target's guns and a fire on board make that distance longer), and never farther than Most: a star shell shows a shadow, not a sea by day
//   by radar   its own radar holds the target and its class has fire control radar on the day of the battle (ships/radar_date.h): at most the metres of the table
//   named      a target that the player or the script named is attacked as before: the ship goes there and opens fire as soon as one of the two holds. If it does not get
//              nearer (it may not move, or the target is as fast), it fires from where it is, as far as its guns reach (approach.h): no scripted fight falls silent
// Not touched: the guns that the player aims, planes and land targets, torpedoes, light AA guns, the day and the twilight, ships of later days with radar.
// The numbers: ShipGlobals.RealismNightFire, tools/sub/fx/zz_realism_z_night_fire.lua. No table or the key absent or 0 = the game. The table is in the list of
// script/feature_tables.h, the question in script/feature_hooks.h: a flight that misses one of them says so.
// This file reads no game memory. Offline: tests/night_fire/run.py --plant.
#pragma once
#include "realism.h"
#include "night_look.h"
#include "own/ships/detection.h"
#include "own/ships/radar_date.h"
#include <algorithm>
#include <iterator>
#include <string_view>

namespace night_fire {
inline constexpr float kAnyMetres = 1.0e9f;
inline constexpr int kUndated = 99999999;                                   // a mission without a day: the newest sets
// ---- the table
struct Row { int navy = -1, type = realism::kOtherType, from = 0; float metres = 0.0f; };   // navy: radar_date::Family; type kOtherType = every type
inline constexpr const char* kNavies[] = {"UsShip", "UsDestroyer", "UsPtBoat", "UsSubmarine", "UsPatrolPlane", "RoyalNavy", "German", "Italian", "Japanese"};
static_assert(std::size(kNavies) == radar_date::kLater, "one name for each family of radar_date.h, in its order");
inline constexpr int kMostRows = 32, kCentury = 19000000;
struct Table { float sight = 0.0f, most = 0.0f; int rows = 0; Row row[kMostRows]; std::atomic<bool> loaded{false}; };   // written once, before loaded is set
inline Table& table() { static Table one; return one; }
template <class Names> int numberOf(const Names& names, const char* name) {   // -1 = no such name
    for (std::size_t i = 0; name && i < std::size(names); ++i) if (std::string_view(names[i]) == name) return static_cast<int>(i);
    return -1;
}
// one row as the data has it, `from` = YYMMDD (a number of the script is a float, which holds no day of eight digits exactly); false = a word or number that makes no sense (the reader says so in the log)
inline bool add(Table& t, const char* navy, const char* type, float from, float metres) {
    Row row{numberOf(kNavies, navy), type && *type ? numberOf(realism::kTypeKeys, type) : static_cast<int>(realism::kOtherType), kCentury + static_cast<int>(from), metres};
    if (row.navy < 0 || row.type < 0 || row.from < 19380101 || row.from > 19991231 || !(from == static_cast<float>(static_cast<int>(from))) || !(metres > 0.0f && metres < 20000.0f) || t.rows >= kMostRows) return false;
    t.row[t.rows++] = row;
    return true;
}
inline bool isShare(float sight) { return sight >= 0.2f && sight <= 1.0f; }
inline bool isLimit(float most) { return most >= 1000.0f && most < 20000.0f; }
inline bool isOn() { return realism::settings().nightFire && table().loaded.load(std::memory_order_acquire); }

// ---- the rule
// metres at which this class may open fire by its fire control radar on this day (0 = no date): 0 = never, kAnyMetres = no limit of ours
inline float radarMetres(const Table& t, int classId, int type, int date) {
    if (!radar_date::firesByRadarOn(classId, date)) return 0.0f;
    const radar_date::Family navy = radar_date::rowOf(classId)->family;
    if (navy == radar_date::kLater) return kAnyMetres;
    float most = 0.0f;                                                      // the farthest of the rows that hold: a newer row of all types does not cut a battleship's
    for (const Row* r = t.row; r != t.row + t.rows; ++r)
        if (r->navy == navy && (r->type == realism::kOtherType || r->type == type) && r->from <= (date ? date : kUndated)) most = std::max(most, r->metres);
    return most;
}
// inTheDark: without what comes and goes (flash, fire, star shells, searchlights) and with the radar whether it holds the target now or not: where a captain wants to be
inline Opening openingOf(const void* ship, int classId, int type, const void* target, bool inTheDark) {
    const Table& t = table();
    Opening o;
    const float sees = detection::sightMetres(ship, target, inTheDark);
    o.sight = sees < 0.0f ? kAnyMetres : std::min(sees * t.sight, t.most);                    // the row cannot say: no limit, nobody falls silent for that
    o.radar = radarMetres(t, classId, type, radar_date::dayNow());
    if (o.radar > 0.0f && !inTheDark && detection::holds(ship, target, 1u << realism::kRadar) == 0) o.radar = 0.0f;
    return o;
}
// the distance the captain of a gun fight wants, at night: inside the distance where his guns may fire
inline float held(float wanted, const Opening& inTheDark) { return std::min(wanted, inTheDark.most()); }
}  // namespace night_fire
