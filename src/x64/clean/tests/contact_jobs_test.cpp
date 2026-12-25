// contact_jobs_test [helpers] [scale] : the contact tests of a physics step found on the jobs helpers ([perf] contacts=1, own/physics/contact_jobs.h) and kept
// in order give the same bytes as the plain loop of collide.cpp (test then keep, pair after pair, combo after combo), for made-up pairs with 0..7
// shape combos, touches of 0..8 points (more than kKept = 4 touching combos: overflow, the pair runs again), inputs full of NaN, inf, -0 and
// denormals, under the caller's MXCSR (default, FTZ+DAZ, round to zero). Then three plants that the same comparison must catch: a shared scratch
// written by every pair (race), helpers that do not take the caller's MXCSR, a run that leaves out the tail. Then what it costs, plain against helpers.
// Build (x64 MSVC environment, from src/x64/clean):
//   cl /nologo /std:c++20 /EHsc /O2 /I. tests/contact_jobs_test.cpp jobs.cpp /Fe<out>/contact_jobs_test.exe
#define NOMINMAX
#include "jobs_timer.h"
#include "jobs.h"
#include "own/physics/contact_jobs.h"
#include <xmmintrin.h>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <random>
#include <vector>

// ---- made-up shapes: the same roles as collide.cpp (shape list per body, a mask/group filter, a pure test, a keeper that depends on order)
struct Shape { float v[4]; Shape* next; unsigned mask, group; };
struct Body { Shape* first; float pose[4]; };
struct Pair { Body* a; Body* b; };
struct Touch { float p[9]; };
struct Touches { int count; Touch points[8]; };

static std::mt19937 rng(20261223);
static float pick() {
    static const float few[] = {0.0f, -0.0f, 1.0f, -1.0f, 2.5f, 1e-40f, -3e-39f, 1e-30f, 7e-20f, 1e30f, -1e30f,
                                std::numeric_limits<float>::infinity(), -std::numeric_limits<float>::infinity(), std::numeric_limits<float>::quiet_NaN(),
                                1.17549435e-38f, 0.333333343f};
    const unsigned r = rng() % 4;
    if (r == 0) return few[rng() % (sizeof few / sizeof *few)];
    return std::uniform_real_distribution<float>(-3000.0f, 3000.0f)(rng) * (r == 1 ? 1e-36f : 1.0f);   // r == 1: around the denormals
}
struct World {
    std::vector<Shape> shapes;
    std::vector<Body> bodies;
    std::vector<Pair> pairs;
};
static void make(World& w, int pairs) {
    const int bodies = std::max(2, pairs / 2 + 2);
    w.bodies.assign(size_t(bodies), Body{});
    std::vector<int> counts(static_cast<size_t>(bodies));
    size_t total = 0;
    for (int& c : counts) { c = 1 + int(rng() % 3); total += size_t(c); }
    if (rng() % 5 == 0) counts[0] = 7;                                    // a body with many shapes: combos past kKept
    total = 0;
    for (int c : counts) total += size_t(c);
    w.shapes.assign(total, Shape{});
    size_t at = 0;
    for (int b = 0; b < bodies; ++b) {
        Body& body = w.bodies[size_t(b)];
        for (float& f : body.pose) f = pick();
        body.first = nullptr;
        for (int k = counts[size_t(b)] - 1; k >= 0; --k) {
            Shape& s = w.shapes[at++];
            for (float& f : s.v) f = pick();
            s.mask = rng() % 8 == 0 ? 0u : 1u + (rng() & 3u);
            s.group = 1u + (rng() & 3u);
            s.next = body.first;
            body.first = &s;
        }
    }
    w.pairs.resize(size_t(pairs));
    for (Pair& p : w.pairs) { p.a = &w.bodies[rng() % bodies]; p.b = &w.bodies[rng() % bodies]; }
}

// the pure test: float arithmetic whose bits depend on MXCSR (denormal products, divisions, square roots), 0..8 points
static bool testShapes(const Shape* a, const Shape* b, const Body* A, const Body* B, Touches& t) {
    if (((b->mask & a->group) | (a->mask & b->group)) == 0) return false;
    float x = a->v[0] * A->pose[0] - b->v[0] * B->pose[0];
    float y = a->v[1] * 1e-30f + b->v[1] * B->pose[1];
    float z = (a->v[2] - B->pose[2]) / (b->v[2] + A->pose[2]);
    unsigned bits;
    std::memcpy(&bits, &y, 4);
    t.count = int((bits ^ (bits >> 7) ^ (bits >> 15)) % 9u);
    if (y == 0.0f && x != x) t.count = 0;
    if (t.count == 0) return false;
    for (int i = 0; i < t.count; ++i) {
        Touch& p = t.points[i];
        const float s = float(i) + 0.5f;
        p.p[0] = x * s + y; p.p[1] = std::sqrt(std::fabs(y * 1e20f) + z * s); p.p[2] = z / (y + 1e-38f);
        p.p[3] = x * y * 1e10f; p.p[4] = (x + z) * 1e-20f; p.p[5] = y * y;
        p.p[6] = a->v[3] * b->v[3] * s; p.p[7] = A->pose[3] - B->pose[3] * s; p.p[8] = p.p[0] * 1e-38f;
    }
    return true;
}
struct Kept { std::vector<unsigned char> bytes; unsigned state = 2166136261u; };   // like a manifold: what comes later depends on what came before
static void keep(Kept& k, const Shape* a, const Shape* b, const Touches& t) {
    const unsigned ids[2] = {unsigned(reinterpret_cast<uintptr_t>(a) & 0xFFFFFF), unsigned(reinterpret_cast<uintptr_t>(b) & 0xFFFFFF)};
    const unsigned char* p = reinterpret_cast<const unsigned char*>(ids);
    k.bytes.insert(k.bytes.end(), p, p + sizeof ids);
    p = reinterpret_cast<const unsigned char*>(&t);
    const size_t n = sizeof(int) + size_t(t.count) * sizeof(Touch);
    for (size_t i = 0; i < n; ++i) k.state = (k.state ^ p[i]) * 16777619u;
    k.bytes.insert(k.bytes.end(), p, p + n);
    const unsigned char* s = reinterpret_cast<const unsigned char*>(&k.state);
    k.bytes.insert(k.bytes.end(), s, s + 4);
}

struct Walk {
    const World* w;
    template <class Visit> void operator()(int i, Visit&& visit) const {
        const Pair& pair = w->pairs[size_t(i)];
        for (Shape* sa = pair.a->first; sa; sa = sa->next)
            for (Shape* sb = pair.b->first; sb; sb = sb->next)
                if (!visit(sa, sb, pair.a, pair.b)) return;
    }
};
static void plainPair(const World& w, int i, Kept& k) {                  // collidePairs(system, i, i)
    Walk walk{&w};
    walk(i, [&](Shape* a, Shape* b, Body* A, Body* B) { Touches t; if (testShapes(a, b, A, B, t)) keep(k, a, b, t); return true; });
}
static Kept plain(const World& w) {
    Kept k;
    for (int i = 0; i < int(w.pairs.size()); ++i) plainPair(w, i, k);
    return k;
}

// ---- the helpers' side, with the plants
enum Plant { kNone, kSharedScratch, kNoMxcsr, kNoTail };
static Plant g_plant = kNone;
static DWORD g_mainThread;
static std::atomic<long long> g_onHelpers{0};
static contact_jobs::Found<Touches> g_scratch;                           // the shared scratch of the race plant
static contact_jobs::RunFn g_jobsRun;
static void (*g_work)(void*, int, int);
static void plantedWork(void* what, int from, int to) {
    if (GetCurrentThreadId() != g_mainThread) {
        g_onHelpers.fetch_add(to - from, std::memory_order_relaxed);
        if (g_plant == kNoMxcsr) _mm_setcsr(0x1F80);                     // as a helper that never got the caller's control word
    }
    g_work(what, from, to);
}
static void plantedRun(int count, int grain, void (*work)(void*, int, int), void* what) {
    g_work = work;
    if (g_plant == kNoTail) count -= count % grain == 0 ? grain : count % grain;   // the last run is never given out
    g_jobsRun(count, grain, plantedWork, what);
}
static Kept onHelpers(const World& w, std::vector<contact_jobs::Found<Touches>>& found) {
    for (auto& f : found) {                                               // what an earlier step left: a stale entry must show
        f.count = 1; f.overflow = false; f.combo[0] = 0; f.touches[0].count = 1;
        std::memset(&f.touches[0].points[0], 0x5A, sizeof(Touch));
    }
    Walk walk{&w};
    auto test = [](const Shape* a, const Shape* b, const Body* A, const Body* B, Touches& t) { return testShapes(a, b, A, B, t); };
    const int pairs = int(w.pairs.size());
    bool done;
    if (g_plant == kSharedScratch) {                                      // every pair goes through one scratch: a race between helpers
        struct Racy {
            Walk* walk;
            void operator()(int i, contact_jobs::Found<Touches>& f) const {
                auto t = [](const Shape* a, const Shape* b, const Body* A, const Body* B, Touches& x) { return testShapes(a, b, A, B, x); };
                contact_jobs::Found<Touches> mine{};                     // zeroed: a mixed-up count must not meet touches nobody wrote (24.12: crash on Windows). The pair's own answer goes through the one scratch: another pair's
                contact_jobs::findOne(mine, i, *walk, t);                  // answer can land in between (counts stay <= kKept: no stray write)
                g_scratch = mine;
                for (volatile int spin = 0; spin < 50; spin = spin + 1) {}
                f = g_scratch;
            }
        } racyFind{&walk};
        if (found.size() < size_t(pairs)) found.resize(size_t(pairs));
        struct Job { Racy* r; contact_jobs::Found<Touches>* f; } job{&racyFind, found.data()};
        plantedRun(pairs, contact_jobs::kPairsPerRun, [](void* what, int from, int to) {
            // MT_JOB_BEGIN contact_jobs_test_race_plant
            Job& j = *static_cast<Job*>(what);
            for (int i = from; i < to; ++i) (*j.r)(i, j.f[i]);
            // MT_JOB_END contact_jobs_test_race_plant
        }, &job);
        done = true;
    } else done = contact_jobs::find(found, pairs, walk, test, &plantedRun);
    Kept k;
    if (!done) return plain(w);
    auto keepIt = [&k](Shape* a, Shape* b, Body*, Body*, const Touches& t) { keep(k, a, b, t); };
    auto again = [&](int i) { plainPair(w, i, k); };
    contact_jobs::keepAll(found, pairs, walk, keepIt, again);
    return k;
}

int main(int argc, char** argv) {
    const int helpers = argc > 1 ? std::atoi(argv[1]) : 7;
    const int scale = argc > 2 ? std::max(1, std::atoi(argv[2])) : 4;   // 4 = the full run; 1 = a quarter (a busy PC)
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    g_mainThread = GetCurrentThreadId();
    jobs::start(helpers);
    g_jobsRun = perf::runOnHelpers.load();
    std::printf("contact_jobs_test: %d jobs helpers, runOnHelpers %s\n", jobs::helpers(), g_jobsRun ? "set" : "NULL");
    if (!g_jobsRun) { std::printf("FAIL: jobs::start did not publish runOnHelpers\n"); return 1; }
    // the gate: off, or too few pairs: runNow is null and collide.cpp runs its plain loop
    int fails = 0;
    perf::contacts.store(0);
    if (contact_jobs::runNow(1000)) { std::printf("FAIL: runNow with contacts=0\n"); ++fails; }
    perf::contacts.store(1);
    if (contact_jobs::runNow(contact_jobs::kFewestPairs - 1)) { std::printf("FAIL: runNow below kFewestPairs\n"); ++fails; }
    if (contact_jobs::runNow(contact_jobs::kFewestPairs) != g_jobsRun) { std::printf("FAIL: runNow at kFewestPairs\n"); ++fails; }

    const unsigned controls[3] = {0x1F80u, 0x1F80u | 0x8040u, 0x7F80u};   // default; FTZ + DAZ; round to zero
    std::vector<contact_jobs::Found<Touches>> found;
    std::vector<int> sizes;
    for (int n = 0; n <= 80; ++n) sizes.push_back(n);
    for (int n : {95, 96, 97, 127, 128, 129, 255, 256, 257, 511, 1000, 1023, 1024, 1025, 2047}) sizes.push_back(n);
    for (int r = 0; r < 75 * scale; ++r) sizes.push_back(1 + int(rng() % 3000));
    long long cases = 0, same = 0, overflowPairs = 0, keptBytes = 0;
    const unsigned before = _mm_getcsr();
    for (unsigned control : controls) {
        for (int n : sizes) {
            World w;
            make(w, n);
            _mm_setcsr(control);
            const Kept want = plain(w);
            const Kept got = onHelpers(w, found);
            _mm_setcsr(before);
            ++cases;
            keptBytes += (long long)want.bytes.size();
            for (int i = 0; i < n; ++i) overflowPairs += found.size() > size_t(i) && found[size_t(i)].overflow;
            if (want.bytes == got.bytes) ++same;
            else if (fails++ < 10) std::printf("FAIL: %d pairs, MXCSR %04X: %zu bytes against %zu\n", n, control, got.bytes.size(), want.bytes.size());
        }
        std::printf("MXCSR %04X: %lld / %lld same so far\n", control, same, cases);
    }
    std::printf("same bytes: %lld / %lld cases (3 MXCSR x %zu sizes), %lld bytes kept, %lld overflow pairs, %lld pairs found on helpers\n", same, cases,
                sizes.size(), keptBytes, overflowPairs, g_onHelpers.load());
    if (same != cases) ++fails;
    if (g_onHelpers.load() == 0 && jobs::helpers() > 0) { std::printf("FAIL: the helpers never took a pair\n"); ++fails; }
    if (overflowPairs == 0) { std::printf("FAIL: no overflow pair: the again path is not tested\n"); ++fails; }

    // the plants: each must be caught by the same comparison
    const struct { Plant plant; const char* name; unsigned control; } plants[] = {
        {kSharedScratch, "shared scratch (race)", 0x1F80u}, {kNoMxcsr, "helpers without the caller's MXCSR", 0x1F80u | 0x8040u}, {kNoTail, "tail left out", 0x1F80u}};
    for (const auto& p : plants) {
        int caught = 0, runs = 0;
        for (int r = 0; r < 25 * scale; ++r) {
            World w;
            make(w, 200 + int(rng() % 1800));
            _mm_setcsr(p.control);
            const Kept want = plain(w);
            g_plant = p.plant;
            const Kept got = onHelpers(w, found);
            g_plant = kNone;
            _mm_setcsr(before);
            ++runs;
            caught += want.bytes != got.bytes;
        }
        std::printf("plant %-36s caught %d / %d\n", p.name, caught, runs);
        if (caught == 0 && jobs::helpers() > 0) ++fails;
    }

    // what it costs (this PC): the same made-up test, plain loop against find + keepAll
    for (int n : {64, 256, 1024, 4096}) {
        World w;
        make(w, n);
        double plainUs = 1e30, helperUs = 1e30;
        for (int r = 0; r < 8 * scale; ++r) {
            double t = now(); const Kept a = plain(w); plainUs = std::min(plainUs, now() - t);
            t = now(); const Kept b = onHelpers(w, found); helperUs = std::min(helperUs, now() - t);
            if (a.bytes != b.bytes) { std::printf("FAIL: cost run %d pairs differs\n", n); ++fails; break; }
        }
        std::printf("cost %5d pairs: plain %8.1f us, helpers %8.1f us (best of %d)\n", n, plainUs, helperUs, 8 * scale);
    }
    std::printf(fails ? "contact_jobs_test: FAIL (%d)\n" : "contact_jobs_test: PASS\n", fails);
    return fails ? 1 : 0;
}
