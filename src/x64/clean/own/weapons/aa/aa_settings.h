// aa_settings.h - the settings of the AA rules (aa_rules.h) as the game gave them, and the few counters they keep between shots. No game
// headers and no ini reading here (aa_ini.h, weapon_cpp only): every module may include it, and tests link without the game's library.
// Any thread may fire a gun: the counters are atomics, the budgets count roughly.
#pragma once
#include "aa_rules.h"
#include <atomic>
#include <cstdio>
#include <mutex>

namespace aafire {
// what other modules ask of the game, filled in by gunners.h (weapon_cpp, aa_ini.h): nullptr until then; a module or test without them gets
// the defaults of Settings and no danger order
struct Hooks {
    const Settings& (*settings)() = nullptr;                              // [aa] of bsp_ultra.ini, read at the first question
    void (*log)(const char* line) = nullptr;
    float (*threatSeconds)(const void* unit, const void* target) = nullptr;    // aa_rules.h timeToArrive of the target towards the unit
    bool (*isCiws)(const void* gun) = nullptr;
};
inline Hooks& hooks() {
    static Hooks h;
    return h;
}
inline const Settings& settings() {
    static const Settings defaults;
    return hooks().settings != nullptr ? hooks().settings() : defaults;
}
struct State {
    std::atomic<uint32_t> rounds[kSlots];                                   // rounds of each mount (tracers, flashes, merge)
    std::atomic<float> lastPuff[kSlots];                                    // game time of the last drawn puff of each mount
    std::atomic<int> tracerSecond{-1}, tracersUsed{0}, puffSecond{-1}, puffsUsed{0};
    std::atomic<uint64_t> fired[kBands], drawn[kBands], planeHits[kBands], bursts[kBands], burstsDrawn[kBands];
    std::atomic<float> lastLog{0.0f};
    State() { reset(); }
    void reset() {
        tracerSecond = puffSecond = -1;
        tracersUsed = puffsUsed = 0;
        lastLog = 0.0f;
        for (auto& r : rounds) r.store(0, std::memory_order_relaxed);
        for (auto& p : lastPuff) p.store(-1.0f, std::memory_order_relaxed);
        for (int b = 0; b < kBands; ++b) fired[b] = drawn[b] = planeHits[b] = bursts[b] = burstsDrawn[b] = 0;
    }
};
inline State& state() {
    static State s;
    return s;
}
inline uint32_t nextRound(const void* mount) { return state().rounds[slotOf(reinterpret_cast<uintptr_t>(mount))].fetch_add(1, std::memory_order_relaxed); }
inline bool takeBudget(std::atomic<int>& second, std::atomic<int>& used, float now, float perSecond) {
    if (perSecond <= 0.0f) return true;
    const int s = static_cast<int>(std::floor(now));
    int was = second.load(std::memory_order_relaxed);
    if (was != s && second.compare_exchange_strong(was, s)) used.store(0, std::memory_order_relaxed);
    return static_cast<float>(used.fetch_add(1, std::memory_order_relaxed)) < perSecond;
}
inline bool takeTracer(float now) { return takeBudget(state().tracerSecond, state().tracersUsed, now, settings().tracersPerSecond); }
// one drawn puff per mount and salvo, and the budget; `mount` = the id of the gun that fired the shell
inline bool takePuff(uint32_t mount, float now) {
    const Settings& s = settings();
    std::atomic<float>& last = state().lastPuff[slotOf(mount)];
    if (!puffDue(last.load(std::memory_order_relaxed), now, s.puffWindow)) return false;
    if (!takeBudget(state().puffSecond, state().puffsUsed, now, s.puffsPerSecond)) return false;
    last.store(now, std::memory_order_relaxed);
    return true;
}
inline void count(std::atomic<uint64_t>* table, int band) { if (band >= 0 && band < kBands) table[band].fetch_add(1, std::memory_order_relaxed); }
// a line for the balance (tools/aa/aa_balance.py): rounds fired, tracers drawn, hits on planes, flak bursts and drawn puffs per band, since the start
inline void maybeLog(float now) {
    const Settings& s = settings();
    if (s.logSeconds <= 0.0f) return;
    State& st = state();
    float last = st.lastLog.load(std::memory_order_relaxed);
    if (now >= last && now - last < s.logSeconds) return;
    if (!st.lastLog.compare_exchange_strong(last, now)) return;
    char line[512];
    int n = std::snprintf(line, sizeof line, "aa: t %.0f", now);
    for (int b = 0; b < kBands && n > 0 && n < static_cast<int>(sizeof line); ++b)
        n += std::snprintf(line + n, sizeof line - n, " | %s fired %llu drawn %llu planehits %llu bursts %llu puffs %llu", bandName(b),
                           static_cast<unsigned long long>(st.fired[b].load()), static_cast<unsigned long long>(st.drawn[b].load()),
                           static_cast<unsigned long long>(st.planeHits[b].load()), static_cast<unsigned long long>(st.bursts[b].load()),
                           static_cast<unsigned long long>(st.burstsDrawn[b].load()));
    if (hooks().log != nullptr) hooks().log(line);
}
inline bool isCiwsAt(const void* gun) { return gun != nullptr && hooks().isCiws != nullptr && hooks().isCiws(gun); }   // false while [aa] ciws=0
// A collision must replace the class and its band together. Independent atomic
// stores can leave one gun using another class's band even after both jobs finish.
class ClassBands {
    struct Entry { const void* owner = nullptr; Band band = kBands; };
    Entry entries[kSlots]{};
    std::mutex locks[64];
public:
    Band get(const void* shotClass, const char* name) {
        const uint32_t slot = slotOf(reinterpret_cast<uintptr_t>(shotClass));
        const std::lock_guard<std::mutex> guard(locks[slot % 64]);
        Entry& entry = entries[slot];
        if (entry.owner != shotClass || entry.band == kBands)
            entry = {shotClass, bulletBand(name)};
        return entry.band;
    }
    void clear() {
        for (uint32_t slot = 0; slot < kSlots; ++slot) {
            const std::lock_guard<std::mutex> guard(locks[slot % 64]);
            entries[slot] = Entry{};
        }
    }
};
inline ClassBands& bands() { static ClassBands b; return b; }
inline void forgetClasses() { bands().clear(); }   // the class addresses are gone with the mission
inline Band bandOfClass(const void* shotClass, const char* name) { return bands().get(shotClass, name); }
}  // namespace aafire
