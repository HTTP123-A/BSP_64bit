// score_record.cpp - life of a score record: empty, copy, sum of two.
#include "score_record.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace mission {
// ---- maps by name
// map[name] of the game: lower_bound, then a pair with its own copy of the name goes in with that hint and is ended (Tree::findOrInsert)
s32& valueOf(NamedNumbers& map, const String& name) {
    return map.findOrInsert(name, NamedOrder(), [&name] { NamedNumber item{{}, 0}; item.name.construct(name.view()); return item; })->value.value;
}
s32& valueOf(NamedNumbers& map, const char* name) { return valueOf(map, OwnedString(name)); }
bool has(const NamedNumbers& map, const String& name) { return map.find(name, NamedOrder()) != map.endNode(); }
s32 valueOrZero(const NamedNumbers& map, const String& name) {
    const auto* node = map.find(name, NamedOrder());
    return node != map.endNode() ? node->value.value : 0;
}
ObjectiveResult& resultOf(ObjectiveResults& map, const String& name) {
    return map.findOrInsert(name, ObjectiveResultOrder(), [&name] {
        ObjectiveResult item{{}, {}, 0};
        item.name.construct(name.view());
        item.text.construct();
        return item;
    })->value;
}

void addAll(NamedNumbers& to, const NamedNumbers& from) { for (const NamedNumber& item : from) valueOf(to, item.name) += item.value; }
void addAll(ObjectiveResults& to, const ObjectiveResults& from) { for (const ObjectiveResult& item : from) resultOf(to, item.name).count += item.count; }
void addAll(Counts& to, const Counts& from) { for (const auto& item : from) valueOf(to, item.key) += item.value; }
// a map without any number in it is not made in the sum either
static bool isEmpty(const Counts& map) { return map.first() == map.endNode(); }
static bool isEmpty(const Counts2& map) {
    for (const auto& item : map) if (!isEmpty(item.value)) return false;
    return true;
}
void addAll(Counts2& to, const Counts2& from) { for (const auto& item : from) if (!isEmpty(item.value)) addAll(valueOf(to, item.key), item.value); }
void addAll(Counts3& to, const Counts3& from) { for (const auto& item : from) if (!isEmpty(item.value)) addAll(valueOf(to, item.key), item.value); }

// ---- the record
template <class ACTION> void ScoreRecord::forEachMap(ACTION action) {
    for (NamedNumbers* map : {&missionScores, &actionScores, &shipScores, &planeScores, &commandScores, &missionMedals, &actionMedals, &awards, &badgeCounts, &achievementCounts, &unknown90}) action(*map);
    for (Counts3* map : {&playerDamages, &partyDamages, &playerKills, &partyKills}) action(*map);
    action(unitsLeft);
    for (Counts* map : {&suicides, &unitsE4, &spawnedUnits, &unitsFC, &spawnedUnits2}) action(*map);
    action(unitUsage);
    action(weaponHits);
    action(dropIntervals);
    for (auto* map : {&units198, &units1A4, &units1B0}) action(*map);
    action(hitStories);
    action(alliedLosses);
    action(japaneseLosses);
    for (ObjectiveResults& map : objectives) action(map);
}
template <class T> static void begin(Tree<T>& map) { map.construct(); }
template <class T> static void end(Tree<T>& map) { map.destroy(); }

static void clearNumbers(ScoreRecord& record) {
    record.completed = record.ranking = record.difficulty = 0;
    record.playTime = record.completionTime = record.mapUsage = 0;
    for (s32* number = &record.repairs; number <= &record.winnerMode; ++number) *number = 0;
    for (s32* number = &record.missionTotal; number <= &record.japaneseParty; ++number) *number = 0;
    record.usedSlot = 0;
    record.hasCheckpointData = 0;
}
ScoreRecord* ScoreRecord::construct() {
    forEachMap([](auto& map) { begin(map); });
    units12C.construct();
    units13C.construct();
    units14C.construct();
    for (String* text : {&conditionText, &victoryText, &text264}) text->construct();
    clearNumbers(*this);
    for (s32 i = 0; i < kDifficultyCount; ++i) bestCompleted[i] = bestTotal[i] = 0;
    return this;
}
void ScoreRecord::destruct() {
    for (String* text : {&text264, &victoryText, &conditionText}) text->destroy();
    units14C.destroy();
    units13C.destroy();
    units12C.destroy();
    forEachMap([](auto& map) { end(map); });
}
ScoreRecord* ScoreRecord::copyFrom(const ScoreRecord& from) {
    std::memcpy(static_cast<void*>(this), &from, sizeof *this);           // the numbers; what owns memory follows
    const size_t distance = reinterpret_cast<const u8*>(&from) - reinterpret_cast<u8*>(this);
    forEachMap([distance](auto& map) { copyTree(map, *reinterpret_cast<std::remove_reference_t<decltype(map)>*>(reinterpret_cast<u8*>(&map) + distance)); });
    units12C.construct();
    units12C.assign(from.units12C);
    units13C.construct();
    units13C.assign(from.units13C);
    units14C.construct();
    units14C.assign(from.units14C);
    conditionText.construct(from.conditionText.view());
    victoryText.construct(from.victoryText.view());
    text264.construct(from.text264.view());
    return this;
}
void ScoreRecord::clear() {
    clearNumbers(*this);
    forEachMap([](auto& map) { map.clear(); });
    units12C.clear();
    units13C.clear();
    for (String* text : {&text264, &victoryText, &conditionText}) text->assign("");
}
void ScoreRecord::add(const ScoreRecord& mission) {
    s32& best = bestTotal[mission.difficulty];
    if (bestCompleted[mission.difficulty] < mission.completed && best < mission.total) {
        best = mission.total;
        bestCompleted[mission.difficulty] = mission.completed;
    }
    if (mission.isCompleted()) {
        ranking = std::max(ranking, mission.ranking);
        winnerMode |= mission.winnerMode;
        mapFreeWins += mission.mapFreeWins;
    }
    completed += mission.completed;
    difficulty = mission.difficulty;
    playTime += mission.playTime;
    completionTime += mission.completionTime;
    mapUsage += mission.mapUsage;

    addAll(missionScores, mission.missionScores);
    // ? a mistake of the game: in the profile all four end in the action points. Kept, because old profiles are like that and the installed game reads ours
    for (const NamedNumbers* scores : {&mission.actionScores, &mission.planeScores, &mission.shipScores, &mission.commandScores}) addAll(actionScores, *scores);
    addAll(missionMedals, mission.missionMedals);
    addAll(actionMedals, mission.actionMedals);
    addAll(playerKills, mission.playerKills);
    addAll(partyKills, mission.partyKills);
    addAll(playerDamages, mission.playerDamages);
    addAll(partyDamages, mission.partyDamages);
    for (const auto& item : mission.unitUsage) valueOf(unitUsage, item.key) += item.value;
    addAll(suicides, mission.suicides);
    addAll(unitsLeft, mission.unitsLeft);
    addAll(alliedLosses, mission.alliedLosses);
    addAll(japaneseLosses, mission.japaneseLosses);
    for (int i = 0; i < 6; ++i) addAll(objectives[i], mission.objectives[i]);

    missionTotal += mission.missionTotal;
    actionTotal += mission.actionTotal;
    shipTotal += mission.shipTotal;
    planeTotal += mission.planeTotal;
    commandTotal += mission.commandTotal;
    badgeTotal += mission.badgeTotal;
    total += mission.total;
    alliedParty += mission.alliedParty;
    japaneseParty += mission.japaneseParty;
    counter178 += mission.counter178;
    counter17C += mission.counter17C;
    counter180 += mission.counter180;
    counter184 += mission.counter184;
    handsOffWins += mission.handsOffWins;
}

namespace {
ScoreRecord* constructWithCount(ScoreRecord* record) {                    // a record of the profile: how often the mission was played stands behind it
    record->construct();
    *reinterpret_cast<s32*>(record + 1) = 0;
    return record;
}
x32::Rep rows[] = {
    {0x91CE90, "mission_score_record", "ScoreRecord::construct", GAME_METHOD(&ScoreRecord::construct)},
    {0x91D620, "mission_score_record", "constructWithCount", GAME_MEMBER(constructWithCount)},
    {0x593570, "mission_score_record", "ScoreRecord::destruct", GAME_METHOD(&ScoreRecord::destruct)},
    {0x594290, "mission_score_record", "ScoreRecord::destruct", GAME_METHOD(&ScoreRecord::destruct)},
    {0x593CA0, "mission_score_record", "ScoreRecord::copyFrom", GAME_METHOD(&ScoreRecord::copyFrom)},
    {0x915760, "mission_score_record", "ScoreRecord::clear", GAME_METHOD(&ScoreRecord::clear)},
    {0x91A080, "mission_score_record", "ScoreRecord::add", GAME_METHOD(&ScoreRecord::add)},
    {0x9052D0, "mission_score_record", "ScoreRecord::isCompleted", GAME_METHOD(&ScoreRecord::isCompleted)},
};
extern "C" const x32::Fn k3a_00593CA0 = GAME_METHOD(&ScoreRecord::copyFrom); extern "C" void k3_00593CA0(x32::Cpu& c) { k3a_00593CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00593570 = GAME_METHOD(&ScoreRecord::destruct); extern "C" void k3_00593570(x32::Cpu& c) { k3a_00593570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009052D0 = GAME_METHOD(&ScoreRecord::isCompleted); extern "C" void k3_009052D0(x32::Cpu& c) { k3a_009052D0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
