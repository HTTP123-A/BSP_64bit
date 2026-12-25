// parts_gpu_test.cpp - the parts shader itself (hull_decal_ps.hlsl PS_HullDecalParts) on D3D11 WARP, the CPU rasteriser: a hull, a turret and its guns in one
// draw with a palette of three world matrices, as the game's "indexed" ship shaders. The hits come with the turret ahead; then the ship has moved, turned and
// rolled and the turret has trained 50 degrees and raised its guns 25. The camera stands at the same place of the TURRET both times, so the turret's picture
// is the same and every pixel of its marks must be the same: place, edge, rays and noise. Then the same for a gun and for the hull (alpha = the part of a pixel).
// The vertex shader is written as the game's are and patched by the renderer's own hull_decal_vs.h (t8: place from the camera, bone); all is drawn without and with
// the renderer's wire geometry shader (thin_aa.inl kGs, taken from its source by run.py), 0 and 12 km from the map's centre. Depth EQUAL; the pass is
// drawPartsPassRestoring on a real device context.
//   parts_gpu_test.exe <hull_decal_ps.hlsl>      plant 12: the motion of the parts is ignored (must fail); 17: the constants of the bones one off (must fail)
//   19: the geometry shader does not hand the bone on, as it did not SV_PrimitiveID (must fail)
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <cstdio>
#define HULL_DECALS_SCENE_PARTS
#include "scene.h"
#include "../../../renderer/src/host_dx11/hull_decal_vs.h"
#include "thin_gs_text.h"   // kCb, kGs of thin_aa.inl (run.py)
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")
using namespace hulldecal; using namespace scene;
static const char* kSrc = R"(
cbuffer cbDX9 : register(b0) { float4 C[256]; };
float4 crel(int i) { return C[i]; }
struct DX9VO { float4 pos : SV_Position; float4 t0 : TEXCOORD0; float4 t1 : TEXCOORD1; float4 t2 : TEXCOORD2; float4 t3 : TEXCOORD3; float4 t4 : TEXCOORD4; float4 t5 : TEXCOORD5; float4 t6 : TEXCOORD6; float4 t7 : TEXCOORD7; float4 t8 : COLOR0; float4 cd0 : SV_ClipDistance0; float2 cd1 : SV_ClipDistance1; };
struct VSIN { float4 v0 : POSITION0; uint4 v3 : BLENDINDICES0; };
DX9VO main(VSIN IN) {
    DX9VO OUT = (DX9VO)0;
    float4 r0 = 0;
    float4 r1 = float4(IN.v0.xyz, 1.0);
    float4 r2 = 0;
    int4 a0 = 0;
    a0.x = ((int4)round(IN.v3.xxxx * 3.0)).x;
    r2.y = dot(r1.xyzw, crel(78 + a0.x).xyzw);
    r2.x = dot(r1.xyzw, crel(77 + a0.x).xyzw);
    r2.z = dot(r1.xyzw, crel(79 + a0.x).xyzw);
    a0.x = 0;
    r2.w = 1.0;
    r0.x = dot(r2.xyzw, C[15].xyzw);
    r0.y = dot(r2.xyzw, C[16].xyzw);
    r0.z = dot(r2.xyzw, C[17].xyzw);
    r0.w = dot(r2.xyzw, C[18].xyzw);
    OUT.pos = r0;
    OUT.t0 = float4(IN.v3.x + 1.0, 0, 0, 0);
    OUT.t7 = float4(r2.xyz, 0);
    OUT.cd0 = 1; OUT.cd1 = 1;
    return OUT;
}
float4 PS(float4 pos : SV_Position, nointerpolation float4 t0 : TEXCOORD0) : SV_Target0 { return float4(1, 1, 1, t0.x); }
)";
#define OK(x) do { if (FAILED(x)) { printf("failed: %s\n", #x); return 2; } } while (0)
static int failures = 0; static void expect(bool ok, const char* what, double a, double b) { if (!ok) { ++failures; printf("FAIL %s (%g, %g)\n", what, a, b); } }
int main(int argc, char** argv) {
    if (argc < 2) return 2; const int W = 640, H = 360; ID3D11Device* dev; ID3D11DeviceContext* ctx;
    OK(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &dev, nullptr, &ctx));
    ID3DBlob *bv, *bp, *bg, *bd[2], *err = nullptr; std::string text = kSrc, gsText = std::string(kCb) + kGs; if (!addPlace(text, drawClass("gunindexed0T3.vso"))) { printf("FAIL the vertex shader takes no place\n"); return 1; }
#if HULL_DECALS_PLANT == 19
    { const std::string at = "os.Append(o0);"; gsText.insert(gsText.find(at), "o0.t8.w = 0; o1.t8.w = 0; o2.t8.w = 0; "); }
#endif
     OK(D3DCompile(text.data(), text.size(), "s", nullptr, nullptr, "main", "vs_5_0", 0, 0, &bv, &err)); OK(D3DCompile(text.data(), text.size(), "s", nullptr, nullptr, "PS", "ps_5_0", 0, 0, &bp, &err));
    OK(D3DCompile(gsText.data(), gsText.size(), "g", nullptr, nullptr, "main", "gs_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &bg, &err)); ID3D11GeometryShader* gs; OK(dev->CreateGeometryShader(bg->GetBufferPointer(), bg->GetBufferSize(), nullptr, &gs));
    wchar_t path[MAX_PATH]; MultiByteToWideChar(CP_UTF8, 0, argv[1], -1, path, MAX_PATH); const char* entry[2] = {"PS_HullDecal", "PS_HullDecalParts"}; ID3D11PixelShader *ps, *decal[2]; ID3D11VertexShader* vs;
    for (int i = 0; i < 2; ++i) { if (FAILED(D3DCompileFromFile(path, nullptr, nullptr, entry[i], "ps_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &bd[i], &err))) { printf("%s: %s\n", entry[i], err ? (const char*)err->GetBufferPointer() : "?"); return 2; } OK(dev->CreatePixelShader(bd[i]->GetBufferPointer(), bd[i]->GetBufferSize(), nullptr, &decal[i])); }
    OK(dev->CreateVertexShader(bv->GetBufferPointer(), bv->GetBufferSize(), nullptr, &vs)); OK(dev->CreatePixelShader(bp->GetBufferPointer(), bp->GetBufferSize(), nullptr, &ps));
    const Mesh mesh = shipShape(true); struct V { float p[3]; uint8_t b[4]; }; std::vector<V> v(mesh.bone.size()); for (size_t i = 0; i < v.size(); ++i) { memcpy(v[i].p, &mesh.pos[3 * i], 12); v[i].b[0] = mesh.bone[i]; v[i].b[1] = v[i].b[2] = v[i].b[3] = 0; }
    const D3D11_INPUT_ELEMENT_DESC ie[2] = {{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0}, {"BLENDINDICES", 0, DXGI_FORMAT_R8G8B8A8_UINT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0}}; ID3D11InputLayout* il; OK(dev->CreateInputLayout(ie, 2, bv->GetBufferPointer(), bv->GetBufferSize(), &il));
    auto buffer = [&](UINT bytes, UINT bind, const void* data) { D3D11_BUFFER_DESC d{bytes, D3D11_USAGE_DEFAULT, bind}; D3D11_SUBRESOURCE_DATA s{data}; ID3D11Buffer* b = nullptr; dev->CreateBuffer(&d, data ? &s : nullptr, &b); return b; };
    Geo geo; if (!shipMesh(geo, true)) return 2; ID3D11Buffer *vb = buffer((UINT)(v.size() * sizeof(V)), D3D11_BIND_VERTEX_BUFFER, v.data()), *ib = buffer((UINT)mesh.idx.size() * 4, D3D11_BIND_INDEX_BUFFER, mesh.idx.data()),
        *cbVs = buffer(256 * 16, D3D11_BIND_CONSTANT_BUFFER, nullptr), *cbThin = buffer(64, D3D11_BIND_CONSTANT_BUFFER, nullptr), *cbDraw = buffer(80, D3D11_BIND_CONSTANT_BUFFER, nullptr), *cbShip = buffer(kMostPerShip * 48, D3D11_BIND_CONSTANT_BUFFER, nullptr), *cbParts = buffer(sizeof(PartsCb), D3D11_BIND_CONSTANT_BUFFER, nullptr);
    const float thin[16] = {W * 0.5f, H * 0.5f, 1.f, 0.1f, 6.f, 0, 0, 1.5f}; ctx->UpdateSubresource(cbThin, 0, nullptr, thin, 0, 0);
    D3D11_TEXTURE2D_DESC td{(UINT)W, (UINT)H, 1, 1, DXGI_FORMAT_R32G32B32A32_FLOAT, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_RENDER_TARGET}; ID3D11Texture2D *rt, *dt, *st; ID3D11RenderTargetView* rtv; ID3D11DepthStencilView* dsv; OK(dev->CreateTexture2D(&td, nullptr, &rt)); OK(dev->CreateRenderTargetView(rt, nullptr, &rtv));
    td.BindFlags = 0; td.Usage = D3D11_USAGE_STAGING; td.CPUAccessFlags = D3D11_CPU_ACCESS_READ; OK(dev->CreateTexture2D(&td, nullptr, &st)); td.Usage = D3D11_USAGE_DEFAULT; td.CPUAccessFlags = 0; td.Format = DXGI_FORMAT_D24_UNORM_S8_UINT; td.BindFlags = D3D11_BIND_DEPTH_STENCIL; OK(dev->CreateTexture2D(&td, nullptr, &dt)); OK(dev->CreateDepthStencilView(dt, nullptr, &dsv));
    D3D11_BLEND_DESC bdsc{}; bdsc.RenderTarget[0] = {TRUE, D3D11_BLEND_ZERO, D3D11_BLEND_SRC_COLOR, D3D11_BLEND_OP_ADD, D3D11_BLEND_ZERO, D3D11_BLEND_ONE, D3D11_BLEND_OP_ADD, 7}; ID3D11BlendState* multiply; OK(dev->CreateBlendState(&bdsc, &multiply));
    D3D11_DEPTH_STENCIL_DESC dd{}; dd.DepthEnable = TRUE; dd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL; dd.DepthFunc = D3D11_COMPARISON_LESS_EQUAL; ID3D11DepthStencilState *less, *equal; OK(dev->CreateDepthStencilState(&dd, &less)); dd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO; dd.DepthFunc = D3D11_COMPARISON_EQUAL; OK(dev->CreateDepthStencilState(&dd, &equal));
    D3D11_RASTERIZER_DESC rd{D3D11_FILL_SOLID, D3D11_CULL_NONE, FALSE, 0, 0, 0, TRUE}; ID3D11RasterizerState* rs; OK(dev->CreateRasterizerState(&rd, &rs));
    // marks: on the turret's side, on its roof (straight down: the pattern's frame falls back to the ship's z), on a gun, on the hull under it
    struct Shot { int bone; float p[3], n[3]; uint8_t kind; float mm; }; const Shot shots[] = {{1, {4.5f, 1.5f, 1.f}, {1, 0.1f, 0.2f}, kHE, 127}, {1, {1.f, 3.f, -1.f}, {0, 1, 0}, kHE, 100}, {2, {2.4f, 0.f, 6.f}, {1, 0, 0}, kAP, 100}, {0, {12.f, 7.f, 47.f}, {1, 0.2f, 0}, kHE, 203}};
    const Pose base0 = turret({0, 10, 45}, 0), gun0 = guns(base0, 0); const Pose* then[3]; const Pose hull0 = still(); then[0] = &hull0; then[1] = &base0; then[2] = &gun0; std::vector<Decal> marks; Settings set;
    for (const Shot& s : shots) { const Pose& q = *then[s.bone]; Hit h{}; for (int i = 0; i < 3; ++i) { h.local[i] = q.r[i][0] * s.p[0] + q.r[i][1] * s.p[1] + q.r[i][2] * s.p[2] + q.r[i][3]; h.way[i] = -(q.r[i][0] * s.n[0] + q.r[i][1] * s.n[1] + q.r[i][2] * s.n[2]); } h.kind = s.kind; h.calibreMm = s.mm; Decal d; if (decalOf(h, set, &d)) marks.push_back(d); }
    float c[kMostPerShip * 3][4] = {}; for (size_t i = 0; i < marks.size(); ++i) { const Decal& d = marks[i]; float a[3] = {d.nx / 127.f, d.ny / 127.f, d.nz / 127.f}; const float l = std::sqrt(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]); const float r[3][4] = {{d.x, d.y, d.z, d.radius}, {a[0] / l, a[1] / l, a[2] / l, 0}, {(float)(d.kind & kKindMask), d.strength, (d.seed & 0xFFFF) / 65536.f, 0}}; memcpy(c[3 * i], r, sizeof r); }
    ctx->UpdateSubresource(cbShip, 0, nullptr, c, 0, 0);
    for (int with = 0; with < 4; ++with) {                                  // bit 0: the wire geometry shader is bound; bit 1: far out
    const float out = with & 2 ? 12000.f : 0.f; ctx->GSSetShader(with & 1 ? gs : nullptr, nullptr, 0); ctx->GSSetConstantBuffers(7, 1, &cbThin); printf("%s geometry shader, %.0f km out\n", with & 1 ? "with the wire" : "without", out / 1000);
    ShipParts parts; parts.marks.take(marks.data(), (int)marks.size()); static Plan plan; plan = Plan{}; std::vector<float> pic[3][2], part[3][2]; const char* const name[3] = {"turret", "gun", "hull"}; const int ride[3] = {1, 2, 0};
    for (int view = 0; view < 3; ++view) for (int n = 0; n < 2; ++n) {     // the camera goes with the turret, a gun, the hull; n 0: at the hits, 1: afterwards
        float m[12]; pose(n ? 0.9f : 0.4f, n ? -0.02f : 0.01f, n ? -0.2f : 0.05f, out + (n ? 700.f : 100.f), 0.5f, -out + (n ? 900.f : 50.f), m); const Pose base = turret({0, 10, 45}, n ? 50 : 0), gun = guns(base, n ? 25 : 0); const Pose* now[3] = {&hull0, &base, &gun};
        struct { float r[256][4]; } cv{}; float (*const cw)[4] = cv.r + kPaletteReg; float vpNow[4][4]; for (int b = 0; b < 3; ++b) toRegs(m, *now[b], cw + 3 * b);
        // the camera rides on the turret (or hull): the view is made in the part's own axes, then taken into the world
        const float eye[3][3] = {{16.f, 9.f, 9.f}, {9.f, 2.f, 7.f}, {45.f, 8.f, 60.f}}, at[3][3] = {{0.f, 1.5f, 1.f}, {2.4f, 0.f, 6.f}, {12.f, 6.f, 47.f}}; float local[4][4]; camera(eye[view], at[view], local); double wr[3][3], iw[3][3]; const float (*W3)[4] = cw + 3 * ride[view]; for (int i = 0; i < 3; ++i) for (int k = 0; k < 3; ++k) wr[i][k] = W3[i][k]; if (!invert3(wr, iw)) return 2;
        M4 L{}, I{}; for (int i = 0; i < 4; ++i) for (int k = 0; k < 4; ++k) L.a[i][k] = local[i][k]; for (int i = 0; i < 3; ++i) { for (int k = 0; k < 3; ++k) { I.a[i][k] = iw[i][k]; I.a[i][3] -= iw[i][k] * W3[k][3]; } } I.a[3][3] = 1; const M4 VP = mul(L, I); for (int i = 0; i < 4; ++i) for (int k = 0; k < 4; ++k) vpNow[i][k] = (float)VP.a[i][k];
        memcpy(cv.r[15], vpNow, sizeof vpNow); float eyeW[3]; for (int i = 0; i < 3; ++i) { eyeW[i] = W3[i][3]; for (int k = 0; k < 3; ++k) eyeW[i] += W3[i][k] * eye[view][k]; } memcpy(cv.r[6], eyeW, 12);
        ctx->UpdateSubresource(cbVs, 0, nullptr, &cv, 0, 0);
        parts.draw(view * 2 + n + 1, 5, shipFrame(m), cw, geo.used, &geo, (int)marks.size(), plan); const bool own = plan.way == Way::Own;
        struct { float P[3][4], n[4], f[4]; } cb{}; if (!placeToLocal(frameOf(m), eyeW, cb.P)) return 2; cb.n[0] = (float)marks.size(); cb.n[1] = 3; cb.n[2] = 1; cb.f[0] = 1; ctx->UpdateSubresource(cbDraw, 0, nullptr, &cb, 0, 0);
#if HULL_DECALS_PLANT == 17
        for (int b = 30; b > 0; --b) plan.cb.part[b] = plan.cb.part[b - 1];
#endif
        ctx->UpdateSubresource(cbParts, 0, nullptr, &plan.cb, 0, 0);
        const float black[4] = {0, 0, 0, 0}; ctx->ClearRenderTargetView(rtv, black); ctx->ClearDepthStencilView(dsv, D3D11_CLEAR_DEPTH, 1, 0); D3D11_VIEWPORT vw{0, 0, (float)W, (float)H, 0, 1}; ctx->RSSetViewports(1, &vw); ctx->RSSetState(rs); ctx->OMSetRenderTargets(1, &rtv, dsv); ctx->IASetInputLayout(il); ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        UINT stride = sizeof(V), of = 0; ctx->IASetVertexBuffers(0, 1, &vb, &stride, &of); ctx->IASetIndexBuffer(ib, DXGI_FORMAT_R32_UINT, 0); ctx->VSSetShader(vs, nullptr, 0); ctx->VSSetConstantBuffers(0, 1, &cbVs); ctx->PSSetShader(ps, nullptr, 0); ctx->OMSetDepthStencilState(less, 0); ctx->OMSetBlendState(nullptr, nullptr, ~0u); ctx->DrawIndexed((UINT)mesh.idx.size(), 0, 0);
        struct { ID3D11PixelShader* ps; ID3D11BlendState* bs; float bf[4]; ID3D11DepthStencilState* dss; UINT sref; } bound{ps, nullptr, {1, 1, 1, 1}, less, 0}; ID3D11Buffer* cbs[2] = {cbDraw, cbShip};
        if (own) drawPartsPassRestoring(*ctx, bound, decal[1], multiply, equal, cbs, cbParts, (UINT)mesh.idx.size(), 0, 0); else drawPassRestoring(*ctx, bound, decal[0], multiply, equal, cbs, (UINT)mesh.idx.size(), 0, 0);
        ctx->CopyResource(st, rt); D3D11_MAPPED_SUBRESOURCE ms; OK(ctx->Map(st, 0, D3D11_MAP_READ, 0, &ms)); auto &out = pic[view][n], &who = part[view][n]; out.resize(W * H); who.resize(W * H); for (int y = 0; y < H; ++y) for (int x = 0; x < W; ++x) { const float* q = (const float*)((const uint8_t*)ms.pData + y * ms.RowPitch) + 4 * x; out[y * W + x] = q[1]; who[y * W + x] = q[3]; } ctx->Unmap(st, 0);
        if (n) expect(own || HULL_DECALS_PLANT == 12, "the turned turret is drawn with the parts shader", own, 0);
    }
    for (int view = 0; view < 3; ++view) {                                  // pixels of that part in both pictures: how many are marked, and how much they changed
        const auto &a = pic[view][0], &b = pic[view][1]; const float me = ride[view] + 1.f; int dark = 0, off = 0; double most = 0;
        for (int i = 0; i < W * H; ++i) if (part[view][0][i] == me && part[view][1][i] == me && (a[i] < 0.8f || b[i] < 0.8f)) { ++dark; const double e = std::fabs(a[i] - b[i]); off += e > 0.03; if (e > most) most = e; }
        printf("parts shader on WARP, camera on the %s: %d marked pixels of it, %d changed after the turn (most %.3f)\n", name[view], dark, off, most);
        expect(dark > 300, "marks are in the picture", dark, view); expect(off <= 0.01 * dark, "the marks of the picture stand still on their plates", off, dark);
    }
    }
    printf("parts_gpu: %d failed\n", failures); return failures ? 1 : 0;
}
