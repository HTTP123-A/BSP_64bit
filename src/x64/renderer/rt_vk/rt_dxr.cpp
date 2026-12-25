// rt_dxr.cpp - see rt_vk.h: the Windows backend of rtvk (real D3D11 has no Vulkan behind it, so rt_vk.cpp's path cannot run there).
// A D3D12 device of its own on the SAME adapter as the game's D3D11 device, DXR 1.1 inline ray tracing (RayQuery in a cs_6_5 compute
// shader, rt_shade.hlsl) and D3D11 <-> D3D12 interop through shared NT-handle textures + one shared fence. Feature-equal to rt_vk.cpp's
// SHADOWS path (BLAS builds recorded into the next trace, compaction, graveyard, TLAS update, dynamic meshes, alpha-tested meshes, object
// motion, GPU timestamps, plants). REFLECTIONS is not ported (the host only asks for SHADOWS): init() returns OFF with one log line.
// d3d12.dll is loaded with LoadLibrary (no import lib): the game still starts where it is missing (probe code 7).
//
// One frame (trace):
//   D3D11 immediate context: CS_Depth copies the game depth into the shared R32_FLOAT texture (the CS state it touches is restored),
//   ctx4->Signal(fence, a); Flush  ->  D3D12 queue: Wait(fence, a), the slot's command list (pending BLAS uploads + builds, compaction
//   copies, dynamic BLAS, TLAS build / update, the ray-query dispatch writing the shared mask / motion), Signal(fence, b)  ->  D3D11:
//   ctx4->Wait(fence, b), CopyResource(out, mask), CopyResource(motion, motion). D3D11 work issued after trace() sees the result. The CPU
//   waits only for the frame-in-flight slot it reuses (kSlots = 2, like rt_vk.cpp).
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS   // getenv (read once, as rt_vk.cpp)
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <d3d11_4.h>
#include <d3d12.h>
#include <dxgi1_6.h>
#include "rt_vk.h"
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <algorithm>
#include <chrono>
#include <iterator>
#include <map>
#include <new>
#include <vector>

#include "rt_shadow_dxil.h"   // dxc -T cs_6_5 -DMODE=1 -Vn g_rtShadowDxil rt_shade.hlsl (signed DXIL)
#include "g_rtCsDepth.h"      // fxc cs_5_0 CS_Depth rt_dxr_cs.hlsl
#include "g_rtCsAlpha.h"      // fxc cs_5_0 CS_Alpha rt_dxr_cs.hlsl

namespace rtvk {
namespace {

template <class T> void rel(T*& p) { if (p) { p->Release(); p = nullptr; } }
inline uint64_t al256(uint64_t v) { return (v + 255) & ~255ull; }

struct Buf { ID3D12Resource* r = nullptr; D3D12_GPU_VIRTUAL_ADDRESS addr = 0; void* map = nullptr; uint64_t size = 0; };
// Sub-allocation (committed D3D12 buffers are 64 KB aligned: thousands of small meshes would waste most of it): chunks of 64 MB, first fit,
// 256-byte granularity (D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BYTE_ALIGNMENT; raw views need 16).
struct Chunk { Buf b; std::map<uint64_t, uint64_t> fr; };   // free ranges offset -> size
struct Pool { std::vector<Chunk> ch; bool as = false; };
struct Alloc { int pool = -1, chunk = -1; uint64_t off = 0, size = 0; ID3D12Resource* r = nullptr; D3D12_GPU_VIRTUAL_ADDRESS addr = 0; };
constexpr uint64_t kChunk = 64ull << 20;

// geo: [vertices | indices | uvs], each 256-aligned (one allocation, one upload copy). as: the BLAS (address = as.addr).
struct Blas { Alloc as, geo; uint64_t ibOff = 0, uvOff = 0, asSize = 0; uint32_t tex = 0, vc = 0, prims = 0; int desc = -1; bool removed = false, compacted = false; };
// pending BLAS build: the data stays on the CPU until the next trace() uploads it through that slot's upload buffer
struct Pending { int id; std::vector<float> xyz, uv; std::vector<uint32_t> idx; uint64_t scratch; };
struct Trash { std::vector<ID3D12Resource*> res; std::vector<Alloc> frees; };
struct InstInfo { uint32_t ib, uvb, vb, rgba, tex, pad[3]; float prev[12]; };   // rt_shade.hlsl: 80 bytes, prev = last frame's 3x4 rows
static_assert(sizeof(InstInfo) == 80, "InstInfo: 80 bytes (rt_shade.hlsl)");
struct PC { float invVP[16]; float cam[4]; float sun[4]; int32_t p[4]; float q[4]; };
static_assert(sizeof(PC) == 128, "root constants: the 128-byte PC block of rt_vk.cpp");
static_assert(sizeof(D3D12_RAYTRACING_INSTANCE_DESC) == 64, "instance desc");
constexpr uint32_t kAlphaTex = 64, kSlots = 2, kMaxInst = 16384, kTs = 4, kCq = 256;
constexpr uint32_t kAlphaBase = kSlots * 3, kBufBase = kAlphaBase + kAlphaTex, kMaxAlphaMeshes = 65536, kHeap = kBufBase + 2 * kMaxAlphaMeshes;
constexpr uint64_t kDynGeo = 4u << 20, kDynStore = 12u << 20, kDynScratch = 4u << 20, kUpMax = 64u << 20;

struct Slot { ID3D12CommandAllocator* alloc = nullptr; ID3D12GraphicsCommandList4* cl = nullptr; uint64_t val = 0; bool pending = false;
              Buf inst, info, tlas, scratch, post, rb, up, blasScratch; uint32_t count = 0;
              Trash trash; std::vector<int> compactQ;                       // meshes built in this slot's frame (postbuild index = position)
              std::vector<uint64_t> refs; uint32_t sinceBuild = 1000;       // TLAS: BLAS references of the last build / update
              Buf dynGeo, dynGeoDev, dynStore, dynScratch; uint64_t dynUsed = 0; };
// shared texture: the D3D12 resource (created with D3D12_HEAP_FLAG_SHARED, or opened from D3D11) and the D3D11 texture of the same memory
struct Shared { ID3D12Resource* r = nullptr; ID3D11Texture2D* t = nullptr; ID3D11UnorderedAccessView* uav = nullptr; uint32_t w = 0, h = 0; };
struct Alpha { ID3D11Texture2D* game = nullptr; Shared s; };
struct DepthSrv { ID3D11ShaderResourceView* srv; ID3D11Texture2D* ref; };

struct State {
    bool on = false; int mode = OFF, quality = 0; void (*log)(const char*) = nullptr;
    // D3D11 side (the game's device; references held while on)
    ID3D11Device* d11 = nullptr; ID3D11Device1* d11_1 = nullptr; ID3D11Device5* d11_5 = nullptr; ID3D11DeviceContext* ctx = nullptr; ID3D11DeviceContext4* ctx4 = nullptr;
    ID3D11ComputeShader* csDepth = nullptr; ID3D11ComputeShader* csAlpha = nullptr; ID3D11Fence* fence11 = nullptr;
    std::map<ID3D11Texture2D*, DepthSrv> srvs; ID3D11Texture2D* dcopy = nullptr; ID3D11ShaderResourceView* dcopySrv = nullptr; D3D11_TEXTURE2D_DESC dcopyDesc{};
    // D3D12 side
    ID3D12Device5* dev = nullptr; ID3D12CommandQueue* queue = nullptr; ID3D12Fence* fence = nullptr; HANDLE ev = nullptr; uint64_t fv = 0;
    ID3D12RootSignature* rs = nullptr; ID3D12PipelineState* pso = nullptr; ID3D12DescriptorHeap* heap = nullptr; UINT descSize = 0;
    ID3D12QueryHeap* qh = nullptr; double tsFreq = 1;
    Pool geoPool, asPool; Shared depth32, mask, motion; std::vector<Alpha> alpha;
    std::vector<Blas> meshes; struct InstList { const Instance* p = nullptr; size_t n = 0; size_t size() const { return n; } const Instance* begin() const { return p; } const Instance* end() const { return p + n; } } insts; Slot slot[kSlots]; uint32_t next = 0;
    Stats st; std::vector<std::pair<uint64_t, int>> graveyard; uint64_t traces = 0; std::vector<uint32_t> freeDesc; uint32_t nextDesc = 0;
    std::vector<DynMesh> dyn; std::vector<float> dynXyz; std::vector<uint32_t> dynIdx;
    std::vector<Pending> pending; std::vector<std::pair<int, uint64_t>> toCompact;
} S;

void say(const char* fmt, ...) {
    char b[400]; va_list a; va_start(a, fmt); std::vsnprintf(b, sizeof b, fmt, a); va_end(a);
    if (S.log) S.log(b); else std::fprintf(stderr, "rt_dxr: %s\n", b);
}
bool plant(const char* name) { const char* p = std::getenv("RT_PLANT"); return p && std::strcmp(p, name) == 0; }
double nowMs() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

// ---- d3d12.dll / dxgi.dll (LoadLibrary: no import-lib dependency) -------------------------------------------------------------------
struct Dll { bool tried = false; HMODULE h = nullptr; PFN_D3D12_CREATE_DEVICE create = nullptr; PFN_D3D12_SERIALIZE_ROOT_SIGNATURE serialize = nullptr; };
Dll& d3d12() {
    static Dll d;
    if (!d.tried) { d.tried = true;
        d.h = LoadLibraryExW(L"d3d12.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); if (!d.h) d.h = LoadLibraryW(L"d3d12.dll");
        if (d.h) { d.create = (PFN_D3D12_CREATE_DEVICE)(void*)GetProcAddress(d.h, "D3D12CreateDevice");
                   d.serialize = (PFN_D3D12_SERIALIZE_ROOT_SIGNATURE)(void*)GetProcAddress(d.h, "D3D12SerializeRootSignature"); } }   // kept loaded
    return d;
}
// the DXGI adapter of the game's device, as the IDXGIAdapter1 of a DXGI 1.4 factory (EnumAdapterByLuid) when there is one
IDXGIAdapter1* adapterOf(ID3D11Device* d3d, DXGI_ADAPTER_DESC1& desc) {
    IDXGIDevice* dd = nullptr; IDXGIAdapter* a = nullptr; IDXGIAdapter1* a1 = nullptr;
    if (FAILED(d3d->QueryInterface(__uuidof(IDXGIDevice), (void**)&dd)) || !dd) return nullptr;
    dd->GetAdapter(&a); rel(dd); if (!a) return nullptr;
    DXGI_ADAPTER_DESC ad{}; a->GetDesc(&ad);
    IDXGIFactory4* f4 = nullptr;
    if (FAILED(a->GetParent(__uuidof(IDXGIFactory4), (void**)&f4)) || !f4) {
        typedef HRESULT(WINAPI * PFN_CF1)(REFIID, void**);
        HMODULE dx = GetModuleHandleW(L"dxgi.dll"); if (!dx) dx = LoadLibraryExW(L"dxgi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        PFN_CF1 cf = dx ? (PFN_CF1)(void*)GetProcAddress(dx, "CreateDXGIFactory1") : nullptr;
        if (cf) cf(__uuidof(IDXGIFactory4), (void**)&f4);
    }
    if (f4) { f4->EnumAdapterByLuid(ad.AdapterLuid, __uuidof(IDXGIAdapter1), (void**)&a1); rel(f4); }
    if (!a1) a->QueryInterface(__uuidof(IDXGIAdapter1), (void**)&a1);
    rel(a);
    if (a1) a1->GetDesc1(&desc);
    return a1;
}

// ---- availability ------------------------------------------------------------------------------------------------------------------
// keep = false (probe): everything created is released again (the D3D12 device is asked, then released; no GPU memory kept).
// keep = true (init): the D3D12 device and the D3D11 interfaces stay in S.
Avail check(ID3D11Device* d3d, bool keep) {
    Avail a{false, {}, 7};
    auto no = [&](int code, const char* fmt, auto... x) { std::snprintf(a.why, sizeof a.why, fmt, x...); a.code = code; return a; };
    if (!d3d) return no(7, "no D3D11 device");
    DXGI_ADAPTER_DESC1 ad{}; IDXGIAdapter1* ada = adapterOf(d3d, ad);
    if (!ada) return no(7, "D3D11 device has no DXGI adapter");
    char name[128] = {}; WideCharToMultiByte(CP_UTF8, 0, ad.Description, -1, name, sizeof name - 1, nullptr, nullptr);
    LARGE_INTEGER umd{}; char drv[48] = "?";
    if (SUCCEEDED(ada->CheckInterfaceSupport(__uuidof(IDXGIDevice), &umd)))
        std::snprintf(drv, sizeof drv, "%u.%u.%u.%u", (unsigned)(umd.HighPart >> 16), (unsigned)(umd.HighPart & 0xffff), (unsigned)(umd.LowPart >> 16), (unsigned)(umd.LowPart & 0xffff));
    Dll& dl = d3d12();
    if (!dl.create || !dl.serialize) { rel(ada); return no(7, "%.64s: no d3d12.dll (or D3D12CreateDevice missing)", name); }
    ID3D12Device5* dev = nullptr;
    if (FAILED(dl.create(ada, D3D_FEATURE_LEVEL_11_0, __uuidof(ID3D12Device5), (void**)&dev)) || !dev) {
        ID3D12Device* d0 = nullptr; const bool any = SUCCEEDED(dl.create(ada, D3D_FEATURE_LEVEL_11_0, __uuidof(ID3D12Device), (void**)&d0)) && d0; rel(d0); rel(ada);
        return any ? no(8, "%.64s, driver %s: GPU/driver lacks DXR 1.1 (no ID3D12Device5)", name, drv) : no(7, "%.64s, driver %s: D3D12CreateDevice failed on this adapter", name, drv);
    }
    rel(ada);
    D3D12_FEATURE_DATA_D3D12_OPTIONS5 o5{};
    if (FAILED(dev->CheckFeatureSupport(D3D12_FEATURE_D3D12_OPTIONS5, &o5, sizeof o5))) o5.RaytracingTier = D3D12_RAYTRACING_TIER_NOT_SUPPORTED;
    const int tier = plant("noext") ? 0 : (int)o5.RaytracingTier;   // plant: as if the GPU had no DXR
    if (tier < (int)D3D12_RAYTRACING_TIER_1_1) { rel(dev); return no(8, "%.64s, driver %s: GPU/driver lacks DXR 1.1 (tier %d.%d)%s", name, drv, tier / 10, tier % 10, plant("noext") ? " (plant)" : ""); }
    D3D12_FEATURE_DATA_SHADER_MODEL sm{D3D_SHADER_MODEL_6_5};
    if (FAILED(dev->CheckFeatureSupport(D3D12_FEATURE_SHADER_MODEL, &sm, sizeof sm))) sm.HighestShaderModel = (D3D_SHADER_MODEL)0;
    if (sm.HighestShaderModel < D3D_SHADER_MODEL_6_5) { rel(dev); return no(9, "%.64s, driver %s: no shader model 6.5 (highest %x)", name, drv, (unsigned)sm.HighestShaderModel); }
    ID3D11Device1* d1 = nullptr; ID3D11Device5* d5 = nullptr; ID3D11DeviceContext* c = nullptr; ID3D11DeviceContext4* c4 = nullptr;
    d3d->QueryInterface(__uuidof(ID3D11Device1), (void**)&d1); d3d->QueryInterface(__uuidof(ID3D11Device5), (void**)&d5);
    d3d->GetImmediateContext(&c); if (c) c->QueryInterface(__uuidof(ID3D11DeviceContext4), (void**)&c4);
    if (!d1 || !d5 || !c4) { rel(d1); rel(d5); rel(c4); rel(c); rel(dev);
        return no(9, "%.64s: D3D11 lacks the interop interfaces (ID3D11Device5 / ID3D11DeviceContext4: shared fences; Windows 10 1703+)", name); }
    const double gb = plant("lowvram") ? 4.0 : ad.DedicatedVideoMemory / 1073741824.0;   // plant: as if the card had 4 GB
    if (gb < 6.0) { rel(d1); rel(d5); rel(c4); rel(c); rel(dev); return no(5, "%.64s: %.1f GB VRAM < 6 GB%s", name, gb, plant("lowvram") ? " (plant)" : ""); }
    std::snprintf(a.why, sizeof a.why, "%.64s, driver %s, %.1f GB VRAM, DXR tier %d.%d (inline ray query on a D3D12 device beside D3D11)", name, drv, gb, tier / 10, tier % 10);
    a.ok = true; a.code = 0;
    if (keep) { S.dev = dev; S.d11 = d3d; d3d->AddRef(); S.d11_1 = d1; S.d11_5 = d5; S.ctx = c; S.ctx4 = c4; }
    else { rel(d1); rel(d5); rel(c4); rel(c); rel(dev); }
    return a;
}

// ---- D3D12 helpers -----------------------------------------------------------------------------------------------------------------
enum HeapKind { kDefault, kUpload, kReadback };
bool mkBuf(Buf& b, uint64_t size, HeapKind k, bool uav, D3D12_RESOURCE_STATES st) {
    b = Buf{}; b.size = size = al256(size ? size : 256);
    D3D12_HEAP_PROPERTIES hp{}; hp.Type = k == kUpload ? D3D12_HEAP_TYPE_UPLOAD : k == kReadback ? D3D12_HEAP_TYPE_READBACK : D3D12_HEAP_TYPE_DEFAULT;
    D3D12_RESOURCE_DESC rd{}; rd.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER; rd.Width = size; rd.Height = 1; rd.DepthOrArraySize = 1; rd.MipLevels = 1;
    rd.SampleDesc.Count = 1; rd.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR; rd.Flags = uav ? D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS : D3D12_RESOURCE_FLAG_NONE;
    if (k == kUpload) st = D3D12_RESOURCE_STATE_GENERIC_READ; else if (k == kReadback) st = D3D12_RESOURCE_STATE_COPY_DEST;
    if (FAILED(S.dev->CreateCommittedResource(&hp, D3D12_HEAP_FLAG_NONE, &rd, st, nullptr, __uuidof(ID3D12Resource), (void**)&b.r)) || !b.r) { b = Buf{}; return false; }
    b.addr = b.r->GetGPUVirtualAddress();
    if (k != kDefault) { D3D12_RANGE none{0, 0}; if (FAILED(b.r->Map(0, k == kReadback ? nullptr : &none, &b.map))) { rel(b.r); b = Buf{}; return false; } }   // persistently mapped
    return true;
}
void freeBuf(Buf& b) { rel(b.r); b = Buf{}; }
void trashBuf(Trash& t, Buf& b) { if (b.r) t.res.push_back(b.r); b = Buf{}; }
// AS buffers live in RAYTRACING_ACCELERATION_STRUCTURE (never transitioned); geometry buffers in COMMON (buffers decay to COMMON after each
// ExecuteCommandLists, so every frame's barriers start from COMMON)
bool palloc(Pool& p, uint64_t size, Alloc& a, int poolId) {
    size = al256(size ? size : 256);
    for (size_t c = 0; c < p.ch.size(); c++)
        for (auto it = p.ch[c].fr.begin(); it != p.ch[c].fr.end(); ++it) if (it->second >= size) {
            a.pool = poolId; a.chunk = (int)c; a.off = it->first; a.size = size; a.r = p.ch[c].b.r; a.addr = p.ch[c].b.addr + a.off;
            const uint64_t o = it->first + size, rest = it->second - size; p.ch[c].fr.erase(it); if (rest) p.ch[c].fr[o] = rest;
            return true; }
    Chunk ch; if (!mkBuf(ch.b, std::max(kChunk, size), kDefault, p.as, p.as ? D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE : D3D12_RESOURCE_STATE_COMMON)) return false;
    if (ch.b.size > size) ch.fr[size] = ch.b.size - size;
    a.pool = poolId; a.chunk = (int)p.ch.size(); a.off = 0; a.size = size; a.r = ch.b.r; a.addr = ch.b.addr; p.ch.push_back(ch);
    return true;
}
void pfree(Alloc& a) {
    if (a.pool < 0) return;
    Pool& p = a.pool ? S.asPool : S.geoPool; auto& fr = p.ch[a.chunk].fr;
    uint64_t o = a.off, s = a.size;
    auto nx = fr.lower_bound(o);
    if (nx != fr.end() && nx->first == o + s) { s += nx->second; nx = fr.erase(nx); }
    if (nx != fr.begin()) { auto pv = std::prev(nx); if (pv->first + pv->second == o) { o = pv->first; s += pv->second; fr.erase(pv); } }
    fr[o] = s; a = Alloc{};
}
D3D12_RESOURCE_BARRIER tr(ID3D12Resource* r, D3D12_RESOURCE_STATES a, D3D12_RESOURCE_STATES b) {
    D3D12_RESOURCE_BARRIER x{}; x.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION; x.Transition.pResource = r;
    x.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES; x.Transition.StateBefore = a; x.Transition.StateAfter = b; return x;
}
D3D12_RESOURCE_BARRIER uavB(ID3D12Resource* r) { D3D12_RESOURCE_BARRIER x{}; x.Type = D3D12_RESOURCE_BARRIER_TYPE_UAV; x.UAV.pResource = r; return x; }
D3D12_CPU_DESCRIPTOR_HANDLE cpuD(uint32_t i) { D3D12_CPU_DESCRIPTOR_HANDLE h = S.heap->GetCPUDescriptorHandleForHeapStart(); h.ptr += (SIZE_T)i * S.descSize; return h; }
D3D12_GPU_DESCRIPTOR_HANDLE gpuD(uint32_t i) { D3D12_GPU_DESCRIPTOR_HANDLE h = S.heap->GetGPUDescriptorHandleForHeapStart(); h.ptr += (UINT64)i * S.descSize; return h; }
void srvTex(uint32_t i, ID3D12Resource* r, DXGI_FORMAT f) {
    D3D12_SHADER_RESOURCE_VIEW_DESC d{}; d.Format = f; d.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D; d.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
    d.Texture2D.MipLevels = 1; S.dev->CreateShaderResourceView(r, &d, cpuD(i));
}
void uavTex(uint32_t i, ID3D12Resource* r, DXGI_FORMAT f) {
    D3D12_UNORDERED_ACCESS_VIEW_DESC d{}; d.Format = f; d.ViewDimension = D3D12_UAV_DIMENSION_TEXTURE2D; S.dev->CreateUnorderedAccessView(r, nullptr, &d, cpuD(i));
}
void srvRaw(uint32_t i, ID3D12Resource* r, uint64_t off, uint64_t bytes) {
    D3D12_SHADER_RESOURCE_VIEW_DESC d{}; d.Format = DXGI_FORMAT_R32_TYPELESS; d.ViewDimension = D3D12_SRV_DIMENSION_BUFFER; d.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
    d.Buffer.FirstElement = off / 4; d.Buffer.NumElements = (UINT)std::max<uint64_t>(1, bytes / 4); d.Buffer.Flags = D3D12_BUFFER_SRV_FLAG_RAW;
    S.dev->CreateShaderResourceView(r, &d, cpuD(i));
}

// ---- shared textures (D3D12 <-> D3D11) ---------------------------------------------------------------------------------------------
// First choice: created in D3D12 (D3D12_HEAP_FLAG_SHARED, ALLOW_UNORDERED_ACCESS) and opened in D3D11 (OpenSharedResource1); fallback: created
// in D3D11 (MISC_SHARED | MISC_SHARED_NTHANDLE, UAV | SRV bind) and opened in D3D12. Both give a D3D11 texture that takes a UAV and CopyResource.
void freeShared(Shared& s) { rel(s.uav); rel(s.t); rel(s.r); s = Shared{}; }
bool mkShared(Shared& s, DXGI_FORMAT f, uint32_t w, uint32_t h, bool uav11) {
    s = Shared{}; s.w = w; s.h = h; HANDLE hd = nullptr;
    D3D12_HEAP_PROPERTIES hp{}; hp.Type = D3D12_HEAP_TYPE_DEFAULT;
    D3D12_RESOURCE_DESC rd{}; rd.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D; rd.Width = w; rd.Height = h; rd.DepthOrArraySize = 1; rd.MipLevels = 1; rd.Format = f;
    rd.SampleDesc.Count = 1; rd.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN; rd.Flags = D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;
    if (SUCCEEDED(S.dev->CreateCommittedResource(&hp, D3D12_HEAP_FLAG_SHARED, &rd, D3D12_RESOURCE_STATE_COMMON, nullptr, __uuidof(ID3D12Resource), (void**)&s.r)) && s.r &&
        SUCCEEDED(S.dev->CreateSharedHandle(s.r, nullptr, GENERIC_ALL, nullptr, &hd)) && hd) {
        S.d11_1->OpenSharedResource1(hd, __uuidof(ID3D11Texture2D), (void**)&s.t); CloseHandle(hd); hd = nullptr;
    }
    if (!s.t) {   // fallback: the D3D11 side owns it
        rel(s.r);
        D3D11_TEXTURE2D_DESC td{}; td.Width = w; td.Height = h; td.MipLevels = 1; td.ArraySize = 1; td.Format = f; td.SampleDesc.Count = 1; td.Usage = D3D11_USAGE_DEFAULT;
        td.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS; td.MiscFlags = D3D11_RESOURCE_MISC_SHARED | D3D11_RESOURCE_MISC_SHARED_NTHANDLE;
        IDXGIResource1* dr = nullptr;
        if (SUCCEEDED(S.d11->CreateTexture2D(&td, nullptr, &s.t)) && s.t && SUCCEEDED(s.t->QueryInterface(__uuidof(IDXGIResource1), (void**)&dr)) && dr &&
            SUCCEEDED(dr->CreateSharedHandle(nullptr, DXGI_SHARED_RESOURCE_READ | DXGI_SHARED_RESOURCE_WRITE, nullptr, &hd)) && hd) {
            S.dev->OpenSharedHandle(hd, __uuidof(ID3D12Resource), (void**)&s.r); CloseHandle(hd);
        }
        rel(dr);
    }
    if (!s.t || !s.r) { freeShared(s); return false; }
    if (uav11 && FAILED(S.d11->CreateUnorderedAccessView(s.t, nullptr, &s.uav))) { freeShared(s); return false; }
    return true;
}

// ---- D3D11 compute passes (the CS state they touch is saved and restored: shader, SRV slot 0, UAV slot 0; no constant buffer) -----------
void csRun(ID3D11ComputeShader* sh, ID3D11ShaderResourceView* srv, ID3D11UnorderedAccessView* uav, uint32_t w, uint32_t h) {
    ID3D11ComputeShader* cs0 = nullptr; ID3D11ShaderResourceView* srv0 = nullptr; ID3D11UnorderedAccessView* uav0 = nullptr;
    S.ctx->CSGetShader(&cs0, nullptr, nullptr); S.ctx->CSGetShaderResources(0, 1, &srv0); S.ctx->CSGetUnorderedAccessViews(0, 1, &uav0);
    S.ctx->CSSetShader(sh, nullptr, 0); S.ctx->CSSetShaderResources(0, 1, &srv); S.ctx->CSSetUnorderedAccessViews(0, 1, &uav, nullptr);
    S.ctx->Dispatch((w + 7) / 8, (h + 7) / 8, 1);
    ID3D11ShaderResourceView* ns = nullptr; S.ctx->CSSetShaderResources(0, 1, &ns);
    const UINT keep = (UINT)-1; S.ctx->CSSetUnorderedAccessViews(0, 1, &uav0, &keep);   // -1: the UAV counter stays
    S.ctx->CSSetShaderResources(0, 1, &srv0); S.ctx->CSSetShader(cs0, nullptr, 0);
    rel(cs0); rel(srv0); rel(uav0);
}
DXGI_FORMAT depthSrvFormat(DXGI_FORMAT f) {
    switch (f) {
    case DXGI_FORMAT_R24G8_TYPELESS: case DXGI_FORMAT_R24_UNORM_X8_TYPELESS: return DXGI_FORMAT_R24_UNORM_X8_TYPELESS;
    case DXGI_FORMAT_R32_TYPELESS: case DXGI_FORMAT_R32_FLOAT: return DXGI_FORMAT_R32_FLOAT;
    case DXGI_FORMAT_R32G8X24_TYPELESS: case DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS: return DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS;
    case DXGI_FORMAT_R16_TYPELESS: case DXGI_FORMAT_R16_UNORM: return DXGI_FORMAT_R16_UNORM;
    default: return DXGI_FORMAT_UNKNOWN;   // typed depth formats (D24_UNORM_S8_UINT, D32_FLOAT, ...) cannot have an SRV
    }
}
DXGI_FORMAT colorSrvFormat(DXGI_FORMAT f) {   // typeless -> UNORM (or the one readable variant)
    switch (f) {
    case DXGI_FORMAT_R8G8B8A8_TYPELESS: return DXGI_FORMAT_R8G8B8A8_UNORM;
    case DXGI_FORMAT_B8G8R8A8_TYPELESS: return DXGI_FORMAT_B8G8R8A8_UNORM;
    case DXGI_FORMAT_B8G8R8X8_TYPELESS: return DXGI_FORMAT_B8G8R8X8_UNORM;
    case DXGI_FORMAT_R10G10B10A2_TYPELESS: return DXGI_FORMAT_R10G10B10A2_UNORM;
    case DXGI_FORMAT_R16G16B16A16_TYPELESS: return DXGI_FORMAT_R16G16B16A16_UNORM;
    case DXGI_FORMAT_R32G32B32A32_TYPELESS: return DXGI_FORMAT_R32G32B32A32_FLOAT;
    case DXGI_FORMAT_R8G8_TYPELESS: return DXGI_FORMAT_R8G8_UNORM;
    case DXGI_FORMAT_R8_TYPELESS: return DXGI_FORMAT_R8_UNORM;
    case DXGI_FORMAT_BC1_TYPELESS: return DXGI_FORMAT_BC1_UNORM;
    case DXGI_FORMAT_BC2_TYPELESS: return DXGI_FORMAT_BC2_UNORM;
    case DXGI_FORMAT_BC3_TYPELESS: return DXGI_FORMAT_BC3_UNORM;
    case DXGI_FORMAT_BC4_TYPELESS: return DXGI_FORMAT_BC4_UNORM;
    case DXGI_FORMAT_BC5_TYPELESS: return DXGI_FORMAT_BC5_UNORM;
    case DXGI_FORMAT_BC6H_TYPELESS: return DXGI_FORMAT_BC6H_UF16;
    case DXGI_FORMAT_BC7_TYPELESS: return DXGI_FORMAT_BC7_UNORM;
    default: return f;
    }
}
// the depth SRV, cached per texture (the cache holds a reference, so the pointer cannot come back as another texture; pruned in pruneSrvs).
// When the depth is still bound as the depth-stencil view (D3D11 would force the SRV to NULL), it is copied first (CopyResource is no hazard).
ID3D11ShaderResourceView* depthSrv(ID3D11Texture2D* t) {
    D3D11_TEXTURE2D_DESC d; t->GetDesc(&d);
    const DXGI_FORMAT sf = depthSrvFormat(d.Format);
    if (sf == DXGI_FORMAT_UNKNOWN || d.SampleDesc.Count != 1 || d.ArraySize != 1 || !(d.BindFlags & D3D11_BIND_SHADER_RESOURCE)) return nullptr;
    ID3D11DepthStencilView* dsv = nullptr; S.ctx->OMGetRenderTargets(0, nullptr, &dsv); bool hazard = false;
    if (dsv) { ID3D11Resource* r = nullptr; dsv->GetResource(&r); hazard = r == static_cast<ID3D11Resource*>(t); rel(r); rel(dsv); }
    if (hazard) {
        if (!S.dcopy || S.dcopyDesc.Width != d.Width || S.dcopyDesc.Height != d.Height || S.dcopyDesc.Format != d.Format || S.dcopyDesc.ArraySize != d.ArraySize || S.dcopyDesc.MipLevels != d.MipLevels) {
            rel(S.dcopySrv); rel(S.dcopy);
            D3D11_TEXTURE2D_DESC c = d; c.BindFlags = D3D11_BIND_SHADER_RESOURCE; c.MiscFlags = 0; c.CPUAccessFlags = 0; c.Usage = D3D11_USAGE_DEFAULT;
            D3D11_SHADER_RESOURCE_VIEW_DESC v{}; v.Format = sf; v.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; v.Texture2D.MipLevels = 1;
            if (FAILED(S.d11->CreateTexture2D(&c, nullptr, &S.dcopy)) || FAILED(S.d11->CreateShaderResourceView(S.dcopy, &v, &S.dcopySrv))) { rel(S.dcopySrv); rel(S.dcopy); return nullptr; }
            S.dcopyDesc = d;
        }
        S.ctx->CopyResource(S.dcopy, t); return S.dcopySrv;
    }
    auto it = S.srvs.find(t); if (it != S.srvs.end()) return it->second.srv;
    D3D11_SHADER_RESOURCE_VIEW_DESC v{}; v.Format = sf; v.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; v.Texture2D.MipLevels = 1;
    ID3D11ShaderResourceView* srv = nullptr; if (FAILED(S.d11->CreateShaderResourceView(t, &v, &srv)) || !srv) return nullptr;
    t->AddRef(); S.srvs[t] = DepthSrv{srv, t}; return srv;
}
// SRVs whose texture nobody but this cache holds any more (the game released it): released every 60 traces (D3D11 keeps what its queued
// work still uses alive by itself, so no frame-in-flight delay is needed on this side)
void pruneSrvs() {
    if (S.traces % 60) return;
    for (auto it = S.srvs.begin(); it != S.srvs.end();) {
        it->second.ref->AddRef(); const ULONG c = it->second.ref->Release();
        if (c == 1) { it->second.srv->Release(); it->second.ref->Release(); it = S.srvs.erase(it); } else ++it;
    }
}

// ---- slots, failure ----------------------------------------------------------------------------------------------------------------
void teardown(bool wait);
bool waitVal(uint64_t v) {
    if (S.fence->GetCompletedValue() >= v) return true;
    if (FAILED(S.fence->SetEventOnCompletion(v, S.ev))) return false;
    return WaitForSingleObject(S.ev, 10000) == WAIT_OBJECT_0;   // 10 s: a GPU hang / lost device, not a slow frame
}
// any D3D12 error mid-game (device removed, a failed creation in the frame path): one log line, RT off (active() = OFF, trace() = false)
void fail(const char* what, HRESULT hr) {
    const HRESULT rr = S.dev ? S.dev->GetDeviceRemovedReason() : S_OK;
    say("RT D3D12 error: %s (hr 0x%08X, device removed reason 0x%08X) -> rt=off", what, (unsigned)hr, (unsigned)rr);
    if (S.fence && SUCCEEDED(rr)) for (auto& sl : S.slot) if (sl.pending && !waitVal(sl.val)) break;   // frames in flight still read what teardown frees
    if (S.fence) S.fence->Signal(S.fv + (1ull << 40));   // CPU signal: frees any D3D11 wait on a value D3D12 will not signal any more
    teardown(false);
}
void readTimes(Slot& sl) {
    const uint64_t* ts = (const uint64_t*)sl.rb.map;
    if (ts[1] >= ts[0] && ts[2] >= ts[1] && ts[3] >= ts[2]) {
        const double k = 1000.0 / S.tsFreq;
        S.st.blasFrameGpuMs = (ts[1] - ts[0]) * k; S.st.tlasGpuMs = (ts[2] - ts[1]) * k; S.st.traceGpuMs = (ts[3] - ts[2]) * k;
    }
}
bool waitSlot(int s) {
    Slot& sl = S.slot[s];
    if (!sl.pending) return true;
    if (!waitVal(sl.val)) { fail("frame fence wait timed out", E_FAIL); return false; }
    sl.pending = false; readTimes(sl);
    for (auto r : sl.trash.res) r->Release();
    for (auto& a : sl.trash.frees) pfree(a);
    sl.trash = Trash{};
    if (!sl.compactQ.empty()) {   // compacted sizes of the BLAS built in that frame -> compaction copies in a later frame
        const uint64_t* sz = (const uint64_t*)((const char*)sl.rb.map + 32);
        for (size_t i = 0; i < sl.compactQ.size(); i++) S.toCompact.push_back({sl.compactQ[i], sz[i]});
        sl.compactQ.clear();
    }
    return true;
}
constexpr D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAGS kTlasFlags = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_TRACE | D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_UPDATE;
bool mkSlot(Slot& sl) {
    if (FAILED(S.dev->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, __uuidof(ID3D12CommandAllocator), (void**)&sl.alloc))) return false;
    if (FAILED(S.dev->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, sl.alloc, nullptr, __uuidof(ID3D12GraphicsCommandList4), (void**)&sl.cl))) return false;
    sl.cl->Close();
    if (!mkBuf(sl.inst, kMaxInst * sizeof(D3D12_RAYTRACING_INSTANCE_DESC), kUpload, false, D3D12_RESOURCE_STATE_GENERIC_READ)) return false;
    if (!mkBuf(sl.info, kMaxInst * sizeof(InstInfo), kUpload, false, D3D12_RESOURCE_STATE_GENERIC_READ)) return false;
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS in{}; in.Type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL; in.Flags = kTlasFlags;
    in.NumDescs = kMaxInst; in.DescsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY;
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO pi{}; S.dev->GetRaytracingAccelerationStructurePrebuildInfo(&in, &pi);
    if (!pi.ResultDataMaxSizeInBytes) return false;
    if (!mkBuf(sl.tlas, pi.ResultDataMaxSizeInBytes, kDefault, true, D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE)) return false;
    if (!mkBuf(sl.scratch, std::max(pi.ScratchDataSizeInBytes, pi.UpdateScratchDataSizeInBytes), kDefault, true, D3D12_RESOURCE_STATE_COMMON)) return false;
    if (!mkBuf(sl.post, kCq * 8, kDefault, true, D3D12_RESOURCE_STATE_COMMON)) return false;
    if (!mkBuf(sl.rb, 32 + kCq * 8, kReadback, false, D3D12_RESOURCE_STATE_COPY_DEST)) return false;
    std::memset(sl.rb.map, 0, 32);
    S.st.tlasBytes += pi.ResultDataMaxSizeInBytes; S.st.scratchBytes += pi.ScratchDataSizeInBytes;
    return true;
}
bool mkPipeline() {
    D3D12_DESCRIPTOR_RANGE fr[2] = {}, ar[2] = {};
    fr[0] = {D3D12_DESCRIPTOR_RANGE_TYPE_SRV, 1, 2, 0, 0};    // t2 depth
    fr[1] = {D3D12_DESCRIPTOR_RANGE_TYPE_UAV, 2, 0, 0, 1};    // u0 mask, u1 motion
    ar[0] = {D3D12_DESCRIPTOR_RANGE_TYPE_SRV, kAlphaTex, 0, 1, 0};          // t0..63 space1: alpha textures
    ar[1] = {D3D12_DESCRIPTOR_RANGE_TYPE_SRV, UINT_MAX, 0, 2, kAlphaTex};   // t0.. space2: raw index / uv buffers (unbounded)
    D3D12_ROOT_PARAMETER rp[5] = {};
    rp[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS; rp[0].Constants = {0, 0, sizeof(PC) / 4};
    rp[1].ParameterType = D3D12_ROOT_PARAMETER_TYPE_SRV; rp[1].Descriptor = {0, 0};   // t0 TLAS
    rp[2].ParameterType = D3D12_ROOT_PARAMETER_TYPE_SRV; rp[2].Descriptor = {1, 0};   // t1 InstInfo
    rp[3].ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE; rp[3].DescriptorTable = {2, fr};
    rp[4].ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE; rp[4].DescriptorTable = {2, ar};
    for (auto& r : rp) r.ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;
    D3D12_STATIC_SAMPLER_DESC ss{}; ss.Filter = D3D12_FILTER_MIN_MAG_MIP_LINEAR; ss.AddressU = ss.AddressV = ss.AddressW = D3D12_TEXTURE_ADDRESS_MODE_WRAP;
    ss.MaxLOD = 0; ss.ShaderRegister = 0; ss.ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL; ss.ComparisonFunc = D3D12_COMPARISON_FUNC_NEVER;
    D3D12_ROOT_SIGNATURE_DESC rd{}; rd.NumParameters = 5; rd.pParameters = rp; rd.NumStaticSamplers = 1; rd.pStaticSamplers = &ss;
    ID3DBlob* blob = nullptr; ID3DBlob* err = nullptr;
    if (FAILED(d3d12().serialize(&rd, D3D_ROOT_SIGNATURE_VERSION_1, &blob, &err)) || !blob) {
        if (err) { say("root signature: %.200s", (const char*)err->GetBufferPointer()); err->Release(); } return false; }
    rel(err);
    const HRESULT hr = S.dev->CreateRootSignature(0, blob->GetBufferPointer(), blob->GetBufferSize(), __uuidof(ID3D12RootSignature), (void**)&S.rs); blob->Release();
    if (FAILED(hr)) return false;
    D3D12_COMPUTE_PIPELINE_STATE_DESC pd{}; pd.pRootSignature = S.rs; pd.CS = {g_rtShadowDxil, sizeof g_rtShadowDxil};
    if (FAILED(S.dev->CreateComputePipelineState(&pd, __uuidof(ID3D12PipelineState), (void**)&S.pso))) { say("ray-query pipeline (cs_6_5) creation failed"); return false; }
    D3D12_DESCRIPTOR_HEAP_DESC hd{}; hd.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV; hd.NumDescriptors = kHeap; hd.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
    if (FAILED(S.dev->CreateDescriptorHeap(&hd, __uuidof(ID3D12DescriptorHeap), (void**)&S.heap))) return false;
    S.descSize = S.dev->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
    for (uint32_t s = 0; s < kSlots; s++) { srvTex(s * 3, nullptr, DXGI_FORMAT_R32_FLOAT); uavTex(s * 3 + 1, nullptr, DXGI_FORMAT_R32_FLOAT); uavTex(s * 3 + 2, nullptr, DXGI_FORMAT_R16G16B16A16_FLOAT); }
    for (uint32_t i = 0; i < kAlphaTex; i++) srvTex(kAlphaBase + i, nullptr, DXGI_FORMAT_R8_UNORM);   // null until used (bound table fully valid)
    return true;
}
bool setup() {
    D3D12_COMMAND_QUEUE_DESC qd{}; qd.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    if (FAILED(S.dev->CreateCommandQueue(&qd, __uuidof(ID3D12CommandQueue), (void**)&S.queue))) return false;
    UINT64 f = 0; if (SUCCEEDED(S.queue->GetTimestampFrequency(&f)) && f) S.tsFreq = (double)f;
    S.ev = CreateEventW(nullptr, FALSE, FALSE, nullptr); if (!S.ev) return false;
    // the shared fence: created by D3D11 (D3D11_FENCE_FLAG_SHARED) and opened in D3D12; fallback the other way round
    HANDLE h = nullptr;
    if (SUCCEEDED(S.d11_5->CreateFence(0, D3D11_FENCE_FLAG_SHARED, __uuidof(ID3D11Fence), (void**)&S.fence11)) && S.fence11 &&
        SUCCEEDED(S.fence11->CreateSharedHandle(nullptr, GENERIC_ALL, nullptr, &h)) && h) { S.dev->OpenSharedHandle(h, __uuidof(ID3D12Fence), (void**)&S.fence); CloseHandle(h); h = nullptr; }
    if (!S.fence) {
        rel(S.fence11);
        if (SUCCEEDED(S.dev->CreateFence(0, D3D12_FENCE_FLAG_SHARED, __uuidof(ID3D12Fence), (void**)&S.fence)) && S.fence &&
            SUCCEEDED(S.dev->CreateSharedHandle(S.fence, nullptr, GENERIC_ALL, nullptr, &h)) && h) { S.d11_5->OpenSharedFence(h, __uuidof(ID3D11Fence), (void**)&S.fence11); CloseHandle(h); }
    }
    if (!S.fence || !S.fence11) { say("shared D3D11/D3D12 fence failed"); return false; }
    S.fv = S.fence->GetCompletedValue();
    D3D12_QUERY_HEAP_DESC qh{}; qh.Type = D3D12_QUERY_HEAP_TYPE_TIMESTAMP; qh.Count = kTs * kSlots;
    if (FAILED(S.dev->CreateQueryHeap(&qh, __uuidof(ID3D12QueryHeap), (void**)&S.qh))) return false;
    if (FAILED(S.d11->CreateComputeShader(g_rtCsDepth, sizeof g_rtCsDepth, nullptr, &S.csDepth)) || FAILED(S.d11->CreateComputeShader(g_rtCsAlpha, sizeof g_rtCsAlpha, nullptr, &S.csAlpha))) return false;
    S.asPool.as = true;
    for (auto& sl : S.slot) if (!mkSlot(sl)) return false;
    return mkPipeline();
}
void teardown(bool wait) {
    if (S.dev) {
        if (wait && S.queue && S.fence && S.ev) { S.queue->Signal(S.fence, ++S.fv); waitVal(S.fv); }
        for (auto& m : S.meshes) { pfree(m.as); pfree(m.geo); }
        for (auto& sl : S.slot) {
            for (auto r : sl.trash.res) r->Release(); sl.trash = Trash{};
            freeBuf(sl.inst); freeBuf(sl.info); freeBuf(sl.tlas); freeBuf(sl.scratch); freeBuf(sl.post); freeBuf(sl.rb); freeBuf(sl.up); freeBuf(sl.blasScratch);
            freeBuf(sl.dynGeo); freeBuf(sl.dynGeoDev); freeBuf(sl.dynStore); freeBuf(sl.dynScratch); rel(sl.cl); rel(sl.alloc);
        }
        for (auto* p : {&S.geoPool, &S.asPool}) { for (auto& c : p->ch) freeBuf(c.b); p->ch.clear(); }
        freeShared(S.depth32); freeShared(S.mask); freeShared(S.motion);
        for (auto& a : S.alpha) { freeShared(a.s); rel(a.game); }
        rel(S.pso); rel(S.rs); rel(S.heap); rel(S.qh); rel(S.fence); rel(S.queue);
    }
    for (auto& i : S.srvs) { i.second.srv->Release(); i.second.ref->Release(); }
    rel(S.dcopySrv); rel(S.dcopy); rel(S.csDepth); rel(S.csAlpha); rel(S.fence11);
    rel(S.ctx4); rel(S.ctx); rel(S.d11_5); rel(S.d11_1); rel(S.d11); rel(S.dev);
    if (S.ev) CloseHandle(S.ev);
    void (*log)(const char*) = S.log; S.~State(); new (&S) State(); S.log = log;
}
}  // namespace

Avail probe(ID3D11Device* dev) { return check(dev, false); }
int active() { return S.on ? S.mode : OFF; }
const Stats& stats() { return S.st; }

int init(ID3D11Device* dev, int mode, int quality, void (*log)(const char*)) {
    if (S.dev || S.on) teardown(true);
    S.log = log;
    if (mode == OFF) { say("rt=off"); return OFF; }
    if (mode == REFLECTIONS) { say("RT unavailable: reflections not on Windows yet -> rt=off"); return OFF; }   // (the host only asks for SHADOWS)
    Avail a = check(dev, true);
    if (!a.ok) { say("RT unavailable: %s -> rt=off", a.why); return OFF; }
    S.mode = SHADOWS; S.quality = quality < 0 ? 0 : quality > 2 ? 2 : quality;
    if (!setup()) { say("RT setup failed (D3D12 object creation) -> rt=off"); teardown(true); return OFF; }
    S.on = true;
    say("RT on: shadows, quality %d; %s", S.quality, a.why);
    return S.mode;
}

void waitIdle() { if (!S.on) return; for (uint32_t s = 0; s < kSlots && S.on; s++) waitSlot((int)s); }
void shutdown() { teardown(true); }

static void blasInputs(const Blas& m, D3D12_RAYTRACING_GEOMETRY_DESC& g, D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS& in) {
    g = {}; g.Type = D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES; g.Flags = m.tex ? D3D12_RAYTRACING_GEOMETRY_FLAG_NONE : D3D12_RAYTRACING_GEOMETRY_FLAG_OPAQUE;
    auto& t = g.Triangles; t.VertexFormat = DXGI_FORMAT_R32G32B32_FLOAT; t.VertexCount = m.vc; t.VertexBuffer.StartAddress = m.geo.addr; t.VertexBuffer.StrideInBytes = 12;
    t.IndexFormat = DXGI_FORMAT_R32_UINT; t.IndexCount = m.prims * 3; t.IndexBuffer = m.geo.addr + m.ibOff;
    in = {}; in.Type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL; in.DescsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY; in.NumDescs = 1; in.pGeometryDescs = &g;
    in.Flags = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_TRACE | D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_COMPACTION;
}
static bool growBuf(Slot& sl, Buf& b, uint64_t need, HeapKind k, bool uav) {   // slot-owned buffer of at least `need` bytes (old one dies with the slot)
    if (b.r && b.size >= need) return true;
    trashBuf(sl.trash, b);
    return mkBuf(b, std::max<uint64_t>(need + need / 2, 8u << 20), k, uav, D3D12_RESOURCE_STATE_COMMON);
}
// pending BLAS uploads + builds and compaction copies of earlier builds, recorded at the start of a frame's command list (one queue: the
// TLAS build after them sees them through the UAV barrier; nothing waits on the CPU)
static bool recordBlasWork(ID3D12GraphicsCommandList4* cl, Slot& sl) {
    // batch: up to kCq builds and kUpMax upload bytes a frame (the rest waits for the next frame)
    uint32_t nb = 0; uint64_t up = 0, scr = 0;
    for (; nb < S.pending.size() && nb < kCq; nb++) {
        const Pending& p = S.pending[nb]; const Blas& m = S.meshes[p.id];
        const uint64_t g = m.geo.size; if (nb && up + g > kUpMax) break;
        up += al256(g); scr += al256(p.scratch);
    }
    S.st.blasBuiltFrame = 0;
    if (nb) {
        if (!growBuf(sl, sl.up, up, kUpload, false) || !growBuf(sl, sl.blasScratch, scr, kDefault, true)) { say("BLAS: upload / scratch allocation failed"); return false; }
        std::vector<D3D12_RESOURCE_BARRIER> pre, post; std::vector<int> touched;
        uint64_t uo = 0;
        for (uint32_t i = 0; i < nb; i++) { const Pending& p = S.pending[i]; const Blas& m = S.meshes[p.id];
            if (!m.geo.r) continue;   // removed and freed before its build
            char* dst = (char*)sl.up.map + uo;
            std::memcpy(dst, p.xyz.data(), p.xyz.size() * 4); std::memcpy(dst + m.ibOff, p.idx.data(), p.idx.size() * 4);
            if (m.tex) std::memcpy(dst + m.uvOff, p.uv.data(), p.uv.size() * 4);
            if (std::find(touched.begin(), touched.end(), m.geo.chunk) == touched.end()) { touched.push_back(m.geo.chunk);
                pre.push_back(tr(m.geo.r, D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_COPY_DEST));
                post.push_back(tr(m.geo.r, D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE)); }
            uo += al256(m.geo.size); }
        pre.push_back(tr(sl.blasScratch.r, D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_UNORDERED_ACCESS));
        pre.push_back(tr(sl.post.r, D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_UNORDERED_ACCESS));
        cl->ResourceBarrier((UINT)pre.size(), pre.data());
        uo = 0;
        for (uint32_t i = 0; i < nb; i++) { const Blas& m = S.meshes[S.pending[i].id]; if (!m.geo.r) continue;
            cl->CopyBufferRegion(m.geo.r, m.geo.off, sl.up.r, uo, m.geo.size); uo += al256(m.geo.size); }
        cl->ResourceBarrier((UINT)post.size(), post.data());
        uint64_t so = 0; uint32_t k = 0;
        for (uint32_t i = 0; i < nb; i++) { Pending& p = S.pending[i]; Blas& m = S.meshes[p.id]; if (!m.geo.r || !m.as.r) continue;
            D3D12_RAYTRACING_GEOMETRY_DESC g; D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC bd{}; blasInputs(m, g, bd.Inputs);
            bd.DestAccelerationStructureData = m.as.addr; bd.ScratchAccelerationStructureData = sl.blasScratch.addr + so; so += al256(p.scratch);
            D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC pd{sl.post.addr + k * 8ull, D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_COMPACTED_SIZE};
            cl->BuildRaytracingAccelerationStructure(&bd, 1, &pd);
            sl.compactQ.push_back(p.id); k++; }
        D3D12_RESOURCE_BARRIER b2[2] = {uavB(nullptr), tr(sl.post.r, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_SOURCE)};
        cl->ResourceBarrier(2, b2);   // BLAS writes before the TLAS build / compaction; the postbuild sizes -> readback (read after this slot's fence)
        if (k) cl->CopyBufferRegion(sl.rb.r, 32, sl.post.r, 0, k * 8ull);
        S.pending.erase(S.pending.begin(), S.pending.begin() + nb);
        S.st.blasBuiltFrame = k;
    }
    // compaction: copy each finished BLAS into an allocation of its compacted size; the old range is freed with this slot's fence
    uint32_t nc = 0;
    for (auto it = S.toCompact.begin(); it != S.toCompact.end() && nc < 16;) {   // 16 a frame (as rt_vk.cpp)
        Blas& m = S.meshes[it->first]; const uint64_t csz = it->second; it = S.toCompact.erase(it);
        if (m.removed || !m.as.r || m.compacted || !csz || al256(csz) >= m.as.size) continue;
        Alloc na; if (!palloc(S.asPool, csz, na, 1)) continue;
        cl->CopyRaytracingAccelerationStructure(na.addr, m.as.addr, D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_COMPACT);
        sl.trash.frees.push_back(m.as);
        S.st.blasBytes -= std::min<uint64_t>(S.st.blasBytes, m.asSize); S.st.blasBytes += csz; S.st.compactSaved += m.asSize - csz;
        m.as = na; m.asSize = csz; m.compacted = true; nc++;
    }
    if (nc) { D3D12_RESOURCE_BARRIER b = uavB(nullptr); cl->ResourceBarrier(1, &b); }
    return true;
}
static int addMeshImpl(const float* xyz, const float* uv, uint32_t vc, const uint32_t* idx, uint32_t ic, uint32_t tex);
int addMesh(const float* xyz, uint32_t vc, const uint32_t* idx, uint32_t ic) { return addMeshImpl(xyz, nullptr, vc, idx, ic, 0); }
// alpha-tested: UVs (2 floats a vertex, already scaled to texture space) + the D3D11 texture whose alpha decides; non-opaque BLAS. The
// alpha of one mip (mip 0, or the first <= 2048 texels a side) is copied at once into a shared R8_UNORM texture by CS_Alpha on the D3D11
// context (before the next trace's Signal, so the D3D12 pass sees it).
int addMeshAlpha(const float* xyz, const float* uv, uint32_t vc, const uint32_t* idx, uint32_t ic, ID3D11Texture2D* tex) {
    if (!S.on || !tex || !uv) return -1;
    if (S.freeDesc.empty() && S.nextDesc >= kMaxAlphaMeshes) return -2;   // descriptor table full: the caller adds it opaque
    uint32_t slot = 0;
    for (uint32_t i = 0; i < S.alpha.size(); i++) if (S.alpha[i].game == tex) { slot = i + 1; break; }
    if (!slot) {
        if (S.alpha.size() >= kAlphaTex) return -2;   // -2: table full (caller: opaque)
        D3D11_TEXTURE2D_DESC d; tex->GetDesc(&d);
        if (!(d.BindFlags & D3D11_BIND_SHADER_RESOURCE) || d.SampleDesc.Count != 1 || d.ArraySize != 1 || (d.MiscFlags & D3D11_RESOURCE_MISC_TEXTURECUBE)) return -2;
        uint32_t mip = 0; while (mip + 1 < d.MipLevels && std::max(d.Width >> mip, d.Height >> mip) > 2048) mip++;
        const uint32_t w = std::max(1u, d.Width >> mip), h = std::max(1u, d.Height >> mip);
        D3D11_SHADER_RESOURCE_VIEW_DESC v{}; v.Format = colorSrvFormat(d.Format); v.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; v.Texture2D.MostDetailedMip = mip; v.Texture2D.MipLevels = 1;
        ID3D11ShaderResourceView* srv = nullptr;
        if (FAILED(S.d11->CreateShaderResourceView(tex, &v, &srv)) || !srv) return -2;   // no SRV of that format: the caller adds it opaque
        Alpha a; if (!mkShared(a.s, DXGI_FORMAT_R8_UNORM, w, h, true)) { srv->Release(); say("addMeshAlpha: shared R8 texture failed"); return -2; }
        csRun(S.csAlpha, srv, a.s.uav, w, h); srv->Release(); rel(a.s.uav);
        tex->AddRef(); a.game = tex; S.alpha.push_back(a); slot = (uint32_t)S.alpha.size();
        srvTex(kAlphaBase + slot - 1, a.s.r, DXGI_FORMAT_R8_UNORM);   // slot never used by a frame in flight before
    }
    return addMeshImpl(xyz, uv, vc, idx, ic, slot);
}
static int addMeshImpl(const float* xyz, const float* uvs, uint32_t vc, const uint32_t* idx, uint32_t ic, uint32_t tex) {
    if (!S.on || !vc || ic < 3) return -1;
    const double t0 = nowMs();
    Blas m; Pending p{};
    m.vc = vc; m.prims = ic / 3; m.tex = tex;
    const uint64_t vb = vc * 12ull, ibs = m.prims * 12ull;
    m.ibOff = al256(vb); m.uvOff = al256(m.ibOff + ibs);
    if (!palloc(S.geoPool, tex ? m.uvOff + vc * 8ull : m.ibOff + ibs, m.geo, 0)) { say("addMesh: out of memory"); return -1; }
    D3D12_RAYTRACING_GEOMETRY_DESC g; D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS in; blasInputs(m, g, in);
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO pi{}; S.dev->GetRaytracingAccelerationStructurePrebuildInfo(&in, &pi);
    if (!pi.ResultDataMaxSizeInBytes || !palloc(S.asPool, pi.ResultDataMaxSizeInBytes, m.as, 1)) { pfree(m.geo); say("addMesh: out of memory (BLAS)"); return -1; }
    m.asSize = pi.ResultDataMaxSizeInBytes; p.scratch = pi.ScratchDataSizeInBytes;
    if (tex) {   // raw views of the index + uv buffers for the shader's alpha test (InstInfo holds their indices into bufs[])
        uint32_t di; if (!S.freeDesc.empty()) { di = S.freeDesc.back(); S.freeDesc.pop_back(); } else di = S.nextDesc++;
        m.desc = (int)di;
        srvRaw(kBufBase + di * 2, m.geo.r, m.geo.off + m.ibOff, ibs); srvRaw(kBufBase + di * 2 + 1, m.geo.r, m.geo.off + m.uvOff, vc * 8ull);
        p.uv.assign(uvs, uvs + vc * 2);
    }
    p.xyz.assign(xyz, xyz + vc * 3); p.idx.assign(idx, idx + m.prims * 3);
    S.st.blasBytes += pi.ResultDataMaxSizeInBytes; S.st.geomBytes += vb + ibs;
    p.id = (int)S.meshes.size();
    S.meshes.push_back(m); S.pending.push_back(std::move(p));   // built at the start of the next trace(), before the TLAS that may use it
    S.st.blasCpuMs = nowMs() - t0;
    return (int)S.meshes.size() - 1;
}

void removeMesh(int id) {
    if (!S.on || id < 0 || id >= (int)S.meshes.size() || !S.meshes[id].as.r || S.meshes[id].removed) return;
    S.meshes[id].removed = true; S.graveyard.push_back({S.traces, id});
}
static void buryOld() {   // a mesh removed before trace N is unused once the slots of traces N .. N + kSlots have been waited for
    for (auto g = S.graveyard.begin(); g != S.graveyard.end();) {
        if (S.traces < g->first + kSlots + 1) { ++g; continue; }
        Blas& m = S.meshes[g->second];
        bool pend = false; for (auto& p : S.pending) pend |= p.id == g->second;
        if (pend) { ++g; continue; }   // not built yet (more than kCq a frame waiting): its build would write freed memory
        S.st.blasBytes -= std::min<uint64_t>(S.st.blasBytes, m.asSize);
        pfree(m.as); pfree(m.geo); if (m.desc >= 0) S.freeDesc.push_back((uint32_t)m.desc); m = Blas{};
        g = S.graveyard.erase(g);
    }
}
void setInstances(const Instance* inst, uint32_t n) { S.insts = {inst, n > kMaxInst ? kMaxInst : n}; }   // not copied: the caller's list stays as it is until trace() returns
// All meshes of a frame are merged into ONE BLAS in world space (vertices transformed here, identity instance): one small build a frame
// instead of one per draw. RT_DYN_SPLIT=1 builds one BLAS per mesh instead (the A/B). (As rt_vk.cpp.)
void setDynamic(const DynMesh* m, uint32_t n) {
    S.dyn.clear(); S.dynXyz.clear(); S.dynIdx.clear(); if (!S.on) return;
    static const bool split = std::getenv("RT_DYN_SPLIT") && std::getenv("RT_DYN_SPLIT")[0] == '1';
    if (split) {
        for (uint32_t i = 0; i < n; i++) { if (!m[i].vc || m[i].ic < 3) continue; DynMesh d = m[i];
            d.xyz = (const float*)(uintptr_t)S.dynXyz.size(); d.idx = (const uint32_t*)(uintptr_t)S.dynIdx.size();
            S.dynXyz.insert(S.dynXyz.end(), m[i].xyz, m[i].xyz + m[i].vc * 3); S.dynIdx.insert(S.dynIdx.end(), m[i].idx, m[i].idx + m[i].ic); S.dyn.push_back(d); }
        return;
    }
    DynMesh all{}; for (int k = 0; k < 16; k++) all.world[k] = k % 5 == 0 ? 1.f : 0.f;
    for (uint32_t i = 0; i < n; i++) { if (!m[i].vc || m[i].ic < 3) continue; const float* W = m[i].world; const uint32_t base = (uint32_t)(S.dynXyz.size() / 3);
        for (uint32_t v = 0; v < m[i].vc; v++) { const float x = m[i].xyz[v * 3], y = m[i].xyz[v * 3 + 1], z = m[i].xyz[v * 3 + 2];
            for (int c = 0; c < 3; c++) S.dynXyz.push_back(x * W[c] + y * W[4 + c] + z * W[8 + c] + W[12 + c]); }   // D3D row vectors: p' = p W
        for (uint32_t k = 0; k < m[i].ic; k++) S.dynIdx.push_back(base + m[i].idx[k]); }
    if (S.dynIdx.size() < 3) return;
    all.xyz = nullptr; all.idx = nullptr; all.vc = (uint32_t)(S.dynXyz.size() / 3); all.ic = (uint32_t)S.dynIdx.size(); S.dyn.push_back(all);
}
void resetDynStats() { S.st.dynBuilt = S.st.dynSkipped = 0; S.st.dynTris = 0; }
// the slot's pool for dynamic meshes: geometry written to the upload heap and copied to the GPU in the command list, BLAS storage + scratch on the GPU
static bool dynPool(Slot& sl) {
    if (sl.dynGeo.r) return true;
    if (!mkBuf(sl.dynGeo, kDynGeo, kUpload, false, D3D12_RESOURCE_STATE_GENERIC_READ) || !mkBuf(sl.dynGeoDev, kDynGeo, kDefault, false, D3D12_RESOURCE_STATE_COMMON) ||
        !mkBuf(sl.dynStore, kDynStore, kDefault, true, D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE) || !mkBuf(sl.dynScratch, kDynScratch, kDefault, true, D3D12_RESOURCE_STATE_COMMON)) {
        say("dynamic meshes: pool allocation failed -> skipped"); freeBuf(sl.dynGeo); freeBuf(sl.dynGeoDev); freeBuf(sl.dynStore); freeBuf(sl.dynScratch); return false; }
    S.st.blasBytes += kDynStore; S.st.scratchBytes += kDynScratch; return true;
}
// prepDyn (before recording): the BLAS of this frame's dynamic meshes are placed in the slot's pool and their geometry written; out: BLAS
// address per mesh, 0 = skipped. cmdDyn (recording): the copy + builds, before the TLAS
struct DynBuild { D3D12_RAYTRACING_GEOMETRY_DESC g; D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC d; };
static std::vector<DynBuild> g_dyn;
static void prepDyn(Slot& sl, std::vector<uint64_t>& out) {
    out.assign(S.dyn.size(), 0); g_dyn.clear(); sl.dynUsed = 0;
    if (S.dyn.empty()) return;
    if (!dynPool(sl)) { S.st.dynSkipped += S.dyn.size(); return; }
    uint64_t go = 0, so = 0, xo = 0; g_dyn.reserve(S.dyn.size());
    for (size_t i = 0; i < S.dyn.size(); i++) {
        const DynMesh& d = S.dyn[i]; const uint64_t vb = d.vc * 12ull, ib = (d.ic / 3) * 12ull, gb = al256(vb + ib);
        if (go + gb > kDynGeo) { S.st.dynSkipped++; continue; }
        DynBuild b{}; auto& t = b.g.Triangles; b.g.Type = D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES; b.g.Flags = D3D12_RAYTRACING_GEOMETRY_FLAG_OPAQUE;
        t.VertexFormat = DXGI_FORMAT_R32G32B32_FLOAT; t.VertexCount = d.vc; t.VertexBuffer.StartAddress = sl.dynGeoDev.addr + go; t.VertexBuffer.StrideInBytes = 12;
        t.IndexFormat = DXGI_FORMAT_R32_UINT; t.IndexCount = (d.ic / 3) * 3; t.IndexBuffer = sl.dynGeoDev.addr + go + vb;
        auto& in = b.d.Inputs; in.Type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL; in.Flags = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_BUILD;
        in.NumDescs = 1; in.DescsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY;
        D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO pi{}; in.pGeometryDescs = &b.g; S.dev->GetRaytracingAccelerationStructurePrebuildInfo(&in, &pi);
        const uint64_t asz = al256(pi.ResultDataMaxSizeInBytes), ssz = al256(pi.ScratchDataSizeInBytes);
        if (!asz || so + asz > kDynStore || xo + ssz > kDynScratch) { S.st.dynSkipped++; continue; }
        std::memcpy((char*)sl.dynGeo.map + go, S.dynXyz.data() + (uintptr_t)d.xyz, vb); std::memcpy((char*)sl.dynGeo.map + go + vb, S.dynIdx.data() + (uintptr_t)d.idx, ib);
        b.d.DestAccelerationStructureData = sl.dynStore.addr + so; b.d.ScratchAccelerationStructureData = sl.dynScratch.addr + xo;
        out[i] = sl.dynStore.addr + so; g_dyn.push_back(b);
        go += gb; so += asz; xo += ssz; S.st.dynBuilt++; S.st.dynTris += d.ic / 3; sl.dynUsed = go;
    }
}
static void cmdDyn(ID3D12GraphicsCommandList4* cl, Slot& sl) {
    if (g_dyn.empty()) return;
    D3D12_RESOURCE_BARRIER b0[2] = {tr(sl.dynGeoDev.r, D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_COPY_DEST), tr(sl.dynScratch.r, D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_UNORDERED_ACCESS)};
    cl->ResourceBarrier(2, b0);
    cl->CopyBufferRegion(sl.dynGeoDev.r, 0, sl.dynGeo.r, 0, sl.dynUsed);
    D3D12_RESOURCE_BARRIER b1 = tr(sl.dynGeoDev.r, D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE); cl->ResourceBarrier(1, &b1);
    for (auto& b : g_dyn) { b.d.Inputs.pGeometryDescs = &b.g; cl->BuildRaytracingAccelerationStructure(&b.d, 0, nullptr); }
    D3D12_RESOURCE_BARRIER b2 = uavB(nullptr); cl->ResourceBarrier(1, &b2);
}
// the shared depth / mask (/ motion) textures at the output's size; old ones die with the slot (a frame in flight may still use them)
static bool sharedTargets(Slot& sl, uint32_t w, uint32_t h, bool motion) {
    if (S.mask.r && (S.mask.w != w || S.mask.h != h)) {
        for (Shared* x : {&S.depth32, &S.mask, &S.motion}) { if (x->r) sl.trash.res.push_back(x->r); x->r = nullptr; freeShared(*x); }
    }
    if (!S.mask.r && (!mkShared(S.depth32, DXGI_FORMAT_R32_FLOAT, w, h, true) || !mkShared(S.mask, DXGI_FORMAT_R32_FLOAT, w, h, false))) {
        freeShared(S.depth32); freeShared(S.mask); return false; }
    if (motion && !S.motion.r && !mkShared(S.motion, DXGI_FORMAT_R16G16B16A16_FLOAT, w, h, false)) { static int k; if (k++ < 3) say("trace: shared motion texture failed -> no motion"); return false; }
    return true;
}

bool trace(ID3D11Texture2D* depth, ID3D11Texture2D* out, const Frame& f, ID3D11Texture2D* motion) {
    if (!S.on || !depth || !out) return false;
    const double t0 = nowMs();
    D3D11_TEXTURE2D_DESC od; out->GetDesc(&od);
    if (motion) { D3D11_TEXTURE2D_DESC md; motion->GetDesc(&md); if (md.Width != od.Width || md.Height != od.Height || md.Format != DXGI_FORMAT_R16G16B16A16_FLOAT) motion = nullptr; }
    ID3D11ShaderResourceView* dsrv = depthSrv(depth);
    if (!dsrv || od.Format != DXGI_FORMAT_R32_FLOAT) { static int w; if (w++ < 3) say("trace: no SRV of the depth texture (format / bind / samples) or out is not R32_FLOAT"); return false; }
    S.st.imgCpuMs = nowMs() - t0;
    const int s = (int)S.next; S.next = (S.next + 1) % kSlots; Slot& sl = S.slot[s];
    const double tw = nowMs(); if (!waitSlot(s)) return false; S.st.waitCpuMs = nowMs() - tw;
    const double tp0 = nowMs();
    const bool lost = plant("lost");   // read per trace, not once per process: one process may start RT several times (rt_test plants). Plant: the D3D12 device fails mid-game (the host must fall back to raster shadows)
    if (lost && S.traces >= 60) { fail("plant", DXGI_ERROR_DEVICE_REMOVED); return false; }
    S.traces++; if (!S.graveyard.empty()) buryOld(); pruneSrvs();
    if (!sharedTargets(sl, od.Width, od.Height, motion != nullptr)) { if (!S.mask.r) { fail("shared D3D11/D3D12 textures", E_FAIL); return false; } motion = nullptr; }
    // instances -> D3D12_RAYTRACING_INSTANCE_DESC. D3D row-vector world W (v' = v W): the 3x4 row-major Transform wants M with v' = M v, M = W^T
    // (as VkTransformMatrixKHR). Built in CPU memory and copied once (the upload heap is write-combined).
    const bool tp = plant("transpose"), noUpd = plant("noupdate"); uint32_t n = 0;
    static std::vector<D3D12_RAYTRACING_INSTANCE_DESC> viV; static std::vector<InstInfo> iiV;
    viV.resize(std::min<size_t>(kMaxInst, (S.insts.size() + S.dyn.size() + 63) / 64 * 64 + 64)); iiV.resize(viV.size());
    D3D12_RAYTRACING_INSTANCE_DESC* vi = viV.data(); InstInfo* ii = iiV.data();
    for (const Instance& in : S.insts) {
        if (n >= kMaxInst) break;
        if (in.mesh < 0 || in.mesh >= (int)S.meshes.size() || !S.meshes[in.mesh].as.r) continue;
        const Blas& m = S.meshes[in.mesh];
        D3D12_RAYTRACING_INSTANCE_DESC& v = vi[n]; std::memset(&v, 0, sizeof v);
        for (int r = 0; r < 3; r++) for (int c = 0; c < 4; c++) v.Transform[r][c] = tp ? in.world[r * 4 + c] : in.world[c * 4 + r];   // plant: W copied as is (transposed)
        v.InstanceID = n; v.InstanceMask = 0xFF; v.InstanceContributionToHitGroupIndex = 0;
        v.Flags = D3D12_RAYTRACING_INSTANCE_FLAG_TRIANGLE_CULL_DISABLE; v.AccelerationStructure = m.as.addr;
        ii[n] = InstInfo{}; ii[n].rgba = in.rgba; ii[n].tex = m.tex;
        if (m.desc >= 0) { ii[n].ib = (uint32_t)m.desc * 2; ii[n].uvb = (uint32_t)m.desc * 2 + 1; }
        for (int r = 0; r < 3; r++) for (int c = 0; c < 4; c++) ii[n].prev[r * 4 + c] = in.prev[c * 4 + r];   // rows of the column-vector 3x4 (as the transform)
        n++;
    }
    {   // this frame's dynamic meshes, after the static instances (their BLAS change every frame; the static order stays stable for the TLAS update)
        static std::vector<uint64_t> db; prepDyn(sl, db);
        for (size_t k = 0; k < db.size() && n < kMaxInst; k++) { if (!db[k]) continue; const DynMesh& d = S.dyn[k];
            D3D12_RAYTRACING_INSTANCE_DESC& v = vi[n]; std::memset(&v, 0, sizeof v);
            for (int r = 0; r < 3; r++) for (int c = 0; c < 4; c++) v.Transform[r][c] = tp ? d.world[r * 4 + c] : d.world[c * 4 + r];
            v.InstanceID = n; v.InstanceMask = 0xFF; v.Flags = D3D12_RAYTRACING_INSTANCE_FLAG_TRIANGLE_CULL_DISABLE; v.AccelerationStructure = db[k];
            ii[n] = InstInfo{}; ii[n].rgba = 0xffffffffu;
            for (int r = 0; r < 3; r++) for (int c = 0; c < 4; c++) ii[n].prev[r * 4 + c] = v.Transform[r][c];   // no motion
            n++; }
    }
    // pad to a multiple of 64 with masked-out copies (mask 0: never hit), so the TLAS keeps its instance count (and can be updated in place)
    // while a few instances come and go
    const uint32_t live = n;
    if (n > 0) { const uint32_t pad = std::min<uint32_t>((n + 63) / 64 * 64, kMaxInst);
                 for (; n < pad; n++) { vi[n] = vi[0]; vi[n].InstanceMask = 0; std::memset(&vi[n].Transform, 0, sizeof vi[n].Transform); vi[n].InstanceID = 0; } }
    sl.count = n;
    std::memcpy(sl.inst.map, vi, n * sizeof *vi); std::memcpy(sl.info.map, ii, live * sizeof *ii);
    // this slot's frame table: depth SRV, mask UAV, motion UAV (null without motion)
    srvTex(s * 3, S.depth32.r, DXGI_FORMAT_R32_FLOAT); uavTex(s * 3 + 1, S.mask.r, DXGI_FORMAT_R32_FLOAT);
    uavTex(s * 3 + 2, motion ? S.motion.r : nullptr, DXGI_FORMAT_R16G16B16A16_FLOAT);
    const double tr0 = nowMs(); S.st.prepCpuMs = tr0 - tp0;
    // record
    ID3D12GraphicsCommandList4* cl = sl.cl; HRESULT hr;
    if (FAILED(hr = sl.alloc->Reset()) || FAILED(hr = cl->Reset(sl.alloc, nullptr))) { fail("command list reset", hr); return false; }
    cl->EndQuery(S.qh, D3D12_QUERY_TYPE_TIMESTAMP, s * kTs);
    if (!recordBlasWork(cl, sl)) { cl->Close(); fail("BLAS work", E_OUTOFMEMORY); return false; }
    cmdDyn(cl, sl);
    cl->EndQuery(S.qh, D3D12_QUERY_TYPE_TIMESTAMP, s * kTs + 1);
    // update in place when this slot's last build had the same BLAS in the same order (S.insts gives them in draw order: stable frame to
    // frame) for >= 90 % of the live instances; rebuild otherwise and every 60 frames of the slot (refitting keeps the old tree)
    std::vector<uint64_t> refs(n); uint32_t same = 0;
    for (uint32_t k = 0; k < n; k++) { refs[k] = vi[k].AccelerationStructure; if (k < sl.refs.size() && sl.refs[k] == refs[k] && vi[k].InstanceMask) same++; }
    const bool upd = n > 0 && refs.size() == sl.refs.size() && same * 10 >= live * 9 && sl.sinceBuild < 60 && !noUpd;
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC td{};
    td.Inputs.Type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL; td.Inputs.Flags = kTlasFlags; td.Inputs.NumDescs = n;
    td.Inputs.DescsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY; td.Inputs.InstanceDescs = sl.inst.addr;
    if (upd) { td.Inputs.Flags |= D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PERFORM_UPDATE; td.SourceAccelerationStructureData = sl.tlas.addr; sl.sinceBuild++; S.st.tlasUpdates++; }
    else { sl.sinceBuild = 0; S.st.tlasBuilds++; }
    sl.refs.swap(refs);
    td.DestAccelerationStructureData = sl.tlas.addr; td.ScratchAccelerationStructureData = sl.scratch.addr;
    { D3D12_RESOURCE_BARRIER b = tr(sl.scratch.r, D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_UNORDERED_ACCESS); cl->ResourceBarrier(1, &b); }
    cl->BuildRaytracingAccelerationStructure(&td, 0, nullptr);
    { D3D12_RESOURCE_BARRIER b = uavB(sl.tlas.r); cl->ResourceBarrier(1, &b); }
    cl->EndQuery(S.qh, D3D12_QUERY_TYPE_TIMESTAMP, s * kTs + 2);
    // the shared textures: COMMON (how D3D11 hands them over) -> this pass -> COMMON
    D3D12_RESOURCE_BARRIER ib[3] = {tr(S.depth32.r, D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE),
                                    tr(S.mask.r, D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_UNORDERED_ACCESS),
                                    tr(motion ? S.motion.r : nullptr, D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_UNORDERED_ACCESS)};
    cl->ResourceBarrier(motion ? 3 : 2, ib);
    cl->SetDescriptorHeaps(1, &S.heap);
    cl->SetComputeRootSignature(S.rs); cl->SetPipelineState(S.pso);
    PC pc{}; std::memcpy(pc.invVP, f.invViewProj, 64);
    pc.cam[0] = f.cam[0]; pc.cam[1] = f.cam[1]; pc.cam[2] = f.cam[2]; pc.cam[3] = f.camRel ? 1.f : 0.f;
    static const int kRays[3] = {1, 4, 8};
    const float cone = S.quality == 0 ? 1.0f : 0.99965732f;   // cos(1.5 deg): soft penumbra (as rt_vk.cpp)
    pc.sun[0] = f.sunDir[0]; pc.sun[1] = f.sunDir[1]; pc.sun[2] = f.sunDir[2]; pc.sun[3] = cone;
    pc.p[0] = kRays[S.quality]; pc.p[1] = (int32_t)f.frame; pc.p[2] = (int32_t)od.Width; pc.p[3] = (int32_t)od.Height;
    pc.q[0] = f.waterY;
    static float bias[2] = {-1, -1}; if (bias[0] < 0) { bias[0] = 0.05f; bias[1] = 2e-4f; if (const char* b = std::getenv("RT_BIAS")) std::sscanf(b, "%f,%f", &bias[0], &bias[1]); }   // read once
    pc.q[1] = bias[0]; pc.q[2] = bias[1];   // "m,m per m" (game: rt_bias / rt_biasd)
    pc.q[3] = motion ? 3.f : 0.f;           // also write the object motion (u1)
    static const bool dbgDist = std::getenv("RT_DEBUG") && !std::strcmp(std::getenv("RT_DEBUG"), "dist");
    if (dbgDist) pc.q[3] = 2.f;             // shader writes the blocker distance / 256 m
    cl->SetComputeRoot32BitConstants(0, sizeof pc / 4, &pc, 0);
    cl->SetComputeRootShaderResourceView(1, sl.tlas.addr); cl->SetComputeRootShaderResourceView(2, sl.info.addr);
    cl->SetComputeRootDescriptorTable(3, gpuD(s * 3)); cl->SetComputeRootDescriptorTable(4, gpuD(kAlphaBase));
    cl->Dispatch((od.Width + 7) / 8, (od.Height + 7) / 8, 1);
    cl->EndQuery(S.qh, D3D12_QUERY_TYPE_TIMESTAMP, s * kTs + 3);
    for (auto& b : ib) std::swap(b.Transition.StateBefore, b.Transition.StateAfter);
    cl->ResourceBarrier(motion ? 3 : 2, ib);
    cl->ResolveQueryData(S.qh, D3D12_QUERY_TYPE_TIMESTAMP, s * kTs, kTs, sl.rb.r, 0);
    if (FAILED(hr = cl->Close())) { fail("command list close", hr); return false; }
    S.st.recCpuMs = nowMs() - tr0;
    // submit: D3D11 depth copy + signal + flush -> D3D12 wait, execute, signal -> D3D11 wait + copies to the host's textures
    const double tf = nowMs();
    csRun(S.csDepth, dsrv, S.depth32.uav, od.Width, od.Height);
    const uint64_t a = ++S.fv;
    if (FAILED(hr = S.ctx4->Signal(S.fence11, a))) { fail("D3D11 fence signal", hr); return false; }
    S.ctx->Flush();
    S.queue->Wait(S.fence, a);
    ID3D12CommandList* lists[1] = {cl}; S.queue->ExecuteCommandLists(1, lists);
    const uint64_t b = ++S.fv;
    if (FAILED(hr = S.queue->Signal(S.fence, b)) || FAILED(hr = S.dev->GetDeviceRemovedReason())) { fail("D3D12 submit", hr); return false; }
    sl.val = b; sl.pending = true;
    S.ctx4->Wait(S.fence11, b);
    S.ctx->CopyResource(out, S.mask.t);
    if (motion) S.ctx->CopyResource(motion, S.motion.t);
    S.st.flushCpuMs = nowMs() - tf;
    S.st.submitCpuMs = nowMs() - t0 - S.st.waitCpuMs;
    return true;
}

}  // namespace rtvk
