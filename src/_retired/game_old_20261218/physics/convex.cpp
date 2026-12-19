// convex.cpp - nearest points of two convex solids: the corner of "A minus B" that is closest to zero is searched for with a point, edge, triangle or tetrahedron that
// moves towards zero (Gilbert, Johnson, Keerthi).
#include "convex.h"

namespace game::physics {
namespace {
constexpr int kMostTries = 64;
constexpr double kZero = 1e-12, kProgress = 1e-9;

Vec3 furthestOfHull(const Hull& hull, Vec3 d) {                           // climbs from neighbour to neighbour; every top of a convex body is the highest
    const HullPoint* points = hull.points.get();
    const u16* neighbours = hull.neighbours.get();
    if (hull.count <= 0) return {};
    s32 best = 0;
    float height = dot(points[0].place, d);
    for (bool climbs = true; climbs;) {
        climbs = false;
        if (!neighbours) {
            for (s32 i = 1; i < hull.count; ++i)
                if (dot(points[i].place, d) > height) height = dot(points[best = i].place, d);
            break;
        }
        const u16* list = neighbours + points[best].neighbours;
        for (int i = 1; i <= list[0]; ++i) {
            const float h = dot(points[list[i]].place, d);
            if (h <= height) continue;
            height = h;
            best = list[i];
            climbs = true;
        }
    }
    return points[best].place;
}
Vec3 furthestOf(const Shape& shape, Vec3 d) {                             // in the axes of the shape
    switch (shape.kind) {
    case ShapeKind::ball: return unit(d) * static_cast<const Ball&>(shape).radius;
    case ShapeKind::box: {
        const Vec3 half = static_cast<const Brick&>(shape).half;
        return {std::copysign(half.x, d.x), std::copysign(half.y, d.y), std::copysign(half.z, d.z)};
    }
    case ShapeKind::cylinder: {
        const Cylinder& c = static_cast<const Cylinder&>(shape);
        const Vec3 side = unit({d.x, 0.0f, d.z}) * c.radius;
        return {side.x, std::copysign(c.halfHeight, d.y), side.z};
    }
    case ShapeKind::hull: return furthestOfHull(*static_cast<const HullShape&>(shape).hull.get(), d);
    default: return {};
    }
}

struct Corner { Exact onA, onB, between; };                               // between = onA - onB
struct Simplex {
    Corner corners[4];
    double part[4];                                                       // the nearest point to zero = sum of part * corner
    int count = 0;
    Exact nearest() const {
        Exact sum;
        for (int i = 0; i < count; ++i) sum = sum + corners[i].between * part[i];
        return sum;
    }
    void keep(std::initializer_list<std::pair<int, double>> wanted) {
        Corner kept[4];
        double parts[4];
        int n = 0;
        for (const auto& [index, p] : wanted) { kept[n] = corners[index]; parts[n++] = p; }
        for (int i = 0; i < n; ++i) { corners[i] = kept[i]; part[i] = parts[i]; }
        count = n;
    }
};

void reduceEdge(Simplex& s) {
    const Exact a = s.corners[0].between, along = s.corners[1].between - a;
    const double size = dot(along, along), t = size > 0.0 ? -dot(a, along) / size : 0.0;
    if (t <= 0.0) s.keep({{0, 1.0}});
    else if (t >= 1.0) s.keep({{1, 1.0}});
    else s.keep({{0, 1.0 - t}, {1, t}});
}
void reduceTriangle(Simplex& s) {                                         // the regions of Ericson, Real-Time Collision Detection 5.1.5, for the point zero
    const Exact a = s.corners[0].between, b = s.corners[1].between, c = s.corners[2].between, ab = b - a, ac = c - a;
    const double d1 = -dot(ab, a), d2 = -dot(ac, a), d3 = -dot(ab, b), d4 = -dot(ac, b), d5 = -dot(ab, c), d6 = -dot(ac, c);
    if (d1 <= 0.0 && d2 <= 0.0) return s.keep({{0, 1.0}});
    if (d3 >= 0.0 && d4 <= d3) return s.keep({{1, 1.0}});
    if (d6 >= 0.0 && d5 <= d6) return s.keep({{2, 1.0}});
    const double overC = d1 * d4 - d3 * d2, overB = d5 * d2 - d1 * d6, overA = d3 * d6 - d5 * d4;
    if (overC <= 0.0 && d1 >= 0.0 && d3 <= 0.0) return s.keep({{0, d3 / (d3 - d1)}, {1, d1 / (d1 - d3)}});
    if (overB <= 0.0 && d2 >= 0.0 && d6 <= 0.0) return s.keep({{0, d6 / (d6 - d2)}, {2, d2 / (d2 - d6)}});
    if (overA <= 0.0 && d4 >= d3 && d5 >= d6) {
        const double t = (d4 - d3) / ((d4 - d3) + (d5 - d6));
        return s.keep({{1, 1.0 - t}, {2, t}});
    }
    const double all = overA + overB + overC;
    s.keep({{0, overA / all}, {1, overB / all}, {2, overC / all}});
}
bool reduceTetrahedron(Simplex& s) {                                      // false: zero is inside
    static constexpr int kSides[4][4] = {{0, 1, 2, 3}, {0, 2, 3, 1}, {0, 3, 1, 2}, {1, 3, 2, 0}};
    Simplex best;
    double least = DBL_MAX;
    for (const auto& side : kSides) {
        const Exact a = s.corners[side[0]].between, normal = cross(s.corners[side[1]].between - a, s.corners[side[2]].between - a);
        const double zero = -dot(a, normal), fourth = dot(s.corners[side[3]].between - a, normal);
        if (zero * fourth >= 0.0 && fourth != 0.0) continue;              // zero and the fourth corner lie on the same side
        Simplex triangle = s;
        triangle.keep({{side[0], 0.0}, {side[1], 0.0}, {side[2], 0.0}});
        reduceTriangle(triangle);
        const Exact point = triangle.nearest();
        if (dot(point, point) < least) { least = dot(point, point); best = triangle; }
    }
    if (least == DBL_MAX) return false;
    s = best;
    return true;
}
Corner cornerTowards(const Convex& a, const Convex& b, Exact direction) {
    const Exact onA = a.furthest(direction), onB = b.furthest(-direction);
    return {onA, onB, onA - onB};
}
}  // namespace

Exact Convex::furthest(Exact direction) const {
    if (!shape_) return place_;
    const Vec3 d = rounded(direction * (1.0 / std::max(std::sqrt(dot(direction, direction)), DBL_MIN)));                                                          // else a short one would vanish in a float
    return place_ + exact(pose_.turn.apply(furthestOf(*shape_, pose_.turn.applyInverse(d))));
}
Exact Convex::middle() const {
    if (!shape_ || shape_->kind != ShapeKind::hull) return place_;
    return place_ + exact(pose_.turn.apply(static_cast<const HullShape*>(shape_)->hull->box.middle()));
}

Nearest nearestPoints(const Convex& a, const Convex& b) {
    Simplex s;
    const Exact start = b.middle() - a.middle();
    s.corners[0] = cornerTowards(a, b, dot(start, start) > kZero ? start : Exact{1.0, 0.0, 0.0});
    s.part[0] = 1.0;
    s.count = 1;
    for (int i = 0; i < kMostTries; ++i) {
        const Exact v = s.nearest();
        const double distance = dot(v, v);
        if (distance < kZero) return {false};
        const Corner next = cornerTowards(a, b, -v);
        if (distance - dot(v, next.between) <= kProgress * distance + kZero) break;                                                                             // nothing lies closer to zero
        Simplex wider = s;
        wider.corners[wider.count++] = next;
        if (wider.count == 2) reduceEdge(wider);
        else if (wider.count == 3) reduceTriangle(wider);
        else if (!reduceTetrahedron(wider)) return {false};
        const Exact point = wider.nearest();
        if (dot(point, point) >= distance) break;                         // only rounding is left
        s = wider;
    }
    Nearest found{true};
    for (int i = 0; i < s.count; ++i) {
        found.onA = found.onA + s.corners[i].onA * s.part[i];
        found.onB = found.onB + s.corners[i].onB * s.part[i];
    }
    return found;
}
}  // namespace game::physics
