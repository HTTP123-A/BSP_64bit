// sight_types.h - what the sides know of each other: sightings (one per unit and side) and the tables of reports (one per side).
#pragma once
#include "../shared/limits.h"
#include "site_types.h"

namespace ships {
constexpr int kSides = game::limits::kSides;
enum Knowledge : s32 { kNothing = 0, kSeen = 1, kRecognised = 2 };
struct Sighting {                                                            // of one unit by one side
    u32 unknown00;
    s32 level, forcedLevel;
    float certainty;                                                         // 0 .. 1, the level comes from it
    u8 isForced, unknown11[3];                                               // a script says what the side knows
    Watcher spotter;                                                         // who sees it
    Ref<Ref<void>> listener;                                                 // the object itself, its table is the first word
    Ref<Unit> unit;
    s32 now() const { return isForced ? forcedLevel : level; }
};
static_assert(sizeof(Sighting) == 0x34);
using Sightings = Sighting[kSides];
struct SeenUnit {
    union {
        FIELD(0x054, s32, side);
        FIELD(0x1E4, u32, sensedPart);                                       // the base class that sensors see
        FIELD(0x1E8, Sightings, sightings);
        FIELD(0x294, s32, reportStep);
        FIELD(0x2FC, s32, bestLevel);                                         // seen at bestTime
        FIELD(0x300, float, bestTime);
    };
};

// ---- the reports of one side
struct SightTable;
struct Report; struct ReportNode { Ref<ReportNode> previous, next; Ref<Report> report; };
struct ReportList { s32 count; Ref<ReportNode> first, last; };
struct Observation { u32 unknown00[3]; s32 level; };                         // by one observer
struct ObservationNode { Ref<ObservationNode> previous, next; Ref<Observation> observation; };
struct Report {                                                              // one unit that somebody of the side sees
    u32 vtable;
    Ref<SeenUnit> unit;
    s32 category, level;
    s32 observationCount;
    Ref<ObservationNode> observations, observationsEnd;
};
static_assert(sizeof(Report) == 0x1C);
constexpr int kCategories = game::limits::kSightCategories;                                              // of units: what a sensor can tell apart
using ReportLists = ReportList[kCategories];
struct SightTable {
    union {
        u32 vtable;
        FIELD(0x004, ReportList, unknown04);
        FIELD(0x010, u8, unknown10);
        FIELD(0x014, u32, observerTable);
        FIELD(0x018, ReportList, unknown18);
        FIELD(0x024, u8, isChanged);
        FIELD(0x025, u8, isOld);
        FIELD(0x028, s32, side);
        FIELD(0x02C, float, time);
        FIELD(0x034, ReportLists, friends);
        FIELD(0x4C0, ReportLists, enemies);
        FIELD(0x94C, ReportLists, neutrals);
        FIELD(0xDD8, ReportList, own);                                       // all categories together
        FIELD(0xDE4, ReportList, enemy);
        FIELD(0xDF0, ReportList, neutral);
        FIELD(0xDFC, ReportList, unknownDFC);
        FIELD(0xE08, ReportList, all);                                       // ?
        FIELD(0xE14, ReportLists, old);                                      // of the last look: those that are not seen again leave
    };
};
}  // namespace ships
