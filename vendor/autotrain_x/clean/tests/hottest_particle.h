// hottest_particle.h - made-up particles of every sort for hot_particle.cpp.
#pragma once
#include "hottest_draw.h"
namespace hot_test {
inline void random7(Cpu& c) { c.eax = 7; c.esp += 4; }
struct ParticleMaker : SceneMaker {
    u32 kind, part, view, model;
    u32 curve(float lo, float hi, int shape = -1) {                       // integrals and starts fit together as the loader makes them
        const u32 k = take(16), what = shape < 0 ? Rnd() % 3 : shape; m16(k + 0xA) = (u16)what; if (!what) { mf(k + 4) = F(lo, hi); return k; }
        const u32 n = 1 + Rnd() % 4, size = what == 1 ? 20 : 28, p = take(size * n); m32(k + 4) = p; float from = 0, area = 0, v = F(lo, hi);
        for (u32 i = 0; i < n; ++i) { const u32 q = p + size * i; const float to = i == n - 1 ? 100.f : from + (100 - from) * F(0.2f, 0.8f), d = to - from, w = F(lo, hi), s = (w - v) / d; mf(q) = from; mf(q + 4) = to;
            if (what == 1) { mf(q + 8) = v; mf(q + 12) = s; mf(q + 16) = area; area += (v + w) / 2 * d; } else { mf(q + 8) = area; mf(q + 12) = 0; mf(q + 16) = s / d; mf(q + 20) = 0; mf(q + 24) = v; area += v * d + s * d * d / 3; } from = to; v = w; } return k;
    }
    void vec(u32 a, float m) { for (int i = 0; i < 3; ++i) mf(a + 4 * i) = F(-m, m); }
    void makeParticle() {
        memset(base, 0, 0x4000); at = 0; kind = take(0x90); part = take(0x70); view = take(0x20); model = take(0x200); const u32 em = take(0x30), scenery = take(0x20), cam = take(0x440), pics = take(28 * 12);
        for (u32 o : {0x2C, 0x30, 0x34}) m32(kind + o) = curve(-0.3f, 0.3f); m32(kind + 0x38) = curve(0.1f, 1); for (u32 o : {0x3C, 0x40, 0x44}) m32(kind + o) = curve(0, 1.2f); if (Ch(2)) m32(kind + 0x48) = curve(-1, 1); m8(kind + 0x4C) = Ch(2); m32(kind + 0x50) = Rnd() % 4; m32(kind + 0x54) = 4 + Rnd() % 6; m32(kind + 0x5C) = curve(0, 0.3f);
        m8(kind + 0x61) = Ch(2); m8(kind + 0x62) = Ch(2); m8(kind + 0x65) = Ch(4); m32(kind + 0x68) = pics; for (int i = 0; i < 12 * 14; ++i) m16(pics + 2 * i) = (u16)Rnd(); m32(kind + 0x7C) = Rnd() % 3; m32(kind + 0x84) = curve(-2, 2); m32(kind + 0x88) = curve(0.5f, 3);
        vec(part + 0xC, 2000); vec(part + 0x18, 1); vec(part + 0x24, 1); mf(part + 0x30) = F(0, 5); mf(part + 0x34) = F(0, 2); mf(part + 0x38) = F(0, 6); mf(part + 0x3C) = F(0, 1); mf(part + 0x44) = F(1, 20); mf(part + 0x40) = F(0, 1) * mf(part + 0x44); mf(part + 0x48) = F(0, 1); mf(part + 0x4C) = F(0, 1); mf(part + 0x50) = F(-3, 3); mf(part + 0x54) = F(-1, 1); mf(part + 0x58) = F(0.2f, 9); mf(part + 0x5C) = F(0.1f, 1);
        if (Ch(4)) m32(part + 0x60) = take(0x200), mf(m32(part + 0x60) + 0x1D8) = 0.8f; m32(part + 0x64) = kind; m32(part + 0x68) = em; m32(em + 8) = model; mf(em + 0x24) = Ch(10) ? 0.001f : F(0.2f, 1); vec(view + 0x10, 1); m8(model + 0x1B0) = Ch(2); Pose(model + 0xB0, 100); m32(model + 0x1B8) = Ch(10) ? 0 : 5; m32(model + 0x1CC) = 3; m32(model + 0x1C0) = take(0x400); m32(model + 0x1D0) = take(0x400);
        m32(0xF8C274) = scenery; m32(scenery + 0x1C) = cam; m32(cam + 0x5C) = 8; Pose(cam + 0x60, 3000); vec(0xE13028, 1);
    }
};
inline void particles(Cpu& c) {
    ParticleMaker s; set_fn(0xBD2FC0, random7, "test"); Test t{"one particle", 0xB09510, 0}, a{"straight curve", 0xAFFA70, 1, 1e-5f}, b{"cubic curve", 0xAFFAE0, 1, 1e-5f}, d{"area of a straight curve", 0xAFFD20, 1, 1e-4f}, e{"area of a cubic curve", 0xAFFCB0, 1, 1e-4f}; int drawn = 0;
    for (int i = 0; i < g_rounds * 20; ++i) {
        s.makeParticle(); const float time = Ch(20) ? 0 : std::min(100.f, mf(s.part + 0x40) * 100 / mf(s.part + 0x44)); t.both(c, {.ecx = s.kind}, {s.part, bits(time), 0, s.view, bits(F(0.5f, 2))}, {{"objects", s.base, s.at, 2e-3f, true, 0, 0, true}}); drawn += m32(s.model + 0x1B8) == 4 || m32(s.model + 0x1CC) == 2;
        const u32 k1 = s.curve(1, 3, 1), k2 = s.curve(1, 3, 2); const u32 x = bits(F(0, 100)); a.both(c, {.ecx = k1}, {x}, {}); d.both(c, {.ecx = k1}, {x}, {}); b.both(c, {.ecx = k2}, {x}, {}); e.both(c, {.ecx = k2}, {x}, {});
    }
    for (Test* x : {&t, &a, &b, &d, &e}) x->done(); printf("%d particles drawn\n", drawn);
}
}
