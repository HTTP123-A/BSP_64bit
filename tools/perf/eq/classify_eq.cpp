// old classify (b1107 13802cc8b) against the new one in own/hot_node.h: same result for random and edge inputs.
#include "own/hot_node.h"
#include <cstdio>
#include <cstring>
#include <random>
#include <cmath>
using namespace hot;
static u32 classifyOld(const PlaneSet& set, const Sphere& sphere, u32 sides = 0) {
    const __m128 centre = load3(&sphere.centre);
    for (s32 i = 0; i < set.count; ++i) {
        const float distance = dot3(load3(&set.planes[i].normal), centre) - set.planes[i].distance;
        if (distance < -sphere.radius) return kOutside;
        if (distance > sphere.radius) sides |= 1u << ((2 * i) & 31);
    }
    return sides;
}
int main(int argc, char** argv) {
    std::mt19937 rng(12345);
    std::uniform_real_distribution<float> u(-100.f, 100.f), r(0.f, 60.f);
    const float edge[] = {0.f, -0.f, 1.f, -1.f, INFINITY, -INFINITY, NAN, 1e-40f, -1e-40f, 3.4e38f};
    unsigned long long n = 0, bad = 0;
    for (int round = 0; round < 4000000; ++round) {
        PlaneSet s{}; Sphere sp{};
        s.count = rng() % 17;
        for (int i = 0; i < 16; ++i) {
            s.planes[i].normal = {u(rng) / 100.f, u(rng) / 100.f, u(rng) / 100.f};
            s.planes[i].distance = u(rng); s.planes[i].unknown10 = u(rng);
        }
        sp.centre = {u(rng), u(rng), u(rng)}; sp.radius = r(rng);
        if (round % 7 == 0) { float* f = &s.planes[rng() % 16].normal.x; f[rng() % 4] = edge[rng() % 10]; }
        if (round % 11 == 0) { float* f = &sp.centre.x; f[rng() % 4] = edge[rng() % 10]; }
        const u32 start = (round % 5 == 0) ? (rng() & 0x3) : 0;
        const u32 a = classifyOld(s, sp, start), b = classify(s, sp, start);
        ++n; if (a != b && ++bad <= 5) printf("DIFF count %d old %X new %X\n", s.count, a, b);
    }
    printf("classify: %llu cases, %llu differences\n", n, bad);
    return bad != 0;
}
