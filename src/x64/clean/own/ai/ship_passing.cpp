// ship_passing.cpp - the way between the ships near by: the free headings on both sides of the ship's own, and whether its turn is free.
#include "zone_search.h"
#include "ship_navigation.h"
#include "neighbour.h"
#include "avoid_settings.h"
#include "own/weapons/director/state/orders.h"
#include "own/weapons/director/state/settings.h"
#include <utility>
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai {
namespace {
constexpr float kNoLimit = 3.14f, kFar = 1e8f, kCloseWatch = 3.0f;           // radians; a square, metres; seconds
float minus(float a, float b) { return callFloatVia(k3_00438B10, ::game::exe::fn::math::turnBetween, 0, {a, b}); }          // angles, -pi .. pi
float plus(float a, float b) { return callFloatVia(k3_00438AA0, ::game::exe::fn::math::addWrappedAngle, 0, {a, b}); }
Point against(const Point& way) { return {-0.0f - way.x, -0.0f - way.y}; }

// ---- 0x9EF350: the neighbours ahead that are passed left bound the free headings from above, those passed right from below. The nearest ones
// count first; when nothing is left between the bounds, the nearer side wins.
struct SideBound {
    Neighbour* nearest = nullptr;
    int count = 0;
    float square = 0.0f, turn = 0.0f;                                        // how far away the one is that gives the bound; the bound, from the ship's heading
    void add(Neighbour* one) {
        if (count++ == 0 || square > one->square) nearest = one, square = one->square, turn = one->bearing;
    }
};
void choosePassing(Navigation* navigation) {
    auto& nearby = neighboursOf(navigation);
    if (nearby.empty()) return;
    bool counts[3];
    for (s32 side = 0; side < 3; ++side) counts[side] = sideCounts(navigation, side);
    const bool isAstern = navigation->gear == kAstern;
    SideBound left, right;
    for (Neighbour* one : nearby) {
        one->isInWindow = one->isChosen = 0;
        const Ship* ship = shipOf(*one);
        if (one->passSide == kNoSide || !ship || ship->removed || !counts[ship->side]) continue;
        lookAtCorner(*one, navigation->place, isAstern ? against(navigation->ahead) : navigation->ahead);
        if (!one->isInWindow || one->isIgnored) continue;
        one->isChosen = 1;
        (one->passSide == kPassLeft ? left : right).add(one);
    }
    if (left.count == 0 && right.count == 0) return;
    if (right.nearest) right.nearest->isChosen = 0;
    if (left.nearest) left.nearest->isChosen = 0;
    float heading = headingOf(static_cast<const Unit*>(navigation->ship.get()));
    if (isAstern) heading = plus(heading, kPi);
    if (right.count == 0) right.turn = minus(heading, kNoLimit);
    else if (left.count == 0) left.turn = plus(heading, kNoLimit);
    right.turn = minus(right.turn, heading);
    left.turn = minus(left.turn, heading);

    for (int rest = left.count + right.count - (left.count == 0 || right.count == 0 ? 1 : 2); rest > 0 && left.turn > right.turn; --rest) {
        Neighbour *nextLeft = nullptr, *nextRight = nullptr;
        float squareLeft = kFar, squareRight = kFar;
        for (Neighbour* one : nearby) {
            if (!one->isChosen || !one->isInWindow || one->isIgnored) continue;
            if (one->passSide == kPassLeft && squareLeft > one->square) squareLeft = one->square, nextLeft = one;
            if (one->passSide == kPassRight && squareRight > one->square) squareRight = one->square, nextRight = one;
        }
        const bool takesRight = squareLeft > squareRight;
        Neighbour* next = takesRight ? nextRight : nextLeft;
        if (!next) continue;
        next->isChosen = 0;
        const float turn = minus(next->bearing, heading);
        if (takesRight ? turn > right.turn : left.turn > turn) {
            SideBound& bound = takesRight ? right : left;
            bound.turn = turn;
            bound.square = next->square;
        }
    }
    if (right.turn > left.turn) {
        constexpr double kApart = 0.009999999776482582;
        if (right.square >= left.square) right.turn = static_cast<float>(double(left.turn) - kApart);
        else left.turn = static_cast<float>(double(right.turn) + kApart);
    }
    const float nearest = right.count == 0 ? left.square : left.count == 0 ? right.square : left.square > right.square ? right.square : left.square;
    navigation->unknown33C = static_cast<float>(std::sqrt(double(nearest)));
    const float wanted = minus(navigation->wantedHeading, heading);
    navigation->wantedHeading = plus(heading, right.turn > wanted ? right.turn : wanted > left.turn ? left.turn : wanted);
    if (kCloseWatch > navigation->alertSeconds) navigation->alertSeconds = kCloseWatch;
}

// ---- 0x9EF910: how free the turn to the wanted heading is
enum TurnState : s32 { kTurnFree = 0, kTurnLarge = 1, kTurnMeetsMoving = 2, kTurnMeetsStill = 3 };                         // in blockReason
struct TurnArc { Point centre, ahead, back; float limit; };                  // in the game's memory: its searches take the addresses
float alongFrom(const Point& point, const Point& from, const Point& direction) {
    const Point way = point - from;
    return static_cast<float>(double(way.x) * direction.x + double(way.y) * direction.y);
}
float gapOutside(const Neighbour& neighbour, const TurnArc& arc, float radius, float most) {                                // a neighbour ahead on both straights, outside the circle
    if (!(alongFrom(farthestPoint(neighbour, arc.ahead), arc.centre, arc.ahead) > 0.0f)) return most;
    if (!(alongFrom(farthestPoint(neighbour, arc.back), arc.centre, arc.back) > 0.0f)) return most;
    const Point way = nearestPointOf(neighbour, arc.centre) - arc.centre;
    const float square = static_cast<float>(double(way.y) * way.y + double(way.x) * way.x);
    if (!(square > radius * radius)) return most;
    const float gap = static_cast<float>(std::sqrt(double(square))) - radius;
    return most > gap ? gap : most;
}
s32 lookAtTurn(Navigation* navigation, float heading, float turn) {
    auto& nearby = neighboursOf(navigation);
    ZoneSearchShell* zones = zoneShellOf(navigation, kZonesNear);
    bool counts[3];
    for (s32 side = 0; side < 3; ++side) counts[side] = sideCounts(navigation, side);
    const bool isAstern = navigation->gear == kAstern, toRight = isAstern ? !(0.0f > turn) : turn > 0.0f;
    float angle = static_cast<float>(1.5707963705062866 - navigation->wantedHeading);
    if (0.0f > angle) angle = static_cast<float>(angle + 6.2831854820251465);
    OnGameStack<TurnArc> arc;
    arc->ahead = isAstern ? Point{-navigation->ahead.x, -navigation->ahead.y} : navigation->ahead;
    arc->back = {-static_cast<float>(std::cos(double(angle))), -static_cast<float>(std::sin(double(angle)))};
    arc->centre = navigation->turnCentres[toRight != isAstern];
    const float lead = static_cast<float>(1.5707963705062866 - navigation->unknown1B4), radius = navigation->slowTurnRadius;
    const float from = toRight ? minus(heading, lead) : plus(heading, lead);
    arc->limit = toRight ? minus(navigation->wantedHeading, 1.5707964f) : plus(navigation->wantedHeading, 1.5707964f);
    const float rest = minus(arc->limit, from);
    if (toRight ? 0.0f >= rest : rest >= 0.0f) return kTurnFree;

    bool meetsZone = false;
    if (navigation->avoidsShips && ::weapons::director::shipSettingsOf(callVia<const void*>(k3_0080E160, ::game::exe::fn::unitInstance::weaponDirectorDirect, navigation->ship)).avoidsLand && zoneSearchOf(zones).lines.first) {
        const u32 kept = std::exchange(cpu().edi, addressOf(&zones->lines)); // the exe's compiler passes the lines in edi
        meetsZone = call<bool>(::game::exe::fn::ai::BSP_AvoidZone_SearcherHasArcHit, zones, {&arc->centre, radius, from, &arc->limit});
        cpu().edi = kept;
        navigation->nearestGap = meetsZone ? 0.0f : callFloatVia(k3_00415D70, ::game::exe::fn::ai::BSP_AvoidZone_SelectedEndpointClearance_00415D70, &zones->lines, {&arc->centre, radius, &arc->ahead, &arc->back, from, &arc->limit});
    }
    const Ship* inWay = nullptr;
    for (const Neighbour* one : nearby) {
        const Ship* ship = shipOf(*one);
        if (ship && !ship->removed && counts[ship->side] && clipArc(*one, arc->centre, radius, from, &arc->limit)) inWay = ship;
    }
    if (!nearby.empty()) {
        if (meetsZone || inWay) navigation->nearestGap = 0.0f;
        else for (const Neighbour* one : nearby) navigation->nearestGap = gapOutside(*one, *arc.operator->(), radius, navigation->nearestGap);
    }
    if (inWay) return std::fabs(speedAhead(inWay)) > 2.0f ? kTurnMeetsMoving : kTurnMeetsStill;
    return meetsZone ? kTurnMeetsStill : kTurnFree;
}
void refreshTurnClearance(Navigation* navigation, float seconds) {
    constexpr float kHardlyTurns = 0.034906585f, kNothingNear = 10000.0f;    // 2 degrees; metres
    navigation->untilLook -= seconds;
    if (navigation->untilLook > 0.0f) return;
    navigation->untilLook = avoidSettings().turnLookSeconds;
    navigation->blockReason = kTurnFree;
    navigation->nearestGap = kNothingNear;
    Ship* ship = navigation->ship.get();
    float heading = headingOf(static_cast<const Unit*>(ship));
    if (navigation->gear == kAstern) heading = plus(heading, 3.1415927f);
    float turn = minus(navigation->wantedHeading, heading);
    if (kHardlyTurns > std::fabs(turn)) return;
    if (!neighboursOf(navigation).empty() || zonesOf(navigation, kZonesNear).lines.first) navigation->blockReason = lookAtTurn(navigation, heading, turn);
    if (navigation->blockReason != kTurnFree) {
        if (kCloseWatch > navigation->alertSeconds) navigation->alertSeconds = kCloseWatch;
        return;
    }
    const void* director = ship->weaponSwitches.get();
    if (isLedByPlayer(ship) || (director && ::weapons::director::ordersOf(director).slots[0].order.address == ::game::exe::var::ai::followPath)) {                                // near its goal a turn counts less
        const float share = static_cast<float>(navigation->distanceLeft / double(callFloatVia(k3_00811A30, ::game::exe::fn::unit::turnCircleRadiusAtThrottle, ship, {1.0f})));
        turn = static_cast<float>(callFloatVia(k3_00419010, ::game::exe::fn::math::rampThroughTwo, 0, {1.0f, 1.0f, 2.0f, 0.0f, share}) * double(turn));
    }
    const bool runsOtherWay = navigation->gear == kAhead ? !navigation->goesAhead : navigation->gear == kAstern && navigation->goesAhead;
    const AvoidSettings& rules = avoidSettings();
    if (std::fabs(turn) > (runsOtherWay ? rules.bigTurnBack : rules.bigTurn)) navigation->blockReason = kTurnLarge;
}

extern "C" const x32::Fn k3a_009EF350 = GAME_MEMBER(choosePassing); extern "C" void k3_009EF350(x32::Cpu& c) { k3a_009EF350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EF910 = GAME_MEMBER(refreshTurnClearance); extern "C" void k3_009EF910(x32::Cpu& c) { k3a_009EF910(c); }   // K3 direct target
x32::Rep rows[] = {
    {0x9EF350, "ai_ships", "choosePassing", k3a_009EF350},
    {0x9EF910, "ai_ships", "refreshTurnClearance", k3a_009EF910},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
