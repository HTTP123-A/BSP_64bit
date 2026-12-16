// commands.cpp - making and ending the commands of groups, and what each one says about itself.
#include "commands.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "judgement.h"
#include "../exe/addresses.h"

namespace game::ai {
// ---- made by the groups
template <class T> static T* create(u32 table, Group* group) {
    auto* command = static_cast<T*>(allocate(sizeof(T)));
    *command = T{};
    command->table = table;
    setRef(command->group, group);
    return command;
}
Command* newPlainCommand(u32 table, Group* group) { return create<Command>(table, group); }
Command* newMove(u32 table, Group* group, const Vec3& place) {
    auto* command = create<MoveCommand>(table, group);
    command->place = place;
    return command;
}

// ---- built in memory that the game has already got
constexpr s32 kRouteAttempts = 4;                                            // each new route has one bend less
static void beginRoute(Route& route, u32 table) {
    route.table = table;
    route.isRunning = 0;
    route.attemptsLeft = kRouteAttempts;
}
static CautiousMoveCommand* constructCautiousMove(CautiousMoveCommand* command, Group* group, const Vec3* place) {
    command->table = ::game::exe::vtable::CautiousMove;
    setRef(command->group, group);
    command->place = *place;
    beginRoute(command->route, ::game::exe::vtable::CautiousMoveRoute);
    return command;
}
static MoveCommand* constructRegroupingMove(MoveCommand* command, Group* group, const Vec3* place) {
    command->table = ::game::exe::vtable::RegroupingMove;
    setRef(command->group, group);
    command->place = *place;
    return command;
}
static AttackCommand* beginAttack(AttackCommand* command, Group* group, Group* target, u32 table, u32 observerTable) {
    command->table = table;
    setRef(command->group, group);
    Observer& observer = command->observer;
    observer.table = observerTable;
    observer.unknown04[0] = observer.unknown04[1] = observer.unknown04[2] = 0;
    observer.unknown10 = 0;
    setRef(command->target, target);
    if (target) watch(target, &observer);
    return command;
}
static AttackCommand* constructAttack(AttackCommand* command, Group* group, Group* target) { return beginAttack(command, group, target, ::game::exe::vtable::AiAttack, ::game::exe::vtable::AttackObserver); }
static AttackCommand* constructMoveToAttack(AttackCommand* command, Group* group, Group* target) {
    return beginAttack(command, group, target, ::game::exe::vtable::MoveToAttack, ::game::exe::vtable::MoveToAttackObserver);
}
static AttackCommand* constructCloseAttack(AttackCommand* command, Group* group, Group* target) {
    return beginAttack(command, group, target, ::game::exe::vtable::CloseAttack, ::game::exe::vtable::CloseAttackObserver);
}
static CautiousAttackCommand* constructCautiousAttack(CautiousAttackCommand* command, Group* group, Group* target) {
    beginAttack(command, group, target, ::game::exe::vtable::CautiousAttack, ::game::exe::vtable::CautiousAttackObserver);
    beginRoute(command->route, ::game::exe::vtable::CautiousAttackRoute);
    return command;
}
Command* newCautiousMove(Group* group, const Vec3& place) { return constructCautiousMove(create<CautiousMoveCommand>(0, group), group, &place); }
Command* newMoveToAttack(Group* group, Group* target) { return constructMoveToAttack(create<AttackCommand>(0, group), group, target); }
Command* newCloseAttack(Group* group, Group* target) { return constructCloseAttack(create<AttackCommand>(0, group), group, target); }
Command* newCautiousAttack(Group* group, Group* target) { return constructCautiousAttack(create<CautiousAttackCommand>(0, group), group, target); }

// ---- the same command for another group
template <u32 TABLE> Command* clonePlain(const Command*, Group* group) { return newPlainCommand(TABLE, group); }
template <u32 TABLE> Command* cloneMove(const MoveCommand* command, Group* group) { return newMove(TABLE, group, command->place); }
static Command* cloneAttack(const AttackCommand* command, Group* group) { return newMoveToAttack(group, command->target.get()); }      // also for a cautious attack: the game forgets the caution

// ---- the end
static Command* destroyPlain(Command* command, u8 freeMemory) {
    command->table = ::game::exe::vtable::AiCommand;
    if ((freeMemory & 1) != 0) release(command);
    return command;
}
static Command* destroyAttack(AttackCommand* command, u8 freeMemory) {
    destroyObserver(&command->observer);
    return destroyPlain(command, freeMemory);
}
static Command* destroyByObserver(Observer* self, u8 freeMemory) { return destroyAttack(commandOf(self), freeMemory); }
static void targetIsGone(Observer* self, const Group* gone) {
    AttackCommand* command = commandOf(self);
    if (command->target.get() == gone) setCommand(command->group.get(), newPlainCommand(::game::exe::vtable::AiIdle, command->group.get()));
}

// ---- what a command says about itself
template <CommandKind KIND, CommandKind FAMILY = KIND> s32 is(const Command*, s32 kind) { return kind == KIND || kind == FAMILY; }
static void usualPeriod(const Command*, float* least, float* most) {         // seconds between two ticks, drawn anew each time
    *least = 2.0f;
    *most = 4.0f;
}
static void describe(const Command* command, void* scriptTable) { writeScriptText(scriptTable, "commandType", commandName(kindOf(command))); }

// ---- may another group join this one
static bool isStrongEnough(const Command* command, const Group* other) {     // the stronger leader takes the weaker group in
    return weightOf(command->group->leader()) <= weightOf(other->leader());
}
static bool isCloseEnough(const Command* command, const Group* other) {
    const float most = tuning().mergeDistance;
    return squareOfDistance(leaderPoint(command->group.get()), leaderPoint(other)) < most * most;
}
static bool haveBothMembers(const Command* command, const Group* other) { return other && !other->members.isEmpty() && command->group && !command->group->members.isEmpty(); }
static bool nonControlAcceptsMerge(const Command* command, const Group* other) {
    return haveBothMembers(command, other) && hasMobileMember(command->group.get()) == hasMobileMember(other) && isStrongEnough(command, other) && isCloseEnough(command, other);
}
static bool idleAcceptsMerge(const Command* command, const Group* other) {
    return haveBothMembers(command, other) && hasMobileMember(command->group.get()) == hasMobileMember(other) && hasBuilding(command->group.get()) == hasBuilding(other) &&
        isStrongEnough(command, other) && isCloseEnough(command, other);
}

namespace {
x32::Rep rows[] = {
    {0xA102D0, "ai_rules", "constructCautiousMove", GAME_MEMBER(constructCautiousMove)},
    {0xA10370, "ai_rules", "constructRegroupingMove", GAME_MEMBER(constructRegroupingMove)},
    {0xA10710, "ai_rules", "constructAttack", GAME_MEMBER(constructAttack)},
    {0xA10890, "ai_rules", "constructMoveToAttack", GAME_MEMBER(constructMoveToAttack)},
    {0xA109B0, "ai_rules", "constructCautiousAttack", GAME_MEMBER(constructCautiousAttack)},
    {0xA10AE0, "ai_rules", "constructCloseAttack", GAME_MEMBER(constructCloseAttack)},
    {0xA0FF80, "ai_rules", "cloneNonControl", GAME_MEMBER(clonePlain<::game::exe::vtable::NonControl>)},
    {0xA0FFC0, "ai_rules", "cloneSelling", GAME_MEMBER(clonePlain<::game::exe::vtable::AiSelling>)},
    {0xA10000, "ai_rules", "cloneIdle", GAME_MEMBER(clonePlain<::game::exe::vtable::AiIdle>)},
    {0xA10090, "ai_rules", "cloneDefendPosition", GAME_MEMBER(clonePlain<::game::exe::vtable::DefendPosition>)},
    {0xA100C0, "ai_rules", "cloneRetreat", GAME_MEMBER(clonePlain<::game::exe::vtable::AiRetreat>)},
    {0xA10500, "ai_rules", "cloneMoveTo", GAME_MEMBER(cloneMove<::game::exe::vtable::MoveTo>)},
    {0xA10580, "ai_rules", "cloneRegroupingMove", GAME_MEMBER(cloneMove<::game::exe::vtable::RegroupingMove>)},
    {0xA105C0, "ai_rules", "clonePatrolTo", GAME_MEMBER(cloneMove<::game::exe::vtable::PatrolTo>)},
    {0xA12C60, "ai_rules", "cloneMoveToAttack", GAME_MEMBER(cloneAttack)},
    {0xA12D40, "ai_rules", "cloneCautiousAttack", GAME_MEMBER(cloneAttack)},
    {0xA0FCA0, "ai_rules", "destroyCommand", GAME_MEMBER(destroyPlain)},
    {0xA10790, "ai_rules", "destroyAttack", GAME_MEMBER(destroyAttack)},
    {0xA10950, "ai_rules", "destroyMoveToAttack", GAME_MEMBER(destroyAttack)},
    {0xA10A80, "ai_rules", "destroyCautiousAttack", GAME_MEMBER(destroyAttack)},
    {0xA10BA0, "ai_rules", "destroyCloseAttack", GAME_MEMBER(destroyAttack)},
    {0xA107F0, "ai_rules", "destroyAttackByObserver", GAME_MEMBER(destroyByObserver)},
    {0xA10940, "ai_rules", "destroyMoveToAttackByObserver", GAME_MEMBER(destroyByObserver)},
    {0xA10A70, "ai_rules", "destroyCautiousAttackByObserver", GAME_MEMBER(destroyByObserver)},
    {0xA10B90, "ai_rules", "destroyCloseAttackByObserver", GAME_MEMBER(destroyByObserver)},
    {0xA10040, "ai_rules", "targetIsGone", GAME_MEMBER(targetIsGone)},
    {0xA10210, "ai_rules", "isMove", GAME_MEMBER(is<kMove>)},
    {0xA10320, "ai_rules", "isCautiousMove", GAME_MEMBER((is<kCautiousMove, kMove>))},
    {0xA103B0, "ai_rules", "isRegroupingMove", GAME_MEMBER((is<kRegroupingMove, kMove>))},
    {0xA10480, "ai_rules", "isPatrolTo", GAME_MEMBER((is<kPatrolTo, kDefend>))},
    {0xA0FEA0, "ai_rules", "isDefendPosition", GAME_MEMBER((is<kDefendPosition, kDefend>))},
    {0xA0FF00, "ai_rules", "isRetreat", GAME_MEMBER((is<kRetreat, kDefend>))},
    {0xA108D0, "ai_rules", "isMoveToAttack", GAME_MEMBER((is<kMoveToAttack, kAttack>))},
    {0xA10A00, "ai_rules", "isCautiousAttack", GAME_MEMBER((is<kCautiousAttack, kAttack>))},
    {0xA10B20, "ai_rules", "isCloseAttack", GAME_MEMBER((is<kCloseAttack, kAttack>))},
    {0xA0FD40, "ai_rules", "isSelling", GAME_MEMBER(is<kSelling>)},
    {0xA0FC50, "ai_rules", "usualPeriod", GAME_MEMBER(usualPeriod)},
    {0xA0FF60, "ai_rules", "describe", GAME_MEMBER(describe)},
    {0xA10D50, "ai_rules", "isStrongEnough", GAME_MEMBER(isStrongEnough)},
    {0xA10C60, "ai_rules", "isCloseEnough", GAME_MEMBER(isCloseEnough)},
    {0xA11F80, "ai_rules", "nonControlAcceptsMerge", GAME_MEMBER(nonControlAcceptsMerge)},
    {0xA12450, "ai_rules", "idleAcceptsMerge", GAME_MEMBER(idleAcceptsMerge)},
};
extern "C" const x32::Fn k3a_00A10890 = GAME_MEMBER(constructMoveToAttack); extern "C" void k3_00A10890(x32::Cpu& c) { k3a_00A10890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A109B0 = GAME_MEMBER(constructCautiousAttack); extern "C" void k3_00A109B0(x32::Cpu& c) { k3a_00A109B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A10AE0 = GAME_MEMBER(constructCloseAttack); extern "C" void k3_00A10AE0(x32::Cpu& c) { k3a_00A10AE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A102D0 = GAME_MEMBER(constructCautiousMove); extern "C" void k3_00A102D0(x32::Cpu& c) { k3a_00A102D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A10370 = GAME_MEMBER(constructRegroupingMove); extern "C" void k3_00A10370(x32::Cpu& c) { k3a_00A10370(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
