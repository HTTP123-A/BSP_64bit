// shapes.cpp - the solids of a body: made from a description, each knows its box in the axes of the body.
#include "physics.h"
#include "physics_calls.h"
#include "physics_entry.h"

namespace game::physics {
namespace {
constexpr float kMargin = 0.02f;                                          // boxes are this much larger than the shape

void finish(Shape& shape, const Box& box) {
    shape.box = box;
    updateBox(shape.body.get());
}
Vec3 withMargin(Vec3 half) { return half + Vec3{kMargin, kMargin, kMargin}; }

void measureBall(Ball* ball) {
    const Vec3 reach = withMargin({ball->radius, ball->radius, ball->radius});
    finish(*ball, {ball->local.place - reach, ball->local.place + reach});
}
void measureBrick(Brick* brick) { finish(*brick, boxInWorld(boxAround(withMargin(brick->half)), brick->local)); }
void measureCylinder(Cylinder* c) { finish(*c, boxInWorld(boxAround(withMargin({c->radius, c->halfHeight, c->radius})), c->local)); }
void measureHull(HullShape* shape) {
    const Box& points = shape->hull->box;
    const Vec3 margin = withMargin({});
    finish(*shape, boxInWorld({points.low - margin, points.high + margin}, shape->local));
}
void measureTerrain(Terrain* t) {
    t->box.high.x = static_cast<float>(t->columns - 1) * t->stepX;
    t->box.low = {0.0f, FLT_MAX, 0.0f};
    t->box.high.y = -FLT_MAX;
    t->box.high.z = static_cast<float>(t->rows - 1) * t->stepZ;
    const auto kind = t->kind_;
    for (s32 i = 0; i < static_cast<s32>(static_cast<u32>(t->columns) * t->rows); ++i) {
        t->box.low.y = std::min(t->height(i, kind), t->box.low.y);
        t->box.high.y = std::max(t->height(i, kind), t->box.high.y);
    }
    updateBox(t->body.get());
}

template <class T> T* startShape(void* memory, u32 table, Body* body, const ShapeDescription& d) {
    T* shape = static_cast<T*>(memory);
    shape->unknown204 = 0;
    shape->table.address = table;
    setRef(shape->body, body);
    shape->kind = d.kind;
    shape->restitution = d.restitution;
    shape->friction = d.friction;
    shape->group = d.group;
    shape->mask = d.mask;
    shape->next.address = shape->previous.address = 0;
    return shape;
}
Pose poseAlong(Vec3 axis, Vec3 place) {                                   // up = the axis; the other two do not matter for a round thing
    const auto direction = [](Vec3 v) {
        const float size = length(v);
        return Vec3{v.x / size, v.y / size, v.z / size};
    };
    const Vec3 up = direction(axis);
    const Vec3 right = direction(cross(up, {0.0f, 0.0f, 1.0f}));
    return {{right, up, cross(right, up)}, place};
}

Ball* makeBall(void* memory, Body* body, const BallDescription& d) {
    Ball* ball = startShape<Ball>(memory, ::game::exe::vtable::Ball, body, d);
    ball->local = {{{1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}}, d.middle};
    ball->radius = d.radius;
    measureBall(ball);
    return ball;
}
Brick* makeBrick(void* memory, Body* body, const BrickDescription& d) {
    Brick* brick = startShape<Brick>(memory, ::game::exe::vtable::Brick, body, d);
    brick->local = d.pose;
    brick->half = d.half;
    measureBrick(brick);
    return brick;
}
Cylinder* makeCylinder(void* memory, Body* body, const CylinderDescription& d) {
    Cylinder* cylinder = startShape<Cylinder>(memory, ::game::exe::vtable::Cylinder, body, d);
    cylinder->local = poseAlong(d.axis, d.middle);
    cylinder->halfHeight = d.halfHeight;
    cylinder->radius = d.radius;
    measureCylinder(cylinder);
    return cylinder;
}
HullShape* makeHull(void* memory, Body* body, const HullDescription& d) {
    HullShape* shape = startShape<HullShape>(memory, ::game::exe::vtable::Hull, body, d);
    shape->hull = *d.hull.get();
    shape->local = d.pose;
    measureHull(shape);
    return shape;
}
Terrain* makeTerrain(void* memory, Body* body, const TerrainDescription& d) {
    Terrain* terrain = startShape<Terrain>(memory, ::game::exe::vtable::Terrain, body, d);
    terrain->cells = d.cells;
    terrain->kind_ = d.cellKind;
    terrain->local = d.pose;
    terrain->columns = d.columns;
    terrain->rows = d.rows;
    terrain->stepX = d.stepX;
    terrain->stepZ = d.stepZ;
    terrain->scale = d.parts != 0.0f ? 1.0f / d.parts : 0.0f;
    terrain->lowest = d.lowest;
    measureTerrain(terrain);
    return terrain;
}
Shape* makeShape(Body* body, const ShapeDescription& d) {
    switch (d.kind) {
    case ShapeKind::ball: return makeBall(allocate(sizeof(Ball)), body, static_cast<const BallDescription&>(d));
    case ShapeKind::box: return makeBrick(allocate(sizeof(Brick)), body, static_cast<const BrickDescription&>(d));
    case ShapeKind::cylinder: return makeCylinder(allocate(sizeof(Cylinder)), body, static_cast<const CylinderDescription&>(d));
    case ShapeKind::hull: {                                                // hulls live in the engine's own slabs (407ED0), not on the heap
        void* memory = call<void*>(::game::exe::fn::physics::takeHull, 0);
        return memory ? makeHull(memory, body, static_cast<const HullDescription&>(d)) : nullptr;
    }
    case ShapeKind::terrain: return makeTerrain(allocate(sizeof(Terrain)), body, static_cast<const TerrainDescription&>(d));
    default: return nullptr;
    }
}
}  // namespace

Shape* attachShape(Body* body, const ShapeDescription& d) {
    // as C5C940: a kind without a maker (triangle, unknown) neither links nor measures; a maker that got no memory
    // still links its null shape in; the broad phase is entered when the body had no shape before
    Shape* before = body->firstShape.get();
    Shape* shape = nullptr;
    if (d.kind != ShapeKind::triangle && static_cast<u32>(d.kind) <= static_cast<u32>(ShapeKind::terrain)) {
        shape = makeShape(body, d);
        if (before) {
            setRef(shape->next, before);
            setRef(before->previous, shape);
        }
        setRef(body->firstShape, shape);
        updateBox(body);
    }
    if (!before) enterBroadPhase(body, body->world->collisions.get());
    return shape;
}

static Shape* attachEntry(const ShapeDescription& d, Body* body) { return attachShape(body, d); }
static Ball* ballEntry(Body* body, void* memory, const BallDescription& d) { return makeBall(memory, body, d); }
static Brick* brickEntry(Body* body, void* memory, const BrickDescription& d) { return makeBrick(memory, body, d); }
static HullShape* hullEntry(Body* body, void* memory, const HullDescription& d) { return makeHull(memory, body, d); }
static Terrain* terrainEntry(Body* body, void* memory, const TerrainDescription& d) { return makeTerrain(memory, body, d); }
static Cylinder* cylinderEntry(const CylinderDescription& d, void* memory, Body* body) { return makeCylinder(memory, body, d); }

static void* deleteHull(Shape* shape, u32 flags) {                      // as 4062C0: back to the base table, the memory back to the hull slabs
    shape->table.address = ::game::exe::vtable::HullBase;
    if (flags & 1) callEngine(::game::exe::fn::physics::giveBackHull, In::eax, shape);
    return shape;
}
static void* deleteTerrain(Shape* shape, u32 flags) {                   // as 403C60: back to the base table, the memory to the heap
    shape->table.address = ::game::exe::vtable::PhysicsBase;
    if (flags & 1) release(shape);
    return shape;
}

static x32::Rep rows[] = {
    {0x4062C0, "physics", "delete_hull", GAME_MEMBER(deleteHull)},
    {0x403C60, "physics", "delete_terrain", GAME_MEMBER(deleteTerrain)},
    {0xC5C940, "physics", "attach_shape", PHYSICS_ENTRY(&attachEntry, In::ecx, In::edx)},
    {0xC585B0, "physics", "make_ball", PHYSICS_ENTRY(&ballEntry, In::ecx)},
    {0xC57B90, "physics", "make_brick", PHYSICS_ENTRY(&brickEntry, In::ecx)},
    {0xC582E0, "physics", "make_cylinder", PHYSICS_ENTRY(&cylinderEntry, In::edi)},
    {0xC57F50, "physics", "make_hull", PHYSICS_ENTRY(&hullEntry, In::ecx)},
    {0xC58840, "physics", "make_terrain", PHYSICS_ENTRY(&terrainEntry, In::ecx)},
    {0xC58520, "physics", "measure_ball", GAME_MEMBER(measureBall)},
    {0xC57880, "physics", "measure_brick", GAME_MEMBER(measureBrick)},
    {0xC57FF0, "physics", "measure_cylinder", GAME_MEMBER(measureCylinder)},
    {0xC57C40, "physics", "measure_hull", GAME_MEMBER(measureHull)},
    {0xC58690, "physics", "measure_terrain", GAME_MEMBER(measureTerrain)},
};
static const bool registered = install(rows);
extern "C" int x64_keep_physics_shapes() { return registered; }
}  // namespace game::physics
