// picture.cpp - an offline picture of the hull decal pass (no game): a simple hull drawn with D3D11 WARP (the CPU rasteriser), then the SAME
// draw again with hull_decal_ps.hlsl bound as bsp_r4host_hulldecal.inl binds it (b8 draw constants from placeToLocal, b9 the decal list, blend
// dest x src RGB, depth EQUAL without depth write). Two poses of the ship (the second moved, turned 25 degrees, rolled 15 degrees): the marks
// must sit on the same hull places in both. Writes <prefix>_a.bmp and <prefix>_b.bmp.
//   picture.exe <hull_decal_ps.hlsl> <out prefix> [debug 0|1|2]
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include "../../../renderer/src/host_dx11/hull_decal_packet.h"
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")
using namespace hulldecal;

static const char* kSrc = R"(
cbuffer cbDX9 : register(b0) { float4 vp[4]; float4 world[3]; float4 eye; };
struct VI { float3 p : POSITION0; float3 n : NORMAL0; };
struct VO { float4 pos : SV_Position; float4 n : TEXCOORD0; float4 t1[7] : TEXCOORD1; float4 t8 : COLOR0; };
VO VS(VI i) {
    VO o = (VO)0; float4 p = float4(i.p, 1);
    o.t8 = float4(float3(dot(world[0].xyz, i.p), dot(world[1].xyz, i.p), dot(world[2].xyz, i.p)) + (float3(world[0].w, world[1].w, world[2].w) - eye.xyz), 0);
    float4 w = float4(dot(world[0], p), dot(world[1], p), dot(world[2], p), 1);
    o.pos = float4(dot(vp[0], w), dot(vp[1], w), dot(vp[2], w), dot(vp[3], w));
    o.n = float4(dot(world[0].xyz, i.n), dot(world[1].xyz, i.n), dot(world[2].xyz, i.n), 0);
    return o;
}
float4 PS(VO i) : SV_Target0 { float3 n = normalize(i.n.xyz); float l = 0.35 + 0.65 * saturate(dot(n, normalize(float3(0.4, 0.8, -0.3)))); return float4(float3(0.55, 0.57, 0.6) * l, 1); }
float4 PSSea(VO i) : SV_Target0 { return float4(0.08, 0.2, 0.3, 1); }
)";
struct V { float p[3], n[3]; };
static void quad(std::vector<V>& v, std::vector<uint32_t>& ix, const float* a, const float* b, const float* c, const float* d) {
    const float e1[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]}, e2[3] = {d[0] - a[0], d[1] - a[1], d[2] - a[2]};
    const float n[3] = {e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2], e1[0] * e2[1] - e1[1] * e2[0]};
    const uint32_t s = (uint32_t)v.size(); const float* q[4] = {a, b, c, d};
    for (const float* p : q) v.push_back({{p[0], p[1], p[2]}, {n[0], n[1], n[2]}});
    const uint32_t k[6] = {0, 1, 2, 0, 2, 3}; for (uint32_t x : k) ix.push_back(s + x);
}
// a hull: 200 m, beam 24 m, keel -8 m, deck +10 m, pointed ends; a box superstructure amidships
static void hull(std::vector<V>& v, std::vector<uint32_t>& ix) {
    const float K = -8.f, D = 10.f; const float zs[5] = {-100.f, -70.f, 0.f, 70.f, 100.f}, hw[5] = {0.f, 12.f, 12.f, 12.f, 0.f};
    for (int i = 0; i < 4; ++i) for (int side = -1; side <= 1; side += 2) {
        const float a[3] = {side * hw[i], K, zs[i]}, b[3] = {side * hw[i + 1], K, zs[i + 1]}, c[3] = {side * hw[i + 1], D, zs[i + 1]}, d[3] = {side * hw[i], D, zs[i]};
        const float e[3] = {0, D, zs[i]}, f[3] = {0, D, zs[i + 1]};
        quad(v, ix, a, b, c, d); quad(v, ix, d, c, f, e);
    }
    const float x0 = -6, x1 = 6, y0 = D, y1 = D + 12, z0 = -20, z1 = 25;
    const float p[8][3] = {{x0, y0, z0}, {x1, y0, z0}, {x1, y1, z0}, {x0, y1, z0}, {x0, y0, z1}, {x1, y0, z1}, {x1, y1, z1}, {x0, y1, z1}};
    quad(v, ix, p[1], p[5], p[6], p[2]); quad(v, ix, p[4], p[0], p[3], p[7]); quad(v, ix, p[3], p[2], p[6], p[7]); quad(v, ix, p[5], p[4], p[7], p[6]); quad(v, ix, p[0], p[1], p[2], p[3]);
}
static void pose(float yaw, float pitch, float roll, float px, float py, float pz, float m[12]) {
    const double cy = cos(yaw), sy = sin(yaw), cp = cos(pitch), sp = sin(pitch), cr = cos(roll), sr = sin(roll);
    const double R[3][3] = {{cy * cr + sy * sp * sr, -cy * sr + sy * sp * cr, sy * cp}, {cp * sr, cp * cr, -sp}, {-sy * cr + cy * sp * sr, sy * sr + cy * sp * cr, cy * cp}};
    for (int a = 0; a < 3; ++a) for (int i = 0; i < 3; ++i) m[3 * a + i] = (float)R[i][a];
    m[9] = px; m[10] = py; m[11] = pz;
}
static void camera(const float eye[3], const float at[3], float asp, float vp[4][4]) {
    double f[3] = {at[0] - eye[0], at[1] - eye[1], at[2] - eye[2]}; double l = sqrt(f[0] * f[0] + f[1] * f[1] + f[2] * f[2]); for (double& x : f) x /= l;
    double r[3] = {f[2], 0, -f[0]}; l = sqrt(r[0] * r[0] + r[2] * r[2]); r[0] /= l; r[2] /= l;
    const double u[3] = {f[1] * r[2] - f[2] * r[1], f[2] * r[0] - f[0] * r[2], f[0] * r[1] - f[1] * r[0]};
    const double n = 2.0, fa = 20000.0, t = 1.0 / tan(0.5 * 40.0 * 3.14159265 / 180.0);
    M4 view{}; for (int i = 0; i < 3; ++i) { view.a[0][i] = r[i]; view.a[1][i] = u[i]; view.a[2][i] = f[i]; }
    view.a[0][3] = -(r[0] * eye[0] + r[1] * eye[1] + r[2] * eye[2]); view.a[1][3] = -(u[0] * eye[0] + u[1] * eye[1] + u[2] * eye[2]); view.a[2][3] = -(f[0] * eye[0] + f[1] * eye[1] + f[2] * eye[2]); view.a[3][3] = 1;
    M4 proj{}; proj.a[0][0] = t / asp; proj.a[1][1] = t; proj.a[2][2] = fa / (fa - n); proj.a[2][3] = -n * fa / (fa - n); proj.a[3][2] = 1;
    const M4 v = mul(proj, view); for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j) vp[i][j] = (float)v.a[i][j];
}
static float half(uint16_t h) { const uint32_t s = (h >> 15) & 1, e = (h >> 10) & 31, f = h & 1023; float v = e == 0 ? f / 1024.f * 6.1035e-5f : ldexpf(1.f + f / 1024.f, (int)e - 15); return s ? -v : v; }
static void bmp(const char* path, const std::vector<uint8_t>& rgb, int w, int h) {
    FILE* f = fopen(path, "wb"); if (!f) return;
    const int row = w * 3, pad = (4 - row % 4) % 4, size = 54 + (row + pad) * h;
    uint8_t hd[54] = {'B', 'M'}; memcpy(hd + 2, &size, 4); hd[10] = 54; hd[14] = 40; memcpy(hd + 18, &w, 4); memcpy(hd + 22, &h, 4); hd[26] = 1; hd[28] = 24;
    fwrite(hd, 1, 54, f); const uint8_t z[3] = {};
    for (int y = h - 1; y >= 0; --y) { for (int x = 0; x < w; ++x) { const uint8_t* p = &rgb[(size_t)(y * w + x) * 3]; const uint8_t c[3] = {p[2], p[1], p[0]}; fwrite(c, 1, 3, f); } fwrite(z, 1, pad, f); }
    fclose(f);
}
#define OK(x) do { if (FAILED(x)) { printf("failed: %s\n", #x); return 1; } } while (0)
int main(int argc, char** argv) {
    if (argc < 3) { printf("picture.exe <hull_decal_ps.hlsl> <out prefix> [debug]\n"); return 2; }
    const int dbg = argc > 3 ? atoi(argv[3]) : 0; const int W = 1280, H = 720;
    ID3D11Device* dev; ID3D11DeviceContext* ctx;
    OK(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &dev, nullptr, &ctx));
    ID3DBlob *bv, *bp, *bs, *bd, *err = nullptr;
    OK(D3DCompile(kSrc, strlen(kSrc), "s", nullptr, nullptr, "VS", "vs_5_0", 0, 0, &bv, &err)); OK(D3DCompile(kSrc, strlen(kSrc), "s", nullptr, nullptr, "PS", "ps_5_0", 0, 0, &bp, &err));
    OK(D3DCompile(kSrc, strlen(kSrc), "s", nullptr, nullptr, "PSSea", "ps_5_0", 0, 0, &bs, &err));
    wchar_t wpath[MAX_PATH]; MultiByteToWideChar(CP_UTF8, 0, argv[1], -1, wpath, MAX_PATH);
    if (FAILED(D3DCompileFromFile(wpath, nullptr, nullptr, "PS_HullDecal", "ps_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &bd, &err))) { printf("decal PS: %s\n", err ? (const char*)err->GetBufferPointer() : "?"); return 1; }
    ID3D11VertexShader* vs; ID3D11PixelShader *ps, *psSea, *psDecal;
    OK(dev->CreateVertexShader(bv->GetBufferPointer(), bv->GetBufferSize(), nullptr, &vs)); OK(dev->CreatePixelShader(bp->GetBufferPointer(), bp->GetBufferSize(), nullptr, &ps));
    OK(dev->CreatePixelShader(bs->GetBufferPointer(), bs->GetBufferSize(), nullptr, &psSea)); OK(dev->CreatePixelShader(bd->GetBufferPointer(), bd->GetBufferSize(), nullptr, &psDecal));
    D3D11_INPUT_ELEMENT_DESC ie[2] = {{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0}, {"NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0}};
    ID3D11InputLayout* il; OK(dev->CreateInputLayout(ie, 2, bv->GetBufferPointer(), bv->GetBufferSize(), &il));
    std::vector<V> verts; std::vector<uint32_t> idx; hull(verts, idx); const UINT hullIdx = (UINT)idx.size();
    { const float a[3] = {-3000, 0, -3000}, b[3] = {-3000, 0, 3000}, c[3] = {3000, 0, 3000}, d[3] = {3000, 0, -3000}; quad(verts, idx, a, b, c, d); }
    D3D11_BUFFER_DESC vd{(UINT)(verts.size() * sizeof(V)), D3D11_USAGE_DEFAULT, D3D11_BIND_VERTEX_BUFFER}; D3D11_SUBRESOURCE_DATA vi{verts.data()};
    D3D11_BUFFER_DESC idd{(UINT)(idx.size() * 4), D3D11_USAGE_DEFAULT, D3D11_BIND_INDEX_BUFFER}; D3D11_SUBRESOURCE_DATA ii{idx.data()};
    ID3D11Buffer *vb, *ib; OK(dev->CreateBuffer(&vd, &vi, &vb)); OK(dev->CreateBuffer(&idd, &ii, &ib));
    D3D11_TEXTURE2D_DESC td{(UINT)W, (UINT)H, 1, 1, DXGI_FORMAT_R16G16B16A16_FLOAT, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_RENDER_TARGET};
    ID3D11Texture2D *rt, *dt, *st; ID3D11RenderTargetView* rtv; ID3D11DepthStencilView* dsv;
    OK(dev->CreateTexture2D(&td, nullptr, &rt)); OK(dev->CreateRenderTargetView(rt, nullptr, &rtv));
    td.Format = DXGI_FORMAT_D24_UNORM_S8_UINT; td.BindFlags = D3D11_BIND_DEPTH_STENCIL; OK(dev->CreateTexture2D(&td, nullptr, &dt)); OK(dev->CreateDepthStencilView(dt, nullptr, &dsv));
    td.Format = DXGI_FORMAT_R16G16B16A16_FLOAT; td.BindFlags = 0; td.Usage = D3D11_USAGE_STAGING; td.CPUAccessFlags = D3D11_CPU_ACCESS_READ; OK(dev->CreateTexture2D(&td, nullptr, &st));
    D3D11_BLEND_DESC bdsc{}; bdsc.IndependentBlendEnable = TRUE;   // the host's decal states
    bdsc.RenderTarget[0] = {TRUE, D3D11_BLEND_ZERO, D3D11_BLEND_SRC_COLOR, D3D11_BLEND_OP_ADD, D3D11_BLEND_ZERO, D3D11_BLEND_ONE, D3D11_BLEND_OP_ADD, D3D11_COLOR_WRITE_ENABLE_RED | D3D11_COLOR_WRITE_ENABLE_GREEN | D3D11_COLOR_WRITE_ENABLE_BLUE};
    for (int i = 1; i < 8; i++) bdsc.RenderTarget[i].RenderTargetWriteMask = 0;
    ID3D11BlendState* bsm; OK(dev->CreateBlendState(&bdsc, &bsm));
    D3D11_DEPTH_STENCIL_DESC dd{}; dd.DepthEnable = TRUE; dd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL; dd.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    ID3D11DepthStencilState *dsGame, *dsEq; OK(dev->CreateDepthStencilState(&dd, &dsGame));
    dd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO; dd.DepthFunc = D3D11_COMPARISON_EQUAL; OK(dev->CreateDepthStencilState(&dd, &dsEq));
    D3D11_RASTERIZER_DESC rd{D3D11_FILL_SOLID, D3D11_CULL_NONE, FALSE, 0, 0, 0, TRUE}; ID3D11RasterizerState* rs; OK(dev->CreateRasterizerState(&rd, &rs));
    D3D11_BUFFER_DESC cd{80, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER}; ID3D11Buffer *cbDraw, *cbShip, *cbVs;
    OK(dev->CreateBuffer(&cd, nullptr, &cbDraw)); cd.ByteWidth = 128; OK(dev->CreateBuffer(&cd, nullptr, &cbVs)); cd.ByteWidth = kMostPerShip * 3 * 16; OK(dev->CreateBuffer(&cd, nullptr, &cbShip));
    // hits made on pose A (as the game: world place -> body-local); two of them started fires that burned 12 s
    float A[12]; pose(0.5f, 0.0f, 0.06f, 0.f, 0.3f, 0.f, A);
    struct Shot { float local[3], way[3]; uint8_t kind; float cal; bool fire; };
    const Shot shots[] = {{{12, 4, 40}, {-1, -0.15f, 0.1f}, kAP, 203, false}, {{12, 6, 10}, {-1, -0.3f, 0}, kHE, 152, true}, {{12, 2, -35}, {-1, -0.2f, -0.2f}, kHE, 356, false},
                          {{12, 0.2f, -5}, {-1, 0, 0}, kTorpedo, 0, false}, {{6, 14, 0}, {-1, -0.2f, 0.1f}, kHE, 127, false}, {{12, 7, 60}, {-1, -0.1f, 0}, kAP, 356, false},
                          {{12, 3, -62}, {-1, -0.4f, 0}, kBomb, 0, true}};
    Settings set; ShipDecals s;
    for (const Shot& sh : shots) {
        float place[3], way[3]; toWorld(A, sh.local, place); for (int i = 0; i < 3; ++i) way[i] = sh.way[0] * A[i] + sh.way[1] * A[3 + i] + sh.way[2] * A[6 + i];
        Decal d; if (decalOf(hitOf(A, place, way, sh.kind, sh.cal, 400.f, sh.fire, 24.f), set, &d)) add(s, d, set.cap);
    }
    for (int i = 0; i < 360; ++i) growSoot(s, 1.f / 30.f, true, true);
    float c[kMostPerShip * 3][4] = {};
    for (int i = 0; i < s.count; ++i) {   // as shipCb() of the host
        const Decal& d = s.d[i]; float ax = d.nx / 127.f, ay = d.ny / 127.f, az = d.nz / 127.f; const float l = sqrtf(ax * ax + ay * ay + az * az); ax /= l; ay /= l; az /= l;
        const float r0[4] = {d.x, d.y, d.z, d.radius}, r1[4] = {ax, ay, az, d.soot}, r2[4] = {(float)(d.kind & kKindMask), d.strength, (d.seed & 0xFFFF) / 65536.f, (d.kind & kFire) ? 1.f : 0.f};
        memcpy(c[3 * i], r0, 16); memcpy(c[3 * i + 1], r1, 16); memcpy(c[3 * i + 2], r2, 16);
    }
    ctx->UpdateSubresource(cbShip, 0, nullptr, c, 0, 0);
    float B[12]; pose(0.5f + 0.44f, -0.02f, -0.26f, 300.f, 1.0f, 500.f, B);
    const float* poses[2] = {A, B}; const char* names[2] = {"a", "b"};
    for (int k = 0; k < 2; ++k) {
        const float* m = poses[k];
        const float side[3] = {160.f, 30.f, 30.f}; float eye[3]; toWorld(m, side, eye); eye[1] = 40.f;
        const float aim[3] = {0.f, 2.f, 0.f}; float at[3]; toWorld(m, aim, at);
        float vp[4][4]; camera(eye, at, (float)W / H, vp);
        float cbv[8][4] = {}; memcpy(cbv[7], eye, 12); memcpy(cbv, vp, 64); for (int i = 0; i < 3; ++i) { cbv[4 + i][0] = m[i]; cbv[4 + i][1] = m[3 + i]; cbv[4 + i][2] = m[6 + i]; cbv[4 + i][3] = m[9 + i]; }
        float cbs[8][4] = {}; memcpy(cbs, vp, 64); const float I[3][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}}; memcpy(cbs[4], I, 48);
        const float clear[4] = {0.55f, 0.65f, 0.75f, 1}; ctx->ClearRenderTargetView(rtv, clear); ctx->ClearDepthStencilView(dsv, D3D11_CLEAR_DEPTH, 1.f, 0);
        D3D11_VIEWPORT v{0, 0, (float)W, (float)H, 0, 1}; ctx->RSSetViewports(1, &v); ctx->RSSetState(rs);
        ctx->OMSetRenderTargets(1, &rtv, dsv); ctx->IASetInputLayout(il); ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        UINT stv = sizeof(V), of = 0; ctx->IASetVertexBuffers(0, 1, &vb, &stv, &of); ctx->IASetIndexBuffer(ib, DXGI_FORMAT_R32_UINT, 0);
        ctx->VSSetShader(vs, nullptr, 0); ctx->VSSetConstantBuffers(0, 1, &cbVs); ctx->OMSetDepthStencilState(dsGame, 0); ctx->OMSetBlendState(nullptr, nullptr, ~0u);
        ctx->UpdateSubresource(cbVs, 0, nullptr, cbs, 0, 0); ctx->PSSetShader(psSea, nullptr, 0); ctx->DrawIndexed(6, hullIdx, 0);
        ctx->UpdateSubresource(cbVs, 0, nullptr, cbv, 0, 0); ctx->PSSetShader(ps, nullptr, 0); ctx->DrawIndexed(hullIdx, 0, 0);
        struct { float P[3][4]; float n[4]; float f[4]; } cb{};   // afterDraw() of the host
        if (!placeToLocal(frameOf(m), eye, cb.P)) { printf("singular\n"); return 1; }
        cb.n[0] = (float)s.count; cb.n[1] = 3; cb.n[2] = 1; cb.n[3] = (float)dbg; cb.f[0] = 1;
        ctx->UpdateSubresource(cbDraw, 0, nullptr, &cb, 0, 0);
        ID3D11Buffer* cbs2[2] = {cbDraw, cbShip}; ctx->PSSetConstantBuffers(8, 2, cbs2);
        ctx->PSSetShader(psDecal, nullptr, 0); ctx->OMSetBlendState(bsm, nullptr, ~0u); ctx->OMSetDepthStencilState(dsEq, 0);
        ctx->DrawIndexed(hullIdx, 0, 0);
        ctx->CopyResource(st, rt); D3D11_MAPPED_SUBRESOURCE ms; OK(ctx->Map(st, 0, D3D11_MAP_READ, 0, &ms));
        std::vector<uint8_t> out((size_t)W * H * 3);
        for (int y = 0; y < H; ++y) for (int x = 0; x < W; ++x) {
            const uint16_t* p = (const uint16_t*)((const uint8_t*)ms.pData + y * ms.RowPitch) + 4 * x;
            for (int ch = 0; ch < 3; ++ch) { float q = half(p[ch]); q = q < 0 ? 0 : q > 1 ? 1 : powf(q, 1.f / 2.2f); out[(size_t)(y * W + x) * 3 + ch] = (uint8_t)(q * 255.f + 0.5f); }
        }
        ctx->Unmap(st, 0);
        char path[MAX_PATH]; snprintf(path, sizeof path, "%s_%s.bmp", argv[2], names[k]); bmp(path, out, W, H);
        printf("picture: %s (%d marks; %s)\n", path, s.count, k ? "ship moved 580 m, turned 25 deg, rolled 15 deg" : "pose of the hits");
    }
    return 0;
}
