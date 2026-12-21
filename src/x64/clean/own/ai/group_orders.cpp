// group_orders.cpp - giving a group its command, asking what it is busy with, and letting the command work from time to time.
#include "commands.h"
#include "director.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "judgement.h"
#include "../exe/addresses.h"

namespace game::ai {
void setCommand(Group* group, Command* command) {
    if (group->command) destroyCommand(group->command.get());
    setRef(group->command, command);
}
static void forwardOrder(Group* group, u32 order, const void* target) { if (group->command) tellMemberOrder(group->command.get(), order, target); }

// ---- what it is busy with
static const Vec3& placeOf(const Group* group) { return static_cast<const MoveCommand*>(group->command.get())->place; }
static bool isGoingTo(const Group* group, CommandKind kind, const Vec3& place) { return isCommand(group->command.get(), kind) && squareOfDistance(placeOf(group), place) < 1.0f; }
static bool isMovingTo(const Group* group, const Vec3* place) { return isGoingTo(group, kMove, *place); }
static bool isRegroupingTo(const Group* group, const Vec3* place) { return isGoingTo(group, kRegroupingMove, *place); }
bool isPatrollingTo(const Group* group, const Vec3* place) { return isGoingTo(group, kPatrolTo, *place); }
bool isSelling(const Group* group) { return isCommand(group->command.get(), kSelling); }
constexpr float kArrived = 100.0f;                                           // metres
bool isEngaged(const Group* group) {                                         // it has something to do before the planner may think of it again
    const Command* command = group->command.get();
    if (isCommand(command, kAttack) || isCommand(command, kDefend)) return true;
    return isCommand(command, kMove) && squareOfDistance(placeOf(group), leaderPoint(group)) > kArrived * kArrived;
}

// ---- orders. A group that already does it goes on
void orderDefendPosition(Group* group) { if (!isCommand(group->command.get(), kDefendPosition)) setCommand(group, newPlainCommand(::game::exe::vtable::DefendPosition, group)); }
void orderPatrolTo(Group* group, const Vec3* place) { if (!isPatrollingTo(group, place)) setCommand(group, newMove(::game::exe::vtable::PatrolTo, group, *place)); }
static void orderMove(Group* group, const Vec3* place, float boldness) {     // boldness 0 .. 1: how often aircraft go straight although enemies stand on the way
    const Unit* leader = group->leader();
    if (!leader || isMovingTo(group, place)) return;
    const bool isCautious = !isShip(leader) && isWorthCaution(group, place) && randomShare() > boldness;
    setCommand(group, isCautious ? newCautiousMove(group, *place) : newMove(::game::exe::vtable::MoveTo, group, *place));
}

// ---- every step of the game: the command hears what its members were ordered, and works when its time has come
static void updateGroup(Group* group) {
    if (group->members.isEmpty()) return;                                    // without a command the members are asked all the same (A2C833)
    for (Ref<Unit> unit : group->members)
        if (directorOf(unit.get())) {                                        // A2C7FD, A2C80D, A2C822: asked for its director three times, the target first
            ::weapons::OrderTarget target = orderedTarget(directorOf(unit.get()));
            const u32 order = orderNow(directorOf(unit.get()));
            forwardOrder(group, order, ::weapons::LentTarget(target).get());
        }
    if (group->nextTick > gameTime() || !group->command) return;            // the exe ended here without a command
    tickCommand(group->command.get());
    float least, most;
    tickPeriod(group->command.get(), &least, &most);                         // the work may have brought a new command
    group->nextTick = gameTime() + randomBetween(least, most);
}

namespace {
x32::Rep rows[] = {
    {0xA2BD00, "ai_rules", "setCommand", GAME_MEMBER(setCommand)},
    {0xA2BD90, "ai_rules", "forwardOrder", GAME_MEMBER(forwardOrder)},
    {0xA2C150, "ai_rules", "isMovingTo", GAME_MEMBER(isMovingTo)},
    {0xA2C1C0, "ai_rules", "isRegroupingTo", GAME_MEMBER(isRegroupingTo)},
    {0xA2C230, "ai_rules", "isPatrollingTo", GAME_MEMBER(isPatrollingTo)},
    {0xA2BE10, "ai_rules", "isSelling", GAME_MEMBER(isSelling)},
    {0xA2CB10, "ai_rules", "isEngaged", GAME_MEMBER(isEngaged)},
    {0xA2BE20, "ai_rules", "orderDefendPosition", GAME_MEMBER(orderDefendPosition)},
    {0xA2C310, "ai_rules", "orderPatrolTo", GAME_MEMBER(orderPatrolTo)},
    {0xA2CCF0, "ai_rules", "orderMove", GAME_MEMBER(orderMove)},
    {0xA2C790, "ai_rules", "updateGroup", GAME_MEMBER(updateGroup)},
};
extern "C" const x32::Fn k3a_00A2BD00 = GAME_MEMBER(setCommand); extern "C" void k3_00A2BD00(x32::Cpu& c) { k3a_00A2BD00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A2BD90 = GAME_MEMBER(forwardOrder); extern "C" void k3_00A2BD90(x32::Cpu& c) { k3a_00A2BD90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A2BE10 = GAME_MEMBER(isSelling); extern "C" void k3_00A2BE10(x32::Cpu& c) { k3a_00A2BE10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A2BE20 = GAME_MEMBER(orderDefendPosition); extern "C" void k3_00A2BE20(x32::Cpu& c) { k3a_00A2BE20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A2CB10 = GAME_MEMBER(isEngaged); extern "C" void k3_00A2CB10(x32::Cpu& c) { k3a_00A2CB10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
