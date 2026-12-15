// creation.cpp - worlds made and taken away.
#include "physics.h"
#include "physics_calls.h"
#include "physics_entry.h"

namespace game::physics {
struct WorldDescription {
    float step;
    Vec3 gravity;
    s32 mostSteps;
    float sleepSpeed, sleepSpin;
    s32 stepsToSleep, solver, iterations;
    float unused14, pushPart, unused1C, keptImpulse, unused38, deepest;
};
static_assert(sizeof(WorldDescription) == 0x40);

namespace {
constexpr s32 kPairsAtStart = 1000;

template <class T> T* zeroed(T* memory) { return static_cast<T*>(std::memset(static_cast<void*>(memory), 0, sizeof(T))); }
template <class T> void start(Pool<T>& pool) {
    zeroed(&pool);
    setRef(pool.head.next, &pool.tail);
    setRef(pool.tail.previous, &pool.head);
}
template <class T> void drop(Array<T>& list) {
    release(list.items.get());
    list = {};
}
template <class T> void drop(Pool<T>& pool) {
    for (const Ref<T>& page : pool.pages) release(page.get());
    drop(pool.pages);
}
template <class T> void reserve(Array<T>& list, s32 count) {
    if (list.capacity >= count) return;
    T* larger = allocateArray<T>(count);
    std::memcpy(static_cast<void*>(larger), list.items.get(), static_cast<size_t>(list.count) * sizeof(T));
    release(list.items.get());
    setRef(list.items, larger);
    list.capacity = count;
}
BroadPhase* startBroadPhase(BroadPhase* b) {
    zeroed(b)->table.address = calls::kBroadPhaseTable;
    for (Pool<Bound>& axis : b->bounds) start(axis);
    start(b->pairs);
    start(b->movable);
    start(b->fixed);
    return b;
}
void endBroadPhase(BroadPhase* b) {
    drop(b->added);
    drop(b->fixed);
    drop(b->movable);
    drop(b->pairs);
    for (Pool<Bound>& axis : b->bounds) drop(axis);
}
ManifoldPool* startManifolds(World* world) {
    ManifoldPool* m = zeroed(static_cast<ManifoldPool*>(allocate(sizeof(ManifoldPool))));
    start(*static_cast<Pool<Manifold>*>(m));
    setRef(m->world, world);
    return m;
}
void endManifolds(ManifoldPool* m) {
    drop(*static_cast<Pool<Manifold>*>(m));
}

CollisionSystem* startCollisions(CollisionSystem* c, World* world) {
    zeroed(c);
    setRef(c->world, world);
    setRef(c->broadPhase, startBroadPhase(static_cast<BroadPhase*>(allocate(sizeof(BroadPhase)))));
    setRef(c->manifolds, startManifolds(world));
    reserve(c->meetings, kPairsAtStart);
    global<u32>(calls::kConvexTestInUse) = calls::kConvexTest;
    const auto setRay = [c](ShapeKind kind, u32 test) { c->rays[static_cast<int>(kind)].address = test; };                                                      // the game's own searches along a line ask here
    setRay(ShapeKind::ball, calls::kBallRay);
    setRay(ShapeKind::box, calls::kBrickRay);
    setRay(ShapeKind::cylinder, calls::kConvexRay);
    setRay(ShapeKind::hull, calls::kConvexRay);
    return c;
}
void endCollisions(CollisionSystem* c) {
    if (c->broadPhase) { endBroadPhase(c->broadPhase.get()); release(c->broadPhase.get()); }
    if (c->manifolds) { endManifolds(c->manifolds.get()); release(c->manifolds.get()); }
    c->broadPhase.address = c->manifolds.address = 0;
    drop(c->meetings);
    drop(c->taskList);
    drop(c->tasks);
    drop(c->pairs);
}

World* startWorld(World* w, const WorldDescription& d) {
    zeroed(w);
    w->step = d.step;
    w->gravity = d.gravity;
    w->solver = d.solver;
    w->unused14 = d.unused14;
    w->pushPart = d.pushPart;
    w->unused1C = d.unused1C;
    w->keptImpulse = d.keptImpulse;
    w->deepest = d.deepest;
    w->mostSteps = d.mostSteps;
    w->iterations = d.iterations;
    w->sleepSpeed = d.sleepSpeed;
    w->sleepSpin = d.sleepSpin;
    w->stepsToSleep = d.stepsToSleep;
    start(w->fixed);
    start(w->movable);
    start(w->motions);
    setRef(w->groups.world, w);
    setRef(w->collisions, startCollisions(static_cast<CollisionSystem*>(allocate(sizeof(CollisionSystem))), w));
    Motion* still = w->motions.take();                                    // the first one belongs to all fixed bodies
    std::memset(static_cast<void*>(still), 0, offsetof(Motion, previous));
    return w;
}
void endWorld(World* w) {
    clearWorld(w);
    if (w->collisions) { endCollisions(w->collisions.get()); release(w->collisions.get()); }
    w->collisions.address = 0;
    drop(w->taskList);
    drop(w->tasks);
    clearGroups(w->groups);
    drop(w->groups.items);
    drop(w->leaving);
    drop(w->motions);
    drop(w->movable);
    drop(w->fixed);
}
}  // namespace

World* createWorld(Engine& e, const WorldDescription& d) {
    World* world = startWorld(static_cast<World*>(allocate(sizeof(World))), d);
    Ref<World> reference;
    setRef(reference, world);
    appendPacked(e.worlds, reference);
    return world;
}
void removeWorld(Engine& e, World* world) {
    if (!world || indexOf(e.worlds, world) < 0) return;
    removeItem(e.worlds, world);
    endWorld(world);
    release(world);
}
static World* createWorldEntry(Engine* e, const WorldDescription* d) { return createWorld(*e, *d); }
static World* startWorldEntry(World* world, const WorldDescription* d) { return startWorld(world, *d); }
static void* deleteBroadPhase(BroadPhase* b, u32 flags) {
    endBroadPhase(b);
    if (flags & 1) release(b);
    return b;
}

static x32::Rep rows[] = {
    {0xC420E0, "physics", "create_world", GAME_MEMBER(createWorldEntry)},
    {0xC55DF0, "physics", "remove_world", PHYSICS_ENTRY(&removeWorld, In::esi, In::edx)},
    {0xC41AD0, "physics", "start_world", PHYSICS_ENTRY(&startWorldEntry)},
    {0xC4DC60, "physics", "end_world", PHYSICS_ENTRY(&endWorld)},
    {0xC38070, "physics", "start_collisions", PHYSICS_ENTRY(&startCollisions)},
    {0xC32250, "physics", "end_collisions", PHYSICS_ENTRY(&endCollisions)},
    {0xC36F10, "physics", "start_broad_phase", PHYSICS_ENTRY(&startBroadPhase)},
    {0x4043F0, "physics", "end_broad_phase", PHYSICS_ENTRY(&endBroadPhase)},
    {0x4043D0, "physics", "delete_broad_phase", GAME_MEMBER(deleteBroadPhase)},
    {0x406F20, "physics", "end_manifolds", PHYSICS_ENTRY(&endManifolds, In::eax)},
};
static const bool registered = install(rows);
extern "C" int x64_keep_physics_creation() { return registered; }
}  // namespace game::physics
