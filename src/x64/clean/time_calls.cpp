// time_calls.cpp - time of chosen functions of the game, whoever runs them now (the translation or our C++): file boot\time_calls.txt beside the program, one address (hex) a line, 96 at most.
// Every 600 calls of the first one the log gets, for each: calls, ms with everything below it, ms without the other listed ones. Only the thread that calls the first one counts. No file = nothing happens.
#include "clean.h"
#include <intrin.h>
#include <cstdio>
#include <share.h>
#include <utility>
#define NOMINMAX
#include <windows.h>
namespace x32 {
namespace {
constexpr int kMost = 96;
struct Timed { u32 va; Fn fn; u64 calls, all, inner; } g_timed[kMost]; int g_count; DWORD g_thread; u64* g_inner; u64 g_from;
void say() {
    static LARGE_INTEGER f, before; LARGE_INTEGER now; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&now); const u64 t = __rdtsc();
    if (before.QuadPart) { const double perMs = double(t - g_from) / (double(now.QuadPart - before.QuadPart) * 1000 / f.QuadPart), n = (double)g_timed[0].calls; glog("time of calls, a frame (%.0f frames, %.2f ms each):", n, (t - g_from) / perMs / n);
        for (int i = 0; i < g_count; ++i) { const Timed& k = g_timed[i]; if (k.calls) glog("  %08X %8.1f calls %8.3f ms, alone %8.3f ms", k.va, k.calls / n, k.all / perMs / n, (k.all - k.inner) / perMs / n); } }
    for (int i = 0; i < g_count; ++i) g_timed[i].calls = g_timed[i].all = g_timed[i].inner = 0; before = now; g_from = t;
}
template <int N> void timed(Cpu& c) {
    Timed& k = g_timed[N]; const DWORD me = GetCurrentThreadId(); if (N == 0) { if (k.calls >= 600 || !g_thread || g_thread != me) { g_thread = me; say(); } } else if (me != g_thread) { k.fn(c); return; }
    u64 inner = 0, *const outer = g_inner; g_inner = &inner; const u64 t = __rdtsc(); k.fn(c); const u64 d = __rdtsc() - t; g_inner = outer; if (outer) *outer += d; ++k.calls; k.all += d; k.inner += inner;
}
template <int... N> constexpr Fn thunk(int i, std::integer_sequence<int, N...>) { constexpr Fn f[] = {&timed<N>...}; return f[i]; }
}
void time_calls_install() {
    FILE* f = _fsopen("boot\\time_calls.txt", "r", 0x40); if (!f) return; u32 va;
    while (g_count < kMost && fscanf_s(f, "%x", &va) == 1) { const Fn old = wrap_fn(va, thunk(g_count, std::make_integer_sequence<int, kMost>{})); if (!old) { glog("time of calls: no function %08X", va); continue; } g_timed[g_count++] = {va, old}; }
    fclose(f); glog("time of calls: %d functions", g_count);
}
}
