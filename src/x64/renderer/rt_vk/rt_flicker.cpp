// rt_flicker.cpp - does the ray-traced shadow path flicker on a ship at rest? (23.12, the Low / q0 finding: static rock 12x, ships +40-70 %)
// Offscreen, no window (SDL video under a private Xvfb), no audio. The REAL trace (rt_vk.cpp + rt_shade.comp) and the REAL compose shaders
// (../src/host_dx11/rt_compose_dxbc.h, the pixel shaders the game's bsp_r4host_rt.inl binds) over consecutive frames of a still-ship scene with
// the game's causes of shadow noise: the camera follows a bobbing ship at 420 m (sub-pixel motion), D24S8 depth, a float view-projection far
// from the world origin, and an acceleration structure built from another LOD than the drawn mesh.
//   rt_flicker run off|q0|q1|q2      one line: RT FLICKER <mode> ship t2 .. spark .. rock t2 .. spark .. trace_ms .. false .. missed ..
//   rt_flicker gate                  every mode (sub-processes): FLICKER GATE PASS|FAIL
//   rt_flicker lag q0|q1|q2          a shadow caster jumps 40 m: frames until the composed shadow follows: RT LAG PASS|FAIL
//   rt_flicker time W H q0|q1|q2     GPU ms of the trace (Vulkan timestamps) and of the compose pass (D3D11 timestamps)
//   rt_flicker shot MODE FILE.pgm    the measured picture (last frame, ship and rock only)
// Options: --seed N (bob phase) --lod N (0..2, structure LOD, default 2) --plant noise|bias|bigbias|frozen (gate: must be CAUGHT)
// Metric = tools/texmip/flicker_frames.py: t2 = mean |L_t - (L_t-1 + L_t+1) / 2|, spark = share (%) of pixels with it > 6, 8-bit luma. The
// picture is albedo * (0.35 + 0.65 * N.L * shadow): a sun-lit surface under the composed shadow (the ShadowTexture's red channel, 8 bit), so
// faces turned away from the sun hide shadow noise as they do in the game. "off" = the same frames with shadow = 1 (noise floor of the scene).
// false / missed: share (%) of rock pixels that a CPU march over the drawn heightfield finds clearly lit / clearly shadowed but the picture
// has the other way: a bias that is too small (acne, false) or too big (lost shadows, missed) cannot hide behind a steady picture. Plant bias = rays start 0.3 m + 2 m per km UNDER the surface (zero is no fault any more: eye-relative rays + the footprint term of the shader stay clean).
#include <SDL2/SDL.h>
#include <unistd.h>
#include <d3d11.h>
#include <dxgi.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <string>
#include <vector>
#include "rt_vk.h"
#include "rt_test_dxbc.h"
#include "rt_compose_dxbc.h"

// ---- what the host (bsp_r4host_rt.inl) decides, in one place; rt_flicker.sh reads these from the .inl of the tree it builds -------------------
#ifndef RTF_HIST_FMT
#define RTF_HIST_FMT DXGI_FORMAT_R32G32_FLOAT      // history texture
#endif
#ifndef RTF_TEMPORAL_MINQ
#define RTF_TEMPORAL_MINQ 1                        // lowest quality with the filter + history (host: g_temporal = ... && g_q >= 1)
#endif
#ifndef RTF_RAY_REL
#define RTF_RAY_REL 0                              // 1 = the ray pass gets an eye-relative inverse (the host sets Frame::camRel)
#endif
#ifndef RTF_CB_REL
#define RTF_CB_REL 0                               // 1 = the compose matrices are relative to this frame's eye, inverse in double
#endif
#ifndef RTF_ALPHA_PCT
#define RTF_ALPHA_PCT 15                           // rt_alpha default
#endif
#ifndef RTF_BIAS
#define RTF_BIAS "0.15,0.0006"                     // rt_bias=15 cm, rt_biasd=60 cm per km -> RT_BIAS
#endif
#ifndef RTF_FAR
#define RTF_FAR 2000.f                             // rt_far
#endif

namespace {
struct V3 { float x, y, z; };
V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
V3 operator*(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
V3 norm(V3 a) { float l = std::sqrt(dot(a, a)); return l > 0 ? a * (1 / l) : a; }

// 4x4, column-major storage, column vectors (m[c*4+r]). The same floats are the D3D row-vector matrix (W = M^T, row-major).
struct M4 { float m[16]; };
M4 ident() { M4 a{}; a.m[0] = a.m[5] = a.m[10] = a.m[15] = 1; return a; }
M4 mul(const M4& a, const M4& b) { M4 r{}; for (int c = 0; c < 4; c++) for (int i = 0; i < 4; i++) { float s = 0; for (int k = 0; k < 4; k++) s += a.m[k * 4 + i] * b.m[c * 4 + k]; r.m[c * 4 + i] = s; } return r; }
M4 trs(V3 t, float yawDeg, V3 s) {
    float y = yawDeg * 3.14159265f / 180, c = std::cos(y), sn = std::sin(y);
    M4 r = ident(); r.m[0] = c * s.x; r.m[2] = -sn * s.x; r.m[5] = s.y; r.m[8] = sn * s.z; r.m[10] = c * s.z; r.m[12] = t.x; r.m[13] = t.y; r.m[14] = t.z; return r;
}
M4 lookAt(V3 eye, V3 at) {   // right-handed, looks down -z
    V3 z = norm(eye - at), x = norm(cross({0, 1, 0}, z)), y = cross(z, x); M4 v = ident();
    v.m[0] = x.x; v.m[4] = x.y; v.m[8] = x.z; v.m[1] = y.x; v.m[5] = y.y; v.m[9] = y.z; v.m[2] = z.x; v.m[6] = z.y; v.m[10] = z.z;
    v.m[12] = -dot(x, eye); v.m[13] = -dot(y, eye); v.m[14] = -dot(z, eye); return v;
}
M4 persp(float fovyDeg, float aspect, float n, float f) {   // D3D clip z 0..1
    float t = 1 / std::tan(fovyDeg * 3.14159265f / 360); M4 p{};
    p.m[0] = t / aspect; p.m[5] = t; p.m[10] = f / (n - f); p.m[11] = -1; p.m[14] = n * f / (n - f); return p;
}
template <class T> void inverseT(const M4& a, T out[16]) {
    T m[16], inv[16]; for (int i = 0; i < 16; i++) m[i] = a.m[i];
    inv[0] = m[5]*m[10]*m[15]-m[5]*m[11]*m[14]-m[9]*m[6]*m[15]+m[9]*m[7]*m[14]+m[13]*m[6]*m[11]-m[13]*m[7]*m[10];
    inv[4] = -m[4]*m[10]*m[15]+m[4]*m[11]*m[14]+m[8]*m[6]*m[15]-m[8]*m[7]*m[14]-m[12]*m[6]*m[11]+m[12]*m[7]*m[10];
    inv[8] = m[4]*m[9]*m[15]-m[4]*m[11]*m[13]-m[8]*m[5]*m[15]+m[8]*m[7]*m[13]+m[12]*m[5]*m[11]-m[12]*m[7]*m[9];
    inv[12] = -m[4]*m[9]*m[14]+m[4]*m[10]*m[13]+m[8]*m[5]*m[14]-m[8]*m[6]*m[13]-m[12]*m[5]*m[10]+m[12]*m[6]*m[9];
    inv[1] = -m[1]*m[10]*m[15]+m[1]*m[11]*m[14]+m[9]*m[2]*m[15]-m[9]*m[3]*m[14]-m[13]*m[2]*m[11]+m[13]*m[3]*m[10];
    inv[5] = m[0]*m[10]*m[15]-m[0]*m[11]*m[14]-m[8]*m[2]*m[15]+m[8]*m[3]*m[14]+m[12]*m[2]*m[11]-m[12]*m[3]*m[10];
    inv[9] = -m[0]*m[9]*m[15]+m[0]*m[11]*m[13]+m[8]*m[1]*m[15]-m[8]*m[3]*m[13]-m[12]*m[1]*m[11]+m[12]*m[3]*m[9];
    inv[13] = m[0]*m[9]*m[14]-m[0]*m[10]*m[13]-m[8]*m[1]*m[14]+m[8]*m[2]*m[13]+m[12]*m[1]*m[10]-m[12]*m[2]*m[9];
    inv[2] = m[1]*m[6]*m[15]-m[1]*m[7]*m[14]-m[5]*m[2]*m[15]+m[5]*m[3]*m[14]+m[13]*m[2]*m[7]-m[13]*m[3]*m[6];
    inv[6] = -m[0]*m[6]*m[15]+m[0]*m[7]*m[14]+m[4]*m[2]*m[15]-m[4]*m[3]*m[14]-m[12]*m[2]*m[7]+m[12]*m[3]*m[6];
    inv[10] = m[0]*m[5]*m[15]-m[0]*m[7]*m[13]-m[4]*m[1]*m[15]+m[4]*m[3]*m[13]+m[12]*m[1]*m[7]-m[12]*m[3]*m[5];
    inv[14] = -m[0]*m[5]*m[14]+m[0]*m[6]*m[13]+m[4]*m[1]*m[14]-m[4]*m[2]*m[13]-m[12]*m[1]*m[6]+m[12]*m[2]*m[5];
    inv[3] = -m[1]*m[6]*m[11]+m[1]*m[7]*m[10]+m[5]*m[2]*m[11]-m[5]*m[3]*m[10]-m[9]*m[2]*m[7]+m[9]*m[3]*m[6];
    inv[7] = m[0]*m[6]*m[11]-m[0]*m[7]*m[10]-m[4]*m[2]*m[11]+m[4]*m[3]*m[10]+m[8]*m[2]*m[7]-m[8]*m[3]*m[6];
    inv[11] = -m[0]*m[5]*m[11]+m[0]*m[7]*m[9]+m[4]*m[1]*m[11]-m[4]*m[3]*m[9]-m[8]*m[1]*m[7]+m[8]*m[3]*m[5];
    inv[15] = m[0]*m[5]*m[10]-m[0]*m[6]*m[9]-m[4]*m[1]*m[10]+m[4]*m[2]*m[9]+m[8]*m[1]*m[6]-m[8]*m[2]*m[5];
    const T det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12]; for (int i = 0; i < 16; i++) out[i] = inv[i] / det;
}
M4 inverse(const M4& a) {   // in the host's precision
#if RTF_CB_REL
    double d[16]; inverseT(a, d); M4 r; for (int i = 0; i < 16; i++) r.m[i] = (float)d[i]; return r;
#else
    M4 r; inverseT(a, r.m); return r;
#endif
}
V3 xform(const M4& a, V3 p, float w) { return {a.m[0]*p.x + a.m[4]*p.y + a.m[8]*p.z + a.m[12]*w, a.m[1]*p.x + a.m[5]*p.y + a.m[9]*p.z + a.m[13]*w, a.m[2]*p.x + a.m[6]*p.y + a.m[10]*p.z + a.m[14]*w}; }

struct Mesh { std::vector<float> p; std::vector<uint32_t> i; };
uint32_t vtx(Mesh& m, V3 v) { m.p.push_back(v.x); m.p.push_back(v.y); m.p.push_back(v.z); return (uint32_t)(m.p.size() / 3 - 1); }
void quad(Mesh& m, uint32_t a, uint32_t b, uint32_t c, uint32_t d) { m.i.insert(m.i.end(), {a, b, c, a, c, d}); }
Mesh box() {   // unit cube -0.5..0.5, 24 vertices (flat normals in the D3D pass)
    Mesh m; const V3 n[6] = {{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}};
    for (auto f : n) { V3 u = std::fabs(f.y) > 0.5f ? V3{1, 0, 0} : V3{0, 1, 0}, v = cross(f, u); V3 c = f * 0.5f; u = u * 0.5f; v = v * 0.5f;
        uint32_t a = vtx(m, c - u - v), b = vtx(m, c + u - v), cc = vtx(m, c + u + v), d = vtx(m, c - u + v); quad(m, a, b, cc, d); }
    return m;
}
void cylinder(Mesh& m, V3 base, float r, float h, int seg, bool alongZ = false) {
    uint32_t first = (uint32_t)(m.p.size() / 3);
    for (int s = 0; s <= seg; s++) { float a = 6.2831853f * s / seg, x = std::cos(a) * r, y = std::sin(a) * r;
        if (alongZ) { vtx(m, base + V3{x, y, 0}); vtx(m, base + V3{x, y, h}); } else { vtx(m, base + V3{x, 0, y}); vtx(m, base + V3{x, h, y}); } }
    const size_t i0 = m.i.size();
    for (int s = 0; s < seg; s++) quad(m, first + s * 2, first + s * 2 + 2, first + s * 2 + 3, first + s * 2 + 1);
    uint32_t top = vtx(m, alongZ ? base + V3{0, 0, h} : base + V3{0, h, 0});
    for (int s = 0; s < seg; s++) m.i.insert(m.i.end(), {first + s * 2 + 1, first + s * 2 + 3, top});
    if (!alongZ || h < 0) for (size_t k = i0; k < m.i.size(); k += 3) std::swap(m.i[k + 1], m.i[k + 2]);   // normals outward (rt_test does not need them right)
}
void blockAt(Mesh& m, V3 c, V3 s) { Mesh b = box(); uint32_t o = (uint32_t)(m.p.size() / 3);
    for (size_t k = 0; k < b.p.size(); k += 3) vtx(m, {c.x + b.p[k] * s.x, c.y + b.p[k + 1] * s.y, c.z + b.p[k + 2] * s.z}); for (auto i : b.i) m.i.push_back(i + o); }
Mesh ship(int lod) {   // rt_test's procedural cruiser, 180 m x 20 m; lod 0 = drawn (~40k triangles), 1 / 2 = 1/8, 1/64 of the hull, coarser cylinders
    Mesh m; const int L = 320 >> (2 * lod), R = 48 >> lod, C = lod;
    for (int s = 0; s <= L; s++) { float t = (float)s / L, z = (t - 0.5f) * 180, w = 10 * std::pow(std::sin(3.14159265f * std::min(1.f, t * 1.15f)), 0.6f) + 0.2f;
        for (int k = 0; k <= R; k++) { float a = 3.14159265f * k / R, y = -std::sin(a) * 7 + 0, x = std::cos(a) * w; vtx(m, {x, y < 0 ? y : 0, z}); }
        for (int k = 0; k <= R / 2; k++) { float x = w * (1 - 2.f * k / (R / 2)); vtx(m, {x, 6.f + 1.5f * t, z}); } }
    const int row = (R + 1) + (R / 2 + 1);
    for (int s = 0; s < L; s++) { for (int k = 0; k < R; k++) quad(m, s * row + k, (s + 1) * row + k, (s + 1) * row + k + 1, s * row + k + 1);
        for (int k = 0; k < R / 2; k++) quad(m, s * row + R + 1 + k, s * row + R + 2 + k, (s + 1) * row + R + 2 + k, (s + 1) * row + R + 1 + k);
        quad(m, s * row, s * row + R + 1, (s + 1) * row + R + 1, (s + 1) * row); quad(m, s * row + R, (s + 1) * row + R, (s + 1) * row + row - 1, s * row + row - 1); }
    blockAt(m, {0, 13, 10}, {12, 12, 30}); blockAt(m, {0, 24, 16}, {7, 10, 10}); blockAt(m, {0, 12, -25}, {10, 8, 14});
    cylinder(m, {0, 18, -6}, 3.5f, 16, 96 >> C); cylinder(m, {0, 16, -18}, 3.5f, 14, 96 >> C); cylinder(m, {0, 25, 16}, 0.6f, 30, 32 >> C);
    for (float z : {55.f, 40.f, -45.f, -60.f}) { cylinder(m, {0, 7.5f, z}, 4.5f, 3, 96 >> C); for (float x : {-1.2f, 1.2f}) cylinder(m, {x, 9, z + (z > 0 ? 3.f : -3.f)}, 0.35f, z > 0 ? 14.f : -14.f, 32 >> C, true); }
    for (int k = 0; k < 24; k++) cylinder(m, {k % 2 ? 8.5f : -8.5f, 7.5f, -30.f + 2.5f * k}, 0.8f, 2.5f, 48 >> C);   // AA mounts
    return m;
}
// the rock: rt_test's island as a function, so the CPU can march it; n = grid of the mesh (drawn 256, the structure's LOD coarser)
constexpr float kRock = 1100;
float rockH(float fx, float fz) { const float r2 = (fx * fx + fz * fz) / (kRock * kRock * 0.06f);
    return 140 * std::exp(-r2) * (0.75f + 0.25f * std::sin(fx * 0.03f) * std::cos(fz * 0.027f)) + 6 * std::sin(fx * 0.11f + fz * 0.07f) - 12; }
Mesh island(int n) {
    Mesh m;
    for (int z = 0; z < n; z++) for (int x = 0; x < n; x++) { float fx = (x / (n - 1.f) - 0.5f) * kRock, fz = (z / (n - 1.f) - 0.5f) * kRock; vtx(m, {fx, rockH(fx, fz), fz}); }
    for (int z = 0; z + 1 < n; z++) for (int x = 0; x + 1 < n; x++) quad(m, z * n + x, (z + 1) * n + x, (z + 1) * n + x + 1, z * n + x + 1);   // normals up
    return m;
}
std::vector<float> withNormals(const Mesh& m, bool flat) {   // D3D vertex buffer: pos + normal (smooth by accumulation)
    std::vector<V3> n(m.p.size() / 3, V3{0, 0, 0});
    for (size_t k = 0; k < m.i.size(); k += 3) { V3 a{m.p[m.i[k]*3], m.p[m.i[k]*3+1], m.p[m.i[k]*3+2]}, b{m.p[m.i[k+1]*3], m.p[m.i[k+1]*3+1], m.p[m.i[k+1]*3+2]}, c{m.p[m.i[k+2]*3], m.p[m.i[k+2]*3+1], m.p[m.i[k+2]*3+2]};
        V3 f = cross(b - a, c - a); if (flat) f = norm(f); for (int j = 0; j < 3; j++) n[m.i[k + j]] = n[m.i[k + j]] + f; }
    std::vector<float> v; for (size_t k = 0; k < n.size(); k++) { V3 nn = norm(n[k]); v.insert(v.end(), {m.p[k*3], m.p[k*3+1], m.p[k*3+2], nn.x, nn.y, nn.z}); }
    return v;
}

M4 rotX(float a) { M4 r = ident(); r.m[5] = r.m[10] = std::cos(a); r.m[6] = std::sin(a); r.m[9] = -std::sin(a); return r; }
M4 rotZ(float a) { M4 r = ident(); r.m[0] = r.m[5] = std::cos(a); r.m[1] = std::sin(a); r.m[4] = -std::sin(a); return r; }

// ---- D3D11 side ---------------------------------------------------------------------------------------------------------------------
struct GMesh { ID3D11Buffer* vb = nullptr; ID3D11Buffer* ib = nullptr; UINT n = 0; int rt = -1; };
struct CB { float vp[16]; float world[16]; float color[4]; float sun[4]; int mode[4]; };   // rt_test.hlsl
struct Obj { int mesh; M4 world, prev; uint32_t rgba; };
struct D3D {
    ID3D11Device* dev; ID3D11DeviceContext* ctx; ID3D11VertexShader *vsScene, *vsFull; ID3D11PixelShader *psScene, *psMin, *psMinDn, *psMinTa;
    ID3D11InputLayout* il; ID3D11Buffer *cb, *cbRt; ID3D11RasterizerState* rs; ID3D11DepthStencilState *ds, *dsOff; ID3D11BlendState *bsRed, *bsTa; ID3D11SamplerState* smp;
    UINT w, h;
    ID3D11Texture2D *color, *depth, *mask, *motion, *game, *shadow, *hist[2], *stColor, *stShadow, *stDepth, *stMask;
    ID3D11RenderTargetView *colorRtv, *shadowRtv, *histRtv[2]; ID3D11DepthStencilView* dsv;
    ID3D11ShaderResourceView *depthSrv, *maskSrv, *motionSrv, *gameSrv, *histSrv[2];
    ID3D11Query *qDis, *qT0, *qT1;
} G{};
struct Opt { uint32_t seed = 0; int lod = 2; std::string plant; } O;

[[noreturn]] void infra(const char* what) { std::printf("RT FLICKER INFRA: %s\n", what); std::fflush(stdout); _exit(2); }
void ok(HRESULT hr, const char* what) { if (FAILED(hr)) infra(what); }
ID3D11Texture2D* tex(DXGI_FORMAT f, UINT bind, bool stage = false, const void* init = nullptr, UINT pitch = 0) {
    D3D11_TEXTURE2D_DESC d{}; d.Width = G.w; d.Height = G.h; d.MipLevels = 1; d.ArraySize = 1; d.Format = f; d.SampleDesc.Count = 1;
    d.Usage = stage ? D3D11_USAGE_STAGING : D3D11_USAGE_DEFAULT; d.BindFlags = bind; d.CPUAccessFlags = stage ? D3D11_CPU_ACCESS_READ : 0;
    D3D11_SUBRESOURCE_DATA sd{init, pitch, 0}; ID3D11Texture2D* t = nullptr; ok(G.dev->CreateTexture2D(&d, init ? &sd : nullptr, &t), "texture"); return t;
}
ID3D11ShaderResourceView* srv(ID3D11Texture2D* t, DXGI_FORMAT f) {
    D3D11_SHADER_RESOURCE_VIEW_DESC v{}; v.Format = f; v.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; v.Texture2D.MipLevels = 1;
    ID3D11ShaderResourceView* s = nullptr; ok(G.dev->CreateShaderResourceView(t, &v, &s), "srv"); return s;
}
void device() {
    D3D_FEATURE_LEVEL fl = D3D_FEATURE_LEVEL_11_0, got{};
    ok(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, &fl, 1, D3D11_SDK_VERSION, &G.dev, &got, &G.ctx), "D3D11CreateDevice");
    auto vs = [](const BYTE* p, size_t n) { ID3D11VertexShader* s = nullptr; ok(G.dev->CreateVertexShader(p, n, nullptr, &s), "vs"); return s; };
    auto ps = [](const BYTE* p, size_t n) { ID3D11PixelShader* s = nullptr; ok(G.dev->CreatePixelShader(p, n, nullptr, &s), "ps"); return s; };
    G.vsScene = vs(dxbc_VSScene, sizeof dxbc_VSScene); G.psScene = ps(dxbc_PSScene, sizeof dxbc_PSScene); G.vsFull = vs(rtc_VSFull, sizeof rtc_VSFull);
    G.psMin = ps(rtc_PSMin, sizeof rtc_PSMin); G.psMinDn = ps(rtc_PSMinDn, sizeof rtc_PSMinDn); G.psMinTa = ps(rtc_PSMinTa, sizeof rtc_PSMinTa);
    D3D11_INPUT_ELEMENT_DESC ie[2] = {{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0}, {"NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0}};
    ok(G.dev->CreateInputLayout(ie, 2, dxbc_VSScene, sizeof dxbc_VSScene, &G.il), "input layout");
    D3D11_BUFFER_DESC bd{}; bd.ByteWidth = sizeof(CB); bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER; ok(G.dev->CreateBuffer(&bd, nullptr, &G.cb), "cb");
    bd.ByteWidth = 256; ok(G.dev->CreateBuffer(&bd, nullptr, &G.cbRt), "cbRt");
    D3D11_RASTERIZER_DESC rd{}; rd.FillMode = D3D11_FILL_SOLID; rd.CullMode = D3D11_CULL_NONE; rd.DepthClipEnable = TRUE; ok(G.dev->CreateRasterizerState(&rd, &G.rs), "rs");
    D3D11_DEPTH_STENCIL_DESC dd{}; ok(G.dev->CreateDepthStencilState(&dd, &G.dsOff), "ds"); dd.DepthEnable = TRUE; dd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL; dd.DepthFunc = D3D11_COMPARISON_LESS;
    ok(G.dev->CreateDepthStencilState(&dd, &G.ds), "ds");
    D3D11_BLEND_DESC b{}; b.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED; ok(G.dev->CreateBlendState(&b, &G.bsRed), "blend");
    b.IndependentBlendEnable = TRUE; b.RenderTarget[1].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL; ok(G.dev->CreateBlendState(&b, &G.bsTa), "blend");
    D3D11_SAMPLER_DESC sm{}; sm.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR; sm.AddressU = sm.AddressV = sm.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP; sm.MaxLOD = D3D11_FLOAT32_MAX; ok(G.dev->CreateSamplerState(&sm, &G.smp), "sampler");
    D3D11_QUERY_DESC q{D3D11_QUERY_TIMESTAMP_DISJOINT, 0}; ok(G.dev->CreateQuery(&q, &G.qDis), "query"); q.Query = D3D11_QUERY_TIMESTAMP; ok(G.dev->CreateQuery(&q, &G.qT0), "query"); ok(G.dev->CreateQuery(&q, &G.qT1), "query");
}
void targets(UINT w, UINT h) {   // formats of the game's collect pass: ShadowTexture A8R8G8B8, depth D24S8
    G.w = w; G.h = h; const UINT RT = D3D11_BIND_RENDER_TARGET, SR = D3D11_BIND_SHADER_RESOURCE, UA = D3D11_BIND_UNORDERED_ACCESS;
    G.color = tex(DXGI_FORMAT_R8G8B8A8_UNORM, RT); G.shadow = tex(DXGI_FORMAT_B8G8R8A8_UNORM, RT); G.depth = tex(DXGI_FORMAT_R24G8_TYPELESS, D3D11_BIND_DEPTH_STENCIL | SR);
    G.mask = tex(DXGI_FORMAT_R32_FLOAT, UA | SR); G.motion = tex(DXGI_FORMAT_R16G16B16A16_FLOAT, UA | SR);
    std::vector<uint32_t> lit((size_t)w * h, 0xFFFFFFFFu); G.game = tex(DXGI_FORMAT_B8G8R8A8_UNORM, SR, false, lit.data(), w * 4);   // the atlas' own mask: all lit
    for (int k = 0; k < 2; k++) { G.hist[k] = tex(RTF_HIST_FMT, RT | SR); G.histSrv[k] = srv(G.hist[k], RTF_HIST_FMT); ok(G.dev->CreateRenderTargetView(G.hist[k], nullptr, &G.histRtv[k]), "rtv"); }
    G.stColor = tex(DXGI_FORMAT_R8G8B8A8_UNORM, 0, true); G.stShadow = tex(DXGI_FORMAT_B8G8R8A8_UNORM, 0, true); G.stDepth = tex(DXGI_FORMAT_R24G8_TYPELESS, 0, true); G.stMask = tex(DXGI_FORMAT_R32_FLOAT, 0, true);
    ok(G.dev->CreateRenderTargetView(G.color, nullptr, &G.colorRtv), "rtv"); ok(G.dev->CreateRenderTargetView(G.shadow, nullptr, &G.shadowRtv), "rtv");
    D3D11_DEPTH_STENCIL_VIEW_DESC dv{}; dv.Format = DXGI_FORMAT_D24_UNORM_S8_UINT; dv.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D; ok(G.dev->CreateDepthStencilView(G.depth, &dv, &G.dsv), "dsv");
    G.depthSrv = srv(G.depth, DXGI_FORMAT_R24_UNORM_X8_TYPELESS); G.maskSrv = srv(G.mask, DXGI_FORMAT_R32_FLOAT); G.motionSrv = srv(G.motion, DXGI_FORMAT_R16G16B16A16_FLOAT); G.gameSrv = srv(G.game, DXGI_FORMAT_B8G8R8A8_UNORM);
}
GMesh upload(const Mesh& m, bool flat, const Mesh* structure) {
    GMesh g; std::vector<float> v = withNormals(m, flat); D3D11_BUFFER_DESC bd{}; bd.Usage = D3D11_USAGE_IMMUTABLE; D3D11_SUBRESOURCE_DATA sd{};
    bd.ByteWidth = (UINT)(v.size() * 4); bd.BindFlags = D3D11_BIND_VERTEX_BUFFER; sd.pSysMem = v.data(); ok(G.dev->CreateBuffer(&bd, &sd, &g.vb), "vb");
    bd.ByteWidth = (UINT)(m.i.size() * 4); bd.BindFlags = D3D11_BIND_INDEX_BUFFER; sd.pSysMem = m.i.data(); ok(G.dev->CreateBuffer(&bd, &sd, &g.ib), "ib"); g.n = (UINT)m.i.size();
    if (structure && rtvk::active() != rtvk::OFF) { g.rt = rtvk::addMesh(structure->p.data(), (uint32_t)(structure->p.size() / 3), structure->i.data(), (uint32_t)structure->i.size()); if (g.rt < 0) infra("addMesh"); }
    return g;
}
struct Scene { std::vector<GMesh> meshes; std::vector<Obj> objs; V3 eye, at, sun; float fov = 40; };
M4 viewProj(const Scene& s) { return mul(persp(s.fov, (float)G.w / G.h, 1.0f, 12000.f), lookAt(s.eye, s.at)); }   // float, as the game's cViewProj

void drawScene(const Scene& s) {
    const float sky[4] = {0.55f, 0.68f, 0.85f, 1}; auto* c = G.ctx;
    c->ClearRenderTargetView(G.colorRtv, sky); c->ClearDepthStencilView(G.dsv, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1, 0);
    c->OMSetBlendState(nullptr, nullptr, 0xFFFFFFFF); c->OMSetRenderTargets(1, &G.colorRtv, G.dsv); c->OMSetDepthStencilState(G.ds, 0); c->RSSetState(G.rs);
    D3D11_VIEWPORT vp{0, 0, (float)G.w, (float)G.h, 0, 1}; c->RSSetViewports(1, &vp);
    c->IASetInputLayout(G.il); c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    c->VSSetShader(G.vsScene, nullptr, 0); c->PSSetShader(G.psScene, nullptr, 0); c->VSSetConstantBuffers(0, 1, &G.cb); c->PSSetConstantBuffers(0, 1, &G.cb);
    const M4 vpm = viewProj(s);
    for (const Obj& o : s.objs) {
        CB k{}; std::memcpy(k.vp, vpm.m, 64); std::memcpy(k.world, o.world.m, 64);
        for (int i = 0; i < 3; i++) k.color[i] = ((o.rgba >> (8 * i)) & 255) / 255.f; k.sun[0] = s.sun.x; k.sun[1] = s.sun.y; k.sun[2] = s.sun.z; c->UpdateSubresource(G.cb, 0, nullptr, &k, 0, 0);
        const GMesh& g = s.meshes[o.mesh]; UINT stride = 24, off = 0; c->IASetVertexBuffers(0, 1, &g.vb, &stride, &off); c->IASetIndexBuffer(g.ib, DXGI_FORMAT_R32_UINT, 0); c->DrawIndexed(g.n, 0, 0);
    }
    c->OMSetRenderTargets(0, nullptr, nullptr);
}
bool temporalAt(int q) { return q >= RTF_TEMPORAL_MINQ; }
void rtPass(const Scene& s, uint32_t frame, int q) {
    std::vector<rtvk::Instance> in;
    for (const Obj& o : s.objs) if (s.meshes[o.mesh].rt >= 0) { rtvk::Instance i{}; std::memcpy(i.world, o.world.m, 64); std::memcpy(i.prev, o.prev.m, 64); i.mesh = s.meshes[o.mesh].rt; i.rgba = o.rgba; in.push_back(i); }
    rtvk::setInstances(in.data(), (uint32_t)in.size());
    rtvk::Frame f{}; M4 inv = inverse(viewProj(s)); std::memcpy(f.invViewProj, inv.m, 64);
#if RTF_RAY_REL   // the host hands the ray pass an eye-relative inverse too (rtvk::Frame::camRel)
    { double d[16]; inverseT(viewProj(s), d); const double e[4] = {s.eye.x, s.eye.y, s.eye.z, 0};
      for (int j = 0; j < 4; j++) for (int r = 0; r < 4; r++) f.invViewProj[j * 4 + r] = (float)(d[j * 4 + r] - e[r] * d[j * 4 + 3]); f.camRel = true; }
#endif
    f.cam[0] = s.eye.x; f.cam[1] = s.eye.y; f.cam[2] = s.eye.z; f.sunDir[0] = s.sun.x; f.sunDir[1] = s.sun.y; f.sunDir[2] = s.sun.z; f.waterY = 0; f.frame = frame;
    if (!rtvk::trace(G.depth, G.mask, f, temporalAt(q) ? G.motion : nullptr)) infra("trace");
}
// plant "noise": fresh white noise on the mask every frame, before the compose (which then also runs without its history)
void noiseOnMask(uint32_t frame) {
    rtvk::waitIdle(); G.ctx->CopyResource(G.stMask, G.mask); D3D11_MAPPED_SUBRESOURCE m{}; ok(G.ctx->Map(G.stMask, 0, D3D11_MAP_READ, 0, &m), "map mask");
    std::vector<float> v((size_t)G.w * G.h); std::minstd_rand r(frame * 7919 + 17); std::uniform_real_distribution<float> u(-0.5f, 0.5f);
    for (UINT y = 0; y < G.h; y++) for (UINT x = 0; x < G.w; x++) v[y * G.w + x] = std::clamp(((const float*)((const uint8_t*)m.pData + y * m.RowPitch))[x] + u(r), 0.f, 1.f);
    G.ctx->Unmap(G.stMask, 0); G.ctx->UpdateSubresource(G.mask, 0, nullptr, v.data(), G.w * 4, 0);
}
// the compose pass as bsp_r4host_rt.inl trace() does it (rt_mix=1: PSMin / PSMinDn / PSMinTa)
struct Compose {
    int cur = 0; bool have = false; M4 prevVP{};
    void run(const Scene& s, int q, bool dropHistory, bool timed = false) {
        auto* c = G.ctx; const bool ta = temporalAt(q); const M4 vp = viewProj(s), inv = inverse(vp); const int rd = cur, wr = cur ^ 1;
        float k[64] = {};   // cbRt (rt_compose.hlsl): rows of the inverse, rows of last frame's view-projection, (alpha, w, h, history valid), (eye, far)
        for (int r = 0; r < 4; r++) for (int j = 0; j < 4; j++) { k[r * 4 + j] = inv.m[j * 4 + r]; k[16 + r * 4 + j] = prevVP.m[j * 4 + r]; }
#if RTF_CB_REL
        { double d[16]; inverseT(vp, d); const float e[4] = {s.eye.x, s.eye.y, s.eye.z, 0};
          for (int r = 0; r < 4; r++) for (int j = 0; j < 4; j++) k[r * 4 + j] = (float)(d[j * 4 + r] - (double)e[r] * d[j * 4 + 3]);
          for (int r = 0; r < 4; r++) { double t = prevVP.m[12 + r]; for (int j = 0; j < 3; j++) t += (double)prevVP.m[j * 4 + r] * e[j]; k[16 + r * 4 + 3] = (float)t; } }
#endif
        k[32] = RTF_ALPHA_PCT / 100.f; k[33] = (float)G.w; k[34] = (float)G.h; k[35] = have && !dropHistory ? 1.f : 0.f; k[36] = s.eye.x; k[37] = s.eye.y; k[38] = s.eye.z; k[39] = RTF_FAR;
        c->UpdateSubresource(G.cbRt, 0, nullptr, k, 0, 0);
        ID3D11RenderTargetView* rt[2] = {G.shadowRtv, G.histRtv[wr]}; c->OMSetRenderTargets(ta ? 2 : 1, rt, nullptr); c->OMSetBlendState(ta ? G.bsTa : G.bsRed, nullptr, 0xFFFFFFFF);
        D3D11_VIEWPORT v{0, 0, (float)G.w, (float)G.h, 0, 1}; c->RSSetViewports(1, &v); c->OMSetDepthStencilState(G.dsOff, 0); c->RSSetState(G.rs); c->IASetInputLayout(nullptr); c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        c->VSSetShader(G.vsFull, nullptr, 0); c->PSSetShader(ta ? G.psMinTa : q >= 1 ? G.psMinDn : G.psMin, nullptr, 0); c->PSSetConstantBuffers(0, 1, &G.cbRt); c->PSSetSamplers(0, 1, &G.smp);
        ID3D11ShaderResourceView* t[5] = {G.maskSrv, G.gameSrv, G.depthSrv, ta ? G.histSrv[rd] : nullptr, ta ? G.motionSrv : nullptr}; c->PSSetShaderResources(0, 5, t);
        if (timed) c->End(G.qT0);
        c->Draw(3, 0);
        if (timed) c->End(G.qT1);
        ID3D11ShaderResourceView* none[5] = {}; c->PSSetShaderResources(0, 5, none); c->OMSetRenderTargets(0, nullptr, nullptr);
        if (ta) cur = wr; have = true; prevVP = vp;
    }
};
struct Map {   // staging copy, mapped
    ID3D11Texture2D* st; D3D11_MAPPED_SUBRESOURCE m{};
    Map(ID3D11Texture2D* stage, ID3D11Texture2D* from) : st(stage) { G.ctx->CopyResource(st, from); ok(G.ctx->Map(st, 0, D3D11_MAP_READ, 0, &m), "map"); }
    ~Map() { G.ctx->Unmap(st, 0); }
    const uint8_t* px(UINT x, UINT y) const { return (const uint8_t*)m.pData + y * m.RowPitch + x * 4; }
};

// ---- the scene ----------------------------------------------------------------------------------------------------------------------
constexpr uint32_t kSea = 0xff6a4a1au, kIsle = 0xff3c7a5au, kShip = 0xff8a8a8au;   // abgr bytes
const V3 kOrg{4200, 0, -3100};                                                      // mission coordinates: a few km from the origin
const V3 kIsleAt = kOrg + V3{-120, 0, -1050};
constexpr float kDt = 1 / 37.f;                                                     // the game's burst: ~150 frames in 4 s
struct Meshes { GMesh sea, isle, ship; };
std::vector<GMesh> loadMeshes() {
    Mesh sea; uint32_t a = vtx(sea, {-6000, 0, -6000}), b = vtx(sea, {6000, 0, -6000}), c = vtx(sea, {6000, 0, 6000}), d = vtx(sea, {-6000, 0, 6000}); quad(sea, a, b, c, d);
    const Mesh isle = island(256), isleRt = island(O.lod == 0 ? 256 : O.lod == 1 ? 192 : 128), sh = ship(0), shRt = ship(O.lod);
    return {upload(sea, false, nullptr), upload(isle, false, &isleRt), upload(sh, false, &shRt)};
}
M4 shipAt(double t) {   // a ship stopped on a calm sea: heave 12 cm, roll 0.35 deg, pitch 0.08 deg
    const double ph = O.seed * 1.7; M4 m = mul(rotX((float)(0.0014 * std::sin(t * 0.71 + ph * 2))), rotZ((float)(0.0061 * std::sin(t * 0.83 + ph))));
    M4 w = mul(trs(kOrg, 62, {1, 1, 1}), m); w.m[13] = (float)(0.12 * std::sin(t * 0.9 + ph * 3)); return w;
}
Scene flickerScene(const std::vector<GMesh>& meshes, uint32_t frame) {
    Scene s; s.meshes = meshes; const double t = frame * (double)kDt; const M4 w = shipAt(t), p = shipAt(t - kDt);
    s.sun = norm({0.78f, 0.36f, 0.42f});                                          // 22 deg high, from the right
    s.at = V3{w.m[12], w.m[13] + 12, w.m[14]}; s.eye = s.at + V3{30, 66, 414};       // the script camera looks at the ship from 420 m and moves with it
    s.objs = {{0, trs({kOrg.x, 0, kOrg.z}, 0, {1, 1, 1}), ident(), kSea}, {1, trs(kIsleAt, 0, {1, 1, 1}), trs(kIsleAt, 0, {1, 1, 1}), kIsle}, {2, w, p, kShip}};
    return s;
}
int classOf(const uint8_t* c) { return std::abs(c[0] - c[1]) <= 2 && std::abs(c[1] - c[2]) <= 2 ? 2 : c[1] > c[0] && c[0] > c[2] ? 1 : 0; }   // 2 ship, 1 rock, 0 sea / sky
uint8_t lumaOf(const uint8_t* c, int cls, float shadow) {   // the scene pass wrote albedo * (0.35 + 0.65 N.L): the sun's share gets the shadow
    const uint32_t a = cls == 2 ? kShip : kIsle; const float al[3] = {(a & 255) / 255.f, ((a >> 8) & 255) / 255.f, ((a >> 16) & 255) / 255.f};
    float f = c[1] / 255.f / al[1]; f = 0.35f + std::max(0.f, f - 0.35f) * shadow; float L = 0; const float w[3] = {0.299f, 0.587f, 0.114f};
    for (int i = 0; i < 3; i++) L += w[i] * std::floor(255 * al[i] * f + 0.5f); return (uint8_t)std::clamp(L + 0.5f, 0.f, 255.f);
}
// 1 clearly lit, -1 clearly in shadow, 0 near a shadow edge / grazing: a march over the drawn heightfield from the pixel's surface point
int sunMarch(V3 p, V3 sun) {
    const V3 l = p - kIsleAt; float lo = 1e9f; bool deep = false;
    for (float t = 12; t < 700; t += 3) { const V3 q = l + sun * t; if (std::fabs(q.x) > kRock / 2 || std::fabs(q.z) > kRock / 2 || q.y > 140) break;
        const float gap = q.y - rockH(q.x, q.z); lo = std::min(lo, gap / (1 + t * 0.02f)); if (gap < -4) deep = true; }
    return lo > 1.5f ? 1 : deep ? -1 : 0;
}
int qOf(const std::string& m) { return m == "off" ? -1 : m == "q0" ? 0 : m == "q1" ? 1 : m == "q2" ? 2 : -2; }
void start(int q, UINT w, UINT h) {
    device();
    if (q >= 0) { setenv("RT_BIAS", O.plant == "bias" ? "-0.3,-0.002" : O.plant == "bigbias" ? "6,0.02" : RTF_BIAS, 1); if (rtvk::init(G.dev, rtvk::SHADOWS, q, [](const char* s) { std::fprintf(stderr, "log: %s\n", s); }) != rtvk::SHADOWS) infra("RT unavailable"); }
    targets(w, h);
}
struct Region { double t2 = 0, spark = 0; long long n = 0; size_t px = 0; void add(int d2x2) { t2 += d2x2 * 0.5; spark += d2x2 > 12; n++; } };

int runFlicker(int q, const char* shot) {
    constexpr int kWarm = 40, kFrames = 64; start(q, 1280, 720); const auto meshes = loadMeshes(); Compose comp; const size_t N = (size_t)G.w * G.h;
    std::vector<std::vector<uint8_t>> L; std::vector<uint8_t> cls(N, 0); double tr = 0; int nt = 0; long long lit = 0, dark = 0, falseS = 0, missed = 0; const uint32_t f0 = 1000 + O.seed * 331;
    for (int k = 0; k < kWarm + kFrames; k++) {
        const Scene s = flickerScene(meshes, f0 + k); drawScene(s);
        if (q >= 0) { rtPass(s, f0 + k, q); if (O.plant == "noise") noiseOnMask(f0 + k); comp.run(s, q, O.plant == "noise"); if (k > 4) { tr += rtvk::stats().traceGpuMs; nt++; } }
        if (k < kWarm) { G.ctx->Flush(); continue; }
        std::vector<uint8_t> l(N), sh(N, 255), cn(N);
        { Map c(G.stColor, G.color); for (UINT y = 0; y < G.h; y++) for (UINT x = 0; x < G.w; x++) cn[y * G.w + x] = (uint8_t)classOf(c.px(x, y));
          if (q >= 0) { Map m(G.stShadow, G.shadow); for (UINT y = 0; y < G.h; y++) for (UINT x = 0; x < G.w; x++) sh[y * G.w + x] = m.px(x, y)[2]; }
          if (k == kWarm) cls = cn;
          for (size_t i = 0; i < N; i++) { if (cls[i] == 1 && cn[i] != 1) cls[i] = 0;   // rock = pixels that stay rock (not its outline); ship = the first frame's pixels (as flicker_frames.py)
              if (cls[i]) { const uint8_t* p = c.px((UINT)(i % G.w), (UINT)(i / G.w)); l[i] = cn[i] ? lumaOf(p, cn[i], sh[i] / 255.f) : (uint8_t)(0.299f * p[0] + 0.587f * p[1] + 0.114f * p[2] + 0.5f); } } }
        if (q >= 0 && (k - kWarm) % 21 == 0) {   // false / missed shadow on the rock
            Map z(G.stDepth, G.depth); const M4 inv = inverse(viewProj(s));
            for (UINT y = 1; y < G.h; y += 3) for (UINT x = 1; x < G.w; x += 3) { if (cls[y * G.w + x] != 1) continue;
                const float zz = (*(const uint32_t*)z.px(x, y) & 0xFFFFFF) / 16777215.f, v[4] = {(x + 0.5f) / G.w * 2 - 1, 1 - (y + 0.5f) / G.h * 2, zz, 1}; double r[4] = {};
                for (int a = 0; a < 4; a++) for (int b = 0; b < 4; b++) r[a] += (double)inv.m[b * 4 + a] * v[b];
                const int e = sunMarch({(float)(r[0] / r[3]), (float)(r[1] / r[3]), (float)(r[2] / r[3])}, s.sun); if (e > 0) { lit++; falseS += sh[y * G.w + x] < 128; } if (e < 0) { dark++; missed += sh[y * G.w + x] >= 128; } }
        }
        if (shot && k == kWarm + kFrames - 1) if (FILE* f = std::fopen(shot, "wb")) { std::fprintf(f, "P5\n%u %u\n255\n", G.w, G.h); std::fwrite(l.data(), 1, N, f); std::fclose(f); }
        L.push_back(std::move(l));
    }
    Region R[3];
    for (size_t i = 0; i < N; i++) if (cls[i]) { Region& r = R[cls[i]]; r.px++; for (int k = 1; k + 1 < (int)L.size(); k++) r.add(std::abs(2 * L[k][i] - L[k - 1][i] - L[k + 1][i])); }
    if (R[1].px < 20000 || R[2].px < 10000 || (q >= 0 && (lit < 1000 || dark < 200))) { std::printf("rock %zu ship %zu px, clearly lit %lld dark %lld\n", R[1].px, R[2].px, lit, dark); infra("the scene is not the expected one"); }
    std::printf("RT FLICKER %s ship t2 %.3f spark %.3f rock t2 %.3f spark %.3f trace_ms %.3f false %.2f missed %.2f (seed %u lod %d ship %zu px rock %zu px%s%s)\n", q < 0 ? "off" : ("q" + std::to_string(q)).c_str(), R[2].t2 / R[2].n, 100 * R[2].spark / R[2].n,
                R[1].t2 / R[1].n, 100 * R[1].spark / R[1].n, nt ? tr / nt : 0.0, lit ? 100.0 * falseS / lit : 0.0, dark ? 100.0 * missed / dark : 0.0, O.seed, O.lod, R[2].px, R[1].px, O.plant.empty() ? "" : " plant ", O.plant.c_str());
    if (q >= 0) rtvk::shutdown(); return 0;
}

// lag: a box over the sea jumps 40 m sideways. The composed shadow must reach what the same scene shows long after the jump: the left-over
// change over the pixels that had to change is under 10 % within kLagMax frames. plant "frozen": trace and compose stop at the jump.
int runLag(int q) {
    constexpr int kWarm = 40, kAfter = 60, kLagMax = 6; start(q, 1280, 720); Compose comp; const size_t N = (size_t)G.w * G.h;
    Mesh sea; { uint32_t a = vtx(sea, {-6000, 0, -6000}), b = vtx(sea, {6000, 0, -6000}), c = vtx(sea, {6000, 0, 6000}), d = vtx(sea, {-6000, 0, 6000}); quad(sea, a, b, c, d); }
    const Mesh bx = box(); const std::vector<GMesh> meshes = {upload(sea, false, nullptr), upload(bx, true, &bx)}; std::vector<std::vector<uint8_t>> S;
    for (int k = 0; k < kWarm + kAfter; k++) {
        Scene s; s.meshes = meshes; s.eye = kOrg + V3{0, 150, 250}; s.at = kOrg + V3{0, 0, -20}; s.sun = norm({0.4f, 0.8f, 0.3f});
        auto at = [](int f) { return trs(kOrg + V3{f < kWarm ? 30.f : -10.f, 60, -20}, 30, {40, 20, 60}); };
        s.objs = {{0, trs({kOrg.x, 0, kOrg.z}, 0, {1, 1, 1}), ident(), kSea}, {1, at(k), at(k - 1), kShip}}; drawScene(s);
        if (O.plant != "frozen" || k < kWarm) { rtPass(s, 2000 + k, q); comp.run(s, q, false); }
        if (k < kWarm - 1) continue;
        std::vector<uint8_t> v(N, 0); Map c(G.stColor, G.color), m(G.stShadow, G.shadow); for (UINT y = 0; y < G.h; y++) for (UINT x = 0; x < G.w; x++) v[y * G.w + x] = classOf(c.px(x, y)) == 2 ? 1 : std::max<uint8_t>(2, m.px(x, y)[2]); S.push_back(std::move(v));
    }
    // S[0] = last frame before the jump, S.back() = settled; for "frozen" S.back() never changed, so where the shadow must go comes from the geometry
    std::vector<uint8_t> want(N, 0); size_t must = 0; const V3 sun = norm({0.4f, 0.8f, 0.3f}); Scene s; s.eye = kOrg + V3{0, 150, 250}; s.at = kOrg + V3{0, 0, -20}; const M4 inv = inverse(viewProj(s));
    auto shaded = [&](V3 g, float x0) { const M4 W = inverse(trs(kOrg + V3{x0, 60, -20}, 30, {40, 20, 60})); const V3 o = xform(W, g, 1), d = xform(W, sun, 0); float t0 = 0, t1 = 1e9f; const float *Q = &o.x, *D = &d.x;
        for (int a = 0; a < 3; a++) { float u = (-0.5f - Q[a]) / D[a], v = (0.5f - Q[a]) / D[a]; if (u > v) std::swap(u, v); t0 = std::max(t0, u); t1 = std::min(t1, v); } return t0 <= t1; };
    for (UINT y = 0; y < G.h; y++) for (UINT x = 0; x < G.w; x++) { const float nx = (x + 0.5f) / G.w * 2 - 1, ny = 1 - (y + 0.5f) / G.h * 2; auto un = [&](float z) { V3 a = xform(inv, {nx, ny, z}, 1); float w = inv.m[3] * nx + inv.m[7] * ny + inv.m[11] * z + inv.m[15]; return a * (1 / w); };
        const V3 a = s.eye, d = norm(un(0.99f) - a); if (d.y >= -0.02f) continue; const V3 g = a + d * (-a.y / d.y); const bool b0 = shaded(g, 30), b1 = shaded(g, -10); const size_t i = y * G.w + x;
        if (b0 == b1 || S[0][i] == 1 || S.back()[i] == 1) continue; want[i] = b1 ? 1 : 2; must++; }
    int lag = -1; std::string tr; if (must < 3000) infra("lag scene: too few changing pixels");
    for (size_t k = 1; k < S.size(); k++) { double e = 0; size_t n = 0; for (size_t i = 0; i < N; i++) if (want[i] && S[k][i] != 1) { e += want[i] == 1 ? S[k][i] / 255.0 : 1 - S[k][i] / 255.0; n++; }
        e = 100 * e / n; if (k <= 8) { char b[16]; std::snprintf(b, sizeof b, " %.1f", e); tr += b; } if (e < 10 && lag < 0) lag = (int)k; }
    const bool pass = lag >= 0 && lag <= kLagMax;
    std::printf("RT LAG %s q%d%s%s: %zu pixels change, followed after %d frame(s) (limit %d); left over %% in frames 1..8:%s\n", pass ? "PASS" : "FAIL", q, O.plant.empty() ? "" : " plant ", O.plant.c_str(), must, lag, kLagMax, tr.c_str());
    rtvk::shutdown(); return pass ? 0 : 1;
}

int runTime(UINT w, UINT h, int q) {
    start(q, w, h); const auto meshes = loadMeshes(); Compose comp; std::vector<double> tr, co;
    for (int k = 0; k < 160; k++) {
        const Scene s = flickerScene(meshes, 1000 + k); drawScene(s); rtPass(s, 1000 + k, q);
        G.ctx->Begin(G.qDis); comp.run(s, q, false, true); G.ctx->End(G.qDis); G.ctx->Flush();
        D3D11_QUERY_DATA_TIMESTAMP_DISJOINT dj{}; UINT64 a = 0, b = 0; while (G.ctx->GetData(G.qDis, &dj, sizeof dj, 0) == S_FALSE) usleep(50);
        while (G.ctx->GetData(G.qT0, &a, 8, 0) == S_FALSE) {} while (G.ctx->GetData(G.qT1, &b, 8, 0) == S_FALSE) {}
        if (k >= 40) { tr.push_back(rtvk::stats().traceGpuMs); if (!dj.Disjoint) co.push_back(1e3 * (double)(b - a) / (double)dj.Frequency); }
    }
    auto med = [](std::vector<double>& v) { std::sort(v.begin(), v.end()); return v.empty() ? -1.0 : v[v.size() / 2]; };
    const double t = med(tr), c = med(co); std::printf("RT TIME %ux%u q%d: trace %.3f ms, compose %.3f ms, total %.3f ms (GPU, median of %zu frames)\n", w, h, q, t, c, t + c, tr.size()); rtvk::shutdown(); return 0;
}

// gate: every mode in its own process (the RT module reads its bias once). A quality passes when its flicker is at most the noise floor's
// (off, mean of the seeds) + the margin on both regions, false / missed shadows stay small, and the shadow follows a jump.
// Margin = 3 sigma of "off" itself over 8 bob phases (--seed 0..7, pctest 23.12: ship t2 0.023..0.059 sigma 0.014, spark 0.04..0.23 sigma 0.069;
// rock t2 0.005..0.013 sigma 0.003, spark 0.008..0.024 sigma 0.006): what the scene's own motion does to the numbers. The same seed repeats
// exactly, so off and RT are compared on the same phases. (b20rel 00ccf2062: q0 ship +0.37 / rock +0.15.)
constexpr double kMargin[2][2] = {{0.042, 0.21}, {0.010, 0.018}};   // [ship, rock][t2, spark]
constexpr double kFalseMax = 0.5, kMissedMax = 2.0;                 // % (a right mask: under 0.05 and 0)
struct Row { double v[7] = {}; bool ok = false; };
std::string sub(const char* self, const std::string& args) { std::string out; char b[512]; FILE* p = popen((std::string("'") + self + "' " + args + " 2>/dev/null").c_str(), "r"); if (!p) return out; while (std::fgets(b, sizeof b, p)) out += b; pclose(p); return out; }
Row measure(const char* self, const std::string& mode, int seeds, const std::string& extra) {
    Row m; for (int s = 0; s < seeds; s++) { const std::string o = sub(self, "run " + mode + " --seed " + std::to_string(s) + " --lod " + std::to_string(O.lod) + extra); std::printf("%s", o.c_str()); double v[7]; char n[8]; const char* l = std::strstr(o.c_str(), "RT FLICKER ");
        if (!l || std::sscanf(l, "RT FLICKER %7s ship t2 %lf spark %lf rock t2 %lf spark %lf trace_ms %lf false %lf missed %lf", n, v, v + 1, v + 2, v + 3, v + 4, v + 5, v + 6) != 8) return Row{};
        for (int k = 0; k < 7; k++) m.v[k] += v[k] / seeds; } m.ok = true; return m;
}
int runGate(const char* self) {
    const int seeds = 2; const Row off = measure(self, "off", seeds, ""); if (!off.ok) infra("off did not run"); const std::string ex = O.plant.empty() || O.plant == "frozen" ? "" : " --plant " + O.plant; std::string bad;
    for (const char* q : {"q0", "q1", "q2"}) {
        const Row r = measure(self, q, seeds, ex); if (!r.ok) { infra("a quality did not run"); } char b[160]; const char* rg[2] = {"ship", "rock"}; const char* mt[2] = {"t2", "spark"};
        for (int a = 0; a < 2; a++) for (int m = 0; m < 2; m++) { const double x = r.v[a * 2 + m], mx = off.v[a * 2 + m] + kMargin[a][m]; if (x > mx) { std::snprintf(b, sizeof b, " %s %s %s %.3f (max %.3f);", q, rg[a], mt[m], x, mx); bad += b; } }
        if (r.v[5] > kFalseMax) { std::snprintf(b, sizeof b, " %s false shadow %.2f %% (max %.1f);", q, r.v[5], kFalseMax); bad += b; }
        if (r.v[6] > kMissedMax) { std::snprintf(b, sizeof b, " %s missed shadow %.2f %% (max %.1f);", q, r.v[6], kMissedMax); bad += b; }
        const std::string l = sub(self, std::string("lag ") + q + (O.plant == "frozen" ? " --plant frozen" : "")); std::printf("%s", l.c_str()); if (l.find("RT LAG PASS") == std::string::npos) { bad += std::string(" ") + q + " lag;"; }
    }
    std::printf("FLICKER GATE %s%s\n", bad.empty() ? "PASS" : "FAIL:", bad.c_str());
    if (!O.plant.empty()) { std::printf("FLICKER GATE PLANT %s %s\n", O.plant.c_str(), bad.empty() ? "MISSED" : "CAUGHT"); return bad.empty(); } return !bad.empty();
}

int run(int argc, char** argv) {
    std::vector<std::string> a; for (int i = 1; i < argc; i++) { const std::string s = argv[i]; if (s == "--seed" && i + 1 < argc) O.seed = std::atoi(argv[++i]); else if (s == "--lod" && i + 1 < argc) O.lod = std::clamp(std::atoi(argv[++i]), 0, 2); else if (s == "--plant" && i + 1 < argc) O.plant = argv[++i]; else a.push_back(s); }
    const std::string cmd = a.empty() ? "" : a[0]; if (cmd == "gate") return runGate(argv[0]);
    setenv("DXVK_BSP_RT", "1", 0); setenv("DXVK_WSI_DRIVER", "SDL2", 0); setenv("SDL_AUDIODRIVER", "dummy", 1);
    if (SDL_Init(SDL_INIT_VIDEO) != 0) std::fprintf(stderr, "log: SDL video: %s\n", SDL_GetError());
    const int q = a.size() > 1 ? qOf(a[cmd == "time" && a.size() > 3 ? 3 : 1]) : -2;
    if (cmd == "run" && q >= -1) return runFlicker(q, nullptr);
    if (cmd == "shot" && q >= -1 && a.size() > 2) return runFlicker(q, a[2].c_str());
    if (cmd == "lag" && q >= 0) return runLag(q);
    if (cmd == "time" && q >= 0 && a.size() > 3) return runTime(std::atoi(a[1].c_str()), std::atoi(a[2].c_str()), q);
    std::printf("rt_flicker run off|q0|q1|q2 | gate | lag Q | time W H Q | shot MODE FILE  [--seed N --lod N --plant noise|bias|bigbias|frozen]\n"); return 2;
}
}  // namespace

// _exit as rt_test.cpp: DXVK's pipeline workers may still run when a short command ends
int main(int argc, char** argv) { const int rc = run(argc, argv); std::fflush(stdout); std::fflush(stderr); _exit(rc); }
