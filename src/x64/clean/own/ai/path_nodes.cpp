// path_nodes.cpp - the planned way of a ship: its points and plans, linking the points, choosing at forks, cutting what is not needed.
#include "ship_navigation.h"
#include "exact_math.h"
#include "navigation_finders.h"
#include "own/native64/marshal_path_node.h"
#include "own/native64/marshal_path_plan.h"
#include "own/native64/marshal_plan_choice.h"
#include "../shared/crt_x87.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <vector>

namespace game::ai {
// ---- the owners
namespace {
struct PlanChoiceShell { u8 navigation[offsetof(Navigation, shellPlan)]; Ref<PathPlanShell> followed, worked; };
using Nodes = native64::Embedded<PathNodeShell, PathNode, native64::PathNodeMarshal, 0>;
using Plans = native64::Embedded<PathPlanShell, PathPlan, native64::PathPlanMarshal, 0>;
using Choice = native64::Embedded<PlanChoiceShell, PlanChoice, native64::PlanChoiceMarshal, 0>;
struct BothPlans : Plans {                                                   // of a navigation
    static bool locate(u32 navigation, native64::Check& check, std::vector<u32>& found) {
        for (u32 at = 0; at < sizeof(Navigation::shellPlans); at += sizeof(PathPlanShell))
            if (!Plans::locate(navigation + static_cast<u32>(offsetof(Navigation, shellPlans)) + at, check, found)) return false;
        return true;
    }
};
bool firstNode(u32 plan, native64::Check& check, std::vector<u32>& found) {
    if (!check.pointer(plan, sizeof(PathPlanShell), "PathPlan")) return false;
    const u32 node = reinterpret_cast<const PathPlanShell*>(std::uintptr_t(plan))->first.address;
    return !node || Nodes::locate(node, check, found);
}
const bool pathTwins = native64::registerTwin<PathNodeShell, PathNode, native64::PathNodeMarshal, pathNodes>()
    && native64::registerThrough<PathNodeShell, PathNode, native64::PathNodeMarshal, pathNodes, firstNode>("plan")
    && installRows<PathPlanShell, PathPlan, native64::PathPlanMarshal, BothPlans>("navigation")
    && installRows<PlanChoiceShell, PlanChoice, native64::PlanChoiceMarshal, Choice>("navigation");
}  // namespace
Owners<PathNode>& pathNodes() { return Nodes::owners(); }
Owners<PathPlan>& pathPlans() { return Plans::owners(); }
PathNode* pathNodeOf(const PathNodeShell* shell) { return shell ? &Nodes::read(Nodes::key(shell)) : nullptr; }
PathPlan* pathPlanOf(const PathPlanShell* shell) { return shell ? &Plans::read(Plans::key(shell)) : nullptr; }
PlanChoice& planChoiceOf(const void* navigation) { return Choice::read(Choice::key(navigation)); }
PathPlan* planOf(const void* navigation) { return planChoiceOf(navigation).followed; }
PathPlan& planOfTwo(const void* navigation, int number) { return *pathPlanOf(&static_cast<const Navigation*>(navigation)->shellPlans[number]); }

// ---- directions
float headingOf(const Point& way) {                                          // 0 = north, clockwise, 0 .. 2 pi
    const float heading = kPi / 2.0f - crtAtan2(way.y, way.x);
    return heading < 0.0f ? heading + 2.0f * kPi : heading;
}
namespace {
constexpr float kNever = 999999.0f, kNoWayYet = 1e7f, kSamePlace = 1.0f;     // the last one in metres
double costOfNext(const PathNode* node, const Arithmetic& p) { return p(p(double(node->next->costBehind) + node->nextLength) + node->nextPenalty); }
double costOfOther(const PathNode* node, const Arithmetic& p) { return p(p(double(node->other->costBehind) + node->otherLength) + node->otherPenalty); }
PathNodeShell* shellOf(const PathNode* node) { return node ? reinterpret_cast<PathNodeShell*>(std::uintptr_t(node->shellAddress)) : nullptr; }
PathNode* startNode(PathNodeShell* shell, const Point& place, s32 layer) {
    shell->table = ::game::exe::vtable::ShipAiPathNode;
    PathNode* node = pathNodes().make(Nodes::key(shell));
    node->place = place;
    node->layer = layer;
    return node;
}
void deleteAt(PathNode*& link) {                                             // the link goes first: nobody may point to a node that has ended
    PathNode* node = link;
    link = nullptr;
    deleteNode(node);
}
void dropNode(PathNode* node) {                                              // the one behind goes, too, when nothing else leads to it
    if (PathNode* next = node->next) {
        if (next->beforeOther) next->before = nullptr;
        else deleteAt(node->next);
    }
    if (PathNode* other = node->other) {
        if (other->before) other->beforeOther = nullptr;
        else deleteAt(node->other);
    }
    PathNodeShell* shell = shellOf(node);
    shell->next.address = shell->other.address = 0;
    pathNodes().drop(node->shellAddress);
}
void freeShell(void* shell) { call(::game::exe::fn::ship::deleteSlot, 0, {shell}); }
}  // namespace
PathNode* newNode(const Point& place, s32 layer) { return startNode(memoryFor<PathNodeShell>(), place, layer); }
void deleteNode(PathNode* node) {
    if (!node) return;
    PathNodeShell* shell = shellOf(node);
    dropNode(node);
    freeShell(shell);
}

void linkNext(PathNode* node, PathNode* next) {
    if (!next) return;
    node->next = next;
    next->before = node;
    node->nextLength = exactLength(node->place - next->place);
    node->isNextDone = node->nextLength < kSamePlace;
}
void linkOther(PathNode* node, PathNode* other) {
    if (!other) return;
    node->other = other;
    other->beforeOther = node;
    node->otherLength = exactLength(node->place - other->place);
    node->isOtherDone = node->otherLength < kSamePlace;
}
void choose(PathNode* node) {                                                // the cheaper way; equal = next
    if (node->choice != kNotChosen) return;
    if (!node->next) {
        node->choice = node->other ? kTakeOther : kNotChosen;
        return;
    }
    if (!node->other) {
        node->choice = kTakeNext;
        return;
    }
    const Arithmetic p;
    const float next = static_cast<float>(p(p(double(node->nextPenalty) + node->nextLength) + node->next->costBehind));
    const float other = static_cast<float>(p(p(double(node->otherPenalty) + node->otherLength) + node->other->costBehind));
    node->choice = other < next ? kTakeOther : kTakeNext;
}
PathNode* chosenAfter(const PathNode* node) { return node->other && node->choice == kTakeOther ? node->other : node->choice == kTakeNext ? node->next : nullptr; }
bool isComplete(const PathNode* node) {                                      // at least one way leads to the goal without a gap
    if (!node->next && !node->other) return true;
    return (node->isNextDone && node->next && isComplete(node->next)) || (node->isOtherDone && node->other && isComplete(node->other));
}
namespace {
bool passes(const PathPlan* plan, s32 side) {
    for (PathNode* node = plan->first; node && (node->next || node->other); node = chosenAfter(node)) {
        if (node->side * side > 0) return true;
        choose(node);
    }
    return false;
}
}  // namespace
bool passesOnNegativeSide(const PathPlan* plan) { return passes(plan, -1); }
bool passesOnPositiveSide(const PathPlan* plan) { return passes(plan, 1); }
void findCornerRecord(PathNode* node) {
    if (node->cornerRecord || !node->zone || node->corner < 0) return;
    node->cornerRecord = callVia<ZoneCorner*>(k3_00417610, ::game::exe::fn::avoidZone::cornerRecordAtSignedIndex, node->zone, {node->corner + (node->side < 0 ? 1 : 0)});
    callVia<u32>(k3_00423190, ::game::exe::fn::avoidZone::ensureCornerClearanceScale, node->zone, {node->cornerRecord});
}
namespace {
// a corner in a way without a fork moves away from its zone by the room that the ship needs there
bool moveFromCorner(PathNode* node, float roomPositive, float roomNegative) {
    if (node->wasMoved) return false;
    node->wasMoved = 1;
    const bool hasOneBefore = !node->before != !node->beforeOther, hasOneBehind = !node->next != !node->other;
    if (!node->zone || node->side == 0 || !hasOneBefore || !hasOneBehind) return false;
    Point room;
    node->place = *callVia<const Point*>(k3_00423520, ::game::exe::fn::avoidZone::cornerOffsetPoint, node->zone, {&room, node->corner + (node->side < 0 ? 1 : 0), node->side > 0 ? roomPositive : roomNegative});
    return true;
}

// ---- after the search: only the best way stays, all in next
bool isNextBetter(const PathNode* node) {
    if (!node->isNextDone) return false;
    if (!node->isOtherDone) return true;
    if (!isComplete(node->next)) return false;
    const Arithmetic p;
    return !isComplete(node->other) || costOfOther(node, p) > costOfNext(node, p);
}
void dropFork(PathNode* node) {
    if (node->next && node->other) {
        deleteAt(isNextBetter(node) ? node->other : node->next);
    }
    if (!node->other) return;
    node->next = node->other;
    node->other = nullptr;
    node->next->beforeOther = nullptr;
    node->next->before = node;
    node->nextLength = node->otherLength;
    node->otherPenalty = 0.0f;
}
void dropNodesOnSamePlace(PathNode* node) {
    while (node->next && node->nextLength < kSamePlace) {
        PathNode* same = node->next;
        PathNode* behind = same->next;
        if (!behind) return;
        node->nextLength = same->nextLength;
        same->before = same->beforeOther = same->next = same->other = nullptr;                // so that it goes alone
        node->next = behind;
        behind->before = node;
        deleteNode(same);
    }
}
}  // namespace
void keepBestWay(PathNode* first) {
    std::vector<PathNode*> way;
    for (PathNode* node = first; node; node = node->next) {
        dropFork(node);
        node->nextPenalty = 0.0f;
        node->isNextDone = 1;
        node->isOtherDone = node->isStart = 0;
        node->choice = node->next ? kTakeNext : kNotChosen;
        node->otherLength = kNever;
        way.push_back(node);
    }
    for (size_t i = way.size(); i-- > 0;) dropNodesOnSamePlace(way[i]);      // from the end: this removes only points behind
}

// ---- points that are not needed: two on one place, or a corner that the straight way passes on its right side anyway
namespace {
float exactSquare(const Point& way) {
    const Arithmetic p;
    return static_cast<float>(p(p(double(way.y) * way.y) + p(double(way.x) * way.x)));
}
bool isNeedless(const PathNode* before, const PathNode* node, const PathNode* behind, bool* isClose) {
    constexpr float kClose = 3.0f, kAside = 10.0f, kMostAngle = 0.05f;       // metres, metres, radians
    *isClose = exactSquare(behind->place - node->place) < kClose * kClose || exactSquare(node->place - before->place) < kClose * kClose;
    if (*isClose) return true;
    const float turn = angleBetween(headingOf(behind->place - before->place), headingOf(node->place - before->place));
    const float least = std::min(kAside / std::max(before->nextLength, 1.0f), kMostAngle);
    return (turn > least && node->side > 0) || (turn < -least && node->side < 0);
}
}  // namespace
bool dropNeedless(PathNode* first) {                                         // one per call; true = there was one
    for (PathNode* node = first;; node = node->next) {
        node->nextPenalty = 0.0f;
        node->isStart = 0;
        PathNode* middle = node->next;
        if (!middle || !middle->next) return false;
        bool isClose;
        if (!isNeedless(node, middle, middle->next, &isClose)) continue;
        linkNext(node, middle->next);
        middle->before = middle->next = nullptr;
        deleteNode(middle);
        if (isClose) node->isNextDone = 1;
        return true;
    }
}

// ---- the plan
bool corridorChanged(PathPlan* plan, float left, float right) {
    constexpr float kMuch = 25.0f;
    const bool changed = plan->state > kNoPlan && (std::fabs(plan->roomLeft - left) > kMuch || std::fabs(plan->roomRight - right) > kMuch);
    plan->roomLeft = left;
    plan->roomRight = right;
    return changed;
}
void clearPlan(PathPlan* plan) {
    plan->last = nullptr;
    deleteAt(plan->first);
    plan->depth = plan->layer = 0;
    plan->state = kNoPlan;
    plan->best = kNoWayYet;
}
namespace {
PathPlanShell* startPlan(PathPlanShell* shell) {                             // the other words stay as they are
    shell->table = ::game::exe::var::rdata::rdata_D2152C;
    shell->roomLeft = shell->roomRight = 20.0f;
    shell->leaveSquare = 40.0f * 40.0f;
    shell->goalSquare = 50.0f * 50.0f;
    shell->untilCheck = 0.5f;
    shell->unknown18 = shell->slack = 0.0f;
    shell->state = kNoPlan;
    shell->first.address = shell->last.address = shell->ship.address = shell->twin.address = 0;
    shell->depth = shell->layer = 0;
    shell->best = kNoWayYet;
    pathPlans().drop(Plans::key(shell));
    return shell;
}
void endPlan(PathPlanShell* shell) {
    PathPlan* plan = pathPlanOf(shell);
    clearPlan(plan);
    native64::PathPlanMarshal::exportTo(*plan, *shell);
    shell->table = ::game::exe::var::rdata::rdata_D2152C;
    pathPlans().drop(Plans::key(shell));
}
}  // namespace
void startPlans(void* at) {
    auto* navigation = static_cast<Navigation*>(at);
    for (PathPlanShell& shell : navigation->shellPlans) startPlan(&shell);
    PathPlan &first = planOfTwo(navigation, 0), &second = planOfTwo(navigation, 1);
    navigation->shellPlans[0].twin.address = Plans::key(&navigation->shellPlans[1]);
    navigation->shellPlans[1].twin.address = Plans::key(&navigation->shellPlans[0]);
    *Choice::owners().make(Choice::key(navigation)) = {&first, &second};
    navigation->isReplanning = navigation->isAtGoal = navigation->isAtNode = 0;
    navigation->unknown300 = -1.0f;
    navigation->turnSide = navigation->groupLayer = navigation->layer = navigation->goalLayer = 0;
    navigation->untilGoalLook = 0.0f;
    navigation->goalLookedAt = {1e9f, 1e9f};
}
void endPlans(void* at) {
    auto* navigation = static_cast<Navigation*>(at);
    Choice::owners().drop(Choice::key(navigation));
    endPlan(&navigation->shellPlans[1]);
    endPlan(&navigation->shellPlans[0]);
}

// ---- the rows: the game passes its own objects
namespace {
PathNodeShell* constructNodeRow(PathNodeShell* memory, const Point* place, s32 layer) { return shellOf(startNode(memory, *place, layer)); }
PathNodeShell* deleteNodeRow(PathNodeShell* shell, u32 flags) {
    dropNode(pathNodeOf(shell));
    shell->table = ::game::exe::vtable::ShipAiPathNode;
    if (flags & 1) freeShell(shell);
    return shell;
}
void linkNextRow(PathNodeShell* node, PathNodeShell* next) { linkNext(pathNodeOf(node), pathNodeOf(next)); }
void linkOtherRow(PathNodeShell* node, PathNodeShell* other) { linkOther(pathNodeOf(node), pathNodeOf(other)); }
void chooseRow(PathNodeShell* node) { choose(pathNodeOf(node)); }
bool isCompleteRow(PathNodeShell* node) { return isComplete(pathNodeOf(node)); }
void findCornerRecordRow(PathNodeShell* node) { findCornerRecord(pathNodeOf(node)); }
bool moveFromCornerRow(PathNodeShell* node, float roomPositive, float roomNegative) { return moveFromCorner(pathNodeOf(node), roomPositive, roomNegative); }
void keepBestWayRow(PathNodeShell* node) { keepBestWay(pathNodeOf(node)); }
bool dropNeedlessRow(PathNodeShell* node) { return dropNeedless(pathNodeOf(node)); }
bool passesPositiveRow(PathPlanShell* plan) { return passesOnPositiveSide(pathPlanOf(plan)); }
bool passesNegativeRow(PathPlanShell* plan) { return passesOnNegativeSide(pathPlanOf(plan)); }
void clearPlanRow(PathPlanShell* plan) { clearPlan(pathPlanOf(plan)); }
bool corridorChangedRow(PathPlanShell* plan, float left, float right) { return corridorChanged(pathPlanOf(plan), left, right); }
PathPlanShell* deletePlanRow(PathPlanShell* plan, u32 flags) {
    endPlan(plan);
    if (flags & 1) freeShell(plan);
    return plan;
}
void* startPlansRow(u8* plans) {
    startPlans(plans - offsetof(Navigation, shellPlans));
    return plans;
}
extern "C" const x32::Fn k3a_009D92E0 = GAME_MEMBER(linkOtherRow); extern "C" void k3_009D92E0(x32::Cpu& c) { k3a_009D92E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D58F0 = GAME_MEMBER(findCornerRecordRow); extern "C" void k3_009D58F0(x32::Cpu& c) { k3a_009D58F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D5A20 = GAME_MEMBER(isCompleteRow); extern "C" void k3_009D5A20(x32::Cpu& c) { k3a_009D5A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D9550 = GAME_MEMBER(keepBestWayRow); extern "C" void k3_009D9550(x32::Cpu& c) { k3a_009D9550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D96A0 = GAME_MEMBER(dropNeedlessRow); extern "C" void k3_009D96A0(x32::Cpu& c) { k3a_009D96A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D9D40 = GAME_MEMBER(clearPlanRow); extern "C" void k3_009D9D40(x32::Cpu& c) { k3a_009D9D40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D5930 = GAME_MEMBER(chooseRow); extern "C" void k3_009D5930(x32::Cpu& c) { k3a_009D5930(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D9150 = GAME_MEMBER(constructNodeRow); extern "C" void k3_009D9150(x32::Cpu& c) { k3a_009D9150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D9230 = GAME_MEMBER(linkNextRow); extern "C" void k3_009D9230(x32::Cpu& c) { k3a_009D9230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D9DE0 = GAME_MEMBER(corridorChangedRow); extern "C" void k3_009D9DE0(x32::Cpu& c) { k3a_009D9DE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DBDF0 = GAME_MEMBER(startPlansRow); extern "C" void k3_009DBDF0(x32::Cpu& c) { k3a_009DBDF0(c); }   // K3 direct target
x32::Rep rows[] = {
    {0x9D58F0, "ai_ships", "findCornerRecord", k3a_009D58F0},
    {0x9D5930, "ai_ships", "choose", k3a_009D5930},
    {0x9D5A20, "ai_ships", "isComplete", k3a_009D5A20},
    {0x9D5AE0, "ai_ships", "passesOnPositiveSide", GAME_MEMBER(passesPositiveRow)},
    {0x9D5B90, "ai_ships", "passesOnNegativeSide", GAME_MEMBER(passesNegativeRow)},
    {0x9D9150, "ai_ships", "constructNode", k3a_009D9150},
    {0x9D91D0, "ai_ships", "deleteNode", GAME_MEMBER(deleteNodeRow)},
    {0x9D9230, "ai_ships", "linkNext", k3a_009D9230},
    {0x9D92E0, "ai_ships", "linkOther", k3a_009D92E0},
    {0x9D9390, "ai_ships", "moveFromCorner", GAME_MEMBER(moveFromCornerRow)},
    {0x9D9550, "ai_ships", "keepBestWay", k3a_009D9550},
    {0x9D96A0, "ai_ships", "dropNeedless", k3a_009D96A0},
    {0x9D9CC0, "ai_ships", "startPlan", GAME_MEMBER(startPlan)},
    {0x9D9D40, "ai_ships", "clearPlan", k3a_009D9D40},
    {0x9D9DE0, "ai_ships", "corridorChanged", k3a_009D9DE0},
    {0x9DBDB0, "ai_ships", "endPlan", GAME_MEMBER(endPlan)},
    {0x9DBDF0, "ai_ships", "startPlans", k3a_009DBDF0},
    {0x9DBEF0, "ai_ships", "deletePlan", GAME_MEMBER(deletePlanRow)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
