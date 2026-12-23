// sub_realism_test.cpp - offline test of the submarine rules (own/ships/sub_realism.h) with the boats of the staged data
// (MOD docs/proposals/SUBMARINE_MODEL_1222.md: AirRunOutTime = endurance at full submerged speed). No game, no install.
//   sub_realism_test [plant]      exit 0 = every check holds; a plant breaks one rule on purpose and must exit 1
//   B1 battery: at full submerged speed a boat lasts its AirRunOutTime (the game's), at half speed 2.5-3.5 x, at 2 kn 4-7 x, stopped at most
//      1/floor x; the endurance falls with the speed; a refill and an unlimited (nuclear) boat stay the game's; off = the game's loss
#define _CRT_SECURE_NO_WARNINGS
#include "../../own/ships/sub_realism.h"
#include <cstdio>
#include <cstring>
#include <string>

static const char* g_plant = "";
static bool planted(const char* name) { return std::strcmp(g_plant, name) == 0; }
static int g_fail = 0;
static void fail(const char* what, const std::string& row) { if (g_fail++ < 20) std::printf("FAIL %s: %s\n", what, row.c_str()); }
static std::string fmt(const char* f, double a = 0, double b = 0, double c = 0) { char t[240]; std::snprintf(t, sizeof t, f, a, b, c); return t; }

static int g_on = 1;                                                        // bsp_ultra.ini as shipped: sub_battery=1, the default curve
namespace ultra {
int IniInt(const char* section, const char* key, int fallback) { return std::strcmp(section, "realism") == 0 && (std::strncmp(key, "sub_", 4) == 0 || std::strcmp(key, "sonar_arc") == 0) ? g_on : fallback; }
float IniFloat(const char*, const char*, float fallback) { return fallback; }
static int g_logLines = 0;
void Log(const char*, ...) { ++g_logLines; }
}  // namespace ultra

struct Boat { const char* name; float runOut, submergedKn; };              // AirRunOutTime (s), submerged top speed (kn, sub_speeds.tsv)
static const Boat kBoats[] = {{"Gato", 600, 8.75f}, {"Cachalot", 720, 8.0f}, {"TypeB", 720, 8.0f}, {"TypeVII", 720, 7.6f}, {"I400", 900, 6.5f},
                              {"TypeXXI", 900, 17.2f}, {"Kilo", 900, 17.0f}, {"KoHyoteki", 300, 19.0f}};

// seconds until the air is gone, the game taking 1/runOut per second as stepAirSupply does, ours after it (ships/motion.cpp stepSubmarine)
static float endurance(const Boat& b, float kn, bool unlimited = false) {
    const float step = 0.5f, top = b.submergedKn * 0.514444f, speed = kn * 0.514444f;
    float air = 1.0f, t = 0.0f;
    while (air > 0.0f && t < 100000.0f) {
        const float before = air, game = air - step / b.runOut;           // the must-surface limit (0.16) comes long before 0
        const float share = planted("flat") ? 1.0f : sub_realism::shareOf(speed, top);
        air = sub_realism::airAfter(before, game, share, unlimited);
        t += step;
    }
    return t;
}

// the other items: one file each, every one has one function void test...()
#include "sensors_test.h"
#include "flinch_test.h"
#include "oil_test.h"
#include "ai_test.h"
#include "shells_test.h"
#include "arc_test.h"

int main(int argc, char** argv) {
    if (argc > 1) g_plant = argv[1];
    const sub_realism::Settings& s = sub_realism::settings();
    if (!s.battery || s.floor != 0.15f || s.power != 2.0f) fail("B1 the [realism] sub_battery keys are read", "");
    if (planted("nofloor")) const_cast<sub_realism::Settings&>(s).floor = 0.0f;
    for (const Boat& b : kBoats) {
        const float full = endurance(b, b.submergedKn), half = endurance(b, 0.5f * b.submergedKn), creep = endurance(b, 2.0f), stop = endurance(b, 0.0f);
        const std::string row = std::string(b.name) + fmt(": full %.0f s, half %.0f s", full, half) + fmt(", 2 kn %.0f s, stopped %.0f s", creep, stop);
        std::printf("  %s\n", row.c_str());
        if (std::fabs(full - b.runOut) > 1.0f) fail("B1 full speed lasts AirRunOutTime", row);
        if (half < 2.5f * b.runOut || half > 3.5f * b.runOut) fail("B1 half speed lasts 2.5-3.5 x", row);
        if (b.submergedKn > 5.0f && (creep < 4.0f * b.runOut || creep > 7.0f * b.runOut)) fail("B1 2 kn lasts 4-7 x", row);
        if (stop > b.runOut / 0.15f + 1.0f) fail("B1 a stopped boat still runs down (floor)", row);
        if (!(stop >= creep && creep >= half && half >= full)) fail("B1 the endurance falls with the speed", row);
    }
    // a refill (after > before), an unlimited boat and a boat beyond full speed are the game's
    const float refill = planted("refill") ? sub_realism::airAfter(0.6f, 0.5f, 0.0f, false) : sub_realism::airAfter(0.5f, 0.6f, 0.0f, false);
    if (refill != 0.6f) fail("B1 a refill stays the game's", fmt("%.3f", refill));
    if (sub_realism::airAfter(0.5f, 0.4f, 0.0f, true) != 0.4f) fail("B1 an unlimited boat stays the game's", "");
    if (sub_realism::airAfter(0.5f, 0.4f, 1e9f, false) != 0.4f) fail("B1 beyond full speed: the game's loss", "");
    if (sub_realism::airAfter(0.01f, 0.0f, 0.0f, false) < 0.0f) fail("B1 the air stays >= 0", "");
    testSensors();
    testFlinch();
    testOil();
    testAi();
    testShells();
    testArc();
    {   // E1 event lines (B20.8): the 1st, 2nd, 10th, 100th, 1000th of a kind in a mission; a clock that went back starts the counts again
        const int before = ultra::g_logLines;
        for (int i = 0; i < 1000; ++i) sub_realism::tell(sub_realism::kEvHunt, 500.0f + 0.01f * i, "x");
        const int lines = ultra::g_logLines - before;
        if (lines != 5) fail("E1 1000 events of one kind give 5 lines", std::to_string(lines));
        sub_realism::tell(sub_realism::kEvHunt, 3.0f, "x");
        if (ultra::g_logLines - before != 6 || sub_realism::countEvent(sub_realism::kEvHunt, 3.5f) != 2) fail("E1 a new mission counts again", std::to_string(ultra::g_logLines - before));
        if (sub_realism::levelCrossed(0.6f, 0.45f) != 0.5f || sub_realism::levelCrossed(0.3f, 0.05f) != 0.1f || sub_realism::levelCrossed(0.45f, 0.3f) != 0.0f)
            fail("E1 battery / O2 levels 0.5, 0.25, 0.1 crossed from above", "");
    }
    std::printf("sub_realism: %zu boats, battery, sensors, flinch, oil, ai, shells, sonar arc, %d failed%s%s\n", sizeof kBoats / sizeof *kBoats, g_fail, *g_plant ? ", plant " : "", g_plant);
    return g_fail ? 1 : 0;
}
