// collide.cpp - one search for contacts: boxes of all bodies, pairs of boxes that overlap, the points where their shapes touch, and who wants to hear of it.
#include "physics.h"
#include "physics_entry.h"
#include "contact_jobs.h"
#include <chrono>

namespace ultra { void Log(const char*, ...); }

namespace game::physics {
namespace {
float frictionBetween(const Shape& a, const Shape& b) {                   // a negative one counts alone
    if (a.friction < 0.0f) return -a.friction;
    if (b.friction < 0.0f) return -b.friction;
    return a.friction * b.friction;
}
bool listens(const Body& body, const Shape& other) { return body.listener && (body.listener->groups & other.group) != 0; }

// the two halves of one shape test: whether they touch and where (reads shapes and poses only: also on the jobs helpers, contact_jobs.h),
// and what is kept of a touch (manifold, points, listeners: the caller's thread, in the order of the pairs)
bool testShapes(const Shape* a, const Shape* b, const Body* bodyA, const Body* bodyB, Touches& touches) {
    return a->mayTouch(*b) && touch({a, &bodyA->pose}, {b, &bodyB->pose}, touches);
}
struct ContactCost {                                                      // [perf] contacts: the cost line (main thread only: collide runs in the fixed step)
    unsigned long long steps = 0, pairs = 0, touching = 0, plainSteps = 0, helperSteps = 0, overflow = 0;
    double plainUs = 0.0, helperUs = 0.0;
};
ContactCost g_cost;
constexpr unsigned long long kStepsPerLine = 1200;                        // fixed steps of 1/20 s: about 3600 pictures at 60 a second
void keepTouches(CollisionSystem& system, Shape* a, Shape* b, Body* bodyA, Body* bodyB, const Touches& touches) {
    ++g_cost.touching;
    Manifold* m = manifoldOf(*system.manifolds.get(), bodyA, bodyB);
    m->friction = frictionBetween(*a, *b);
    m->restitution = (a->restitution + b->restitution) * 0.5f;
    for (s32 i = 0; i < touches.count; ++i) insertPoint(*m, touches.points[i]);
    if (!listens(*bodyA, *b) && !listens(*bodyB, *a)) return;
    Meeting meeting;
    setRef(meeting.manifold, m);
    setRef(meeting.a, a);
    setRef(meeting.b, b);
    appendPacked(system.meetings, meeting);
}
void collideShapes(CollisionSystem& system, Shape* a, Shape* b, Body* bodyA, Body* bodyB) {
    Touches touches;
    if (testShapes(a, b, bodyA, bodyB, touches)) keepTouches(system, a, b, bodyA, bodyB, touches);
}

void listPairs(CollisionSystem& system) {                                 // a pair of sleepers stays as it is
    system.pairs.count = 0;
    for (Pair& pair : system.broadPhase->pairs) {
        if (pair.a->body->flags & pair.b->body->flags & kAsleep) continue;
        Ref<Pair> reference;
        setRef(reference, &pair);
        appendPacked(system.pairs, reference);
    }
}
void tell(const Body* body, Shape* own, Shape* other, ContactEvent& event) {
    setRef(event.own, own);
    setRef(event.other, other);
    callVirtual(body->listener.get(), 0, {&event});
}
void tellListeners(CollisionSystem& system) {
    for (s32 i = 0; i < system.meetings.count; ++i) {                     // a listener may change the world: no reference is kept
        const Manifold& m = *system.meetings[i].manifold.get();
        ContactEvent event{};
        event.count = m.count;
        event.normal = m.points[0].normal;
        for (s32 k = 0; k < event.count; ++k) event.points[k] = m.a->pose.toWorld(m.points[k].localA);
        if (m.a->listener) tell(m.a.get(), system.meetings[i].a.get(), system.meetings[i].b.get(), event);
        if (m.b->listener) tell(m.b.get(), system.meetings[i].b.get(), system.meetings[i].a.get(), event);
    }
}
}  // namespace

void collidePairs(CollisionSystem& system, s32 first, s32 last) {
    for (s32 i = first; i <= last; ++i) {
        const Pair& pair = *system.pairs[i].get();
        Body *a = pair.a->body.get(), *b = pair.b->body.get();
        for (Shape* shapeA = a->firstShape.get(); shapeA; shapeA = shapeA->next.get())
            for (Shape* shapeB = b->firstShape.get(); shapeB; shapeB = shapeB->next.get()) collideShapes(system, shapeA, shapeB, a, b);
    }
}

namespace {
// [perf] contacts=1 and enough pairs: the tests of all pairs on the jobs helpers (contact_jobs.h), then what collidePairs keeps, in its order.
// false = not done (the caller runs collidePairs)
using Found = contact_jobs::Found<Touches>;
bool collideOnHelpers(CollisionSystem& system) {
    const s32 pairs = system.pairs.count;
    const contact_jobs::RunFn run = contact_jobs::runNow(pairs);
    if (!run) return false;
    static std::vector<Found> found;                                      // kept from step to step; one physics step at a time (the fixed step)
    auto walk = [&system](int i, auto&& visit) {                          // the combos of pair i in the order of collidePairs
        // MT_JOB_BEGIN physics_contacts_walk
        const Pair& pair = *system.pairs[i].get();
        Body *a = pair.a->body.get(), *b = pair.b->body.get();
        for (Shape* shapeA = a->firstShape.get(); shapeA; shapeA = shapeA->next.get())
            for (Shape* shapeB = b->firstShape.get(); shapeB; shapeB = shapeB->next.get())
                if (!visit(shapeA, shapeB, a, b)) return;
        // MT_JOB_END physics_contacts_walk
    };
    auto test = [](const Shape* a, const Shape* b, const Body* bodyA, const Body* bodyB, Touches& touches) {
        // MT_JOB_BEGIN physics_contacts_test
        return testShapes(a, b, bodyA, bodyB, touches);
        // MT_JOB_END physics_contacts_test
    };
    if (!contact_jobs::find(found, pairs, walk, test, run)) return false;
    auto keep = [&system](Shape* a, Shape* b, Body* bodyA, Body* bodyB, const Touches& touches) { keepTouches(system, a, b, bodyA, bodyB, touches); };
    auto again = [&system](int i) { collidePairs(system, i, i); };     // more touches than kept: the pair is tested again here
    g_cost.overflow += static_cast<unsigned long long>(contact_jobs::keepAll(found, pairs, walk, keep, again));
    return true;
}
void logCost() {
    ContactCost& c = g_cost;
    if (++c.steps % kStepsPerLine != 0) return;
    const double steps = static_cast<double>(kStepsPerLine);
    ultra::Log("physics contacts: steps %llu pairs/step %.1f touching/step %.1f; plain %.1f us/step (%llu steps) helpers %.1f us/step (%llu steps, overflow %llu)",
               c.steps, c.pairs / steps, c.touching / steps, c.plainSteps ? c.plainUs / c.plainSteps : 0.0, c.plainSteps,
               c.helperSteps ? c.helperUs / c.helperSteps : 0.0, c.helperSteps, c.overflow);
    c = ContactCost{c.steps};
}
}  // namespace

void collide(CollisionSystem& system) {
    for (Body& body : system.world->movable)
        if (body.is(kHasProxy) && !body.is(kAsleep)) body.proxy->box = boxInWorld(body.box, body.pose);
    callVirtual(system.broadPhase.get(), static_cast<int>(ListSlot::sort));
    refreshAll(*system.manifolds.get());
    system.meetings.count = 0;
    listPairs(system);
    const auto from = std::chrono::steady_clock::now();
    const bool onHelpers = collideOnHelpers(system);
    if (!onHelpers) collidePairs(system, 0, system.pairs.count - 1);
    const double us = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count();
    g_cost.pairs += static_cast<unsigned long long>(system.pairs.count);
    if (onHelpers) { g_cost.helperUs += us; ++g_cost.helperSteps; } else { g_cost.plainUs += us; ++g_cost.plainSteps; }
    logCost();
    tellListeners(system);
}

static void pairsEntry(CollisionSystem& system, s32 first, s32 last) { collidePairs(system, first, last); }

static x32::Rep rows[] = {
    {0xC57070, "physics", "collide", PHYSICS_ENTRY(&collide)},
    {0xC44090, "physics", "collide_pairs", PHYSICS_ENTRY(&pairsEntry, In::esi, In::eax)},
    {0xC35480, "physics", "tell_listeners", PHYSICS_ENTRY(&tellListeners)},
};
static const bool registered = install(rows);
extern "C" int x64_keep_physics_collide() { return registered; }
}  // namespace game::physics
