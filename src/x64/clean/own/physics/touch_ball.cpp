// touch_ball.cpp - ball against ball, ball against brick.
#include "physics.h"

namespace game::physics {
namespace {
constexpr float kSquaredNothing = 1e-12f;
Vec3 middleOf(const Solid& s) { return s.body->toWorld(s.shape->local.place); }
void addTouch(Touches& found, const Solid& a, const Solid& b, Vec3 onA, Vec3 onB, Vec3 normal) { found.points[found.count++] = {a.body->toLocal(onA), b.body->toLocal(onB), normal}; }
// from inside a brick: out through the nearest side
Vec3 nearestSide(Vec3 inside, Vec3 half, float& distance) {
    const Vec3 left = half - magnitude(inside);
    const int axis = left.x <= left.y && left.x <= left.z ? 0 : left.y <= left.z ? 1 : 2;
    Vec3 out{0.0f, 0.0f, 0.0f};
    axisOf(out, axis) = axisOf(inside, axis) < 0.0f ? -1.0f : 1.0f;
    distance = axisOf(left, axis);
    return out;
}
}  // namespace

bool touchBalls(const Solid& a, const Solid& b, Touches& found) {
    const float radiusA = static_cast<const Ball*>(a.shape)->radius, radiusB = static_cast<const Ball*>(b.shape)->radius;
    const Vec3 middleA = middleOf(a), middleB = middleOf(b), between = middleB - middleA;
    const float squared = lengthSquared(between);
    if (!(squared < (radiusA + radiusB) * (radiusA + radiusB))) return false;
    const Vec3 normal = squared > kSquaredNothing ? unit(between) : Vec3{0.0f, 1.0f, 0.0f};
    found.count = 0;
    addTouch(found, a, b, middleA + normal * radiusA, middleB - normal * radiusB, normal);
    return true;
}

bool touchBrickBall(const Solid& brick, const Solid& ball, Touches& found) {
    const Vec3 half = static_cast<const Brick*>(brick.shape)->half;
    const float radius = static_cast<const Ball*>(ball.shape)->radius;
    const Turn axes = brick.shape->local.turn.then(brick.body->turn);
    const Vec3 middle = middleOf(ball), inBrick = axes.applyInverse(middle - middleOf(brick));
    const Vec3 outside = inBrick - least(most(inBrick, -half), half);     // from the nearest point of the brick to the ball
    const float squared = lengthSquared(outside);
    if (squared > radius * radius) return false;
    Vec3 normal;
    float distance;                                                       // of the ball's middle from the surface; below 0 inside
    if (squared > 0.0f) {
        distance = std::sqrt(squared);
        normal = outside * (1.0f / distance);
    } else {
        normal = nearestSide(inBrick, half, distance);
        distance = -distance;
    }
    normal = axes.apply(normal);
    found.count = 0;
    addTouch(found, brick, ball, middle - normal * distance, middle - normal * radius, normal);
    return true;
}

static bool ballsEntry(void*, Touches* found, const Shape* a, const Pose* bodyA, const Shape* b, const Pose* bodyB) { return touchBalls({a, bodyA}, {b, bodyB}, *found); }
static bool brickBallEntry(void*, Touches* found, const Shape* a, const Pose* bodyA, const Shape* b, const Pose* bodyB) {
    if (a->kind == ShapeKind::box) return touchBrickBall({a, bodyA}, {b, bodyB}, *found);
    if (!touchBrickBall({b, bodyB}, {a, bodyA}, *found)) return false;
    Touch& touch = found->points[0];
    std::swap(touch.localA, touch.localB);
    touch.normal = -touch.normal;
    return true;
}
static x32::Rep rows[] = {
    {0xC518D0, "physics", "balls", GAME_MEMBER(ballsEntry)},
    {0xC48330, "physics", "brick_ball", GAME_MEMBER(brickBallEntry)},
};
static const bool registered = install(rows);
extern "C" int x64_keep_physics_touch_ball() { return registered; }
}  // namespace game::physics
