// profile.h - what is kept for a player between two games: name, progress, medals, unlocked things, options of the lobby.
#pragma once
#include "../shared/owners.h"
#include "mission_progress.h"

namespace mission {
using Names = Tree<String>;                                               // a set, compared without case
using game::NameOrder;
struct Bonus { String title, text, picture; s32 unknown18; };             // ? order of the texts
// where a saved mission goes on
struct Checkpoint { s32 difficulty, unlockFrom, unlockTo; String unlockName; };         // a class of ships or planes that the player unlocked before: its place and what stands there
struct NamedCheckpoint { String mission; Checkpoint checkpoint; };
struct NamedCheckpointOrder {
    static const String& name(const NamedCheckpoint& item) { return item.mission; }
    static const String& name(const String& name) { return name; }
    template <class A, class B> bool operator()(const A& a, const B& b) const { return game::compareNames(name(a), name(b)) < 0; }
};

struct Profile {
    enum { kVersion = 2, kLobbyFilters = 9, kLobbyFiltersOn = 5, kMostHints = 1000 };
    u32 table, unknown04;
    List<String> seenHints;
    List<u8> lobbyFilters;
    s32 filterPlayers, filterFreeSlots, filterLatency, filterCount;
    s32 onlineScore;
    String saveName, name;
    u8 unknown44[0xC];
    String displayName;                                                   // instead of the name, when there is one
    u8 unknown58;
    u8 hasVoice, unknown5A[2];
    s32 difficulty, selectedDifficulty;
    Ref<MissionProgress> progress;
    String selectedMission;
    Names unlocks, newUnlocks, seenUnlocks;
    Tree<NamedCheckpoint> checkpoints;
    NamedNumbers achievements;
    Vector<String> bonusNames;
    Vector<Bonus> newBonuses;
    List<String> unknownCC;
    s32 unknownD8, unknownDC;
    s32 japaneseNoseArt, alliedNoseArt;
    s32 version;
    s32 dropRateTC, dropRateDC;

    Profile* construct();
    void destruct();
    Profile* destructAndDelete(u32 isOnHeap);
    void reset();                                                         // as for a new player
    void write(const Archive& archive);
    void read(const Archive& archive);

    void setName(const String& to);
    void setDisplayName(const String& to);
    bool hasSaveName() const { return !saveName.isEmpty(); }
    void clearSaveName() { saveName.assign(""); }
    bool hasNewUnlock() const;                                            // one that is not among the unlocked things yet
    void addBonus(const String& bonus, const String& title, const String& text, const String& picture);
    Checkpoint& checkpointOf(const String& mission);
    void setCheckpoint(const String& mission, const Checkpoint& to);
    void eraseCheckpoint(const String& mission);

    // the storage works in the background; whenDone = function of the game, or 0
    void requestRead(const String& fileName, u32 whenDone);
    void requestWrite(const String& fileName, u32 whenDone, bool always);
    void requestWriteAgain(bool withCheckpoint, u32 whenDone);
private:
    void useDefaultFilters();
    void readFilters(const Archive& archive);
    void readAchievements(const Archive& archive);
    void newProgress();
    void showName() const;
};
AT(Profile, saveName, 0x34); AT(Profile, displayName, 0x50); AT(Profile, hasVoice, 0x59); AT(Profile, progress, 0x64); AT(Profile, unlocks, 0x70); AT(Profile, checkpoints, 0x94);
AT(Profile, bonusNames, 0xAC); AT(Profile, newBonuses, 0xBC); AT(Profile, japaneseNoseArt, 0xE0); AT(Profile, dropRateDC, 0xF0);
inline Profile& profile() { return *reinterpret_cast<Profile*>(reinterpret_cast<u8*>(&(*owners::game<Ref<Game>>().get())) + 0x650); }
}  // namespace mission

namespace game {
template <> struct Element<mission::NamedCheckpoint> {
    static void copy(mission::NamedCheckpoint& to, const mission::NamedCheckpoint& from) {
        to = from;
        to.mission.construct(from.mission.view());
        to.checkpoint.unlockName.construct(from.checkpoint.unlockName.view());
    }
    static void end(mission::NamedCheckpoint& item) { item.checkpoint.unlockName.destroy(); item.mission.destroy(); }
};
template <> struct Element<mission::Bonus> {
    static void copy(mission::Bonus& to, const mission::Bonus& from) {
        to.title.construct(from.title.view());
        to.text.construct(from.text.view());
        to.picture.construct(from.picture.view());
        to.unknown18 = from.unknown18;
    }
    static void end(mission::Bonus& item) { item.picture.destroy(); item.text.destroy(); item.title.destroy(); }
};
}  // namespace game
