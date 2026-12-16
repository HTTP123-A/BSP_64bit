// observers.cpp - who wants to hear of whom. A link joins a watched object and a watcher; both keep a list of their links, and either may go first.
#include "containers.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "memory.h"

namespace game {
namespace {
constexpr u32 kLockOfLinks = 0x694280;                                    // LockOwner* ()
constexpr u32 kWatchedTable = 0xCECCC8, kWatcherTable = 0xCE3CD4;
constexpr u32 kTelling = 0xE198E4;                                        // pointer to the links that a message is on its way to just now

struct Endpoint;
struct Link { Ref<u32> table; Ref<Endpoint> watched, watcher; };          // slot 0: delete
struct Endpoint { Ref<u32> table; Array<Ref<Link>> links; };
struct LockOwner { Ref<u32> table; Ref<Lock> lock; };
using End = Ref<Endpoint> Link::*;

Lock* lockOfLinks() { return call<LockOwner*>(kLockOfLinks, 0)->lock.get(); }
void remove(Array<Ref<Link>>& links, const Link* link) {                  // the last one takes its place
    for (s32 i = 0; i < links.count; ++i)
        if (links[i].get() == link) {
            links[i] = links[links.count - 1];
            --links.count;
            return;
        }
}
Link* find(const Endpoint& watched, const Endpoint& watcher) {
    const bool isWatchedShorter = watched.links.count < watcher.links.count;
    for (const Ref<Link>& link : isWatchedShorter ? watched.links : watcher.links)
        if (link->watched.get() == &watched && link->watcher.get() == &watcher) return link.get();
    return nullptr;
}
template <End OWN> void detach(Endpoint* self) {
    const Guard guard(lockOfLinks());
    if (auto* telling = global<Ref<Vector<Ref<Link>>>>(kTelling).get())
        for (Ref<Link>& link : *telling)
            if (link && (link.get()->*OWN).get() == self) link.address = 0;                                                                                     // the message does not reach it any more
    while (self->links.count > 0) {
        Link* link = self->links[self->links.count - 1].get();
        remove(link->watched->links, link);
        remove(link->watcher->links, link);
        callVirtual(link, 0, {1});
    }
}
template <End OWN, u32 TABLE> void end(Endpoint* self) {
    self->table.address = TABLE;
    if (self->links.count > 0) detach<OWN>(self);
    release(self->links.items.get());
}
Link* findEntry(const Endpoint* watched, const Endpoint* watcher) {
    const Guard guard(lockOfLinks());
    return find(*watched, *watcher);
}
bool isWatchedBy(const Endpoint* watched, const Endpoint* watcher) { return findEntry(watched, watcher) != nullptr; }
}  // namespace

static x32::Rep rows[] = {
    {0x694AF0, "shared_observers", "is_watched_by", GAME_REGISTERS(isWatchedBy)},
    {0x6949D0, "shared_observers", "find", GAME_REGISTERS(findEntry)},
    {0x6953C0, "shared_observers", "detach_watched", GAME_MEMBER(detach<&Link::watched>)},
    {0x695530, "shared_observers", "detach_watcher", GAME_MEMBER(detach<&Link::watcher>)},
    {0x695760, "shared_observers", "end_watched", GAME_MEMBER((end<&Link::watched, kWatchedTable>))},
    {0x695870, "shared_observers", "end_watcher", GAME_MEMBER((end<&Link::watcher, kWatcherTable>))},
};
static const bool registered = install(rows);
extern "C" int x64_keep_shared_observers() { return registered; }
}  // namespace game
