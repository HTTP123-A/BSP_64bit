// hits.cpp - lines and spheres against triangles: where a line meets the ground of one tile, and how near a ball comes to the parts of a hull.
#include "terrain.h"
#include <span>

namespace game {
namespace {
// ---- a ball and a triangle
// The nearest point of the triangle is corner + s * a + t * b. Over the whole plane the square of the distance is a parabola in s and t; when its lowest point
// lies outside of the triangle, the nearest point is on an edge. After "Distance Between Point and Triangle in 3D", D. Eberly.
float triangleDistanceSquared(const Vec3* point, const Vec3* corner, const Vec3* second, const Vec3* third) {
    const Vec3 a = *second - *corner, b = *third - *corner, d = *corner - *point;
    const double aa = dot(a, a), ab = dot(a, b), bb = dot(b, b), da = dot(d, a), db = dot(d, b), dd = dot(d, d);
    const auto onEdge = [dd](double slope, double size) { return slope >= 0 ? dd : -slope >= size ? size + 2 * slope + dd : dd - slope * slope / size; };
    const auto onFirst = [&] { return onEdge(da, aa); };                  // corner to second
    const auto onSecond = [&] { return onEdge(db, bb); };                 // corner to third
    const auto inside = [&](double s, double t) { return s * (aa * s + ab * t + 2 * da) + t * (ab * s + bb * t + 2 * db) + dd; };
    const auto onFar = [&] {                                              // second to third
        const double part = bb + db - ab - da, size = aa - 2 * ab + bb;
        return part <= 0 ? bb + 2 * db + dd : part >= size ? aa + 2 * da + dd : inside(part / size, 1 - part / size);
    };
    const double area = std::fabs(static_cast<float>(aa * bb - ab * ab));
    const double s = static_cast<float>(ab * db - bb * da), t = static_cast<float>(ab * da - aa * db);
    double squared;
    if (s + t <= area) {
        if (s < 0) squared = t < 0 && da < 0 ? onFirst() : onSecond();
        else if (t < 0) squared = onFirst();
        else squared = inside(s / area, t / area);
    } else if (s < 0) squared = bb + db > ab + da ? onFar() : onSecond();
    else if (t < 0) squared = aa + da > ab + db ? onFar() : onFirst();
    else squared = onFar();
    return std::fabs(static_cast<float>(squared));                        // sums may fall a little below 0
}
float triangleDistance(const Vec3* point, const Vec3* corner, const Vec3* second, const Vec3* third) { return std::sqrt(triangleDistanceSquared(point, corner, second, third)); }

struct Triangle { s16 corners[3]; };
struct HullShape { u8 a[0x18]; Vector<Vec3> points; Vector<Triangle> triangles; };
static_assert(offsetof(HullShape, triangles) == 0x28);
struct HullPart {                                                         // the triangles in one small box
    u8 a[0xC];
    Ref<HullShape> shape;
    Vector<u16> triangles;
    Ref<Vec3> low, high;
};
static_assert(offsetof(HullPart, triangles) == 0x10 && offsetof(HullPart, high) == 0x24);
bool touchesBall(HullPart* part, const Vec3* middle, const float* radius, float* distance) {
    float nearest = *radius * *radius;
    // the box test through the game's own 85BF90 (point to box, squared), with the pointers as the exe passes them: nothing is read here first
    if (callFloatRegisters(::game::exe::fn::other::BSP_Aabb_PointDistanceSquared, middle, part->low.address, {part->high.address}) > nearest) return false;
    const HullShape& shape = *part->shape.get();
    bool isFound = false;
    // as 723B70: every element is taken through the checked operator[] of the library (an index past the end = invalid parameter); corners are signed
    const auto at = [](const auto& vector, u32 index) -> const auto& {
        if (!vector.first || index >= static_cast<u32>(vector.size())) call(::game::exe::fn::crt::invalidParameter, 0);
        return vector.first.get()[index];
    };
    const s32 count = part->triangles.size();
    for (s32 i = 0; i < count; ++i) {
        const auto& c = at(shape.triangles, at(part->triangles, static_cast<u32>(i))).corners;
        const Vec3 &p0 = at(shape.points, static_cast<u32>(c[0])), &p1 = at(shape.points, static_cast<u32>(c[1])), &p2 = at(shape.points, static_cast<u32>(c[2]));
        const float d = triangleDistanceSquared(middle, &p0, &p1, &p2);
        if (d < nearest) { nearest = d; isFound = true; }
    }
    if (isFound) *distance = std::sqrt(nearest);
    return isFound;
}

// ---- a point in a flat triangle: how much of each corner it is made of
void sharesOfCorners(float* first, float* second, float ax, float az, float bx, float bz, float cx, float cz, float px, float pz, float* third) {
    const double ux = bx - ax, uz = bz - az, vx = cx - ax, vz = cz - az, wx = px - ax, wz = pz - az;
    const float uu = static_cast<float>(ux * ux + uz * uz), uv = static_cast<float>(ux * vx + uz * vz), vv = static_cast<float>(vx * vx + vz * vz);
    const float wu = static_cast<float>(wx * ux + wz * uz), wv = static_cast<float>(wx * vx + wz * vz);
    const float size = static_cast<float>(double{uu} * vv - double{uv} * uv);
    *second = static_cast<float>((double{vv} * wu - double{uv} * wv) / size);
    *third = static_cast<float>((double{uu} * wv - double{uv} * wu) / size);
    *first = 1.0f - *second - *third;
}

// ---- a line and a square of the ground, made of two triangles that share the edge from corner 1 to corner 3. Only from above; the line has no ends here
double volume(const Exact& a, const Exact& b, const Exact& c) { return static_cast<float>(dot(a, cross(b, c))); }
bool lineHitsSquare(const Vec3* corner0, const Vec3* corner1, const Vec3* corner2, const Vec3* corner3, const Vec3* from, const Vec3* to, Vec3* hit) {
    const auto seen = [from](const Vec3* p) { return exact(*p - *from); };
    const Exact way = exact(*to - *from), p1 = seen(corner1), p3 = seen(corner3);
    const double beside = static_cast<float>(dot(cross(p1, way), p3));    // on which side of the shared edge
    const bool isSecond = !(beside < 0);
    const Vec3* outer = isSecond ? corner2 : corner0;
    const Exact p = seen(outer);
    const double share3 = static_cast<float>(dot(cross(p1, way), p)) * (isSecond ? -1.0 : 1.0);
    if (share3 < 0) return false;
    const double share1 = isSecond ? volume(way, p, p3) : volume(way, p3, p);
    if (share1 < 0) return false;
    const double shareOuter = std::fabs(beside), one = static_cast<float>(1.0 / (share1 + share3 + shareOuter));
    *hit = rounded(exact(*corner1) * (share1 * one) + exact(*outer) * (shareOuter * one) + exact(*corner3) * (share3 * one));
    return true;
}

// ---- a line and the ground of one tile: from square to square, always over the side that is reached first
struct Axis {                                                             // one of x and z
    s32 at, last, step;
    float next, perSquare;                                                // parts of the line: where the next side is crossed, and how much a square takes
    Axis(float from, float to) {
        constexpr double kSquare = 9.375;                                 // metres
        at = static_cast<s32>(std::floor(from / kSquare));
        last = static_cast<s32>(std::floor(to / kSquare));
        step = to > from ? 1 : -1;
        const double low = at * kSquare;
        next = static_cast<float>(step > 0 ? (low + kSquare - from) / (double{to} - from) : (from - low) / (double{from} - to));
        perSquare = static_cast<float>(kSquare / std::fabs(to - from));
    }
    bool advance() {                                                      // false: that was the last one
        if (at == last) return false;
        next += perSquare;
        at += step;
        return true;
    }
};
bool tileHit(HeightTile* tile, const Vec3* from, const Vec3* to, Vec3* hit) {
    constexpr float kTile = 300.0f, kSquare = 9.375f;
    const float x0 = kTile * static_cast<float>(tile->column), z0 = kTile * static_cast<float>(tile->row);
    Axis x(from->x - x0, to->x - x0), z(from->z - z0, to->z - z0);
    const auto corner = [&](s32 column, s32 row) {
        float height = 0;
        callVirtual(tile->heights.get(), kSample, {&height, column, row});
        return Vec3{static_cast<float>(column) * kSquare + x0, height, static_cast<float>(row) * kSquare + z0};
    };
    const auto isInside = [](s32 v) { return v >= 0 && v < kCellsPerTile; };
    for (x32::s64 left = std::abs(x32::s64{x.last} - x.at) + std::abs(x32::s64{z.last} - z.at); left >= 0; --left) {                                                          // the game goes on for ever when rounding makes the line miss its last square
        if (isInside(x.at) && isInside(z.at)) {
            const Vec3 c0 = corner(x.at, z.at), c1 = corner(x.at + 1, z.at), c2 = corner(x.at + 1, z.at + 1), c3 = corner(x.at, z.at + 1);
            if (lineHitsSquare(&c0, &c1, &c2, &c3, from, to, hit)) return true;
        }
        if (!(z.next >= x.next ? x : z).advance()) return false;
    }
    return false;
}

#define ROW_REGISTERS(VA, NAME, F) {VA, "scene_hits", NAME, GAME_REGISTERS(F)},
x32::Rep rows[] = {
    ROW_REGISTERS(0x85DF60, "triangleDistanceSquared", triangleDistanceSquared)
    ROW_REGISTERS(0x85E4B0, "triangleDistance", triangleDistance)
    {0x723B70, "scene_hits", "touchesBall", GAME_MEMBER(touchesBall)},
    ROW_REGISTERS(0x4F3EF0, "sharesOfCorners", sharesOfCorners)
    ROW_REGISTERS(0xADEB80, "lineHitsSquare", lineHitsSquare)
    {0xADF1B0, "scene_hits", "tileHit", GAME_MEMBER(tileHit)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game
