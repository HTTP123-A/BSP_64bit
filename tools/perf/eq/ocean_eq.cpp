// sampleGrid cell/rest arithmetic and ring triangles: b1107 form against the 27cb117ec form, bit for bit.
#include <emmintrin.h>
#include <xmmintrin.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <random>
using s32 = int32_t; using u32 = uint32_t;
constexpr s32 kGrid = 64;
static u32 bits(float f) { u32 b; memcpy(&b, &f, 4); return b; }
struct Cell { float restX, restZ; s32 l, u, r, w; };
static Cell oldCell(float x, float z) {
    const auto whole = [](float v) { return v > -2147483649.0 && v < 2147483648.0 ? static_cast<s32>(v) : static_cast<s32>(2147483648u); };
    const auto inside = [](s32 i) { return i < 0 ? 0 : i > kGrid - 1 ? kGrid - 1 : i; };
    const float atX = static_cast<float>(x * static_cast<double>(kGrid - 1)), atZ = static_cast<float>(z * static_cast<double>(kGrid - 1));
    const float cellX = static_cast<float>(std::floor(static_cast<double>(atX))), cellZ = static_cast<float>(std::floor(static_cast<double>(atZ)));
    const float restX = atX - cellX, restZ = atZ - cellZ;
    const s32 left = inside(whole(cellX)), upper = inside(whole(cellZ));
    return {restX, restZ, left, upper, inside((left + 1) % kGrid), inside((upper + 1) % kGrid)};
}
static Cell newCell(float x, float z) {
    const float atX = x * (kGrid - 1), atZ = z * (kGrid - 1);
    const float cellX = std::floor(atX), cellZ = std::floor(atZ);
    const float restX = atX - cellX, restZ = atZ - cellZ;
    const auto inside = [](float cell) { return std::clamp(_mm_cvttss_si32(_mm_set_ss(cell)), 0, kGrid - 1); };
    const s32 left = inside(cellX), upper = inside(cellZ);
    return {restX, restZ, left, upper, (left + 1) % kGrid, (upper + 1) % kGrid};
}
struct V3 { float x, y, z; };
struct Ring { V3 place; float radius, bornAt, left, life, strength, speed; };
struct P { V3 at, centre; float radius, born, strength, speed; };
static void oldRing(const Ring& ring, P* p) {
    const float far = ring.radius / 0.5f, side = std::sqrt(far * far - ring.radius * ring.radius);
    const V3 c[3] = {{0, 0, far}, {side, 0, -ring.radius}, {-side, 0, -ring.radius}};
    const float strength = ring.left / ring.life * ring.strength;
    for (int i = 0; i < 3; ++i) p[i] = {{ring.place.x + c[i].x, ring.place.y + c[i].y, ring.place.z + c[i].z}, ring.place, ring.radius, ring.bornAt, strength, ring.speed};
}
static void newRings(const Ring* rings, s32 count, P* points) {
    for (s32 i = 0; i < count; i += 4) {
        const s32 n = std::min(4, count - i);
        const Ring* batch[4];
        for (s32 j = 0; j < 4; ++j) batch[j] = &rings[i + (j < n ? j : 0)];
        const auto load = [&](float Ring::*f) { return _mm_set_ps(batch[3]->*f, batch[2]->*f, batch[1]->*f, batch[0]->*f); };
        const __m128 radius = load(&Ring::radius), far = _mm_add_ps(radius, radius);
        float sides[4], strengths[4];
        _mm_storeu_ps(sides, _mm_sqrt_ps(_mm_sub_ps(_mm_mul_ps(far, far), _mm_mul_ps(radius, radius))));
        _mm_storeu_ps(strengths, _mm_mul_ps(_mm_div_ps(load(&Ring::left), load(&Ring::life)), load(&Ring::strength)));
        for (s32 j = 0; j < n; ++j) {
            const Ring& ring = *batch[j]; const V3 centre = ring.place; const float back = centre.z + -ring.radius;
            const auto emit = [&](float x, float z) { *points++ = {{x, centre.y + 0.0f, z}, centre, ring.radius, ring.bornAt, strengths[j], ring.speed}; };
            emit(centre.x + 0.0f, centre.z + ring.radius * 2); emit(centre.x + sides[j], back); emit(centre.x + -sides[j], back);
        }
    }
}
// equal up to the sign of a zero coordinate (place.x + 0.0f turns -0 into +0 in the old form)
static unsigned long long g_nan;
static bool same(const P& a, const P& b, bool& zeroSign) {
    if (!memcmp(&a, &b, sizeof a)) return true;
    for (int k = 0; k < 12; ++k) { const u32 x = bits((&a.at.x)[k]), y = bits((&b.at.x)[k]); const bool nan2 = (x & 0x7fffffffu) > 0x7f800000u && (y & 0x7fffffffu) > 0x7f800000u; if (x != y && !nan2 && !((x | y) == 0x80000000u && (x & 0x7fffffffu) == 0)) return false; if (x != y && nan2) ++g_nan; }
    zeroSign = true; return true;
}
int main() {
    std::mt19937 rng(7);
    std::uniform_real_distribution<float> u(-2.f, 3.f), big(-1e3f, 1e3f), pos(0.01f, 500.f);
    const float edge[] = {0.f, -0.f, 1.f, -1.f, 1.0f - 1e-7f, 63.f / 64.f, INFINITY, -INFINITY, NAN, 1e-40f, 3e9f, -3e9f, 1e30f};
    unsigned long long n = 0, bad = 0;
    for (int i = 0; i < 20000000; ++i) {
        float x = u(rng), z = (i & 1) ? u(rng) : big(rng);
        if (i % 13 == 0) x = edge[rng() % 13];
        if (i % 17 == 0) { u32 b = rng(); memcpy(&z, &b, 4); }
        const Cell a = oldCell(x, z), b = newCell(x, z); ++n;
        if (memcmp(&a, &b, sizeof a) && ++bad <= 5) printf("cell DIFF x %08X z %08X\n", bits(x), bits(z));
    }
    printf("sampleGrid cells: %llu cases, %llu differences\n", n, bad);
    unsigned long long rn = 0, rbad = 0, zero = 0;
    for (int round = 0; round < 300000; ++round) {
        Ring rings[11]; const s32 count = 1 + rng() % 11;
        for (s32 k = 0; k < count; ++k) {
            rings[k] = {{big(rng), big(rng) / 100, big(rng)}, pos(rng), pos(rng), pos(rng), pos(rng), pos(rng), pos(rng)};
            if (round % 9 == 0) (&rings[k].place.x)[rng() % 3] = (rng() & 1) ? -0.f : 0.f;
            if (round % 23 == 0) (&rings[k].radius)[rng() % 6] = edge[rng() % 13];
        }
        P a[33], b[33];
        for (s32 k = 0; k < count; ++k) oldRing(rings[k], a + 3 * k);
        newRings(rings, count, b);
        for (s32 k = 0; k < 3 * count; ++k) { bool z0 = false; ++rn; if (!same(a[k], b[k], z0)) { if (++rbad <= 5) printf("ring DIFF round %d point %d\n", round, k); } else zero += z0; }
    }
    printf("ring points: %llu cases, %llu differences, %llu only in the sign of a zero coordinate, %llu NaN words with another sign or payload\n", rn, rbad, zero, g_nan);
    return (bad || rbad) ? 1 : 0;
}
