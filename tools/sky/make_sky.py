"""make_sky.py - computes the three overcast skies: two layers of clouds over a curved earth, ray marched, lit by the sun behind them, the sky above and the sea below.

  python make_sky.py look  <step> [width]      six quick views (sun side, sideways, away, sideways, straight up, half up) without the box: <out>/look_<step>.png
  python make_sky.py make  <step> [wall] [spp] the box: hdr_sky_20x_a/b/c.dds with walls of `wall` texels (2048), the roof half of it, into <out>/big, and 1024 / 512 into <out>/small
  python make_sky.py colour <step>             only the colours again, from the parts that `make` kept
  python make_sky.py views <step>              view_<step>_<azimuth>.png, 1920 x 1080, 60 degrees, from the finished box (runs anywhere)
Needs numpy, PIL and g++ (made for the A40: nice -n 19, SKY_THREADS=16). SKY_OUT = the output folder. Nothing is downloaded and nothing random: the same call makes the same sky.

The march keeps apart where the light comes from: S sun, A sky above, G sea below, B what is behind the clouds, H haze (parts of 1). The clouds are white, so the colours
are chosen afterwards (GRADE) without a new march. H takes the colour of the horizon, which is also the colour of the fog of the scene, and is 1 at the horizon.
"""
import os, subprocess, sys, time, numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import skylib as K
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'src', 'x64', 'clean', 'tests', 'sky_clouds')); import sky_mark     # the mark by which the renderer knows our skies
OUT = os.environ.get('SKY_OUT', 'D:/BSP_work/ng2_sky/sky'); THREADS = os.environ.get('SKY_THREADS', '16')

# ---- the clouds. km, degrees. low / mid: base, thickness, cover (0 .. 1), how much the cover changes from place to place, density (1/km), size of the big forms
CLOUDS = {
    'light': dict(seed=11, sun=40, low=(.95, .70, .54, .55, 28, 1.5), mid=(3.0, .60, .66, .50, 6, 3.2), scud=0, storm=0, far=40, beam=.8, lid=0),
    'heavy': dict(seed=23, sun=30, low=(.75, 1.00, .63, .56, 34, 1.7), mid=(2.8, .80, .85, .60, 13, 3.4), scud=.22, storm=0, far=30, beam=.4, lid=.34),
    'storm': dict(seed=37, sun=25, low=(.65, 1.30, .60, .56, 40, 1.9), mid=(2.8, 1.00, .80, .40, 9, 4.0), scud=.6, storm=1, far=26, beam=.3, lid=0)}
# ---- the colours: light of the sun, of the sky, of the sea, behind the clouds; the horizon toward the sun and away from it; the median of the finished picture
GRADE = {
    'light': dict(sun=(1.00, .93, .83), sky=(.88, .96, 1.08), sea=(.70, .86, .92), back=(.62, .80, 1.06), near=(.455, .45, .438), away=(.31, .335, .365), median=.30, knee=2.6, contrast=.32),
    'heavy': dict(sun=(.56, .485, .375), sky=(.86, .95, 1.09), sea=(.62, .82, .90), back=(.80, .88, 1.00), near=(.268, .262, .243), away=(.118, .134, .155), mist=.5, median=.122, knee=2.2, contrast=.95),
    'storm': dict(sun=(.72, .63, .50), sky=(.78, .93, 1.12), sea=(.55, .80, .88), back=(.80, .88, 1.00), mist=.9, near=(.190, .187, .176), away=(.074, .086, .101), median=.076, knee=1.7, contrast=.60)}

SOURCE = r'''
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <omp.h>
typedef float F; struct V { F x, y, z; };
static inline V operator+(V a, V b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
static inline V operator*(V a, F s) { return {a.x * s, a.y * s, a.z * s}; }
static inline F dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline F sat(F x) { return x < 0 ? 0 : x > 1 ? 1 : x; }
static inline F step3(F a, F b, F x) { x = sat((x - a) / (b - a)); return x * x * (3 - 2 * x); }
static inline F mix(F a, F b, F t) { return a + (b - a) * t; }
static uint32_t gSeed;
static inline uint32_t hash(int x, int y, int z, uint32_t s) {
    uint32_t h = uint32_t(x) * 0x8da6b343u ^ uint32_t(y) * 0xd8163841u ^ uint32_t(z) * 0xcb1ab31fu ^ (s + gSeed) * 0x9e3779b9u;
    h ^= h >> 15; h *= 0x2c1b3c6du; h ^= h >> 12; h *= 0x297a2d39u; return h ^ (h >> 15); }
static inline F grad(uint32_t h, F x, F y, F z) {
    static const F G[16][3] = {{1,1,0},{-1,1,0},{1,-1,0},{-1,-1,0},{1,0,1},{-1,0,1},{1,0,-1},{-1,0,-1},{0,1,1},{0,-1,1},{0,1,-1},{0,-1,-1},{1,1,0},{-1,1,0},{0,-1,1},{0,-1,-1}};
    const F* g = G[h & 15]; return g[0] * x + g[1] * y + g[2] * z; }
static F perlin(V p, uint32_t s) {                              // about -1 .. 1
    F fx = std::floor(p.x), fy = std::floor(p.y), fz = std::floor(p.z); int X = int(fx), Y = int(fy), Z = int(fz); F x = p.x - fx, y = p.y - fy, z = p.z - fz;
    F u = x * x * x * (x * (x * 6 - 15) + 10), v = y * y * y * (y * (y * 6 - 15) + 10), w = z * z * z * (z * (z * 6 - 15) + 10), r[2];
    for (int k = 0; k < 2; ++k) {
        F a = mix(grad(hash(X, Y, Z + k, s), x, y, z - k), grad(hash(X + 1, Y, Z + k, s), x - 1, y, z - k), u);
        F b = mix(grad(hash(X, Y + 1, Z + k, s), x, y - 1, z - k), grad(hash(X + 1, Y + 1, Z + k, s), x - 1, y - 1, z - k), u); r[k] = mix(a, b, v); }
    return mix(r[0], r[1], w); }
static F worley(V p, uint32_t s) {                              // 1 in the middle of a cell, 0 between cells
    int X = int(std::floor(p.x)), Y = int(std::floor(p.y)), Z = int(std::floor(p.z)); F best = 9;
    for (int k = -1; k < 2; ++k) for (int j = -1; j < 2; ++j) for (int i = -1; i < 2; ++i) {
        uint32_t h = hash(X + i, Y + j, Z + k, s); F dx = X + i + (h & 1023) / 1023.f - p.x, dy = Y + j + ((h >> 10) & 1023) / 1023.f - p.y, dz = Z + k + ((h >> 20) & 1023) / 1023.f - p.z;
        best = std::min(best, dx * dx + dy * dy + dz * dz); }
    return 1 - sat(std::sqrt(best)); }
// octaves smaller than the footprint fade out, so the far clouds are smooth and do not sparkle
static F fbm(V p, int n, F foot, uint32_t s, F gain = .5f) {
    F a = 1, sum = 0, norm = 0, size = 1;
    for (int i = 0; i < n; ++i) {
        F keep = sat(1.6f - 2.2f * foot / size); norm += a; if (keep <= 0) { a *= gain; size *= .49f; continue; }
        sum += a * keep * perlin(p, s + i * 17); a *= gain; size *= .49f;
        p = {p.x * 2.04f * .8f + p.z * 2.04f * .6f + 3.1f, p.y * 2.04f + 1.7f, p.z * 2.04f * .8f - p.x * 2.04f * .6f + 9.2f}; }
    return sum / norm; }
static F billow(V p, int n, F foot, uint32_t s) {
    F a = 1, sum = 0, norm = 0, size = 1;
    for (int i = 0; i < n; ++i) { F keep = sat(1.6f - 2.2f * foot / size); norm += a; sum += a * (keep > 0 ? mix(.42f, worley(p, s + i * 31), keep) : .42f); a *= .5f; size *= .47f; p = {p.x * 2.13f + 5.2f, p.y * 2.13f + 1.3f, p.z * 2.13f + 7.9f}; }
    return sum / norm; }

struct Layer { F base, thick, cover, vary, dens, size; };
static Layer low, mid; static F scud, storm, farKm, sunEl, beamK, lid; static V sunDir;
static const F R = 6371;
struct Column { F cover, base, top, power; };                   // of a layer over one place
static Column column(const Layer& l, F x, F z, bool isLow, F foot) {
    const uint32_t s = isLow ? 100 : 500; const F q = 1 / l.size;
    F wx = fbm({x * q * .55f, 3.3f, z * q * .55f}, 3, foot * q, s + 1), wz = fbm({x * q * .55f, 7.7f, z * q * .55f}, 3, foot * q, s + 2);
    F u = (x + 1.5f * l.size * wx) * q, v = (z + 1.5f * l.size * wz) * q;                          // a bent field: long torn bands, not blobs
    F big = fbm({u * .36f, .5f, v * .23f}, 3, foot * q * .3f, s + 3), forms = fbm({u * 1.1f, 2.5f, v * .72f}, 6, foot * q, s + 4, .60f);
    F c = l.cover + l.vary * (1.5f * big + 1.35f * forms), power = 1, base = l.base - (isLow ? .30f : .3f) * l.thick * (.5f * big + forms), top = l.base + l.thick;
    if (lid > 0 && isLow) { F r2 = (x * x * .5f + (z + 1.9f) * (z + 1.9f)) / 3.2f; c += lid * std::exp(-r2); }        // heavy: a dark cloud stands before the sun, the light comes round it
    if (storm > 0) {                                            // the deck of the storm stands over azimuth 20, the lighter edge lies toward the sun side
        F side = (x * .34f + z * .94f); F d = step3(-11, 5, side + 5 * wx + 3 * forms), away = step3(-9, -19, side + 6 * wx + 2 * forms);
        if (isLow) { c = mix(c - .08f, c + .25f, d) - .75f * away; power = mix(.75f, 2.0f, d); base -= .12f * d; top = l.base + l.thick * mix(.60f, 1.9f, d); }
        else { F e = step3(-32, -15, side + 6 * wx); c = mix(c - .85f, c + .1f, e); power = mix(.5f, 2.2f, d); } }
    F t = step3(-.1f, 1.35f, c); top = base + (top - base) * (.12f + 1.25f * t); return {c, base, top, power}; }
static F density(const Layer& l, V p, F y, const Column& c, bool isLow, int detail, F foot) {
    F h = (y - c.base) / (c.top - c.base); if (h <= 0 || h >= 1 || c.cover <= 0) return 0;
    const uint32_t s = isLow ? 200 : 600; const F q = 1 / l.size;
    F form = step3(0, .30f, h) * step3(1, .45f, h), n;
    V a = {p.x * q * 2.1f, y * q * 3.4f, p.z * q * 1.6f};
    n = fbm(a, detail > 0 ? 6 : 3, foot * q * 2.1f, s, .58f);
    F b = detail > 0 ? billow({p.x * q * 3.4f, y * q * 4.4f, p.z * q * 3.4f}, detail > 1 ? 3 : 2, foot * q * 3.4f, s + 9) : .42f;
    F d = c.cover * form - .34f + .80f * n + .70f * (b - .42f);
    if (detail > 1 && d > 0 && d < .5f) d -= (.5f - d) * .8f * sat(.4f + 1.4f * fbm({p.x * 6.f, y * 9.f, p.z * 6.f}, 4, foot * 6.f, s + 77, .62f));   // torn thin edges; the thick parts stay soft
    return sat(d * 1.9f) * l.dens * c.power * (.45f + .55f * sat(.5f + 1.3f * n)); }
static F scudAt(V p, F y, F foot) {                             // low rags under the base
    if (scud <= 0) return 0; F base = low.base * .52f, h = (y - base) / (low.base * .55f); if (h <= 0 || h >= 1) return 0;
    F c = fbm({p.x * .42f, .3f, p.z * .26f}, 4, foot * .42f, 900) + (storm > 0 ? .12f * step3(-10, 8, p.z) : 0); if (c < .02f) return 0;
    F n = fbm({p.x * 2.6f, y * 4.f, p.z * 2.0f}, 5, foot * 2.6f, 920, .56f); return sat((c * 1.7f + n * .8f - .28f) * 1.3f) * step3(0, .35f, h) * step3(1, .5f, h) * 9.f * scud; }
static inline F height(V p) { F r2 = p.x * p.x + p.z * p.z; return p.y + r2 / (2 * R); }           // over the curved sea; the eye is at 0 0 0
static inline F enter(V d, F h) { F b = d.y, k = (1 - d.y * d.y) / R; return k < 1e-9f ? h / b : 2 * h / (b + std::sqrt(b * b + 2 * k * h)); }
static inline F hg(F c, F g) { F k = 1 + g * g - 2 * g * c; return (1 - g * g) / (k * std::sqrt(k)); }   // mean 1
static F upward(const Layer& l, V p, F y, const Column& c, bool isLow, F foot) {                    // the optical depth straight up
    F t = 0, a = y; const int N = 5; F len = std::max(0.f, c.top - y); for (int i = 0; i < N; ++i) { F b = y + len * (i + 1.f) / N, m = (a + b) / 2; t += density(l, p, m, c, isLow, 0, foot) * (b - a); a = b; } return t; }
static inline F through(F tau) { return 1 / (1 + .19f * tau); }                                    // light that comes down through a thick cloud, scattered many times
static F midDepth(F x, F z, F foot) { Column m = column(mid, x, z, false, foot); if (m.cover <= 0) return 0; V p = {x, 0, z}; return upward(mid, p, m.base, m, false, foot); }

static void ray(V d, F pix, F jitter, F* out) {
    F S = 0, A = 0, G = 0, T = 1, W = 0; const F haze = 3.0f / farKm; F mu = dot(d, sunDir);
    F p1 = .42f * hg(mu, .72f) + .58f * hg(mu, -.05f), p2 = .5f * hg(mu, .45f) + .5f, p3 = .3f * hg(mu, .3f) + .7f; p2 = mix(1, p2, .35f + .65f * beamK); 
    p1 = std::min(p1, 6.f) * beamK;
    auto clear = [&](F s) { F h = std::max(0.f, d.y * s + s * s * (1 - d.y * d.y) / (2 * R)); return std::exp(-haze * s * (1 - .42f * std::min(1.f, h / 3))); };   // the haze is thickest low down
    F last = 1;
    auto march = [&](F s0, F s1, bool isLow) {
        const Layer& l = isLow ? low : mid; F s = s0, ds = 0; bool first = true;
        while (s < s1 && T > .004f) {
            ds = std::max(isLow ? .010f : .03f, s * (isLow ? .0065f : .010f)); if (first) { s += ds * jitter; first = false; }
            F at = s + ds * .5f; V p = d * at; F y = height(p), foot = at * pix * 1.3f; F haz = clear(at);
            { F f = 1.15f / l.size * 1.6f, w = l.size * .20f; V a = {p.x * f, y * f * 1.9f, p.z * f};                  // the forms lean and curl with the height: no straight walls when one looks up
              F wx = fbm(a, 4, foot * f, 40, .55f), wz = fbm({a.z + 31.7f, a.y + 4.1f, a.x - 11.3f}, 4, foot * f, 41, .55f); p.x += w * wx + .25f * (y - l.base); p.z += w * wz; }
            Column c = column(l, p.x, p.z, isLow, foot); F k = density(l, p, y, c, isLow, 2, foot); F rag = isLow ? scudAt(p, y, foot) : 0;
            if (k + rag > 1e-3f) {
                F tauUp = upward(l, p, y, c, isLow, foot) + rag * .08f, tau = 0, prev = 0; F over = 1, beam = 1;
                static const F L[6] = {.03f, .09f, .2f, .4f, .75f, 1.3f};
                for (int i = 0; i < 6; ++i) { F r = L[i] * (isLow ? 1 : 1.3f), m = (prev + r) / 2; V q = p + sunDir * m; F yq = height(q); Column cq = i < 2 ? c : column(l, q.x, q.z, isLow, .3f); tau += density(l, q, yq, cq, isLow, 0, foot) * (r - prev); prev = r; }
                if (rag > 0) tau = std::max(tau, .8f * tauUp / std::max(.3f, sunDir.y) * std::min(1.f, 1.5f * rag / (rag + k)));                 // the rags hang in the shade of the clouds above them
                const F thin = isLow ? 26 / l.dens : 1; tauUp *= thin; tau *= thin;                     // `dens` sets how crisp the surface is, not how dark the cloud
                if (isLow) { F up = (mid.base - y) / std::max(.2f, sunDir.y); V q = p + sunDir * up; F md = midDepth(q.x, q.z, .4f), mv = midDepth(p.x, p.z, .6f); beam = md; over = through(mv); }
                F tb = isLow ? beam : 0; F e = tau + tb * .8f;
                F sun = p1 * std::exp(-e) + .55f * p2 * std::exp(-.32f * e) + .36f * p3 * through(e * 2.2f);
                sun *= 1 - .8f * rag / (rag + k + 1e-4f);                                                // and take little of the sun
                F sky = over * through(tauUp * 1.5f) * (.55f + .45f * sat((y - c.base) / (c.top - c.base))) + .035f * over;
                F sea = isLow ? 1 - .7f * sat((y - c.base) / (c.top - c.base)) : .5f;
                const F fq = isLow ? 2.1f : 1.1f, fine = std::exp(1.5f * fbm({p.x * fq, y * fq * 1.7f, p.z * fq * .8f}, 8, foot * fq, 300, .72f));   // hollows and folds of the base, smaller than the light steps can see
                sun *= fine; sky *= fine; F a = T * (1 - std::exp(-(k + rag) * ds)); S += a * sun * haz; A += a * sky * haz; G += a * sea * haz; W += a * (1 - haz); T -= a; last = haz; }
            else if (c.cover < -.1f) s += ds;
            s += ds; } };
    F lo = low.base * (scud > 0 ? .5f : .8f); march(enter(d, lo), enter(d, low.base + low.thick * (storm > 0 ? 2.0f : 1.35f)), true);
    march(enter(d, mid.base - .4f * mid.thick), enter(d, mid.base + 1.35f * mid.thick), false);
    F hb = clear(enter(d, 9)); out[0] = S; out[1] = A; out[2] = G; out[3] = T * hb; out[4] = W + T * (1 - hb); }

int main(int n, char** a) {                                     // directions x y z and the angle of a pixel (float32) -> five floats a ray
    if (n < 24) return 2; int i = 3; auto next = [&] { return F(atof(a[i++])); };
    gSeed = uint32_t(next()); sunEl = next() * .01745329f; F* L[2] = {&low.base, &mid.base}; for (F* l : L) for (int k = 0; k < 6; ++k) l[k] = next();
    scud = next(); storm = next(); farKm = next(); beamK = next(); lid = next(); int spp = int(next()); int threads = int(next()); sunDir = {0, std::sin(sunEl), -std::cos(sunEl)};
    std::vector<F> in; FILE* f = fopen(a[1], "rb"); fseek(f, 0, SEEK_END); long bytes = ftell(f); rewind(f); in.resize(bytes / 4); if (fread(in.data(), 4, in.size(), f) != in.size()) return 3; fclose(f);
    long N = in.size() / 4; std::vector<F> out(N * 5); omp_set_num_threads(threads);
    #pragma omp parallel for schedule(dynamic, 512)
    for (long r = 0; r < N; ++r) { V d = {in[r * 4], in[r * 4 + 1], in[r * 4 + 2]}; F pix = in[r * 4 + 3]; F sum[5] = {};
        V u = {d.z, 0, -d.x}; F ul = std::sqrt(dot(u, u)); u = ul > 1e-4f ? u * (1 / ul) : V{1, 0, 0}; V v = {d.y * u.z - d.z * u.y, d.z * u.x - d.x * u.z, d.x * u.y - d.y * u.x};
        for (int k = 0; k < spp; ++k) { uint32_t h = hash(int(r & 0x7fffffff), k, 5, 1234); F j = (k + (h & 65535) / 65536.f) / spp; F o[5];
            F ox = spp > 1 ? ((k & 1) - .5f) * .5f : 0, oy = spp > 2 ? ((k >> 1 & 1) - .5f) * .5f : ox; V e = d + u * (ox * pix) + v * (oy * pix); if (e.y < 0) e.y = 0; e = e * (1 / std::sqrt(dot(e, e)));
            ray(e, pix, j, o); for (int c = 0; c < 5; ++c) sum[c] += o[c] / spp; }
        for (int c = 0; c < 5; ++c) out[r * 5 + c] = sum[c]; }
    f = fopen(a[2], "wb"); fwrite(out.data(), 4, out.size(), f); fclose(f); return 0; }
'''
def march(step, D, pixel, spp):
    """D (..., 3) directions, pixel = the angle of one ray -> (..., 5) parts S A G B H"""
    work = os.path.join(OUT, 'work'); os.makedirs(work, exist_ok=True); src, exe = work + '/march.cpp', work + '/march'
    if not os.path.exists(exe) or not os.path.exists(src) or open(src).read() != SOURCE:
        open(src, 'w').write(SOURCE); subprocess.check_call(['g++', '-O3', '-march=native', '-ffast-math', '-fopenmp', '-o', exe, src])
    c = CLOUDS[step]; tag = '%s/%s_%d' % (work, step, os.getpid()); d = np.concatenate([D, np.broadcast_to(pixel, D.shape[:-1])[..., None]], -1).astype(np.float32); d.tofile(tag + '.in')
    args = [c['seed'], c['sun'], *c['low'], *c['mid'], c['scud'], c['storm'], c['far'], c['beam'], c['lid'], spp, THREADS]; t = time.time()
    subprocess.check_call(['nice', '-n', '19', exe, tag + '.in', tag + '.out'] + [str(x) for x in args]); out = np.fromfile(tag + '.out', np.float32).reshape(D.shape[:-1] + (5,))
    os.remove(tag + '.in'); os.remove(tag + '.out'); print('  %s: %.1f million rays x %d in %.0f s' % (step, d.shape[0] * d[0].size / 4e6, spp, time.time() - t), flush=True); return out

def haze(step, D):
    """the colour of the haze, which is the horizon: pale and warm toward the sun, grey blue away from it"""
    g = GRADE[step]; flat = np.maximum(np.hypot(D[..., 0], D[..., 2]), 1e-6); c = -D[..., 2] / flat; k = (.5 + .5 * c)[..., None]; k = k ** 1.35
    return np.array(g['away']) * (1 - k) + np.array(g['near']) * k
def paint(step, D, P, gain):
    g = GRADE[step]; el = np.radians(K.ELEVATION[step]); mu = np.clip(D @ np.array([0, np.sin(el), -np.cos(el)]), -1, 1)[..., None]
    back = np.array(g['back']) * (.75 + .5 * (1 - D[..., 1:2])) + np.array(g['sun']) * (1.1 * np.exp((mu - 1) / .05) + .8 * np.exp((mu - 1) / .25))
    L = (P[..., 0:1] * np.array(g['sun']) * SUN + P[..., 1:2] * np.array(g['sky']) * SKY + P[..., 2:3] * np.array(g['sea']) * SEA + P[..., 3:4] * back) * gain
    m = g['median']; L = L * ((L @ K.LUMA)[..., None] / m + 1e-4) ** g['contrast']
    b = np.clip(np.log2((L @ K.LUMA)[..., None] / m + 1e-4) * .5 + .5, 0, 1); L = L * (np.array([.90, .985, 1.13]) * (1 - b) + np.array([1.045, 1.0, .895]) * b)   # cool in the shade, warm in the breaks
    L = L / (1 + np.maximum(L.max(-1, keepdims=True) - m * g['knee'], 0) / (m * g['knee'] * 1.5))                               # a soft limit: a veiled sun, not a lamp in the water
    H = haze(step, D); L = L + P[..., 4:5] * H; low = np.degrees(np.arcsin(np.clip(D[..., 1:2], 0, 1)))
    return L + (H - L) * g.get('mist', 0) * np.exp(-(low / 4.5) ** 1.5)                                                         # a mist on the water: no hard scraps of cloud in the lowest degrees
SUN, SKY, SEA = .62, 1.0, .045
def gain_of(step):
    """the factor that brings the median of the upper half to its place among the stock overcast skies (few rays, always the same ones)"""
    n = 6000; i = np.arange(n) + .5; y = i / n; a = i * 2.399963229728653; r = np.sqrt(1 - y * y); D = np.stack([r * np.sin(a), y, r * np.cos(a)], 1); P = march(step, D[None], .01, 1)[0]
    lo, hi = .02, 20.0
    for _ in range(40): m = np.sqrt(lo * hi); lo, hi = (m, hi) if np.median(paint(step, D, P, m) @ K.LUMA) < GRADE[step]['median'] else (lo, m)
    return m

# ---- pictures
WHITE = .85                                                                          # one white for all three: the darker sky is the darker picture
def shown(L, white): x = np.maximum(L, 0) / white; x = np.where(x < .6, x, .6 + .4 * (1 - np.exp(-(x - .6) / .4))); return np.rint(np.clip(x, 0, 1) ** (1 / 2.2) * 255).astype(np.uint8)
def view_dirs(azimuth, w, h, fov=60.0, pitch=11.0):
    f = w / 2 / np.tan(np.radians(fov / 2)); x, y = np.meshgrid(np.arange(w) + .5 - w / 2, h / 2 - np.arange(h) - .5); p, a = np.radians(pitch), np.radians(azimuth)
    X, Y, Z = x, y * np.cos(p) + f * np.sin(p), f * np.cos(p) - y * np.sin(p); D = np.stack([X * np.cos(a) + Z * np.sin(a), Y, Z * np.cos(a) - X * np.sin(a)], -1); return D / np.linalg.norm(D, axis=-1, keepdims=True)
def with_sea(step, D, up, sky):
    """the picture with a flat sea under the horizon: the haze that sinks into a dark water colour"""
    out = np.empty(D.shape); out[up] = sky; d = D[~up]; k = np.exp(np.degrees(np.arcsin(d[:, 1:2])) / 1.6); water = np.median(sky, 0) * np.array([.22, .30, .33]); out[~up] = haze(step, d) * k * .8 + water * (1 - k * .8); return out
def look(step, w=960):
    from PIL import Image
    g = gain_of(step); h = w * 9 // 16; rows = []
    for az, pitch in ((180, 11), (270, 11), (0, 11), (90, 11), (180, 75), (0, 45)):
        D = view_dirs(az, w, h, pitch=pitch); up = D[..., 1] >= 0; P = march(step, D[up][None], 1.05 / w, 1)[0]; rows.append(shown(with_sea(step, D, up, paint(step, D[up], P, g)), WHITE))
    os.makedirs(OUT, exist_ok=True); Image.fromarray(np.concatenate([np.concatenate(rows[:2], 1), np.concatenate(rows[2:4], 1), np.concatenate(rows[4:], 1)], 0)).save(OUT + '/look_%s.png' % step); print('look_%s.png (180 270 / 0 90 / up, half up), gain %.3f' % (step, g))

def make(step, wall=2048, spp=2):
    """the march (long; its parts are kept in work/) and then the colours"""
    size = {'a': wall // 2, 'b': wall, 'c': wall}; P = {k: np.zeros((n, n, 5), np.float16) for k, n in size.items()}
    for t, rows, D in K.walls(size): P[t][rows] = march(step, D, (2.0 if t == 'a' else 1.6) / size[t], spp)
    np.savez(OUT + '/work/%s_parts.npz' % step, **P); colour(step)
def colour(step):
    """the finished textures from the kept parts: a new GRADE takes seconds"""
    P = np.load(OUT + '/work/%s_parts.npz' % step); P = {k: P[k] for k in 'abc'}; size = {k: len(x) for k, x in P.items()}; tex = {k: np.zeros((n, n, 3), np.float32) for k, n in size.items()}; g = gain_of(step)
    for t, rows, D in K.walls(size): tex[t][rows] = paint(step, D, P[t][rows].astype(np.float32), g)
    for folder, k in (('big', 1), ('small', max(1, size['b'] // 1024))):
        os.makedirs(OUT + '/' + folder, exist_ok=True)
        for c in 'abc': K.write_rgbe('%s/%s/hdr_%s_%s.dds' % (OUT, folder, K.STEPS[step], c), K.box(tex[c], k))
        if sky_mark.main(['%s/%s/hdr_%s_%s.dds' % (OUT, folder, K.STEPS[step], c) for c in 'abc']): sys.exit('make_sky: not marked')
    print('hdr_%s_a/b/c.dds, walls %d and %d, gain %.3f' % (K.STEPS[step], size['b'], size['b'] // max(1, size['b'] // 1024), g))
def views(step):
    from PIL import Image
    T = K.load_sky(K.STEPS[step])
    for az in (180, 0, 90, 270):
        D = view_dirs(az, 1920, 1080); up = D[..., 1] >= 0; Image.fromarray(shown(with_sea(step, D, up, K.sample(T, D[up])), WHITE)).save('%s/view_%s_%03d.png' % (OUT, step, az))
    print('view_%s_*.png' % step)
if __name__ == '__main__':
    if len(sys.argv) < 3 or sys.argv[1] not in ('look', 'make', 'colour', 'views') or sys.argv[2] not in K.STEPS: sys.exit(__doc__)
    globals()[sys.argv[1]](sys.argv[2], *[int(x) for x in sys.argv[3:]])
