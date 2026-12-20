// contacts.cpp - manifolds: the points where two bodies touch, kept from step to step.
#include "physics.h"
#include "physics_entry.h"

namespace game::physics {
namespace {
constexpr float kGap = 0.02f;                                             // points further apart than this are dropped
constexpr float kDriftSquared = 0.0025f;                                  // a point that slid 5 cm is another point
constexpr float kNormalError = 0.05f;

float depthOf(const Manifold& m, Vec3 localA, Vec3 localB, Vec3 normal) { return dot(normal, m.a->pose.toWorld(localA) - m.b->pose.toWorld(localB)); }

s32 samePoint(const Manifold& m, const Touch& found) {
    for (s32 i = 0; i < m.count; ++i)
        if (lengthSquared(m.points[i].localA - found.localA) < kDriftSquared || lengthSquared(m.points[i].localB - found.localB) < kDriftSquared) return i;
    return m.count;
}
// Five points, four places: which one may go so that the others still span the largest area?
s32 leastUseful(const Manifold& m, Vec3 added) {
    const Vec3 p0 = m.points[0].localA, p1 = m.points[1].localA, p2 = m.points[2].localA, p3 = m.points[3].localA;
    const float areas[] = {lengthSquared(cross(added - p1, p3 - p2)), lengthSquared(cross(added - p0, p3 - p2)), lengthSquared(cross(added - p0, p3 - p1)), lengthSquared(cross(added - p0, p2 - p1))};
    s32 best = 0;
    for (s32 i = 1; i < 4; ++i) if (areas[i] > areas[best]) best = i;
    return best;
}
bool removeReference(Body* body, Manifold* m) {
    const s32 before = body->manifolds.count;
    replaceWithLast(body->manifolds, m);
    return body->manifolds.count != before;
}
void removeManifold(ManifoldPool& pool, Manifold* m) {
    removeReference(m->a.get(), m);
    removeReference(m->b.get(), m);
    pool.giveBack(m);
}
}  // namespace

Manifold* manifoldOf(ManifoldPool& pool, Body* a, Body* b) {
    for (const Ref<Manifold>& known : a->manifolds) if (known->b.get() == b) return known.get();
    Manifold* m = pool.take();
    m->count = 0;
    setRef(m->a, a);
    setRef(m->b, b);
    Ref<Manifold> reference;
    setRef(reference, m);
    appendPacked(a->manifolds, reference);
    appendPacked(b->manifolds, reference);
    return m;
}

void insertPoint(Manifold& m, const Touch& found) {
    if (!(std::fabs(1.0f - lengthSquared(found.normal)) <= kNormalError)) return;
    s32 place = samePoint(m, found);
    if (place == m.count) {
        if (m.count < Manifold::kMost) {
            ++m.count;
            m.points[place].impulse = m.points[place].pushImpulse = 0.0f;
        } else place = leastUseful(m, found.localA);                      // takes over the impulse of the point that goes
    }
    ContactPoint& p = m.points[place];
    p.normal = found.normal;
    p.localA = found.localA;
    p.localB = found.localB;
    p.depth = depthOf(m, p.localA, p.localB, p.normal);
}

void refresh(Manifold& m) {
    for (s32 i = 0; i < m.count;) {
        ContactPoint& p = m.points[i];
        const Vec3 apart = m.a->pose.toWorld(p.localA) - m.b->pose.toWorld(p.localB);
        p.depth = dot(p.normal, apart);
        const bool isKept = p.depth >= -kGap && lengthSquared(apart - p.normal * p.depth) <= kDriftSquared;
        if (isKept) ++i;
        else p = m.points[--m.count];
    }
}

void refreshAll(ManifoldPool& pool) {
    for (Manifold* m = pool.head.next.get(); m != &pool.tail;) {
        Manifold* next = m->next.get();
        if (!(m->a->flags & m->b->flags & kAsleep)) refresh(*m);          // between two sleepers nothing moved
        if (m->count == 0) removeManifold(pool, m);
        m = next;
    }
}

void dropManifolds(Body* body) {
    while (body->manifolds.count > 0) removeManifold(*body->world->collisions->manifolds.get(), body->manifolds[0].get());
}

static void insertEntry(Manifold& m, const Touch& found) { insertPoint(m, found); }
static Manifold* findEntry(ManifoldPool& pool, Body* a, Body* b) { return manifoldOf(pool, a, b); }
static s32 samePointEntry(const Manifold& m, const Touch& found) { return samePoint(m, found); }
static void appendEntry(Body* body, Manifold* m) {
    Ref<Manifold> reference;
    setRef(reference, m);
    appendPacked(body->manifolds, reference);
}
static void removeEntry(Body* body, Manifold* m) { removeReference(body, m); }

static x32::Rep rows[] = {
    {0xC3F4D0, "physics", "manifold_of", PHYSICS_ENTRY(&findEntry, In::edi)},
    {0xC3F760, "physics", "insert_point", PHYSICS_ENTRY(&insertEntry, In::ecx, In::eax)},
    {0xC3F650, "physics", "same_point", PHYSICS_ENTRY(&samePointEntry, In::eax, In::edi)},
    {0xC4B9B0, "physics", "refresh", PHYSICS_ENTRY(&refresh, In::edx)},
    {0xC549D0, "physics", "refresh_all", PHYSICS_ENTRY(&refreshAll)},
    {0xC43AA0, "physics", "drop_manifolds", PHYSICS_ENTRY(&dropManifolds)},
    {0xC35260, "physics", "append_manifold", PHYSICS_ENTRY(&appendEntry, In::esi)},
    {0xC37D30, "physics", "remove_manifold", PHYSICS_ENTRY(&removeEntry, In::esi, In::edx)},
};
static const bool registered = install(rows);
extern "C" int x64_keep_physics_contacts() { return registered; }
}  // namespace game::physics
