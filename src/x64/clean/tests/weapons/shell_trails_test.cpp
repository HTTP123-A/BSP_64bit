// shell_trails_test.cpp - own/weapons/shell_trails.h ([shell_trails] of bsp_ultra.ini): LOD, the two pools, a stress battle. No game.
//   Built and run by shell_trails.py: once as it is (must pass), then once per plant /DSHELL_TRAILS_PLANT=1..4 (each must fail):
//     1 no cap        every tracer round starts its trail
//     2 far not held  far trails may fill the whole pool (near ones refused when it is full of far ones)
//     3 stale slots   slots of the last mission (game time started again) never come free
//     4 LOD swapped   near rounds get the far look and far ones the near look
//     5 no whoosh     a round of the player's own ship gets the near row without the TravelEfx2 sound
// Stress: 2,000 shells in flight at once (40 ships, 8 s of salvos, every round with a tracer: worse than the game, which gives the tracer to the
// last round of a salvo or 1 in N AA rounds) plus 1,200 AA rounds; live trails never above the caps, far ones never above far_share, near
// ones preferred, no heap allocation per round, the time of one admission. Segments drawn against the game's rows (702 / 387 / 405 / 703 /
// 80-86) as the frame-cost measure (the trail mesh is built per segment each frame).
#include "../../own/weapons/shell_trails.h"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <new>
#include <random>
#include <vector>

#ifndef SHELL_TRAILS_PLANT
#define SHELL_TRAILS_PLANT 0
#endif

static std::atomic<long long> g_news{0};
void* operator new(std::size_t n) { ++g_news; if (void* p = std::malloc(n ? n : 1)) return p; throw std::bad_alloc(); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }

namespace {
using namespace shell_trails;
int failures = 0;
void expect(bool ok, const char* what, double a = 0, double b = 0) {
    if (!ok) { ++failures; std::printf("FAIL %s (%g, %g)\n", what, a, b); }
}
// segments of the layer's rows (shelltrail_layer.py CAL_LOOK / far / AA) and of the game's rows the classes named before
int segmentsOf(int row) {
    static const int nearCal[5] = {30, 40, 60, 80, 90};
    if (row >= 957 && row <= 976) return nearCal[(row - 957) % 5];
    if (row >= 990 && row <= 1009) return nearCal[(row - 990) % 5];
    if (row >= 977 && row <= 980) { static const int aa[4] = {20, 24, 28, 30}; return aa[row - 977]; }
    if (row >= 981 && row <= 988) return (row - 981) % 2 ? 10 : 8;
    return 6;                                                       // 989 AA far
}
struct Round { float born, dies, camera; bool own; int pool, calibre; };

void lodChecks() {
    Settings s; s.enabled = true;
    expect(lodFor(s, 500.0f, false) == kNear, "500 m: near");
    expect(lodFor(s, 8000.0f, false) == kFar, "8 km: far");
    expect(lodFor(s, 20000.0f, false) == kNone, "beyond cull: none");
    expect(lodFor(s, 20000.0f, true) == kFar, "beyond cull, own ship: far");
    Entry e; e.nearRow = 965; e.farRow = 984; e.ownRow = 1003; e.life = 20.0f;   // APHE H: near, far, near with the whoosh
    expect(usable(e), "an entry with its own row is usable");
    expect(take(s, e, 400.0f, true, 1.0f) == 1003, "a near round of the player's own ship keeps the whoosh row", take(s, e, 400.0f, true, 1.5f));
    expect(take(s, e, 400.0f, false, 1.0f) == 965, "a near round of another ship: no whoosh");
    expect(take(s, e, 9000.0f, true, 1.0f) == 984, "far: the cheap look");
    state().pools[0] = PoolState{};
}
void poolChecks() {
    Settings s; s.enabled = true; s.shellMax = 10; s.farShare = 0.5f; s.farPerSecond = 0.0f;
    PoolState p;
    int farIn = 0;
    for (int i = 0; i < 10; ++i) farIn += admit(p, s.shellMax, s.farShare, s.farPerSecond, true, 1.0f, 20.0f) == kAdmitted;
    expect(farIn == 5, "far ones take half of the pool", farIn, 5);
    int nearIn = 0;
    for (int i = 0; i < 10; ++i) nearIn += admit(p, s.shellMax, s.farShare, s.farPerSecond, false, 1.0f, 20.0f) == kAdmitted;
    expect(nearIn == 5, "near ones take the rest", nearIn, 5);
    expect(admit(p, s.shellMax, s.farShare, s.farPerSecond, false, 1.0f, 20.0f) == kFull, "full: refused");
    expect(admit(p, s.shellMax, s.farShare, s.farPerSecond, false, 22.0f, 20.0f) == kAdmitted, "after their life: free again");
    PoolState q;                                                    // a new mission: game time starts again at 0
    for (int i = 0; i < 10; ++i) admit(q, 10, 1.0f, 0.0f, false, 500.0f, 30.0f);
    expect(admit(q, 10, 1.0f, 0.0f, false, 2.0f, 30.0f) == kAdmitted, "slots of the last mission come free");
    PoolState r;
    int rate = 0;
    for (int i = 0; i < 100; ++i) rate += admit(r, 500, 1.0f, 20.0f, true, 3.5f, 1.0f) == kAdmitted;
    expect(rate == 20, "far starts per second", rate, 20);
}

void stress() {
    Settings s; s.enabled = true;                                   // the defaults of bsp_ultra.ini
    std::mt19937 rng(1222);
    std::uniform_real_distribution<float> u(0.0f, 1.0f);
    std::vector<Round> rounds;
    rounds.reserve(4000);
    for (int i = 0; i < 2000; ++i) {                                // shells: 8 s of salvos, 6-28 s of flight, cameras 0.3-14 km away
        const int cal = static_cast<int>(u(rng) * 5.0f);
        const float born = u(rng) * 8.0f, flight = 6.0f + cal * 5.0f + u(rng) * 3.0f;
        rounds.push_back({born, born + flight + 1.0f + cal * 0.6f, 300.0f + u(rng) * u(rng) * 14000.0f, u(rng) < 0.1f, 0, cal});
    }
    for (int i = 0; i < 1200; ++i) {                                // AA rounds (after the AA rule's 1 in N)
        const float born = u(rng) * 8.0f;
        rounds.push_back({born, born + 2.5f, 200.0f + u(rng) * 9000.0f, u(rng) < 0.2f, 1, 0});
    }
    std::sort(rounds.begin(), rounds.end(), [](const Round& a, const Round& b) { return a.born < b.born; });
    // the game before: every round its class trail (heavy near-player 387: 250 segments, 405 / 703: 200, AA 80-86: 250, far 702: 40)
    long long stockPeak = 0, oursPeak = 0;
    int livePeak[2] = {}, farPeak[2] = {}, nearIn = 0, nearAsked = 0, farIn = 0, farAsked = 0;
    std::vector<std::pair<float, int>> drawn;                       // (dies, segments) of our started trails
    drawn.reserve(4000);
    (void)state();                                                  // made once per process (the table's buckets), not per round
    const long long newsBefore = g_news.load();
    double nsTotal = 0; int calls = 0;
    size_t next = 0;
    for (int step = 0; step <= 40 * 30; ++step) {                   // 40 s at 30 frames
        const float now = step / 30.0f;
        while (next < rounds.size() && rounds[next].born <= now) {
            const Round& r = rounds[next++];
            Entry e;
            e.pool = r.pool ? kAa : kShells;
            e.nearRow = static_cast<int16_t>(r.pool ? 978 : 957 + 5 * 3 + r.calibre);
            e.farRow = static_cast<int16_t>(r.pool ? 989 : 981 + 6 + (r.calibre >= 2));
            e.life = r.dies - r.born;
            const bool near = r.camera <= s.nearM;
            (near ? nearAsked : farAsked) += 1;
            const auto t0 = std::chrono::steady_clock::now();
            const int row = take(s, e, r.camera, r.own, now);
            nsTotal += std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - t0).count(); ++calls;
            if (row) { (row == e.nearRow ? nearIn : farIn) += 1; if (drawn.size() < drawn.capacity()) drawn.push_back({r.dies, segmentsOf(row)}); }
        }
        long long stock = 0, ours = 0;
        for (const Round& r : rounds) if (r.born <= now && r.dies > now) stock += r.pool ? 250 : (r.camera <= s.nearM ? (r.calibre >= 3 ? 250 : 200) : 40);
        for (const auto& d : drawn) if (d.first > now) ours += d.second;
        if (stock > stockPeak) stockPeak = stock;
        if (ours > oursPeak) oursPeak = ours;
        for (int pool = 0; pool < 2; ++pool) {
            bool far = true;
            const int live = liveIn(state().pools[pool], now), liveFar = liveIn(state().pools[pool], now, &far);
            if (live > livePeak[pool]) livePeak[pool] = live;
            if (liveFar > farPeak[pool]) farPeak[pool] = liveFar;
        }
    }
    const long long news = g_news.load() - newsBefore;
    int inFlightPeak = 0;
    for (int step = 0; step <= 40 * 30; ++step) {
        const float now = step / 30.0f; int n = 0;
        for (const Round& r : rounds) n += r.pool == 0 && r.born <= now && r.dies > now;
        if (n > inFlightPeak) inFlightPeak = n;
    }
    std::printf("stress: %d shells + 1200 AA rounds, %d shells in flight at the peak\n", 2000, inFlightPeak);
    std::printf("stress: live trails peak shells %d (cap %d, far %d <= %.0f), AA %d (cap %d, far %d <= %.0f)\n", livePeak[0], s.shellMax, farPeak[0],
                s.farShare * s.shellMax, livePeak[1], s.aaMax, farPeak[1], s.farShare * s.aaMax);
    std::printf("stress: near rounds given a trail %d of %d, far %d of %d\n", nearIn, nearAsked, farIn, farAsked);
    std::printf("stress: segments alive at the peak: ours %lld, the game's rows for the same rounds %lld (%.1f %%)\n", oursPeak, stockPeak,
                100.0 * static_cast<double>(oursPeak) / static_cast<double>(stockPeak));
    std::printf("stress: admission %.0f ns per tracer round (%d calls), %lld heap allocations\n", nsTotal / calls, calls, news);
    expect(livePeak[0] <= s.shellMax, "shell trails never above shell_max", livePeak[0], s.shellMax);
    expect(livePeak[1] <= s.aaMax, "AA trails never above aa_max", livePeak[1], s.aaMax);
    expect(farPeak[0] <= s.farShare * s.shellMax + 0.5f, "far shell trails within far_share", farPeak[0], s.farShare * s.shellMax);
    expect(static_cast<double>(nearIn) / nearAsked > static_cast<double>(farIn) / farAsked, "near rounds preferred", nearIn, farIn);
    expect(news == 0, "no heap allocation per round", static_cast<double>(news));
    expect(oursPeak * 4 < stockPeak, "under a quarter of the game's segments", static_cast<double>(oursPeak), static_cast<double>(stockPeak));
}
}  // namespace

int main() {
    lodChecks();
    poolChecks();
    stress();
    std::printf("shell_trails: %s (%d failed)\n", failures ? "FAIL" : "OK", failures);
    return failures ? 1 : 0;
}
