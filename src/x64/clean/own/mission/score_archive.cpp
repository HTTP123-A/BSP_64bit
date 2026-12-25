// score_archive.cpp - the score record in profiles and checkpoints. The names and their places are those of the installed game: both read each other's files.
#include "../shared/owners.h"
#include "score_record.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace mission {
namespace {
enum { kCategoryCount = 19 };
const Ref<char>* partyNames() { return &game::global<Ref<char>>(exe::var::mission::partyNames); }
const Ref<char>* categoryNames() { return &game::global<Ref<char>>(exe::var::ship::categoryNamed); }
// an unknown name is the number behind the last one, as in the game; readLevel leaves it out
s32 indexOf(const char* name, const Ref<char>* names, s32 count) {
    for (s32 i = 0; i < count; ++i) if (game::compareNames(names[i] ? names[i].get() : "", name) == 0) return i;
    return count;
}
s32 partyOf(const Archive::Names::Entry& entry) { return indexOf(entry.name.get(), partyNames(), kPartyCount); }
s32 categoryOf(const Archive::Names::Entry& entry) { return indexOf(entry.name.get(), categoryNames(), kCategoryCount); }

// ---- one name for each map; the order is the order in the file
struct NamedMap { const char* name; NamedNumbers ScoreRecord::*map; };
constexpr NamedMap kScoreMaps[] = {
    {"mission", &ScoreRecord::missionScores}, {"action", &ScoreRecord::actionScores}, {"plane", &ScoreRecord::planeScores}, {"ship", &ScoreRecord::shipScores},
    {"command", &ScoreRecord::commandScores}, {"actionMedals", &ScoreRecord::actionMedals}, {"missionMedals", &ScoreRecord::missionMedals},
};
constexpr NamedMap kScoreMapsRead[] = {                                   // the read asks ship before plane (916A00: D186D4 "ship", then D186CC "plane")
    {"mission", &ScoreRecord::missionScores}, {"action", &ScoreRecord::actionScores}, {"ship", &ScoreRecord::shipScores}, {"plane", &ScoreRecord::planeScores},
    {"command", &ScoreRecord::commandScores}, {"actionMedals", &ScoreRecord::actionMedals}, {"missionMedals", &ScoreRecord::missionMedals},
};
constexpr NamedMap kLossMaps[] = {{"allied_losses", &ScoreRecord::alliedLosses}, {"japanese_losses", &ScoreRecord::japaneseLosses}};
constexpr const char* kObjectiveMaps[] = {"allied_primary_objectives", "allied_secondary_objectives", "allied_hidden_objectives", "japanese_primary_objectives", "japanese_secondary_objectives", "japanese_hidden_objectives"};

struct NamedTotal { const char* name; s32 ScoreRecord::*number; };
constexpr NamedTotal kTotals[] = {
    {"mission", &ScoreRecord::missionTotal}, {"action", &ScoreRecord::actionTotal}, {"ship", &ScoreRecord::shipTotal}, {"plane", &ScoreRecord::planeTotal},
    {"command", &ScoreRecord::commandTotal}, {"badge", &ScoreRecord::badgeTotal}, {"total", &ScoreRecord::total},
};
constexpr NamedTotal kCheckpointCounters[] = {
    {"repairuses", &ScoreRecord::repairs}, {"formationuses", &ScoreRecord::formations}, {"shipvsShip", &ScoreRecord::shipDuels}, {"islandCapture", &ScoreRecord::islandCaptures},
};
constexpr const char* kCheckpointPart = "ChackPointData";                 // sic: the game writes this name, but looks for the right spelling when it reads
constexpr const char* kCheckpointPartRead = "CheckPointData";

// ---- maps by name
void writeMap(const Archive& archive, const char* name, const NamedNumbers& map) {
    if (map.isEmpty()) return;
    const ArchivePart part(archive, name);
    for (const NamedNumber& item : map) archive.writeUnlessZero(item.name, item.value);
}
void readMap(const Archive& archive, const char* name, NamedNumbers& map) {
    if (!archive.has(name)) return;
    const ArchivePart part(archive, name);
    for (const auto& entry : Archive::Names(archive)) archive.read(entry.key(), valueOf(map, entry.name.get()));
}

// ---- maps by number: LEVELS says whose name each level has, from the outside to the inside
using NumberNames = const Ref<char>* (*)();
using NameNumber = s32 (*)(const Archive::Names::Entry&);
struct Level { NumberNames names; NameNumber indexOf; s32 count; };
constexpr Level kParty{partyNames, partyOf, kPartyCount}, kCategory{categoryNames, categoryOf, kCategoryCount};

void writeLevel(const Archive& archive, const Counts& map, const Level* level) { for (const auto& item : map) archive.write(level->names()[item.key], item.value); }
void writeLevel(const Archive& archive, const Tree<Keyed<float>>& map, const Level* level) { for (const auto& item : map) archive.writeUnlessZero(level->names()[item.key], item.value); }
template <class T> void writeLevel(const Archive& archive, const Tree<Keyed<Tree<T>>>& map, const Level* level) {
    for (const auto& item : map) {
        const ArchivePart part(archive, level->names()[item.key]);
        writeLevel(archive, item.value, level + 1);
    }
}
template <class MAP> void writeCounts(const Archive& archive, const char* name, const MAP& map, std::initializer_list<Level> levels) {
    if (map.isEmpty()) return;
    const ArchivePart part(archive, name);
    writeLevel(archive, map, levels.begin());
}
// keys are collected first: a map is made only where there is a number for it
template <class T> T& placeOf(Tree<Keyed<T>>& map, const s32* keys) { return valueOf(map, *keys); }
template <class T> auto& placeOf(Tree<Keyed<Tree<T>>>& map, const s32* keys) { return placeOf(valueOf(map, *keys), keys + 1); }
template <class MAP> void readLevel(const Archive& archive, MAP& map, const Level* levels, int depth, int count, s32* keys) {
    for (const auto& entry : Archive::Names(archive)) {
        keys[depth] = levels[depth].indexOf(entry);
        if (keys[depth] >= levels[depth].count) {                         // memreview: a party or category of other game data: the next save looked for its name behind the table
            x32::glog("saved scores: \"%s\" is no name of this game, it is left out", entry.name ? entry.name.get() : "");
            continue;
        }
        if (depth + 1 == count) archive.read(entry.key(), placeOf(map, keys));
        else {
            const ArchivePart part(archive, entry.key());
            readLevel(archive, map, levels, depth + 1, count, keys);
        }
    }
}
template <class MAP> void readCounts(const Archive& archive, const char* name, MAP& map, std::initializer_list<Level> levels) {
    if (!archive.has(name)) return;
    const ArchivePart part(archive, name);
    s32 keys[3];
    readLevel(archive, map, levels.begin(), 0, static_cast<int>(levels.size()), keys);
}

// ---- objectives: name, in it the text with the number
void writeObjectives(const Archive& archive, const char* name, const ObjectiveResults& map) {
    if (map.isEmpty()) return;
    const ArchivePart part(archive, name);
    for (const ObjectiveResult& item : map) {
        const ArchivePart one(archive, item.name);
        archive.write(item.text, item.count);
    }
}
void readObjectives(const Archive& archive, const char* name, ObjectiveResults& map) {
    if (!archive.has(name)) return;
    const ArchivePart part(archive, name);
    for (const auto& entry : Archive::Names(archive)) {
        const ArchivePart one(archive, entry.key());
        for (const auto& text : Archive::Names(archive)) {
            ObjectiveResult& result = resultOf(map, OwnedString(entry.name.get()));
            result.text.assign(text.name.get());
            archive.read(text.key(), result.count);
        }
    }
}

void writeBestTotals(const Archive& archive, const ScoreRecord& record) {
    const ArchivePart part(archive, "TotalScores");
    for (s32 i = 0; i < kDifficultyCount; ++i) {
        const ArchivePart one(archive, i);
        archive.write("completed", record.bestCompleted[i]);
        archive.write("score", record.bestTotal[i]);
    }
    archive.write("winnerMode", record.winnerMode);
}
void readBestTotals(const Archive& archive, ScoreRecord& record) {
    if (!archive.has("TotalScores")) return;
    const ArchivePart part(archive, "TotalScores");
    for (s32 i = 0; i < kDifficultyCount; ++i) {
        if (!archive.has(i)) continue;
        const ArchivePart one(archive, i);
        archive.readIfThere("completed", record.bestCompleted[i]);
        archive.readIfThere("score", record.bestTotal[i]);
    }
    archive.readIfThere("winnerMode", record.winnerMode);
}
void readTotals(const Archive& archive, ScoreRecord& record) {
    if (!archive.has("total")) return;
    const ArchivePart part(archive, "total");
    for (const NamedTotal& total : kTotals) archive.readIfThere(total.name, record.*total.number);
}
void readCheckpointCounters(const Archive& archive, ScoreRecord& record) {
    for (const NamedTotal& counter : kCheckpointCounters) archive.readIfThere(counter.name, record.*counter.number);
}
}  // namespace

void ScoreRecord::write(const Archive& archive) {
    archive.write("play_time", playTime);
    if (completed) {
        archive.write("mission_completed", completed);
        archive.writeUnlessZero("ranking", ranking);
        archive.writeUnlessZero("completion_time", completionTime);
    }
    archive.writeUnlessZero("difficulty", difficulty);
    writeBestTotals(archive, *this);
    {
        const ArchivePart part(archive, "total");
        for (const NamedTotal& total : kTotals) archive.write(total.name, this->*total.number);
    }
    {
        const ArchivePart part(archive, "ScoreMaps");
        for (const NamedMap& map : kScoreMaps) writeMap(archive, map.name, this->*map.map);
    }
    {
        const ArchivePart part(archive, "trace");
        writeCounts(archive, "player_kills", playerKills, {kParty, kCategory, kCategory});
        writeCounts(archive, "player_damages", playerDamages, {kCategory, kParty, kCategory});
        writeCounts(archive, "party_kills", partyKills, {kParty, kCategory, kCategory});
        writeCounts(archive, "party_damages", partyDamages, {kCategory, kParty, kCategory});
        writeCounts(archive, "unit_remaining", unitsLeft, {kParty, kCategory});
        writeCounts(archive, "unit_suicide", suicides, {kCategory});
        writeCounts(archive, "unit_usage", unitUsage, {kCategory});
    }
    {
        const ArchivePart part(archive, "objective");
        archive.writeUnlessZero("allied_party", alliedParty);
        archive.writeUnlessZero("japanese_party", japaneseParty);
        for (const NamedMap& map : kLossMaps) writeMap(archive, map.name, this->*map.map);
        for (int i = 0; i < 6; ++i) writeObjectives(archive, kObjectiveMaps[i], objectives[i]);
    }
    archive.write("map_usage", mapUsage);
    archive.write("usedSlot", usedSlot);
    if (!hasCheckpointData) return;
    const ArchivePart part(archive, kCheckpointPart);
    for (const NamedTotal& counter : kCheckpointCounters) archive.write(counter.name, this->*counter.number);
    hasCheckpointData = 0;                                                // only once for each checkpoint
}

// adds to what the record holds: maps are not emptied before
void ScoreRecord::read(const Archive& archive) {
    if ((*owners::game<Ref<Game>>().get()).saveVersion < 2) return;                                // older files have other scores
    archive.read("play_time", playTime);
    archive.readOrZero("mission_completed", completed);
    archive.readOrZero("ranking", ranking);
    archive.readOrZero("completion_time", completionTime);
    archive.readOrZero("difficulty", difficulty);
    readBestTotals(archive, *this);
    readTotals(archive, *this);
    if (archive.has("ScoreMaps")) {
        const ArchivePart part(archive, "ScoreMaps");
        for (const NamedMap& map : kScoreMapsRead) readMap(archive, map.name, this->*map.map);
    }
    if (archive.has("trace")) {                                           // the game opened it unasked: a profile without it indexed nil (STOP)
        const ArchivePart part(archive, "trace");
        readCounts(archive, "player_kills", playerKills, {kParty, kCategory, kCategory});
        readCounts(archive, "party_kills", partyKills, {kParty, kCategory, kCategory});
        readCounts(archive, "player_damages", playerDamages, {kCategory, kParty, kCategory});
        readCounts(archive, "party_damages", partyDamages, {kCategory, kParty, kCategory});
        readCounts(archive, "unit_remaining", unitsLeft, {kParty, kCategory});
        readCounts(archive, "unit_suicide", suicides, {kCategory});
        readCounts(archive, "unit_usage", unitUsage, {kCategory});
    }
    if (archive.has("objective")) {
        const ArchivePart part(archive, "objective");
        if (archive.has("allied_party")) archive.readOrZero("allied_party", alliedParty);
        if (archive.has("japanese_party")) archive.readOrZero("japanese_party", japaneseParty);
        for (const NamedMap& map : kLossMaps) readMap(archive, map.name, this->*map.map);
        for (int i = 0; i < 6; ++i) readObjectives(archive, kObjectiveMaps[i], objectives[i]);
    }
    archive.readIfThere("map_usage", mapUsage);
    archive.readIfThere("usedSlot", usedSlot);
    if (archive.has(kCheckpointPart)) {                                   // the game never finds this part: after a checkpoint its counters started at 0
        const ArchivePart part(archive, kCheckpointPart);
        readCheckpointCounters(archive, *this);
    } else if (archive.has(kCheckpointPartRead)) readCheckpointCounters(archive, *this);
}

namespace {
x32::Rep rows[] = {
    {0x908A30, "mission_score_archive", "ScoreRecord::write", GAME_METHOD(&ScoreRecord::write)},
    {0x916A00, "mission_score_archive", "ScoreRecord::read", GAME_METHOD(&ScoreRecord::read)},
};
extern "C" const x32::Fn k3a_00908A30 = GAME_METHOD(&ScoreRecord::write); extern "C" void k3_00908A30(x32::Cpu& c) { k3a_00908A30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00916A00 = GAME_METHOD(&ScoreRecord::read); extern "C" void k3_00916A00(x32::Cpu& c) { k3a_00916A00(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
