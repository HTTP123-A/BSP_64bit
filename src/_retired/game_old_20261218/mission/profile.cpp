// profile.cpp - a profile in memory: empty, new, gone, and the small questions about it. Reading and writing: profile_archive.cpp.
#include "profile.h"

namespace mission {
Profile* Profile::construct() {
    table = calls::kProfileTable;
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
    table = calls::kProfileTable;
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
    u8* settings = &game::global<u8>(calls::kSettings);
    call(calls::kResetControls, settings);
    call(calls::kResetGameSettings, settings);
}

// ---- names
void Profile::showName() const {
    constexpr size_t kLongest = sizeof(Game::onlineName) - 1;
    const std::string_view shown = (displayName.isEmpty() ? name : displayName).view().substr(0, kLongest);
    std::memcpy(theGame().onlineName, shown.data(), shown.size());
    theGame().onlineName[shown.size()] = 0;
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
Checkpoint& Profile::checkpointOf(const String& mission) { return checkpoints.insert({mission, {0, -1, -1, {}}}, NamedCheckpointOrder())->value.checkpoint; }
void Profile::setCheckpoint(const String& mission, const Checkpoint& to) {
    Checkpoint& checkpoint = checkpointOf(mission);
    checkpoint.difficulty = to.difficulty;
    checkpoint.unlockFrom = to.unlockFrom;
    checkpoint.unlockTo = to.unlockTo;
    checkpoint.unlockName.assign(to.unlockName.view());
}
void Profile::eraseCheckpoint(const String& mission) {
    auto* node = checkpoints.find(mission, NamedCheckpointOrder());
    if (node != checkpoints.endNode()) checkpoints.erase(node);
}

namespace {
void eraseCheckpoint(Profile* profile, const String* mission) { profile->eraseCheckpoint(*mission); }
Checkpoint* checkpointIn(Tree<NamedCheckpoint>* checkpoints, const String* mission) { return &checkpoints->insert({*mission, {0, -1, -1, {}}}, NamedCheckpointOrder())->value.checkpoint; }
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
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
