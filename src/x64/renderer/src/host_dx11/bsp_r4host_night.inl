// bsp_r4host_night.inl - night lights (22.12, idea 3 of MOD docs/proposals/ideas_other_games_1222.md): star shell flares and searchlight beams.
// Game side: clean/own/fx/night_light.cpp sends OP_NIGHT_LIGHT (night_light_packet.h: <= 8 lights, nearest the camera first) to a host that
// reports nl::kHostCapNightLight. Here: no change to the game's shaders. The depth of the game's COLLECT pass (variant-6 shaders *6T3 / *6F3,
// RT1 = ShadowTexture, D24S8 with a view: rt_vk bsp_r4host_rt.inl found it) and the view-projection of that draw (vs_regs.tsv) are kept per frame;
// right after the game's hdrfinalpass (the tonemapped picture, before the post AA) one full-screen pass (night_light.hlsl, precompiled DXBC
// night_light_ps.h: the same bytes on Windows and on Linux / DXVK-native) adds, per light, its light on the surfaces behind each pixel and its
// glow / beam in the air. out = add + picture x mul, read from a copy of the target (blend factors are clamped to 1 on 8 bit targets), so a beam brightens the ship it falls on and never whites it out. A frame without lights or without a usable collect depth draws nothing (one log line each).
// Options ([v] / d3d9.ini options=, Video menu "Night lights" -> render.night_lights):
//   night_lights=0..8   most lights drawn (0 = off: no capability, the game sends nothing). Default 8; Low preset 2 (GTX 1650), Medium 4
//   night_beam=0..300   strength of the glow and beams in the air, % (100)
//   night_steps=4..32   steps along the view ray per beam (12)
//   night_probe=1       one log line per light record and per pass for the first frames (checks of a flight)
#include "night_light_ps.h"   // g_psNightLight (renderer/build.py fxc from night_light.hlsl; kept in the tree for builds without fxc)
namespace nightl {
static nl::Light g_lights[nl::kMaxLights];
static uint32_t g_count, g_recs, g_bad, g_drawn, g_noDepth, g_lastRecFrame;
static uint32_t g_depthRes, g_depthFrame = ~0u;
static float g_vp[4][4];
static ComPtr<ID3D11PixelShader> g_ps;
static ComPtr<ID3D11Buffer> g_cb;
static ComPtr<ID3D11BlendState> g_rgb;                   // no blending, alpha kept
static ComPtr<ID3D11Texture2D> g_pic; static ComPtr<ID3D11ShaderResourceView> g_picSrv; static D3D11_TEXTURE2D_DESC g_picDesc{}; static bool g_picSrgb;   // copy of the target
static std::unordered_map<uint32_t, bool> g_collectPs;   // PS id -> a collect-pass shader
static bool g_failed;

static void onRecord(const Rec* r) {
    const uint32_t n = r->size - (uint32_t)sizeof(Rec);
    const uint8_t* p = (const uint8_t*)(r + 1);
    nl::Head h{};
    if (n < sizeof h) { g_bad++; return; }
    memcpy(&h, p, sizeof h);
    if (h.version != nl::kVersion || h.count > nl::kMaxLights || n < sizeof h + h.count * sizeof(nl::Light)) {
        g_bad++; WARN_ONCE("nightrec", "night lights: record with unexpected layout (version %u, %u lights, %u bytes)", h.version, h.count, n); return; }
    const uint32_t cap = (uint32_t)std::clamp(g_v.nightLights, 0, (int)nl::kMaxLights);
    g_count = std::min(h.count, cap);
    if (g_count) memcpy(g_lights, p + sizeof h, g_count * sizeof(nl::Light));
    g_recs++; g_lastRecFrame = g_frame;
    if (g_v.nightProbe && g_recs <= 20) Log("night lights: record %u, %u lights (%u kept), first %s at %.0f %.0f %.0f intensity %.2f", h.update, h.count, g_count,
                                         g_count && g_lights[0].kind ? "beam" : "flare", g_count ? g_lights[0].x : 0.f, g_count ? g_lights[0].y : 0.f, g_count ? g_lights[0].z : 0.f, g_count ? g_lights[0].intensity : 0.f);
}
// prepareDraw, every draw while lights are live: the collect pass' depth and view-projection of this frame (the first collect draw)
static void noteDraw(const std::string& psName) {
    if (!g_count || g_depthFrame == g_frame || !RT[1] || !DS) return;
    auto it = g_collectPs.find(curPS);
    if (it == g_collectPs.end()) {
        auto ends = [&](const char* s) { const size_t k = strlen(s); return psName.size() >= k && psName.compare(psName.size() - k, k, s) == 0; };
        it = g_collectPs.emplace(curPS, ends("6T3.pso") || ends("6F3.pso")).first;
    }
    if (!it->second) return;
    SurfRef sd{}; Res* rd = surfRes(DS, &sd);
    if (!rd || !rd->srv || rd->samples > 1) { g_noDepth++; WARN_ONCE("nightdepth", "night lights: the collect pass depth has no view (MSAA or format): no night lights drawn"); return; }
    static bool tried = false; if (g_vsRegs.empty() && !tried) { tried = true; loadVsRegs(); }
    auto vs = g_shaders.find(curVS); if (vs == g_shaders.end()) return;
    auto rg = g_vsRegs.find(vs->second.name); if (rg == g_vsRegs.end() || rg->second.vp < 0 || rg->second.vp > 252) return;
    memcpy(g_vp, VSC[rg->second.vp], sizeof g_vp);
    g_depthRes = sd.res; g_depthFrame = g_frame;
}
// 4 x 4 inverse (rows); false if singular
static bool invert(const double m[4][4], double o[4][4]) {
    double a[4][8];
    for (int i = 0; i < 4; i++) for (int j = 0; j < 8; j++) a[i][j] = j < 4 ? m[i][j] : (j - 4 == i ? 1. : 0.);
    for (int c = 0; c < 4; c++) {
        int p = c; for (int r = c + 1; r < 4; r++) if (fabs(a[r][c]) > fabs(a[p][c])) p = r;
        if (fabs(a[p][c]) < 1e-12) return false;
        if (p != c) for (int j = 0; j < 8; j++) std::swap(a[p][j], a[c][j]);
        const double d = a[c][c]; for (int j = 0; j < 8; j++) a[c][j] /= d;
        for (int r = 0; r < 4; r++) if (r != c) { const double f = a[r][c]; if (f != 0.) for (int j = 0; j < 8; j++) a[r][j] -= f * a[c][j]; }
    }
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) o[i][j] = a[i][j + 4];
    return true;
}
// the camera (where clip x = y = w = 0) and the inverse for places relative to it, in double: rows 0..2 then do not depend on z, row 3 is 1 / depth
static bool cameraInverse(const float m[4][4], double eye[3], float o[4][4]) {
    const int R[3] = {0, 1, 3}; double a[3][4];
    for (int i = 0; i < 3; i++) for (int j = 0; j < 4; j++) a[i][j] = j < 3 ? m[R[i]][j] : -(double)m[R[i]][3];
    auto det = [&](int x, int y, int z) { return a[0][x] * (a[1][y] * a[2][z] - a[1][z] * a[2][y]) - a[0][y] * (a[1][x] * a[2][z] - a[1][z] * a[2][x]) + a[0][z] * (a[1][x] * a[2][y] - a[1][y] * a[2][x]); };
    const double d = det(0, 1, 2); if (fabs(d) < 1e-9) return false;
    eye[0] = det(3, 1, 2) / d; eye[1] = det(0, 3, 2) / d; eye[2] = det(0, 1, 3) / d;
    double r[4][4], q[4][4];
    for (int i = 0; i < 4; i++) { for (int j = 0; j < 3; j++) r[i][j] = m[i][j]; r[i][3] = i == 2 ? m[2][0] * eye[0] + m[2][1] * eye[1] + m[2][2] * eye[2] + m[2][3] : 0.; }
    if (!invert(r, q)) return false;
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) o[i][j] = (float)q[i][j];
    return true;
}
static bool ready() {
    if (g_failed) return false;
    if (!g_ps && FAILED(dev->CreatePixelShader(g_psNightLight, sizeof g_psNightLight, nullptr, &g_ps))) { g_failed = true; Log("night lights: pixel shader not created: off"); return false; }
    if (!g_cb) { D3D11_BUFFER_DESC d{(UINT)(16 * (4 + 1 + 1 + 3 * nl::kMaxLights)), D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0};
                 if (FAILED(dev->CreateBuffer(&d, nullptr, &g_cb))) { g_failed = true; return false; } }
    if (!g_rgb) {
        D3D11_BLEND_DESC desc{};
        desc.RenderTarget[0] = {FALSE, D3D11_BLEND_ONE, D3D11_BLEND_ZERO, D3D11_BLEND_OP_ADD, D3D11_BLEND_ONE, D3D11_BLEND_ZERO, D3D11_BLEND_OP_ADD, 7};
        if (FAILED(dev->CreateBlendState(&desc, &g_rgb))) { g_failed = true; return false; }
    }
    return true;
}
// the picture under the lights, to read while the target is written
static bool copyPicture(bool srgb) {
    SurfRef s{}; Res* r = surfRes(RT[0], &s);
    if (!r || !r->tex || r->samples > 1 || r->type == RT_CUBE || r->type == RT_VOLUME) { WARN_ONCE("nightpic", "night lights: the target is not a plain 2D texture: no night lights drawn"); return false; }
    D3D11_TEXTURE2D_DESC d; static_cast<ID3D11Texture2D*>(r->tex.Get())->GetDesc(&d);
    const UINT w = std::max(1u, d.Width >> s.level), h = std::max(1u, d.Height >> s.level);
    srgb = srgb && r->fm.srgb != DXGI_FORMAT_UNKNOWN;
    if (!g_picSrv || g_picDesc.Width != w || g_picDesc.Height != h || g_picDesc.Format != d.Format || g_picSrgb != srgb) {
        g_pic.Reset(); g_picSrv.Reset();
        D3D11_TEXTURE2D_DESC t{w, h, 1, 1, d.Format, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE, 0, 0};
        D3D11_SHADER_RESOURCE_VIEW_DESC v{}; v.Format = srgb ? r->fm.srgb : r->fm.lin; v.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; v.Texture2D.MipLevels = 1;
        if (FAILED(dev->CreateTexture2D(&t, nullptr, &g_pic)) || FAILED(dev->CreateShaderResourceView(g_pic.Get(), &v, &g_picSrv))) { g_failed = true; Log("night lights: copy of the target not created: off"); return false; }
        g_picDesc = t; g_picSrgb = srgb;
        Log("night lights: reads a copy of the target, %ux%u format %u view %u", w, h, (unsigned)d.Format, (unsigned)v.Format);
    }
    ctx->CopySubresourceRegion(g_pic.Get(), 0, 0, 0, 0, r->tex.Get(), D3D11CalcSubresource(s.level, s.face, r->levels), nullptr);
    return true;
}
static bool wanted() { return g_v.nightLights > 0 && g_count > 0 && g_frame - g_lastRecFrame < 600; }   // no record for ~10 s (pause, menu): stale
static void draw() {
    pending = false;
    if (!wanted()) return;
    if (g_depthFrame != g_frame) { g_noDepth++; if (g_v.nightProbe && g_noDepth < 5) Log("night lights: frame %u has no collect-pass depth: skipped", g_frame); return; }
    Res* rd = res(g_depthRes);
    auto* dst = rtvOf(RT[0], g_tm.srgb != 0);
    // in D3D11 pixels, as sunpost::draw: g_tm has the size the game knows, larger under a render scale (FSR 2, DLSS, scale=); check: tools/checks/sun_post.py
    const UINT w = (UINT)lroundf(g_tm.w * g_vsx), h = (UINT)lroundf(g_tm.h * g_vsy);
    if (!rd || !rd->srv || !dst || !w || !h || !ready()) return;
    float inv[4][4]; double eye[3];
    if (!cameraInverse(g_vp, eye, inv)) { WARN_ONCE("nightinv", "night lights: view-projection not invertible: skipped"); return; }
    struct CB { float inv[4][4]; float eye[4]; float params[4]; float pos[nl::kMaxLights][4], col[nl::kMaxLights][4], dir[nl::kMaxLights][4]; } cb{};
    memcpy(cb.inv, inv, sizeof inv);
    const float farW = inv[3][2] + inv[3][3];   // 1 / far, on the axis
    const float farD = farW > 1e-6f ? sqrtf(inv[0][3] * inv[0][3] + inv[1][3] * inv[1][3] + inv[2][3] * inv[2][3]) / farW : 60000.f;
    cb.eye[0] = (float)eye[0]; cb.eye[1] = (float)eye[1]; cb.eye[2] = (float)eye[2]; cb.eye[3] = std::clamp(farD, 1000.f, 60000.f);
    const uint32_t n = std::min<uint32_t>(g_count, (uint32_t)std::clamp(g_v.nightLights, 0, (int)nl::kMaxLights));
    cb.params[0] = (float)n; cb.params[1] = (float)std::clamp(g_v.nightSteps, 4, 32); cb.params[2] = g_v.nightBeam / 100.f; cb.params[3] = g_tm.srgb ? 1.f : 0.f;
    const float exposure = nl::flareExposure(g_lights, n);
    for (uint32_t i = 0; i < n; i++) {
        const nl::Light& l = g_lights[i];
        cb.pos[i][0] = (float)(l.x - eye[0]); cb.pos[i][1] = (float)(l.y - eye[1]); cb.pos[i][2] = (float)(l.z - eye[2]); cb.pos[i][3] = l.kind ? std::max(l.length, 1.f) : std::max(l.radius, 1.f);
        cb.col[i][0] = l.r; cb.col[i][1] = l.g; cb.col[i][2] = l.b; cb.col[i][3] = std::clamp(l.intensity, 0.f, 2.f) * (l.kind ? 1.f : exposure);
        cb.dir[i][0] = l.dx; cb.dir[i][1] = l.dy; cb.dir[i][2] = l.dz; cb.dir[i][3] = l.kind ? std::clamp(l.cosHalf, 0.5f, 0.99999f) : 0.f;
    }
    if (!copyPicture(g_tm.srgb != 0)) return;
    D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(g_cb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) return;
    memcpy(ms.pData, &cb, sizeof cb); ctx->Unmap(g_cb.Get(), 0);
    const float blit[12] = {0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0};
    ctx->UpdateSubresource(cbBlit.Get(), 0, nullptr, blit, 0, 0);
    D3D11_VIEWPORT vp{0, 0, float(w), float(h), 0, 1};
    D3D11_RECT sc{0, 0, (LONG)w, (LONG)h};   // the game's scissor of the moment must not crop the pass
    ctx->RSSetViewports(1, &vp); ctx->RSSetScissorRects(1, &sc); ctx->RSSetState(rsBlit.Get());
    ctx->OMSetDepthStencilState(dsOff.Get(), 0);
    ctx->OMSetBlendState(g_rgb.Get(), nullptr, ~0u);
    ctx->OMSetRenderTargets(1, &dst, nullptr);
    ctx->IASetInputLayout(nullptr); ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ctx->VSSetShader(blitVS.Get(), nullptr, 0); ctx->VSSetConstantBuffers(0, 1, cbBlit.GetAddressOf());
    ctx->PSSetShader(g_ps.Get(), nullptr, 0); ctx->PSSetConstantBuffers(0, 1, g_cb.GetAddressOf());
    ID3D11ShaderResourceView* srv[2] = {rd->srv.Get(), g_picSrv.Get()}; ctx->PSSetShaderResources(0, 2, srv);
    ctx->PSSetSamplers(0, 1, sampPoint.GetAddressOf());
    if (audit::frames) audit::rows[audit::view].draw(3, 1);
    ctx->Draw(3, 0);
    unbindInputs();
    invalidateBinds();
    g_drawn++;
    if (g_v.nightProbe && g_drawn <= 5) Log("night lights: pass %u, frame %u, %u lights, %ux%u srgb %d, depth res %u (%ux%u), eye %.0f %.0f %.0f far %.0f", g_drawn, g_frame, n, w, h, (int)g_tm.srgb, g_depthRes, rd->w11, rd->h11, eye[0], eye[1], eye[2], farD);
}
static void summary() { if (g_recs || g_bad) Log("night lights: %u records (%u bad), %u passes drawn, %u frames without collect depth", g_recs, g_bad, g_drawn, g_noDepth); }
}  // namespace nightl
