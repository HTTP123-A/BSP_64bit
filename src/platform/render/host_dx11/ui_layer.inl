// ui_layer.inl - the 2D layer of the boot program over the finished frame (shared/ui_layer.h; first user: the profile screen of the xlive replacement).
// Set(): any thread, copies the list. Draw(): the present, after the blit, before the perf line. Textures load once per file name (DDS DXT1/3/5 or
// 32-bit RGB, TGA 24/32 bit plain or RLE) from the names in the list; a name that cannot be read is logged once and its quads are left out.
#include "shared/ui_layer.h"
#include <mutex>
namespace r4ui {
static std::mutex g_mx; static std::vector<uint8_t> g_list; static bool g_new;   // g_list: the last list handed over
static std::vector<uint8_t> g_draw;                                                  // the list being drawn (render thread only)
struct Tex { ComPtr<ID3D11ShaderResourceView> srv; bool bad = false; };
static std::map<std::string, Tex> g_tex;
static ComPtr<ID3D11VertexShader> g_vs; static ComPtr<ID3D11PixelShader> g_ps; static ComPtr<ID3D11InputLayout> g_il; static ComPtr<ID3D11Buffer> g_vb;
static ComPtr<ID3D11BlendState> g_bs; static ComPtr<ID3D11DepthStencilState> g_ds; static ComPtr<ID3D11RasterizerState> g_rs; static ComPtr<ID3D11SamplerState> g_smp[2];
static ComPtr<ID3D11ShaderResourceView> g_white; static bool g_ready, g_failed; static uint32_t g_drawn;
struct V { float x, y, u, v; uint32_t c; };
constexpr uint32_t kVerts = uilayer::kMaxQuads * 6;

void set(const void* p, size_t n) {
    std::lock_guard<std::mutex> l(g_mx);
    const auto* f = (const uilayer::Frame*)p;
    if (!p || n < sizeof(uilayer::Frame) || f->magic != uilayer::kMagic || f->quads > uilayer::kMaxQuads || n < sizeof(uilayer::Frame) + (size_t)f->quads * sizeof(uilayer::Quad)) g_list.clear();
    else g_list.assign((const uint8_t*)p, (const uint8_t*)p + sizeof(uilayer::Frame) + (size_t)f->quads * sizeof(uilayer::Quad));
    g_new = true;
}
static bool readAll(const std::string& path, std::vector<uint8_t>& b) {
    std::ifstream s{fs::u8path(path), std::ios::binary}; if (!s) return false; b.assign(std::istreambuf_iterator<char>(s), {}); return !b.empty();
}
static ComPtr<ID3D11ShaderResourceView> texture(DXGI_FORMAT fmt, uint32_t w, uint32_t h, const std::vector<D3D11_SUBRESOURCE_DATA>& mips) {
    D3D11_TEXTURE2D_DESC d{}; d.Width = w; d.Height = h; d.MipLevels = (UINT)mips.size(); d.ArraySize = 1; d.Format = fmt; d.SampleDesc.Count = 1; d.Usage = D3D11_USAGE_IMMUTABLE; d.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    ComPtr<ID3D11Texture2D> t; ComPtr<ID3D11ShaderResourceView> v;
    if (FAILED(dev->CreateTexture2D(&d, mips.data(), &t)) || FAILED(dev->CreateShaderResourceView(t.Get(), nullptr, &v))) return nullptr; return v;
}
static ComPtr<ID3D11ShaderResourceView> loadDDS(const std::vector<uint8_t>& b) {
    auto u32 = [&](size_t o) { uint32_t v = 0; if (o + 4 <= b.size()) memcpy(&v, b.data() + o, 4); return v; };
    if (b.size() < 128 || u32(0) != 0x20534444) return nullptr;
    const uint32_t h = u32(12), w = u32(16), mipN = std::max(1u, u32(28)), pfFlags = u32(80), four = u32(84), bits = u32(88), rMask = u32(92);
    DXGI_FORMAT f; uint32_t block = 0, bpp = 0;
    if (pfFlags & 4) { if (four == 0x31545844) { f = DXGI_FORMAT_BC1_UNORM; block = 8; } else if (four == 0x33545844) { f = DXGI_FORMAT_BC2_UNORM; block = 16; } else if (four == 0x35545844) { f = DXGI_FORMAT_BC3_UNORM; block = 16; } else return nullptr; }
    else if (bits == 32 && rMask == 0x00FF0000) { f = DXGI_FORMAT_B8G8R8A8_UNORM; bpp = 4; }
    else return nullptr;
    std::vector<D3D11_SUBRESOURCE_DATA> m; size_t o = 128; uint32_t mw = w, mh = h;
    for (uint32_t i = 0; i < mipN && mw && mh; ++i) {
        const uint32_t pitch = block ? std::max(1u, (mw + 3) / 4) * block : mw * bpp, rows = block ? std::max(1u, (mh + 3) / 4) : mh; const size_t sz = (size_t)pitch * rows;
        if (o + sz > b.size()) break; m.push_back({b.data() + o, pitch, 0}); o += sz; mw = std::max(1u, mw / 2); mh = std::max(1u, mh / 2);
    }
    if (m.empty()) return nullptr; return texture(f, w, h, m);
}
static ComPtr<ID3D11ShaderResourceView> loadTGA(const std::vector<uint8_t>& b) {
    if (b.size() < 18) return nullptr; const uint8_t idLen = b[0], type = b[2], bpp = b[16], desc = b[17]; uint16_t w, h; memcpy(&w, &b[12], 2); memcpy(&h, &b[14], 2);
    if ((type != 2 && type != 10) || (bpp != 24 && bpp != 32) || !w || !h) return nullptr;
    const size_t n = (size_t)w * h, px = bpp / 8; std::vector<uint8_t> out(n * 4); size_t o = 18 + idLen, i = 0;
    auto put = [&](const uint8_t* s) { out[i * 4] = s[0]; out[i * 4 + 1] = s[1]; out[i * 4 + 2] = s[2]; out[i * 4 + 3] = px == 4 ? s[3] : 255; ++i; };
    if (type == 2) { if (o + n * px > b.size()) return nullptr; for (; i < n;) put(&b[o + i * px]); }
    else while (i < n && o < b.size()) { const uint8_t c = b[o++]; const size_t k = (c & 0x7F) + 1u; if (c & 0x80) { if (o + px > b.size()) break; for (size_t j = 0; j < k && i < n; ++j) put(&b[o]); o += px; } else for (size_t j = 0; j < k && i < n && o + px <= b.size(); ++j, o += px) put(&b[o]); }
    if (!(desc & 0x20)) for (uint32_t y = 0; y < h / 2u; ++y) std::swap_ranges(out.begin() + (size_t)y * w * 4, out.begin() + (size_t)(y + 1) * w * 4, out.begin() + (size_t)(h - 1 - y) * w * 4);   // bottom-up file
    return texture(DXGI_FORMAT_B8G8R8A8_UNORM, w, h, {{out.data(), (UINT)w * 4u, 0}});
}
static ID3D11ShaderResourceView* tex(const std::string& name) {
    Tex& t = g_tex[name]; if (t.srv || t.bad) return t.srv.Get();
    std::vector<uint8_t> b; std::string ext = name.size() > 4 ? name.substr(name.size() - 4) : ""; for (char& c : ext) c = (char)tolower((unsigned char)c);
    if (readAll(name, b)) t.srv = ext == ".tga" ? loadTGA(b) : loadDDS(b);
    if (!t.srv) { t.bad = true; Log("ui layer: cannot use %s", name.c_str()); } return t.srv.Get();
}
static bool init() {
    if (g_ready || g_failed) return g_ready;
    static const char src[] =
        "Texture2D t : register(t0); SamplerState s : register(s0);\n"
        "struct V { float4 p : SV_Position; float2 u : TEXCOORD0; float4 c : COLOR0; };\n"
        "V vs(float2 p : POSITION, float2 u : TEXCOORD0, float4 c : COLOR0) { V o; o.p = float4(p, 0, 1); o.u = u; o.c = c; return o; }\n"
        "float4 ps(V i) : SV_Target { return t.Sample(s, i.u) * i.c; }\n";
    ComPtr<ID3DBlob> a, b, e;
    bool ok = SUCCEEDED(D3DCompile(src, sizeof src - 1, "ui_layer", nullptr, nullptr, "vs", "vs_5_0", 0, 0, &a, &e)) && SUCCEEDED(D3DCompile(src, sizeof src - 1, "ui_layer", nullptr, nullptr, "ps", "ps_5_0", 0, 0, &b, &e));
    ok = ok && SUCCEEDED(dev->CreateVertexShader(a->GetBufferPointer(), a->GetBufferSize(), nullptr, &g_vs)) && SUCCEEDED(dev->CreatePixelShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, &g_ps));
    const D3D11_INPUT_ELEMENT_DESC ie[3] = {{"POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0}, {"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 8, D3D11_INPUT_PER_VERTEX_DATA, 0},
                                            {"COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, 16, D3D11_INPUT_PER_VERTEX_DATA, 0}};
    ok = ok && SUCCEEDED(dev->CreateInputLayout(ie, 3, a->GetBufferPointer(), a->GetBufferSize(), &g_il));
    D3D11_BUFFER_DESC bd{sizeof(V) * kVerts, D3D11_USAGE_DYNAMIC, D3D11_BIND_VERTEX_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0}; ok = ok && SUCCEEDED(dev->CreateBuffer(&bd, nullptr, &g_vb));
    D3D11_BLEND_DESC bl{}; auto& r = bl.RenderTarget[0]; r.BlendEnable = TRUE; r.SrcBlend = D3D11_BLEND_SRC_ALPHA; r.DestBlend = D3D11_BLEND_INV_SRC_ALPHA; r.BlendOp = D3D11_BLEND_OP_ADD;
    r.SrcBlendAlpha = D3D11_BLEND_ZERO; r.DestBlendAlpha = D3D11_BLEND_ONE; r.BlendOpAlpha = D3D11_BLEND_OP_ADD; r.RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL; ok = ok && SUCCEEDED(dev->CreateBlendState(&bl, &g_bs));
    D3D11_DEPTH_STENCIL_DESC ds{}; ds.DepthFunc = D3D11_COMPARISON_ALWAYS; ok = ok && SUCCEEDED(dev->CreateDepthStencilState(&ds, &g_ds));
    D3D11_RASTERIZER_DESC rs{}; rs.FillMode = D3D11_FILL_SOLID; rs.CullMode = D3D11_CULL_NONE; rs.DepthClipEnable = TRUE; ok = ok && SUCCEEDED(dev->CreateRasterizerState(&rs, &g_rs));
    for (int i = 0; i < 2; ++i) { D3D11_SAMPLER_DESC sd{}; sd.Filter = i ? D3D11_FILTER_MIN_MAG_MIP_LINEAR : D3D11_FILTER_MIN_MAG_MIP_POINT; sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP; sd.MaxLOD = D3D11_FLOAT32_MAX; ok = ok && SUCCEEDED(dev->CreateSamplerState(&sd, &g_smp[i])); }
    static const uint32_t white = 0xFFFFFFFFu; if (ok) g_white = texture(DXGI_FORMAT_R8G8B8A8_UNORM, 1, 1, {{&white, 4, 0}}); ok = ok && g_white != nullptr;
    if (!ok) { g_failed = true; Log("ui layer: cannot make its shaders or states%s%s", e ? ": " : "", e ? (const char*)e->GetBufferPointer() : ""); return false; }
    g_ready = true; return true;
}
void draw(ID3D11RenderTargetView* rtv, int W, int H) {
    { std::lock_guard<std::mutex> l(g_mx); if (g_new) { g_draw = g_list; g_new = false; } }
    if (g_draw.empty() || W <= 0 || H <= 0 || !init()) return;
    const auto& f = *(const uilayer::Frame*)g_draw.data(); const auto* q = (const uilayer::Quad*)(g_draw.data() + sizeof f); if (!f.quads) return;
    ID3D11ShaderResourceView* srv[uilayer::kMaxTex]; for (uint32_t i = 0; i < uilayer::kMaxTex; ++i) { char n[uilayer::kPathChars + 1]{}; memcpy(n, f.tex[i], uilayer::kPathChars); srv[i] = n[0] ? tex(n) : nullptr; }
    const float S = std::min((float)H, W * 0.75f);
    D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(g_vb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) return; V* v = (V*)ms.pData;
    struct Run { ID3D11ShaderResourceView* s; uint32_t first, n; }; std::vector<Run> runs;
    uint32_t n = 0;
    for (uint32_t i = 0; i < f.quads; ++i) {
        ID3D11ShaderResourceView* s = q[i].tex == uilayer::kNoTex ? g_white.Get() : q[i].tex < uilayer::kMaxTex ? srv[q[i].tex] : nullptr; if (!s) continue;
        const float x0 = (W * 0.5f + (q[i].x0 - 0.5f) * S * 4 / 3) / W * 2 - 1, x1 = (W * 0.5f + (q[i].x1 - 0.5f) * S * 4 / 3) / W * 2 - 1;
        const float y0 = 1 - (H * 0.5f + (q[i].y0 - 0.5f) * S) / H * 2, y1 = 1 - (H * 0.5f + (q[i].y1 - 0.5f) * S) / H * 2; const uint32_t c = q[i].rgba;
        const V a{x0, y0, q[i].u0, q[i].v0, c}, b{x1, y0, q[i].u1, q[i].v0, c}, d{x0, y1, q[i].u0, q[i].v1, c}, e{x1, y1, q[i].u1, q[i].v1, c};
        v[n] = a; v[n + 1] = b; v[n + 2] = d; v[n + 3] = d; v[n + 4] = b; v[n + 5] = e;
        if (runs.empty() || runs.back().s != s) runs.push_back({s, n, 0}); runs.back().n += 6; n += 6;
    }
    ctx->Unmap(g_vb.Get(), 0); if (!n) return;
    const UINT stride = sizeof(V), off = 0; ID3D11Buffer* vb = g_vb.Get();
    ctx->IASetInputLayout(g_il.Get()); ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST); ctx->IASetVertexBuffers(0, 1, &vb, &stride, &off);
    ctx->VSSetShader(g_vs.Get(), nullptr, 0); ctx->PSSetShader(g_ps.Get(), nullptr, 0); ctx->GSSetShader(nullptr, nullptr, 0); ctx->HSSetShader(nullptr, nullptr, 0); ctx->DSSetShader(nullptr, nullptr, 0);
    ID3D11SamplerState* sm = g_smp[f.flags & 1].Get(); ctx->PSSetSamplers(0, 1, &sm);
    const float bf[4] = {}; ctx->OMSetBlendState(g_bs.Get(), bf, 0xFFFFFFFF); ctx->OMSetDepthStencilState(g_ds.Get(), 0); ctx->RSSetState(g_rs.Get());
    D3D11_VIEWPORT vp{0, 0, (float)W, (float)H, 0, 1}; ctx->RSSetViewports(1, &vp); ctx->OMSetRenderTargets(1, &rtv, nullptr);
    for (const Run& r : runs) { ctx->PSSetShaderResources(0, 1, &r.s); ctx->Draw(r.n, r.first); }
    ID3D11ShaderResourceView* none = nullptr; ctx->PSSetShaderResources(0, 1, &none); invalidateBinds();
    if (++g_drawn == 1) Log("ui layer: first frame, %u quads, %zu draws", f.quads, runs.size());
}
}  // namespace r4ui
namespace bsp_r4 { void UiFrame(const void* p, size_t n) { r4ui::set(p, n); } }
