// profile.cpp - a profile in memory: empty, new, gone, and the small questions about it. Reading and writing: profile_archive.cpp.
#include "../shared/owners.h"
#include "profile.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace mission {
Profile* Profile::construct() {
    table = exe::vtable::Profile;
    seenHints.construct();
    lobbyFilters.construct();
    for (String* text : {&saveName, &name, &displayName, &selectedMission}) text->construct();
    for (Names* names : {&unlocks, &newUnlocks, &seenUnlocks}) names->construct();
    checkpoints.construct();
    achievements.construct();
    bonusNames.construct();
    newBonuses.construct();
    unknownCC.construct();
    progress.address = 0;                                                 // the game leaves it open and relies on memory that is 0
    reset();
    return this;
}
static void deleteProgress(Ref<MissionProgress>& progress) {
    if (!progress) return;
    progress->destruct();
    game::release(progress.get());
    progress.address = 0;
}
void Profile::destruct() {
    table = exe::vtable::Profile;
    deleteProgress(progress);
    unknownCC.destroy();
    newBonuses.destroy();
    bonusNames.destroy();
    achievements.destroy();
    checkpoints.destroy();
    for (Names* names : {&seenUnlocks, &newUnlocks, &unlocks}) names->destroy();
    for (String* text : {&selectedMission, &displayName, &name, &saveName}) text->destroy();
    lobbyFilters.destroy();
    seenHints.destroy();
}
Profile* Profile::destructAndDelete(u32 isOnHeap) {
    destruct();
    if (isOnHeap & 1) game::release(this);
    return this;
}
void Profile::newProgress() {
    deleteProgress(progress);
    setRef(progress, static_cast<MissionProgress*>(game::allocate(sizeof(MissionProgress)))->construct());
}
void Profile::useDefaultFilters() {
    filterPlayers = filterFreeSlots = filterLatency = 0;
    filterCount = kLobbyFilters;
    lobbyFilters.clear();
    for (int i = 0; i < kLobbyFilters; ++i) lobbyFilters.append(i < kLobbyFiltersOn);
}
void Profile::reset() {
    clearSaveName();
    name.assign("globals.newplayer");
    displayName.assign("");
    hasVoice = 1;
    difficulty = selectedDifficulty = 1;
    newProgress();
    selectedMission.assign("");
    for (Names* names : {&unlocks, &newUnlocks, &seenUnlocks}) names->clear();
    // the exe empties the achievements here already (7FDCEB) and again below, and checks the range of the bonus names (first <= last,
    // else _invalid_parameter_noinfo: the game ends) before it erases it (7FDD16): a made-up tree or vector stops it before any name is freed
    achievements.clear();
    if (bonusNames.first.address > bonusNames.last.address) call(exe::fn::crt::invalidParameter, 0);
    bonusNames.clear();
    checkpoints.clear();
    japaneseNoseArt = alliedNoseArt = 1;
    achievements.clear();
    valueOf(achievements, "RANK") = 1;
    seenHints.clear();
    useDefaultFilters();
    onlineScore = -1;
    dropRateDC = dropRateTC = 0;
    unknownCC.clear();
    unknownD8 = unknownDC = 0;
    u8* settings = &game::global<u8>(exe::var::settingsObject);
    call(exe::fn::mission::resetControls, settings);
    call(exe::fn::mission::resetGameSettings, settings);
}

// ---- names
void Profile::showName() const {
    constexpr size_t kLongest = sizeof(Game::onlineName) - 1;
    const auto prefix = (displayName.isEmpty() ? name : displayName).view().substr(0, kLongest);
    const auto shown = prefix.substr(0, prefix.find('\0'));
    std::memcpy((*owners::game<Ref<Game>>().get()).onlineName, shown.data(), shown.size());
    (*owners::game<Ref<Game>>().get()).onlineName[shown.size()] = 0;
}
void Profile::setName(const String& to) { name.assign(to.view()); showName(); }
void Profile::setDisplayName(const String& to) { displayName.assign(to.view()); showName(); }

bool Profile::hasNewUnlock() const {
    for (const String& unlock : newUnlocks) if (unlocks.find(unlock, NameOrder()) == unlocks.endNode()) return true;
    return false;
}
void Profile::addBonus(const String& bonus, const String& title, const String& text, const String& picture) {
    for (const String& known : bonusNames) if (game::sameName(known, bonus)) return;
    bonusNames.append(bonus);
    newBonuses.append({title, text, picture, 0});
}
// map[mission] of the game (7FBED0): found by lower_bound; a new one is made as a pair with its own copy of the name (7F8FA0), put in next to
// that place and the pair is ended (fault sim 7FC2C0 case 1207: insert() found nothing on a tree whose root says end, the exe finds the last one)
static Checkpoint& checkpointInTree(Tree<NamedCheckpoint>& checkpoints, const String& mission) {
    return checkpoints.findOrInsert(mission, NamedCheckpointOrder(), [&mission] {
        NamedCheckpoint fresh{{}, {0, -1, -1, {}}};
        fresh.mission.construct(mission.view());
        fresh.checkpoint.unlockName.construct();
        return fresh;
    })->value.checkpoint;
}
Checkpoint& Profile::checkpointOf(const String& mission) { return checkpointInTree(checkpoints, mission); }
void Profile::setCheckpoint(const String& mission, const Checkpoint& to) {
    Checkpoint& checkpoint = checkpointOf(mission);
    checkpoint.difficulty = to.difficulty;
    checkpoint.unlockFrom = to.unlockFrom;
    checkpoint.unlockTo = to.unlockTo;
    checkpoint.unlockName.assign(to.unlockName);                         // 7FC309: resize to its length, copy that many bytes (also when the text is unset)
}
void Profile::eraseCheckpoint(const String& mission) {
    auto* node = checkpoints.find(mission, NamedCheckpointOrder());
    if (node != checkpoints.endNode()) checkpoints.erase(node);
}

namespace {
void eraseCheckpoint(Profile* profile, const String* mission) { profile->eraseCheckpoint(*mission); }
Checkpoint* checkpointIn(Tree<NamedCheckpoint>* checkpoints, const String* mission) { return &checkpointInTree(*checkpoints, *mission); }
void setCheckpoint(Profile* profile, const String* mission, Checkpoint& to) {            // the name in it now belongs to the function
    profile->setCheckpoint(*mission, to);
    to.unlockName.destroy();
}
Checkpoint* copyCheckpoint(Profile* profile, Checkpoint* to, const String* mission) {
    const Checkpoint& from = profile->checkpointOf(*mission);
    *to = from;
    to->unlockName.construct(from.unlockName.view());
    return to;
}
x32::Rep rows[] = {
    {0x7FEE20, "mission_profile", "Profile::construct", GAME_METHOD(&Profile::construct)},
    {0x7FD8A0, "mission_profile", "Profile::destruct", GAME_METHOD(&Profile::destruct)},
    {0x7FEFC0, "mission_profile", "Profile::destructAndDelete", GAME_METHOD(&Profile::destructAndDelete)},
    {0x7FDB20, "mission_profile", "Profile::reset", GAME_METHOD(&Profile::reset)},
    {0x7F9290, "mission_profile", "Profile::setName", GAME_METHOD(&Profile::setName)},
    {0x7F9340, "mission_profile", "Profile::setDisplayName", GAME_METHOD(&Profile::setDisplayName)},
    {0x7F8CA0, "mission_profile", "Profile::hasSaveName", GAME_METHOD(&Profile::hasSaveName)},
    {0x7F8F00, "mission_profile", "Profile::clearSaveName", GAME_METHOD(&Profile::clearSaveName)},
    {0x7F93F0, "mission_profile", "Profile::hasNewUnlock", GAME_METHOD(&Profile::hasNewUnlock)},
    {0x7FCBC0, "mission_profile", "Profile::addBonus", GAME_METHOD(&Profile::addBonus)},
    {0x7FBED0, "mission_profile", "checkpointIn", GAME_MEMBER(checkpointIn)},
    {0x7FC2C0, "mission_profile", "setCheckpoint", GAME_MEMBER(setCheckpoint)},
    {0x7FBE10, "mission_profile", "eraseCheckpoint", GAME_MEMBER(eraseCheckpoint)},
    {0x7FC490, "mission_profile", "copyCheckpoint", GAME_MEMBER(copyCheckpoint)},
};
extern "C" const x32::Fn k3a_007F8CA0 = GAME_METHOD(&Profile::hasSaveName); extern "C" void k3_007F8CA0(x32::Cpu& c) { k3a_007F8CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F9290 = GAME_METHOD(&Profile::setName); extern "C" void k3_007F9290(x32::Cpu& c) { k3a_007F9290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F9340 = GAME_METHOD(&Profile::setDisplayName); extern "C" void k3_007F9340(x32::Cpu& c) { k3a_007F9340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F93F0 = GAME_METHOD(&Profile::hasNewUnlock); extern "C" void k3_007F93F0(x32::Cpu& c) { k3a_007F93F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007FBED0 = GAME_MEMBER(checkpointIn); extern "C" void k3_007FBED0(x32::Cpu& c) { k3a_007FBED0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007FC490 = GAME_MEMBER(copyCheckpoint); extern "C" void k3_007FC490(x32::Cpu& c) { k3a_007FC490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007FDB20 = GAME_METHOD(&Profile::reset); extern "C" void k3_007FDB20(x32::Cpu& c) { k3a_007FDB20(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
