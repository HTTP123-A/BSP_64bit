// score_world.h - an archive in memory and made-up score records, with everything in them as text. For the tests of scores and profiles.
#pragma once
#include "mission_world.h"
#include "../../own/mission/mission_progress.h"
#include <deque>

namespace test {
namespace {
// ---- an archive in memory. What is written to it goes to the notes, so the order in the file is compared, too
struct Part { u32 kind; std::string name; u32 index, type, bits; std::vector<Part*> parts; u32 nameAddress; std::string text; };
std::vector<Part*> open;
std::deque<Part> store;
bool forWritingNow;

Part* newPart(u32 kind, u32 value) {
    Part part{};
    part.kind = kind;
    if (kind == 0) { part.name = x32::gp<char>(value); part.nameAddress = addressOf(std::strcpy(fresh<char>(static_cast<s32>(part.name.size()) + 1), part.name.c_str())); }
    else part.index = value;
    store.push_back(part);
    return &store.back();
}
Part* findPart(u32 kind, u32 value) {
    for (Part* p : open.back()->parts) if (p->kind == kind && (kind ? p->index == value : _stricmp(p->name.c_str(), x32::gp<char>(value)) == 0)) return p;
    return nullptr;
}
std::string keyOf(const Cpu& c) { return argument(c, 0) == 0 ? x32::gp<char>(argument(c, 1)) : say("#%u", argument(c, 1)); }
void note(const std::string& text) { notes() += text; }
void openPart(Cpu& c) {
    Part* p = findPart(argument(c, 0), argument(c, 1));
    if (!p) open.back()->parts.push_back(p = newPart(argument(c, 0), argument(c, 1)));
    open.push_back(p);
    if (forWritingNow) note(keyOf(c) + "{");
    leave(c, 2);
}
void closePart(Cpu& c) { open.pop_back(); if (forWritingNow) note("} "); leave(c, 0); }
void writeValue(Cpu& c) {
    Part* p = newPart(argument(c, 0), argument(c, 1));
    p->type = argument(c, 2);
    p->bits = argument(c, 3);
    open.back()->parts.push_back(p);
    if (p->type == Archive::kText) p->text = x32::gp<char>(p->bits);
    if (p->type == Archive::kYesNo) p->bits &= 0xFF;
    note(keyOf(c) + (p->type == Archive::kText ? "='" + p->text + "' " : say("=%u:%X ", p->type, p->bits)));
    leave(c, 4);
}
void readInto(Cpu& c, bool hasDefault) {
    const Part* p = findPart(argument(c, 0), argument(c, 1));
    const u32 type = argument(c, 2), to = argument(c, 3);
    if (type == Archive::kText) {
        if (p) x32::gp<String>(to)->assign(p->text);
        else if (hasDefault) x32::gp<String>(to)->assign(x32::gp<char>(argument(c, 5)));
    } else if (p || hasDefault) {
        const u32 bits = p ? p->bits : argument(c, 5);
        if (type == Archive::kYesNo) *x32::gp<u8>(to) = static_cast<u8>(bits);
        else x32::m32(to) = bits;
    }
    leave(c, hasDefault ? 6 : 4);
}
void readValue(Cpu& c) { readInto(c, false); }
void readOrDefault(Cpu& c) { readInto(c, true); }
void hasPart(Cpu& c) { leave(c, 2, findPart(argument(c, 0), argument(c, 1)) != nullptr); }
void listParts(Cpu& c) {
    u32* entry = x32::gp<u32>(argument(c, 0));
    u32 count = 0;
    for (const Part* p : open.back()->parts) if (count < 250) { entry[2 * count] = p->kind; entry[2 * count + 1] = p->nameAddress; ++count; }
    entry[500] = count;
    leave(c, 1);
}
Archive* newArchive(bool forWriting) {
    forWritingNow = forWriting;
    u32* table = fresh<u32>(8);
    const x32::Fn slots[] = {nullptr, openPart, closePart, forWriting ? writeValue : readOrDefault, readValue, hasPart, listParts};
    for (int i = 1; i < 7; ++i) table[i] = hostFunction(slots[i]);
    u32* archive = fresh<u32>(2);
    archive[0] = addressOf(table);
    return reinterpret_cast<Archive*>(archive);
}
void newStore() { open.clear(); store.clear(); store.push_back({}); open.push_back(&store.back()); }

void makeNames() {
    for (int i = 0; i < 4; ++i) setRef((&game::global<Ref<char>>(::game::exe::var::mission::partyNames))[i], newText(say("party%d", i).c_str())->characters.get());
    for (int i = 0; i < 19; ++i) setRef((&game::global<Ref<char>>(::game::exe::var::ship::categoryNamed))[i], newText(say("category%d", i).c_str())->characters.get());
}

// ---- made-up records
const char* awardName(Random& random) {
    static const char* const kNames[] = {"BU_DM", "BW_AM", "BM_1", "BO_CV", "BO_SC", "RANK_1", "GA_AE", "GA_PL", "BU_FA"};
    return kNames[random.below(9)];
}
void fill(Random& r, NamedNumbers& map, bool isAward = false) { for (int i = r.below(6); i-- > 0;) valueOf(map, isAward ? awardName(r) : someName(r)) = r.chance(25) ? 0 : r.below(900) - 100; }
void fill(Random& r, Counts& map, int keys = 19) { for (int i = r.below(5); i-- > 0;) valueOf(map, r.below(keys)) = r.chance(15) ? 0 : r.below(300); }
void fill(Random& r, Counts2& map) { for (int i = r.below(4); i-- > 0;) fill(r, valueOf(map, r.below(4))); }
void fill(Random& r, Counts3& map, int outer) { for (int i = r.below(4); i-- > 0;) { Counts2& inner = valueOf(map, r.below(outer)); for (int j = r.below(3); j-- > 0;) fill(r, valueOf(inner, r.below(outer == 19 ? 4 : 19))); } }
void fill(Random& r, Tree<Keyed<s32, u16>>& map) { for (int i = r.below(5); i-- > 0;) valueOf(map, r.below(50)) = r.below(40); }
void fill(Random& r, ScoreRecord& record) {
    record.completed = r.below(3);
    record.ranking = r.below(4);
    record.difficulty = r.below(3);
    record.playTime = r.number(0, 900);
    record.completionTime = r.chance(40) ? 0 : r.number(0, 900);
    record.mapUsage = r.chance(40) ? 0 : r.number(0, 90);
    for (NamedNumbers* map : {&record.missionScores, &record.actionScores, &record.shipScores, &record.planeScores, &record.commandScores, &record.missionMedals, &record.actionMedals, &record.unknown90,
                              &record.weaponHits, &record.alliedLosses, &record.japaneseLosses}) fill(r, *map);
    for (NamedNumbers* map : {&record.awards, &record.badgeCounts, &record.achievementCounts}) fill(r, *map, true);
    fill(r, record.playerDamages, 19); fill(r, record.partyDamages, 19); fill(r, record.playerKills, 4); fill(r, record.partyKills, 4);
    fill(r, record.unitsLeft);
    for (Counts* map : {&record.suicides, &record.unitsE4, &record.spawnedUnits, &record.unitsFC, &record.spawnedUnits2}) fill(r, *map);
    for (int i = r.below(4); i-- > 0;) valueOf(record.unitUsage, r.below(19)) = r.chance(30) ? 0 : r.number(0, 100);
    for (int i = r.below(5); i-- > 0;) record.units12C.append(static_cast<u16>(r.below(9)));
    for (int i = r.below(5); i-- > 0;) record.units13C.append(static_cast<u16>(r.below(9)));
    for (int i = r.below(5); i-- > 0;) record.units14C.append({static_cast<u16>(r.below(9)), 0, 0.0f});
    struct TimeOrder { bool operator()(const UnitTime& a, const UnitTime& b) const { return a.unit < b.unit; } };
    for (int i = r.below(4); i-- > 0;) record.dropIntervals.insert({static_cast<u16>(r.below(9)), 0, r.number(0, 20)}, TimeOrder());
    fill(r, record.units198); fill(r, record.units1A4); fill(r, record.units1B0);
    struct StoryOrder { bool operator()(const HitStory& a, const HitStory& b) const { return a.units < b.units; } };
    for (int i = r.below(3); i-- > 0;) record.hitStories.insert({static_cast<u32>(r.below(99))}, StoryOrder());
    for (ObjectiveResults& map : record.objectives) for (int i = r.below(4); i-- > 0;) { ObjectiveResult& o = resultOf(map, *newText(someName(r))); o.text.assign(someName(r)); o.count = r.below(4); }
    for (s32* number = &record.repairs; number <= &record.winnerMode; ++number) *number = r.below(5);
    for (s32* number = &record.missionTotal; number <= &record.japaneseParty; ++number) *number = r.below(2) * r.below(5000);
    for (int i = 0; i < 3; ++i) { record.bestCompleted[i] = r.below(3); record.bestTotal[i] = r.below(9000); }
    record.hasCheckpointData = 0;                                         // the name of this part is a mistake of the game that ours repairs: see ownRoundTrip
    record.isMultiplayer = r.below(2);
    record.usedSlot = r.below(8);
    record.conditionText.assign(someName(r));
    record.victoryText.assign("won");
}
ScoreRecord* newRecord(Random& r, bool filled = true) {
    auto* record = reinterpret_cast<ScoreRecord*>(std::memset(allocate(sizeof(ScoreRecord) + 4), 0xCD, sizeof(ScoreRecord) + 4));
    record->construct();
    record->isMultiplayer = 0;
    if (filled) fill(r, *record);
    return record;
}

// ---- the whole record as text, trees with shape and colours
std::string show(s32 value) { return say("%d", value); }
std::string show(float value) { return say("%.9g", value); }
std::string show(const NamedNumber& item) { return describe(item.name) + show(item.value); }
std::string show(const ObjectiveResult& item) { return describe(item.name) + describe(item.text) + show(item.count); }
std::string show(const UnitTime& item) { return say("%u:%.9g", item.unit, item.time); }
std::string show(const HitStory& item) { return say("%u", item.units); }
template <class V, class K> std::string show(const Keyed<V, K>& item);
std::string show(const PlayedMission& mission);
template <class T> std::string branch(const typename Tree<T>::Node* node) {
    if (node->isEnd) return ".";
    return (node->black ? "(" : "<") + show(node->value) + branch<T>(node->left.get()) + branch<T>(node->right.get()) + ")";
}
template <class T> std::string show(const Tree<T>& tree) {
    if (!tree.head) return say("gone %d ", tree.count);
    return say("%d", tree.count) + branch<T>(tree.head->parent.get()) + (tree.first()->isEnd ? "" : "f" + show(tree.first()->value)) + " ";
}
template <class V, class K> std::string show(const Keyed<V, K>& item) { return say("%d=", item.key) + show(item.value); }
template <class T> std::string show(const Vector<T>& v) { std::string s = say("v%d/%d:", v.size(), v.capacity()); for (const T& item : v) { if constexpr (std::is_integral_v<T>) s += say("%llu,", static_cast<unsigned long long>(item)); else s += show(item) + ","; } return s; }
std::string show(const ScoreRecord& o, bool withTexts = true) {
    std::string s = say("%d %d %d %.9g %.9g %.9g ", o.completed, o.ranking, o.difficulty, o.playTime, o.completionTime, o.mapUsage);
    for (const NamedNumbers* map : {&o.missionScores, &o.actionScores, &o.shipScores, &o.planeScores, &o.commandScores, &o.missionMedals, &o.actionMedals, &o.awards, &o.badgeCounts, &o.achievementCounts, &o.unknown90}) s += show(*map);
    for (const Counts3* map : {&o.playerDamages, &o.partyDamages, &o.playerKills, &o.partyKills}) s += show(*map);
    s += show(o.unitsLeft);
    for (const Counts* map : {&o.suicides, &o.unitsE4, &o.spawnedUnits, &o.unitsFC, &o.spawnedUnits2}) s += show(*map);
    s += show(o.unitUsage) + show(o.weaponHits) + show(o.units12C) + show(o.units13C) + show(o.units14C) + show(o.dropIntervals) + show(o.units198) + show(o.units1A4) + show(o.units1B0) + show(o.hitStories) + show(o.alliedLosses) + show(o.japaneseLosses);
    for (const ObjectiveResults& map : o.objectives) s += show(map);
    for (const s32* number = &o.repairs; number <= &o.winnerMode; ++number) s += say(" %d", *number);
    for (const s32* number = &o.missionTotal; number <= &o.japaneseParty; ++number) s += say(" %d", *number);
    for (int i = 0; i < 3; ++i) s += say(" %d/%d", o.bestCompleted[i], o.bestTotal[i]);
    s += say(" %u %u %d", o.hasCheckpointData, o.isMultiplayer, o.usedSlot);
    if (withTexts) s += describe(o.conditionText) + describe(o.victoryText) + describe(o.text264);
    return s + " | " + notes();
}

MissionProgress* newProgress(Random& r) {
    MissionProgress* progress = fresh<MissionProgress>();
    progress->construct();
    for (int i = r.below(3); i-- > 0;) { PlayedMission& m = progress->missionOf(*newText(someName(r))); m.sum.isMultiplayer = 0; fill(r, m.sum); m.sum.isMultiplayer = 0; m.count = r.below(9); }
    fill(r, progress->bestAlone);
    fill(r, progress->sumOnline);
    return progress;
}
std::string show(const PlayedMission& mission) { return describe(mission.name) + show(mission.sum) + say(" x%d", mission.count); }
std::string show(const MissionProgress& p) { const std::string said = notes(); notes().clear(); return show(p.missions) + show(p.bestAlone) + show(p.sumOnline) + said; }
}  // namespace
}  // namespace test
