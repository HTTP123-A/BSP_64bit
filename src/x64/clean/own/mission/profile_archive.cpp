// profile_archive.cpp - the profile as a file, and the requests to the storage that reads and writes it. Names and places are those of the installed game.
#include "../shared/owners.h"
#include "profile.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "storage.h"
#include "profile_limits.h"

namespace mission {
namespace {
// lists of texts have the numbers 0, 1, 2 .. as names
template <class LIST> void writeTexts(const Archive& archive, const char* name, const LIST& texts) {
    const ArchivePart part(archive, name);
    s32 i = 0;
    for (const String& text : texts) archive.write(i++, text);
}
template <class ACTION> void readTexts(const Archive& archive, const char* name, ACTION action) {
    const ArchivePart part(archive, name);
    for (s32 i = 0; archive.has(i); ++i) {
        OwnedString text;
        archive.read(i, text);
        action(text);
    }
}
void readNames(const Archive& archive, const char* name, Names& names) { readTexts(archive, name, [&names](const String& text) { names.insert(text, NameOrder()); }); }
void readOrZeroIfMissing(const Archive& archive, const char* name, s32& to) {
    to = 0;
    archive.readIfThere(name, to);
}
}  // namespace

void Profile::write(const Archive& archive) {
    const ArchivePart part(archive, "PlayerProfile");
    archive.write("Name", name);
    version = std::max<s32>(version, kVersion);
    archive.write("Version", version);
    archive.write("Voice", hasVoice != 0);
    archive.write("Difficulty", difficulty);
    archive.write("SelectedDifficulty", selectedDifficulty);
    archive.write("JapanNoseArt", japaneseNoseArt);
    archive.write("AlliedNoseArt", alliedNoseArt);
    archive.write("DropRateTC", dropRateTC);
    archive.write("DropRateDC", dropRateDC);
    archive.write("SelectedMissionID", selectedMission);
    writeTexts(archive, "Bonus", bonusNames);
    writeTexts(archive, "Unlocks", unlocks);
    if (!seenUnlocks.isEmpty()) writeTexts(archive, "SeenUnlocks", seenUnlocks);
    if (!seenHints.isEmpty()) writeTexts(archive, "AllSeenHints", seenHints);
    if (filterCount != 0) {
        const ArchivePart filters(archive, "SavedLobbyFilters");
        archive.write("filterPlayerCount", filterPlayers);
        archive.write("filterFreeSlots", filterFreeSlots);
        archive.write("filterLatency", filterLatency);
        archive.write("arraySize", filterCount);
        s32 i = 0;
        for (const u8 isOn : lobbyFilters) archive.write(i++, isOn != 0);
    }
    {
        const ArchivePart medals(archive, "Achievements");
        if (achievements.isEmpty()) archive.write("RANK", 1);
        for (const NamedNumber& item : achievements) archive.write(item.name, item.value);
    }
    const ArchivePart score(archive, "Score");
    progress->write(archive);
}

void Profile::readFilters(const Archive& archive) {
    if (!archive.has("SavedLobbyFilters")) return useDefaultFilters();
    lobbyFilters.clear();
    const ArchivePart part(archive, "SavedLobbyFilters");
    readOrZeroIfMissing(archive, "filterPlayerCount", filterPlayers);
    readOrZeroIfMissing(archive, "filterFreeSlots", filterFreeSlots);
    readOrZeroIfMissing(archive, "filterLatency", filterLatency);
    readOrZeroIfMissing(archive, "arraySize", filterCount);
    for (s32 i = 0; i < filterCount && archive.has(i); ++i) {
        u8 isOn = 0;
        archive.read(i, isOn);
        lobbyFilters.append(isOn);
    }
}
void Profile::readAchievements(const Archive& archive) {
    achievements.clear();
    if (!archive.has("Achievements")) return;
    const ArchivePart part(archive, "Achievements");
    s32 unnamed = 0;
    for (const auto& entry : Archive::Names(archive, true)) {
        if (entry.kind == Archive::kName) {
            auto& value = valueOf(achievements, entry.name.get());
            archive.read(entry.key(), value);
            keepAchievement(entry.name.get(), addressOf(&value));
        }
        else if (entry.kind == Archive::kWhole) {                         // old form: a list of names
            OwnedString name;
            archive.read(unnamed++, name);
            valueOf(achievements, name) = 1;
        }
    }
}
void Profile::read(const Archive& archive) {
    {
        const ArchivePart part(archive, "PlayerProfile");
        archive.readOrZero("Version", version);
        archive.read("Voice", hasVoice);
        archive.read("Difficulty", difficulty);
        archive.readOr("SelectedDifficulty", selectedDifficulty, difficulty);
        keepDifficulties(addressOf(&difficulty), addressOf(&selectedDifficulty));
        archive.readOr("JapanNoseArt", japaneseNoseArt, 1);
        archive.readOr("AlliedNoseArt", alliedNoseArt, 1);
        archive.read("SelectedMissionID", selectedMission);
        archive.readIfThere("DropRateTC", dropRateTC);
        archive.readIfThere("DropRateDC", dropRateDC);
        if (archive.has("Bonus")) {
            bonusNames.clear();
            readTexts(archive, "Bonus", [this](const String& text) { bonusNames.append(text); });
        }
        unlocks.clear();
        readNames(archive, "Unlocks", unlocks);
        seenUnlocks.clear();
        if (!call<List<String>*>(exe::fn::mission::hintsOwner, 0)->isEmpty()) seenHints.clear();       // sic: else those of the file come behind the old ones
        if (archive.has("AllSeenHints")) {
            readTexts(archive, "AllSeenHints", [this](const String& text) { seenHints.append(text); });
            if (seenHints.count > kMostHints) seenHints.clear();
        }
        readFilters(archive);
        if (archive.has("SeenUnlocks")) readNames(archive, "SeenUnlocks", seenUnlocks);
        readAchievements(archive);
        newProgress();
        const ArchivePart score(archive, "Score");
        progress->read(archive);
    }
    onlineScore = progress->onlineScore();
    checkpoints.clear();
    call(exe::fn::mission::refreshCheckpoint, call<void*>(exe::fn::mission::checkpoints, 0));
}

// ---- requests to the storage
namespace {
enum { kOnFirstFileOpen = ::game::exe::fn::playerProfile::onStorageWriteComplete, kOnProfileOpen = ::game::exe::fn::mission::onProfileOpen };
// the storage is open for the first of two files: settings, then the profile
void onFirstFileOpen() {
    if ((*owners::storage<Ref<Storage>>().get()).result == Storage::kFailed) {
        profile().clearSaveName();
        return callOnce(exe::var::mission::whenDone);
    }
    const FileWriter writer;
    call(exe::fn::mission::writeSettings, &game::global<u8>(exe::var::settingsObject), {&writer});
    Storage::afterwards(exe::fn::mission::settingsWritten);
}
void onProfileOpen() {
    if ((*owners::storage<Ref<Storage>>().get()).result == Storage::kFailed) return callOnce(exe::var::mission::whenDone);
    const FileWriter writer;
    profile().write(writer.archive());
    Storage::afterwards(exe::fn::mission::profileWritten);
}
}  // namespace

void Profile::requestRead(const String& fileName, u32 function) {
    saveName.assign(fileName.view());
    if (!(*owners::storage<Ref<Storage>>().get()).hasFile(saveName, Storage::kProfile)) {
        reset();
        if (function) call(function, 0);
        return;
    }
    game::global<u32>(exe::var::mission::whenDone) = function;
    (*owners::storage<Ref<Storage>>().get()).read(saveName, Storage::kProfile, exe::fn::mission::profileRead);
}
// the same file name again is only written when always is set
void Profile::requestWrite(const String& fileName, u32 function, bool always) {
    const bool writes = always || game::differentNames(saveName, fileName);
    saveName.assign(fileName);                                          // the game's String = (self test, length, then the bytes)
    game::global<u32>(exe::var::mission::whenDone) = function;
    if (writes) (*owners::storage<Ref<Storage>>().get()).writeAll(fileName, kOnFirstFileOpen);
}
void Profile::requestWriteAgain(bool withCheckpoint, u32 function) {
    if (hasSaveName() && (*owners::storage<Ref<Storage>>().get()).canWrite) {
        game::global<u32>(exe::var::mission::whenDone) = function;
        game::global<u8>(exe::var::mission::rewritesCheckpoint) = withCheckpoint;
        return (*owners::storage<Ref<Storage>>().get()).write(saveName, Storage::kProfile, kOnProfileOpen);
    }
    if (withCheckpoint) call(exe::fn::mission::clearCheckpoint, call<void*>(exe::fn::mission::checkpoints, 0));
    if (function) call(function, 0);
}

namespace {
x32::Rep rows[] = {
    {0x7F9540, "mission_profile_archive", "Profile::write", GAME_METHOD(&Profile::write)},
    {0x7FDF00, "mission_profile_archive", "Profile::read", GAME_METHOD(&Profile::read)},
    {0x7FA670, "mission_profile_archive", "onFirstFileOpen", GAME_STDCALL(onFirstFileOpen)},
    {0x7FA120, "mission_profile_archive", "onProfileOpen", GAME_STDCALL(onProfileOpen)},
    {0x7FF100, "mission_profile_archive", "Profile::requestRead", GAME_METHOD(&Profile::requestRead)},
    {0x7FA710, "mission_profile_archive", "Profile::requestWrite", GAME_METHOD(&Profile::requestWrite)},
    {0x7FA1B0, "mission_profile_archive", "Profile::requestWriteAgain", GAME_METHOD(&Profile::requestWriteAgain)},
};
extern "C" const x32::Fn k3a_007FA1B0 = GAME_METHOD(&Profile::requestWriteAgain); extern "C" void k3_007FA1B0(x32::Cpu& c) { k3a_007FA1B0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
