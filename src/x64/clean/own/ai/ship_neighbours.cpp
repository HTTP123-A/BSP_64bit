// ship_neighbours.cpp - who is near, on which side to pass him, and the points where a way touches a circle round him.
#include "ship_navigation.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai {
namespace {
struct NeighbourList { u8 unknown000[0x604]; s32 count; Ref<Neighbour> items[1]; };
AT(NeighbourList, items, 0x608);
Neighbour* neighbourOf(const NeighbourList* list, const Unit* ship) {        // null = not near
    for (s32 i = 0; i < list->count; ++i) if (static_cast<const Unit*>(list->items[i]->ship.get()) == ship) return list->items[i].get();
    return nullptr;
}
bool isAlive(const Neighbour* neighbour) { return neighbour->ship && !neighbour->ship->removed; }
bool isInItsBox(const Neighbour* neighbour, const Point* point) {
    if (neighbour->isObstacle || neighbour->isIgnored) return false;
    const Point way = *point - neighbour->centre;
    return std::fabs(dot(way, neighbour->axisAcross)) <= neighbour->halfAcross && std::fabs(dot(way, neighbour->axisAlong)) <= neighbour->halfAlong;
}

// ---- the agreement on which side two ships pass
bool tickAgreement(Neighbour* neighbour, const Unit* self, float seconds) {  // true = it has run out, ask again
    if (!isAlive(neighbour)) return false;
    neighbour->agreementLeft -= seconds;
    if (neighbour->isObstacle) {
        neighbour->passSide = 0;
        return false;
    }
    const bool isLedByPlayer = self && callVia<bool>(k3_00778890, ::game::exe::fn::entity::isOccupantOwner, self);           // ?
    if (isLedByPlayer && self->formation.address == neighbour->ship->formation.address) {                              // ships of one formation need none
        neighbour->agreementLeft = std::max(neighbour->agreementLeft, 0.5f);
        neighbour->passSide = 0;
    }
    return neighbour->agreementLeft < 0.0f;
}
void agreeOnSide(Neighbour* neighbour, Unit* self, s32 side) {               // 0 = forget it
    if (side == 0) {
        neighbour->passSide = 0;
        neighbour->hasAgreed = 0;
        return;
    }
    if (!self || !neighbour->ship) return;
    UnitMessage message;
    sendMessage(self, callVia<UnitMessage*>(k3_009D66B0, ::game::exe::fn::passSideMessage::construct, &message, {neighbour->ship, side}), kHost);
}
}  // namespace
float speedPast(const Neighbour* neighbour, const Point* from, s32 side) {
    if (!isAlive(neighbour) || neighbour->isObstacle) return 0.0f;
    const float speed = speedAhead(neighbour->ship.get());
    const bool isBeforeIt = dot(neighbour->ahead, *from - neighbour->centre) > 0.0f;
    return side == (isBeforeIt ? 1 : 2) ? -speed : speed;
}
namespace {

// ---- circles
bool tangentPoints(const Circle* circle, const Point* from, Point* first, Point* second) {
    Point middle, half;
    if (!callVia<bool>(k3_004F3970, ::game::exe::fn::circle2f::tangentChord, circle, {from, &middle, &half})) return false;
    *first = middle + half;
    *second = middle - half;
    return true;
}
// Where to go from a point to pass a circle: the tangent point, but at least so far away. From the centre: any point of the circle
}  // namespace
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
    const float square = dot(way, way), share = square > 0.0f ? std::clamp(dot(*place - segment->from, way) / square, 0.0f, 1.0f) : 0.0f;
    *out = segment->from + way * share;
    return out;
}

x32::Rep rows[] = {
    {0x4F4B50, "ai_ships", "nearestPoint", GAME_MEMBER(nearestPoint)},
    {0x9D6550, "ai_ships", "tangentPoints", GAME_MEMBER(tangentPoints)},
    {0x9D68B0, "ai_ships", "passingPoint", GAME_REGISTERS(passingPoint)},
    {0x9D8010, "ai_ships", "tickAgreement", GAME_MEMBER(tickAgreement)},
    {0x9D8160, "ai_ships", "isInItsBox", GAME_MEMBER(isInItsBox)},
    {0x9D8B90, "ai_ships", "speedPast", GAME_MEMBER(speedPast)},
    {0x9D8C60, "ai_ships", "agreeOnSide", GAME_MEMBER(agreeOnSide)},
    {0x9DA690, "ai_ships", "neighbourOf", GAME_MEMBER(neighbourOf)},
};
extern "C" const x32::Fn k3a_009D6550 = GAME_MEMBER(tangentPoints); extern "C" void k3_009D6550(x32::Cpu& c) { k3a_009D6550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D8010 = GAME_MEMBER(tickAgreement); extern "C" void k3_009D8010(x32::Cpu& c) { k3a_009D8010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D8B90 = GAME_MEMBER(speedPast); extern "C" void k3_009D8B90(x32::Cpu& c) { k3a_009D8B90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D8C60 = GAME_MEMBER(agreeOnSide); extern "C" void k3_009D8C60(x32::Cpu& c) { k3a_009D8C60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D8160 = GAME_MEMBER(isInItsBox); extern "C" void k3_009D8160(x32::Cpu& c) { k3a_009D8160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DA690 = GAME_MEMBER(neighbourOf); extern "C" void k3_009DA690(x32::Cpu& c) { k3a_009DA690(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
