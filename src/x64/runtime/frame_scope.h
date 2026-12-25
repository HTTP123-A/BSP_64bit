// frame_scope.h - the part of frame_owner.h that a choke point needs: Part, Scope, Wait. No system header: it is included by units that must not see windows.h.
#pragma once
#include <atomic>
#include <cstdint>
#ifdef _WIN32
#include <intrin.h>
#else
#include <x86intrin.h>
#endif
namespace x32::whose {
enum Part : uint8_t { Rest, Step, Script, Draw, Load, Sound, Log, File, Nap, Threads, Locks, Jobs, Renderer, Window, kParts };
// the names in the line; also the words of G64_HITCH_PLANT
inline const char* name_of(int p) {
    static const char* const n[kParts] = {"rest", "step", "script", "draw", "load", "sound", "log", "file", "sleep", "threads", "locks", "jobs", "renderer", "window"};
    return p >= 0 && p < kParts ? n[p] : "?";
}
constexpr uint32_t kName = 48;                                             // characters of a file name that are kept
struct Meter {
    uint64_t since; uint64_t tick[kParts]; std::atomic<uint8_t> now; uint8_t plant, phase; uint32_t scopes;
    uint32_t reads, opens; uint64_t bytes, read, wait; uint32_t wait_from; uint8_t wait_part; char read_name[kName];
    std::atomic<int64_t> began_us; uint64_t tsc0; int64_t us0; double ns_per_tick;
    uint32_t minor, major, plant_every, plant_ms, plant_left; uint8_t plant_part; uint64_t planted;
    void (*plant_now)(Meter&);                                             // the planted delay (tests), frame_owner.h
};
inline thread_local Meter* t_meter = nullptr;                              // set on the game's thread only (frame_owner.h adopt)

inline uint64_t stamp() { return __rdtsc(); }
inline void change(Meter& m, uint8_t next) {
    const uint64_t t = stamp(); const uint8_t was = m.now.load(std::memory_order_relaxed);
    if (t > m.since) { m.tick[was] += t - m.since; m.since = t; }           // a stamp of another core may lie a little behind: never a negative time
    m.now.store(next, std::memory_order_relaxed);
}
struct Scope {
    explicit Scope(Part p) : m_(t_meter) { if (!m_) return; was_ = m_->now.load(std::memory_order_relaxed); change(*m_, p); ++m_->scopes; if (m_->plant == p) m_->plant_now(*m_); }
    ~Scope() { if (m_) change(*m_, was_); }
    Scope(const Scope&) = delete; Scope& operator=(const Scope&) = delete;
    Meter* meter() const { return m_; }
private:
    Meter* m_; uint8_t was_ = Rest;
};
// a wait that can be long: the longest one of the frame is named with its place in the exe
struct Wait {
    Wait(Part p, uint32_t from) : in_(p), from_(from), part_(p) { if (Meter* m = in_.meter()) t0_ = m->since; }
    ~Wait() { Meter* m = in_.meter(); if (!m) return; const uint64_t d = stamp() - t0_; if (d > m->wait && static_cast<int64_t>(d) > 0) { m->wait = d; m->wait_from = from_; m->wait_part = part_; } }
private:
    Scope in_; uint64_t t0_ = 0; uint32_t from_; uint8_t part_;
};
}
