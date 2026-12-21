// path_search.cpp - the search of a way round the forbidden zones: from the ship straight to the goal, and at each zone in the way two new points, round its left and round its right corner.
#include "ship_navigation.h"
#include "exact_math.h"
#include "director.h"
#include "../shared/geometry.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <algorithm>
#include <cfloat>

namespace game::ai {
namespace {
// ---- what it asks the zones; the points lie on the game's stack
struct ZoneList;
struct ZoneGroup;
const ZoneList* zones() { return callVia<const ZoneList*>(k3_004218E0, ::game::exe::fn::zones::all, 0); }
struct Crossing { Point from, to, left, right; Zone* zone; s32 edge, leftCorner, rightCorner, free; };                     // the first zone on a straight way and the corners round it
struct CrossingPlaces { Point from, to, left, right; Ref<Zone> zone; s32 edge, leftCorner, rightCorner; };
bool findCrossing(const Point& from, const Point& to, s32 layer, Crossing* found) {
    OnGameStack<CrossingPlaces> at;
    at->from = from;
    at->to = to;
    if (!callVia<bool>(k3_00417E90, ::game::exe::fn::ai::BSP_AvoidZoneManager_SegmentHit, zones(), {layer, &at->from, &at->to, &at->zone, &at->edge})) return false;
    *found = {from, to, {}, {}, at->zone.get(), at->edge, -1, -1, 0};
    return true;
}
void findCorners(Crossing* found, s32 fromCorner, s32 side, float room) {
    constexpr float kFar = 9999.0f;
    OnGameStack<CrossingPlaces> at;
    at->left = at->right = {kFar, kFar};
    at->leftCorner = at->rightCorner = -1;
    found->free = callVia<s32>(k3_00422500, ::game::exe::fn::ai::BSP_AvoidZone_TangentCorners, found->zone,
        {found->to.x, found->to.y, found->edge, fromCorner, side, room, &at->left, &at->right, &at->leftCorner, &at->rightCorner});
    found->left = at->left;
    found->right = at->right;
    found->leftCorner = at->leftCorner;
    found->rightCorner = at->rightCorner;
}
Zone* zoneAt(const Point& place, s32 layer) {
    OnGameStack<Point> at;
    *at.operator->() = place;
    return callVia<Zone*>(k3_00417E40, ::game::exe::fn::ai::BSP_AvoidZoneManager_ZoneContainingPoint, zones(), {at.operator->(), layer});
}
struct TwoPlaces { Point from, to; };
Point outOf(Zone* zone, const Point& place, float room) {
    OnGameStack<TwoPlaces> at;
    at->from = place;
    return *callVia<const Point*>(k3_00417580, ::game::exe::fn::ai::BSP_AvoidZone_PushPointOutside, zone, {&at->to, &at->from, room, 1});
}
Point nearestShore(const ZoneGroup* group, const Point& place) {
    constexpr float kFar = 100000.0f;
    OnGameStack<TwoPlaces> at;
    at->from = place;
    callVia<u32>(k3_0041B840, ::game::exe::fn::units::nearestBoundary, group, {&at->to, &at->from, kFar, 1.0f});
    return at->to;
}
bool isOffTheMap(const Point& place) {
    OnGameStack<Vec3> at;
    *at.operator->() = {place.x, 0.0f, place.y};
    return isOutsideMap(*at.operator->());
}

// ---- one step along one straight way: true = a zone lies on it. Then up to two new points, round its left and its right corner
bool probeWay(PathNode* node, bool probesOther, PathNode** left, PathNode** right, float room) {
    const PathNode* end = probesOther ? node->other : node->next;
    Crossing hit;
    if (!findCrossing(node->place, end->place, node->layer, &hit)) return false;
    findCorners(&hit, node->zone == hit.zone ? node->corner : -1, end->zone == hit.zone ? end->side : 0, room);
    const float straight = headingOf(end->place - node->place);
    const auto turnTo = [&](const Point& corner) { return angleBetween(straight, headingOf(corner - node->place)); };
    if (hit.leftCorner >= 0 && (isOffTheMap(hit.left) || turnTo(hit.left) < 0.0f)) hit.leftCorner = -1;
    if (hit.rightCorner >= 0 && (isOffTheMap(hit.right) || turnTo(hit.right) > 0.0f)) hit.rightCorner = -1;
    const auto corner = [&](const Point& place, s32 number, s8 side) {
        PathNode* added = newNode(place, node->layer);
        added->zone = hit.zone;
        added->corner = static_cast<s16>(number);
        added->side = side;
        findCornerRecord(added);
        return added;
    };
    const bool addsLeft = hit.free <= 0 && hit.leftCorner >= 0, addsRight = hit.free >= 0 && hit.rightCorner >= 0;
    if (addsLeft) *left = corner(hit.left, hit.leftCorner, -1);
    if (addsRight) *right = corner(hit.right, hit.rightCorner, 1);
    if (!addsLeft && !addsRight) node->isBlocked = 1;
    return true;
}
float squareBetween(const Point& a, const Point& b) {
    const Arithmetic p;
    const Point way = a - b;
    return static_cast<float>(p(p(double(way.y) * way.y) + p(double(way.x) * way.x)));
}
// the new point is the old end again, or it lies where the way begins
PathNode* unlessNeedless(PathNode* added, const PathNode* node, const PathNode* end) {
    constexpr float kClose = 5.0f;                                           // metres
    if (!added) return nullptr;
    if ((added->zone != end->zone || added->corner != end->corner) && !(squareBetween(node->place, added->place) < kClose * kClose)) return added;
    deleteNode(added);
    return nullptr;
}
// the first gap on the chosen way: pass the zone there on both sides
void expand(PathNode* node, float room) {
    constexpr s32 kDeepest = 150;
    for (s32 depth = 1; node->next || node->other; ++depth) {
        choose(node);
        const bool takesOther = node->choice != kTakeNext;
        u8& isDone = takesOther ? node->isOtherDone : node->isNextDone;
        PathNode*& end = takesOther ? node->other : node->next;
        if (isDone) {
            node = end;
            continue;
        }
        PathNode *left = nullptr, *right = nullptr;
        if (!probeWay(node, takesOther, &left, &right, room) || depth >= kDeepest) {                                       // at the greatest depth the exe forgets the new points, too
            isDone = 1;
            return;
        }
        right = unlessNeedless(right, node, end);
        left = unlessNeedless(left, node, end);
        if (!left && !right) {
            isDone = 1;
            return;
        }
        const auto link = takesOther ? linkOther : linkNext;
        (takesOther ? end->beforeOther : end->before) = nullptr;
        if (!left || !right) {
            PathNode* only = left ? left : right;
            link(only, end);
            link(node, only);
            return;
        }
        if (takesOther ? end->before : end->beforeOther) {                   // both places of the end are needed: a second point stands before it
            PathNode* second = newNode(end->place, end->layer);
            link(second, end);
            end = second;
        }
        linkOther(left, end);
        linkNext(right, end);
        if (!(takesOther ? node->next : node->other)) {                      // the fork begins here
            linkNext(node, left);
            linkOther(node, right);
            return;
        }
        PathNode* fork = newNode(node->place, node->layer);
        linkNext(fork, left);
        linkOther(fork, right);
        link(node, fork);
        return;
    }
}

// ---- what each way costs: its length, the turn at the start and each change from one side to the other
struct TurnCosts { u8 unknown000[0x6F0]; float firstAngle, lastAngle, most; };                                             // of the game's settings: no cost up to the first angle ?
float turnCost(const PathNode* from, const Point& place) {
    const auto* settings = callVia<const TurnCosts*>(k3_00424C40, ::game::exe::fn::settings::get, 0);
    return interpolateClamped(settings->firstAngle, 0.0f, settings->lastAngle, settings->most, std::fabs(angleBetween(headingOf(place - from->place), from->heading)));
}
float costOf(PathNode* node, float sideChange) {
    constexpr float kSamePlace = 10.0f, kMostTurnShare = 0.2f;               // metres; of the way's cost
    const Arithmetic p;
    node->choice = kNotChosen;
    node->nextPenalty = node->otherPenalty = 0.0f;
    if (node->isBlocked) return node->costBehind = FLT_MAX;
    if (node->isStart) {
        const auto startsThere = [node](PathNode* behind, float length) {    // it is still the ship's place
            if (!behind || !(length < kSamePlace)) return;
            behind->isStart = 1;
            behind->heading = node->heading;
        };
        startsThere(node->next, node->nextLength);
        startsThere(node->other, node->otherLength);
        if (node->next && !node->next->isStart) node->nextPenalty = turnCost(node, node->next->place);
        if (node->other && !node->other->isStart) node->otherPenalty = turnCost(node, (node->next ? node->next : node->other)->place);             // the exe takes the next point here, too; without one (9EC3CB) it reads address 18h and stops
    }
    if (!node->next && !node->other) {                                       // the goal
        node->costBehind = node->nextLength = node->otherLength = 0.0f;
        node->isStart = 0;
        return 0.0f;
    }
    const auto wayCost = [&](PathNode* behind, float length, float& penalty) {
        const float way = static_cast<float>(p(double(costOf(behind, sideChange)) + length));
        penalty = std::min(penalty, static_cast<float>(p(way * double(kMostTurnShare))));
        const float cost = static_cast<float>(p(double(penalty) + way));
        return node->side * behind->side < 0 ? static_cast<float>(p(double(cost) + sideChange)) : cost;
    };
    if (!node->next) {
        node->costBehind = wayCost(node->other, node->otherLength, node->otherPenalty);
        node->choice = kTakeOther;
    } else if (!node->other) {
        node->costBehind = wayCost(node->next, node->nextLength, node->nextPenalty);
        node->choice = kTakeNext;
    } else {
        const float next = wayCost(node->next, node->nextLength, node->nextPenalty), other = wayCost(node->other, node->otherLength, node->otherPenalty);
        node->costBehind = other > next ? next : other;
        node->choice = other > next ? kTakeNext : kTakeOther;
    }
    return node->costBehind;
}

// ---- the plan
bool hasGoalMoved(const PathPlan* plan, const Point& to) { return !(squareBetween(to, plan->goal) < plan->goalSquare); }
// the ship has run so far from the first leg that the way must be planned anew; looked at now and then
bool hasLeftWay(PathPlan* plan, const Point& ship) {
    constexpr float kMostSeconds = 1.5f, kReach = 100.0f;
    if (!(plan->untilCheck <= 0.0f)) return false;
    const Arithmetic p;
    const PathNode* first = plan->first;
    const Point run = ship - first->place, leg = first->next->place - first->place;
    if (!(static_cast<float>(p(p(double(run.y) * run.y) + p(double(run.x) * run.x))) > plan->leaveSquare)) return false;
    plan->untilCheck = kMostSeconds;
    if (const Ship* ours = plan->ship) plan->untilCheck = std::min(kMostSeconds, std::min(kReach, ours->halfLength) / ours->type->topSpeed);
    const float length = exactLength(leg);
    const Point direction{leg.x / length, leg.y / length};
    const float along = static_cast<float>(p(p(double(direction.y) * run.y) + p(double(direction.x) * run.x)));
    if (!(along > 0.0f)) return true;
    return squareBetween(ship, direction * along + first->place) > plan->leaveSquare;
}
void startSearch(PathPlan* plan, const Point& from, const Point& to, s32 layer) {
    constexpr float kOpenSea = 1e7f, kGoalRoom = 10.0f, kStartRoom = 5.0f;   // metres
    Point goal = to, start = from;
    plan->goal = to;
    plan->layer = layer;
    plan->best = kOpenSea;
    plan->state = kSearches;
    if (Zone* zone = zoneAt(goal, layer)) {
        goal = outOf(zone, goal, kGoalRoom);
        plan->best = 0.0f;
    } else if (const ZoneGroup* group = callVia<const ZoneGroup*>(k3_004120D0, ::game::exe::fn::zones::ofKind, zones(), {layer})) {
        const float shore = exactLength(nearestShore(group, goal) - goal);
        if (shore >= 1.0f) plan->best = shore;
    }
    if (Zone* zone = zoneAt(start, layer)) start = outOf(zone, start, kStartRoom);
    plan->first = newNode(start, layer);
    plan->last = newNode(goal, layer);
    linkNext(plan->first, plan->last);
    plan->first->heading = callVirtualFloat(plan->ship, 20);
    plan->first->isStart = 1;
}
}  // namespace
bool requestPlan(PathPlan* plan, const Point& from, const Point& to, s32 layer) {                                          // true = this plan holds for that way
    if (plan->state == kGivenUp) return false;
    if (plan->state != kNoPlan) {
        if (plan->layer != layer) return false;
        if (plan->state > kWayFound) {
            if (!plan->first || !plan->first->next) {
                clearPlan(plan);
                return true;
            }
            return !hasGoalMoved(plan, to) && !hasLeftWay(plan, from);
        }
        if (plan->last) return !hasGoalMoved(plan, to);
        clearPlan(plan);
    }
    startSearch(plan, from, to, layer);
    return true;
}
void workOnPlan(PathPlan* plan, float seconds) {                             // one step of the work per call
    plan->untilCheck -= seconds;
    if (plan->state == kNoPlan || plan->state == kGivenUp || plan->state == kPlanned) return;
    if (!plan->ship) {
        plan->state = kGivenUp;
        return;
    }
    switch (plan->state) {
    case kSearches: case kSearchesAgain:
        costOf(plan->first, plan->slack);
        expand(plan->first, global<float>(::game::exe::var::data::data_E0E304));
        if (isComplete(plan->first)) plan->state = kWayFound;
        break;
    case kWayFound:
        keepBestWay(plan->first);
        plan->state = kOneWay;
        plan->depth = 0;
        break;
    case kOneWay: plan->state = dropNeedless(plan->first) ? kSearchesAgain : kSmoothed; break;
    case kSmoothed: plan->state = kPlanned; break;
    }
}
void refreshPath(Navigation* navigation, float seconds) {                    // a new way is worked out on the second plan while the ship follows the first; then they change places
    constexpr float kRoom = 20.0f, kMostRoom = 600.0f;                       // metres on each side
    const Point goal = steeringOf(navigation).goal;
    PlanChoice& plans = planChoiceOf(navigation);
    const auto ask = [&](PathPlan* plan) { return requestPlan(plan, navigation->place, goal, navigation->layer); };
    float left = kRoom, right = kRoom;
    if (isLedByPlayer(navigation->ship.get())) {                             // a whole formation must pass
        left = std::min(groupExtentAhead(navigation) + kRoom, kMostRoom);
        right = std::min(groupExtentAstern(navigation) + kRoom, kMostRoom);
    }
    if (corridorChanged(plans.followed, left, right)) navigation->isReplanning = 1;
    if (corridorChanged(plans.worked, left, right)) navigation->isReplanning = 1;
    if (!navigation->isReplanning && plans.followed->state == kNoPlan && plans.worked->state == kNoPlan) {
        ask(plans.worked);
        navigation->isReplanning = 1;
    }
    if (!navigation->isReplanning) {
        if (ask(plans.followed)) return workOnPlan(plans.followed, seconds);
        if (plans.followed->state != kNoPlan) plans.followed->state = kGivenUp;
        navigation->isReplanning = 1;
        clearPlan(plans.worked);
        ask(plans.worked);
        return;
    }
    if (plans.worked->state != kSearches && plans.worked->state <= kWayFound) {
        if (plans.worked->state == kGivenUp) clearPlan(plans.worked);
        ask(plans.worked);
    }
    workOnPlan(plans.worked, seconds);
    if (plans.worked->state <= kWayFound) return;
    navigation->isReplanning = 0;
    std::swap(plans.followed, plans.worked);
}

namespace {
bool probeWayRow(PathNodeShell* node, s32 choice, Ref<PathNodeShell>* left, Ref<PathNodeShell>* right, float room) {
    PathNode *toLeft = nullptr, *toRight = nullptr;
    const bool isHit = probeWay(pathNodeOf(node), choice != kTakeNext, &toLeft, &toRight, room);
    if (toLeft) left->address = toLeft->shellAddress;
    if (toRight) right->address = toRight->shellAddress;
    return isHit;
}
void expandRow(PathNodeShell* node, float room, s32) { expand(pathNodeOf(node), room); }                                   // the exe's depth: 0 from every caller
float costOfRow(PathNodeShell* node, float sideChange) { return costOf(pathNodeOf(node), sideChange); }
bool requestPlanRow(PathPlanShell* plan, const Point* from, const Point* to, s32 layer, float) { return requestPlan(pathPlanOf(plan), *from, *to, layer); }
void workOnPlanRow(PathPlanShell* plan, float seconds) { workOnPlan(pathPlanOf(plan), seconds); }
extern "C" const x32::Fn k3a_009E3040 = GAME_MEMBER(probeWayRow); extern "C" void k3_009E3040(x32::Cpu& c) { k3a_009E3040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E3330 = GAME_MEMBER(expandRow); extern "C" void k3_009E3330(x32::Cpu& c) { k3a_009E3330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EC280 = GAME_MEMBER(costOfRow); extern "C" void k3_009EC280(x32::Cpu& c) { k3a_009EC280(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E3780 = GAME_MEMBER(requestPlanRow); extern "C" void k3_009E3780(x32::Cpu& c) { k3a_009E3780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EC680 = GAME_MEMBER(workOnPlanRow); extern "C" void k3_009EC680(x32::Cpu& c) { k3a_009EC680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009ED3E0 = GAME_MEMBER(refreshPath); extern "C" void k3_009ED3E0(x32::Cpu& c) { k3a_009ED3E0(c); }   // K3 direct target
x32::Rep rows[] = {
    {0x9E3040, "ai_ships", "probeWay", k3a_009E3040},
    {0x9E3330, "ai_ships", "expand", k3a_009E3330},
    {0x9E3780, "ai_ships", "requestPlan", k3a_009E3780},
    {0x9EC280, "ai_ships", "costOf", k3a_009EC280},
    {0x9EC680, "ai_ships", "workOnPlan", k3a_009EC680},
    {0x9ED3E0, "ai_ships", "refreshPath", k3a_009ED3E0},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
