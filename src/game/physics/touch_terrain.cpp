// touch_terrain.cpp - a height field against a hull: every corner of the hull below the ground is a contact. And the choice of the test for two shapes.
#include "physics.h"

namespace game::physics {
namespace {
constexpr s32 kMostPoints = 8;

struct Ground { float height, slopeX, slopeZ; };                          // the slopes are those of the whole cell
bool groundAt(const Terrain& t, Vec3 at, Ground& ground) {                // at in the axes of the terrain; false: beside the field
    if (t.stepX <= 0.0f || t.stepZ <= 0.0f) return false;
    const float x = at.x / t.stepX, z = at.z / t.stepZ;
    if (!(x >= 0.0f && z >= 0.0f && x <= static_cast<float>(t.columns - 1) && z <= static_cast<float>(t.rows - 1))) return false;
    const s32 column = std::min(static_cast<s32>(x), t.columns - 2), row = std::min(static_cast<s32>(z), t.rows - 2);
    if (column < 0 || row < 0) return false;
    const float inX = x - static_cast<float>(column), inZ = z - static_cast<float>(row);
    const float h00 = t.height(column, row), h10 = t.height(column + 1, row), h01 = t.height(column, row + 1), h11 = t.height(column + 1, row + 1);
    const float near = h00 + (h10 - h00) * inX, far = h01 + (h11 - h01) * inX;
    ground = {near + (far - near) * inZ, (h10 + h11 - h00 - h01) / (2.0f * t.stepX), (h01 + h11 - h00 - h10) / (2.0f * t.stepZ)};
    return true;
}
}  // namespace

bool touchTerrain(const Solid& terrain, const Solid& solid, Touches& found) {
    const Terrain& field = *static_cast<const Terrain*>(terrain.shape);
    const Hull& hull = *static_cast<const HullShape*>(solid.shape)->hull.get();
    found.count = 0;
    for (s32 i = 0; i < hull.count && found.count < kMostPoints; ++i) {
        const Vec3 corner = solid.body->toWorld(solid.shape->local.toWorld(hull.points.get()[i].place));
        const Vec3 at = field.local.toLocal(terrain.body->toLocal(corner));
        Ground ground;
        if (!groundAt(field, at, ground) || at.y > ground.height) continue;
        const Vec3 up = unit({-ground.slopeX, 1.0f, -ground.slopeZ});
        const Vec3 surface = at + up * (ground.height - at.y);            // moved out along the normal by the height: deep corners are pushed harder on a slope
        found.points[found.count++] = {field.local.toWorld(surface), solid.body->toLocal(corner), terrain.body->turn.apply(field.local.turn.apply(up))};
    }
    return found.count > 0;
}

static bool swapped(bool (*test)(const Solid&, const Solid&, Touches&), const Solid& a, const Solid& b, Touches& found) {
    if (!test(b, a, found)) return false;
    for (s32 i = 0; i < found.count; ++i) {
        std::swap(found.points[i].localA, found.points[i].localB);
        found.points[i].normal = -found.points[i].normal;
    }
    return true;
}
bool touch(const Solid& a, const Solid& b, Touches& found) {
    const ShapeKind kindA = a.shape->kind, kindB = b.shape->kind;
    if (kindA == ShapeKind::triangle || kindB == ShapeKind::triangle) return false;
    if (kindA == ShapeKind::terrain) return kindB == ShapeKind::hull && touchTerrain(a, b, found);                                                              // the ground only stops hulls
    if (kindB == ShapeKind::terrain) return kindA == ShapeKind::hull && swapped(touchTerrain, a, b, found);
    if (kindA == ShapeKind::ball && kindB == ShapeKind::ball) return touchBalls(a, b, found);
    if (kindA == ShapeKind::box && kindB == ShapeKind::box) return touchBricks(a, b, found);
    if (kindA == ShapeKind::box && kindB == ShapeKind::ball) return touchBrickBall(a, b, found);
    if (kindA == ShapeKind::ball && kindB == ShapeKind::box) return swapped(touchBrickBall, a, b, found);
    return touchConvex(a, b, found);
}

static bool terrainEntry(void*, Touches* found, const Shape* a, const Pose* bodyA, const Shape* b, const Pose* bodyB) { return touch({a, bodyA}, {b, bodyB}, *found); }
static x32::Rep rows[] = {{0xC53630, "physics", "terrain", GAME_MEMBER(terrainEntry)}};
static const bool registered = install(rows);
extern "C" int x64_keep_physics_touch_terrain() { return registered; }
}  // namespace game::physics
