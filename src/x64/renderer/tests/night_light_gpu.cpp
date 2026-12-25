// night_light_gpu.cpp - draws the night lights pass (host_dx11/night_light.hlsl) off screen on a made-up night scene (night_light_scene.hlsl) and
// times it: tools/checks/searchlight_look.py builds it, compiles the shaders with fxc and judges the pictures. No game, no window.
//   night_light_gpu W H DIR          reads jobs from stdin, one per line:
//       NAME PS.cso BLEND POSE BEAM STEPS DRAWS [SRGB] [DEPTHDIV] [NEAR] [OPEN]      NEAR 1 = the scene in the world's middle, not 47 km away; OPEN 1 = the eye does not close under many flares (the pass before 25.12); DRAWS < 0 = only the time of so many draws, no picture (BYTES 0)
//   BLEND add = the pass before 24.12 (ONE, ONE, world places), copy = bsp_r4host_night.inl today (no blend, reads a copy of the target at t1, places
//   relative to the camera; the state and the constant buffer must stay equal to nightl::ready() / draw() there). POSE along | side | target | bow | plane | zoom | glass | far; BEAM 0 = the scene alone, 1..8 = so many searchlights on the same ship, -1 .. -8 = so many star shell flares around it (the first one always at the same place).
//   Answers on stdout (binary): "JOB NAME min_ms median_ms BYTES\n" and then BYTES bytes, the picture (W x H x RGBA): nothing goes to the disk.
//   The shaders of the scene: DIR/vs.cso, DIR/scene.cso.
#define NOMINMAX
#include <d3d11.h>
#include <wrl/client.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <fcntl.h>
#include <io.h>
#include "../src/host_dx11/night_light_packet.h"
using Microsoft::WRL::ComPtr;
static std::vector<char> load(const std::string& p) { std::ifstream f(p, std::ios::binary); return {std::istreambuf_iterator<char>(f), {}}; }
#define CHECK(x) do { const HRESULT hr_ = (x); if (FAILED(hr_)) { printf("FAILED %s %08X\n", #x, (unsigned)hr_); return 2; } } while (0)
struct V3 { double x, y, z; };
static V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
static double dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
static V3 unit(V3 a) { const double l = std::sqrt(dot(a, a)); return {a.x / l, a.y / l, a.z / l}; }
static bool invert(const double m[4][4], float o[4][4]) {
    double a[4][8];
    for (int i = 0; i < 4; i++) for (int j = 0; j < 8; j++) a[i][j] = j < 4 ? m[i][j] : j - 4 == i;
    for (int c = 0; c < 4; c++) {
        int p = c; for (int r = c + 1; r < 4; r++) if (std::fabs(a[r][c]) > std::fabs(a[p][c])) p = r;
        if (std::fabs(a[p][c]) < 1e-12) return false;
        for (int j = 0; j < 8; j++) std::swap(a[p][j], a[c][j]);
        const double d = a[c][c]; for (int j = 0; j < 8; j++) a[c][j] /= d;
        for (int r = 0; r < 4; r++) if (r != c) { const double f = a[r][c]; for (int j = 0; j < 8; j++) a[r][j] -= f * a[c][j]; }
    }
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) o[i][j] = (float)a[i][j + 4];
    return true;
}
int main(int argc, char** argv) {
    if (argc < 4) { printf("usage: night_light_gpu W H DIR < jobs\n"); return 2; }
    const UINT W = (UINT)atoi(argv[1]), H = (UINT)atoi(argv[2]); const std::string dir = std::string(argv[3]) + "/";
    ComPtr<ID3D11Device> dev; ComPtr<ID3D11DeviceContext> ctx; const char* kind = "gpu";
    if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &dev, nullptr, &ctx))) {
        kind = "warp"; CHECK(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &dev, nullptr, &ctx)); }
    _setmode(_fileno(stdout), _O_BINARY); printf("DEVICE %s\n", kind);
    auto tex = [&](UINT w, UINT h, DXGI_FORMAT f, UINT bind, D3D11_USAGE u = D3D11_USAGE_DEFAULT, UINT cpu = 0) {
        D3D11_TEXTURE2D_DESC d{w, h, 1, 1, f, {1, 0}, u, bind, cpu, 0}; ComPtr<ID3D11Texture2D> t; dev->CreateTexture2D(&d, nullptr, &t); return t; };
    auto col = tex(W, H, DXGI_FORMAT_R8G8B8A8_TYPELESS, D3D11_BIND_RENDER_TARGET), rb = tex(W, H, DXGI_FORMAT_R8G8B8A8_TYPELESS, 0, D3D11_USAGE_STAGING, D3D11_CPU_ACCESS_READ), pic = tex(W, H, DXGI_FORMAT_R8G8B8A8_TYPELESS, D3D11_BIND_SHADER_RESOURCE);
    if (!col || !rb || !pic) return 2;
    ComPtr<ID3D11ShaderResourceView> picV, picS;
    { D3D11_SHADER_RESOURCE_VIEW_DESC v{}; v.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; v.Texture2D.MipLevels = 1; v.Format = DXGI_FORMAT_R8G8B8A8_UNORM; CHECK(dev->CreateShaderResourceView(pic.Get(), &v, &picV));
      v.Format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB; CHECK(dev->CreateShaderResourceView(pic.Get(), &v, &picS)); }
    ComPtr<ID3D11RenderTargetView> rtv, rtvS;
    { D3D11_RENDER_TARGET_VIEW_DESC v{}; v.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D; v.Format = DXGI_FORMAT_R8G8B8A8_UNORM; CHECK(dev->CreateRenderTargetView(col.Get(), &v, &rtv));
      v.Format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB; CHECK(dev->CreateRenderTargetView(col.Get(), &v, &rtvS)); }
    const auto vsb = load(dir + "vs.cso"), scb = load(dir + "scene.cso");
    ComPtr<ID3D11VertexShader> vs; ComPtr<ID3D11PixelShader> scene;
    CHECK(dev->CreateVertexShader(vsb.data(), vsb.size(), nullptr, &vs)); CHECK(dev->CreatePixelShader(scb.data(), scb.size(), nullptr, &scene));
    ComPtr<ID3D11BlendState> add, rgb;
    { D3D11_BLEND_DESC d{}; d.RenderTarget[0] = {TRUE, D3D11_BLEND_ONE, D3D11_BLEND_ONE, D3D11_BLEND_OP_ADD, D3D11_BLEND_ZERO, D3D11_BLEND_ONE, D3D11_BLEND_OP_ADD, 7}; CHECK(dev->CreateBlendState(&d, &add));
      d.RenderTarget[0].BlendEnable = FALSE; CHECK(dev->CreateBlendState(&d, &rgb)); }
    ComPtr<ID3D11DepthStencilState> dsW, dsOff; ComPtr<ID3D11RasterizerState> rs; ComPtr<ID3D11SamplerState> samp;
    { D3D11_DEPTH_STENCIL_DESC d{}; CHECK(dev->CreateDepthStencilState(&d, &dsOff)); d.DepthEnable = TRUE; d.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL; d.DepthFunc = D3D11_COMPARISON_ALWAYS; CHECK(dev->CreateDepthStencilState(&d, &dsW));
      D3D11_RASTERIZER_DESC r{D3D11_FILL_SOLID, D3D11_CULL_NONE}; CHECK(dev->CreateRasterizerState(&r, &rs));
      D3D11_SAMPLER_DESC s{}; s.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT; s.AddressU = s.AddressV = s.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP; s.ComparisonFunc = D3D11_COMPARISON_NEVER; CHECK(dev->CreateSamplerState(&s, &samp)); }
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream is(line); std::string name, ps, blend, pose; int beam = 0, steps = 12, draws = 1, srgb = 0, div = 1, nearby = 0, open = 0;
        if (!(is >> name >> ps >> blend >> pose >> beam >> steps >> draws)) continue;
        is >> srgb >> div >> nearby >> open; const bool timeOnly = draws < 0; draws = std::abs(draws); if (div < 1) div = 1;
        const double foe = pose == "far" ? 1800 : 1000; const V3 org = nearby ? V3{0, 0, 0} : V3{33280, 0, -33280};                               // 47 km from the world's middle, as IJN11: there a float shows its last digits (strips at the beam's edge)
        V3 cam{12, 48, -150}, aim{0, 12, foe}; double fov = 60;
        if (pose == "side") { cam = {-420, 60, 380}; aim = {0, 14, 480}; } else if (pose == "target") { cam = {170, 28, foe - 230}; aim = {0, 10, foe}; }
        else if (pose == "bow") { cam = {0, 62, -175}; aim = {0, 38, 0}; }                       // the player's own camera behind his ship
        else if (pose == "plane") { cam = {20, 62, -175}; aim = {0, 330, 700}; }               // the beam raised at a plane, against the sky
        else if (pose == "zoom") { cam = {5, 33, -120}; aim = {0, 16, foe}; fov = 22; }         // the owner's view of 24.12: zoomed in, the eye almost on the beam
        else if (pose == "glass" || pose == "far") { cam = {3, 28, 22}; aim = {0, 20, foe}; fov = 13; }         // binoculars on the bridge: the whole way through the beam (far: the enemy at the end of [night] beam_m)
        const V3 f = unit(aim - cam), r = unit(cross({0, 1, 0}, f)), u = cross(f, r); const double tx = std::tan(fov * 3.14159265 / 360), ty = tx * H / W, zn = 1, zf = 30000;
        const V3 e{cam.x + org.x, cam.y + org.y, cam.z + org.z}; const double q = zf / (zf - zn);
        double vp[4][4] = {{r.x / tx, r.y / tx, r.z / tx, -dot(r, e) / tx}, {u.x / ty, u.y / ty, u.z / ty, -dot(u, e) / ty}, {f.x * q, f.y * q, f.z * q, -dot(f, e) * q - zn * q}, {f.x, f.y, f.z, -dot(f, e)}};
        const double rel[4][4] = {{r.x / tx, r.y / tx, r.z / tx, 0}, {u.x / ty, u.y / ty, u.z / ty, 0}, {f.x * q, f.y * q, f.z * q, -zn * q}, {f.x, f.y, f.z, 0}};   // places from the camera (= cameraInverse())
        struct SCB { float eye[4], right[4], up[4], fwd[4], row[4][4], par[4]; } sc{};
        auto put = [](float* o, V3 a, double k) { o[0] = (float)(a.x * k); o[1] = (float)(a.y * k); o[2] = (float)(a.z * k); };
        put(sc.eye, cam, 1); put(sc.right, r, tx); put(sc.up, u, ty); put(sc.fwd, f, 1); sc.par[0] = (float)foe;
        for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) sc.row[i][j] = (float)rel[i][j];
        auto buffer = [&](const void* p, UINT n) { D3D11_BUFFER_DESC d{n, D3D11_USAGE_IMMUTABLE, D3D11_BIND_CONSTANT_BUFFER}; D3D11_SUBRESOURCE_DATA s{p}; ComPtr<ID3D11Buffer> b; dev->CreateBuffer(&d, &s, &b); return b; };
        auto scbuf = buffer(&sc, sizeof sc);
        const UINT dw = W / div, dh = H / div;
        auto depth = tex(dw, dh, DXGI_FORMAT_R24G8_TYPELESS, D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE), spare = tex(dw, dh, DXGI_FORMAT_R8G8B8A8_UNORM, D3D11_BIND_RENDER_TARGET), full = tex(W, H, DXGI_FORMAT_R24G8_TYPELESS, D3D11_BIND_DEPTH_STENCIL);
        ComPtr<ID3D11DepthStencilView> dsv, dsvFull; ComPtr<ID3D11ShaderResourceView> srv; ComPtr<ID3D11RenderTargetView> spareRtv; CHECK(dev->CreateRenderTargetView(spare.Get(), nullptr, &spareRtv));
        { D3D11_DEPTH_STENCIL_VIEW_DESC v{}; v.Format = DXGI_FORMAT_D24_UNORM_S8_UINT; v.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D; CHECK(dev->CreateDepthStencilView(depth.Get(), &v, &dsv)); CHECK(dev->CreateDepthStencilView(full.Get(), &v, &dsvFull));
          D3D11_SHADER_RESOURCE_VIEW_DESC s{}; s.Format = DXGI_FORMAT_R24_UNORM_X8_TYPELESS; s.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; s.Texture2D.MipLevels = 1; CHECK(dev->CreateShaderResourceView(depth.Get(), &s, &srv)); }
        auto view = [&](UINT w, UINT h) { D3D11_VIEWPORT v{0, 0, (float)w, (float)h, 0, 1}; ctx->RSSetViewports(1, &v); };
        ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST); ctx->RSSetState(rs.Get()); ctx->VSSetShader(vs.Get(), nullptr, 0);
        ctx->PSSetShader(scene.Get(), nullptr, 0); ctx->PSSetConstantBuffers(0, 1, scbuf.GetAddressOf()); ctx->OMSetDepthStencilState(dsW.Get(), 0); ctx->OMSetBlendState(nullptr, nullptr, ~0u);
        ID3D11RenderTargetView* rt = spareRtv.Get(); view(dw, dh); ctx->OMSetRenderTargets(1, &rt, dsv.Get()); ctx->Draw(3, 0);
        rt = rtv.Get(); view(W, H); ctx->OMSetRenderTargets(1, &rt, dsvFull.Get()); ctx->Draw(3, 0);
        double best = 0, med = 0;
        if (beam) {
            struct CB { float inv[4][4]; float eye[4]; float params[4]; float pos[nl::kMaxLights][4], col[nl::kMaxLights][4], dir[nl::kMaxLights][4]; } cb{};   // = nightl::draw()
            const bool legacy = blend == "add";
            if (!invert(legacy ? vp : rel, cb.inv)) return 2;
            auto un = [&](float z, double* o) { double c[4]; for (int i = 0; i < 4; i++) c[i] = cb.inv[i][2] * z + cb.inv[i][3]; for (int i = 0; i < 3; i++) o[i] = c[i] / c[3]; };
            double n[3], fa[3]; un(0, n); un(1, fa);
            if (legacy) for (int i = 0; i < 3; i++) cb.eye[i] = (float)n[i]; else put(cb.eye, e, 1);
            cb.eye[3] = (float)std::clamp(std::sqrt((fa[0] - n[0]) * (fa[0] - n[0]) + (fa[1] - n[1]) * (fa[1] - n[1]) + (fa[2] - n[2]) * (fa[2] - n[2])), 1000.0, 60000.0);
            cb.params[0] = (float)std::clamp(std::abs(beam), 1, 8); cb.params[1] = (float)steps; cb.params[2] = 1; cb.params[3] = blend == "add" ? 7.f : srgb ? 1.f : 0.f;
            for (int i = 0; i < std::min(beam, 8); i++) {                                      // the lamps stand in a line abreast, 150 m apart
            const V3 lamp{org.x + (i + 1) / 2 * (i % 2 ? 150. : -150.), 22, org.z}, at = pose == "plane" ? V3{org.x, 700, org.z + 1500} : V3{org.x, 8, org.z + foe}, dir3 = unit(at - lamp);
            put(cb.pos[i], legacy ? lamp : lamp - e, 1); cb.pos[i][3] = 1800 * 1.3f; cb.col[i][0] = 0.86f; cb.col[i][1] = 0.92f; cb.col[i][2] = 1; cb.col[i][3] = 1; put(cb.dir[i], dir3, 1); cb.dir[i][3] = std::cos(2.f * 3.14159265f / 180.f); }
            nl::Light flares[nl::kMaxLights]{};
            for (int i = 0; i < std::min(-beam, 8); i++) {                                     // the bursts of several ships: around the target, up to 500 m off, at the height they have fallen to
                const double turn = i * 2.4, off = i ? 180 + 45 * i : 0; const V3 fl{org.x + 150 + off * std::cos(turn), 380. - 30 * i, org.z + foe + 250 + off * std::sin(turn)};
                put(cb.pos[i], legacy ? fl : fl - e, 1); cb.pos[i][3] = 900; put(cb.dir[i], {0, -1, 0}, 1); cb.dir[i][3] = 0; for (int j = 0; j < 4; j++) cb.col[i][j] = 1;
                flares[i].x = (float)fl.x; flares[i].z = (float)fl.z; flares[i].radius = 900; flares[i].intensity = 1;
            }
            if (beam < 0 && !legacy && !open) for (int i = 0; i < std::min(-beam, 8); i++) cb.col[i][3] = nl::flareExposure(flares, (uint32_t)std::min(-beam, 8));   // as draw() there
            auto nb = buffer(&cb, sizeof cb); const auto code = load(ps); ComPtr<ID3D11PixelShader> p; CHECK(dev->CreatePixelShader(code.data(), code.size(), nullptr, &p));
            rt = srgb ? rtvS.Get() : rtv.Get(); ctx->OMSetDepthStencilState(dsOff.Get(), 0); ctx->OMSetRenderTargets(1, &rt, nullptr); ctx->OMSetBlendState(legacy ? add.Get() : rgb.Get(), nullptr, ~0u);
            ctx->PSSetShader(p.Get(), nullptr, 0); ctx->PSSetConstantBuffers(0, 1, nb.GetAddressOf()); ctx->PSSetSamplers(0, 1, samp.GetAddressOf());
            ID3D11ShaderResourceView* in[2] = {srv.Get(), legacy ? nullptr : srgb ? picS.Get() : picV.Get()}; ctx->PSSetShaderResources(0, 2, in);
            const auto pass = [&] { if (!legacy) ctx->CopyResource(pic.Get(), col.Get()); ctx->Draw(3, 0); };   // the copy belongs to the pass and to its time
            pass(); ctx->CopyResource(rb.Get(), col.Get());                            // the picture: one pass
            std::vector<double> ms;                                                              // the time: more passes over the same target, all sent at once (the card leaves its idle clock), read afterwards
            if (draws > 0) {
                D3D11_QUERY_DESC qd{D3D11_QUERY_TIMESTAMP_DISJOINT, 0}, qt{D3D11_QUERY_TIMESTAMP, 0}; ComPtr<ID3D11Query> dj; std::vector<ComPtr<ID3D11Query>> ts(draws + 1);
                CHECK(dev->CreateQuery(&qd, &dj)); for (auto& q : ts) CHECK(dev->CreateQuery(&qt, &q));
                ctx->Begin(dj.Get()); ctx->End(ts[0].Get()); for (int k = 0; k < draws; k++) { for (int i = 0; i < 2; i++) pass(); ctx->End(ts[k + 1].Get()); } ctx->End(dj.Get()); ctx->Flush();
                D3D11_QUERY_DATA_TIMESTAMP_DISJOINT d{}; while (ctx->GetData(dj.Get(), &d, sizeof d, 0) == S_FALSE) Sleep(1);
                std::vector<UINT64> at(draws + 1); for (int k = 0; k <= draws; k++) while (ctx->GetData(ts[k].Get(), &at[k], 8, 0) == S_FALSE) Sleep(1);
                if (!d.Disjoint && d.Frequency) for (int k = 0; k < draws; k++) ms.push_back((at[k + 1] - at[k]) * 1000.0 / d.Frequency / 2);
            }
            if (!ms.empty()) { std::sort(ms.begin(), ms.end()); best = ms[0]; med = ms[ms.size() / 2]; }
        } else ctx->CopyResource(rb.Get(), col.Get());
        ID3D11ShaderResourceView* none[2] = {}; ctx->PSSetShaderResources(0, 2, none);
        if (timeOnly) { printf("JOB %s %.4f %.4f 0\n", name.c_str(), best, med); fflush(stdout); continue; }
        D3D11_MAPPED_SUBRESOURCE m; CHECK(ctx->Map(rb.Get(), 0, D3D11_MAP_READ, 0, &m));
        printf("JOB %s %.4f %.4f %u\n", name.c_str(), best, med, W * H * 4);
        for (UINT y = 0; y < H; y++) fwrite((char*)m.pData + (size_t)y * m.RowPitch, 1, (size_t)W * 4, stdout);
        fflush(stdout); ctx->Unmap(rb.Get(), 0);
    }
    return 0;
}
