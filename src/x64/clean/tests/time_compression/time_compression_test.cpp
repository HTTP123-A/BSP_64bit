// time_compression_test.cpp - offline test of own/script/time_compression.h (SetTimeCompression / GetTimeCompression). No game, no install.
// It plays frames as the game does: the frame time cut at 0.05 s, the test speed, the pause, then the fixed steps of frame_clock.h (0x875BB0).
// Exit 0 = every check holds. run.py --plant builds it against copies of the header with one rule broken: each must exit 1.
//   T1 limits: 1 .. 8, below / zero / no number = 1
//   T2 the clock: x4 runs four fixed steps of 0.05 s where x1 runs one; it multiplies with the test speed; a slow frame stays cut at 0.05 s
//   T3 a pause stays a pause: nothing moves, one key step stays one step, the factor is there again after it
//   T4 back to 1, once and with its reason: mission end, film, no mission, a new mission in the same place; it does not come back by itself
//   T5 refused: menu, multiplayer, film, after the end
//   T6 a mission that never starts the clock of the score is no ended mission
#include TIME_COMPRESSION_H
#include "../../../../game/frame/include/frame_clock.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>

using namespace script::time_compression;
static int g_fail = 0;
static void check(bool ok, const char* what, double a = 0, double b = 0) { if (!ok && g_fail++ < 30) std::printf("FAIL %s (%.3f, %.3f)\n", what, a, b); }
static bool same(const char* a, const char* b) { return a && b ? std::strcmp(a, b) == 0 : a == b; }

struct Game {
    Pace pace;
    Facts now;
    frameclock::State clock{};
    float testSpeed = 1, keyStep = 0;                                         // keyStep: the pause is stepped by key
    const char* lastWhy = nullptr;
    int whys = 0;
    uint32_t frame(float seconds) {                                           // answers the fixed steps it ran
        float step = seconds > 0.05f ? 0.05f : seconds;
        if (now.isPaused) step = keyStep;
        if (const char* why = pace.settle(now)) { lastWhy = why; ++whys; }
        return frameclock::Advance(clock, pace.step(step, now) * testSpeed);
    }
    uint32_t frames(int n, float seconds) { uint32_t steps = 0; for (int i = 0; i < n; ++i) steps += frame(seconds); return steps; }
};
static Game battle() { Game g; g.now.inMission = true; g.now.mission = 7; g.now.playTimeRuns = true; g.frame(0.05f); g.clock = {}; return g; }

int main() {
    // T1
    check(clamped(4) == 4 && clamped(1) == 1 && clamped(8) == 8, "T1 inside the limits");
    check(clamped(100) == 8 && clamped(std::numeric_limits<float>::infinity()) == 8, "T1 above", clamped(100));
    check(clamped(0.3f) == 1 && clamped(0) == 1 && clamped(-5) == 1, "T1 below", clamped(0.3f));
    check(clamped(std::numeric_limits<float>::quiet_NaN()) == 1, "T1 no number", clamped(std::numeric_limits<float>::quiet_NaN()));
    // T2
    {
        Game g = battle();
        const uint32_t normal = g.frames(200, 0.05f);
        check(g.pace.set(4, g.now) == 4 && g.pace.factor() == 4, "T2 set answers the factor", g.pace.factor());
        const float before = g.clock.sim;
        const uint32_t fast = g.frames(200, 0.05f);
        check(normal >= 199 && normal <= 200 && fast >= 799 && fast <= 801, "T2 four times the fixed steps", normal, fast);
        check(std::fabs(g.clock.sim - before - 40.0f) < 0.1f, "T2 40 s of game time in 10 s", g.clock.sim - before);
        g.testSpeed = 3;
        const uint32_t both = g.frames(100, 0.05f);
        check(both >= 1199 && both <= 1201, "T2 times the test speed", both);
        g.testSpeed = 1;
        const uint32_t slow = g.frames(100, 0.2f);
        check(slow >= 399 && slow <= 401, "T2 a slow frame stays cut at 0.05 s", slow);
        check(g.whys == 0, "T2 nothing ended it", g.whys);
    }
    // T3
    {
        Game g = battle();
        g.pace.set(4, g.now);
        g.now.isPaused = true;
        check(g.frames(50, 0.05f) == 0, "T3 paused: no step");
        g.keyStep = 0.05f;
        check(g.frame(0.05f) == 1, "T3 one key step = one step");
        g.now.isPaused = false;
        const uint32_t after = g.frames(100, 0.05f);
        check(after >= 399 && after <= 401 && g.whys == 0, "T3 the factor holds after the pause", after);
    }
    // T4
    const struct { const char* why; void (*make)(Facts&); } kEnds[] = {
        {"mission end", [](Facts& f) { f.hasEnded = true; }}, {"mission end", [](Facts& f) { f.playTimeRuns = false; }}, {"film", [](Facts& f) { f.showsFilm = true; }},
        {"no mission", [](Facts& f) { f.inMission = false; }}, {"multiplayer", [](Facts& f) { f.isNetwork = true; }}, {"new mission", [](Facts& f) { f.mission = 8; }}};
    for (const auto& end : kEnds) {
        Game g = battle();
        g.pace.set(4, g.now);
        g.frames(3, 0.05f);
        end.make(g.now);
        g.frames(3, 0.05f);
        check(g.pace.factor() == 1 && same(g.lastWhy, end.why), end.why, g.pace.factor());
        check(g.whys == 1, "T4 said once", g.whys);
        g.now = battle().now;
        g.frames(3, 0.05f);
        check(g.pace.factor() == 1, "T4 it does not come back by itself", g.pace.factor());
        check(g.pace.set(2, g.now) == 2, "T4 a script can ask again", g.pace.factor());
    }
    // T5
    for (const auto& end : kEnds) {
        if (same(end.why, "new mission")) continue;
        Game g = battle();
        end.make(g.now);
        check(same(g.pace.refusal(g.now), end.why), "T5 the reason");
        check(g.pace.set(4, g.now) == 1 && g.pace.factor() == 1, end.why, g.pace.factor());
    }
    // T6 a mission whose script never starts the clock of the score may be compressed; so may the next one, after one that stopped it
    {
        Game g = battle();
        g.now.playTimeRuns = false;
        check(g.pace.set(4, g.now) == 1, "T6 stopped: refused", g.pace.factor());
        g.now.mission = 8;
        g.frame(0.05f);
        check(g.pace.set(4, g.now) == 4, "T6 never started: allowed", g.pace.factor());
        g.frames(5, 0.05f);
        check(g.pace.factor() == 4, "T6 and it stays", g.pace.factor());
    }
    if (!g_fail) std::printf("time_compression: limits, x4 = 4 fixed steps of 0.05 s a frame, pause, 6 ends, 5 refusals: all hold\n");
    return g_fail ? 1 : 0;
}
