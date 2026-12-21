// touch_brick.cpp - brick against brick: the direction in which they overlap least tells how they touch. A side against a side gives the corners of the common
// area, an edge against an edge gives one point.
#include "physics.h"

namespace game::physics {
namespace {
constexpr float kSidesFirst = 0.001f;                                     // an edge must be better by this: sides rest more calmly
constexpr float kParallel = 1e-5f, kAlmostParallel = 1e-4f;
constexpr float kGap = 0.01f;                                             // corners this far apart still count

struct Solidity {                                                         // a brick in the world
    Turn axes;
    Vec3 middle, half;
    explicit Solidity(const Solid& s) : axes(s.shape->local.turn.then(s.body->turn)), middle(s.body->toWorld(s.shape->local.place)), half(static_cast<const Brick*>(s.shape)->half) {}
    float reach(Vec3 direction) const { return dot(magnitude(axes.applyInverse(direction)), half); }
    Vec3 corner(Vec3 direction) const {                                   // the furthest one
        const Vec3 d = axes.applyInverse(direction);
        return middle + axes.apply({std::copysign(half.x, d.x), std::copysign(half.y, d.y), std::copysign(half.z, d.z)});
    }
    Vec3 toWorld(Vec3 v) const { return middle + axes.apply(v); }
    Vec3 toLocal(Vec3 v) const { return axes.applyInverse(v - middle); }
};

struct Overlap {
    enum Kind { sideOfA, sideOfB, edges };
    Kind kind;
    int axisA, axisB;
    Vec3 normal;                                                          // from A to B
    float least;                                                          // minus the depth
};
class OverlapSearch {
public:
    OverlapSearch(const Solidity& a, const Solidity& b) : a_(a), b_(b), between_(b.middle - a.middle) {}
    bool run(Overlap& best) {                                             // false: a gap in some direction
        best.least = -FLT_MAX;
        for (int i = 0; i < 3; ++i) if (!offer(a_.axes.row(i), {Overlap::sideOfA, i, 0, {}, 0.0f}, best)) return false;
        for (int i = 0; i < 3; ++i) if (!offer(b_.axes.row(i), {Overlap::sideOfB, 0, i, {}, 0.0f}, best)) return false;
        best.least += kSidesFirst;
        for (int i = 0; i < 3; ++i)
            for (int k = 0; k < 3; ++k) {
                const Vec3 direction = cross(a_.axes.row(i), b_.axes.row(k));
                if (lengthSquared(direction) >= kParallel && !offer(direction, {Overlap::edges, i, k, {}, 0.0f}, best)) return false;
            }
        if (best.kind != Overlap::edges) best.least -= kSidesFirst;
        return true;
    }
private:
    bool offer(Vec3 direction, Overlap candidate, Overlap& best) const {
        const float apart = dot(between_, direction);
        // A face already has its own half extent. Only project the other brick onto it.
        const float reachA = candidate.kind == Overlap::sideOfA ? axisOf(a_.half, candidate.axisA) : a_.reach(direction);
        const float reachB = candidate.kind == Overlap::sideOfB ? axisOf(b_.half, candidate.axisB) : b_.reach(direction);
        candidate.least = std::fabs(apart) - (reachA + reachB);
        if (candidate.least > 0.0f) return false;
        if (candidate.kind == Overlap::edges) {
            const float size = length(direction);
            candidate.least /= size;
            direction = {direction.x / size, direction.y / size, direction.z / size};
        }
        candidate.normal = apart < 0.0f ? -direction : direction;
        if (candidate.least > best.least) best = candidate;
        return true;
    }
    const Solidity &a_, &b_;
    Vec3 between_;
};

struct Polygon {
    Vec3 points[8];                                                       // a side cut by four planes has at most eight corners
    int count;
    // keeps what lies on this side of the limit; the order of the points is the game's (C347D0, C34240, C33710, C33CA0): the solver takes them one after the other
    void cut(int axis, bool isUpper, float limit) {
        const Polygon all = *this;
        count = 0;
        if (!all.count) return;
        const auto isKept = [=](Vec3 p) { return isUpper ? !(axisOf(p, axis) > limit) : !(axisOf(p, axis) < limit); };
        Vec3 before = all.points[all.count - 1];
        for (int i = 0; i < all.count; ++i) {
            const Vec3 corner = all.points[i];
            if (isKept(before) != isKept(corner)) {
                Vec3 crossing = before + (corner - before) * ((limit - axisOf(before, axis)) / (axisOf(corner, axis) - axisOf(before, axis)));
                axisOf(crossing, axis) = limit;
                add(crossing);
            }
            if (isKept(corner)) add(corner);
            before = corner;
        }
    }
private:
    void add(Vec3 p) { if (count < 8) points[count++] = p; }
};

constexpr int firstAcross(int axis) { return axis == 0 ? 1 : 0; }         // the two axes of a side, the lower one first
constexpr int secondAcross(int axis) { return axis == 2 ? 1 : 2; }

Polygon sideFacing(const Solidity& brick, Vec3 direction, const Solidity& seenFrom) {                                     // the side that looks along direction
    const Vec3 d = brick.axes.applyInverse(direction), size = magnitude(d);
    const int axis = size.x >= size.y && size.x >= size.z ? 0 : size.y >= size.z ? 1 : 2, u = firstAcross(axis), v = secondAcross(axis);
    Polygon side{};
    side.count = 4;
    for (int i = 0; i < 4; ++i) {
        Vec3 corner;
        axisOf(corner, axis) = std::copysign(axisOf(brick.half, axis), axisOf(d, axis));
        axisOf(corner, u) = i == 1 || i == 2 ? axisOf(brick.half, u) : -axisOf(brick.half, u);
        axisOf(corner, v) = i >= 2 ? axisOf(brick.half, v) : -axisOf(brick.half, v);
        side.points[i] = seenFrom.toLocal(brick.toWorld(corner));
    }
    return side;
}
// resting = the brick whose side touches, other = the one whose corners press on it
void touchSide(const Solidity& resting, const Solidity& other, int axis, Vec3 outward, bool isSideOfA, Touches& found, const Pose& bodyA, const Pose& bodyB, Vec3 normal) {
    Polygon area = sideFacing(other, -outward, resting);
    const int first = firstAcross(axis), second = secondAcross(axis);
    area.cut(first, false, -axisOf(resting.half, first));
    area.cut(first, true, axisOf(resting.half, first));
    area.cut(second, true, axisOf(resting.half, second));
    area.cut(second, false, -axisOf(resting.half, second));
    found.count = 0;
    for (int i = 0; i < area.count; ++i) {
        const float depth = axisOf(resting.half, axis) - std::fabs(axisOf(area.points[i], axis));
        if (depth < -kGap) continue;
        const Vec3 corner = resting.toWorld(area.points[i]), onSide = corner + outward * depth;
        found.points[found.count++] = {bodyA.toLocal(isSideOfA ? onSide : corner), bodyB.toLocal(isSideOfA ? corner : onSide), normal};
    }
}
Touch touchEdges(const Solidity& a, const Solidity& b, const Overlap& overlap, const Pose& bodyA, const Pose& bodyB) {
    Vec3 onA = a.corner(overlap.normal), onB = b.corner(-overlap.normal);
    const Vec3 alongA = a.axes.row(overlap.axisA), alongB = b.axes.row(overlap.axisB), between = onB - onA;
    const float both = dot(alongA, alongB), space = 1.0f - both * both, fromA = dot(alongA, between), fromB = -dot(alongB, between);
    if (space > kAlmostParallel) {                                        // the points of the two lines that are closest to each other
        onA += alongA * ((fromA + both * fromB) / space);
        onB += alongB * ((both * fromA + fromB) / space);
    }
    return {bodyA.toLocal(onA), bodyB.toLocal(onB), overlap.normal};
}
}  // namespace

bool touchBricks(const Solid& solidA, const Solid& solidB, Touches& found) {
    const Solidity a(solidA), b(solidB);
    Overlap overlap;
    if (!OverlapSearch(a, b).run(overlap)) return false;
    if (overlap.kind == Overlap::edges) {
        found.count = 1;
        found.points[0] = touchEdges(a, b, overlap, *solidA.body, *solidB.body);
    } else if (overlap.kind == Overlap::sideOfA) touchSide(a, b, overlap.axisA, overlap.normal, true, found, *solidA.body, *solidB.body, overlap.normal);
    else touchSide(b, a, overlap.axisB, -overlap.normal, false, found, *solidA.body, *solidB.body, overlap.normal);
    return true;
}

static bool bricksEntry(void*, Touches* found, const Shape* a, const Pose* bodyA, const Shape* b, const Pose* bodyB) { return touchBricks({a, bodyA}, {b, bodyB}, *found); }
static x32::Rep rows[] = {{0xC49A30, "physics", "bricks", GAME_MEMBER(bricksEntry)}};
static const bool registered = install(rows);
extern "C" int x64_keep_physics_touch_brick() { return registered; }
}  // namespace game::physics
