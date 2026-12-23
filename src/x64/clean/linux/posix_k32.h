// posix_k32.h - the Win32 kernel32 calls the Linux host still reaches in a served frame, done with Linux itself (plan step P1,
// MOD\agents\sub\linux_native\PLAN.md section 0 "Exe code still called on the Linux host path"):
//   EnterCriticalSection / LeaveCriticalSection / TryEnter / Initialize / Delete : a recursive lock inside the guest's 24 bytes, the same layout and
//       rules as the Windows player (src/x64/imports/imp_kernel32.cpp G_CS): owner = thread id (0 = free), rec = depth, waiters sleep on a futex
//       on the owner word (WaitOnAddress there). Zeroed memory is a free lock.
//   GetCurrentThreadId / GetCurrentProcessId : gettid() / getpid()
//   GetSystemTimeAsFileTime : clock_gettime(CLOCK_REALTIME) as 100 ns ticks since 1601-01-01 (FILETIME)
//   Interlocked* : real atomics on the guest word (sequentially consistent, like the x86 lock prefix)
// Before this (21.12) the oracle runtime answered them (fn_ora rt.cpp import()): locks did nothing, the thread id was always 0x1234, the clock was a
// counter that moved 100 us a call, the interlocked calls were plain reads and writes. Right for one thread; wrong as soon as a second one runs.
// Header only, no guest runtime: posix_k32_test.cpp tests it alone (native_player/native.mk posix_k32_test), bsp_linux_sim.cpp (posiximports)
// puts it behind the game's import table. POSIX_K32_PLANT=cs_noop: a fault put in on purpose (the lock does nothing, as the oracle's did);
// the unit test must FAIL then.
#pragma once
#include <atomic>
#include <cerrno>
#include <climits>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <linux/futex.h>
#include <sys/syscall.h>
#include <unistd.h>

namespace posixk32 {
struct Cs { uint32_t debug; int32_t lock; int32_t rec; int32_t owner; int32_t waiters; uint32_t spin; };   // RTL_CRITICAL_SECTION, 32-bit
static_assert(sizeof(Cs) == 24, "the guest's CRITICAL_SECTION is 24 bytes");

inline uint32_t threadId() { static thread_local uint32_t id = static_cast<uint32_t>(syscall(SYS_gettid)); return id; }
inline uint32_t processId() { return static_cast<uint32_t>(getpid()); }
inline bool plantNoop() { static const bool on = [] { const char* p = std::getenv("POSIX_K32_PLANT"); return p && std::strcmp(p, "cs_noop") == 0; }(); return on; }

inline std::atomic_ref<int32_t> word(int32_t& w) { return std::atomic_ref<int32_t>(w); }
inline int64_t futex(int32_t* at, int op, int32_t value, const timespec* timeout) { return syscall(SYS_futex, at, op, value, timeout, nullptr, 0); }

// stuck: told once per lock when a waiter has slept more than a second in a row (a lock left held, e.g. taken by a thread of the snapshot
// that does not run here): the caller logs it
using StuckFn = void (*)(const Cs*, int32_t owner);
inline StuckFn& onStuck() { static StuckFn f = nullptr; return f; }

inline void csInit(Cs* s, uint32_t spin) { s->debug = 0xFFFFFFFFu; s->lock = -1; s->rec = 0; word(s->owner).store(0); s->waiters = 0; s->spin = spin; }
inline void csDelete(Cs* s) { std::memset(s, 0, sizeof *s); }
inline bool csTry(Cs* s, int32_t me) {
    if (plantNoop()) return true;
    if (word(s->owner).load(std::memory_order_relaxed) == me) { ++s->rec; return true; }
    int32_t free = 0;
    if (!word(s->owner).compare_exchange_strong(free, me, std::memory_order_acquire)) return false;
    s->rec = 1; s->lock = -2; return true;
}
inline void csEnter(Cs* s) {
    const int32_t me = static_cast<int32_t>(threadId());
    if (csTry(s, me)) return;
    for (int k = 0; k < 200; ++k) { if (!word(s->owner).load(std::memory_order_relaxed) && csTry(s, me)) return; __builtin_ia32_pause(); }
    word(s->waiters).fetch_add(1);
    int slept = 0; bool told = false;
    for (;;) {
        if (csTry(s, me)) break;
        const int32_t v = word(s->owner).load();
        if (!v) continue;
        const timespec t{0, 100000000};                                    // 0.1 s: a missed wake costs at most this
        if (futex(&s->owner, FUTEX_WAIT_PRIVATE, v, &t) == -1 && errno == ETIMEDOUT) {
            if (++slept >= 10 && !told) { told = true; if (onStuck()) onStuck()(s, v); }
        } else slept = 0;
    }
    word(s->waiters).fetch_sub(1);
}
inline void csLeave(Cs* s) {
    if (plantNoop()) return;
    if (s->rec > 1) { --s->rec; return; }
    s->rec = 0; s->lock = -1;
    word(s->owner).store(0, std::memory_order_release);
    if (word(s->waiters).load()) futex(&s->owner, FUTEX_WAKE_PRIVATE, 1, nullptr);
}

// FILETIME: 100 ns ticks since 1601-01-01 UTC; the Unix epoch is 11644473600 s later
inline uint64_t fileTimeNow() {
    timespec t; clock_gettime(CLOCK_REALTIME, &t);
    return (static_cast<uint64_t>(t.tv_sec) + 11644473600ull) * 10000000ull + static_cast<uint64_t>(t.tv_nsec) / 100;
}

inline int32_t increment(int32_t* p) { return word(*p).fetch_add(1) + 1; }
inline int32_t decrement(int32_t* p) { return word(*p).fetch_sub(1) - 1; }
inline int32_t exchange(int32_t* p, int32_t v) { return word(*p).exchange(v); }
inline int32_t exchangeAdd(int32_t* p, int32_t v) { return word(*p).fetch_add(v); }
inline int32_t compareExchange(int32_t* p, int32_t v, int32_t comparand) { word(*p).compare_exchange_strong(comparand, v); return comparand; }
}  // namespace posixk32
