// vk_probe.cpp - plan L1: where a Vulkan driver maps memory below 4 GB, and whether it still starts after the guest's memory is reserved.
// Built on big by boot.mk (vk_probe, and vk_probe_a40 for a40's glibc 2.35); run by vk_run.sh on the A40 (nice 19) and on big (lavapipe).
//   ./vk_probe map      no guest memory: lists every mapping below 4 GB that appears while Vulkan starts (instance, device, 64 MB device
//                       memory, 64 MB host memory mapped), i.e. what the driver takes. Line "VK MAP: n regions below 4 GB ..."
//   ./vk_probe after    the guest's memory first (runtime/mem.cpp: gpages, with the driver hole of clean/linux/boot/inc/windows.h), then the
//                       same Vulkan start: must succeed, no driver mapping inside a guest block, guest blocks keep their bytes. "VK PASS" / "VK FAIL: ..."
//   ./vk_probe before   Vulkan first, then the guest's reservation: the driver's regions keep their rights, no guest block on them, the
//                       driver still allocates and maps. BOOT_RT_PLANT=blind ./vk_probe before --expect-fail: a reservation blind to them -> CAUGHT
//   (BOOT_RT_PLANT=nohole after: measured 22.12 on the A40, the NVIDIA driver starts anyway; its MAP_32BIT tries then land above 4 GB)
// env: NATIVE_GPU=<part of the device name> (default: the first device), G64_DRIVER_HOLE=<start hex>:<MB> (default in windows.h).
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>
#include "../../../runtime/guest.h"
#include <windows.h>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <string>
#include <vector>

namespace x32 {
__declspec(thread) u32 g_fs = 0;
void glog(const char* fmt, ...) { va_list a; va_start(a, fmt); std::printf("log: "); std::vprintf(fmt, a); std::printf("\n"); va_end(a); std::fflush(stdout); }
[[noreturn]] void gstop(Cpu*, const char* fmt, ...) { va_list a; va_start(a, fmt); std::printf("STOP: "); std::vprintf(fmt, a); std::printf("\nVK FAIL: the runtime stopped\n"); va_end(a); std::fflush(stdout); std::_Exit(1); }
Cpu* cur() { return nullptr; }
}
using namespace x32;

namespace {
struct Region { unsigned long lo, hi; std::string perms, name; };
std::vector<Region> low4g() {
    std::vector<Region> r;
    if (FILE* f = std::fopen("/proc/self/maps", "r")) {
        char line[600];
        while (std::fgets(line, sizeof line, f)) {
            unsigned long lo, hi; char perms[8] = ""; int at = 0;
            if (std::sscanf(line, "%lx-%lx %7s %*s %*s %*s%n", &lo, &hi, perms, &at) < 3 || lo >= 0x100000000ul) continue;
            std::string name = line + at; while (!name.empty() && (name.back() == '\n' || name.front() == ' ')) { if (name.back() == '\n') name.pop_back(); else name.erase(0, 1); }
            r.push_back({lo, hi, perms, name});
        }
        std::fclose(f);
    }
    return r;
}
std::vector<Region> added(const std::vector<Region>& before, const std::vector<Region>& after) {
    std::vector<Region> out;
    for (const Region& a : after) {
        bool old = false; for (const Region& b : before) if (a.lo >= b.lo && a.hi <= b.hi && a.perms == b.perms) { old = true; break; }
        if (!old) out.push_back(a);
    }
    return out;
}

PFN_vkGetInstanceProcAddr gip = nullptr;
VkDevice gDev = VK_NULL_HANDLE; PFN_vkAllocateMemory gAlloc = nullptr; PFN_vkMapMemory gMap = nullptr; uint32_t gHostType = ~0u;
template <class F> F inst(VkInstance i, const char* n) { return reinterpret_cast<F>(gip(i, n)); }

// Vulkan as the renderer starts it, plus memory: returns "" or why it failed
std::string vulkanStart(std::string& device) {
    void* lib = dlopen("libvulkan.so.1", RTLD_NOW | RTLD_LOCAL);
    if (!lib) return std::string("no libvulkan.so.1: ") + dlerror();
    gip = reinterpret_cast<PFN_vkGetInstanceProcAddr>(dlsym(lib, "vkGetInstanceProcAddr"));
    if (!gip) return "no vkGetInstanceProcAddr";
    VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO}; app.pApplicationName = "bsp vk_probe"; app.apiVersion = VK_API_VERSION_1_1;
    VkInstanceCreateInfo ici{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO}; ici.pApplicationInfo = &app;
    VkInstance instance = VK_NULL_HANDLE;
    if (VkResult r = inst<PFN_vkCreateInstance>(nullptr, "vkCreateInstance")(&ici, nullptr, &instance); r != VK_SUCCESS) return "vkCreateInstance " + std::to_string(r);
    uint32_t n = 0; auto enumerate = inst<PFN_vkEnumeratePhysicalDevices>(instance, "vkEnumeratePhysicalDevices"); enumerate(instance, &n, nullptr);
    std::vector<VkPhysicalDevice> pds(n); if (n) enumerate(instance, &n, pds.data());
    const char* want = std::getenv("NATIVE_GPU"); VkPhysicalDevice pd = VK_NULL_HANDLE;
    auto props = inst<PFN_vkGetPhysicalDeviceProperties>(instance, "vkGetPhysicalDeviceProperties");
    for (VkPhysicalDevice p : pds) { VkPhysicalDeviceProperties pr; props(p, &pr); if (!want || !*want || std::strstr(pr.deviceName, want)) { pd = p; device = pr.deviceName; break; } }
    if (!pd) return "no device" + std::string(want ? std::string(" named ") + want : "");
    uint32_t qn = 0; auto qprops = inst<PFN_vkGetPhysicalDeviceQueueFamilyProperties>(instance, "vkGetPhysicalDeviceQueueFamilyProperties"); qprops(pd, &qn, nullptr);
    std::vector<VkQueueFamilyProperties> qs(qn); qprops(pd, &qn, qs.data()); uint32_t qf = 0; while (qf < qn && !(qs[qf].queueFlags & VK_QUEUE_GRAPHICS_BIT)) ++qf;
    if (qf == qn) return "no graphics queue";
    const float prio = 1; VkDeviceQueueCreateInfo qci{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO}; qci.queueFamilyIndex = qf; qci.queueCount = 1; qci.pQueuePriorities = &prio;
    VkDeviceCreateInfo dci{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO}; dci.queueCreateInfoCount = 1; dci.pQueueCreateInfos = &qci;
    VkDevice dev = VK_NULL_HANDLE;
    if (VkResult r = inst<PFN_vkCreateDevice>(instance, "vkCreateDevice")(pd, &dci, nullptr, &dev); r != VK_SUCCESS) return "vkCreateDevice " + std::to_string(r);
    auto gdp = inst<PFN_vkGetDeviceProcAddr>(instance, "vkGetDeviceProcAddr");
    auto alloc = reinterpret_cast<PFN_vkAllocateMemory>(gdp(dev, "vkAllocateMemory")); auto map = reinterpret_cast<PFN_vkMapMemory>(gdp(dev, "vkMapMemory"));
    VkPhysicalDeviceMemoryProperties mp; inst<PFN_vkGetPhysicalDeviceMemoryProperties>(instance, "vkGetPhysicalDeviceMemoryProperties")(pd, &mp);
    int allocated = 0;
    for (VkMemoryPropertyFlags want2 : {VkMemoryPropertyFlags(VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT), VkMemoryPropertyFlags(VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)}) {
        uint32_t t = 0; while (t < mp.memoryTypeCount && (mp.memoryTypes[t].propertyFlags & want2) != want2) ++t;
        if (t == mp.memoryTypeCount) continue;
        VkMemoryAllocateInfo mai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO}; mai.allocationSize = 64ull << 20; mai.memoryTypeIndex = t;
        VkDeviceMemory mem = VK_NULL_HANDLE;
        if (VkResult r = alloc(dev, &mai, nullptr, &mem); r != VK_SUCCESS) return "vkAllocateMemory " + std::to_string(r);
        if (want2 & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) { gHostType = t; void* p = nullptr; if (VkResult r = map(dev, mem, 0, VK_WHOLE_SIZE, 0, &p); r != VK_SUCCESS) return "vkMapMemory " + std::to_string(r); std::memset(p, 0x33, 64 << 20); }
        ++allocated;
    }
    if (allocated < 2) return "fewer than 2 memory types usable";
    gDev = dev; gAlloc = alloc; gMap = map;
    return "";                                                           // instance and device stay alive until the process ends, as in the game
}
// the driver at work once more (64 MB of host memory, mapped and written): after the guest's reservation in mode "before"
std::string vulkanMore() {
    if (!gDev) return "no device";
    VkMemoryAllocateInfo mai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO}; mai.allocationSize = 64ull << 20; mai.memoryTypeIndex = gHostType;
    VkDeviceMemory mem = VK_NULL_HANDLE; void* p = nullptr;
    if (VkResult r = gAlloc(gDev, &mai, nullptr, &mem); r != VK_SUCCESS) return "vkAllocateMemory " + std::to_string(r);
    if (VkResult r = gMap(gDev, mem, 0, VK_WHOLE_SIZE, 0, &p); r != VK_SUCCESS) return "vkMapMemory " + std::to_string(r);
    std::memset(p, 0x44, 64 << 20); return "";
}
void print(const char* what, const std::vector<Region>& rs) {
    unsigned long total = 0; for (const Region& r : rs) total += r.hi - r.lo;
    std::printf("%s: %zu regions below 4 GB, %lu KB\n", what, rs.size(), total >> 10);
    for (const Region& r : rs) std::printf("  %08lX-%08lX %6lu KB %s %s\n", r.lo, r.hi, (r.hi - r.lo) >> 10, r.perms.c_str(), r.name.c_str());
}
}

int main(int argc, char** argv) {
    std::setvbuf(stdout, nullptr, _IOLBF, 0);
    const std::string mode = argc > 1 ? argv[1] : "map"; bool expectFail = false;
    for (int i = 2; i < argc; ++i) if (!std::strcmp(argv[i], "--expect-fail")) expectFail = true;
    std::vector<std::pair<u32, u32>> blocks;
    if (mode == "after") {                                               // the guest first: as the boot does before any library loads
        for (int i = 0; i < 64; ++i) { const u32 b = gpages(0x400000); if (!b) break; for (u32 k = 0; k < 0x400000; k += 4096) m32(b + k) = b + k; blocks.push_back({b, 0x400000}); }
        gpages_report();
    }
    const auto before = low4g(); std::string device;
    const std::string why = vulkanStart(device);
    const auto news = added(before, low4g());
    if (mode == "before") {                                              // the driver first (as the NVIDIA fault of N2), then the guest's reservation
        print(("VK MAP (before, " + (device.empty() ? "no device" : device) + ")").c_str(), news);
        std::vector<std::string> bad; if (!why.empty()) bad.push_back("Vulkan did not start: " + why);
        const u32 b = gpages(0x400000); gpages_report(); if (!b) bad.push_back("no guest block after the driver");
        const auto now = low4g();
        for (const Region& r : news) {                                    // each driver region must still be there with its rights (a reservation over it makes it ---p)
            bool same = false; for (const Region& q : now) if (r.lo >= q.lo && r.hi <= q.hi && r.perms == q.perms) { same = true; break; }
            if (!same) { char t[160]; std::snprintf(t, sizeof t, "driver mapping %08lX-%08lX (%s) changed by the guest's reservation", r.lo, r.hi, r.perms.c_str()); bad.push_back(t); }
            if (b && r.lo < b + 0x400000ul && b < r.hi) { char t[160]; std::snprintf(t, sizeof t, "guest block %08X on driver mapping %08lX", b, r.lo); bad.push_back(t); }
        }
        if (bad.empty()) if (const std::string w = vulkanMore(); !w.empty()) bad.push_back("the driver failed after the guest's reservation: " + w);
        for (const std::string& t : bad) std::printf("  FAIL %s\n", t.c_str());
        if (expectFail) { std::printf(bad.empty() ? "VK PLANT MISSED\n" : "VK PLANT CAUGHT\n"); return bad.empty() ? 1 : 0; }
        if (!bad.empty()) { std::printf("VK FAIL: %s\n", bad[0].c_str()); return 1; }
        std::printf("VK PASS (before): %s kept its %zu regions below 4 GB through the guest's reservation and still allocates\n", device.c_str(), news.size());
        return 0;
    }
    print(("VK MAP (" + mode + ", " + (device.empty() ? "no device" : device) + ")").c_str(), news);
    if (mode == "map") { std::printf(why.empty() ? "VK MAP done\n" : "VK MAP: Vulkan did not start: %s\n", why.c_str()); return why.empty() ? 0 : 1; }
    std::vector<std::string> bad;
    if (!why.empty()) bad.push_back("Vulkan did not start after the guest memory: " + why);
    for (auto& [b, n] : blocks) {
        for (const Region& r : news) if (r.lo < b + n && b < r.hi) { char t[160]; std::snprintf(t, sizeof t, "driver mapping %08lX-%08lX on guest block %08X", r.lo, r.hi, b); bad.push_back(t); }
        bool kept = true; for (u32 k = 0; k < n; k += 4096) if (m32(b + k) != b + k) { kept = false; break; }
        if (!kept) { char t[80]; std::snprintf(t, sizeof t, "guest block %08X lost its bytes", b); bad.push_back(t); }
    }
    for (const std::string& s : bad) std::printf("  FAIL %s\n", s.c_str());
    if (expectFail) { std::printf(bad.empty() ? "VK PLANT MISSED\n" : "VK PLANT CAUGHT\n"); return bad.empty() ? 1 : 0; }
    if (!bad.empty()) { std::printf("VK FAIL: %s\n", bad[0].c_str()); return 1; }
    std::printf("VK PASS: %s started after %zu MB of guest memory\n", device.c_str(), blocks.size() * 4);
    return 0;
}
