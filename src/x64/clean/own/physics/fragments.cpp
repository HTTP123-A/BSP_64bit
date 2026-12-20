// fragments.cpp - pieces that fly off a broken unit: each gets a body of its own that falls, floats and sinks.
#include "../shared/owners.h"
#include "physics.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "physics_calls.h"
#include "physics_entry.h"

namespace game::physics {
namespace {
constexpr float kWeightOfVolume = 0.1f;                                   // of a fragment's box
constexpr float kTopSpeed = 1000.0f, kTopSpin = 2.0f, kDampingInWater = 2.0f;
constexpr float kInertiaParts = 5.0f;
constexpr u32 kGroup = 4, kTouches = 0xD;                                 // fragments are shapes of group 4
constexpr u32 kPlaceIsFresh = 2;

struct ScenePart {                                                        // what is drawn
    Ref<u32> table;
    u8 unused[0x5C - 4];
    u32 flags;
    u8 unused2[0xF0 - 0x60];
    Matrix world;
};
static_assert(offsetof(ScenePart, world) == 0xF0);

struct FragmentDescription {
    Ref<ScenePart> part;
    float secondsLeft;
    Vec3 speed, spin;
    Ref<HullDescription> hull;                                            // none: a box without contacts
    Vec3 middle;                                                          // of the body, in the axes of the part
    float lift;
    Ref<void> owner;
    u8 unused[0x54 - 0x38];
    float visible;
};
static_assert(offsetof(FragmentDescription, visible) == 0x54 && offsetof(FragmentDescription, owner) == 0x34);

struct Fragment {
    Ref<ScenePart> part;
    float secondsLeft, lift;
    Ref<Body> body;
    Vec3 middle;
    float visible;
};
static_assert(sizeof(Fragment) == 0x20);
struct Fading { Ref<void> part; float secondsLeft; };
struct Fragments { Vector<Fading> fading; Vector<Fragment> flying; };

World* battleWorld() {
    const Battle* battle = owners::game<Ref<Battle>>().get();
    return battle ? battle->world.get() : nullptr;
}

Pose poseOf(ScenePart& part) {
    if (!(part.flags & kPlaceIsFresh)) call(::game::exe::fn::node::refreshWorld, &part);
    return part.world.pose();
}
BodyDescription describe(const FragmentDescription& f) {
    BodyDescription d{};
    d.mass = 1.0f;
    d.inertia = {1.0f, 1.0f, 1.0f};
    d.pose = poseOf(*f.part.get());
    d.pose.place += d.pose.turn.apply(f.middle);
    d.speed = f.speed;
    d.spin = f.spin;
    d.topSpeed = kTopSpeed;
    d.topSpin = kTopSpin;
    d.owner = f.owner;
    d.speedDamping = d.spinDamping = d.pose.place.y > 0.0f ? 0.0f : kDampingInWater;
    return d;
}
Vec3 inertiaOf(Vec3 size, float mass) {
    const Vec3 s{size.x * size.x, size.y * size.y, size.z * size.z};
    return Vec3{s.y + s.z, s.x + s.z, s.x + s.y} * (mass / kInertiaParts);
}
}  // namespace

// isHeavySlow: the same blow throws a large piece less far
static void addFragment(Fragments* list, const FragmentDescription* f, bool isHeavySlow) {
    World* world = battleWorld();
    if (!world || !f->part) return;
    BodyDescription d = describe(*f);
    if (f->hull) {
        f->hull->group = kGroup;
        f->hull->mask = kTouches;
        Ref<void> shape;
        setRef(shape, static_cast<void*>(f->hull.get()));
        appendPacked(d.shapes, shape);
    }
    Body* body = createBody(world, &d);
    release(d.shapes.items.get());
    if (!body->firstShape) {
        Box room;
        const Box& box = *callVirtual<const Box*>(f->part.get(), calls::kBoxOfPart, {&room});
        body->box = {box.low - f->middle, box.high - f->middle};
    }
    const Vec3 size = body->box.high - body->box.low;
    const float mass = size.x * size.y * size.z * kWeightOfVolume;
    const Vec3 speed = f->speed * (1.1f / (mass + 0.1f)), inertia = inertiaOf(size, mass);
    if (isHeavySlow) setSpeed(body, &speed);
    setMass(body, mass);
    setInertia(body, &inertia);
    Fragment fragment{f->part, f->secondsLeft, f->lift, {}, f->middle, f->visible};
    setRef(fragment.body, body);
    list->flying.append(fragment);
}
static void removeFragments(Fragments* list) {                            // at the end of a battle
    World* world = battleWorld();
    for (const Fragment& fragment : list->flying)
        if (world && fragment.body) leave(world, fragment.body.get());
    list->flying.clear();
    list->fading.clear();
}

static x32::Rep rows[] = {
    {0x447510, "physics", "add_fragment", GAME_MEMBER(addFragment)},
    {0x447060, "physics", "remove_fragments", GAME_MEMBER(removeFragments)},
};
extern "C" const x32::Fn k3a_00447060 = GAME_MEMBER(removeFragments); extern "C" void k3_00447060(x32::Cpu& c) { k3a_00447060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00447510 = GAME_MEMBER(addFragment); extern "C" void k3_00447510(x32::Cpu& c) { k3a_00447510(c); }   // K3 direct target
static const bool registered = install(rows);
extern "C" int x64_keep_physics_fragments() { return registered; }
}  // namespace game::physics
