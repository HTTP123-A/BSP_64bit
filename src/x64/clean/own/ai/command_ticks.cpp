// command_ticks.cpp - what each command does every two to four seconds.
#include "own/ships/role_state.h"   // the sell time lives in the owner of the role owner layer
#include "commands.h"
#include "judgement.h"
#include "../exe/addresses.h"

namespace game::ai {
static void keepShape(Command* command) {
    followLeader(command);
    standInBlock(command);
}
static void keepWedge(Command* command) {
    followLeader(command);
    standInWedge(command);
}
static void sendLeader(const Group* group, const Vec3& place) { if (Unit* leader = group->leader()) sendTo(leader, &place); }
static bool canMove(const Group* group) { return group->leader() && isMobile(group->leader()); }

// ---- no orders
static void tickIdle(Command* command) {
    releaseStragglers(command);
    keepShape(command);
}

// ---- moving
static void tickMoveTo(MoveCommand* command) {
    const Group* group = command->group.get();
    if (!frontMember(group) || !isMobile(frontMember(group))) return;        // A124E0: front() twice; guard: an empty group does nothing
    sendTo(frontMember(group), &command->place);
    keepShape(command);
}
// A126C0 as the exe: with two members or more, the followers (from the second node) are measured flat against the front member's place taken
// once; if one is too far, the way goes a quarter of the way ahead of the middle of all nodes (nowhere + their places, divided by the nodes counted)
static bool isTogether(const Group* group) {
    const Unit* front = frontMember(group);
    const Vec3 lead = positionOf(front);
    const float most = tuning().leaveDistance, square = most * most;
    for (auto* node = group->firstNode()->next.get(); node != group->members.head.get(); node = node->next.get()) {
        const Vec3& at = positionOf(node->value.get());
        const float x = at.x - lead.x, z = at.z - lead.z;
        if (x * x + z * z > square) return false;
    }
    return true;
}
static Vec3 middleOf(const Group* group) {
    Vec3 sum = nowhere();
    s32 nodes = 0;
    for (auto* node = group->firstNode(); node != group->members.head.get(); node = node->next.get(), ++nodes) {
        const Vec3& at = positionOf(node->value.get());
        sum = {sum.x + at.x, sum.y + at.y, sum.z + at.z};
    }
    const float n = static_cast<float>(nodes);
    return {sum.x / n, sum.y / n, sum.z / n};
}
static void tickRegroupingMove(MoveCommand* command) {                       // scattered members meet a quarter of the way ahead of their middle
    const Group* group = command->group.get();
    const Vec3& goal = command->place;
    if (!frontMember(group)) return;                                         // guard: an empty group does nothing
    if (static_cast<u32>(group->members.count) <= 1 || isTogether(group)) sendTo(frontMember(group), &goal);
    else {
        const Vec3 middle = middleOf(group);
        const Vec3 ahead{(goal.x + middle.x * 3.0f) * 0.25f, (goal.y + middle.y * 3.0f) * 0.25f, (goal.z + middle.z * 3.0f) * 0.25f};
        sendTo(frontMember(group), &ahead);
    }
    keepShape(command);
}static void tickCautiousMove(CautiousMoveCommand* command) {
    runRoute(&command->route, command->group.get(), &command->place);
    keepWedge(command);
}

// ---- attacks: the way to the target ends where the weapons begin
static bool isFarFromTarget(const AttackCommand* command) {
    const float collect = tuning().closeAttackCollect;                       // the exe's order: tuning, the target's place, the own place
    const Vec3& target = leaderPoint(command->target.get());
    const Vec3& own = leaderPoint(command->group.get());
    return mapDistance(own, target) > collect;
}
static void attackFromHere(AttackCommand* command) { setCommand(command->group.get(), newCloseAttack(command->group.get(), command->target.get())); }        // command is gone afterwards
static void tickMoveToAttack(AttackCommand* command) {
    const bool isFar = isFarFromTarget(command);                             // A12A90: the distance first, then front(); guard: an empty group is asked nothing
    if (!frontMember(command->group.get()) || !isMobile(frontMember(command->group.get())) || !isFar) return attackFromHere(command);
    sendTo(frontMember(command->group.get()), &leaderPoint(command->target.get()));
    keepShape(command);
}
static void tickCautiousAttack(CautiousAttackCommand* command) {
    runRoute(&command->route, command->group.get(), &leaderPoint(command->target.get()));
    keepWedge(command);
    if (!isFarFromTarget(command)) attackFromHere(command);
}

// ---- defence
static void tickDefendPosition(Command* command) {
    keepWedge(command);
    attackNear(command, 1.0f, &leaderPoint(command->group.get()), nullptr);
    landTroops(command, nullptr);
}
static void tickPatrolTo(MoveCommand* command) {                             // it leaves its place to attack, but comes back when it is too far away and has no target
    constexpr float longestWay = 450.0f;
    const Group* group = command->group.get();
    const float reach = 1.5f * tuning().closeAttackCollect;
    bool isNear = true, isTooFar = false;
    if (canMove(group)) {
        const float square = squareOfDistance(leaderPoint(group), command->place);
        isNear = square < reach * reach;
        isTooFar = square > longestWay * longestWay;
        keepShape(command);
    }
    const bool attacks = isNear && attackNear(command, 1.0f, &command->place, nullptr);
    landTroops(command, nullptr);
    if (isTooFar && !attacks) sendLeader(group, command->place);
}
static void tickRetreat(Command* command) {
    constexpr float worthIt = 8.0f;                                          // danger is the sum of the weights of the units around
    const Group* group = command->group.get();
    keepWedge(command);
    attackNear(command, 0.75f, &leaderPoint(group), nullptr);
    const Vec3 from = leaderPoint(group), way = wayToStrongerEnemy(command);
    const Vec3 ahead{from.x + way.x, from.y + way.y, from.z + way.z}, back{from.x - way.x, from.y - way.y, from.z - way.z};
    const s32 enemy = group->side == 0 ? 1 : 0;
    const float dangerAhead = dangerAt(ahead, enemy);
    if (dangerAt(back, enemy) < dangerAhead - worthIt) sendLeader(group, back);
}

// ---- selling: aircraft fly home, ships go to a headquarters and leave the game there
static void sendSquadronsHome(const Group* group) {
    for (Ref<Unit> unit : group->members) {
        if (!isKind(unit.get(), kSquadron)) continue;
        const auto* squadron = static_cast<const Squadron*>(unit.get());
        if (squadron->isLeaving == 0 && squadron->isLanding == 0) giveOrder(unit.get(), ::game::exe::var::returnToBaseOrder, Target{});
    }
}
static const Headquarters* nearestOwnHeadquarters(const Command* command) {
    const s32 side = command->group->side;
    const Unit* best = nullptr;
    float least = 1e10f;
    for (const Unit* unit : chainOf(kAllHeadquarters)) {
        if (unit->side != side) continue;
        const Vec3& at = positionOf(unit);
        const Vec3& from = leaderPoint(command->group.get());
        const float x = from.x - at.x, y = from.y - at.y, z = from.z - at.z;
        const float square = x * x + y * y + z * z;
        if (!(square < least)) continue;
        least = square;
        best = unit;
    }
    return static_cast<const Headquarters*>(best);
}
static void tickSelling(Command* command) {
    const Group* group = command->group.get();
    if (!group) return;
    if (hasAircraft(group)) return sendSquadronsHome(command->group.get());
    const Headquarters* home = nearestOwnHeadquarters(command);
    if (!home) return;
    const bool isFar = mapDistance(positionOf(home), leaderPoint(group)) > 0.8f * static_cast<float>(home->captureRadius);
    sendLeader(group, isFar ? positionOf(home) : leaderPoint(group));
    keepShape(command);
    for (Ref<Unit> unit : group->members) if (::units::roleOf(unit.get()).sellTime == 0.0f && isInsideOwnHarbour(unit.get())) sellFinished(unit.get());
}

namespace {
x32::Rep rows[] = {
    {0xA12430, "ai_rules", "tickIdle", GAME_MEMBER(tickIdle)},
    {0xA124E0, "ai_rules", "tickMoveTo", GAME_MEMBER(tickMoveTo)},
    {0xA126C0, "ai_rules", "tickRegroupingMove", GAME_MEMBER(tickRegroupingMove)},
    {0xA152B0, "ai_rules", "tickCautiousMove", GAME_MEMBER(tickCautiousMove)},
    {0xA12A90, "ai_rules", "tickMoveToAttack", GAME_MEMBER(tickMoveToAttack)},
    {0xA152E0, "ai_rules", "tickCautiousAttack", GAME_MEMBER(tickCautiousAttack)},
    {0xA15500, "ai_rules", "tickDefendPosition", GAME_MEMBER(tickDefendPosition)},
    {0xA15570, "ai_rules", "tickPatrolTo", GAME_MEMBER(tickPatrolTo)},
    {0xA156E0, "ai_rules", "tickRetreat", GAME_MEMBER(tickRetreat)},
    {0xA11FF0, "ai_rules", "tickSelling", GAME_MEMBER(tickSelling)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
