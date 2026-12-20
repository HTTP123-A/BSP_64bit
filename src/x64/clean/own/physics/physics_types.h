// physics_types.h - the objects of the physics engine as they lie in the game's memory.
//
//   World       all bodies, the step of the simulation, the pairs that may touch
//   Body        place and box of a thing; Motion = what only a movable body has (speeds, forces, mass)
//   Shape       one solid of a body: ball, box, cylinder, hull of points, height field
//   Manifold    up to four points where two bodies touch, kept from step to step so that the solver can start from its last answer
//   Proxy       the upright box of a body in the list of boxes sorted along each axis (BroadPhase)
#pragma once
#include "../shared/vectors.h"
#include "../shared/containers.h"

namespace game::physics {
struct World; struct Body; struct Shape; struct Manifold; struct Proxy; struct CollisionSystem;

// ---- lists of the engine
template <class T> void appendPacked(Array<T>& list, const T& item) {     // grows to 2 n + 2, as everywhere in this engine
    if (list.count == list.capacity) list.reserve(2 * list.capacity + 2);
    Ref<T> slot;
    slot.address = list.items.address + static_cast<u32>(list.count) * sizeof(T);
    if (slot) *slot.get() = item;                                         // as the engine's placement new (C34F70): no place, no copy; the count grows all the same
    ++list.count;
}
template <class T> s32 indexOf(const Array<Ref<T>>& list, const T* item) {
    for (s32 i = 0; i < list.count; ++i) if (list[i].get() == item) return i;
    return -1;
}
template <class T> void removeItem(Array<Ref<T>>& list, const T* item) {  // the last one takes its place
    const s32 i = indexOf(list, item);
    if (i >= 0) list[i] = list[--list.count];
}

// C37D30 and C55DF0 replace even the end slot when the search misses.
template <class T> Ref<T> replaceWithLast(Array<Ref<T>>& list, const T* item) {
    Ref<Ref<T>> at = list.items;
    const u32 end = at.address + static_cast<u32>(list.count) * 4u;
    while (at.address != end && at.get()->get() != item) at.address += 4;
    const Ref<T> last = *Ref<Ref<T>>{end - 4}.get();
    const Ref<T> removed = *at.get();
    *at.get() = last;
    --list.count;
    return removed;
}

// ---- storage of equal objects: taken in pages of 1000, those in use form a list. T ends with previous and next
template <class T> struct Pool {
    static constexpr s32 kPage = 1000;
    Array<Ref<T>> pages;
    Ref<T> firstFree;
    T head, tail;                                                         // not elements: in front of the first and behind the last one
    s32 count;

    struct Iterator {
        T* at;
        T& operator*() const { return *at; }
        Iterator& operator++() { at = at->next.get(); return *this; }
        bool operator!=(const Iterator& other) const { return at != other.at; }
    };
    Iterator begin() const { return {head.next.get()}; }
    Iterator end() const { return {const_cast<T*>(&tail)}; }

    T* take() {                                                           // the new one stands at the end of the list; its contents are old
        if (!firstFree) addPage();
        T* item = firstFree.get();
        firstFree = item->next;
        setRef(item->next, &tail);
        item->previous = tail.previous;
        setRef(item->previous->next, item);
        setRef(tail.previous, item);
        ++count;
        return item;
    }
    void giveBack(T* item) {
        item->next->previous = item->previous;
        item->previous->next = item->next;
        item->next = firstFree;
        setRef(firstFree, item);
        --count;
    }
    void addPage() {
        T* page = allocateArray<T>(kPage);
        for (s32 i = 0; i < kPage; ++i) setRef(page[i].next, i + 1 < kPage ? page + i + 1 : nullptr);
        setRef(firstFree, page);
        Ref<T> first;
        setRef(first, page);
        appendPacked(pages, first);
    }
};
// ---- bodies
enum BodyFlag : u32 { kFixed = 1, kResting = 2, kHasProxy = 8, kAsleep = 0x10 };   // resting: slow for long enough, sleeps when all that it touches rests
struct Motion {
    Vec3 speed, spin;
    float topSpeed, topSpin;
    Vec3 push, pushSpin;                                                  // extra speed of one step that only takes overlapping bodies apart
    Vec3 force, torque;
    float inverseMass;
    Vec3 inverseInertia;                                                  // about the body's own axes
    Turn inverseInertiaWorld;
    Pose before;                                                          // pose at the start of the step, for a smooth picture
    u8 hasNoSpin, unused[3];
    float speedDamping, spinDamping;
    Ref<Motion> previous, next;
};
static_assert(sizeof(Motion) == 0xC8 && offsetof(Motion, inverseMass) == 0x50 && offsetof(Motion, before) == 0x84);

struct ContactEvent {                                                     // told to the listener of a body after the search for contacts
    Ref<Shape> own, other;
    Vec3 points[4];
    Vec3 normal;
    s32 count;
};
struct ContactListener { Ref<u32> table; u32 groups; };                   // function 0 of its table: void touched(ContactEvent*)

struct Body {
    Ref<World> world;
    Ref<Motion> motion;                                                   // fixed bodies share the one of the world
    Pose pose;
    Box box;                                                              // around all shapes, in the body's own axes
    u32 flags;
    s32 stepsToSleep;
    s32 solverStep, solverIndex;                                          // number of the body among those solved together, good for that step
    Ref<Proxy> proxy;
    s16 groupMark, unused;
    Ref<ContactListener> listener;
    Ref<void> owner;
    Ref<Shape> firstShape;
    Array<Ref<Manifold>> manifolds;
    Ref<Body> previous, next;
    bool is(BodyFlag flag) const { return (flags & flag) != 0; }
};
static_assert(sizeof(Body) == 0x88 && offsetof(Body, proxy) == 0x60 && offsetof(Body, manifolds) == 0x74);

struct BodyDescription {
    u8 hasNoSpin, unused[3];
    float mass;
    Vec3 inertia;
    Pose pose;
    Vec3 speed, spin;
    u32 flags;
    float speedDamping, spinDamping, topSpeed, topSpin;
    Ref<ContactListener> listener;
    Ref<void> owner;
    Array<Ref<void>> shapes;                                              // descriptions of the shapes
};
static_assert(offsetof(BodyDescription, flags) == 0x5C && offsetof(BodyDescription, shapes) == 0x78);

// ---- shapes
enum class ShapeKind : s32 { ball, box, cylinder, triangle, hull, terrain };
struct Shape {
    Ref<u32> table;                                                       // slot 1: delete
    Ref<Body> body;
    ShapeKind kind;
    Box box;                                                              // in the body's axes
    float restitution, friction;                                          // friction below 0: this much, whatever the other shape is
    u32 group, mask;                                                      // two shapes may touch when one's mask holds the other's group
    Pose local;                                                           // in the body
    u8 unused[0x204 - 0x64];
    u32 unknown204;
    Ref<Shape> next, previous;
    bool mayTouch(const Shape& other) const { return ((other.mask & group) | (mask & other.group)) != 0; }
};
static_assert(offsetof(Shape, next) == 0x208 && sizeof(Shape) == 0x210);
struct Ball : Shape { float radius; };                                    // around the place of its local pose
struct Brick : Shape { Vec3 half; };
struct Cylinder : Shape { float halfHeight, radius; };                    // its axis is the up of its local pose
struct HullPoint { Vec3 place; u16 neighbours, unused; };                 // neighbours = where its list starts in Hull::neighbours: a number, then points
struct Hull {
    Ref<HullPoint> points;
    s32 count;
    u32 unused;
    Ref<u16> neighbours;
    u8 unused2[0x18 - 0x10];
    Box box;
};
static_assert(offsetof(Hull, box) == 0x18 && sizeof(HullPoint) == 0x10);
struct HullShape : Shape { Ref<Hull> hull; };
struct Terrain : Shape {
    enum class Cells : s32 { number, packed };                            // float, or u16 * scale + lowest
    static constexpr u16 kHole = 0xFFFF;
    static constexpr float kHoleHeight = -1000.0f;
    Ref<void> cells;
    s32 columns, rows;
    float stepX, stepZ, scale, lowest;
    Cells kind_;
    float height(s32 i) const { return height(i, kind_); }
    float height(s32 i, Cells kind) const {
        if (kind == Cells::number) return static_cast<const float*>(cells.get())[i];
        if (kind != Cells::packed) return 0.0f;
        const u16 cell = static_cast<const u16*>(cells.get())[i];
        return cell == kHole ? kHoleHeight : static_cast<float>(cell) * scale + lowest;
    }
    float height(s32 column, s32 row) const { return height(row * columns + column); }
};
static_assert(sizeof(Terrain) == 0x230 && sizeof(Brick) == 0x21C && sizeof(Cylinder) == 0x218);

struct ShapeDescription {
    float restitution, friction;
    u32 group, mask;
    ShapeKind kind;
};
struct BallDescription : ShapeDescription { float radius; Vec3 middle; };
struct BrickDescription : ShapeDescription { Pose pose; Vec3 half; };
struct CylinderDescription : ShapeDescription { Vec3 middle, axis; float halfHeight, radius; };
struct HullDescription : ShapeDescription { Ref<Ref<Hull>> hull; Pose pose; };
struct TerrainDescription : ShapeDescription { Pose pose; s32 columns, rows; float stepX, stepZ, lowest, parts; Ref<void> cells; Terrain::Cells cellKind; };
static_assert(sizeof(TerrainDescription) == 0x64);

// ---- contacts
struct ContactPoint {
    Vec3 normal;                                                          // from A to B
    Vec3 localA, localB;
    float impulse, pushImpulse;                                           // the solver's last answer
    float depth;                                                          // below 0: a gap
};
struct Manifold {
    static constexpr s32 kMost = 4;
    float friction, restitution;
    ContactPoint points[kMost];
    s32 count;
    Ref<Body> a, b;
    s16 groupMark, unused;
    Ref<Manifold> previous, next;
};
static_assert(sizeof(Manifold) == 0xE0 && offsetof(Manifold, count) == 0xC8);

struct Touch { Vec3 localA, localB, normal; };                            // one point found by a test of two shapes
struct Touches { s32 count; Touch points[8]; };

struct ManifoldPool : Pool<Manifold> {
    Ref<World> world;
    Lock lock;
};
static_assert(offsetof(ManifoldPool, lock) == 0x1D8);

// ---- the boxes of all bodies, sorted along the three axes
struct Bound {                                                            // one end of a box along one axis
    static constexpr u32 kLow = 1;
    float value;
    u32 owner;                                                            // the proxy; bit 0 = lower end
    Ref<Bound> previous, next;
    bool isLow() const { return (owner & kLow) != 0; }
    Proxy* proxy() const { return reinterpret_cast<Proxy*>(static_cast<uintptr_t>(owner & ~kLow)); }
};
struct Pair {                                                             // two boxes that overlap
    Ref<Proxy> a, b;
    Ref<Pair> previous, next;
};
struct Proxy {
    Ref<Body> body;
    Box box;
    u8 isFixed, unused[3];
    Ref<Bound> low[3], high[3];
    u8 isSorted, unused2[3];                                              // 0: still in the list of new ones
    Array<Ref<Pair>> pairs;
    Ref<Proxy> previous, next;
};
static_assert(sizeof(Proxy) == 0x50);
struct BroadPhase {
    Ref<u32> table;
    Pool<Bound> bounds[3];
    Pool<Pair> pairs;
    Pool<Proxy> movable, fixed;
    Array<Ref<Proxy>> added;
};
static_assert(sizeof(BroadPhase) == 0x248);

// ---- work that the threads of the engine share
struct CollideTask { Ref<u32> table; s32 slot; Ref<CollisionSystem> system; s32 first, last; };
struct SolveTask { Ref<u32> table; s32 slot; Ref<World> world; s32 first, last; float step; };

struct Meeting { Ref<Manifold> manifold; Ref<Shape> a, b; };              // a listener wants to hear of it
struct CollisionSystem {
    static constexpr int kKinds = 6;
    Ref<void> tests[kKinds * kKinds];                                     // the engine's tests for two shapes of these kinds: [kind a * kKinds + kind b], 0 = they never touch
    Ref<void> rays[kKinds];                                               // its searches along a line
    Ref<World> world;
    Ref<BroadPhase> broadPhase;
    Ref<ManifoldPool> manifolds;
    Array<Ref<Pair>> pairs;                                               // this step's, without those where both sleep
    Array<CollideTask> tasks;
    Array<Ref<CollideTask>> taskList;
    Array<Meeting> meetings;
    s32 meetingsLock;
};
static_assert(sizeof(CollisionSystem) == 0xE8 && offsetof(CollisionSystem, pairs) == 0xB4);

// ---- bodies that touch each other, directly or through others: solved together
using ContactGroup = Array<Ref<Manifold>>;
struct ContactGroups {
    Ref<World> world;
    Array<ContactGroup> items;
    s32 count;
};

struct World {
    float step;                                                           // seconds of one step
    Vec3 gravity;
    s32 solver;                                                           // always 0: the second solver of the engine is never chosen
    float unused14;
    float pushPart;                                                       // part of an overlap that one step removes
    float unused1C;
    float keptImpulse;                                                    // part of the last step's impulse the solver starts with
    Ref<void> contactSolver;                                              // a solver of the user's own, or null
    float deepest;                                                        // an overlap counts at most this much
    s32 stepNumber;
    u32 unused30;
    s32 mostSteps, iterations;
    float sleepSpeed, sleepSpin;
    s32 stepsToSleep;
    float timeLeft;
    Pool<Body> fixed, movable;
    Pool<Motion> motions;
    Array<Ref<Body>> leaving;                                             // deleted at the start of the next step
    Ref<CollisionSystem> collisions;
    ContactGroups groups;
    Array<SolveTask> tasks;
    Array<Ref<SolveTask>> taskList;
    u8 secondSolver[0x18];
};
static_assert(sizeof(World) == 0x48C && offsetof(World, fixed) == 0x4C && offsetof(World, leaving) == 0x438 && offsetof(World, tasks) == 0x45C);

struct Scheduler { u32 unused; s32 threads; };
struct Engine { Array<Ref<World>> worlds; Ref<void> watch; Ref<Scheduler> scheduler; };
static_assert(sizeof(Engine) == 0x14);
}  // namespace game::physics
