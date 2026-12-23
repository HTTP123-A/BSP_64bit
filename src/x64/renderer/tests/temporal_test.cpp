// temporal_test.cpp - offline checks of the temporal foundation (taa 22/12), run by renderer/tests/temporal_test.py. The math is
// temporal/temporal_core.h (what the host uses), the shaders are the bytecode renderer/build.py makes from temporal/temporal.hlsl, run on
// a WARP device (no GPU, no game). Each check has a plant that must be CAUGHT, else the check proves nothing.
//   1 words + availability: upscaler / quality words; fallback dlss -> fsr2 -> taa -> fsr1 -> off; plant: probe failure of dlss and fsr2 -> taa
//   2 jitter: Halton (2,3) values, range, mean, all phases distinct, FSR2 phase count; plant: a constant jitter is caught
//   3 camera motion vectors (PS_CameraMV): static camera -> zero (with jitter); known pan -> the analytic shift and the CPU reference;
//     object velocity taken only at its own depth; plant: last frame's matrix replaced by this frame's (and by a doubled pan) -> CAUGHT
//   4 object tracker: two equal meshes swap order -> each keeps its own previous world; a new object -> its own world
//   5 TAA ghosting (PS_TAA): a bright square moving 2 px a frame over black, 20 frames: the trail it left must be dark, its inside bright;
//     plant: motion vectors zero AND no history clamp -> the ghost is CAUGHT
//   6 reactive mask (PS_Reactive): a changed pixel is reactive, an unchanged one is not
//   7 FSR2 2.2.1 on the D3D11 backend (temporal/fsr2_dx11.inl, the same code the host runs): a still picture finer than the render size, rendered
//     at 2/3 with the Halton jitter and our sign, 32 frames -> FSR2 beats a bilinear upscale of one frame; plant: jitter sign flipped -> CAUGHT
#define NOMINMAX
#include <windows.h>
#include <d3d11.h>
#include <wrl/client.h>
#include <cstdio>
#include <cstdarg>
#include <vector>
#include <cmath>
#include <string>
#include "../src/host_dx11/temporal/temporal_core.h"
#include "temporal/g_tmpVsFull.h"
#include "temporal/g_tmpPsCameraMv.h"
#include "temporal/g_tmpPsTaa.h"
#include "temporal/g_tmpPsReactive.h"
using Microsoft::WRL::ComPtr;
using namespace temporal;
#include "../src/host_dx11/temporal/fsr2_dx11.inl"

static int g_fail, g_checks;
static void check(bool ok, const char* what, const std::string& detail = "") { g_checks++; if (!ok) g_fail++; printf("%s %s%s%s\n", ok ? "ok  " : "FAIL", what, detail.empty() ? "" : ": ", detail.c_str()); }
static std::string fmt(const char* f, ...) { char b[512]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a); return b; }

// ---------------------------------------------------------------- D3D11 on WARP
static ComPtr<ID3D11Device> dev; static ComPtr<ID3D11DeviceContext> ctx; static ComPtr<ID3D11VertexShader> vsFull; static ComPtr<ID3D11SamplerState> lin, wrap;
struct Tex { ComPtr<ID3D11Texture2D> t; ComPtr<ID3D11ShaderResourceView> srv; ComPtr<ID3D11RenderTargetView> rtv; UINT w, h; DXGI_FORMAT f; };
static Tex mk(UINT w, UINT h, DXGI_FORMAT f, const void* data = nullptr, UINT pitch = 0) {
    Tex t{}; t.w = w; t.h = h; t.f = f;
    D3D11_TEXTURE2D_DESC d{w, h, 1, 1, f, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET, 0, 0};
    D3D11_SUBRESOURCE_DATA s{data, pitch, 0};
    if (FAILED(dev->CreateTexture2D(&d, data ? &s : nullptr, &t.t))) { printf("texture %ux%u fmt %d failed\n", w, h, (int)f); exit(2); }
    dev->CreateShaderResourceView(t.t.Get(), nullptr, &t.srv); dev->CreateRenderTargetView(t.t.Get(), nullptr, &t.rtv);
    return t;
}
static void upload(Tex& t, const void* data, UINT pitch) { ctx->UpdateSubresource(t.t.Get(), 0, nullptr, data, pitch, 0); }
template <class T> static std::vector<T> readback(const Tex& t, int comps) {
    D3D11_TEXTURE2D_DESC d; t.t->GetDesc(&d); d.Usage = D3D11_USAGE_STAGING; d.BindFlags = 0; d.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    ComPtr<ID3D11Texture2D> s; dev->CreateTexture2D(&d, nullptr, &s); ctx->CopyResource(s.Get(), t.t.Get());
    D3D11_MAPPED_SUBRESOURCE m; ctx->Map(s.Get(), 0, D3D11_MAP_READ, 0, &m);
    std::vector<T> out((size_t)t.w * t.h * comps);
    for (UINT y = 0; y < t.h; y++) memcpy(&out[(size_t)y * t.w * comps], (const uint8_t*)m.pData + (size_t)y * m.RowPitch, t.w * comps * sizeof(T));
    ctx->Unmap(s.Get(), 0); return out;
}
struct CB { M4 invCurVP, prevVP; float size[4], dsize[4], jit[4], misc[4], ocean[4], oceanScale[4]; };
static ComPtr<ID3D11Buffer> cbuf;
static void pass(ID3D11PixelShader* ps, const CB& cb, Tex& out, std::vector<ID3D11ShaderResourceView*> srvs) {
    ctx->UpdateSubresource(cbuf.Get(), 0, nullptr, &cb, 0, 0);
    ID3D11RenderTargetView* r = out.rtv.Get(); ctx->OMSetRenderTargets(1, &r, nullptr);
    D3D11_VIEWPORT vp{0, 0, (float)out.w, (float)out.h, 0, 1}; ctx->RSSetViewports(1, &vp);
    ctx->IASetInputLayout(nullptr); ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ctx->VSSetShader(vsFull.Get(), nullptr, 0); ctx->PSSetShader(ps, nullptr, 0);
    ctx->PSSetConstantBuffers(0, 1, cbuf.GetAddressOf()); ctx->PSSetShaderResources(0, (UINT)srvs.size(), srvs.data()); ctx->PSSetSamplers(0, 1, lin.GetAddressOf()); ctx->PSSetSamplers(1, 1, wrap.GetAddressOf());
    ctx->Draw(3, 0);
    ID3D11ShaderResourceView* z[8] = {}; ctx->PSSetShaderResources(0, 8, z); ctx->OMSetRenderTargets(0, nullptr, nullptr);
}

// ---------------------------------------------------------------- 1 words + availability
static void testWords() {
    check(parseUpscaler("taa") == U_TAA && parseUpscaler(" DLSS ; x") == U_DLSS && parseUpscaler("fsr2") == U_FSR2 && parseUpscaler("off") == U_OFF && parseUpscaler("1") == U_FSR1 && parseUpscaler("bogus") == -1 && parseUpscaler("") == -1, "upscaler words");
    check(parseQuality("balanced") == Q_BALANCED && parseQuality("dlaa") == Q_NATIVE && parseQuality("ultra_performance") == Q_ULTRA && parseQuality("3") == Q_PERFORMANCE && parseQuality("x") == -1, "quality words");
    check(renderSize(2560, Q_QUALITY) == 1707 && renderSize(1920, Q_PERFORMANCE) == 960 && renderSize(1920, Q_NATIVE) == 1920, "render size per quality");
    Avail all; for (int i = 0; i < U_COUNT; i++) all.ok[i] = true;
    check(resolve(U_DLSS, all) == U_DLSS && resolve(U_TAA, all) == U_TAA && resolve(U_OFF, all) == U_OFF, "available backend runs as asked");
    Avail a = all; a.ok[U_DLSS] = false; a.why[U_DLSS] = "probe failed (plant)"; a.ok[U_FSR2] = false; a.why[U_FSR2] = "probe failed (plant)";
    std::string chain; const int got = resolve(U_DLSS, a, &chain);
    check(got == U_TAA && chain == "dlss (probe failed (plant)) -> fsr2 (probe failed (plant)) -> taa", "plant: dlss + fsr2 probes fail -> clean fallback to taa", chain);
    Avail none; check(resolve(U_DLSS, none) == U_OFF && resolve(U_TAA, none) == U_OFF, "nothing available -> off (the picture as today)");
    Avail f1; f1.ok[U_FSR1] = true; check(resolve(U_FSR2, f1) == U_FSR1, "fsr2 without temporal support -> fsr1");
    const uint32_t w = capsWord(a, got); check((w & kCapsValid) && !(w & (1u << U_DLSS)) && (w & (1u << U_TAA)) && ((w >> 8) & 15) == U_TAA, "menu caps word: dlss greyed, taa running", fmt("%08X", w));
}

// ---------------------------------------------------------------- 2 jitter
static bool jitterOk(const std::vector<std::pair<float, float>>& j, std::string& why) {
    double sx = 0, sy = 0;
    for (size_t i = 0; i < j.size(); i++) {
        if (j[i].first < -0.5f || j[i].first >= 0.5f || j[i].second < -0.5f || j[i].second >= 0.5f) { why = fmt("phase %zu out of range", i); return false; }
        for (size_t k = 0; k < i; k++) if (std::fabs(j[i].first - j[k].first) < 1e-4f && std::fabs(j[i].second - j[k].second) < 1e-4f) { why = fmt("phases %zu and %zu equal", k, i); return false; }
        sx += j[i].first; sy += j[i].second;
    }
    sx /= j.size(); sy /= j.size();
    if (std::fabs(sx) > 0.07 || std::fabs(sy) > 0.07) { why = fmt("mean (%.3f %.3f) not centred", sx, sy); return false; }
    return true;
}
static void testJitter() {
    check(std::fabs(halton(1, 2) - 0.5f) < 1e-6f && std::fabs(halton(2, 2) - 0.25f) < 1e-6f && std::fabs(halton(3, 2) - 0.75f) < 1e-6f && std::fabs(halton(1, 3) - 1.f / 3) < 1e-6f && std::fabs(halton(2, 3) - 2.f / 3) < 1e-6f, "halton (2,3) values");
    check(phaseCount(1920, 1920) == 8 && phaseCount(1280, 2560) == 32 && phaseCount(1129, 1920) == 24, "phase count 8 * ratio^2", fmt("%u %u %u", phaseCount(1920, 1920), phaseCount(1280, 2560), phaseCount(1129, 1920)));
    for (uint32_t n : {8u, 32u}) {
        std::vector<std::pair<float, float>> j; for (uint32_t f = 0; f < n; f++) { float x, y; jitter(f, n, x, y); j.push_back({x, y}); }
        std::string why; check(jitterOk(j, why), fmt("jitter %u phases: range, distinct, centred", n).c_str(), why);
        float x0, y0, x1, y1; jitter(0, n, x0, y0); jitter(n, n, x1, y1); check(x0 == x1 && y0 == y1, fmt("jitter repeats after %u frames", n).c_str());
    }
    std::vector<std::pair<float, float>> plant(8, {0.25f, -0.1f}); std::string why;
    check(!jitterOk(plant, why), "plant: constant jitter CAUGHT", why);
}

// ---------------------------------------------------------------- 3 camera motion vectors
static const int W = 64, H = 48;
static M4 viewProj(const float eye[3], float yaw) { return mul(perspective(1.0f, (float)W / H, 1.f, 5000.f), lookYaw(eye, yaw)); }
// max |gpu - expected| over the image; expected from the CPU reference with the TRUE previous matrix
static float mvError(const std::vector<float>& gpu, const std::vector<float>& depth, const M4& invCur, const M4& prevTrue, float jx, float jy) {
    float e = 0;
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
        const float u = (x + 0.5f - jx) / W, v = (y + 0.5f - jy) / H; float mx, my;
        cameraMotion(invCur, prevTrue, u, v, depth[y * W + x], mx, my);
        e = std::max(e, std::max(std::fabs(gpu[(y * W + x) * 2] - mx), std::fabs(gpu[(y * W + x) * 2 + 1] - my)));
    }
    return e;
}
static void testMotion() {
    ComPtr<ID3D11PixelShader> ps; dev->CreatePixelShader(g_tmpPsCameraMv, sizeof g_tmpPsCameraMv, nullptr, &ps);
    std::vector<float> depth(W * H); uint32_t s = 12345;
    for (auto& d : depth) { s = s * 1664525u + 1013904223u; d = 0.90f + 0.0999f * ((s >> 8) / 16777216.f); }   // perspective depth of 10 .. 5000 units
    depth[0] = 1.0f;                                                                                              // one sky pixel (far plane)
    Tex dt = mk(W, H, DXGI_FORMAT_R32_FLOAT, depth.data(), W * 4), obj = mk(W, H, DXGI_FORMAT_R32G32B32A32_FLOAT), mv = mk(W, H, DXGI_FORMAT_R32G32_FLOAT);
    std::vector<float> zero(W * H * 4, 0.f); upload(obj, zero.data(), W * 16);
    const float eye0[3] = {100, 30, -200}, eye1[3] = {103, 30, -199};
    const M4 vp0 = viewProj(eye0, 0.3f), vp1 = viewProj(eye1, 0.3f + 0.02f);   // pan: 3 units right, 1 forward, yaw +0.02 rad
    M4 inv0, inv1; inverse(vp0, inv0); inverse(vp1, inv1);
    auto run = [&](const M4& invCur, const M4& prev, float jx, float jy) {
        CB cb{}; cb.invCurVP = invCur; cb.prevVP = prev; float sz[4] = {(float)W, (float)H, 1.f / W, 1.f / H}; memcpy(cb.size, sz, 16); memcpy(cb.dsize, sz, 16);
        cb.jit[0] = jx; cb.jit[1] = jy; cb.misc[1] = 1e-4f; cb.misc[2] = 1;
        pass(ps.Get(), cb, mv, {dt.srv.Get(), obj.srv.Get()}); return readback<float>(mv, 2);
    };
    {   // static camera, with jitter: zero everywhere
        float jx, jy; jitter(3, 8, jx, jy); auto m = run(inv0, vp0, jx, jy); float mx = 0; for (float f : m) mx = std::max(mx, std::fabs(f));
        check(mx < 2e-5f, "static camera -> zero vectors (jittered)", fmt("max |mv| %.2e uv", mx));
    }
    auto pan = run(inv1, vp0, 0.f, 0.f);
    const float err = mvError(pan, depth, inv1, vp0, 0, 0);
    check(err < 2e-4f, "known pan -> vectors of the CPU reference", fmt("max error %.2e uv (%.3f px)", err, err * W));
    {   // independent: a pure yaw by d, sky pixel near the centre moves tan(d) / (2 tan(fovx/2)) of the width
        const M4 vpY = viewProj(eye0, 0.3f + 0.01f); M4 invY; inverse(vpY, invY);
        std::vector<float> d2 = depth; for (auto& d : d2) d = 1.0f; upload(dt, d2.data(), W * 4);
        auto m = run(invY, vp0, 0, 0); upload(dt, depth.data(), W * 4);
        const float tanHalfX = std::tan(0.5f) * W / H, expect = std::tan(0.01f) / (2 * tanHalfX);   // camera turns right (+yaw) -> the world moves left: mv (prev - cur) > 0
        const float got = m[((H / 2) * W + W / 2) * 2];
        check(std::fabs(got - expect) < 0.02f * expect, "pure yaw -> analytic shift of the far plane", fmt("got %.6f expected %.6f uv", got, expect));
    }
    {   // with jitter the vectors stay unjittered (a jittered pan equals the CPU reference at the unjittered sample)
        auto m = run(inv1, vp0, 0.31f, -0.27f); const float e = mvError(m, depth, inv1, vp0, 0.31f, -0.27f);
        check(e < 2e-4f, "pan with jitter -> unjittered vectors", fmt("max error %.2e uv", e));
    }
    {   // object velocity: used at its own depth only
        std::vector<float> o(W * H * 4, 0.f); const int a = 10 * W + 10, b = 20 * W + 20;
        o[a * 4] = 0.05f; o[a * 4 + 1] = -0.02f; o[a * 4 + 2] = depth[a]; o[a * 4 + 3] = 1;                 // object at this pixel's depth
        o[b * 4] = 0.05f; o[b * 4 + 1] = -0.02f; o[b * 4 + 2] = depth[b] - 0.01f; o[b * 4 + 3] = 1;         // object hidden behind a nearer surface drawn later
        upload(obj, o.data(), W * 16); auto m = run(inv1, vp0, 0, 0); upload(obj, zero.data(), W * 16);
        float cx, cy; cameraMotion(inv1, vp0, (20.5f) / W, (20.5f) / H, depth[b], cx, cy);
        check(std::fabs(m[a * 2] - 0.05f) < 1e-6f && std::fabs(m[a * 2 + 1] + 0.02f) < 1e-6f && std::fabs(m[b * 2] - cx) < 2e-4f, "object vector at its depth, camera vector where it is covered");
    }
    {   // sea: pixels flagged by the sea mask (w = 2) move with the wave: previous point = P - (tile now - tile then) * cWaveScale
        const int TS = 64; std::vector<float> tn(TS * TS * 4), tp(TS * TS * 4);
        for (int y = 0; y < TS; y++) for (int x = 0; x < TS; x++) for (int k = 0; k < 4; k++) {
            tn[(y * TS + x) * 4 + k] = std::sin(0.3f * x + 0.2f * y + k); tp[(y * TS + x) * 4 + k] = std::sin(0.3f * x + 0.2f * y + k - 0.4f); }
        Tex tN = mk(TS, TS, DXGI_FORMAT_R32G32B32A32_FLOAT, tn.data(), TS * 16), tP = mk(TS, TS, DXGI_FORMAT_R32G32B32A32_FLOAT, tp.data(), TS * 16);
        std::vector<float> o(W * H * 4, 0.f); for (int i = 0; i < W * H; i++) { o[i * 4 + 2] = depth[i]; o[i * 4 + 3] = 2.f; }
        upload(obj, o.data(), W * 16);
        const float L = 250.f, sc[3] = {1.5f, 2.f, 1.5f};
        auto seaRun = [&](Tex& prevTile) {
            CB cb{}; cb.invCurVP = inv1; cb.prevVP = vp0; float sz[4] = {(float)W, (float)H, 1.f / W, 1.f / H}; memcpy(cb.size, sz, 16); memcpy(cb.dsize, sz, 16);
            cb.misc[1] = 1e-4f; cb.misc[2] = 1; cb.ocean[0] = 1.f / L; cb.ocean[1] = 1; memcpy(cb.oceanScale, sc, 12);
            pass(ps.Get(), cb, mv, {dt.srv.Get(), obj.srv.Get(), tN.srv.Get(), prevTile.srv.Get()}); return readback<float>(mv, 2);
        };
        auto seaErr = [&](const std::vector<float>& m) {   // CPU: bilinear wrap of both tiles at P.xz / L, shift P, reproject
            auto bil = [&](const std::vector<float>& t, float u, float v, int k) {
                float x = u * TS - 0.5f, y = v * TS - 0.5f; int x0 = (int)std::floor(x), y0 = (int)std::floor(y); float fx = x - x0, fy = y - y0;
                auto at = [&](int xx, int yy) { xx = ((xx % TS) + TS) % TS; yy = ((yy % TS) + TS) % TS; return t[(yy * TS + xx) * 4 + k]; };
                return (at(x0, y0) * (1 - fx) + at(x0 + 1, y0) * fx) * (1 - fy) + (at(x0, y0 + 1) * (1 - fx) + at(x0 + 1, y0 + 1) * fx) * fy; };
            float e = 0;
            for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
                const float u = (x + 0.5f) / W, v = (y + 0.5f) / H, ndc[4] = {u * 2 - 1, 1 - v * 2, depth[y * W + x], 1}; float w[4]; xform(inv1, ndc, w); for (float& c : w) c /= w[3];
                for (int k = 0; k < 3; k++) w[k] -= (bil(tn, w[0] / L, w[2] / L, k) - bil(tp, w[0] / L, w[2] / L, k)) * sc[k];
                float pu, pv, pz; if (!project(vp0, w, pu, pv, pz)) continue;
                // relative to the vector + 0.02 uv (WARP: 2.6 % at metres-large waves 10 units from the eye, the GPU filter vs this double bilinear; plant 58 %)
                const float ee = std::max(std::fabs(m[(y * W + x) * 2] - (pu - u)), std::fabs(m[(y * W + x) * 2 + 1] - (pv - v))) / (0.02f + std::hypot(pu - u, pv - v));
                if (ee > e && getenv("SEA_DEBUG")) printf("  sea px %d,%d z %.5f gpu %.5f %.5f cpu %.5f %.5f\n", x, y, depth[y * W + x], m[(y * W + x) * 2], m[(y * W + x) * 2 + 1], pu - u, pv - v);
                e = std::max(e, ee);
            }
            return e; };
        const float es = seaErr(seaRun(tP));
        check(es < 0.05f, "sea pixels: wave displacement delta in the vectors", fmt("max relative error %.4f", es));
        const float ep = seaErr(seaRun(tN));   // plant: last frame's tile = this frame's (the delta lost)
        check(ep > 0.1f, "plant: sea vectors without the wave delta -> CAUGHT", fmt("relative error %.3f", ep));
        upload(obj, zero.data(), W * 16);
    }
    // plants: the check must see a wrong previous matrix
    auto wrong = run(inv1, vp1, 0, 0); const float e1 = mvError(wrong, depth, inv1, vp0, 0, 0);
    check(e1 > 1e-3f, "plant: previous matrix = this frame's -> CAUGHT", fmt("error %.4f uv (%.1f px)", e1, e1 * W));
    const M4 vpFar = viewProj(eye0, 0.3f - 0.02f); auto wrong2 = run(inv1, vpFar, 0, 0); const float e2 = mvError(wrong2, depth, inv1, vp0, 0, 0);
    check(e2 > 1e-3f, "plant: previous matrix two frames old -> CAUGHT", fmt("error %.4f uv (%.1f px)", e2, e2 * W));
}

// ---------------------------------------------------------------- 4 object tracker
static void testTracker() {
    ObjectTracker t; float a[16], b[16], p[16];
    auto at = [](float* m, float x) { const M4 r = translation(x, 0, 0); memcpy(m, r.m, 64); };
    at(a, 0); at(b, 100); t.track(7, a, p); t.track(7, b, p); t.endFrame();
    at(a, 2); at(b, 98); const bool f1 = t.track(7, b, p); const bool okB = std::fabs(p[3] - 100) < 1e-6f; const bool f2 = t.track(7, a, p); const bool okA = std::fabs(p[3] - 0) < 1e-6f;
    check(f1 && f2 && okA && okB, "tracker: two equal meshes in swapped order keep their own previous world");
    float n[16], q[16]; at(n, 50); const bool f3 = t.track(9, n, q); check(!f3 && std::fabs(q[3] - 50) < 1e-6f, "tracker: a new mesh gets its own world (camera motion only)");
}

// ---------------------------------------------------------------- 5 TAA ghosting
static const int TW = 64, TH = 32, SQ = 12, STEP = 2;
static int g_step = STEP; static float g_off = 0.f;   // static half-pixel edge: g_step 0, g_off 0.5
static bool inSquare(float x, float y, int f) { const float x0 = 8.f + g_off + f * g_step; return x >= x0 && x < x0 + SQ && y >= 10 && y < 10 + SQ; }
struct Ghost { float trail, inside, edge; };
static Ghost runTaa(bool plant) {
    ComPtr<ID3D11PixelShader> ps; dev->CreatePixelShader(g_tmpPsTaa, sizeof g_tmpPsTaa, nullptr, &ps);
    Tex cur = mk(TW, TH, DXGI_FORMAT_R32G32B32A32_FLOAT), mvT = mk(TW, TH, DXGI_FORMAT_R32G32_FLOAT), re = mk(TW, TH, DXGI_FORMAT_R32_FLOAT), dz = mk(TW, TH, DXGI_FORMAT_R32_FLOAT);
    Tex hist[2] = {mk(TW, TH, DXGI_FORMAT_R16G16B16A16_FLOAT), mk(TW, TH, DXGI_FORMAT_R16G16B16A16_FLOAT)};
    std::vector<float> zr(TW * TH, 0.f); upload(re, zr.data(), TW * 4);
    const int frames = 20; int h = 0;
    for (int f = 0; f < frames; f++) {
        float jx, jy; jitter(f, 8, jx, jy);
        std::vector<float> c(TW * TH * 4), m(TW * TH * 2), z(TW * TH);
        for (int y = 0; y < TH; y++) for (int x = 0; x < TW; x++) {
            const float sx = x + 0.5f - jx, sy = y + 0.5f - jy; const bool in = inSquare(sx, sy, f); const int i = y * TW + x;
            for (int k = 0; k < 3; k++) c[i * 4 + k] = in ? 1.f : 0.f; c[i * 4 + 3] = 1;
            m[i * 2] = in && !plant ? -(float)g_step / TW : 0.f; m[i * 2 + 1] = 0; z[i] = in ? 0.5f : 1.f;
        }
        upload(cur, c.data(), TW * 16); upload(mvT, m.data(), TW * 8); upload(dz, z.data(), TW * 4);
        CB cb{}; float sz[4] = {(float)TW, (float)TH, 1.f / TW, 1.f / TH}; memcpy(cb.size, sz, 16); memcpy(cb.dsize, sz, 16);
        cb.jit[0] = jx; cb.jit[1] = jy; cb.jit[2] = 0.1f; cb.jit[3] = f == 0 ? 1.f : 0.f; cb.misc[3] = plant ? 1.f : 0.f;
        pass(ps.Get(), cb, hist[1 - h], {cur.srv.Get(), hist[h].srv.Get(), mvT.srv.Get(), re.srv.Get(), dz.srv.Get()}); h = 1 - h;
    }
    auto out = readback<uint16_t>(hist[h], 4);
    auto half = [](uint16_t v) { const uint32_t s = (v & 0x8000u) << 16, e = (v >> 10) & 31, m = v & 1023; uint32_t b = e == 0 ? s : s | ((e + 112) << 23) | (m << 13); float f; memcpy(&f, &b, 4); return f; };
    const int x0 = 8 + (frames - 1) * g_step; Ghost g{0, 1, 0};
    for (int y = 12; y < 20; y++) for (int x = x0 - 3 * STEP; x < x0 - 1; x++) g.trail = std::max(g.trail, half(out[(y * TW + x) * 4]));    // where the square was 1-3 frames ago
    for (int y = 13; y < 19; y++) for (int x = x0 + 2; x < x0 + SQ - 2; x++) g.inside = std::min(g.inside, half(out[(y * TW + x) * 4]));
    g.edge = half(out[(16 * TW + x0) * 4]);   // static run: the pixel the edge halves
    return g;
}
static void testTaa() {
    const Ghost g = runTaa(false);
    check(g.trail < 0.06f && g.inside > 0.9f, "TAA moving edge: no ghost trail, inside kept", fmt("trail max %.3f, inside min %.3f, leading edge %.3f", g.trail, g.inside, g.edge));
    const Ghost p = runTaa(true);
    check(p.trail >= 0.06f, "plant: zero motion vectors + no clamp -> ghost CAUGHT", fmt("trail max %.3f", p.trail));
    g_step = 0; g_off = 0.5f; const Ghost s = runTaa(false); g_step = STEP; g_off = 0;   // still square, left edge through the middle of a pixel
    check(s.edge > 0.3f && s.edge < 0.7f, "TAA anti-aliases a still edge (jitter accumulated)", fmt("edge pixel %.3f (coverage 0.5)", s.edge));
}

// ---------------------------------------------------------------- 6 reactive
static void testReactive() {
    ComPtr<ID3D11PixelShader> ps; dev->CreatePixelShader(g_tmpPsReactive, sizeof g_tmpPsReactive, nullptr, &ps);
    std::vector<float> a(16 * 16 * 4, 0.2f), b = a; for (int k = 0; k < 3; k++) b[(5 * 16 + 5) * 4 + k] = 0.9f;   // a particle over one pixel
    Tex ta = mk(16, 16, DXGI_FORMAT_R32G32B32A32_FLOAT, a.data(), 16 * 16), tb = mk(16, 16, DXGI_FORMAT_R32G32B32A32_FLOAT, b.data(), 16 * 16), r = mk(16, 16, DXGI_FORMAT_R32_FLOAT);
    CB cb{}; cb.misc[0] = 2.f; pass(ps.Get(), cb, r, {ta.srv.Get(), tb.srv.Get()}); auto o = readback<float>(r, 1);
    check(o[5 * 16 + 5] > 0.5f && o[0] == 0.f, "reactive mask: changed pixel reactive, unchanged not", fmt("%.3f / %.3f", o[5 * 16 + 5], o[0]));
}

// ---------------------------------------------------------------- 7 FSR2 on the D3D11 backend
static float halfToFloat(uint16_t h) {
    const uint32_t s = (h >> 15) & 1, e = (h >> 10) & 31, m = h & 1023; float v;
    if (e == 0) v = std::ldexp((float)m, -24); else if (e == 31) v = m ? NAN : INFINITY; else v = std::ldexp((float)(m | 1024), (int)e - 25);
    return s ? -v : v;
}
static float pattern(float u, float v) { return 0.5f + 0.45f * std::sin(6.2831853f * (19.3f * u + 6.1f * v)); }
static float fsr2Run(float jitterSign, int frames, std::string& why) {
    const UINT DW = 96, DH = 64, RW = 64, RH = 43; const uint32_t ph = phaseCount(RW, DW);
    Tex col = mk(RW, RH, DXGI_FORMAT_R8G8B8A8_UNORM), mvT = mk(RW, RH, DXGI_FORMAT_R16G16_FLOAT), re = mk(RW, RH, DXGI_FORMAT_R8_UNORM);
    std::vector<float> dz(RW * RH, 0.5f); Tex dep = mk(RW, RH, DXGI_FORMAT_R32_FLOAT, dz.data(), RW * 4);
    std::vector<uint32_t> zero(RW * RH, 0); upload(mvT, zero.data(), RW * 4);
    std::vector<uint8_t> z8(RW * RH, 0); upload(re, z8.data(), RW);
    fsr2dx11::Upscaler u;
    if (!u.ready(dev.Get(), ctx.Get(), RW, RH, DW, DH)) { why = u.why; return -1; }
    std::vector<uint32_t> img(RW * RH);
    for (int n = 0; n < frames; n++) {
        float jx, jy; jitter(n + 1, ph, jx, jy);
        for (UINT y = 0; y < RH; y++) for (UINT x = 0; x < RW; x++) {   // pixel (x, y) shows the unjittered point (x + 0.5 - jx, y + 0.5 - jy)
            const float f = pattern((x + 0.5f - jx) / RW, (y + 0.5f - jy) / RH);
            const uint32_t a = (uint32_t)lroundf(f * 255.f), b = (uint32_t)lroundf(f * 0.8f * 255.f), c = (uint32_t)lroundf((1.f - f) * 255.f);
            img[y * RW + x] = a | b << 8 | c << 16 | 0xFF000000u;
        }
        upload(col, img.data(), RW * 4);
        FfxFsr2DispatchDescription p{};
        p.commandList = ctx.Get(); p.color = fsr2dx11::res(col.t.Get(), col.srv.Get()); p.depth = fsr2dx11::res(dep.t.Get(), dep.srv.Get(), true);
        p.motionVectors = fsr2dx11::res(mvT.t.Get(), mvT.srv.Get()); p.reactive = fsr2dx11::res(re.t.Get(), re.srv.Get()); p.output = fsr2dx11::res(u.out.Get(), nullptr);
        p.jitterOffset = {jitterSign * jx, jitterSign * jy}; p.motionVectorScale = {(float)RW, (float)RH}; p.renderSize = {RW, RH};
        p.frameTimeDelta = 16.7f; p.preExposure = 1.f; p.reset = n == 0; p.cameraNear = 0.1f; p.cameraFar = 100.f; p.cameraFovAngleVertical = 1.f; p.viewSpaceToMetersFactor = 1.f;
        const FfxErrorCode e = ffxFsr2ContextDispatch(&u.ctx, &p);
        if (e != FFX_OK) { why = fmt("dispatch %d: %s", (int)e, u.b->err); return -1; }
    }
    Tex o{}; o.t = u.out; o.w = DW; o.h = DH; const std::vector<uint16_t> h = readback<uint16_t>(o, 4);
    double err = 0; for (UINT y = 0; y < DH; y++) for (UINT x = 0; x < DW; x++) err += std::fabs(halfToFloat(h[(y * DW + x) * 4]) - pattern((x + 0.5f) / DW, (y + 0.5f) / DH));
    why = fmt("%llu dispatches", (unsigned long long)u.b->dispatches); u.drop();
    return (float)(err / (DW * DH));
}
static void testFsr2() {
    const UINT DW = 96, DH = 64, RW = 64, RH = 43;   // baseline: one unjittered frame, bilinear to display size
    double base = 0;
    for (UINT y = 0; y < DH; y++) for (UINT x = 0; x < DW; x++) {
        const float sx = std::clamp((x + 0.5f) * RW / DW - 0.5f, 0.f, RW - 1.001f), sy = std::clamp((y + 0.5f) * RH / DH - 0.5f, 0.f, RH - 1.001f);
        const int x0 = (int)sx, y0 = (int)sy; const float fx = sx - x0, fy = sy - y0;
        auto at = [&](int xx, int yy) { return std::round(pattern((xx + 0.5f) / RW, (yy + 0.5f) / RH) * 255.f) / 255.f; };
        base += std::fabs((at(x0, y0) * (1 - fx) + at(x0 + 1, y0) * fx) * (1 - fy) + (at(x0, y0 + 1) * (1 - fx) + at(x0 + 1, y0 + 1) * fx) * fy - pattern((x + 0.5f) / DW, (y + 0.5f) / DH));
    }
    base /= DW * DH;
    std::string w1, w2; const float good = fsr2Run(1.f, 32, w1), flip = fsr2Run(-1.f, 32, w2);
    check(good >= 0 && good < 0.75f * base, "FSR2 (D3D11 backend, 2/3 render, 32 jittered frames) beats a bilinear upscale", fmt("mean error %.4f vs bilinear %.4f (%s)", good, base, w1.c_str()));
    check(flip < 0 || flip > 1.25f * good, "plant: jitter sign flipped -> worse picture CAUGHT", fmt("mean error %.4f vs %.4f", flip, good));
}

int main() {
    D3D_FEATURE_LEVEL fl = D3D_FEATURE_LEVEL_11_0;
    if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0, &fl, 1, D3D11_SDK_VERSION, &dev, nullptr, &ctx))) { printf("no WARP device\n"); return 2; }
    dev->CreateVertexShader(g_tmpVsFull, sizeof g_tmpVsFull, nullptr, &vsFull);
    D3D11_BUFFER_DESC bd{sizeof(CB), D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0}; static_assert(sizeof(CB) % 16 == 0, "cb"); dev->CreateBuffer(&bd, nullptr, &cbuf);
    D3D11_SAMPLER_DESC sd{}; sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR; sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP; sd.MaxLOD = D3D11_FLOAT32_MAX; dev->CreateSamplerState(&sd, &lin); sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_WRAP; dev->CreateSamplerState(&sd, &wrap);
    D3D11_RASTERIZER_DESC rd{}; rd.FillMode = D3D11_FILL_SOLID; rd.CullMode = D3D11_CULL_NONE; rd.DepthClipEnable = TRUE; ComPtr<ID3D11RasterizerState> rs; dev->CreateRasterizerState(&rd, &rs); ctx->RSSetState(rs.Get());
    testWords(); testJitter(); testMotion(); testTracker(); testTaa(); testReactive(); testFsr2();
    printf("temporal: %d checks, %d failed -> %s\n", g_checks, g_fail, g_fail ? "FAIL" : "PASS");
    return g_fail ? 1 : 0;
}
