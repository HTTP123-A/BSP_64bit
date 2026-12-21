// group.cpp - members of a group: the strongest one leads; groups of the same kind join, mixed ones split.
#include "own/ships/role_state.h"   // the cost of a unit lives in the owner of the role owner layer
#include "../shared/owners.h"
#include "../shared/observers.h"
#include "../guest_field.h"
#include "commands.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "judgement.h"
#include <vector>
#include "../exe/addresses.h"

namespace game::ai {
const Vec3& leaderPoint(const Group* group) {
    const Unit* leader = group->leader();
    return leader ? positionOf(leader) : nowhere();
}
static const Vec3* leaderPointOf(const Group* group) { return &leaderPoint(group); }
static Unit* leaderOf(const Group* group) {
    // This lookup follows the first link even when the cached count is zero.
    for (Ref<Unit> unit : group->members) return unit.get();
    return nullptr;
}

// ---- coming and going
void addMember(Group* group, Unit* unit) {
    call(::game::exe::fn::mission::isFixed, unit);                                 // A2D8EE: asked, the answer is dropped
    setRef(unit->group, group);
    watch(unit, &group->observer);
    const float weight = leaderWeight(unit);
    Members::Node* place = group->firstNode();
    while (place != group->members.head.get() && !(leaderWeight(place->value.get()) < weight)) place = place->next.get();
    group->members.insert(place, Ref<Unit>{addressOf(unit)});
}
void removeMember(Group* group, Unit* unit, bool dropWhenEmpty) {
    removeFrom(group->members, unit);
    if (unit->group.get() == group) unit->group.address = 0;
    unwatchIfWatched(unit, &group->observer);
    if (group->members.isEmpty() && dropWhenEmpty) appendTo(emptiedGroups(), group);
}
static void memberIsGone(Observer* self, Unit* unit) {
    Group* group = groupOf(self);
    if (hasMember(group, unit)) removeMember(group, unit, true);
}
constexpr s32 kSideChanged = 6;
static void memberChanged(Observer* self, Unit* unit, s32 what, s32 newSide) {
    Group* group = groupOf(self);
    if (what == kSideChanged && newSide != group->side) removeMember(group, unit, true);
}
static bool belongsTo(const Group* group, const Unit* unit) { return unit->isActive() && partyOf(unit) == group->party && unit->side == group->side; }
static void evictStrangers(Group* group) {
    const auto stranger = [&]() -> Unit* { for (Ref<Unit> unit : group->members) if (!belongsTo(group, unit.get())) return unit.get(); return nullptr; };
    while (group->members.count != 0) {                                   // as A2DDE0: an empty list is not walked
        Unit* const unit = stranger();
        if (!unit) return;
        removeMember(group, unit, true);
    }
}

// ---- who is in
template <class Test> static bool anyMember(const Group* group, Test test) {
    for (Ref<Unit> unit : group->members) if (test(unit.get())) return true;
    return false;
}
bool hasMember(const Group* group, const Unit* unit) { return find(group->members, unit) != nullptr; }
bool hasMobileMember(const Group* group) { return anyMember(group, isMobile); }
bool hasBuilding(const Group* group) { return anyMember(group, isBuilding); }
bool hasAircraft(const Group* group) { return anyMember(group, isAircraft); }
bool hasShip(const Group* group) { return anyMember(group, isShip); }
static bool hasMemberInSet(const Group* group, s32 side) { return anyMember(group, [=](const Unit* unit) { return isInSet(side, unit); }); }
static void collectFromSet(const Group* group, s32 side, Members* out) {     // headquarters always count
    for (Ref<Unit> unit : group->members) if (isKind(unit.get(), kHeadquarters) || isInSet(side, unit.get())) out->append(unit);
}
float totalWeight(const Group* group) {
    float sum = 0.0f;
    for (Ref<Unit> unit : group->members) sum += weightOf(unit.get());
    return sum;
}
float totalCost(const Group* group) {
    float sum = 0.0f;
    for (Ref<Unit> unit : group->members) sum += ::units::roleOf(unit.get()).cost;
    return sum;
}
static float knownShare(const Group* group) {                                // how much of it the enemy knows
    if (group->side > 1 || group->members.isEmpty()) return 0.0f;
    s32 known = 0;
    for (Ref<Unit> unit : group->members) known += reconLevel(unit.get()) > 0;
    return static_cast<float>(known) / static_cast<float>(group->members.count);
}
static void countClasses(const Group* group, void* countOfClass) {
    for (const Ref<Unit>& unit : group->members) {
        const Ref<u32> type{hot::guestField(unit, offsetof(Unit, typeTable))};
        auto* counter = counterOf(countOfClass, callVirtual<s32>(type.get(), 0));
        *counter += unitCount(unit.get());
    }
}

// ---- joining and splitting
static Command* sameAttackOn(Group* attacker, Group* target) {
    switch (kindOf(attacker->command.get())) {
    case kMoveToAttack: return newMoveToAttack(attacker, target);
    case kCautiousAttack: return newCautiousAttack(attacker, target);
    case kCloseAttack: return newCloseAttack(attacker, target);
    default: return nullptr;
    }
}
bool isAttacking(const Group* group, const Group* target) {
    const Command* command = group->command.get();
    return isCommand(command, kAttack) && static_cast<const AttackCommand*>(command)->target.get() == target;
}
void mergeGroups(Group* group, Group* other) {                               // other is empty afterwards; who attacked it attacks the new group
    if (other->members.isEmpty()) return;
    for (Ref<Group> attacker : allGroups())
        if (!attacker->members.isEmpty() && isAttacking(attacker.get(), other))
            if (Command* command = sameAttackOn(attacker.get(), group)) setCommand(attacker.get(), command);
    while (Unit* unit = other->leader()) {
        removeMember(other, unit, true);
        addMember(group, unit);
    }
}
static bool mayMerge(const Group* group) { return group->mayMerge != 0 && !group->members.isEmpty(); }
static u8 mayMergeWith(Group* group, Group* other) {                         // never ships with aircraft
    if (!other || other == group || !mayMerge(group) || !mayMerge(other)) return 0;
    if (hasShip(group) ? hasAircraft(other) : hasAircraft(group) && hasShip(other)) return 0;
    return other->command ? callVirtual<u8>(other->command.get(), 5, {group}) : 0;   // A2C941: the command's answer as it is (al), not made 0 / 1
}
template <class Test> static Group* splitOff(Group* group, Test test) {      // nothing happens when all or none of them pass the test
    std::vector<Unit*> leaving;
    for (Ref<Unit> unit : group->members) if (test(unit.get())) leaving.push_back(unit.get());
    if (leaving.empty() || leaving.size() >= static_cast<size_t>(group->members.count)) return nullptr;
    Group* fresh = nullptr;
    for (Unit* unit : leaving) {
        removeMember(group, unit, true);
        if (fresh) addMember(fresh, unit);
        else fresh = newGroup(unit);
    }
    return fresh;
}
static void splitOffMobileMembers(Group* group) { splitOff(group, isMobile); }
Group* splitOffAircraft(Group* group) { return splitOff(group, isAircraft); }

// ---- the end of a group
static void destroyGroup(Group* group) {
    group->table = ::game::exe::vtable::AiGroup;
    group->observer.table = ::game::exe::vtable::GroupObserver;
    if (::game::observers::count(group) > 0) tellObservers(group);
    if (group->party >= 0) removeFrom(groupsOfParty(group->party), group);
    removeFrom(groupsOfSide(group->side), group);
    removeFrom(allGroups(), group);
    if (group->command) destroyCommand(group->command.get());
    group->command.address = 0;
    if (owners::shownGroup<Ref<Group>>().get() == group) owners::shownGroupPlace<Ref<Group>>().address = 0;
    group->members.destroy();
    destroyObserver(&group->observer);
    destroyObserved(group);
}
static Group* deleteGroup(Group* group, u8 freeMemory) {
    destroyGroup(group);
    if ((freeMemory & 1) != 0) release(group);
    return group;
}
static Group* deleteByObserver(Observer* self, u8 freeMemory) { return deleteGroup(groupOf(self), freeMemory); }

namespace {
x32::Rep rows[] = {
    {0xA10C00, "ai_rules", "leaderOf", GAME_MEMBER(leaderOf)},
    {0xA10C20, "ai_rules", "leaderPoint", GAME_MEMBER(leaderPointOf)},
    {0xA2D8E0, "ai_rules", "addMember", GAME_MEMBER(addMember)},
    {0xA2D9D0, "ai_rules", "removeMember", GAME_MEMBER(removeMember)},
    {0xA2DA60, "ai_rules", "memberIsGone", GAME_MEMBER(memberIsGone)},
    {0xA2DB50, "ai_rules", "memberChanged", GAME_MEMBER(memberChanged)},
    {0xA2DDE0, "ai_rules", "evictStrangers", GAME_MEMBER(evictStrangers)},
    {0xA2C5A0, "ai_rules", "hasMobileMember", GAME_MEMBER(hasMobileMember)},
    {0xA2C600, "ai_rules", "hasBuilding", GAME_MEMBER(hasBuilding)},
    {0xA2C660, "ai_rules", "hasAircraft", GAME_MEMBER(hasAircraft)},
    {0xA2C6C0, "ai_rules", "hasShip", GAME_MEMBER(hasShip)},
    {0xA2C720, "ai_rules", "hasMember", GAME_MEMBER(hasMember)},
    {0xA2C450, "ai_rules", "hasMemberInSet", GAME_MEMBER(hasMemberInSet)},
    {0xA2DEF0, "ai_rules", "collectFromSet", GAME_MEMBER(collectFromSet)},
    {0xA2C4C0, "ai_rules", "totalWeight", GAME_MEMBER(totalWeight)},
    {0xA2C530, "ai_rules", "totalCost", GAME_MEMBER(totalCost)},
    {0xA2C3D0, "ai_rules", "knownShare", GAME_MEMBER(knownShare)},
    {0xA2E1E0, "ai_rules", "countClasses", GAME_MEMBER(countClasses)},
    {0xA2BDB0, "ai_rules", "isAttacking", GAME_MEMBER(isAttacking)},
    {0xA2DB80, "ai_rules", "mergeGroups", GAME_MEMBER(mergeGroups)},
    {0xA2C8D0, "ai_rules", "mayMergeWith", GAME_MEMBER(mayMergeWith)},
    {0xA2E260, "ai_rules", "splitOffMobileMembers", GAME_MEMBER(splitOffMobileMembers)},
    {0xA2E4C0, "ai_rules", "splitOffAircraft", GAME_MEMBER(splitOffAircraft)},
    {0xA2D440, "ai_rules", "destroyGroup", GAME_MEMBER(destroyGroup)},
    {0xA2D570, "ai_rules", "deleteByObserver", GAME_MEMBER(deleteByObserver)},
};
extern "C" const x32::Fn k3a_00A2DEF0 = GAME_MEMBER(collectFromSet); extern "C" void k3_00A2DEF0(x32::Cpu& c) { k3a_00A2DEF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A10C20 = GAME_MEMBER(leaderPointOf); extern "C" void k3_00A10C20(x32::Cpu& c) { k3a_00A10C20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A2C3D0 = GAME_MEMBER(knownShare); extern "C" void k3_00A2C3D0(x32::Cpu& c) { k3a_00A2C3D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A2D8E0 = GAME_MEMBER(addMember); extern "C" void k3_00A2D8E0(x32::Cpu& c) { k3a_00A2D8E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A2D9D0 = GAME_MEMBER(removeMember); extern "C" void k3_00A2D9D0(x32::Cpu& c) { k3a_00A2D9D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A2DB80 = GAME_MEMBER(mergeGroups); extern "C" void k3_00A2DB80(x32::Cpu& c) { k3a_00A2DB80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A2E1E0 = GAME_MEMBER(countClasses); extern "C" void k3_00A2E1E0(x32::Cpu& c) { k3a_00A2E1E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
