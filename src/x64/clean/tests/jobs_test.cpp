// jobs_test [helpers] [1 = chained waking] [N = a Nth of the rounds, no cost table: for -fsanitize=thread] : every index once, same bytes as the plain loop, calls from inside and from a second thread; then what a fork costs
#define NOMINMAX
#include "../jobs.h"
#include "../perf_threads.h"
#include <windows.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>
#include <vector>
#include <algorithm>
#include <atomic>
static double now() { LARGE_INTEGER f, t; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&t); return t.QuadPart * 1e6 / f.QuadPart; }
static float heavy(int i, int rounds) { float v = i * 0.37f; for (int k = 0; k < rounds; ++k) v = std::sqrt(v * v + 1.5f) * 0.97f; return v; }
int main(int argc, char** argv) {
    const int n = argc > 1 ? atoi(argv[1]) : 6; int bad = 0;
    perf::threads = argc > 2 ? atoi(argv[2]) : 0;                        // 1 = chained waking, as with [perf] threads=1
    const int part = argc > 3 ? std::max(1, atoi(argv[3])) : 1;
    jobs::start(n); printf("helpers %d, chained waking %s\n", jobs::helpers(), perf::chained() ? "on" : "off");
    for (int round = 0; round < 200000 / part; ++round) {
        const int count = 2 + (round * 7919) % 300, grain = 1 + round % 5; std::vector<std::atomic<int>> hit(count);
        jobs::each(count, grain, [&](int i) { hit[i].fetch_add(1, std::memory_order_relaxed); });
        for (auto& h : hit) bad += h != 1;
        if (round % (part > 1 ? 50 : 5000) == 0) Sleep(1);                                  // the helpers lie down
    }
    printf("every index once: %s\n", bad ? "NO" : "yes");
    std::atomic<int> sum = 0; std::thread other([&] { for (int r = 0; r < 20000 / part; ++r) jobs::each(50, 1, [&](int) { sum++; }); });
    for (int r = 0; r < 20000 / part; ++r) jobs::each(50, 1, [&](int i) { if (i == 7) jobs::each(5, 1, [&](int) { sum++; }); else sum++; });
    other.join(); bad += sum != 20000 / part * (50 + 49 + 5); printf("two threads and nested: %d\n", sum.load());
    static std::atomic<int> slow, held; const auto hang = [](void*, int from, int) { if (from == 0 && slow.exchange(0)) { held = 1; Sleep(400); held = 0; } };   // a helper that hangs for 0.4 s: nobody waits longer than the limit, then all is as before
    int lates = 0, refused = 0; double longest = 0;
    for (int r = 0; r < 12; ++r) {
        slow = 1; if (!jobs::open(1, 1, hang, nullptr)) { ++bad; break; } const double t0 = now(); while (!held && now() - t0 < 1e5) Sleep(0);
        const double t = now(); if (!jobs::close_in_time()) ++lates; longest = std::max(longest, now() - t);
        if (jobs::open(1, 1, hang, nullptr)) jobs::close(); else ++refused; while (held) Sleep(1); Sleep(5);
    }
    bad += lates != 12 || refused != 12 || longest > 2e5; printf("late helper: %d of 12 left behind, %d times refused meanwhile, longest wait %.0f ms\n", lates, refused, longest / 1000);
    if (part == 1) for (int rounds : {20, 100, 500, 2000}) for (int count : {8, 64, 400}) {
        std::vector<float> a(count), b(count); double plain = 1e9, spread = 1e9, cold = 0;
        for (int r = 0; r < 300; ++r) {
            double t = now(); for (int i = 0; i < count; ++i) a[i] = heavy(i, rounds); plain = std::min(plain, now() - t);
            t = now(); jobs::each(count, std::max(1, count / 64), [&](int i) { b[i] = heavy(i, rounds); }); spread = std::min(spread, now() - t); bad += memcmp(a.data(), b.data(), count * 4) != 0;
        }
        for (int r = 0; r < 30; ++r) { Sleep(3); const double t = now(); jobs::each(count, std::max(1, count / 64), [&](int i) { b[i] = heavy(i, rounds); }); cold += now() - t; }
        printf("%4d pieces: plain %8.1f us, spread %7.1f us (x%.1f), helpers asleep before it %7.1f us\n", count, plain, spread, plain / spread, cold / 30);
    }
    printf("%s\n", bad ? "FAULT" : "ALL EQUAL"); return bad != 0;
}
