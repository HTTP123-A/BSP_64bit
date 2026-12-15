// hottest_scene.h - a made-up scene tree with every kind of node, for hot_scene.cpp: 4 cameras, ships of groups and mesh nodes, particles, instanced surfaces.
#pragma once
#include "hottest.h"
namespace hot_test {
struct SceneMaker {
    static constexpr u32 kSize = 0x180000; u8* base = memory(kSize); u32 at = 0; u32 tables = 0, plainT, groupT, meshT, particleT; std::vector<u32> meshes; u32 walk, scene, camera, kind, renderer; int nodes = 0;
    u32 take(u32 n) { const u32 a = A(base) + at; at += (n + 15) & ~15u; if (at > kSize) { puts("scene too large"); exit(2); } return a; }
    static void Pose(u32 m, float far_) { const float a = F(-3, 3), b = F(-1, 1), sa = std::sin(a), ca = std::cos(a), sb = std::sin(b), cb = std::cos(b), r[16] = {ca, 0, -sa, 0, sa * sb, cb, ca * sb, 0, sa * cb, -sb, ca * cb, 0, F(-far_, far_), F(0, far_ / 8), F(-far_, far_), 1}; memcpy(gp(m), r, 64); }
    u32 table(u32 draw, u32 bounds) { const u32 t = take(0x80); m32(t + 0x20) = draw; m32(t + 0x48) = bounds; m32(t + 0x58) = 0x6EF890; return t; }
    u32 surface(u32 next) {
        const u32 s = take(0x60), mat = take(0x80), sh = take(0xC8), par = take(0x20); m32(s + 0x18) = Ch(12) ? 0 : 100; m32(s + 0x20) = mat; mf(s + 0x34) = F(-1, 1); m32(s + 0x38) = next; m32(mat + 0x7C) = sh; m32(sh + 0xAC) = Rnd() % 7; m32(sh + 0xC4) = par; m8(par + 0x16) = Ch(2); mf(par + 0x18) = F(0.05f, 0.5f);
        if (Ch(3)) { const u32 k = take(16); m32(s + 0x5C) = k; m32(k + 8) = Rnd() % 4; } return s;
    }
    u32 mesh() {
        const u32 m = take(0x98), n = 1 + Rnd() % 5, list = take(4 * n); m32(m + 0x54) = list; m32(m + 0x58) = n; for (u32 i = 0; i < n; ++i) m32(list + 4 * i) = surface(Ch(4) ? surface(0) : 0);
        if (!Ch(4)) { const u32 l = 1 + Rnd() % 3; m32(m + 0x50) = l; float from = 0; for (u32 i = 0; i < l; ++i) { const float to = i == l - 1 ? F(0.97f, 0.999f) : from + (0.98f - from) * F(0.3f, 0.9f); mf(m + 0x10 + 16 * i) = from; mf(m + 0x14 + 16 * i) = to; m32(m + 0x18 + 16 * i) = Rnd() % n; m32(m + 0x1C + 16 * i) = Rnd() % (n + 1); from = to; } }
        m8(m + 0x80) = Ch(2); for (int i = 0; i < 3; ++i) mf(m + 0x84 + 4 * i) = F(-3, 3); mf(m + 0x90) = F(1, 15); return m;
    }
    u32 node(u32 parent, int depth, float far_) {
        const u32 what = depth == 0 ? 1 : Rnd() % 8, n = take(0x1E0); ++nodes; m32(n) = what == 0 ? plainT : what < 3 ? groupT : what == 3 ? particleT : meshT; for (int i = 0; i < 3; ++i) mf(n + 8 + 4 * i) = F(-5, 5); mf(n + 0x14) = F(2, 80); m32(n + 0x30) = parent; m32(n + 0x48) = Ch(8) ? 0xFFFFFFF0 : 0xFFFFFFFF;
        mf(n + 0x50) = F(100, 6000); m32(n + 0x5C) = 0; m32(n + 0xA0) = Ch(4); mf(n + 0xAC) = Ch(10) ? 0 : Ch(3) ? F(0, 1) : 1; Pose(n + 0xB0, far_); m32(n + 0x138) = Ch(8) ? 0 : 3; m32(n + 0x180) = Ch(9) || what < 4 ? 0 : meshes[Rnd() % meshes.size()]; if (what == 1 || what == 2) mf(n + 0x184) = F(0.9f, 1.0f);
        if (what == 3) { m32(n + 0x18C) = kind; m32(n + 0x1B4) = meshes[Rnd() % meshes.size()]; mf(n + 0x1D8) = F(0, 1); }
        if (depth < 3) { u32 last = 0; for (u32 i = Rnd() % 6; i-- > 0;) { const u32 k = node(n, depth + 1, 40); m32(k + 0x3C) = last; last = k; } m32(n + 0x34) = last; } return n;
    }
    void list(u32 l, u32 room) { m32(l) = take(4 * room); m32(l + 8) = room; }
    void make(u32 view) {
        memset(base, 0, kSize); at = 0; nodes = 0; meshes.clear(); plainT = table(0xB6D990, 0xB6E8C0); groupT = table(0xB8EF10, 0xB8F100); meshT = table(0xB748E0, 0xB6E8C0); particleT = table(0xAF73A0, 0xB6E8C0); for (int i = 0; i < 30; ++i) meshes.push_back(mesh());
        kind = take(0x80); m8(kind + 0x70) = Ch(4); m8(kind + 0x7A) = Ch(2); const u32 options = take(16), debug = take(16); m32(0xF8C27C) = options; m32(0x10901CC) = debug;
        camera = take(0x440); m32(camera + 0x5C) = 8; m32(camera + 0x2F0) = 0x14; Pose(camera + 0xB0, 1500); m32(camera + 0x198) = view; m32(camera + 0x19C) = 0x0F; mf(camera + 0x178) = F(3000, 9000); mf(camera + 0x4C) = F(0.8f, 1.6f); Pose(camera + 0x60, 1500); Pose(camera + 0x220, 1500);
        for (int i = 0; i < 6; ++i) { float v[3] = {F(-1, 1), F(-1, 1), F(-1, 1)}; const float l = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); for (int k = 0; k < 3; ++k) mf(camera + 0x2F4 + 20 * i + 4 * k) = v[k] / l; mf(camera + 0x300 + 20 * i) = F(-4000, -500); } m32(camera + 0x2F4 + 0x140) = 6;
        renderer = take(0x60); walk = take(0x20); m32(walk + 8) = m32(walk + 0xC) = camera; m32(walk + 0x10) = renderer; m32(renderer + 0x28) = walk; for (int i = 0; i < 7; ++i) { const u32 b = take(0x20); m32(renderer + 0xC + 4 * i) = b; list(b + 0xC, 4096); }
        const u32 groups = take(16); m32(renderer + 0x2C) = groups; m32(renderer + 0x30) = 4; for (int i = 0; i < 4; ++i) { const u32 g = take(0x4C); m32(groups + 4 * i) = g; list(g + 0x24, 4096); list(g + 0x30, 4096); }
        const u32 pool = take(16); m32(0x108FE88) = pool; m32(pool + 4) = take(40 * 8000); scene = take(0x20); mf(scene + 0x18) = 0.5f; u32 last = 0; for (int i = 0; i < 25; ++i) { const u32 k = node(0, 0, 4000); m32(k + 0x3C) = last; last = k; } m32(scene + 0xC) = last;
    }
};
inline void countUp(Cpu& c) { c.eax = ++m32(m32(c.esp + 4)); c.esp += 8; }
inline void scenes(Cpu& c) {
    SceneMaker s; m32(0xCE221C) = host_fn("count up", countUp); unsigned long long entries = 0, nodes = 0; Test t[5] = {{"scene seen by the main camera", 0xB72190}, {"scene, view 1", 0xB72190}, {"scene, shadows", 0xB72190}, {"scene, particles", 0xB72190}, {"scene, view 4", 0xB72190}};
    for (int i = 0; i < g_rounds; ++i) { const u32 view = i % 5; s.make(view); t[view].both(c, {.ecx = s.scene}, {s.walk}, {{"scene", s.base, s.at, 2e-4f, true, 0, 0, true}}); entries += m32(m32(0x108FE88) + 8); nodes += s.nodes; }
    for (Test& x : t) if (x.cases) x.done(); printf("%llu entries from %llu nodes\n", entries, nodes);
}
}
