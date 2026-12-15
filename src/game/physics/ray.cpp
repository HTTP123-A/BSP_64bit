// ray.cpp - where a line from start to end enters a shape.
#include "convex.h"
#include "../shared/geometry.h"

namespace game::physics {
namespace {
constexpr double kOnSurface = 1e-3;
constexpr int kMostSteps = 64;

bool enterBall(float radius, Vec3 start, Vec3 along, RayHit& hit) {       // around zero
    const float a = lengthSquared(along), b = dot(start, along), c = lengthSquared(start) - radius * radius;
    if (c < 0.0f) { hit = {start, unit(along)}; return true; }
    const float inside = b * b - a * c;
    if (inside < 0.0f || a <= 0.0f) return false;
    const float part = (-b - std::sqrt(inside)) / a;
    if (part < 0.0f || part > 1.0f) return false;
    hit.place = start + along * part;
    hit.normal = unit(hit.place);
    return true;
}
bool enterBrick(Vec3 half, Vec3 start, Vec3 along, RayHit& hit) {
    int side;
    if (!enterBox(boxAround(half), {start, start + along}, hit.place, &side)) return false;
    hit.normal = {0.0f, 0.0f, 0.0f};
    axisOf(hit.normal, side) = axisOf(hit.place, side) < 0.0f ? -1.0f : 1.0f;
    return true;
}
bool enterConvex(const Shape& shape, Vec3 start, Vec3 along, RayHit& hit) {                                                                                     // goes on to the plane at the nearest point, until it is there
    const Convex solid(shape, {{{1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}}, {}});
    const Exact from = exact(start), way = exact(along);
    double part = 0.0;
    Exact normal = exact(unit(along));
    for (int i = 0; i < kMostSteps; ++i) {
        const Exact at = from + way * part;
        const Nearest nearest = nearestPoints(solid, Convex(at));
        const Exact off = at - nearest.onA;
        const double distance = std::sqrt(dot(off, off));
        if (!nearest.isApart) { hit = {rounded(at), rounded(normal)}; return true; }
        const Exact outward = off * (1.0 / distance);
        const double closing = -dot(outward, way);
        if (closing <= 0.0) return false;
        part += distance / closing;
        if (part > 1.0) return false;
        normal = outward;
        if (distance <= kOnSurface) { hit = {rounded(from + way * part), rounded(normal)}; return true; }
    }
    return false;
}
}  // namespace

bool hitByRay(const Shape& shape, Vec3 start, Vec3 end, RayHit& hit) {
    const Pose pose = shape.local.then(shape.body->pose);
    const Vec3 from = pose.toLocal(start), along = pose.turn.applyInverse(end - start);
    bool isHit = false;
    switch (shape.kind) {
    case ShapeKind::ball: isHit = enterBall(static_cast<const Ball&>(shape).radius, from, along, hit); break;
    case ShapeKind::box: isHit = enterBrick(static_cast<const Brick&>(shape).half, from, along, hit); break;
    case ShapeKind::cylinder:
    case ShapeKind::hull: isHit = enterConvex(shape, from, along, hit); break;
    default: return false;                                                // the ground has its own, faster search
    }
    if (isHit) hit = {pose.toWorld(hit.place), pose.turn.apply(hit.normal)};
    return isHit;
}

static bool rayEntry(void*, RayHit* hit, const Shape* shape, const Vec3* start, const Vec3* end) { return hitByRay(*shape, *start, *end, *hit); }
static x32::Rep rows[] = {
    {0xC50740, "physics", "ball", GAME_MEMBER(rayEntry)},
    {0xC50DD0, "physics", "brick", GAME_MEMBER(rayEntry)},
    {0xC44780, "physics", "convex", GAME_MEMBER(rayEntry)},
};
static const bool registered = install(rows);
extern "C" int x64_keep_physics_ray() { return registered; }
}  // namespace game::physics
