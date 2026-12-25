// ciws_state.h - what every CIWS mount remembers between two steps (ciws_rules.h Mount), and what others may ask of it: its sister mounts which target it
// has, gun_fire.h tells it each round, the HUD asks for the rounds of a ship. No game headers: any module may include it.
// One fixed table by the address of the gun, nothing is allocated. Any thread may step a gun, but one gun only one thread at a time: `mount` is its own,
// what others read is atomic. A place whose gun has not stepped for a minute, or that stepped later than now (another mission), is free again.
#pragma once
#include "ciws_rules.h"
#include <atomic>

namespace aafire::ciws {
constexpr uint32_t kMounts = 512, kProbes = 32;
struct Slot {
    std::atomic<uint64_t> gun{0}, unit{0}, target{0};
    std::atomic<float> at{0.0f};                                             // game time of its last step
    std::atomic<int> spent{0}, rounds{0};
    std::atomic<bool> reloading{false};
    Mount mount;
    float logged = -1.0e9f;
};
inline Slot* table() {
    static Slot slots[kMounts];
    return slots;
}
inline uint32_t placeOf(uint64_t gun) { return static_cast<uint32_t>((gun * 0x9E3779B97F4A7C15ull) >> 40) & (kMounts - 1); }
inline void forgetUnits() {
    for (Slot* s = table(); s != table() + kMounts; ++s) {
        s->unit.store(0, std::memory_order_relaxed);   // sister lookups use the unit key
        s->gun.store(0, std::memory_order_release);    // claim starts the next mount afresh
    }
}
inline bool isStale(const Slot& s, float now) {
    const float age = now - s.at.load(std::memory_order_relaxed);
    return s.gun.load(std::memory_order_relaxed) == 0 || age > 60.0f || age < 0.0f;
}
inline Slot* find(uint64_t gun) {
    for (uint32_t i = 0; i < kProbes; ++i) {
        Slot& s = table()[(placeOf(gun) + i) & (kMounts - 1)];
        if (s.gun.load(std::memory_order_acquire) == gun) return &s;
    }
    return nullptr;
}
// the place of this gun, a new one with a full magazine when it has none; nullptr = 32 living mounts lie on its places
inline Slot* claim(uint64_t gun, uint64_t unit, const Weapon& w, float now) {
    Slot* s = find(gun);
    if (s != nullptr && s->unit.load(std::memory_order_relaxed) == unit && !isStale(*s, now)) return s;
    for (uint32_t i = 0; s == nullptr && i < kProbes; ++i) {
        Slot& free = table()[(placeOf(gun) + i) & (kMounts - 1)];
        uint64_t was = free.gun.load(std::memory_order_relaxed);
        if (isStale(free, now) && free.gun.compare_exchange_strong(was, gun, std::memory_order_acq_rel)) s = &free;
    }
    if (s == nullptr) return nullptr;
    start(s->mount, w, now);
    s->unit.store(unit, std::memory_order_relaxed);
    s->target.store(0, std::memory_order_relaxed);
    s->spent.store(0, std::memory_order_relaxed);
    s->rounds.store(w.magazine, std::memory_order_relaxed);
    s->reloading.store(false, std::memory_order_relaxed);
    s->at.store(now, std::memory_order_relaxed);
    s->logged = -1.0e9f;
    return s;
}
inline void spend(const void* gun) { if (Slot* const s = find(reinterpret_cast<uintptr_t>(gun))) s->spent.fetch_add(1, std::memory_order_relaxed); }   // one round has left
inline void publish(Slot& s, float now) {
    s.target.store(s.mount.target, std::memory_order_relaxed);
    s.rounds.store(static_cast<int>(s.mount.rounds), std::memory_order_relaxed);
    s.reloading.store(s.mount.reloading, std::memory_order_relaxed);
    s.at.store(now, std::memory_order_relaxed);
}
// what the other mounts of this ship have taken
inline int targetsOfSisters(uint64_t unit, uint64_t gun, float now, uint64_t* out, int most) {
    int n = 0;
    for (const Slot* s = table(); s != table() + kMounts && n < most; ++s)
        if (s->unit.load(std::memory_order_relaxed) == unit && s->gun.load(std::memory_order_relaxed) != gun && now - s->at.load(std::memory_order_relaxed) < 1.0f)
            if (const uint64_t key = s->target.load(std::memory_order_relaxed)) out[n++] = key;
    return n;
}
struct Ready { int mounts = 0, rounds = 0; bool reloading = false; };        // of a ship; reloading: every mount is empty
inline Ready readyOf(const void* unit, float now) {
    Ready r;
    int empty = 0;
    for (const Slot* s = table(); s != table() + kMounts; ++s) {
        const float age = now - s->at.load(std::memory_order_relaxed);
        if (s->unit.load(std::memory_order_relaxed) != reinterpret_cast<uintptr_t>(unit) || s->gun.load(std::memory_order_relaxed) == 0 || age < 0.0f || age > 2.0f) continue;
        ++r.mounts;
        if (s->reloading.load(std::memory_order_relaxed)) ++empty; else r.rounds += s->rounds.load(std::memory_order_relaxed);
    }
    r.reloading = r.mounts > 0 && empty == r.mounts;
    return r;
}
}  // namespace aafire::ciws
