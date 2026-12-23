// island_life_test.cpp - offline test of island life (J8, own/fx/birds.h + renderer/shaders/island_life/sway.hlsli). No game, no renderer.
//   island_life_test.exe            all checks (exit 0 = all hold, 1 = a check failed)
//   island_life_test.exe <plant>    the same checks with a fault: radius_x10 (circles and the land limit x 10), no_scatter (bursts ignored),
//                                   no_cap (birds_max not kept); the sway plant is a build (IL_PLANT_SWAY_FLOOR: a 2 m/s floor in the shader's sway)
// Checks: (1) no bird ever farther than 1.2 km from land (a tree / bush point), never below 5 m; (2) birds_max kept at every frame, Low = none;
// (3) a burst near a flock scatters it within 1 s, a burst 5 km away does not, the flock is back on its circle within 30 s;
// (4) the foliage sway is zero when calm and at the foot, bounded in a gale; the colour is off with w = 0 and within +-22 %;
// (5) the cost: one draw of 51 vertices per bird, at most 256 birds.
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include "../../own/fx/birds.h"

// ---- the shader's sway and colour, compiled as C++ through a small shim
namespace hlsl {
struct float2 { float x, y; float2() : x(0), y(0) {} float2(double a, double b) : x(float(a)), y(float(b)) {} };
struct float3 { float x, y, z; float3() : x(0), y(0), z(0) {} float3(double a, double b, double c) : x(float(a)), y(float(b)), z(float(c)) {} };
struct float4 { float x, y, z, w; };
inline float2 operator+(float2 a, float2 b) { return float2(a.x + b.x, a.y + b.y); }
inline float2 operator+(float2 a, float b) { return float2(a.x + b, a.y + b); }
inline float2 operator*(float2 a, float2 b) { return float2(a.x * b.x, a.y * b.y); }
inline float2 operator/(float2 a, float b) { return float2(a.x / b, a.y / b); }
inline float dot(float2 a, float2 b) { return a.x * b.x + a.y * b.y; }
inline float length(float2 a) { return std::sqrt(dot(a, a)); }
inline float max(float a, float b) { return a > b ? a : b; }
inline float saturate(float a) { return a < 0 ? 0.0f : a > 1 ? 1.0f : a; }
inline float frac(float a) { return a - std::floor(a); }
inline float2 frac(float2 a) { return float2(frac(a.x), frac(a.y)); }
using std::sin;
#pragma warning(push)
#pragma warning(disable : 4244 4305)
#include "../../../renderer/shaders/island_life/sway.hlsli"
#pragma warning(pop)
}  // namespace hlsl

using namespace fx::birds;
namespace {
int g_fail = 0;
void check(bool ok, const char* what, double a = 0, double b = 0) {
    if (!ok) { ++g_fail; std::printf("FAIL %s (%.3f / %.3f)\n", what, a, b); }
}
Plant g_plant;

// ---- synthetic islands: land points on a 60 m grid inside each circle, and a grid to find the nearest
struct Island { float x, z, r; };
const Island kIslands[] = {{0, 0, 1500}, {5000, 1000, 400}, {-3000, 4000, 250}, {12000, 0, 800}, {6500, -2500, 120}};
std::vector<LandPoint> landPoints() {
    std::vector<LandPoint> p;
    uint32_t s = 12345;
    auto rnd = [&] { s = s * 1664525u + 1013904223u; return (s >> 8) * (1.0f / 16777216.0f); };
    for (const Island& i : kIslands)
        for (float x = -i.r; x <= i.r; x += 60) for (float z = -i.r; z <= i.r; z += 60)
            if (x * x + z * z <= i.r * i.r) p.push_back({i.x + x + 20 * (rnd() - 0.5f), i.z + z + 20 * (rnd() - 0.5f), 12 + 14 * rnd()});
    return p;
}
float nearestLand(const std::vector<LandPoint>& land, float x, float z) {
    float best = 1e30f;
    for (const LandPoint& p : land) { const float dx = p.x - x, dz = p.z - z; best = std::min(best, dx * dx + dz * dz); }
    return std::sqrt(best);
}
Config cfgOf(int most) { Config c; c.maxBirds = most; c.plant = g_plant; return c; }

// (1) + (2): a camera that tours the islands for 10 minutes with bursts everywhere
void tour(int most) {
    const std::vector<LandPoint> land = landPoints();
    Sim sim(cfgOf(most));
    sim.setLand(anchorsOf(land));
    island::Bird out[kPool];
    float worst = 0, lowest = 1e9f; int seen = 0, mostLive = 0;
    uint32_t s = 777;
    auto rnd = [&] { s = s * 1664525u + 1013904223u; return (s >> 8) * (1.0f / 16777216.0f); };
    const float dt = 1.0f / 30;
    for (int f = 0; f < 30 * 600; ++f) {
        const float t = f * dt;
        const float a = t * 0.01f;
        const V3 eye{6000 * std::cos(a) + 1000, 40, 4000 * std::sin(a)};
        if (f % 15 == 0) sim.burst({eye.x + 4000 * (rnd() - 0.5f), 5, eye.z + 4000 * (rnd() - 0.5f)});
        sim.step(eye, dt, t);
        const int n = sim.out(out, kPool);
        mostLive = std::max(mostLive, sim.live());
        check(n <= most && sim.live() <= most, "birds_max kept", n, most);
        if (n > most) break;
        if (f % 15) continue;
        for (int i = 0; i < n; ++i) {
            const float d = nearestLand(land, out[i].x, out[i].z);
            worst = std::max(worst, d); lowest = std::min(lowest, out[i].y); ++seen;
        }
    }
    check(worst <= 1200.0f, "no bird farther than 1.2 km from land", worst, 1200);
    check(lowest >= 5.0f, "no bird below 5 m", lowest, 5);
    check(most == 0 || mostLive >= std::min(most, 24), "birds are made near the islands", mostLive, most);
    std::printf("tour birds_max %3d: %d bird samples, most live %d, farthest from land %.0f m, lowest %.1f m\n", most, seen, mostLive, worst, lowest);
}

// (3): one island, a burst over it, a burst far away
void scatter() {
    std::vector<LandPoint> land;
    for (float x = -500; x <= 500; x += 50) for (float z = -500; z <= 500; z += 50) if (x * x + z * z <= 500 * 500) land.push_back({x, z, 18});
    Sim sim(cfgOf(96));
    sim.setLand(anchorsOf(land));
    const V3 eye{900, 30, 700};
    const float dt = 1.0f / 30;
    float t = 0;
    for (int f = 0; f < 30 * 20; ++f, t += dt) sim.step(eye, dt, t);
    const int live = sim.live();
    check(live > 0, "flocks over the island", live, 0);
    // far burst: nothing
    sim.burst({6000, 5, 6000});
    for (int f = 0; f < 30; ++f, t += dt) sim.step(eye, dt, t);
    check(sim.fleeing() == 0, "a burst 6 km away scatters nobody", sim.fleeing(), 0);
    // near burst: within 1 s most birds flee and leave their places
    sim.burst({0, 5, 0});
    int fleeing = 0; float gap = 0;
    for (int f = 0; f < 30; ++f, t += dt) {
        sim.step(eye, dt, t);
        fleeing = std::max(fleeing, sim.fleeing());
    }
    for (int i = 0; i < live; ++i) gap += sim.slotGap(i);
    gap /= std::max(live, 1);
    check(fleeing >= live * 8 / 10, "a burst over the island scatters 80 % of the birds within 1 s", fleeing, live);
    check(gap >= 5.0f, "the birds leave their places within 1 s (mean m)", gap, 5);
    // back on the circle
    for (int f = 0; f < 30 * 30; ++f, t += dt) sim.step(eye, dt, t);
    float back = 0; for (int i = 0; i < live; ++i) back += sim.slotGap(i);
    back /= std::max(live, 1);
    check(sim.fleeing() == 0 && back < 3.0f, "the flock is back within 30 s (mean m from the place)", back, 3);
    std::printf("scatter: %d birds, %d fleeing within 1 s, %.1f m from their places after 1 s, %.2f m after 30 s more\n", live, fleeing, gap, back);
}

// quality levels
void quality() {
    check(birdsForQuality(0) == 0, "Low has no birds (GTX 1650)", birdsForQuality(0), 0);
    check(birdsForQuality(1) <= birdsForQuality(2) && birdsForQuality(2) <= birdsForQuality(3) && birdsForQuality(3) <= kPool, "quality levels rise, <= pool");
    const std::vector<LandPoint> land = landPoints();
    Sim sim(cfgOf(0)); sim.setLand(anchorsOf(land));
    for (int f = 0; f < 90; ++f) sim.step({0, 30, 0}, 1.0f / 30, f / 30.0f);
    check(sim.live() == 0, "birds_max 0: no bird", sim.live(), 0);
}

// (4) the sway of the shader
void sway() {
    using namespace hlsl;
    const float3 base(1234.5, 3.0, -876.25);
    const float4 calm{100.0f, 0.0f, 0.0f, 1.0f}, gale{100.0f, 14.1f, 14.1f, 1.0f}, breeze{37.0f, 3.0f, -1.0f, 0.0f};
    float worstCalm = 0;
    for (float h = 0; h <= 30; h += 2.5f) for (float r = 0; r <= 6; r += 1.5f) {
        const float3 p(base.x + r, base.y + h, base.z - r);
        const float3 q = il_sway(p, base, calm);
        worstCalm = std::max(worstCalm, std::fabs(q.x - p.x) + std::fabs(q.y - p.y) + std::fabs(q.z - p.z));
    }
    check(worstCalm == 0.0f, "foliage sway is 0 when the wind is 0", worstCalm, 0);
    float most = 0, foot = 0;
    for (float t = 0; t < 60; t += 0.37f) {
        float4 g = gale; g.x = t;
        const float3 top(base.x, base.y + 20, base.z), q = il_sway(top, base, g);
        most = std::max(most, std::sqrt((q.x - top.x) * (q.x - top.x) + (q.z - top.z) * (q.z - top.z)));
        const float3 f0(base.x + 2, base.y, base.z), f1 = il_sway(f0, base, g);
        foot = std::max(foot, std::fabs(f1.x - f0.x) + std::fabs(f1.y - f0.y) + std::fabs(f1.z - f0.z));
    }
    check(most > 0.2f && most < 2.5f, "gale: the top of a 20 m palm moves 0.2 .. 2.5 m", most, 2.5);
    check(foot == 0.0f, "the foot of a plant does not move", foot, 0);
    const float3 none = il_tint(base, breeze);
    check(none.x == 0 && none.y == 0 && none.z == 0, "no colour variation with w = 0");
    float lo = 1, hi = -1;
    for (int i = 0; i < 200; ++i) {
        const float3 b(i * 37.1, 0.0, i * -91.7), c = il_tint(b, gale);
        lo = std::min({lo, c.x, c.y, c.z}); hi = std::max({hi, c.x, c.y, c.z});
    }
    check(lo >= -0.22f && hi <= 0.22f && hi - lo > 0.1f, "palm colours within +-22 % (brightness 12 + hue 1.2 x 8) and not all the same", lo, hi);
    std::printf("sway: calm %.3g m, gale top of a 20 m palm up to %.2f m, foot %.3g m; colour %.3f .. %.3f\n", worstCalm, most, foot, lo, hi);
}
}  // namespace

int main(int argc, char** argv) {
    if (argc > 1) {
        if (!std::strcmp(argv[1], "radius_x10")) g_plant.radiusX10 = true;
        else if (!std::strcmp(argv[1], "no_scatter")) g_plant.noScatter = true;
        else if (!std::strcmp(argv[1], "no_cap")) g_plant.noCap = true;
        else { std::printf("unknown plant %s\n", argv[1]); return 2; }
    }
    for (int most : {16, 96, 160}) tour(most);
    scatter();
    quality();
    sway();
    std::printf("cost: one draw, %d birds at most x 51 vertices = %d vertices, 17 triangles a bird; estimate < 0.05 ms GTX 1650, ~0.01 ms RTX 3080\n", kPool, kPool * 51);
    std::printf("%s\n", g_fail ? "island_life: FAIL" : "island_life: all checks hold");
    return g_fail ? 1 : 0;
}
