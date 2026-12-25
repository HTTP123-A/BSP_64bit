// mission_progress.cpp - reading, writing and adding to the missions of a profile.
#include "../shared/owners.h"
#include "mission_progress.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace mission {
namespace {
enum { kIsSignedInSlot = 0x198 / 4, kCountsOnline = 0x4D };
// online sums only grow in a ranked session; without the online service there is none, and the sums stay as they are
bool countsOnline() {
    const u8* statistics = game::global<Ref<u8>>(exe::var::networkSession).get();
    return statistics && callVirtual<bool>(statistics, kIsSignedInSlot) && statistics[kCountsOnline];
}
void writeNumbers(const Archive& archive, const char* name, const NamedNumbers& map) {
    const ArchivePart part(archive, name);
    for (const NamedNumber& item : map) archive.write(item.name, item.value);
}
void readNumbers(const Archive& archive, NamedNumbers& map) { for (const auto& entry : Archive::Names(archive)) archive.read(entry.key(), valueOf(map, entry.name.get())); }
}  // namespace

MissionProgress* MissionProgress::construct() {
    missions.construct();
    bestAlone.construct();
    sumOnline.construct();
    return this;
}
void MissionProgress::destruct() {
    sumOnline.destroy();
    bestAlone.destroy();
    missions.destroy();
}
s32 MissionProgress::onlineScore() const {
    s32 sum = 0;
    for (const NamedNumber& item : sumOnline) sum += item.value;
    return sum;
}
// map[name] of the game (594A70): lower_bound; for a new name an empty record is made first (91D620), then the pair with copies of the name
// and of that record (5943D0) goes in with the hint (594860); the pair ends (5942A0), then the empty record (593570)
PlayedMission& MissionProgress::missionOf(const String& name) {
    ScoreRecord empty{};                                                  // the bytes construct() leaves alone are 0, not stack leftovers
    bool made = false;
    PlayedMission& found = missions.findOrInsert(name, PlayedMissionOrder(), [&] {
        empty.construct();
        made = true;
        PlayedMission fresh;
        fresh.name.construct(name.view());
        fresh.sum.copyFrom(empty);
        fresh.count = 0;
        return fresh;
    })->value;
    if (made) empty.destruct();
    return found;
}
bool MissionProgress::isCompleted(const String& name) const {
    const auto* node = missions.find(name, PlayedMissionOrder());
    return node != missions.endNode() && node->value.sum.isCompleted();
}

void MissionProgress::write(const Archive& archive) const {
    writeNumbers(archive, "singleBestScores", bestAlone);
    writeNumbers(archive, "MultiScores", sumOnline);
    const ArchivePart part(archive, "missionScores");
    for (PlayedMission& mission : missions) {
        const ArchivePart one(archive, mission.name);
        {
            const ArchivePart sum(archive, "sum");
            mission.sum.write(archive);
        }
        archive.write("count", mission.count);
    }
}
void MissionProgress::read(const Archive& archive) {
    if (!archive.has("missionScores")) return readMissions(archive);      // old form: nothing but the missions
    {
        const ArchivePart part(archive, "singleBestScores");
        readNumbers(archive, bestAlone);
    }
    if (archive.has("MultiScores")) {
        const ArchivePart part(archive, "MultiScores");
        readNumbers(archive, sumOnline);
    }
    const ArchivePart part(archive, "missionScores");
    readMissions(archive);
}
// a mission without its "sum" part (a hand-made or cut profile) is left out with one log line: opening the missing part would index nil (STOP)
void MissionProgress::readMissions(const Archive& archive) {
    for (const auto& entry : Archive::Names(archive)) {
        const ArchivePart one(archive, entry.key());
        if (!archive.has("sum")) {
            x32::glog("profile: mission %s has no sum part, left out", entry.name ? entry.name.get() : "?");
            continue;
        }
        PlayedMission& mission = missionOf(OwnedString(entry.name.get()));
        {
            const ArchivePart sum(archive, "sum");
            mission.sum.read(archive);
        }
        archive.read("count", mission.count);
    }
}

void MissionProgress::commit(const String& name, const ScoreRecord& record) {
    PlayedMission& mission = missionOf(name);
    mission.sum.add(record);
    ++mission.count;
    if ((*owners::game<Ref<Game>>().get()).sessionMode == kAlone) {
        s32& best = valueOf(bestAlone, name);
        best = std::max(best, record.total);
    } else if (countsOnline()) valueOf(sumOnline, name) += record.total;
}

namespace {
ScoreRecord* sumOf(MissionProgress* progress, const String* name) { return &progress->missionOf(*name).sum; }
x32::Rep rows[] = {
    {0x920E10, "mission_progress", "MissionProgress::construct", GAME_METHOD(&MissionProgress::construct)},
    {0x7FD780, "mission_progress", "MissionProgress::destruct", GAME_METHOD(&MissionProgress::destruct)},
    {0x90CB40, "mission_progress", "MissionProgress::write", GAME_METHOD(&MissionProgress::write)},
    {0x920000, "mission_progress", "MissionProgress::read", GAME_METHOD(&MissionProgress::read)},
    {0x9205E0, "mission_progress", "MissionProgress::commit", GAME_METHOD(&MissionProgress::commit)},
    {0x90C560, "mission_progress", "MissionProgress::isCompleted", GAME_METHOD(&MissionProgress::isCompleted)},
    {0x594A70, "mission_progress", "sumOf", GAME_MEMBER(sumOf)},
};
extern "C" const x32::Fn k3a_00594A70 = GAME_MEMBER(sumOf); extern "C" void k3_00594A70(x32::Cpu& c) { k3a_00594A70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0090C560 = GAME_METHOD(&MissionProgress::isCompleted); extern "C" void k3_0090C560(x32::Cpu& c) { k3a_0090C560(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
