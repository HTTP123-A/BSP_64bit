// sky_patch.h (ng2_sky 25/12) - [v] sky_clouds 0 / 1 / 2 = Off / Low / High: the clouds of OUR overcast skies (sky_201 light, sky_202 heavy, sky_203 storm)
// drift slowly with the wind and get fine detail. No D3D here: the text patch of the sky box shaders and the plain data the host side
// (bsp_r4host_sky.inl) hands to them. Used by compileCached, by the shader sweep and by tools/checks/sky_patch.py (which compiles this very file).
//   Off  = the stock text, byte for byte. A sky that is not ours (no marker) takes the stock lines of the patched text: the same pixels.
//   Low  = drift only: 2 reads of a cube map instead of the stock's 4 reads + 4 exponents: about the cost of the stock shader (GTX 1650: +0.015 ms at 1080p).
//   High = drift + detail: 3 reads of the cube, 2 of a noise tile.
// How the host knows our skies: it sees texture data, never names (D3D9 has none), and the scene packet comes only with ocean_v5. So the three textures of a
//   sky carry a MARK in the first 24 texels of row 0: a texel with its mantissas halved and its exponent + 1 is the same colour (within 0.4 % of white)
//   and stands for 1; every normal RGBE texel (largest mantissa >= 128) stands for 0. No stock sky has it (sky_patch.py reads all of them).
// The drift: the picture is baked, so the look-up direction moves: a point P = d.xz / d.y of a cloud plane is read at P - wind * (phase - 1/2). Two phases
//   half a cycle apart are cross-faded, each one jumps back while its weight is 0. A cube of all five faces is read, so a moved look-up that leaves its
//   wall lands in the next one: no seam, nothing to clamp. In d the step is wind * d.y: finite overhead, 0 at the horizon; fade() makes it exactly 0 below
//   SK_LO (2.6 degrees), so the haze stands still.
// The detail: a tile of noise (mean 1/2, mips down to its mean: what is smaller than a pixel is grey, no shimmer) moves with the same wind, without phases. It
//   bends the look-up by about a texel (strong at cloud edges, nothing in an even sky, brightness kept) and scales the light by 1 +- a few % where
//   the picture differs from its own blurred copy.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace sky {
inline const char* levelName(int level) { return level >= 2 ? "High" : (level == 1 ? "Low" : "Off"); }

// ---- the text patch
inline bool isPs(const std::string& f) { return f == "skybox0F3.pso.hlsl" || f == "skybox0T3.pso.hlsl"; }
inline bool isVs(const std::string& f) { return f == "skybox0F3.vso.hlsl" || f == "skybox0T3.vso.hlsl"; }
inline bool isTarget(const std::string& f) { return isPs(f) || isVs(f); }
// the level this file is compiled at: 0 = stock text and stock cache name. The VS has one text for both levels (1).
inline int levelFor(const std::string& file, int setting) {
    if (setting <= 0) return 0;
    return isVs(file) ? 1 : isPs(file) ? std::min(setting, 2) : 0;
}

static const char* const kHlsl = R"SKY(// ---- sky_clouds (renderer host_dx11/sky_patch.h): drift and detail of our overcast skies, SK_LEVEL 1 Low, 2 High
cbuffer cbSky : register(b10) { float4 skOn; float4 skWind; float4 skNoise; };   // skOn: 1 = one of our skies, phase, warp, detail; skWind.xy: plane units of one cycle; skNoise: offsets of the two noise reads
TextureCube<float3> SkCube : register(t20); Texture2D<float2> SkTile : register(t21); SamplerState SkS : register(s14);
#define SK_LO 0.045
#define SK_HI 0.22
float3 skClouds(float3 box) {
    float3 d = box / max(length(box), 1e-3); d.y = max(d.y, 0.0);
    const float fade = smoothstep(SK_LO, SK_HI, d.y);
    const float ph = skOn.y + dot(d, float3(0.31, 0.17, -0.23)), p0 = frac(ph), p1 = frac(ph + 0.5), w1 = saturate(abs(2.0 * p0 - 1.0) * 2.5 - 0.75);   // one phase alone for 3/5 of the time (two at once are softer); the phase differs over the sky: it never fades as a whole
    float3 a = d, b = d;
    a.xz -= skWind.xy * ((p0 - 0.5) * fade * d.y); b.xz -= skWind.xy * ((p1 - 0.5) * fade * d.y);
#if SK_LEVEL >= 2
    const float2 P = d.xz / max(d.y, SK_LO);
    const float2 n = SkTile.Sample(SkS, P * 2.6 - skNoise.xy) + SkTile.Sample(SkS, P.yx * 0.83 - skNoise.zw) - 1.0;   // mean 0
    a.xz += n * (skOn.z * fade); b.xz += n * (skOn.z * fade);
#endif
    float3 c = lerp(SkCube.SampleLevel(SkS, a, 0), SkCube.SampleLevel(SkS, b, 0), w1);
#if SK_LEVEL >= 2
    const float3 soft = SkCube.SampleLevel(SkS, d, 4);
    const float lc = dot(c, float3(0.3, 0.5, 0.2)), ls = dot(soft, float3(0.3, 0.5, 0.2)), k = abs(lc - ls) / max(ls, 1e-5);
    c *= 1.0 + n.x * (skOn.w * fade * k / (k + 0.06));   // detail where there is cloud structure
#endif
    return c;
}
// ---- end sky_clouds
)SKY";

// true = src is the patched text; false = src untouched, why says what was missing. Every anchor must be there exactly once and in order.
inline bool apply(const std::string& file, std::string& src, int level, std::string* why = nullptr) {
    auto no = [&](const char* w) { if (why) *why = w; return false; };
    if (!isTarget(file)) return no("not a sky box shader");
    if (level < 1 || level > 2) return no("level not 1 or 2");
    std::string s; s.reserve(src.size() + 4096); for (const char ch : src) if (ch != '\r') s += ch;
    auto one = [&](const std::string& what) -> size_t { const size_t a = s.find(what); return a == std::string::npos || s.find(what, a + 1) != std::string::npos ? std::string::npos : a; };
    const size_t none = std::string::npos;
    if (isVs(file)) {   // r0.xyz = the vertex in the box's own axes (half width 5000): the PS gets it in t2, which the stock text leaves 0
        const std::string box = "    r1.x = dot(r0.xyzw, C[77].xyzw);\n", out = "    OUT.t1 = o2;\n";
        size_t p = one(out); const size_t q = one(box);
        if (q == none) return no("box position"); if (p == none || p < q) return no("OUT.t1");
        s.insert(p + out.size(), "    OUT.t2 = float4(sk_box, 0.0);   // sky_clouds: the direction in the sky's own axes\n");
        s.insert(q, "    const float3 sk_box = r0.xyz;   // sky_clouds\n");
        src.swap(s); return true;
    }
    const std::string first = "    r0.xyzw = T0.Sample(S0, (v0.xyzw).xy);\n", last = "    r2.xyz = (lerp(r0.xyzw, r1.xyzw, r4.yyyy)).xyz;\n    r0.xyz = (r2.xyzw * C[78].xxxx).xyz;\n", mainAt = "PSOUT main(DX9V IN) {\n";
    const size_t a = one(first), b = one(last), m = one(mainAt);
    if (a == none) return no("first texture read"); if (b == none || b < a) return no("blend and luminance"); if (m == none || m > a) return no("main");
    const size_t lerpEnd = s.find('\n', b) + 1;
    s.insert(lerpEnd, "    }\n");
    s.insert(a, "    [branch] if (skOn.x > 0.5) r2.xyz = skClouds(IN.t2.xyz);   // sky_clouds\n    else {   // the stock picture\n");
    s.insert(m, "#define SK_LEVEL " + std::to_string(level) + "\n" + kHlsl);
    src.swap(s); return true;
}

// ---- the mark of our textures: 24 bits in row 0 (first bit = texel 0): 16 bits kMagic, 2 bits step (1 light, 2 heavy, 3 storm), 2 bits face (1 a, 2 b, 3 c), 4 bits check
constexpr uint32_t kMagic = 0x5C39, kMarkTexels = 24;
struct Mark { int step = 0, face = 0; };   // step 0 = not ours
inline uint32_t markBits(int step, int face) { return kMagic << 8 | (uint32_t)step << 6 | (uint32_t)face << 4 | ((((uint32_t)step * 5 + (uint32_t)face * 3) & 15) ^ 9); }
inline Mark readMark(const uint8_t* bgra, uint32_t texels) {
    Mark m; if (texels < kMarkTexels) return m;
    uint32_t v = 0; for (uint32_t i = 0; i < kMarkTexels; i++) { const uint8_t* p = bgra + 4 * i; v = v << 1 | (std::max(p[0], std::max(p[1], p[2])) < 128 ? 1u : 0u); }
    const int step = (v >> 6) & 3, face = (v >> 4) & 3;
    if (step && face && v == markBits(step, face)) { m.step = step; m.face = face; }
    return m;
}
// the share of the sun that comes through (the sea's glitter and highlights)
inline float sunShare(int step) { return step == 1 ? 0.35f : step == 2 ? 0.12f : step == 3 ? 0.05f : 1.f; }
// the share of the sun's DISC that is seen: what glitters on the sea and dazzles the eye. The few percent of thick cloud (steps 2, 3) are scattered light without a disc.
inline float sunDisc(int step) { return step >= 2 ? 0.f : sunShare(step); }

// ---- the cube: R9G9B9E5, a wall texture's texel = a cube texel. Edge = the width of b and c.
constexpr int kCubeMips = 6;   // level 4 is read as the blurred copy
struct Rgbe { const uint8_t* p = nullptr; uint32_t w = 0, h = 0; };   // B8G8R8A8 rows without gaps, value = rgb / 255 * 2^(a - 128)
inline float pow2(int e) { const uint32_t b = (uint32_t)(e + 127) << 23; float f; memcpy(&f, &b, 4); return f; }   // -126 .. 127
inline uint32_t pack9e5(const float c[3]) {
    float v[3], mx = 0.f; for (int i = 0; i < 3; i++) { v[i] = std::min(std::max(c[i], 0.f), 65408.f); mx = std::max(mx, v[i]); }
    uint32_t b; memcpy(&b, &mx, 4); int e = std::max((int)(b >> 23) - 126, -15); float k = pow2(9 - e);   // mx < 2^e
    if (mx * k + 0.5f >= 512.f) { e++; k *= 0.5f; }
    return (uint32_t)(v[0] * k + 0.5f) | (uint32_t)(v[1] * k + 0.5f) << 9 | (uint32_t)(v[2] * k + 0.5f) << 18 | (uint32_t)(e + 15) << 27;
}
inline void unpack9e5(uint32_t t, float c[3]) {
    static const struct Exp { float k[32]; Exp() { for (int i = 0; i < 32; i++) k[i] = std::ldexp(1.f, i - 24); } } X;
    const float k = X.k[t >> 27]; c[0] = (t & 511) * k; c[1] = (t >> 9 & 511) * k; c[2] = (t >> 18 & 511) * k;
}
inline uint32_t rgbeTo9e5(const uint8_t* p) {   // the same exponent, 8 bits -> 9 bits of mantissa
    static const struct M { uint32_t m[256]; M() { for (int i = 0; i < 256; i++) m[i] = std::min(511u, (uint32_t)(i * 512.0 / 255.0 + 0.5)); } } T;
    const int e = p[3] - 113;
    if (e < 0 || e > 31) { const float k = pow2(p[3] < 2 ? -126 : p[3] - 128) * (1.f / 255.f), c[3] = {p[2] * k, p[1] * k, p[0] * k}; return pack9e5(c); }
    return T.m[p[2]] | T.m[p[1]] << 9 | T.m[p[0]] << 18 | (uint32_t)e << 27;
}
inline void rgbeFloat(const uint8_t* p, float c[3]) { const float k = pow2(p[3] < 2 ? -126 : p[3] - 128) * (1.f / 255.f); c[0] = p[2] * k; c[1] = p[1] * k; c[2] = p[0] * k; }
// out = faces +x -x +y -y +z -z, each with its mips, as D3D11 wants them (cubeAt = where one starts). false = sizes that do not fit.
// Flat arrays on purpose: r4core.obj is close to the linker's limit of sections, new container types would cost a hundred.
// Where a direction lies in the textures (models/sky/skybox.mmod): b upper half = the wall x = +5000, b lower = x = -5000, c upper = z = -5000,
// c lower = z = +5000, all seen from inside (columns run against the cube's); a = the roof, its row 0 at z = +5000. No wall goes below the horizon.
inline size_t cubeAt(uint32_t n, int face, int mip) { size_t f = 0, o = 0; for (int m = 0; m < kCubeMips; m++) { if (m < mip) o += (size_t)(n >> m) * (n >> m); f += (size_t)(n >> m) * (n >> m); } return f * face + o; }
inline bool buildCube(const Rgbe& a, const Rgbe& b, const Rgbe& c, std::vector<uint32_t>& out) {
    const uint32_t n = b.w, h = n / 2;
    if (!a.p || !b.p || !c.p || n < 64 || n > 2048 || (n & (n - 1)) || b.h != n || c.w != n || c.h != n || a.w != a.h || a.w < 64 || a.w > n) return false;
    out.assign(cubeAt(n, 6, 0), 0u);
    double low[3] = {}; uint32_t lowN = 0;
    auto wall = [&](int face, const Rgbe& t, uint32_t row0) {
        uint32_t* f = &out[cubeAt(n, face, 0)];
        for (uint32_t y = 0; y < h; y++) { const uint8_t* s = t.p + (size_t)(row0 + y) * n * 4; uint32_t* d = &f[(size_t)y * n]; for (uint32_t x = 0; x < n; x++) d[x] = rgbeTo9e5(s + (size_t)(n - 1 - x) * 4); }
        for (uint32_t y = h; y < n; y++) memcpy(&f[(size_t)y * n], &f[(size_t)(n - 1 - y) * n], n * 4);   // under the horizon: the mirrored picture (only the filter of the last row reads it)
        for (uint32_t x = 0; x < n; x++) { float v[3]; unpack9e5(f[(size_t)(h - 1) * n + x], v); for (int i = 0; i < 3; i++) low[i] += v[i]; lowN++; }
    };
    wall(0, b, 0); wall(1, b, h); wall(5, c, 0); wall(4, c, h);
    uint32_t* r = &out[cubeAt(n, 2, 0)];
    for (uint32_t y = 0; y < n; y++) {
        const uint32_t ty = n - 1 - y;   // row 0 of the picture is z = +, the cube's last row
        if (a.w == n) { const uint8_t* s = a.p + (size_t)ty * n * 4; for (uint32_t x = 0; x < n; x++) r[(size_t)y * n + x] = rgbeTo9e5(s + (size_t)x * 4); continue; }
        const float k = (float)a.w / n, fy = std::min(std::max((ty + 0.5f) * k - 0.5f, 0.f), a.h - 1.f); const uint32_t y0 = (uint32_t)fy, y1 = std::min(y0 + 1, a.h - 1); const float wy = fy - y0;
        const uint8_t *s0 = a.p + (size_t)y0 * a.w * 4, *s1 = a.p + (size_t)y1 * a.w * 4;
        for (uint32_t x = 0; x < n; x++) {
            const float fx = std::min(std::max((x + 0.5f) * k - 0.5f, 0.f), a.w - 1.f); const uint32_t x0 = (uint32_t)fx, x1 = std::min(x0 + 1, a.w - 1); const float wx = fx - x0;
            float p[4][3], v[3]; rgbeFloat(s0 + x0 * 4, p[0]); rgbeFloat(s0 + x1 * 4, p[1]); rgbeFloat(s1 + x0 * 4, p[2]); rgbeFloat(s1 + x1 * 4, p[3]);
            for (int i = 0; i < 3; i++) v[i] = (p[0][i] * (1 - wx) + p[1][i] * wx) * (1 - wy) + (p[2][i] * (1 - wx) + p[3][i] * wx) * wy;
            r[(size_t)y * n + x] = pack9e5(v);
        }
    }
    const float under[3] = {(float)(low[0] / lowN), (float)(low[1] / lowN), (float)(low[2] / lowN)};
    const uint32_t down = pack9e5(under); for (size_t i = cubeAt(n, 3, 0), e = cubeAt(n, 4, 0); i < e; i++) out[i] = down;
    for (int f : {0, 1, 2, 4, 5}) for (int m = 1; m < kCubeMips; m++) {
        const uint32_t *s = &out[cubeAt(n, f, m - 1)], w = n >> m, sw = w * 2; uint32_t* d = &out[cubeAt(n, f, m)];
        const uint32_t rows = f == 2 ? w : w / 2;   // a wall: the upper half, then its mirror
        for (uint32_t y = 0; y < rows; y++) for (uint32_t x = 0; x < w; x++) {
            float v[3] = {}, t[3]; const uint32_t* q = &s[(size_t)y * 2 * sw + x * 2];
            for (const uint32_t* e : {q, q + 1, q + sw, q + sw + 1}) { unpack9e5(*e, t); for (int i = 0; i < 3; i++) v[i] += t[i] * 0.25f; }
            d[(size_t)y * w + x] = pack9e5(v);
        }
        for (uint32_t y = rows; y < w; y++) memcpy(&d[(size_t)y * w], &d[(size_t)(w - 1 - y) * w], w * 4);
    }
    return true;
}

// ---- the noise tile: 512 x 512 R8G8 that repeats, waves of 64 .. 2 texels, mean exactly 1/2 on every level
constexpr uint32_t kTile = 512; constexpr int kTileMips = 10;
inline size_t tileAt(int mip) { size_t o = 0; for (int m = 0; m < mip; m++) o += (size_t)(kTile >> m) * (kTile >> m) * 2; return o; }
inline float tileHash(uint32_t x, uint32_t y, uint32_t s) { uint32_t h = x * 0x9E3779B1u ^ y * 0x85EBCA77u ^ s * 0xC2B2AE3Du; h ^= h >> 15; h *= 0x2C1B3C6Du; h ^= h >> 12; h *= 0x297A2D39u; h ^= h >> 15; return (h & 0xFFFF) / 65535.f - 0.5f; }
inline void buildTile(std::vector<uint8_t>& out) {
    out.assign(tileAt(kTileMips), 0); std::vector<float> v((size_t)kTile * kTile * 2, 0.f), g;
    float amp = 1.f; uint32_t seed = 1;
    for (uint32_t cell = 128; cell >= 1; cell /= 2, amp *= 0.5f) for (uint32_t ch = 0; ch < 2; ch++, seed++) {
        const uint32_t n = kTile / cell; g.assign((size_t)n * n, 0.f); for (uint32_t y = 0; y < n; y++) for (uint32_t x = 0; x < n; x++) g[(size_t)y * n + x] = tileHash(x, y, seed) * amp;
        float w[128]; for (uint32_t i = 0; i < cell; i++) { const float t = (float)i / cell; w[i] = t * t * (3.f - 2.f * t); }
        for (uint32_t y = 0; y < kTile; y++) {
            const float *g0 = &g[(size_t)(y / cell) * n], *g1 = &g[(size_t)((y / cell + 1) % n) * n], wy = w[y % cell]; float* d = &v[(size_t)y * kTile * 2 + ch];
            for (uint32_t x = 0; x < kTile; x++) { const uint32_t i = x / cell, j = (i + 1) % n; const float wx = w[x % cell], p = g0[i] + (g0[j] - g0[i]) * wx, q = g1[i] + (g1[j] - g1[i]) * wx; d[x * 2] += p + (q - p) * wy; }
        }
    }
    for (uint32_t ch = 0; ch < 2; ch++) {   // mean 0, rms 0.2
        double m = 0, q = 0; const size_t n = (size_t)kTile * kTile; for (size_t i = 0; i < n; i++) m += v[i * 2 + ch];
        m /= n; for (size_t i = 0; i < n; i++) q += (v[i * 2 + ch] - m) * (v[i * 2 + ch] - m);
        const float k = (float)(0.2 / std::sqrt(q / n)); for (size_t i = 0; i < n; i++) v[i * 2 + ch] = std::min(std::max((float)(v[i * 2 + ch] - m) * k, -0.5f), 0.5f);
    }
    for (int l = 0; l < kTileMips; l++) {
        const uint32_t n = kTile >> l; uint8_t* o = &out[tileAt(l)];
        float carry[2] = {};   // error diffusion: the 8 bit values keep the mean
        for (size_t i = 0; i < (size_t)n * n * 2; i++) { const float x = (v[i] + 0.5f) * 255.f + carry[i & 1]; const int b = std::min(std::max((int)std::floor(x + 0.5f), 0), 255); carry[i & 1] = x - b; o[i] = (uint8_t)b; }
        for (uint32_t y = 0; y < n / 2; y++) for (uint32_t x = 0; x < n / 2; x++) for (uint32_t c = 0; c < 2; c++) {   // the next level, in place: a value is written after its four were read
            const size_t q = ((size_t)y * 2 * n + x * 2) * 2 + c; v[((size_t)y * (n / 2) + x) * 2 + c] = 0.25f * (v[q] + v[q + 2] + v[q + n * 2] + v[q + n * 2 + 2]); }
    }
}

// ---- cbSky. travel = the way of the clouds in cloud-plane units (1 unit = the height of the clouds; the host adds speed * game seconds, a double).
constexpr double kCloud = 0.6;              // length of a cloud in plane units (sky_patch.py measures it on the pictures)
constexpr double kCycle = 0.12;             // way of one phase
constexpr float kWarp = 0.006f, kDetail = 0.18f;   // looked at on hdr_sky_202, 1080p and 4K: more small waves in the tile look like cloth
constexpr float kHeading[2] = {0.94f, 0.342f};   // the clouds go toward azimuth 70 degrees (world x, z)
inline double speed(int step) { return kCloud * (step >= 3 ? 1.5 : step == 2 ? 1.25 : 1.0) / 60.0; }   // cloud lengths a minute -> units a second
// rowX / rowZ: the x and z row of the sky's world matrix (VS c77, c79): the wind is fixed in the world, the look-up is in the box's own axes
inline void constants(double travel, const float rowX[4], const float rowZ[4], float o[12]) {
    float w[2] = {rowX[0] * kHeading[0] + rowZ[0] * kHeading[1], rowX[2] * kHeading[0] + rowZ[2] * kHeading[1]};
    const float l = std::sqrt(w[0] * w[0] + w[1] * w[1]); if (l > 1e-6f && l < 1e6f) { w[0] /= l; w[1] /= l; } else { w[0] = 1.f; w[1] = 0.f; }
    auto wrap = [](double x) { return (float)(x - std::floor(x)); };
    o[0] = 1.f; o[1] = wrap(travel / kCycle); o[2] = kWarp; o[3] = kDetail;
    o[4] = w[0] * (float)kCycle; o[5] = w[1] * (float)kCycle; o[6] = o[7] = 0.f;
    o[8] = wrap(travel * w[0] * 2.6); o[9] = wrap(travel * w[1] * 2.6); o[10] = wrap(travel * w[1] * 0.83); o[11] = wrap(travel * w[0] * 0.83);
}
}   // namespace sky
