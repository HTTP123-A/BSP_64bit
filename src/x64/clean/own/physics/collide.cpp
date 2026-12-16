// collide.cpp - one search for contacts: boxes of all bodies, pairs of boxes that overlap, the points where their shapes touch, and who wants to hear of it.
#include "physics.h"
#include "physics_entry.h"

namespace game::physics {
namespace {
float frictionBetween(const Shape& a, const Shape& b) {                   // a negative one counts alone
    if (a.friction < 0.0f) return -a.friction;
    if (b.friction < 0.0f) return -b.friction;
    return a.friction * b.friction;
}
bool listens(const Body& body, const Shape& other) { return body.listener && (body.listener->groups & other.group) != 0; }

void collideShapes(CollisionSystem& system, Shape* a, Shape* b, Body* bodyA, Body* bodyB) {
    if (!a->mayTouch(*b)) return;
    Touches touches;
    if (!touch({a, &bodyA->pose}, {b, &bodyB->pose}, touches)) return;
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
    if (!body->listener) return;
    setRef(event.own, own);
    setRef(event.other, other);
    callVirtual(body->listener.get(), 0, {&event});
}
void tellListeners(CollisionSystem& system) {
    for (s32 i = 0; i < system.meetings.count; ++i) {                     // a listener may change the world: no reference is kept
        const Meeting meeting = system.meetings[i];
        const Manifold& m = *meeting.manifold.get();
        ContactEvent event{};
        event.count = m.count;
        event.normal = m.points[0].normal;
        for (s32 k = 0; k < m.count; ++k) event.points[k] = m.a->pose.toWorld(m.points[k].localA);
        const Body *a = m.a.get(), *b = m.b.get();
        tell(a, meeting.a.get(), meeting.b.get(), event);
        tell(b, meeting.b.get(), meeting.a.get(), event);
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

void collide(CollisionSystem& system) {
    for (Body& body : system.world->movable)
        if (body.is(kHasProxy) && !body.is(kAsleep)) body.proxy->box = boxInWorld(body.box, body.pose);
    callVirtual(system.broadPhase.get(), static_cast<int>(ListSlot::sort));
    refreshAll(*system.manifolds.get());
    system.meetings.count = 0;
    listPairs(system);
    collidePairs(system, 0, system.pairs.count - 1);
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
