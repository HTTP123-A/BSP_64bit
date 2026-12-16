// sight.cpp - what one side knows of a unit of the other: nothing, seen, recognised, and how old the report is.
#include "sight_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships {
namespace {
float reportAge(const SeenUnit* unit) { constexpr float kStep = 0.05f; return static_cast<float>(stepNumber() - unit->reportStep) * kStep; }
s32 knownLevel(const SeenUnit* unit) {                                       // by the enemy. What it once knew counts for a while
    constexpr float kMemory = 30.0f;                                         // seconds
    const s32 now = unit->sightings[unit->side == 0].now();
    return now < unit->bestLevel && unit->bestTime + kMemory > gameTime() ? unit->bestLevel : now;
}
s32 relationAsSeen(s32 side, const SeenUnit* unit) { return unit->sightings[side].now() < kRecognised ? kUnknown : relationOf(side, unit->side); }
const char* nameAsSeen(s32 side, Unit* unit) {
    constexpr u32 kUnknownText = ::game::exe::vtable::UnknownText, kName = 0x14;                     // "globals.unknown"
    if (reinterpret_cast<const SeenUnit*>(unit)->sightings[side].now() < kRecognised) return &global<const char>(kUnknownText);
    return vcall<const char*, kName>(unit);
}
void stopForcing(Sighting* sighting) {
    const s32 before = sighting->now();
    sighting->isForced = 0;
    if (before != sighting->level) vcall<void, 0>(sighting->listener.get(), sighting->unit.get(), before, sighting->level);
}

// ---- the reports of one side: three lists
s32 indexIn(const ReportList& list, u32 unit) {
    s32 i = 0;
    for (const ReportNode* node = list.first.get(); node && i < list.count; node = node->next.get(), ++i)
        if (node->report->unit.address == unit) return i;
    return -1;
}
s32 indexInOwn(const SightTable* reports, u32 unit) { return indexIn(reports->own, unit); }
s32 indexInEnemy(const SightTable* reports, u32 unit) { return indexIn(reports->enemy, unit); }
s32 indexInNeutral(const SightTable* reports, u32 unit) { return indexIn(reports->neutral, unit); }

constexpr u32 kTables = ::game::exe::var::ship::tables;                                            // what each of three sides sees, one object per side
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
extern "C" const x32::Fn k3a_008034E0 = GAME_MEMBER(deleteTables); extern "C" void k3_008034E0(x32::Cpu& c) { k3a_008034E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00779D00 = GAME_MEMBER(knownLevel); extern "C" void k3_00779D00(x32::Cpu& c) { k3a_00779D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00793610 = GAME_MEMBER(indexInOwn); extern "C" void k3_00793610(x32::Cpu& c) { k3a_00793610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00793670 = GAME_MEMBER(indexInEnemy); extern "C" void k3_00793670(x32::Cpu& c) { k3a_00793670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007936D0 = GAME_MEMBER(indexInNeutral); extern "C" void k3_007936D0(x32::Cpu& c) { k3a_007936D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00803BA0 = GAME_MEMBER(tableIsOld); extern "C" void k3_00803BA0(x32::Cpu& c) { k3a_00803BA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00803CE0 = GAME_REGISTERS(relationAsSeen); extern "C" void k3_00803CE0(x32::Cpu& c) { k3a_00803CE0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
