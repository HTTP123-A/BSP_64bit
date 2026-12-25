// check_flags.cpp - offline check of the GPU flags (vflag 22/12): src/x64/renderer/src/host_dx11/flag_wave.h, built and run by check_flags.py,
// which also builds it against planted copies of the header and wants each plant caught. Exit 0 = all checks pass; each failure prints "FAIL <check>".
//   anchor   : the hoist edge (s = 0) never moves, whatever the time, wind or wave
//   calm     : relative wind 0 -> amplitude 0, the flag does not move over time
//   budget   : every frame is at most one draw per level of detail (2), for 1..512 flags, and the draws cover every flag once
//   attached : a flag built every frame from its ship's world matrix (moving, turning, rolling) has its staff where the matrix puts it
//   shader   : the HLSL of the renderer compiles (vs_5_0 / ps_5_0) and holds the same wave constants as the CPU copy
//   coverage : flags drawn on the picture / flags in view: a flag at its place in front of the camera is on the picture; records that are lost, records with
//              the matrix nobody brought up to date (flags at the map's origin, B20.10 - B20.12) and flags behind the camera must give FAIL
#include "flag_wave.h"
#include <windows.h>
#include <d3dcompiler.h>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#pragma comment(lib, "d3dcompiler.lib")
using namespace flagw;
static int g_fail = 0;
static void fail(const char* check, const char* what) { std::printf("FAIL %s: %s\n", check, what); ++g_fail; }

static M4 ident() { M4 m{}; for (int i = 0; i < 4; ++i) m.r[i][i] = 1; return m; }
static M4 pose(float x, float z, float yaw, float roll) {   // ship: roll about its forward axis z, then yaw about y, then the place
    const float cr = std::cos(roll), sr = std::sin(roll), cy = std::cos(yaw), sy = std::sin(yaw);
    M4 R{}; R.r[0][0] = cr; R.r[0][1] = sr; R.r[1][0] = -sr; R.r[1][1] = cr; R.r[2][2] = 1; R.r[3][3] = 1;
    M4 Y{}; Y.r[0][0] = cy; Y.r[0][2] = -sy; Y.r[1][1] = 1; Y.r[2][0] = sy; Y.r[2][2] = cy; Y.r[3][3] = 1;
    M4 o{};
    for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j) { float v = 0; for (int k = 0; k < 4; ++k) v += R.r[i][k] * Y.r[k][j]; o.r[i][j] = v; }
    o.r[3][0] = x; o.r[3][1] = 0; o.r[3][2] = z;
    return o;
}
static Rest rest() { Rest r{}; r.origin = {0.2f, 14.0f, -3.0f}; r.fly = {0, 0, -2.4f}; r.down = {0, -1.5f, 0}; r.uv[0] = 0; r.uv[1] = 0; r.uv[2] = 1; r.uv[3] = 1; return r; }
static bool near3(V3 a, V3 b, float e) { return std::fabs(a.x - b.x) < e && std::fabs(a.y - b.y) < e && std::fabs(a.z - b.z) < e; }

int main() {
    const Rest R = rest();
    {   // anchor
        bool ok = true;
        for (int k = 0; k < 200 && ok; ++k) {
            const float wind = float(k % 25), t = 0.37f * k;
            const flagpk::Inst in = build(0x1000u + 16u * k, 0, pose(100.f + k, -50.f, 0.1f * k, 0.05f * std::sin(0.3f * k)), R, {wind, 0, 0.5f * wind}, t, 1, 2);
            for (int i = 0; i <= 16; ++i) {
                const float tt = i / 16.f;
                const V3 want = add(V3{in.hoist[0], in.hoist[1], in.hoist[2]}, mul(V3{in.down[0], in.down[1], in.down[2]}, tt));
                if (!near3(pos(in, 0, tt), want, 1e-4f)) { ok = false; break; }
            }
        }
        if (!ok) fail("anchor", "a point of the hoist edge moved");
        flagpk::Inst in = build(0x2000, 0, ident(), R, {12, 0, 0}, 0, 1, 2);
        float most = 0; for (int k = 0; k < 64; ++k) { in.time = k * 0.05f; most = std::fmax(most, std::fabs(waveAt(in, 1.0f, 0.5f))); }
        if (!(most > 0.05f)) fail("anchor", "the fly end does not wave in a 12 m/s wind (the check would pass on a dead flag)");
    }
    {   // calm
        flagpk::Inst in = build(0x3000, 0, pose(10, 20, 0.7f, 0.1f), R, {0, 0, 0}, 3.0f, 1, 2);
        if (in.amp != 0.0f) fail("calm", "amplitude is not 0 without relative wind");
        const V3 a = pos(in, 1.0f, 0.5f); in.time = 7.7f; const V3 b = pos(in, 1.0f, 0.5f);
        if (!near3(a, b, 1e-6f)) fail("calm", "the flag moves over time without relative wind");
        const flagpk::Inst breeze = build(0x3000, 0, ident(), R, {6, 0, 0}, 0, 1, 2);
        if (!(breeze.amp > 0.0f)) fail("calm", "no amplitude in a 6 m/s breeze");
    }
    {   // budget
        Draw d[2];
        for (uint32_t total = 1; total <= flagpk::kMaxInst; total = total * 3 + 1) {
            for (uint32_t nearN = 0; nearN <= total; nearN += 1 + total / 5) {
                const int n = plan(nearN, total - nearN, d);
                uint32_t covered = 0, next = 0; bool order = true;
                for (int i = 0; i < n; ++i) { if (d[i].base != next) order = false; next = d[i].base + d[i].count; covered += d[i].count; }
                if (n > 2) { fail("budget", "more than one draw per level of detail"); goto budgetDone; }
                if (covered != total || !order) { fail("budget", "the draws do not cover every flag exactly once"); goto budgetDone; }
            }
        }
        budgetDone:;
    }
    {   // attached
        bool ok = true;
        for (int f = 0; f < 120 && ok; ++f) {
            const M4 W = pose(500.0f + 12.0f * f, -300.0f + 3.0f * f, 0.02f * f, 0.15f * std::sin(0.2f * f));   // 12 m a frame, turning, rolling 9 deg
            const flagpk::Inst in = build(0x4000, 0, W, R, {3, 0, 4}, f / 60.f, 1, 2);
            if (!near3(V3{in.hoist[0], in.hoist[1], in.hoist[2]}, point(W, R.origin), 1e-3f)) ok = false;
            if (!near3(V3{in.down[0], in.down[1], in.down[2]}, vec(W, R.down), 1e-4f)) ok = false;
        }
        if (!ok) fail("attached", "the staff is not where the ship's world matrix of this frame puts it");
    }
    {   // coverage: a camera at (8000, 20, -1200) that looks along +z, 60 degrees; 5 ships 100 - 900 m ahead, 200 frames
        const float ex = 8000, ey = 20, ez = -1200, f = 1.732f, zn = 1, zf = 20000;
        const float vp[4][4] = {{f * 0.5625f, 0, 0, -ex * f * 0.5625f}, {0, f, 0, -ey * f}, {0, 0, zf / (zf - zn), -ez * zf / (zf - zn) - zn * zf / (zf - zn)}, {0, 0, 1, -ez}};
        auto run = [&](int fault) {   // 0 none, 1 three of four records lost, 2 identity matrix, 3 the camera looks the other way
            uint64_t shown = 0, inView = 0; uint32_t k = 0;
            float cam[4][4]; std::memcpy(cam, vp, sizeof cam);
            if (fault == 3) for (int i = 0; i < 4; ++i) { cam[0][i] = -cam[0][i]; cam[3][i] = -cam[3][i]; }
            for (int fr = 0; fr < 200; ++fr) for (int s = 0; s < 5; ++s) {
                const M4 W = pose(ex - 60.f + 30.f * s, ez + 100.f + 200.f * s + 0.2f * fr, 0.3f * s, 0.1f);
                ++inView;
                if (fault == 1 && ++k % 4) continue;
                const flagpk::Inst in = build(0x5000u + 16u * s, 0, fault == 2 ? ident() : W, R, {4, 0, 2}, fr / 60.f, 1, 2);
                const float d = len(sub(V3{in.hoist[0], in.hoist[1], in.hoist[2]}, V3{ex, ey, ez}));
                if (d < qualityOf(2).cullM && onScreen(cam, in)) ++shown;
            }
            return judgeCoverage(shown, inView);
        };
        if (run(0) != Coverage::ok) fail("coverage", "flags at their place in front of the camera do not count as drawn");
        if (run(1) != Coverage::fail) fail("coverage", "lost records are not seen");
        if (run(2) != Coverage::fail) fail("coverage", "flags with a matrix that is not up to date are not seen");
        if (run(3) != Coverage::fail) fail("coverage", "flags behind the camera count as drawn");
        if (judgeCoverage(0, 10) != Coverage::tooFew) fail("coverage", "ten flags are judged");
    }
    {   // shader
        ID3DBlob *a = nullptr, *e = nullptr;
        for (const char* entry : {"vs", "ps"}) {
            const HRESULT h = D3DCompile(kHlsl, sizeof kHlsl - 1, "flags", nullptr, nullptr, entry, entry[0] == 'v' ? "vs_5_0" : "ps_5_0", 0, 0, &a, &e);
            if (FAILED(h)) { fail("shader", e ? (const char*)e->GetBufferPointer() : entry); }
            if (a) { a->Release(); a = nullptr; } if (e) { e->Release(); e = nullptr; }
        }
        for (const char* k : {"6.2831853 * (I.waves * s - I.downFreq.w * I.time) + I.flyPhase.w + 0.7 * t", "pow(max(s, 0.0), 1.3) * (sin(a) + 0.35 * sin(2.1 * a + 1.3))"})
            if (!std::strstr(kHlsl, k)) fail("shader", "the vertex shader's wave differs from waveAt()");
    }
    std::printf(g_fail ? "check_flags: %d FAILED\n" : "check_flags: all checks pass\n", g_fail);
    return g_fail ? 1 : 0;
}
