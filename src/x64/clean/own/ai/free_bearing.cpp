// free_bearing.cpp - which way is free of forbidden zones for a ship that the computer steers: straight on, else round the zone in the way to the nearer side; then away
// from the zones beside the way, so that the ship has the room that it asked for.
#include "zone_search.h"
#include "exact_math.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <cmath>

namespace game::ai {
namespace {
constexpr float kLeastWay = 10.0f, kLeastRoom = 1.0f;                        // metres
constexpr float kEasyTurn = 1.30899704f, kHardTurn = 0.785398185f;           // 75 and 45 degrees

struct OutlinePiece {                                                        // of the zones' outlines in the box of the search
    Point from, to;
    Ref<OutlinePiece> next, previous;                                        // on the same outline
    Ref<OutlinePiece> nextOutline;
    u8 isLast;
    const OutlinePiece* following() const { return isLast == 0 && next ? next.get() : nextOutline.get(); }
};
AT(OutlinePiece, next, 0x10); AT(OutlinePiece, nextOutline, 0x18); AT(OutlinePiece, isLast, 0x1C);

// ---- round the zone in the way
struct Way {
    bool isFree;
    float bearing, turn;                                                     // the turn has no sign
};
enum WalkSide : s32 { kBack = 0, kOn = 1 };                                  // from the piece that was hit, against the outline or along it
WalkSide otherSide(WalkSide side) { return side == kOn ? kBack : kOn; }

class WaySearch {
    ZoneSearchShell* shell;
    const BearingQuery* query;
    Point from = query->from;
    Point seen{};                                                            // where the last line was stopped, or the last walk ended
public:
    WaySearch(ZoneSearchShell* zones, const BearingQuery* asked) : shell(zones), query(asked) {}
    const OutlinePiece* pieceInWay(const Point& to) {                        // the first one on the straight line, null = free
        return callVia<const OutlinePiece*>(k3_004158E0, ::game::exe::fn::ai::BSP_AvoidZoneSegmentList_NearestHit, &shell->lines, {&from, &to, &seen});
    }
    Point shortOf(const Point& direction) const { return seen - direction; } // a metre before the place that it saw
    // true = the walk along the outline came to a place that the ship can go for. It may lead away from the ship first only if goesFarther
    bool walk(const OutlinePiece* piece, WalkSide side, bool goesFarther) {
        return callVia<bool>(k3_00416270, ::game::exe::fn::ai::BSP_AvoidZoneOutline_WalkToCircle, 0, {piece, &from, query->reach, side, goesFarther, &seen});
    }
    Way wayRound(const OutlinePiece* piece, WalkSide side, bool goesFarther, float planned, float mostTurn) {
        if (!walk(piece, side, goesFarther)) return {false, 0.0f, kPi};
        Point corner = shortOf(query->direction);
        if (const OutlinePiece* another = pieceInWay(corner)) {              // another zone before it: round that one, but on the other side ?
            walk(another, otherSide(side), true);
            corner = seen;
        }
        const float bearing = headingOf(corner - from), turn = std::fabs(angleBetween(bearing, planned));
        return {mostTurn > turn, bearing, turn};
    }
    bool findWayRound(const OutlinePiece* piece, float* bearing) {           // the smaller turn of the two sides
        const float planned = headingOf(query->direction);
        Way on = wayRound(piece, kOn, true, planned, kEasyTurn), back = wayRound(piece, kBack, true, planned, kEasyTurn);
        if (!on.isFree && !back.isFree) {
            on = wayRound(piece, kOn, false, planned, kHardTurn);
            back = wayRound(piece, kBack, false, planned, kHardTurn);
            if (!on.isFree && !back.isFree) return false;
        }
        *bearing = on.isFree && !(back.isFree && on.turn > back.turn) ? on.bearing : back.bearing;
        return true;
    }
};

// ---- the room beside the way. Places as the ship sees them: x = metres to the left of the way, y = metres ahead
struct Corridor {
    Point from, direction;
    float roomLeft, roomRight, length;
    Point seenFromShip(const Point& place) const {
        const Arithmetic p;
        const Point way = place - from;
        return {static_cast<float>(p(p(double(way.y) * direction.x) - p(double(way.x) * direction.y))), exactDot(way, direction)};
    }
    bool touches(const Point& a, const Point& b) const {
        return std::max(a.y, b.y) > 0.0f && length > std::min(a.y, b.y) && std::max(a.x, b.x) > -roomRight && roomLeft > std::min(a.x, b.x);
    }
};
float crossing(const Point& a, const Point& b, float ahead) {                // where the line through both is so far ahead
    const Arithmetic p;
    return static_cast<float>(p(p(p(p(double(ahead) - a.y) / p(double(b.y) - a.y)) * p(double(b.x) - a.x)) + a.x));
}
void cutTo(float length, Point& a, Point& b) {                               // the part between the ship and the end of its way
    if (0.0f > a.y) a = {crossing(a, b, 0.0f), 0.0f};
    else if (0.0f > b.y) b = {crossing(b, a, 0.0f), 0.0f};
    if (a.y > length) a = {crossing(a, b, length), length};
    else if (b.y > length) b = {crossing(b, a, length), length};
}
struct Pushes { float fromLeft = 0.0f, fromRight = 0.0f; };                  // tangents of the turns that make room: the first one is below 0, to the right
float roomAt(float room, float ahead) {                                      // close to the ship less is asked for
    constexpr float kOpening = 1.25f;
    return std::min(room, ahead / kOpening);
}
void pushOff(const Corridor& corridor, const OutlinePiece* piece, Pushes& pushes) {
    Point a = corridor.seenFromShip(piece->from), b = corridor.seenFromShip(piece->to);
    if (!corridor.touches(a, b)) return;
    cutTo(corridor.length, a, b);
    const float mostRight = std::min(a.x, b.x), mostLeft = std::max(a.x, b.x);
    if (mostLeft > 0.0f && !(-mostRight > mostLeft)) {                       // more of it is on the left. An outline shows the ship its end there, its start on the right ?
        pushes.fromLeft = std::min(pushes.fromLeft, (b.x - roomAt(corridor.roomLeft, b.y)) / std::max(1.0f, b.y));
    } else {
        pushes.fromRight = std::max(pushes.fromRight, (roomAt(corridor.roomRight, a.y) + a.x) / std::max(1.0f, a.y));
    }
}

bool freeBearing(ZoneSearchShell* shell, BearingQuery* query) {              // true = query->bearing holds another way than the one that was asked for
    const Arithmetic p;
    const ZoneSearch& zones = zoneSearchOf(shell);
    if (!zones.isOn || kLeastWay > query->reach) return false;
    const float room = std::max(query->roomRight, query->roomLeft);
    const float half = std::sqrt(static_cast<float>(p(p(double(query->reach) * query->reach) + p(double(room) * room))));
    const ZoneQuery box{query->from, {half, half}, query->layer};
    callVia<u32>(k3_009D7050, ::game::exe::fn::ships::BSP_ShipAiAvoidZoneSearcher_RefreshCachedQuery, shell, {&box});
    if (!zones.lines.first) return false;

    WaySearch search(shell, query);
    Point direction = query->direction, end = query->from + direction * query->reach;
    bool isOther = false;
    if (const OutlinePiece* piece = search.pieceInWay(end)) {
        end = search.shortOf(direction);
        isOther = search.findWayRound(piece, &query->bearing);
        if (isOther) {
            direction = directionTo(query->bearing);
            end = query->from + direction * query->reach;
            if (search.pieceInWay(end)) end = search.shortOf(direction);
        }
    }
    if (kLeastRoom > query->roomLeft && kLeastRoom > query->roomRight) return isOther;

    const Corridor corridor{query->from, direction, query->roomLeft, query->roomRight, exactLength(query->from - end)};
    if (kLeastWay > corridor.length) return false;
    Pushes pushes;
    for (const auto* piece = x32::gp<const OutlinePiece>(zones.lines.first); piece; piece = piece->following()) pushOff(corridor, piece, pushes);
    const float push = pushes.fromRight + pushes.fromLeft;
    constexpr float kNoPush = 0.001f;
    if (!(std::fabs(push) > kNoPush)) return isOther;
    query->bearing = angleBetween(headingOf(direction), static_cast<float>(std::atan(double{push})));
    return true;
}

extern "C" const x32::Fn k3a_009DC2E0 = GAME_MEMBER(freeBearing); extern "C" void k3_009DC2E0(x32::Cpu& c) { k3a_009DC2E0(c); }   // K3 direct target
x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAiAvoidZoneSearcher_FreeBearing), "ai_ships", "freeBearing", k3a_009DC2E0},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
