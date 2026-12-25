// aa_layers_shots.h - which shot classes have a ceiling (aa_layers.h), by the address of the class. racks/launch.cpp enters a class when it is loaded
// (the bullet's number is known only there); crews and shells ask, on any thread. No game headers, no ini: every module may include it.
#pragma once
#include "aa_layers.h"
#include <atomic>
#include <cstdint>

namespace aa_layers {
struct Ceilings { bool enabled = true; float usn5in = 3500.0f, type98 = 3400.0f, type89 = 2900.0f; int date = 0; };   // [aa] layers, ceiling_*, date
// numbers of bulletclasses.lua: 44 5in/38, 14 Type 98 10 cm (Akizuki), 39 and 49 Type 89 12.7 cm; 0 = no ceiling of its own, the reach of the table
inline float ceilingOfBullet(const Ceilings& c, int bullet) {
    if (!c.enabled) return 0.0f;
    return bullet == 44 ? c.usn5in : bullet == 14 ? c.type98 : bullet == 39 || bullet == 49 ? c.type89 : 0.0f;
}
inline constexpr int kVtBullet = 44;
inline constexpr int kPlaces = 16;
struct Known {
    std::atomic<uint32_t> shot[kPlaces]{};
    std::atomic<float> ceiling[kPlaces]{};
    std::atomic<bool> gotVt[kPlaces]{};                                      // its navy got the VT fuze: 44, 5in/38
    std::atomic<int> count{0};
    std::atomic<float> fuze{1.0f};                                           // fuzeOfDay of the mission that runs (aa_layers.cpp)
};
inline Known& known() { static Known k; return k; }
// main thread, at the load of a class; a class without a ceiling clears an entry that an unloaded one left at its address
inline void remember(uint32_t shot, float ceiling, bool gotVt = false) {
    Known& k = known();
    const int n = k.count.load(std::memory_order_relaxed);
    for (int i = 0; i < n; ++i) if (k.shot[i].load(std::memory_order_relaxed) == shot) { k.ceiling[i].store(ceiling, std::memory_order_relaxed); k.gotVt[i].store(gotVt, std::memory_order_relaxed); return; }
    if (ceiling <= 0.0f || n == kPlaces) return;
    k.ceiling[n].store(ceiling, std::memory_order_relaxed);
    k.gotVt[n].store(gotVt, std::memory_order_relaxed);
    k.shot[n].store(shot, std::memory_order_relaxed);
    k.count.store(n + 1, std::memory_order_release);
}
inline int placeOf(const void* shot) {
    const Known& k = known();
    const uint32_t at = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(shot));
    for (int i = 0, n = k.count.load(std::memory_order_acquire); i < n; ++i) if (k.shot[i].load(std::memory_order_relaxed) == at) return i;
    return -1;
}
template <class Shot> float ceilingOf(const Shot* shot) {                    // never less than the reach of the table; Shot: any view of the class with `range`
    const int i = placeOf(shot);
    const float c = i < 0 ? 0.0f : known().ceiling[i].load(std::memory_order_relaxed);
    return c > shot->range ? c : shot->range;
}
template <class Shot> float reachOf(const Shot* shot, float targetHeight) {
    return targetHeight > kLowHeight ? reachAgainst(shot->range, ceilingOf(shot), targetHeight) : shot->range;
}
// seconds the shell flies when it is at `height`: its life grows as its reach does
template <class Shot> float lifeOf(const Shot* shot, float height) {
    return shot->range > 0.0f ? shot->lifeTime * (reachOf(shot, height) / shot->range) : shot->lifeTime;
}
inline float fuzeOf(const void* shot, float height) {
    const float ofDay = known().fuze.load(std::memory_order_relaxed);
    if (ofDay >= 1.0f || !(height > kLowHeight)) return 1.0f;
    const int i = placeOf(shot);
    return i >= 0 && known().gotVt[i].load(std::memory_order_relaxed) ? fuzeAgainst(ofDay, height) : 1.0f;
}
template <class Shot> float strengthOf(const Shot* shot, float age, float height) {   // of a burst at `height` after `age` seconds of flight
    return fuzeOf(shot, height) * (age > shot->lifeTime && shot->lifeTime > 0.0f ? strengthAt(shot->range * (age / shot->lifeTime), shot->range, ceilingOf(shot)) : 1.0f);
}
// The unit whose gunnery ticks on this thread (aa_layers.cpp). Its list takes only what is nearer than Unit::rangeOf[category]; `reach` points there.
// ask() comes right before the game's own comparison: the number is raised only for a target between the table's reach and reachAgainst(its height), and
// is the table's again at the next question and at the end of the tick. The jobs of a step run side by side and pilots read the same number: a unit
// that meets no such target is never written to at all.
struct Listing {
    const void* unit = nullptr;
    float* reach[2]{};                                                       // [0] flak (category 5), [1] dual purpose (6)
    float low[2]{}, ceiling[2]{};
    int raised = -1;
    void lower() {
        if (raised >= 0 && *reach[raised] == ceiling[raised]) *reach[raised] = low[raised];   // another number: rebuilt meanwhile (a gun lost), keep that
        raised = -1;
    }
    void ask(const void* asking, int category, float distance, float targetHeight) {
        lower();
        const int i = category - 5;
        if (unit == nullptr || asking != unit || i < 0 || i > 1 || !(ceiling[i] > low[i]) || *reach[i] != low[i]) return;
        if (distance < low[i] || distance >= reachAgainst(low[i], ceiling[i], targetHeight)) return;   // the game's own answer is right
        *reach[i] = ceiling[i];
        raised = i;
    }
};
inline Listing& listing() { static thread_local Listing l; return l; }
}  // namespace aa_layers
