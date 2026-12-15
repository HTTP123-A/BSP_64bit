// sight.cpp - what one side knows of a unit of the other: nothing, seen, recognised, and how old the report is.
#include "site_types.h"

namespace ships {
namespace {
constexpr int kSides = 2;
enum Knowledge : s32 { kRecognised = 2 };                                    // and above ?
struct Sighting {                                                            // of one unit by one side
    u32 unknown00;
    s32 level, forcedLevel;
    u32 unknown0C;
    u8 isForced, unknown11[27];                                              // a script says what the side knows
    Ref<Ref<void>> listener;                                                 // the object itself, its table is the first word
    Ref<Unit> unit;
    s32 now() const { return isForced ? forcedLevel : level; }
};
static_assert(sizeof(Sighting) == 0x34);
using Sightings = Sighting[kSides];
struct SeenUnit {
    union {
        FIELD(0x054, s32, side);
        FIELD(0x1E8, Sightings, sightings);
        FIELD(0x294, s32, reportStep);
        FIELD(0x2FC, s32, bestLevel);                                         // seen at bestTime
        FIELD(0x300, float, bestTime);
    };
};
float reportAge(const SeenUnit* unit) { constexpr float kStep = 0.05f; return static_cast<float>(stepNumber() - unit->reportStep) * kStep; }
s32 knownLevel(const SeenUnit* unit) {                                       // by the enemy. What it once knew counts for a while
    constexpr float kMemory = 30.0f;                                         // seconds
    const s32 now = unit->sightings[unit->side == 0].now();
    return now < unit->bestLevel && unit->bestTime + kMemory > gameTime() ? unit->bestLevel : now;
}
s32 relationAsSeen(s32 side, const SeenUnit* unit) { return unit->sightings[side].now() < kRecognised ? kUnknown : relationOf(side, unit->side); }
const char* nameAsSeen(s32 side, Unit* unit) {
    constexpr u32 kUnknownText = 0xCE4180, kName = 0x14;                     // "globals.unknown"
    if (reinterpret_cast<const SeenUnit*>(unit)->sightings[side].now() < kRecognised) return &global<const char>(kUnknownText);
    return vcall<const char*, kName>(unit);
}
void stopForcing(Sighting* sighting) {
    const s32 before = sighting->now();
    sighting->isForced = 0;
    if (before != sighting->level) vcall<void, 0>(sighting->listener.get(), sighting->unit.get(), before, sighting->level);
}

// ---- the reports of one side: three lists
struct ReportNode { u32 unknown00; Ref<ReportNode> next; Ref<u32> report; };
struct ReportList { s32 count; Ref<ReportNode> first; u32 unknown08; };
struct Reports { union { FIELD(0xDD8, ReportList, own); FIELD(0xDE4, ReportList, enemy); FIELD(0xDF0, ReportList, neutral); }; };
s32 indexIn(const ReportList& list, u32 unit) {
    s32 i = 0;
    for (const ReportNode* node = list.first.get(); node && i < list.count; node = node->next.get(), ++i)
        if (node->report.get()[1] == unit) return i;
    return -1;
}
s32 indexInOwn(const Reports* reports, u32 unit) { return indexIn(reports->own, unit); }
s32 indexInEnemy(const Reports* reports, u32 unit) { return indexIn(reports->enemy, unit); }
s32 indexInNeutral(const Reports* reports, u32 unit) { return indexIn(reports->neutral, unit); }

constexpr u32 kTables = 0xF874BC;                                            // what each of three sides sees, one object per side
void deleteTables() {
    for (int i = 0; i < 3; ++i)
        if (void* const table = global<Ref<void>>(kTables + 4 * i).get()) vcall<void, 0>(table, 1);
}
void tableIsOld(s32 side) {
    if (u8* const table = global<Ref<u8>>(kTables + 4 * side).get()) table[0x25] = 1;
    Game* const game = theGame();
    const s32 local = game->localPlayer;
    if (local >= 0 && local < kPlayers && game->players[local]->side == side) reinterpret_cast<u8*>(game)[0x193C] = 0;         // ? the map is drawn anew
}

x32::Rep rows[] = {
    {0x779AD0, "ship_sight", "reportAge", GAME_MEMBER(reportAge)},
    {0x779D00, "ship_sight", "knownLevel", GAME_MEMBER(knownLevel)},
    {0x803CE0, "ship_sight", "relationAsSeen", GAME_REGISTERS(relationAsSeen)},
    {0x803DC0, "ship_sight", "nameAsSeen", GAME_REGISTERS(nameAsSeen)},
    {0x803B50, "ship_sight", "stopForcing", GAME_MEMBER(stopForcing)},
    {0x793610, "ship_sight", "indexInOwn", GAME_MEMBER(indexInOwn)},
    {0x793670, "ship_sight", "indexInEnemy", GAME_MEMBER(indexInEnemy)},
    {0x7936D0, "ship_sight", "indexInNeutral", GAME_MEMBER(indexInNeutral)},
    {0x8034E0, "ship_sight", "deleteTables", GAME_MEMBER(deleteTables)},
    {0x803BA0, "ship_sight", "tableIsOld", GAME_MEMBER(tableIsOld)},
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
