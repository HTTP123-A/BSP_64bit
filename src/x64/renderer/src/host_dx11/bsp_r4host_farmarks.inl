// bsp_r4host_farmarks.inl - flak bursts and far planes that stay visible (max_altitude2, 25.12.2026). Included by bsp_r4host.cpp after the flags.
// In: OP_FAR_MARKS (far_marks_packet.h) from the module "aa_aids" (clean/own/menu/aids/aa_aids.cpp), once per picture.
// Out: ONE instanced draw (30 vertices a disc, no vertex buffer, no texture) right after the first world draw of the main view whose view-projection is
// known. A plane's disc is solid, a burst's is blended into the sky that stands there already. Depth test and depth write: an island in front hides the disc, a cloud or smoke in front is drawn over it like over the plane itself, and
// the order of the world's draws does not matter. In the temporal modes the disc is part of the opaque picture and has a depth, so it gets the camera's
// motion vectors like everything else. MSAA smooths the edge of the polygon.
// Key ([v], the renderer's option string): far_marks=0 (no capability bit: nothing is sent, nothing drawn). Precompiled shaders: far_marks.hlsl.
#include "far_marks_packet.h"
#include "far_marks_vs.h"   // g_vsFarMarks (renderer/build.py from far_marks.hlsl; kept in the tree for builds without fxc)
#include "far_marks_ps.h"   // g_psFarMarks
namespace farmarksh {
constexpr UINT kVerts = 30;                                                  // far_marks.hlsl kSides * 3
constexpr uint32_t kStale = 3;                                               // frames after the last packet that it still counts
static std::vector<farmk::Mark> g_marks; static uint32_t g_listFrame = ~0u, g_drawFrame = ~0u, g_draws = 0, g_bad = 0, g_most = 0, g_noView = 0, g_seenFrame = ~0u; static uint64_t g_drawn = 0;
static bool g_tried = false, g_ok = false, g_haveLight = false; static uint32_t g_rt = 0, g_ds = 0;
struct Cb { float vp[4][4], eye[4], fogA[4], fogB[4], fogSky[4], skyDir[4][4], amb[6][4], hdr[4], fix[4]; };
static_assert(sizeof(Cb) == 320, "cbFarMarks");
static Cb g_c;
static ComPtr<ID3D11VertexShader> g_vs; static ComPtr<ID3D11PixelShader> g_ps; static ComPtr<ID3D11Buffer> g_cb, g_buf; static ComPtr<ID3D11ShaderResourceView> g_srv;
static ComPtr<ID3D11RasterizerState> g_rs; static ComPtr<ID3D11BlendState> g_bs; static ComPtr<ID3D11DepthStencilState> g_dss;

static uint32_t caps() {
    const bool can = dev && dev->GetFeatureLevel() >= D3D_FEATURE_LEVEL_11_0;   // structured buffer in the VS
    Log("far marks: %s", !g_v.farMarks ? "off ([v] far_marks=0)" : !can ? "off (device below feature level 11_0)" : "on");
    return g_v.farMarks && can ? farmk::kHostCapFarMarks : 0u;
}
static void onRecord(const Rec* r) {
    const uint32_t n = r->size - (uint32_t)sizeof(Rec); const uint8_t* p = (const uint8_t*)(r + 1);
    farmk::Head h; if (n < sizeof h) { g_bad++; return; } memcpy(&h, p, sizeof h);
    if (h.version != farmk::kVersion || h.count > farmk::kMaxMarks || n < sizeof h + h.count * sizeof(farmk::Mark)) {
        g_bad++; WARN_ONCE("farmarksrec", "far marks: packet with unexpected layout (version %u, %u marks, %u bytes)", h.version, h.count, n); return; }
    g_marks.clear();
    for (uint32_t i = 0; i < h.count; i++) {
        farmk::Mark m; memcpy(&m, p + sizeof h + i * sizeof m, sizeof m);
        if (std::isfinite(m.x + m.y + m.z + m.size + m.least + m.behind + m.share)) g_marks.push_back(m); else g_bad++;
    }
    g_listFrame = g_frame;
}
static bool init() {
    if (g_tried) return g_ok;
    g_tried = true;
    D3D11_BUFFER_DESC cd{sizeof(Cb), D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0};
    D3D11_BUFFER_DESC bd{farmk::kMaxMarks * (UINT)sizeof(farmk::Mark), D3D11_USAGE_DYNAMIC, D3D11_BIND_SHADER_RESOURCE, D3D11_CPU_ACCESS_WRITE, D3D11_RESOURCE_MISC_BUFFER_STRUCTURED, sizeof(farmk::Mark)};
    D3D11_RASTERIZER_DESC rd{}; rd.FillMode = D3D11_FILL_SOLID; rd.CullMode = D3D11_CULL_NONE; rd.DepthClipEnable = TRUE; rd.MultisampleEnable = TRUE;
    D3D11_BLEND_DESC bl{}; bl.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED | D3D11_COLOR_WRITE_ENABLE_GREEN | D3D11_COLOR_WRITE_ENABLE_BLUE;
    bl.RenderTarget[0].BlendEnable = TRUE; bl.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA; bl.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA; bl.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    bl.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE; bl.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO; bl.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    D3D11_DEPTH_STENCIL_DESC dd{}; dd.DepthEnable = TRUE; dd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL; dd.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    if (FAILED(dev->CreateVertexShader(g_vsFarMarks, sizeof g_vsFarMarks, nullptr, &g_vs)) || FAILED(dev->CreatePixelShader(g_psFarMarks, sizeof g_psFarMarks, nullptr, &g_ps))
        || FAILED(dev->CreateBuffer(&cd, nullptr, &g_cb)) || FAILED(dev->CreateBuffer(&bd, nullptr, &g_buf)) || FAILED(dev->CreateShaderResourceView(g_buf.Get(), nullptr, &g_srv))
        || FAILED(dev->CreateRasterizerState(&rd, &g_rs)) || FAILED(dev->CreateBlendState(&bl, &g_bs)) || FAILED(dev->CreateDepthStencilState(&dd, &g_dss))) {
        Log("BSPCHECK far_marks FAIL: the draw could not be made (shaders / buffers): bursts and far planes keep their own size"); return false; }
    return g_ok = true;
}
// prepareDraw: the first world draw of the main view (its own target, full size) gives the camera; its light and fog registers when it is one of the
// shaders that have them (flagsh::roleOf 1), else those of the last picture that had one
static void onDraw(Shader& vs, Shader& ps) {
    if (g_drawFrame == g_frame || g_marks.empty() || g_frame - g_listFrame > kStale || ps.pass != P_WORLD || RT[1] || !DS) return;
    Res* rt = surfRes(RT[0]);
    if (!rt || rt->w != g_bbW || rt->h != g_bbH || VP.Width != (float)g_bbW || VP.Height != (float)g_bbH) return;
    static bool tried = false; if (g_vsRegs.empty() && !tried) { tried = true; loadVsRegs(); }
    auto rg = g_vsRegs.find(vs.name);
    if (rg == g_vsRegs.end() || rg->second.vp < 0 || rg->second.vp > 252 || camRelativeVs(vs.name)) return;
    memcpy(g_c.vp, VSC[rg->second.vp], sizeof g_c.vp); memcpy(g_c.eye, VSC[6], 12);
    if (flagsh::roleOf(vs) == 1) {
        memcpy(g_c.fogA, VSC[35], 16); memcpy(g_c.fogB, VSC[36], 16); memcpy(g_c.fogSky, VSC[37], 16);
        for (int i = 0; i < 4; i++) memcpy(g_c.skyDir[i], VSC[38 + i], 16);
        for (int i = 0; i < 6; i++) memcpy(g_c.amb[i], VSC[46 + i], 16);
        memcpy(g_c.hdr, PSC[34], 16); g_haveLight = true;
    }
    g_rt = RT[0]; g_ds = DS; g_drawFrame = g_frame; pending = true;
}
static void draw() {
    pending = false;
    if (RT[0] != g_rt || DS != g_ds || !init()) { g_noView++; return; }
    const UINT n = (UINT)std::min<size_t>(g_marks.size(), farmk::kMaxMarks);
    D3D11_MAPPED_SUBRESOURCE ms;
    if (FAILED(ctx->Map(g_buf.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) return;
    memcpy(ms.pData, g_marks.data(), n * sizeof(farmk::Mark)); ctx->Unmap(g_buf.Get(), 0);
    const float vh = VP.Height * g_vsy, vw = VP.Width * g_vsx;
    g_c.fix[0] = 1.f / vw; g_c.fix[1] = -1.f / vh; g_c.fix[2] = g_haveLight ? 1.f : 0.f; g_c.fix[3] = vw / vh;
    if (FAILED(ctx->Map(g_cb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) return;
    memcpy(ms.pData, &g_c, sizeof g_c); ctx->Unmap(g_cb.Get(), 0);
    GpuSection gs(PG_WORLD);
    ctx->IASetInputLayout(nullptr); ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    thin::unbindGs(); ctx->VSSetShader(g_vs.Get(), nullptr, 0); ctx->PSSetShader(g_ps.Get(), nullptr, 0);
    ctx->VSSetConstantBuffers(0, 1, g_cb.GetAddressOf()); ctx->VSSetShaderResources(0, 1, g_srv.GetAddressOf());
    ctx->OMSetBlendState(g_bs.Get(), nullptr, 0xFFFFFFFF); ctx->OMSetDepthStencilState(g_dss.Get(), 0); ctx->RSSetState(g_rs.Get());
    ctx->DrawInstanced(kVerts, n, 0, 0);
    ID3D11ShaderResourceView* none = nullptr; ctx->VSSetShaderResources(0, 1, &none);
    invalidateBinds();   // the next game draw binds all its own state again
    g_draws++; g_drawn += n; g_most = std::max(g_most, n);
    if (g_draws == 1) Log("far marks: first draw, frame %u: %u discs, eye %.0f %.0f %.0f, light %d hdr %.2f, target %u x %u", g_frame, n, g_c.eye[0], g_c.eye[1], g_c.eye[2], g_haveLight, g_c.hdr[1], (unsigned)vw, (unsigned)vh);
}
static void summary() { if (g_draws || g_bad) Log("far marks: %u draws, %.1f discs each (most %u), %u bad records, %u skipped (target changed)", g_draws, g_draws ? (double)g_drawn / g_draws : 0.0, g_most, g_bad, g_noView); }
}   // namespace farmarksh
