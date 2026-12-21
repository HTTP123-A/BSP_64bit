// observers.cpp - who wants to hear of whom. A link joins a watched object and a watcher, and either may go first. DESIGN H1 section 12 B2 (22.12): the
// links are host objects. The registry keeps, per endpoint (its guest address), a host list of its links in the exe's order; the links array of the shell
// (+4..+C of every endpoint) stays as its constructor made it, empty, and nobody reads it (owned_fields endpoint_check lists every function that could).
// The order is the exe's: a new link goes on the end of both lists, a link leaves its lists keeping the order of the rest (std::remove, 694D30), the
// telling list takes the links of the telling object on its end and is cut back afterwards.
#include "../shared/owners.h"
#include "containers.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "memory.h"
#include "observers.h"
#include "../exe/addresses.h"
#include <algorithm>
#include <unordered_map>
#include <vector>

namespace game {
namespace observers {
struct Link { u32 watched, watcher; s32 registrations; };                 // the exe's link record (CF7E64, 0x10) without its class table
namespace {
using Links = std::vector<Link*>;
std::unordered_map<u32, Links>& all() { static std::unordered_map<u32, Links> links; return links; }
std::vector<Link*>& telling() { static std::vector<Link*> links; return links; }   // the links a message is on its way to just now (the exe's E198E4)
std::unordered_map<u32, Hear>& hosts() { static std::unordered_map<u32, Hear> hear; return hear; }   // watchers without a guest object (B3): key -> what they do

struct Endpoint { u32 table; };                                          // +4..+C: the shell's links array, dead
struct LockOwner { Ref<u32> table; Ref<Lock> lock; };
Lock* lockOfLinks() { return call<LockOwner*>(::game::exe::fn::shared::lockOfLinks, 0)->lock.get(); }
u32 keyOf(const void* endpoint) { return addressOf(endpoint); }
Links* linksOf(u32 key) { const auto at = all().find(key); return at == all().end() ? nullptr : &at->second; }
size_t countOf(u32 key) { const Links* links = linksOf(key); return links ? links->size() : 0; }
void* guest(u32 address) { Ref<Endpoint> at; at.address = address; return at.get(); }
void leave(u32 key, const Link* link) {                                   // 694F60: the rest keep their order
    Links* links = linksOf(key);
    if (!links) return;
    links->erase(std::remove(links->begin(), links->end(), link), links->end());
    if (links->empty()) all().erase(key);
}
Link* find(u32 watched, u32 watcher) {                                    // 6949D0: the shorter list is searched
    const Links* a = linksOf(watched); const Links* b = linksOf(watcher);
    if (!a || !b) return nullptr;                                         // an endpoint without links has no link with anyone (B20.3 crash: *a of null)
    if (a->size() < b->size()) {
        for (Link* link : *a) if (link->watcher == watcher) return link;
    } else {
        for (Link* link : *b) if (link->watched == watched) return link;
    }
    return nullptr;
}
void unwatchLocked(u32 watched, u32 watcher) {
    Link* link = find(watched, watcher);
    if (!link) return;
    for (Link*& on : telling()) if (on == link) on = nullptr;               // the message does not reach it any more
    if (--link->registrations != 0) return;
    leave(link->watched, link);
    leave(link->watcher, link);
    delete link;
}
template <u32 Link::*OWN> void detachLocked(u32 self) {                   // 6953C0 / 695530: the links are taken out first, then each leaves the other end
    for (Link*& on : telling()) if (on && on->*OWN == self) on = nullptr;
    Links* mine = linksOf(self);
    if (!mine) return;
    const Links taken = std::move(*mine);
    all().erase(self);
    for (Link*& on : telling())                                           // an endpoint on both ends of links: the exe left those on the list (freed); here they go
        if (on && std::find(taken.begin(), taken.end(), on) != taken.end()) on = nullptr;
    for (Link* link : taken) {
        leave(link->watched, link);
        leave(link->watcher, link);
        delete link;
    }
}
template <class F> void tellLocked(u32 self, F hear) {                    // 696120 / 695F90: on the end of the telling list, each watcher in turn, cut back
    const size_t start = telling().size();
    if (const Links* mine = linksOf(self)) telling().insert(telling().end(), mine->begin(), mine->end());
    const size_t end = telling().size();
    for (size_t i = start; i != end; ++i)
        if (Link* link = telling()[i]) hear(link->watcher);
    telling().resize(start);
}
}  // namespace

void watchKeys(u32 a, u32 b) {                                            // 694A60: a second registration of a pair counts up
    const Guard guard(lockOfLinks());
    if (Link* link = find(a, b)) { ++link->registrations; return; }
    Link* link = new Link{a, b, 1};
    all()[a].push_back(link);
    all()[b].push_back(link);
}
void watch(const void* watched, const void* watcher) { watchKeys(keyOf(watched), keyOf(watcher)); }
void unwatchKeys(u32 watched, u32 watcher) { const Guard guard(lockOfLinks()); unwatchLocked(watched, watcher); }   // 6952A0
void unwatch(const void* watched, const void* watcher) { unwatchKeys(keyOf(watched), keyOf(watcher)); }
void hostWatcher(u32 key, Hear hear) { const Guard guard(lockOfLinks()); hosts()[key] = hear; }
void endHostWatcher(u32 key) {                                            // as the end of a watcher endpoint (695870): every link of the key goes
    const Guard guard(lockOfLinks());
    hosts().erase(key);
    detachLocked<&Link::watcher>(key);
}
bool isWatching(const void* watched, const void* watcher) { const Guard guard(lockOfLinks()); return find(keyOf(watched), keyOf(watcher)) != nullptr; }   // 694AF0
s32 count(const void* endpoint) { const Guard guard(lockOfLinks()); return s32(countOf(keyOf(endpoint))); }   // the exe reads the count of the shell's array
void tellEach(const void* self, int slot) {                               // 696330 / 696340 (695F90 with 693550 / 693560): slot 1 or 2 of each watcher, with self
    const Guard guard(lockOfLinks());
    tellLocked(keyOf(self), [&](u32 watcher) {
        if (const auto host = hosts().find(watcher); host != hosts().end()) host->second(watcher, keyOf(self), slot);
        else callVirtual<s32>(guest(watcher), slot, {self});
    });
}

namespace {
void unwatchIfWatching(const void* watched, const void* watcher) {       // 6956A0
    const Guard guard(lockOfLinks());
    if (find(keyOf(watched), keyOf(watcher))) unwatchLocked(keyOf(watched), keyOf(watcher));
}
void detachWatched(Endpoint* self) { const Guard guard(lockOfLinks()); detachLocked<&Link::watched>(keyOf(self)); }
void detachWatcher(Endpoint* self) { const Guard guard(lockOfLinks()); detachLocked<&Link::watcher>(keyOf(self)); }
template <u32 Link::*OWN> void detachIfAny(Endpoint* self) {             // 695830 (and the middle of the two ends)
    size_t n;
    { const Guard guard(lockOfLinks()); n = countOf(keyOf(self)); }
    if (n) { const Guard guard(lockOfLinks()); detachLocked<OWN>(keyOf(self)); }
}
template <u32 Link::*OWN, u32 TABLE> void end(Endpoint* self) {          // 695760 / 695870: the class table of the base, every link gone
    self->table = TABLE;
    const Guard guard(lockOfLinks());
    detachIfAny<OWN>(self);
}
void tellAll(Endpoint* self, u32 what, u32 detail) {                      // 696120 / 696350 (what in edx): slot 3 of each watcher
    const Guard guard(lockOfLinks());
    tellLocked(keyOf(self), [&](u32 watcher) {
        if (const auto host = hosts().find(watcher); host != hosts().end()) host->second(watcher, keyOf(self), 3);
        else callVirtual(guest(watcher), 3, {self, what, detail});
    });
}
void tellSlot04(Endpoint* self) { tellEach(self, 1); }
void tellSlot08(Endpoint* self) { tellEach(self, 2); }
void tellSlot08IfAny(Endpoint* self) { if (count(self) != 0) tellEach(self, 2); }   // 925C90
void tellSlot04IfAny(Endpoint* self) { if (count(self) != 0) tellEach(self, 1); }   // 925C40 (the exe read the count of the shell's array: dead since B2b, B20.31)
bool hasWatchers(Endpoint* self) { return count(self) != 0; }                       // 9255F0 (the same read; never called)
void reserve(Endpoint*) { const Guard guard(lockOfLinks()); telling().reserve(256); }   // 695E40, once at the start
}  // namespace
}  // namespace observers

namespace {
using namespace observers;
x32::Rep rows[] = {
    {0x694A60, "shared_observers", "watch", GAME_REGISTERS(watch)},
    {0x6952A0, "shared_observers", "unwatch", GAME_REGISTERS(unwatch)},
    {0x6956A0, "shared_observers", "unwatch_if_watching", GAME_REGISTERS(unwatchIfWatching)},
    {0x694AF0, "shared_observers", "is_watched_by", GAME_REGISTERS(isWatching)},
    {0x6953C0, "shared_observers", "detach_watched", GAME_MEMBER(detachWatched)},
    {0x695530, "shared_observers", "detach_watcher", GAME_MEMBER(detachWatcher)},
    {0x695830, "shared_observers", "detach_watcher_if_any", GAME_MEMBER(detachIfAny<&Link::watcher>)},
    {0x695760, "shared_observers", "end_watched", GAME_MEMBER((end<&Link::watched, ::game::exe::vtable::ObserversWatched>))},
    {0x695870, "shared_observers", "end_watcher", GAME_MEMBER((end<&Link::watcher, ::game::exe::vtable::Observer>))},
    {0x696120, "shared_observers", "tell_all", GAME_MEMBER(tellAll)},
    {0x696350, "shared_observers", "tell_all_2", GAME_REGISTERS(tellAll)},
    {0x696330, "shared_observers", "tell_slot04", GAME_MEMBER(tellSlot04)},
    {0x696340, "shared_observers", "tell_slot08", GAME_MEMBER(tellSlot08)},
    {0x925C90, "shared_observers", "tell_slot08_if_any", GAME_MEMBER(tellSlot08IfAny)},
    {EXE_ROW(fn::other::BSP_ObserverEndpoint_NotifySlot04IfAny), "shared_observers", "tell_slot04_if_any", GAME_MEMBER(tellSlot04IfAny)},
    {EXE_ROW(fn::other::BSP_ObserverEndpoint_HasWatchers), "shared_observers", "has_watchers", GAME_MEMBER(hasWatchers)},
    {0x695E40, "shared_observers", "reserve", GAME_MEMBER(reserve)},
};
const bool registered = install(rows);
}  // namespace
extern "C" int x64_keep_shared_observers() { return registered; }
}  // namespace game
extern "C" const x32::Fn k3a_00694A60 = GAME_REGISTERS(::game::observers::watch); extern "C" void k3_00694A60(x32::Cpu& c) { k3a_00694A60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006952A0 = GAME_REGISTERS(::game::observers::unwatch); extern "C" void k3_006952A0(x32::Cpu& c) { k3a_006952A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006956A0 = GAME_REGISTERS(::game::observers::unwatchIfWatching); extern "C" void k3_006956A0(x32::Cpu& c) { k3a_006956A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00694AF0 = GAME_REGISTERS(::game::observers::isWatching); extern "C" void k3_00694AF0(x32::Cpu& c) { k3a_00694AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00695530 = GAME_MEMBER(::game::observers::detachWatcher); extern "C" void k3_00695530(x32::Cpu& c) { k3a_00695530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00695760 = GAME_MEMBER((::game::observers::end<&::game::observers::Link::watched, ::game::exe::vtable::ObserversWatched>)); extern "C" void k3_00695760(x32::Cpu& c) { k3a_00695760(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00695870 = GAME_MEMBER((::game::observers::end<&::game::observers::Link::watcher, ::game::exe::vtable::Observer>)); extern "C" void k3_00695870(x32::Cpu& c) { k3a_00695870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00696120 = GAME_MEMBER(::game::observers::tellAll); extern "C" void k3_00696120(x32::Cpu& c) { k3a_00696120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00696350 = GAME_REGISTERS(::game::observers::tellAll); extern "C" void k3_00696350(x32::Cpu& c) { k3a_00696350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00696330 = GAME_MEMBER(::game::observers::tellSlot04); extern "C" void k3_00696330(x32::Cpu& c) { k3a_00696330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00696340 = GAME_MEMBER(::game::observers::tellSlot08); extern "C" void k3_00696340(x32::Cpu& c) { k3a_00696340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00925C90 = GAME_MEMBER(::game::observers::tellSlot08IfAny); extern "C" void k3_00925C90(x32::Cpu& c) { k3a_00925C90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00695E40 = GAME_MEMBER(::game::observers::reserve); extern "C" void k3_00695E40(x32::Cpu& c) { k3a_00695E40(c); }   // K3 direct target
