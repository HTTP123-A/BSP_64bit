// physics_world.h - a small world for the tests: made without the engine's threads; a task runs at once where it is handed in.
#pragma once
#include "harness.h"
#include "../../own/physics/physics.h"
#include "../../own/physics/physics_calls.h"

namespace x32 { bool set_fn(u32 va, Fn fn, const char* name); }
namespace test {
using namespace game::physics;

template <class T> void startPool(Pool<T>& pool) {
    setRef(pool.head.next, &pool.tail);
    setRef(pool.tail.previous, &pool.head);
}
inline void runAtOnce(Cpu& c) {                                           // in place of the engine's scheduler: eax = list of tasks, argument = number
    const u32 eax = c.eax, list = c.eax, count = x32::m32(c.esp + 4), esp = c.esp;
    for (u32 i = 0; i < count; ++i) callVirtual(x32::gp<void>(x32::m32(list + 4 * i)), 0);
    c.eax = eax;
    c.esp = esp + 8;
}
template <class T> void makeTasks(Array<T>& tasks, Array<Ref<T>>& list, u32 table, s32 count) {
    setRef(tasks.items, fresh<T>(count));
    setRef(list.items, fresh<Ref<T>>(count));
    tasks.count = tasks.capacity = list.count = list.capacity = count;
    for (s32 i = 0; i < count; ++i) {
        tasks[i].table.address = table;
        setRef(list[i], &tasks[i]);
    }
}
inline World* makeWorld(s32 tasks = 2) {
    static const bool isSet = x32::set_fn(0xC33140, &runAtOnce, "tasks of the tests");
    (void)isSet;
    // the engine's own stop watch, which the C++ has no use for: a tree of nodes, all made already
    auto* nodes = fresh<u32>(0x200);
    auto* watch = fresh<u32>(0x40);
    nodes[0] = nodes[1] = addressOf(nodes);
    for (int i = 1; i < 0x40; ++i) watch[i] = addressOf(nodes);
    global<u32>(0x109E9F8) = addressOf(watch);
    nodes[2] = 0;
    Engine* e = fresh<Engine>();
    auto* holder = fresh<u32>(4);
    holder[0] = addressOf(nodes);
    x32::m32(addressOf(e) + 0xC) = addressOf(holder);
    setRef(e->scheduler, fresh<Scheduler>());
    global<u32>(::game::exe::var::physics::engine) = addressOf(e);
    World* w = fresh<World>();
    w->step = 0.05f;
    w->gravity = {0.0f, -10.0f, 0.0f};
    w->pushPart = 0.1f;
    w->keptImpulse = 1.0f;
    w->deepest = 0.5f;
    w->mostSteps = 1;
    w->iterations = 10;
    w->stepsToSleep = 20;
    startPool(w->fixed); startPool(w->movable); startPool(w->motions);
    Motion* still = w->motions.take();
    const Motion empty{.previous = still->previous, .next = still->next};
    *still = empty;
    CollisionSystem* c = fresh<CollisionSystem>();
    setRef(w->collisions, c);
    setRef(c->world, w);
    c->tests[0].address = ::game::exe::var::physics::ballBallTest;
    c->tests[1].address = c->tests[6].address = ::game::exe::var::physics::brickBallTest;
    c->tests[7].address = ::game::exe::var::physics::brickBrickTest;
    BroadPhase* b = fresh<BroadPhase>();
    b->table.address = 0xD7A160;
    for (Pool<Bound>& bounds : b->bounds) startPool(bounds);
    startPool(b->pairs); startPool(b->movable); startPool(b->fixed);
    setRef(c->broadPhase, b);
    ManifoldPool* m = fresh<ManifoldPool>();
    startPool(*m);
    setRef(m->world, w);
    call(global<u32>(0xCE2154), 0, {&m->lock, 10000});
    setRef(c->manifolds, m);
    makeTasks(c->tasks, c->taskList, 0xD7A110, tasks);
    makeTasks(w->tasks, w->taskList, 0xD7A088, tasks);
    for (CollideTask& t : c->tasks) setRef(t.system, c);
    for (SolveTask& t : w->tasks) setRef(t.world, w);
    setRef(w->groups.world, w);
    return w;
}
inline Pose randomPose(Random& r, float reach) {
    const float a = r.number(-3.1f, 3.1f), b = r.number(-1.5f, 1.5f), c = r.number(-3.1f, 3.1f);
    const Turn x{{1, 0, 0}, {0, std::cos(a), std::sin(a)}, {0, -std::sin(a), std::cos(a)}}, y{{std::cos(b), 0, std::sin(b)}, {0, 1, 0}, {-std::sin(b), 0, std::cos(b)}}, z{{std::cos(c), std::sin(c), 0}, {-std::sin(c), std::cos(c), 0}, {0, 0, 1}};
    return {x.then(y).then(z), {r.number(-reach, reach), r.number(-reach, reach), r.number(-reach, reach)}};
}
inline Vec3 randomVector(Random& r, float size) { return {r.number(-size, size), r.number(-size, size), r.number(-size, size)}; }
inline BodyDescription* describeBody(Random& r, float reach, bool isFixed) {
    auto* d = fresh<BodyDescription>();
    d->mass = r.number(0.5f, 20.0f);
    d->inertia = {r.number(0.5f, 9.0f), r.number(0.5f, 9.0f), r.number(0.5f, 9.0f)};
    d->pose = randomPose(r, reach);
    d->speed = randomVector(r, 3.0f);
    d->spin = randomVector(r, 1.0f);
    d->flags = isFixed ? kFixed : 0;
    d->topSpeed = d->topSpin = 100.0f;
    return d;
}
inline void addShape(BodyDescription* d, ShapeDescription* s) {
    Ref<void> reference;
    setRef(reference, static_cast<void*>(s));
    appendPacked(d->shapes, reference);
}
template <class T> T* describeShape(Random& r, ShapeKind kind) {
    T* s = fresh<T>();
    s->kind = kind;
    s->restitution = r.number(0.0f, 0.6f);
    s->friction = r.chance(20) ? -r.number(0.1f, 1.0f) : r.number(0.1f, 1.0f);
    s->group = 1;
    s->mask = r.chance(90) ? 1 : 0;
    return s;
}
inline ShapeDescription* describeBall(Random& r) {
    auto* s = describeShape<BallDescription>(r, ShapeKind::ball);
    s->radius = r.number(0.3f, 1.5f);
    s->middle = randomVector(r, 0.5f);
    return s;
}
inline ShapeDescription* describeBrick(Random& r) {
    auto* s = describeShape<BrickDescription>(r, ShapeKind::box);
    s->half = {r.number(0.3f, 2.0f), r.number(0.3f, 2.0f), r.number(0.3f, 2.0f)};
    s->pose = randomPose(r, 0.5f);
    return s;
}
// a hull around made-up points of a ball, with neighbours: all others, so that the game's climb finds the top
inline ShapeDescription* describeHull(Random& r) {
    auto* s = describeShape<HullDescription>(r, ShapeKind::hull);
    const s32 count = 4 + r.below(9);
    auto* hull = fresh<Hull>(2);                                          // room for the table of starting points behind the box
    auto* points = fresh<HullPoint>(count);
    auto* lists = fresh<u16>(count * count + 2);
    const Vec3 size{r.number(0.5f, 2.0f), r.number(0.5f, 2.0f), r.number(0.5f, 4.0f)};
    hull->box = emptyBox();
    for (s32 i = 0, at = 0; i < count; ++i) {
        const Vec3 p = unit(randomVector(r, 1.0f));
        points[i] = {{p.x * size.x, p.y * size.y, p.z * size.z}, static_cast<u16>(at), 0};
        hull->box.add({points[i].place, points[i].place});
        lists[at++] = static_cast<u16>(count - 1);
        for (s32 k = 0; k < count; ++k) if (k != i) lists[at++] = static_cast<u16>(k);
    }
    setRef(hull->points, points);
    setRef(hull->neighbours, lists);
    hull->count = count;
    auto* place = fresh<Ref<Hull>>();
    setRef(*place, hull);
    setRef(s->hull, place);
    s->pose = randomPose(r, 0.5f);
    return s;
}
inline ShapeDescription* describeCylinder(Random& r) {
    auto* s = describeShape<CylinderDescription>(r, ShapeKind::cylinder);
    s->middle = randomVector(r, 0.5f);
    s->axis = unit(randomVector(r, 1.0f));
    s->halfHeight = r.number(0.3f, 2.0f);
    s->radius = r.number(0.3f, 2.0f);
    return s;
}
inline ShapeDescription* describeTerrain(Random& r) {
    auto* t = describeShape<TerrainDescription>(r, ShapeKind::terrain);
    t->columns = t->rows = 8;
    t->stepX = t->stepZ = r.number(1.0f, 3.0f);
    t->cellKind = Terrain::Cells::number;
    auto* cells = fresh<float>(64);
    for (int i = 0; i < 64; ++i) cells[i] = r.number(0.0f, 1.5f);
    setRef(t->cells, static_cast<void*>(cells));
    t->pose = {{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, {}};
    return t;
}
std::string describe(const World& w, bool isShort = false);
}  // namespace test
