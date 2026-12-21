// ship_heading.cpp - the last word on the heading of a ship that the computer steers: off the shore, out of a torpedo's path, away from near ships, round the forbidden zones.
#include "driver_state.h"
#include "ship_navigation.h"
#include "zone_search.h"
#include "neighbour.h"
#include "exact_math.h"
#include "../shared/crt_x87.h"
#include "../shared/geometry.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai {
namespace {
float turnedBy(float heading, float angle) { return angleBetween(heading, -angle); }
float negated(float x) { return -0.0f - x; }

}  // namespace
float exactLength(const Point& way) {
    const Arithmetic p;
    const float square = static_cast<float>(p(p(double(way.y) * way.y) + p(double(way.x) * way.x)));
    return square > 1e-10 ? crtSqrt(square) : 0.0f;
}
namespace {
// what the search of a free bearing gets (BSP_ShipAiAvoidZoneSearcher_FreeBearing)
struct BearingQuery {
    Point from, direction;
    float roomLeft, roomRight, reach;
    float bearing;                                                           // the answer
    s32 layer;
};
static_assert(sizeof(BearingQuery) == 0x24);
struct ShipWidths { u8 unknown000[0x102C]; float shoreAlarm; };              // ? how strongly the shore pushes it
AT(ShipWidths, shoreAlarm, 0x102C);

s32 groupLayer(const Navigation* navigation) { return callVia<s32>(k3_0070E450, ::game::exe::fn::ships::BSP_ShipGroup_ControllerAreaKey, formationOf(navigation->ship.get())); }

// the nearer the shore and the sharper it heads for it, the more it turns to the deeper water
void turnOffShore(Navigation* navigation, float heading, bool runsOtherWay) {
    const Arithmetic p;
    constexpr float kFull = 0.785398185f, kNone = 1.39626348f, kShoreAlert = 3.0f;                                     // 45 and 80 degrees; seconds
    float push = interpolateClamped(kFull, 1.0f, kNone, 0.0f, std::fabs(angleBetween(heading, navigation->wantedHeading)));
    if (!(push > 0.0f)) return;
    if (kShoreAlert > navigation->alertSeconds) navigation->alertSeconds = kShoreAlert;
    const Ship* ship = navigation->ship.get();
    const float way = static_cast<float>(p(double(navigation->distanceLeft) / std::max(100.0f, ship->halfLength)));
    const float pull = static_cast<float>(p(double(interpolateClamped(3.0f, 0.0f, 5.0f, 1.0f, way)) * push));
    push = static_cast<float>(p(double(interpolateClamped(0.0f, 0.150000006f, navigation->fullTurnRadius, 1.0f, navigation->shoreDistance)) * pull));
    if (!(push > 0.0f)) return;
    auto& alarm = const_cast<ShipWidths*>(reinterpret_cast<const ShipWidths*>(ship))->shoreAlarm;
    const float wanted = static_cast<float>(p(1.5 * push));
    if (wanted > alarm) alarm = wanted;
    const float most = static_cast<float>(p(push * 0.52359879016876221));                                              // 30 degrees
    float turn = angleBetween(headingOf(navigation->shoreDirection), navigation->wantedHeading);
    if (runsOtherWay) turn = negated(turn);
    const float least = negated(most);
    navigation->wantedHeading = turnedBy(navigation->wantedHeading, least > turn ? least : turn > most ? most : turn);
}

// away from the ships round the place that it will reach
void turnOffShips(Navigation* navigation, float planned, float heading, bool runsOtherWay) {
    const Arithmetic p;
    const auto& nearby = neighboursOf(navigation);
    if (nearby.empty()) return;
    const Ship* ship = navigation->ship.get();
    const float share = std::clamp(static_cast<float>(p(double(speedAhead(ship)) / ship->type->topSpeed)), -0.5f, 0.5f);
    const auto moved = [&](float from, float to) { return static_cast<float>(p(double(from) + static_cast<float>(p(double(static_cast<float>(p(double(to) - from))) * share)))); };
    const Point place{moved(navigation->place.x, navigation->placeAhead.x), moved(navigation->place.y, navigation->placeAhead.y)};
    const auto squared = [&](float x, float y) { return static_cast<float>(p(p(double(y) * y) + p(double(x) * x))); };
    Point away{0.0f, 0.0f};
    for (const Neighbour* one : nearby) {
        const Ship* other = shipOf(*one);
        if (!other || !(one->lifetime > 0.0f) || !other->isActive()) continue;
        const float reach = static_cast<float>(p(p(double(other->halfLength) + ship->halfLength) / 1.5));
        const Point way{static_cast<float>(p(double(place.x) - one->now.centre.x)), static_cast<float>(p(double(place.y) - one->now.centre.y))};
        const float square = squared(way.x, way.y);
        if (!(square > 1.0f) || !(p(double(reach) * reach) > square)) continue;
        const float distance = exactLength(way);
        const float push = static_cast<float>(p(double(interpolateClamped(0.400000006f, 100.0f, 1.0f, 0.0f, static_cast<float>(p(double(distance) / reach)))) / distance));
        away.x = static_cast<float>(p(double(static_cast<float>(p(double(way.x) * push))) + away.x));
        away.y = static_cast<float>(p(double(static_cast<float>(p(double(push) * way.y))) + away.y));
    }
    const float square = squared(away.x, away.y);
    if (!(square > 1e-10)) return;
    const float strength = crtSqrt(square);
    if (!(strength > 1.0f)) return;
    if (strength > 100.0f) {
        const float scale = static_cast<float>(p(double(strength) / 100.0));
        away = {static_cast<float>(p(double(away.x) / scale)), static_cast<float>(p(double(away.y) / scale))};
    }
    constexpr double kQuarterTurn = 1.5707963705062866, kHalfTurn = 3.1415927410125732;
    float turn = angleBetween(headingOf(away), heading);
    if (turn > kQuarterTurn) turn = static_cast<float>(p(kHalfTurn - turn));                                           // behind it: to the same side, but no turn back
    else if (-kQuarterTurn > turn) turn = static_cast<float>(p(-kHalfTurn - turn));
    turn = static_cast<float>(p(turn / 7.0));
    const float most = static_cast<float>(p(double(navigation->slowTurnAngle) * 1.7999999523162842));
    turn = -most > turn ? -most : turn > most ? most : turn;
    if (runsOtherWay) turn = negated(turn);
    if (navigation->turnSide == 1 && turn > 0.0f) {                          // the path turns there: never further than the way that was planned
        float left = angleBetween(planned, navigation->wantedHeading);
        if (0.0f > left) left = 0.0f;
        if (!(left > turn)) turn = left;
    } else if (navigation->turnSide == 2 && 0.0f > turn) {
        float left = angleBetween(planned, navigation->wantedHeading);
        left = left > 0.0f ? 0.0f : left;
        turn = turn > left ? turn : left;
    }
    navigation->wantedHeading = turnedBy(navigation->wantedHeading, turn);
}

void turnOffZones(Navigation* navigation, BearingQuery* query) {
    const Arithmetic p;
    constexpr double kRoom = 50.0;                                           // metres
    ZoneUse use = kZonesAhead;
    bool asksAgain = true;
    if (isLedByPlayer(navigation->ship.get())) {                      // it leads a formation: room for all of it
        const float ahead = groupExtentAhead(navigation), astern = groupExtentAstern(navigation);
        const float length = navigation->ship->halfLength;
        float reach = static_cast<float>(p(double(astern > ahead ? astern : ahead) * 2.5));
        const float own = static_cast<float>(p(8.0 * length));
        if (!(reach > own)) reach = own;
        const float toPoint = static_cast<float>(p(double(length) + navigation->distanceToPoint));
        if (!(toPoint > reach)) reach = toPoint;
        if (groupLayer(navigation) != query->layer) {
            query->from = navigation->place;
            query->direction = directionTo(navigation->wantedHeading);
            query->layer = groupLayer(navigation);
            use = kZonesOfGroup;
            asksAgain = false;
        }
        query->reach = reach;
        const auto withRoom = [&](float extent) { return static_cast<float>(p(extent + kRoom)); };
        if (navigation->gear == kAstern) {
            query->roomLeft = withRoom(groupExtentAstern(navigation));
            query->roomRight = withRoom(groupExtentAhead(navigation));
        } else {
            query->roomLeft = withRoom(groupExtentAhead(navigation));
            query->roomRight = withRoom(groupExtentAstern(navigation));
        }
    } else if (callVia<bool>(k3_007788B0, ::game::exe::fn::unit::isFormationFollower, navigation->ship) && stationOf(navigation).isKept) {
        query->roomLeft = query->roomRight = static_cast<float>(p(double(navigation->ship->beam) * 2.5));
    }
    if (asksAgain) query->direction = directionTo(navigation->wantedHeading);
    if (callVia<bool>(k3_009DC2E0, ::game::exe::fn::ships::BSP_ShipAiAvoidZoneSearcher_FreeBearing, zoneShellOf(navigation, use), {query})) navigation->wantedHeading = query->bearing;
}

void finishHeading(Navigation* navigation, float) {
    constexpr float kSlow = 1.0f;                                            // metres per second
    if (!(std::fabs(speedAhead(navigation->ship.get())) > kSlow)) return;
    const Arithmetic p;
    const float planned = navigation->wantedHeading, width = static_cast<float>(p(navigation->turnWidth * 0.75)), toPoint = navigation->distanceToPoint;
    BearingQuery query{navigation->place, {}, 0.0f, 0.0f, width > toPoint ? toPoint : width, 0.0f, navigation->layer};
    const Ship* ship = navigation->ship.get();
    const bool runsOtherWay = speedAhead(ship) < 0.0f ? navigation->gear == kAhead : navigation->gear == kAstern;
    float heading = headingOf(ship);
    if (navigation->gear == kAstern) heading = turnedBy(heading, kPi);
    const bool isNearShore = navigation->isNearShore != 0;
    if (isNearShore) turnOffShore(navigation, heading, runsOtherWay);
    if (mayAvoidTorpedoes(navigation) && 0.0f > navigation->alertSeconds) {
        const Point way = navigation->escape;
        if (static_cast<float>(p(p(double(way.x) * way.x) + p(double(way.y) * way.y))) > 9.9999997473787516e-05) {
            navigation->wantedHeading = headingOf(way);
            if (navigation->gear == kAstern) navigation->wantedHeading = turnedBy(navigation->wantedHeading, kPi);
        }
    }
    turnOffShips(navigation, planned, heading, runsOtherWay);
    if (!isNearShore) turnOffZones(navigation, &query);
}

extern "C" const x32::Fn k3a_009DE5B0 = GAME_MEMBER(finishHeading);
x32::Rep rows[] = {
    {0x9DE5B0, "ai_ships", "finishHeading", k3a_009DE5B0},
};
extern "C" void k3_009DE5B0(x32::Cpu& c) { k3a_009DE5B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
