// flak_splash_test.cpp - own/fx/flak_splash.h ([flak_splash] of bsp_ultra.ini): LOD, the two pools with oldest-first recycling, effect users
// let go exactly once, a mission restart, dye rows, a worst-salvo cost model. No game.
//   Built and run by flak_splash.py: once as it is (must pass), then once per plant /DFLAK_SPLASH_PLANT=1..5 (each must fail):
//     1 no cap         every burst / splash gets a slot
//     2 no LOD cull    beyond cull_m the far row is started
//     3 stale slots    a mission restart frees nothing
//     4 dye ignored    a splash with Dye gets the near row while dye=1
//     5 newest first   a full pool recycles the newest live one
// The game side (fx/flak_splash.cpp) is simulated: each admitted one gets a fake user number; a victim is "ended and let go", the users in
// Released are "let go"; every user must be let go exactly once and none may be let go while its slot still holds it.
#include "../../own/fx/flak_splash.h"
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <new>
#include <random>
#include <vector>

static std::atomic<long long> g_news{0};
void* operator new(std::size_t n) { ++g_news; if (void* p = std::malloc(n ? n : 1)) return p; throw std::bad_alloc(); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }

namespace {
using namespace flak_splash;
int failures = 0;
void expect(bool ok, const char* what, double a = 0, double b = 0) {
    if (!ok) { ++failures; std::printf("FAIL %s (%g, %g)\n", what, a, b); }
}
void resetAll() {
    State& st = state();
    for (int k = 0; k < kKinds; ++k) { st.pools[k] = PoolState{}; st.n[k] = Counts{}; }
}

// ---- the simulated game side: users and what happened to them
constexpr int kMostUsers = 20000;
struct Users {
    uint32_t next = 0;
    uint8_t let[kMostUsers] = {};                                       // times let go
    uint8_t ended[kMostUsers] = {};
    float start[kMostUsers] = {};
    bool farOne[kMostUsers] = {};
    int doubleLet = 0, letWhileHeld = 0;
    void letGo(uint32_t h) { if (h && h < kMostUsers) { if (let[h]++) ++doubleLet; } }
};
Users* g_users = nullptr;
bool heldBySlot(uint32_t h) {
    for (int k = 0; k < kKinds; ++k) for (const Slot& s : state().pools[k].slots) if (s.handle == h) return true;
    return false;
}
// one burst or splash as fx/flak_splash.cpp does it; returns the row started (0 = none) and the victim's user (0 = none)
int show(const Settings& s, Kind kind, const Entry& e, float metres, float now, uint32_t* victim = nullptr, uint32_t* user = nullptr) {
    Users& u = *g_users;
    Released out;
    const Decision d = take(s, kind, e, metres, now, out);
    for (int i = 0; i < out.count; ++i) {
        if (heldBySlot(out.handles[i])) ++u.letWhileHeld;
        u.letGo(out.handles[i]);
    }
    if (victim) *victim = d.admission.victim;
    if (d.admission.victim) { u.ended[d.admission.victim]++; u.letGo(d.admission.victim); }
    if (d.row == 0) return 0;
    const uint32_t h = ++u.next;
    if (h >= kMostUsers) return d.row;
    u.start[h] = now;
    u.farOne[h] = d.farOne;
    bool kept = false;
    attachTo(kind, d, h, &kept);
    if (!kept) u.letGo(h);
    if (user) *user = h;
    return d.row;
}
Entry flakEntry() { Entry e; e.nearRow = 1062; e.farRow = 1069; e.life = 20.0f; e.sizeM = 10.0f; return e; }
Entry splashEntry(int16_t dye = 0) { Entry e; e.nearRow = 1076; e.farRow = 1081; e.dyeRow = dye; e.life = 8.0f; e.sizeM = 40.0f; e.radiusM = 12.0f; e.foam = 0.6f; return e; }

void lodChecks() {
    Settings s; s.enabled = true;
    expect(lodFor(s, 500.0f) == kNearLod, "500 m: near");
    expect(lodFor(s, 8000.0f) == kFarLod, "8 km: far");
    expect(lodFor(s, 20000.0f) == kNoLod, "beyond cull: none");
    expect(usable(kFlak, flakEntry()), "a flak entry is usable");
    expect(usable(kSplash, splashEntry(1090)), "a splash entry with a dye row is usable");
    Entry bad = flakEntry(); bad.nearRow = 1076;
    expect(!usable(kFlak, bad), "a flak entry with a splash row is not usable");
    Entry badDye = splashEntry(1070);
    expect(!usable(kSplash, badDye), "a dye row outside 1084-1099 is not usable");
    resetAll();
    Users u; g_users = &u;
    const Entry f = flakEntry();
    expect(show(s, kFlak, f, 400.0f, 1.0f) == f.nearRow, "near burst: the near row");
    expect(show(s, kFlak, f, 9000.0f, 1.0f) == f.farRow, "far burst: the far row");
    const uint64_t startedBefore = state().n[kFlak].startedNear + state().n[kFlak].startedFar;
    int any = 0;
    for (int i = 0; i < 100; ++i) any += show(s, kFlak, f, 17000.0f + 100.0f * i, 1.5f) != 0;
    expect(any == 0, "beyond cull_m nothing is started", any);
    expect(state().n[kFlak].startedNear + state().n[kFlak].startedFar == startedBefore, "beyond cull_m: no slot taken");
    expect(state().n[kFlak].culled == 100, "culled counted", static_cast<double>(state().n[kFlak].culled), 100);
    expect(liveIn(state().pools[kFlak], 1.5f) == 2, "culled ones hold no slot", liveIn(state().pools[kFlak], 1.5f), 2);
}

void dyeChecks() {
    resetAll();
    Users u; g_users = &u;
    Settings s; s.enabled = true;
    const Entry dyed = splashEntry(1090), plain = splashEntry(0);
    expect(show(s, kSplash, dyed, 1000.0f, 1.0f) == 1090, "dye=1, Dye present: the dye row near", show(s, kSplash, dyed, 1000.0f, 1.0f), 1090);
    expect(show(s, kSplash, plain, 1000.0f, 1.0f) == plain.nearRow, "no Dye: the near row");
    expect(show(s, kSplash, dyed, 9000.0f, 1.0f) == dyed.farRow, "far: the far row (dye or not)");
    s.dye = false;
    expect(show(s, kSplash, dyed, 1000.0f, 1.0f) == dyed.nearRow, "dye=0: the near row");
}

// 500 puffs in one second at mixed distances: live never above flak_max, each recycled one is the oldest (of the far ones when far is over its share)
void capChecks(Kind kind, int asks, float seconds) {
    resetAll();
    Users* u = new Users; g_users = u;                                  // (before the count of allocations)
    Settings s; s.enabled = true;
    const int cap = kind == kFlak ? s.flakMax : s.splashMax;
    const Entry e = kind == kFlak ? flakEntry() : splashEntry(1086);
    std::mt19937 rng(1222 + kind);
    std::uniform_real_distribution<float> r(0.0f, 1.0f);
    struct Live { uint32_t h; float start; bool farOne; };
    std::vector<Live> live;                                             // the expected live ones
    live.reserve(1024);
    int peak = 0, farPeak = 0, wrongVictim = 0, recycled = 0;
    const long long newsBefore = g_news.load();
    for (int i = 0; i < asks; ++i) {
        const float now = 10.0f + seconds * static_cast<float>(i) / static_cast<float>(asks);
        const float metres = 200.0f + r(rng) * r(rng) * 15000.0f;     // most near, some far, none culled
        const bool farOne = lodFor(s, metres) == kFarLod;
        // the expected victim
        int farLive = 0;
        for (const Live& l : live) farLive += l.farOne;
        const Live* expectVictim = nullptr;
        if (farOne && static_cast<float>(farLive) >= s.farShare * cap) {
            for (const Live& l : live) if (l.farOne && (!expectVictim || l.start < expectVictim->start)) expectVictim = &l;
        } else if (static_cast<int>(live.size()) >= cap) {
            for (const Live& l : live) if (!expectVictim || l.start < expectVictim->start) expectVictim = &l;
        }
        const uint32_t want = expectVictim ? expectVictim->h : 0;
        uint32_t victim = 0, user = 0;
        show(s, kind, e, metres, now, &victim, &user);
        if (victim != want) {
            // equal start times: any of them is the oldest
            const bool sameAge = victim && want && u->start[victim] == u->start[want] && u->farOne[victim] == u->farOne[want];
            if (!sameAge) ++wrongVictim;
        }
        if (victim) {
            ++recycled;
            live.erase(std::remove_if(live.begin(), live.end(), [victim](const Live& l) { return l.h == victim; }), live.end());
        }
        if (user) live.push_back({user, now, farOne});
        const int n = liveIn(state().pools[kind], now);
        bool f = true;
        const int nf = liveIn(state().pools[kind], now, &f);
        peak = (std::max)(peak, n);
        farPeak = (std::max)(farPeak, nf);
    }
    const long long news = g_news.load() - newsBefore;
    const char* name = kind == kFlak ? "flak" : "splash";
    std::printf("cap %s: %d in %.0f s, live peak %d (cap %d), far peak %d (share %.0f), recycled %d, wrong victims %d, heap allocations %lld\n", name,
                asks, seconds, peak, cap, farPeak, s.farShare * cap, recycled, wrongVictim, news);
    expect(peak <= cap, kind == kFlak ? "flak: live never above flak_max" : "splash: live never above splash_max", peak, cap);
    expect(farPeak <= s.farShare * cap + 0.5f, "far ones within far_share", farPeak, s.farShare * cap);
    expect(state().n[kind].refused == 0 && state().n[kind].startedNear + state().n[kind].startedFar == static_cast<uint64_t>(asks), "a full pool recycles, refuses none",
           static_cast<double>(state().n[kind].refused));
    expect(recycled >= asks - cap, "a full pool recycles (oldest first)", recycled, asks - cap);
    expect(wrongVictim == 0, "each recycled one is the oldest live one", wrongVictim);
    expect(state().n[kind].recycled == static_cast<uint64_t>(recycled), "recycled counted", static_cast<double>(state().n[kind].recycled), recycled);
    expect(news == 0, "no heap allocation per burst", static_cast<double>(news));
    // the end: long after the last life every user is let go exactly once, and never while a slot held it
    Released out;
    sweep(state().pools[kind], capOf(cap), 10.0f + seconds + 61.0f, out);
    for (int i = 0; i < out.count; ++i) u->letGo(out.handles[i]);
    int never = 0;
    for (uint32_t h = 1; h <= u->next && h < kMostUsers; ++h) never += u->let[h] == 0;
    expect(never == 0, "every user is let go at the end of its life or when recycled", never);
    expect(u->doubleLet == 0, "no user is let go twice", u->doubleLet);
    expect(u->letWhileHeld == 0, "no user is let go while its slot holds it", u->letWhileHeld);
    expect(heldIn(state().pools[kind]) == 0, "nothing held after the last life", heldIn(state().pools[kind]));
    delete u;
}

// a new mission: the clock starts again; the old slots must free (and let go of their users), the new ones must not recycle them
void restartChecks() {
    resetAll();
    Users* u = new Users; g_users = u;
    Settings s; s.enabled = true;
    const Entry e = flakEntry();
    for (int i = 0; i < s.flakMax; ++i) show(s, kFlak, e, 500.0f, 500.0f + 0.01f * i);
    expect(heldIn(state().pools[kFlak]) == s.flakMax, "the old mission holds a full pool", heldIn(state().pools[kFlak]), s.flakMax);
    const uint64_t recycledBefore = state().n[kFlak].recycled;
    for (int i = 0; i < 10; ++i) show(s, kFlak, e, 500.0f, 2.0f + 0.1f * i);
    expect(state().n[kFlak].recycled == recycledBefore, "a new mission recycles nothing of the old one", static_cast<double>(state().n[kFlak].recycled - recycledBefore));
    expect(state().n[kFlak].restartFreed == static_cast<uint64_t>(s.flakMax), "the old slots are freed at the restart", static_cast<double>(state().n[kFlak].restartFreed), s.flakMax);
    int oldLet = 0;
    for (uint32_t h = 1; h <= static_cast<uint32_t>(s.flakMax); ++h) oldLet += u->let[h] == 1 && u->ended[h] == 0;
    expect(oldLet == s.flakMax, "every user of the old mission is let go (not ended twice)", oldLet, s.flakMax);
    expect(heldIn(state().pools[kFlak]) == 10, "only the new ones are held", heldIn(state().pools[kFlak]), 10);
    expect(liveIn(state().pools[kFlak], 3.0f) == 10, "only the new ones live", liveIn(state().pools[kFlak], 3.0f), 10);
    delete u;
}

// worst salvo: 24 ships x 6 5"/38 and 12.7 cm mounts, a burst every 2.2 s each for 60 s (1,960 bursts, 20 s puffs), plus 40 heavy salvos of
// 9 shells into the sea (360 splashes, 8 s columns); sprites alive at the peak against the game's (every burst and splash, its full life)
void costModel() {
    resetAll();
    Users* u = new Users; g_users = u;
    Settings s; s.enabled = true;
    struct Ev { float t, metres; Kind kind; };
    std::vector<Ev> evs;
    std::mt19937 rng(42);
    std::uniform_real_distribution<float> r(0.0f, 1.0f);
    for (int m = 0; m < 24 * 6; ++m) for (float t = r(rng) * 2.2f; t < 60.0f; t += 2.2f) evs.push_back({t, 300.0f + r(rng) * r(rng) * 18000.0f, kFlak});
    for (int v = 0; v < 40; ++v) { const float t = r(rng) * 60.0f, d = 500.0f + r(rng) * 17000.0f; for (int i = 0; i < 9; ++i) evs.push_back({t + 0.05f * i, d + r(rng) * 300.0f, kSplash}); }
    std::sort(evs.begin(), evs.end(), [](const Ev& a, const Ev& b) { return a.t < b.t; });
    constexpr int kSpritesNearPuff = 40, kSpritesFarPuff = 8, kSpritesNearColumn = 120, kSpritesFarColumn = 24, kSpritesStockPuff = 40, kSpritesStockColumn = 90;
    struct On { float until; int sprites; };
    std::vector<On> ours, stock;
    long long oursPeak = 0, stockPeak = 0;
    size_t next = 0;
    for (int step = 0; step <= 80 * 30; ++step) {
        const float now = step / 30.0f;
        while (next < evs.size() && evs[next].t <= now) {
            const Ev& ev = evs[next++];
            const Entry e = ev.kind == kFlak ? flakEntry() : splashEntry(1088);
            stock.push_back({now + e.life, ev.kind == kFlak ? kSpritesStockPuff : kSpritesStockColumn});
            uint32_t victim = 0;
            const int row = show(s, ev.kind, e, ev.metres, now, &victim);
            if (victim) for (On& o : ours) if (o.until > now) { o.until = now; break; }   // (the model ends one; the pool ended the oldest)
            if (row) {
                const bool farOne = row == e.farRow;
                ours.push_back({now + e.life, ev.kind == kFlak ? (farOne ? kSpritesFarPuff : kSpritesNearPuff) : (farOne ? kSpritesFarColumn : kSpritesNearColumn)});
            }
        }
        long long a = 0, b = 0;
        for (const On& o : ours) if (o.until > now) a += o.sprites;
        for (const On& o : stock) if (o.until > now) b += o.sprites;
        oursPeak = (std::max)(oursPeak, a);
        stockPeak = (std::max)(stockPeak, b);
    }
    const Counts& f = state().n[kFlak];
    const Counts& p = state().n[kSplash];
    std::printf("cost: %zu bursts/splashes in 60 s; flak started %llu near / %llu far, recycled %llu, culled %llu; splash started %llu / %llu, recycled %llu, culled %llu\n",
                evs.size(), static_cast<unsigned long long>(f.startedNear), static_cast<unsigned long long>(f.startedFar), static_cast<unsigned long long>(f.recycled),
                static_cast<unsigned long long>(f.culled), static_cast<unsigned long long>(p.startedNear), static_cast<unsigned long long>(p.startedFar),
                static_cast<unsigned long long>(p.recycled), static_cast<unsigned long long>(p.culled));
    std::printf("cost: sprites alive at the peak (model): ours %lld, the game's for the same events %lld (%.1f %%); ours at most %d\n", oursPeak, stockPeak,
                100.0 * static_cast<double>(oursPeak) / static_cast<double>(stockPeak), s.flakMax * kSpritesNearPuff + s.splashMax * kSpritesNearColumn);
    expect(oursPeak <= static_cast<long long>(s.flakMax) * kSpritesNearPuff + static_cast<long long>(s.splashMax) * kSpritesNearColumn, "sprites within the caps");
    char text[600];
    line(text, sizeof text, 80.0f);
    std::printf("%s\n", text);
    delete u;
}
}  // namespace

int main() {
    lodChecks();
    dyeChecks();
    capChecks(kFlak, 500, 1.0f);
    capChecks(kSplash, 50, 1.0f);
    restartChecks();
    costModel();
    std::printf("flak_splash: %s (%d failed)\n", failures ? "FAIL" : "OK", failures);
    return failures ? 1 : 0;
}
