// ceilings_test.cpp - the rules of own/planes/ceiling_rules.h and the scale of own/menu/shown_altitude.h. argv[1] = a planted fault: the test must fail.
#include "../../own/planes/ceiling_rules.h"
#include "../../own/planes/pilot_turn.h"
#include "../../own/menu/shown_altitude.h"
#include <atomic>
#include <cstdio>
#include <cstring>
#include <thread>
using namespace ceilings;
static const char* g_plant = "";
static bool plant(const char* name) { return !std::strcmp(g_plant, name); }
static int g_bad = 0;
static void hold(bool ok, const char* what) { if (!ok) { ++g_bad; std::printf("FAIL %s\n", what); } }

// two pilots at work at the same time on two threads (the game has more than ten): each reads his own heights, and when they are done nobody has any
static bool twoPilots(bool oneForAll) {
    static PilotTurn common;                                                // the plant: one place for all, as the first version had it (flown 25.12: a B-1B at a G4M's height)
    std::atomic<int> begun{0}, looked{0}, right{0};
    const auto pilot = [&](uint32_t mine) {
        PilotTurn& t = oneForAll ? common : turn;
        const PilotTurn before = t;
        t = {mine, static_cast<float>(mine), before.depth + 1};
        ++begun;
        while (begun < 2) std::this_thread::yield();
        if (t.settings == mine && t.fightHeight == static_cast<float>(mine)) ++right;
        ++looked;
        while (looked < 2) std::this_thread::yield();
        t = before;
    };
    std::thread one(pilot, 1000u), two(pilot, 2000u);
    one.join();
    two.join();
    return right == 2 && turn.settings == 0 && turn.depth == 0;
}

int main(int n, char** a) {
    if (n > 1) g_plant = a[1];
    constexpr int kB17 = 116, kB25 = 118, kG4m = 167, kZero = 150, kHellcat = 26, kSbd = 108, kAvenger = 113, kLancer = 1030, kFrogfoot = 887, kMissile = 972, kUnknown = 4711;
    const Orders game{1500.0f, 800.0f, 1400.0f, 1000.0f, 1300.0f, 1300.0f, 2000.0f};   // planeglobals.lua
    // the ceiling belongs to the class: a jet beside them changes nothing
    hold(ceilingFor(plant("oneceiling") ? kB25 : kB17, false, 1500.0f) == 3250.0f && ceilingFor(kB25, false, 1500.0f) == 2250.0f, "B-17 above a B-25");
    hold(ceilingFor(kLancer, plant("jetflag"), 1500.0f) == (plant("jetflag") ? 1500.0f : 5000.0f), "the B-1B is a jet without the data's flag");
    hold(ceilingFor(kFrogfoot, true, 1500.0f) == 2250.0f, "the Su-25 has its own ceiling, not that of all jets");
    hold(ceilingFor(kMissile, true, 1500.0f) == 5000.0f && ceilingFor(kUnknown, false, 1500.0f) == 1500.0f, "a missile, an unknown class");
    hold(rowOf(kUnknown) == nullptr && rowOf(-1) == nullptr && rowOf(kRows[0].number) == kRows, "the search of the table");
    // the pilots' heights
    Orders o = ordersFor(kB17, false, game, Task::kOther);
    hold(o.largeTravel == 2250.0f && o.bombCruise == 2250.0f && o.bombDrop == 2250.0f && o.ceiling == 3250.0f, "a B-17 cruises and bombs at 2250 m");
    hold(ordersFor(kG4m, false, game, Task::kOther).bombDrop == 2000.0f, "a G4M bombs at 2000 m");
    hold((plant("shortrun") ? game.bombDistance : o.bombDistance) > 2500.0f && o.bombDistance < 2800.0f, "from higher up the bomb run starts farther out");
    o = ordersFor(kSbd, false, game, Task::kOther);
    hold(o.smallTravel == game.smallTravel && o.bombDrop == game.bombDrop && o.bombDistance == game.bombDistance && o.retreat == game.retreat, "a dive bomber flies as before");
    o = ordersFor(kAvenger, false, game, Task::kOther);
    hold(o.smallTravel == (plant("torpedo") ? 1000.0f : game.smallTravel) && o.largeTravel == game.largeTravel, "a torpedo plane flies as before");
    o = ordersFor(kHellcat, false, game, plant("strafe") ? Task::kOther : Task::kLowAttack);
    hold(o.ceiling == game.ceiling, "strafing starts from the height of before");
    hold(ordersFor(kUnknown, false, game, Task::kOther).ceiling == game.ceiling, "an unknown class reads the data file");
    // the fight: up to the target, not down with it, under the ceiling, a script's fixed height stays
    const float zero = ceilingFor(kZero, false, 1500.0f);
    hold(fightHeight(1400.0f, plant("low") ? 300.0f : 2250.0f, zero, false) == 2400.0f, "a Zero climbs to a bomber at 2250 m");
    hold(fightHeight(1400.0f, 300.0f, zero, false) == 1400.0f && fightCeiling(1400.0f, zero, 1500.0f) == 1500.0f, "a low fight is flown as before");
    hold(fightHeight(1400.0f, 4000.0f, zero, false) == zero - kUnder, "no fighter is sent above his ceiling");
    hold(fightHeight(500.0f, 2250.0f, zero, !plant("order")) == 500.0f, "the height a script fixed stays");
    hold(fightCeiling(2400.0f, zero, 1500.0f) == 2500.0f && fightCeiling(2950.0f, zero, 1500.0f) == zero, "the ceiling of the fight");
    hold(twoPilots(plant("threads")), "two pilots on two threads keep their own heights");
    // the player's order, the launch in the air
    hold(orderCeiling(kB17, 1500.0f) - 300.0f == 2250.0f && orderCeiling(kZero, 1500.0f) - 300.0f == 1500.0f && orderCeiling(kSbd, 1500.0f) == 1500.0f, "the player's order goes to the cruise height");
    hold(launchHeight(kB17, 1500.0f) == 2250.0f && launchHeight(kAvenger, 1500.0f) == 1500.0f && launchHeight(kUnknown, 1500.0f) == 1500.0f, "a launch in the air");
    for (const Row& r : kRows) hold(launchHeight(r.number, 1500.0f) + 300.0f <= std::max(r.ceiling, 1800.0f) && orderCeiling(r.number, 1500.0f) - 300.0f <= r.ceiling - kUnder, "every class starts and is sent under its ceiling");
    hold(dialTop(1500.0f) == 1600.0f, "the needle as the game had it");
    // the gauge: the scale of the distances
    const float perKm = plant("scale") ? 1000.0f : 500.0f;
    hold(shown::altitude(1300.0f, perKm) == 2600.0f && shown::altitude(3500.0f, perKm) == 7000.0f && shown::altitude(1300.0f, 1000.0f) == 1300.0f, "1 km shown = 500 m in the machine, up as along");
    hold(shown::digits(shown::altitude(plant("digits") ? 4000.0f : 5000.0f, 500.0f)) == 9999.0f && shown::digits(7000.0f) == 7000.0f, "four digits");
    std::printf(g_bad ? "ceilings: %d FAIL\n" : "ceilings: all rules hold\n", g_bad);
    return g_bad ? 1 : 0;
}
