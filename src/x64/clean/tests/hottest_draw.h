// hottest_draw.h - made-up draw entries for hot_draw.cpp: materials with parameters, rigid and skinned models, packed streams, lights; the device is a list of calls.
#pragma once
#include "hottest_scene.h"
namespace hot_test {
inline u32 g_calls;                                                       // in guest memory: count, then what was asked
inline void note(std::initializer_list<u32> w) { for (u32 x : w) { u32& n = m32(g_calls); if (n < 4000) m32(g_calls + 4 + 4 * n++) = x; } }
inline void devReady(Cpu& c) { c.eax = 0xABCD0001; c.esp += 4; }
inline void devTexture(Cpu& c) { note({1, m32(c.esp + 4), m32(c.esp + 8)}); c.esp += 12; }
inline void srcTexture(Cpu& c) { c.eax = c.ecx + 0x1000; c.esp += 4; }
inline void srcConstants(Cpu& c) { note({2, c.ecx, m32(c.esp + 4), m32(c.esp + 8), m32(c.esp + 12), m32(c.esp + 16), m32(c.esp + 20)}); c.esp += 24; }
inline void streamDecl(Cpu& c) { c.eax = m32(c.ecx + 0x40); c.esp += 4; }
inline void isKind(Cpu& c) { c.eax = m32(c.ecx + 0x20) | 0x55AA00; c.esp += 8; }
inline void mapTexture(Cpu& c) { c.eax = c.ecx + 0x2000; c.esp += 4; }
inline void sceneShadow(Cpu& c) { c.eax = c.ecx + 0x3000; c.esp += 4; }
inline void drawn(Cpu& c) { note({3, c.ecx, m32(c.esp + 4)}); c.esp += 8; }
struct DrawMaker : SceneMaker {
    u32 tDevice, tSource, tStream, tAnimator, tMap, tShader, entry, pass;
    u32 tableOf(std::initializer_list<std::pair<int, u32>> f) { const u32 t = take(0x140); for (auto [s, v] : f) m32(t + 4 * s) = v; return t; }
    u8 reg(int odds = 3) { return Ch(odds) ? 0xFF : u8(Rnd() % 150); }
    void mat4(u32 m, float far_ = 100) { Pose(m, far_); }
    u32 bone() { const u32 n = take(0x1E0); mat4(n + 0xB0); mat4(n + 0xF0); m32(n + 0x5C) = Ch(2) ? 2 : 0; return n; }
    u32 map() {
        const u32 m = take(0x80); for (u32 o : {8, 9, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37}) m8(m + o) = reg(); m8(m + 0x30) = reg(2); m8(m + 0x20) = reg(2); if (m8(m + 0x20) != 0xFF) m8(m + 0x21) = m8(m + 0x20) + Rnd() % 8; m8(m + 0x3E) = 2 + Rnd() % 3; m8(m + 0x3F) = 2 + Rnd() % 3;
        const u32 n = Rnd() % 6, list = take(32 * 6); m32(m + 0x78) = list; m32(m + 0x7C) = n; for (u32 i = 0; i < n; ++i) m32(list + 32 * i) = 10 * i, m32(list + 32 * i + 4) = 1 + Rnd() % 4; return m;
    }
    void makeDraw() {
        memset(base, 0, kSize / 16); at = 0; const auto h = [](const char* n, Fn f) { return host_fn(n, f); }; static const u32 f[] = {h("r", devReady), h("t", devTexture), h("s", srcTexture), h("p", srcConstants), h("d", streamDecl), h("k", isKind), h("m", mapTexture), h("w", drawn)};
        tDevice = tableOf({{11, f[0]}, {76, f[1]}}); tSource = tableOf({{11, f[2]}, {12, f[3]}}); tStream = tableOf({{9, f[4]}}); tAnimator = tableOf({{3, f[5]}}); tMap = tableOf({{2, f[6]}}); tShader = tableOf({{5, f[7]}}); const u32 dev = take(16); m32(dev) = tDevice; m32(0xF8D394) = dev; m32(0xF8D39C) = take(0x40); m32(0x10900FC) = 0x77;
        g_calls = take(0x4010); const u32 s = take(0x80), mat = take(0x110), sh = take(0xC8), par = take(0x30), ms = take(0x98), model = take(0x1E0), cam = take(0x440); entry = take(0x30); mf(entry) = F(0.5f, 1); m32(entry + 4) = s; m32(entry + 8) = ms; m32(entry + 0xC) = model; m32(entry + 0x10) = cam; mf(entry + 0x18) = F(0, 1);
        m32(cam + 0x198) = Rnd() % 5; m32(s + 0x20) = mat; m32(mat + 0x7C) = sh; m32(sh) = tShader; m32(sh + 0xC4) = par; m32(par + 0x20) = Rnd() % 12; m32(par + 0x24) = Rnd() % 6; for (int i = 0; i < 4; ++i) mf(mat + 0x38 + 4 * i) = F(0, 1); if (Ch(2)) { m32(ms + 0x50) = 1; mf(ms + 0x14) = 0.99f; }
        const u32 np = Rnd() % 8; m32(mat + 0x100) = np; for (u32 i = 0; i < np; ++i) { const u32 p = take(0x84), v = take(0x40); m32(mat + 0x80 + 4 * i) = p; mat4(v); m32(p + 8) = v; m32(p + 0xC) = 4 + 4 * (Rnd() % 3); m8(p + 0x10) = Ch(2); for (int k = 0; k < 14; ++k) m32(p + 0x14 + 4 * k) = Ch(3) ? ~0u : 10 * (Rnd() % 6), m32(p + 0x4C + 4 * k) = Ch(2) ? ~0u : Rnd() % 150; }
        const u32 ns = Rnd() % 4; m32(s + 0x4C) = ns; for (u32 i = 0; i < ns; ++i) { const u32 st = take(0x60), d = take(0x20); m32(st) = tStream; m32(st + 0x40) = d; m32(d + 0x10) = Rnd() % 5; m32(s + 0x3C + 4 * i) = st; if (!Ch(3)) { const u32 r = take(32 * 5); m32(st + 0x50) = r; for (int k = 0; k < 40; ++k) mf(r + 4 * k) = F(-2, 2); } }
        mat4(model + 0xB0); mat4(model + 0xF0); mat4(model + 0x60); m32(model + 0x5C) = Ch(2) ? 10 : Ch(2) ? 2 : 0; const bool skinned = Ch(2); const u32 nb = Rnd() % 20, bones = take(0x60 * 20); m32(model + 0x184) = bones; m32(model + 0x188) = nb;
        for (u32 i = 0; i < nb; ++i) { m32(bones + (skinned ? 0x60 : 4) * i) = bone(); if (skinned) mat4(bones + 0x60 * i + 0x20); }
        if (Ch(2)) { const u32 a = take(0x40), k = take(16); m32(a) = tAnimator; m32(a + 0x20) = Ch(2); m32(a + 0x34) = k; m32(k + 8) = Rnd() % 10; m32(model + 0x130) = a; if (Ch(2)) { const u32 v = take(48 * 10); m32(model + 0x190) = v; for (int i = 0; i < 120; ++i) mf(v + 4 * i) = F(-9, 9); } }
        const u32 all = take(0x20), end = take(16), one = take(16), sun = take(0x200), list = take(0x20); m32(model + 0x170) = all; m32(all + 0x1C) = end; m32(end) = one; m32(one) = end; m32(one + 8) = sun; if (Ch(2)) { const u32 sm = take(16); m32(sm) = tMap; m32(sun + 0x174) = sm; }
        const u32 nl = Rnd() % 7; m32(model + 0x164) = list; m32(model + 0x168) = nl; for (u32 i = 0; i < nl; ++i) { const u32 l = take(0x200); m32(list + 4 * i) = l; for (int k = 0; k < 4; ++k) mf(l + 0x1EC + 4 * k) = F(-99, 99), mf(l + 0x184 + 4 * k) = F(0, 1); }
        pass = take(0x90); m32(pass + 0x14) = sh; const u32 nt = Rnd() % 5; m32(pass + 0x6C) = nt; for (u32 i = 0; i < nt; ++i) { const u32 t = take(16), src = take(16); m32(pass + 0x5C + 4 * i) = t; m32(t) = i; m32(t + 4) = src; m32(src) = tSource; } m32(pass + 0x70) = map(); m32(pass + 0x74) = map(); if (skinned) m8(m32(pass + 0x70) + 0x30) = 0xFF; else m8(m32(pass + 0x70) + 0x32) = 0xFF;
        m32(pass + 0x78) = Ch(2) ? ~0u : 5; m32(pass + 0x7C) = Ch(2) ? ~0u : 6; m32(pass + 0x84) = 0x1234; for (u32 a = 0x108DBE8; a < 0x108FBF4; a += 4) m32(a) = 0;
    }
};
inline void draws(Cpu& c) {
    DrawMaker s; set_fn(0xB0D130, sceneShadow, "test"); Test t{"shader constants of one entry", 0xB42350}, b{"batch of entries", 0xB55550}; unsigned long long calls = 0;
    for (int i = 0; i < g_rounds * 20; ++i) {
        s.makeDraw(); t.both(c, {.ecx = s.pass}, {s.entry, 0}, {{"vertex and pixel constants", gp(0x108DBE8), 0x200C, 2e-4f, true, 0, 0, true}, {"objects", s.base, s.at, 1e-4f, true, 0, 0, true}}); calls += m32(g_calls);
        if (i % 20 == 0) { const u32 batch = s.take(0x20), l = s.take(400); m32(batch + 0xC) = l; m32(batch + 0x10) = 100; for (int k = 0; k < 100; ++k) m32(l + 4 * k) = s.entry; b.both(c, {.ecx = batch}, {1, 2}, {{"counter", gp(0x108FBF4), 4, 0, false}, {"objects", s.base, s.at, 0, false}}); }
    }
    t.done(); b.done(); printf("%llu words asked of the device\n", calls);
}
}
