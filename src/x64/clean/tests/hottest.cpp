#include "hottest_particle.h"
namespace hot_test {
static int g_uploads;
static void upload(Cpu& c) { ++g_uploads; c.esp += 4; }
static void sea(Cpu& c) {
    u8* sim = memory(0x40000); u8* field = memory(0x50000); u32 at = 0x1000; const u32 size[6] = {8450, 8192, 8192, 8192, 4096, 4096}; float* a[6];
    for (int i = 0; i < 6; ++i) { a[i] = (float*)(sim + at); U(sim, 0x10 + 16 * i) = A(a[i]); U(sim, 0x14 + 16 * i) = U(sim, 0x18 + 16 * i) = A(a[i] + size[i]); at += (size[i] * 4 + 255) & ~255u; }
    for (int y = 0; y < 65; ++y) for (int x = 0; x < 65; ++x) { const float k = 1 + std::hypot(float(x - 32), float(y - 32)), s = 0.4f / (k * k); a[0][2 * (65 * y + x)] = F(-s, s); a[0][2 * (65 * y + x) + 1] = F(-s, s); }
    for (int y = 0; y < 64; ++y) for (int x = 0; x < 64; ++x) { const float k = 6.283184f * std::hypot(float(x - 32), float(y - 32)); a[4][64 * y + x] = std::sqrt(9.81f * k / 100); a[5][64 * y + x] = k > 0 ? 1 / k : 0; }
    m8(0xE130B4) = 1; run(c, core_fn(0xCD8870), {}, {}); c.esp += 4; Test t{"sea: spectrum at a moment", 0xB95D30}; Test r{"sea: levels of the height texture", 0xB9D7B0};
    U(field, 0) = A(field + 0x400); U(field, 0x40C) = host_fn("upload", upload); U(field, 0xBC) = A(sim); Fl(field, 0xB8) = 1.7f; U(field, 0x2B0) = A(field + 0x500); U(field, 0x2B4) = 7; u32 cells = 0x1000;
    std::vector<Block> levels{{"maxima", field + 0x104, 16, 1e-6f}}; std::vector<std::vector<u8>> none;
    for (int i = 0; i < 7; ++i) { const u32 w = 64u >> i; U(field, 0x500 + 12 * i) = U(field, 0x504 + 12 * i) = w; U(field, 0x508 + 12 * i) = A(field + cells); levels.push_back({"cells", field + cells, w * w * 24, 1e-6f, true, 24, 12}); cells += w * w * 24; }
    for (int i = 0; i < g_rounds; ++i) {
        t.both(c, {.ecx = A(sim)}, {bits(F(0, 900))}, {{"height", a[1], 32768, 2e-5f}, {"shift", a[2], 32768, 2e-5f}, {"slope", a[3], 32768, 2e-5f}});
        r.both(c, {.ecx = A(field)}, {}, levels);
    }
    t.done(); r.done(); if (g_uploads != 2 * g_rounds) ++g_bad, puts("uploads WRONG");
}
static void between(Cpu& c) { Push(c, 0.5f * (mf(c.esp + 4) + mf(c.esp + 8)) + 0.003f); c.esp += 12; }
static void flag(Cpu& c) {
    set_fn(0xBD2F10, between, "test"); u8* f = memory(0x20000); u8* game = memory(0x1000); m32(0xE188A8) = A(game); U(game, 0x648) = 77; const int w = 12, h = 8, n = w * h;
    U(f, 4) = n; for (int i = 0; i < 6; ++i) U(f, 8 + 4 * i) = A(f + 0x1000 + 0x1000 * i); U(f, 0x3C) = w; U(f, 0x40) = h; const float v[6] = {60, 1, -0.5f, -9.81f, 0.2f, 0.2f}; memcpy(f + 0x4C, v, 24);
    auto still = [&] { memset(f + 0x1000, 0, 0x6000); for (int i = 0; i < n; ++i) { Fl(f, 0x1000 + 12 * i) = 0.2f * (i % w); Fl(f, 0x1004 + 12 * i) = -0.2f * (i / w); Fl(f, 0x1008 + 12 * i) = F(-0.01f, 0.01f); } };
    Test t{"flag: one frame of 1/13 s", 0x70AA70}, s{"flag: one frame of 1/60 s", 0x70AA70};
    for (int i = 0; i < g_rounds; ++i) {
        if (i % 50 == 0) still(); Fl(f, 0x2C) = F(0, 6.28f);
        const std::vector<Block> b{{"place", f + 0x1000, 12 * n, 2e-5f}, {"middle place", f + 0x2000, 12 * n, 2e-5f}, {"speed", f + 0x3000, 12 * n, 2e-4f}, {"middle speed", f + 0x4000, 12 * n, 2e-4f}, {"force", f + 0x5000, 12 * n, 1e-3f}, {"normal", f + 0x6000, 12 * n, 2e-4f}, {"wind", f + 0x20, 12, 1e-5f}, {"frame", f + 0x74, 4, 0, false}};
        (i & 1 ? t : s).both(c, {.ecx = A(f)}, {bits(i & 1 ? 1 / 13.f : 1 / 60.f)}, b);
    }
    s.done(); t.done();
}
static void pose(float* m) {                                              // turned, stretched a little, far away
    const float a = F(-3.1f, 3.1f), b = F(-1.5f, 1.5f), d = F(0.2f, 3), sa = std::sin(a), ca = std::cos(a), sb = std::sin(b), cb = std::cos(b);
    const float r[16] = {ca * d, 0, -sa * d, 0, sa * sb * d, cb * d, ca * sb * d, 0, sa * cb, -sb, ca * cb, 0, F(-9000, 9000), F(-20, 500), F(-9000, 9000), 1}; memcpy(m, r, 64);
}
static void math(Cpu& c) {
    u8* p = memory(0x1000); float *a = (float*)p, *b = (float*)(p + 0x40), *out = (float*)(p + 0x80), *v = (float*)(p + 0xC0), *w = (float*)(p + 0xD0); u8* set = p + 0x100; u8 *t = p + 0x400, *t2 = p + 0x600;
    const u32 A_ = A(a), B = A(b), O = A(out), V = A(v), W = A(w); const auto mem = [&](u32 n, float tol) { return std::vector<Block>{{"out", out, n, tol}, {"in", p, 0x80, 0}}; };
    Test mul{"matrix * matrix", 0x413920, 0}, copy{"copy of a matrix", 0x4134F0, 0}, point{"point * matrix", 0x4142E0, 0}, ball{"sphere * matrix", 0x7C1180, 0}, row{"longest row", 0x7BB620, 1, 2e-6f}, comp{"affine * affine", 0xB6D4D0},
        fresh{"world matrix of a chain", 0xB6DB70}, inv{"affine inverse", 0xB63D50}, len{"length", 0x419440, 1, 2e-6f}, nor{"normalize", 0x419510, 0}, norp{"normalize in place", 0x42B260}, cr{"cross product", 0x4F9B30, 0}, cls{"sphere against planes", 0xB651E0, 0};
    for (int i = 0; i < g_rounds * 20; ++i) {
        pose(a); pose(b); memset(out, 0, 64); for (int k = 0; k < 4; ++k) v[k] = F(-50, 50), w[k] = F(0, 5); if (i % 40 == 7) memset(v, 0, 12);
        mul.both(c, {.ecx = A_}, {O, B}, mem(64, 2e-6f)); copy.both(c, {.ecx = O}, {B}, mem(64, 0)); point.both(c, {.ecx = V}, {O, B}, mem(12, 2e-6f)); ball.both(c, {.ecx = V}, {O, B}, mem(16, 2e-6f));
        row.both(c, {.ecx = A_}, {}, {}); comp.both(c, {.ecx = O, .edx = A_}, {B}, mem(64, 2e-6f)); inv.both(c, {.ecx = O, .edx = A_}, {}, mem(64, 2e-6f)); len.both(c, {.ecx = V}, {}, {}); nor.both(c, {.ecx = O, .edx = V}, {}, mem(12, 2e-6f));
        norp.both(c, {.ecx = V}, {}, {{"v", v, 12, 2e-6f}}); cr.both(c, {.ecx = O, .edx = V}, {W}, mem(12, 2e-6f));
        memset(t, 0, 0x400); U(t, 0x30) = A(t2); pose((float*)(t + 0xB0)); pose((float*)(t2 + 0xB0)); U(t, 0x5C) = 0x70; U(t2, 0x5C) = i & 2; memcpy(t2 + 0xF0, b, 64); fresh.both(c, {.ecx = A(t)}, {}, {{"world", t + 0xF0, 64, 2e-6f}, {"parent", t2 + 0xF0, 64, 2e-6f}, {"flags", t + 0x5C, 4, 0, false}, {"parent flags", t2 + 0x5C, 4, 0, false}});
        U(set, 0x140) = 6 + i % 2; for (int k = 0; k < 7; ++k) { Vec(set, 20 * k, 1); Fl(set, 20 * k + 12) = F(-200, 5); } v[3] = F(0, 60); cls.both(c, {.ecx = A(set)}, {V, 0}, mem(64, 0));
    }
    for (Test* x : {&mul, &copy, &point, &ball, &row, &comp, &fresh, &inv, &len, &nor, &norp, &cr, &cls}) x->done();
}
static unsigned long long Main(void*) {
    Cpu& c = *attach("test", 0x100000); c.cw = g_cw; m32(0x109DD78) = 1;
    sea(c); flag(c); math(c); scenes(c); draws(c); particles(c);
    printf("hottest: %s\n", g_bad ? "FAILED" : "ok"); fflush(stdout); return g_bad;
}
}
int main(int n, char** v) {
    load_image(v[1]); WholePages(v[1]); bind_imports(); g_rounds = atoi(v[2]); g_r = 0x9E3779B97F4A7C15ull * (atoi(v[3]) + 1); if (n > 4) g_cw = (u16)strtoul(v[4], nullptr, 16); replace_install();
    const u32 size = 0x400000, st = gpages(size); low_stack(gp(st), size); return (int)run_on_stack(gp(st), size, hot_test::Main, nullptr) != 0;
}
