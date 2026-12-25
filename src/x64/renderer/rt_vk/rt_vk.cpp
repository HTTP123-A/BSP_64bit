// rt_vk.cpp - see rt_vk.h. Linux (DXVK-native) only. Windows builds rt_dxr.cpp instead (renderer/build.py); the _WIN32 stubs below
// (every call "unavailable") stay for other Windows tools that compile this file.
#include "rt_vk.h"
#include <cstdarg>
#include <cstdio>
#include <algorithm>
#include <new>
#include <cstring>
#include <cstdlib>

#ifdef _WIN32
namespace rtvk {
static Stats g_stats;
Avail probe(ID3D11Device*) { Avail a{false, {}, 1}; std::snprintf(a.why, sizeof a.why, "Windows D3D11: no Vulkan device behind D3D11 (RT needs the Linux/DXVK build)"); return a; }
int init(ID3D11Device* d, int, int, void (*log)(const char*)) { Avail a = probe(d); char b[260]; std::snprintf(b, sizeof b, "RT unavailable: %s -> rt=off", a.why); if (log) log(b); return OFF; }
void shutdown() {}
int active() { return OFF; }
int addMesh(const float*, uint32_t, const uint32_t*, uint32_t) { return -1; }
void removeMesh(int) {}
int addMeshAlpha(const float*, const float*, uint32_t, const uint32_t*, uint32_t, ID3D11Texture2D*) { return -1; }
void setInstances(const Instance*, uint32_t) {}
void setDynamic(const DynMesh*, uint32_t) {}
void resetDynStats() {}
bool trace(ID3D11Texture2D*, ID3D11Texture2D*, const Frame&, ID3D11Texture2D*) { return false; }
const Stats& stats() { return g_stats; }
void waitIdle() {}
}
#else

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>
#include <d3d11.h>
#include <dlfcn.h>
#include <chrono>
#include <map>
#include <vector>

// DXVK's interop interfaces (src/dxgi/dxgi_interfaces.h, DXVK 3.2.1), declared here: the installed headers do not carry them.
struct IDXGIVkInteropSurface;
MIDL_INTERFACE("e2ef5fa5-dc21-4af7-90c4-f67ef6a09323")
IDXGIVkInteropDevice : public IUnknown {
    virtual void STDMETHODCALLTYPE GetVulkanHandles(VkInstance* pInstance, VkPhysicalDevice* pPhysDev, VkDevice* pDevice) = 0;
    virtual void STDMETHODCALLTYPE GetSubmissionQueue(VkQueue* pQueue, uint32_t* pQueueFamilyIndex) = 0;
    virtual void STDMETHODCALLTYPE TransitionSurfaceLayout(IDXGIVkInteropSurface* pSurface, const VkImageSubresourceRange* pSubresources, VkImageLayout OldLayout, VkImageLayout NewLayout) = 0;
    virtual void STDMETHODCALLTYPE FlushRenderingCommands() = 0;
    virtual void STDMETHODCALLTYPE LockSubmissionQueue() = 0;
    virtual void STDMETHODCALLTYPE ReleaseSubmissionQueue() = 0;
};
MIDL_INTERFACE("5546cf8c-77e7-4341-b05d-8d4d5000e77d")
IDXGIVkInteropSurface : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetDevice(IDXGIVkInteropDevice** ppDevice) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetVulkanImageInfo(VkImage* pHandle, VkImageLayout* pLayout, VkImageCreateInfo* pInfo) = 0;
};
__CRT_UUID_DECL(IDXGIVkInteropDevice,  0xe2ef5fa5,0xdc21,0x4af7,0x90,0xc4,0xf6,0x7e,0xf6,0xa0,0x93,0x23);
__CRT_UUID_DECL(IDXGIVkInteropSurface, 0x5546cf8c,0x77e7,0x4341,0xb0,0x5d,0x8d,0x4d,0x50,0x00,0xe7,0x7d);

#include "rt_shadow.spv.h"    // glslangValidator --vn spv_shadow  (rt_shade.comp -DMODE=1)
#include "rt_reflect.spv.h"   // glslangValidator --vn spv_reflect (rt_shade.comp -DMODE=2)

namespace rtvk {
namespace {

#define VKF(X) \
    X(vkGetPhysicalDeviceProperties2) X(vkGetPhysicalDeviceFeatures2) X(vkEnumerateDeviceExtensionProperties) X(vkGetPhysicalDeviceMemoryProperties) \
    X(vkGetPhysicalDeviceProperties)
#define VKD(X) \
    X(vkCreateBuffer) X(vkDestroyBuffer) X(vkGetBufferMemoryRequirements) X(vkAllocateMemory) X(vkFreeMemory) X(vkBindBufferMemory) \
    X(vkMapMemory) X(vkGetBufferDeviceAddress) X(vkCreateCommandPool) X(vkDestroyCommandPool) X(vkAllocateCommandBuffers) \
    X(vkBeginCommandBuffer) X(vkEndCommandBuffer) X(vkQueueSubmit) X(vkCreateFence) X(vkDestroyFence) X(vkWaitForFences) X(vkResetFences) \
    X(vkCmdPipelineBarrier) X(vkCmdCopyBuffer) X(vkCreateImageView) X(vkDestroyImageView) X(vkCreateSampler) X(vkDestroySampler) \
    X(vkCreateDescriptorSetLayout) X(vkDestroyDescriptorSetLayout) X(vkCreatePipelineLayout) X(vkDestroyPipelineLayout) \
    X(vkCreateShaderModule) X(vkDestroyShaderModule) X(vkCreateComputePipelines) X(vkDestroyPipeline) X(vkCreateDescriptorPool) \
    X(vkDestroyDescriptorPool) X(vkAllocateDescriptorSets) X(vkUpdateDescriptorSets) X(vkCmdBindPipeline) X(vkCmdBindDescriptorSets) \
    X(vkCmdPushConstants) X(vkCmdDispatch) X(vkCreateQueryPool) X(vkDestroyQueryPool) X(vkCmdResetQueryPool) X(vkCmdWriteTimestamp) \
    X(vkGetQueryPoolResults) X(vkResetCommandBuffer) X(vkDeviceWaitIdle)
#define VKRT(X) \
    X(vkCreateAccelerationStructureKHR) X(vkDestroyAccelerationStructureKHR) X(vkGetAccelerationStructureBuildSizesKHR) \
    X(vkCmdBuildAccelerationStructuresKHR) X(vkGetAccelerationStructureDeviceAddressKHR) X(vkCmdWriteAccelerationStructuresPropertiesKHR) \
    X(vkCmdCopyAccelerationStructureKHR)

struct Api {
#define DECL(n) PFN_##n n = nullptr;
    VKF(DECL) VKD(DECL) VKRT(DECL)
#undef DECL
} vk;

struct Buf { VkBuffer b = VK_NULL_HANDLE; VkDeviceMemory m = VK_NULL_HANDLE; VkDeviceAddress addr = 0; void* map = nullptr; VkDeviceSize size = 0;
             VkDeviceSize off = 0; int pool = -1, chunk = -1; };   // pool >= 0: a piece of a pool's chunk (b, off), not its own allocation
// 24.12: the buffers of the meshes (4-6 each) are cut from chunks, as rt_dxr.cpp does. One vkAllocateMemory each made ~2,000 vkFreeMemory calls in one
// frame when the game's opening camera's meshes had not been drawn for 20 s: a freeze of 230 ms (RTX 2080 Ti) to 600 ms (A40) half a minute into
// every mission; and ~4,500 live allocations are more than the 4,096 a driver has to allow.
struct Chunk { Buf b; std::map<VkDeviceSize, VkDeviceSize> fr; };   // free ranges: offset -> size
struct Pool { VkBufferUsageFlags usage; VkMemoryPropertyFlags props; std::vector<Chunk> ch; };
constexpr VkDeviceSize kChunk = 16ull << 20;
struct Blas { VkAccelerationStructureKHR as = VK_NULL_HANDLE; Buf store, vb, ib, uv; VkDeviceAddress asAddr = 0; uint32_t tex = 0;
              uint32_t vc = 0, prims = 0; bool removed = false, compacted = false; };
// phase 4: BLAS builds are recorded into the next frame's command buffer (no CPU wait); temp buffers die with that slot's fence
struct Pending { int id; Buf stage, uvStage, scratch; VkDeviceSize vb, ibs; };
struct Trash { std::vector<Buf> bufs; std::vector<VkAccelerationStructureKHR> as; };   // tex: 0 opaque, n = alpha texture n - 1
struct Img { VkImage img; VkImageLayout layout; VkImageView view; VkFormat fmt; ID3D11Texture2D* ref; };   // ref: the cache holds the D3D11 texture (phase 5, see image())
struct MeshRef { VkDeviceAddress as, va, ia, uva; uint32_t tex; };   // what an instance needs of its mesh, side by side (Blas is 7 cache lines: a miss or two per instance)
struct InstInfo { uint64_t vaddr, iaddr, uvaddr; uint32_t rgba, tex; float prev[12]; };   // std430: 80 bytes (rt_shade.comp): prev = last frame's 3x4 rows
constexpr uint32_t kAlphaTex = 64;
struct PC { float invVP[16]; float cam[4]; float sun[4]; int32_t p[4]; float q[4]; };
static_assert(sizeof(PC) == 128, "push constants: 128 bytes, the guaranteed minimum");

constexpr uint32_t kSlots = 2, kMaxInst = 16384;   // the game: one instance per drawn mesh (collect pass + shadow atlas, deduplicated)
struct Slot { VkCommandBuffer cb = VK_NULL_HANDLE; VkFence fence = VK_NULL_HANDLE; bool pending = false; Buf inst, info, tlasStore, scratch;
              VkAccelerationStructureKHR tlas = VK_NULL_HANDLE; VkDescriptorSet set = VK_NULL_HANDLE; uint32_t count = 0;
              Trash trash; std::vector<std::pair<int, uint32_t>> compactQ;   // (mesh, query) of the builds in this slot's frame
              std::vector<uint64_t> refs; uint32_t sinceBuild = 1000;         // TLAS: BLAS references of the last build / update
              Buf dynGeo, dynGeoDev, dynStore, dynScratch; VkDeviceSize dynUsed = 0; std::vector<VkAccelerationStructureKHR> dynAs; };   // 23.12: dynamic meshes of this slot's frame (pool)

struct State {
    bool on = false; int mode = OFF, quality = 0; void (*log)(const char*) = nullptr;
    IDXGIVkInteropDevice* interop = nullptr; VkInstance inst = VK_NULL_HANDLE; VkPhysicalDevice phys = VK_NULL_HANDLE; VkDevice dev = VK_NULL_HANDLE;
    VkQueue queue = VK_NULL_HANDLE; uint32_t family = 0; VkPhysicalDeviceMemoryProperties mem{}; float tsPeriod = 1; uint32_t scratchAlign = 256;
    VkCommandPool pool = VK_NULL_HANDLE; VkCommandBuffer once = VK_NULL_HANDLE; VkFence onceFence = VK_NULL_HANDLE;
    VkSampler sampler = VK_NULL_HANDLE, alphaSampler = VK_NULL_HANDLE; std::vector<Img> alphaImgs; VkDescriptorSetLayout dsl = VK_NULL_HANDLE; VkPipelineLayout pl = VK_NULL_HANDLE; VkPipeline pipe = VK_NULL_HANDLE;
    VkDescriptorPool dpool = VK_NULL_HANDLE; VkQueryPool qp = VK_NULL_HANDLE;
    std::vector<Pool> pools; std::vector<Blas> meshes; std::vector<MeshRef> ref; struct InstList { const Instance* p = nullptr; size_t n = 0; size_t size() const { return n; } const Instance* begin() const { return p; } const Instance* end() const { return p + n; } } insts; Slot slot[kSlots]; uint32_t next = 0; int lastSlot = -1;
    std::map<uint64_t, Img> imgs; std::vector<std::pair<uint64_t, Img>> deadImgs; Stats st; std::vector<std::pair<uint64_t, int>> graveyard; uint64_t traces = 0;
    std::vector<DynMesh> dyn; std::vector<float> dynXyz; std::vector<uint32_t> dynIdx;   // 23.12: next trace's dynamic meshes (copied; xyz / idx are offsets into dynXyz / dynIdx)
    std::vector<Pending> pending; std::vector<std::pair<int, VkDeviceSize>> toCompact; VkQueryPool cqp = VK_NULL_HANDLE;   // compacted sizes   // (trace count when removed, mesh)   // views by VkImage (the game recreates its targets: a D3D11 pointer may come back as another image)
} S;

void say(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
void say(const char* fmt, ...) {
    char b[400]; va_list a; va_start(a, fmt); std::vsnprintf(b, sizeof b, fmt, a); va_end(a);
    if (S.log) S.log(b); else std::fprintf(stderr, "rt_vk: %s\n", b);
}
bool plant(const char* name) { const char* p = std::getenv("RT_PLANT"); return p && std::strcmp(p, name) == 0; }
double nowMs() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

PFN_vkGetInstanceProcAddr loaderGipa() {
    static PFN_vkGetInstanceProcAddr g = nullptr;
    if (!g) { void* h = dlopen("libvulkan.so.1", RTLD_NOW | RTLD_NOLOAD); if (!h) h = dlopen("libvulkan.so.1", RTLD_NOW);
              if (h) g = (PFN_vkGetInstanceProcAddr)dlsym(h, "vkGetInstanceProcAddr"); }
    return g;
}

// ---- availability ------------------------------------------------------------------------------------------------------------------
// Fills the handles + function table when ok. Everything the RT path needs is checked here, nothing is created.
Avail check(ID3D11Device* d3d, IDXGIVkInteropDevice** outInterop) {
    Avail a{false, {}, 0}; int code = 1;
    auto no = [&](const char* fmt, auto... x) { std::snprintf(a.why, sizeof a.why, fmt, x...); a.code = code; return a; };
    if (!d3d) return no("no D3D11 device");
    IDXGIVkInteropDevice* io = nullptr;
    if (FAILED(d3d->QueryInterface(__uuidof(IDXGIVkInteropDevice), (void**)&io)) || !io) return no("D3D11 device has no Vulkan interop (not DXVK)");
    VkInstance inst; VkPhysicalDevice phys; VkDevice dev; io->GetVulkanHandles(&inst, &phys, &dev);
    PFN_vkGetInstanceProcAddr gipa = loaderGipa(); code = 2;
    if (!gipa) { io->Release(); return no("no Vulkan loader (libvulkan.so.1)"); }
#define LI(n) vk.n = (PFN_##n)gipa(inst, #n); if (!vk.n) { io->Release(); return no("Vulkan instance function %s missing", #n); }
    VKF(LI)
#undef LI
    auto gdpa = (PFN_vkGetDeviceProcAddr)gipa(inst, "vkGetDeviceProcAddr");
    uint32_t n = 0; vk.vkEnumerateDeviceExtensionProperties(phys, nullptr, &n, nullptr);
    std::vector<VkExtensionProperties> ext(n); vk.vkEnumerateDeviceExtensionProperties(phys, nullptr, &n, ext.data());
    auto has = [&](const char* e) { if (plant("noext") && std::strstr(e, "acceleration")) return false;
                                    for (auto& x : ext) if (!std::strcmp(x.extensionName, e)) return true; return false; };
    VkPhysicalDeviceProperties pp; vk.vkGetPhysicalDeviceProperties(phys, &pp);
    code = 3;
    for (const char* e : {VK_KHR_ACCELERATION_STRUCTURE_EXTENSION_NAME, VK_KHR_RAY_QUERY_EXTENSION_NAME, VK_KHR_DEFERRED_HOST_OPERATIONS_EXTENSION_NAME})
        if (!has(e)) { io->Release(); return no("%s: GPU/driver lacks %s", pp.deviceName, e); }
    VkPhysicalDeviceRayQueryFeaturesKHR rq{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_QUERY_FEATURES_KHR};
    VkPhysicalDeviceAccelerationStructureFeaturesKHR asf{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR, &rq};
    VkPhysicalDeviceVulkan12Features v12{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES, &asf};
    VkPhysicalDeviceFeatures2 f2{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2, &v12};
    vk.vkGetPhysicalDeviceFeatures2(phys, &f2); code = 4;
    if (!rq.rayQuery || !asf.accelerationStructure || !v12.bufferDeviceAddress || !f2.features.shaderInt64)
        { io->Release(); return no("%s: rayQuery %d, accelerationStructure %d, bufferDeviceAddress %d, int64 %d", pp.deviceName, rq.rayQuery, asf.accelerationStructure, v12.bufferDeviceAddress, f2.features.shaderInt64); }
    // DXVK must have ENABLED them on its device (patched DXVK + DXVK_BSP_RT=1 before the device). The patch marks it; and a device
    // function of an extension that is not enabled has no entry point (vkGetDeviceProcAddr returns NULL, Vulkan 1.3 loader).
    vk.vkGetPhysicalDeviceMemoryProperties(phys, &S.mem); code = 5;
    VkDeviceSize vram = 0; for (uint32_t i = 0; i < S.mem.memoryHeapCount; i++) if (S.mem.memoryHeaps[i].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT) vram = std::max(vram, S.mem.memoryHeaps[i].size);
    const double gb = plant("lowvram") ? 4.0 : vram / 1073741824.0;   // plant: as if the card had 4 GB
    if (gb < 6.0) { io->Release(); return no("%s: %.1f GB VRAM < 6 GB%s", pp.deviceName, gb, plant("lowvram") ? " (plant)" : ""); }
    const char* on = std::getenv("DXVK_BSP_RT_ON"); code = 6;
    if (!on || on[0] != '1' || plant("noext")) { io->Release(); return no("DXVK did not enable the ray-query extensions (stock DXVK, or DXVK_BSP_RT=1 not set before the device)"); }
#define LD(n) vk.n = (PFN_##n)gdpa(dev, #n); if (!vk.n) { io->Release(); return no("Vulkan device function %s missing", #n); }
    VKD(LD) VKRT(LD)
#undef LD
    std::snprintf(a.why, sizeof a.why, "%s, driver %u.%u, %.1f GB VRAM, ray query on DXVK's device", pp.deviceName, pp.driverVersion >> 22, (pp.driverVersion >> 14) & 0xff, gb);
    a.ok = true; a.code = 0;
    if (outInterop) { *outInterop = io; S.inst = inst; S.phys = phys; S.dev = dev; } else io->Release();
    return a;
}

// ---- Vulkan helpers ----------------------------------------------------------------------------------------------------------------
uint32_t memType(uint32_t bits, VkMemoryPropertyFlags want) {
    for (uint32_t i = 0; i < S.mem.memoryTypeCount; i++) if ((bits & (1u << i)) && (S.mem.memoryTypes[i].propertyFlags & want) == want) return i;
    return UINT32_MAX;
}
void freeBuf(Buf& b);
bool mkBuf(Buf& b, VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags props) {
    b.size = size;
    VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO}; bi.size = size; bi.usage = usage | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT;
    if (vk.vkCreateBuffer(S.dev, &bi, nullptr, &b.b) != VK_SUCCESS) return false;
    VkMemoryRequirements mr; vk.vkGetBufferMemoryRequirements(S.dev, b.b, &mr);
    VkMemoryAllocateFlagsInfo fi{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO}; fi.flags = VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT;
    VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, &fi}; ai.allocationSize = mr.size; ai.memoryTypeIndex = memType(mr.memoryTypeBits, props);
    if (props & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) {   // phase 5: CPU-written buffers in cached system memory when there is such a type (not the
        // PCIe BAR window: the 2080 Ti machine spent 0.25-0.35 ms a frame writing the ~140 KB instance arrays there; big 0.03 ms)
        for (uint32_t i = 0; i < S.mem.memoryTypeCount; i++) { const VkMemoryPropertyFlags f = S.mem.memoryTypes[i].propertyFlags;
            if ((mr.memoryTypeBits & (1u << i)) && (f & props) == props && (f & VK_MEMORY_PROPERTY_HOST_CACHED_BIT) && !(f & VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT)) { ai.memoryTypeIndex = i; break; } }
    }
    if (ai.memoryTypeIndex == UINT32_MAX || vk.vkAllocateMemory(S.dev, &ai, nullptr, &b.m) != VK_SUCCESS) return false;
    vk.vkBindBufferMemory(S.dev, b.b, b.m, 0);
    if (props & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) vk.vkMapMemory(S.dev, b.m, 0, VK_WHOLE_SIZE, 0, &b.map);
    VkBufferDeviceAddressInfo da{VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO}; da.buffer = b.b; b.addr = vk.vkGetBufferDeviceAddress(S.dev, &da);
    return true;
}
// a piece of a chunk (first fit, 256-byte steps: what acceleration structures and scratch need); a chunk per kind of buffer, larger for a larger request
bool mkSub(Buf& b, VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags props) {
    const VkDeviceSize want = (std::max<VkDeviceSize>(size, 1) + 255) & ~255ull; size_t p = 0;
    while (p < S.pools.size() && (S.pools[p].usage != usage || S.pools[p].props != props)) p++;
    if (p == S.pools.size()) S.pools.push_back({usage, props, {}});
    Pool& P = S.pools[p];
    auto cut = [&](size_t c, std::map<VkDeviceSize, VkDeviceSize>::iterator it) {
        Chunk& C = P.ch[c]; const VkDeviceSize o = it->first, rest = it->second - want; C.fr.erase(it); if (rest) C.fr[o + want] = rest;
        b = Buf{}; b.b = C.b.b; b.addr = C.b.addr + o; b.map = C.b.map ? (char*)C.b.map + o : nullptr; b.size = size; b.off = o; b.pool = (int)p; b.chunk = (int)c; };
    for (size_t c = 0; c < P.ch.size(); c++) for (auto it = P.ch[c].fr.begin(); it != P.ch[c].fr.end(); ++it) if (it->second >= want) { cut(c, it); return true; }
    Chunk C; if (!mkBuf(C.b, std::max(kChunk, want), usage, props)) { freeBuf(C.b); return false; }
    C.fr[0] = C.b.size; P.ch.push_back(std::move(C)); cut(P.ch.size() - 1, P.ch.back().fr.begin()); return true;
}
void freeSub(Buf& b) {
    auto& fr = S.pools[b.pool].ch[b.chunk].fr; VkDeviceSize o = b.off, s = (std::max<VkDeviceSize>(b.size, 1) + 255) & ~255ull; auto nx = fr.lower_bound(o);
    if (nx != fr.end() && nx->first == o + s) { s += nx->second; nx = fr.erase(nx); }
    if (nx != fr.begin()) { auto pv = std::prev(nx); if (pv->first + pv->second == o) { o = pv->first; s += pv->second; fr.erase(pv); } }
    fr[o] = s; b = Buf{};
}
void freeBuf(Buf& b) { if (b.pool >= 0) { freeSub(b); return; } if (b.b) vk.vkDestroyBuffer(S.dev, b.b, nullptr); if (b.m) vk.vkFreeMemory(S.dev, b.m, nullptr); b = Buf{}; }
const VkBufferUsageFlags kGeo = VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR | VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT;   // vertices, indices, UVs
const VkMemoryPropertyFlags kDev = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, kHost = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

void submit(VkCommandBuffer cb, VkFence fence) {   // after D3D11's pending work, on DXVK's queue, with DXVK's submissions paused
    const double t0 = nowMs();
    S.interop->FlushRenderingCommands();
    S.interop->LockSubmissionQueue();
    VkSubmitInfo si{VK_STRUCTURE_TYPE_SUBMIT_INFO}; si.commandBufferCount = 1; si.pCommandBuffers = &cb;
    VkResult r = vk.vkQueueSubmit(S.queue, 1, &si, fence);
    S.interop->ReleaseSubmissionQueue();
    if (r != VK_SUCCESS) say("vkQueueSubmit failed %d", (int)r);
    S.st.flushCpuMs = nowMs() - t0;
}
void memBarrier(VkCommandBuffer cb, VkPipelineStageFlags s, VkAccessFlags sa, VkPipelineStageFlags d, VkAccessFlags da) {
    VkMemoryBarrier mb{VK_STRUCTURE_TYPE_MEMORY_BARRIER}; mb.srcAccessMask = sa; mb.dstAccessMask = da;
    vk.vkCmdPipelineBarrier(cb, s, d, 0, 1, &mb, 0, nullptr, 0, nullptr);
}
void imgBarrier(VkCommandBuffer cb, VkImage img, VkImageAspectFlags asp, VkImageLayout from, VkImageLayout to, VkPipelineStageFlags s, VkAccessFlags sa, VkPipelineStageFlags d, VkAccessFlags da) {
    VkImageMemoryBarrier ib{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER}; ib.srcAccessMask = sa; ib.dstAccessMask = da; ib.oldLayout = from; ib.newLayout = to;
    ib.srcQueueFamilyIndex = ib.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED; ib.image = img; ib.subresourceRange = {asp, 0, 1, 0, 1};
    vk.vkCmdPipelineBarrier(cb, s, d, 0, 0, nullptr, 0, nullptr, 1, &ib);
}
bool image(ID3D11Texture2D* t, bool depth, Img& out, bool sampled = false) {
    IDXGIVkInteropSurface* s = nullptr;
    if (FAILED(t->QueryInterface(__uuidof(IDXGIVkInteropSurface), (void**)&s)) || !s) return false;
    VkImageCreateInfo ci{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO}; Img m{};
    s->GetVulkanImageInfo(&m.img, &m.layout, &ci); s->Release();
    // Views are cached by VkImage. Phase 5: the cache entry holds a reference to the D3D11 texture, so its VkImage cannot be destroyed (and
    // its handle given to a new image, which would get this stale view) while the view exists; unused entries are dropped in pruneImgs().
    const uint64_t key = (uint64_t)m.img ^ ((uint64_t)depth << 63) ^ ((uint64_t)sampled << 62);
    auto it = S.imgs.find(key); if (it != S.imgs.end()) { out = it->second; return true; }
    m.fmt = ci.format;
    VkImageViewCreateInfo vi{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO}; vi.image = m.img; vi.viewType = VK_IMAGE_VIEW_TYPE_2D; vi.format = ci.format;
    vi.subresourceRange = {depth ? (VkImageAspectFlags)VK_IMAGE_ASPECT_DEPTH_BIT : (VkImageAspectFlags)VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
    VkImageViewUsageCreateInfo uci{VK_STRUCTURE_TYPE_IMAGE_VIEW_USAGE_CREATE_INFO}; uci.usage = depth || sampled ? VK_IMAGE_USAGE_SAMPLED_BIT : VK_IMAGE_USAGE_STORAGE_BIT; vi.pNext = &uci;
    if (sampled) vi.subresourceRange.levelCount = ci.mipLevels ? ci.mipLevels : 1;
    if ((ci.usage & uci.usage) == 0) { say("D3D11 texture: VkImage lacks %s usage", depth ? "sampled" : "storage"); return false; }
    if (vk.vkCreateImageView(S.dev, &vi, nullptr, &m.view) != VK_SUCCESS) return false;
    t->AddRef(); m.ref = t;
    S.imgs[key] = m; out = m; return true;
}
constexpr uint32_t kTs = 4, kCq = 256;   // timestamps a slot: start, after BLAS builds + compaction, after TLAS, after trace; compaction queries a slot
void readTimes(int s) {
    uint64_t ts[kTs] = {};
    if (vk.vkGetQueryPoolResults(S.dev, S.qp, 4 + s * kTs, kTs, sizeof ts, ts, 8, VK_QUERY_RESULT_64_BIT) == VK_SUCCESS) {
        S.st.blasFrameGpuMs = (ts[1] - ts[0]) * S.tsPeriod * 1e-6; S.st.tlasGpuMs = (ts[2] - ts[1]) * S.tsPeriod * 1e-6; S.st.traceGpuMs = (ts[3] - ts[2]) * S.tsPeriod * 1e-6;
    }
}
void waitSlot(int s) {
    Slot& sl = S.slot[s];
    if (!sl.pending) return;
    vk.vkWaitForFences(S.dev, 1, &sl.fence, VK_TRUE, UINT64_MAX); sl.pending = false; readTimes(s);
    for (auto& b : sl.trash.bufs) freeBuf(b);
    for (auto a : sl.trash.as) vk.vkDestroyAccelerationStructureKHR(S.dev, a, nullptr);
    sl.trash = Trash{};
    for (auto a : sl.dynAs) vk.vkDestroyAccelerationStructureKHR(S.dev, a, nullptr);
    sl.dynAs.clear();
    if (!sl.compactQ.empty()) {   // compacted sizes of the BLAS built in that frame -> compaction copies in a later frame
        std::vector<uint64_t> sz(sl.compactQ.size());
        if (vk.vkGetQueryPoolResults(S.dev, S.cqp, s * kCq, (uint32_t)sz.size(), sz.size() * 8, sz.data(), 8, VK_QUERY_RESULT_64_BIT) == VK_SUCCESS)
            for (size_t i = 0; i < sz.size(); i++) S.toCompact.push_back({sl.compactQ[i].first, (VkDeviceSize)sz[i]});
        sl.compactQ.clear();
    }
}
// phase 4: the TLAS is updated in place while the instance list keeps the same BLAS in the same order (only transforms move), rebuilt
// otherwise and every 60 frames of its slot (update quality degrades as instances move far)
constexpr VkBuildAccelerationStructureFlagsKHR kTlasFlags = VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR | VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_UPDATE_BIT_KHR;
// TLAS for this slot, sized for kMaxInst instances (built from scratch each frame: a few hundred instances build in ~0.05 ms)
bool mkTlas(Slot& sl) {
    if (!mkBuf(sl.inst, kMaxInst * sizeof(VkAccelerationStructureInstanceKHR), VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR, kHost)) return false;
    if (!mkBuf(sl.info, kMaxInst * sizeof(InstInfo), VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, kHost)) return false;
    VkAccelerationStructureGeometryKHR g{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR}; g.geometryType = VK_GEOMETRY_TYPE_INSTANCES_KHR;
    g.geometry.instances = {VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_INSTANCES_DATA_KHR}; g.geometry.instances.data.deviceAddress = sl.inst.addr;
    VkAccelerationStructureBuildGeometryInfoKHR bi{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR};
    bi.type = VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR; bi.flags = kTlasFlags; bi.geometryCount = 1; bi.pGeometries = &g;
    VkAccelerationStructureBuildSizesInfoKHR sz{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR};
    vk.vkGetAccelerationStructureBuildSizesKHR(S.dev, VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR, &bi, &kMaxInst, &sz);
    if (!mkBuf(sl.tlasStore, sz.accelerationStructureSize, VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR, kDev)) return false;
    if (!mkBuf(sl.scratch, std::max(sz.buildScratchSize, sz.updateScratchSize) + S.scratchAlign, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, kDev)) return false;
    VkAccelerationStructureCreateInfoKHR ci{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR}; ci.buffer = sl.tlasStore.b; ci.size = sz.accelerationStructureSize;
    ci.type = VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR;
    S.st.tlasBytes += sz.accelerationStructureSize; S.st.scratchBytes += sz.buildScratchSize;
    return vk.vkCreateAccelerationStructureKHR(S.dev, &ci, nullptr, &sl.tlas) == VK_SUCCESS;
}
bool mkPipeline() {
    VkSamplerCreateInfo si{VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO}; si.magFilter = si.minFilter = VK_FILTER_NEAREST;
    si.addressModeU = si.addressModeV = si.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE; si.maxLod = 0;
    if (vk.vkCreateSampler(S.dev, &si, nullptr, &S.sampler) != VK_SUCCESS) return false;
    VkSamplerCreateInfo sa{VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO}; sa.magFilter = sa.minFilter = VK_FILTER_LINEAR; sa.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
    sa.addressModeU = sa.addressModeV = sa.addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT; sa.maxLod = 0;
    if (vk.vkCreateSampler(S.dev, &sa, nullptr, &S.alphaSampler) != VK_SUCCESS) return false;
    VkDescriptorSetLayoutBinding b[6] = {
        {0, VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr},
        {1, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_COMPUTE_BIT, &S.sampler},
        {2, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr},
        {3, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr},
        {4, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, kAlphaTex, VK_SHADER_STAGE_COMPUTE_BIT, nullptr},
        {5, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr}};
    VkDescriptorBindingFlags bf[6] = {0, 0, 0, 0, VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT, VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT};   // alpha textures / motion: when used
    VkDescriptorSetLayoutBindingFlagsCreateInfo bfi{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_BINDING_FLAGS_CREATE_INFO}; bfi.bindingCount = 6; bfi.pBindingFlags = bf;
    VkDescriptorSetLayoutCreateInfo dl{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO}; dl.bindingCount = 6; dl.pBindings = b; dl.pNext = &bfi;
    if (vk.vkCreateDescriptorSetLayout(S.dev, &dl, nullptr, &S.dsl) != VK_SUCCESS) return false;
    VkPushConstantRange pr{VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(PC)};
    VkPipelineLayoutCreateInfo pli{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO}; pli.setLayoutCount = 1; pli.pSetLayouts = &S.dsl; pli.pushConstantRangeCount = 1; pli.pPushConstantRanges = &pr;
    if (vk.vkCreatePipelineLayout(S.dev, &pli, nullptr, &S.pl) != VK_SUCCESS) return false;
    VkShaderModuleCreateInfo mi{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
    if (S.mode == SHADOWS) { mi.codeSize = sizeof spv_shadow; mi.pCode = spv_shadow; } else { mi.codeSize = sizeof spv_reflect; mi.pCode = spv_reflect; }
    VkShaderModule sm; if (vk.vkCreateShaderModule(S.dev, &mi, nullptr, &sm) != VK_SUCCESS) return false;
    VkComputePipelineCreateInfo ci{VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO}; ci.layout = S.pl;
    ci.stage = {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, nullptr, 0, VK_SHADER_STAGE_COMPUTE_BIT, sm, "main", nullptr};
    VkResult r = vk.vkCreateComputePipelines(S.dev, VK_NULL_HANDLE, 1, &ci, nullptr, &S.pipe);
    vk.vkDestroyShaderModule(S.dev, sm, nullptr);
    if (r != VK_SUCCESS) return false;
    VkDescriptorPoolSize ps[4] = {{VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR, kSlots}, {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, kSlots * (1 + kAlphaTex)},
                                  {VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, kSlots * 2}, {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, kSlots}};
    VkDescriptorPoolCreateInfo dp{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO}; dp.maxSets = kSlots; dp.poolSizeCount = 4; dp.pPoolSizes = ps;
    if (vk.vkCreateDescriptorPool(S.dev, &dp, nullptr, &S.dpool) != VK_SUCCESS) return false;
    for (auto& sl : S.slot) {
        VkDescriptorSetAllocateInfo ai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO}; ai.descriptorPool = S.dpool; ai.descriptorSetCount = 1; ai.pSetLayouts = &S.dsl;
        if (vk.vkAllocateDescriptorSets(S.dev, &ai, &sl.set) != VK_SUCCESS) return false;
    }
    return true;
}
bool setup() {
    S.interop->GetSubmissionQueue(&S.queue, &S.family);
    VkPhysicalDeviceAccelerationStructurePropertiesKHR ap{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_PROPERTIES_KHR};
    VkPhysicalDeviceProperties2 p2{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, &ap}; vk.vkGetPhysicalDeviceProperties2(S.phys, &p2);
    S.tsPeriod = p2.properties.limits.timestampPeriod; S.scratchAlign = std::max(1u, ap.minAccelerationStructureScratchOffsetAlignment);
    VkCommandPoolCreateInfo pi{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO}; pi.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT; pi.queueFamilyIndex = S.family;
    if (vk.vkCreateCommandPool(S.dev, &pi, nullptr, &S.pool) != VK_SUCCESS) return false;
    VkCommandBuffer cbs[kSlots + 1];
    VkCommandBufferAllocateInfo ai{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO}; ai.commandPool = S.pool; ai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY; ai.commandBufferCount = kSlots + 1;
    if (vk.vkAllocateCommandBuffers(S.dev, &ai, cbs) != VK_SUCCESS) return false;
    S.once = cbs[kSlots];
    VkFenceCreateInfo fi{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
    if (vk.vkCreateFence(S.dev, &fi, nullptr, &S.onceFence) != VK_SUCCESS) return false;
    VkQueryPoolCreateInfo qi{VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO}; qi.queryType = VK_QUERY_TYPE_TIMESTAMP; qi.queryCount = 4 + kTs * kSlots;
    if (vk.vkCreateQueryPool(S.dev, &qi, nullptr, &S.qp) != VK_SUCCESS) return false;
    VkQueryPoolCreateInfo cq{VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO}; cq.queryType = VK_QUERY_TYPE_ACCELERATION_STRUCTURE_COMPACTED_SIZE_KHR; cq.queryCount = kCq * kSlots;
    if (vk.vkCreateQueryPool(S.dev, &cq, nullptr, &S.cqp) != VK_SUCCESS) return false;
    for (uint32_t i = 0; i < kSlots; i++) { S.slot[i].cb = cbs[i]; if (vk.vkCreateFence(S.dev, &fi, nullptr, &S.slot[i].fence) != VK_SUCCESS || !mkTlas(S.slot[i])) return false; }
    return mkPipeline();
}
}  // namespace

Avail probe(ID3D11Device* dev) { return check(dev, nullptr); }
int active() { return S.on ? S.mode : OFF; }
const Stats& stats() { return S.st; }

int init(ID3D11Device* dev, int mode, int quality, void (*log)(const char*)) {
    S.log = log;
    if (mode == OFF) { say("rt=off"); return OFF; }
    Avail a = check(dev, &S.interop);
    if (!a.ok) { say("RT unavailable: %s -> rt=off", a.why); return OFF; }
    S.mode = mode == REFLECTIONS ? REFLECTIONS : SHADOWS; S.quality = quality < 0 ? 0 : quality > 2 ? 2 : quality;
    if (!setup()) { say("RT setup failed (Vulkan object creation) -> rt=off"); shutdown(); return OFF; }
    S.on = true;
    say("RT on: %s, quality %d; %s", S.mode == SHADOWS ? "shadows" : "reflections", S.quality, a.why);
    return S.mode;
}

void waitIdle() { if (!S.on) return; for (uint32_t s = 0; s < kSlots; s++) waitSlot(s); }

void shutdown() {
    if (S.dev && vk.vkDeviceWaitIdle) {
        if (S.interop) S.interop->LockSubmissionQueue();
        vk.vkDeviceWaitIdle(S.dev);
        if (S.interop) S.interop->ReleaseSubmissionQueue();
        for (auto& m : S.meshes) { if (m.as) vk.vkDestroyAccelerationStructureKHR(S.dev, m.as, nullptr); freeBuf(m.store); freeBuf(m.vb); freeBuf(m.ib); freeBuf(m.uv); }
        for (auto& sl : S.slot) { for (auto a : sl.dynAs) vk.vkDestroyAccelerationStructureKHR(S.dev, a, nullptr); freeBuf(sl.dynGeo); freeBuf(sl.dynGeoDev); freeBuf(sl.dynStore); freeBuf(sl.dynScratch); }
        for (auto& sl : S.slot) { if (sl.tlas) vk.vkDestroyAccelerationStructureKHR(S.dev, sl.tlas, nullptr); freeBuf(sl.inst); freeBuf(sl.info); freeBuf(sl.tlasStore); freeBuf(sl.scratch);
                                  if (sl.fence) vk.vkDestroyFence(S.dev, sl.fence, nullptr); }
        for (auto& i : S.imgs) { vk.vkDestroyImageView(S.dev, i.second.view, nullptr); if (i.second.ref) i.second.ref->Release(); }
        for (auto& d : S.deadImgs) { vk.vkDestroyImageView(S.dev, d.second.view, nullptr); d.second.ref->Release(); }
        if (S.pipe) vk.vkDestroyPipeline(S.dev, S.pipe, nullptr); if (S.pl) vk.vkDestroyPipelineLayout(S.dev, S.pl, nullptr);
        if (S.dsl) vk.vkDestroyDescriptorSetLayout(S.dev, S.dsl, nullptr); if (S.dpool) vk.vkDestroyDescriptorPool(S.dev, S.dpool, nullptr);
        if (S.sampler) vk.vkDestroySampler(S.dev, S.sampler, nullptr); if (S.alphaSampler) vk.vkDestroySampler(S.dev, S.alphaSampler, nullptr); if (S.qp) vk.vkDestroyQueryPool(S.dev, S.qp, nullptr); if (S.cqp) vk.vkDestroyQueryPool(S.dev, S.cqp, nullptr);
        for (auto& p : S.pending) { freeBuf(p.stage); freeBuf(p.uvStage); freeBuf(p.scratch); }
        for (auto& sl : S.slot) { for (auto& b : sl.trash.bufs) freeBuf(b); for (auto a : sl.trash.as) vk.vkDestroyAccelerationStructureKHR(S.dev, a, nullptr); }
        for (auto& P : S.pools) for (auto& C : P.ch) freeBuf(C.b);   // after every piece of them
        if (S.onceFence) vk.vkDestroyFence(S.dev, S.onceFence, nullptr); if (S.pool) vk.vkDestroyCommandPool(S.dev, S.pool, nullptr);
    }
    if (S.interop) S.interop->Release();
    void (*log)(const char*) = S.log; S.~State(); new (&S) State(); S.log = log;
}

static void blasInfo(const Blas& m, VkAccelerationStructureGeometryKHR& g, VkAccelerationStructureBuildGeometryInfoKHR& bi) {
    g = {VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR}; g.geometryType = VK_GEOMETRY_TYPE_TRIANGLES_KHR; g.flags = m.tex ? 0 : VK_GEOMETRY_OPAQUE_BIT_KHR;
    auto& t = g.geometry.triangles; t = {VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_TRIANGLES_DATA_KHR};
    t.vertexFormat = VK_FORMAT_R32G32B32_SFLOAT; t.vertexData.deviceAddress = m.vb.addr; t.vertexStride = 12; t.maxVertex = m.vc ? m.vc - 1 : 0;
    t.indexType = VK_INDEX_TYPE_UINT32; t.indexData.deviceAddress = m.ib.addr;
    bi = {VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR};
    bi.type = VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR; bi.flags = VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR | VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_COMPACTION_BIT_KHR;
    bi.geometryCount = 1; bi.pGeometries = &g; bi.mode = VK_BUILD_ACCELERATION_STRUCTURE_MODE_BUILD_KHR;
}
// pending BLAS builds + compaction copies of earlier builds, recorded at the start of a frame's command buffer (one queue: the TLAS
// build after them in the same command buffer sees them through the barrier; nothing waits on the CPU)
static void recordBlasWork(VkCommandBuffer cb, Slot& sl, int s) {
    const uint32_t nb = (uint32_t)std::min<size_t>(S.pending.size(), kCq);
    if (nb) {
        for (uint32_t i = 0; i < nb; i++) { Pending& p = S.pending[i]; Blas& m = S.meshes[p.id];
            VkBufferCopy c0{p.stage.off, m.vb.off, p.vb}, c1{p.stage.off + p.vb, m.ib.off, p.ibs}; vk.vkCmdCopyBuffer(cb, p.stage.b, m.vb.b, 1, &c0); vk.vkCmdCopyBuffer(cb, p.stage.b, m.ib.b, 1, &c1);
            if (m.tex) { VkBufferCopy c2{p.uvStage.off, m.uv.off, m.vc * 8ull}; vk.vkCmdCopyBuffer(cb, p.uvStage.b, m.uv.b, 1, &c2); } }
        memBarrier(cb, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_ACCESS_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_ACCESS_SHADER_READ_BIT);
        std::vector<VkAccelerationStructureGeometryKHR> gs(nb); std::vector<VkAccelerationStructureBuildGeometryInfoKHR> bis(nb);
        std::vector<VkAccelerationStructureBuildRangeInfoKHR> rs(nb); std::vector<const VkAccelerationStructureBuildRangeInfoKHR*> prs(nb);
        std::vector<VkAccelerationStructureKHR> built;
        for (uint32_t i = 0; i < nb; i++) { Pending& p = S.pending[i]; Blas& m = S.meshes[p.id];
            blasInfo(m, gs[i], bis[i]); bis[i].pGeometries = &gs[i]; bis[i].dstAccelerationStructure = m.as;
            bis[i].scratchData.deviceAddress = (p.scratch.addr + S.scratchAlign - 1) / S.scratchAlign * S.scratchAlign;
            rs[i] = {m.prims, 0, 0, 0}; prs[i] = &rs[i]; }
        vk.vkCmdBuildAccelerationStructuresKHR(cb, nb, bis.data(), prs.data());
        memBarrier(cb, VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR, VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR,
                   VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR);
        vk.vkCmdResetQueryPool(cb, S.cqp, s * kCq, nb);
        for (uint32_t i = 0; i < nb; i++) { built.push_back(S.meshes[S.pending[i].id].as); sl.compactQ.push_back({S.pending[i].id, i}); }
        vk.vkCmdWriteAccelerationStructuresPropertiesKHR(cb, nb, built.data(), VK_QUERY_TYPE_ACCELERATION_STRUCTURE_COMPACTED_SIZE_KHR, S.cqp, s * kCq);
        for (uint32_t i = 0; i < nb; i++) { Pending& p = S.pending[i]; sl.trash.bufs.push_back(p.stage); if (p.uvStage.b) sl.trash.bufs.push_back(p.uvStage); sl.trash.bufs.push_back(p.scratch); }
        S.pending.erase(S.pending.begin(), S.pending.begin() + nb);
        S.st.blasBuiltFrame = nb;
    } else S.st.blasBuiltFrame = 0;
    // compaction: copy each finished BLAS into a buffer of its compacted size; the old one dies with this slot's fence
    uint32_t nc = 0;
    for (auto it = S.toCompact.begin(); it != S.toCompact.end() && nc < 16;) {   // 16 a frame: each needs a buffer allocation
        Blas& m = S.meshes[it->first]; const VkDeviceSize csz = it->second; it = S.toCompact.erase(it);
        if (m.removed || !m.as || m.compacted || !csz || csz >= m.store.size) continue;
        Buf nbuf; if (!mkSub(nbuf, csz, VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR, kDev)) continue;
        VkAccelerationStructureCreateInfoKHR ci{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR}; ci.buffer = nbuf.b; ci.offset = nbuf.off; ci.size = csz; ci.type = VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR;
        VkAccelerationStructureKHR nas; if (vk.vkCreateAccelerationStructureKHR(S.dev, &ci, nullptr, &nas) != VK_SUCCESS) { freeBuf(nbuf); continue; }
        VkCopyAccelerationStructureInfoKHR cp{VK_STRUCTURE_TYPE_COPY_ACCELERATION_STRUCTURE_INFO_KHR}; cp.src = m.as; cp.dst = nas; cp.mode = VK_COPY_ACCELERATION_STRUCTURE_MODE_COMPACT_KHR;
        vk.vkCmdCopyAccelerationStructureKHR(cb, &cp);
        sl.trash.as.push_back(m.as); sl.trash.bufs.push_back(m.store);
        S.st.blasBytes -= std::min<uint64_t>(S.st.blasBytes, m.store.size); S.st.blasBytes += csz; S.st.compactSaved += m.store.size - csz;
        m.as = nas; m.store = nbuf; m.compacted = true;
        VkAccelerationStructureDeviceAddressInfoKHR dai{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR}; dai.accelerationStructure = nas;
        m.asAddr = vk.vkGetAccelerationStructureDeviceAddressKHR(S.dev, &dai); S.ref[&m - S.meshes.data()].as = m.asAddr; nc++;
    }
    if (nc) memBarrier(cb, VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR, VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR,
                       VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR);
}
static int addMeshImpl(const float* xyz, const float* uv, uint32_t vc, const uint32_t* idx, uint32_t ic, uint32_t tex);
int addMesh(const float* xyz, uint32_t vc, const uint32_t* idx, uint32_t ic) { return addMeshImpl(xyz, nullptr, vc, idx, ic, 0); }
// alpha-tested: UVs (2 floats a vertex, already scaled to texture space) + the D3D11 texture whose alpha decides; non-opaque BLAS
int addMeshAlpha(const float* xyz, const float* uv, uint32_t vc, const uint32_t* idx, uint32_t ic, ID3D11Texture2D* tex) {
    if (!S.on || !tex || !uv) return -1;
    Img im; if (!image(tex, false, im, true)) { say("addMeshAlpha: no sampled VkImage behind the texture"); return -1; }
    uint32_t slot = 0;
    for (uint32_t i = 0; i < S.alphaImgs.size(); i++) if (S.alphaImgs[i].img == im.img) { slot = i + 1; break; }
    if (!slot) { if (S.alphaImgs.size() >= kAlphaTex) return -2; S.alphaImgs.push_back(im); slot = (uint32_t)S.alphaImgs.size(); }   // -2: table full (caller: opaque)
    return addMeshImpl(xyz, uv, vc, idx, ic, slot);
}
static int addMeshImpl(const float* xyz, const float* uvs, uint32_t vc, const uint32_t* idx, uint32_t ic, uint32_t tex) {
    if (!S.on) return -1;
    const double t0 = nowMs();
    Blas m; Pending p{};
    const VkDeviceSize vb = vc * 12ull, ibs = ic * 4ull;
    if (!mkSub(m.vb, vb, kGeo, kDev) || !mkSub(m.ib, ibs, kGeo, kDev) || !mkSub(p.stage, vb + ibs, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, kHost)) { say("addMesh: out of memory"); return -1; }
    std::memcpy(p.stage.map, xyz, vb); std::memcpy((char*)p.stage.map + vb, idx, ibs);
    if (tex) { if (!mkSub(m.uv, vc * 8ull, kGeo, kDev) || !mkSub(p.uvStage, vc * 8ull, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, kHost)) { say("addMesh: out of memory (uv)"); return -1; }
               std::memcpy(p.uvStage.map, uvs, vc * 8ull); m.tex = tex; }
    m.vc = vc; m.prims = ic / 3;
    VkAccelerationStructureGeometryKHR g; VkAccelerationStructureBuildGeometryInfoKHR bi; blasInfo(m, g, bi);
    VkAccelerationStructureBuildSizesInfoKHR sz{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR};
    vk.vkGetAccelerationStructureBuildSizesKHR(S.dev, VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR, &bi, &m.prims, &sz);
    if (!mkSub(m.store, sz.accelerationStructureSize, VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR, kDev) ||
        !mkSub(p.scratch, sz.buildScratchSize + S.scratchAlign, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, kDev)) { say("addMesh: out of memory (BLAS)"); return -1; }
    VkAccelerationStructureCreateInfoKHR ci{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR}; ci.buffer = m.store.b; ci.offset = m.store.off; ci.size = sz.accelerationStructureSize; ci.type = bi.type;
    vk.vkCreateAccelerationStructureKHR(S.dev, &ci, nullptr, &m.as);
    VkAccelerationStructureDeviceAddressInfoKHR dai{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR}; dai.accelerationStructure = m.as;
    m.asAddr = vk.vkGetAccelerationStructureDeviceAddressKHR(S.dev, &dai);
    S.st.blasBytes += sz.accelerationStructureSize; S.st.geomBytes += vb + ibs;
    p.id = (int)S.meshes.size(); p.vb = vb; p.ibs = ibs;
    S.meshes.push_back(m); S.ref.push_back({m.asAddr, m.vb.addr, m.ib.addr, m.uv.addr, m.tex}); S.pending.push_back(p);   // built at the start of the next trace(), before the TLAS that may use it
    S.st.blasCpuMs = nowMs() - t0;
    return p.id;
}

void removeMesh(int id) {
    if (!S.on || id < 0 || id >= (int)S.meshes.size() || !S.meshes[id].as) return;
    S.meshes[id].removed = true; S.graveyard.push_back({S.traces, id});
}
static void buryOld() {   // a mesh removed before trace N is unused once the slots of traces N .. N + kSlots have been waited for
    for (auto g = S.graveyard.begin(); g != S.graveyard.end();) {
        if (S.traces < g->first + kSlots + 1) { ++g; continue; }
        Blas& m = S.meshes[g->second];
        bool pend = false; for (auto& p : S.pending) pend |= p.id == g->second;
        if (pend) { ++g; continue; }   // not built yet (more than kCq waiting): its build would write freed memory (as rt_dxr.cpp)
        S.st.blasBytes -= std::min<uint64_t>(S.st.blasBytes, m.store.size);
        vk.vkDestroyAccelerationStructureKHR(S.dev, m.as, nullptr); freeBuf(m.store); freeBuf(m.vb); freeBuf(m.ib); freeBuf(m.uv); m = Blas{}; S.ref[g->second] = {};
        g = S.graveyard.erase(g);
    }
}
// image views whose D3D11 texture nobody but this cache holds any more (the game released it): the view dies once the frames in flight
// that may have bound it are done (kSlots + 1 traces later, like the meshes), then the texture reference is released. Alpha textures stay
// (their table slots are referenced by BLAS).
static void pruneImgs() {
    for (auto d = S.deadImgs.begin(); d != S.deadImgs.end();) {
        if (S.traces < d->first + kSlots + 1) { ++d; continue; }
        vk.vkDestroyImageView(S.dev, d->second.view, nullptr); d->second.ref->Release(); d = S.deadImgs.erase(d);
    }
    if (S.traces % 60) return;
    for (auto it = S.imgs.begin(); it != S.imgs.end();) {
        bool alpha = false; for (auto& a : S.alphaImgs) alpha |= a.view == it->second.view;
        it->second.ref->AddRef(); const ULONG c = it->second.ref->Release();
        if (!alpha && c == 1) { S.deadImgs.push_back({S.traces, it->second}); it = S.imgs.erase(it); } else ++it;
    }
}
void setInstances(const Instance* inst, uint32_t n) { S.insts = {inst, n > kMaxInst ? kMaxInst : n}; }   // not copied: the caller's list stays as it is until trace() returns
// All meshes of a frame are merged into ONE BLAS in world space (vertices transformed here, identity instance): one small build a frame
// instead of one per draw (7 separate builds of ~900 triangles cost 0.23-0.41 ms of GPU on the 3080; float32 world coordinates at ~10 km
// keep ~1 mm). RT_DYN_SPLIT=1 builds one BLAS per mesh instead (the A/B).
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
// 23.12: the slot's pool for dynamic meshes: geometry written to host memory and copied to the GPU in the command buffer (builds reading
// host memory over PCIe cost ~0.35 ms of GPU for ~7k triangles on the 3080), BLAS storage + scratch on the GPU
constexpr VkDeviceSize kDynGeo = 4u << 20, kDynStore = 12u << 20, kDynScratch = 4u << 20;
static bool dynPool(Slot& sl) {
    if (sl.dynGeo.b) return true;
    const VkBufferUsageFlags geo = VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR | VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    if (!mkBuf(sl.dynGeo, kDynGeo, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, kHost) || !mkBuf(sl.dynGeoDev, kDynGeo, geo | VK_BUFFER_USAGE_TRANSFER_DST_BIT, kDev) || !mkBuf(sl.dynStore, kDynStore, VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR, kDev) ||
        !mkBuf(sl.dynScratch, kDynScratch, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, kDev)) { say("dynamic meshes: pool allocation failed -> skipped"); freeBuf(sl.dynGeo); freeBuf(sl.dynGeoDev); freeBuf(sl.dynStore); freeBuf(sl.dynScratch); return false; }
    S.st.blasBytes += kDynStore; S.st.scratchBytes += kDynScratch; return true;
}
// prepDyn (before recording): the BLAS of this frame's dynamic meshes are created in the slot's pool and their geometry copied; out:
// (BLAS address, vertex address, index address) per mesh, 0 = skipped. cmdDyn (recording): their builds, before the TLAS
struct DynBuilt { uint64_t as, va, ia; };
static std::vector<VkAccelerationStructureGeometryKHR> g_dgs; static std::vector<VkAccelerationStructureBuildGeometryInfoKHR> g_dbis;
static std::vector<VkAccelerationStructureBuildRangeInfoKHR> g_drs; static std::vector<const VkAccelerationStructureBuildRangeInfoKHR*> g_dprs;
static void prepDyn(Slot& sl, std::vector<DynBuilt>& out) {
    out.assign(S.dyn.size(), DynBuilt{0, 0, 0}); g_dbis.clear(); g_dprs.clear(); sl.dynUsed = 0;
    if (S.dyn.empty()) return;
    if (!dynPool(sl)) { S.st.dynSkipped += S.dyn.size(); return; }
    VkDeviceSize go = 0, so = 0, xo = 0; const VkDeviceSize sa = std::max<VkDeviceSize>(S.scratchAlign, 256);
    g_dgs.assign(S.dyn.size(), VkAccelerationStructureGeometryKHR{}); g_drs.assign(S.dyn.size(), VkAccelerationStructureBuildRangeInfoKHR{});
    auto& gs = g_dgs; auto& bis = g_dbis; auto& rs = g_drs; auto& prs = g_dprs; bis.reserve(S.dyn.size()); prs.reserve(S.dyn.size());
    for (size_t i = 0; i < S.dyn.size(); i++) {
        const DynMesh& d = S.dyn[i]; const VkDeviceSize vb = d.vc * 12ull, ib = d.ic * 4ull, gb = (vb + ib + 255) & ~255ull;
        if (go + gb > kDynGeo) { S.st.dynSkipped++; continue; }
        VkAccelerationStructureGeometryKHR& g = gs[i]; g = {VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR}; g.geometryType = VK_GEOMETRY_TYPE_TRIANGLES_KHR; g.flags = VK_GEOMETRY_OPAQUE_BIT_KHR;
        auto& t = g.geometry.triangles; t = {VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_TRIANGLES_DATA_KHR};
        t.vertexFormat = VK_FORMAT_R32G32B32_SFLOAT; t.vertexData.deviceAddress = sl.dynGeoDev.addr + go; t.vertexStride = 12; t.maxVertex = d.vc - 1;
        t.indexType = VK_INDEX_TYPE_UINT32; t.indexData.deviceAddress = sl.dynGeoDev.addr + go + vb;
        VkAccelerationStructureBuildGeometryInfoKHR bi{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR};
        bi.type = VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR; bi.flags = VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_BUILD_BIT_KHR; bi.geometryCount = 1; bi.pGeometries = &g; bi.mode = VK_BUILD_ACCELERATION_STRUCTURE_MODE_BUILD_KHR;
        const uint32_t prims = d.ic / 3; VkAccelerationStructureBuildSizesInfoKHR sz{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR};
        vk.vkGetAccelerationStructureBuildSizesKHR(S.dev, VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR, &bi, &prims, &sz);
        const VkDeviceSize asz = (sz.accelerationStructureSize + 255) & ~255ull, ssz = (sz.buildScratchSize + sa - 1) / sa * sa;
        const VkDeviceSize xa = (sl.dynScratch.addr + xo + sa - 1) / sa * sa - sl.dynScratch.addr;   // scratch start aligned in device address
        if (so + asz > kDynStore || xa + ssz > kDynScratch) { S.st.dynSkipped++; continue; }
        VkAccelerationStructureCreateInfoKHR ci{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR}; ci.buffer = sl.dynStore.b; ci.offset = so; ci.size = sz.accelerationStructureSize; ci.type = VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR;
        VkAccelerationStructureKHR as; if (vk.vkCreateAccelerationStructureKHR(S.dev, &ci, nullptr, &as) != VK_SUCCESS) { S.st.dynSkipped++; continue; }
        sl.dynAs.push_back(as);
        std::memcpy((char*)sl.dynGeo.map + go, S.dynXyz.data() + (uintptr_t)d.xyz, vb); std::memcpy((char*)sl.dynGeo.map + go + vb, S.dynIdx.data() + (uintptr_t)d.idx, ib);
        bi.dstAccelerationStructure = as; bi.scratchData.deviceAddress = sl.dynScratch.addr + xa; bis.push_back(bi);
        rs[i] = {prims, 0, 0, 0}; prs.push_back(&rs[i]);
        VkAccelerationStructureDeviceAddressInfoKHR dai{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR}; dai.accelerationStructure = as;
        out[i] = {vk.vkGetAccelerationStructureDeviceAddressKHR(S.dev, &dai), sl.dynGeoDev.addr + go, sl.dynGeoDev.addr + go + vb};
        go += gb; so += asz; xo = xa + ssz; S.st.dynBuilt++; S.st.dynTris += prims; sl.dynUsed = go;
    }
}
static void cmdDyn(VkCommandBuffer cb, Slot& sl) {
    if (g_dbis.empty()) return;
    VkBufferCopy c{0, 0, sl.dynUsed}; vk.vkCmdCopyBuffer(cb, sl.dynGeo.b, sl.dynGeoDev.b, 1, &c);
    memBarrier(cb, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_ACCESS_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_ACCESS_SHADER_READ_BIT);
    vk.vkCmdBuildAccelerationStructuresKHR(cb, (uint32_t)g_dbis.size(), g_dbis.data(), g_dprs.data());
    memBarrier(cb, VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR, VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR,
               VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR);
}

bool trace(ID3D11Texture2D* depth, ID3D11Texture2D* out, const Frame& f, ID3D11Texture2D* motion) {
    if (!S.on) return false;
    const double t0 = nowMs();
    Img di, oi, mi{}; if (!image(depth, true, di) || !image(out, false, oi)) { say("trace: no VkImage behind the D3D11 textures"); return false; }
    if (motion && !image(motion, false, mi)) motion = nullptr;
    S.st.imgCpuMs = nowMs() - t0;
    D3D11_TEXTURE2D_DESC od; out->GetDesc(&od);
    const int s = S.next; S.next = (S.next + 1) % kSlots; Slot& sl = S.slot[s];
    const double tw = nowMs(); waitSlot(s); S.st.waitCpuMs = nowMs() - tw;
    const double tp0 = nowMs();
    S.traces++; if (!S.graveyard.empty()) buryOld(); pruneImgs();
    // instances -> VkAccelerationStructureInstanceKHR. D3D row-vector world W (v' = v W): Vulkan wants the 3x4 M with v' = M v, M = W^T.
    // built in CPU memory and copied once: the mapped buffers are write-combined (reading them back, or many small writes, is slow)
    static const bool tp = plant("transpose"), noUpd = plant("noupdate"); uint32_t n = 0;
    static std::vector<VkAccelerationStructureInstanceKHR> viV; static std::vector<InstInfo> iiV;
    viV.resize(std::min<size_t>(kMaxInst, (S.insts.size() + S.dyn.size() + 63) / 64 * 64 + 64)); iiV.resize(viV.size());
    VkAccelerationStructureInstanceKHR* vi = viV.data(); InstInfo* ii = iiV.data();
    for (const Instance& in : S.insts) {
        if (in.mesh < 0 || in.mesh >= (int)S.ref.size() || !S.ref[in.mesh].as) continue;
        const MeshRef& R = S.ref[in.mesh];
        VkAccelerationStructureInstanceKHR& v = vi[n]; std::memset(&v, 0, sizeof v);
        for (int r = 0; r < 3; r++) for (int c = 0; c < 4; c++)
            v.transform.matrix[r][c] = tp ? in.world[r * 4 + c] : in.world[c * 4 + r];   // plant: W copied as is (transposed)
        v.instanceCustomIndex = n; v.mask = 0xFF; v.instanceShaderBindingTableRecordOffset = 0;
        v.flags = VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR; v.accelerationStructureReference = R.as;
        ii[n] = {R.va, R.ia, R.uva, in.rgba, R.tex, {}};
        for (int r = 0; r < 3; r++) for (int c = 0; c < 4; c++) ii[n].prev[r * 4 + c] = in.prev[c * 4 + r];   // rows of the column-vector 3x4 (as the transform)
        n++;
    }
    {   // 23.12: this frame's dynamic meshes, after the static instances (their BLAS change every frame; the static order stays stable for the TLAS update)
        static std::vector<DynBuilt> db; prepDyn(sl, db);
        for (size_t k = 0; k < db.size() && n < kMaxInst; k++) { if (!db[k].as) continue; const DynMesh& d = S.dyn[k];
            VkAccelerationStructureInstanceKHR& v = vi[n]; std::memset(&v, 0, sizeof v);
            for (int r = 0; r < 3; r++) for (int c = 0; c < 4; c++) v.transform.matrix[r][c] = tp ? d.world[r * 4 + c] : d.world[c * 4 + r];
            v.instanceCustomIndex = n; v.mask = 0xFF; v.flags = VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR; v.accelerationStructureReference = db[k].as;
            ii[n] = {db[k].va, db[k].ia, 0, 0xffffffffu, 0, {}};
            for (int r = 0; r < 3; r++) for (int c = 0; c < 4; c++) ii[n].prev[r * 4 + c] = v.transform.matrix[r][c];   // no motion
            n++; }
    }
    // pad to a multiple of 64 with masked-out copies (mask 0: never hit), so the TLAS keeps its instance count (and can be updated
    // in place) while a few instances come and go
    const uint32_t live = n;
    if (n > 0) { const uint32_t pad = std::min<uint32_t>((n + 63) / 64 * 64, kMaxInst);
                 for (; n < pad; n++) { vi[n] = vi[0]; vi[n].mask = 0; std::memset(&vi[n].transform, 0, sizeof vi[n].transform); vi[n].instanceCustomIndex = 0; } }
    sl.count = n;
    std::memcpy(sl.inst.map, vi, n * sizeof *vi); std::memcpy(sl.info.map, ii, live * sizeof *ii);
    // descriptors
    VkWriteDescriptorSetAccelerationStructureKHR wa{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_KHR}; wa.accelerationStructureCount = 1; wa.pAccelerationStructures = &sl.tlas;
    VkDescriptorImageInfo dImg{S.sampler, di.view, VK_IMAGE_LAYOUT_GENERAL}, oImg{VK_NULL_HANDLE, oi.view, VK_IMAGE_LAYOUT_GENERAL};
    VkDescriptorBufferInfo bInfo{sl.info.b, 0, VK_WHOLE_SIZE};
    VkWriteDescriptorSet w[6] = {};
    for (int i = 0; i < 6; i++) { w[i].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET; w[i].dstSet = sl.set; w[i].dstBinding = i; w[i].descriptorCount = 1; }
    VkDescriptorImageInfo aImg[kAlphaTex]; const uint32_t na = (uint32_t)S.alphaImgs.size();
    for (uint32_t i = 0; i < na; i++) aImg[i] = {S.alphaSampler, S.alphaImgs[i].view, S.alphaImgs[i].layout == VK_IMAGE_LAYOUT_GENERAL ? VK_IMAGE_LAYOUT_GENERAL : VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
    w[4].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER; w[4].pImageInfo = aImg; w[4].descriptorCount = na;
    w[0].descriptorType = VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR; w[0].pNext = &wa;
    w[1].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER; w[1].pImageInfo = &dImg;
    w[2].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE; w[2].pImageInfo = &oImg;
    w[3].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER; w[3].pBufferInfo = &bInfo;
    VkDescriptorImageInfo mImg{VK_NULL_HANDLE, mi.view, VK_IMAGE_LAYOUT_GENERAL};
    w[5].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE; w[5].pImageInfo = &mImg;
    { VkWriteDescriptorSet ws[6]; uint32_t k = 0; for (int i = 0; i < 6; i++) { if (i == 4 && !na) continue; if (i == 5 && !motion) continue; ws[k++] = w[i]; }
      vk.vkUpdateDescriptorSets(S.dev, k, ws, 0, nullptr); }
    const double tr0 = nowMs(); S.st.prepCpuMs = tr0 - tp0;
    // record
    VkCommandBuffer cb = sl.cb;
    VkCommandBufferBeginInfo bb{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO}; bb.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    vk.vkResetCommandBuffer(cb, 0); vk.vkBeginCommandBuffer(cb, &bb);
    vk.vkCmdResetQueryPool(cb, S.qp, 4 + s * kTs, kTs);
    // wait for the D3D11 work submitted before (it wrote the depth we read anyway), so the timestamps below time our own work only
    memBarrier(cb, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_ACCESS_MEMORY_WRITE_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT);
    vk.vkCmdWriteTimestamp(cb, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, S.qp, 4 + s * kTs);
    recordBlasWork(cb, sl, s);
    cmdDyn(cb, sl);
    vk.vkCmdWriteTimestamp(cb, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, S.qp, 4 + s * kTs + 1);
    VkAccelerationStructureGeometryKHR g{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR}; g.geometryType = VK_GEOMETRY_TYPE_INSTANCES_KHR;
    g.geometry.instances = {VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_INSTANCES_DATA_KHR}; g.geometry.instances.data.deviceAddress = sl.inst.addr;
    VkAccelerationStructureBuildGeometryInfoKHR bi{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR};
    bi.type = VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR; bi.flags = kTlasFlags; bi.geometryCount = 1; bi.pGeometries = &g;
    // update in place when this slot's last build had the same BLAS in the same order (S.insts gives them in draw order: stable frame
    // to frame); rebuild otherwise and every 60 frames of the slot
    // (Vulkan allows transforms, masks and BLAS references to change in an update; the count and active status must stay. Refitting
    // keeps the old tree, so it is used only while at least 90 % of the slots keep their BLAS)
    std::vector<uint64_t> refs(n); uint32_t same = 0;
    for (uint32_t k = 0; k < n; k++) { refs[k] = vi[k].accelerationStructureReference; if (k < sl.refs.size() && sl.refs[k] == refs[k] && vi[k].mask) same++; }
    const bool upd = n > 0 && refs.size() == sl.refs.size() && same * 10 >= live * 9 && sl.sinceBuild < 60 && !noUpd;
    if (upd) { bi.mode = VK_BUILD_ACCELERATION_STRUCTURE_MODE_UPDATE_KHR; bi.srcAccelerationStructure = sl.tlas; sl.sinceBuild++; S.st.tlasUpdates++; sl.refs.swap(refs); }
    else { bi.mode = VK_BUILD_ACCELERATION_STRUCTURE_MODE_BUILD_KHR; sl.refs.swap(refs); sl.sinceBuild = 0; S.st.tlasBuilds++; }
    bi.dstAccelerationStructure = sl.tlas;
    bi.scratchData.deviceAddress = (sl.scratch.addr + S.scratchAlign - 1) / S.scratchAlign * S.scratchAlign;
    VkAccelerationStructureBuildRangeInfoKHR range{n, 0, 0, 0}; const VkAccelerationStructureBuildRangeInfoKHR* pr = &range;
    memBarrier(cb, VK_PIPELINE_STAGE_HOST_BIT, VK_ACCESS_HOST_WRITE_BIT, VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR, VK_ACCESS_SHADER_READ_BIT);
    vk.vkCmdBuildAccelerationStructuresKHR(cb, 1, &bi, &pr);
    memBarrier(cb, VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR, VK_ACCESS_ACCELERATION_STRUCTURE_WRITE_BIT_KHR, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_ACCESS_ACCELERATION_STRUCTURE_READ_BIT_KHR);
    vk.vkCmdWriteTimestamp(cb, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, S.qp, 4 + s * kTs + 2);
    // D3D11's images: from DXVK's resting layout to GENERAL for this pass and back (D3D11 work before/after is ordered by the queue)
    const VkPipelineStageFlags all = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, cs = VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT;
    // a layout transition covers every aspect of the image: depth + stencil for D24S8 / D32S8 (the game's depth buffers), the view reads depth only
    const VkImageAspectFlags dAsp = di.fmt == VK_FORMAT_D24_UNORM_S8_UINT || di.fmt == VK_FORMAT_D32_SFLOAT_S8_UINT || di.fmt == VK_FORMAT_D16_UNORM_S8_UINT
        ? (VkImageAspectFlags)(VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT) : (VkImageAspectFlags)VK_IMAGE_ASPECT_DEPTH_BIT;
    imgBarrier(cb, di.img, dAsp, di.layout, VK_IMAGE_LAYOUT_GENERAL, all, VK_ACCESS_MEMORY_WRITE_BIT, cs, VK_ACCESS_SHADER_READ_BIT);
    imgBarrier(cb, oi.img, VK_IMAGE_ASPECT_COLOR_BIT, oi.layout, VK_IMAGE_LAYOUT_GENERAL, all, VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT, cs, VK_ACCESS_SHADER_WRITE_BIT);
    if (motion) imgBarrier(cb, mi.img, VK_IMAGE_ASPECT_COLOR_BIT, mi.layout, VK_IMAGE_LAYOUT_GENERAL, all, VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT, cs, VK_ACCESS_SHADER_WRITE_BIT);
    vk.vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_COMPUTE, S.pipe);
    vk.vkCmdBindDescriptorSets(cb, VK_PIPELINE_BIND_POINT_COMPUTE, S.pl, 0, 1, &sl.set, 0, nullptr);
    PC pc{}; std::memcpy(pc.invVP, f.invViewProj, 64);
    pc.cam[0] = f.cam[0]; pc.cam[1] = f.cam[1]; pc.cam[2] = f.cam[2]; pc.cam[3] = f.camRel ? 1.f : 0.f;
    static const int kRays[2][3] = {{1, 4, 8}, {1, 1, 4}};
    const float cone = S.quality == 0 ? 1.0f : 0.99965732f;   // cos(1.5 deg): soft penumbra (the real sun is 0.27 deg; looks too hard at game scale)
    pc.sun[0] = f.sunDir[0]; pc.sun[1] = f.sunDir[1]; pc.sun[2] = f.sunDir[2]; pc.sun[3] = cone;
    pc.p[0] = kRays[S.mode == REFLECTIONS][S.quality]; pc.p[1] = (int32_t)f.frame; pc.p[2] = (int32_t)od.Width; pc.p[3] = (int32_t)od.Height;
    pc.q[0] = f.waterY; pc.q[1] = 0.05f; pc.q[2] = 2e-4f;
    static float bias[2] = {-1, -1}; if (bias[0] < 0) { bias[0] = 0.05f; bias[1] = 2e-4f; if (const char* b = std::getenv("RT_BIAS")) std::sscanf(b, "%f,%f", &bias[0], &bias[1]); }   // read once
    pc.q[1] = bias[0]; pc.q[2] = bias[1];   // "m,m per m" (game: rt_bias / rt_biasd)
    pc.q[3] = S.mode == REFLECTIONS && S.quality >= 1 ? 1.f : 0.f;
    if (S.mode == SHADOWS && motion) pc.q[3] = 3.f;   // also write the object motion (binding 5)
    static const bool dbgDist = std::getenv("RT_DEBUG") && !std::strcmp(std::getenv("RT_DEBUG"), "dist");
    if (S.mode == SHADOWS && dbgDist) pc.q[3] = 2.f;   // shader writes the blocker distance / 256 m
    vk.vkCmdPushConstants(cb, S.pl, VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof pc, &pc);
    vk.vkCmdDispatch(cb, (od.Width + 7) / 8, (od.Height + 7) / 8, 1);
    vk.vkCmdWriteTimestamp(cb, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, S.qp, 4 + s * kTs + 3);
    imgBarrier(cb, di.img, dAsp, VK_IMAGE_LAYOUT_GENERAL, di.layout, cs, 0, all, 0);
    imgBarrier(cb, oi.img, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_GENERAL, oi.layout, cs, VK_ACCESS_SHADER_WRITE_BIT, all, VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT);
    if (motion) imgBarrier(cb, mi.img, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_GENERAL, mi.layout, cs, VK_ACCESS_SHADER_WRITE_BIT, all, VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT);
    vk.vkEndCommandBuffer(cb); S.st.recCpuMs = nowMs() - tr0;
    vk.vkResetFences(S.dev, 1, &sl.fence);
    submit(cb, sl.fence); sl.pending = true; S.lastSlot = s;
    S.st.submitCpuMs = nowMs() - t0 - S.st.waitCpuMs;
    return true;
}

}  // namespace rtvk
#endif
