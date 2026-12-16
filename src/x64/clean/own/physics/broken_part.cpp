// broken_part.cpp - a ship breaks in two: each half becomes a thing of its own, with a body in the physics and a place in the tree of the battle.
#include "node.h"
#include "physics_calls.h"

namespace game::physics {
namespace {
constexpr u32 kSettings = ::game::exe::fn::settings::get, kTree = ::game::exe::fn::hit::space;                     // one-of-a-kind objects: pointer ()
constexpr u32 kWakeThing = ::game::exe::fn::physics::wakeThing, kUpdateMatrix = ::game::exe::fn::entity::refreshWorld;            // of the thing
constexpr u32 kMatrixToPart = ::game::exe::fn::physics::matrixToPart;                                   // Matrix* of a drawn part: world to part
constexpr u32 kSetLocalBox = ::game::exe::fn::physics::setLocalBox, kPutInTree = ::game::exe::fn::physics::putInTree;             // of a node; (tree, node, 0, 0, 0)
constexpr int kSpeedOfUnit = 0x34 / 4;                                    // Vec3* (Vec3* room)
constexpr float kTopSpeed = 1000.0f, kSpinDamping = 1.0f, kTurnOver = 2.0f;
constexpr float kShareOfMass = 0.5f, kInertiaParts = 5.0f;
constexpr u32 kGroup = 1, kTouches = 0xD;

struct Settings { u8 unused[0x18]; float breakSpin; };
struct PartSolid { u8 unused[0xC]; Ref<Hull> hull; u32 unused2; Vec3 middle; };
struct SolidOfPart { Ref<PartSolid> solid; u32 part; };
struct Model { u8 unused[0x4C]; Vector<SolidOfPart> solids; };
struct ModelHolder { u8 unused[0x160]; Ref<Model> model; };
struct UnitClass { u8 unused[0xB0]; float mass; };
struct Unit {
    Ref<u32> table;
    u8 unused[0xC4 - 4];
    u32 kind;
    u8 unused2[0x360 - 0xC8];
    Ref<ModelHolder> holder;
    u8 unused3[0x538 - 0x364];
    Ref<UnitClass> type;
};
static_assert(offsetof(Model, solids) == 0x4C && offsetof(Unit, type) == 0x538);
struct Break { Ref<Unit> unit; u32 part; Vec3 place; float strength; s32 partNumber; };                                                                        // part = the drawn one, and the key of its solid
static_assert(offsetof(Break, partNumber) == 0x18);

struct Thing {
    u8 unused[0xC8], isMatrixFresh, unused2[3];
    Matrix world;
    u8 unused3[0x1A4 - 0x10C];
    u32 tracePart[8];                                                     // looked up by shots, see trace.cpp
    Node node;
    u8 unused4[0x348 - 0x320];
    Ref<UnitClass> type;
    s32 partNumber;
    u8 unused5[4];
    Ref<Body> body;
    Vec3 size, middle;                                                    // of the solid, in the axes of the part
    Vec3 breakPlace;
    float turned;
    u8 unused6[5], isInTree, unused7[0x390 - 0x386];
    u32 kind;
    u8 isSunk;
};
static_assert(offsetof(Thing, node) == 0x1C4 && offsetof(Thing, partNumber) == 0x34C && offsetof(Thing, body) == 0x354 && offsetof(Thing, breakPlace) == 0x370 && offsetof(Thing, isInTree) == 0x385 && offsetof(Thing, kind) == 0x390);

PartSolid* solidOf(const Unit& unit, u32 part) {
    const Model* model = unit.holder ? unit.holder->model.get() : nullptr;
    if (model) for (const SolidOfPart& s : model->solids) if (s.part == part) return s.solid.get();
    return nullptr;
}
Vec3 spinOutwards(Vec3 toMiddle, float strength) {                        // the broken end goes down first; toMiddle: from where the whole ship had its middle
    const float size = length(toMiddle);
    return size > 0.0f ? cross(toMiddle * (kTurnOver / size), {0.0f, 1.0f, 0.0f}) * strength : Vec3{};
}
BodyDescription describe(Thing& thing, const Break& b) {
    BodyDescription d{};
    d.mass = 1.0f;
    d.inertia = {1.0f, 1.0f, 1.0f};
    d.spinDamping = kSpinDamping;
    d.topSpeed = d.topSpin = kTopSpeed;
    setRef(d.owner, static_cast<void*>(&thing));
    if (!thing.isMatrixFresh) call(kUpdateMatrix, &thing);
    d.pose = thing.world.pose();
    d.pose.place = d.pose.toWorld(thing.middle);
    d.spin = spinOutwards(d.pose.place - thing.world.place.v, call<const Settings*>(exe::fn::settings::get, 0)->breakSpin * b.strength);
    Vec3 room;
    d.speed = *callVirtual<const Vec3*>(b.unit.get(), kSpeedOfUnit, {&room});
    return d;
}
void enterTree(Thing& thing, const Box& box) {
    Node& node = thing.node;
    if (node.partCount < 10) setRef(node.parts[node.partCount++], static_cast<void*>(thing.tracePart));
    call(kSetLocalBox, &node, {&box.low, &box.high});
    call(kPutInTree, call<void*>(kTree, 0), {&node, 0, 0, 0});
    thing.isInTree = 1;
}
}  // namespace

static void makeBrokenPart(Thing* thing, const Break* b) {
    const Unit& unit = *b->unit.get();
    const Battle* battle = global<Ref<Battle>>(calls::kBattle).get();
    call(kWakeThing, thing);
    thing->breakPlace = call<const Matrix*>(kMatrixToPart, b->part)->pose().toWorld(b->place);
    thing->turned = 0.0f;
    thing->partNumber = b->partNumber;
    thing->kind = unit.kind;
    thing->isSunk = 0;
    thing->type = unit.type;
    PartSolid* solid = solidOf(unit, b->part);
    if (!battle || !battle->world) return;
    thing->middle = solid ? solid->middle : Vec3{};

    HullDescription hull{};
    hull.kind = ShapeKind::hull;
    hull.friction = 1.0f;
    hull.group = kGroup;
    hull.mask = kTouches;
    hull.pose.turn = {{1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}};
    BodyDescription d = describe(*thing, *b);
    if (solid) {
        setRef(hull.hull, &solid->hull);
        Ref<void> shape;
        setRef(shape, static_cast<void*>(&hull));
        appendPacked(d.shapes, shape);
    }
    Body* body = createBody(battle->world.get(), &d);
    release(d.shapes.items.get());
    setRef(thing->body, body);
    const Box box = solid ? body->box : Box{};
    thing->size = box.high - box.low;
    const float mass = unit.type->mass * kShareOfMass;
    const Vec3 s{thing->size.x * thing->size.x, thing->size.y * thing->size.y, thing->size.z * thing->size.z};
    const Vec3 inertia = Vec3{s.y + s.z, s.x + s.z, s.x + s.y} * (mass / kInertiaParts);
    setMass(body, mass);
    setInertia(body, &inertia);
    enterTree(*thing, box);
}

static x32::Rep rows[] = {{0x92AAE0, "physics", "make_broken_part", GAME_MEMBER(makeBrokenPart)}};
static const bool registered = install(rows);
extern "C" int x64_keep_physics_broken_part() { return registered; }
}  // namespace game::physics
