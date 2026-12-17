// achievements.cpp - the achievements of a player that are counted from the fights of a whole mission.
#include "scoring.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <algorithm>
#include <map>
#include <vector>

namespace mission { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace mission {
namespace {
constexpr s32 kTorpedo = 10;
bool isOneOf(s32 value, std::initializer_list<s32> wanted) { return std::find(wanted.begin(), wanted.end(), value) != wanted.end(); }
constexpr std::initializer_list<s32> kWarships = {0, 1, 3, 4}, kBigWarships = {0, 3, 4}, kPlanes = {7, 8, 9, 10};             // ? categories of units

struct SeriesOfAttacker {
    std::map<u32, std::vector<float>> planeKills;                         // by number of the attacker: when it shot down planes
    std::map<u32, s32> torpedoHits;
};
void countStory(NamedNumbers& counts, const HitStory& story, s32 player, SeriesOfAttacker& series) {
    const s32 attacker = story.attackerCategory, victim = story.victimCategory;
    const bool isKiller = story.killer == player;
    const s32 shortFight = limitOf("RUA_CU");
    if (attacker == 4 && isKiller && isOneOf(victim, kWarships) && story.isKillCredited && story.seconds < static_cast<float>(shortFight)) valueOf(counts, "RUA_CU") = shortFight + 1;
    if (attacker == 13 && isKiller && victim == 3) ++valueOf(counts, "RUA_SU");
    if (attacker == 10 && isOneOf(victim, kPlanes) && story.player == story.killer) series.planeKills[story.attacker()].push_back(story.lastHit);
    if (attacker == 9 && story.attacker() != 0) series.torpedoHits[story.attacker()] += story.torpedoHits;
    if (attacker == 13 && victim == 13 && story.deadlyWeapon == kTorpedo) valueOf(counts, "GA_SH") = 1;
    if (attacker == 3 && victim == 0 && story.damage > story.health && story.player == story.killer) ++valueOf(counts, "GA_DB");
    const bool isGiantKiller = isOneOf(attacker, {2, 6}) ? isOneOf(victim, kWarships) : attacker == 1 ? isOneOf(victim, kBigWarships) : attacker == 4 && isOneOf(victim, {0, 3});
    if (isKiller && isGiantKiller) valueOf(counts, "GA_AO") = 1;
}
// many planes shot down by the same one within a short time
bool hasQuickSeries(std::vector<float> times, size_t wanted, float longest) {
    std::sort(times.begin(), times.end());
    for (size_t first = 0; first + wanted <= times.size(); ++first) if (times[first + wanted - 1] - times[first] <= longest) return true;
    return false;
}
// a unit of the list that lived on for some seconds; those that are gone leave the list
bool hasSurvivor(Vector<UnitTime>& units) {
    constexpr float kLongEnough = 5;
    const float now = game::global<float>(exe::var::gameTime);
    UnitTime* kept = units.begin();
    bool isFound = false;
    for (const UnitTime& item : units) {
        const Unit* unit = unitOf(item.unit);
        if (!unit || !unit->isSeen()) continue;
        *kept++ = item;
        if (now - item.time > kLongEnough) isFound = true;
    }
    setRef(units.last, kept);
    return isFound;
}
}  // namespace

void ScoreRecord::countAchievements() {
    achievementCounts.clear();
    SeriesOfAttacker series;
    for (const HitStory& story : hitStories) if (!story.isNoEnemy) countStory(achievementCounts, story, usedSlot, series);

    Scoring& all = scoring();
    const u32 player = static_cast<u32>(usedSlot);
    const OwnedString survivor("GA_PL");
    if (!all.hasAward(player, survivor) && hasSurvivor(units14C)) {
        all.grant(player, survivor, 1);
        units14C.clear();
    }
    const s32 quickKills = limitOf("RUA_FU"), torpedoHits = limitOf("RUA_TBU");
    for (const auto& [attacker, times] : series.planeKills)
        if (quickKills > 0 && hasQuickSeries(times, static_cast<size_t>(quickKills), static_cast<float>(limitOf("RUA_FU", 1)))) valueOf(achievementCounts, "RUA_FU") = quickKills;
    for (const auto& [attacker, hits] : series.torpedoHits) if (hits >= torpedoHits) valueOf(achievementCounts, "RUA_TBU") = torpedoHits;

    for (const NamedNumber& item : achievementCounts)
        if (item.value >= limitOf(awardOf(item.name), 0) && !has(awards, item.name)) all.grant(player, item.name, item.value);
}

namespace {
x32::Rep rows[] = {
    {0x912A60, "mission_achievements", "ScoreRecord::countAchievements", GAME_METHOD(&ScoreRecord::countAchievements)},
};
extern "C" const x32::Fn k3a_00912A60 = GAME_METHOD(&ScoreRecord::countAchievements); extern "C" void k3_00912A60(x32::Cpu& c) { k3a_00912A60(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
