// bsp_r4host_flashmeter.inl - how bright the picture is before a flash (25.12), included by bsp_r4host.cpp after bsp_r4host_night.inl.
// The flash multiplies the sky and the exposure (bsp_r4host_rainfx.inl). Until 25.12 by the same factor whatever the picture was: a bright storm sky turned
// into one white sheet. How much a picture can take is only known from the picture, so this reads it back: every kEvery frames of a storm without a flash the
// finished picture (after hdrfinalpass, before the HUD) is drawn into 64 x 36 pixels, copied, and read when the GPU has passed the copy (a fence: a Map with
// DO_NOT_WAIT blocks under DXVK, see foamTileRead). Out: rainfx::g_bright, 0 .. 1 = the level that all but the brightest kBrightShare of the picture stay
// below; weather_fx_logic.h flashGain makes the limit from it. Cost: 2304 pixels every 15th frame of a storm, nothing else.
namespace flashmeter {
static constexpr UINT kW = 64, kH = 36, kEvery = 15, kAfterFlash = 40;       // kAfterFlash: frames until the eye's adaptation has settled again
struct Copy { ComPtr<ID3D11Texture2D> tex; bool pending = false; uint32_t order = 0, frame = 0; };
static bool g_dead; static uint32_t g_order, g_reads, g_lastFlash = ~0u, g_lastCopy;
static Copy g_copies[3];
static ComPtr<ID3D11Texture2D> g_small; static ComPtr<ID3D11RenderTargetView> g_smallRtv;
static ComPtr<ID3D11Fence> g_fence; static ComPtr<ID3D11DeviceContext4> g_ctx4;

static bool ready() {
    if (g_dead) return false;
    if (g_small) return true;
    D3D11_TEXTURE2D_DESC d{kW, kH, 1, 1, DXGI_FORMAT_R8G8B8A8_UNORM, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_RENDER_TARGET, 0, 0};
    ComPtr<ID3D11Texture2D> t; bool ok = SUCCEEDED(dev->CreateTexture2D(&d, nullptr, &t)) && SUCCEEDED(dev->CreateRenderTargetView(t.Get(), nullptr, &g_smallRtv));
    d.Usage = D3D11_USAGE_STAGING; d.BindFlags = 0; d.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    for (Copy& c : g_copies) ok = ok && SUCCEEDED(dev->CreateTexture2D(&d, nullptr, &c.tex));
    if (!ok) { g_dead = true; Log("flash meter: textures failed: a flash is limited as in a bright picture"); return false; }
    ComPtr<ID3D11Device5> d5;
    if (FAILED(dev->QueryInterface(__uuidof(ID3D11Device5), (void**)d5.GetAddressOf())) || FAILED(ctx->QueryInterface(__uuidof(ID3D11DeviceContext4), (void**)g_ctx4.ReleaseAndGetAddressOf()))
        || FAILED(d5->CreateFence(0, D3D11_FENCE_FLAG_NONE, __uuidof(ID3D11Fence), (void**)g_fence.ReleaseAndGetAddressOf()))) g_fence.Reset();
    g_small = t;
    return true;
}
static void read() {
    Copy* o = nullptr; for (Copy& c : g_copies) if (c.pending && (!o || c.order < o->order)) o = &c;
    if (!o || !(g_fence ? g_fence->GetCompletedValue() >= o->order : g_frame - o->frame >= 16)) return;
    D3D11_MAPPED_SUBRESOURCE ms; const HRESULT hr = ctx->Map(o->tex.Get(), 0, D3D11_MAP_READ, D3D11_MAP_FLAG_DO_NOT_WAIT, &ms);
    if (hr == DXGI_ERROR_WAS_STILL_DRAWING) return;
    o->pending = false; if (FAILED(hr)) return;
    uint32_t count[256] = {};
    for (UINT y = 0; y < kH; y++) { const uint8_t* p = (const uint8_t*)ms.pData + y * ms.RowPitch; for (UINT x = 0; x < kW; x++, p += 4) count[(54 * p[0] + 183 * p[1] + 19 * p[2]) >> 8]++; }
    ctx->Unmap(o->tex.Get(), 0);
    uint32_t above = 0; int level = 255;
    while (level > 0 && (above += count[level]) <= (uint32_t)(weatherfx::kBrightShare * kW * kH)) level--;
    rainfx::g_bright = level / 255.f;
    if (g_reads++ == 0) Log("flash meter: the picture is %.2f bright (all but the brightest %.0f %%), read back by %s", rainfx::g_bright, weatherfx::kBrightShare * 100.f, g_fence ? "fence" : "age");
}
// prepareDraw of the final pass: is this picture to be measured?
static void noteFinal() {
    if (rainfx::pkt().flash > 0.f) { g_lastFlash = g_frame; return; }
    pending = g_frame - g_lastCopy >= kEvery && (g_lastFlash == ~0u || g_frame - g_lastFlash >= kAfterFlash);
}
static void draw() {
    pending = false;
    if (!ready()) return;
    read();
    Copy* to = nullptr; for (Copy& c : g_copies) if (!c.pending) { to = &c; break; }
    SurfRef s{}; Res* r = surfRes(RT[0], &s);
    if (!to || !r || !r->srv || r->samples > 1 || r->type == RT_CUBE || r->type == RT_VOLUME) { if (to) WARN_ONCE("flashmeter", "flash meter: the target of the final pass cannot be read: a flash is limited as in a bright picture"); return; }
    ctx->OMSetRenderTargets(1, g_smallRtv.GetAddressOf(), nullptr); ctx->OMSetBlendState(bsOff.Get(), nullptr, ~0u); ctx->OMSetDepthStencilState(dsOff.Get(), 0);
    const D3D11_VIEWPORT vp{0, 0, (float)kW, (float)kH, 0, 1}; const D3D11_RECT sc{0, 0, (LONG)kW, (LONG)kH}; ctx->RSSetViewports(1, &vp); ctx->RSSetScissorRects(1, &sc);
    const float uv[4] = {0, 0, 1, 1}, none[4] = {};
    fsQuad(blitPS.Get(), r->srv.Get(), sampLinear.Get(), uv, none, 0);
    ctx->CopyResource(to->tex.Get(), g_small.Get()); to->pending = true; to->order = ++g_order; to->frame = g_lastCopy = g_frame;
    if (g_fence && FAILED(g_ctx4->Signal(g_fence.Get(), to->order))) g_fence.Reset();
    invalidateBinds();
}
}  // namespace flashmeter
