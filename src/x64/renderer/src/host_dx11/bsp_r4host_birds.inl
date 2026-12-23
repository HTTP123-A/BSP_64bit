// bsp_r4host_birds.inl - island life in the renderer (J8 of docs/proposals/visual_realism_1222.md, 22/12). Included by bsp_r4host.cpp before namespace v5.
// In: OP_ISLAND_LIFE (island_life_packet.h) from the module "island_life" (clean/own/fx/birds.cpp), once per picture.
//   - the wind and the game clock: cbFix.g_life of every VS (life(), written with g_fix / g_clip); the patched foliage shaders
//     (renderer/shaders/island_life: 3D palms + their shadows, billboard bushes + their shadows) sway with it. No fresh packet / calm: 0 = stock picture.
//   - the birds: ONE instanced draw (51 vertices from the shader's own table x the birds, no vertex buffer, no texture) right after the first sea draw
//     of the frame into a full-size target (main view), with the sea draw's view-projection, the game's depth compare, opaque. Cost: 256 birds x 51
//     vertices = 13 k vertices + a few thousand pixels: < 0.05 ms on a GTX 1650, ~0.01 ms on an RTX 3080 (estimate; gpuprof charges it to "world").
// Keys ([v], the renderer's option string): island_wind=0 (no sway even if sent), island_birds=0 (never drawn). The capability bits tell the module
// what to send: kHostCapIslandLife when either is on, kHostCapBirds only when birds are on, the sea is the V5 one (the draw hangs on the sea draw)
// and the device has feature level 11_0 (structured buffer in the VS) - the same test on Windows and on Linux (DXVK reports the Vulkan device's level).
#include "island_life_packet.h"
#include "island/birds_vs.h"   // g_vsBirds: VS_Birds of island/birds.hlsl (renderer/build.py)
#include "island/birds_ps.h"   // g_psBirds: PS_Birds
namespace islandh {
constexpr uint32_t kStale = 120;          // frames after the last packet that it still counts
constexpr float kFarthest = 3000.f;       // birds farther from the eye are not drawn (sub-pixel)
constexpr UINT kMeshVerts = 51;           // island/birds.hlsl kVerts
static island::Head g_head{}; static std::vector<island::Bird> g_birds;
static uint32_t g_listFrame = 0, g_lists = 0, g_bad = 0, g_draws = 0, g_drawFrame = ~0u, g_mostDrawn = 0, g_notDrawn = 0; static uint64_t g_drawn = 0;
static bool g_have = false, g_tried = false, g_ok = false, g_pending = false; static uint32_t g_rt = 0, g_ds = 0, g_wrongTarget = 0;
static float g_vp[16], g_eye[3], g_sun[3], g_sunCol[3], g_haze[3];
static ComPtr<ID3D11VertexShader> g_vs; static ComPtr<ID3D11PixelShader> g_ps; static ComPtr<ID3D11Buffer> g_cb, g_buf; static ComPtr<ID3D11ShaderResourceView> g_srv;
static ComPtr<ID3D11RasterizerState> g_rs; static ComPtr<ID3D11BlendState> g_bs; static ComPtr<ID3D11DepthStencilState> g_dss[9];
struct Cb { float vp[4][4], eye[4], sun[4], sunCol[4], haze[4], fix[4]; };
static_assert(sizeof(Cb) == 144, "cbBirds");

static bool deviceCan() { return dev && dev->GetFeatureLevel() >= D3D_FEATURE_LEVEL_11_0; }
static uint32_t caps() {
    uint32_t c = 0;
    if (g_v.islandWind || g_v.islandBirds) c |= island::kHostCapIslandLife;
    if (g_v.islandBirds && g_v.oceanV5 && deviceCan()) c |= island::kHostCapBirds;
    static bool told = false;
    if (!told) { told = true; Log("island life: wind for the foliage %s, birds %s", g_v.islandWind ? "on" : "off ([v] island_wind=0)",
        !g_v.islandBirds ? "off ([v] island_birds=0)" : !g_v.oceanV5 ? "off (they are drawn after the V5 sea: ocean_v5=0)" : !deviceCan() ? "off (device below feature level 11_0)" : "on"); }
    return c;
}
static bool fresh() { return g_have && g_frame - g_listFrame <= kStale; }

static void onRecord(const Rec* r) {
    const uint32_t n = r->size - (uint32_t)sizeof(Rec);
    const uint8_t* p = (const uint8_t*)(r + 1);
    if (n < sizeof(island::Head)) { g_bad++; return; }
    island::Head h; memcpy(&h, p, sizeof h);
    if (h.version != island::kVersion || h.count > island::kMaxBirds || n < sizeof h + h.count * sizeof(island::Bird)) {
        g_bad++; WARN_ONCE("islandrec", "island life: packet with unexpected layout (version %u, %u birds, %u bytes)", h.version, h.count, n); return; }
    g_head = h; g_birds.resize(h.count);
    if (h.count) memcpy(g_birds.data(), p + sizeof h, h.count * sizeof(island::Bird));
    g_listFrame = g_frame; g_have = true;
    if (g_lists++ == 0) Log("island life: first packet, frame %u: wind %.1f %.1f m/s, flags %u, %u birds, game time %.1f s", g_frame, h.windX, h.windZ, h.flags, h.count, h.time);
}
// cbFix.g_life of the VS: x = game seconds (mod 1 h), y z = wind (m/s), w = colour variation; all 0 without a fresh packet or with island_wind=0
static void life(float out[4]) {
    out[0] = out[1] = out[2] = out[3] = 0.f;
    if (!g_v.islandWind || !fresh()) return;
    if (g_head.flags & island::kWind) { out[0] = (float)fmod((double)g_head.time, 3600.0); out[1] = g_head.windX; out[2] = g_head.windZ; }
    if (g_head.flags & island::kColour) out[3] = 1.f;
    for (int i = 0; i < 4; i++) if (!std::isfinite(out[i])) out[0] = out[1] = out[2] = out[3] = 0.f;
}
static bool init() {
    if (g_tried) return g_ok;
    g_tried = true;
    D3D11_BUFFER_DESC cd{sizeof(Cb), D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0};
    D3D11_BUFFER_DESC bd{island::kMaxBirds * (UINT)sizeof(island::Bird), D3D11_USAGE_DYNAMIC, D3D11_BIND_SHADER_RESOURCE, D3D11_CPU_ACCESS_WRITE, D3D11_RESOURCE_MISC_BUFFER_STRUCTURED, sizeof(island::Bird)};
    D3D11_RASTERIZER_DESC rd{}; rd.FillMode = D3D11_FILL_SOLID; rd.CullMode = D3D11_CULL_NONE; rd.DepthClipEnable = TRUE; rd.MultisampleEnable = TRUE;
    D3D11_BLEND_DESC bl{}; bl.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    if (!deviceCan() || FAILED(dev->CreateVertexShader(g_vsBirds, sizeof g_vsBirds, nullptr, &g_vs)) || FAILED(dev->CreatePixelShader(g_psBirds, sizeof g_psBirds, nullptr, &g_ps))
        || FAILED(dev->CreateBuffer(&cd, nullptr, &g_cb)) || FAILED(dev->CreateBuffer(&bd, nullptr, &g_buf)) || FAILED(dev->CreateShaderResourceView(g_buf.Get(), nullptr, &g_srv))
        || FAILED(dev->CreateRasterizerState(&rd, &g_rs)) || FAILED(dev->CreateBlendState(&bl, &g_bs))) {
        Log("island life: the bird draw could not be made (shaders / buffers): no birds"); return false; }
    g_ok = true; Log("island life: bird draw ready (%u vertices a bird, at most %u birds, one draw)", kMeshVerts, island::kMaxBirds);
    return true;
}
// v5::beforeDraw: the sea draw of the main view is about to run; remember its camera, draw the birds after it (afterOcean)
static void noteOcean(const float eye[3], const float* vp) {
    if (!g_v.islandBirds || !fresh() || !(g_head.flags & island::kBirds) || g_birds.empty() || g_drawFrame == g_frame || !vp) return;
    Res* r = surfRes(RT[0]);
    if (!r || r->w < 640 || r->h < 360) return;                                  // a reflection / small target: not the main view
    memcpy(g_vp, vp, sizeof g_vp); memcpy(g_eye, eye, sizeof g_eye);
    float L[3] = {PSC[52][0], PSC[52][1], PSC[52][2]}; const float n = sqrtf(L[0] * L[0] + L[1] * L[1] + L[2] * L[2]);
    if (n > 1e-4f) { g_sun[0] = L[0] / n; g_sun[1] = L[1] / n; g_sun[2] = L[2] / n; } else { g_sun[0] = 0.f; g_sun[1] = 0.6f; g_sun[2] = 0.8f; }
    memcpy(g_sunCol, PSC[44], 12); memcpy(g_haze, PSC[37], 12);
    g_rt = RT[0]; g_ds = DS; g_pending = true; g_drawFrame = g_frame;
}
static void afterOcean() {
    if (!g_pending) return;
    g_pending = false;
    if (RT[0] != g_rt || DS != g_ds) { g_wrongTarget++; return; }   // the sea draw did not run through afterDraw: not into another target
    if (!init()) return;
    // the birds near enough to be seen, in the order sent
    D3D11_MAPPED_SUBRESOURCE ms; UINT n = 0;
    if (FAILED(ctx->Map(g_buf.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) return;
    island::Bird* to = (island::Bird*)ms.pData;
    for (const island::Bird& b : g_birds) {
        const float dx = b.x - g_eye[0], dy = b.y - g_eye[1], dz = b.z - g_eye[2];
        if (n < island::kMaxBirds && dx * dx + dy * dy + dz * dz < kFarthest * kFarthest && std::isfinite(b.x + b.y + b.z + b.yaw + b.flap + b.bank + b.span)) to[n++] = b;
    }
    ctx->Unmap(g_buf.Get(), 0);
    if (!n) { g_notDrawn++; return; }
    Cb c{};
    memcpy(c.vp, g_vp, sizeof c.vp);
    c.eye[0] = g_eye[0]; c.eye[1] = g_eye[1]; c.eye[2] = g_eye[2]; c.eye[3] = 1.5f;                       // a bird is at least 1.5 pixels wide
    const float vh = VP.Height * g_vsy, vw = VP.Width * g_vsx;
    c.sun[0] = g_sun[0]; c.sun[1] = g_sun[1]; c.sun[2] = g_sun[2]; c.sun[3] = vh > 0 ? 2.f / vh : 0.f;
    memcpy(c.sunCol, g_sunCol, 12); memcpy(c.haze, g_haze, 12); c.haze[3] = 1.f / 8000.f;
    c.fix[0] = vw > 0 ? 1.f / vw : 0.f; c.fix[1] = vh > 0 ? -1.f / vh : 0.f; c.fix[2] = 0.35f;
    if (FAILED(ctx->Map(g_cb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) return;
    memcpy(ms.pData, &c, sizeof c); ctx->Unmap(g_cb.Get(), 0);
    const UINT zf = std::clamp<UINT>(RS[D3DRS_ZFUNC] ? RS[D3DRS_ZFUNC] : 4u, 1u, 8u);               // D3DCMP_* = D3D11_COMPARISON_* (1 never .. 8 always)
    if (!g_dss[zf]) { D3D11_DEPTH_STENCIL_DESC d{}; d.DepthEnable = TRUE; d.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL; d.DepthFunc = (D3D11_COMPARISON_FUNC)zf; dev->CreateDepthStencilState(&d, &g_dss[zf]); }
    GpuSection gs(PG_WORLD);
    ctx->IASetInputLayout(nullptr); ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ctx->VSSetShader(g_vs.Get(), nullptr, 0); ctx->PSSetShader(g_ps.Get(), nullptr, 0);
    ctx->VSSetConstantBuffers(0, 1, g_cb.GetAddressOf()); ctx->PSSetConstantBuffers(0, 1, g_cb.GetAddressOf());
    ctx->VSSetShaderResources(0, 1, g_srv.GetAddressOf());
    ctx->OMSetBlendState(g_bs.Get(), nullptr, 0xFFFFFFFF); ctx->OMSetDepthStencilState(g_dss[zf].Get(), 0); ctx->RSSetState(g_rs.Get());
    ctx->DrawInstanced(kMeshVerts, n, 0, 0);
    ID3D11ShaderResourceView* none = nullptr; ctx->VSSetShaderResources(0, 1, &none);
    invalidateBinds();   // the next game draw binds all its own state again
    g_draws++; g_drawn += n; g_mostDrawn = std::max(g_mostDrawn, n);
    if (g_draws <= 2) Log("island life: bird draw %u frame %u: %u of %zu birds, eye %.0f %.0f %.0f, depth compare %u", g_draws, g_frame, n, g_birds.size(), g_eye[0], g_eye[1], g_eye[2], zf);
}
static void summary() {
    if (g_lists || g_draws) Log("island life: %u packets (%u refused), %u bird draws, %.1f birds each (most %u), %u frames with none near, %u skipped (target changed)", g_lists, g_bad, g_draws,
                                g_draws ? (double)g_drawn / g_draws : 0.0, g_mostDrawn, g_notDrawn, g_wrongTarget);
}
}   // namespace islandh
