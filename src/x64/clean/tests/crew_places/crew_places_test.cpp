// crew_places_test.cpp - offline test of own/ships/crew_places.h: where the men at the guns and the walkers are. No game, no install.
//   crew_places_test [1..9]     exit 0 = every rule holds; a planted fault (crew_places.h plant) must exit 1
//   R1 guns train all round, slowly and faster than a man walks: nobody within 50 degrees of the barrels, at any moment
//   R2 every man on a free direction or on his way between two free neighbours, never in a gap of the ring; no free place = nobody
//   R3 two men of a mount apart; a gun that stands still: nobody moves; a small swing (10 degrees): nobody moves
//   D1 feet under kDryM over the sea, or a list over 50 degrees: not there
//   W1 a walker stays on his path and on the deck, moves at walking pace, goes both ways
//   W2 at the alarm he runs to the nearer end and is inside in time; stays inside; comes out after it, at the same door
//   H1 standing and walking men have their feet at the height of the deck
//   N1 nearestTo: the nearest within the distance, else none
//   F1 a figure is ours only while it stands where we put it: a new one at the same address is put to its place
//   T1 the cost of each rule in ns
#include "../../own/ships/crew_places.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
using namespace crew_places;

static int g_fail = 0;
static void check(bool ok, const char* what, double a = 0, double b = 0) { if (!ok && g_fail++ < 20) std::printf("FAIL %s (%.3f, %.3f)\n", what, a, b); }

static void turnRound(const Mount& m, int men, float rate, bool gaps) {
    Ring r;
    float gun = 0.0f;
    const float dt = 1.0f / 60.0f;
    for (int i = 0; i < 60 * 40; ++i) {
        gun = wrap(gun + (i < 60 * 25 ? rate : -rate) * dt);
        stepRing(r, m, gun, men, dt);
        for (int k = 0; k < r.men; ++k) {
            const float a = r.at[k];
            check(std::fabs(wrap(a - gun)) >= kBarrelClear - 0.002f, "R1 nobody in the barrels", wrap(a - gun), rate);
            const float place = (a < 0.0f ? a + kTurn : a) / kTurn * kDirs;
            const int low = static_cast<int>(std::floor(place)) % kDirs, high = (low + 1) % kDirs, near = static_cast<int>(std::lround(place)) % kDirs;
            check((m.free >> near & 1) != 0, "R2 on a free place", near, m.free);
            if (gaps && std::fabs(place - std::round(place)) > 0.49f) check((m.free >> low & 1) || (m.free >> high & 1), "R2 between free places", low, high);
        }
    }
}

int main(int argc, char** argv) {
    plant(argc > 1 ? std::atoi(argv[1]) : 0);
    const Mount open{10.0f, 5.0f, 20.0f, 1.5f, 4.0f, 0xFFFF}, side{-6.0f, 5.0f, 0.0f, 1.5f, 4.0f, 0x01FF}, few{0.0f, 5.0f, 0.0f, 2.3f, 4.0f, 0x8421}, none{0.0f, 5.0f, 0.0f, 1.5f, 4.0f, 0};
    for (const Mount* m : {&open, &side, &few})
        for (int men : {1, 2, 4}) for (float rate : {0.1f, 0.6f, 3.0f}) turnRound(*m, men, rate, m != &open);
    {
        Ring r; stepRing(r, none, 0.0f, 4, 0.1f);
        check(r.men == 0, "R2 no free place: nobody", r.men);
    }
    for (const Mount* m : {&open, &side, &few})
        for (int d = 0; d < 360; ++d) {                                    // R3 + R2, the plan itself
            int dirs[kMostCrew]; const float gun = wrap(static_cast<float>(d) * kPi / 180.0f);
            const int n = crewOf(*m, gun, 4, dirs);
            for (int k = 0; k < n; ++k) {
                check((m->free >> dirs[k] & 1) != 0, "R2 planned on a free place", dirs[k], d);
                for (int j = 0; j < k; ++j) {
                    const Stand a = standAt(*m, angleOf(dirs[k])), b = standAt(*m, angleOf(dirs[j]));
                    check(std::hypot(a.x - b.x, a.z - b.z) >= kApart - 1e-3f, "R3 two men apart", std::hypot(a.x - b.x, a.z - b.z));
                }
                const Stand s = standAt(*m, angleOf(dirs[k]));
                check(std::fabs(s.y - m->deckY) < 0.01f, "H1 a gunner's feet on the deck", s.y, m->deckY);
                check(std::fabs(std::hypot(s.x - m->x, s.z - m->z) - m->r) < 0.01f && s.faceX * (m->x - s.x) + s.faceZ * (m->z - s.z) > 0.99f * m->r, "H1 on the ring, facing the gun");
            }
            if (m == &open && tuning().ringOnly && tuning().clearOfBarrel) check(n == 4 && std::fabs(wrap(angleOf(dirs[0]) - gun - kPi)) < 0.2f, "R1 the gunner right behind the gun", n, d);
        }
    {
        Ring r; stepRing(r, open, 0.3f, 4, 0.02f);
        const Ring was = r;
        for (int i = 0; i < 200; ++i) stepRing(r, open, 0.3f + (i & 1 ? 0.17f : 0.0f), 4, 0.02f);
        for (int k = 0; k < 4; ++k) check(std::fabs(wrap(r.at[k] - was.at[k])) < 0.01f, "R3 a gun that hardly moves: the men stand still", r.at[k], was.at[k]);
    }
    check(canStand(3.0f, 1.0f) && canStand(0.5f, 0.8f), "D1 dry and upright: there");
    check(!canStand(0.2f, 1.0f) && !canStand(-4.0f, 1.0f), "D1 under water: nobody");
    check(!canStand(20.0f, 0.5f) && !canStand(20.0f, -1.0f), "D1 on her side: nobody");
    {
        const Point path[] = {{0, 3, 0}, {0, 3, 10}, {4, 3.4f, 14}, {4, 3.4f, 40}};
        const float length = lengthOf(path, 4), dt = 1.0f / 30.0f;
        Walker w; const Pace pace{};
        bool forward = false, back = false;
        Stand before = walkerAt(path, 4, 0.3f * length, 1);
        for (int i = 0; i < 30 * 120; ++i) {
            check(step(w, length, false, dt, 0.3f, pace), "W1 in peace he is to be seen");
            const Stand s = walkerAt(path, 4, w.s, w.way);
            check(w.s >= 0.0f && w.s <= length && s.x >= -1e-3f && s.x <= 4.001f && s.z >= -1e-3f && s.z <= 40.001f, "W1 on his path", s.x, s.z);
            check(s.y >= 2.99f && s.y <= 3.41f, "H1 a walker's feet on the deck", s.y);
            if (i) check(std::hypot(s.x - before.x, s.z - before.z) <= pace.walk * dt + 1e-3f, "W1 at walking pace", std::hypot(s.x - before.x, s.z - before.z));
            check(std::fabs(std::hypot(s.faceX, s.faceZ) - 1.0f) < 1e-3f, "W1 looks somewhere");
            forward |= w.way > 0; back |= w.way < 0; before = s;
        }
        check(forward && back, "W1 goes to and fro");
        for (float share : {0.1f, 0.45f, 0.55f, 0.9f}) {
            Walker a; step(a, length, false, dt, share, pace);
            const float from = a.s;
            float seen = 0.0f;
            for (int i = 0; i < 30 * 60; ++i) seen += step(a, length, true, dt, share, pace) ? dt : 0.0f;
            check(a.inside && seen <= 0.5f * length / pace.run + 0.2f, "W2 inside by the nearer door in time", seen, length);
            check(a.s == (from < 0.5f * length ? 0.0f : length), "W2 the nearer door", a.s, from);
            check(step(a, length, false, dt, share, pace) && std::fabs(a.s - (from < 0.5f * length ? 0.0f : length)) < 0.2f, "W2 out of the same door", a.s, from);
        }
        Walker late; check(!step(late, length, true, dt, 0.5f, pace) || !tuning().runInside, "W2 first seen at the alarm: inside");
    }
    {
        const Mount list[] = {{0, 0, 0, 1, 0, 0}, {5, 0, 0, 1, 0, 0}, {5, 0, 1, 1, 0, 0}};
        check(nearestTo(list, 3, 5.1f, 0, 0.2f, 1.5f) == 1 && nearestTo(list, 3, 5, 0, 0.9f, 1.5f) == 2 && nearestTo(list, 3, 20, 0, 0, 1.5f) == -1 && nearestTo(list, 0, 0, 0, 0, 9.0f) == -1, "N1 the nearest within reach");
    }
    {
        const Stand put = standAt(open, kPi);
        const float same[3] = {put.x, put.y, put.z + 0.001f}, middle[3] = {open.x, open.deckY, open.z};
        check(stillThere(put, same), "F1 our figure is known again");
        check(!stillThere(put, middle), "F1 a new figure in the middle of the mount is not taken for ours");
    }
    const auto cost = [](auto&& rule) {
        constexpr int kRounds = 200000;
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < kRounds; ++i) rule(i);
        return std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() / kRounds;
    };
    volatile float sink = 0.0f;
    Ring r; const Point path[] = {{0, 3, 0}, {0, 3, 10}, {4, 3.4f, 14}, {4, 3.4f, 40}}; Walker w;
    const double calm = cost([&](int) { stepRing(r, open, 0.3f, 4, 0.016f); sink = sink + r.at[0]; }), turning = cost([&](int i) { stepRing(r, open, wrap(0.01f * static_cast<float>(i % 628)), 4, 0.016f); sink = sink + r.at[0]; });
    const double walk = cost([&](int) { step(w, 42.0f, false, 0.016f, 0.3f, Pace{}); sink = sink + walkerAt(path, 4, w.s, w.way).x; }), stand = cost([&](int i) { sink = sink + (canStand(static_cast<float>(i & 7), 0.9f) ? 1.0f : 0.0f); });
    check(calm < 2000.0 && turning < 5000.0 && walk < 1000.0 && stand < 200.0, "T1 cheap", calm, turning);
    std::printf("crew_places: %s; ns: a mount of 4 men %.0f, turning %.0f, a walker %.0f, canStand %.1f\n", g_fail ? "FAIL" : "all hold", calm, turning, walk, stand);
    return g_fail ? 1 : 0;
}
