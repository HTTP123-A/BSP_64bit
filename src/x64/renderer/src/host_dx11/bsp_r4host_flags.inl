// bsp_r4host_flags.inl - GPU flags (vflag 22/12). Included by bsp_r4host.cpp before routeRecInner (after ui_layer.inl: r4ui::readAll).
// In: OP_FLAG_INST / OP_FLAG_TEX (flag_packet.h) from the module "flags" (clean\own\fx\flags.cpp, [flags] flags_gpu=1). The module sends them only while
// this host sets flagpk::kHostCapFlags, and then the game draws no flag and runs no cloth of its own.
// Out: right after the main view's sea draw (ocean0/ocean_vertexsampler0 PS, the targets and depth of the world are bound) every flag of the frame is
// drawn with ONE DrawIndexedInstanced per level of detail (near: a grid of flagw::qualityOf, far: one quad), from a static grid; the cloth wave is in
// the vertex shader (flag_wave.h kHlsl). Lighting / fog / HDR encode: the game's flag0F3 formulas with the registers of the frame's last world draw
// (ship/gun/building/textured, VS c6, c15..c18, c35..c52; PS c34). Textures: the game's TGA files (Flag_SelectNationTexture names) resampled into one
// 512 x 256 texture array with mip maps, so far flags do not shimmer. Not drawn: reflection, under water and the shadow passes (the flag is cloth;
// the old flag cast a shadow picture, ~1 % of its ship's).
#include "flag_wave.h"
namespace flagsh {
constexpr UINT kTexW = 512, kTexH = 256, kMips = 10;
static std::vector<flagpk::Inst> g_list; static uint32_t g_listFrame = ~0u;
static float g_snapVs[96][4], g_snapPs34[4]; static uint32_t g_snapFrame = ~0u; static bool g_snapOk = false;
static ComPtr<ID3D11VertexShader> g_vs; static ComPtr<ID3D11PixelShader> g_ps; static ComPtr<ID3D11InputLayout> g_il;
static ComPtr<ID3D11Buffer> g_vb, g_ib, g_cb, g_inst; static ComPtr<ID3D11ShaderResourceView> g_instSrv;
static ComPtr<ID3D11Texture2D> g_tex; static ComPtr<ID3D11ShaderResourceView> g_texSrv; static ComPtr<ID3D11RenderTargetView> g_texRtv;
static ComPtr<ID3D11SamplerState> g_smp; static ComPtr<ID3D11RasterizerState> g_rs; static ComPtr<ID3D11DepthStencilState> g_ds; static ComPtr<ID3D11BlendState> g_bs;
static bool g_ready, g_failed; static uint32_t g_gridQ = 0, g_nearIdx = 0, g_farIdx = 0, g_farBase = 0, g_farStart = 0;
static uint64_t g_recs, g_bad, g_drawsMade, g_instDrawn, g_framesDrawn, g_noSnap, g_late, g_gameFlagDraws, g_frames0; static long long g_ticks; static ULONGLONG g_lastLog;
static uint32_t g_viewTotal, g_viewBase, g_sentTotal, g_sentBase; static bool g_viewKnown;   // the sender's own count (OP_FLAG_VIEW)
static uint64_t g_shown, g_tooFar, g_faded, g_offScreen, g_recsBase, g_lostFrames; static bool g_listDrawn = true;   // since the last line: flags in view that were drawn on the picture, and why others were not
static uint32_t g_drawnFrame = ~0u;   // frame whose flags are drawn (a record after that = it came after the sea draw)
struct Cb { float vp[4][4]; float eye[4], fogA[4], fogB[4], fogSky[4], skyDir[4][4], sunCol[4], sunDir[4], amb[6][4], hdr[4], base[4]; };

// role of a shader for this pass (cached in Shader::flagRole): 1 world VS of the main view (registers to copy), 2 the main view's sea PS (draw after it),
// 3 the game's own flag VS (counted: with flags_gpu=1 there must be none)
static uint8_t roleOf(Shader& s) {
    if (s.flagRole != 255) return s.flagRole;
    const std::string& n = s.name; uint8_t r = 0;
    if (s.stage == 0) {
        for (const char* w : {"ship0", "gun0", "simplebuilding0", "texturedvc0", "airplane0", "textured0"})
            if (!n.compare(0, strlen(w), w) && (n.size() == strlen(w) + 6)) r = 1;   // e.g. ship0F3.vso: variant 0 = RM_NORMAL (main view)
        if (!n.compare(0, 4, "flag")) r = 3;
    } else if (n == "ocean0F3.pso" || n == "ocean0T3.pso" || n == "ocean_vertexsampler0F3.pso" || n == "ocean_vertexsampler0T3.pso") r = 2;
    return s.flagRole = r;
}

static bool decodeTga(const std::vector<uint8_t>& b, std::vector<uint8_t>& out, uint32_t& w, uint32_t& h) {   // BGRA8, top row first (as ui_layer.inl loadTGA)
    if (b.size() < 18) return false; const uint8_t idLen = b[0], type = b[2], bpp = b[16], desc = b[17]; uint16_t W, Hh; memcpy(&W, &b[12], 2); memcpy(&Hh, &b[14], 2);
    if ((type != 2 && type != 10) || (bpp != 24 && bpp != 32) || !W || !Hh) return false;
    w = W; h = Hh; const size_t n = (size_t)w * h, px = bpp / 8; out.assign(n * 4, 0); size_t o = 18 + idLen, i = 0;
    auto put = [&](const uint8_t* s) { out[i * 4] = s[0]; out[i * 4 + 1] = s[1]; out[i * 4 + 2] = s[2]; out[i * 4 + 3] = px == 4 ? s[3] : 255; ++i; };
    if (type == 2) { if (o + n * px > b.size()) return false; for (; i < n;) put(&b[o + i * px]); }
    else while (i < n && o < b.size()) { const uint8_t c = b[o++]; const size_t k = (c & 0x7F) + 1u; if (c & 0x80) { if (o + px > b.size()) break; for (size_t j = 0; j < k && i < n; ++j) put(&b[o]); o += px; } else for (size_t j = 0; j < k && i < n && o + px <= b.size(); ++j, o += px) put(&b[o]); }
    if (!(desc & 0x20)) for (uint32_t y = 0; y < h / 2u; ++y) std::swap_ranges(out.begin() + (size_t)y * w * 4, out.begin() + (size_t)(y + 1) * w * 4, out.begin() + (size_t)(h - 1 - y) * w * 4);
    return true;
}
static void fillSlot(uint32_t slot, const std::vector<uint8_t>& src, uint32_t sw, uint32_t sh) {   // bilinear (box above 2:1) resample into slice `slot`, mips by the GPU
    std::vector<uint8_t> dst((size_t)kTexW * kTexH * 4);
    for (uint32_t y = 0; y < kTexH; ++y) for (uint32_t x = 0; x < kTexW; ++x) {
        const float fx = (x + 0.5f) * sw / kTexW - 0.5f, fy = (y + 0.5f) * sh / kTexH - 0.5f;
        const int x0 = std::clamp((int)std::floor(fx), 0, (int)sw - 1), y0 = std::clamp((int)std::floor(fy), 0, (int)sh - 1);
        const int x1 = std::min(x0 + 1, (int)sw - 1), y1 = std::min(y0 + 1, (int)sh - 1); const float ax = std::clamp(fx - x0, 0.f, 1.f), ay = std::clamp(fy - y0, 0.f, 1.f);
        for (int c = 0; c < 4; ++c) {
            auto S = [&](int xx, int yy) { return (float)src[((size_t)yy * sw + xx) * 4 + c]; };
            const float v = (S(x0, y0) * (1 - ax) + S(x1, y0) * ax) * (1 - ay) + (S(x0, y1) * (1 - ax) + S(x1, y1) * ax) * ay;
            dst[((size_t)y * kTexW + x) * 4 + c] = (uint8_t)std::clamp(v + 0.5f, 0.f, 255.f);
        }
    }
    ctx->UpdateSubresource(g_tex.Get(), D3D11CalcSubresource(0, slot, kMips), nullptr, dst.data(), kTexW * 4, 0);
    ctx->GenerateMips(g_texSrv.Get());
}

static void buildGrid(uint32_t q) {
    const flagw::Quality Q = flagw::qualityOf(q);
    std::vector<float> v; std::vector<uint16_t> ix;
    auto grid = [&](int cols, int rows) {
        const uint32_t base = (uint32_t)v.size() / 2;
        for (int r = 0; r <= rows; ++r) for (int c = 0; c <= cols; ++c) { v.push_back(float(c) / cols); v.push_back(float(r) / rows); }
        for (int r = 0; r < rows; ++r) for (int c = 0; c < cols; ++c) {
            const uint16_t a = uint16_t(r * (cols + 1) + c), b = uint16_t(a + 1), d = uint16_t(a + cols + 1), e = uint16_t(d + 1);
            ix.insert(ix.end(), {a, b, d, b, e, d});
        }
        return base;
    };
    grid(Q.nearCols, Q.nearRows); g_nearIdx = (uint32_t)ix.size();
    g_farStart = (uint32_t)ix.size(); g_farBase = grid(1, 1); g_farIdx = (uint32_t)ix.size() - g_farStart;
    D3D11_BUFFER_DESC bd{(UINT)(v.size() * 4), D3D11_USAGE_IMMUTABLE, D3D11_BIND_VERTEX_BUFFER, 0, 0, 0}; D3D11_SUBRESOURCE_DATA sd{v.data(), 0, 0};
    g_vb.Reset(); g_ib.Reset();
    dev->CreateBuffer(&bd, &sd, &g_vb);
    bd.ByteWidth = (UINT)(ix.size() * 2); bd.BindFlags = D3D11_BIND_INDEX_BUFFER; sd.pSysMem = ix.data(); dev->CreateBuffer(&bd, &sd, &g_ib);
    g_gridQ = q;
    Log("flags: grid quality %u: near %d x %d quads (%u indices), far 1 quad, near up to %.0f m, flags up to %.0f m", q, Q.nearCols, Q.nearRows, g_nearIdx, Q.lodM, Q.cullM);
}

static bool init() {
    if (g_ready || g_failed) return g_ready;
    g_failed = true;
    ComPtr<ID3DBlob> a, b, e;
    if (FAILED(bspCompile(flagw::kHlsl, sizeof flagw::kHlsl - 1, "flags", nullptr, "vs", "vs_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3, &a, &e)) ||
        FAILED(bspCompile(flagw::kHlsl, sizeof flagw::kHlsl - 1, "flags", nullptr, "ps", "ps_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3, &b, &e))) {
#if defined(__linux__)   // L20.10: Linux has no compiler, only the shader cache: a cache without the flag shaders = no GPU flags (the game's stay), not a fault
        Log("flags: GPU flag shaders not in the shader cache (%s): GPU flags unavailable", e ? (const char*)e->GetBufferPointer() : "?"); return false;
#else
        Log("BSPCHECK flags_shader FAIL: %s", e ? (const char*)e->GetBufferPointer() : "?"); return false;
#endif
    }
    if (FAILED(dev->CreateVertexShader(a->GetBufferPointer(), a->GetBufferSize(), nullptr, &g_vs)) || FAILED(dev->CreatePixelShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, &g_ps))) return false;
    const D3D11_INPUT_ELEMENT_DESC ie{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0};
    if (FAILED(dev->CreateInputLayout(&ie, 1, a->GetBufferPointer(), a->GetBufferSize(), &g_il))) return false;
    D3D11_BUFFER_DESC cb{(sizeof(Cb) + 15) & ~15u, D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0};
    if (FAILED(dev->CreateBuffer(&cb, nullptr, &g_cb))) return false;
    D3D11_BUFFER_DESC ib{sizeof(flagpk::Inst) * flagpk::kMaxInst, D3D11_USAGE_DYNAMIC, D3D11_BIND_SHADER_RESOURCE, D3D11_CPU_ACCESS_WRITE, D3D11_RESOURCE_MISC_BUFFER_STRUCTURED, sizeof(flagpk::Inst)};
    if (FAILED(dev->CreateBuffer(&ib, nullptr, &g_inst)) || FAILED(dev->CreateShaderResourceView(g_inst.Get(), nullptr, &g_instSrv))) return false;
    D3D11_TEXTURE2D_DESC td{kTexW, kTexH, kMips, flagpk::kMaxSlots, DXGI_FORMAT_B8G8R8A8_UNORM, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET, 0, D3D11_RESOURCE_MISC_GENERATE_MIPS};
    if (FAILED(dev->CreateTexture2D(&td, nullptr, &g_tex)) || FAILED(dev->CreateShaderResourceView(g_tex.Get(), nullptr, &g_texSrv))) return false;
    { std::vector<uint8_t> grey((size_t)4 * 4 * 4, 200); for (uint32_t s = 0; s < flagpk::kMaxSlots; ++s) fillSlot(s, grey, 4, 4); }   // a slot whose file is missing: plain cloth
    D3D11_SAMPLER_DESC sd{}; sd.Filter = D3D11_FILTER_ANISOTROPIC; sd.MaxAnisotropy = 8; sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP; sd.MaxLOD = D3D11_FLOAT32_MAX;
    if (FAILED(dev->CreateSamplerState(&sd, &g_smp))) return false;
    D3D11_RASTERIZER_DESC rd{}; rd.FillMode = D3D11_FILL_SOLID; rd.CullMode = D3D11_CULL_NONE; rd.DepthClipEnable = TRUE; rd.MultisampleEnable = TRUE; rd.AntialiasedLineEnable = FALSE;
    if (FAILED(dev->CreateRasterizerState(&rd, &g_rs))) return false;
    D3D11_DEPTH_STENCIL_DESC dd{}; dd.DepthEnable = TRUE; dd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL; dd.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    if (FAILED(dev->CreateDepthStencilState(&dd, &g_ds))) return false;
    D3D11_BLEND_DESC bd{}; bd.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    if (FAILED(dev->CreateBlendState(&bd, &g_bs))) return false;
    g_failed = false; g_ready = true; Log("flags: GPU flag pass ready (instanced, cloth wave in the vertex shader, texture array %ux%u x %u)", kTexW, kTexH, flagpk::kMaxSlots);
    return true;
}

static void logLine(bool force) {
    const ULONGLONG now = GetTickCount64();
    if (!g_recs && !g_gameFlagDraws && !g_viewKnown) return;
    if (!force && now - g_lastLog < 10000) return;
    g_lastLog = now; LARGE_INTEGER f; QueryPerformanceFrequency(&f);
    const double frames = std::max<double>(1.0, double(g_frame - g_frames0)); g_frames0 = g_frame;
    Log("flags: per frame %.2f game flag draws (flag* shaders), %.2f GPU flag draws, %.1f flags drawn, host %.3f ms; %llu records, %llu bad, %llu frames without world registers, %llu records after the sea",
        g_gameFlagDraws / frames, g_drawsMade / frames, g_instDrawn / frames, g_ticks * 1000.0 / f.QuadPart / frames, g_recs, g_bad, g_noSnap, g_late);
    Log("BSPCHECK flags_draws_per_frame=%.2f flags_game_draws_per_frame=%.2f", g_drawsMade / frames, g_gameFlagDraws / frames);
    if (g_viewKnown) {   // flaggpu2 24/12: judged by tools/flags/flags_judge.py and hidden_run.ps1
        const uint32_t inView = g_viewTotal - g_viewBase, sent = g_sentTotal - g_sentBase; const flagw::Coverage v = flagw::judgeCoverage(g_shown, inView);
        Log("BSPCHECK flags_coverage %s: %llu of %u flags in view drawn (%.2f, least %.2f); %u records sent, %llu came; not drawn: %llu too far, %llu faded, %llu off the picture; %llu frames with flags but no sea draw",
            v == flagw::Coverage::fail ? "FAIL" : v == flagw::Coverage::ok ? "ok" : "few", (unsigned long long)g_shown, inView, inView ? double(g_shown) / inView : 1.0, flagw::kCoverageRatio, sent,
            (unsigned long long)(g_recs - g_recsBase), (unsigned long long)g_tooFar, (unsigned long long)g_faded, (unsigned long long)g_offScreen, (unsigned long long)g_lostFrames);
        g_viewBase = g_viewTotal; g_sentBase = g_sentTotal; g_recsBase = g_recs; g_shown = g_tooFar = g_faded = g_offScreen = g_lostFrames = 0;
    }
    g_gameFlagDraws = g_drawsMade = g_instDrawn = 0; g_ticks = 0;
}

static void onRecord(const Rec* r) {
    const uint8_t* p = (const uint8_t*)(r + 1); const uint32_t n = r->size - (uint32_t)sizeof(Rec);
    if (r->op == flagpk::OP_FLAG_VIEW) {
        flagpk::View v; if (n < sizeof v) { ++g_bad; return; } memcpy(&v, p, sizeof v);
        if (!g_viewKnown) { g_viewKnown = true; g_viewBase = g_viewTotal = v.inView; g_sentBase = g_sentTotal = v.sent; }
        g_viewTotal = v.inView; g_sentTotal = v.sent;
        logLine(false);                                              // also when no record and no sea draw comes any more
        return;
    }
    if (r->op == flagpk::OP_FLAG_TEX) {
        flagpk::Tex t{}; if (n < sizeof t) { ++g_bad; return; } memcpy(&t, p, sizeof t); t.path[sizeof t.path - 1] = 0;
        if (t.slot >= flagpk::kMaxSlots || !init()) { ++g_bad; return; }
        std::vector<uint8_t> file, px; uint32_t w = 0, h = 0;
        if (r4ui::readAll(t.path, file) && decodeTga(file, px, w, h)) { fillSlot(t.slot, px, w, h); Log("flags: slot %u <- %s (%ux%u)", t.slot, t.path, w, h); }
        else Log("BSPCHECK flags_texture FAIL: slot %u: cannot read %s (plain cloth instead)", t.slot, t.path);
        return;
    }
    if (n % sizeof(flagpk::Inst)) { ++g_bad; return; }
    if (g_listFrame != g_frame) { if (!g_listDrawn && !g_list.empty()) ++g_lostFrames; g_listDrawn = false; g_list.clear(); g_listFrame = g_frame; }
    if (g_drawnFrame == g_frame) ++g_late;                           // the sea of this frame is drawn already: this flag waits for the next frame
    for (uint32_t o = 0; o + sizeof(flagpk::Inst) <= n; o += sizeof(flagpk::Inst)) {
        flagpk::Inst in; memcpy(&in, p + o, sizeof in); ++g_recs;
        if (in.slot >= flagpk::kMaxSlots || !std::isfinite(in.hoist[0] + in.hoist[1] + in.hoist[2] + in.fly[0] + in.down[1] + in.amp + in.freq)) { ++g_bad; continue; }
        bool dup = false; for (auto& x : g_list) if (x.id == in.id) { x = in; dup = true; break; }
        if (!dup && g_list.size() < flagpk::kMaxInst) g_list.push_back(in);
    }
}

// prepareDraw: copy the world registers, count the game's own flag draws, ask for the pass after the main sea draw
static void onDraw(Shader& vs, Shader& ps) {
    const uint8_t rv = roleOf(vs), rp = roleOf(ps);
    if (rv == 1 && g_snapFrame != g_frame) { memcpy(g_snapVs, VSC, sizeof g_snapVs); memcpy(g_snapPs34, PSC[34], 16); g_snapFrame = g_frame; g_snapOk = true; }
    if (rv == 3) ++g_gameFlagDraws;
    if (rp == 2) g_flagsPending = true;
}
static void onQuickDraw(Shader* vs) { if (vs && vs->flagRole == 3) ++g_gameFlagDraws; }

// after the draw that set g_flagsPending: all flags of this frame, then the game's state is bound again by the next draw (invalidateBinds)
static void after() {
    g_flagsPending = false;
    logLine(false);
    // this frame's list; if the records of a frame come after its sea draw (g_late), the previous frame's list is drawn now: one frame behind
    if (g_drawnFrame == g_frame || (g_listFrame != g_frame && g_listFrame + 1 != g_frame) || g_list.empty()) return;
    g_drawnFrame = g_frame; g_listDrawn = true;
    if (!init()) return;
    if (!g_snapOk) { ++g_noSnap; return; }
    LARGE_INTEGER q0, q1; QueryPerformanceCounter(&q0);
    const uint32_t q = g_list[0].quality ? g_list[0].quality : 2;
    if (q != g_gridQ || !g_vb) buildGrid(q);
    const flagw::Quality Q = flagw::qualityOf(q);
    const float* eye = g_snapVs[6];
    static std::vector<flagpk::Inst> order; order.clear();
    uint32_t nearN = 0;
    for (int pass = 0; pass < 2; ++pass)
        for (const auto& in : g_list) {
            const float dx = in.hoist[0] - eye[0], dy = in.hoist[1] - eye[1], dz = in.hoist[2] - eye[2], d = std::sqrt(dx * dx + dy * dy + dz * dz);
            if (d > Q.cullM || in.fade <= 0.f) { if (pass == 0 && in.seen) ++(d > Q.cullM ? g_tooFar : g_faded); continue; }
            if ((d < Q.lodM) != (pass == 0)) continue;
            order.push_back(in); if (pass == 0) ++nearN;
            if (in.seen) ++(flagw::onScreen(&g_snapVs[15], in) ? g_shown : g_offScreen);
        }
    const uint32_t farN = (uint32_t)order.size() - nearN;
    if (order.empty()) return;
    D3D11_MAPPED_SUBRESOURCE ms;
    if (FAILED(ctx->Map(g_inst.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) return;
    memcpy(ms.pData, order.data(), order.size() * sizeof(flagpk::Inst)); ctx->Unmap(g_inst.Get(), 0);
    Cb c{};
    for (int i = 0; i < 4; ++i) memcpy(c.vp[i], g_snapVs[15 + i], 16);
    memcpy(c.eye, g_snapVs[6], 16); memcpy(c.fogA, g_snapVs[35], 16); memcpy(c.fogB, g_snapVs[36], 16); memcpy(c.fogSky, g_snapVs[37], 16);
    for (int i = 0; i < 4; ++i) memcpy(c.skyDir[i], g_snapVs[38 + i], 16);
    for (int i = 0; i < 6; ++i) memcpy(c.amb[i], g_snapVs[46 + i], 16);
    const bool vsSun = std::fabs(g_snapVs[52][0]) + std::fabs(g_snapVs[52][1]) + std::fabs(g_snapVs[52][2]) > 1e-4f;   // per-vertex world shaders set VS c44/c52, others only PS
    memcpy(c.sunCol, vsSun ? g_snapVs[44] : PSC[44], 16); memcpy(c.sunDir, vsSun ? g_snapVs[52] : PSC[52], 16);
    { const float l = std::sqrt(c.sunDir[0] * c.sunDir[0] + c.sunDir[1] * c.sunDir[1] + c.sunDir[2] * c.sunDir[2]); if (l > 1e-4f) for (int i = 0; i < 3; ++i) c.sunDir[i] /= l; }
    memcpy(c.hdr, g_snapPs34, 16);
    ctx->IASetInputLayout(g_il.Get()); ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    const UINT stride = 8, off = 0; ctx->IASetVertexBuffers(0, 1, g_vb.GetAddressOf(), &stride, &off); ctx->IASetIndexBuffer(g_ib.Get(), DXGI_FORMAT_R16_UINT, 0);
    ctx->VSSetShader(g_vs.Get(), nullptr, 0); ctx->PSSetShader(g_ps.Get(), nullptr, 0);
    ctx->GSSetShader(nullptr, nullptr, 0);
    ctx->VSSetConstantBuffers(0, 1, g_cb.GetAddressOf()); ctx->PSSetConstantBuffers(0, 1, g_cb.GetAddressOf());
    ctx->VSSetShaderResources(0, 1, g_instSrv.GetAddressOf()); ctx->PSSetShaderResources(1, 1, g_texSrv.GetAddressOf()); ctx->PSSetSamplers(0, 1, g_smp.GetAddressOf());
    ctx->RSSetState(g_rs.Get()); ctx->OMSetDepthStencilState(g_ds.Get(), 0); const float bf[4] = {}; ctx->OMSetBlendState(g_bs.Get(), bf, 0xFFFFFFFF);
    auto draw = [&](uint32_t base, uint32_t count, uint32_t idx, uint32_t start, int vbase) {
        if (!count) return;
        c.base[0] = float(base);
        if (FAILED(ctx->Map(g_cb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) return;
        memcpy(ms.pData, &c, sizeof c); ctx->Unmap(g_cb.Get(), 0);
        ctx->DrawIndexedInstanced(idx, count, start, vbase, 0); ++g_drawsMade;
    };
    flagw::Draw plan[2]; const int nd = flagw::plan(nearN, farN, plan);   // one instanced draw per level (tools/flags/check_flags.py: budget)
    for (int i = 0; i < nd; ++i) draw(plan[i].base, plan[i].count, plan[i].farLevel ? g_farIdx : g_nearIdx, plan[i].farLevel ? g_farStart : 0, plan[i].farLevel ? (int)g_farBase : 0);
    g_instDrawn += order.size(); ++g_framesDrawn;
    ID3D11ShaderResourceView* nul = nullptr; ctx->VSSetShaderResources(0, 1, &nul); ctx->PSSetShaderResources(1, 1, &nul);
    invalidateBinds(); g_texDirty = true; g_stateGen++;
    QueryPerformanceCounter(&q1); g_ticks += q1.QuadPart - q0.QuadPart;
    if (g_framesDrawn == 1) Log("flags: first GPU flag frame %u: %u near + %u far flags in %llu draws, eye %.0f %.0f %.0f, hdr %.2f", g_frame, nearN, farN, (unsigned long long)g_drawsMade, eye[0], eye[1], eye[2], c.hdr[1]);
}
static void summary() { logLine(true); if (g_recs || g_framesDrawn) Log("flags: %llu frames with GPU flags, %llu records (%llu bad)", g_framesDrawn, g_recs, g_bad); }
}  // namespace flagsh
