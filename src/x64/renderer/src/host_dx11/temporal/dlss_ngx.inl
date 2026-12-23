// temporal/dlss_ngx.inl: NVIDIA DLSS Super Resolution through NGX, built only with -DBSP_DLSS (the NVIDIA DLSS SDK stays outside git:
// main PC E:\BSP_cold\thirdparty\dlss, a40 ~/bsp_farm/thirdparty/dlss, big / pctest ~/bsp_ci/thirdparty/dlss). Included at file scope from
// bsp_r4host_temporal.inl. Uses only the SDK's public API (NVSDK_NGX_*), the way its programming guide shows.
//   Windows: NGX D3D11 on the renderer's device (NVSDK_NGX_D3D11_*; nvsdk_ngx_s.lib through BSP_DLSS_LIB, nvngx_dlss.dll beside the program).
//   Linux  : NGX is Vulkan only. DXVK-native's interop (IDXGIVkInteropDevice / IDXGIVkInteropSurface, dxvk src/dxgi/dxgi_interfaces.h) gives
//            DXVK's VkInstance / VkDevice / queue and the VkImage of each D3D11 texture; NGX records into our command buffer, submitted on DXVK's
//            queue under its lock. DXVK-native drops VK_NVX_binary_import / VK_NVX_image_view_handle unless DXVK_NATIVE_NVX=1 (our DXVK patch,
//            dxvk_device_info.cpp); without them NGX init fails and the probe says so. libnvsdk_ngx.a is merged into r4core.o (ld -r).
// Inputs as FSR2: colour (render size, LDR), depth (render area = top left), our vectors (uv: x render size = pixels), jitter in render px.
#if defined(BSP_DLSS)
#if defined(_MSC_VER)
#include <nvsdk_ngx.h>
#include <nvsdk_ngx_helpers.h>
#include <nvsdk_ngx_helpers_d3d.h>
#if defined(BSP_DLSS_LIB)
#pragma comment(lib, BSP_DLSS_LIB)
#endif
#else
#include <dlfcn.h>
#include <vulkan/vulkan.h>
#include <nvsdk_ngx_vk.h>
#include <nvsdk_ngx_helpers_vk.h>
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
__CRT_UUID_DECL(IDXGIVkInteropDevice, 0xe2ef5fa5, 0xdc21, 0x4af7, 0x90, 0xc4, 0xf6, 0x7e, 0xf6, 0xa0, 0x93, 0x23);
__CRT_UUID_DECL(IDXGIVkInteropSurface, 0x5546cf8c, 0x77e7, 0x4341, 0xb0, 0x5d, 0x8d, 0x4d, 0x50, 0x00, 0xe7, 0x7d);
#endif

namespace dlssngx {
static const char* kProjectId = "6d0a3c5e-4f1b-4b8e-9a2d-5b9f64aa2212";   // NGX project id of a custom engine (any stable GUID-like text)
static NVSDK_NGX_PerfQuality_Value perfOf(int q) {
    switch (q) { case 0: return NVSDK_NGX_PerfQuality_Value_DLAA; case 1: return NVSDK_NGX_PerfQuality_Value_MaxQuality; case 2: return NVSDK_NGX_PerfQuality_Value_Balanced;
                 case 3: return NVSDK_NGX_PerfQuality_Value_MaxPerf; default: return NVSDK_NGX_PerfQuality_Value_UltraPerformance; }
}
static std::string hex(NVSDK_NGX_Result r) { char b[24]; snprintf(b, sizeof b, "0x%08x", (unsigned)r); return b; }

struct Dlss {
    bool inited = false, failed = false; std::string why;
    NVSDK_NGX_Parameter* caps = nullptr; NVSDK_NGX_Handle* feature = nullptr; uint32_t rw = 0, rh = 0, dw = 0, dh = 0; int quality = -1;
    ComPtr<ID3D11Texture2D> out; ComPtr<ID3D11ShaderResourceView> outSrv; bool fresh = false; uint64_t evals = 0;
    std::wstring dataPath, featurePath;
#if !defined(_MSC_VER)
    ComPtr<IDXGIVkInteropDevice> interop; VkInstance inst = VK_NULL_HANDLE; VkPhysicalDevice pd = VK_NULL_HANDLE; VkDevice vd = VK_NULL_HANDLE; VkQueue queue = VK_NULL_HANDLE; uint32_t family = 0;
    PFN_vkGetInstanceProcAddr gipa = nullptr; PFN_vkGetDeviceProcAddr gdpa = nullptr;
    PFN_vkCreateCommandPool CreateCommandPool = nullptr; PFN_vkAllocateCommandBuffers AllocateCommandBuffers = nullptr; PFN_vkBeginCommandBuffer BeginCommandBuffer = nullptr;
    PFN_vkEndCommandBuffer EndCommandBuffer = nullptr; PFN_vkResetCommandBuffer ResetCommandBuffer = nullptr; PFN_vkQueueSubmit QueueSubmit = nullptr;
    PFN_vkCreateFence CreateFence = nullptr; PFN_vkWaitForFences WaitForFences = nullptr; PFN_vkResetFences ResetFences = nullptr;
    PFN_vkCreateImageView CreateImageView = nullptr; PFN_vkDestroyImageView DestroyImageView = nullptr; PFN_vkCmdPipelineBarrier CmdPipelineBarrier = nullptr;
    PFN_vkCreateQueryPool CreateQueryPool = nullptr; PFN_vkCmdResetQueryPool CmdResetQueryPool = nullptr; PFN_vkCmdWriteTimestamp CmdWriteTimestamp = nullptr; PFN_vkGetQueryPoolResults GetQueryPoolResults = nullptr;
    VkQueryPool qp = VK_NULL_HANDLE; float tsPeriod = 0; bool stamped[3] = {}; double gpuMs = 0; uint64_t gpuN = 0;
    VkCommandPool pool = VK_NULL_HANDLE; VkCommandBuffer cmd[3] = {}; VkFence fence[3] = {}; bool pending[3] = {}; uint32_t slot = 0;
    struct View { VkImage img; VkFormat fmt; VkImageView view; };
    std::vector<View> views;
#endif

    // ---- start: NGX on this device, DLSS available? (probe time, both systems)
    bool init(ID3D11Device* dev, const std::wstring& data, const std::wstring& feat) {
        if (inited || failed) return inited;
        dataPath = data; featurePath = feat;
        const wchar_t* paths[1] = {featurePath.c_str()};
        NVSDK_NGX_FeatureCommonInfo fi{}; fi.PathListInfo.Path = featurePath.empty() ? nullptr : paths; fi.PathListInfo.Length = featurePath.empty() ? 0 : 1;
        NVSDK_NGX_Result r;
#if defined(_MSC_VER)
        r = NVSDK_NGX_D3D11_Init_with_ProjectID(kProjectId, NVSDK_NGX_ENGINE_TYPE_CUSTOM, "1.0", dataPath.c_str(), dev, &fi);
        if (NVSDK_NGX_FAILED(r)) return fail("NVSDK_NGX_D3D11_Init " + hex(r));
        r = NVSDK_NGX_D3D11_GetCapabilityParameters(&caps);
#else
        if (FAILED(dev->QueryInterface(__uuidof(IDXGIVkInteropDevice), (void**)interop.GetAddressOf())) || !interop) return fail("DXVK interop interface not found");
        interop->GetVulkanHandles(&inst, &pd, &vd); interop->GetSubmissionQueue(&queue, &family);
        void* vk = dlopen("libvulkan.so.1", RTLD_NOW | RTLD_LOCAL); if (!vk) return fail("libvulkan.so.1 not loaded");
        gipa = (PFN_vkGetInstanceProcAddr)dlsym(vk, "vkGetInstanceProcAddr"); if (!gipa) return fail("vkGetInstanceProcAddr");
        gdpa = (PFN_vkGetDeviceProcAddr)gipa(inst, "vkGetDeviceProcAddr"); if (!gdpa) return fail("vkGetDeviceProcAddr");
#define BSP_VKD(n) n = (PFN_vk##n)gdpa(vd, "vk" #n); if (!n) return fail("vk" #n);
        BSP_VKD(CreateCommandPool) BSP_VKD(AllocateCommandBuffers) BSP_VKD(BeginCommandBuffer) BSP_VKD(EndCommandBuffer) BSP_VKD(ResetCommandBuffer) BSP_VKD(QueueSubmit)
        BSP_VKD(CreateFence) BSP_VKD(WaitForFences) BSP_VKD(ResetFences) BSP_VKD(CreateImageView) BSP_VKD(DestroyImageView) BSP_VKD(CmdPipelineBarrier)
        BSP_VKD(CreateQueryPool) BSP_VKD(CmdResetQueryPool) BSP_VKD(CmdWriteTimestamp) BSP_VKD(GetQueryPoolResults)
#undef BSP_VKD
        if (auto props = (PFN_vkGetPhysicalDeviceProperties)gipa(inst, "vkGetPhysicalDeviceProperties")) { VkPhysicalDeviceProperties pp; props(pd, &pp); tsPeriod = pp.limits.timestampPeriod; }
        { VkQueryPoolCreateInfo qc{VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO, nullptr, 0, VK_QUERY_TYPE_TIMESTAMP, 6, 0}; if (CreateQueryPool(vd, &qc, nullptr, &qp) != VK_SUCCESS) qp = VK_NULL_HANDLE; }   // DLSS GPU time (ours, not DXVK's)
        VkCommandPoolCreateInfo pc{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO, nullptr, VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT, family};
        if (CreateCommandPool(vd, &pc, nullptr, &pool) != VK_SUCCESS) return fail("vkCreateCommandPool");
        VkCommandBufferAllocateInfo ca{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, nullptr, pool, VK_COMMAND_BUFFER_LEVEL_PRIMARY, 3};
        if (AllocateCommandBuffers(vd, &ca, cmd) != VK_SUCCESS) return fail("vkAllocateCommandBuffers");
        for (auto& f : fence) { VkFenceCreateInfo fc{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO, nullptr, 0}; if (CreateFence(vd, &fc, nullptr, &f) != VK_SUCCESS) return fail("vkCreateFence"); }
        r = NVSDK_NGX_VULKAN_Init_with_ProjectID(kProjectId, NVSDK_NGX_ENGINE_TYPE_CUSTOM, "1.0", dataPath.c_str(), inst, pd, vd, gipa, gdpa, &fi);
        if (NVSDK_NGX_FAILED(r)) return fail("NVSDK_NGX_VULKAN_Init " + hex(r) + " (DXVK without VK_NVX_*? needs DXVK_NATIVE_NVX=1 and the patched DXVK)");
        r = NVSDK_NGX_VULKAN_GetCapabilityParameters(&caps);
#endif
        if (NVSDK_NGX_FAILED(r) || !caps) return fail("GetCapabilityParameters " + hex(r));
        int avail = 0, needDriver = 0, initRes = 0;
        NVSDK_NGX_Parameter_GetI(caps, NVSDK_NGX_Parameter_SuperSampling_NeedsUpdatedDriver, &needDriver);
        NVSDK_NGX_Parameter_GetI(caps, NVSDK_NGX_Parameter_SuperSampling_Available, &avail);
        NVSDK_NGX_Parameter_GetI(caps, NVSDK_NGX_Parameter_SuperSampling_FeatureInitResult, &initRes);
        if (needDriver) return fail("NGX: the driver is too old for DLSS");
        if (!avail) return fail("NGX: DLSS not available (feature init " + hex((NVSDK_NGX_Result)initRes) + "; nvngx_dlss runtime found?)");
        inited = true; return true;
    }
    bool fail(const std::string& w) { why = w; failed = true; return false; }

#if !defined(_MSC_VER)
    VkCommandBuffer begin() {
        slot = (slot + 1) % 3;
        if (pending[slot]) { WaitForFences(vd, 1, &fence[slot], VK_TRUE, UINT64_MAX); ResetFences(vd, 1, &fence[slot]); pending[slot] = false; }
        if (stamped[slot] && qp && tsPeriod > 0) { uint64_t t[2];
            if (GetQueryPoolResults(vd, qp, slot * 2, 2, sizeof t, t, 8, VK_QUERY_RESULT_64_BIT) == VK_SUCCESS && t[1] > t[0]) { gpuMs += double(t[1] - t[0]) * tsPeriod * 1e-6; gpuN++; } }
        stamped[slot] = false;
        ResetCommandBuffer(cmd[slot], 0);
        VkCommandBufferBeginInfo bi{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO, nullptr, VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT, nullptr};
        BeginCommandBuffer(cmd[slot], &bi); barrier(cmd[slot]);
        if (qp) { CmdResetQueryPool(cmd[slot], qp, slot * 2, 2); CmdWriteTimestamp(cmd[slot], VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, qp, slot * 2); }
        return cmd[slot];
    }
    void barrier(VkCommandBuffer c) {   // everything before (DXVK's work on the same queue) / after (DXVK's next work) sees our writes
        VkMemoryBarrier m{VK_STRUCTURE_TYPE_MEMORY_BARRIER, nullptr, VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT, VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT};
        CmdPipelineBarrier(c, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0, 1, &m, 0, nullptr, 0, nullptr);
    }
    bool submit(VkCommandBuffer c) {
        if (qp) { CmdWriteTimestamp(c, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, qp, slot * 2 + 1); stamped[slot] = true; }
        barrier(c); EndCommandBuffer(c);
        VkSubmitInfo si{VK_STRUCTURE_TYPE_SUBMIT_INFO}; si.commandBufferCount = 1; si.pCommandBuffers = &c;
        interop->LockSubmissionQueue(); const VkResult r = QueueSubmit(queue, 1, &si, fence[slot]); interop->ReleaseSubmissionQueue();
        pending[slot] = r == VK_SUCCESS; return r == VK_SUCCESS;
    }
    struct Img { ComPtr<IDXGIVkInteropSurface> s; VkImage img = VK_NULL_HANDLE; VkImageLayout layout = VK_IMAGE_LAYOUT_UNDEFINED; VkImageCreateInfo info{}; VkImageSubresourceRange range{}; NVSDK_NGX_Resource_VK r{}; };
    bool image(ID3D11Resource* res, bool depth, bool rw, Img& o) {
        if (!res || FAILED(res->QueryInterface(__uuidof(IDXGIVkInteropSurface), (void**)o.s.GetAddressOf()))) return false;
        o.info.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        if (FAILED(o.s->GetVulkanImageInfo(&o.img, &o.layout, &o.info)) || !o.img) return false;
        o.range = {(VkImageAspectFlags)(depth ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT), 0, 1, 0, 1};
        VkImageView v = VK_NULL_HANDLE;
        for (auto& w : views) if (w.img == o.img && w.fmt == o.info.format) v = w.view;
        if (!v) {
            VkImageViewCreateInfo vc{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO, nullptr, 0, o.img, VK_IMAGE_VIEW_TYPE_2D, o.info.format, {}, o.range};
            if (CreateImageView(vd, &vc, nullptr, &v) != VK_SUCCESS) return false;
            if (views.size() > 64) { for (auto& w : views) DestroyImageView(vd, w.view, nullptr); views.clear(); }   // (a resized game target: old views go)
            views.push_back({o.img, o.info.format, v});
        }
        o.r = NVSDK_NGX_Create_ImageView_Resource_VK(v, o.img, o.range, o.info.format, o.info.extent.width, o.info.extent.height, rw);
        return true;
    }
#endif

    // ---- per frame
    ID3D11ShaderResourceView* evaluate(ID3D11Device* dev, ID3D11DeviceContext* dc, ID3D11Resource* colour, ID3D11Resource* depth, ID3D11Resource* mv, ID3D11Resource* bias,
                                       uint32_t rw_, uint32_t rh_, uint32_t dw_, uint32_t dh_, int quality_, float jx, float jy, bool reset, std::string& err) {
        if (!inited) { err = why; return nullptr; }
        if (!feature || rw != rw_ || rh != rh_ || dw != dw_ || dh != dh_ || quality != quality_) {
#if defined(_MSC_VER)
            if (feature) { NVSDK_NGX_D3D11_ReleaseFeature(feature); feature = nullptr; }
#else
            if (feature) { for (int k = 0; k < 3; k++) if (pending[k]) { WaitForFences(vd, 1, &fence[k], VK_TRUE, UINT64_MAX); ResetFences(vd, 1, &fence[k]); pending[k] = false; } NVSDK_NGX_VULKAN_ReleaseFeature(feature); feature = nullptr; }
#endif
            out.Reset(); outSrv.Reset();
            D3D11_TEXTURE2D_DESC d{dw_, dh_, 1, 1, DXGI_FORMAT_R16G16B16A16_FLOAT, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS, 0, 0};
            if (FAILED(dev->CreateTexture2D(&d, nullptr, &out)) || FAILED(dev->CreateShaderResourceView(out.Get(), nullptr, &outSrv))) { err = "output texture"; return nullptr; }
            NVSDK_NGX_DLSS_Create_Params cp{}; cp.Feature.InWidth = rw_; cp.Feature.InHeight = rh_; cp.Feature.InTargetWidth = dw_; cp.Feature.InTargetHeight = dh_;
            cp.Feature.InPerfQualityValue = perfOf(quality_); cp.InFeatureCreateFlags = NVSDK_NGX_DLSS_Feature_Flags_MVLowRes | NVSDK_NGX_DLSS_Feature_Flags_AutoExposure;
            NVSDK_NGX_Result r;
#if defined(_MSC_VER)
            r = NGX_D3D11_CREATE_DLSS_EXT(dc, &feature, caps, &cp);
#else
            VkCommandBuffer c = begin(); r = NGX_VULKAN_CREATE_DLSS_EXT1(vd, c, 1, 1, &feature, caps, &cp); if (!submit(c)) r = NVSDK_NGX_Result_Fail;
#endif
            if (NVSDK_NGX_FAILED(r) || !feature) { err = "DLSS create " + hex(r); feature = nullptr; return nullptr; }
            rw = rw_; rh = rh_; dw = dw_; dh = dh_; quality = quality_; fresh = true;
        }
        NVSDK_NGX_Result r;
#if defined(_MSC_VER)
        NVSDK_NGX_D3D11_DLSS_Eval_Params e{};
        e.Feature.pInColor = colour; e.Feature.pInOutput = out.Get(); e.pInDepth = depth; e.pInMotionVectors = mv; e.pInBiasCurrentColorMask = bias;
        e.InJitterOffsetX = jx; e.InJitterOffsetY = jy; e.InRenderSubrectDimensions = {rw, rh}; e.InReset = reset || fresh ? 1 : 0;
        e.InMVScaleX = (float)rw; e.InMVScaleY = (float)rh; e.InPreExposure = 1.f; e.InExposureScale = 1.f;
        r = NGX_D3D11_EVALUATE_DLSS_EXT(dc, feature, caps, &e);
#else
        Img ic, id, im, io, ib;
        if (!image(colour, false, false, ic) || !image(depth, true, false, id) || !image(mv, false, false, im) || !image(out.Get(), false, true, io)) { err = "VkImage of an input (DXVK interop)"; return nullptr; }
        const bool hasBias = image(bias, false, false, ib);
        Img* all[5] = {&ic, &id, &im, &io, hasBias ? &ib : nullptr};
        for (Img* x : all) if (x) interop->TransitionSurfaceLayout(x->s.Get(), &x->range, x->layout, VK_IMAGE_LAYOUT_GENERAL);
        interop->FlushRenderingCommands();   // DXVK's work up to here (the scene, our vector passes, the layout changes) is on the queue before ours
        NVSDK_NGX_VK_DLSS_Eval_Params e{};
        e.Feature.pInColor = &ic.r; e.Feature.pInOutput = &io.r; e.pInDepth = &id.r; e.pInMotionVectors = &im.r; e.pInBiasCurrentColorMask = hasBias ? &ib.r : nullptr;
        e.InJitterOffsetX = jx; e.InJitterOffsetY = jy; e.InRenderSubrectDimensions = {rw, rh}; e.InReset = reset || fresh ? 1 : 0;
        e.InMVScaleX = (float)rw; e.InMVScaleY = (float)rh; e.InPreExposure = 1.f; e.InExposureScale = 1.f;
        VkCommandBuffer c = begin(); r = NGX_VULKAN_EVALUATE_DLSS_EXT(c, feature, caps, &e); if (!submit(c) && NVSDK_NGX_SUCCEED(r)) r = NVSDK_NGX_Result_Fail;
        for (Img* x : all) if (x) interop->TransitionSurfaceLayout(x->s.Get(), &x->range, VK_IMAGE_LAYOUT_GENERAL, x->layout);
#endif
        if (NVSDK_NGX_FAILED(r)) { err = "DLSS evaluate " + hex(r); return nullptr; }
        fresh = false; evals++;
        return outSrv.Get();
    }
};
}  // namespace dlssngx
#endif  // BSP_DLSS
