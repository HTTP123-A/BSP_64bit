// touch_convex.cpp - any two shapes without hollows. Apart by less than the margin: the nearest points. Overlapping: the direction out that is shortest among 26, then
// B is put just outside along it and the nearest points give the true direction.
#include "convex.h"
#include <algorithm>
#include <array>

namespace game::physics {
namespace {
constexpr double kMargin = 0.02, kSameSquared = 1e-8, kOutside = 0.25;
constexpr int kImprovements = 3;
constexpr size_t kFollowed = 3;

Exact unit(Exact v) {
    const double size = std::sqrt(dot(v, v));
    return size > 0.0 ? v * (1.0 / size) : Exact{0.0, 1.0, 0.0};
}
struct Contact { Exact onA, onB, normal; double depth() const { return dot(onA - onB, normal); } };

double overlapAlong(const Convex& a, const Convex& b, Exact normal) { return dot(a.furthest(normal) - b.furthest(-normal), normal); }

Contact improved(Contact contact, const Convex& a, const Convex& b) {
    for (int i = 0; i < kImprovements; ++i) {
        const Exact out = contact.normal * (std::max(contact.depth(), 0.0) + kOutside);
        Convex moved = b;
        moved.move(out);
        const Nearest nearest = nearestPoints(a, moved);
        if (!nearest.isApart) break;
        contact = {nearest.onA, nearest.onB - out, unit(nearest.onB - nearest.onA)};
    }
    return contact;
}
// The best of the 26 may lead to a valley that is not the deepest: the first few are all followed
Contact shortestWayOut(const Convex& a, const Convex& b) {
    const Exact between = b.middle() - a.middle();
    std::array<Contact, 26> ways;
    size_t count = 0;
    for (int i = 0; i < 27; ++i) {                                        // along the axes and diagonals of the world
        if (i == 13) continue;                                            // no direction
        const Exact direction = unit({i / 9 - 1.0, i / 3 % 3 - 1.0, i % 3 - 1.0});
        if (dot(direction, between) >= 1e-5) ways[count++] = {a.furthest(direction), b.furthest(-direction), direction};
    }
    if (!count) ways[count++] = {a.furthest({0.0, 1.0, 0.0}), b.furthest({0.0, -1.0, 0.0}), {0.0, 1.0, 0.0}};                                                   // one middle for both
    const size_t followed = std::min(count, kFollowed);
    std::partial_sort(ways.begin(), ways.begin() + followed, ways.begin() + count, [](const Contact& x, const Contact& y) { return x.depth() < y.depth(); });
    Contact best{};
    double least = DBL_MAX;
    for (size_t i = 0; i < followed; ++i) {
        const Contact way = improved(ways[i], a, b);
        const double overlap = overlapAlong(a, b, way.normal);
        if (overlap < least) { least = overlap; best = way; }
    }
    return best;
}
}  // namespace

bool touchConvex(const Solid& solidA, const Solid& solidB, Touches& found) {
    const Pose poseA = solidA.shape->local.then(*solidA.body), poseB = solidB.shape->local.then(*solidB.body);
    const Vec3 origin = poseA.place;
    const Convex a(*solidA.shape, {poseA.turn, {}}), b(*solidB.shape, {poseB.turn, poseB.place - origin});                                                      // near zero: no digits are lost far out on the map
    const Nearest nearest = nearestPoints(a, b);
    const Exact between = nearest.onB - nearest.onA;
    if (nearest.isApart && dot(between, between) > kMargin * kMargin) return false;
    Contact contact{nearest.onA, nearest.onB, unit(between)};
    if (!nearest.isApart || dot(between, between) <= kSameSquared) contact = shortestWayOut(a, b);
    const Exact onA = contact.onB + contact.normal * contact.depth();     // both points on one line along the normal
    found.count = 1;
    found.points[0] = {solidA.body->toLocal(rounded(onA) + origin), solidB.body->toLocal(rounded(contact.onB) + origin), rounded(contact.normal)};
    return true;
}

static bool convexEntry(void*, Touches* found, const Shape* a, const Pose* bodyA, const Shape* b, const Pose* bodyB) { return touchConvex({a, bodyA}, {b, bodyB}, *found); }
static x32::Rep rows[] = {{0xC535E0, "physics", "convex", GAME_MEMBER(convexEntry)}};
static const bool registered = install(rows);
extern "C" int x64_keep_physics_touch_convex() { return registered; }
}  // namespace game::physics
