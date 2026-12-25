// async_log.h - no game thread waits for a log write (ng2_asynclog, 25.12.2026; Windows and Linux).
// Why: one frame of 329 ms was a 312 ms write of one log line on the renderer's thread (ng2_rtfinish). A line now goes into a fixed ring in memory:
// no allocation, no lock, no system call. One low-priority thread looks at the ring every 10 ms and writes what is there.
//   const uint32_t s = alog::add_file(FILE*, "guest64.log", alog::Lf);   // at start, not in a frame: a bit for the masks below
//   alog::put(s | t, text, length);                                      // any thread, a signal handler too; the text without its line end
//   alog::flush(2000);                                                   // STOP, crash, quit: the caller writes the ring out itself, without locks
// Full ring: the whole line is dropped and counted; the writer says "log: N lines dropped" in the files they were for. put never waits.
// What can be lost: when the process is ended from outside (kill -9, TerminateProcess) or by __fastfail, the lines of the last ~10 ms; while the disk hangs
// in a write, all lines since that write began.
// A line whose thread was stopped in the middle of put is left out after 1 s (0.2 s in flush) and counted ("broken", in slots). Not covered: a thread stopped inside
// one copy of 236 bytes, for longer than that, that comes back after the ring has turned: it garbles one newer line. To close that costs twice the memory and 60 locked
// writes per slot (tried 25.12, cx_asynclog); the game stops no thread.
// flush waits for the writer to finish the write it is in, at most `ms`. After that it takes over: the lines of that write can then stand in the file
// twice, never not at all. The console and pipes have a thread of their own: when nobody reads them they miss lines, the files do not wait for them
// and flush gives them up after 0.5 s. A child of fork() has no writer thread: it must not log and must leave with exec or _exit.
// "Written" means handed to the system (as fflush did): it survives the end of the process, not a power cut.
#pragma once
#include <atomic>
#include <csignal>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <io.h>
#else
#include <cerrno>
#include <poll.h>
#include <pthread.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>
#endif
namespace x32::alog { inline thread_local bool t_in_write = false; }        // a write of this thread is running (test hook, checks)
#ifdef _WIN32
#pragma data_seg(push, alog, ".data")                                      // r4core.cpp is compiled with r4session.h: its .r4d / .r4b are put back at a renderer reset, the ring outlives it
#pragma bss_seg(push, alog, ".bss")
#endif
namespace x32::alog {
enum End : uint8_t { Lf, CrLf, Raw };
#ifdef _WIN32
constexpr End kText64 = CrLf;                                               // a file opened as text
#else
constexpr End kText64 = Lf;
#endif
// what the writer puts behind a line; CrLf also turns every \n inside into \r\n
constexpr uint32_t kSlots = 1u << 14, kText = 236, kMaxLine = 8192, kBatch = 256, kSinks = 16;   // 16384 slots of 256 bytes = 4 MB
struct Slot { std::atomic<uint64_t> seq; uint32_t sinks; uint16_t len; uint8_t more, first; uint32_t pad; char text[kText]; };   // seq == position + 1: ready
static_assert(sizeof(Slot) == 256 && kMaxLine / kText < 255 && kBatch > kMaxLine / kText + 1);
struct Sink { std::atomic<intptr_t> handle; End end; std::atomic<bool> disk; const char* name; };   // handle: the system's + 1, 0 = none
struct State {                                                             // all zero at start: a line of a static object is safe, no 4 MB in the program file
    Slot slot[kSlots];
    std::atomic<uint64_t> head, tail, shown;                               // reserved up to; in the files up to; on the console and in the pipes up to
    std::atomic<uint32_t> owner, token, sinks, started, want, busy, shower;   // owner: 0 nobody, 1 the writer thread, else a flush; want: flushes that wait; busy: buffers of flushes
    std::atomic<uint64_t> lines, dropped, broken, most, dropped_of[kSinks], told[kSinks];
    std::atomic<uint32_t> longest_us, longest_bytes, longest_sink, slow;   // of the writes, on whatever thread
    Sink sink[kSinks];
#ifdef _WIN32
    LPTOP_LEVEL_EXCEPTION_FILTER old_filter;
#endif
};
// Plain bytes, no constructor: static memory is zero anyway. A "State g" is filled with zeros at run time by g++ 11 (C++20) and by cl:
// that would wipe out the files and lines of static objects that were there before it.
alignas(64) inline unsigned char g_mem[sizeof(State)];
inline State& g = *reinterpret_cast<State*>(g_mem);
inline void (*g_test_write)(uint32_t sink) = nullptr;                      // tests only: called before each write (a slow disk)

inline uint64_t now_us() {
#ifdef _WIN32
    LARGE_INTEGER f, t; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&t);
    return static_cast<uint64_t>(t.QuadPart / f.QuadPart * 1000000 + t.QuadPart % f.QuadPart * 1000000 / f.QuadPart);
#else
    timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return static_cast<uint64_t>(t.tv_sec) * 1000000 + t.tv_nsec / 1000;
#endif
}
inline void nap(uint32_t ms) {
#ifdef _WIN32
    Sleep(ms);
#else
    timespec t{}; t.tv_sec = ms / 1000; t.tv_nsec = ms % 1000 * 1000000; nanosleep(&t, nullptr);
#endif
}
inline void raw_write(uint32_t k, const char* p, size_t n) {               // frame-io-ok: runs on the writer thread, or in flush when the program ends
    const intptr_t h = g.sink[k].handle.load(std::memory_order_acquire) - 1; if (h == -1 || !n) return;
    const uint64_t t0 = now_us(); t_in_write = true; if (g_test_write) g_test_write(k);
#ifdef _WIN32
    for (size_t at = 0; at < n;) {
        OVERLAPPED o{}; o.Offset = o.OffsetHigh = 0xFFFFFFFF;              // to the end of the file, wherever its pointer stands
        DWORD put = 0; if (!WriteFile(reinterpret_cast<HANDLE>(h), p + at, static_cast<DWORD>(n - at), &put, g.sink[k].disk ? &o : nullptr) || !put) break; at += put;
    }
#else
    for (size_t at = 0; at < n;) {
        const ssize_t put = ::write(static_cast<int>(h), p + at, n - at);
        if (put > 0) { at += static_cast<size_t>(put); continue; }
        if (put < 0 && errno == EINTR) continue;
        if (put < 0 && errno == EAGAIN) { pollfd w{static_cast<int>(h), POLLOUT, 0}; if (poll(&w, 1, 100) > 0) continue; }
        break;
    }
#endif
    t_in_write = false; const uint32_t us = static_cast<uint32_t>(now_us() - t0);
    if (us > g.longest_us.load(std::memory_order_relaxed)) { g.longest_us = us; g.longest_bytes = static_cast<uint32_t>(n); g.longest_sink = k; }
    if (us > 50000) ++g.slow;
}
// a part of a line into a sink's buffer
struct Out { char b[kBatch * (kText * 2 + 2)]; size_t n; void text(const char* p, size_t len, End e) { for (size_t i = 0; i < len; ++i) { if (e == CrLf && p[i] == '\n') b[n++] = '\r'; b[n++] = p[i]; } } void end(End e) { if (e == CrLf) b[n++] = '\r'; if (e != Raw) b[n++] = '\n'; } };
constexpr uint32_t kFlushes = 4;
inline Out g_out[2 + kFlushes];                                            // [0] the writer thread, [1] the console thread, then one for each flush that runs: a flush may overtake a stuck writer or a stuck flush

// How many slots from `from` on hold whole lines that are ready (at most kBatch).
inline uint32_t ready(uint64_t from) {
    const uint64_t head = g.head.load(std::memory_order_acquire); uint32_t n = 0;
    while (n < kBatch && from + n < head) {
        const Slot& s = g.slot[(from + n) & (kSlots - 1)]; if (s.seq.load(std::memory_order_acquire) != from + n + 1) break;   // its thread is still at it
        const uint32_t whole = 1u + (s.first ? s.more : 0u); if (n + whole > kBatch) break;   // the last part is made ready first, so the first one stands for all
        n += whole;
    }
    return n;
}
// The lines of slots [from, from + n) into the files, or into the console and the pipes. false: the slots may hold new lines already, nothing more was written
// (files: a flush took over and wrote them; console: it was slower than a whole ring). The check stands behind the copy; its read-modify-write keeps the copy before it.
inline bool emit(uint64_t from, uint32_t n, bool disk, Out& o) {
    uint32_t used = 0; for (uint32_t i = 0; i < n; ++i) used |= g.slot[(from + i) & (kSlots - 1)].sinks;
    for (uint32_t k = 0; k < kSinks; ++k) if (used & (1u << k) && g.sink[k].disk == disk) {
        const End e = g.sink[k].end; o.n = 0; uint32_t left = 0;           // left: parts of the line that began; a part without its beginning (a line given up) is left out
        for (uint32_t i = 0; i < n; ++i) {
            const Slot& s = g.slot[(from + i) & (kSlots - 1)]; if (s.first) left = s.more + 1u; if (!left) continue; --left;
            if (!(s.sinks & (1u << k))) continue; o.text(s.text, s.len < kText ? s.len : kText, e); if (!s.more) o.end(e);
        }
        if (disk ? g.tail.fetch_add(0) > from : g.head.fetch_add(0) > from + kSlots) return false;
        raw_write(k, o.b, o.n);
    }
    return true;
}
inline void written_to(uint64_t at) { for (uint64_t t = g.tail.load(); t < at && !g.tail.compare_exchange_weak(t, at);) {} }   // only forward: a writer that was overtaken cannot turn it back
inline void note(uint32_t k, const char* a, uint64_t n, const char* b, Out& o) {   // no snprintf: also in a signal handler on a small stack
    char d[20]; size_t at = sizeof d; do d[--at] = static_cast<char>('0' + n % 10); while (n /= 10);
    o.n = 0; o.text(a, strlen(a), Lf); if (*b) { o.text(d + at, sizeof d - at, Lf); o.text(b, strlen(b), Lf); } o.end(g.sink[k].end == Raw ? Lf : g.sink[k].end); raw_write(k, o.b, o.n);
}
inline void tell_dropped(bool disk, Out& o) {                              // counted per file, so the number in each file is exact
    for (uint32_t k = 0; k < kSinks; ++k) if (g.sink[k].disk == disk) {
        const uint64_t d = g.dropped_of[k].load(); uint64_t was = g.told[k].load(); if (d <= was) continue;   // <: another flush told more in between
        note(k, "log: ", d - was, " lines dropped here, the ring was full", o); g.told[k].compare_exchange_strong(was, d);
    }
}
struct Wait { uint64_t to, since; };                                       // slots below `to` were reserved before `since`
inline bool step(Out& o, Wait& w) {                                        // the writer thread: one batch; false = nothing to do
    const uint64_t at = g.tail.load(std::memory_order_acquire); const uint32_t n = ready(at);
    if (n) { if (emit(at, n, true, o)) written_to(at + n); return true; }
    const uint64_t head = g.head.load(); if (at >= head) { tell_dropped(true, o); return false; }
    // reserved, but its thread did not finish (stopped or ended in the middle): wait a moment, then leave the slot out, and with it all others that are as old
    if (at >= w.to) { w.since = now_us(); w.to = head; return false; }
    if (now_us() - w.since < 1000000) return false;
    ++g.broken; written_to(at + 1); return true;
}
[[noreturn]] inline void writer() {
    Wait w{};
    for (;;) {
        for (uint32_t free = 0; g.owner.compare_exchange_strong(free, 1u); free = 0) {
            const bool more = step(g_out[0], w); uint32_t mine = 1; g.owner.compare_exchange_strong(mine, 0u);
            if (!more) break; if (g.want.load()) nap(50);                  // a flush waits: without a gap it would never get in while there is much to write
        }
        nap(10);
    }
}
// The console and pipes: behind the files, never in front of them. It holds no slot: when it is a whole ring behind (nobody reads), it goes on with the newest lines.
[[noreturn]] inline void shower() {
    Out& o = g_out[1];
    for (;;) {
        const uint64_t at = g.shown.load(); if (at >= g.tail.load()) { tell_dropped(false, o); nap(10); continue; }
        const uint32_t n = ready(at); if (n && emit(at, n, false, o)) { g.shown = at + n; continue; }
        if (g.head.load() <= at + kSlots) { g.shown = at + 1; continue; }  // a slot the writer left out
        g.shown = g.tail.load(); for (uint32_t k = 0; k < kSinks; ++k) if (g.sink[k].handle.load() && !g.sink[k].disk) note(k, "log: lines are missing here, nobody read this output for too long", 0, "", o);
    }
}
// The caller writes everything that is in the ring into the files. No lock, no allocation: for STOP, a crash (also in a signal handler) and the end of the program.
// Then the console thread gets the time it needs, as long as it moves: a console or a pipe can hang for ever, so the caller never writes there itself.
inline void flush(uint32_t ms = 2000) {
    if (!g.started.load()) return;
    const uint32_t me = g.token.fetch_add(1) | 0x80000000u; uint64_t t0 = now_us(), tail = 0; uint32_t who = 0; ++g.want;
    for (uint32_t free = 0; !g.owner.compare_exchange_strong(free, me); free = 0) {   // `ms` without a step forward of the same owner. One takes over, the others (8 threads that crash at once) wait for that one
        if (const uint64_t t = g.tail.load(); free != who || t != tail) { who = free; tail = t; t0 = now_us(); }
        else if (now_us() - t0 > uint64_t(ms) * 1000 && g.owner.compare_exchange_strong(free, me)) break;
        nap(1);
    }
    --g.want; uint32_t b = 0; while (b < kFlushes && (g.busy.fetch_or(1u << b) & (1u << b))) ++b;
    const uint64_t to = g.head.load(), t1 = now_us();
    if (b < kFlushes) {                                                    // else four flushes hang in the disk already
        Out& o = g_out[2 + b];
        for (uint64_t at = g.tail.load(); at < to;) {
            const uint64_t t = g.tail.load(); if (t > at) { at = t; continue; }   // somebody else wrote them
            const uint32_t n = ready(at);
            if (n) { if (!emit(at, n, true, o)) continue; at += n; }
            else if (now_us() - t1 < 200000) { nap(1); continue; }         // all of them were reserved before t1
            else { ++g.broken; ++at; }
            written_to(at);
        }
        if (g.owner.load() == me) tell_dropped(true, o);
        g.busy.fetch_and(~(1u << b));
    }
    uint32_t mine = me; g.owner.compare_exchange_strong(mine, 0u);
    if (g.shower.load()) for (uint64_t last = g.shown.load(), t2 = now_us(), t = t2; last < to && now_us() - t2 < uint64_t(ms) * 1000 && now_us() - t < 500000; nap(1)) if (const uint64_t s = g.shown.load(); s != last) { last = s; t = now_us(); }
}
#ifdef _WIN32
inline void crash_flush() { __try { flush(2000); } __except (EXCEPTION_EXECUTE_HANDLER) { flush(0); } }   // a fault inside the flush itself: once more, at once, with another buffer
inline LONG WINAPI on_unhandled(EXCEPTION_POINTERS* p) { crash_flush(); return g.old_filter ? g.old_filter(p) : EXCEPTION_CONTINUE_SEARCH; }
inline DWORD WINAPI writer_(void*) { writer(); }
inline DWORD WINAPI shower_(void*) { shower(); }
inline void thread(LPTHREAD_START_ROUTINE fn) { if (const HANDLE h = CreateThread(nullptr, 0x20000, fn, nullptr, STACK_SIZE_PARAM_IS_A_RESERVATION, nullptr)) { SetThreadPriority(h, THREAD_PRIORITY_LOWEST); CloseHandle(h); } else fprintf(stderr, "log writer: NO THREAD, error %lu: lines are written at the end only\n", GetLastError()); }
inline void on_abort(int) { flush(2000); std::signal(SIGABRT, SIG_DFL); }   // abort() goes on and ends the program
#else
inline thread_local volatile sig_atomic_t t_faults;
inline void on_signal(int sig) { const int n = t_faults; t_faults = n + 1; if (n < 2) flush(n ? 0 : 2000);   // a fault inside the flush itself (SA_NODEFER lets it in): once more, at once, with another buffer
    struct sigaction a{}; a.sa_handler = SIG_DFL; sigaction(sig, &a, nullptr); if (sig == SIGABRT) raise(sig); }   // a fault: the instruction runs again and ends the program
inline void* writer_(void*) { setpriority(PRIO_PROCESS, static_cast<id_t>(syscall(SYS_gettid)), 10); writer(); }
inline void* shower_(void*) { setpriority(PRIO_PROCESS, static_cast<id_t>(syscall(SYS_gettid)), 10); shower(); }
inline void thread(void* (*fn)(void*)) {
    sigset_t most, old; sigfillset(&most); for (const int s : {SIGABRT, SIGSEGV, SIGBUS, SIGFPE, SIGILL}) sigdelset(&most, s);   // no signal of the game, but a fault of its own reaches the handler
    pthread_sigmask(SIG_SETMASK, &most, &old); pthread_attr_t at; pthread_attr_init(&at); pthread_attr_setdetachstate(&at, PTHREAD_CREATE_DETACHED); pthread_attr_setstacksize(&at, 0x20000);
    pthread_t t; if (pthread_create(&t, &at, fn, nullptr)) { pthread_attr_setstacksize(&at, 0x800000); if (const int e = pthread_create(&t, &at, fn, nullptr)) fprintf(stderr, "log writer: NO THREAD, error %d: lines are written at the end only\n", e); }   // much static thread memory (the game: 408 KB) does not fit into 128 KB
    pthread_attr_destroy(&at); pthread_sigmask(SIG_SETMASK, &old, nullptr);
}
#endif
inline void at_exit() { flush(2000); }
inline void start() {                                                      // with the first file, never in a frame
    if (g.started.exchange(1)) return;
    std::atexit(at_exit);
#ifdef _WIN32
    g.old_filter = SetUnhandledExceptionFilter(on_unhandled); std::signal(SIGABRT, on_abort);
#else
    for (const int s : {SIGABRT, SIGSEGV, SIGBUS, SIGFPE, SIGILL}) { struct sigaction was{}; if (sigaction(s, nullptr, &was) || (was.sa_flags & SA_SIGINFO) || was.sa_handler != SIG_DFL) continue; struct sigaction a{}; a.sa_handler = on_signal; a.sa_flags = SA_ONSTACK | SA_NODEFER; sigaction(s, &a, nullptr); }
#endif
    thread(writer_);
}
inline uint32_t add_file(FILE* f, const char* name, End end) {             // opened by the caller, stays open; 0 = no such file (put with 0 does nothing)
    if (!f) return 0;
    uint32_t k = 0; while (k < kSinks && !(g.sink[k].name && !strcmp(g.sink[k].name, name))) ++k;   // opened again (each reset of the renderer): the same place, there are only 16
    if (k == kSinks) k = g.sinks.fetch_add(1);
    if (k >= kSinks) { fprintf(stderr, "log writer: no place for %s\n", name); return 0; } Sink& s = g.sink[k]; s.end = end; s.name = name; std::fflush(f);   // frame-io-ok: at start
#ifdef _WIN32
    const intptr_t h = _get_osfhandle(_fileno(f)); if (h == -1 || h == -2) return 0; s.disk = GetFileType(reinterpret_cast<HANDLE>(h)) == FILE_TYPE_DISK;
#else
    const intptr_t h = fileno(f); struct stat st; if (h < 0 || fstat(static_cast<int>(h), &st)) return 0; s.disk = S_ISREG(st.st_mode);
#endif
    s.handle.store(h + 1, std::memory_order_release); start();
    if (!s.disk && !g.shower.exchange(1)) { g.shown = g.tail.load(); thread(shower_); }
    return 1u << k;
}
inline void close_file(uint32_t mask) { flush(2000); for (uint32_t k = 0; k < kSinks; ++k) if (mask & (1u << k)) g.sink[k].handle = 0; flush(2000); }   // before fclose, not in a frame. The second flush: no write with the old handle runs any more
inline uint32_t console() { static const uint32_t s = add_file(stdout, "stdout", kText64); return s; }

inline bool put(uint32_t mask, const char* p, size_t len) {
    if (!mask) return true;
    if (len > kMaxLine) len = kMaxLine;
    const uint32_t n = len ? static_cast<uint32_t>((len + kText - 1) / kText) : 1u; uint64_t at;
    for (;;) {                                                             // tail first: a head older than the tail would look like a full ring
        const uint64_t tail = g.tail.load(std::memory_order_acquire); at = g.head.load(std::memory_order_relaxed);
        if (at + n - tail > kSlots) {
            if (g.tail.load() != tail) continue;                           // this thread was away for a moment, the ring is not full
            for (uint32_t k = 0; k < kSinks; ++k) if (mask & (1u << k)) ++g.dropped_of[k];
            ++g.dropped; return false;
        }
        if (g.head.compare_exchange_weak(at, at + n, std::memory_order_acq_rel, std::memory_order_relaxed)) break;
    }
    for (uint32_t i = n; i--;) {                                           // the last part first: when the first one is ready, the line is whole
        if (g.tail.load(std::memory_order_acquire) > at) return false;     // stopped here for so long that the line was given up: the slots may belong to others
        Slot& s = g.slot[(at + i) & (kSlots - 1)]; const size_t o = size_t(i) * kText, m = len - o < kText ? len - o : kText;
        s.sinks = mask; s.len = static_cast<uint16_t>(m); s.more = static_cast<uint8_t>(n - 1 - i); s.first = i == 0; memcpy(s.text, p + o, m);
        s.seq.store(at + i + 1, std::memory_order_release);
    }
    ++g.lines; const uint64_t fill = at + n - g.tail.load(std::memory_order_relaxed); if (fill <= kSlots && fill > g.most.load(std::memory_order_relaxed)) g.most = fill;
    return true;
}
#if defined(__GNUC__)
__attribute__((format(printf, 2, 3)))
#endif
inline bool print(uint32_t mask, const char* f, ...) {
    if (!mask) return true;
    char b[4200]; va_list a; va_start(a, f); const int n = vsnprintf(b, sizeof b, f, a); va_end(a);   // glog: 4096 + the time
    return put(mask, b, n < 0 ? 0 : n < static_cast<int>(sizeof b) ? static_cast<size_t>(n) : sizeof b - 1);
}
inline int summary(char* b, size_t size) {                                 // one line for the end of the log; tools/checks/frame_io_check.py log reads it
    const uint32_t k = g.longest_sink.load();
    return snprintf(b, size, "log writer: %llu lines, %llu dropped, %llu broken, ring at most %llu of %u slots, longest write %.1f ms (%u bytes, %s), %u writes over 50 ms",
                    static_cast<unsigned long long>(g.lines.load()), static_cast<unsigned long long>(g.dropped.load()), static_cast<unsigned long long>(g.broken.load()), static_cast<unsigned long long>(g.most.load()), kSlots,
                    g.longest_us.load() / 1000.0, g.longest_bytes.load(), k < kSinks ? g.sink[k].name ? g.sink[k].name : "" : "", g.slow.load());
}
}
#ifdef _WIN32
#pragma bss_seg(pop, alog)
#pragma data_seg(pop, alog)
#endif
