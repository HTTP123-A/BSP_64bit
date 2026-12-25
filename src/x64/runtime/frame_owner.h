// frame_owner.h - whose time was it (ng2_hitch, 25.12.2026; Windows and Linux). For the "hitch:" line of the renderer's log (hitch_line.h).
// Why: 107 of the 112 long frames of the owner's log had their time outside the renderer, and the line could not say where.
// The game's thread carries one Meter. It is always in exactly one Part; a Scope goes over to another part and back at its end:
//   whose::Scope in(whose::File);     // at a choke point (frame_scope.h): import_parts.h (the shims), clean/frame_parts.h, ring.cpp, jobs.cpp, frame_audit.h ..
// So the parts cannot overlap (a file read inside loading inside the step is file, the others get what is left for them) and their sum is the whole frame by
// construction: what nobody named stays in Rest. Any other thread has no Meter: there a Scope is one look at a thread_local.
// Cost: two time stamps of the processor per Scope, no lock, no allocation, no system call; once a frame the clock and the page faults (tests/frame_owner: limits).
//
// Which frame: ring.cpp closes the game's record in frame_end, just before the last records of frame N are handed over, under the number N; the renderer reads it when
// it shows N. The player sees a long time between two pictures, N-1 and N. In that time the renderer works or it waits for records, and the records it waits for can only
// be those of N. The game makes them after it has handed over N-1, and it hands N over before N is shown: all the time the renderer waited lies inside the game's
// record N, however far the game is ahead (render_lead 0, 1 or 2). So one record is enough, and the one of N-1 or N+1 would be the wrong one.
// The game's frame N is not as long as the picture's: it began earlier when the game was ahead. The line gives both times, each with its own parts.
#pragma once
#include "frame_scope.h"
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <psapi.h>
#else
#include <sys/resource.h>
#include <time.h>
#endif
#ifdef _WIN32
#pragma data_seg(push, whose, ".data")                                     // as async_log.h: r4core.cpp puts its own variables back at a renderer reset, these belong to the game too
#pragma bss_seg(push, whose, ".bss")
#endif
namespace x32::whose {
enum Phase : uint8_t { Menu, Loading, Play };
constexpr uint32_t kRecords = 8, kNames = 256;                             // the game is at most 2 frames ahead (render_lead); 8 is a power of two with room
struct Record {                                                            // of one frame of the game
    uint32_t frame; uint8_t phase, foreign;                                // foreign: another thread showed this picture (the loading screen); then the game's own frame goes on, in part `inside`
    uint8_t inside, wait_part;
    uint64_t part_ns[kParts], all_ns;                                      // exclusive; all_ns is their sum
    uint32_t reads, opens; uint64_t bytes, read_ns; char read_name[kName];  // read_ns, read_name: the longest call for a file
    uint64_t wait_ns; uint32_t wait_from;                                  // the longest wait, and the address in the exe behind the call (0: our own C++)
    uint32_t minor, major;                                                 // page faults: Linux of the game's thread, Windows of the whole process and not told apart (all in minor)
};
struct Post { std::atomic<uint32_t> seq; Record r; };                       // seq: frame + 1 when r is whole
struct Name { std::atomic<uint32_t> handle; char text[kName]; };
struct State { Meter game; Post post[kRecords]; Name file[kNames]; std::atomic<uint64_t> outside_us; std::atomic<int64_t> left_us; std::atomic<uint32_t> metered, shown; std::atomic<uint64_t> scopes, frames; };   // shown: the number of the game's frame that the renderer shows now
alignas(64) inline unsigned char g_mem[sizeof(State)];                     // plain bytes: see async_log.h, a constructor would run after the first users
inline State& g = *reinterpret_cast<State*>(g_mem);

inline int64_t clock_us() {
#ifdef _WIN32
    LARGE_INTEGER f, t; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&t); return t.QuadPart / f.QuadPart * 1000000 + t.QuadPart % f.QuadPart * 1000000 / f.QuadPart;
#else
    timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return static_cast<int64_t>(t.tv_sec) * 1000000 + t.tv_nsec / 1000;
#endif
}
// G64_HITCH_PLANT=file:80 or file:80:300 : every 300th frame (that is also the default) the next Scope of that part takes 80 ms longer. Parts: the names above;
// pages:20000 touches so many new pages of memory in the step; shaders:, screen: and draws: are planted in the renderer (hitch_host_frame.inl).
struct Plant { char what[16]; uint32_t much, every; };
inline Plant plant_asked(const char* text) {
    Plant p{}; if (!text) return p;
    const char* const c = strchr(text, ':'); if (!c || c == text || static_cast<size_t>(c - text) >= sizeof p.what) return p;
    memcpy(p.what, text, static_cast<size_t>(c - text)); p.much = static_cast<uint32_t>(strtoul(c + 1, nullptr, 10));
    const char* const e = strchr(c + 1, ':'); p.every = e ? static_cast<uint32_t>(strtoul(e + 1, nullptr, 10)) : 300; if (!p.every) p.every = 1;
    return p;
}
inline void nap_ms(uint32_t ms) {
#ifdef _WIN32
    Sleep(ms);
#else
    timespec t{}; t.tv_sec = ms / 1000; t.tv_nsec = ms % 1000 * 1000000; nanosleep(&t, nullptr);
#endif
}
constexpr uint8_t kPagesPlant = kParts;                                     // plant_part of pages:
inline void touch_pages(uint32_t n) {
#ifdef _WIN32
    if (auto* p = static_cast<volatile char*>(VirtualAlloc(nullptr, size_t(n) * 4096, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE))) { for (uint32_t i = 0; i < n; ++i) p[size_t(i) * 4096] = 1; VirtualFree(const_cast<char*>(p), 0, MEM_RELEASE); }
#else
    if (auto* p = static_cast<volatile char*>(aligned_alloc(4096, size_t(n) * 4096))) { for (uint32_t i = 0; i < n; ++i) p[size_t(i) * 4096] = 1; free(const_cast<char*>(p)); }
#endif
}
inline void plant_now(Meter& m) {
    m.plant = kParts; ++m.planted; if (m.plant_part == kPagesPlant) touch_pages(m.plant_ms); else nap_ms(m.plant_ms);
}
// ---- the names of open files, by handle, whoever opened them. Two at one place: the later one stands; a name that is lost costs only the name.
inline Name& place_of(uint32_t handle) { return g.file[(handle >> 2 ^ handle >> 10) & (kNames - 1)]; }
inline void copy_tail(char* to, const char* s, size_t n) { if (n >= kName) { s += n - (kName - 1); n = kName - 1; } memcpy(to, s, n); to[n] = 0; }   // the end of a path says more than its beginning
inline void file_named(uint32_t handle, const char* path) {
    if (!handle || handle == 0xFFFFFFFFu || !path) return;
    Name& n = place_of(handle); n.handle.store(0, std::memory_order_relaxed); std::atomic_thread_fence(std::memory_order_release); copy_tail(n.text, path, strlen(path)); n.handle.store(handle, std::memory_order_release);
}
inline void file_gone(uint32_t handle) { Name& n = place_of(handle); uint32_t h = handle; if (handle) n.handle.compare_exchange_strong(h, 0u); }
inline void name_file(uint32_t handle, char (&to)[kName]) {
    const Name& n = place_of(handle); to[0] = 0; if (!handle || n.handle.load(std::memory_order_acquire) != handle) return;
    memcpy(to, n.text, kName); to[kName - 1] = 0; std::atomic_thread_fence(std::memory_order_acquire); if (n.handle.load(std::memory_order_relaxed) != handle) to[0] = 0;
}
// one call for a file took d ticks; path: at an opening, where the handle is not known yet
inline void file_took(Meter& m, uint64_t d, uint32_t handle, const char* path, uint32_t bytes) {
    path ? ++m.opens : ++m.reads; m.bytes += bytes; if (d <= m.read || static_cast<int64_t>(d) <= 0) return;
    m.read = d; if (path) copy_tail(m.read_name, path, strlen(path)); else name_file(handle, m.read_name);
}
// ---- once a frame
inline void faults(uint32_t& minor, uint32_t& major) {
#ifdef _WIN32
    PROCESS_MEMORY_COUNTERS c{}; c.cb = sizeof c; K32GetProcessMemoryInfo(GetCurrentProcess(), &c, sizeof c); minor = c.PageFaultCount; major = 0;
#else
    rusage u{}; getrusage(RUSAGE_THREAD, &u); minor = static_cast<uint32_t>(u.ru_minflt); major = static_cast<uint32_t>(u.ru_majflt);
#endif
}
inline void fresh(Meter& m) { memset(m.tick, 0, sizeof m.tick); m.reads = m.opens = 0; m.bytes = m.read = m.wait = 0; m.wait_from = 0; m.wait_part = 0; m.read_name[0] = 0; m.scopes = 0; }
// The thread that calls this is the game's: the one that shows the pictures (ring.cpp start). Again after a lost device: the same thread, nothing changes.
inline void adopt() {
    if (t_meter || g.metered.exchange(1)) return;
    Meter& m = g.game; fresh(m); m.now.store(Rest); m.plant = kParts; m.plant_part = 255; m.since = m.tsc0 = stamp(); m.us0 = clock_us(); m.began_us.store(m.us0); faults(m.minor, m.major);
    const Plant p = plant_asked(getenv("G64_HITCH_PLANT")); if (p.much && !strcmp(p.what, "pages")) m.plant_part = kPagesPlant;
    for (uint8_t k = Step; k < kParts; ++k) if (p.much && !strcmp(p.what, name_of(k))) m.plant_part = k;
    m.plant_now = plant_now; m.plant_ms = p.much; m.plant_every = m.plant_left = p.every; t_meter = &m;
}
inline void post(const Record& r) {
    Post& p = g.post[r.frame & (kRecords - 1)]; p.seq.store(0, std::memory_order_relaxed); std::atomic_thread_fence(std::memory_order_release); p.r = r; p.seq.store(r.frame + 1, std::memory_order_release);
}
// The end of the game's frame, under its number, before its last records are handed over. phase: now (ring.cpp).
inline void frame_done(uint32_t frame, uint8_t phase) {
    Meter* const mp = t_meter; Record r{}; r.frame = frame; r.phase = phase;
    if (!mp) {                                                             // the picture of another thread: the game's frame goes on. Only what may be read from here
        if (!g.metered.load()) return;
        r.foreign = 1; r.inside = g.game.now.load(std::memory_order_relaxed); r.all_ns = static_cast<uint64_t>(clock_us() - g.game.began_us.load(std::memory_order_relaxed)) * 1000; post(r); return;
    }
    Meter& m = *mp; change(m, m.now.load(std::memory_order_relaxed)); const int64_t us = clock_us();
    if (us - m.us0 > 1000) m.ns_per_tick = static_cast<double>(us - m.us0) * 1000.0 / static_cast<double>(m.since - m.tsc0);   // over the whole session: better with every frame
    const auto ns = [&](uint64_t t) { return static_cast<uint64_t>(static_cast<double>(t) * m.ns_per_tick); };
    for (int i = 0; i < kParts; ++i) { r.part_ns[i] = ns(m.tick[i]); r.all_ns += r.part_ns[i]; }
    if (phase == Loading || m.phase == Loading) { r.phase = Loading; r.part_ns[Load] += r.part_ns[Step]; r.part_ns[Step] = 0; }   // a mission is loaded inside the step: there the step is the loading
    m.phase = phase; r.reads = m.reads; r.opens = m.opens; r.bytes = m.bytes; r.read_ns = ns(m.read); memcpy(r.read_name, m.read_name, kName);
    r.wait_ns = ns(m.wait); r.wait_from = m.wait_from; r.wait_part = m.wait_part;
    uint32_t a, b; faults(a, b); r.minor = a - m.minor; r.major = b - m.major; m.minor = a; m.major = b;
    g.scopes.fetch_add(m.scopes, std::memory_order_relaxed); g.frames.fetch_add(1, std::memory_order_relaxed);
    fresh(m); m.began_us.store(us, std::memory_order_relaxed); post(r);
    if (m.plant_part != 255 && !--m.plant_left) { m.plant_left = m.plant_every; m.plant = m.plant_part == kPagesPlant ? static_cast<uint8_t>(Step) : m.plant_part; }
}
inline bool record_of(uint32_t frame, Record& r) {                         // the renderer: false = none, or the game has come round already
    const Post& p = g.post[frame & (kRecords - 1)]; if (p.seq.load(std::memory_order_acquire) != frame + 1) return false;
    r = p.r; std::atomic_thread_fence(std::memory_order_acquire); return p.seq.load(std::memory_order_relaxed) == frame + 1;
}
// ---- round the calls into the renderer (ring.cpp run): the time between them is the time it waited for the game
struct InRenderer {
    InRenderer() { const int64_t l = g.left_us.load(std::memory_order_relaxed); if (l) g.outside_us.store(g.outside_us.load(std::memory_order_relaxed) + static_cast<uint64_t>(clock_us() - l), std::memory_order_relaxed); }
    ~InRenderer() { g.left_us.store(clock_us(), std::memory_order_relaxed); }
    InRenderer(const InRenderer&) = delete; InRenderer& operator=(const InRenderer&) = delete;
};
}
#ifdef _WIN32
#pragma bss_seg(pop, whose)
#pragma data_seg(pop, whose)
#endif
