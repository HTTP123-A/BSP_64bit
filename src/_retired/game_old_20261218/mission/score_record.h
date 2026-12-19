// score_record.h - what one player did in one mission, and the sum of all missions with the same name in the profile.
#pragma once
#include "archive.h"

namespace mission {
enum { kPlayerCount = 8, kPartyCount = 4, kDifficultyCount = 3 };

// ---- points and medals by name
struct NamedNumber { String name; s32 value; };
struct NamedOrder {
    static const String& name(const NamedNumber& item) { return item.name; }
    static const String& name(const String& name) { return name; }
    template <class A, class B> bool operator()(const A& a, const B& b) const { return game::compareNames(name(a), name(b)) < 0; }
};
using NamedNumbers = Tree<NamedNumber>;
s32& valueOf(NamedNumbers& map, const String& name);                      // a new one is 0
s32& valueOf(NamedNumbers& map, const char* name);
bool has(const NamedNumbers& map, const String& name);
s32 valueOrZero(const NamedNumbers& map, const String& name);
void addAll(NamedNumbers& to, const NamedNumbers& from);

// ---- objectives by name, with their text and how often they were done
struct ObjectiveResult { String name, text; s32 count; };
struct ObjectiveResultOrder {
    static const String& name(const ObjectiveResult& item) { return item.name; }
    static const String& name(const String& name) { return name; }
    template <class A, class B> bool operator()(const A& a, const B& b) const { return game::compareNames(name(a), name(b)) < 0; }
};
using ObjectiveResults = Tree<ObjectiveResult>;
ObjectiveResult& resultOf(ObjectiveResults& map, const String& name);
void addAll(ObjectiveResults& to, const ObjectiveResults& from);

// ---- counts by category of a unit and by party
using Counts = Tree<Keyed<s32>>;
using Counts2 = Tree<Keyed<Counts>>;
using Counts3 = Tree<Keyed<Counts2>>;
void addAll(Counts& to, const Counts& from);
void addAll(Counts2& to, const Counts2& from);
void addAll(Counts3& to, const Counts3& from);

struct UnitTime { u16 unit; u16 unused; float time; };
// one attacker against one victim
struct HitStory {
    u32 units;                                                            // both numbers, the victim's in the upper half
    float lastHit, seconds, damage, health;                               // seconds: from the first hit to the last one
    s32 attackerCategory, victimCategory, deadlyWeapon, player, killer, torpedoHits;
    u8 unknown2C[2], isKillCredited;                                      // ?
    u8 isNoEnemy;                                                         // own units and friends bring no achievements
    static u32 key(u32 victim, u32 attacker) { return victim << 16 | attacker; }
    u32 victim() const { return units >> 16; }
    u32 attacker() const { return units & 0xFFFF; }
};
static_assert(sizeof(HitStory) == 0x30);

struct ScoreRecord {
    s32 completed;                                                        // in the profile: how often
    s32 ranking;
    s32 difficulty;
    float playTime, completionTime, mapUsage;
    NamedNumbers missionScores, actionScores, shipScores, planeScores, commandScores;
    NamedNumbers missionMedals, actionMedals;
    NamedNumbers awards, badgeCounts, achievementCounts, unknown90;
    Counts3 playerDamages, partyDamages;                                  // [category hit][party][own category]
    Counts3 playerKills, partyKills;                                      // [party][category][category]
    Counts2 unitsLeft;                                                    // [party][category]
    Counts suicides, unitsE4, spawnedUnits, unitsFC, spawnedUnits2;       // by category
    Tree<Keyed<float>> unitUsage;                                         // seconds by category
    NamedNumbers weaponHits;
    Vector<u16> units12C, units13C;
    Vector<UnitTime> units14C;                                            // ? since when, for an award
    Tree<UnitTime> dropIntervals;
    s32 repairs, formations, shipDuels, islandCaptures;
    s32 counter178, counter17C, counter180, counter184, handsOffWins, mapFreeWins, counter190, winnerMode;
    Tree<Keyed<s32, u16>> units198, units1A4, units1B0;
    Tree<HitStory> hitStories;
    s32 missionTotal, actionTotal, shipTotal, planeTotal, commandTotal, badgeTotal, total;
    s32 alliedParty, japaneseParty;
    NamedNumbers alliedLosses, japaneseLosses;
    ObjectiveResults objectives[6];                                       // allied primary, secondary, hidden; the same of Japan
    u8 hasCheckpointData, isMultiplayer;                                  // ? the second chooses the factor of the points
    u8 unknown24E[2];
    s32 usedSlot;                                                         // the player
    String conditionText, victoryText, text264;
    s32 bestCompleted[kDifficultyCount], bestTotal[kDifficultyCount];

    ScoreRecord* construct();
    void destruct();
    ScoreRecord* copyFrom(const ScoreRecord& from);                       // this = raw memory
    void clear();
    void add(const ScoreRecord& mission);                                 // this = the sum in the profile
    void write(const Archive& archive);
    void read(const Archive& archive);
    void countTotals();
    void countBadges();
    void countAchievements();
    bool isCompleted() const { return completed != 0; }
private:
    template <class ACTION> void forEachMap(ACTION action);
};
AT(ScoreRecord, missionScores, 0x18); AT(ScoreRecord, playerDamages, 0x9C); AT(ScoreRecord, suicides, 0xD8); AT(ScoreRecord, unitUsage, 0x114); AT(ScoreRecord, units12C, 0x12C);
AT(ScoreRecord, dropIntervals, 0x15C); AT(ScoreRecord, winnerMode, 0x194); AT(ScoreRecord, hitStories, 0x1BC); AT(ScoreRecord, total, 0x1E0); AT(ScoreRecord, objectives, 0x204);
AT(ScoreRecord, hasCheckpointData, 0x24C); AT(ScoreRecord, bestTotal, 0x278);
static_assert(sizeof(ScoreRecord) == 0x284);
}  // namespace mission

namespace game {
template <> struct Element<mission::NamedNumber> {
    static void copy(mission::NamedNumber& to, const mission::NamedNumber& from) { Element<String>::copy(to.name, from.name); to.value = from.value; }
    static void end(mission::NamedNumber& item) { item.name.destroy(); }
};
template <> struct Element<mission::ObjectiveResult> {
    static void copy(mission::ObjectiveResult& to, const mission::ObjectiveResult& from) {
        Element<String>::copy(to.name, from.name);
        Element<String>::copy(to.text, from.text);
        to.count = from.count;
    }
    static void end(mission::ObjectiveResult& item) { item.name.destroy(); item.text.destroy(); }
};
}  // namespace game
