// neighbour_boxes.cpp - the boxes round a ship near by: corners, what a straight way or a turn meets, and the corner to steer for when it is passed.
#include "ship_navigation.h"
#include "neighbour.h"
#include "avoid_settings.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai {
namespace {
constexpr float kQuarter = 1.5707964f, kHalf = 3.1415927f, kFull = 6.2831855f;                                             // turns, radians
float minus(float a, float b) { return callFloatVia(k3_00438B10, ::game::exe::fn::math::turnBetween, 0, {a, b}); }          // angles, -pi .. pi
float plus(float a, float b) { return callFloatVia(k3_00438AA0, ::game::exe::fn::math::addWrappedAngle, 0, {a, b}); }
float bearingOf(const Point& way) {                                          // 0 = north, clockwise, 0 .. 2 pi
    const float heading = kQuarter - float(std::atan2(double(way.y), double(way.x)));
    return 0.0f > heading ? heading + kFull : heading;
}
float along(const Point& a, const Point& b) { return a.y * b.y + a.x * b.x; }
Point cornerOf(const WatchBox& box, float ahead, float aside) {              // ahead, aside: the half lengths with their signs
    const Point end = box.centre + box.along * ahead;
    return end + box.across * aside;
}
std::array<Point, 5> cornersOf(const WatchBox& box) {                        // round the box, the first one again at the end
    const float l = box.halfAlong, w = box.halfAcross;
    return {cornerOf(box, l, w), cornerOf(box, l, -w), cornerOf(box, -l, -w), cornerOf(box, -l, w), cornerOf(box, l, w)};
}
}  // namespace

Point farthestPoint(const Neighbour& neighbour, const Point& direction) {
    const WatchBox& box = neighbour.soon;
    if (neighbour.isClear) return box.centre;
    const float ahead = along(box.along, direction), aside = along(box.across, direction);
    if (ahead >= 0.0f && aside >= 0.0f) {                                    // the exe adds the second number of this corner in another order
        const Point side = box.across * box.halfAcross, front = box.along * box.halfAlong;
        return {box.centre.x + front.x + side.x, side.y + box.centre.y + front.y};
    }
    return cornerOf(box, ahead >= 0.0f ? box.halfAlong : -box.halfAlong, aside >= 0.0f ? box.halfAcross : -box.halfAcross);
}
Point nearestPointOf(const Neighbour& neighbour, const Point& from) {
    const WatchBox& box = neighbour.soon;
    if (neighbour.isClear) return box.centre;
    const Point way = from - box.centre;
    const auto within = [](float value, float most) { return -most > value ? -most : value > most ? most : value; };
    return cornerOf(box, within(along(box.along, way), box.halfAlong), within(along(box.across, way), box.halfAcross));
}
// The ship goes round the box on one side: seen from its place, the next corner on that side.
Point cornerToPass(const Neighbour& neighbour, const Point& from) {
    const WatchBox& box = neighbour.soon;
    if (neighbour.isClear) return box.centre;
    const Point way = from - box.centre;
    const float ahead = along(box.along, way), aside = along(box.across, way), l = box.halfAlong, w = box.halfAcross;
    const bool isAhead = ahead >= 0.0f, isAside = aside >= 0.0f;             // in which quarter the ship is
    if (neighbour.passSide == kPassLeft) {
        if (!isAhead) return isAside ? cornerOf(box, -l, l >= -ahead ? w : -w) : cornerOf(box, w >= -aside ? -l : l, -w);
        return isAside ? cornerOf(box, w >= aside ? l : -l, w) : cornerOf(box, l, l >= ahead ? -w : w);
    }
    if (isAhead) return isAside ? cornerOf(box, l, l >= ahead ? w : -w) : cornerOf(box, w >= -aside ? l : -l, -w);
    return isAside ? cornerOf(box, w >= aside ? -l : l, w) : cornerOf(box, -l, l >= -ahead ? -w : w);
}
Point cornerToSteerFor(const Neighbour& neighbour, const Point& from, float heading, s32 hint, bool* passesRight) {
    constexpr float kKeepsSide = 0.43633232f;                                // 25 degrees
    if (neighbour.isClear) return neighbour.soon.centre;
    const auto corners = cornersOf(neighbour.soon);
    int largest = 0, smallest = 0;
    float largestTurn = -kHalf, smallestTurn = kHalf;
    for (int i = 0; i < 4; ++i) {
        const float turn = minus(bearingOf(corners[i] - from), heading);
        if (turn > largestTurn) largestTurn = turn, largest = i;
        if (smallestTurn > turn) smallestTurn = turn, smallest = i;
    }
    largestTurn = std::fabs(largestTurn);
    smallestTurn = std::fabs(smallestTurn);
    if (hint == kPassLeft) largestTurn += kKeepsSide;
    else if (hint == kPassRight) smallestTurn += kKeepsSide;
    *passesRight = smallestTurn >= largestTurn;
    return corners[*passesRight ? largest : smallest];
}
bool isInBoxNow(const Neighbour& neighbour, const Point& point) {
    const WatchBox& box = neighbour.now;
    const Point way = point - box.centre;
    return !neighbour.isClear && box.halfAlong >= std::fabs(along(box.along, way)) && box.halfAcross >= std::fabs(along(box.across, way));
}
bool isInBoxSoon(const Neighbour& neighbour, const Point& point) {           // the exe takes the directions of the other box
    if (neighbour.isClear || neighbour.isIgnored) return false;
    const Point way = point - neighbour.soon.centre;
    return std::fabs(along(way, neighbour.now.along)) <= neighbour.soon.halfAlong && std::fabs(along(way, neighbour.now.across)) <= neighbour.soon.halfAcross;
}
namespace {
bool clipAtEdge(const Neighbour& neighbour, const Point& a, const Point& b, const Point& from, const Point& direction, float* range) {
    if (neighbour.isClear || neighbour.isIgnored) return false;
    const Point toA = a - from, toB = b - from;
    const double dirX = direction.x, dirZ = direction.y;
    const float alongA = dirZ * toA.y + dirX * toA.x, alongB = dirZ * toB.y + dirX * toB.x;
    if (0.0f >= alongA && 0.0f > alongB) return false;
    const float reach = *range;
    if (alongA >= reach && alongB >= reach) return false;
    const float sideA = toA.x * dirZ - toA.y * dirX, sideB = toB.x * dirZ - toB.y * dirX;
    if (!(0.0 > double(sideB) * sideA)) return false;
    const float share = std::fabs(sideA) / float(std::fabs(sideB) + std::fabs(sideA));
    const float hitX = a.x + share * (b.x - a.x), hitZ = a.y + share * (b.y - a.y);
    const float distance = dirX * float(hitX - from.x) + dirZ * float(hitZ - from.y);
    if (!(distance > 0.0f && reach > distance)) return false;
    *range = distance;
    return true;
}
}  // namespace
bool clipRay(const Neighbour& neighbour, const Point& from, const Point& direction, float* range) {
    const Ship* ship = shipOf(neighbour);
    if (!ship || ship->removed || neighbour.isClear) return false;
    const auto reach = [&](const Point& way, const Point& measured) { return along(measured, farthestPoint(neighbour, way) - from); };
    const Point back{-0.0f - direction.x, -0.0f - direction.y}, right{direction.y, back.x}, left{back.y, -0.0f - back.x};
    if (0.0f >= reach(direction, direction) || reach(back, direction) >= *range) return false;                              // behind the ship, or too far
    if (0.0f >= reach(right, right) || 0.0f >= reach(left, left)) return false;                                             // the line goes by
    const auto corners = cornersOf(neighbour.soon);
    bool isNearer = false;
    for (int edge = 0; edge < 4; ++edge) isNearer |= clipAtEdge(neighbour, corners[edge], corners[edge + 1], from, direction, range);
    return isNearer;
}
bool clipArc(const Neighbour& neighbour, const Point& centre, float radius, float from, float* to) {
    if (neighbour.isClear || neighbour.isIgnored) return false;
    const auto squareTo = [&](const Point& place) -> float { const Point way = place - centre; return double(way.x) * way.x + double(way.y) * way.y; };
    const auto corners = cornersOf(neighbour.soon);
    const float square = radius * radius;
    if (squareTo(nearestPointOf(neighbour, centre)) > square) return false;
    if (square > squareTo(corners[0]) && square > squareTo(corners[2]) && square > squareTo(corners[3])) return false;      // the exe asks for corner 0 twice and forgets corner 1
    bool isShorter = false;
    for (int edge = 0; edge < 4; ++edge) {
        OnGameStack<std::array<Point, 5>> edges;                             // centre, the two ends, room for two answers
        *edges.operator->() = {centre, corners[edge], corners[edge + 1]};
        Point* place = edges->data();
        const s32 count = callRegistersVia<s32>(k3_004F3BA0, ::game::exe::fn::other::BSP_Geometry_CircleSegmentIntersections_004F3BA0, &place[0], &place[1], {radius, &place[2], &place[3]});
        if (count == 0) continue;
        const float arc = minus(*to, from);
        for (s32 i = 0; i < count; ++i) {
            const float turn = minus(bearingOf(place[3 + i] - centre), from);
            if (arc > 0.0f ? turn > 0.0f && arc > turn : 0.0f > turn && turn > arc) {
                *to = plus(from, turn);
                isShorter = true;
            }
        }
    }
    return isShorter;
}
void lookAtCorner(Neighbour& neighbour, const Point& from, const Point& direction) {
    constexpr float kTooNear = 15.0f, kMargin = 0.08726647f;                 // metres; 5 degrees
    neighbour.isInWindow = neighbour.isChosen = 0;
    if (0.0f > along(direction, farthestPoint(neighbour, direction) - from)) return;                                        // behind the ship
    const Point way = cornerToPass(neighbour, from) - from;
    neighbour.square = along(way, way);
    if (!(neighbour.square > kTooNear * kTooNear)) return;
    const float bearing = bearingOf(way);
    neighbour.bearing = neighbour.passSide == kPassLeft ? minus(bearing, kMargin) : plus(bearing, kMargin);
    neighbour.isChosen = neighbour.isInWindow = 1;
}
void refreshBoxNow(Neighbour& neighbour) {
    const Ship* ship = shipOf(neighbour);
    if (!ship || ship->removed) return;
    WatchBox& box = neighbour.now;
    box.heading = headingOf(static_cast<const Unit*>(ship));
    const float speed = speedAhead(ship);
    float angle = kQuarter - box.heading;
    if (0.0f > angle) angle += kFull;
    box.along = {float(std::cos(double(angle))), float(std::sin(double(angle)))};
    box.across = {box.along.y, -0.0f - box.along.x};
    float lead = avoidSettings().leadSeconds * speed;                        // it lies a little ahead of the ship
    const float mostLead = ship->halfLength * 0.25f;
    if (lead > mostLead) lead = mostLead;
    const Point ahead = box.along * lead;
    box.centre = mapPoint(positionOf(ship)) + ahead;
    box.halfAlong = ship->halfLength * 0.55f + std::fabs(lead);
    box.halfAcross = ship->beam * 0.6f;
}

// ---- the rows: the game passes its own objects
namespace {
Point* farthestPointRow(NeighbourShell* self, Point* out, const Point* direction) { *out = farthestPoint(neighbourAt(self), *direction); return out; }
Point* nearestPointRow(NeighbourShell* self, Point* out, const Point* from) { *out = nearestPointOf(neighbourAt(self), *from); return out; }
Point* cornerToPassRow(NeighbourShell* self, Point* out, const Point* from, u32) { *out = cornerToPass(neighbourAt(self), *from); return out; }
Point* cornerToSteerForRow(NeighbourShell* self, Point* out, const Point* from, float heading, s32 hint, u8* passesRight) {
    bool right = *passesRight != 0;                                          // it stays when the neighbour is clear
    *out = cornerToSteerFor(neighbourAt(self), *from, heading, hint, &right);
    *passesRight = right;
    return out;
}
bool isInBoxNowRow(NeighbourShell* self, const Point* point) { return isInBoxNow(neighbourAt(self), *point); }
bool isInBoxSoonRow(NeighbourShell* self, const Point* point) { return isInBoxSoon(neighbourAt(self), *point); }
bool clipAtEdgeRow(NeighbourShell* self, const Point* a, const Point* b, const Point* from, const Point* direction, float* range) { return clipAtEdge(neighbourAt(self), *a, *b, *from, *direction, range); }
bool clipRayRow(NeighbourShell* self, const Point* from, const Point* direction, float* range) { return clipRay(neighbourAt(self), *from, *direction, range); }
bool clipArcRow(NeighbourShell* self, const Point* centre, float radius, float from, float* to) { return clipArc(neighbourAt(self), *centre, radius, from, to); }
void lookAtCornerRow(NeighbourShell* self, const Point* from, const Point* direction) { lookAtCorner(neighbourAt(self), *from, *direction); }
void refreshBoxNowRow(NeighbourShell* self, u32) { refreshBoxNow(neighbourAt(self)); }

extern "C" const x32::Fn k3a_009D7AF0 = GAME_MEMBER(cornerToPassRow); extern "C" void k3_009D7AF0(x32::Cpu& c) { k3a_009D7AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D80C0 = GAME_MEMBER(isInBoxNowRow); extern "C" void k3_009D80C0(x32::Cpu& c) { k3a_009D80C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D8160 = GAME_MEMBER(isInBoxSoonRow); extern "C" void k3_009D8160(x32::Cpu& c) { k3a_009D8160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D8210 = GAME_MEMBER(clipAtEdgeRow); extern "C" void k3_009D8210(x32::Cpu& c) { k3a_009D8210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D84E0 = GAME_MEMBER(cornerToSteerForRow); extern "C" void k3_009D84E0(x32::Cpu& c) { k3a_009D84E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D8860 = GAME_MEMBER(farthestPointRow); extern "C" void k3_009D8860(x32::Cpu& c) { k3a_009D8860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D8A30 = GAME_MEMBER(nearestPointRow); extern "C" void k3_009D8A30(x32::Cpu& c) { k3a_009D8A30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DCEB0 = GAME_MEMBER(lookAtCornerRow); extern "C" void k3_009DCEB0(x32::Cpu& c) { k3a_009DCEB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DD010 = GAME_MEMBER(clipArcRow); extern "C" void k3_009DD010(x32::Cpu& c) { k3a_009DD010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DD540 = GAME_MEMBER(clipRayRow); extern "C" void k3_009DD540(x32::Cpu& c) { k3a_009DD540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EAE20 = GAME_MEMBER(refreshBoxNowRow); extern "C" void k3_009EAE20(x32::Cpu& c) { k3a_009EAE20(c); }   // K3 direct target
x32::Rep rows[] = {
    {0x9D7AF0, "ai_ships", "cornerToPass", k3a_009D7AF0},
    {0x9D80C0, "ai_ships", "isInBoxNow", k3a_009D80C0},
    {0x9D8160, "ai_ships", "isInItsBox", k3a_009D8160},
    {0x9D8210, "ai_ships", "clipAtEdge", k3a_009D8210},
    {0x9D84E0, "ai_ships", "cornerToSteerFor", k3a_009D84E0},
    {0x9D8860, "ai_ships", "farthestPoint", k3a_009D8860},
    {0x9D8A30, "ai_ships", "nearestPointOf", k3a_009D8A30},
    {0x9DCEB0, "ai_ships", "lookAtCorner", k3a_009DCEB0},
    {0x9DD010, "ai_ships", "clipArc", k3a_009DD010},
    {0x9DD540, "ai_ships", "clipRay", k3a_009DD540},
    {0x9EAE20, "ai_ships", "refreshBoxNow", k3a_009EAE20},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
