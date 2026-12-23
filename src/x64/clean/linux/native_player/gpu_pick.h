// gpu_pick.h (linux_p L4, 22.12.2026) - GPU choice by index for DXVK-native. The three A40s of the farm all call themselves "NVIDIA A40", so
// DXVK_FILTER_DEVICE_NAME cannot pick one. BSP_GPU_INDEX=k: the k-th Vulkan device that is no CPU renderer (and whose name holds
// DXVK_FILTER_DEVICE_NAME, when set), counted in PCI bus order (= nvidia-smi's and CUDA's numbering; the loader's own order differs on the A40
// machine), loader order where a driver has no VK_EXT_pci_bus_info; its deviceUUID goes to DXVK_FILTER_DEVICE_UUID, which DXVK 3.x honours. Call before the
// renderer makes its device. Nothing set = nothing done (DXVK's own choice). Returns false and says why on stderr when the index does not exist.
#pragma once
#include <dlfcn.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <algorithm>
#include <vector>
#include <vulkan/vulkan.h>   // Vulkan-Headers (DXVK's submodule include/vulkan/include; system headers on big)
inline bool bsp_gpu_pick(std::string* chosen = nullptr) {
    const char* want = getenv("BSP_GPU_INDEX"); if (!want || !*want || getenv("DXVK_FILTER_DEVICE_UUID")) return true;
    const int index = atoi(want); const char* name = getenv("DXVK_FILTER_DEVICE_NAME");
    void* lib = dlopen("libvulkan.so.1", RTLD_NOW | RTLD_LOCAL); if (!lib) { fprintf(stderr, "gpu_pick: no libvulkan.so.1 (%s)\n", dlerror()); return false; }
    auto gipa = (PFN_vkGetInstanceProcAddr)dlsym(lib, "vkGetInstanceProcAddr"); auto create = (PFN_vkCreateInstance)gipa(nullptr, "vkCreateInstance");
    VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO}; app.apiVersion = VK_API_VERSION_1_1; VkInstanceCreateInfo ci{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO}; ci.pApplicationInfo = &app;
    VkInstance inst = VK_NULL_HANDLE; if (!create || create(&ci, nullptr, &inst) != VK_SUCCESS) { fprintf(stderr, "gpu_pick: vkCreateInstance failed\n"); return false; }
    auto list = (PFN_vkEnumeratePhysicalDevices)gipa(inst, "vkEnumeratePhysicalDevices"); auto props2 = (PFN_vkGetPhysicalDeviceProperties2)gipa(inst, "vkGetPhysicalDeviceProperties2");
    auto destroy = (PFN_vkDestroyInstance)gipa(inst, "vkDestroyInstance");
    uint32_t n = 0; list(inst, &n, nullptr); std::vector<VkPhysicalDevice> all(n); list(inst, &n, all.data()); bool found = false;
    struct Dev { uint64_t pci; uint32_t at; std::string name; uint8_t uuid[VK_UUID_SIZE]; }; std::vector<Dev> v;
    auto exts = (PFN_vkEnumerateDeviceExtensionProperties)gipa(inst, "vkEnumerateDeviceExtensionProperties");
    for (uint32_t i = 0; i < n; ++i) {
        uint32_t en = 0; exts(all[i], nullptr, &en, nullptr); std::vector<VkExtensionProperties> e(en); exts(all[i], nullptr, &en, e.data()); bool pci = false;
        for (auto& x : e) pci |= !strcmp(x.extensionName, VK_EXT_PCI_BUS_INFO_EXTENSION_NAME);
        VkPhysicalDevicePCIBusInfoPropertiesEXT bus{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PCI_BUS_INFO_PROPERTIES_EXT}; VkPhysicalDeviceIDProperties id{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ID_PROPERTIES}; id.pNext = pci ? &bus : nullptr;
        VkPhysicalDeviceProperties2 p{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2}; p.pNext = &id; props2(all[i], &p);
        if (p.properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_CPU || (name && *name && !strstr(p.properties.deviceName, name))) continue;
        Dev d{pci ? (uint64_t)bus.pciDomain << 48 | (uint64_t)bus.pciBus << 16 | (uint64_t)bus.pciDevice << 8 | bus.pciFunction : ~0ull, i, p.properties.deviceName, {}}; memcpy(d.uuid, id.deviceUUID, VK_UUID_SIZE); v.push_back(d);
    }
    std::stable_sort(v.begin(), v.end(), [](const Dev& a, const Dev& b) { return a.pci < b.pci; }); const int k = (int)v.size();
    if (index >= 0 && index < k) {
        const Dev& d = v[index]; char hex[2 * VK_UUID_SIZE + 1]; for (int i = 0; i < VK_UUID_SIZE; ++i) snprintf(hex + 2 * i, 3, "%02x", d.uuid[i]);
        setenv("DXVK_FILTER_DEVICE_UUID", hex, 1); found = true; fprintf(stderr, "gpu_pick: BSP_GPU_INDEX=%d -> %s, pci %llx, uuid %s\n", index, d.name.c_str(), (unsigned long long)d.pci, hex);
        if (chosen) *chosen = d.name + " " + hex;
    }
    destroy(inst, nullptr); if (!found) fprintf(stderr, "gpu_pick: BSP_GPU_INDEX=%d: only %d device(s)%s%s\n", index, k, name ? " named " : "", name ? name : ""); return found;
}
