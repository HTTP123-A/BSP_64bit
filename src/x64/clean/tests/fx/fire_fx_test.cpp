// fire_fx_test.cpp - offline test of own/fx/fire_fx.h (no game). fire_fx_test.exe [plant number]: exit 0 = every rule holds, 1 = a rule broke.
// Built and run by fire_fx.py (with its plants 1-6, each must fail).
#define FIRE_FX_TEST 1
#include "../../own/fx/fire_fx.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace fire_fx;
static int g_failed = 0;
static void expect(bool ok, const char* what) {
    std::printf("%-4s %s\n", ok ? "ok" : "FAIL", what);
    if (!ok) ++g_failed;
}
static ShipView ship(uintptr_t key, float x, float z, float fireS, float massT = 10000.0f, bool sinking = false) {
    return {key, {x, 0.0f, z}, fireS, massT, sinking};
}
static int countRows(const Starts& out, int first, int last) {
    int n = 0;
    for (int i = 0; i < out.count; ++i) n += out.items[i].row >= first && out.items[i].row <= last;
    return n;
}

// T1 patch cap: 20 ships sink one after the other, all burning
static void patchCap() {
    Settings set; State s; Starts out; const V3 eye{0, 50, -2000}; const Wind w;
    const Caps caps = capsOf(set.quality);
    int most = 0, mostBurning = 0;
    for (int i = 0; i < 20; ++i) {
        ShipView v[2] = {ship(100 + i, 300.0f * i, 0, 80.0f), ship(100 + i, 300.0f * i, 0, 80.0f, 10000.0f, true)};
        plan(s, set, &v[0], 1, eye, w, 10.0f * i, out);
        plan(s, set, &v[1], 1, eye, w, 10.0f * i + 1.0f, out);
        int burning = 0; const int live = livePatches(s, 10.0f * i + 1.0f, &burning);
        most = std::max(most, live), mostBurning = std::max(mostBurning, burning);
    }
    char t[160];
    std::snprintf(t, sizeof t, "T1 patch cap: live patches at most %d (cap %d), burning at most %d (cap %d)", most, caps.patches, mostBurning, caps.burning);
    expect(most <= caps.patches && mostBurning <= caps.burning && most > 0, t);
}

// T2 smoke only from ships with fire: a sinking ship without fire makes no column; one with fire does
static void smokeOnlyWithFire() {
    Settings set; set.oilFire = false; const V3 eye{0, 50, -1500}; const Wind w;
    State a; Starts out; ShipView cold = ship(1, 0, 0, 0.0f, 10000.0f, true);
    int coldPuffs = 0;
    for (int i = 0; i < 40; ++i) { plan(a, set, &cold, 1, eye, w, 0.5f * i, out); coldPuffs += countRows(out, kColumnBase, kColumnFar); }
    State b; ShipView hot = ship(2, 0, 0, 50.0f);
    int hotPuffs = 0;
    for (int i = 0; i < 40; ++i) { plan(b, set, &hot, 1, eye, w, 0.5f * i, out); hotPuffs += countRows(out, kColumnBase, kColumnFar); }
    char t[160];
    std::snprintf(t, sizeof t, "T2 smoke only with fire: column puffs of a ship without fire %d (want 0), with fire %d (want > 0)", coldPuffs, hotPuffs);
    expect(coldPuffs == 0 && hotPuffs > 0, t);
}

// T3 the column leans down the wind (two winds): the highest puff is downwind of the base puff
static void bendWithWind() {
    const float winds[2][2] = {{1.0f, 0.0f}, {0.0f, -1.0f}};
    bool ok = true; char t[200]; float along[2] = {};
    for (int k = 0; k < 2; ++k) {
        Settings set; set.oilFire = false; State s; Starts out; const V3 eye{-1500, 100, -1500};
        Wind w; w.x = winds[k][0], w.z = winds[k][1], w.speed = 8.0f;
        ShipView v = ship(7, 0, 0, 130.0f);
        V3 base{0, 0, 0}, top{0, -1, 0};
        for (int i = 0; i < 4; ++i) {
            plan(s, set, &v, 1, eye, w, 0.3f * i, out);
            for (int j = 0; j < out.count; ++j) {
                if (out.items[j].row == kColumnBase) base = out.items[j].at;
                if (out.items[j].at.y > top.y) top = out.items[j].at;
            }
        }
        along[k] = (top.x - base.x) * w.x + (top.z - base.z) * w.z;
        ok = ok && top.y > 100.0f && along[k] > 0.5f * (top.y - base.y);
    }
    std::snprintf(t, sizeof t, "T3 bend with the wind: top puff downwind of the base by %.0f m (wind +x) and %.0f m (wind -z)", along[0], along[1]);
    expect(ok, t);
}

// T4 the fill budget: 5 burning ships, cameras from 100 m to 15 km (and a plane at 150 m/s across the columns), 5 minutes each
static double worstMs(int quality, bool moving, float* worstAt) {
    Settings set; set.quality = quality;
    Wind w; w.speed = 8.0f;
    double worst = 0.0;
    const float spots[] = {100, 250, 400, 600, 900, 1300, 2000, 3000, 4500, 7000, 10000, 15000};
    for (float d : spots) {
        State s; Starts out;
        ShipView v[5];
        for (int i = 0; i < 5; ++i) v[i] = ship(10 + i, 400.0f * i, 300.0f * (i % 2), 130.0f, 30000.0f, i == 4);
        for (int step = 0; step < 300 * 4; ++step) {
            const float now = 0.25f * step;
            V3 eye{400.0f, 60.0f, -d};
            if (moving) eye = {-6000.0f + 150.0f * now, 300.0f, d * 0.05f};
            plan(s, set, v, 5, eye, w, now, out);
            const double ms = budgetMs(liveShare(s, eye, set.fovDeg));
            if (ms > worst) worst = ms, *worstAt = d;
        }
    }
    return worst;
}
static void fillBudget() {
    float at = 0, atM = 0, atL = 0;
    const double ms = worstMs(1, false, &at), msLow = worstMs(0, false, &atL), msMoving = worstMs(1, true, &atM);
    char t[300];
    std::snprintf(t, sizeof t, "T4 fill budget, GTX 1650 1080p, 5 burning ships: Medium worst %.2f ms (camera %.0f m), Low %.2f ms, plane across the "
                  "columns %.2f ms; limit 0.40 ms (half-res target: Medium cap %.2f ms)", ms, at, msLow, msMoving, budgetMs(capsOf(1).fillScreens, kGtx1650PixPerS, kScreenPix1080, true));
    expect(ms <= 0.40 && msLow <= 0.40 && msMoving <= 0.40, t);
}

// T5 LOD cull: a camera 30 km off starts nothing; 8 km off only far rows
static void lodCull() {
    Settings set; const Wind w;
    ShipView v[2] = {ship(1, 0, 0, 130.0f), ship(2, 0, 0, 130.0f, 10000.0f, true)};
    State a; Starts out; int far = 0, any30 = 0, near8 = 0;
    for (int i = 0; i < 80; ++i) { plan(a, set, v, 1, V3{0, 50, -30000}, w, 0.25f * i, out); any30 += out.count; }
    State b;
    for (int i = 0; i < 80; ++i) {
        plan(b, set, v, 2, V3{0, 50, -8000}, w, 0.25f * i, out);
        far += countRows(out, kColumnFar, kColumnFar) + countRows(out, kOilSmokeFar, kOilSmokeFar);
        near8 += countRows(out, kColumnBase, kColumnTop) + countRows(out, kFlamesS, kFlamesL);
    }
    char t[160];
    std::snprintf(t, sizeof t, "T5 LOD: at 30 km %d starts (want 0); at 8 km far rows %d (want > 0), near rows %d (want 0)", any30, far, near8);
    expect(any30 == 0 && far > 0 && near8 == 0, t);
}

// T6 a patch burns burn_s, its film is gone kFilmAfterS later; T7 it drifts with 3 % of the wind
static void burnOutAndDrift() {
    Settings set; set.smokeColumn = false; State s; Starts out; const V3 eye{0, 50, -800};
    Wind w; w.x = 0.0f, w.z = 1.0f, w.speed = 10.0f;
    ShipView v[2] = {ship(5, 0, 0, 60.0f), ship(5, 0, 0, 60.0f, 20000.0f, true)};
    plan(s, set, &v[0], 1, eye, w, 0.0f, out);
    plan(s, set, &v[1], 1, eye, w, 1.0f, out);
    int flamesEarly = 0, flamesLate = 0; float z = 0;
    for (int i = 8; i < 4 * 600; ++i) {
        const float now = 0.25f * i;
        plan(s, set, nullptr, 0, eye, w, now, out);
        const int f = countRows(out, kFlamesS, kFlamesL);
        if (now < set.burnS - 5.0f) flamesEarly += f; else if (now > set.burnS + 5.0f) flamesLate += f;
        if (now <= 100.0f) for (const Patch& p : s.patches) if (p.live) z = p.z;
    }
    const int left = livePatches(s, 600.0f);
    char t[220];
    std::snprintf(t, sizeof t, "T6 burn out: flames before %.0f s %d (want > 0), after %d (want 0), patches left at 600 s %d (want 0)", set.burnS, flamesEarly, flamesLate, left);
    expect(flamesEarly > 0 && flamesLate == 0 && left == 0, t);
    const float want = 10.0f * kOilDrift * 99.0f;
    std::snprintf(t, sizeof t, "T7 drift: the patch moved %.1f m down the wind in 99 s (want %.1f)", z, want);
    expect(std::fabs(z - want) < 0.1f * want, t);
}

// T9 handles: every started puff (the test gives it a handle as the game side does) is let go or ended exactly once, also over a new mission
static void handlesBalance() {
    Settings set; State s; Starts out; Wind w; w.speed = 8.0f;
    ShipView v[3] = {ship(1, 0, 0, 130.0f), ship(2, 500, 0, 60.0f), ship(3, 900, 200, 90.0f, 20000.0f, true)};
    uint32_t next = 1; long started = 0, done = 0;
    auto run = [&](float t0, int steps) {
        for (int i = 0; i < steps; ++i) {
            const float now = t0 + 0.25f * i;
            const V3 eye{-3000.0f + 20.0f * i, 200.0f, -100.0f};
            plan(s, set, v, 3, eye, w, now, out);
            done += out.endCount + out.releaseCount;
            for (int j = 0; j < out.count; ++j) { s.puffs[out.items[j].slot].handle = next++; ++started; }
        }
    };
    run(0.0f, 1200);
    run(5.0f, 1);                                                      // a new mission: the clock went back
    plan(s, set, nullptr, 0, V3{0, 0, 0}, w, 400.0f, out);
    done += out.endCount + out.releaseCount;
    char t[160];
    std::snprintf(t, sizeof t, "T9 handles: %ld started, %ld let go or ended (want equal, > 0)", started, done);
    expect(started > 0 && started == done, t);
}

// T10 the mission ends (shared/mission_end.h) with puffs alive: forgetAll hands out every handle once and leaves nothing for the next mission
static void missionEnds() {
    Settings set; State s; Starts out; Wind w; w.speed = 8.0f;
    ShipView v[2] = {ship(1, 0, 0, 130.0f), ship(2, 500, 0, 60.0f)};
    uint32_t next = 1; long started = 0, done = 0;
    for (int i = 0; i < 400; ++i) {
        plan(s, set, v, 2, V3{-1000.0f, 200.0f, -100.0f}, w, 0.25f * i, out);
        done += out.endCount + out.releaseCount;
        for (int j = 0; j < out.count; ++j) { s.puffs[out.items[j].slot].handle = next++; ++started; }
    }
    const long alive = started - done;
    forgetAll(s, out);
    const int let = out.releaseCount; int left = 0;
    for (const Puff& p : s.puffs) left += p.live || p.handle != 0;
    plan(s, set, nullptr, 0, V3{0, 0, 0}, w, 200.0f, out);             // the next mission, its clock ahead of the old one's: nothing comes back
    char t[160];
    std::snprintf(t, sizeof t, "T10 mission end: %ld alive, %d let go (want equal, > 0), %d left", alive, let, left);
    expect(alive > 0 && let == alive && left == 0 && out.releaseCount == 0 && out.endCount == 0, t);
}

// T8 the contract with the layer: rows inside the range, names and rows once each, sizes grow
static void contract() {
    bool ok = kLookCount <= kLastEffect - kFirstEffect + 1;
    for (int i = 0; i < kLookCount; ++i) {
        ok = ok && kLooks[i].row >= kFirstEffect && kLooks[i].row <= kLastEffect && kLooks[i].size1 >= kLooks[i].size0 && kLooks[i].lifeS > 0;
        for (int j = 0; j < i; ++j) ok = ok && kLooks[i].row != kLooks[j].row && std::strcmp(kLooks[i].name, kLooks[j].name) != 0;
    }
    expect(ok, "T8 looks: rows inside 1120-1139, each row and name once, sizes grow");
}

// --dump: one scene for tools/fx/fire/preview.py (offline picture): three burning ships (1, 2, 3 fires; the last steams at 8 m/s), one that sank
// burning; wind +x 8 m/s; the puffs and patches alive after 150 s, as lines "puff row x y z age" and "patch x z radius burning"
static int dump() {
    Settings set; set.quality = 2; State s; Starts out; Wind w; w.speed = 8.0f;
    const V3 eye{600.0f, 120.0f, -2600.0f};
    for (int i = 0; i <= 600; ++i) {
        const float now = 0.25f * i;
        ShipView v[4] = {ship(1, 0, 0, 30.0f), ship(2, 700, 150, 70.0f), ship(3, 1400.0f - 8.0f * now, -100, 130.0f, 40000.0f), ship(4, -500, 300, 0.0f, 20000.0f, now > 20.0f)};
        if (now < 20.0f) v[3].fireS = 60.0f;
        plan(s, set, v, 4, eye, w, now, out);
    }
    for (const Puff& p : s.puffs) if (p.live) std::printf("puff %d %.1f %.1f %.1f %.2f\n", p.row, p.at.x, p.at.y, p.at.z, 150.0f - p.born);
    for (const Patch& p : s.patches) if (p.live) std::printf("patch %.1f %.1f %.1f %d\n", p.x, p.z, patchRadius(p, 150.0f), p.burning && 150.0f < p.burnUntil ? 1 : 0);
    return 0;
}

int main(int argc, char** argv) {
    if (argc > 1 && std::strcmp(argv[1], "--dump") == 0) return dump();
    g_plant = argc > 1 ? std::atoi(argv[1]) : 0;
    if (g_plant) std::printf("plant %d\n", g_plant);
    patchCap();
    smokeOnlyWithFire();
    bendWithWind();
    fillBudget();
    lodCull();
    burnOutAndDrift();
    handlesBalance();
    missionEnds();
    contract();
    std::printf("fire_fx: %s (%d failed)\n", g_failed ? "FAIL" : "PASS", g_failed);
    return g_failed ? 1 : 0;
}
