// scoring.h - the scores of the mission that runs, one record for each player, and the rules that fill them.
#pragma once
#include "../shared/owners.h"
#include "score_record.h"

namespace mission {
// a medal, badge or achievement as scoring.lua describes it
struct Award {
    String title;
    s32 id;
    String description, picture, sound;
    u8 isRepeated, unknown25[3];
    String unlockKind;
    List<s32> unlocks;
    s32 points, consoleId;
    Vector<s32> limits;
};
static_assert(sizeof(Award) == 0x54);
AT(Award, isRepeated, 0x24); AT(Award, points, 0x3C); AT(Award, limits, 0x44);
const Award& awardOf(const String& name);
s32 limitOf(const Award& award, s32 index = 0);                           // a limit that is missing is never reached
s32 limitOf(const char* award, s32 index = 0);
bool isBadge(const String& name);                                         // BU.., BW.., BM.., BO..; the others are achievements of the profile

// a shell, bomb, torpedo or rocket that hits, or a unit that rams
struct Shot {
    struct Kind { u32 unknown00[2]; s32 weapon; };
    u32 unknown00;
    Ref<Kind> kind;
    u32 unknown08[3];
    s32 category, side;                                                   // of the unit that fired it
    u32 player;
    u8 isCounted, isFailureCounted;                                       // one shot scores once, also when it hits several parts
    u8 unknown22[0xAC - 0x22];
    Ref<Unit> shooter;
};
AT(Shot, category, 0x14); AT(Shot, isCounted, 0x20); AT(Shot, shooter, 0xAC);
struct Hit {
    u32 unknown00;
    Ref<Unit> source;                                                     // the thing that hit
    u8 unknown08[0x24];
    u8 extraDamage, unknown2D[0x1B];
    float damage, damage2, damage3;                                       // ? by kind of effect
};
AT(Hit, extraDamage, 0x2C); AT(Hit, damage, 0x48);

struct Scoring {
    u32 table;
    ScoreRecord records[kPlayerCount];
    s32 localPlayer;                                                      // ?
    Tree<Keyed<float>> suicidePoints;                                     // by category
    u8 unknown1434[0x1470 - 0x1434];
    float longUnitTime;                                                   // of badge BO_CV
    u8 unknown1474[8];
    String finalScoringFunction;                                          // Lua function that is called at the end
    u8 ignoresOwnLosses, unknown1485[3];
    Tree<Ref<Unit>> countedUnits;
    float unknown1494;
    u8 unknown1498, unknown1499[3];
    float unknown149C, playTime;                                          // seconds, also kept in a checkpoint
    u8 playTimeRuns, unknown14A5, unknown14A6[2];
    float interval14A8, interval14AC;
    u8 unknown14B0[kPlayerCount];

    void setCompleted(u32 player, bool completed);
    void setRanking(u32 player, s32 ranking) { if (player < kPlayerCount) records[player].ranking = ranking; }
    bool setPlayTimeRunning(bool runs) { playTimeRuns = runs; return runs; }                                               // the script function 0x8B8906 reads the answer
    void setFinalScoringFunction(const String& name) { finalScoringFunction.assign(name.view()); }
    void setMissionScore(u32 player, const String& name, s32 points);     // times the factor of the difficulty
    void addMissionScore(u32 player, const String& name, s32 points);
    void setActionScore(u32 player, const String& name, s32 points);
    void addActionScore(u32 player, const String& name, s32 points);
    void setCommandScore(u32 player, const String& name, s32 points);
    void addCommandScore(u32 player, const String& name, s32 points);
    void setMissionMedal(u32 player, const String& name, u8 medal);
    s32 missionScore(u32 player, const String& name) const { return player < kPlayerCount ? valueOrZero(records[player].missionScores, name) : 0; }
    s32 actionScore(u32 player, const String& name) const { return player < kPlayerCount ? valueOrZero(records[player].actionScores, name) : 0; }
    s32 commandScore(u32 player, const String& name) const { return player < kPlayerCount ? valueOrZero(records[player].commandScores, name) : 0; }
    u32 hasAward(u32 player, const String& name) const { return has(records[player].awards, name); }
    void addLoss(s32 party, const String& name, s32 count);
    void countSpawn(u32 player, Unit* unit, bool second);
    void countOwnerEvent(Unit* unit);
    void countSuicide(Unit* unit, u32 unused);
    void addUsage(u32 player, Unit* unit, float seconds);
    void recordDropInterval(u32 player, Unit* unit, float seconds);
    void recordKill(Unit* victim);
    void recordHit(Unit* victim, const Hit* hit);
    void recordFailure(Unit* victim, const Hit* hit, s32 component);
    void clear();
    void startMission();
    void grantSupportAward(u32 player);
    void grant(u32 player, const String& name, s32 value) { call(exe::fn::mission::grantAward, this, {player, &name, value, 0}); }
};
AT(Scoring, records, 4); AT(Scoring, suicidePoints, 0x1428); AT(Scoring, longUnitTime, 0x1470); AT(Scoring, finalScoringFunction, 0x147C); AT(Scoring, ignoresOwnLosses, 0x1484);
AT(Scoring, countedUnits, 0x1488); AT(Scoring, playTimeRuns, 0x14A4);
inline Scoring& scoring() { return *(*owners::game<Ref<Game>>().get()).scoring.get(); }
}  // namespace mission
