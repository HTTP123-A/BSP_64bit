// path_nodes.cpp - the planned way of a ship: linking its points, choosing at forks, cutting what is not needed.
#include "ship_navigation.h"
#include <vector>

namespace game::ai {
float headingOf(const Point& way) {                                          // 0 = north, clockwise, 0 .. 2 pi
    const float heading = kPi / 2.0f - std::atan2(way.y, way.x);
    return heading < 0.0f ? heading + 2.0f * kPi : heading;
}
namespace {
constexpr float kNever = 999999.0f, kNoWayYet = 1e7f, kSamePlace = 1.0f;     // the last one in metres

void deleteNode(PathNode* node) { if (node) callVirtual(node, 0, {1}); }
float costOfNext(const PathNode* node) { return node->next->costBehind + node->nextLength + node->nextPenalty; }
float costOfOther(const PathNode* node) { return node->other->costBehind + node->otherLength + node->otherPenalty; }

PathNode* constructNode(PathNode* node, const Point* place, u32 unknown) {
    constexpr u32 kTable = 0xD214F4;
    std::memset(static_cast<void*>(node), 0, sizeof *node);
    node->table = kTable;
    node->corner = -1;
    node->place = *place;
    node->unknown40 = unknown;
    return node;
}
void linkNext(PathNode* node, PathNode* next) {
    if (!next) return;
    setRef(node->next, next);
    setRef(next->before, node);
    node->nextLength = lengthOf(node->place - next->place);
    node->isNextDone = node->nextLength < kSamePlace;
}
void linkOther(PathNode* node, PathNode* other) {
    if (!other) return;
    setRef(node->other, other);
    setRef(other->beforeOther, node);
    node->otherLength = lengthOf(node->place - other->place);
    node->isOtherDone = node->otherLength < kSamePlace;
}
void choose(PathNode* node) {                                                // the cheaper way; equal = next
    if (node->choice != kNotChosen) return;
    if (!node->next) node->choice = node->other ? kTakeOther : kNotChosen;
    else node->choice = node->other && costOfOther(node) < costOfNext(node) ? kTakeOther : kTakeNext;
}
bool isComplete(const PathNode* node) {                                      // at least one way leads to the goal without a gap
    if (!node->next && !node->other) return true;
    return (node->isNextDone && node->next && isComplete(node->next.get())) || (node->isOtherDone && node->other && isComplete(node->other.get()));
}
bool passes(const PathPlan* plan, s32 side) {
    for (PathNode* node = plan->first.get(); node && (node->next || node->other);) {
        if (node->side * side > 0) return true;
        choose(node);
        node = node->other && node->choice == kTakeOther ? node->other.get() : node->choice == kTakeNext ? node->next.get() : nullptr;
    }
    return false;
}
}  // namespace
bool passesOnNegativeSide(const PathPlan* plan) { return passes(plan, -1); }
bool passesOnPositiveSide(const PathPlan* plan) { return passes(plan, 1); }
namespace {
void findCornerRecord(PathNode* node) {
    if (node->cornerRecord || !node->zone || node->corner < 0) return;
    node->cornerRecord.address = call(0x417610, node->zone, {node->corner + (node->side < 0 ? 1 : 0)});
    call(0x423190, node->zone, {node->cornerRecord});
}
// a corner in a way without a fork moves away from its zone by the room that the ship needs there
bool moveFromCorner(PathNode* node, float roomPositive, float roomNegative) {
    if (node->wasMoved) return false;
    node->wasMoved = 1;
    const bool hasOneBefore = !node->before != !node->beforeOther, hasOneBehind = !node->next != !node->other;
    if (!node->zone || node->side == 0 || !hasOneBefore || !hasOneBehind) return false;
    Point room;
    node->place = *call<const Point*>(0x423520, node->zone, {&room, node->corner + (node->side < 0 ? 1 : 0), node->side > 0 ? roomPositive : roomNegative});
    return true;
}

// ---- after the search: only the best way stays, all in next
bool isNextBetter(const PathNode* node) {
    if (!node->isNextDone) return false;
    if (!node->isOtherDone) return true;
    if (!isComplete(node->next.get())) return false;
    return !isComplete(node->other.get()) || costOfOther(node) > costOfNext(node);
}
void dropFork(PathNode* node) {
    if (node->next && node->other) {
        Ref<PathNode>& worse = isNextBetter(node) ? node->other : node->next;
        deleteNode(worse.get());
        worse.address = 0;
    }
    if (!node->other) return;
    node->next = node->other;
    node->other.address = 0;
    node->next->beforeOther.address = 0;
    setRef(node->next->before, node);
    node->nextLength = node->otherLength;
    node->otherPenalty = 0.0f;
}
void dropNodesOnSamePlace(PathNode* node) {
    while (node->next && node->nextLength < kSamePlace) {
        PathNode* same = node->next.get();
        PathNode* behind = same->next.get();
        if (!behind) return;
        node->nextLength = same->nextLength;
        same->before.address = same->beforeOther.address = same->next.address = same->other.address = 0;                // so that it goes alone
        deleteNode(same);
        setRef(node->next, behind);
        setRef(behind->before, node);
    }
}
void keepBestWay(PathNode* first) {
    std::vector<PathNode*> way;
    for (PathNode* node = first; node; node = node->next.get()) {
        dropFork(node);
        node->nextPenalty = 0.0f;
        node->isNextDone = 1;
        node->isOtherDone = node->unknown45 = 0;
        node->choice = node->next ? kTakeNext : kNotChosen;
        node->otherLength = kNever;
        way.push_back(node);
    }
    for (size_t i = way.size(); i-- > 0;) dropNodesOnSamePlace(way[i]);      // from the end: this removes only points behind
}

// ---- points that are not needed: two on one place, or a corner that the straight way passes on its right side anyway
bool isNeedless(const PathNode* before, const PathNode* node, const PathNode* behind, bool* isClose) {
    constexpr float kClose = 3.0f, kAside = 10.0f, kMostAngle = 0.05f;       // metres, metres, radians
    *isClose = squareOf(behind->place, node->place) < kClose * kClose || squareOf(node->place, before->place) < kClose * kClose;
    if (*isClose) return true;
    const float turn = angleBetween(headingOf(behind->place - before->place), headingOf(node->place - before->place));
    const float least = std::min(kAside / std::max(before->nextLength, 1.0f), kMostAngle);
    return (turn > least && node->side > 0) || (turn < -least && node->side < 0);
}
bool dropNeedless(PathNode* first) {                                         // one per call; true = there was one
    for (PathNode* node = first;; node = node->next.get()) {
        node->nextPenalty = 0.0f;
        node->unknown45 = 0;
        PathNode* middle = node->next.get();
        if (!middle || !middle->next) return false;
        bool isClose;
        if (!isNeedless(node, middle, middle->next.get(), &isClose)) continue;
        linkNext(node, middle->next.get());
        middle->before.address = middle->next.address = 0;
        deleteNode(middle);
        if (isClose) node->isNextDone = 1;
        return true;
    }
}

// ---- the plan
bool corridorChanged(PathPlan* plan, float left, float right) {
    constexpr float kMuch = 25.0f;
    const bool changed = plan->state > 0 && (std::fabs(plan->roomLeft - left) > kMuch || std::fabs(plan->roomRight - right) > kMuch);
    plan->roomLeft = left;
    plan->roomRight = right;
    return changed;
}
}  // namespace
void clearPlan(PathPlan* plan) {
    deleteNode(plan->first.get());
    plan->first.address = plan->current.address = 0;
    plan->unknown34 = plan->unknown38 = 0.0f;
    plan->state = 0;
    plan->best = kNoWayYet;
}

namespace {
x32::Rep rows[] = {
    {0x9D58F0, "ai_ships", "findCornerRecord", GAME_MEMBER(findCornerRecord)},
    {0x9D5930, "ai_ships", "choose", GAME_MEMBER(choose)},
    {0x9D5A20, "ai_ships", "isComplete", GAME_MEMBER(isComplete)},
    {0x9D5AE0, "ai_ships", "passesOnPositiveSide", GAME_MEMBER(passesOnPositiveSide)},
    {0x9D5B90, "ai_ships", "passesOnNegativeSide", GAME_MEMBER(passesOnNegativeSide)},
    {0x9D9150, "ai_ships", "constructNode", GAME_MEMBER(constructNode)},
    {0x9D9230, "ai_ships", "linkNext", GAME_MEMBER(linkNext)},
    {0x9D92E0, "ai_ships", "linkOther", GAME_MEMBER(linkOther)},
    {0x9D9390, "ai_ships", "moveFromCorner", GAME_MEMBER(moveFromCorner)},
    {0x9D9550, "ai_ships", "keepBestWay", GAME_MEMBER(keepBestWay)},
    {0x9D96A0, "ai_ships", "dropNeedless", GAME_MEMBER(dropNeedless)},
    {0x9D9D40, "ai_ships", "clearPlan", GAME_MEMBER(clearPlan)},
    {0x9D9DE0, "ai_ships", "corridorChanged", GAME_MEMBER(corridorChanged)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
