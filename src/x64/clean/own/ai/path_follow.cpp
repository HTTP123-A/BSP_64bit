// path_follow.cpp - where a ship steers on its planned way: past the next corner on a circle that it can turn, and how far it still is to the goal.
#include "ship_navigation.h"
#include "exact_math.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <algorithm>

namespace game::ai {
namespace {
struct ShipOrders { u8 unknown000[2712]; u8 orders[2][84]; u32 now; };       // of a ship: now = the one in force
float turnLimitAt(const Ship* ship, const ZoneCorner* corner) {
    const auto* own = reinterpret_cast<const ShipOrders*>(ship);
    return callFloatVia(k3_00811D80, ::game::exe::fn::other::BSP_UnitAiOrder_TurnLimitAt, own->orders + own->now, {&corner->place});
}
struct TwoEnds { Point from, to, hit; };
bool isFree(const Point& from, const Point& to, s32 layer) {
    OnGameStack<TwoEnds> at;
    at->from = from;
    at->to = to;
    const void* zones = callVia<const void*>(k3_004218E0, ::game::exe::fn::zones::all, 0);
    return !callVia<bool>(k3_00417EF0, ::game::exe::fn::ai::BSP_AvoidZoneManager_SegmentHitPoint, zones, {layer, &at->from, &at->to, &at->hit});
}
Point quarterTurn(const Point& way, bool toLeft) { return toLeft ? Point{way.y, -way.x} : Point{-way.y, way.x}; }

// the circle that touches both legs at the corner from inside: steer for where the line from the ship touches it
Point passCorner(PathPlan* plan, const PathNode* node, const PathNode* point, const Point& corner, const Point& ahead, float aheadLength, const Point& ship, float turn, bool* isPast) {
    constexpr float kStraight = 1e-6f;
    const Arithmetic p;
    const Point back = corner - node->place;
    const float backLength = -exactLength(back);
    const Point half = Point{back.x / backLength, back.y / backLength} + Point{ahead.x / aheadLength, ahead.y / aheadLength};
    Point inside = half;
    float length = exactLength(half);
    if (kStraight > length) {                                                // the way runs straight on: across it
        inside = quarterTurn(ahead, point->side < 0);
        length = aheadLength;
    }
    inside = {inside.x / length, inside.y / length};
    const Point beside = ship - point->place;
    const auto across = [&](const Point& way) { return static_cast<float>(p(p(double(way.x) * -ahead.y) + p(double(way.y) * ahead.x))); };
    *isPast = -1.0 > p(double(across(beside)) * across(inside));
    const Circle circle{corner + inside * turn, turn};
    plan->turnCentre = circle.centre;
    plan->turnRadius = turn;
    Point first = circle.centre, second = inside * turn;
    tangentPoints(&circle, &ship, &first, &second);
    return point->side < 0 ? second : first;
}
}  // namespace

void nextPathPoint(PathPlan* plan, PathLeg* leg) {
    constexpr double kTurnRoom = 1.5, kShipRoom = 0.75;                      // of the turning circle, of the ship
    constexpr float kLeastWay = 0.1f;
    const Arithmetic p;
    const Point ship = leg->from;
    plan->turnCentre = plan->ahead = ship;
    plan->turnRadius = 1.0f;
    leg->turnSide = 0;
    leg->cornerRecord.address = 0;
    if (!plan->first) {
        plan->depth = 0;
        leg->to = leg->corner = ship;
        leg->isPlanned = leg->isLast = 0;
        return;
    }
    leg->isPlanned = 1;
    PathNode* node = plan->first;
    const auto pointAfter = [](PathNode* from) {
        choose(from);
        return chosenAfter(from);
    };
    for (s32 passed = plan->depth; passed > 0; --passed) node = pointAfter(node);
    PathNode* point = pointAfter(node);
    const PathNode* behind = point ? pointAfter(point) : nullptr;
    leg->isLast = !behind;
    if (!point) {
        leg->to = ship;
        return;
    }
    if (!behind) behind = point;
    Point corner = point->place;
    if (const ZoneCorner* record = point->cornerRecord) corner = record->out * turnLimitAt(plan->ship, record) + record->place;
    const Point ahead = behind->place - corner;
    const float length = exactLength(corner - ship), aheadLength = exactLength(ahead);
    const float turn = static_cast<float>(p(callFloatVia(k3_0082E850, ::game::exe::fn::ship::turnRadius, plan->ship->type) * kTurnRoom));
    const float close = static_cast<float>(p(plan->ship->halfLength * kShipRoom));
    const bool goesOn = point->next || point->other;
    bool isPast = false;
    Point to = corner;
    if (!goesOn || 1.0f > aheadLength) leg->isLast = 1;
    else {
        leg->isLast = 0;
        leg->corner = corner;
        to = passCorner(plan, node, point, corner, ahead, aheadLength, ship, turn, &isPast);
    }
    const Point way = to - ship;
    float reach = close;
    if (!goesOn) reach = std::min(close, length);
    else if ((turn > length || isPast) && isFree(ship, behind->place, plan->layer)) ++plan->depth;                         // the corner is passed
    if (!leg->isLast) {
        leg->turnSide = point->side > 0 ? 2 : point->side != 0;
        setRef(leg->cornerRecord, point->cornerRecord);
    }
    const float share = std::max(length, reach) / std::max(exactLength(way), kLeastWay);
    plan->ahead = leg->to = way * share + ship;
}
float remainingLength(const PathPlan* plan, const Point& place) {
    const Arithmetic p;
    PathNode* node = plan->first;
    if (!node) return 0.0f;
    for (s32 passed = plan->depth; passed >= 0 && node; --passed) {
        choose(node);
        node = chosenAfter(node);
    }
    if (!node) node = plan->last;
    return static_cast<float>(p(double(node->costBehind) + exactLength(place - node->place)));
}

namespace {
void nextPathPointRow(PathPlanShell* plan, PathLeg* leg) { nextPathPoint(pathPlanOf(plan), leg); }
float remainingLengthRow(PathPlanShell* plan, const Point* place) { return remainingLength(pathPlanOf(plan), *place); }
extern "C" const x32::Fn k3a_009E3C00 = GAME_MEMBER(nextPathPointRow); extern "C" void k3_009E3C00(x32::Cpu& c) { k3a_009E3C00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D9E50 = GAME_MEMBER(remainingLengthRow); extern "C" void k3_009D9E50(x32::Cpu& c) { k3a_009D9E50(c); }   // K3 direct target
x32::Rep rows[] = {
    {0x9D9E50, "ai_ships", "remainingLength", k3a_009D9E50},
    {0x9E3C00, "ai_ships", "nextPathPoint", k3a_009E3C00},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
