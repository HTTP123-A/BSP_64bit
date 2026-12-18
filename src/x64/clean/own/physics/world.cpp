// world.cpp - the step of the simulation, and bodies that come and go.
#include "physics.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "physics_calls.h"
#include "physics_entry.h"

namespace game::physics {
namespace {
constexpr float kShortestStep = 5e-5f;                                    // seconds
constexpr s32 kStepsBeforeSleep = 20;

float inverse(float v) { return v > 0.0f ? 1.0f / v : 0.0f; }

void releaseStorage(Body* body) {                                         // what belongs to a body beside its shapes
    dropManifolds(body);
    if (!body->is(kFixed)) body->world->motions.giveBack(body->motion.get());
    release(body->manifolds.items.get());
    body->manifolds = {};
}
void startMotion(Body* body, const BodyDescription& d) {                  // as C43CA0: the three unused bytes and the list links stay
    Motion& m = *body->motion.get();
    m.hasNoSpin = d.hasNoSpin;
    m.before = d.pose;
    m.speed = d.speed;
    m.spin = d.spin;
    m.topSpin = d.topSpin;
    m.topSpeed = d.topSpeed;
    m.force = m.torque = m.push = m.pushSpin = Vec3{0.0f, 0.0f, 0.0f};
    m.speedDamping = d.speedDamping;
    m.spinDamping = d.spinDamping;
    m.inverseMass = 1.0f / d.mass;                                        // no test: a mass of 0 gives infinity
    m.inverseInertia = Vec3{inverse(d.inertia.x), inverse(d.inertia.y), inverse(d.inertia.z)};
    m.inverseInertiaWorld.right = m.inverseInertiaWorld.up = m.inverseInertiaWorld.front = Vec3{0.0f, 0.0f, 0.0f};
}
void startBody(Body* body, const BodyDescription& d) {                    // as C43CA0: the world, the motion, the list links and the unused word stay
    body->manifolds = {};
    body->flags = d.flags;
    if (!(d.flags & kFixed)) startMotion(body, d);
    body->pose = d.pose;
    body->stepsToSleep = kStepsBeforeSleep;
    body->box.low = body->box.high = Vec3{0.0f, 0.0f, 0.0f};
    body->solverStep = 0;
    body->solverIndex = 0;
    body->groupMark = 0;
    body->proxy.address = 0;
    body->listener.address = d.listener.address;
    body->firstShape.address = 0;
    body->owner.address = d.owner.address;
}
void removeBody(World* world, Body* body) {
    if (body->proxy) callVirtual(body->world->collisions->broadPhase.get(), static_cast<int>(ListSlot::remove), {body->proxy.get()});     // the body's own world, as C4D980
    body->flags &= ~static_cast<u32>(kHasProxy);
    body->proxy.address = 0;
    for (Shape* shape = body->firstShape.get(); shape;) {
        Shape* next = shape->next.get();
        callVirtual(shape, 1, {1});
        shape = next;
    }
    body->firstShape.address = 0;
    releaseStorage(body);
    (body->is(kFixed) ? world->fixed : world->movable).giveBack(body);
}
}  // namespace

void updateBox(Body* body) {
    body->box = emptyBox();
    Box& box = body->box;
    for (Shape* shape = body->firstShape.get(); shape; shape = shape->next.get()) {   // as C55FC0: both corners of each shape widen both corners
        for (const Vec3& corner : {shape->box.low, shape->box.high}) {
            if (box.low.x > corner.x) box.low.x = corner.x;
            if (box.low.y > corner.y) box.low.y = corner.y;
            if (box.low.z > corner.z) box.low.z = corner.z;
            if (corner.x > box.high.x) box.high.x = corner.x;
            if (corner.y > box.high.y) box.high.y = corner.y;
            if (corner.z > box.high.z) box.high.z = corner.z;
        }
    }
    if (!body->is(kHasProxy)) return;
    body->proxy->box = boxInWorld(body->box, body->pose);
    callVirtual(body->world->collisions->broadPhase.get(), static_cast<int>(ListSlot::move), {body->proxy.get()});
}
void enterBroadPhase(Body* body, CollisionSystem* system) {
    body->flags |= kHasProxy;
    const Box box = boxInWorld(body->box, body->pose);
    body->proxy.address = callVirtual(system->broadPhase.get(), static_cast<int>(ListSlot::add), {body, &box, body->flags & kFixed});
}

void oneStep(World* world, float step) {
    callEngine(::game::exe::fn::physics::moveSpeeds, In::esi, world, {step});
    collide(*world->collisions.get());
    makeGroups(world->groups);
    for (s32 i = 0; i < world->groups.count; ++i) solveGroup(*world, world->groups.items[i], step);
    callEngine(::game::exe::fn::physics::movePlaces, In::ebx, world, {step});
    sleepGroups(world->groups);
}

void simulate(World* world, float seconds) {
    ++world->stepNumber;
    removeLeaving(world);
    for (Body& body : world->movable) body.motion->before = body.pose;
    float left = seconds + world->timeLeft;
    s32 steps = world->mostSteps;
    for (; steps > 0 && left > world->step; --steps) {
        oneStep(world, world->step);
        left -= world->step;
    }
    if (steps > 0 && left > kShortestStep) oneStep(world, left);
    world->timeLeft = 0.0f;                                               // what did not fit into the steps is lost: the game slows down
}

Body* createBody(World* world, const BodyDescription* d) {
    const bool isFixed = (d->flags & kFixed) != 0;
    Body* body = (isFixed ? world->fixed : world->movable).take();
    setRef(body->motion, isFixed ? world->motions.head.next.get() : world->motions.take());
    startBody(body, *d);
    setRef(body->world, world);                                           // after the start, as the exe
    for (const Ref<void>& shape : d->shapes) attachShape(body, *static_cast<const ShapeDescription*>(shape.get()));
    return body;
}
void leave(World* world, Body* body) {
    Ref<Body> reference;
    setRef(reference, body);
    appendPacked(world->leaving, reference);
}
void removeLeaving(World* world) {
    for (s32 i = 0; i < world->leaving.count; ++i) removeBody(world, world->leaving[i].get());
    world->leaving.count = 0;
}

void clearWorld(World* world) {
    for (Pool<Body>* bodies : {&world->fixed, &world->movable})
        while (bodies->count > 0) removeBody(world, bodies->head.next.get());
    world->leaving.count = 0;
}

// ---- small changes to a body; speed and force wake it
static void wake(Body* body) { body->flags &= ~static_cast<u32>(kResting | kAsleep); }
void setSpeed(Body* body, const Vec3* speed) {
    body->motion->speed = *speed;
    wake(body);
}
static void setSpin(Body* body, const Vec3* spin) {
    body->motion->spin = *spin;
    wake(body);
}
static void addForce(Body* body, const Vec3* force) {
    body->motion->force += *force;
    wake(body);
}
static void addTorque(Body* body, const Vec3* torque) {
    body->motion->torque += *torque;
    wake(body);
}
static void setSpeedDamping(Body* body, float damping) { body->motion->speedDamping = damping; }
static void setSpinDamping(Body* body, float damping) { body->motion->spinDamping = damping; }
void setMass(Body* body, float mass) { body->motion->inverseMass = inverse(mass); }
static float massOf(const Body* body) { return body->is(kFixed) ? 0.0f : inverse(body->motion->inverseMass); }
static float inverseUnlessZero(float v) { return v == 0.0f ? 0.0f : 1.0f / v; }  // C37E70 tests for equal to 0 only: a negative number and a NaN are divided into
void setInertia(Body* body, const Vec3* inertia) {
    body->motion->inverseInertia.x = inverseUnlessZero(inertia->x);
    body->motion->inverseInertia.y = inverseUnlessZero(inertia->y);
    body->motion->inverseInertia.z = inverseUnlessZero(inertia->z);
}
static void setBox(Body* body, const Vec3* low, const Vec3* high) { body->box = {*low, *high}; }
static Shape* firstShapeOf(const Body* body) { return body->firstShape.get(); }
static void boxOf(const Body* body, Vec3* low, Vec3* high) {
    *low = body->box.low;
    *high = body->box.high;
}
static void initBody(Body* body, const BodyDescription* d) { startBody(body, *d); }

static x32::Rep rows[] = {
    {0xC5C540, "physics", "simulate", GAME_MEMBER(simulate)},
    {0xC5BB30, "physics", "one_step", GAME_STDCALL(oneStep)},
    {0xC5D580, "physics", "create_body", GAME_MEMBER(createBody)},
    {0xC43CA0, "physics", "start_body", PHYSICS_ENTRY(&initBody, In::eax, In::edx)},
    {0xC34F70, "physics", "leave", GAME_MEMBER(leave)},
    {0xC4D980, "physics", "remove_leaving", GAME_MEMBER(removeLeaving)},
    {0xC43C00, "physics", "release_storage", GAME_STDCALL(releaseStorage)},
    {0xC55FC0, "physics", "update_box", PHYSICS_ENTRY(&updateBox, In::esi)},
    {0xC4DAA0, "physics", "clear_world", PHYSICS_ENTRY(&clearWorld, In::ebx)},
    {0xC37E50, "physics", "set_speed", GAME_MEMBER(setSpeed)},
    {0xC37E20, "physics", "set_spin", GAME_MEMBER(setSpin)},
    {0xC35360, "physics", "add_force", GAME_MEMBER(addForce)},
    {0xC35330, "physics", "add_torque", GAME_MEMBER(addTorque)},
    {0xC37E00, "physics", "set_speed_damping", GAME_MEMBER(setSpeedDamping)},
    {0xC37DE0, "physics", "set_spin_damping", GAME_MEMBER(setSpinDamping)},
    {0xC37F40, "physics", "set_mass", GAME_MEMBER(setMass)},
    {0xC31FC0, "physics", "mass", GAME_MEMBER(massOf)},
    {0xC37E70, "physics", "set_inertia", GAME_MEMBER(setInertia)},
    {0xC31DC0, "physics", "first_shape", GAME_MEMBER(firstShapeOf)},
    {0xC31F90, "physics", "box", GAME_MEMBER(boxOf)},
    {0xC31F60, "physics", "set_box", GAME_MEMBER(setBox)},
    {0xC50470, "physics", "enter_broad_phase", PHYSICS_ENTRY(&enterBroadPhase, In::esi)},
};
extern "C" const x32::Fn k3a_00C31FC0 = GAME_MEMBER(massOf); extern "C" void k3_00C31FC0(x32::Cpu& c) { k3a_00C31FC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C34F70 = GAME_MEMBER(leave); extern "C" void k3_00C34F70(x32::Cpu& c) { k3a_00C34F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C5C540 = GAME_MEMBER(simulate); extern "C" void k3_00C5C540(x32::Cpu& c) { k3a_00C5C540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C5D580 = GAME_MEMBER(createBody); extern "C" void k3_00C5D580(x32::Cpu& c) { k3a_00C5D580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C31DC0 = GAME_MEMBER(firstShapeOf); extern "C" void k3_00C31DC0(x32::Cpu& c) { k3a_00C31DC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C31F90 = GAME_MEMBER(boxOf); extern "C" void k3_00C31F90(x32::Cpu& c) { k3a_00C31F90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C35330 = GAME_MEMBER(addTorque); extern "C" void k3_00C35330(x32::Cpu& c) { k3a_00C35330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C37DE0 = GAME_MEMBER(setSpinDamping); extern "C" void k3_00C37DE0(x32::Cpu& c) { k3a_00C37DE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C37E00 = GAME_MEMBER(setSpeedDamping); extern "C" void k3_00C37E00(x32::Cpu& c) { k3a_00C37E00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C37E20 = GAME_MEMBER(setSpin); extern "C" void k3_00C37E20(x32::Cpu& c) { k3a_00C37E20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C37E50 = GAME_MEMBER(setSpeed); extern "C" void k3_00C37E50(x32::Cpu& c) { k3a_00C37E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C37E70 = GAME_MEMBER(setInertia); extern "C" void k3_00C37E70(x32::Cpu& c) { k3a_00C37E70(c); }   // K3 direct target
static const bool registered = install(rows);
extern "C" int x64_keep_physics_world() { return registered; }
}  // namespace game::physics
