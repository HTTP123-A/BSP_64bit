// bomb_dodge_test.cpp - the rules of own/weapons/bomb_spread.h and own/ai/bomb_dodge.h. argv[1] = a planted fault (run.py --plant): it must then fail.
#include "../../own/ai/bomb_dodge.h"
#include "../../own/weapons/bomb_spread.h"
#include <cstdio>
#include <cstring>
#include <random>
using namespace bomb_dodge;
static const char* g_plant = "";
static bool plant(const char* name) { return !std::strcmp(g_plant, name); }
static int g_bad = 0;
static void hold(bool ok, const char* what) { if (!ok) { ++g_bad; std::printf("FAIL %s\n", what); } }
static bool near(float a, float b, float off) { return std::fabs(a - b) <= off; }
static std::mt19937 g_random(7);
static float even() { return std::uniform_real_distribution<float>(0.0f, 1.0f)(g_random); }

static void spreadRules() {
    using namespace bomb_spread;
    hold(!isLevelDrop(plant("low") ? 700.0f : 625.0f, 0.0f, 90.0f), "a drop from 600 m stays the game's");
    hold(isLevelDrop(1300.0f, -5.0f, 90.0f) && !isLevelDrop(1300.0f, plant("dive") ? -5.0f : -60.0f, 90.0f), "a dive stays the game's");
    hold(share(kLowest) == 0.0f && share(kWhole) == 1.0f && share(6000.0f) == 1.0f, "nothing at the lowest height, whole from kWhole on");
    float before = 0.0f;
    for (float h = 0.0f; h <= 6000.0f; h += 50.0f) { hold(radiusAt(h) >= before, "the ring grows with the height"); before = radiusAt(h); }
    // the ring holds half to two thirds of the bombs, the game's own scatter with them
    for (const float h : {1000.0f, 1500.0f, 2250.0f, 3000.0f}) {
        int in = 0;
        constexpr int kBombs = 20000;
        for (int i = 0; i < kBombs; ++i) {
            const Miss own = ofBomb(h, even(), even()), game = missOf(kGameBomb * h, even(), even());
            if (std::hypot(own.x + game.x, own.z + game.z) < radiusAt(h) * (plant("ring") ? 0.6f : 1.0f)) ++in;
        }
        hold(in > kBombs / 2 && in < kBombs * 2 / 3, "the ring holds half to two thirds");
    }
    // a bomb with the push lands where the miss says (steps of the game, 1/20 s)
    const Miss miss{80.0f, -45.0f}, push = pushFor(miss, plant("push") ? 20.0f : secondsToFall(2250.0f, 0.0f));
    float x = 0.0f, z = 0.0f, y = 2250.0f, vx = 0.0f, vy = 0.0f, vz = 0.0f;
    while (y > 0.0f) { vx += push.x * 0.05f; vz += push.z * 0.05f; vy -= 9.81f * 0.05f; x += vx * 0.05f; y += vy * 0.05f; z += vz * 0.05f; }
    hold(near(x, miss.x, 2.0f) && near(z, miss.z, 2.0f), "the push carries the bomb to its miss");
    hold(crewFactor(0) > crewFactor(1) && crewFactor(1) > crewFactor(2) && crewFactor(2) > crewFactor(4) && crewFactor(5) == 0.0f && crewFactor(9) == 0.0f, "better crews aim better, elite as before");
    strength() = 0.0f;
    hold(ofBomb(3000.0f, 0.3f, 0.3f).x == 0.0f, "spread=0 is the game's scatter");
    strength() = 1.0f;
}

static void dodgeRules() {
    // steering: 90 degrees at 0.05 rad/s = 31.4 s and a circle of 300 m
    const Hull ship{{0.0f, 0.0f}, 0.0f, 15.0f, 0.05f, 130.0f};
    const Pose right = after(ship, kRight, 31.416f, true), left = after(ship, kLeft, 31.416f, true);
    hold(near(right.place.x, 300.0f, 1.0f) && near(right.place.y, 300.0f, 1.0f) && near(left.place.x, -300.0f, 1.0f) && near(right.heading, 1.5708f, 0.01f), "a hard turn is a circle, right is right");
    // the sticks: bombs fall on the ship, 20 s from now, a bit to the right of its way
    const auto drop = [](float x, float y, float now, float hits) { Stick s; for (int i = -10; i < 10; ++i) s.add({x, y + 4.0f * static_cast<float>(i)}, now, hits); return s; };
    const Stick onUs = drop(20.0f, 300.0f, 0.0f, 20.0f), far = drop(900.0f, 300.0f, 0.0f, 20.0f);
    hold(onUs.bombs == 20 && near(onUs.centre.y, 298.0f, 1.0f) && near(onUs.reach(), 34.6f, 1.0f), "one stick from its bombs");
    hold(!isSeen(onUs, plant("blind") ? 5.0f : 2.0f, 2) && isSeen(onUs, 5.0f, 2) && secondsToSee(5) < secondsToSee(1), "it is seen some seconds after the release, sooner by a good crew");
    hold(threatens(ship, onUs, 5.0f) && !threatens(ship, plant("far") ? onUs : far, 5.0f), "only bombs that fall near are a threat");
    hold(!threatens({ship.place, 0.0f, plant("stands") ? 15.0f : 0.5f, 0.05f, 130.0f}, drop(0.0f, plant("stands") ? 225.0f : 0.0f, 0.0f, 20.0f), 5.0f), "a ship that stands does not dodge");
    hold(!threatens(ship, onUs, 18.0f), "too late for the rudder");
    hold(choose(ship, onUs, 5.0f, kSteady, true, true, kRight) == (plant("into") ? kRight : kLeft), "away from the bombs");
    hold(choose(ship, onUs, 5.0f, kSteady, plant("shore"), true, kRight) == kRight, "land on the left: to the right");
    hold(choose(ship, onUs, 5.0f, kSteady, false, false, kRight) == kSteady, "no room: go on");
    const Stick middle = drop(0.0f, 300.0f, 0.0f, 20.0f);
    hold(choose(ship, middle, 5.0f, kSteady, true, true, kLeft) == kLeft && choose(ship, middle, 5.0f, kSteady, true, true, kRight) == kRight, "in the middle: its own way");
    hold(choose(ship, middle, 5.0f, kRight, true, true, plant("swing") ? kRight : kLeft) == (plant("swing") ? kLeft : kRight), "it does not swing from one side to the other");
    // a neighbour on the right, 300 m off, on the same course
    const Hull beside{{300.0f, 60.0f}, 0.0f, 15.0f, 0.05f, 60.0f};
    hold(meets(ship, kRight, beside, 30.0f) && !meets(ship, plant("neighbour") ? kRight : kLeft, beside, 30.0f) && !meets(ship, kSteady, beside, 30.0f), "not into the ship beside it");
}

// the shares of DESIGN.md: hits per bomb of a computer crew against a ship under way. The bombers come from astern; their own aim (78 m along the run)
// and the drift of the game (0.0306 h across, 0.0122 h along, even) as measured in the flights of altitude2/dodge; hull with 28 m round it (a near miss counts)
static float hits(float height, const Hull& hull, float beam, bool byHand, bool dodges = true) {
    const float fall = bomb_spread::secondsToFall(height, 0.0f);
    int in = 0;
    constexpr int kRuns = 3000, kBombs = 20;
    for (int run = 0; run < kRuns; ++run) {
        const bomb_spread::Miss crew = byHand ? bomb_spread::missOf(0.015f * height, even(), even()) : bomb_spread::ofCrew(height, 2, 1.0f, even(), even()), game = bomb_spread::missOf(78.0f, even(), even());
        Hull ship = hull;
        const Place goal = ahead(ship.place, ship.heading, ship.speed * fall);   // the lead of the bomb sight
        Stick stick;
        Place bombs[kBombs];
        for (int i = 0; i < kBombs; ++i) {
            const bomb_spread::Miss own = bomb_spread::ofBomb(height, even(), even());
            const Place on = ahead(goal, 0.0f, 52.0f * (static_cast<float>(i) / 19.0f - 0.5f));
            bombs[i] = {on.x + crew.x + own.x + 0.0612f * height * (even() - 0.5f), on.y + crew.z + (byHand ? 0.0f : game.z) + own.z + 0.0244f * height * (even() - 0.5f)};
            stick.add(bombs[i], 0.0f, fall);
        }
        const float seen = secondsToSee(2);
        Hull then = ship;
        then.place = ahead(ship.place, ship.heading, ship.speed * seen);
        const int side = dodges && threatens(then, stick, seen) ? choose(then, stick, seen, kSteady, true, true, kRight) : kSteady;
        const Pose end = after(then, side, fall - seen);
        const float s = std::sin(end.heading), c = std::cos(end.heading);
        for (const Place& b : bombs) {
            const float dx = b.x - end.place.x, dy = b.y - end.place.y;
            if (std::fabs(dx * s + dy * c) < ship.halfLength + 28.0f && std::fabs(dx * c - dy * s) < beam * 0.5f + 28.0f) ++in;
        }
    }
    return 100.0f * static_cast<float>(in) / static_cast<float>(kRuns * kBombs);
}
static void shares() {
    const Hull carrier{{0.0f, 0.0f}, 0.0f, 13.0f, 0.03f, 130.0f}, destroyer{{0.0f, 0.0f}, 0.0f, 13.0f, 0.04f, 56.0f};
    const float heights[] = {1500.0f, 2250.0f, 3000.0f}, wantCarrier[] = {28.0f, 15.0f, 10.0f}, wantDestroyer[] = {12.0f, 6.0f, 3.0f};
    for (int i = 0; i < 3; ++i) {
        const float c = hits(heights[i], carrier, 32.0f, false), d = hits(heights[i], destroyer, 11.0f, false), hand = hits(heights[i], carrier, 32.0f, true);
        std::printf("%.0f m: carrier %.0f %% (design %.0f), destroyer %.0f %% (design %.0f), carrier by hand %.0f %%\n", heights[i], c, wantCarrier[i], d, wantDestroyer[i], hand);
        hold(near(c, wantCarrier[i], 0.4f * wantCarrier[i]), "the carrier's share is near the design");
        hold(near(d, wantDestroyer[i], 0.6f * wantDestroyer[i] + 1.0f), "the destroyer's share is near the design");
        hold(hits(heights[i], carrier, 32.0f, true, plant("nododge")) > 1.15f * hand, "a turn takes the carrier out of the way of a good aim");
        hold(hand > c, "a good player does better than a computer crew");
    }
}

int main(int n, char** a) {
    if (n > 1) g_plant = a[1];
    spreadRules();
    dodgeRules();
    shares();
    std::printf(g_bad ? "bomb_dodge: %d FAILED\n" : "bomb_dodge: all rules hold\n", g_bad);
    return g_bad ? 1 : 0;
}
