// observers.cpp - who wants to hear of whom. A link joins a watched object and a watcher; both keep a list of their links, and either may go first.
#include "../shared/owners.h"
#include "containers.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "memory.h"
#include "../exe/addresses.h"

namespace game {
namespace {

struct Endpoint;
struct Link { Ref<u32> table; Ref<Endpoint> watched, watcher; };          // slot 0: delete
struct Endpoint { Ref<u32> table; Array<Ref<Link>> links; };
struct LockOwner { Ref<u32> table; Ref<Lock> lock; };
using End = Ref<Endpoint> Link::*;

Lock* lockOfLinks() { return call<LockOwner*>(::game::exe::fn::shared::lockOfLinks, 0)->lock.get(); }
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
    if (auto* telling = owners::notifying<Ref<Vector<Ref<Link>>>>().get())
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
// as the exe (696120): the links of self go on the end of the shared telling list, each watcher on it hears (slot 3) in turn, and the
// list is cut back. A watcher that goes away meanwhile is cleared from the list (detach), so it is skipped
void tellAll(Endpoint* self, u32 what, u32 detail) {
    using Telling = Vector<Ref<Link>>;

    const auto complain = [] { call(::game::exe::fn::crt::invalidParameter, 0); };
    const Guard guard(lockOfLinks());
    const s32 start = owners::notifying<Ref<Telling>>().get()->size();
    Ref<Ref<Link>> at = self->links.items;                                    // the exe walks the addresses: the end is worked out again after every step, the places are not looked up again
    for (;; at.address += 4) {
        if (at.address == self->links.items.address + static_cast<u32>(self->links.count) * 4) break;
        Telling* list = owners::notifying<Ref<Telling>>().get();
        Ref<Link> link = *at.get();
        if (list->first && static_cast<u32>(list->size()) < static_cast<u32>(list->capacity())) {
            *list->last.get() = link;
            list->last.address += 4;
        } else {
            if (list->first.address > list->last.address) complain();
            u32 spot[2];
            call(::game::exe::fn::other::STL_inst_00695bc0, list, {spot, list, list->last, &link});
        }
    }
    const s32 end = owners::notifying<Ref<Telling>>().get()->size();
    for (s32 i = start; i != end; ++i) {
        if (!owners::notifying<Ref<Telling>>().get()->first || static_cast<u32>(i) >= static_cast<u32>(owners::notifying<Ref<Telling>>().get()->size())) complain();
        if (Link* link = (*owners::notifying<Ref<Telling>>().get())[i].get()) callVirtual(link->watcher.get(), 3, {self, what, detail});
    }
    call(::game::exe::fn::other::fn_695D00, owners::notifying<Ref<Telling>>().get(), {start, 0});
}
}  // namespace

static x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_ObserverDispatch_Slot0C), "shared_observers", "tell_all", GAME_MEMBER(tellAll)},
    {EXE_ROW(fn::entity::runsOut), "shared_observers", "tell_all_2", GAME_REGISTERS(tellAll)},           // 696350: the same, what in edx
    {EXE_ROW(fn::entity::isWatching), "shared_observers", "is_watched_by", GAME_REGISTERS(isWatchedBy)},
    {EXE_ROW(fn::other::BSP_Observer_FindPair), "shared_observers", "find", GAME_REGISTERS(findEntry)},
    {EXE_ROW(fn::other::BSP_ObservedEndpoint_DetachAll), "shared_observers", "detach_watched", GAME_MEMBER(detach<&Link::watched>)},
    {EXE_ROW(fn::other::BSP_CallbackOwner_DetachAll), "shared_observers", "detach_watcher", GAME_MEMBER(detach<&Link::watcher>)},
    {EXE_ROW(fn::observerEndpoint::destruct), "shared_observers", "end_watched", GAME_MEMBER((end<&Link::watched, ::game::exe::vtable::ObserversWatched>))},
    {EXE_ROW(fn::observer::end), "shared_observers", "end_watcher", GAME_MEMBER((end<&Link::watcher, ::game::exe::vtable::Observer>))},
};
static const bool registered = install(rows);
extern "C" int x64_keep_shared_observers() { return registered; }
}  // namespace game
extern "C" const x32::Fn k3a_00696120 = GAME_MEMBER((::game::tellAll)); extern "C" void k3_00696120(x32::Cpu& c) { k3a_00696120(c); }   // K3 direct target (17/12 lane B: rebound from generated_scene/xscene66cf20e_01.cpp)
extern "C" const x32::Fn k3a_00696350 = GAME_REGISTERS((::game::tellAll)); extern "C" void k3_00696350(x32::Cpu& c) { k3a_00696350(c); }   // K3 direct target (17/12 lane B: rebound from generated_mixed/xshared685300e_01.cpp)
