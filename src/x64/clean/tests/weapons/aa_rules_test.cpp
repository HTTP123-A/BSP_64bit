// aa_rules_test.cpp - own/weapons/aa/aa_rules.h ([aa] of bsp_ultra.ini) on made-up raids of the war. No game.
//   Built and run by aa_rules.py: once as it is (must pass), then once per plant /DAA_PLANT=1..4 (each must fail):
//     1 visuals   every round of a light AA mount draws its tracer again (the wall of tracers)
//     2 spread    no cap: every gun of a side takes the first plane it accepts (all on one plane until it falls)
//     3 merge     a merged round flies with the damage of one round (the equivalence of merge=k is lost)
//     4 ciws      a CIWS takes the nearest thing, planes as much as missiles
// Checks:
//   bands and tracers  names of the tables (arcade bulletclasses.lua): .50 / 20 mm / 25 mm / 40 mm / CIWS; 1 in 5 / 4 / 4 / 3 drawn, far away half that;
//                      of 10 Oerlikons at 7.5 rounds/s for 20 s, 1 in 4 drawn; the budget caps a second; one flak puff per mount and salvo.
//   danger             a torpedo bomber on its run (150 m high, 4 km, 90 m/s at the ship) before a dive bomber circling at 3 km, a plane
//                      flying away last; a dive bomber in its dive (3 km up, 120 m/s down at the ship) before the torpedo bomber farther out.
//   spread             12 light guns, 4 planes, every gun accepts every plane: no plane more than 3 guns, all 4 engaged; 8 guns of a side that
//                      accept only 2 planes: 4 / 4; heavy 5"/38 x 10, 6 planes: at most 4 groups (directors); a gun whose planes are full still fires.
//   ciws               a missile 1.2 km away before a plane 300 m away; of two missiles the one sooner there; nothing in reach: none.
//   merge (Monte-Carlo, fixed seeds, 20,000 planes each): damage per round fired (all cases, 3 %); rounds until a plane falls (6 %) where a plane
//                      needs at least 4 merged hits; the chance to down it within one pass is printed (it differs: see merge() below).
#include "../../own/weapons/aa/aa_rules.h"
#include <cstdio>
#include <cmath>
#include <vector>

#ifndef AA_PLANT
#define AA_PLANT 0
#endif

namespace {
using namespace aafire;
int failures = 0;
void expect(bool ok, const char* what, double a = 0, double b = 0) {
    if (!ok) { ++failures; std::printf("FAIL %s (%g, %g)\n", what, a, b); }
}

// ---- what the game does with the rules (gun_fire.h aaRound, shells.h burst, xmixed864fe0r_01.cpp, gunners.h ciwsStep), with the plants
int every(const Settings& s, Band b, float camera) {
#if AA_PLANT == 1
    (void)s; (void)b; (void)camera; return 1;
#else
    return tracerEvery(s, b, camera);
#endif
}
int pick(int count, const std::vector<std::vector<bool>>& accepts, int gun, const int* engaged, int cap, bool ciws) {
#if AA_PLANT == 2
    cap = 1 << 30;
#endif
    return pickTarget(count, [&](int i) { return accepts[gun][i]; }, engaged, cap, ciws);
}
float mergedDamage(int k) {
#if AA_PLANT == 3
    (void)k; return 1.0f;
#else
    return static_cast<float>(k);
#endif
}
int ciws(const Threat* t, int n, float reach) {
#if AA_PLANT == 4
    int best = -1;
    for (int i = 0; i < n; ++i) if (t[i].distance < reach && (best < 0 || t[i].distance < t[best].distance)) best = i;
    return best;
#else
    return ciwsPick(t, n, reach);
#endif
}

void bandsAndTracers() {
    const Settings s;
    expect(bulletBand(".5 cal twin AA mg") == kMg, ".50 is a machine gun");
    expect(bulletBand("13mm/76 AA") == kMg, "13 mm is a machine gun");
    expect(bulletBand("20mm/70 Oerlikon AA") == kLight, "20 mm is light");
    expect(bulletBand("25mm/60 AA") == kLight, "25 mm is light");
    expect(bulletBand("28mm quad AA") == kLight, "1.1 in is light");
    expect(bulletBand("40mm Bofors AA") == kMedium, "40 mm is medium");
    expect(bulletBand("CIWS") == kCiws && bulletBand("CIWS 30mm") == kCiws, "CIWS");
    expect(bulletBand(nullptr) == kLight && bulletBand("strange gun") == kLight, "unknown is light");
    expect(every(s, kMg, 500) == 5 && every(s, kLight, 500) == 4 && every(s, kMedium, 500) == 3, "1 in 5 / 4 / 3 near", every(s, kLight, 500));
    expect(every(s, kLight, 4000) == 8, "far away half as many", every(s, kLight, 4000));
    // 10 Oerlikons, 7.5 rounds a second each, 20 s: a quarter drawn
    int drawn = 0, fired = 0;
    for (int gun = 0; gun < 10; ++gun)
        for (uint32_t round = 0; round < 150; ++round, ++fired) drawn += isDrawn(round, every(s, kLight, 600));
    expect(drawn == 10 * 38 && fired == 1500, "1 in 4 rounds of a 20 mm mount drawn (38 of 150 each)", drawn, fired);
    expect(isDrawn(0, 4) && !isDrawn(1, 4) && !isDrawn(3, 4) && isDrawn(4, 4), "the pattern starts with a tracer");
    // the budget: 400 tries in one second, at most 160
    Budget b;
    int taken = 0;
    for (int i = 0; i < 400; ++i) taken += b.take(12.0f + i * 0.002f, s.tracersPerSecond);
    expect(taken == 160, "budget of a second", taken);
    expect(b.take(13.01f, s.tracersPerSecond), "a new second, a new budget");
    // flak: a twin 5"/38 fires both barrels within 0.1 s: one puff; the next salvo 3 s later: another
    float last = -1.0f;
    int puffs = 0;
    for (const float t : {10.0f, 10.08f, 13.0f, 13.1f, 16.0f}) if (puffDue(last, t, s.puffWindow)) { ++puffs; last = t; }
    expect(puffs == 3, "one puff per salvo of a mount", puffs);
    expect(puffDue(50.0f, 2.0f, s.puffWindow), "a puff of a mission before (clock went back) does not block");
}

void danger() {
    // ship at 0; positions relative to it
    const float torpedoRun = timeToArrive({4000, 150, 0}, {-90, 0, 0});          // 44 s
    const float circling = timeToArrive({0, 3000, 3000}, {80, 0, 0});            // not closing
    const float leaving = timeToArrive({1500, 500, 0}, {100, 0, 0});
    const float diving = timeToArrive({600, 3000, 0}, {-25, -120, 0});           // ~25 s
    const float torpedoFar = timeToArrive({6000, 150, 0}, {-90, 0, 0});          // 67 s
    expect(torpedoRun < circling, "a torpedo bomber on its run before a circling dive bomber", torpedoRun, circling);
    expect(circling > 1000 && leaving > 1000, "planes not coming closer are last");
    expect(diving < torpedoFar, "a dive bomber in its dive before a torpedo bomber farther out", diving, torpedoFar);
    expect(timeToArrive({0.5f, 0, 0}, {0, 0, 0}) == 0.0f, "overhead: now");
}

struct Spread { std::vector<int> targetOf, engaged; };
Spread assign(bool heavy, int guns, int planes, const std::vector<std::vector<bool>>& accepts, const std::vector<bool>& isCiws) {
    const Settings s;
    Spread r{std::vector<int>(guns, -1), std::vector<int>(planes, 0)};
    const int cap = capPerTarget(heavy, guns, planes, s);
    for (int g = 0; g < guns; ++g) {
        const int t = pick(planes, accepts, g, r.engaged.data(), cap, isCiws[g]);
        r.targetOf[g] = t;
        if (t >= 0) ++r.engaged[t];
    }
    return r;
}
void spread() {
    {   // 12 light guns, 4 planes, all accepted
        const std::vector<std::vector<bool>> all(12, std::vector<bool>(4, true));
        const Spread r = assign(false, 12, 4, all, std::vector<bool>(12, false));
        int most = 0, engaged = 0;
        for (const int e : r.engaged) { most = e > most ? e : most; engaged += e > 0; }
        expect(most <= 3, "no plane takes more than 3 of 12 guns", most);
        expect(engaged == 4, "all 4 planes engaged", engaged);
    }
    {   // a side of 8 guns sees 2 of 5 planes (the others are on the other side)
        std::vector<std::vector<bool>> side(8, std::vector<bool>(5, false));
        for (auto& g : side) g[1] = g[3] = true;
        const Spread r = assign(false, 8, 5, side, std::vector<bool>(8, false));
        expect(r.engaged[1] >= 2 && r.engaged[3] >= 2, "both planes of the side engaged", r.engaged[1], r.engaged[3]);
        int silent = 0;
        for (const int t : r.targetOf) silent += t < 0;
        expect(silent == 0, "no gun silent", silent);
    }
    {   // heavy: ten 5"/38 against six planes: at most 4 groups (Mk 37 directors)
        const std::vector<std::vector<bool>> all(10, std::vector<bool>(6, true));
        const Spread r = assign(true, 10, 6, all, std::vector<bool>(10, false));
        int groups = 0;
        for (const int e : r.engaged) groups += e > 0;
        expect(groups >= 2 && groups <= 4, "heavy AA in 2-4 director groups", groups);
    }
    {   // 3 guns, 3 planes, cap 2: gun 3 accepts only plane 0, which 2 guns hold: it still fires at plane 0
        std::vector<std::vector<bool>> a(3, std::vector<bool>(3, true));
        a[2] = {true, false, false};
        const Settings s;
        std::vector<int> engaged{2, 0, 0};
        expect(pick(3, a, 2, engaged.data(), capPerTarget(false, 3, 3, s), false) == 0, "a gun whose planes are full fires at the best it accepts");
    }
    {   // a CIWS takes the best even when it is full
        const std::vector<std::vector<bool>> all(1, std::vector<bool>(3, true));
        std::vector<int> engaged{9, 0, 0};
        expect(pick(3, all, 0, engaged.data(), 2, true) == 0, "a CIWS takes the most dangerous without a cap");
    }
}

void ciwsChoice() {
    const Threat t[] = {{false, 300.0f, 4.0f}, {true, 1200.0f, 5.0f}, {true, 800.0f, 3.5f}};
    expect(ciws(t, 3, 1500.0f) == 2, "the missile sooner there", ciws(t, 3, 1500.0f));
    expect(ciws(t, 2, 1500.0f) == 1, "a missile before a nearer plane", ciws(t, 2, 1500.0f));
    expect(ciws(t, 3, 200.0f) == -1, "nothing in reach");
    const Threat planes[] = {{false, 900.0f, 30.0f}, {false, 700.0f, 1000.0f}};
    expect(ciws(planes, 2, 1000.0f) == 0, "the plane coming in before the one going away");
}

// ---- merge: Monte-Carlo
struct Random {
    uint64_t s;
    double next() { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return static_cast<double>(s >> 11) * (1.0 / 9007199254740992.0); }
};
struct Outcome { double meanRounds, killInPass, damagePerRound; };
// rounds of one mount fired at one plane of `hp` until it falls; a pass = `pass` rounds (the time the plane is in reach). Every round hits on its
// own (a pessimistic model: in the game the aim error drifts over seconds, so rounds of one burst hit together, as a merged round does)
Outcome shoot(int k, double hp, double dMin, double dMax, double p, int pass, uint64_t seed) {
    Random r{seed};
    constexpr int kPlanes = 20000;
    double rounds = 0, damage = 0;
    int inPass = 0;
    for (int plane = 0; plane < kPlanes; ++plane) {
        double left = hp;
        int n = 0;
        for (;;) {
            const uint32_t before = static_cast<uint32_t>(n++);
            if (!flies(before, k)) continue;
            if (r.next() < p) {
                const double d = (dMin + (dMax - dMin) * r.next()) * mergedDamage(k);
                left -= d;
                damage += d;
            }
            if (left <= 0) break;
            if (n > 200000) break;
        }
        rounds += n;
        inPass += n <= pass;
    }
    return {rounds / kPlanes, static_cast<double>(inPass) / kPlanes, damage / rounds};
}
// merge=k gives the same damage per round fired in every case, and the same mean time to down a plane (6 %) where a plane needs at least
// 4 merged hits (hp >= 4 k dMax); with fewer, overkill of the big merged hits makes it slower (printed, not held). The chance to down a plane
// within one pass is NOT the same (printed): k-fold hits are lumpier (e.g. 40 mm vs a heavy bomber 0.6 % -> 4-7 %). So merge is no
// equivalent of the fire, only of its mean: it stays 1 (off) unless a flight shows that the shots themselves, not their effects, cost the frames.
void merge() {
    struct Case { const char* name; double hp, dMin, dMax, p; int pass; };
    const Case cases[] = {
        {"20 mm vs fighter", 150, 25, 30, 0.04, 150},     // arcade 20 mm 25-30, a 20 s pass at 7.5 rounds/s
        {"20 mm vs bomber", 400, 25, 30, 0.04, 300},
        {"25 mm vs bomber", 400, 30, 35, 0.03, 300},
        {"40 mm vs bomber", 400, 40, 45, 0.03, 120},
        {"40 mm vs heavy", 900, 40, 45, 0.03, 400},
        {".50 vs fighter", 150, 20, 25, 0.05, 200},
    };
    int held = 0;
    for (const Case& c : cases) {
        const Outcome one = shoot(1, c.hp, c.dMin, c.dMax, c.p, c.pass, 0x1234567ull);
        for (const int k : {2, 3}) {
            const Outcome m = shoot(k, c.hp, c.dMin, c.dMax, c.p, c.pass, 0x89ABCDEFull + k);
            const double ratio = m.meanRounds / one.meanRounds, perRound = m.damagePerRound / one.damagePerRound;
            const bool fine = c.hp >= 4.0 * k * c.dMax;
            std::printf("merge %d %-17s damage/round %.3f  rounds to kill %7.1f / %7.1f (%.3f), kill in a pass %.3f / %.3f%s\n", k, c.name, perRound,
                        m.meanRounds, one.meanRounds, ratio, m.killInPass, one.killInPass, fine ? "" : "  (fewer than 4 merged hits: not held)");
            expect(std::fabs(perRound - 1.0) < 0.03, "merge: damage per round fired", m.damagePerRound, one.damagePerRound);
            if (!fine) continue;
            ++held;
            expect(std::fabs(ratio - 1.0) < 0.06, "merge: mean rounds to kill", m.meanRounds, one.meanRounds);
        }
    }
    expect(held >= 4, "merge: enough cases held", held);
}
}  // namespace

int main() {
    bandsAndTracers();
    danger();
    spread();
    ciwsChoice();
    merge();
    std::printf(failures ? "aa_rules: %d FAILED\n" : "aa_rules: all right\n", failures);
    return failures != 0;
}
