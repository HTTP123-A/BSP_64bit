// jobs.cpp - see jobs.h. One piece of work at a time; a call from inside a piece of work, or from a second thread at the same moment, runs as a plain loop.
#include "jobs.h"
#include "perf_threads.h"
#define NOMINMAX
#include <windows.h>
#include <intrin.h>
#include <algorithm>
#include <atomic>
#pragma comment(lib, "synchronization.lib")
namespace jobs {
namespace {
struct Piece { void (*work)(void*, int, int); void* what; int count, grain; unsigned control; };
Piece g_piece;
int g_helpers;
alignas(64) std::atomic<unsigned> g_number;                               // of the piece of work; odd while it is being written down
alignas(64) std::atomic<int> g_next;                                      // first index nobody has taken
alignas(64) std::atomic<int> g_inside;                                    // helpers that may still touch the piece
alignas(64) std::atomic<bool> g_busy;
std::atomic<int> g_asleep;
std::atomic<int> g_toWake;                                                // [perf] threads=1: helpers still to be woken by helpers in this piece
thread_local bool t_helper;
constexpr unsigned long long kAwake = 600000;                             // clock ticks (about 150 - 200 us) a helper looks for work before it lies down: the batches of one picture follow each other faster

void take(const Piece& p) {
    for (int from; (from = g_next.fetch_add(p.grain, std::memory_order_relaxed)) < p.count;) p.work(p.what, from, std::min(from + p.grain, p.count));
}
DWORD WINAPI helper(void*) {
    t_helper = true;
    unsigned seen = 0;
    for (;;) {
        for (unsigned long long from = __rdtsc(); g_number.load(std::memory_order_acquire) == seen;) {
            if (__rdtsc() - from < kAwake) { _mm_pause(); continue; }
            g_asleep.fetch_add(1);
            unsigned same = seen;
            if (g_number.load() == seen) WaitOnAddress(&g_number, &same, sizeof same, INFINITE);
            g_asleep.fetch_sub(1);
            from = __rdtsc();
        }
        seen = g_number.load(std::memory_order_acquire);
        g_inside.fetch_add(1);                                            // seq_cst, with the check behind it: run() either sees us inside or we see that the piece is closed
        if (g_next.load() < 0x40000000) {
            if (perf::chained() && g_toWake.load(std::memory_order_relaxed) > 0 && g_asleep.load() && g_next.load() + g_piece.grain < g_piece.count && g_toWake.fetch_sub(1) > 0)
                WakeByAddressSingle(&g_number);                           // the next sleeper: the caller paid for one wake only
            _mm_setcsr(g_piece.control); take(g_piece);
        }
        g_inside.fetch_sub(1, std::memory_order_release);
    }
}
}  // namespace

int helpers() { return g_helpers; }
void start(int helpers) {
    if (g_helpers || helpers <= 0) return;
    g_next = 0x40000000;                                                  // closed
    for (int i = 0; i < std::min(helpers, 15); ++i) {
        const HANDLE h = CreateThread(nullptr, 256 << 10, helper, nullptr, STACK_SIZE_PARAM_IS_A_RESERVATION, nullptr);
        if (!h) break;
        SetThreadDescription(h, L"jobs");
        CloseHandle(h);
        ++g_helpers;
    }
}
static bool all_left(int ms) {                                            // a helper that woke late looks at a closed piece and leaves
    if (g_inside.load() == 0) return true;
    for (const unsigned long long from = GetTickCount64(); g_inside.load() != 0; _mm_pause()) if (GetTickCount64() - from > static_cast<unsigned long long>(ms)) return false;
    return true;
}
static std::atomic<bool> g_late;                                          // close_in_time() went without a helper; g_busy stays true meanwhile
bool open(int count, int grain, void (*work)(void*, int, int), void* what) {
    if (!g_helpers || t_helper) return false;
    if (g_late.load()) { if (g_inside.load() != 0) return false; g_late.store(false); g_busy.store(false, std::memory_order_release); }
    if (g_busy.exchange(true, std::memory_order_acquire)) return false;
    if (!all_left(WAIT_MS)) { g_busy.store(false, std::memory_order_release); return false; }
    g_piece = {work, what, count, std::max(grain, 1), _mm_getcsr()};
    g_next.store(0);
    const int parts = (count + g_piece.grain - 1) / g_piece.grain;
    g_toWake.store(std::min(parts, g_helpers) - 1);
    g_number.fetch_add(1);
    if (g_asleep.load()) { if (!perf::chained()) WakeByAddressAll(&g_number); else if (parts > 0) WakeByAddressSingle(&g_number); }
    return true;
}
void close() {
    g_next.store(0x40000000);                                             // whoever comes now finds nothing
    while (g_inside.load() != 0) _mm_pause();
    g_busy.store(false, std::memory_order_release);
}
bool close_in_time() {
    g_next.store(0x40000000);
    if (!all_left(WAIT_MS)) { g_late.store(true); return false; }
    g_busy.store(false, std::memory_order_release);
    return true;
}
void run(int count, int grain, void (*work)(void*, int, int), void* what) {
    if (!open(count, grain, work, what)) { work(what, 0, count); return; }
    take(g_piece);
    close();
}
}  // namespace jobs
