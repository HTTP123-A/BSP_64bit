// video_caps.cpp - what the graphics card can run, for Options > Graphics and effects (video_model.h Caps). Owner 22.12: Windows and Linux check a
// feature before they run it; a preset never picks what the card or the build lacks. Probed once, when the page is first opened (not at start):
//   the adapter as the renderer picks it (bsp_r4host.cpp hostPickAdapter: BSP_ADAPTER=<part of the name>, else IDXGIFactory6 high-performance,
//   else the most dedicated video memory; software adapters skipped): name, vendor, dedicated video memory;
//   D3D12 ray tracing tier of that adapter (d3d12.dll loaded here only for the question, the device released at once): kNeedRt when >= 1.0;
//   DLSS: an NVIDIA RTX card with ray tracing and nvngx_dlss.dll beside the game (Proton: needs its NVAPI on, else no nvngx); FSR 2 / TAA: any card.
// On Linux the game runs through Wine / Proton: the same calls go to DXVK / vkd3d-proton, which answer for the Vulkan driver underneath.
// Whether the BUILD has a feature is kBuilt in video_model.h; the row stays grey until both say yes. Log: "video caps: ...".
#include "video_caps.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <dxgi1_6.h>
#include <d3d12.h>
#include <string>

namespace ultra { void Log(const char*, ...); }

namespace bsp::video {
namespace {
template <class T> struct Com {                 // a COM pointer without WRL
    T* p = nullptr;
    ~Com() { if (p) p->Release(); }
    T** put() { if (p) { p->Release(); p = nullptr; } return &p; }
    T* operator->() const { return p; }
    explicit operator bool() const { return p != nullptr; }
};
std::string utf8(const wchar_t* w) { char b[256] = {}; WideCharToMultiByte(CP_UTF8, 0, w, -1, b, sizeof b, nullptr, nullptr); return b; }
bool fileBesideExe(const char* name) {
    char p[MAX_PATH] = {};
    const DWORD n = GetModuleFileNameA(nullptr, p, MAX_PATH);
    if (!n || n >= MAX_PATH) return false;
    std::string d(p); d.resize(d.find_last_of("\\/") + 1);
    for (const char* rel : {"", "bin\\"}) if (GetFileAttributesA((d + rel + name).c_str()) != INVALID_FILE_ATTRIBUTES) return true;
    return false;
}

Caps probe() {
    Caps c;
    c.probed = true;
    c.hardware = kNeedFsr2 | kNeedTaa;           // compute shaders of any DX11 card: only the build is missing
    using CreateFactory = HRESULT(WINAPI*)(REFIID, void**);
    HMODULE dxgi = LoadLibraryExW(L"dxgi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    const auto createFactory = dxgi ? reinterpret_cast<CreateFactory>(GetProcAddress(dxgi, "CreateDXGIFactory1")) : nullptr;
    Com<IDXGIFactory1> f1;
    if (!createFactory || FAILED(createFactory(__uuidof(IDXGIFactory1), reinterpret_cast<void**>(f1.put())))) {
        ultra::Log("video caps: no DXGI factory, nothing known (rows that need a feature stay grey)");
        return c;
    }
    char forced[128] = {};
    GetEnvironmentVariableA("BSP_ADAPTER", forced, sizeof forced);
    Com<IDXGIAdapter1> byName, byMem, preferred, pick;
    SIZE_T mostMem = 0;
    {
        Com<IDXGIFactory6> f6;
        if (SUCCEEDED(f1->QueryInterface(__uuidof(IDXGIFactory6), reinterpret_cast<void**>(f6.put()))))
            f6->EnumAdapterByGpuPreference(0, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, __uuidof(IDXGIAdapter1), reinterpret_cast<void**>(preferred.put()));
    }
    for (UINT i = 0;; ++i) {
        Com<IDXGIAdapter1> a;
        if (f1->EnumAdapters1(i, a.put()) == DXGI_ERROR_NOT_FOUND) break;
        DXGI_ADAPTER_DESC1 d;
        a->GetDesc1(&d);
        if (d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) continue;
        if (!byName && forced[0] && utf8(d.Description).find(forced) != std::string::npos) { a->AddRef(); *byName.put() = a.p; }
        if (d.DedicatedVideoMemory > mostMem || !byMem) { a->AddRef(); *byMem.put() = a.p; mostMem = d.DedicatedVideoMemory; }
    }
    for (IDXGIAdapter1* a : {byName.p, preferred.p, byMem.p}) if (a && !pick) { a->AddRef(); *pick.put() = a; }
    if (!pick) { ultra::Log("video caps: no hardware adapter"); return c; }
    DXGI_ADAPTER_DESC1 d;
    pick->GetDesc1(&d);
    const std::string name = utf8(d.Description);
    snprintf(c.gpu, sizeof c.gpu, "%s", name.c_str());
    c.vendor = d.VendorId;
    c.vramMb = unsigned(d.DedicatedVideoMemory >> 20);
    if (c.vramMb >= 6 * 1024 - 512) c.hardware |= kNeedVram6;   // a "6 GB" card reports a little less
    // ray tracing: ask D3D12 about this adapter (no D3D12 = no ray tracing here)
    using CreateDevice = HRESULT(WINAPI*)(IUnknown*, D3D_FEATURE_LEVEL, REFIID, void**);
    if (HMODULE d3d12 = LoadLibraryExW(L"d3d12.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32)) {
        if (const auto create = reinterpret_cast<CreateDevice>(GetProcAddress(d3d12, "D3D12CreateDevice"))) {
            Com<ID3D12Device> dev;
            if (SUCCEEDED(create(pick.p, D3D_FEATURE_LEVEL_11_0, __uuidof(ID3D12Device), reinterpret_cast<void**>(dev.put())))) {
                D3D12_FEATURE_DATA_D3D12_OPTIONS5 o5 = {};
                if (SUCCEEDED(dev->CheckFeatureSupport(D3D12_FEATURE_D3D12_OPTIONS5, &o5, sizeof o5))) c.rtTier = int(o5.RaytracingTier);
            }
        }
        // the module stays loaded: freeing d3d12.dll while a driver thread it started is still running has crashed other programs
    }
    if (c.rtTier >= D3D12_RAYTRACING_TIER_1_0) c.hardware |= kNeedRt;
    const bool rtx = c.vendor == 0x10DE && name.find("RTX") != std::string::npos;
    const bool nvngx = fileBesideExe("nvngx_dlss.dll");
    if (rtx && (c.hardware & kNeedRt) && nvngx) c.hardware |= kNeedDlss;
    ultra::Log("video caps: %s (vendor %04X), %u MB, ray tracing tier %d.%d, DLSS %s, 6 GB %s; this build has: %s%s%s%s", c.gpu, c.vendor, c.vramMb,
               c.rtTier / 10, c.rtTier % 10, (c.hardware & kNeedDlss) ? "yes" : rtx ? (nvngx ? "no (tier)" : "no (no nvngx_dlss.dll)") : "no (not an RTX card)",
               (c.hardware & kNeedVram6) ? "yes" : "no", (kBuilt & kNeedRt) ? "RT " : "", (kBuilt & kNeedDlss) ? "DLSS " : "", (kBuilt & kNeedFsr2) ? "FSR2 " : "",
               (kBuilt & (kNeedRt | kNeedDlss | kNeedFsr2)) ? "" : "none of RT / DLSS / FSR 2 / TAA");
    return c;
}
}  // namespace

const Caps& caps() {
    static const Caps c = probe();
    return c;
}
}  // namespace bsp::video
