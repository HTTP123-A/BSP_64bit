#define NOMINMAX
#include <windows.h>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include "muzzle_blast.h"
#include "aa_rules.h"

using fx::blast::Pool;
static int sizes[10];
static volatile int observed;

static unsigned long long cpuTicks() {
    FILETIME start, end, kernel, user;
    if (!GetThreadTimes(GetCurrentThread(), &start, &end, &kernel, &user)) std::abort();
    return (static_cast<unsigned long long>(kernel.dwHighDateTime) << 32) + kernel.dwLowDateTime
         + (static_cast<unsigned long long>(user.dwHighDateTime) << 32) + user.dwLowDateTime;
}

static unsigned long long cycles() {
    ULONG64 value;
    if (!QueryThreadCycleTime(GetCurrentThread(), &value)) std::abort();
    return value;
}

struct Run {
    Pool pool;
    int emitted = 0, particles = 0, last = 0;
    const char* name = "Shell 127 mm";
    __declspec(noinline) void salvo(int level, float now, int guns) {
        emitted = particles = 0;
        for (int i = 0; i < guns; ++i)
            pool.shot(level, now, this, aafire::calibreOf(name), float(i), 12, 2, .8f, 0, .6f,
                [](float, float) { return 0.f; },
                [&](int id, float x, float y, float z, float dx, float dz) {
                    if (id < 1150 || id > 1159 || !(x > 0 && z > 2 && y == 0 && dx > dz)) std::abort();
                    last = id;
                    particles += sizes[id - 1150];
                    ++emitted;
                });
        observed = particles;
    }
};

int main(int argc, char** argv) {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    if (argc != 11) return 1;
    for (int i = 0; i < 10; ++i) sizes[i] = std::atoi(argv[i+1]);
    Run run;
    auto& mm = run.pool.calibres[&run];
    mm = 460;
    float stock[9];
    std::memcpy(stock, run.pool.starts, sizeof stock);
    run.salvo(fx::blast::quality(0), 0, 189);
    if (run.pool.count || std::memcmp(stock, run.pool.starts, sizeof stock)) return 2;
    if (run.emitted) return 2;
    mm = 126.99f;
    run.salvo(2, 1, 1);
    if (run.emitted) return 3;
    LARGE_INTEGER freq, a, b;
    QueryPerformanceFrequency(&freq);
    const auto start = cpuTicks(), base = cycles();
    do {
        for (int i = 0; i < 1000; ++i) run.salvo(2, float(i), 50);
    } while (cpuTicks() - start < 3000000);
    const double rate = double(cycles() - base) / ((cpuTicks() - start) * .1);
    std::printf("Calibration %.1f thread cycles/us\n", rate);
    for (int mode : {1, 2}) {
        const int cap = mode == 1 ? 6 : 9;
        for (int band = 0; band < 5; ++band) {
            constexpr float bores[] = {127,155,203,406,460};
            mm = bores[band];
            run.salvo(mode, float(band+2), 50);
            if (run.emitted != cap || run.last != 1150+5*(mode-1)+band) return 4;
            run.salvo(mode, band+2.5f, 50);
            if (run.emitted) return 5;
        }
        // Sentinel 500 models a 460 mm broadside plus 20 nine-gun ships.
        for (int bore : {406,460,127,500}) {
            mm = float(bore == 500 ? 460 : bore);
            const int guns = bore == 500 ? 9 + 20 * 9 : bore == 127 ? 5 : 9;
            double samples[10001];
            unsigned long long peak = 0, total = 0;
            for (int i = 0; i < 10001; ++i) {
                QueryPerformanceCounter(&a);
                const auto before = cycles();
                run.salvo(mode, float(i+10), guns);
                const auto used = cycles() - before;
                QueryPerformanceCounter(&b);
                peak = (std::max)(peak, used);
                total += used;
                samples[i] = (b.QuadPart-a.QuadPart)*1e6/freq.QuadPart;
                if (run.particles > (mode == 1 ? 60 : 171)) return 7;
                if (run.emitted != (std::min)(guns,cap)) return 6;
            }
            std::sort(samples,samples+10001);
            std::printf("CPU mean/shot %.3f us, peak/salvo %llu cycles (~%.3f us) ",
                total / rate / 10001 / guns, peak, peak / rate);
            std::printf("level %d mm %.0f shots %d starts %d particles %d us median %.3f p99 %.3f max %.3f\n",
                mode, mm, guns, run.emitted, run.particles, samples[5000], samples[9900], samples[10000]);
        }
    }
}
