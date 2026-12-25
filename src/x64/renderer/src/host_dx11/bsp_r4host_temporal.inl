// bsp_r4host_temporal.inl - taa 22/12: the temporal foundation of the r4 renderer, included by bsp_r4host.cpp after the post chain.
// Off unless [d3d9] upscaler= (or options= upscaler=) names a temporal backend: with upscaler=off nothing here runs and the picture is as before.
//   jitter      : scene draws (world / ocean / sky / particle / underwater pass, full screen-size viewport) get their D3D11 viewport moved by a
//                 Halton (2,3) sub-pixel offset; the game's matrices stay unjittered, so every motion vector is unjittered too
//   camera      : view-projection of the first main-view world draw with known registers (vs_regs.tsv, as cam trace), this and last frame
//   depth       : the depth surface bound to those draws (MSAA is off while a temporal backend runs, so it is a plain SRV). The game clears it after the sea,
//                 before its particle passes, long before the screen pass: beforeDepthClear keeps a copy, the resolve takes that one (depthForResolve)
//   objects     : after a world draw whose world matrix moved since last frame (ship, plane, shell; ObjectTracker), the same VB / IB is drawn
//                 again with VS_ObjVel into the object velocity target, depth LESS_EQUAL against the scene depth; the camera pass takes it
//                 only where its depth is still the scene's (a later nearer draw wins)
//   ocean       : camera reprojection of the displaced surface (its depth is the displaced one) + the change of the displacement itself: after
//                 each main-view sea draw the same draw marks its pixels (PS_SeaMask, objMv.w = 2) and PS_CameraMV moves them back by
//                 (wave tile now - last frame's copy) x cWaveScale (V5 sea)
//   reactive    : the scene target is copied before the first particle draw of the frame; |final - opaque| = reactive (FSR2's rule)
//   resolve     : at the game's screen pass (note "screen begin", as FSR1 native screen): camera MV pass, reactive pass, TAA (or FSR2 / DLSS)
//                 into a display-size history, RCAS sharpen into g_vUp[1]; the HUD is drawn after it at native size, never jittered
// Backends (temporal_core.h Upscaler): TAA, FSR2 2.2.1 (temporal/fsr2_dx11.inl: the renderer's own D3D11 backend of AMD's FSR2 core, Windows and
// Linux alike), DLSS through NGX (temporal/dlss_ngx.inl, only with BSP_DLSS). Fallback dlss -> fsr2 -> taa -> fsr1 -> off, at start (probes)
// and at run time (a backend that fails to start is marked unavailable, one log line, the next one in the chain runs). DLSS: asked by
// upscaler=dlss or dlss=quality|balanced|performance (bsp_r4host.cpp parseV); a fallback from it logs "temporal: DLSS fallback: <why>; <x> runs"
// once, a run "temporal: DLSS on: <render> -> <display>, quality <q>" once; the caps word offers DLSS when the cheap checks pass (probe()).
// Log: "temporal: ..." lines; the menu reads availability from R4Header::reserved[temporal::kUpscalerCapsIndex] (bits = backends, 8..11 running).
#include "temporal/g_tmpVsFull.h"
#include "temporal/g_tmpPsCameraMv.h"
#include "temporal/g_tmpVsObjF.h"
#include "temporal/g_tmpVsObjI.h"
#include "temporal/g_tmpVsObjU.h"
#include "temporal/g_tmpPsObjVel.h"
#include "temporal/g_tmpPsSeaMask.h"
#include "temporal/g_tmpPsRigidVel.h"
#include "temporal/g_tmpPsReactive.h"
#include "temporal/g_tmpPsTaa.h"
#include "temporal/fsr2_dx11.inl"
#include "temporal/dlss_ngx.inl"   // empty unless built with BSP_DLSS (NVIDIA SDK outside git)
#if defined(__linux__)
#include <dlfcn.h>
#else
#pragma comment(lib, "advapi32.lib")   // RegGetValueW (DLSS probe: NGXCore of the driver)
#endif
namespace tmp {
using namespace temporal;
int g_run = U_OFF, g_quality = Q_QUALITY; float g_mipShare = 1.f;
static int g_want = U_OFF; static Avail g_avail; static float g_alpha = 0.1f, g_reactGain = 2.f, g_objPx = 0.1f; static bool g_objects = true;
// frame state
static uint32_t g_jIndex, g_phases = 8; static float g_jx, g_jy;   // jitter of this frame (render px)
static M4 g_vpCur, g_vpPrev; static bool g_haveCur, g_havePrev; static uint32_t g_camFrame = ~0u, g_frameSeen = ~0u;
static uint32_t g_depthSurf; static Res* g_depthRes; bool g_mainDraw; static uint8_t g_mainPass;   // last prepared draw: main scene target?
static uint32_t g_opaqueFrame = ~0u, g_finalRes; static uint32_t g_resolvedFrame = ~0u, g_lastResolved = ~0u; static ID3D11ShaderResourceView* g_out;
static ObjectTracker g_tracker;
static int g_planted;
#if defined(BSP_DLSS)
static dlssngx::Dlss g_dlss;
#endif
static bool g_dlssFailed, g_dlssFallbackLogged, g_dlssOnLogged; static std::string g_dlssWhy; static uint64_t g_dlssFrames; static uint32_t g_runFrame = ~0u, g_copiesThis; static bool g_lastOpaqueRun; static uint64_t g_opaqueCopies, g_opaqueAfter; static fsr2dx11::Upscaler g_fsr2; static bool g_fsr2Failed; static std::string g_fsr2Why; static uint64_t g_fsr2Frames;
// GPU objects
static ComPtr<ID3D11VertexShader> vsFull, vsObj[3]; static ComPtr<ID3D11PixelShader> psMv, psObj, psReact, psTaa, psSea, psRigid; static ComPtr<ID3D11SamplerState> smpWrap; static ComPtr<ID3D11Buffer> cb, cbObj, cbRigid;
static ComPtr<ID3D11DepthStencilState> dsLe; static ComPtr<ID3D11RasterizerState> rsObj; static ComPtr<ID3D11SamplerState> smpLin;
struct T2 { ComPtr<ID3D11Texture2D> t; ComPtr<ID3D11ShaderResourceView> srv; ComPtr<ID3D11RenderTargetView> rtv; UINT w = 0, h = 0; DXGI_FORMAT f = DXGI_FORMAT_UNKNOWN; };
static T2 mv, objMv, react, opaque, hist[2], tileP; static uint32_t g_tilePFrame = ~0u, g_histFrame = ~0u; static uint64_t g_seaDraws, g_seaFrames; static int g_h; static bool g_histOk;
static std::unordered_map<uint64_t, ComPtr<ID3D11InputLayout>> g_il;
// shimmer 25.12: the scene depth as it was before the game's clear. Without it every pixel was "infinitely far" at the resolve: the camera's path was left out of the
// vectors and no object vector was ever taken, so ships and islands were smeared (ghosts) whenever the camera or a ship moved, in FSR 2, DLSS and TAA alike.
struct DepthKeep { ComPtr<ID3D11Texture2D> t; ComPtr<ID3D11ShaderResourceView> srv; ID3D11Texture2D* of = nullptr; uint32_t frame = ~0u; }; static DepthKeep g_dk;
static uint32_t g_zFrame = ~0u, g_emptyFrame = ~0u;   // last frame with a depth-writing scene draw since the last clear / whose scene depth was cleared and not kept
static uint64_t g_depthKept, g_depthLive, g_depthEmpty; int g_plantDepth; static DepthTex g_sd; static uint64_t g_depthLooks, g_depthWrong;   // g_sd: the depth the scene of this frame is drawn into
// stats
static uint32_t g_camLogAt, g_finalOutRes, g_finalOutFrame = ~0u; static uint64_t g_tracked, g_screenMiss, g_movedLogged, g_objSmall, g_shapeScreens, g_notes;
static uint64_t g_objBatches; static double qpcPerMs() { static const double f = [] { LARGE_INTEGER q; QueryPerformanceFrequency(&q); return double(q.QuadPart) / 1000.; }(); return f; } static uint64_t g_objDraws, g_objSkipped, g_frames, g_resets, g_noCam, g_noDepth, g_reactFrames;
struct Stamp { ComPtr<ID3D11Query> dj, a, b; uint32_t frame = ~0u; bool used = false; };
static Stamp g_st[4]; static double g_gpuMs; static uint32_t g_gpuN;

static bool mk(T2& t, UINT w, UINT h, DXGI_FORMAT f, DXGI_FORMAT view = DXGI_FORMAT_UNKNOWN) {   // view: for a typeless f (copy of a game target)
    if (t.t && t.w == w && t.h == h && t.f == f) return true;
    t = T2{}; D3D11_TEXTURE2D_DESC d{w, h, 1, 1, f, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET, 0, 0};
    D3D11_SHADER_RESOURCE_VIEW_DESC sv{}; sv.Format = view; sv.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; sv.Texture2D.MipLevels = 1;
    D3D11_RENDER_TARGET_VIEW_DESC rv{}; rv.Format = view; rv.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
    const bool v = view != DXGI_FORMAT_UNKNOWN;
    if (FAILED(dev->CreateTexture2D(&d, nullptr, &t.t)) || FAILED(dev->CreateShaderResourceView(t.t.Get(), v ? &sv : nullptr, &t.srv)) || FAILED(dev->CreateRenderTargetView(t.t.Get(), v ? &rv : nullptr, &t.rtv))) { t = T2{}; Log("temporal: target %ux%u format %d failed", w, h, (int)f); return false; }
    t.w = w; t.h = h; t.f = f; const float z[4] = {}; ctx->ClearRenderTargetView(t.rtv.Get(), z); return true;
}

// ---- availability probes (Windows and Linux: what the GPU / driver / files give, never assumed)
static bool formatOk(DXGI_FORMAT f, UINT need) { UINT s = 0; return SUCCEEDED(dev->CheckFormatSupport(f, &s)) && (s & need) == need; }
static std::string adapterInfo(UINT& vendor) {
    vendor = 0; ComPtr<IDXGIDevice> dd; ComPtr<IDXGIAdapter> ad; DXGI_ADAPTER_DESC d{};
    if (FAILED(dev.As(&dd)) || FAILED(dd->GetAdapter(&ad)) || FAILED(ad->GetDesc(&d))) return "adapter unknown";
    vendor = d.VendorId; char nm[128] = {}; WideCharToMultiByte(CP_UTF8, 0, d.Description, -1, nm, sizeof nm, nullptr, nullptr); return nm;
}
// the DLSS runtime file (temporal::isDlssRuntimeName) in the folder NGX gets as FeatureCommonInfo path. Without it NGX starts but DLSS never becomes
// available, so it is looked for first: cheap (one folder listing), done in every probe, and the menu offers DLSS only when it is there.
//   Linux  : env BSP_DLSS_PATH (bsp.sh: the package's lib/), else the program's folder and its ../lib;  Windows: beside the program, then BSP_DLSS_PATH
// dirW = the folder found (handed to NGX); where = the folder(s) looked in, for the "not found" text
#if defined(BSP_DLSS)
static bool dlssRuntime(std::wstring& dirW, std::string& where) {
    std::vector<fs::path> dirs; std::error_code ec; const char* env = getenv("BSP_DLSS_PATH"); dirW.clear(); where.clear();
#if defined(__linux__)
    if (env && *env) dirs.push_back(fs::path(env));
    else { const fs::path x = fs::read_symlink("/proc/self/exe", ec); if (!ec && x.has_parent_path()) { dirs.push_back(x.parent_path()); dirs.push_back(x.parent_path().parent_path() / "lib"); } }
    for (const fs::path& d : dirs) {
        bool found = false;
        for (fs::directory_iterator it(d, ec), end; !ec && it != end && !found; it.increment(ec)) found = isDlssRuntimeName(it->path().filename().c_str(), true);
        const std::string n = d.string();
        if (found) { for (char c : n) dirW.push_back((wchar_t)(unsigned char)c); where = n; return true; }   // NGX takes wide text; it narrows it again (bytes kept)
        where += (where.empty() ? "" : " or ") + n;
    }
#else
    wchar_t m[MAX_PATH] = {}; const DWORD mn = GetModuleFileNameW(nullptr, m, MAX_PATH);
    if (mn > 0 && mn < MAX_PATH) dirs.push_back(fs::path(m).parent_path());
    if (env && *env) dirs.push_back(fs::path(env));
    for (const fs::path& d : dirs) {
        char nm[MAX_PATH * 3] = {}; WideCharToMultiByte(CP_UTF8, 0, d.c_str(), -1, nm, sizeof nm, nullptr, nullptr);
        if (fs::is_regular_file(d / L"nvngx_dlss.dll", ec)) { dirW = d.wstring(); where = nm; return true; }
        where += (where.empty() ? "" : " or ") + std::string(nm);
    }
#endif
    if (where.empty()) where = "(no folder: BSP_DLSS_PATH not set and the program path unknown)";
    return false;
}
#endif
static void probe(int planted) {
    const UINT rt = D3D11_FORMAT_SUPPORT_RENDER_TARGET | D3D11_FORMAT_SUPPORT_SHADER_SAMPLE | D3D11_FORMAT_SUPPORT_TEXTURE2D;
    g_avail = Avail{};
    g_avail.ok[U_FSR1] = true;   // pixel shaders only (precompiled EASU / RCAS)
    const bool fl11 = dev->GetFeatureLevel() >= D3D_FEATURE_LEVEL_11_0;
    const bool fmts = formatOk(DXGI_FORMAT_R16G16_FLOAT, rt) && formatOk(DXGI_FORMAT_R16G16B16A16_FLOAT, rt) && formatOk(DXGI_FORMAT_R8_UNORM, rt);
    g_avail.ok[U_TAA] = fl11 && fmts && vsFull && psMv && psTaa && psReact;
    if (!g_avail.ok[U_TAA]) g_avail.why[U_TAA] = !fl11 ? "feature level below 11_0" : !fmts ? "RG16F / RGBA16F / R8 render targets not supported" : "temporal shaders not created";
    {   // FSR2 2.2.1: compute shader 5.0 + typed UAV loads of the formats its passes read back from UAVs (D3D11.3 optional, DXVK: storage image reads)
        const DXGI_FORMAT need[] = {DXGI_FORMAT_R16G16B16A16_FLOAT, DXGI_FORMAT_R16G16_FLOAT, DXGI_FORMAT_R8G8B8A8_UNORM, DXGI_FORMAT_R8G8_UNORM, DXGI_FORMAT_R16_FLOAT, DXGI_FORMAT_R8_UNORM};
        const char* miss = nullptr;
        for (DXGI_FORMAT f : need) { D3D11_FEATURE_DATA_FORMAT_SUPPORT2 a{f, 0};
            if (FAILED(dev->CheckFeatureSupport(D3D11_FEATURE_FORMAT_SUPPORT2, &a, sizeof a)) || !(a.OutFormatSupport2 & D3D11_FORMAT_SUPPORT2_UAV_TYPED_LOAD)) { miss = f == need[0] ? "RGBA16F" : f == need[1] ? "RG16F" : f == need[2] ? "RGBA8" : f == need[3] ? "RG8" : f == need[4] ? "R16F" : "R8"; break; } }
        g_avail.ok[U_FSR2] = fl11 && !miss && !g_fsr2Failed;
        g_avail.why[U_FSR2] = !fl11 ? "no compute shader 5.0" : miss ? std::string("no typed UAV loads of ") + miss : g_fsr2Failed ? g_fsr2Why : std::string();
    }
    {   // DLSS: NVIDIA adapter + NGX runtime of the driver + nvngx_dlss runtime file; Windows = NGX D3D11, Linux = NGX Vulkan (DXVK interop)
        UINT vendor; const std::string nm = adapterInfo(vendor); bool ngx = false; std::string where;
#if defined(__linux__)
        if (void* h = dlopen("libnvidia-ngx.so.1", RTLD_LAZY | RTLD_LOCAL)) { ngx = true; dlclose(h); where = "libnvidia-ngx.so.1"; }
#else
        wchar_t p[MAX_PATH] = {}; DWORD n = sizeof p;
        if (RegGetValueW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\NVIDIA Corporation\\Global\\NGXCore", L"FullPath", RRF_RT_REG_SZ, nullptr, p, &n) == ERROR_SUCCESS && p[0]) { ngx = true; where = "NGXCore"; }
#endif
        const bool nv = vendor == 0x10DE || nm.find("NVIDIA") != std::string::npos;   // DXVK hides NVIDIA's vendor id (dxgi.hideNvidiaGpu) unless told not to
        const bool rtx = nv && (nm.find("RTX") != std::string::npos);
        g_avail.ok[U_DLSS] = false;
        std::string& why = g_avail.why[U_DLSS];
        why = !nv ? "not an NVIDIA GPU (" + nm + ")" : !rtx ? "no tensor cores (" + nm + ")" : !ngx ? "NGX runtime of the driver not found" : g_dlssFailed ? g_dlssWhy : "";
#if defined(BSP_DLSS)
        // dlss_linux 23/12: cheap checks first (GPU name, the driver's NGX, the runtime file), in every probe, so the menu's caps word offers DLSS
        // without starting NGX; NGX itself (init + SuperSampling.Available, ~100 ms) only runs when DLSS is asked
        std::wstring rtDir; std::string rtWhere;
        if (why.empty() && !dlssRuntime(rtDir, rtWhere))
#if defined(__linux__)
            why = "DLSS runtime libnvidia-ngx-dlss.so not found in " + rtWhere;
#else
            why = "DLSS runtime nvngx_dlss.dll not found in " + rtWhere;
#endif
        if (why.empty() && g_want != U_DLSS) { g_avail.ok[U_DLSS] = true; why = "available (NGX starts when DLSS is chosen)"; }
        else if (why.empty() && (planted & (1 << U_DLSS))) why = "probe failed (plant)";
        else if (why.empty()) {
#if defined(__linux__)
            // DXVK-native drops VK_NVX_binary_import / VK_NVX_image_view_handle unless DXVK_NATIVE_NVX=1 (our DXVK patch): NGX would not start, and
            // its init on such a device is not worth the risk; bsp.sh sets the variable when DLSS is chosen, so a missing one is a clean fallback
            const char* nvx = getenv("DXVK_NATIVE_NVX");
            if (!nvx || strcmp(nvx, "1") != 0) why = "DXVK started without VK_NVX extensions (DXVK_NATIVE_NVX=1, bsp.sh sets it when DLSS is chosen)";
            else
#endif
            {
                const std::wstring data = ::g_out.empty() ? std::wstring(L".") : ::g_out.wstring();
                if (g_dlss.init(dev.Get(), data, rtDir)) g_avail.ok[U_DLSS] = true; else why = g_dlss.why;
            }
        }
#else
        if (why.empty()) why = "GPU + NGX ok, but this build has no DLSS (BSP_DLSS off: NVIDIA SDK not on the build machine)";
#endif
    }
    for (int i = U_FSR1; i < U_COUNT; i++) if (planted & (1 << i)) { g_avail.ok[i] = false; g_avail.why[i] = "probe failed (plant upscaler_probe_fail)"; }
}
static void writeCaps() { if (H) H->reserved[kUpscalerCapsIndex] = capsWord(g_avail, g_run); }
// dlss_linux 23/12: THE line of a DLSS fallback, once a session (grep "temporal: DLSS fallback:"): DLSS was asked and something else runs, at start
// (configure) or when it failed to start at run time (dlssEvaluate). The probe lines and "upscaler X asked, Y runs" stay as they are.
static void dlssFallback() {
    if (g_want != U_DLSS || g_run == U_DLSS || g_dlssFallbackLogged) return;
    g_dlssFallbackLogged = true; Log("temporal: DLSS fallback: %s; %s runs", g_avail.why[U_DLSS].empty() ? "unavailable" : g_avail.why[U_DLSS].c_str(), upscalerName(g_run));
}

static void makeObjects() {   // shaders, buffers, states (precompiled bytecode: cheap); the TAA probe needs the shaders
    if (!vsFull) {
        dev->CreateVertexShader(g_tmpVsFull, sizeof g_tmpVsFull, nullptr, &vsFull); dev->CreatePixelShader(g_tmpPsCameraMv, sizeof g_tmpPsCameraMv, nullptr, &psMv);
        dev->CreateVertexShader(g_tmpVsObjF, sizeof g_tmpVsObjF, nullptr, &vsObj[0]); dev->CreateVertexShader(g_tmpVsObjI, sizeof g_tmpVsObjI, nullptr, &vsObj[1]);
        dev->CreateVertexShader(g_tmpVsObjU, sizeof g_tmpVsObjU, nullptr, &vsObj[2]); dev->CreatePixelShader(g_tmpPsObjVel, sizeof g_tmpPsObjVel, nullptr, &psObj);
        dev->CreatePixelShader(g_tmpPsReactive, sizeof g_tmpPsReactive, nullptr, &psReact); dev->CreatePixelShader(g_tmpPsTaa, sizeof g_tmpPsTaa, nullptr, &psTaa); dev->CreatePixelShader(g_tmpPsSeaMask, sizeof g_tmpPsSeaMask, nullptr, &psSea); dev->CreatePixelShader(g_tmpPsRigidVel, sizeof g_tmpPsRigidVel, nullptr, &psRigid);
        D3D11_BUFFER_DESC b{288, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0}; dev->CreateBuffer(&b, nullptr, &cb);
        D3D11_BUFFER_DESC o{304, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0}; dev->CreateBuffer(&o, nullptr, &cbObj);
        D3D11_BUFFER_DESC g{96, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0}; dev->CreateBuffer(&g, nullptr, &cbRigid);
        D3D11_DEPTH_STENCIL_DESC dd{}; dd.DepthEnable = TRUE; dd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO; dd.DepthFunc = D3D11_COMPARISON_LESS_EQUAL; dev->CreateDepthStencilState(&dd, &dsLe);
        D3D11_RASTERIZER_DESC rd{}; rd.FillMode = D3D11_FILL_SOLID; rd.CullMode = D3D11_CULL_NONE; rd.DepthClipEnable = TRUE; dev->CreateRasterizerState(&rd, &rsObj);
        D3D11_SAMPLER_DESC sd{}; sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR; sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP; sd.MaxLOD = D3D11_FLOAT32_MAX; dev->CreateSamplerState(&sd, &smpLin);
        sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_WRAP; dev->CreateSamplerState(&sd, &smpWrap);
        for (auto& s : g_st) { D3D11_QUERY_DESC q{D3D11_QUERY_TIMESTAMP_DISJOINT, 0}, t{D3D11_QUERY_TIMESTAMP, 0}; dev->CreateQuery(&q, &s.dj); dev->CreateQuery(&t, &s.a); dev->CreateQuery(&t, &s.b); }
    }
}
// dlss_linux 23/12: no temporal backend asked (upscaler off / fsr1, dlss off): nothing of this module runs per frame and the picture is as before,
// but the Options menu still needs the caps word to offer TAA / FSR 2 / DLSS (before, the word stayed invalid and Linux never offered DLSS).
// One probe at start: DLSS is not asked, so only its cheap checks run (NGX is not started). running = 0 (off) or 1 (fsr1) for the word.
void publishCaps(int running, int probeFail) {
    g_want = std::clamp(running, (int)U_OFF, (int)U_FSR1); makeObjects();
    g_planted = probeFail; probe(probeFail);
    Log("temporal: no temporal backend (upscaler %s); for the menu: taa %s, fsr2 %s, dlss %s%s%s", upscalerName(g_want), g_avail.ok[U_TAA] ? "available" : "unavailable",
        g_avail.ok[U_FSR2] ? "available" : "unavailable", g_avail.ok[U_DLSS] ? "available" : "unavailable", g_avail.why[U_DLSS].empty() ? "" : " - ", g_avail.why[U_DLSS].c_str());
    if (H) H->reserved[kUpscalerCapsIndex] = capsWord(g_avail, g_want);   // stays: endFrame (writeCaps) does not run without a temporal backend
}

int configure(int want, int quality, int probeFail, int alphaPct, int reactivePct, int objectPx1000) {
    g_want = want; g_quality = std::clamp(quality, 0, (int)Q_COUNT - 1);
    g_alpha = std::clamp(alphaPct, 2, 50) / 100.f; g_reactGain = std::clamp(reactivePct, 0, 1000) / 100.f; g_objects = objectPx1000 > 0; g_objPx = objectPx1000 / 1000.f;
    makeObjects();
    g_planted = probeFail; probe(probeFail);
    std::string chain; g_run = resolve(want, g_avail, &chain);
    for (int i = U_FSR1; i < U_COUNT; i++) Log("temporal: probe %s: %s%s%s", upscalerName(i), g_avail.ok[i] ? "available" : "unavailable", g_avail.why[i].empty() ? "" : " - ", g_avail.why[i].c_str());
    Log("temporal: upscaler %s asked, %s runs%s%s; quality %s (render %.0f%%), TAA alpha %.2f, reactive gain %.1f, object vectors %d (from %.3f px)", upscalerName(want), upscalerName(g_run),
        g_run != want ? ", fallback " : "", g_run != want ? chain.c_str() : "", qualityName(g_quality), 100.f / qualityRatio(g_quality), g_alpha, g_reactGain, (int)g_objects, g_objPx);
    dlssFallback();
    writeCaps();
    return g_run;
}

// shimmer 25.12: D3D11 wants colour and depth of one size, so a scene drawn below 100 % goes into a proxy depth (bindTargets). This module read the game's
// full-size depth, into which nothing was drawn then: 1.0 everywhere = the second half of the ghosts told at DepthKeep.
static uint32_t g_sdFrame = ~0u;
static void sceneDepth() {
    g_sdFrame = g_frame; g_sd = g_boundDepth; Res* d = surfRes(DS);
    if (g_plantDepth == 2 && d) { g_sd.tex = (ID3D11Texture2D*)d->tex.Get(); g_sd.srv = d->srv; g_sd.dsv = dsvOf(DS); g_sd.w = d->w11; g_sd.h = d->h11; g_sd.samples = d->samples; }
}
static void lookDepth() {   // now and then: is g_sd what the graphics card has bound for this scene draw?
    static uint32_t n; if ((n++ & 255) != 0) return;
    ComPtr<ID3D11DepthStencilView> v; ctx->OMGetRenderTargets(0, nullptr, &v); if (!v) return; ComPtr<ID3D11Resource> r; v->GetResource(&r); g_depthLooks++; if (r.Get() != g_sd.tex.Get()) g_depthWrong++;
}
// ---- per draw (prepareDraw, after the targets are bound): main-view test, jitter, camera, depth, opaque copy
static bool isScenePass(uint8_t p) { return p == P_WORLD || p == P_OCEAN || p == P_SKY || p == P_PARTICLE || p == P_UNDERWATER; }
void onDraw(const Shader& vs, const Shader& ps, D3D11_VIEWPORT& v) {
    g_mainDraw = false;
    Res* rt = surfRes(RT[0]);
    if (!rt || rt->w != g_bbW || rt->h != g_bbH || VP.Width != (float)g_bbW || VP.Height != (float)g_bbH || !isScenePass(ps.pass)) return;
    g_mainDraw = true; g_mainPass = ps.pass;
    if (g_frameSeen != g_frame) {   // first scene draw of this frame
        g_frameSeen = g_frame; g_mipBias = temporal::mipBiasRatio(g_run, (float)screenSize().w / std::max(1u, temporal::renderSize2({g_bbW, g_bbH}, g_rscale).w)) * g_mipShare;   // (g_run can fall back in the middle of a session)
        if (objMv.rtv) { const float z[4] = {}; ctx->ClearRenderTargetView(objMv.rtv.Get(), z); }
    }
    if (surfRes(DS) && (g_sdFrame != g_frame || (ps.pass == P_WORLD && g_camFrame != g_frame))) sceneDepth();
    v.TopLeftX += g_jx; v.TopLeftY += g_jy;
    if (RS[D3DRS_ZENABLE] && RS[D3DRS_ZWRITEENABLE] && (ps.pass == P_WORLD || ps.pass == P_OCEAN) && surfRes(DS) == g_depthRes) { g_zFrame = g_frame; lookDepth(); }
    if (ps.pass == P_WORLD && g_camFrame != g_frame) {   // camera of the frame: the first world draw with a known view-projection
        static bool tried; if (g_vsRegs.empty() && !tried) { tried = true; loadVsRegs(); }
        auto rg = g_vsRegs.find(vs.name);
        if (rg != g_vsRegs.end() && rg->second.vp >= 0 && rg->second.vp <= 252 && !camRelativeVs(vs.name)) {
            memcpy(g_vpCur.m, VSC[rg->second.vp], 64);
            if (finite(g_vpCur)) {
                g_haveCur = true; g_camFrame = g_frame; g_depthSurf = DS; g_depthRes = surfRes(DS);
                if (g_frame >= g_camLogAt) {   // eye solved from the view-projection (x = y = w = 0) against c6: equal = world-space matrices, eye 0 = camera-relative
                    g_camLogAt = g_frame + 1800; M4 inv; float e[3] = {NAN, NAN, NAN};
                    if (inverse(g_vpCur, inv)) { const float o[4] = {0, 0, 1, 0}; float p[4]; xform(inv, o, p); /* the eye is the point with clip x = y = w = 0 */ if (p[3] != 0) for (int i = 0; i < 3; i++) e[i] = p[i] / p[3]; }
                    Log("temporal: camera frame %u vs %s (c%d), eye from vp (%g %g %g), c6 (%g %g %g), depth surface %u (%ux%u, samples %u)", g_frame, vs.name.c_str(), rg->second.vp, e[0], e[1], e[2],
                        VSC[6][0], VSC[6][1], VSC[6][2], DS, g_sd.w, g_sd.h, g_sd.samples);
                }
            }
        }
    }
    // the opaque picture: copied before each run of particle draws that follows other scene draws (22/12, big: the game draws ships and sea
    // after particles too, so a copy before the FIRST particle made whole ships reactive and FSR2 kept no history on them). The reactive mask is
    // then |final - picture before the last particle run|: particles drawn after the last opaque draw.
    const bool opaqueRun = ps.pass != P_PARTICLE;
    if (g_runFrame != g_frame) { g_runFrame = g_frame; g_lastOpaqueRun = true; g_copiesThis = 0; }
    if (!opaqueRun && g_lastOpaqueRun && g_copiesThis < 8 && rt->tex && rt->samples <= 1 && rt->type != RT_CUBE) {
        D3D11_TEXTURE2D_DESC d; ((ID3D11Texture2D*)rt->tex.Get())->GetDesc(&d);
        if (d.MipLevels == 1 && d.ArraySize == 1 && mk(opaque, d.Width, d.Height, d.Format, rt->fm.lin)) {
            ctx->CopyResource(opaque.t.Get(), rt->tex.Get()); g_opaqueFrame = g_frame; g_finalRes = g_surf[RT[0]].res; g_copiesThis++; g_opaqueCopies++; }
    }
    if (opaqueRun && g_opaqueFrame == g_frame) g_opaqueAfter++;   // scene draws after a copy (diagnostic)
    g_lastOpaqueRun = opaqueRun;
}

// ---- per indexed draw, after it was issued: object velocity of a moved mesh
// look_dlss 24.12: the vectors of the moved meshes are drawn together, not one by one between the game's draws. Each used to switch to the vector target and
// back and then bind everything again: 424 meshes a frame in IJN11 = 848 render passes. They are drawn at the resolve, and before anything that changes what
// they stand on: a sea draw (it writes the same picture), a depth clear, an upload into one of their buffers. Against the finished depth buffer a mesh that a
// later draw hides leaves no vector behind on it (before, it did).
struct ObjCB { float curW[16], prevW[16], curVP[16], prevVP[16], scale[4], offset[4], fix[4]; };
static_assert(sizeof(ObjCB) == 304, "ObjCB");
struct ObjDraw { ComPtr<ID3D11Buffer> vb, ib; ComPtr<ID3D11DepthStencilView> dsv; ID3D11InputLayout* il; UINT slot, stride, off; DXGI_FORMAT ibFmt; D3D11_PRIMITIVE_TOPOLOGY topo; D3D11_VIEWPORT vp; D3D11_RECT sc; int variant; UINT n, start; INT base; ObjCB c; };
static std::vector<ObjDraw> g_objPend; static uint32_t g_objSerial = 1; static ComPtr<ID3D11Buffer> cbObjRing;   // g_objSerial: Res::objPend of a buffer in g_objPend
static constexpr uint32_t kObjMax = 1024, kObjStep = 512;   // bytes a mesh: D3D11.1 binds constants by offset in steps of 256
void objFlush() {
    if (g_objPend.empty()) return;
    bool ring = g_cbOffsets && ctx1;
    if (ring && !cbObjRing) { D3D11_BUFFER_DESC b{kObjMax * kObjStep, D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0}; if (FAILED(dev->CreateBuffer(&b, nullptr, &cbObjRing))) cbObjRing.Reset(); }
    D3D11_MAPPED_SUBRESOURCE ms; ring = ring && cbObjRing && SUCCEEDED(ctx->Map(cbObjRing.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms));
    if (ring) { for (size_t i = 0; i < g_objPend.size(); i++) memcpy((uint8_t*)ms.pData + i * kObjStep, &g_objPend[i].c, sizeof(ObjCB)); ctx->Unmap(cbObjRing.Get(), 0); }
    ctx->OMSetBlendState(bsOff.Get(), nullptr, 0xFFFFFFFF); ctx->OMSetDepthStencilState(dsLe.Get(), 0); ctx->RSSetState(rsObj.Get()); ctx->PSSetShader(psObj.Get(), nullptr, 0);
    if (!ring) ctx->VSSetConstantBuffers(0, 1, cbObj.GetAddressOf());
    const ObjDraw* l = nullptr;
    for (size_t i = 0; i < g_objPend.size(); i++) {
        const ObjDraw& o = g_objPend[i];
        if (!l || l->dsv != o.dsv) { ID3D11RenderTargetView* r = objMv.rtv.Get(); ctx->OMSetRenderTargets(1, &r, o.dsv.Get()); }
        if (!l || memcmp(&l->vp, &o.vp, sizeof o.vp)) ctx->RSSetViewports(1, &o.vp);
        if (!l || memcmp(&l->sc, &o.sc, sizeof o.sc)) ctx->RSSetScissorRects(1, &o.sc);
        if (!l || l->il != o.il) ctx->IASetInputLayout(o.il);
        if (!l || l->variant != o.variant) ctx->VSSetShader(vsObj[o.variant].Get(), nullptr, 0);
        if (!l || l->topo != o.topo) ctx->IASetPrimitiveTopology(o.topo);
        if (!l || l->vb != o.vb || l->slot != o.slot || l->stride != o.stride || l->off != o.off) { ID3D11Buffer* b = o.vb.Get(); ctx->IASetVertexBuffers(o.slot, 1, &b, &o.stride, &o.off); }
        if (!l || l->ib != o.ib || l->ibFmt != o.ibFmt) ctx->IASetIndexBuffer(o.ib.Get(), o.ibFmt, 0);
        if (ring) { const UINT first = (UINT)i * kObjStep / 16, num = kObjStep / 16; ctx1->VSSetConstantBuffers1(0, 1, cbObjRing.GetAddressOf(), &first, &num); }
        else ctx->UpdateSubresource(cbObj.Get(), 0, nullptr, &o.c, 0, 0);
        ctx->DrawIndexed(o.n, o.start, o.base); l = &o;
    }
    g_objPend.clear(); g_objSerial++; g_objBatches++;
    invalidateBinds();   // the next game draw binds everything again (prepareDraw)
}
// before a sea draw is prepared: its mask goes over the vectors of the meshes drawn so far, as in the game's order
void beforeDrawIdx() {
    if (g_objPend.empty()) return;
    static uint32_t ps = ~0u, fr = ~0u; static bool sea; if (ps != curPS || fr != g_frame) { ps = curPS; fr = g_frame; auto i = g_shaders.find(curPS); sea = i != g_shaders.end() && i->second.pass == P_OCEAN; }
    if (sea) objFlush();
}
void beforeDepthClear() {
    Res* d = surfRes(DS); Res* t = surfRes(RT[0]); if (!d || d != g_depthRes || !t || t->w != g_bbW || t->h != g_bbH) return;   // (the same game depth serves other targets through other proxies)
    if (!g_objPend.empty()) objFlush();
    if (g_camFrame != g_frame || g_zFrame != g_frame) return;   // nothing of this frame's scene in it
    g_zFrame = ~0u; g_emptyFrame = g_frame;
    if (g_plantDepth == 1 || !g_sd.tex || !g_sd.srv || g_sd.samples > 1) return;
    ID3D11Texture2D* src = g_sd.tex.Get(); D3D11_TEXTURE2D_DESC a, b{}; src->GetDesc(&a); if (g_dk.t) g_dk.t->GetDesc(&b);
    if (!g_dk.srv || a.Width != b.Width || a.Height != b.Height || a.Format != b.Format) {
        g_dk = DepthKeep{}; a.MipLevels = a.ArraySize = 1; a.Usage = D3D11_USAGE_DEFAULT; a.CPUAccessFlags = 0; a.MiscFlags = 0;
        D3D11_SHADER_RESOURCE_VIEW_DESC v; g_sd.srv->GetDesc(&v);
        if (FAILED(dev->CreateTexture2D(&a, nullptr, &g_dk.t)) || FAILED(dev->CreateShaderResourceView(g_dk.t.Get(), &v, &g_dk.srv))) { g_dk = DepthKeep{}; WARN_ONCE("tmpdepth", "temporal: no copy of the scene depth (%ux%u)", a.Width, a.Height); return; }
    }
    ID3D11RenderTargetView* none = nullptr; ctx->OMSetRenderTargets(1, &none, nullptr); ctx->CopyResource(g_dk.t.Get(), src); invalidateBinds();
    g_dk.of = src; g_dk.frame = g_frame; g_emptyFrame = ~0u;
}
// the depth of the scene for the vectors and the upscaler: the kept copy, unless the scene went on after that clear
static ID3D11ShaderResourceView* depthForResolve() {
    if (g_zFrame != g_frame && g_dk.frame == g_frame && g_dk.of == g_sd.tex.Get()) { g_depthKept++; return g_dk.srv.Get(); }
    if (g_zFrame != g_frame && g_emptyFrame == g_frame) g_depthEmpty++; else g_depthLive++;
    return g_sd.srv.Get();
}
void beforeUpload(const Res* r) { if (r && r->objPend == g_objSerial) objFlush(); }

static ID3D11InputLayout* objLayout(int& variant, uint32_t& stream) {
    std::vector<D3DVERTEXELEMENT9> fv; const std::vector<D3DVERTEXELEMENT9>* decl = nullptr;
    if (curDecl) { auto d = g_decls.find(curDecl); if (d == g_decls.end()) return nullptr; decl = &d->second; } else if (curFVF) { fv = fvfDecl(curFVF); decl = &fv; } else return nullptr;
    const D3DVERTEXELEMENT9* pe = nullptr; for (auto& e : *decl) if (e.Usage == D3DDECLUSAGE_POSITION && e.UsageIndex == 0) { pe = &e; break; }
    if (!pe || pe->Stream >= 16 || (FREQ[pe->Stream] & 0xC0000000u)) return nullptr;
    const char* it; const DXGI_FORMAT f = declFormat(pe->Type, &it); if (f == DXGI_FORMAT_UNKNOWN || pe->Type == D3DDECLTYPE_D3DCOLOR) return nullptr;
    stream = pe->Stream; variant = !it ? 0 : it[0] == 'u' ? 2 : 1;
    const uint64_t key = ((uint64_t)pe->Stream << 48) ^ ((uint64_t)pe->Offset << 32) ^ ((uint64_t)f << 8) ^ (uint64_t)variant;
    auto& L = g_il[key];
    if (!L) {
        const D3D11_INPUT_ELEMENT_DESC e{"POSITION", 0, f, pe->Stream, pe->Offset, D3D11_INPUT_PER_VERTEX_DATA, 0};
        const void* bc = variant == 0 ? (const void*)g_tmpVsObjF : variant == 1 ? (const void*)g_tmpVsObjI : (const void*)g_tmpVsObjU;
        const size_t n = variant == 0 ? sizeof g_tmpVsObjF : variant == 1 ? sizeof g_tmpVsObjI : sizeof g_tmpVsObjU;
        if (FAILED(dev->CreateInputLayout(&e, 1, bc, n, &L))) { Log("temporal: object input layout for decl type %u failed", pe->Type); return nullptr; }
    }
    return L.Get();
}
// does a mesh's own motion show? points of its frame (origin, 50 units along x and z) through last frame's camera, both matrices; pixels
static float ownMotion(const float world[16], const float prev[16]) {
    float d = 0;
    static const float kPts[3][2] = {{0.f, 0.f}, {50.f, 0.f}, {0.f, 50.f}};
    for (const auto& q : kPts) {
        float a[3], b[3]; for (int i = 0; i < 3; i++) { a[i] = world[i * 4] * q[0] + world[i * 4 + 2] * q[1] + world[i * 4 + 3]; b[i] = prev[i * 4] * q[0] + prev[i * 4 + 2] * q[1] + prev[i * 4 + 3]; }
        float ua, va, za, ub, vb, zb; if (!project(g_vpPrev, a, ua, va, za) || !project(g_vpPrev, b, ub, vb, zb)) return 1e9f;
        d = std::max(d, std::max(std::fabs(ua - ub) * VP.Width * g_vsx, std::fabs(va - vb) * VP.Height * g_vsy));
    }
    return d;
}
// shimmer 25.12: the *indexed* vertex shaders (all 120 keep their 3x4 matrices from c77 on) had no vectors, so rails, rigging and guns of a moving ship were smeared.
// The parts of one draw belong to one ship and move with it: the motion of the first matrix is taken for all (a turret that turns meanwhile is off by its own turn).
static constexpr int kPalette = 77;
struct RigidCB { float m[16], size[4], jit[4]; }; static_assert(sizeof(RigidCB) == 96, "RigidCB");
static uint64_t g_rigidDraws, g_rigidStill, g_rigidNew;
static void rigidVector(const DrawIdxRec& d, int vpReg) {
    float world[16] = {}, prev[16]; memcpy(world, VSC[kPalette], 48); world[15] = 1.f;
    const uint32_t k[8] = {STREAM[0].id, STREAM[0].off, curIB, d.startIndex, d.primCount, (uint32_t)d.baseVertex, curVS ^ 0x80000000u, curDecl ? curDecl : curFVF};
    if (!g_tracker.track(fnv(k, sizeof k), world, prev) || !g_havePrev) { g_rigidNew++; return; }
    if (sameWorld(prev, world) || ownMotion(world, prev) < g_objPx) { g_rigidStill++; return; }
    if (!psRigid || !cbRigid || g_sdFrame != g_frame || surfRes(DS) != g_depthRes || !mk(objMv, g_sd.w, g_sd.h, DXGI_FORMAT_R32G32B32A32_FLOAT)) { g_objSkipped++; return; }
    M4 v, m; memcpy(v.m, VSC[vpReg], 64); if (!rigidReprojection(world, prev, v, g_vpPrev, m)) { g_objSkipped++; return; }
    RigidCB r{}; memcpy(r.m, m.m, 64);
    const float rw = VP.Width * g_vsx, rh = VP.Height * g_vsy; r.size[0] = rw; r.size[1] = rh; r.size[2] = 1.f / rw; r.size[3] = 1.f / rh; r.jit[0] = g_jx; r.jit[1] = g_jy;
    ctx->UpdateSubresource(cbRigid.Get(), 0, nullptr, &r, 0, 0);
    ID3D11RenderTargetView* rt = objMv.rtv.Get(); ctx->OMSetRenderTargets(1, &rt, g_sd.dsv.Get());
    ctx->OMSetBlendState(bsOff.Get(), nullptr, 0xFFFFFFFF); ctx->OMSetDepthStencilState(dsLe.Get(), 0); ctx->RSSetState(rsObj.Get());
    ctx->PSSetShader(psRigid.Get(), nullptr, 0); ctx->PSSetConstantBuffers(0, 1, cbRigid.GetAddressOf());
    ctx->DrawIndexed(vertsFor(d.type, d.primCount), d.startIndex, d.baseVertex); g_rigidDraws++;
    invalidateBinds();
}
void afterDrawIdx(const DrawIdxRec& d, uint32_t inst) {
    if (g_mainDraw && g_mainPass == P_OCEAN && inst == 1 && psSea && g_v.oceanV5) {   // sea surface mask: the game's VS / layout / buffers stay bound, only PS + target change
        Res* ds = surfRes(DS); ID3D11DepthStencilView* dsv = g_sdFrame == g_frame ? g_sd.dsv.Get() : nullptr;
        if (ds && dsv && ds == g_depthRes && mk(objMv, g_sd.w, g_sd.h, DXGI_FORMAT_R32G32B32A32_FLOAT)) {
            ID3D11RenderTargetView* r = objMv.rtv.Get(); ctx->OMSetRenderTargets(1, &r, dsv);
            ctx->OMSetBlendState(bsOff.Get(), nullptr, 0xFFFFFFFF); ctx->OMSetDepthStencilState(dsLe.Get(), 0); ctx->RSSetState(rsObj.Get());
            ctx->PSSetShader(psSea.Get(), nullptr, 0);
            ctx->DrawIndexed(vertsFor(d.type, d.primCount), d.startIndex, d.baseVertex); g_seaDraws++;
            invalidateBinds();
        }
        return;
    }
    if (!g_mainDraw || g_mainPass != P_WORLD || !g_objects || !g_quickVs || inst != 1 || !g_haveCur || g_camFrame != g_frame) return;
    const Shader& vs = *g_quickVs;
    auto rg = g_vsRegs.find(vs.name);
    if (rg == g_vsRegs.end()) return;
    const VsRegs& R = rg->second;
    if (R.world < 0 && R.vp >= 0 && R.vp <= 252 && R.skinned && vs.name.find("indexed") != std::string::npos && g_plantDepth != 3) { rigidVector(d, R.vp); return; }
    if (R.world < 0 || R.world > 252 || R.vp < 0 || R.vp > 252 || R.skinned || R.moved || camRelativeVs(vs.name)) return;
    float world[16]; memcpy(world, VSC[R.world], 64);
    const uint32_t k[8] = {STREAM[0].id, STREAM[0].off, curIB, d.startIndex, d.primCount, (uint32_t)d.baseVertex, curVS, curDecl ? curDecl : curFVF};
    float prev[16]; const bool had = g_tracker.track(fnv(k, sizeof k), world, prev);
    g_tracked++;
    if (!had || sameWorld(prev, world) || !g_havePrev) return;   // still (camera vector is right) or new (no history)
    if (ownMotion(world, prev) < g_objPx) { g_objSmall++; return; }   // only where the object's own motion shows
    if (g_movedLogged < 6) { g_movedLogged++; Log("temporal: moved mesh frame %u vs %s (world c%d): translation (%g %g %g) <- (%g %g %g), eye c6 (%g %g %g)", g_frame, vs.name.c_str(), R.world,
                                                  world[3], world[7], world[11], prev[3], prev[7], prev[11], VSC[6][0], VSC[6][1], VSC[6][2]); }
    int variant; uint32_t il_stream = 0; ID3D11InputLayout* il = objLayout(variant, il_stream);
    if (!il || !psObj || !vsObj[variant]) { g_objSkipped++; return; }
    Res* ds = surfRes(DS); ID3D11DepthStencilView* dsv = g_sdFrame == g_frame ? g_sd.dsv.Get() : nullptr;
    if (!ds || !dsv || ds != g_depthRes || !mk(objMv, g_sd.w, g_sd.h, DXGI_FORMAT_R32G32B32A32_FLOAT)) { g_objSkipped++; return; }
    Res* vb = res(STREAM[il_stream].id); Res* ib = res(curIB); if (!vb || !vb->buf || !ib || !ib->buf) { g_objSkipped++; return; }
    if (g_objPend.size() >= kObjMax) objFlush();
    g_objPend.emplace_back(); ObjDraw& o = g_objPend.back(); ObjCB& c = o.c;
    memcpy(c.curW, world, 64); memcpy(c.prevW, prev, 64); memcpy(c.curVP, VSC[R.vp], 64); memcpy(c.prevVP, g_vpPrev.m, 64);
    for (int i = 0; i < 4; i++) { c.scale[i] = R.scale >= 0 ? VSC[R.scale][i] : 1.f; c.offset[i] = R.offset >= 0 ? VSC[R.offset][i] : 0.f; }
    c.fix[0] = VP.Width > 0 ? 1.f / (VP.Width * g_vsx) : 0.f; c.fix[1] = VP.Height > 0 ? -1.f / (VP.Height * g_vsy) : 0.f; c.fix[2] = c.fix[3] = 0;
    o.vb = vb->buf; o.ib = ib->buf; o.dsv = dsv; o.il = il; o.variant = variant; o.slot = il_stream; o.stride = STREAM[il_stream].stride; o.off = STREAM[il_stream].off;
    o.ibFmt = ib->ibFmt == D3DFMT_INDEX32 ? DXGI_FORMAT_R32_UINT : DXGI_FORMAT_R16_UINT; o.vp = g_b.vp; o.sc = g_b.sc; o.topo = g_b.topo;
    o.n = vertsFor(d.type, d.primCount); o.start = d.startIndex; o.base = d.baseVertex; vb->objPend = ib->objPend = g_objSerial;
    g_objDraws++;
}

// ---- resolve at the screen pass: scene = the game's screen texture (tone-mapped, render size), display = its D3D9 size
static void fullPass(ID3D11PixelShader* ps, T2& out, std::initializer_list<ID3D11ShaderResourceView*> srvs) {
    ID3D11RenderTargetView* r = out.rtv.Get(); ctx->OMSetRenderTargets(1, &r, nullptr);
    D3D11_VIEWPORT vp{0, 0, (float)out.w, (float)out.h, 0, 1}; ctx->RSSetViewports(1, &vp); D3D11_RECT sc{0, 0, (LONG)out.w, (LONG)out.h}; ctx->RSSetScissorRects(1, &sc);
    ctx->OMSetBlendState(bsOff.Get(), nullptr, 0xFFFFFFFF); ctx->OMSetDepthStencilState(dsOff.Get(), 0); ctx->RSSetState(rsBlit.Get());
    ctx->IASetInputLayout(nullptr); ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ctx->VSSetShader(vsFull.Get(), nullptr, 0); ctx->PSSetShader(ps, nullptr, 0); ctx->PSSetConstantBuffers(0, 1, cb.GetAddressOf());
    ctx->PSSetShaderResources(0, (UINT)srvs.size(), srvs.begin()); ctx->PSSetSamplers(0, 1, smpLin.GetAddressOf());
    ctx->Draw(3, 0);
    ID3D11ShaderResourceView* z[8] = {}; ctx->PSSetShaderResources(0, 8, z);
}
// camera near / far (distance along the view axis) and vertical field of view from the inverse view-projection (FSR2 linearises depth with them)
static bool cameraShape(const M4& inv, float& nearD, float& farD, float& fovY) {
    auto at = [&](double x, double y, double z, double o[3]) { float in[4] = {(float)x, (float)y, (float)z, 1.f}, w[4]; xform(inv, in, w); if (!(std::fabs(w[3]) > 1e-12f)) return false;
        for (int k = 0; k < 3; k++) o[k] = w[k] / (double)w[3]; return true; };
    double c0[3], c1[3], e0[3], e1[3], t0[3], b0[3];
    if (!at(0, 0, 0, c0) || !at(0, 0, 0.5, c1) || !at(0.8, 0.6, 0, e0) || !at(0.8, 0.6, 0.5, e1) || !at(0, 1, 0, t0) || !at(0, -1, 0, b0)) return false;
    // eye = where the centre ray and a corner ray meet (closest point of two lines)
    double u[3], v[3], w0[3]; for (int k = 0; k < 3; k++) { u[k] = c0[k] - c1[k]; v[k] = e0[k] - e1[k]; w0[k] = c1[k] - e1[k]; }
    auto dot = [](const double* a, const double* b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; };
    const double a = dot(u, u), b = dot(u, v), c = dot(v, v), d = dot(u, w0), e = dot(v, w0), den = a * c - b * b;
    if (!(std::fabs(den) > 1e-18 * a * c)) return false;
    const double sc = (b * e - c * d) / den; double eye[3]; for (int k = 0; k < 3; k++) eye[k] = c1[k] + sc * u[k];
    double fwd[3]; for (int k = 0; k < 3; k++) fwd[k] = c0[k] - eye[k]; const double nl = std::sqrt(dot(fwd, fwd)); if (!(nl > 0)) return false;
    double far1[3]; if (!at(0, 0, 1.0 - 1e-7, far1)) return false; double fd[3]; for (int k = 0; k < 3; k++) fd[k] = far1[k] - eye[k];
    double tv[3], bv[3]; for (int k = 0; k < 3; k++) { tv[k] = t0[k] - eye[k]; bv[k] = b0[k] - eye[k]; }
    nearD = (float)nl; farD = (float)(dot(fd, fwd) / nl); fovY = (float)std::acos(std::clamp(dot(tv, bv) / std::sqrt(dot(tv, tv) * dot(bv, bv)), -1.0, 1.0));
    return nearD > 0 && farD > nearD && fovY > 0;
}
// FSR2 2.2.1 on the renderer's device (fsr2_dx11.inl). Inputs: colour (render size, LDR), depth (render area = top left of the native auto depth),
// our motion vectors (uv, unjittered: x render size = pixels), reactive mask, jitter in render pixels (+x right, +y down, AMD's sign).
// A failure to start marks FSR2 unavailable for the session (menu greyed) and the chain goes on (TAA).
static float g_near = 0.1f, g_far = 1000.f, g_fovY = 1.f;
static ID3D11ShaderResourceView* fsr2Evaluate(const UpscaleInputs& in) {
    auto resOf = [](void* srv) { ComPtr<ID3D11Resource> r; if (srv) ((ID3D11ShaderResourceView*)srv)->GetResource(&r); return r; };
    if (!g_fsr2.ready(dev.Get(), ctx.Get(), in.renderW, in.renderH, in.displayW, in.displayH)) {
        g_fsr2Failed = true; g_fsr2Why = "FSR2 did not start: " + g_fsr2.why; g_fsr2.drop();
        probe(g_planted); std::string chain; g_run = temporal::resolve(g_want, g_avail, &chain);
        Log("temporal: %s; %s runs (%s)", g_fsr2Why.c_str(), upscalerName(g_run), chain.c_str()); writeCaps(); return nullptr;
    }
    ComPtr<ID3D11Resource> c = resOf(in.color), d = resOf(in.depth), m = resOf(in.motion), r = resOf(in.reactive);
    FfxFsr2DispatchDescription p{};
    p.commandList = ctx.Get();
    p.color = fsr2dx11::res(c.Get(), (ID3D11ShaderResourceView*)in.color); p.depth = fsr2dx11::res(d.Get(), (ID3D11ShaderResourceView*)in.depth, true);
    p.motionVectors = fsr2dx11::res(m.Get(), (ID3D11ShaderResourceView*)in.motion); p.reactive = fsr2dx11::res(r.Get(), (ID3D11ShaderResourceView*)in.reactive);
    p.output = fsr2dx11::res(g_fsr2.out.Get(), nullptr);
    p.jitterOffset = {in.jitterX, in.jitterY}; p.motionVectorScale = {in.mvScaleX, in.mvScaleY}; p.renderSize = {in.renderW, in.renderH};
    p.enableSharpening = false; p.sharpness = 0.f;   // the renderer's RCAS runs after it (same sharpness key as TAA / FSR1)
    p.frameTimeDelta = in.frameMs; p.preExposure = 1.f; p.reset = in.reset || g_fsr2.fresh; g_fsr2.fresh = false;
    p.cameraNear = g_near; p.cameraFar = g_far; p.cameraFovAngleVertical = g_fovY; p.viewSpaceToMetersFactor = 1.f;
    const FfxErrorCode e = ffxFsr2ContextDispatch(&g_fsr2.ctx, &p);
    if (e != FFX_OK) { if (g_fsr2.b->errors < 4 || g_fsr2Frames % 1800 == 0) Log("temporal: FSR2 dispatch frame %u: error %d %s", g_frame, (int)e, g_fsr2.b->err); g_fsr2.b->err[0] = 0; return nullptr; }
    g_fsr2Frames++;
    return g_fsr2.outSrv.Get();
}
// DLSS evaluate point (without BSP_DLSS probe() keeps it unavailable, so it is never reached). Takes temporal::UpscaleInputs as filled in resolve():
//   DLSS (NVIDIA RTX SDK, E:\BSP_cold\thirdparty\dlss, never in git): Windows NVSDK_NGX_D3D11_Init + NGX_D3D11_CREATE_DLSS_EXT +
//     NGX_D3D11_EVALUATE_DLSS_EXT (InMVScaleX/Y = renderW/H, InJitterOffsetX/Y = g_jx/g_jy); Linux: NGX is Vulkan only -> the DXVK
//     ID3D11VkInteropDevice gives VkImages of the same textures, NVSDK_NGX_VULKAN_* on DXVK's queue.
static long long g_dlssCpu; static uint64_t g_dlssCpuN;   // time of the calling thread in evaluate()
static ID3D11ShaderResourceView* dlssEvaluate(const UpscaleInputs& in) {
#if defined(BSP_DLSS)
    auto resOf = [](void* srv) { ComPtr<ID3D11Resource> r; if (srv) ((ID3D11ShaderResourceView*)srv)->GetResource(&r); return r; };
    ComPtr<ID3D11Resource> c = resOf(in.color), d = resOf(in.depth), m = resOf(in.motion), b = resOf(in.reactive);
    static const float sign = getenv("BSP_DLSS_JSIGN") && atof(getenv("BSP_DLSS_JSIGN")) < 0 ? -1.f : 1.f;   // jitter sign check on big (default = FSR2's convention)
    std::string err;
    const long long t0 = qpc();
    ID3D11ShaderResourceView* o = g_dlss.evaluate(dev.Get(), ctx.Get(), c.Get(), d.Get(), m.Get(), b.Get(), in.renderW, in.renderH, in.displayW, in.displayH, qualityOf(in.renderW, in.displayW), sign * in.jitterX, sign * in.jitterY, in.reset, err);
    if (o && g_dlssFrames) { g_dlssCpu += qpc() - t0; g_dlssCpuN++; }   // (not the first: it makes the feature)
    if (o) {
        if (!g_dlssOnLogged && g_dlss.good) { g_dlssOnLogged = true; Log("temporal: DLSS on: %ux%u -> %ux%u, quality %s", g_dlss.rw, g_dlss.rh, g_dlss.dw, g_dlss.dh, qualityName(g_quality)); }   // grep target: DLSS really ran (NGX confirmed a frame)
        g_dlssFrames++; return o;
    }
    static temporal::DlssWatch watch;
    if (watch.giveUp(g_dlss.feature != nullptr, g_dlss.good)) {   // did not start, or keeps failing: unavailable for the session, the chain goes on (one line: dlssFallback)
        g_dlssFailed = true; g_dlssWhy = (g_dlss.good ? "DLSS stopped: " : "DLSS did not start: ") + err; probe(g_planted); g_run = temporal::resolve(g_want, g_avail);
        dlssFallback(); writeCaps();
    } else if (static uint32_t said; watch.bad == 1 && said++ < 8) Log("temporal: DLSS frame %u: %s", g_frame, err.c_str());
#endif
    (void)in; return nullptr;
}

void screenNote() { g_notes++; }
void noteFinal() { auto it = g_surf.find(RT[0]); if (it != g_surf.end()) { g_finalOutRes = it->second.res; g_finalOutFrame = g_frame; } }   // the game's hdrfinalpass wrote this (tone-mapped) target
// the screen pass without the note: this frame's hdrfinalpass output sampled at slot 0 by a draw into a native-size target (back buffer).
// 22/12 finding: the note comes from own/render/scene_render.cpp drawPicture, and render_scene=0 in clean/replace.ini (and the Linux player's): the
// translated exe function draws the picture on Windows and Linux, so no program sends the note today. This rule serves FSR1 (native screen) and the
// temporal backends alike, on both systems; a note, when render_scene is switched on, still wins (screenPass).
bool sceneShown() { return g_finalOutFrame == g_frame; }   // this frame has a tone-mapped scene picture: it must go through the upscaler
bool screenByShape() {
    if (g_finalOutFrame != g_frame || TEX[0] != g_finalOutRes) return false;
    Res* rt = surfRes(RT[0]); if (!rt || (rt != res(kIdBackBuffer) && (rt->w11 != g_bbW || rt->h11 != g_bbH))) return false;   // (the back buffer has the window's size, scaling 25.12)
    g_shapeScreens++; return true;
}
void screenMiss(Res* scene) {   // the screen pass came but its slot 0 is not the scene picture this module expects
    if (g_screenMiss++ < 4) Log("temporal: screen pass frame %u: slot 0 = %s (%ux%u, rendered %ux%u), back buffer %ux%u: no resolve", g_frame, scene ? "texture" : "nothing",
                              scene ? scene->w : 0, scene ? scene->h : 0, scene ? scene->w11 : 0, scene ? scene->h11 : 0, g_bbW, g_bbH);
}
ID3D11ShaderResourceView* resolve(Res* scene) {
    if (g_resolvedFrame == g_frame) return g_out;   // one resolve per frame (the screen pass may draw more than once)
    g_resolvedFrame = g_frame; g_out = nullptr; objFlush();
    ID3D11Resource* st = nullptr; ID3D11ShaderResourceView* colour = nullptr;
    if (!::resolve(scene, &st, &colour) || !colour) return nullptr;
    const UINT rw = scene->w11, rh = scene->h11, dw = screenSize().w, dh = screenSize().h;   // scaling 25.12: straight to the size of the window
    Stamp& S = g_st[g_frame & 3]; const bool stamp = S.dj && !S.used; if (stamp) { ctx->Begin(S.dj.Get()); ctx->End(S.a.Get()); }
    if (!mk(mv, rw, rh, DXGI_FORMAT_R16G16_FLOAT) || !mk(react, rw, rh, DXGI_FORMAT_R8_UNORM) || !mk(hist[0], dw, dh, DXGI_FORMAT_R16G16B16A16_FLOAT) || !mk(hist[1], dw, dh, DXGI_FORMAT_R16G16B16A16_FLOAT)) return nullptr;
    const bool camOk = g_haveCur && g_camFrame == g_frame;
    const bool depthOk = camOk && g_sdFrame == g_frame && g_sd.srv && g_sd.samples <= 1 && g_sd.w >= rw && g_sd.h >= rh;   // the depth drawn into (sceneDepth); its top left is the render area
    if (depthOk && (!objMv.t || objMv.w != g_sd.w || objMv.h != g_sd.h)) mk(objMv, g_sd.w, g_sd.h, DXGI_FORMAT_R32G32B32A32_FLOAT);
    if (!camOk) g_noCam++; else if (!depthOk) g_noDepth++;
    M4 inv; const bool invOk = camOk && inverse(g_vpCur, inv);
    if (invOk && g_run == U_FSR2) cameraShape(inv, g_near, g_far, g_fovY);
    const bool reset = (g_run == U_TAA && !g_histOk) || g_lastResolved + 1 != g_frame || !g_havePrev || !invOk;   // FSR2 keeps its own history (a new context starts fresh)
    if (reset) g_resets++;
    struct { M4 inv, prev; float size[4], dsize[4], jit[4], misc[4], ocean[4], oceanScale[4]; M4 reproj; } c{};
    c.inv = invOk ? inv : identity(); c.prev = g_havePrev ? g_vpPrev : g_vpCur;
    if (!invOk || !reprojection(g_vpCur, c.prev, c.reproj)) c.reproj = identity();
    const float sz[4] = {(float)rw, (float)rh, 1.f / rw, 1.f / rh}, ds[4] = {(float)dw, (float)dh, 1.f / dw, 1.f / dh}; memcpy(c.size, sz, 16); memcpy(c.dsize, ds, 16);
    c.jit[0] = g_jx; c.jit[1] = g_jy; c.jit[2] = g_alpha; c.jit[3] = reset ? 1.f : 0.f;
    c.misc[0] = g_reactGain; c.misc[1] = 2e-4f; c.misc[2] = depthOk && invOk && g_havePrev ? 1.f : 0.f; c.misc[3] = g_plantDepth == 3 ? 0.f : 0.02f;
    static_assert(sizeof c == 288, "TemporalCB"); ctx->UpdateSubresource(cb.Get(), 0, nullptr, &c, 0, 0);
    ID3D11ShaderResourceView* depth = depthOk ? depthForResolve() : nullptr;
    Res* tile = v5::tileId ? res(v5::tileId) : nullptr;   // V5 sea: the game's wave tile now and its copy of last frame (endFrame)
    const bool seaOk = g_seaDraws && tile && tile->srv && tileP.srv && g_tilePFrame + 1 == g_frame && v5::tileL > 0.f;
    if (seaOk) { c.ocean[0] = 1.f / v5::tileL; c.ocean[1] = 1.f; memcpy(c.oceanScale, v5::waveScale, 12); g_seaFrames++; ctx->UpdateSubresource(cb.Get(), 0, nullptr, &c, 0, 0); }
    ctx->PSSetSamplers(1, 1, smpWrap.GetAddressOf());
    fullPass(psMv.Get(), mv, {depth, depthOk ? objMv.srv.Get() : nullptr, seaOk ? tile->srv.Get() : nullptr, seaOk ? tileP.srv.Get() : nullptr});
    Res* fin = res(g_finalRes);
    if (g_opaqueFrame == g_frame && fin && fin->srv && opaque.w == fin->w11 && opaque.h == fin->h11 && fin->w11 == rw) { fullPass(psReact.Get(), react, {opaque.srv.Get(), fin->srv.Get()}); g_reactFrames++; }
    else { const float z[4] = {}; ctx->ClearRenderTargetView(react.rtv.Get(), z); }
    UpscaleInputs in; in.color = colour; in.depth = depth; in.motion = mv.srv.Get(); in.reactive = react.srv.Get(); in.renderW = rw; in.renderH = rh; in.displayW = dw; in.displayH = dh;
    in.jitterX = g_jx; in.jitterY = g_jy; in.mvScaleX = (float)rw; in.mvScaleY = (float)rh; in.sharpness = g_vSharp; in.reset = reset;
    { const float dt = PSC[34][0]; in.frameMs = dt > 0.f && dt < 0.5f ? dt * 1000.f : 16.7f; }   // cElapsedTime (s)
    ID3D11ShaderResourceView* up = g_run == U_DLSS ? dlssEvaluate(in) : g_run == U_FSR2 ? fsr2Evaluate(in) : nullptr;
    if (!up) {   // TAA; also the frame an upscaler gave no picture for: the history is then of an older frame or was never written
        if (!reset && (!g_histOk || g_histFrame + 1 != g_frame)) { c.jit[3] = 1.f; ctx->UpdateSubresource(cb.Get(), 0, nullptr, &c, 0, 0); g_resets++; }
        fullPass(psTaa.Get(), hist[1 - g_h], {colour, hist[g_h].srv.Get(), mv.srv.Get(), react.srv.Get(), depth});
        g_h = 1 - g_h; g_histOk = true; g_histFrame = g_frame; up = hist[g_h].srv.Get();
    }
    g_lastResolved = g_frame; g_frames++;
    if (v7Targets(scene, dw, dh) && rcasPS && cbFfx) { uint32_t con[16]; rcasCon(con, (1.f - g_vSharp) * 2.f); ffxPass(rcasPS.Get(), 1, up, con); g_out = g_vUpSrv[1].Get(); }
    if (stamp) { ctx->End(S.b.Get()); ctx->End(S.dj.Get()); S.used = true; S.frame = g_frame; }
    invalidateBinds();
    return g_out;
}

// ---- frame end (presentFrame): last frame's camera, tracker, jitter of the next frame, GPU time, caps for the menu
void endFrame() {
    if (!g_objPend.empty()) { g_objPend.clear(); g_objSerial++; }   // a frame without a resolve (no screen pass)
    if (g_camFrame == g_frame) { g_vpPrev = g_vpCur; g_havePrev = true; } else if (g_frameSeen != g_frame) g_havePrev = g_havePrev && g_lastResolved + 1 >= g_frame;
    g_tracker.endFrame();
    if (Res* t = v5::tileId ? res(v5::tileId) : nullptr; t && t->tex && t->type != RT_CUBE && g_frameSeen == g_frame) {   // last frame's wave tile for the sea vectors
        D3D11_TEXTURE2D_DESC d; ((ID3D11Texture2D*)t->tex.Get())->GetDesc(&d);
        if (d.ArraySize == 1 && d.SampleDesc.Count == 1 && (tileP.w != d.Width || tileP.h != d.Height || tileP.f != d.Format)) {
            tileP = T2{}; D3D11_TEXTURE2D_DESC c = d; c.BindFlags = D3D11_BIND_SHADER_RESOURCE; c.MiscFlags = 0;
            if (SUCCEEDED(dev->CreateTexture2D(&c, nullptr, &tileP.t))) { D3D11_SHADER_RESOURCE_VIEW_DESC v{}; v.Format = t->fm.lin; v.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; v.Texture2D.MipLevels = d.MipLevels;
                dev->CreateShaderResourceView(tileP.t.Get(), &v, &tileP.srv); tileP.w = d.Width; tileP.h = d.Height; tileP.f = d.Format; }
        }
        if (tileP.t) { ctx->CopyResource(tileP.t.Get(), t->tex.Get()); g_tilePFrame = g_frame; }
    }
    invalidateBinds();   // the next frame's first draw goes through prepareDraw (new jitter; the quick path keeps the bound viewport)
    const uint32_t dw = screenSize().w, rw = std::max(1u, (uint32_t)lroundf(g_bbW * g_rscale));
    g_phases = phaseCount(rw, dw); jitter(++g_jIndex, g_phases, g_jx, g_jy);
    for (auto& S : g_st) if (S.used && S.frame + 3 <= g_frame) {
        D3D11_QUERY_DATA_TIMESTAMP_DISJOINT dj; UINT64 a, b;
        if (ctx->GetData(S.dj.Get(), &dj, sizeof dj, D3D11_ASYNC_GETDATA_DONOTFLUSH) == S_OK && ctx->GetData(S.a.Get(), &a, sizeof a, D3D11_ASYNC_GETDATA_DONOTFLUSH) == S_OK &&
            ctx->GetData(S.b.Get(), &b, sizeof b, D3D11_ASYNC_GETDATA_DONOTFLUSH) == S_OK) { if (!dj.Disjoint && dj.Frequency) { g_gpuMs += double(b - a) * 1000.0 / dj.Frequency; g_gpuN++; } S.used = false; }
        else if (S.frame + 12 <= g_frame) S.used = false;
    }
    if (g_frames && g_frames % 1800 == 0 && g_lastResolved == g_frame) Log("temporal: %llu frames, resolve %.3f ms GPU (mean of %u), %.2f object draws a frame (%llu skipped), resets %llu, no camera %llu, no depth %llu, reactive %llu, jitter phases %u",
        (unsigned long long)g_frames, g_gpuN ? g_gpuMs / g_gpuN : 0.0, g_gpuN, double(g_objDraws) / g_frames, (unsigned long long)g_objSkipped, (unsigned long long)g_resets, (unsigned long long)g_noCam, (unsigned long long)g_noDepth, (unsigned long long)g_reactFrames, g_phases);
    writeCaps();
}
void summary() {
    if (g_want < U_TAA) return;
    Log("temporal summary: indexed meshes: %llu vector draws, %llu still, %llu without history", (unsigned long long)g_rigidDraws, (unsigned long long)g_rigidStill, (unsigned long long)g_rigidNew);
    Log("BSPCHECK temporal_depth %s: scene depth at the resolve: %llu frames kept from before the game's clear, %llu as it was, %llu EMPTY; %llu looks at the bound depth, %llu times ANOTHER buffer than the one read", g_depthEmpty || g_depthWrong || (g_depthKept + g_depthLive && !g_depthLooks) ? "FAIL" : "ok",
        (unsigned long long)g_depthKept, (unsigned long long)g_depthLive, (unsigned long long)g_depthEmpty, (unsigned long long)g_depthLooks, (unsigned long long)g_depthWrong);
    Log("temporal summary: %llu world draws tracked, %llu below %.3f px (no object draw), %llu screen passes the resolve could not take, %llu screen passes found by shape, %llu \"screen begin\" notes",
        (unsigned long long)g_tracked, (unsigned long long)g_objSmall, g_objPx, (unsigned long long)g_screenMiss, (unsigned long long)g_shapeScreens, (unsigned long long)g_notes);
#if defined(BSP_DLSS)
    if (g_run == U_DLSS || g_dlssFailed) { double ms = 0, n = 0; const char* how = "";
#if !defined(_MSC_VER)
        ms = g_dlss.gpuMean(); n = (double)g_dlss.gpuN; how = g_dlss.stream ? "; recorded in DXVK's command stream" : "; own submits after a flush (stock DXVK)";
#endif
        Log("temporal summary: DLSS %llu frames, %llu evaluations, DLSS itself %.3f ms GPU (Vulkan timestamps, mean of %.0f; Linux), %llu with the flat depth (no camera in that frame)%s; the calling thread spent %.3f ms a frame in it%s%s", (unsigned long long)g_dlssFrames, (unsigned long long)g_dlss.evals, ms, n, (unsigned long long)g_dlss.flatFrames, how, g_dlssCpuN ? double(g_dlssCpu) / g_dlssCpuN / qpcPerMs() : 0.0, g_dlssFailed ? "; " : "", g_dlssFailed ? g_dlssWhy.c_str() : ""); }
#endif
    if (g_run == U_FSR2 || g_fsr2Failed) Log("temporal summary: FSR2 %llu frames, %llu dispatches, %llu backend errors%s%s; camera near %.3f far %.1f fov %.1f deg", (unsigned long long)g_fsr2Frames,
        (unsigned long long)(g_fsr2.b ? g_fsr2.b->dispatches : 0), (unsigned long long)(g_fsr2.b ? g_fsr2.b->errors : 0), g_fsr2Failed ? "; " : "", g_fsr2Failed ? g_fsr2Why.c_str() : "", g_near, g_far, g_fovY * 57.2958f);
    Log("temporal summary: reactive: %llu opaque copies (%.2f a frame), %llu scene draws after a copy", (unsigned long long)g_opaqueCopies, g_frames ? double(g_opaqueCopies) / g_frames : 0.0, (unsigned long long)g_opaqueAfter);
    Log("temporal summary: objects: %llu draws in %llu batches (%.1f a frame); mip LOD bias of the scene %.2f", (unsigned long long)g_objDraws, (unsigned long long)g_objBatches, g_frames ? double(g_objBatches) / g_frames : 0.0, g_mipBias);
    Log("temporal summary: sea: %llu mask draws, %llu frames with the wave delta in the vectors", (unsigned long long)g_seaDraws, (unsigned long long)g_seaFrames);
    Log("temporal summary: %s asked, %s ran; %llu frames resolved, resolve %.3f ms GPU (mean of %u), %llu object draws (%.2f a frame, %llu skipped), %llu resets, %llu frames without camera, %llu without depth, %llu with a reactive mask",
        upscalerName(g_want), upscalerName(g_run), (unsigned long long)g_frames, g_gpuN ? g_gpuMs / g_gpuN : 0.0, g_gpuN, (unsigned long long)g_objDraws, g_frames ? double(g_objDraws) / g_frames : 0.0,
        (unsigned long long)g_objSkipped, (unsigned long long)g_resets, (unsigned long long)g_noCam, (unsigned long long)g_noDepth, (unsigned long long)g_reactFrames);
}
}  // namespace tmp
