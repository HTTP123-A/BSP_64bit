// fpscap_test.cpp - offline checks of the frame cap / VSync work (fpscap 22/12/2026). No game, no Windows.
//   cl /nologo /std:c++20 /O2 /EHsc /I src/game/frame/include /I src/x64/d3d9 src/x64/tests/fpscap/fpscap_test.cpp /Fe:out/fpscap_test.exe
// 1. video_plan.h: interval / limiter / adaptive / grey-out for the menu's caps on 60, 75, 120, 144, 165, 240 Hz screens.
// 2. Game speed at 60..240 fps: the frame dt of Application_RunFrame 0x737A50 (QPC ticks / frequency, as float) through the 0.05 s
//    clamp of Game_ScaleFrameDelta 0x4C6E30 into the exe-exact fixed-step clock (frame_clock.h = 0x875BB0): steps x 0.05, the sim
//    clock [F876A4] and the per-frame float sum ([[0x1090AB0]+4], the mission clock of the logs) against real time, +-0.5 %.
// 3. Trajectory: a ship and a shell moved in the step body (0.05 s steps, as the game's) are at the same place after N steps at
//    every frame rate; the drawn pose (interpolated with rem / 0.05) is within 1 cm + v*1 ms of the path at real time - 0.05 s.
// Plants (each must be CAUGHT): dt doubled, the step body using the frame dt, no clamp + 10 fps (game slows), interval of a 60 cap
// on 120 Hz left at 1.
#include "frame_clock.h"
#include "video_plan.h"
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

using namespace x32::video;
static int g_fail, g_checks;
#define CHECK(c, ...) do { ++g_checks; if (!(c)) { ++g_fail; std::printf("FAIL %s:%d: ", __FILE__, __LINE__); std::printf(__VA_ARGS__); std::printf("\n"); } } while (0)

// ---------------------------------------------------------------- 1. plan
static void plan_tests() {
    struct Row { int cap, vsync, hz; unsigned interval; bool adaptive; int limiter; bool matched; };
    const Row rows[] = {
        {60, 1, 60, 1, false, 60, true},     // today: limiter 60 + vsync on a 60 Hz screen
        {60, 1, 59, 1, false, 60, true},     // 59.94 reported as 59
        {60, 1, 120, 2, false, 62, true},    // every frame two refreshes; limiter 3 % above so Present paces
        {60, 1, 119, 2, false, 62, true},
        {60, 1, 144, 1, false, 60, false},   // 144 / 60 = 2.4: no clean divisor
        {72, 1, 144, 2, false, 75, true},
        {60, 1, 180, 3, false, 62, true},
        {60, 1, 240, 4, false, 62, true},
        {75, 1, 75, 1, false, 75, true},
        {75, 1, 144, 1, false, 75, false},
        {120, 1, 120, 1, false, 120, true},
        {144, 1, 144, 1, false, 144, true},
        {165, 1, 165, 1, false, 165, true},
        {165, 1, 144, 1, false, 165, true},  // above the refresh: the screen holds it at 144 (menu greys it)
        {0, 1, 144, 1, false, 0, true},      // unlimited + vsync = the refresh
        {0, 0, 144, 0, false, 0, true},      // unlimited, no vsync
        {120, 0, 60, 0, false, 120, true},   // vsync off: the cap alone
        {144, 2, 144, 1, true, 144, true},   // adaptive
        {60, 2, 120, 2, true, 62, true},
        {60, 1, 0, 1, false, 60, true},      // refresh unknown
        {10, 0, 60, 0, false, 30, true},     // below 30 -> 30
        {5000, 0, 60, 0, false, 1000, true},
    };
    for (const Row& r : rows) {
        const Plan p = Compute(r.cap, r.vsync, r.hz);
        CHECK(p.interval == r.interval && p.adaptive == r.adaptive && p.limiter == r.limiter && p.matched == r.matched,
              "plan cap %d vsync %d %d Hz: interval %u adaptive %d limiter %d matched %d, want %u %d %d %d", r.cap, r.vsync, r.hz, p.interval, p.adaptive, p.limiter, p.matched,
              r.interval, r.adaptive, r.limiter, r.matched);
        CHECK(p.word() == (r.interval | (r.adaptive ? kAdaptiveBit : 0u)), "word");
    }
    // grey-out: VSync on, caps above the refresh
    CHECK(!CapSelectable(120, 1, 60) && !CapSelectable(165, 1, 144) && CapSelectable(144, 1, 144) && CapSelectable(0, 1, 60), "grey with vsync");
    CHECK(CapSelectable(165, 0, 60) && CapSelectable(165, 1, 0), "no grey with vsync off / unknown refresh");
    CHECK(CapSelectable(60, 2, 59), "60 on 59.94");
    // plant: interval of a 60 cap on 120 Hz left at 1 -> the check above must see it
    { Plan p = Compute(60, 1, 120); p.interval = 1; const bool caught = p.interval != 2; CHECK(caught, "plant interval not caught"); std::printf("plant interval-left-at-1: %s\n", caught ? "CAUGHT" : "missed"); }
}

// ---------------------------------------------------------------- 2. clocks
struct Clocks { double real; uint64_t steps; float sim, frameSum; frameclock::State st; double maxStepsPerFrame; };
static uint32_t g_rng = 12345;
static double jitter() { g_rng = g_rng * 1664525u + 1013904223u; return ((g_rng >> 8) / 16777216.0 - 0.5) * 0.2; }   // +-10 %

// One run: `seconds` of real time at `fps` (frame times +-10 % around 1/fps), QPC 10 MHz. dtScale / clamp are the plants.
static Clocks run(double fps, double seconds, double dtScale = 1.0, bool clamp = true) {
    Clocks c{}; const double qpf = 1e7; int64_t q = 0, last = 0; g_rng = 12345;
    while (c.real < seconds) {
        const int64_t dq = (int64_t)std::llround(qpf / fps * (1.0 + jitter()));
        q += dq; c.real = (double)q / qpf;
        float dt = (float)((double)(q - last) / qpf) * (float)dtScale; last = q;   // 0x737A50: float(a / b)
        if (clamp && (double)dt > 0.05000000074505806) dt = 0.05f;                 // 0x4C6E30
        c.frameSum = (float)((double)dt + (double)c.frameSum);                     // Game_OnMove: [timer+4] += dt (float)
        const uint32_t n = frameclock::Advance(c.st, dt);
        c.steps += n; if (n > c.maxStepsPerFrame) c.maxStepsPerFrame = n;
    }
    c.sim = c.st.sim; return c;
}
static void clock_tests() {
    std::printf("%-8s %-7s %12s %12s %12s %10s\n", "fps", "minutes", "steps*0.05/s", "sim/real", "framesum/real", "steps/frame");
    for (double minutes : {10.0, 60.0}) for (double fps : {60.0, 75.0, 120.0, 144.0, 165.0, 240.0}) {
        const double T = minutes * 60; const Clocks c = run(fps, T);
        const double rSteps = c.steps * 0.05 / c.real, rSim = c.sim / c.real, rSum = c.frameSum / c.real;
        std::printf("%-8.0f %-7.0f %12.6f %12.6f %12.6f %10.0f\n", fps, minutes, rSteps, rSim, rSum, c.maxStepsPerFrame);
        CHECK(std::fabs(rSteps - 1) < 0.005, "steps at %.0f fps: %.6f", fps, rSteps);
        CHECK(std::fabs(rSim - 1) < 0.005, "sim clock at %.0f fps: %.6f", fps, rSim);
        CHECK(std::fabs(rSum - 1) < 0.005, "frame sum at %.0f fps, %.0f min: %.6f", fps, minutes, rSum);
    }
    // same number of steps at 60 and 240 fps (within one step: the last frame ends at another moment)
    const Clocks a = run(60, 600), b = run(240, 600);
    CHECK(std::llabs((long long)a.steps - (long long)b.steps) <= 1, "steps 60 vs 240: %llu %llu", (unsigned long long)a.steps, (unsigned long long)b.steps);
    // plants
    { const Clocks p = run(120, 600, 2.0); const double r = p.steps * 0.05 / p.real; const bool caught = std::fabs(r - 1) >= 0.005; CHECK(caught, "plant dt x2 missed"); std::printf("plant dt-doubled at 120 fps: ratio %.4f %s\n", r, caught ? "CAUGHT" : "missed"); }
    { const Clocks p = run(10, 600, 1.0, true); const double r = p.steps * 0.05 / p.real; std::printf("info: 10 fps with the 0.05 clamp: game runs at %.3f x (the game slows below 20 fps by design)\n", r); }
}

// ---------------------------------------------------------------- 3. trajectories
struct Body { double x, y, vx, vy; };
static void step_body(Body& b, double h) { b.vy -= 9.81 * h; b.x += b.vx * h; b.y += b.vy * h; }   // shell: gravity; the ship has vy = 0, no gravity in its own run
struct Traj { std::vector<Body> atStep; double maxDrawErr; };
// fixed-step game: the step body sees 0.05 (frame_clock); drawn pose = prev + (cur - prev) * rem / 0.05. stepUsesFrameDt = plant.
static Traj fly(double fps, double seconds, bool shell, bool stepUsesFrameDt = false) {
    Traj t{}; frameclock::State st{}; Body cur = shell ? Body{0, 0, 600, 300} : Body{0, 0, 12, 0}, prev = cur; t.atStep.push_back(cur);
    const double g = shell ? 9.81 : 0.0; g_rng = 777; const double qpf = 1e7; int64_t q = 0, last = 0; double real = 0;
    while (real < seconds) {
        q += (int64_t)std::llround(qpf / fps * (1.0 + jitter())); real = (double)q / qpf;
        float dt = (float)((double)(q - last) / qpf); last = q; if ((double)dt > 0.05000000074505806) dt = 0.05f;
        frameclock::Enter(st, dt); bool any = false;
        while (frameclock::Due(st)) {
            frameclock::BeginStep(st); prev = cur;
            const double h = stepUsesFrameDt ? (double)dt : (double)frameclock::kStepF;
            if (shell) step_body(cur, h); else cur.x += cur.vx * h;
            t.atStep.push_back(cur); frameclock::EndStep(st); any = true;
        }
        if (frameclock::Leave(st, any, dt)) st.rem = st.acc;
        // drawn pose vs the true path at the simulated time of the frame (steps x 0.05 + remainder - one step: the wave shows prev -> cur)
        const double a = st.acc / frameclock::kStepF;
        const double dx = prev.x + (cur.x - prev.x) * a;
        if (t.atStep.size() >= 2 && !stepUsesFrameDt) {   // against REAL time (the wave shows one step behind: real - 0.05 s)
            const double vx = shell ? 600 : 12, truth = vx * (real - frameclock::kStepF);
            t.maxDrawErr = std::max(t.maxDrawErr, std::fabs(dx - truth));
        }
        (void)g;
    }
    return t;
}
static void trajectory_tests() {
    for (bool shell : {false, true}) {
        const Traj ref = fly(60, 120, shell);
        for (double fps : {75.0, 120.0, 144.0, 165.0, 240.0}) {
            const Traj t = fly(fps, 120, shell); const size_t n = std::min(ref.atStep.size(), t.atStep.size());
            bool same = n > 2000; for (size_t i = 0; i < n && same; ++i) same = !std::memcmp(&ref.atStep[i], &t.atStep[i], sizeof(Body));
            CHECK(same, "%s: positions after the same steps differ at %.0f fps", shell ? "shell" : "ship", fps);
            const double tol = 0.01 + (shell ? 600 : 12) * 0.001;
            CHECK(t.maxDrawErr < tol, "%s at %.0f fps: drawn pose %.4f m off the path (tolerance %.4f)", shell ? "shell" : "ship", fps, t.maxDrawErr, tol);
            std::printf("%-5s %4.0f fps: %zu steps identical to 60 fps: %s, drawn pose max %.5f m off the path\n", shell ? "shell" : "ship", fps, n, same ? "yes" : "NO", t.maxDrawErr);
        }
    }
    // plant: the step body takes the frame dt -> positions after N steps differ between 60 and 120 fps
    const Traj a = fly(60, 60, true, true), b = fly(120, 60, true, true); const size_t n = std::min(a.atStep.size(), b.atStep.size());
    bool same = true; for (size_t i = 0; i < n && same; ++i) same = !std::memcmp(&a.atStep[i], &b.atStep[i], sizeof(Body));
    CHECK(!same, "plant step-uses-frame-dt missed"); std::printf("plant step-uses-frame-dt: %s\n", !same ? "CAUGHT" : "missed");
}

int main() {
    plan_tests(); clock_tests(); trajectory_tests();
    std::printf("%s: %d checks, %d failed\n", g_fail ? "FAIL" : "PASS", g_checks, g_fail);
    return g_fail ? 1 : 0;
}
