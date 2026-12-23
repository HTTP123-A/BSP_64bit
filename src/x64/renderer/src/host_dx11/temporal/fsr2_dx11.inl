// temporal/fsr2_dx11.inl: AMD FSR2 2.2.1 (renderer/src/fsr2, MIT) on the renderer's own Direct3D 11 device - one path for Windows and Linux
// (DXVK-native). The FSR2 core (ffx_fsr2.cpp, unchanged) talks to a backend through FfxFsr2Interface; AMD ships DX12 and Vulkan backends,
// this file is the D3D11 one: textures + views for its resources, one compute shader per pass (temporal/fsr2_gen.py: fxc cs_5_0 and the
// binding table of each pass), constant buffers by slot, Dispatch. Included at file scope from bsp_r4host_temporal.inl.
// A resource the renderer hands in is an ID3D11Resource; FfxResource::descriptorData may carry a ready SRV (a typeless depth, a game target).
#define FFX_GCC 1   // FFX_API without __declspec(dllexport): the FSR2 calls stay inside the renderer
#if !defined(_MSC_VER)   // GCC (DXVK-native; win_shim may define _WIN32)
#include <cwchar>
template <size_t N> static inline int bsp_wcscpy_s(wchar_t (&d)[N], const wchar_t* s) { wcsncpy(d, s, N - 1); d[N - 1] = 0; return 0; }
#define wcscpy_s bsp_wcscpy_s
#endif
#ifndef _countof
#define _countof(a) (sizeof(a) / sizeof((a)[0]))
#endif
#include "../../fsr2/ffx_fsr2.cpp"
#include "fsr2/fsr2_passes.h"   // generated (obj/renderer/gen/fsr2)

namespace fsr2dx11 {
struct Res {
    ComPtr<ID3D11Resource> r; ComPtr<ID3D11ShaderResourceView> srv; ComPtr<ID3D11UnorderedAccessView> uav[16]; uint32_t nUav = 0;
    FfxResourceDescription desc{};
};
struct Backend {
    ID3D11Device* dev = nullptr; ID3D11DeviceContext* ctx = nullptr;
    Res res[64]; int32_t nextStatic = 1, nextDynamic = 63;   // 0 = FFX_FSR2_RESOURCE_IDENTIFIER_NULL; dynamic = registered per dispatch, from the top
    FfxGpuJobDescription jobs[32]; uint32_t nJobs = 0;
    ComPtr<ID3D11Buffer> cb[2]; ComPtr<ID3D11SamplerState> smp[2];
    uint64_t dispatches = 0, errors = 0; char err[160] = {};
};

static DXGI_FORMAT dxgiOf(FfxSurfaceFormat f) {
    switch (f) {
    case FFX_SURFACE_FORMAT_R32G32B32A32_TYPELESS: return DXGI_FORMAT_R32G32B32A32_TYPELESS;
    case FFX_SURFACE_FORMAT_R32G32B32A32_FLOAT: return DXGI_FORMAT_R32G32B32A32_FLOAT;
    case FFX_SURFACE_FORMAT_R16G16B16A16_FLOAT: return DXGI_FORMAT_R16G16B16A16_FLOAT;
    case FFX_SURFACE_FORMAT_R16G16B16A16_UNORM: return DXGI_FORMAT_R16G16B16A16_UNORM;
    case FFX_SURFACE_FORMAT_R32G32_FLOAT: return DXGI_FORMAT_R32G32_FLOAT;
    case FFX_SURFACE_FORMAT_R32_UINT: return DXGI_FORMAT_R32_UINT;
    case FFX_SURFACE_FORMAT_R8G8B8A8_TYPELESS: return DXGI_FORMAT_R8G8B8A8_TYPELESS;
    case FFX_SURFACE_FORMAT_R8G8B8A8_UNORM: return DXGI_FORMAT_R8G8B8A8_UNORM;
    case FFX_SURFACE_FORMAT_R11G11B10_FLOAT: return DXGI_FORMAT_R11G11B10_FLOAT;
    case FFX_SURFACE_FORMAT_R16G16_FLOAT: return DXGI_FORMAT_R16G16_FLOAT;
    case FFX_SURFACE_FORMAT_R16G16_UINT: return DXGI_FORMAT_R16G16_UINT;
    case FFX_SURFACE_FORMAT_R16_FLOAT: return DXGI_FORMAT_R16_FLOAT;
    case FFX_SURFACE_FORMAT_R16_UINT: return DXGI_FORMAT_R16_UINT;
    case FFX_SURFACE_FORMAT_R16_UNORM: return DXGI_FORMAT_R16_UNORM;
    case FFX_SURFACE_FORMAT_R16_SNORM: return DXGI_FORMAT_R16_SNORM;
    case FFX_SURFACE_FORMAT_R8_UNORM: return DXGI_FORMAT_R8_UNORM;
    case FFX_SURFACE_FORMAT_R8_UINT: return DXGI_FORMAT_R8_UINT;
    case FFX_SURFACE_FORMAT_R8G8_UNORM: return DXGI_FORMAT_R8G8_UNORM;
    case FFX_SURFACE_FORMAT_R32_FLOAT: return DXGI_FORMAT_R32_FLOAT;
    default: return DXGI_FORMAT_UNKNOWN;
    }
}
static FfxSurfaceFormat ffxOf(DXGI_FORMAT f) {
    for (int i = FFX_SURFACE_FORMAT_R32G32B32A32_TYPELESS; i <= FFX_SURFACE_FORMAT_R32_FLOAT; i++) if (dxgiOf((FfxSurfaceFormat)i) == f) return (FfxSurfaceFormat)i;
    switch (f) {   // typeless game targets: the view's type
    case DXGI_FORMAT_R16G16B16A16_TYPELESS: return FFX_SURFACE_FORMAT_R16G16B16A16_FLOAT;
    case DXGI_FORMAT_R32_TYPELESS: case DXGI_FORMAT_R24G8_TYPELESS: case DXGI_FORMAT_R32G8X24_TYPELESS: return FFX_SURFACE_FORMAT_R32_FLOAT;
    case DXGI_FORMAT_B8G8R8A8_UNORM: case DXGI_FORMAT_B8G8R8A8_TYPELESS: case DXGI_FORMAT_R10G10B10A2_UNORM: return FFX_SURFACE_FORMAT_R8G8B8A8_UNORM;
    default: return FFX_SURFACE_FORMAT_UNKNOWN;
    }
}
static DXGI_FORMAT viewOf(DXGI_FORMAT f) {   // a typeless texture's view format (SRV and UAV)
    switch (f) {
    case DXGI_FORMAT_R24G8_TYPELESS: return DXGI_FORMAT_R24_UNORM_X8_TYPELESS;
    case DXGI_FORMAT_R32G8X24_TYPELESS: return DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS;
    case DXGI_FORMAT_R32_TYPELESS: return DXGI_FORMAT_R32_FLOAT;
    case DXGI_FORMAT_R16_TYPELESS: return DXGI_FORMAT_R16_UNORM;
    case DXGI_FORMAT_R8G8B8A8_TYPELESS: return DXGI_FORMAT_R8G8B8A8_UNORM;
    case DXGI_FORMAT_B8G8R8A8_TYPELESS: return DXGI_FORMAT_B8G8R8A8_UNORM;
    case DXGI_FORMAT_R16G16B16A16_TYPELESS: return DXGI_FORMAT_R16G16B16A16_FLOAT;
    case DXGI_FORMAT_R32G32B32A32_TYPELESS: return DXGI_FORMAT_R32G32B32A32_FLOAT;
    case DXGI_FORMAT_R16G16_TYPELESS: return DXGI_FORMAT_R16G16_FLOAT;
    case DXGI_FORMAT_R10G10B10A2_TYPELESS: return DXGI_FORMAT_R10G10B10A2_UNORM;
    default: return f;
    }
}
static Backend* B(FfxFsr2Interface* i) { return (Backend*)i->scratchBuffer; }
static FfxErrorCode fail(Backend* b, const char* what, HRESULT hr = S_OK) {
    if (!b->err[0]) snprintf(b->err, sizeof b->err, "%s (hr 0x%08x)", what, (unsigned)hr);
    b->errors++; return FFX_ERROR_BACKEND_API_ERROR;
}
// views of one texture: SRV of all mips, a UAV per mip when it allows unordered access; the description FSR2 reads back
static FfxErrorCode makeViews(Backend* b, Res& r, ID3D11ShaderResourceView* given) {
    D3D11_RESOURCE_DIMENSION dim; r.r->GetType(&dim);
    UINT mips = 1, bind = 0; DXGI_FORMAT f = DXGI_FORMAT_UNKNOWN;
    D3D11_SHADER_RESOURCE_VIEW_DESC sv{}; D3D11_UNORDERED_ACCESS_VIEW_DESC uv{};
    if (dim == D3D11_RESOURCE_DIMENSION_TEXTURE2D) {
        D3D11_TEXTURE2D_DESC d; ((ID3D11Texture2D*)r.r.Get())->GetDesc(&d); mips = d.MipLevels; bind = d.BindFlags; f = d.Format;
        r.desc.type = FFX_RESOURCE_TYPE_TEXTURE2D; r.desc.width = d.Width; r.desc.height = d.Height; r.desc.depth = 1;
        sv.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; sv.Texture2D.MipLevels = mips; uv.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE2D;
    } else if (dim == D3D11_RESOURCE_DIMENSION_TEXTURE1D) {
        D3D11_TEXTURE1D_DESC d; ((ID3D11Texture1D*)r.r.Get())->GetDesc(&d); mips = d.MipLevels; bind = d.BindFlags; f = d.Format;
        r.desc.type = FFX_RESOURCE_TYPE_TEXTURE1D; r.desc.width = d.Width; r.desc.height = 1; r.desc.depth = 1;
        sv.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE1D; sv.Texture1D.MipLevels = mips; uv.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE1D;
    } else return fail(b, "resource is not a 1D/2D texture");
    r.desc.mipCount = mips; r.desc.format = ffxOf(f); r.desc.flags = FFX_RESOURCE_FLAGS_NONE;
    sv.Format = uv.Format = viewOf(f);
    if (given) r.srv = given;
    else if (bind & D3D11_BIND_SHADER_RESOURCE) { HRESULT hr = b->dev->CreateShaderResourceView(r.r.Get(), &sv, &r.srv); if (FAILED(hr)) return fail(b, "SRV", hr); }
    r.nUav = 0;
    if (bind & D3D11_BIND_UNORDERED_ACCESS) for (UINT m = 0; m < mips && m < 16; m++) {
        if (uv.ViewDimension == D3D11_UAV_DIMENSION_TEXTURE2D) uv.Texture2D.MipSlice = m; else uv.Texture1D.MipSlice = m;
        HRESULT hr = b->dev->CreateUnorderedAccessView(r.r.Get(), &uv, &r.uav[m]); if (FAILED(hr)) return fail(b, "UAV", hr); r.nUav = m + 1;
    }
    return FFX_OK;
}

static FfxErrorCode GetDeviceCapabilities(FfxFsr2Interface*, FfxDeviceCapabilities* c, FfxDevice) {
    c->minimumSupportedShaderModel = FFX_SHADER_MODEL_5_1; c->waveLaneCountMin = 32; c->waveLaneCountMax = 32;   // (cs_5_0: no wave operations used)
    c->fp16Supported = false; c->raytracingSupported = false; return FFX_OK;
}
static FfxErrorCode CreateBackendContext(FfxFsr2Interface* i, FfxDevice) {
    Backend* b = B(i);
    D3D11_BUFFER_DESC d{FFX_MAX_CONST_SIZE * 4, D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0};
    for (auto& c : b->cb) if (FAILED(b->dev->CreateBuffer(&d, nullptr, &c))) return fail(b, "constant buffer");
    D3D11_SAMPLER_DESC s{}; s.AddressU = s.AddressV = s.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP; s.MaxLOD = D3D11_FLOAT32_MAX; s.ComparisonFunc = D3D11_COMPARISON_NEVER;
    s.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT; if (FAILED(b->dev->CreateSamplerState(&s, &b->smp[0]))) return fail(b, "sampler");
    s.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR; if (FAILED(b->dev->CreateSamplerState(&s, &b->smp[1]))) return fail(b, "sampler");
    return FFX_OK;
}
static FfxErrorCode DestroyBackendContext(FfxFsr2Interface* i) { Backend* b = B(i); for (auto& r : b->res) r = Res{}; b->nextStatic = 1; b->nextDynamic = 63; b->nJobs = 0; return FFX_OK; }
static FfxErrorCode CreateResource(FfxFsr2Interface* i, const FfxCreateResourceDescription* c, FfxResourceInternal* out) {
    Backend* b = B(i);
    if (b->nextStatic >= b->nextDynamic) return fail(b, "resource table full");
    const DXGI_FORMAT f = dxgiOf(c->resourceDescription.format);
    if (f == DXGI_FORMAT_UNKNOWN) return fail(b, "surface format");
    const UINT bind = D3D11_BIND_SHADER_RESOURCE | ((c->usage & FFX_RESOURCE_USAGE_UAV) ? D3D11_BIND_UNORDERED_ACCESS : 0);
    const UINT w = c->resourceDescription.width, h = std::max(1u, c->resourceDescription.height), mips = c->resourceDescription.mipCount;   // 0 = full chain
    D3D11_SUBRESOURCE_DATA init{c->initData, c->initDataSize / h, c->initDataSize}; const D3D11_SUBRESOURCE_DATA* pi = c->initData && mips <= 1 ? &init : nullptr;
    Res& r = b->res[b->nextStatic]; r = Res{}; HRESULT hr;
    if (c->resourceDescription.type == FFX_RESOURCE_TYPE_TEXTURE1D) {
        D3D11_TEXTURE1D_DESC d{w, mips, 1, f, D3D11_USAGE_DEFAULT, bind, 0, 0}; ComPtr<ID3D11Texture1D> t; hr = b->dev->CreateTexture1D(&d, pi, &t); r.r = t;
    } else if (c->resourceDescription.type == FFX_RESOURCE_TYPE_TEXTURE2D) {
        D3D11_TEXTURE2D_DESC d{w, h, mips, 1, f, {1, 0}, D3D11_USAGE_DEFAULT, bind, 0, 0}; ComPtr<ID3D11Texture2D> t; hr = b->dev->CreateTexture2D(&d, pi, &t); r.r = t;
    } else return fail(b, "resource type (buffer / 3D) not used by FSR2 2.2");
    if (FAILED(hr)) return fail(b, "CreateTexture", hr);
    const FfxErrorCode e = makeViews(b, r, nullptr); if (e != FFX_OK) return e;
    out->internalIndex = b->nextStatic++;
    return FFX_OK;
}
static FfxErrorCode RegisterResource(FfxFsr2Interface* i, const FfxResource* in, FfxResourceInternal* out) {
    Backend* b = B(i);
    if (!in->resource) { out->internalIndex = FFX_FSR2_RESOURCE_IDENTIFIER_NULL; return FFX_OK; }
    if (b->nextDynamic <= b->nextStatic) return fail(b, "resource table full (register)");
    Res& r = b->res[b->nextDynamic]; r = Res{}; r.r = (ID3D11Resource*)in->resource;
    const FfxErrorCode e = makeViews(b, r, (ID3D11ShaderResourceView*)(uintptr_t)in->descriptorData); if (e != FFX_OK) return e;
    out->internalIndex = b->nextDynamic--;
    return FFX_OK;
}
static FfxErrorCode UnregisterResources(FfxFsr2Interface* i) { Backend* b = B(i); for (int k = b->nextDynamic + 1; k < 64; k++) b->res[k] = Res{}; b->nextDynamic = 63; return FFX_OK; }
static FfxResourceDescription GetResourceDescription(FfxFsr2Interface* i, FfxResourceInternal r) { return B(i)->res[r.internalIndex].desc; }
static FfxErrorCode DestroyResource(FfxFsr2Interface* i, FfxResourceInternal r) { if (r.internalIndex > 0 && r.internalIndex < 64) B(i)->res[r.internalIndex] = Res{}; return FFX_OK; }
static FfxErrorCode CreatePipeline(FfxFsr2Interface* i, FfxFsr2Pass pass, const FfxPipelineDescription*, FfxPipelineState* out) {
    Backend* b = B(i);
    if ((unsigned)pass >= _countof(g_fsr2Passes)) return fail(b, "pass");
    const Fsr2PassBlob& p = g_fsr2Passes[pass];
    ID3D11ComputeShader* cs = nullptr; HRESULT hr = b->dev->CreateComputeShader(p.code, p.size, nullptr, &cs); if (FAILED(hr)) return fail(b, "CreateComputeShader", hr);
    out->pipeline = cs; out->rootSignature = nullptr; out->srvCount = p.nSrv; out->uavCount = p.nUav; out->constCount = p.nCb;
    auto put = [](FfxResourceBinding& d, const Fsr2Bind& s) { d.slotIndex = s.slot; d.resourceIdentifier = 0; for (int c = 0; c < 63 && (d.name[c] = s.name[c]) != 0; c++) {} d.name[63] = 0; };
    for (uint32_t k = 0; k < p.nSrv; k++) put(out->srvResourceBindings[k], p.srv[k]);
    for (uint32_t k = 0; k < p.nUav; k++) put(out->uavResourceBindings[k], p.uav[k]);
    for (uint32_t k = 0; k < p.nCb; k++) put(out->cbResourceBindings[k], p.cb[k]);
    return FFX_OK;
}
static FfxErrorCode DestroyPipeline(FfxFsr2Interface*, FfxPipelineState* p) { if (p && p->pipeline) { ((ID3D11ComputeShader*)p->pipeline)->Release(); p->pipeline = nullptr; } return FFX_OK; }
static FfxErrorCode ScheduleGpuJob(FfxFsr2Interface* i, const FfxGpuJobDescription* j) {
    Backend* b = B(i); if (b->nJobs >= 32) return fail(b, "job queue full");
    b->jobs[b->nJobs++] = *j; return FFX_OK;
}
static FfxErrorCode ExecuteGpuJobs(FfxFsr2Interface* i, FfxCommandList) {
    Backend* b = B(i); ID3D11DeviceContext* c = b->ctx;
    static ID3D11ShaderResourceView* const noSrv[64] = {}; static ID3D11UnorderedAccessView* const noUav[8] = {};
    FfxErrorCode e = FFX_OK;
    for (uint32_t n = 0; n < b->nJobs; n++) {
        FfxGpuJobDescription& j = b->jobs[n];
        if (j.jobType == FFX_GPU_JOB_CLEAR_FLOAT) {
            Res& r = b->res[j.clearJobDescriptor.target.internalIndex];
            if (r.nUav) c->ClearUnorderedAccessViewFloat(r.uav[0].Get(), j.clearJobDescriptor.color); else e = fail(b, "clear without UAV");
        } else if (j.jobType == FFX_GPU_JOB_COPY) {
            Res &s = b->res[j.copyJobDescriptor.src.internalIndex], &d = b->res[j.copyJobDescriptor.dst.internalIndex];
            if (s.r && d.r) c->CopyResource(d.r.Get(), s.r.Get()); else e = fail(b, "copy of a missing resource");
        } else if (j.jobType == FFX_GPU_JOB_COMPUTE) {
            const FfxComputeJobDescription& k = j.computeJobDescriptor; const FfxPipelineState& p = k.pipeline;
            UINT maxSrv = 0;
            for (uint32_t s = 0; s < p.srvCount; s++) {
                ID3D11ShaderResourceView* v = b->res[k.srvs[s].internalIndex].srv.Get(); const UINT slot = p.srvResourceBindings[s].slotIndex;
                c->CSSetShaderResources(slot, 1, &v); maxSrv = std::max(maxSrv, slot + 1);
            }
            for (uint32_t u = 0; u < p.uavCount; u++) {
                Res& r = b->res[k.uavs[u].internalIndex]; const uint32_t mip = k.uavMip[u];
                ID3D11UnorderedAccessView* v = mip < r.nUav ? r.uav[mip].Get() : nullptr; if (!v && k.uavs[u].internalIndex) e = fail(b, "UAV mip missing");
                c->CSSetUnorderedAccessViews(p.uavResourceBindings[u].slotIndex, 1, &v, nullptr);
            }
            for (uint32_t q = 0; q < p.constCount && q < 2; q++) {
                const UINT slot = k.cbSlotIndex[q]; ID3D11Buffer* cb = b->cb[slot & 1].Get(); D3D11_MAPPED_SUBRESOURCE m;
                if (SUCCEEDED(c->Map(cb, 0, D3D11_MAP_WRITE_DISCARD, 0, &m))) { memcpy(m.pData, k.cbs[q].data, std::min<uint32_t>(k.cbs[q].uint32Size, FFX_MAX_CONST_SIZE) * 4); c->Unmap(cb, 0); }
                c->CSSetConstantBuffers(slot, 1, &cb);
            }
            ID3D11SamplerState* sm[2] = {b->smp[0].Get(), b->smp[1].Get()}; c->CSSetSamplers(0, 2, sm);
            c->CSSetShader((ID3D11ComputeShader*)p.pipeline, nullptr, 0);
            c->Dispatch(k.dimensions[0], k.dimensions[1], k.dimensions[2]); b->dispatches++;
            c->CSSetShaderResources(0, std::max(maxSrv, 1u), noSrv); c->CSSetUnorderedAccessViews(0, 8, noUav, nullptr);   // next pass reads what this one wrote
        }
    }
    b->nJobs = 0; c->CSSetShader(nullptr, nullptr, 0);
    return e;
}
static void fill(FfxFsr2Interface& i, Backend* b) {
    i.fpGetDeviceCapabilities = GetDeviceCapabilities; i.fpCreateBackendContext = CreateBackendContext; i.fpDestroyBackendContext = DestroyBackendContext;
    i.fpCreateResource = CreateResource; i.fpRegisterResource = RegisterResource; i.fpUnregisterResources = UnregisterResources;
    i.fpGetResourceDescription = GetResourceDescription; i.fpDestroyResource = DestroyResource; i.fpCreatePipeline = CreatePipeline;
    i.fpDestroyPipeline = DestroyPipeline; i.fpScheduleGpuJob = ScheduleGpuJob; i.fpExecuteGpuJobs = ExecuteGpuJobs;
    i.scratchBuffer = b; i.scratchBufferSize = sizeof *b;
}
static FfxResource res(ID3D11Resource* r, ID3D11ShaderResourceView* srv, bool depth = false) {
    FfxResource f{}; f.resource = r; f.isDepth = depth; f.descriptorData = (uint64_t)(uintptr_t)srv; f.state = FFX_RESOURCE_STATE_COMPUTE_READ; return f;
}

// one upscaler: a context for (render size, display size); remade when either changes
struct Upscaler {
    Backend* b = nullptr; FfxFsr2Interface iface{}; FfxFsr2Context ctx{}; bool live = false, fresh = false; uint32_t rw = 0, rh = 0, dw = 0, dh = 0;
    ComPtr<ID3D11Texture2D> out; ComPtr<ID3D11ShaderResourceView> outSrv;
    std::string why;
    void drop() { if (live) ffxFsr2ContextDestroy(&ctx); live = false; out.Reset(); outSrv.Reset(); }
    bool ready(ID3D11Device* dev, ID3D11DeviceContext* dc, uint32_t rw_, uint32_t rh_, uint32_t dw_, uint32_t dh_) {
        if (live && rw == rw_ && rh == rh_ && dw == dw_ && dh == dh_) return true;
        drop(); if (!b) b = new Backend; b->dev = dev; b->ctx = dc; b->err[0] = 0;
        fill(iface, b);
        D3D11_TEXTURE2D_DESC d{dw_, dh_, 1, 1, DXGI_FORMAT_R16G16B16A16_FLOAT, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS, 0, 0};
        if (FAILED(dev->CreateTexture2D(&d, nullptr, &out)) || FAILED(dev->CreateShaderResourceView(out.Get(), nullptr, &outSrv))) { why = "output texture"; return false; }
        FfxFsr2ContextDescription cd{};
        cd.flags = FFX_FSR2_ENABLE_AUTO_EXPOSURE;   // LDR picture (after the game's tone map), depth 0 = near, motion vectors at render size, not jittered
        cd.maxRenderSize = {rw_, rh_}; cd.displaySize = {dw_, dh_}; cd.callbacks = iface; cd.device = dev;
        const FfxErrorCode e = ffxFsr2ContextCreate(&ctx, &cd);
        if (e != FFX_OK) { why = std::string("ffxFsr2ContextCreate ") + std::to_string((int)e) + (b->err[0] ? std::string(": ") + b->err : ""); return false; }
        live = true; fresh = true; rw = rw_; rh = rh_; dw = dw_; dh = dh_; return true;
    }
};
}  // namespace fsr2dx11
