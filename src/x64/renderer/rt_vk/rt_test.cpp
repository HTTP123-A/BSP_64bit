// rt_test.cpp - offscreen harness of the RT side path (rt_vk.cpp) on DXVK-native, no window (SDL "offscreen" video), no audio.
// The harness plays r4's part: a D3D11 scene pass (colour + D32 depth), the RT pass on DXVK's Vulkan queue, a D3D11 compose pass.
//   rt_test probe                      availability line ("RT AVAIL yes|no: why")
//   rt_test check                      RT shadow mask of a known scene vs the CPU's expected silhouette -> "RT SHADOW CHECK PASS|FAIL"
//   rt_test paths                      the same known scene through the other geometry paths, each against the CPU's expected result: dyn (the box as a
//                                      dynamic mesh), alpha (box with a texture opaque on one half), motion (object motion written, mask unchanged), churn
//                                      (300 frames of adding / removing meshes: pools, compaction, freeing), camrel (positions relative to the eye, as the host) -> "RT PATH <name> PASS|FAIL", "RT PATHS PASS|FAIL"
//   rt_test hash off|shadows|reflections Q   composed frame of the bench scene, 1280x720 -> "RT HASH <mode> <active> <fnv64>"
//   rt_test bench W H off|shadows|reflections Q SHIPS   -> "RT BENCH ..." (GPU ms of TLAS + trace, wall ms/frame vs rt=off)
//   rt_test shot off|shadows|reflections Q FILE.ppm     -> composed image of the bench scene, 1280x720
//   rt_test plants                     probe with RT_PLANT=noext / lowvram, check with RT_PLANT=transpose (set in-process, fresh rtvk state
//                                      each) -> "RT PLANT <name> CAUGHT|MISSED (...)", last line "RT PLANTS PASS|FAIL"
//   rt_test offpixels                  bench frame with rt=off twice, then with rtvk init'ed with mode OFF (and after an RT frame + shutdown)
//                                      -> "RT OFF STOCK PASS|FAIL <fnv64>" (rt=off = stock pixels), "RT OFF AFTER RT PASS|FAIL|SKIP <fnv64>"
// env: DXVK_BSP_RT is set to 1 when the mode is not off (unless already set; Linux only); RT_PLANT=transpose|noext|lowvram (backend plants);
//      RT_TEST_DEPTH=d24: depth R24G8_TYPELESS + D24_UNORM_S8_UINT DSV + R24_UNORM_X8_TYPELESS SRV (the game's) instead of R32 / D32_FLOAT.
//      RT_TEST_DEBUG=1 (Windows): D3D12 debug layer (2: + GPU-based validation) when the PC has it; its messages are counted ->
//      "RT DEBUG LAYER PASS|FAIL|SKIP".
// Windows (rt_dxr.cpp backend, build_rt_test_win.py): no window, no SDL; the D3D11 device is made on BSP_ADAPTER=<part of the name>, else the
// high-performance adapter (IDXGIFactory6), else the one with the most video memory, as the game (bsp_r4host.cpp hostPickAdapter).
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <windows.h>
#include <d3d12.h>
#include <d3d12sdklayers.h>
#include <dxgi1_6.h>
#include <stdlib.h>
#else
#include <SDL2/SDL.h>
#include <unistd.h>
#endif
#include <d3d11.h>
#include <dxgi.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <chrono>
#include <string>
#include <vector>
#include "rt_vk.h"
#include "rt_test_dxbc.h"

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
M4 inverse(const M4& a) {
    const float* m = a.m; float inv[16];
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
    float det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12]; M4 r; for (int i = 0; i < 16; i++) r.m[i] = inv[i] / det; return r;
}
V3 xform(const M4& a, V3 p, float w) { return {a.m[0]*p.x + a.m[4]*p.y + a.m[8]*p.z + a.m[12]*w, a.m[1]*p.x + a.m[5]*p.y + a.m[9]*p.z + a.m[13]*w, a.m[2]*p.x + a.m[6]*p.y + a.m[10]*p.z + a.m[14]*w}; }

// ---- meshes ------------------------------------------------------------------------------------------------------------------------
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
    for (int s = 0; s < seg; s++) quad(m, first + s * 2, first + s * 2 + 2, first + s * 2 + 3, first + s * 2 + 1);
    uint32_t top = vtx(m, alongZ ? base + V3{0, 0, h} : base + V3{0, h, 0});
    for (int s = 0; s < seg; s++) m.i.insert(m.i.end(), {first + s * 2 + 1, first + s * 2 + 3, top});
}
void blockAt(Mesh& m, V3 c, V3 s) { Mesh b = box(); uint32_t o = (uint32_t)(m.p.size() / 3);
    for (size_t k = 0; k < b.p.size(); k += 3) vtx(m, {c.x + b.p[k] * s.x, c.y + b.p[k + 1] * s.y, c.z + b.p[k + 2] * s.z}); for (auto i : b.i) m.i.push_back(i + o); }
Mesh ship() {   // procedural cruiser, 180 m x 20 m, waterline y = 0, ~40k triangles (a BSP ship model is 10-60k)
    Mesh m; const int L = 320, R = 48;
    for (int s = 0; s <= L; s++) { float t = (float)s / L, z = (t - 0.5f) * 180, w = 10 * std::pow(std::sin(3.14159265f * std::min(1.f, t * 1.15f)), 0.6f) + 0.2f;
        for (int k = 0; k <= R; k++) { float a = 3.14159265f * k / R, y = -std::sin(a) * 7 + 0, x = std::cos(a) * w; vtx(m, {x, y < 0 ? y : 0, z}); }
        for (int k = 0; k <= R / 2; k++) { float x = w * (1 - 2.f * k / (R / 2)); vtx(m, {x, 6.f + 1.5f * t, z}); } }
    const int row = (R + 1) + (R / 2 + 1);
    for (int s = 0; s < L; s++) { for (int k = 0; k < R; k++) quad(m, s * row + k, (s + 1) * row + k, (s + 1) * row + k + 1, s * row + k + 1);
        for (int k = 0; k < R / 2; k++) quad(m, s * row + R + 1 + k, (s + 1) * row + R + 1 + k, (s + 1) * row + R + 2 + k, s * row + R + 2 + k);
        quad(m, s * row, (s + 1) * row, (s + 1) * row + R + 1, s * row + R + 1); quad(m, s * row + R, (s + 1) * row + R, (s + 1) * row + row - 1, s * row + row - 1); }
    blockAt(m, {0, 13, 10}, {12, 12, 30}); blockAt(m, {0, 24, 16}, {7, 10, 10}); blockAt(m, {0, 12, -25}, {10, 8, 14});
    cylinder(m, {0, 18, -6}, 3.5f, 16, 96); cylinder(m, {0, 16, -18}, 3.5f, 14, 96); cylinder(m, {0, 25, 16}, 0.6f, 30, 32);
    for (float z : {55.f, 40.f, -45.f, -60.f}) { cylinder(m, {0, 7.5f, z}, 4.5f, 3, 96); for (float x : {-1.2f, 1.2f}) cylinder(m, {x, 9, z + (z > 0 ? 3.f : -3.f)}, 0.35f, z > 0 ? 14.f : -14.f, 32, true); }
    for (int k = 0; k < 24; k++) cylinder(m, {k % 2 ? 8.5f : -8.5f, 7.5f, -30.f + 2.5f * k}, 0.8f, 2.5f, 48);   // AA mounts
    return m;
}
Mesh island(int n, float size) {   // heightfield, (n-1)^2 * 2 triangles
    Mesh m;
    for (int z = 0; z < n; z++) for (int x = 0; x < n; x++) { float fx = (x / (n - 1.f) - 0.5f) * size, fz = (z / (n - 1.f) - 0.5f) * size, r2 = (fx * fx + fz * fz) / (size * size * 0.06f);
        float h = 140 * std::exp(-r2) * (0.75f + 0.25f * std::sin(fx * 0.03f) * std::cos(fz * 0.027f)) + 6 * std::sin(fx * 0.11f + fz * 0.07f) - 12; vtx(m, {fx, h, fz}); }
    for (int z = 0; z + 1 < n; z++) for (int x = 0; x + 1 < n; x++) quad(m, z * n + x, z * n + x + 1, (z + 1) * n + x + 1, (z + 1) * n + x);
    return m;
}
std::vector<float> withNormals(const Mesh& m, bool flat) {   // D3D vertex buffer: pos + normal (smooth by accumulation)
    std::vector<V3> n(m.p.size() / 3, V3{0, 0, 0});
    for (size_t k = 0; k < m.i.size(); k += 3) { V3 a{m.p[m.i[k]*3], m.p[m.i[k]*3+1], m.p[m.i[k]*3+2]}, b{m.p[m.i[k+1]*3], m.p[m.i[k+1]*3+1], m.p[m.i[k+1]*3+2]}, c{m.p[m.i[k+2]*3], m.p[m.i[k+2]*3+1], m.p[m.i[k+2]*3+2]};
        V3 f = cross(b - a, c - a); if (flat) f = norm(f); for (int j = 0; j < 3; j++) n[m.i[k + j]] = n[m.i[k + j]] + f; }
    std::vector<float> v; for (size_t k = 0; k < n.size(); k++) { V3 nn = norm(n[k]); v.insert(v.end(), {m.p[k*3], m.p[k*3+1], m.p[k*3+2], nn.x, nn.y, nn.z}); }
    return v;
}

// ---- D3D11 side ---------------------------------------------------------------------------------------------------------------------
struct GMesh { ID3D11Buffer* vb = nullptr; ID3D11Buffer* ib = nullptr; UINT n = 0; int rt = -1; };
struct CB { float vp[16]; float world[16]; float color[4]; float sun[4]; int mode[4]; };
struct Obj { int mesh; M4 world; uint32_t rgba; };
struct D3D {
    ID3D11Device* dev = nullptr; ID3D11DeviceContext* ctx = nullptr;
    ID3D11VertexShader* vsScene = nullptr; ID3D11PixelShader* psScene = nullptr; ID3D11VertexShader* vsFull = nullptr; ID3D11PixelShader* psComp = nullptr;
    ID3D11InputLayout* il = nullptr; ID3D11Buffer* cb = nullptr; ID3D11RasterizerState* rs = nullptr; ID3D11DepthStencilState* ds = nullptr;
    UINT w = 0, h = 0;
    ID3D11Texture2D *color = nullptr, *depth = nullptr, *mask = nullptr, *refl = nullptr, *final = nullptr, *stage = nullptr, *stageMask = nullptr, *stage1 = nullptr;
    ID3D11RenderTargetView *colorRtv = nullptr, *finalRtv = nullptr; ID3D11DepthStencilView* dsv = nullptr;
    ID3D11ShaderResourceView *colorSrv = nullptr, *maskSrv = nullptr, *reflSrv = nullptr, *depthSrv = nullptr;
} G;
bool g_d24 = false;   // RT_TEST_DEPTH=d24: the game's depth formats

template <class T> void rel(T*& p) { if (p) { p->Release(); p = nullptr; } }
void setEnv(const char* k, const char* v, bool overwrite) {   // v = "" removes k
#ifdef _WIN32
    if (!overwrite) { size_t n = 0; getenv_s(&n, nullptr, 0, k); if (n) return; }
    _putenv_s(k, v);
#else
    if (*v) setenv(k, v, overwrite ? 1 : 0); else unsetenv(k);
#endif
}

bool fail(const char* what) { std::printf("RT TEST INFRA: %s\n", what); return false; }
ID3D11Texture2D* tex(UINT w, UINT h, DXGI_FORMAT f, UINT bind, D3D11_USAGE u = D3D11_USAGE_DEFAULT, UINT cpu = 0) {
    D3D11_TEXTURE2D_DESC d{}; d.Width = w; d.Height = h; d.MipLevels = 1; d.ArraySize = 1; d.Format = f; d.SampleDesc.Count = 1; d.Usage = u; d.BindFlags = bind; d.CPUAccessFlags = cpu;
    ID3D11Texture2D* t = nullptr; G.dev->CreateTexture2D(&d, nullptr, &t); return t;
}
#ifdef _WIN32
std::string adapterName(const DXGI_ADAPTER_DESC1& d) { char nm[256] = {}; WideCharToMultiByte(CP_UTF8, 0, d.Description, -1, nm, sizeof nm, nullptr, nullptr); return nm; }
IDXGIAdapter1* pickAdapter() {   // as the game: BSP_ADAPTER=<part of the name>, else HIGH_PERFORMANCE (IDXGIFactory6), else most dedicated memory
    char forced[128] = {}; GetEnvironmentVariableA("BSP_ADAPTER", forced, sizeof forced);
    IDXGIFactory1* f1 = nullptr;
    if (FAILED(CreateDXGIFactory1(__uuidof(IDXGIFactory1), (void**)&f1))) { std::printf("log: adapter: CreateDXGIFactory1 failed, default adapter\n"); return nullptr; }
    IDXGIAdapter1 *byName = nullptr, *byMem = nullptr, *pref = nullptr; SIZE_T mostMem = 0;
    IDXGIFactory6* f6 = nullptr;
    if (SUCCEEDED(f1->QueryInterface(__uuidof(IDXGIFactory6), (void**)&f6))) {
        if (FAILED(f6->EnumAdapterByGpuPreference(0, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, __uuidof(IDXGIAdapter1), (void**)&pref))) pref = nullptr;
        f6->Release();
    }
    if (pref) { DXGI_ADAPTER_DESC1 d; pref->GetDesc1(&d); if (d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) rel(pref); }
    for (UINT i = 0;; ++i) {
        IDXGIAdapter1* a = nullptr;
        if (f1->EnumAdapters1(i, &a) == DXGI_ERROR_NOT_FOUND) break;
        DXGI_ADAPTER_DESC1 d; a->GetDesc1(&d);
        const bool soft = (d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) != 0; const std::string nm = adapterName(d);
        std::printf("log: adapter %u: %s, %llu MB dedicated%s\n", i, nm.c_str(), (unsigned long long)(d.DedicatedVideoMemory >> 20), soft ? " (software, skipped)" : "");
        if (!soft && !byName && forced[0] && nm.find(forced) != std::string::npos) { a->AddRef(); byName = a; }
        if (!soft && (d.DedicatedVideoMemory > mostMem || !byMem)) { rel(byMem); a->AddRef(); byMem = a; mostMem = d.DedicatedVideoMemory; }
        a->Release();
    }
    f1->Release();
    const char* why = "BSP_ADAPTER"; IDXGIAdapter1* pick = byName;
    if (!pick) { pick = pref; why = "high-performance"; }
    if (!pick) { pick = byMem; why = "most video memory"; }
    if (pick) pick->AddRef();
    rel(byName); rel(pref); rel(byMem);
    if (!pick) { std::printf("log: adapter: none found, default adapter\n"); return nullptr; }
    DXGI_ADAPTER_DESC1 d; pick->GetDesc1(&d);
    std::printf("log: adapter: using %s (%s), %llu MB dedicated\n", adapterName(d).c_str(), why, (unsigned long long)(d.DedicatedVideoMemory >> 20));
    return pick;
}
#endif
bool device() {
    D3D_FEATURE_LEVEL fl = D3D_FEATURE_LEVEL_11_0, got{};
#ifdef _WIN32
    IDXGIAdapter1* pick = pickAdapter();   // the game's flags (BGRA support)
    HRESULT hr = D3D11CreateDevice(pick, pick ? D3D_DRIVER_TYPE_UNKNOWN : D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, &fl, 1, D3D11_SDK_VERSION, &G.dev, &got, &G.ctx);
    rel(pick);
    if (FAILED(hr)) return fail("D3D11CreateDevice");
#else
    if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, &fl, 1, D3D11_SDK_VERSION, &G.dev, &got, &G.ctx))) return fail("D3D11CreateDevice");
#endif
    G.dev->CreateVertexShader(dxbc_VSScene, sizeof dxbc_VSScene, nullptr, &G.vsScene); G.dev->CreatePixelShader(dxbc_PSScene, sizeof dxbc_PSScene, nullptr, &G.psScene);
    G.dev->CreateVertexShader(dxbc_VSFull, sizeof dxbc_VSFull, nullptr, &G.vsFull); G.dev->CreatePixelShader(dxbc_PSCompose, sizeof dxbc_PSCompose, nullptr, &G.psComp);
    D3D11_INPUT_ELEMENT_DESC ie[2] = {{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0}, {"NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0}};
    G.dev->CreateInputLayout(ie, 2, dxbc_VSScene, sizeof dxbc_VSScene, &G.il);
    D3D11_BUFFER_DESC bd{}; bd.ByteWidth = sizeof(CB); bd.Usage = D3D11_USAGE_DEFAULT; bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER; G.dev->CreateBuffer(&bd, nullptr, &G.cb);
    D3D11_RASTERIZER_DESC rd{}; rd.FillMode = D3D11_FILL_SOLID; rd.CullMode = D3D11_CULL_NONE; rd.DepthClipEnable = TRUE; G.dev->CreateRasterizerState(&rd, &G.rs);
    D3D11_DEPTH_STENCIL_DESC dd{}; dd.DepthEnable = TRUE; dd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL; dd.DepthFunc = D3D11_COMPARISON_LESS; G.dev->CreateDepthStencilState(&dd, &G.ds);
    return G.vsScene && G.psScene && G.vsFull && G.psComp && G.il && G.cb ? true : fail("D3D11 shaders/states");
}
void releaseTargets() {   // call with rtvk shut down (the backend may hold the old textures while RT is on)
    rel(G.colorRtv); rel(G.finalRtv); rel(G.dsv); rel(G.colorSrv); rel(G.maskSrv); rel(G.reflSrv); rel(G.depthSrv);
    rel(G.color); rel(G.depth); rel(G.mask); rel(G.refl); rel(G.final); rel(G.stage); rel(G.stageMask); rel(G.stage1);
}
void targets(UINT w, UINT h) {
    releaseTargets();   // modes that render several times in one process (plants, offpixels)
    G.w = w; G.h = h;
    G.color = tex(w, h, DXGI_FORMAT_R8G8B8A8_UNORM, D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE);
    G.final = tex(w, h, DXGI_FORMAT_R8G8B8A8_UNORM, D3D11_BIND_RENDER_TARGET);
    G.depth = tex(w, h, g_d24 ? DXGI_FORMAT_R24G8_TYPELESS : DXGI_FORMAT_R32_TYPELESS, D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE);
    G.mask = tex(w, h, DXGI_FORMAT_R32_FLOAT, D3D11_BIND_UNORDERED_ACCESS | D3D11_BIND_SHADER_RESOURCE);
    G.refl = tex(w, h, DXGI_FORMAT_R16G16B16A16_FLOAT, D3D11_BIND_UNORDERED_ACCESS | D3D11_BIND_SHADER_RESOURCE);
    G.stage = tex(w, h, DXGI_FORMAT_R8G8B8A8_UNORM, 0, D3D11_USAGE_STAGING, D3D11_CPU_ACCESS_READ);
    G.stageMask = tex(w, h, DXGI_FORMAT_R32_FLOAT, 0, D3D11_USAGE_STAGING, D3D11_CPU_ACCESS_READ);
    G.stage1 = tex(1, 1, DXGI_FORMAT_R8G8B8A8_UNORM, 0, D3D11_USAGE_STAGING, D3D11_CPU_ACCESS_READ);
    G.dev->CreateRenderTargetView(G.color, nullptr, &G.colorRtv); G.dev->CreateRenderTargetView(G.final, nullptr, &G.finalRtv);
    D3D11_DEPTH_STENCIL_VIEW_DESC dv{}; dv.Format = g_d24 ? DXGI_FORMAT_D24_UNORM_S8_UINT : DXGI_FORMAT_D32_FLOAT; dv.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D; G.dev->CreateDepthStencilView(G.depth, &dv, &G.dsv);
    D3D11_SHADER_RESOURCE_VIEW_DESC sv{}; sv.Format = g_d24 ? DXGI_FORMAT_R24_UNORM_X8_TYPELESS : DXGI_FORMAT_R32_FLOAT; sv.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; sv.Texture2D.MipLevels = 1;
    G.dev->CreateShaderResourceView(G.depth, &sv, &G.depthSrv);   // as the game: its depth has an SRV too (proves the format/bind combination)
    if (!G.depth || !G.dsv || !G.depthSrv) std::printf("RT TEST INFRA: depth %s texture/DSV/SRV\n", g_d24 ? "d24" : "d32");
    G.dev->CreateShaderResourceView(G.color, nullptr, &G.colorSrv); G.dev->CreateShaderResourceView(G.mask, nullptr, &G.maskSrv); G.dev->CreateShaderResourceView(G.refl, nullptr, &G.reflSrv);
    // mask = 1 (lit) and reflections = 0 until the RT pass writes them (rt=off composes with mode 0 anyway)
    ID3D11UnorderedAccessView* u = nullptr; G.dev->CreateUnorderedAccessView(G.mask, nullptr, &u); const float one[4] = {1, 1, 1, 1}; G.ctx->ClearUnorderedAccessViewFloat(u, one); u->Release();
    G.dev->CreateUnorderedAccessView(G.refl, nullptr, &u); const float zero[4] = {}; G.ctx->ClearUnorderedAccessViewFloat(u, zero); u->Release();
}
GMesh upload(const Mesh& m, bool flat, bool rt) {
    GMesh g; std::vector<float> v = withNormals(m, flat);
    D3D11_BUFFER_DESC bd{}; bd.Usage = D3D11_USAGE_IMMUTABLE; D3D11_SUBRESOURCE_DATA sd{};
    bd.ByteWidth = (UINT)(v.size() * 4); bd.BindFlags = D3D11_BIND_VERTEX_BUFFER; sd.pSysMem = v.data(); G.dev->CreateBuffer(&bd, &sd, &g.vb);
    bd.ByteWidth = (UINT)(m.i.size() * 4); bd.BindFlags = D3D11_BIND_INDEX_BUFFER; sd.pSysMem = m.i.data(); G.dev->CreateBuffer(&bd, &sd, &g.ib);
    g.n = (UINT)m.i.size();
    if (rt && rtvk::active() != rtvk::OFF) {
        g.rt = rtvk::addMesh(m.p.data(), (uint32_t)(m.p.size() / 3), m.i.data(), (uint32_t)m.i.size());
        const auto& st = rtvk::stats();
        std::printf("RT BLAS mesh %d: %zu triangles, build gpu %.3f ms, cpu %.1f ms (upload + build + wait); BLAS total %.2f MB, geometry total %.2f MB\n",
                    g.rt, m.i.size() / 3, st.blasGpuMs, st.blasCpuMs, st.blasBytes / 1048576.0, st.geomBytes / 1048576.0);
    }
    return g;
}
struct Scene { std::vector<GMesh> meshes; std::vector<Obj> objs; V3 eye, at, sun; float fov = 60; };
void freeMeshes(Scene& s) { for (GMesh& g : s.meshes) { rel(g.vb); rel(g.ib); } s.meshes.clear(); }   // D3D11 buffers; rtvk meshes go with shutdown()
M4 viewProj(const Scene& s) { return mul(persp(s.fov, (float)G.w / G.h, 1.0f, 12000.f), lookAt(s.eye, s.at)); }

void drawScene(const Scene& s) {
    const float clear[4] = {0.55f, 0.68f, 0.85f, 1};
    G.ctx->ClearRenderTargetView(G.colorRtv, clear); G.ctx->ClearDepthStencilView(G.dsv, D3D11_CLEAR_DEPTH | (g_d24 ? D3D11_CLEAR_STENCIL : 0), 1, 0);
    G.ctx->OMSetRenderTargets(1, &G.colorRtv, G.dsv); G.ctx->OMSetDepthStencilState(G.ds, 0); G.ctx->RSSetState(G.rs);
    D3D11_VIEWPORT vp{0, 0, (float)G.w, (float)G.h, 0, 1}; G.ctx->RSSetViewports(1, &vp);
    G.ctx->IASetInputLayout(G.il); G.ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    G.ctx->VSSetShader(G.vsScene, nullptr, 0); G.ctx->PSSetShader(G.psScene, nullptr, 0); G.ctx->VSSetConstantBuffers(0, 1, &G.cb); G.ctx->PSSetConstantBuffers(0, 1, &G.cb);
    M4 vpm = viewProj(s);
    for (const Obj& o : s.objs) {
        CB c{}; std::memcpy(c.vp, vpm.m, 64); std::memcpy(c.world, o.world.m, 64);
        c.color[0] = (o.rgba & 255) / 255.f; c.color[1] = ((o.rgba >> 8) & 255) / 255.f; c.color[2] = ((o.rgba >> 16) & 255) / 255.f; c.sun[0] = s.sun.x; c.sun[1] = s.sun.y; c.sun[2] = s.sun.z;
        G.ctx->UpdateSubresource(G.cb, 0, nullptr, &c, 0, 0);
        const GMesh& g = s.meshes[o.mesh]; UINT stride = 24, off = 0;
        G.ctx->IASetVertexBuffers(0, 1, &g.vb, &stride, &off); G.ctx->IASetIndexBuffer(g.ib, DXGI_FORMAT_R32_UINT, 0); G.ctx->DrawIndexed(g.n, 0, 0);
    }
    G.ctx->OMSetRenderTargets(0, nullptr, nullptr);
}
void compose(int mode) {
    CB c{}; c.mode[0] = mode; G.ctx->UpdateSubresource(G.cb, 0, nullptr, &c, 0, 0);
    G.ctx->OMSetRenderTargets(1, &G.finalRtv, nullptr); G.ctx->VSSetShader(G.vsFull, nullptr, 0); G.ctx->PSSetShader(G.psComp, nullptr, 0);
    G.ctx->PSSetConstantBuffers(0, 1, &G.cb); ID3D11ShaderResourceView* srv[3] = {G.colorSrv, G.maskSrv, G.reflSrv}; G.ctx->PSSetShaderResources(0, 3, srv);
    G.ctx->IASetInputLayout(nullptr); G.ctx->Draw(3, 0);
    ID3D11ShaderResourceView* none[3] = {}; G.ctx->PSSetShaderResources(0, 3, none); G.ctx->OMSetRenderTargets(0, nullptr, nullptr);
}
// prevMove: every instance was at (its place + prevMove) last frame; dyn: dynamic meshes of the frame; motion: object motion output
bool rtPass(const Scene& s, uint32_t frame, const V3* prevMove = nullptr, const rtvk::DynMesh* dyn = nullptr, uint32_t nDyn = 0, ID3D11Texture2D* motion = nullptr, bool camRel = false) {
    if (rtvk::active() == rtvk::OFF) return false;
    std::vector<rtvk::Instance> in;
    for (const Obj& o : s.objs) if (s.meshes[o.mesh].rt >= 0) { rtvk::Instance i{}; std::memcpy(i.world, o.world.m, 64); std::memcpy(i.prev, o.world.m, 64);
        if (prevMove) { i.prev[12] += prevMove->x; i.prev[13] += prevMove->y; i.prev[14] += prevMove->z; } i.mesh = s.meshes[o.mesh].rt; i.rgba = o.rgba; in.push_back(i); }
    rtvk::setInstances(in.data(), (uint32_t)in.size()); rtvk::setDynamic(dyn, nDyn);
    rtvk::Frame f{}; M4 inv = inverse(viewProj(s)); std::memcpy(f.invViewProj, inv.m, 64);
    if (camRel) { const float e[3] = {s.eye.x, s.eye.y, s.eye.z}; f.camRel = true; for (int c = 0; c < 4; c++) for (int k = 0; k < 3; k++) f.invViewProj[c * 4 + k] = (float)(inv.m[c * 4 + k] - (double)e[k] * inv.m[c * 4 + 3]); }   // as the host
    f.cam[0] = s.eye.x; f.cam[1] = s.eye.y; f.cam[2] = s.eye.z; f.sunDir[0] = s.sun.x; f.sunDir[1] = s.sun.y; f.sunDir[2] = s.sun.z; f.waterY = 0; f.frame = frame;
    return rtvk::trace(G.depth, rtvk::active() == rtvk::SHADOWS ? G.mask : G.refl, f, motion);
}
void syncGpu() { D3D11_BOX b{0, 0, 0, 1, 1, 1}; G.ctx->CopySubresourceRegion(G.stage1, 0, 0, 0, 0, G.final, 0, &b); D3D11_MAPPED_SUBRESOURCE m; if (SUCCEEDED(G.ctx->Map(G.stage1, 0, D3D11_MAP_READ, 0, &m))) G.ctx->Unmap(G.stage1, 0); }
std::vector<uint8_t> readFinal() {
    G.ctx->CopyResource(G.stage, G.final); std::vector<uint8_t> px(G.w * G.h * 4); D3D11_MAPPED_SUBRESOURCE m{};
    if (SUCCEEDED(G.ctx->Map(G.stage, 0, D3D11_MAP_READ, 0, &m))) { for (UINT y = 0; y < G.h; y++) std::memcpy(&px[y * G.w * 4], (uint8_t*)m.pData + y * m.RowPitch, G.w * 4); G.ctx->Unmap(G.stage, 0); }
    return px;
}
std::vector<float> readMask() {
    G.ctx->CopyResource(G.stageMask, G.mask); std::vector<float> px(G.w * G.h); D3D11_MAPPED_SUBRESOURCE m{};
    if (SUCCEEDED(G.ctx->Map(G.stageMask, 0, D3D11_MAP_READ, 0, &m))) { for (UINT y = 0; y < G.h; y++) std::memcpy(&px[y * G.w], (uint8_t*)m.pData + y * m.RowPitch, G.w * 4); G.ctx->Unmap(G.stageMask, 0); }
    return px;
}
int modeOf(const char* s) { return !std::strcmp(s, "shadows") ? rtvk::SHADOWS : !std::strcmp(s, "reflections") ? rtvk::REFLECTIONS : rtvk::OFF; }
const char* modeName(int m) { return m == rtvk::SHADOWS ? "shadows" : m == rtvk::REFLECTIONS ? "reflections" : "off"; }
int g_offLines = 0;   // log lines that end RT ("... -> rt=off"): the owner's rule is exactly one
void logLine(const char* s) { if (std::strstr(s, "-> rt=off")) g_offLines++; std::printf("log: %s\n", s); }

Mesh groundMesh() { Mesh m; uint32_t a = vtx(m, {-6000, 0, -6000}), b = vtx(m, {6000, 0, -6000}), c = vtx(m, {6000, 0, 6000}), d = vtx(m, {-6000, 0, 6000}); quad(m, a, b, c, d); return m; }

// bench scene: sea + island + SHIPS cruisers on rings around it; ships move with the frame number (TLAS rebuilt every frame)
Scene bench(int ships, uint32_t frame, Scene* reuse) {
    Scene s;
    if (reuse) s.meshes = reuse->meshes;
    else { s.meshes.push_back(upload(groundMesh(), false, false)); s.meshes.push_back(upload(island(256, 1400), false, true)); s.meshes.push_back(upload(ship(), false, true)); }
    s.eye = {-150, 140, 1150}; s.at = {0, 0, 100}; s.sun = norm({0.55f, 0.42f, 0.4f});
    s.objs.push_back({0, ident(), 0xff6a4a1au});   // sea (abgr bytes: r 0x1a g 0x4a b 0x6a)
    s.objs.push_back({1, ident(), 0xff3c7a5au});
    for (int k = 0; k < ships; k++) { float ring = 780.f + 160.f * (float)(k % 3), a = 6.2831853f * k / ships + frame * 0.002f;
        V3 p{std::cos(a) * ring, 0, std::sin(a) * ring}; s.objs.push_back({2, trs(p, -a * 57.29578f, {1, 1, 1}), 0xff8a8a8au}); }
    return s;
}

uint64_t fnv(const std::vector<uint8_t>& px) { uint64_t h = 1469598103934665603ull; for (uint8_t b : px) { h ^= b; h *= 1099511628211ull; } return h; }
// composed 1280x720 bench frame; rt = false: rtvk is never touched (the stock renderer), else the current rtvk state (init'ed by the caller)
uint64_t benchFrameHash(bool rt) {
    targets(1280, 720); Scene s = bench(24, 0, nullptr); drawScene(s);
    if (rt) { rtPass(s, 0); compose(rtvk::active()); rtvk::waitIdle(); } else compose(rtvk::OFF);
    uint64_t h = fnv(readFinal()); freeMeshes(s); return h;
}
int runHash(int mode, int q) {
    rtvk::init(G.dev, mode, q, logLine); targets(1280, 720);
    Scene s = bench(24, 0, nullptr); drawScene(s); rtPass(s, 0); compose(rtvk::active()); auto px = readFinal();
    uint64_t h = fnv(px);
    std::printf("RT HASH %s %s %016llx\n", modeName(mode), modeName(rtvk::active()), (unsigned long long)h);
    rtvk::shutdown(); return 0;
}
// offpixels: rt=off must be the stock renderer's pixels. A, B = the bench frame without any rtvk call (twice: deterministic); C = rtvk
// init'ed with mode OFF (the game with rt=0: init runs, nothing is created) -> A == B == C. Then D = after a real RT frame and shutdown
// (rt switched off in the menu) -> D == A, and the RT frame itself differs from A.
int runOffPixels() {
    const uint64_t a = benchFrameHash(false), b = benchFrameHash(false);
    const int actOff = rtvk::init(G.dev, rtvk::OFF, 0, logLine); const uint64_t c = benchFrameHash(true); rtvk::shutdown();
    const bool ok = a == b && a == c && actOff == rtvk::OFF;
    std::printf("RT OFF STOCK %s %016llx (stock twice %016llx %016llx, rtvk init'ed with mode off -> active %s, %016llx)\n", ok ? "PASS" : "FAIL",
                (unsigned long long)a, (unsigned long long)a, (unsigned long long)b, modeName(actOff), (unsigned long long)c);
    bool after = true;
    const int act = rtvk::init(G.dev, rtvk::SHADOWS, 1, logLine);
    if (act == rtvk::OFF) { rtvk::shutdown(); std::printf("RT OFF AFTER RT SKIP (RT unavailable)\n"); }
    else {
        const uint64_t s = benchFrameHash(true); rtvk::shutdown(); const uint64_t d = benchFrameHash(false);
        after = d == a && s != a;
        std::printf("RT OFF AFTER RT %s %016llx (stock %016llx; the shadows q1 frame before it %016llx, %s)\n", after ? "PASS" : "FAIL",
                    (unsigned long long)d, (unsigned long long)a, (unsigned long long)s, s != a ? "differs as it must" : "SAME as stock: RT did nothing");
    }
    return ok && after ? 0 : 1;
}
int runShot(int mode, int q, const char* file) {
    rtvk::init(G.dev, mode, q, logLine); targets(1280, 720);
    Scene s = bench(24, 0, nullptr); drawScene(s); rtPass(s, 0); compose(rtvk::active()); auto px = readFinal();
    FILE* f = std::fopen(file, "wb"); if (!f) return 2; std::fprintf(f, "P6\n%u %u\n255\n", G.w, G.h);
    for (size_t i = 0; i < px.size(); i += 4) std::fwrite(&px[i], 1, 3, f); std::fclose(f);
    std::printf("RT SHOT %s q%d -> %s\n", modeName(rtvk::active()), q, file); rtvk::shutdown(); return 0;
}
int runBench(UINT w, UINT h, int mode, int q, int ships) {
    rtvk::init(G.dev, mode, q, logLine); targets(w, h);
    Scene base = bench(ships, 0, nullptr);
    if (rtvk::active() != rtvk::OFF) std::printf("RT TLAS (4096 instances max) %.2f MB + scratch %.2f MB, x2 frames in flight\n", rtvk::stats().tlasBytes / 2 / 1048576.0, rtvk::stats().scratchBytes / 2 / 1048576.0);
    const int warm = 20, N = 120; double tl = 0, tr = 0, sub = 0, wt = 0; int nt = 0;
    std::chrono::steady_clock::time_point t0;
    for (int fr = 0; fr < warm + N; fr++) {
        if (fr == warm) { syncGpu(); t0 = std::chrono::steady_clock::now(); }
        Scene s = bench(ships, fr, &base); drawScene(s); rtPass(s, fr); compose(rtvk::active());
        if (fr >= warm && rtvk::active() != rtvk::OFF) { const auto& st = rtvk::stats(); if (fr > warm + 2) { tl += st.tlasGpuMs; tr += st.traceGpuMs; nt++; } sub += st.submitCpuMs; wt += st.waitCpuMs; }
    }
    syncGpu(); rtvk::waitIdle();
    double wall = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count() / N;
    std::printf("RT BENCH %ux%u %s q%d ships %d: wall %.3f ms/frame", w, h, modeName(rtvk::active()), q, ships, wall);
    if (nt) std::printf(", GPU tlas %.3f ms + trace %.3f ms, CPU flush+record+submit %.3f ms (+ %.3f ms waiting for the GPU)", tl / nt, tr / nt, sub / N, wt / N);
    std::printf("\n"); rtvk::shutdown(); return 0;
}
// check: floating box (40 x 20 x 100 m, yaw 30, centre (30, 25, -20)) over the ground plane, sun known. The CPU casts the same shadow
// rays against the box analytically (slab test in box space) for every ground pixel and compares with the GPU's mask.
// prefix: put before the result line (plants: the planted check's FAIL must not read as the real check's line)
enum Path { P_STATIC, P_DYN, P_ALPHA, P_MOTION, P_CHURN, P_CAMREL };
const char* const kPathName[] = {"static", "dyn", "alpha", "motion", "churn", "camrel"};
float halfToFloat(uint16_t h) { const int e = (h >> 10) & 31, m = h & 1023; const float v = e == 0 ? m * 5.9604645e-8f : e == 31 ? 1e30f : std::ldexp(1.f + m / 1024.f, e - 15); return h & 0x8000 ? -v : v; }
// wrong: the CPU expects something else than what the path does (plants of the comparison: alpha -> a whole opaque box, motion -> no move)
int runCheck(const char* prefix = "", Path path = P_STATIC, bool wrong = false) {
    int act = rtvk::init(G.dev, rtvk::SHADOWS, 0, logLine);
    if (act == rtvk::OFF) { rtvk::shutdown(); std::printf("%sRT SHADOW CHECK SKIP (unavailable)\n", prefix); return 3; }
    targets(1280, 720);
    Scene s; s.meshes.push_back(upload(groundMesh(), false, false)); s.meshes.push_back(upload(box(), true, path == P_STATIC || path == P_MOTION || path == P_CAMREL));
    s.eye = {0, 150, 250}; s.at = {0, 0, -20}; s.sun = norm({0.4f, 0.8f, 0.3f});
    M4 W = trs({30, 25, -20}, 30, {40, 20, 100});
    s.objs.push_back({0, ident(), 0xff6a4a1au}); s.objs.push_back({1, W, 0xff8a8a8au});
    const Mesh bm = box(); const uint32_t bvc = (uint32_t)(bm.p.size() / 3), bic = (uint32_t)bm.i.size();
    ID3D11Texture2D* at = nullptr; const V3 move{-3, 1, 2}; rtvk::DynMesh dm{};
    if (path == P_ALPHA) {   // alpha 1 where box x < 0 (u < 0.5), 0 elsewhere; u stays inside 0.05 .. 0.95 (no wrap)
        std::vector<uint32_t> px(64 * 64); for (int k = 0; k < 64 * 64; k++) px[k] = k % 64 < 32 ? 0xff808080u : 0x00808080u;
        D3D11_TEXTURE2D_DESC d{}; d.Width = d.Height = 64; d.MipLevels = d.ArraySize = 1; d.Format = DXGI_FORMAT_R8G8B8A8_UNORM; d.SampleDesc.Count = 1; d.Usage = D3D11_USAGE_DEFAULT; d.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        D3D11_SUBRESOURCE_DATA sd{px.data(), 64 * 4, 0}; G.dev->CreateTexture2D(&d, &sd, &at);
        std::vector<float> uv; for (uint32_t k = 0; k < bvc; k++) { uv.push_back(0.05f + 0.9f * (bm.p[k * 3] + 0.5f)); uv.push_back(0.5f); }
        s.meshes[1].rt = rtvk::addMeshAlpha(bm.p.data(), uv.data(), bvc, bm.i.data(), bic, at);
        if (s.meshes[1].rt < 0) std::printf("RT TEST INFRA: addMeshAlpha %d\n", s.meshes[1].rt);
    }
    if (path == P_DYN) { dm.xyz = bm.p.data(); dm.vc = bvc; dm.idx = bm.i.data(); dm.ic = bic; std::memcpy(dm.world, W.m, 64); }
    drawScene(s); int traced = 0;
    const int frames = path == P_CHURN ? 300 : 1; std::vector<int> gone;
    for (int fr = 0; fr < frames; fr++) {
        if (path == P_CHURN) {   // the box is a new mesh every frame, with 12 others of changing size that live 5 frames, far below the scene
            if (s.meshes[1].rt >= 0) rtvk::removeMesh(s.meshes[1].rt);
            s.meshes[1].rt = rtvk::addMesh(bm.p.data(), bvc, bm.i.data(), bic);
            s.objs.resize(2);
            for (int k = 0; k < 12; k++) { const Mesh g = island(4 + (fr * 7 + k * 5) % 40, 200.f); GMesh gm; gm.rt = rtvk::addMesh(g.p.data(), (uint32_t)(g.p.size() / 3), g.i.data(), (uint32_t)g.i.size()); gone.push_back(gm.rt);
                if (s.meshes.size() < 14) s.meshes.push_back(gm); else s.meshes[2 + k] = gm;
                s.objs.push_back({2 + k, trs({(float)k * 300 - 1500, -900, 0}, 0, {1, 1, 1}), 0xffffffffu}); }
            while (gone.size() > 60) { rtvk::removeMesh(gone.front()); gone.erase(gone.begin()); }
        }
        traced += rtPass(s, fr, path == P_MOTION ? &move : nullptr, path == P_DYN ? &dm : nullptr, path == P_DYN ? 1 : 0, path == P_MOTION ? G.refl : nullptr, path == P_CAMREL);
    }
    compose(rtvk::SHADOWS); rtvk::waitIdle();
    if (path == P_CHURN) std::printf("log: churn: %d frames traced, BLAS %.2f MB, compaction saved %.2f MB\n", traced, rtvk::stats().blasBytes / 1048576.0, rtvk::stats().compactSaved / 1048576.0);
    std::vector<float> mask = readMask(); std::vector<uint16_t> mot;
    if (path == P_MOTION) {
        ID3D11Texture2D* st = tex(G.w, G.h, DXGI_FORMAT_R16G16B16A16_FLOAT, 0, D3D11_USAGE_STAGING, D3D11_CPU_ACCESS_READ); mot.resize((size_t)G.w * G.h * 4); D3D11_MAPPED_SUBRESOURCE m{};
        G.ctx->CopyResource(st, G.refl);
        if (SUCCEEDED(G.ctx->Map(st, 0, D3D11_MAP_READ, 0, &m))) { for (UINT y = 0; y < G.h; y++) std::memcpy(&mot[(size_t)y * G.w * 4], (uint8_t*)m.pData + y * m.RowPitch, G.w * 8); G.ctx->Unmap(st, 0); }
        rel(st);
    }
    M4 inv = inverse(viewProj(s)), Wi = inverse(W);
    float tFar = 0;
    auto hitBox = [&](V3 o, V3 d, float& tHit) {   // slab test in box space (unit cube)
        V3 lo = xform(Wi, o, 1), ld = xform(Wi, d, 0); float t0 = 0, t1 = 1e9f; const float* O = &lo.x; const float* D = &ld.x;
        for (int a = 0; a < 3; a++) { if (std::fabs(D[a]) < 1e-12f) { if (O[a] < -0.5f || O[a] > 0.5f) return false; continue; }
            float ta = (-0.5f - O[a]) / D[a], tb = (0.5f - O[a]) / D[a]; if (ta > tb) std::swap(ta, tb); t0 = std::max(t0, ta); t1 = std::min(t1, tb); if (t0 > t1) return false; }
        tHit = t0; tFar = t1; return true;
    };
    long long ground = 0, exp = 0, got = 0, bad = 0, boxPx = 0, boxOk = 0, groundMoved = 0; const V3 want = wrong ? V3{0, 0, 0} : move;
    for (UINT y = 0; y < G.h; y++) for (UINT x = 0; x < G.w; x++) {
        float nx = (x + 0.5f) / G.w * 2 - 1, ny = 1 - (y + 0.5f) / G.h * 2;
        auto un = [&](float z) { float v[4] = {nx, ny, z, 1}, r[4] = {}; for (int i = 0; i < 4; i++) for (int k = 0; k < 4; k++) r[i] += inv.m[k * 4 + i] * v[k]; return V3{r[0] / r[3], r[1] / r[3], r[2] / r[3]}; };
        V3 a = un(0), b = un(1), d = norm(b - a);
        if (d.y >= 0) continue; float tg = -a.y / d.y; float tb;
        const uint16_t* mo = mot.empty() ? nullptr : &mot[((size_t)y * G.w + x) * 4];
        if (hitBox(a, d, tb) && tb < tg) {                             // the box itself, not ground
            if (mo) { boxPx++; boxOk += mo[3] != 0 && std::fabs(halfToFloat(mo[0]) - want.x) < 0.05f && std::fabs(halfToFloat(mo[1]) - want.y) < 0.05f && std::fabs(halfToFloat(mo[2]) - want.z) < 0.05f; }
            continue; }
        V3 g = a + d * tg; ground++; if (mo) groundMoved += mo[3] != 0;
        const V3 o = g + s.sun * 0.05f; bool shadow = hitBox(o, s.sun, tb);
        if (shadow && path == P_ALPHA && !wrong) {   // only the half box x < 0 stops light: where the ray enters or leaves the box
            const V3 lo = xform(Wi, o, 1), ld = xform(Wi, s.sun, 0); shadow = lo.x + ld.x * tb < 0 || lo.x + ld.x * tFar < 0; }
        bool gpu = mask[y * G.w + x] < 0.5f;
        exp += shadow; got += gpu; bad += shadow != gpu;
    }
    const double badPct = 100.0 * bad / std::max(1LL, ground), shPct = 100.0 * exp / std::max(1LL, ground);
    if (path != P_STATIC) {   // stricter than the 0.3 %: half of the shadow is only ~0.3 % of the ground pixels
        const bool okM = path != P_MOTION || (boxPx > 5000 && boxOk * 100 >= boxPx * 97 && groundMoved * 100 <= ground);
        const bool okP = traced == frames && ground > 100000 && exp > 2000 && bad * 50 <= exp && okM;
        std::printf("%sRT PATH %s %s: %d of %d frames traced, shadow expected %lld, GPU %lld, mismatch %lld (limit 2 %% of the shadow)", prefix, kPathName[path], okP ? "PASS" : "FAIL", traced, frames, exp, got, bad);
        if (path == P_MOTION) std::printf("; box pixels %lld, with the right move %lld, ground pixels marked as moving %lld", boxPx, boxOk, groundMoved);
        std::printf("\n"); rtvk::shutdown(); rel(at); freeMeshes(s); return okP ? 0 : 1;
    }
    const bool ok = ground > 100000 && shPct > 0.3 && badPct < 0.3;   // the box shadow covers ~0.65% of the ground pixels
    std::printf("%sRT SHADOW CHECK %s: %lld ground pixels, shadow expected %lld (%.2f%%), GPU %lld, mismatch %lld (%.3f%%, limit 0.3%%)%s\n",
                prefix, ok ? "PASS" : "FAIL", ground, exp, shPct, got, bad, badPct, g_d24 ? " [depth d24]" : "");
    rtvk::shutdown(); freeMeshes(s); return ok ? 0 : 1;
}
int runPaths() {
    bool all = true;
    for (Path p : {P_DYN, P_ALPHA, P_MOTION, P_CHURN, P_CAMREL}) all = (runCheck("", p) == 0) && all;
    for (Path p : {P_ALPHA, P_MOTION}) { const bool caught = runCheck("  plant: ", p, true) == 1; all = all && caught; std::printf("RT PLANT path_%s %s\n", kPathName[p], caught ? "CAUGHT" : "MISSED"); }
    std::printf("RT PATHS %s\n", all ? "PASS" : "FAIL"); return all ? 0 : 1;
}
#ifdef _WIN32
// the D3D12 device fails mid-game (plant "lost", after 60 traces): one log line, RT off, the frame is the stock one again
bool runLost() {
    setEnv("RT_PLANT", "lost", true); g_offLines = 0;
    const uint64_t stock = benchFrameHash(false); int before = 0, after = 0;
    if (rtvk::init(G.dev, rtvk::SHADOWS, 1, logLine) == rtvk::OFF) { rtvk::shutdown(); return false; }
    targets(1280, 720); Scene s = bench(24, 0, nullptr);
    for (int k = 0; k < 80; k++) { drawScene(s); (k < 60 ? before : after) += rtPass(s, k); }
    const int act = rtvk::active(); drawScene(s); compose(act); const uint64_t h = fnv(readFinal());
    const bool caught = before == 60 && after == 0 && act == rtvk::OFF && g_offLines == 1 && h == stock;
    std::printf("RT PLANT lost %s (%d of 60 frames traced before, %d after; RT is %s; %d log lines with -> rt=off; frame %016llx, stock %016llx)\n", caught ? "CAUGHT" : "MISSED", before, after, modeName(act),
                g_offLines, (unsigned long long)h, (unsigned long long)stock);
    rtvk::shutdown(); freeMeshes(s); return caught;
}
#endif
// plants: each sets RT_PLANT in this process, then probes / inits a fresh rtvk state (shutdown between). The probe plants come first:
// a backend may read a plant once at its first use (rt_vk.cpp: transpose in a static of setInstances), so transpose is last.
int runPlants() {
    { rtvk::Avail a = rtvk::probe(G.dev); std::printf("log: plants: without a plant RT AVAIL %s (code %d): %s\n", a.ok ? "yes" : "no", a.code, a.why); }
#ifdef _WIN32
    const int noextCodes[2] = {8, 8}; const char* noextWant = "8";
#else
    const int noextCodes[2] = {6, 3}; const char* noextWant = "6 or 3";
#endif
    bool all = true;
    struct ProbePlant { const char* name; int c0, c1; const char* want; } pp[2] = {{"noext", noextCodes[0], noextCodes[1], noextWant}, {"lowvram", 5, 5, "5"}};
    for (const ProbePlant& p : pp) {
        setEnv("RT_PLANT", p.name, true);
        rtvk::shutdown(); g_offLines = 0;
        const rtvk::Avail a = rtvk::probe(G.dev); const int act = rtvk::init(G.dev, rtvk::SHADOWS, 0, logLine); rtvk::shutdown();
        const bool caught = !a.ok && (a.code == p.c0 || a.code == p.c1) && act == rtvk::OFF && g_offLines == 1;
        all = all && caught;
        std::printf("RT PLANT %s %s (probe %s, code %d, expected unavailable with code %s; init -> %s, %d log line): %s\n", p.name, caught ? "CAUGHT" : "MISSED",
                    a.ok ? "ok" : "unavailable", a.code, p.want, modeName(act), g_offLines, a.why);
    }
#ifdef _WIN32
    all = runLost() && all;   // after the probe plants, before transpose (the backend reads both once, at its first trace)
#endif
    setEnv("RT_PLANT", "transpose", true);
    const int r = runCheck("  plant transpose: ");
    const bool caught = r == 1;
    all = all && caught;
    std::printf("RT PLANT transpose %s (%s)\n", caught ? "CAUGHT" : "MISSED",
                r == 1 ? "the shadow check FAILS with the instance matrices transposed" : r == 0 ? "the shadow check still PASSES with the plant" : "RT unavailable: not tested");
    setEnv("RT_PLANT", "", true);
    std::printf("RT PLANTS %s\n", all ? "PASS" : "FAIL");
    return all ? 0 : 1;
}
}  // namespace

#ifdef _WIN32
// the D3D12 debug layer writes with OutputDebugString, which raises an exception this handler sees (no debugger needed)
int g_dbgLayer = 0; int g_dbgBad = 0;   // g_dbgLayer: 0 not asked, 1 on, -1 not on this PC
LONG CALLBACK dbgOut(EXCEPTION_POINTERS* e) {
    const EXCEPTION_RECORD& r = *e->ExceptionRecord;
    if (r.ExceptionCode != 0x40010006 || r.NumberParameters < 2) return r.ExceptionCode == 0x4001000A ? EXCEPTION_CONTINUE_EXECUTION : EXCEPTION_CONTINUE_SEARCH;   // the wide form comes first, then the ANSI one
    const char* t = (const char*)r.ExceptionInformation[1];
    if (t && std::strstr(t, "D3D12") && (std::strstr(t, "ERROR") || std::strstr(t, "CORRUPTION") || std::strstr(t, "WARNING")) && ++g_dbgBad <= 12) std::printf("debug layer: %.600s\n", t);
    return EXCEPTION_CONTINUE_EXECUTION;
}
void debugLayer() {
    const char* v = std::getenv("RT_TEST_DEBUG"); if (!v || !*v || *v == '0') return;
    HMODULE h = LoadLibraryExW(L"d3d12.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); g_dbgLayer = -1;
    auto get = h ? (PFN_D3D12_GET_DEBUG_INTERFACE)(void*)GetProcAddress(h, "D3D12GetDebugInterface") : nullptr; ID3D12Debug1* d = nullptr;
    if (!get || FAILED(get(__uuidof(ID3D12Debug1), (void**)&d)) || !d) return;
    d->EnableDebugLayer(); if (*v == '2') d->SetEnableGPUBasedValidation(TRUE); d->Release(); g_dbgLayer = 1; AddVectoredExceptionHandler(1, dbgOut);
}
#endif
int run(int argc, char** argv);
// _exit: DXVK's pipeline workers may still be compiling the harness shaders when a short command (probe) ends; a normal exit tears
// the driver down under them (crash in libnvidia-glcore at exit, seen 22.12). The harness keeps no files open.
// Windows: no error dialogs (the test machine runs it in a non-interactive ssh session), stdout unbuffered (a crash keeps every line).
int main(int argc, char** argv) {
#ifdef _WIN32
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX); _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
    std::setvbuf(stdout, nullptr, _IONBF, 0);
#endif
#ifdef _WIN32
    debugLayer();
#endif
    int rc = run(argc, argv);
#ifdef _WIN32
    if (g_dbgLayer < 0) std::printf("RT DEBUG LAYER SKIP (Graphics Tools not on this PC)\n");
    if (g_dbgLayer > 0) { std::printf("RT DEBUG LAYER %s: %d messages (warning or worse)\n", g_dbgBad ? "FAIL" : "PASS", g_dbgBad); if (g_dbgBad && !rc) rc = 1; }
#endif
    std::fflush(stdout); std::fflush(stderr); _exit(rc);
}

int run(int argc, char** argv) {
    if (argc < 2) { std::printf("usage: rt_test probe|check|paths|hash|bench|shot|plants|offpixels ...\n"); return 2; }
    const std::string cmd = argv[1];
    int mode = cmd == "check" ? rtvk::SHADOWS : cmd == "hash" || cmd == "shot" ? modeOf(argc > 2 ? argv[2] : "off") : cmd == "bench" ? modeOf(argc > 4 ? argv[4] : "off") : rtvk::SHADOWS;
    { const char* d = std::getenv("RT_TEST_DEPTH"); g_d24 = d && !std::strcmp(d, "d24"); if (g_d24) std::printf("log: depth R24G8_TYPELESS / D24_UNORM_S8_UINT / R24_UNORM_X8_TYPELESS (RT_TEST_DEPTH=d24)\n"); }
#ifndef _WIN32
    if (mode != rtvk::OFF) setEnv("DXVK_BSP_RT", "1", false);           // the game: before the device, when the menu option rt != off
    setEnv("DXVK_WSI_DRIVER", "SDL2", false); setEnv("SDL_VIDEODRIVER", "offscreen", false); setEnv("SDL_AUDIODRIVER", "dummy", true);
    if (SDL_Init(SDL_INIT_VIDEO) != 0) std::printf("log: SDL video: %s\n", SDL_GetError());
#endif
    if (!device()) return 2;
    if (cmd == "probe") { const auto t0 = std::chrono::steady_clock::now(); rtvk::Avail a = rtvk::probe(G.dev);   // the game pays this once at start, also with rt=0
        std::printf("RT AVAIL %s: %s\nlog: the probe took %.0f ms\n", a.ok ? "yes" : "no", a.why, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count()); return 0; }
    if (cmd == "check") return runCheck();
    if (cmd == "plants") return runPlants();
    if (cmd == "paths") return runPaths();
    if (cmd == "offpixels") return runOffPixels();
    if (cmd == "hash") return runHash(mode, argc > 3 ? std::atoi(argv[3]) : 0);
    if (cmd == "shot" && argc > 4) return runShot(mode, std::atoi(argv[3]), argv[4]);
    if (cmd == "bench" && argc > 6) return runBench(std::atoi(argv[2]), std::atoi(argv[3]), mode, std::atoi(argv[5]), std::atoi(argv[6]));
    std::printf("bad arguments\n"); return 2;
}
