// groups.cpp - bodies that touch each other form a group; a group is solved by one thread, and falls asleep as a whole.
#include "physics.h"
#include "physics_entry.h"
#include <vector>

namespace game::physics {
namespace {
constexpr s16 kUnseen = -1, kSeen = 0;
constexpr u32 kQuiet = kFixed | kResting;

ContactGroup& addGroup(ContactGroups& groups) {
    appendPacked(groups.items, ContactGroup{});
    groups.count = groups.items.count;
    return groups.items[groups.count - 1];
}
void append(ContactGroup& group, Manifold* m) {
    Ref<Manifold> reference;
    setRef(reference, m);
    appendPacked(group, reference);
}
void wake(Manifold& m) {
    for (Body* body : {m.a.get(), m.b.get()}) body->flags &= ~(kAsleep | kResting);
}
// a movable body pulls in all its other contacts; a fixed one holds no group together
void visit(Body* body, std::vector<Manifold*>& open) {
    if (body->is(kFixed) || body->groupMark != kUnseen) return;
    body->groupMark = kSeen;
    for (const Ref<Manifold>& m : body->manifolds) {
        if (!m || m->count == 0 || m->groupMark != kUnseen) continue;
        m->groupMark = kSeen;
        wake(*m.get());
        open.push_back(m.get());
    }
}
}  // namespace

void clearGroups(ContactGroups& groups) {
    for (ContactGroup& group : groups.items) release(group.items.get());
    groups.items.count = 0;
    groups.count = 0;
}

void makeGroups(ContactGroups& groups) {
    World& world = *groups.world.get();
    ManifoldPool& manifolds = *world.collisions->manifolds.get();
    clearGroups(groups);
    for (Body& body : world.movable) body.groupMark = kUnseen;
    for (Manifold& m : manifolds) m.groupMark = kUnseen;
    std::vector<Manifold*> open;
    for (Manifold& m : manifolds) {
        if (m.count == 0 || m.groupMark != kUnseen) continue;
        if ((m.a->flags & kQuiet) && (m.b->flags & kQuiet)) continue;
        ContactGroup& group = addGroup(groups);
        m.groupMark = kSeen;
        open.push_back(&m);
        while (!open.empty()) {
            Manifold* next = open.back();
            open.pop_back();
            append(group, next);
            visit(next->a.get(), open);
            visit(next->b.get(), open);
        }
    }
}

void sleepGroups(ContactGroups& groups) {
    for (ContactGroup& group : groups.items) {
        bool isQuiet = true;
        for (const Ref<Manifold>& m : group) isQuiet = isQuiet && (m->a->flags & kQuiet) && (m->b->flags & kQuiet);
        if (!isQuiet) continue;
        for (const Ref<Manifold>& m : group) {
            m->a->flags |= kAsleep;
            m->b->flags |= kAsleep;
        }
    }
    clearGroups(groups);
}
static void resetMarks(ContactGroups& groups) {
    for (Body& body : groups.world->movable) body.groupMark = kUnseen;
    for (Manifold& m : *groups.world->collisions->manifolds.get()) m.groupMark = kUnseen;
}

static x32::Rep rows[] = {
    {0xC4B610, "physics", "make_groups", PHYSICS_ENTRY(&makeGroups)},
    {0xC4B550, "physics", "sleep_groups", PHYSICS_ENTRY(&sleepGroups)},
    {0xC3F410, "physics", "clear_groups", PHYSICS_ENTRY(&clearGroups, In::esi)},
    {0xC36AC0, "physics", "reset_marks", PHYSICS_ENTRY(&resetMarks, In::ecx)},
    {0xC36B60, "physics", "append_to_group", PHYSICS_ENTRY(&append, In::esi)},
};
static const bool registered = install(rows);
extern "C" int x64_keep_physics_groups() { return registered; }
}  // namespace game::physics
