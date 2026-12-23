// handoff_bench.cpp - what it costs to give one round of frame work to other threads and wait for it (offline, no game).
// Four ways, same work: the exe's job pool (a start event and a done event per worker, WaitForMultipleObjects), the own frame pool
// (frame::Queue, clean/own/shared/frame_queue.h, on since B20), the jobs pool (clean/jobs.h, used by short_many and [perf] threads=1)
// and std::async (one task per job). Printed: median us per round over 9 blocks, and the overhead = round - work / threads.
// Build (x64 MSVC environment, from the repo root):
// Run: handoff_bench [helpers] [1 = chained waking]
//   cl /nologo /std:c++20 /EHsc /O2 /Isrc/x64/clean tools/perf/handoff_bench.cpp src/x64/clean/jobs.cpp /Feout/job/handoff_bench.exe
#define NOMINMAX
#include <windows.h>
#include "own/shared/frame_queue.h"
#include "jobs.h"
#include "perf_threads.h"
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <future>
#include <thread>
#include <vector>

static long long g_freq;
static double now() { LARGE_INTEGER t; QueryPerformanceCounter(&t); return t.QuadPart * 1e6 / g_freq; }
static void burn(double us) { const double end = now() + us; while (now() < end) _mm_pause(); }
static std::atomic<int> g_done;
static double g_workUs;
static void job(int) { if (g_workUs > 0) burn(g_workUs); g_done.fetch_add(1, std::memory_order_relaxed); }

// ---- the exe's way: per worker a start event and a done event; the caller sets all starts, does its share, waits for all dones
struct Events {
    int n; std::vector<HANDLE> start, done; std::vector<std::thread> threads; std::atomic<bool> ending{}; std::atomic<int> next{}; int count = 0;
    explicit Events(int workers) : n(workers) {
        for (int i = 0; i < n; ++i) { start.push_back(CreateEventW(nullptr, FALSE, FALSE, nullptr)); done.push_back(CreateEventW(nullptr, FALSE, FALSE, nullptr)); }
        for (int i = 0; i < n; ++i) threads.emplace_back([this, i] { for (;;) { WaitForSingleObject(start[i], INFINITE); if (ending) return; take(); SetEvent(done[i]); } });
    }
    void take() { for (int j; (j = next.fetch_add(1)) < count;) job(j); }
    void run(int jobs) { count = jobs; next = 0; for (int i = 0; i < n; ++i) SetEvent(start[i]); take(); WaitForMultipleObjects(n, done.data(), TRUE, INFINITE); }
    ~Events() { ending = true; for (int i = 0; i < n; ++i) SetEvent(start[i]); for (auto& t : threads) t.join(); for (int i = 0; i < n; ++i) { CloseHandle(start[i]); CloseHandle(done[i]); } }
};
// ---- the own frame pool
struct Own {
    frame::Queue queue; std::vector<std::thread> threads; int n;
    explicit Own(int workers) : n(workers) { for (int i = 0; i < n; ++i) threads.emplace_back([this] { queue.work([](int j) { job(j); }); }); }
    void run(int jobs) { queue.run(jobs, n, [](int j) { job(j); }); }
    ~Own() { queue.stop(); for (auto& t : threads) t.join(); }
};

static double g_gapUs;                                                    // > 0: the caller works so long between rounds (not counted): the helpers have lain down, as between the rounds of a frame
template <class Round> double median_us(Round&& round, int jobs, int rounds) {
    double block[9];
    for (double& b : block) {
        double sum = 0;
        for (int r = 0; r < rounds; ++r) {
            if (g_gapUs > 0) burn(g_gapUs);
            const double t = now();
            g_done = 0; round(jobs);
            sum += now() - t;
            if (g_done.load() != jobs) { printf("LOST JOBS %d of %d\n", g_done.load(), jobs); std::exit(1); }
        }
        b = sum / rounds;
    }
    std::sort(block, block + 9);
    return block[4];
}
int main(int argc, char** argv) {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    LARGE_INTEGER f; QueryPerformanceFrequency(&f); g_freq = f.QuadPart;
    const int cores = static_cast<int>(std::thread::hardware_concurrency());
    const int workers = argc > 1 ? atoi(argv[1]) : std::clamp(cores - 2, 1, 7);
    perf::threads = argc > 2 ? atoi(argv[2]) : 0;                           // 1 = chained waking ([perf] threads=1) in own_queue and jobs.h
    jobs::start(workers);
    printf("cores %d, helpers %d (+ the caller), chained waking %s\n", cores, workers, perf::chained() ? "on" : "off");
    printf("%-8s %6s %8s | %10s %10s %10s %10s | overhead us a round (round - work/threads)\n", "work_us", "jobs", "serial", "events", "own_queue", "jobs.h", "async");
    Events ev(workers); Own own(workers);
    const double works[] = {0, 2, 20, 100};
    const int counts[] = {1, 8, 64, 512};
    for (double gap : {0.0, 500.0})
    for (double w : works)
        for (int c : counts) {
            g_workUs = w; g_gapUs = gap;
            if (gap > 0 && (c > 64 || w > 20)) continue;
            const int rounds = w >= 100 ? 20 : w >= 20 ? 100 : 400;
            const double serial = median_us([](int n) { for (int j = 0; j < n; ++j) job(j); }, c, rounds);
            const double e = median_us([&](int n) { ev.run(n); }, c, rounds);
            const double o = median_us([&](int n) { own.run(n); }, c, rounds);
            const double jb = median_us([](int n) { jobs::each(n, 1, [](int j) { job(j); }); }, c, rounds);
            const double a = c > 64 && w >= 20 ? -1 : median_us([](int n) { std::vector<std::future<void>> fs; fs.reserve(n); for (int j = 0; j < n; ++j) fs.push_back(std::async(std::launch::async, job, j)); for (auto& x : fs) x.get(); }, c, std::max(10, rounds / 10));
            const double ideal = w * c / std::min(c, workers + 1);
            printf("%s%-8.0f %6d %8.2f | %10.2f %10.2f %10.2f %10.2f | %8.2f %8.2f %8.2f %8.2f\n", gap > 0 ? "gap500 " : "", w, c, serial, e, o, jb, a, e - ideal, o - ideal, jb - ideal, a < 0 ? -1 : a - ideal);
        }
    return 0;
}
