// render_vulkan.cpp - the Vulkan backend of the native Linux player (stub stage): instance, device, swapchain on the platform's window or an
// offscreen image, and per frame one copy of the CPU picture into the image (no shaders yet: big has no glslc; the r4 consumer brings them).
// libvulkan.so.1 is loaded at run time (VK_NO_PROTOTYPES), so the program also starts where no Vulkan loader is installed (then: null backend).
// NATIVE_GPU=<part of the device name> picks a device (default: the first one; lavapipe "llvmpipe" under Xvfb is fine).
// BSP_GPU_INDEX=k (L4): the k-th card in PCI order (nvidia-smi's numbers), the same rule as the DX11 renderer's (clean/linux/native_player/gpu_pick.h): the three
// A40s all have one name. DXVK_FILTER_DEVICE_UUID=<hex> picks by UUID directly.
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>
#include "native.h"
#include "gpu_pick.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>

namespace native {
namespace {
#define VK_GLOBAL(X) X(vkCreateInstance) X(vkEnumerateInstanceExtensionProperties)
#define VK_INSTANCE(X) X(vkEnumeratePhysicalDevices) X(vkGetPhysicalDeviceProperties) X(vkGetPhysicalDeviceQueueFamilyProperties) \
    X(vkGetPhysicalDeviceSurfaceSupportKHR) X(vkGetPhysicalDeviceSurfaceCapabilitiesKHR) X(vkGetPhysicalDeviceSurfaceFormatsKHR) \
    X(vkGetPhysicalDeviceMemoryProperties) X(vkCreateDevice) X(vkGetDeviceProcAddr) X(vkDestroyInstance) X(vkDestroySurfaceKHR)
#define VK_DEVICE(X) X(vkGetDeviceQueue) X(vkCreateSwapchainKHR) X(vkGetSwapchainImagesKHR) X(vkAcquireNextImageKHR) X(vkQueuePresentKHR) \
    X(vkDestroySwapchainKHR) X(vkCreateCommandPool) X(vkDestroyCommandPool) X(vkAllocateCommandBuffers) X(vkBeginCommandBuffer) X(vkEndCommandBuffer) \
    X(vkResetCommandBuffer) X(vkCmdPipelineBarrier) X(vkCmdCopyBufferToImage) X(vkCmdCopyImageToBuffer) X(vkQueueSubmit) X(vkCreateFence) \
    X(vkDestroyFence) X(vkWaitForFences) X(vkResetFences) X(vkCreateSemaphore) X(vkDestroySemaphore) X(vkCreateBuffer) X(vkDestroyBuffer) \
    X(vkGetBufferMemoryRequirements) X(vkAllocateMemory) X(vkFreeMemory) X(vkBindBufferMemory) X(vkMapMemory) X(vkCreateImage) X(vkDestroyImage) \
    X(vkGetImageMemoryRequirements) X(vkBindImageMemory) X(vkDeviceWaitIdle) X(vkDestroyDevice)
#define DECLARE(f) PFN_##f f = nullptr;
VK_GLOBAL(DECLARE) VK_INSTANCE(DECLARE) VK_DEVICE(DECLARE)
PFN_vkGetInstanceProcAddr getInstanceProc = nullptr;

struct Buffer { VkBuffer buf = VK_NULL_HANDLE; VkDeviceMemory mem = VK_NULL_HANDLE; void* map = nullptr; };

class Vulkan final : public Backend {
public:
    const char* name() const override { return "vulkan"; }
    std::string device() const override { return deviceName; }
    int width() const override { return static_cast<int>(extent.width); }
    int height() const override { return static_cast<int>(extent.height); }
    ~Vulkan() override {
        if (dev) {
            vkDeviceWaitIdle(dev);
            for (Buffer* b : {&upload, &back}) { if (b->buf) vkDestroyBuffer(dev, b->buf, nullptr); if (b->mem) vkFreeMemory(dev, b->mem, nullptr); }
            if (offscreen) vkDestroyImage(dev, offscreen, nullptr);
            if (offscreenMem) vkFreeMemory(dev, offscreenMem, nullptr);
            if (fence) vkDestroyFence(dev, fence, nullptr);
            for (VkSemaphore s : {acquired, done}) if (s) vkDestroySemaphore(dev, s, nullptr);
            if (pool) vkDestroyCommandPool(dev, pool, nullptr);
            if (chain) vkDestroySwapchainKHR(dev, chain, nullptr);
            vkDestroyDevice(dev, nullptr);
        }
        if (instance) { if (surface) vkDestroySurfaceKHR(instance, surface, nullptr); vkDestroyInstance(instance, nullptr); }
    }
    bool start(Platform& p, std::string& why) override {
        void* lib = dlopen("libvulkan.so.1", RTLD_NOW | RTLD_LOCAL);
        if (!lib) { why = std::string("no Vulkan loader (libvulkan.so.1): ") + dlerror(); return false; }
        getInstanceProc = reinterpret_cast<PFN_vkGetInstanceProcAddr>(dlsym(lib, "vkGetInstanceProcAddr"));
        if (!getInstanceProc) { why = "libvulkan.so.1 has no vkGetInstanceProcAddr"; return false; }
#define LOAD_GLOBAL(f) f = reinterpret_cast<PFN_##f>(getInstanceProc(VK_NULL_HANDLE, #f));
        VK_GLOBAL(LOAD_GLOBAL)
        const bool windowed = p.window();
        std::vector<const char*> ext = p.vulkanExtensions();
        VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO}; app.pApplicationName = "Battlestations Pacific (native)"; app.apiVersion = VK_API_VERSION_1_1;
        VkInstanceCreateInfo ici{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO}; ici.pApplicationInfo = &app;
        ici.enabledExtensionCount = static_cast<uint32_t>(ext.size()); ici.ppEnabledExtensionNames = ext.data();
        if (VkResult r = vkCreateInstance(&ici, nullptr, &instance); r != VK_SUCCESS) { why = "vkCreateInstance " + std::to_string(r); return false; }
#define LOAD_INSTANCE(f) f = reinterpret_cast<PFN_##f>(getInstanceProc(instance, #f));
        VK_INSTANCE(LOAD_INSTANCE)
        if (windowed) {
            uint64_t s = 0;
            if (!p.vulkanSurface(instance, s)) { why = "the window gives no Vulkan surface"; return false; }
            surface = reinterpret_cast<VkSurfaceKHR>(s);
        }
        uint32_t n = 0; vkEnumeratePhysicalDevices(instance, &n, nullptr);
        std::vector<VkPhysicalDevice> all(n); vkEnumeratePhysicalDevices(instance, &n, all.data());
        const char* want = std::getenv("NATIVE_GPU");
        if (!bsp_gpu_pick()) { why = "BSP_GPU_INDEX names no card"; return false; }
        const char* uuidWant = std::getenv("DXVK_FILTER_DEVICE_UUID"); auto props2 = reinterpret_cast<PFN_vkGetPhysicalDeviceProperties2>(getInstanceProc(instance, "vkGetPhysicalDeviceProperties2"));
        for (VkPhysicalDevice d : all) {
            VkPhysicalDeviceProperties pr; vkGetPhysicalDeviceProperties(d, &pr);
            std::fprintf(stderr, "native: Vulkan device %s (api %u.%u)\n", pr.deviceName, VK_API_VERSION_MAJOR(pr.apiVersion), VK_API_VERSION_MINOR(pr.apiVersion));
            if (want && !std::strstr(pr.deviceName, want)) continue;
            if (uuidWant && *uuidWant && props2) {
                VkPhysicalDeviceIDProperties id{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ID_PROPERTIES}; VkPhysicalDeviceProperties2 p2{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2}; p2.pNext = &id; props2(d, &p2);
                char hex[2 * VK_UUID_SIZE + 1]; for (int i = 0; i < VK_UUID_SIZE; ++i) std::snprintf(hex + 2 * i, 3, "%02x", id.deviceUUID[i]); if (!std::strstr(hex, uuidWant)) continue;
            }
            uint32_t qn = 0; vkGetPhysicalDeviceQueueFamilyProperties(d, &qn, nullptr);
            std::vector<VkQueueFamilyProperties> qs(qn); vkGetPhysicalDeviceQueueFamilyProperties(d, &qn, qs.data());
            for (uint32_t q = 0; q < qn && !gpu; ++q) {
                VkBool32 present = VK_TRUE;
                if (surface) vkGetPhysicalDeviceSurfaceSupportKHR(d, q, surface, &present);
                if ((qs[q].queueFlags & VK_QUEUE_GRAPHICS_BIT) && present) { gpu = d; family = q; deviceName = pr.deviceName; }
            }
            if (gpu) break;
        }
        if (!gpu) { why = n ? "no Vulkan device with a graphics queue that can show on this window" : "no Vulkan device"; return false; }
        const float priority = 1;
        VkDeviceQueueCreateInfo qci{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO}; qci.queueFamilyIndex = family; qci.queueCount = 1; qci.pQueuePriorities = &priority;
        const char* swapExt = VK_KHR_SWAPCHAIN_EXTENSION_NAME;
        VkDeviceCreateInfo dci{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO}; dci.queueCreateInfoCount = 1; dci.pQueueCreateInfos = &qci;
        dci.enabledExtensionCount = surface ? 1 : 0; dci.ppEnabledExtensionNames = &swapExt;
        if (VkResult r = vkCreateDevice(gpu, &dci, nullptr, &dev); r != VK_SUCCESS) { why = "vkCreateDevice " + std::to_string(r); return false; }
        auto getDeviceProc = vkGetDeviceProcAddr;
#define LOAD_DEVICE(f) f = reinterpret_cast<PFN_##f>(getDeviceProc(dev, #f)); if (!f) f = reinterpret_cast<PFN_##f>(getInstanceProc(instance, #f));
        VK_DEVICE(LOAD_DEVICE)
        vkGetDeviceQueue(dev, family, 0, &queue);
        vkGetPhysicalDeviceMemoryProperties(gpu, &memory);
        if (surface ? !makeChain(p, why) : !makeOffscreen(p, why)) return false;
        const VkDeviceSize bytes = VkDeviceSize(extent.width) * extent.height * 4;
        if (!makeBuffer(upload, bytes, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, why) || !makeBuffer(back, bytes, VK_BUFFER_USAGE_TRANSFER_DST_BIT, why)) return false;
        VkCommandPoolCreateInfo pci{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO}; pci.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT; pci.queueFamilyIndex = family;
        vkCreateCommandPool(dev, &pci, nullptr, &pool);
        VkCommandBufferAllocateInfo cai{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO}; cai.commandPool = pool; cai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY; cai.commandBufferCount = 1;
        vkAllocateCommandBuffers(dev, &cai, &cmd);
        VkFenceCreateInfo fci{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO}; vkCreateFence(dev, &fci, nullptr, &fence);
        VkSemaphoreCreateInfo sci{VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO}; vkCreateSemaphore(dev, &sci, nullptr, &acquired); vkCreateSemaphore(dev, &sci, nullptr, &done);
        return true;
    }
    bool frame(const Picture& pic, std::vector<uint32_t>* readBack, std::string& why) override {
        if (pic.w != width() || pic.h != height()) { why = "picture size differs from the image"; return false; }
        std::memcpy(upload.map, pic.px.data(), pic.px.size() * 4);
        if (swapRB) for (size_t i = 0, n = pic.px.size(); i < n; ++i) { uint32_t& v = static_cast<uint32_t*>(upload.map)[i]; v = (v & 0xFF00FF00u) | ((v >> 16) & 0xFF) | ((v & 0xFF) << 16); }
        uint32_t index = 0; VkImage image = offscreen;
        if (chain) {
            if (VkResult r = vkAcquireNextImageKHR(dev, chain, UINT64_MAX, acquired, VK_NULL_HANDLE, &index); r != VK_SUCCESS && r != VK_SUBOPTIMAL_KHR) { why = "vkAcquireNextImageKHR " + std::to_string(r); return false; }
            image = images[index];
        }
        const bool readable = readBack && (!chain || chainReadable);
        vkResetCommandBuffer(cmd, 0);
        VkCommandBufferBeginInfo bi{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO}; bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        vkBeginCommandBuffer(cmd, &bi);
        barrier(image, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 0, VK_ACCESS_TRANSFER_WRITE_BIT);
        VkBufferImageCopy region{}; region.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}; region.imageExtent = {extent.width, extent.height, 1};
        vkCmdCopyBufferToImage(cmd, upload.buf, image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);
        VkImageLayout now = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
        if (readable) {
            barrier(image, now, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_TRANSFER_READ_BIT); now = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
            vkCmdCopyImageToBuffer(cmd, image, now, back.buf, 1, &region);
        }
        if (chain) barrier(image, now, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, VK_ACCESS_TRANSFER_WRITE_BIT | VK_ACCESS_TRANSFER_READ_BIT, 0);
        vkEndCommandBuffer(cmd);
        const VkPipelineStageFlags waitStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
        VkSubmitInfo si{VK_STRUCTURE_TYPE_SUBMIT_INFO}; si.commandBufferCount = 1; si.pCommandBuffers = &cmd;
        if (chain) { si.waitSemaphoreCount = 1; si.pWaitSemaphores = &acquired; si.pWaitDstStageMask = &waitStage; si.signalSemaphoreCount = 1; si.pSignalSemaphores = &done; }
        vkResetFences(dev, 1, &fence);
        if (VkResult r = vkQueueSubmit(queue, 1, &si, fence); r != VK_SUCCESS) { why = "vkQueueSubmit " + std::to_string(r); return false; }
        if (chain) {
            VkPresentInfoKHR pi{VK_STRUCTURE_TYPE_PRESENT_INFO_KHR}; pi.waitSemaphoreCount = 1; pi.pWaitSemaphores = &done; pi.swapchainCount = 1; pi.pSwapchains = &chain; pi.pImageIndices = &index;
            if (VkResult r = vkQueuePresentKHR(queue, &pi); r != VK_SUCCESS && r != VK_SUBOPTIMAL_KHR) { why = "vkQueuePresentKHR " + std::to_string(r); return false; }
        }
        vkWaitForFences(dev, 1, &fence, VK_TRUE, UINT64_MAX);
        if (readBack) {
            readBack->resize(pic.px.size());
            if (!readable) { why = "the swapchain images cannot be read back on this device"; readBack->clear(); return true; }
            std::memcpy(readBack->data(), back.map, pic.px.size() * 4);
            if (swapRB) for (uint32_t& v : *readBack) v = (v & 0xFF00FF00u) | ((v >> 16) & 0xFF) | ((v & 0xFF) << 16);
        }
        return true;
    }

private:
    VkInstance instance = VK_NULL_HANDLE; VkSurfaceKHR surface = VK_NULL_HANDLE; VkPhysicalDevice gpu = VK_NULL_HANDLE; VkDevice dev = VK_NULL_HANDLE;
    VkQueue queue = VK_NULL_HANDLE; uint32_t family = 0; std::string deviceName; VkPhysicalDeviceMemoryProperties memory{};
    VkSwapchainKHR chain = VK_NULL_HANDLE; std::vector<VkImage> images; bool chainReadable = false, swapRB = false; VkExtent2D extent{};
    VkImage offscreen = VK_NULL_HANDLE; VkDeviceMemory offscreenMem = VK_NULL_HANDLE;
    Buffer upload, back; VkCommandPool pool = VK_NULL_HANDLE; VkCommandBuffer cmd = VK_NULL_HANDLE; VkFence fence = VK_NULL_HANDLE;
    VkSemaphore acquired = VK_NULL_HANDLE, done = VK_NULL_HANDLE;

    int memoryType(uint32_t bits, VkMemoryPropertyFlags want) const {
        for (uint32_t i = 0; i < memory.memoryTypeCount; ++i) if ((bits & (1u << i)) && (memory.memoryTypes[i].propertyFlags & want) == want) return static_cast<int>(i);
        return -1;
    }
    bool makeBuffer(Buffer& b, VkDeviceSize bytes, VkBufferUsageFlags usage, std::string& why) {
        VkBufferCreateInfo ci{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO}; ci.size = bytes; ci.usage = usage; ci.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        if (vkCreateBuffer(dev, &ci, nullptr, &b.buf) != VK_SUCCESS) { why = "vkCreateBuffer"; return false; }
        VkMemoryRequirements mr; vkGetBufferMemoryRequirements(dev, b.buf, &mr);
        const int type = memoryType(mr.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
        if (type < 0) { why = "no host-visible memory"; return false; }
        VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO}; ai.allocationSize = mr.size; ai.memoryTypeIndex = static_cast<uint32_t>(type);
        if (vkAllocateMemory(dev, &ai, nullptr, &b.mem) != VK_SUCCESS) { why = "vkAllocateMemory (buffer)"; return false; }
        vkBindBufferMemory(dev, b.buf, b.mem, 0);
        return vkMapMemory(dev, b.mem, 0, bytes, 0, &b.map) == VK_SUCCESS || (why = "vkMapMemory", false);
    }
    bool makeChain(Platform& p, std::string& why) {
        VkSurfaceCapabilitiesKHR caps; vkGetPhysicalDeviceSurfaceCapabilitiesKHR(gpu, surface, &caps);
        uint32_t n = 0; vkGetPhysicalDeviceSurfaceFormatsKHR(gpu, surface, &n, nullptr);
        std::vector<VkSurfaceFormatKHR> formats(n); vkGetPhysicalDeviceSurfaceFormatsKHR(gpu, surface, &n, formats.data());
        VkSurfaceFormatKHR pick{VK_FORMAT_UNDEFINED, VK_COLOR_SPACE_SRGB_NONLINEAR_KHR};
        for (const VkSurfaceFormatKHR& f : formats) if (f.format == VK_FORMAT_B8G8R8A8_UNORM || f.format == VK_FORMAT_B8G8R8A8_SRGB) { pick = f; break; }
        if (pick.format == VK_FORMAT_UNDEFINED) for (const VkSurfaceFormatKHR& f : formats) if (f.format == VK_FORMAT_R8G8B8A8_UNORM || f.format == VK_FORMAT_R8G8B8A8_SRGB) { pick = f; swapRB = true; break; }
        if (pick.format == VK_FORMAT_UNDEFINED) { why = "the surface offers no 8-bit BGRA/RGBA format"; return false; }
        int w, h; p.size(w, h);
        extent = caps.currentExtent.width != UINT32_MAX ? caps.currentExtent : VkExtent2D{static_cast<uint32_t>(w), static_cast<uint32_t>(h)};
        if (!(caps.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_DST_BIT)) { why = "swapchain images cannot be copied into"; return false; }
        chainReadable = (caps.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_SRC_BIT) != 0;
        VkSwapchainCreateInfoKHR ci{VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR};
        ci.surface = surface; ci.minImageCount = std::max(2u, caps.minImageCount); if (caps.maxImageCount && ci.minImageCount > caps.maxImageCount) ci.minImageCount = caps.maxImageCount;
        ci.imageFormat = pick.format; ci.imageColorSpace = pick.colorSpace; ci.imageExtent = extent; ci.imageArrayLayers = 1;
        ci.imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | (chainReadable ? VK_IMAGE_USAGE_TRANSFER_SRC_BIT : 0);
        ci.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE; ci.preTransform = caps.currentTransform; ci.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
        if (!(caps.supportedCompositeAlpha & ci.compositeAlpha)) ci.compositeAlpha = static_cast<VkCompositeAlphaFlagBitsKHR>(caps.supportedCompositeAlpha & -caps.supportedCompositeAlpha);
        ci.presentMode = VK_PRESENT_MODE_FIFO_KHR; ci.clipped = VK_TRUE;
        if (VkResult r = vkCreateSwapchainKHR(dev, &ci, nullptr, &chain); r != VK_SUCCESS) { why = "vkCreateSwapchainKHR " + std::to_string(r); return false; }
        vkGetSwapchainImagesKHR(dev, chain, &n, nullptr); images.resize(n); vkGetSwapchainImagesKHR(dev, chain, &n, images.data());
        std::fprintf(stderr, "native: swapchain %ux%u, %u images, format %d%s\n", extent.width, extent.height, n, pick.format, chainReadable ? ", readable" : "");
        return true;
    }
    bool makeOffscreen(Platform& p, std::string& why) {
        int w, h; p.size(w, h); extent = {static_cast<uint32_t>(w), static_cast<uint32_t>(h)};
        VkImageCreateInfo ci{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO}; ci.imageType = VK_IMAGE_TYPE_2D; ci.format = VK_FORMAT_B8G8R8A8_UNORM; ci.extent = {extent.width, extent.height, 1};
        ci.mipLevels = 1; ci.arrayLayers = 1; ci.samples = VK_SAMPLE_COUNT_1_BIT; ci.tiling = VK_IMAGE_TILING_OPTIMAL;
        ci.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT; ci.sharingMode = VK_SHARING_MODE_EXCLUSIVE; ci.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        if (vkCreateImage(dev, &ci, nullptr, &offscreen) != VK_SUCCESS) { why = "vkCreateImage (offscreen)"; return false; }
        VkMemoryRequirements mr; vkGetImageMemoryRequirements(dev, offscreen, &mr);
        int type = memoryType(mr.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT); if (type < 0) type = memoryType(mr.memoryTypeBits, 0);
        VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO}; ai.allocationSize = mr.size; ai.memoryTypeIndex = static_cast<uint32_t>(type);
        if (vkAllocateMemory(dev, &ai, nullptr, &offscreenMem) != VK_SUCCESS) { why = "vkAllocateMemory (offscreen)"; return false; }
        vkBindImageMemory(dev, offscreen, offscreenMem, 0);
        std::fprintf(stderr, "native: offscreen image %ux%u (no window)\n", extent.width, extent.height);
        return true;
    }
    void barrier(VkImage image, VkImageLayout from, VkImageLayout to, VkAccessFlags src, VkAccessFlags dst) {
        VkImageMemoryBarrier b{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER}; b.oldLayout = from; b.newLayout = to; b.srcAccessMask = src; b.dstAccessMask = dst;
        b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED; b.image = image; b.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
        vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TRANSFER_BIT | VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT | VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, 0, 0, nullptr, 0, nullptr, 1, &b);
    }
};
}  // namespace
Backend* makeVulkan() { return new Vulkan; }
}  // namespace native
