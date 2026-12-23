// sprite_bounds_test [helpers] : the box of a sprite buffer summed on the jobs helpers ([perf] threads=1) has the same bits as the plain loop
// (own/scene/sprite_bounds.h), for random buffers full of ties, signed zeros, streaks and numbers that are not finite. Then the plant: the same
// runs written into ONE shared box without a lock must be caught by the same comparison. Then what it costs, plain against helpers.
// Build (x64 MSVC environment, from src/x64/clean):
//   cl /nologo /std:c++20 /EHsc /O2 /I. tests/sprite_bounds_test.cpp jobs.cpp /Fe<out>/sprite_bounds_test.exe
#define NOMINMAX
#include <windows.h>
#include "own/scene/sprite_bounds.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <vector>

struct Vec { float x, y, z; };
struct Corner { Vec centre; float along, across; bool isStreak; };   // the fields update() reads, as in SpriteCorner

static double now() { LARGE_INTEGER f, t; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&t); return t.QuadPart * 1e6 / f.QuadPart; }
static bool same(const sprites::Bounds* a, const sprites::Bounds* b) { return !a == !b && (!a || std::memcmp(a, b, sizeof *a) == 0); }
static const sprites::Bounds* boxOf(const void* owner) { auto it = sprites::buffers.find(owner); return it == sprites::buffers.end() ? nullptr : &it->second; }

static std::mt19937 rng(20261222);
static float pick(int kind) {                                  // few values: many ties, both zeros
    static const float few[] = {0.0f, -0.0f, 1.0f, -1.0f, 2.5f, -2.5f, 1e30f, -1e30f, 3.0f};
    if (kind == 0) return few[rng() % 9];
    return std::uniform_real_distribution<float>(-5000, 5000)(rng);
}
static void fill(std::vector<Corner>& c, int sprites, int kind, int bad) {
    c.resize(size_t(sprites) * 4);
    for (Corner& q : c) q = {{pick(kind), pick(kind), pick(kind)}, pick(kind) * 0.01f, pick(kind) * 0.01f, false};
    if (bad == 1) c[rng() % c.size()].isStreak = true;
    if (bad == 2) c[rng() % c.size()].centre.z = std::numeric_limits<float>::quiet_NaN();
    if (bad == 3) c[rng() % c.size()].centre.x = std::numeric_limits<float>::infinity();
}

// the plant: every run folds its corners straight into one shared box, no lock, no order
static bool plantedSum(const Corner* data, int corners, sprites::Part& all) {
    const int runs = std::min(sprites::kMostRuns, std::min(jobs::helpers() + 1, corners / sprites::kCornersPerRun));
    const double largest = std::numeric_limits<double>::max();
    static sprites::Part shared;
    shared = {_mm_set1_pd(largest), _mm_set1_pd(-largest), largest, -largest};
    std::atomic<bool> bad{};
    jobs::each(runs, 1, [&](int i) {
        for (int k = int(int64_t(corners) * i / runs); k < int(int64_t(corners) * (i + 1) / runs); ++k) {
            sprites::Part one;
            if (!sprites::sumCorners(data, k, k + 1, one)) { bad = true; return; }
            shared.low = _mm_min_pd(shared.low, one.low);                // read, change, write back: another run may have written between
            shared.high = _mm_max_pd(shared.high, one.high);
            shared.lowZ = std::min(one.lowZ, shared.lowZ);
            shared.highZ = std::max(one.highZ, shared.highZ);
        }
    });
    all = shared;
    return !bad;
}

int main(int argc, char** argv) {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    const int helpers = argc > 1 ? atoi(argv[1]) : 7;
    jobs::start(helpers);
    printf("helpers %d\n", jobs::helpers());
    std::vector<Corner> c;
    const int mesh = 1;
    // 1. same bits, 3000 buffers
    int cases = 0, parallelCases = 0, wrong = 0, noBox = 0;
    for (int r = 0; r < 3000; ++r) {
        const int sprites = r % 3 == 0 ? 1 + int(rng() % 3000) : 2048 + int(rng() % 30000);
        fill(c, sprites, r % 2, r % 7 == 0 ? 1 + int(rng() % 3) : 0);
        perf::threads = 0; sprites::update(&c, &mesh, c.data(), sprites); const auto a = boxOf(&c); sprites::Bounds plain{}; const bool hasA = a; if (a) plain = *a;
        perf::threads = 1; sprites::update(&c, &mesh, c.data(), sprites); const auto b = boxOf(&c);
        if (!same(hasA ? &plain : nullptr, b)) { if (++wrong < 5) printf("DIFFERENT: %d sprites, kind %d\n", sprites, r % 2); }
        ++cases; parallelCases += sprites * 4 >= sprites::kParallelCorners; noBox += !hasA;
    }
    printf("same bits: %d buffers (%d on the helpers, %d without a box), %d different\n", cases, parallelCases, noBox, wrong);
    // 2. the plant must be caught
    int caught = 0, tries = 0;
    for (int r = 0; r < 300; ++r) {
        const int sprites = 8192 + int(rng() % 20000);
        fill(c, sprites, 1, 0);
        sprites::Part plain, raced;
        perf::threads = 0; sprites::sumAllCorners(c.data(), sprites * 4, plain);
        plantedSum(c.data(), sprites * 4, raced);
        ++tries; caught += std::memcmp(&plain, &raced, sizeof plain) != 0;
    }
    printf("plant (one shared box, no lock): caught in %d of %d buffers\n", caught, tries);
    // 3. cost: us for one buffer, plain / helpers, back to back and after 500 us of other work (helpers asleep)
    printf("%8s %10s %10s %12s\n", "sprites", "plain_us", "helpers_us", "helpers_cold");
    for (int sprites : {256, 1024, 2048, 4096, 8192, 16384, 32768}) {
        fill(c, sprites, 1, 0);
        double t[3] = {1e9, 1e9, 1e9};
        for (int mode = 0; mode < 3; ++mode)
            for (int k = 0; k < 41; ++k) {
                if (mode == 2) { const double end = now() + 500; while (now() < end) _mm_pause(); }
                perf::threads = mode ? 1 : 0;
                sprites::Part p; const double s = now();
                sprites::sumAllCorners(c.data(), sprites * 4, p);
                t[mode] = std::min(t[mode], now() - s);
            }
        printf("%8d %10.1f %10.1f %12.1f\n", sprites, t[0], t[1], t[2]);
    }
    const bool pass = wrong == 0 && parallelCases > 0 && caught > 0;
    printf("%s\n", pass ? "PASS" : "FAIL");
    return pass ? 0 : 1;
}
