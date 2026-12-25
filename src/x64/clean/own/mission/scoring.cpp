// scoring.cpp - the scores while the mission runs: what Lua scripts and units report for each player.
#include "../shared/owners.h"
#include "scoring.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace mission {
namespace {
enum { kOnlineDifficulty = 2 };
s32 difficultyNow() { return (*owners::game<Ref<Game>>().get()).sessionMode == kAlone ? (*owners::game<Ref<Game>>().get()).difficulty : kOnlineDifficulty; }
// globals.lua gives each difficulty a factor for the points
float scoreFactor() {
    constexpr int kFactors = 44;
    const auto& factors = *reinterpret_cast<const Vector<float>*>(call<u8*>(exe::fn::score::settings, 0) + kFactors);
    const s32 difficulty = difficultyNow();
    return difficulty >= 0 && difficulty < factors.size() ? factors[difficulty] : 1.0f;
}
void showScoresAgain() { (*owners::view<Ref<Hud>>().get()).scores->isFresh = 0; }
float now() { return game::global<float>(exe::var::gameTime); }
bool isPlayer(u32 player) { return player < kPlayerCount; }
}  // namespace

void Scoring::setCompleted(u32 player, bool completed) {
    if (!isPlayer(player)) return;                                          // the number comes from the mission script in a network game
    ScoreRecord& record = records[player];
    if (!record.isCompleted() && completed) record.completionTime = now();
    record.completed = completed;
    for (UnitLink* link = (*owners::game<Ref<Game>>().get()).world->units.get(); link; link = link->next.get())
        if (link->unit && isPlayer(link->unit->player)) call(exe::fn::mission::notifyUnit, link->unit.get());
}

void Scoring::setMissionScore(u32 player, const String& name, s32 points) {
    if (!isPlayer(player)) return;
    showScoresAgain();
    valueOf(records[player].missionScores, name) = static_cast<s32>(static_cast<float>(points) * scoreFactor());
}
void Scoring::addMissionScore(u32 player, const String& name, s32 points) {
    if (!isPlayer(player)) return;
    showScoresAgain();
    s32& score = valueOf(records[player].missionScores, name);
    score = static_cast<s32>(static_cast<float>(points) * scoreFactor() + static_cast<float>(score));
}
void Scoring::setActionScore(u32 player, const String& name, s32 points) { if (!isPlayer(player)) return; showScoresAgain(); valueOf(records[player].actionScores, name) = points; }
void Scoring::addActionScore(u32 player, const String& name, s32 points) { if (!isPlayer(player)) return; showScoresAgain(); valueOf(records[player].actionScores, name) += points; }
void Scoring::setCommandScore(u32 player, const String& name, s32 points) { if (!isPlayer(player)) return; showScoresAgain(); valueOf(records[player].commandScores, name) = points; }
void Scoring::addCommandScore(u32 player, const String& name, s32 points) { if (!isPlayer(player)) return; showScoresAgain(); valueOf(records[player].commandScores, name) += points; }
void Scoring::setMissionMedal(u32 player, const String& name, u8 medal) { if (isPlayer(player)) valueOf(records[player].missionMedals, name) = medal; }

void Scoring::addLoss(s32 party, const String& name, s32 count) {
    if (party != 0 && party != 1) return;
    for (ScoreRecord& record : records) valueOf(party == 0 ? record.alliedLosses : record.japaneseLosses, name) += count;
}

// ---- what units report
void Scoring::countSpawn(u32 player, Unit* unit, bool second) {
    if (isPlayer(player)) ++valueOf(second ? records[player].spawnedUnits2 : records[player].spawnedUnits, unit->category());
}
void Scoring::countOwnerEvent(Unit* unit) {
    if (isPlayer(unit->player)) ++valueOf(records[unit->player].unitsE4, unit->category());
}
// a unit that its player threw at the enemy; each one counts once
void Scoring::countSuicide(Unit* unit, u32) {
    constexpr s32 kNotCounted = 12;
    if ((*owners::game<Ref<Game>>().get()).sessionMode == kClient || unit->category() == kNotCounted || !isPlayer(unit->lastPlayer)) return;
    ScoreRecord& record = records[unit->lastPlayer];
    if (std::find(record.units12C.begin(), record.units12C.end(), unit->number) != record.units12C.end()) return;
    record.units12C.append(unit->number);
    ++valueOf(record.suicides, unit->category());
}
void Scoring::addUsage(u32 player, Unit* unit, float seconds) {
    if ((*owners::game<Ref<Game>>().get()).sessionMode != kClient) valueOf(records[player].unitUsage, unit->category()) += seconds;
}
void Scoring::recordDropInterval(u32 player, Unit* unit, float seconds) {
    struct Order { bool operator()(const UnitTime& a, const UnitTime& b) const { return a.unit < b.unit; } };
    if (isPlayer(player)) records[player].dropIntervals.insertEqual({unit->number, 0, static_cast<float>(static_cast<s32>(seconds))}, Order());    // a multiset (insert 90D9D0): every drop is kept
}
void Scoring::grantSupportAward(u32 player) {
    const OwnedString award("GA_AE");
    if (!hasAward(player, award)) grant(player, award, 1);
}

// ---- start of a mission
void Scoring::clear() {
    for (ScoreRecord& record : records) record.clear();
    ignoresOwnLosses = 0;
    countedUnits.clear();
}
void Scoring::startMission() {
    finalScoringFunction.assign("");
    clear();
    for (s32 i = 0; i < kPlayerCount; ++i) {
        records[i].usedSlot = i;
        records[i].difficulty = difficultyNow();
        unknown14B0[i] = 0;
    }
    call(exe::fn::mission::resetOnlineStatistics, game::global<Ref<void>>(exe::var::networkSession).get());
    localPlayer = (*owners::game<Ref<Game>>().get()).sessionMode == kAlone ? 0 : (*owners::game<Ref<Game>>().get()).localPlayer;
    unknown1494 = interval14AC;
    unknown149C = interval14A8;
    playTimeRuns = unknown14A5 = 0;
    unknown1498 = 1;
    playTime = 0;
    call(exe::fn::mission::syncProfileCounters, this);
}

namespace {
// these texts come as a copy that now belongs to the function
void setConditionText(ScoreRecord* record, String& text) { record->conditionText.assign(text.view()); text.destroy(); }
void setVictoryText(ScoreRecord* record, String& text) { record->victoryText.assign(text.view()); text.destroy(); }
void setText264(ScoreRecord* record, String& text) { record->text264.assign(text.view()); text.destroy(); }

x32::Rep rows[] = {
    {0x906460, "mission_scoring", "Scoring::setCompleted", GAME_METHOD(&Scoring::setCompleted)},
    {0x905340, "mission_scoring", "Scoring::setPlayTimeRunning", GAME_METHOD(&Scoring::setPlayTimeRunning)},
    {0x905350, "mission_scoring", "Scoring::setRanking", GAME_METHOD(&Scoring::setRanking)},
    {0x90BDA0, "mission_scoring", "setConditionText", GAME_MEMBER(setConditionText)},
    {0x90BE30, "mission_scoring", "setVictoryText", GAME_MEMBER(setVictoryText)},
    {0x90BEC0, "mission_scoring", "setText264", GAME_MEMBER(setText264)},
    {0x90BFC0, "mission_scoring", "Scoring::setFinalScoringFunction", GAME_METHOD(&Scoring::setFinalScoringFunction)},
    {0x9103F0, "mission_scoring", "Scoring::setMissionScore", GAME_METHOD(&Scoring::setMissionScore)},
    {0x910480, "mission_scoring", "Scoring::addMissionScore", GAME_METHOD(&Scoring::addMissionScore)},
    {0x90F110, "mission_scoring", "Scoring::setActionScore", GAME_METHOD(&Scoring::setActionScore)},
    {0x90F140, "mission_scoring", "Scoring::addActionScore", GAME_METHOD(&Scoring::addActionScore)},
    {0x90F230, "mission_scoring", "Scoring::setCommandScore", GAME_METHOD(&Scoring::setCommandScore)},
    {0x90F260, "mission_scoring", "Scoring::addCommandScore", GAME_METHOD(&Scoring::addCommandScore)},
    {0x90F0E0, "mission_scoring", "Scoring::setMissionMedal", GAME_METHOD(&Scoring::setMissionMedal)},
    {0x90C790, "mission_scoring", "Scoring::missionScore", GAME_METHOD(&Scoring::missionScore)},
    {0x90C800, "mission_scoring", "Scoring::actionScore", GAME_METHOD(&Scoring::actionScore)},
    {0x90C950, "mission_scoring", "Scoring::commandScore", GAME_METHOD(&Scoring::commandScore)},
    {0x90C740, "mission_scoring", "Scoring::hasAward", GAME_METHOD(&Scoring::hasAward)},
    {0x90ED90, "mission_scoring", "Scoring::addLoss", GAME_METHOD(&Scoring::addLoss)},
    {0x90EB80, "mission_scoring", "Scoring::countSpawn", GAME_METHOD(&Scoring::countSpawn)},
    {0x90EBF0, "mission_scoring", "Scoring::countOwnerEvent", GAME_METHOD(&Scoring::countOwnerEvent)},
    {0x90EC40, "mission_scoring", "Scoring::countSuicide", GAME_METHOD(&Scoring::countSuicide)},
    {0x90ED40, "mission_scoring", "Scoring::addUsage", GAME_METHOD(&Scoring::addUsage)},
    {0x90E670, "mission_scoring", "Scoring::recordDropInterval", GAME_METHOD(&Scoring::recordDropInterval)},
    {0x90F5A0, "mission_scoring", "Scoring::grantSupportAward", GAME_METHOD(&Scoring::grantSupportAward)},
    {0x916980, "mission_scoring", "Scoring::clear", GAME_METHOD(&Scoring::clear)},
    {0x91C560, "mission_scoring", "Scoring::startMission", GAME_METHOD(&Scoring::startMission)},
};
extern "C" const x32::Fn k3a_0090BDA0 = GAME_MEMBER(setConditionText); extern "C" void k3_0090BDA0(x32::Cpu& c) { k3a_0090BDA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0090E670 = GAME_METHOD(&Scoring::recordDropInterval); extern "C" void k3_0090E670(x32::Cpu& c) { k3a_0090E670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00916980 = GAME_METHOD(&Scoring::clear); extern "C" void k3_00916980(x32::Cpu& c) { k3a_00916980(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
