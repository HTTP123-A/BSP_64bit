// sky_render.cpp (ng2_sky) - draws the game's sky box offscreen with the real shader texts and the real sky_patch.h (cube, tile, constants), as the host does.
//   sky_render warp|hw JOBS     one command a line:
//   text PS VS LEVEL            the two texts (after patchAlphaTest); LEVEL 0 = as they are, 1 / 2 = through sky::apply
//   sky A.dds B.dds C.dds STEP  the pictures; STEP 1..3 = write our mark into them first (and read it back as the host does), 0 = a stock sky
//   patch NAME IN OUT SETTING   what compileCached does with a text; mark FILE   what the host reads in a picture
//   tone 0|1    lum X    rotate DEG    time SECONDS (game time)    travel UNITS (instead of time)
//   view YAW PITCH FOV W H OUT  one picture: OUT = uint32 w, h, then w * h * 3 floats (what the PS returns); FOV = vertical degrees
//   bench NAME PITCH FOV W H N  GPU time of N full pictures (timestamps), with hw only of use
// Built and used by tools/checks/sky_patch.py.
#define NOMINMAX
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include "sky_patch.h"
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "dxgi.lib")
using Microsoft::WRL::ComPtr;
static ComPtr<ID3D11Device> dev; static ComPtr<ID3D11DeviceContext> ctx;
[[noreturn]] static void die(const std::string& w) { std::cout << "ERROR " << w << std::endl; exit(3); }
static void ok(HRESULT h, const char* w) { if (FAILED(h)) die(std::string(w) + " " + std::to_string((long)h)); }
static std::vector<uint8_t> file(const std::string& p) { std::ifstream f(p, std::ios::binary); if (!f) die("no file " + p); return std::vector<uint8_t>((std::istreambuf_iterator<char>(f)), {}); }
static ComPtr<ID3DBlob> compile(const std::string& s, const char* target) {
    ComPtr<ID3DBlob> b, e; if (FAILED(D3DCompile(s.data(), s.size(), "sky", nullptr, nullptr, "main", target, D3DCOMPILE_OPTIMIZATION_LEVEL3 | D3DCOMPILE_ENABLE_STRICTNESS, 0, &b, &e))) die(std::string("COMPILE ") + (e ? (char*)e->GetBufferPointer() : "?"));
    if (e && e->GetBufferSize() > 1) std::cout << "WARNING " << (char*)e->GetBufferPointer() << "\n";
    return b;
}
static ComPtr<ID3D11Buffer> buffer(const void* p, UINT n, UINT bind) { D3D11_BUFFER_DESC d{n, D3D11_USAGE_DEFAULT, bind, 0, 0, 0}; D3D11_SUBRESOURCE_DATA s{p, 0, 0}; ComPtr<ID3D11Buffer> b; ok(dev->CreateBuffer(&d, p ? &s : nullptr, &b), "buffer"); return b; }

struct Face { int tex; float v[4][5]; };   // models/sky/skybox.mmod (skylib.faces): x y z in half widths, u v
static const Face kFaces[5] = {
    {2, {{-1, 0, -1, 0, .5f}, {1, 0, -1, 1, .5f}, {1, 1, -1, 1, 0}, {-1, 1, -1, 0, 0}}},
    {2, {{-1, 0, 1, 1, 1}, {-1, 1, 1, 1, .5f}, {1, 1, 1, 0, .5f}, {1, 0, 1, 0, 1}}},
    {1, {{-1, 0, -1, 1, 1}, {-1, 1, -1, 1, .5f}, {-1, 1, 1, 0, .5f}, {-1, 0, 1, 0, 1}}},
    {1, {{1, 0, -1, 0, .5f}, {1, 0, 1, 1, .5f}, {1, 1, 1, 1, 0}, {1, 1, -1, 0, 0}}},
    {0, {{-1, 1, -1, 0, 1}, {1, 1, -1, 1, 1}, {1, 1, 1, 1, 0}, {-1, 1, 1, 0, 0}}}};

int main(int argc, char** argv) {
    if (argc != 3) return 2;
    const bool hw = !strcmp(argv[1], "hw"); D3D_FEATURE_LEVEL fl = D3D_FEATURE_LEVEL_11_0;
    ok(D3D11CreateDevice(nullptr, hw ? D3D_DRIVER_TYPE_HARDWARE : D3D_DRIVER_TYPE_WARP, nullptr, 0, &fl, 1, D3D11_SDK_VERSION, &dev, nullptr, &ctx), "device");
    if (hw) { ComPtr<IDXGIDevice> x; dev.As(&x); ComPtr<IDXGIAdapter> a; x->GetAdapter(&a); DXGI_ADAPTER_DESC d; a->GetDesc(&d); std::wcout << L"adapter " << d.Description << std::endl; }
    ComPtr<ID3D11VertexShader> vs; ComPtr<ID3D11PixelShader> ps; ComPtr<ID3D11InputLayout> il;
    ComPtr<ID3D11ShaderResourceView> tex[3], cube, tile; float size[3] = {}; int step = 0, level = 0;
    float vsc[256][4] = {}, psc[256][4] = {}, fixV[28] = {}, fixP[28] = {}; double travel = 0; float rot = 0;
    psc[78][0] = 1; psc[34][1] = 0;
    auto cbV = buffer(nullptr, sizeof vsc, D3D11_BIND_CONSTANT_BUFFER), cbP = buffer(nullptr, sizeof psc, D3D11_BIND_CONSTANT_BUFFER), cbFV = buffer(fixV, sizeof fixV, D3D11_BIND_CONSTANT_BUFFER), cbFP = buffer(fixP, sizeof fixP, D3D11_BIND_CONSTANT_BUFFER), cbS = buffer(nullptr, 48, D3D11_BIND_CONSTANT_BUFFER);
    std::vector<float> verts; for (const Face& f : kFaces) for (int i : {0, 1, 2, 0, 2, 3}) { const float* q = f.v[i]; for (float x : {q[0] * 5000, q[1] * 5000, q[2] * 5000, 1.f, q[3], q[4], 0.f, 0.f}) verts.push_back(x); }
    auto vb = buffer(verts.data(), (UINT)(verts.size() * 4), D3D11_BIND_VERTEX_BUFFER);
    ComPtr<ID3D11SamplerState> point, wrap; D3D11_SAMPLER_DESC sd{}; sd.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT; sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP; sd.MaxLOD = D3D11_FLOAT32_MAX; ok(dev->CreateSamplerState(&sd, &point), "sampler");
    sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR; sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_WRAP; ok(dev->CreateSamplerState(&sd, &wrap), "sampler");
    ComPtr<ID3D11RasterizerState> rs; D3D11_RASTERIZER_DESC rd{}; rd.FillMode = D3D11_FILL_SOLID; rd.CullMode = D3D11_CULL_NONE; rd.DepthClipEnable = TRUE; ok(dev->CreateRasterizerState(&rd, &rs), "raster"); ctx->RSSetState(rs.Get());
    ComPtr<ID3D11DepthStencilState> ds; D3D11_DEPTH_STENCIL_DESC dd{}; ok(dev->CreateDepthStencilState(&dd, &ds), "depth"); ctx->OMSetDepthStencilState(ds.Get(), 0);

    auto draw = [&](float yaw, float pitch, float fov, UINT w, UINT h) {   // yaw = azimuth atan2(x, z), as the scene tables count it
        const float D = 3.14159265f / 180, cy = cosf(yaw * D), sy = sinf(yaw * D), cp = cosf(pitch * D), sp = sinf(pitch * D), t = 1 / tanf(fov * D / 2);
        const float R[3] = {cy, 0, -sy}, U[3] = {-sy * sp, cp, -cy * sp}, F[3] = {sy * cp, sp, cy * cp};
        for (int i = 0; i < 3; i++) { vsc[15][i] = R[i] * t * h / w; vsc[16][i] = U[i] * t; vsc[17][i] = F[i]; vsc[18][i] = F[i]; }
        vsc[15][3] = vsc[16][3] = vsc[18][3] = 0; vsc[17][3] = -1;
        const float c = cosf(rot * D), s = sinf(rot * D); const float W[3][4] = {{c, 0, s, 0}, {0, 1, 0, 0}, {-s, 0, c, 0}}; memcpy(vsc[77], W, 48);
        for (int i = 0; i < 4; i++) vsc[80][i] = 1; vsc[82][0] = vsc[82][1] = 1;
        ID3D11Buffer *bv[2] = {cbV.Get(), cbFV.Get()}, *bp[2] = {cbP.Get(), cbFP.Get()}; ctx->VSSetConstantBuffers(0, 2, bv); ctx->PSSetConstantBuffers(0, 2, bp);
        const bool on = level > 0 && step > 0; float k[12] = {}; if (on) sky::constants(travel, vsc[77], vsc[79], k);
        ctx->UpdateSubresource(cbS.Get(), 0, nullptr, k, 0, 0); if (level) ctx->PSSetConstantBuffers(10, 1, cbS.GetAddressOf());
        if (on) { ID3D11ShaderResourceView* v[2] = {cube.Get(), tile.Get()}; ctx->PSSetShaderResources(20, 2, v); ctx->PSSetSamplers(14, 1, wrap.GetAddressOf()); }
        ctx->VSSetShader(vs.Get(), nullptr, 0); ctx->PSSetShader(ps.Get(), nullptr, 0); ctx->IASetInputLayout(il.Get()); UINT st = 32, of = 0; ctx->IASetVertexBuffers(0, 1, vb.GetAddressOf(), &st, &of);
        ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST); ctx->PSSetSamplers(0, 1, point.GetAddressOf());
        for (int f = 0; f < 5; f++) {
            const float n = size[kFaces[f].tex]; psc[77][0] = psc[77][1] = n; vsc[87][0] = vsc[88][1] = vsc[89][0] = vsc[89][1] = 1 / n;   // cOffset0..3 (SkyBox_Construct)
            ctx->UpdateSubresource(cbV.Get(), 0, nullptr, vsc, 0, 0); ctx->UpdateSubresource(cbP.Get(), 0, nullptr, psc, 0, 0);
            ctx->PSSetShaderResources(0, 1, tex[kFaces[f].tex].GetAddressOf()); ctx->Draw(6, f * 6);
        }
    };
    auto target = [&](UINT w, UINT h, DXGI_FORMAT f, ComPtr<ID3D11Texture2D>& t) {
        D3D11_TEXTURE2D_DESC d{w, h, 1, 1, f, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_RENDER_TARGET, 0, 0}; ok(dev->CreateTexture2D(&d, nullptr, &t), "target");
        ComPtr<ID3D11RenderTargetView> v; ok(dev->CreateRenderTargetView(t.Get(), nullptr, &v), "view"); ctx->OMSetRenderTargets(1, v.GetAddressOf(), nullptr); const float z[4] = {}; ctx->ClearRenderTargetView(v.Get(), z);
        D3D11_VIEWPORT p{0, 0, (float)w, (float)h, 0, 1}; ctx->RSSetViewports(1, &p);
    };
    std::ifstream jobs(argv[2]); std::string line;
    while (std::getline(jobs, line)) {
        std::istringstream in(line); std::string cmd; in >> cmd; if (cmd.empty() || cmd[0] == '#') continue;
        if (cmd == "text") {
            std::string p, v; in >> p >> v >> level; auto a = file(p), b = file(v); std::string sp(a.begin(), a.end()), sv(b.begin(), b.end()), why;
            if (level && (!sky::apply("skybox0T3.pso.hlsl", sp, level, &why) || !sky::apply("skybox0T3.vso.hlsl", sv, 1, &why))) die("PATCH " + why);
            auto bp = compile(sp, "ps_5_0"), bv = compile(sv, "vs_5_0"); ok(dev->CreatePixelShader(bp->GetBufferPointer(), bp->GetBufferSize(), nullptr, &ps), "ps"); ok(dev->CreateVertexShader(bv->GetBufferPointer(), bv->GetBufferSize(), nullptr, &vs), "vs");
            const D3D11_INPUT_ELEMENT_DESC e[2] = {{"POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0}, {"TEXCOORD", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 16, D3D11_INPUT_PER_VERTEX_DATA, 0}};
            il.Reset(); ok(dev->CreateInputLayout(e, 2, bv->GetBufferPointer(), bv->GetBufferSize(), &il), "layout");
            ComPtr<ID3DBlob> dis; D3DDisassemble(bp->GetBufferPointer(), bp->GetBufferSize(), 0, nullptr, &dis); const std::string t((char*)dis->GetBufferPointer()); const size_t q = t.find("Approximately "); int reads = 0; std::istringstream lines(t); for (std::string l; std::getline(lines, l);) { const size_t c = l.find_first_not_of(" 0123456789:"); if (c != std::string::npos && !l.compare(c, 6, "sample")) reads++; }
            std::cout << "level " << level << " instructions " << (q == std::string::npos ? -1 : atoi(t.c_str() + q + 14)) << " reads " << reads << "\n";
        } else if (cmd == "sky") {
            std::string p[3]; in >> p[0] >> p[1] >> p[2] >> step; std::vector<uint8_t> d[3]; sky::Rgbe r[3];
            for (int i = 0; i < 3; i++) {
                d[i] = file(p[i]); UINT h, w; memcpy(&h, &d[i][12], 4); memcpy(&w, &d[i][16], 4); uint8_t* x = &d[i][128]; size[i] = (float)w;
                const bool has = sky::readMark(x, w).step != 0;   // sky_201..203 come marked; step 0 = drawn as a stock sky all the same
                if (step && !has) for (uint32_t t = 0; t < sky::kMarkTexels; t++) if (sky::markBits(step, i + 1) >> (23 - t) & 1) { for (int c = 0; c < 3; c++) x[t * 4 + c] /= 2; x[t * 4 + 3]++; }
                const sky::Mark m = sky::readMark(x, w); if ((step || !has) && (m.step != step || m.face != (step ? i + 1 : 0))) die("MARK " + p[i] + " read as step " + std::to_string(m.step) + " face " + std::to_string(m.face));
                r[i] = {x, w, h}; D3D11_TEXTURE2D_DESC td{w, h, 1, 1, DXGI_FORMAT_B8G8R8A8_UNORM, {1, 0}, D3D11_USAGE_IMMUTABLE, D3D11_BIND_SHADER_RESOURCE, 0, 0}; D3D11_SUBRESOURCE_DATA s{x, w * 4, 0};
                ComPtr<ID3D11Texture2D> t; ok(dev->CreateTexture2D(&td, &s, &t), "texture"); tex[i].Reset(); ok(dev->CreateShaderResourceView(t.Get(), nullptr, &tex[i]), "srv");
            }
            if (!step) continue;
            LARGE_INTEGER q0, q1, q2, f; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&q0);
            std::vector<uint32_t> c; if (!sky::buildCube(r[0], r[1], r[2], c)) die("CUBE"); QueryPerformanceCounter(&q1);
            std::vector<uint8_t> n; sky::buildTile(n); QueryPerformanceCounter(&q2);
            std::cout << "cube ms " << (q1.QuadPart - q0.QuadPart) * 1000.0 / f.QuadPart << " tile ms " << (q2.QuadPart - q1.QuadPart) * 1000.0 / f.QuadPart << "\n";
            D3D11_TEXTURE2D_DESC td{r[1].w, r[1].w, (UINT)sky::kCubeMips, 6, DXGI_FORMAT_R9G9B9E5_SHAREDEXP, {1, 0}, D3D11_USAGE_IMMUTABLE, D3D11_BIND_SHADER_RESOURCE, 0, D3D11_RESOURCE_MISC_TEXTURECUBE};
            std::vector<D3D11_SUBRESOURCE_DATA> s; for (int i = 0; i < 6 * sky::kCubeMips; i++) s.push_back({&c[sky::cubeAt(r[1].w, i / sky::kCubeMips, i % sky::kCubeMips)], (r[1].w >> i % sky::kCubeMips) * 4, 0});
            ComPtr<ID3D11Texture2D> t; ok(dev->CreateTexture2D(&td, s.data(), &t), "cube"); cube.Reset(); ok(dev->CreateShaderResourceView(t.Get(), nullptr, &cube), "cube srv");
            td = {sky::kTile, sky::kTile, (UINT)sky::kTileMips, 1, DXGI_FORMAT_R8G8_UNORM, {1, 0}, D3D11_USAGE_IMMUTABLE, D3D11_BIND_SHADER_RESOURCE, 0, 0}; s.clear(); for (int i = 0; i < sky::kTileMips; i++) s.push_back({&n[sky::tileAt(i)], (sky::kTile >> i) * 2, 0});
            t.Reset(); ok(dev->CreateTexture2D(&td, s.data(), &t), "tile"); tile.Reset(); ok(dev->CreateShaderResourceView(t.Get(), nullptr, &tile), "tile srv");
        } else if (cmd == "patch") {   // patch NAME IN OUT SETTING: what compileCached does with a text
            std::string n, i, o, why; int set; in >> n >> i >> o >> set; auto a = file(i); std::string t(a.begin(), a.end()); const int lv = sky::levelFor(n, set); const bool good = !lv || sky::apply(n, t, lv, &why);
            std::ofstream(o, std::ios::binary) << t; std::cout << "patch " << n << " " << set << " level " << lv << " " << (good ? "ok" : "REFUSED " + why) << "\n";
        } else if (cmd == "mark") {   // mark FILE: what the host reads in it
            std::string n; in >> n; auto a = file(n); UINT w; memcpy(&w, &a[16], 4); const sky::Mark m = sky::readMark(&a[128], w); std::cout << "mark " << n << " " << m.step << " " << m.face << "\n";
        } else if (cmd == "tone") { int t; in >> t; psc[34][1] = t ? 1.f : 0.f; } else if (cmd == "lum") in >> psc[78][0]; else if (cmd == "rotate") in >> rot;
        else if (cmd == "time") { double t; in >> t; travel = t * sky::speed(step ? step : 1); } else if (cmd == "travel") in >> travel;
        else if (cmd == "view") {
            float yaw, pitch, fov; UINT w, h; std::string out; in >> yaw >> pitch >> fov >> w >> h >> out; ComPtr<ID3D11Texture2D> t, st; target(w, h, DXGI_FORMAT_R32G32B32A32_FLOAT, t); draw(yaw, pitch, fov, w, h);
            D3D11_TEXTURE2D_DESC d; t->GetDesc(&d); d.Usage = D3D11_USAGE_STAGING; d.BindFlags = 0; d.CPUAccessFlags = D3D11_CPU_ACCESS_READ; ok(dev->CreateTexture2D(&d, nullptr, &st), "staging"); ctx->CopyResource(st.Get(), t.Get());
            D3D11_MAPPED_SUBRESOURCE m; ok(ctx->Map(st.Get(), 0, D3D11_MAP_READ, 0, &m), "map"); std::ofstream o(out, std::ios::binary); o.write((char*)&w, 4); o.write((char*)&h, 4); std::vector<float> row(w * 3);
            for (UINT y = 0; y < h; y++) { const float* p = (const float*)((char*)m.pData + (size_t)y * m.RowPitch); for (UINT x = 0; x < w; x++) for (int c = 0; c < 3; c++) row[x * 3 + c] = p[x * 4 + c]; o.write((char*)row.data(), w * 12); }
            ctx->Unmap(st.Get(), 0);
        } else if (cmd == "bench") {
            std::string name; float pitch, fov; UINT w, h; int n; in >> name >> pitch >> fov >> w >> h >> n; ComPtr<ID3D11Texture2D> t; target(w, h, DXGI_FORMAT_R16G16B16A16_FLOAT, t);
            ComPtr<ID3D11Query> dj, q[2]; D3D11_QUERY_DESC a{D3D11_QUERY_TIMESTAMP_DISJOINT, 0}, b{D3D11_QUERY_TIMESTAMP, 0}; dev->CreateQuery(&a, &dj); dev->CreateQuery(&b, &q[0]); dev->CreateQuery(&b, &q[1]); double best = 1e9, sum = 0; int good = 0;
            const ULONGLONG t0 = GetTickCount64();   // 0.3 s first: the card leaves its idle clock
            for (int i = 0; i < 40; i++) {
                ctx->Begin(dj.Get()); ctx->End(q[0].Get()); for (int k = 0; k < n; k++) draw(30.f + k, pitch, fov, w, h); ctx->End(q[1].Get()); ctx->End(dj.Get()); ctx->Flush();
                D3D11_QUERY_DATA_TIMESTAMP_DISJOINT j; UINT64 x[2]; while (ctx->GetData(dj.Get(), &j, sizeof j, 0) == S_FALSE) Sleep(1); for (int k = 0; k < 2; k++) while (ctx->GetData(q[k].Get(), &x[k], 8, 0) == S_FALSE) Sleep(1);
                if (j.Disjoint) continue; const double ms = (x[1] - x[0]) * 1000.0 / j.Frequency / n; if (GetTickCount64() - t0 < 300) { i = 0; continue; } if (i) { best = std::min(best, ms); sum += ms; good++; }
            }
            std::cout << "bench " << name << " ms " << (good ? sum / good : -1) << " best " << best << "\n";
        } else die("command " + cmd);
    }
    std::cout << "DONE" << std::endl;
    return 0;
}
