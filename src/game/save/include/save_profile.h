// save_profile.h - what is inside quick, player and game as plain C++ data. Read from and written to the tables of save_files.h, in the order and
// with the left-out values of the game's own writers (exe: Options 0x8D64A0 / 0x8D6DC0, PlayerProfile 0x7F9540 / 0x7FDF00, Score 0x90CB40 /
// 0x920000, mission record 0x908A30 / 0x916A00, key bindings 0x6A51C0 / 0x6ABA50, checkpoints 0x438020 / 0x4374F0).
#pragma once
#include <array>
#include <optional>
#include "save_files.h"

namespace save {

template <class T> using Named = std::vector<std::pair<std::string, T>>;   // a table with names, in file order

// ---- quick ------------------------------------------------------------------------------------------------------------------------
struct KeyBinding { int deviceType = -1, deviceIndex = 0, key = 0; bool slider = false, reverse = false; };
struct ControlSet {
    Named<std::array<std::optional<KeyBinding>, 2>> actions;   // first and second key of each action; none = not bound
    Named<float> sensitivity;
};
struct QuickOptions {
    bool imperial = true, subtitle = false;
    int hints = 2;
    bool cameraShake = true, targetIndicator = true;
    float masterVolume = 1, musicVolume = 1, effectsVolume = 1, speechVolume = 1;
    bool rumbleOff = false, swapSticks = false, invertCameraY = true, invertPlaneY = true, swapMapSticks = false;
    Named<ControlSet> controls;
    bool hardwareReported = false, waterDrops = true;
    int oldFilmEffect = 1;
    bool motionBlur = true;
    float gamma = 0, markerAlpha = 0;
    bool xboxCompatibility = false, showSafeArea = false, cockpitMode = true;
    std::string clanText;
    std::vector<std::string> downloadedContent;
};

// ---- player -----------------------------------------------------------------------------------------------------------------------
using Counts = Named<int>;                                     // category, unit class or target name -> number
struct PartyTotal { int completed = 0, score = 0; };
struct ObjectivePoints { std::string player; int points = 0; };   // one player per objective ("" alone): the game keeps no more
struct CheckpointUse { int repair = 0, formation = 0, shipVsShip = 0, islandCapture = 0; };
struct MissionRecord {
    float playTime = 0;
    int completed = 0, ranking = 0;                            // completed: how often
    float completionTime = 0;
    int difficulty = 0;
    std::array<PartyTotal, 3> totals{};
    int winnerMode = 0;
    int mission = 0, action = 0, ship = 0, plane = 0, command = 0, badge = 0, total = 0;             // points
    Counts missionPoints, actionPoints, planePoints, shipPoints, commandPoints, actionMedals, missionMedals;
    Named<Named<Counts>> playerKills, playerDamage, partyKills, partyDamage;   // kills: party, own category, target; damage: own category, party, target
    Named<Counts> unitsLeft;                                   // party, category
    Counts suicides;
    Named<float> unitUse;                                      // category, seconds
    int alliedParty = 0, japaneseParty = 0;
    Counts alliedLosses, japaneseLosses;                       // unit class
    Named<ObjectivePoints> alliedPrimary, alliedSecondary, alliedHidden, japanesePrimary, japaneseSecondary, japaneseHidden;
    float mapUse = 0;
    int usedSlot = 0;
    std::optional<CheckpointUse> checkpoint;                   // the game writes this block but never finds it again ("ChackPointData")
};
struct MissionScore { MissionRecord sum; int count = 0; };
struct LobbyFilters { int playerCount = 0, freeSlots = 0, latency = 0; std::vector<bool> flags; };
struct PlayerProfile {
    std::string name;
    int version = 0;
    bool voice = false;
    int difficulty = 0, selectedDifficulty = 0, japaneseNoseArt = 1, alliedNoseArt = 1;
    int dropRateTC = 0, dropRateDC = 0;                        // missions started / missions left early
    std::string selectedMission;
    std::vector<std::string> bonus, unlocks, seenUnlocks, seenHints;   // unlocks: also the medals, <mission>_gold / _silver / _bronze
    std::optional<LobbyFilters> lobby;
    Counts achievements;
    Counts bestScores, multiScores;
    Named<MissionScore> missions;
};

// ---- game -------------------------------------------------------------------------------------------------------------------------
struct Checkpoint {
    int difficulty = 0, unlockFrom = -1, unlockTo = -1;
    std::string unlockName;
    float playTime = 0;
    Value data;                                                // the table of the mission script
};
using Checkpoints = Named<Checkpoint>;

// false + err = the file is about something else. A missing value gets the game's default, an unknown one is dropped.
bool ReadQuick(const LuaText& doc, QuickOptions& out, std::string& err);
bool ReadPlayer(const LuaText& doc, PlayerProfile& out, std::string& err);
bool ReadGame(const LuaText& doc, Checkpoints& out, std::string& err);
LuaText WriteQuick(const QuickOptions& q);
LuaText WritePlayer(const PlayerProfile& p);
LuaText WriteGame(const Checkpoints& c);
// Text -> data -> text. The same text again = nothing in it is unknown to us. `about` = one line on the content
bool RebuildTyped(FileKind k, std::string_view text, std::string& again, std::string& about, std::string& err);

}  // namespace save
