// ship_neighbours.cpp - the ships near one that the computer steers: their list, on which side to pass each, and the points where a way touches a circle round one.
#include "ship_navigation.h"
#include "neighbour.h"
#include "avoid_settings.h"
#include "navigation_finders.h"
#include "own/native64/marshal_neighbour.h"
#include "own/native64/marshal_neighbours.h"
#include "../hot_node.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai {
// ---- the owners
namespace {
using Single = native64::Embedded<NeighbourShell, Neighbour, native64::NeighbourMarshal, 0>;
using List = native64::Embedded<NeighboursShell, Neighbours, native64::NeighboursMarshal, 0>;
struct AllOfList {                                                           // the neighbours of a navigation
    static bool locate(u32 navigation, native64::Check& check, std::vector<u32>& found) {
        if (!check.pointer(navigation, sizeof(NeighboursShell), "Neighbours")) return false;
        const auto& table = reinterpret_cast<const NeighboursShell*>(std::uintptr_t(navigation))->table;
        if (table.count < 0 || table.count > kMostNeighbours) return check.fail("Neighbours", static_cast<u32>(table.count), "is no count of neighbours");
        for (s32 i = 0; i < table.count; ++i) if (!Single::locate(table.places[i].address, check, found)) return false;
        return true;
    }
};
const bool neighbourTwins = native64::registerTwin<NeighbourShell, Neighbour, native64::NeighbourMarshal, neighbourOwners>()
    && native64::registerThrough<NeighbourShell, Neighbour, native64::NeighbourMarshal, neighbourOwners, AllOfList::locate>("navigation")
    && installRows<NeighboursShell, Neighbours, native64::NeighboursMarshal, List>("navigation");
}  // namespace
Owners<Neighbour>& neighbourOwners() { return Single::owners(); }
Neighbour& neighbourAt(const NeighbourShell* shell) { return Single::read(Single::key(shell)); }
NeighbourShell* shellOf(const Neighbour* neighbour) { return neighbour ? reinterpret_cast<NeighbourShell*>(std::uintptr_t(neighbour->shellAddress)) : nullptr; }
Ship* shipOf(const Neighbour& neighbour) { return shellOf(&neighbour)->ship.get(); }
OwnedVector<Neighbour*>& neighboursOf(const void* navigation) { return List::read(List::key(navigation)).list.items; }

bool NeighbourList::read(const NeighbourTable& from, native64::Check& check, const char* field) {
    if (from.count < 0 || from.count > kMostNeighbours) return check.fail(field, static_cast<u32>(from.count), "is no count of neighbours");
    items.clear();
    for (s32 i = 0; i < from.count; ++i) {
        Neighbour* one;
        if (!native64::ownerFor<NeighbourShell, native64::NeighbourMarshal>(neighbourOwners(), from.places[i].address, one, check, field)) return false;
        if (!one) return check.fail(field, 0, "is an empty place in the list");
        items.push_back(one);
    }
    return true;
}
void NeighbourList::write(NeighbourTable& to) const {
    to.count = static_cast<s32>(items.size());
    for (size_t i = 0; i < items.size(); ++i) to.places[i].address = neighbourOwners().shellOf(items[i]);
}
void startNeighbours(void* navigation) {
    static_cast<NeighboursShell*>(navigation)->table.count = 0;
    List::owners().make(List::key(navigation));
}

// ---- one neighbour: the game watches the ship for it and takes the ship out of the shell when that ends
namespace {
constexpr float kAsksAgain = 0.9f;                                           // seconds
struct ShipWatch { u32 table; u32 list, count, unknown0C; u8 isOn, unknown11[3]; };
NeighbourShell* startNeighbour(NeighbourShell* shell, Ship* ship, Navigation* navigation, float lifetime) {
    auto* watched = reinterpret_cast<ShipWatch*>(shell);
    watched->list = watched->count = watched->unknown0C = 0;
    watched->isOn = 1;
    watched->table = ::game::exe::var::rdata::rdata_CF5C94;
    shell->unknown18 = 0;
    shell->ship.address = addressOf(ship);
    if (ship) watch(ship, shell);
    shell->navigation.address = addressOf(navigation);
    neighbourOwners().drop(Single::key(shell));
    Neighbour& neighbour = neighbourAt(shell);                               // the boxes and the distance stay as the memory is, until they are worked out
    neighbour.isClear = 1;
    neighbour.isIgnored = neighbour.isChosen = neighbour.isInWindow = 0;
    neighbour.bearing = neighbour.agreementLeft = 0.0f;
    neighbour.lifetime = ship ? lifetime : -1.0f;
    neighbour.top = neighbour.bottom = -1000.0f;
    neighbour.passSide = kNoSide;
    neighbour.crossing = kNotCrossing;
    return shell;
}
void freeNeighbour(NeighbourShell* shell) {                                  // the shell's part
    neighbourOwners().drop(Single::key(shell));
    callVia<u32>(k3_0064A610, ::game::exe::fn::other::BSP_ObservedOwnerBase_Destroy, shell);
    call(::game::exe::fn::ship::deleteSlot, 0, {shell});
}
}  // namespace
void endNeighbour(Neighbour* neighbour) { freeNeighbour(shellOf(neighbour)); }
void endNeighbours(void* navigation) {
    auto& table = static_cast<NeighboursShell*>(navigation)->table;
    const auto items = std::exchange(neighboursOf(navigation), {});
    List::owners().drop(List::key(navigation));
    table.count = static_cast<s32>(items.size());                            // the exe leaves the count
    for (size_t i = 0; i < items.size(); ++i) {
        NeighbourShell* shell = shellOf(items[i]);
        neighbourOwners().drop(Single::key(shell));
        reinterpret_cast<ShipWatch*>(shell)->table = ::game::exe::var::rdata::rdata_CF5C20;
        if (const Ship* ship = shell->ship.get()) unwatch(ship, shell);
        destroyObserver(shell);
        call(::game::exe::fn::ship::deleteSlot, 0, {shell});
        table.places[i].address = 0;
    }
}
namespace {
Neighbour* neighbourOf(const void* navigation, const Unit* ship) {           // null = not near
    for (Neighbour* one : neighboursOf(navigation)) if (static_cast<const Unit*>(shipOf(*one)) == ship) return one;
    return nullptr;
}
bool isAlive(const Neighbour& neighbour) { const Ship* ship = shipOf(neighbour); return ship && !ship->removed; }

// A ship comes near: it is kept, or its time is made longer. Submarines are left out by others than submarines and small boats, unless they are enemies.
struct Towing { u8 unknown000[0x6B8]; s32 unknown6B8; };                     // ? a submarine that is below 0 here sees the others
void addNeighbour(Navigation* navigation, Unit* other) {
    constexpr s32 kNeutral = 2;
    auto& nearby = neighboursOf(navigation);
    const Ship* ship = navigation->ship.get();
    const auto isSubmarine = [](const Unit* unit) { return isKind(unit, static_cast<UnitKind>(kSubmarine)); };
    if (nearby.size() >= kMostNeighbours || (reinterpret_cast<const Towing*>(ship)->unknown6B8 >= 0 && other && isSubmarine(other))) return;
    if (!callVia<bool>(k3_00827F70, ::game::exe::fn::mission::isSmallBoat, ship->type) && !isSubmarine(ship)
        && ship->side != other->side && other->side != kNeutral && isSubmarine(other)) return;
    const float lifetime = avoidSettings().obstacleMemorySeconds + 1.2f;
    bool isKnown = false;
    for (Neighbour* one : nearby) {
        if (static_cast<const Unit*>(shipOf(*one)) != other) continue;
        if (lifetime > one->lifetime) one->lifetime = lifetime;
        isKnown = true;
    }
    if (isKnown) return;
    auto* shell = startNeighbour(memoryFor<NeighbourShell>(), static_cast<Ship*>(other), navigation, lifetime);
    nearby.push_back(&neighbourAt(shell));
}
}  // namespace

// ---- the agreement on which side two ships pass
bool tickAgreement(Neighbour& neighbour, const Unit* self, float seconds) {
    if (!isAlive(neighbour)) return false;
    neighbour.agreementLeft -= seconds;
    if (neighbour.isClear) {
        neighbour.passSide = kNoSide;
        return false;
    }
    const bool isLed = self && isLedByPlayer(self);                          // ?
    if (isLed && ::units::roleOf(self).group == ::units::roleOf(shipOf(neighbour)).group) {                                        // ships of one formation need none
        neighbour.agreementLeft = std::max(neighbour.agreementLeft, 0.5f);
        neighbour.passSide = kNoSide;
    }
    return neighbour.agreementLeft < 0.0f;
}
void agreeOnSide(Neighbour& neighbour, Unit* self, s32 side) {
    if (side == kNoSide) {
        neighbour.passSide = kNoSide;
        neighbour.isInWindow = 0;
        return;
    }
    const Ship* ship = shipOf(neighbour);
    if (!self || !ship) return;
    UnitMessage message;
    sendMessage(self, callVia<UnitMessage*>(k3_009D66B0, ::game::exe::fn::passSideMessage::construct, &message, {ship, side}), kHost);
}
float speedPast(const Neighbour& neighbour, const Point& from, s32 side) {
    if (!isAlive(neighbour) || neighbour.isClear) return 0.0f;
    const float speed = speedAhead(shipOf(neighbour));
    const bool isBeside = dot(neighbour.soon.across, from - neighbour.soon.centre) > 0.0f;                                  // ? on its right
    return side == (isBeside ? kPassLeft : kPassRight) ? -speed : speed;
}
bool sideCounts(const void* navigation, s32 side) { return callVia<bool>(k3_009EC770, ::game::exe::fn::ships::BSP_ShipAi_ObstacleSideAccepted, navigation, {side}); }

namespace {
// ---- 0x9F0100: the side is agreed anew with each neighbour whose agreement has run out
float minus(float a, float b) { return callFloatVia(k3_00438B10, ::game::exe::fn::math::turnBetween, 0, {a, b}); }          // angles, -pi .. pi
float plus(float a, float b) { return callFloatVia(k3_00438AA0, ::game::exe::fn::math::addWrappedAngle, 0, {a, b}); }
float along(const Point& a, const Point& b) { return a.x * b.x + a.y * b.y; }
Point turnedRight(const Point& way) { return {way.y, -0.0f - way.x}; }
Point against(const Point& way) { return {-0.0f - way.x, -0.0f - way.y}; }
struct TurnAhead { Point end, centre, ahead, right; bool isTurn, toRight; };                                               // the circle that it will run on, and where it leaves it
TurnAhead turnAheadOf(const Navigation* navigation, float heading) {
    constexpr float kStraight = 0.08726647f;                                 // 5 degrees
    const float turn = minus(navigation->wantedHeading, heading), radius = navigation->slowTurnRadius;
    float angle = 1.5707964f - navigation->wantedHeading;
    if (0.0f > angle) angle += 6.2831855f;
    const Point ahead{float(std::cos(double(angle))), float(std::sin(double(angle)))}, right = turnedRight(ahead);
    if (!(std::fabs(turn) > kStraight)) return {navigation->place, against(right) * radius + navigation->place, ahead, right, false, true};
    const bool isAstern = navigation->gear == kAstern, turnsOneWay = isAstern ? !(0.0f > turn) : turn > 0.0f;
    const Point centre = turnsOneWay == isAstern ? navigation->turnCentres[0] : navigation->turnCentres[1];
    return {(turnsOneWay ? against(right) : right) * radius + centre, centre, ahead, right, true, !turnsOneWay};
}
// The side on which it goes by on the way to the turn; none when the circle keeps clear of it or runs through its middle.
s32 sideInTurn(const Navigation* navigation, const Neighbour& neighbour, const TurnAhead& turn, const Point& direction, float reach) {
    const float sideRoom = avoidSettings().sideRoom, radius = navigation->slowTurnRadius;
    if (!(along(farthestPoint(neighbour, direction) - navigation->place, direction) > -reach)) return kNoSide;
    const Point way = turn.centre - neighbour.soon.centre;
    const float square = along(way, way), width = navigation->ship->beam;
    const float distance = square > 1e-10 ? std::sqrt(square) : 0.0f;
    const bool isOnThisSide = neighbour.passSide == (turn.toRight ? kPassRight : kPassLeft);
    if (radius >= (isOnThisSide ? distance - width : width + distance)) {    // inside the circle
        const Point rest = turn.centre - farthestPoint(neighbour, against(way));
        const float inner = radius - sideRoom;
        if (radius > sideRoom && inner * inner > along(rest, rest)) return kNoSide;
        return turn.toRight ? kPassRight : kPassLeft;
    }
    const Point rest = turn.centre - farthestPoint(neighbour, way);
    const float outer = radius + sideRoom;
    if (along(rest, rest) > outer * outer) return kNoSide;
    return turn.toRight ? kPassLeft : kPassRight;
}
s32 sideOnWay(const Navigation* navigation, const Neighbour& neighbour, const TurnAhead& turn, const Point& way, float ahead) {
    const AvoidSettings& rules = avoidSettings();
    if (ahead > navigation->distanceToPoint + rules.beyondGoal) return kNoSide;
    const float aside = along(way, turn.right), width = navigation->ship->beam;
    if (std::fabs(aside) > neighbour.soon.halfAlong + rules.sideRoom) return kNoSide;
    const float least = neighbour.passSide == kPassLeft ? -0.0f - width : neighbour.passSide == kPassRight ? width : 0.0f;  // the side that is agreed is kept for longer
    return aside >= least ? kPassLeft : kPassRight;
}
void agreeOnSides(Navigation* navigation, float seconds) {
    auto& nearby = neighboursOf(navigation);
    Ship* ship = navigation->ship.get();
    if (navigation->gear == 0 && 1.0f > std::fabs(speedAhead(ship))) {       // it lies still: no agreement is kept
        for (Neighbour* one : nearby) if (tickAgreement(*one, ship, seconds)) agreeOnSide(*one, ship, kNoSide);
        return;
    }
    bool asks = false;
    for (Neighbour* one : nearby) asks |= tickAgreement(*one, ship, seconds);
    if (!asks) return;
    float heading = headingOf(static_cast<const Unit*>(ship));
    Point direction = navigation->ahead;
    if (navigation->gear == kAstern) {
        heading = plus(heading, 3.1415927f);
        direction = against(direction);
    }
    const TurnAhead turn = turnAheadOf(navigation, heading);
    const float length = navigation->keepsAway, reach = length + 200.0f;
    for (Neighbour* one : nearby) {
        if (!tickAgreement(*one, ship, 0.0f)) continue;
        const Point way = one->soon.centre - turn.end;
        const float ahead = along(way, turn.ahead);
        const bool isOnWay = ahead >= (turn.isTurn ? -length : -reach);
        const s32 side = isOnWay ? sideOnWay(navigation, *one, turn, way, ahead) : sideInTurn(navigation, *one, turn, direction, reach);
        agreeOnSide(*one, ship, side);
        one->agreementLeft = kAsksAgain;
    }
}

// ---- 0x9D8CE0: the other captain has chosen a side; the one who passes the crossing of both ways last follows the other
struct HelmOrderSlot { u8 unknown00[0x40]; float reach, heading, reachOther; u8 unknown4C[8]; };                             // ? metres that it still runs
struct OrderedShip { u8 unknown000[0xA98]; HelmOrderSlot orders[2]; s32 order; };
static_assert(sizeof(HelmOrderSlot) == 0x54 && offsetof(OrderedShip, order) == 0xB40);
const HelmOrderSlot& orderInForce(const Ship* ship) {
    const auto* ordered = reinterpret_cast<const OrderedShip*>(ship);
    return *reinterpret_cast<const HelmOrderSlot*>(reinterpret_cast<const u8*>(ordered->orders) + ordered->order * static_cast<s32>(sizeof(HelmOrderSlot)));
}
Point wayOf(float heading) {
    OnGameStack<Point> out;
    return *callVia<const Point*>(k3_006BC0C0, ::game::exe::fn::math::directionOf, out.operator->(), {heading});
}
float single(double x) { return static_cast<float>(x); }
s32 crossingOf(const Neighbour& mine, const Neighbour& its, float aside, float closing, const Point& wayA, const Point& wayB, const HelmOrderSlot& a, const HelmOrderSlot& b) {
    const Point &p = mine.now.centre, &q = its.now.centre;
    const Ship *shipA = shipOf(mine), *shipB = shipOf(its);
    const float share = single(double(aside) / closing);
    const Point hit{single(double(single(double(share) * wayB.x)) + q.x), single(double(single(double(share) * wayB.y)) + q.y)};
    const Point fromA{single(double(hit.x) - p.x), single(double(hit.y) - p.y)}, fromB{single(double(hit.x) - q.x), single(double(hit.y) - q.y)};
    float toA = single(double(fromA.y) * wayA.y + double(fromA.x) * wayA.x);
    const float toB = single(double(wayB.x) * fromB.x + double(wayB.y) * fromB.y);
    const auto most = [](const Ship* ship) { const float lengths = single(ship->halfLength * 2.5); return lengths < 400.0f ? lengths : 400.0f; };
    const float mostB = most(shipB), mostA = most(shipA);
    if (!(single(shipB->beam * 4.0) > std::fabs(aside))) {                   // not one behind the other
        if (!((a.reach < mostB ? a.reach : mostB) > toA) || !((b.reach < mostA ? b.reach : mostA) > toB)) return kNotCrossing;
    }
    const float half = single(shipA->halfLength / 1.7999999523162842), room = shipB->halfLength > 100.0f ? shipB->halfLength : 100.0f;
    if (double(room) + toB > b.reachOther) return kWePassFirst;
    if (toA > 0.0f) {
        if (double(half) + toA > a.reachOther) return kWePassFirst;
    } else if (!(toB > 0.0f)) return kNotCrossing;
    if (mine.crossing == kItPassesFirst) toA = single(toA - half * 0.5);
    return toB > toA ? kItPassesFirst : kWePassFirst;
}
void takeSide(Neighbour& neighbour, s32 side, const Neighbour* its) {        // its: how the captain there sees this ship
    const Ship* other = its ? shipOf(*its) : nullptr;
    if (!its || side == kNoSide || its->passSide == kNoSide || side == its->passSide || !other || other->dead) neighbour.crossing = kNotCrossing;
    else {
        const HelmOrderSlot &a = orderInForce(shipOf(neighbour)), &b = orderInForce(other);
        const Point wayA = wayOf(a.heading), wayB = wayOf(b.heading), &p = neighbour.now.centre, &q = its->now.centre;
        const auto asideOf = [&](const Point& place) { return single(double(single(double(place.y) - p.y)) * single(-0.0 - wayA.x) + double(single(double(place.x) - p.x)) * wayA.y); };
        const float aside = asideOf(q), closing = single(double(aside) - asideOf({single(double(q.x) + wayB.x), single(double(q.y) + wayB.y)}));
        if (std::fabs(closing) > 0.0010000000474974513) {                    // else both run side by side: nothing changes but the side
            neighbour.crossing = crossingOf(neighbour, *its, aside, closing, wayA, wayB, a, b);
            if (neighbour.crossing == kItPassesFirst) side = its->passSide;
        }
    }
    neighbour.passSide = side;
    neighbour.isInWindow = 1;
}
}  // namespace

// ---- circles
bool tangentPoints(const Circle* circle, const Point* from, Point* first, Point* second) {
    Point middle, half;
    if (!callVia<bool>(k3_004F3970, ::game::exe::fn::circle2f::tangentChord, circle, {from, &middle, &half})) return false;
    *first = middle + half;
    *second = middle - half;
    return true;
}
// Where to go from a point to pass a circle: the tangent point, but at least so far away. From the centre: any point of the circle
Point* passingPoint(Point* out, const Circle* circle, const Point* from, float least, bool takesFirst) {
    const s32 number = takesFirst ? 0 : 1;
    Point points[2] = {*from, *from};
    const bool hasTangents = tangentPoints(circle, from, &points[0], &points[1]);
    if (!hasTangents && lengthOf(circle->centre - *from) < 1.0f) {
        const float angle = randomBetween(0.0f, 2.0f * kPi);
        *out = circle->centre + Point{std::sin(angle), std::cos(angle)} * circle->radius;
        return out;
    }
    Point place = points[number];
    if (lengthOf(place - *from) < least) {
        const Circle reach{*from, least};
        Point crossings[2] = {place, place};                                 // they stay when the circles do not meet
        callRegistersVia<u32>(k3_004F47B0, ::game::exe::fn::circle2f::intersections, &reach, circle, {&crossings[0], &crossings[1]});
        place = crossings[number];
    }
    *out = place;
    return out;
}
namespace {
struct Segment { Point from, to; };
Point* nearestPoint(const Segment* segment, Point* out, const Point* place) {   // the game reads the answer through the result, too
    const Point way = segment->to - segment->from;
    const float length = std::sqrt(dot(way, way));
    const float scale = length == 0.0f ? 0.0f : 1.0f / length;
    const double dx = -way.y * scale, dy = way.x * scale;
    const bool single = (cpu().cw & 0x300) == 0;
    const auto rounded = [single](double value) { return single ? hot::roundTo24Bits(value) : value; };
    // Intersect the perpendicular through the query point with the segment.
    const float cross = static_cast<float>(rounded(dx * way.y) - rounded(dy * way.x));
    float share = 0.0f;
    if (std::fabs(cross) >= 0.0001f) {
        const double sum = rounded(rounded(dy * segment->from.x) + rounded(dx * place->y));
        const double offset = rounded(rounded(sum - rounded(dy * place->x)) - rounded(dx * segment->from.y));
        share = std::clamp(static_cast<float>(offset / cross), 0.0f, 1.0f);
    }
    *out = segment->from * (1.0f - share) + segment->to * share;
    return out;
}

// ---- the rows: the game passes its own objects
NeighbourShell* constructNeighbourRow(NeighbourShell* memory, Ship* ship, Navigation* navigation, float lifetime) { return startNeighbour(memory, ship, navigation, lifetime); }
NeighbourShell* neighbourOfRow(const void* navigation, const Unit* ship) { return shellOf(neighbourOf(navigation, ship)); }
bool tickAgreementRow(NeighbourShell* shell, const Unit* self, float seconds) { return tickAgreement(neighbourAt(shell), self, seconds); }
void agreeOnSideRow(NeighbourShell* shell, Unit* self, s32 side) { agreeOnSide(neighbourAt(shell), self, side); }
float speedPastRow(const NeighbourShell* shell, const Point* from, s32 side) { return speedPast(neighbourAt(shell), *from, side); }
void takeSideRow(NeighbourShell* shell, s32 side, const NeighbourShell* its) { takeSide(neighbourAt(shell), side, its && side != kNoSide ? &neighbourAt(its) : nullptr); }

extern "C" const x32::Fn k3a_009D6550 = GAME_MEMBER(tangentPoints); extern "C" void k3_009D6550(x32::Cpu& c) { k3a_009D6550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D8010 = GAME_MEMBER(tickAgreementRow); extern "C" void k3_009D8010(x32::Cpu& c) { k3a_009D8010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D8B90 = GAME_MEMBER(speedPastRow); extern "C" void k3_009D8B90(x32::Cpu& c) { k3a_009D8B90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D8C60 = GAME_MEMBER(agreeOnSideRow); extern "C" void k3_009D8C60(x32::Cpu& c) { k3a_009D8C60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D8CE0 = GAME_MEMBER(takeSideRow); extern "C" void k3_009D8CE0(x32::Cpu& c) { k3a_009D8CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DA690 = GAME_MEMBER(neighbourOfRow); extern "C" void k3_009DA690(x32::Cpu& c) { k3a_009DA690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E52E0 = GAME_MEMBER(constructNeighbourRow); extern "C" void k3_009E52E0(x32::Cpu& c) { k3a_009E52E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F0100 = GAME_MEMBER(agreeOnSides); extern "C" void k3_009F0100(x32::Cpu& c) { k3a_009F0100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F0D20 = GAME_MEMBER(addNeighbour); extern "C" void k3_009F0D20(x32::Cpu& c) { k3a_009F0D20(c); }   // K3 direct target
x32::Rep rows[] = {
    {0x4F4B50, "ai_ships", "nearestPoint", GAME_MEMBER(nearestPoint)},
    {0x9D6550, "ai_ships", "tangentPoints", k3a_009D6550},
    {0x9D68B0, "ai_ships", "passingPoint", GAME_REGISTERS(passingPoint)},
    {0x9D8010, "ai_ships", "tickAgreement", k3a_009D8010},
    {0x9D8B90, "ai_ships", "speedPast", k3a_009D8B90},
    {0x9D8C60, "ai_ships", "agreeOnSide", k3a_009D8C60},
    {0x9D8CE0, "ai_ships", "takeSide", k3a_009D8CE0},
    {0x9DA690, "ai_ships", "neighbourOf", k3a_009DA690},
    {0x9E52E0, "ai_ships", "constructNeighbour", k3a_009E52E0},
    {0x9F0100, "ai_ships", "agreeOnSides", k3a_009F0100},
    {0x9F0D20, "ai_ships", "addNeighbour", k3a_009F0D20},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
