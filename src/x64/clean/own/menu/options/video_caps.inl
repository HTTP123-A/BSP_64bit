// video_caps.cpp - what the graphics card can run, for Options > Graphics and effects (video_model.h Caps). Owner 22.12: Windows and Linux check a
// feature before they run it; a preset never picks what the card or the build lacks. Probed once, when the page is first opened (not at start):
//   the adapter as the renderer picks it (bsp_r4host.cpp hostPickAdapter: BSP_ADAPTER=<part of the name>, else IDXGIFactory6 high-performance,
//   else the most dedicated video memory; software adapters skipped): name, vendor, dedicated video memory;
//   D3D12 ray tracing tier of that adapter (d3d12.dll loaded here only for the question, the device released at once): kNeedRt when >= 1.1
//   (the RT shadows use inline RayQuery = DXR 1.1: Windows rt_vk/rt_dxr.cpp; on Linux the renderer's word 35 decides, see video_model.h);
//   DLSS: an NVIDIA RTX card with ray tracing and nvngx_dlss.dll beside the game (Proton: needs its NVAPI on, else no nvngx); FSR 2 / TAA: any card.
// Under Wine / Proton the same calls go to DXVK / vkd3d-proton, which answer for the Vulkan driver underneath.
// The native Linux player (linuxopts 23.12: Options pages on Linux too; DXVK-native has no D3D12) asks the Vulkan loader instead, below (#else of _WIN32):
//   libvulkan.so.1 loaded here only for the question, one instance made and destroyed at once (the renderer's own DXVK instance is not touched);
//   the device as DXVK takes it (BSP_ADAPTER=<part of the name>, else the discrete GPU with the most device-local memory, else the most device-local
//   memory; CPU devices skipped): name, vendor, device-local heap; ray tracing = VK_KHR_acceleration_structure + VK_KHR_ray_query (what rt_vk needs).
//   The running renderer's words 35 (rt_vk) and 36 (upscalers) still decide RT, TAA, FSR 2 and DLSS (video_model.h withRenderer), as on Windows.
// Whether the BUILD has a feature is kBuilt in video_model.h; the row stays grey until both say yes. Log: "video caps: ...".
#include "video_caps.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#if defined(_WIN32)
#include <dxgi1_6.h>
#include <d3d12.h>
#else
#include <dlfcn.h>
#include <cstdint>
#include <vector>
#endif
#include <string>

namespace ultra { void Log(const char*, ...); }

namespace bsp::video {
namespace {
bool fileBesideExe(const char* name) {
    char p[MAX_PATH] = {};
    const DWORD n = GetModuleFileNameA(nullptr, p, MAX_PATH);
    if (!n || n >= MAX_PATH) return false;
    std::string d(p); d.resize(d.find_last_of("\\/") + 1);
    for (const char* rel : {"", "bin\\"}) if (GetFileAttributesA((d + rel + name).c_str()) != INVALID_FILE_ATTRIBUTES) return true;
    return false;
}
#if defined(_WIN32)
template <class T> struct Com {                 // a COM pointer without WRL
    T* p = nullptr;
    ~Com() { if (p) p->Release(); }
    T** put() { if (p) { p->Release(); p = nullptr; } return &p; }
    T* operator->() const { return p; }
    explicit operator bool() const { return p != nullptr; }
};
std::string utf8(const wchar_t* w) { char b[256] = {}; WideCharToMultiByte(CP_UTF8, 0, w, -1, b, sizeof b, nullptr, nullptr); return b; }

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
    if (c.rtTier >= D3D12_RAYTRACING_TIER_1_1) c.hardware |= kNeedRt;   // RayQuery (DXR 1.1); a tier 1.0 card is logged as such and stays grey
    const bool rtx = c.vendor == 0x10DE && name.find("RTX") != std::string::npos;
    const bool nvngx = fileBesideExe("nvngx_dlss.dll");
    if (rtx && c.rtTier >= D3D12_RAYTRACING_TIER_1_0 && nvngx) c.hardware |= kNeedDlss;   // DLSS: any DXR tier (unchanged by the RT 1.1 rule)
    ultra::Log("video caps: %s (vendor %04X), %u MB, ray tracing tier %d.%d, DLSS %s, 6 GB %s; this build has: %s%s%s%s", c.gpu, c.vendor, c.vramMb,
               c.rtTier / 10, c.rtTier % 10, (c.hardware & kNeedDlss) ? "yes" : rtx ? (nvngx ? "no (tier)" : "no (no nvngx_dlss.dll)") : "no (not an RTX card)",
               (c.hardware & kNeedVram6) ? "yes" : "no", (kBuilt & kNeedRt) ? "RT " : "", (kBuilt & kNeedDlss) ? "DLSS " : "", (kBuilt & kNeedFsr2) ? "FSR2 " : "",
               (kBuilt & (kNeedRt | kNeedDlss | kNeedFsr2)) ? "" : "none of RT / DLSS / FSR 2 / TAA");
    return c;
}
#else
// ---- the native Linux player: the Vulkan loader. Only the few Vulkan types read here are spelled (no Vulkan headers on the build machines' include path);
// the offsets are those of vulkan_core.h on x86-64 (VkPhysicalDeviceProperties: vendorID 8, deviceType 16, deviceName 20; VkPhysicalDeviceMemoryProperties:
// memoryHeapCount 260, memoryHeaps 264, 16 bytes each). The buffers are larger than the structures.
namespace vk {
using Void = void (*)();
struct AppInfo { uint32_t sType; const void* next; const char* app; uint32_t appVersion; const char* engine; uint32_t engineVersion; uint32_t api; };
struct InstanceInfo { uint32_t sType; const void* next; uint32_t flags; const AppInfo* app; uint32_t layers; const char* const* layerNames; uint32_t extensions; const char* const* extensionNames; };
struct Extension { char name[256]; uint32_t spec; };
using GetProc = Void (*)(void*, const char*);
using CreateInstance = int32_t (*)(const InstanceInfo*, const void*, void**);
using DestroyInstance = void (*)(void*, const void*);
using EnumerateDevices = int32_t (*)(void*, uint32_t*, void**);
using GetInfo = void (*)(void*, void*);
using EnumerateExtensions = int32_t (*)(void*, const char*, uint32_t*, Extension*);
constexpr uint32_t kApi11 = (1u << 22) | (1u << 12);
enum : uint32_t { kTypeDiscrete = 2, kTypeCpu = 4, kHeapDeviceLocal = 1 };
}  // namespace vk

Caps probe() {
    Caps c;
    c.probed = true;
    c.hardware = kNeedFsr2 | kNeedTaa;           // compute shaders of any Vulkan card under DXVK: only the build is missing
    void* lib = dlopen("libvulkan.so.1", RTLD_NOW | RTLD_LOCAL);   // stays loaded (the renderer has it loaded anyway)
    const auto getProc = lib ? reinterpret_cast<vk::GetProc>(dlsym(lib, "vkGetInstanceProcAddr")) : nullptr;
    const auto create = getProc ? reinterpret_cast<vk::CreateInstance>(getProc(nullptr, "vkCreateInstance")) : nullptr;
    const vk::AppInfo app{0, nullptr, "bsp video caps", 1, "bsp", 1, vk::kApi11};   // 0 = VK_STRUCTURE_TYPE_APPLICATION_INFO
    const vk::InstanceInfo info{1, nullptr, 0, &app, 0, nullptr, 0, nullptr};      // 1 = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO
    void* instance = nullptr;
    if (!create || create(&info, nullptr, &instance) != 0 || !instance) {
        ultra::Log("video caps: no Vulkan (%s), nothing known (rows that need a feature stay grey)", !lib ? "no libvulkan.so.1" : !create ? "no vkCreateInstance" : "vkCreateInstance failed");
        return c;
    }
    const auto destroy = reinterpret_cast<vk::DestroyInstance>(getProc(instance, "vkDestroyInstance"));
    const auto devices = reinterpret_cast<vk::EnumerateDevices>(getProc(instance, "vkEnumeratePhysicalDevices"));
    const auto properties = reinterpret_cast<vk::GetInfo>(getProc(instance, "vkGetPhysicalDeviceProperties"));
    const auto memory = reinterpret_cast<vk::GetInfo>(getProc(instance, "vkGetPhysicalDeviceMemoryProperties"));
    const auto extensions = reinterpret_cast<vk::EnumerateExtensions>(getProc(instance, "vkEnumerateDeviceExtensionProperties"));
    struct Device { void* handle; std::string name; uint32_t vendor, type; uint64_t local; };
    std::vector<Device> found;
    uint32_t count = 0;
    if (devices && properties && memory && devices(instance, &count, nullptr) == 0 && count) {
        std::vector<void*> handles(count);
        if (devices(instance, &count, handles.data()) >= 0) for (uint32_t i = 0; i < count && i < handles.size(); ++i) {
            alignas(16) unsigned char p[2048] = {}, m[1024] = {};
            properties(handles[i], p);
            memory(handles[i], m);
            Device d{handles[i], std::string(reinterpret_cast<const char*>(p + 20), strnlen(reinterpret_cast<const char*>(p + 20), 256)), 0, 0, 0};
            std::memcpy(&d.vendor, p + 8, 4);
            std::memcpy(&d.type, p + 16, 4);
            uint32_t heaps = 0;
            std::memcpy(&heaps, m + 260, 4);
            for (uint32_t h = 0; h < heaps && h < 16; ++h) {
                uint64_t size = 0; uint32_t flags = 0;
                std::memcpy(&size, m + 264 + 16 * h, 8); std::memcpy(&flags, m + 264 + 16 * h + 8, 4);
                if (flags & vk::kHeapDeviceLocal) d.local += size;
            }
            if (d.type != vk::kTypeCpu) found.push_back(d);
        }
    }
    char forced[128] = {};
    GetEnvironmentVariableA("BSP_ADAPTER", forced, sizeof forced);
    const Device* pick = nullptr;
    if (forced[0]) for (const Device& d : found) if (d.name.find(forced) != std::string::npos) { pick = &d; break; }
    if (!pick) for (const Device& d : found) {
        const bool discrete = d.type == vk::kTypeDiscrete, pickDiscrete = pick && pick->type == vk::kTypeDiscrete;
        if (!pick || (discrete && !pickDiscrete) || (discrete == pickDiscrete && d.local > pick->local)) pick = &d;
    }
    if (!pick) {
        ultra::Log("video caps: Vulkan has no hardware device");
        if (destroy) destroy(instance, nullptr);
        return c;
    }
    snprintf(c.gpu, sizeof c.gpu, "%s", pick->name.c_str());
    c.vendor = pick->vendor;
    c.vramMb = unsigned(pick->local >> 20);
    if (c.vramMb >= 6 * 1024 - 512) c.hardware |= kNeedVram6;   // a "6 GB" card reports a little less
    bool accel = false, query = false;
    uint32_t n = 0;
    if (extensions && extensions(pick->handle, nullptr, &n, nullptr) == 0 && n) {
        std::vector<vk::Extension> list(n);
        if (extensions(pick->handle, nullptr, &n, list.data()) >= 0) for (uint32_t i = 0; i < n && i < list.size(); ++i) {
            accel = accel || !std::strcmp(list[i].name, "VK_KHR_acceleration_structure");
            query = query || !std::strcmp(list[i].name, "VK_KHR_ray_query");
        }
    }
    if (destroy) destroy(instance, nullptr);
    if (accel && query) { c.rtTier = 10; c.hardware |= kNeedRt; }   // as D3D12_RAYTRACING_TIER_1_0
    const bool rtx = c.vendor == 0x10DE && pick->name.find("RTX") != std::string::npos;
    const bool nvngx = fileBesideExe("nvngx_dlss.dll");                // DLSS through DXVK-NVAPI loads the same library
    if (rtx && (c.hardware & kNeedRt) && nvngx) c.hardware |= kNeedDlss;
    ultra::Log("video caps: %s (vendor %04X, Vulkan), %u MB, ray tracing %s, DLSS %s, 6 GB %s; this build has: %s%s%s%s", c.gpu, c.vendor, c.vramMb,
               (c.hardware & kNeedRt) ? "yes (acceleration structure + ray query)" : accel ? "no (no ray query)" : "no", (c.hardware & kNeedDlss) ? "yes" : rtx ? (nvngx ? "no (ray tracing)" : "no (no nvngx_dlss.dll)") : "no (not an RTX card)",
               (c.hardware & kNeedVram6) ? "yes" : "no", (kBuilt & kNeedRt) ? "RT " : "", (kBuilt & kNeedDlss) ? "DLSS " : "", (kBuilt & kNeedFsr2) ? "FSR2 " : "",
               (kBuilt & (kNeedRt | kNeedDlss | kNeedFsr2)) ? "" : "none of RT / DLSS / FSR 2 / TAA");
    return c;
}
#endif
}  // namespace

const Caps& caps() {
    static const Caps c = probe();
    return c;
}
}  // namespace bsp::video
