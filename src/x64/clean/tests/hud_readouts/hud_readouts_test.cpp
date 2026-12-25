// hud_readouts_test.cpp - offline test of the per-vehicle HUD readouts (own/menu/hud_readouts.h) and the submarine's O2 store
// (own/ships/sub_oxygen.h). No game, no install.
//   hud_readouts_test [plant]      exit 0 = every check holds; a plant breaks one rule on purpose and must exit 1
//   R1 lines: depth "18 m" / "18 m > 40", store "BATT 62% 14:30" (time to the must-surface limit at the rate), "+" while filling, "--" unlimited;
//      the plate line without a name ("62% 14:30"), its glyph = the air face
//   R2 rate: smoothed over tau, a gap (pause, new mission, time back) starts again without a jump
//   R3 dial: the damage-depth mark turns like the game's depth arrow (650450) at the levels, between them linear, clamped outside
//   R4 plane: climb line, stall near / stalling / not on the deck
//   R5 distance: shown km, nautical miles (x 1.852), one decimal below 10
//   R7 the way of the shells: the arch and the seconds, its colour; of several guns the first that fires is shown, "no way" only when none does
//   R6 dial marks: periscope level, deepest lever level, damage depth, KillDepth each on the dial only where it reaches; the air face and label
//      follow [realism] sub_battery (battery face + BATT, else the game's O2 face + AIR)
//   O1 O2: under water a full store reaches the must-surface limit after (1 - need) x factor x AirRunOutTime whatever the speed, fills on the
//      surface in AirReloadTime, must-surface holds until "enough" (0.5) as the game does with its air, an unlimited boat never runs out
//   O2 store: one boat per unit, a boat not stepped for 5 s (or time running back) starts full; off = no store
#define _CRT_SECURE_NO_WARNINGS
#include "../../own/menu/hud_readouts.h"
#include "../../own/menu/hud_aim.h"
#include "../../own/ships/sub_oxygen.h"
#include <cstdio>
#include <cstring>
#include <string>
#include "../../own/weapons/shell_visuals.h"
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#undef near
#endif

#include "../test_plant.h"
static int g_fail = 0;
static void fail(const char* what, const std::string& row) { if (g_fail++ < 30) std::printf("FAIL %s: %s\n", what, row.c_str()); }
static void same(const char* what, const char* got, const char* want) { if (std::strcmp(got, want)) fail(what, std::string("got \"") + got + "\", want \"" + want + "\""); }
#include "../test_near.h"

static int g_o2 = 1;                                                        // bsp_ultra.ini as shipped: [sub_o2] enabled=1 factor=3
namespace ultra {
int IniInt(const char* section, const char* key, int fallback) { return std::strcmp(section, "sub_o2") == 0 && std::strcmp(key, "enabled") == 0 ? g_o2 : fallback; }
float IniFloat(const char*, const char*, float fallback) { return fallback; }
}  // namespace ultra

using namespace hud_readouts;
constexpr float kNeed = 0.16f, kWarn = 0.35f, kEnough = 0.5f;             // ShipGlobals as the game reads them (settings +4BCh, +4B8h, +4C0h)

static void lines() {
    char b[64];
    depthLine(b, sizeof b, -18.3f, -18.0f); same("R1 depth", b, "18 m");
    depthLine(b, sizeof b, -18.3f, planted("wanted") ? -18.0f : -40.0f); same("R1 depth wanted", b, "18 m > 40");
    depthLine(b, sizeof b, 2.0f, 0.0f); same("R1 surfaced", b, "0 m");
    // 0.5 full, losing 0.001 a second: (0.5 - 0.16) / 0.001 = 340 s to the must-surface limit
    storeLine(b, sizeof b, "BATT", 0.5f, -0.001f, planted("floor") ? 0.0f : kNeed, false); same("R1 battery time", b, "BATT 50% 5:40");
    storeLine(b, sizeof b, "BATT", 0.62f, 0.002f, kNeed, false); same("R1 battery filling", b, "BATT 62% +3:10");
    storeLine(b, sizeof b, "O2", 0.7f, 0.0f, kNeed, false); same("R1 steady", b, "O2 70%");
    storeLine(b, sizeof b, "BATT", 0.3f, -0.1f, kNeed, true); same("R1 unlimited", b, "BATT --");
    storeLine(b, sizeof b, "O2", 0.1f, -0.01f, kNeed, false); same("R1 below the limit", b, "O2 10% 0:00");
    storeLine(b, sizeof b, "O2", 1.0f, -1e-5f, kNeed, false); same("R1 beyond 10 h", b, "O2 100% --:--");
    // the plate lines (23.12): no name, the glyph in front says which store
    storeLine(b, sizeof b, planted("named") ? "BATT" : "", 0.62f, 0.002f, kNeed, false); same("R1 plate line filling", b, "62% +3:10");
    storeLine(b, sizeof b, "", 0.5f, -0.001f, kNeed, false); same("R1 plate line time", b, "50% 5:40");
    storeLine(b, sizeof b, "", 0.3f, -0.1f, kNeed, true); same("R1 plate line unlimited", b, "--");
    // two columns (23.12b): value | time / target
    Split p = splitLine("18 m > 40", planted("split") ? " " : " >"); same("R1 split depth a", p.a, "18 m"); same("R1 split depth b", p.b, "> 40");
    p = splitLine("18 m", " >"); same("R1 split no target a", p.a, "18 m"); same("R1 split no target b", p.b, "");
    p = splitLine("62% +3:10", " "); same("R1 split store a", p.a, "62%"); same("R1 split store b", p.b, "+3:10");
    p = splitLine("--", " "); same("R1 split unlimited", p.a, "--"); same("R1 split unlimited b", p.b, "");
    const Colour4 warm = readoutColour(kWhite), amber = readoutColour(kAmber);
    if (warm.b != 0.92f || amber.g != kAmber.g) fail("R1 readout colour: white -> warm white, warnings kept", "");
    clock(b, sizeof b, 3725.0f); same("R1 hours", b, "1:02:05");
    if (storeColour(0.3f, kWarn, kNeed, false).g != kAmber.g || storeColour(0.1f, kWarn, kNeed, false).g != kRed.g ||
        storeColour(0.9f, kWarn, kNeed, true).g != kRed.g || storeColour(0.9f, kWarn, kNeed, false).g != kWhite.g) fail("R1 store colours", "");
    if (depthColour(-50.0f, 70.0f).g != kWhite.g || depthColour(-75.0f, 70.0f).g != kAmber.g || depthColour(-90.0f, 70.0f).g != kRed.g) fail("R1 depth colours", "");
}

static void rates() {
    Rate r;
    float store = 1.0f;
    for (int i = 0; i <= 300; ++i) {                                         // 0.05 s frames, losing 0.002 a second and 0.001 every other frame
        feed(r, store, i * 0.05f, planted("nosmooth") ? 0.0f : 3.0f);
        store -= 0.002f * 0.05f;
        if (i % 2 == 1) store -= 0.001f;                                     // a jumpy physics step must not jump the number: the mean is -0.012/s
    }
    if (!r.known || !near(r.value, -0.012f, 0.001f)) fail("R2 smoothed rate", std::to_string(r.value));
    feed(r, 0.5f, 100.0f, 3.0f);                                             // a gap of 85 s: no jump to (0.5 - store) / 85
    if (r.known) fail("R2 a gap starts again", std::to_string(r.value));
    feed(r, 0.49f, 100.5f, 3.0f);
    if (!r.known || !near(r.value, -0.02f, 1e-4f)) fail("R2 first rate after a gap", std::to_string(r.value));
    feed(r, 0.48f, 50.0f, 3.0f);                                             // time back (a new mission)
    if (r.known) fail("R2 time back starts again", std::to_string(r.value));
}

// 650450 as hud_submarine_screen_update.cpp writes it (the reference)
static float gameDial(float depth, const float levels[4], float startDegrees) {
    const double start = double(startDegrees) * 3.1415927f / 180.0;
    const float highest = levels[0], lowest = levels[3];
    if (lowest > depth) depth = lowest;
    else if (depth > highest) depth = highest;
    int step = 1;
    while (step <= 3 && !(depth >= levels[step])) ++step;
    const float above = levels[step - 1];
    const float part = float((double(depth) - above) / (double(levels[std::min(step, 3)]) - above));
    return float(-((3.0 - (double(part) + (step - 1))) * kDialStep - start));
}
static void dial() {
    const float levels[4] = {0.0f, -20.0f, -60.0f, -120.0f}, reversed[4] = {-120.0f, -60.0f, -20.0f, 0.0f};
    const float* use = planted("dial") ? reversed : levels;
    for (float h : {5.0f, 0.0f, -10.0f, -20.0f, -45.0f, -70.0f, -119.0f, -150.0f}) {
        const float a = dialAngle(h, use, 39.0f), want = gameDial(h, levels, 39.0f);
        if (!near(a, want, 1e-5f)) fail("R3 dial as the game's arrow", std::to_string(h) + " m: " + std::to_string(a) + " vs " + std::to_string(want));
    }
    if (!near(barAngle(1.0f), -0.5f * kAirDial, 1e-6f) || !near(barAngle(0.0f), 0.5f * kAirDial, 1e-6f) || !near(barAngle(2.0f), barAngle(1.0f), 1e-6f))
        fail("R3 bar arrow as the game's air arrow", "");
}

static void plane() {
    char b[32];
    climbLine(b, sizeof b, 12.4f); same("R4 climb", b, "+12 m/s");
    climbLine(b, sizeof b, -7.6f); same("R4 sink", b, "-8 m/s");
    climbLine(b, sizeof b, 0.3f); same("R4 level", b, "0 m/s");
    const float stall = 40.0f;
    if (stallOf(100.0f, stall, 500.0f) != kNoStall) fail("R4 fast: no stall", "");
    if (stallOf(52.0f, stall, 500.0f) != kNearStall) fail("R4 1.3 x: near", "");
    if (stallOf(planted("stall") ? 60.0f : 45.0f, stall, 500.0f) != kStalling) fail("R4 1.12 x: stalling", "");
    if (stallOf(45.0f, stall, 10.0f) != kNoStall) fail("R4 on the deck: none", "");
    if (stallOf(5.0f, stall, 500.0f) != kNoStall) fail("R4 standing: none", "");
    if (stallOf(45.0f, 0.0f, 500.0f) != kNoStall) fail("R4 no stall speed: none", "");
    if (climbColour(-20.0f, 200.0f).g != kAmber.g || climbColour(-20.0f, 2000.0f).g != kWhite.g) fail("R4 climb colour", "");
}

static void distances() {
    char b[32];
    distanceLine(b, sizeof b, 4200.0f, 500.0f, false); same("R5 km (500 m per shown km)", b, "8.4 km");
    distanceLine(b, sizeof b, 15000.0f, 1000.0f, false); same("R5 km above 10", b, "15 km");
    distanceLine(b, sizeof b, 4630.0f, 500.0f, !planted("nm")); same("R5 nautical miles", b, "5.0 nm");
    distanceLine(b, sizeof b, -1.0f, 500.0f, false); same("R5 none", b, "--");
}

static void shellWay() {
    using namespace hud_aim;
    char b[32];
    archLine(b, sizeof b, planted("arch") ? 4.5f : 45.2f); same("R7 arch and seconds", b, "/\\ 45 s");
    archLine(b, sizeof b, -1.0f); same("R7 arch without a time", b, "/\\");
    if (markColour(true, false).b != kAmber.b || markColour(false, true).g != kRed.g || markColour(false, false).b != kWhite.b) fail("R7 colours", "");
    const int own = 0, other = 0;
    float s = 0.0f;
    if (readWay(&own, 10.0f, 0.6f, s) != kWays) fail("R7 nothing published", "");
    publishWay(&own, kWayNone, 0.0f, 10.0f);
    if (readWay(&own, 10.1f, 0.6f, s) != kWayNone) fail("R7 no way for the only gun", "");
    publishWay(&own, kWayHigh, 45.0f, 10.0f);
    if (planted("lastgun")) publishWay(&own, kWayHigh, 0.0f, -1.0f);
    publishWay(&own, kWayNone, 0.0f, 10.1f);
    if (readWay(&own, 10.2f, 0.6f, s) != kWayHigh || s != 45.0f) fail("R7 one of two guns throws: its time", std::to_string(s));
    if (readWay(&own, 10.2f + (planted("stale") ? 0.0f : 5.0f), 0.6f, s) != kWays) fail("R7 old marks go", "");
    if (readWay(&own, 9.0f, 0.6f, s) != kWays) fail("R7 a new mission: the clock is behind", "");
    if (readWay(&other, 10.2f, 0.6f, s) != kWays) fail("R7 another ship", "");
    publishWay(&other, kWayLow, 3.0f, 10.2f);
    if (readWay(&other, 10.3f, 0.6f, s) != kWayLow) fail("R7 the marks of the ship before are gone", "");
}

// seconds until a full boat must surface; steps of 0.5 s
static float toSurface(float runOut, float factor, bool under) {
    sub_oxygen::Boat b;
    float t = 0.0f;
    while (t < 200000.0f) {
        if (sub_oxygen::step(b, planted("surfaced") ? false : under, false, runOut, 60.0f, factor, kNeed, kEnough, 0.5f)) return t;
        t += 0.5f;
    }
    return t;
}
static void oxygen() {
    const sub_oxygen::Settings& s = sub_oxygen::settings();
    if (!s.on || s.factor != 3.0f) fail("O1 the [sub_o2] keys are read", "");
    for (float runOut : {300.0f, 600.0f, 900.0f}) {
        const float t = toSurface(runOut, s.factor, true), want = (1.0f - kNeed) * s.factor * runOut;
        if (!near(t, want, 1.0f)) fail("O1 under water: must surface after (1 - need) x factor x AirRunOutTime", std::to_string(runOut) + ": " + std::to_string(t));
    }
    if (toSurface(600.0f, 3.0f, false) < 100000.0f) fail("O1 on the surface it never runs out", "");
    // fills on the surface in AirReloadTime; must-surface holds until enough
    sub_oxygen::Boat b{0.1f, -1.0f, true};
    bool must = true;
    float t = 0.0f;
    while (must && t < 1000.0f) {
        if (planted("nolatch")) b.mustSurface = false;
        must = sub_oxygen::step(b, false, false, 600.0f, 60.0f, 3.0f, kNeed, kEnough, 0.5f);
        t += 0.5f;
    }
    if (!near(t, (kEnough - 0.1f) * 60.0f + 0.5f, 1.0f)) fail("O1 must surface until enough (0.5), filling in AirReloadTime", std::to_string(t));
    sub_oxygen::Boat n{0.2f, -1.0f, false};
    if (sub_oxygen::step(n, true, true, 600.0f, 60.0f, 3.0f, kNeed, kEnough, 100.0f) || n.o2 != 1.0f) fail("O1 an unlimited boat never runs out", "");
    // the game's test of 855250
    if (!sub_oxygen::underWater(-14.0f, -20.0f) || sub_oxygen::underWater(-3.0f, -20.0f) || !sub_oxygen::underWater(-2.0f, -5.0f) || sub_oxygen::underWater(-1.9f, -5.0f))
        fail("O1 under water as the game's air step", "");
}
static void store() {
    using namespace sub_oxygen;
    sub_oxygen::Boat seen;
    for (int i = 0; i < 100; ++i) stepBoat(0x1000, 10.0f + i * 0.5f, true, false, 100.0f, 60.0f, kNeed, kEnough, 0.5f);
    if (!read(0x1000, 59.5f, seen) || !near(seen.o2, 1.0f - 50.0f / 300.0f, 1e-3f)) fail("O2 a boat is kept per unit", std::to_string(seen.o2));
    if (read(0x2000, 59.5f, seen)) fail("O2 an unknown unit has no store", "");
    if (read(0x1000, 70.0f, seen)) fail("O2 the HUD does not show a boat not stepped for 5 s", "");
    stepBoat(0x1000, planted("forget") ? 59.6f : 70.0f, true, false, 100.0f, 60.0f, kNeed, kEnough, 0.5f);
    if (!read(0x1000, 70.0f, seen) || seen.o2 < 0.99f) fail("O2 a boat not stepped for 5 s starts full", std::to_string(seen.o2));
    stepBoat(0x1000, 3.0f, true, false, 100.0f, 60.0f, kNeed, kEnough, 0.5f);
    if (!read(0x1000, 3.0f, seen) || seen.o2 < 0.99f) fail("O2 time back (new mission) starts full", std::to_string(seen.o2));
}

static void ticks() {
    const float levels[4] = {0.0f, -20.0f, -60.0f, -120.0f};
    const Ticks t = ticksOf(levels, planted("tickdepth") ? -70.0f : 70.0f, -200.0f);
    if (!t.shown[kPeriscopeTick] || t.height[kPeriscopeTick] != -20.0f) fail("R6 periscope mark at the periscope level", "");
    if (!t.shown[kTestTick] || t.height[kTestTick] != -120.0f) fail("R6 test mark at the deepest lever level", "");
    if (!t.shown[kDamageTick] || t.height[kDamageTick] != -70.0f) fail("R6 damage mark at the damage depth (settings +4B0h, a depth)", std::to_string(t.height[kDamageTick]));
    if (t.shown[kCrushTick]) fail("R6 KillDepth -200 is beyond this dial: hidden", "");
    const Ticks deep = ticksOf(levels, 150.0f, 100.0f);                     // a damage depth beyond the dial; a KillDepth written as a depth
    if (deep.shown[kDamageTick] || !deep.shown[kCrushTick] || deep.height[kCrushTick] != -100.0f) fail("R6 off the dial hidden, a depth taken as a height", "");
    const float flat[4] = {0.0f, 0.0f, -30.0f, -60.0f};
    if (ticksOf(flat, 70.0f, -200.0f).shown[kPeriscopeTick]) fail("R6 no periscope level: no mark", "");
    const bool on = !planted("face");
    if (airFrame(on) != 1 || airFrame(!on) != 0 || std::strcmp(airLabel(true), "BATT") || std::strcmp(airLabel(false), "AIR")) fail("R6 air face and label follow sub_battery", "");
    if (std::strcmp(storeGlyph(on), "sub_battery_glyph_Icon") || std::strcmp(storeGlyph(!on), "sub_air_glyph_Icon")) fail("R6 the plate glyph follows the air face", "");
}

int main(int argc, char** argv) {
#ifdef _WIN32
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
#endif
    if (argc > 1) g_plant = argv[1];
    {
        using namespace shell_kinds;
        const char* labels[] = {"", "AP", "APHE", "SAP", "HE"};
        int shots[kKinds] = {};
        Family f;
        f.normal = kAP;
        for (Kind k : kCycle) f.classes[k] = &shots[k];
        remember(&shots[kAP], f);
        choose(&shots, kHE);
        for (int i = 0; i < kKinds; ++i) {
            const Kind k = shell_visuals::firedKind(&shots[i]);
            same("shell label", shell_visuals::label(planted("letter") && k == kAP ? kHE : k), labels[i]);
            if (shell_visuals::hitEffect(k) != (i ? 952 + i : 0)) fail("shell effect", labels[i]);
        }
    }
    lines();
    rates();
    dial();
    plane();
    distances();
    shellWay();
    ticks();
    oxygen();
    store();
    if (g_fail) { std::printf("hud_readouts: %d FAILED\n", g_fail); return 1; }
    std::printf("hud_readouts: R1-R7 and O1-O2 hold\n");
    return 0;
}
