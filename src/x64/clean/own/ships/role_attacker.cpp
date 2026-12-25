// role_attacker.cpp - the attacker of the last hit of a role owner (DESIGN H1 section 12 B3). The exe kept him in a TargetWatcher at +2B0 (class table CF938C:
// +14 the watched object, +18 its id), an endpoint of the observer registry. Here the owner keeps him (units::RoleState::lastHit.attacker / attackerId) and
// the registry has a host watcher with the key object + 0x2B0: the shell words +2B0..+2CB stay dead. What the watcher did (6E17D0, slot 1): when the
// watched object tells it is going and is still the attacker, the attacker is forgotten and the link goes. Slots 2 and 3 (42B120, 42B130) do nothing.
#include "own/ships/role_state.h"
#include "own/shared/game.h"
#include "own/shared/observers.h"
#include "own/native64/marshal.h"
#include "../shared/exe_fields.h"
#include "../exe/addresses.h"

namespace units {
namespace {
using namespace ::game;
constexpr u32 kWatcher = offsetof(exe_fields::Unit, attackerWatcher);                                              // where the exe's watcher was: the key of the host watcher
struct GuestWatcher { u32 table; u32 links[3]; u8 armed, pad[3]; u32 watched; u16 id, pad2; };   // the exe's TargetWatcher (0x1C)
static_assert(sizeof(GuestWatcher) == 0x1C);
GuestWatcher& guestAt(u32 at) { GuestWatcher* w; native64::setPointer(w, at); return *w; }
u32 keyOf(const void* object) { return native64::shellAddress(object); }
void hear(u32 key, u32 teller, int slot) {                                   // 6E17D0
    if (slot != 1) return;
    void* told; native64::setPointer(told, teller);
    const u32 result = callVirtual<u32>(told, 1);                           // the teller's slot 1: the object it stands for
    LastHit& last = roleOf(key - kWatcher).lastHit;
    if (result != last.attacker) return;
    last.attacker = 0;
    observers::unwatchKeys(result, key);
}
}  // namespace

std::uint32_t attackerOf(std::uint32_t object) { return roleOf(object).lastHit.attacker; }
std::uint32_t attackerOf(const void* object) { return roleOf(object).lastHit.attacker; }
void setAttacker(std::uint32_t object, std::uint32_t attacker, std::uint16_t id) {
    LastHit& last = roleOf(object).lastHit;
    const u32 key = object + kWatcher;
    if (last.attacker != attacker) {
        if (last.attacker) observers::unwatchKeys(last.attacker, key);
        last.attacker = attacker;
        if (attacker) { observers::hostWatcher(key, hear); observers::watchKeys(attacker, key); }
    }
    last.attackerId = id;
}
void takeAttacker(std::uint32_t object, std::uint32_t watcher) { const GuestWatcher& w = guestAt(watcher); setAttacker(object, w.watched, w.id); }
void adoptAttacker(std::uint32_t object, std::uint32_t watcher) {
    const GuestWatcher& w = guestAt(watcher);
    if (w.watched) observers::unwatchKeys(w.watched, watcher);              // the link the exe gave the guest watcher (the save reader registers it)
    setAttacker(object, w.watched, w.id);
}
void attackerWatcherAt(std::uint32_t at, std::uint32_t object) {
    const LastHit& last = roleOf(object).lastHit;
    GuestWatcher& w = guestAt(at);
    w = GuestWatcher{};
    w.table = ::game::exe::vtable::TargetWatcher;
    w.armed = 1;
    w.watched = last.attacker;
    w.id = last.attackerId;
}
void forgetAttacker(std::uint32_t object) {                                  // 6F4D10: the watcher let go, +14 and +18 zero
    LastHit& last = roleOf(object).lastHit;
    if (last.attacker) { observers::unwatchKeys(last.attacker, object + kWatcher); last.attacker = 0; }
    last.attackerId = 0;
}
void forgetAttacker(const void* object) { forgetAttacker(keyOf(object)); }
void endAttackerWatch(const void* object) { endAttackerWatch(keyOf(object)); }
void attackerWatcherAt(const void* at, const void* object) { attackerWatcherAt(keyOf(at), keyOf(object)); }
void endAttackerWatch(std::uint32_t object) {                                // 6E0860 on +2B0: the watched one lets go, then every link of the watcher
    LastHit& last = roleOf(object).lastHit;
    if (last.attacker) { observers::unwatchKeys(last.attacker, object + kWatcher); last.attacker = 0; }
    observers::endHostWatcher(object + kWatcher);
}
}  // namespace units
