// planners.cpp - what all planners have in common: their groups, how they begin and end, the simple ones, and asking for new units.
#include "judgement.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "planners.h"
#include <vector>
#include "../exe/addresses.h"

namespace game::ai {
// ---- its groups
bool owns(const Planner* planner, const Group* group) { return find(planner->groups, group) != nullptr; }
void claimGroup(Planner* planner, Group* group) {
    if (owns(planner, group)) return;
    appendTo(planner->groups, group);
    setRef(group->planner, planner);
    watch(group, planner);
    planner->hasNews = 1;
}
void releaseGroup(Planner* planner, Group* group) {
    if (!owns(planner, group)) return;
    unwatch(group, planner);
    removeFrom(planner->groups, group);
    group->planner.address = 0;
}
static void forwardRelease(Planner* planner, Group* group) { callVirtual(planner, 9, {group}); }
static bool takeNews(Planner* planner) { return std::exchange(planner->hasNews, u8{0}) != 0; }
static float costOfGroups(const Planner* planner) {
    float sum = 0.0f;
    for (Ref<Group> group : planner->groups) sum += totalCost(group.get());
    return sum;
}

// ---- beginning and end
struct PlannerKind { u32 table, size; const char *name, *title; };
constexpr PlannerKind kKinds[kPlannerSlots] = {
    {::game::exe::vtable::DefendPlanner, sizeof(Planner), "Defend", "Defend Coordinator"},
    {::game::exe::vtable::AttackPlanner, sizeof(Planner), "Attack", "Attack Coordinator"},
    {::game::exe::vtable::SellPlanner, sizeof(Planner), "Sell", "Sell Coordinator"},
    {::game::exe::vtable::CapturePlanner, sizeof(CapturePlanner), "Capture", "Capture Coordinator"},
    {::game::exe::vtable::DuelPlanner, sizeof(Planner), "Duel", "Duel Coordinator"},
    {::game::exe::vtable::EscortPlanner, sizeof(Planner), "Escort", "Escort Coordinator"},
    {::game::exe::vtable::SiegePlanner, sizeof(Planner), "Siege", "Siege Coordinator"},
    {::game::exe::vtable::CompetitivePlanner, sizeof(Planner), "Competitive", "Competitive Coordinator"},
};
static Planner* constructPlanner(Planner* planner, PartyBrain* brain) {
    *planner = {};
    planner->table = ::game::exe::vtable::AiPlanner;
    setRef(planner->brain, brain);
    planner->groups.construct();
    planner->side = brain->side;
    planner->enemySide = brain->side == 0 ? 1 : 0;
    return planner;
}
template <PlannerSlot SLOT> Planner* constructKind(Planner* planner, PartyBrain* brain) {
    constructPlanner(planner, brain);
    planner->table = kKinds[SLOT].table;
    {
        const OwnedString name(kKinds[SLOT].name);
        planner->name.assign(name);
    }
    if constexpr (SLOT == kCaptureSlot) {
        auto* capture = static_cast<CapturePlanner*>(planner);
        capture->unknown38 = capture->unknown3C = 0;
        capture->unknown40 = -1.0f;
    }
    return planner;
}
Planner* newPlanner(PlannerSlot slot, PartyBrain* brain) {
    auto* planner = static_cast<Planner*>(allocate(kKinds[slot].size));
    switch (slot) {
    case kDefendSlot: return constructKind<kDefendSlot>(planner, brain);
    case kAttackSlot: return constructKind<kAttackSlot>(planner, brain);
    case kSellSlot: return constructKind<kSellSlot>(planner, brain);
    case kCaptureSlot: return constructKind<kCaptureSlot>(planner, brain);
    case kDuelSlot: return constructKind<kDuelSlot>(planner, brain);
    case kEscortSlot: return constructKind<kEscortSlot>(planner, brain);
    case kSiegeSlot: return constructKind<kSiegeSlot>(planner, brain);
    default: return constructKind<kCompetitiveSlot>(planner, brain);
    }
}
template <PlannerSlot SLOT> String* titleOf(const Planner*, String* out) {
    out->construct(kKinds[SLOT].title);
    return out;
}
static void destroyPlanner(Planner* planner) {
    planner->table = ::game::exe::vtable::AiPlanner;
    while (!planner->groups.isEmpty()) releaseGroup(planner, planner->groups.head->next->value.get());
    planner->groups.destroy();
    planner->name.destroy();
    destroyObserver(planner);
}

// ---- places
static Group* nearestGroup(const Vec3* place, s32 side, float* square) {     // square = of the distance, -1 when there is none
    Group* best = nullptr;
    float least = -1.0f;
    for (Ref<Group> group : groupsOfSide(side)) {
        if (group->members.isEmpty()) continue;
        const float found = squareOfDistance(*place, leaderPoint(group.get()));
        if (best && found >= least) continue;
        least = found;
        best = group.get();
    }
    if (square) *square = least;
    return best;
}
static Vec3* middleOfSide(Vec3* out, s32 side, u32) {                        // of its groups by their weight
    Vec3 sum{};
    float total = 0.0f;
    for (Ref<Group> group : groupsOfSide(side)) {
        if (group->members.isEmpty()) continue;
        const float weight = totalWeight(group.get());
        const Vec3& at = leaderPoint(group.get());
        sum = {sum.x + at.x * weight, sum.y + at.y * weight, sum.z + at.z * weight};
        total += weight;
    }
    *out = total != 0.0f ? Vec3{sum.x / total, sum.y / total, sum.z / total} : nowhere();
    return out;
}
static Unit* defendedUnit(const Group* group, const Members* candidates) {   // what the group looks after: itself when it cannot move
    if (!hasMobileMember(group)) {
        for (Ref<Unit> unit : group->members) return unit.get();
        return nullptr;
    }
    for (Ref<Unit> unit : *candidates) if (isPatrollingTo(group, &positionOf(unit.get()))) return unit.get();
    return nullptr;
}
struct SphereFilter { u32 table; Vec3 centre; float squareOfRadius; };
static bool isOutside(const SphereFilter* filter, const Vec3* place) {
    const float height = place->y - filter->centre.y;
    return squareOfDistance(*place, filter->centre) + height * height > filter->squareOfRadius;
}

// ---- simple orders
static void orderCapture(const Planner* planner, Group* group, Unit* goal) {
    if (goal->group) attackOnGroup(group, goal->group.get(), moodOf(planner->brain->party).boldness);
    else if (hasBuilding(group)) orderDefendPosition(group);
    else orderPatrolTo(group, &positionOf(goal));
}
static void planSelling(Planner* planner) {
    auto* const end = planner->groups.head.get();
    for (auto* node = end->next.get(); node != end; node = node->next.get()) if (Group* aircraft = splitOffAircraft(node->value.get())) claimGroup(planner, aircraft);
    for (Ref<Group> group : planner->groups) if (!isSelling(group.get())) setCommand(group.get(), newPlainCommand(::game::exe::vtable::AiSelling, group.get()));
}

// ---- new units
static void sortSites(Vector<Ref<Unit>>* out, const SpawnSites* sites, const Vec3* place) {                            // the nearest first
    struct Entry { Unit* unit; float square; };
    std::vector<Entry> entries;
    for (const SpawnSite& site : *sites) for (Ref<Unit> unit : site.units) entries.push_back({unit.get(), squareOfDistance(positionOf(unit.get()), *place)});
    std::stable_sort(entries.begin(), entries.end(), [](const Entry& a, const Entry& b) { return a.square < b.square; });
    for (const Entry& entry : entries) out->append(Ref<Unit>{addressOf(entry.unit)});
}
static void destroySites(SpawnSites& sites) {
    for (SpawnSite& site : sites) site.units.destroy();
    sites.destroy();
}
static bool trySpawn(Planner* planner, const Vec3* place, float budget, const UnitValues* candidates, const String* reason, s32 flag) {
    if (budget < 0.5f || candidates->isEmpty()) return false;
    SpawnSites sites{};
    sites.construct();
    collectSpawnSites(planner->side, &sites, planner->brain->party);
    bool spawned = false;
    if (!sites.isEmpty()) {
        Vector<Ref<Unit>> sorted{};
        sortSites(&sorted, &sites, place ? place : &nowhere());
        spawned = chooseAndSpawn(planner, place, &sorted, budget, candidates, reason, flag);
        sorted.destroy();
    }
    destroySites(sites);
    return spawned;
}
static void quickSpawn(Planner* planner, const String* reason, bool fromSites, u32 fromUnits, s32 kind) {              // kind = -1: anything
    if (spawningIsOff() || waitingRequests(planner->brain->party) != 0.0f) return;                                    // first what was asked for before
    UnitValues candidates{};
    collectCandidates(planner->enemySide, fromSites, (fromUnits & 0xFF) != 0, &candidates, kind);
    const PartyMood& mood = moodOf(thinkingParty());
    trySpawn(planner, mood.hasSpawnPlace ? &mood.spawnPlace : nullptr, 1.0f, &candidates, reason, 1);
    candidates.destroy();
}
static void planSiege(Planner* planner) {                                    // one group attacks; without one, ask for units and look again soon
    if (planner->groups.isEmpty()) {
        const OwnedString reason("[siege]");
        quickSpawn(planner, &reason, false, 1, -1);
        return thinkWithin(thinkingParty(), 0.5f);
    }
    chooseAttackTarget(planner, planner->groups.head->next->value.get(), 1.0f, sessionGoal() == 3);
}

namespace {
x32::Rep rows[] = {
    {0xA1C8B0, "ai_rules", "owns", GAME_MEMBER(owns)},
    {0xA22750, "ai_rules", "claimGroup", GAME_MEMBER(claimGroup)},
    {0xA1E210, "ai_rules", "releaseGroup", GAME_MEMBER(releaseGroup)},
    {0xA1F310, "ai_rules", "releaseSoldGroup", GAME_MEMBER(releaseGroup)},
    {0xA18570, "ai_rules", "forwardRelease", GAME_MEMBER(forwardRelease)},
    {0xA18480, "ai_rules", "takeNews", GAME_MEMBER(takeNews)},
    {0xA1C900, "ai_rules", "costOfGroups", GAME_MEMBER(costOfGroups)},
    {0xA1EE50, "ai_rules", "constructPlanner", GAME_MEMBER(constructPlanner)},
    {0xA1EEF0, "ai_rules", "destroyPlanner", GAME_MEMBER(destroyPlanner)},
    {0xA1F0F0, "ai_rules", "constructAttackPlanner", GAME_MEMBER(constructKind<kAttackSlot>)},
    {0xA1F220, "ai_rules", "constructSellPlanner", GAME_MEMBER(constructKind<kSellSlot>)},
    {0xA1F390, "ai_rules", "constructCapturePlanner", GAME_MEMBER(constructKind<kCaptureSlot>)},
    {0xA1F630, "ai_rules", "constructEscortPlanner", GAME_MEMBER(constructKind<kEscortSlot>)},
    {0xA1F760, "ai_rules", "constructSiegePlanner", GAME_MEMBER(constructKind<kSiegeSlot>)},
    {0xA1F890, "ai_rules", "constructCompetitivePlanner", GAME_MEMBER(constructKind<kCompetitiveSlot>)},
    {0xA1F0B0, "ai_rules", "titleOfDefend", GAME_MEMBER(titleOf<kDefendSlot>)},
    {0xA1F1E0, "ai_rules", "titleOfAttack", GAME_MEMBER(titleOf<kAttackSlot>)},
    {0xA1F350, "ai_rules", "titleOfSell", GAME_MEMBER(titleOf<kSellSlot>)},
    {0xA1F4A0, "ai_rules", "titleOfCapture", GAME_MEMBER(titleOf<kCaptureSlot>)},
    {0xA1F5F0, "ai_rules", "titleOfDuel", GAME_MEMBER(titleOf<kDuelSlot>)},
    {0xA1F720, "ai_rules", "titleOfEscort", GAME_MEMBER(titleOf<kEscortSlot>)},
    {0xA1F850, "ai_rules", "titleOfSiege", GAME_MEMBER(titleOf<kSiegeSlot>)},
    {0xA1F980, "ai_rules", "titleOfCompetitive", GAME_MEMBER(titleOf<kCompetitiveSlot>)},
    {0xA1C960, "ai_rules", "nearestGroup", GAME_REGISTERS(nearestGroup)},
    {0xA1CA60, "ai_rules", "middleOfSide", GAME_REGISTERS(middleOfSide)},
    {0xA1CF10, "ai_rules", "defendedUnit", GAME_STDCALL(defendedUnit)},
    {0xA1A660, "ai_rules", "isOutside", GAME_MEMBER(isOutside)},
    {0xA1A720, "ai_rules", "orderCapture", GAME_MEMBER(orderCapture)},
    {0xA22800, "ai_rules", "planSelling", GAME_MEMBER(planSelling)},
    {0xA236F0, "ai_rules", "sortSites", GAME_REGISTERS(sortSites)},
    {0xA25A30, "ai_rules", "trySpawn", GAME_MEMBER(trySpawn)},
    {0xA25B90, "ai_rules", "quickSpawn", GAME_MEMBER(quickSpawn)},
    {0xA26510, "ai_rules", "planSiege", GAME_MEMBER(planSiege)},
};
extern "C" const x32::Fn k3a_00A1A720 = GAME_MEMBER(orderCapture); extern "C" void k3_00A1A720(x32::Cpu& c) { k3a_00A1A720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A22750 = GAME_MEMBER(claimGroup); extern "C" void k3_00A22750(x32::Cpu& c) { k3a_00A22750(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
