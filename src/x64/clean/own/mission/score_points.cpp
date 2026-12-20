// score_points.cpp - from what happened to points: the totals by group, and the badges that are due.
#include "../shared/owners.h"
#include "scoring.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace mission {
const Award& awardOf(const String& name) { return *call<const Award*>(exe::fn::mission::findAward, owners::awards<Ref<u8>>().get() + 0x10, {&name}); }
s32 limitOf(const Award& award, s32 index) { return index < award.limits.size() ? award.limits[index] : INT32_MAX; }
s32 limitOf(const char* award, s32 index) { return limitOf(awardOf(OwnedString(award)), index); }
bool isBadge(const String& name) {
    const std::string_view kind = name.view().substr(0, 2);
    return kind == "BU" || kind == "BW" || kind == "BM" || kind == "BO";
}

namespace {
enum Category { kFirstPlane = 7, kLastPlane = 12 };
bool isPlane(s32 category) { return category >= kFirstPlane && category <= kLastPlane; }
s32 sum(const NamedNumbers& map) {
    s32 total = 0;
    for (const NamedNumber& item : map) total += item.value;
    return total;
}
// calls action(category hit, party, own category, damage or number) for every entry
template <class ACTION> void forEach(const Counts3& map, ACTION action) {
    for (const auto& outer : map) for (const auto& middle : outer.value) for (const auto& inner : middle.value) action(outer.key, middle.key, inner.key, inner.value);
}
s32 damagePoints(const ScoreRecord& record, s32 victim, s32 party, s32 own, s32 damage) {
    return call<s32>(exe::fn::mission::damagePoints, (*owners::game<Ref<Game>>().get()).scoring.get(), {victim, own, party, damage, record.difficulty, record.isMultiplayer});
}
s32 killPoints(const ScoreRecord& record, s32 party, s32 middle, s32 inner, s32 count) {
    return call<s32>(exe::fn::mission::killPoints, (*owners::game<Ref<Game>>().get()).scoring.get(), {party, middle, inner, static_cast<float>(count), record.difficulty, record.isMultiplayer});
}
}  // namespace

void ScoreRecord::countTotals() {
    missionTotal = actionTotal = shipTotal = planeTotal = commandTotal = badgeTotal = 0;
    // what the units of the player did without him counts for ships or planes, his own hits are action points
    forEach(partyDamages, [this](s32 victim, s32 party, s32 own, s32 damage) { (isPlane(victim) ? planeTotal : shipTotal) += damagePoints(*this, victim, party, own, damage); });
    forEach(playerDamages, [this](s32 victim, s32 party, s32 own, s32 damage) { actionTotal += damagePoints(*this, victim, party, own, damage); });
    forEach(playerKills, [this](s32 party, s32 middle, s32 inner, s32 count) { actionTotal += killPoints(*this, party, middle, inner, count); });
    forEach(partyKills, [this](s32 party, s32 middle, s32 inner, s32 count) { (isPlane(inner) ? planeTotal : shipTotal) += killPoints(*this, party, middle, inner, count); });
    for (const auto& item : suicides) planeTotal += call<s32>(exe::fn::mission::suicidePoints, (*owners::game<Ref<Game>>().get()).scoring.get(), {item.key, difficulty, ranking}) * item.value;

    if (completed) {
        if (mapUsage == 0) mapFreeWins = 1;
        if (playerKills.isEmpty() && playerDamages.isEmpty()) handsOffWins = 1;
    }
    missionTotal += sum(missionScores);
    actionTotal += sum(actionScores);
    shipTotal += sum(shipScores);
    planeTotal += sum(planeScores);
    commandTotal += sum(commandScores);
    for (const NamedNumber& award : awards) if (isBadge(award.name)) badgeTotal += std::max(awardOf(award.name).points, 0);
    total = missionTotal + actionTotal + shipTotal + planeTotal + commandTotal + badgeTotal;
}

void ScoreRecord::countBadges() {
    struct KillBadge { s32 category; const char* badge; };
    static constexpr KillBadge kKillBadges[] = {
        {1, "BU_DM"}, {2, "BU_PTM"}, {3, "BU_BM"}, {4, "BU_CM"}, {7, "BU_VLB"}, {8, "BU_VDB"}, {9, "BU_VTB"}, {10, "BU_FA"}, {11, "BU_VR"}, {13, "BU_SM"},
    };
    enum { kEnemy = 1 };
    badgeCounts.clear();
    for (const auto& party : playerKills) {
        if (party.key != kEnemy) continue;
        for (const auto& victims : party.value)
            for (const KillBadge& kill : kKillBadges)
                if (kill.category == victims.key) for (const auto& item : victims.value) valueOf(badgeCounts, kill.badge) += item.value;
    }
    for (const NamedNumber& item : weaponHits) valueOf(badgeCounts, item.name) = item.value;
    for (const UnitTime& drop : dropIntervals) if (drop.time > scoring().longUnitTime) ++valueOf(badgeCounts, "BO_CV");
    valueOf(badgeCounts, "BO_DCM") += repairs;
    const auto most = [](const Tree<Keyed<s32, u16>>& map) {
        s32 highest = 0;
        for (const auto& item : map) highest = std::max(highest, item.value);
        return highest;
    };
    valueOf(badgeCounts, "BO_KSS") = most(units1A4);
    valueOf(badgeCounts, "BO_KSP") = most(units198);
    valueOf(badgeCounts, "BO_SC") = islandCaptures;
    valueOf(badgeCounts, "BO_EE") = counter190;
    for (const NamedNumber& item : badgeCounts)
        if (item.value >= limitOf(awardOf(item.name), 0) && !has(awards, item.name)) scoring().grant(static_cast<u32>(usedSlot), item.name, 1);
}

namespace {
s32 badgePoints(void*, String& name) {                                    // the caller gives the name away
    const s32 points = isBadge(name) ? awardOf(name).points : 0;
    name.destroy();
    return points;
}
x32::Rep rows[] = {
    {0x914390, "mission_score_points", "ScoreRecord::countTotals", GAME_METHOD(&ScoreRecord::countTotals)},
    {0x911E80, "mission_score_points", "ScoreRecord::countBadges", GAME_METHOD(&ScoreRecord::countBadges)},
    {0x914270, "mission_score_points", "badgePoints", GAME_MEMBER(badgePoints)},
};
extern "C" const x32::Fn k3a_00911E80 = GAME_METHOD(&ScoreRecord::countBadges); extern "C" void k3_00911E80(x32::Cpu& c) { k3a_00911E80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00914390 = GAME_METHOD(&ScoreRecord::countTotals); extern "C" void k3_00914390(x32::Cpu& c) { k3a_00914390(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
