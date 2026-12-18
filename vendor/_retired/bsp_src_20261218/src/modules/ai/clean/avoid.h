// avoid.h - what keeps ships off the land and planes off the hills: the height grid of the map, the coast lines, the avoid zones (rings of corners).
#pragma once
#include <cstdint>
#include "geometry.h"

namespace ai {
// ---- height of the land
struct TerrainGrid {
    float origin;                                                            // added to a world coordinate, the same for both axes
    float cell;                                                              // metres per cell
    float heightScale;                                                       // metres per unit of a cell
    int32_t size;                                                            // size x size cells, row after row
    const uint8_t* cells;
    uint32_t cellCount;
};
inline Vec2 cellAt(const TerrainGrid& g, const Vec2& p) {                    // with fraction, inside the grid
    const float last = static_cast<float>(g.size - 2);
    return {limited((p.x + g.origin) / g.cell, 0.0f, last), limited((p.y + g.origin) / g.cell, 0.0f, last)};
}
inline float terrainHeight(const TerrainGrid& g, const Vec2& p) {            // 0 = sea, also without a map
    if (g.cells == nullptr || g.size < 2 || g.cellCount < static_cast<uint32_t>(g.size) * static_cast<uint32_t>(g.size)) return 0.0f;
    const Vec2 at = cellAt(g, p);
    const int32_t column = static_cast<int32_t>(at.x), row = static_cast<int32_t>(at.y);
    const float right = at.x - static_cast<float>(column), up = at.y - static_cast<float>(row);
    const uint8_t *const near_ = g.cells + row * g.size + column, *const far_ = near_ + g.size;
    const float nearSide = near_[0] + static_cast<float>(near_[1] - near_[0]) * right, farSide = far_[0] + static_cast<float>(far_[1] - far_[0]) * right;
    return (nearSide + (farSide - nearSide) * up) * g.heightScale;
}

// ---- coast lines
struct Coast { const Segment* segments; int count; };
inline float distanceToCoast(const Coast& coast, const Vec2& p) {
    float best = kFar;
    for (int i = 0; i < coast.count; ++i) best = std::min(best, distance(coast.segments[i], p));
    return best;
}
// The way from - to ends at the first coast it meets. Returns that segment, -1 = free way; hit = the end of the way
inline int firstCoastHit(const Coast& coast, const Vec2& from, const Vec2& to, Vec2& hit) {
    int found = -1;
    if (coast.count > 0) hit = to;
    for (int i = 0; i < coast.count; ++i) if (crossing({from, hit}, coast.segments[i], hit)) found = i;
    return found;
}
// A ship wants to turn from heading `now` to `wanted` on a circle. Where the coast cuts that arc the wanted heading is pulled back. Returns the last segment
// that did it, -1 = none
inline int limitTurn(const Coast& coast, const Vec2& ship, float radius, float now, float& wanted) {
    int found = -1;
    for (int i = 0; i < coast.count; ++i) {
        Vec2 hits[2];
        const int n = circleHits(ship, radius, coast.segments[i], hits);
        const float turn = angleDifference(wanted, now);
        for (int k = 0; k < n; ++k) {
            const float there = angleDifference(heading(hits[k] - ship), now);
            if (turn > 0.0f ? there > 0.0f && there < turn : there < 0.0f && there > turn) {
                wanted = wrapped(now + there);
                found = i;
            }
        }
    }
    return found;
}
// Room between a turning circle and the coast, in the quarter that the two directions span in front of p
inline float turnRoom(const Coast& coast, const Vec2& p, float radius, const Vec2& direction1, const Vec2& direction2) {
    const auto cutBehind = [&p](const Vec2& direction, Segment& s) {         // false: nothing of it is 1 m in front
        const float a = dot(s.a - p, direction), b = dot(s.b - p, direction);
        if (a <= 1.0f && b <= 1.0f) return false;
        if (a < 0.0f) s.a = s.b + (s.a - s.b) * (b / (b - a));
        else if (b < 0.0f) s.b = s.a + (s.b - s.a) * (a / (a - b));
        return true;
    };
    float best = kFar;
    for (int i = 0; i < coast.count; ++i) {
        Segment s = coast.segments[i];
        if (!cutBehind(direction1, s) || !cutBehind(direction2, s)) continue;
        const float a = distance(s.a, p), b = distance(s.b, p);
        if (a > radius || b > radius) best = std::min(best, std::min(a, b) - radius);
    }
    return best;
}

// ---- avoid zones
struct Corner {
    Vec2 point;
    Vec2 edgeDirection;                                                      // of the edge to the next corner
    Vec2 normal;                                                             // outwards
    float edgeLength;
    float turnAngle, clearanceScale;                                         // not used here
};
static_assert(sizeof(Corner) == 36);                                         // the game's layout
struct Zone {
    const Corner* corners;
    int count;
    Vec2 low, high;                                                          // the box around it
    const Corner& before(int i) const { return corners[i > 0 ? i - 1 : count - 1]; }
    Segment edge(int i) const { return {before(i).point, corners[i].point}; }      // ends at corner i
    bool isNear(const Vec2& p, float margin) const { return p.x >= low.x - margin && p.x < high.x + margin && p.y >= low.y - margin && p.y < high.y + margin; }
};
inline bool contains(const Zone& zone, const Vec2& p) {
    if (!zone.isNear(p, 0.0f)) return false;
    bool inside = false;                                                     // an odd number of edges lies west of p
    for (int i = 0; i < zone.count; ++i) {
        const Segment e = zone.edge(i);
        if ((p.y >= e.a.y) != (p.y >= e.b.y) && p.x > e.a.x + (e.b.x - e.a.x) * (p.y - e.a.y) / (e.b.y - e.a.y)) inside = !inside;
    }
    return inside;
}
struct BoundaryPoint {
    Vec2 point;                                                              // on the boundary, or `outside` metres off it
    Segment edge;
    bool atCorner;
};
// the point of the boundary nearest to p; false: the zone has no corners
inline bool nearestBoundary(const Zone& zone, const Vec2& p, float outside, BoundaryPoint& out) {
    float best = kFar;
    for (int i = 0; i < zone.count; ++i) {
        const Corner &from = zone.before(i), &to = zone.corners[i];
        const float along = dot(p - from.point, from.edgeDirection) / from.edgeLength, part = along > 0.0f ? std::min(along, 1.0f) : 0.0f;
        const Vec2 point = part < 1.0f ? from.point + (to.point - from.point) * part : to.point;      // exactly: the next edge begins there
        const float away = distance(point, p);
        if (!(away < best)) continue;
        best = away;
        out.point = point + (from.normal * (1.0f - part) + to.normal * part) * outside;
        out.edge = zone.edge(i);
        out.atCorner = part <= 0.0f || part >= 1.0f;
    }
    return best < kFar;
}
inline float distance(const Zone& zone, const Segment& way) {
    float best = kFar;
    for (int i = 0; i < zone.count; ++i) best = std::min(best, distance(zone.edge(i), way));
    return best;
}
struct ZoneSide {
    float distance;                                                          // 0 = inside, kFar = more than the margin away from its box
    Vec2 direction;                                                          // unit vector: the way out, or away from the zone
};
inline ZoneSide zoneSide(const Zone& zone, const Vec2& p, float margin) {
    if (!zone.isNear(p, margin)) return {kFar, {0.0f, 0.0f}};
    if (contains(zone, p)) {
        BoundaryPoint exit{};
        nearestBoundary(zone, p, 1.0f, exit);
        return {0.0f, unit(exit.point - p)};
    }
    ZoneSide side{kFar, {0.0f, 0.0f}};
    for (int i = 0; i < zone.count; ++i) {
        const Vec2 point = nearestPoint(zone.edge(i), p);
        const float away = distance(point, p);
        if (away < side.distance) side = {away, unit(p - point)};
    }
    return side;
}
// Closer to the zone than the margin: how strongly and which way to slide along it
struct Slide { Vec2 tangent; bool used; };
inline Slide slideAlong(const Zone& zone, const Vec2& p, float margin) {
    BoundaryPoint b{};
    if (!zone.isNear(p, margin) || !nearestBoundary(zone, p, 0.0f, b)) return {};
    const float side = contains(zone, p) ? -1.0f : 1.0f, away = distance(p, b.point) * side;
    if (away > margin) return {};
    const Vec2 out = unit(p - b.point) * side;
    return {Vec2{out.y, -out.x} * (margin - away), true};
}
}  // namespace ai
