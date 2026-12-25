// bsp_r4host_rt.inl - RT phase 2 (rt_vk, 22.12): ray-traced sun shadows inside the game, one host for both platforms behind rt_vk/rt_vk.h:
// Linux = DXVK-native + Vulkan ray query (rt_vk/rt_vk.cpp); Windows = D3D12 DXR 1.1 (RayQuery) on the same adapter, with the depth / mask
// textures shared between the D3D11 and D3D12 devices and a shared fence ordering them (rt_vk/rt_dxr.cpp).
//
// What the game does (rt_probe, USN05 frame 3734): cascade atlas (2048^2, *sha shaders) -> reflection 512^2 -> COLLECT pass: variant-6
// shaders (texturedvc6T3, building6T3, bterrain6T3, tree6T3 ...) draw the scene into three 1280x720 A8R8G8B8 targets, RT1 = "ShadowTexture":
// .x = sun shadow from the atlas (SampleCmp of the cascade), .yzw = packed depth; depth buffer D24S8 (SRV) -> main pass (variant 0) samples
// ShadowTexture in screen space. So RT shadows need no change in the game's shaders: before the first draw that samples ShadowTexture,
// trace the collect pass' depth buffer against a TLAS of the frame's meshes and write the mask into ShadowTexture.x (blend write mask red).
//
// Options ([v] / d3d9.ini options=):
//   rt=0|1         1 = ray-traced sun shadows. Linux: DXVK with the RT patch (DXVK_BSP_RT=1 is set before the device when rt=1);
//                  Windows: a D3D12 device with DXR 1.1 on the D3D11 device's adapter. rt=0: nothing is created, no draw is changed
//   rt_q=0..2      0 hard (1 ray), 1 soft (4 rays, 1.5 deg cone), 2 soft (8 rays)
//   rt_mix=1|0     1 = min(RT, atlas): the atlas keeps what RT does not have (alpha-tested foliage, skinned units, particles); 0 = RT only
//                  (with shadow_off=1 the atlas is not drawn at all: GPU saved, foliage casts no shadow)
//   rt_foliage=1|0 1 (default) = alpha-tested foliage / alphatest draws go into the TLAS as non-opaque with their texture's alpha (any-hit);
//                  0 = left to the atlas. "tree" (position-only trunks / crowns) is always opaque geometry, "bush" (wind billboards) always atlas
//   rt_far=M       distance policy (m): RT within 0.75 M, the cascade atlas beyond M, blended between (default 2000; 0 = RT everywhere)
//   rt_temporal=1|0, rt_alpha=N (%): temporal accumulation of every quality (camera + object reprojection, clamp to the 5x5's mean and spread),
//                  N = smallest weight of a new frame. 6 = ~30 frames: the frame-to-frame step is N % of what a new frame differs, 2.5x less
//                  than the 15 of before; the clamp, not N, drops a shadow that moved. 0 = no history (q0: the raw hard ray, for A/B)
//   rt_motion=1|0  temporal: follow moving instances (rt_vk primary ray + last-frame instance transforms; 0 = camera only)
//   rt_sunsign=1|-1  direction to the sun = sign * -normalize(cascade 0 depth row, c55)
//   rt_check=N     frame N: game's atlas mask vs RT mask read back -> "RT GAME CHECK ... agreement" (RT_PLANT=transpose must lower it)
//   rt_plant=1|2|3 checks: 1 TLAS transforms transposed (rt_check agreement must drop), 2 "no ray-query extension", 3 "low VRAM" (both: rt off, one line)
//   rt_dbg=1       the mask is the distance to the first blocker / 256 m; rt_bias= cm, rt_biasd= cm per km of distance (ray start off the surface)
//   rt_probe=N     frame N: one line per draw (shaders, targets, depth, textures, registers)
//   rt_budget=N    at most N new BLAS a frame (default 24; the rest wait for later frames), rt_tris=M total triangle cap (millions, default 8)
// Availability (owner rule): rtvk::init() checks everything and logs one line; unavailable -> rt off. Linux: DXVK interop, Vulkan RT
// extensions + features, VRAM; Windows: D3D12 device on the adapter, raytracing tier 1.1, D3D11/D3D12 interop (ID3D11Device5 shared
// fence, shader model 6.5), VRAM. Reason codes: see the Video menu export below.
#include "../../rt_vk/rt_vk.h"
#include "../../rt_vk/rt_cover.h"
#include "../../rt_vk/rt_gather.h"
#include <unordered_set>
#include <chrono>
#include <array>
#include <deque>
#include <atomic>
#include <thread>
#include <mutex>
#include <condition_variable>
#ifdef _MSC_VER
#include <intrin.h>
#else
#include <x86intrin.h>
#endif
#include "rt_compose_dxbc.h"
#include "rt_skin_regs.h"   // rigid "indexed" VS (ships, guns, aircraft): bone index -> palette rows (rt_vk/skin_gen.py)   // fxc: VSFull, PSMin, PSReplace (rt_compose.hlsl)

static std::string rtgRes(uint32_t id, bool surf) {
    if (!id) return "-";
    SurfRef s{}; Res* r = surf ? surfRes(id, &s) : g_res.get(id);
    if (!r) return std::to_string(id) + "(?)";
    char b[96]; std::snprintf(b, sizeof b, "%u(%ux%u f%u x%u%s)", surf ? s.res : id, r->w, r->h, r->fmt, r->samples, r->srv ? "" : " nosrv"); return b;
}
static void rtgProbeDraw(const Shader* vs, const Shader* ps, uint32_t prim) {
    static uint32_t n = 0; if (++n > 2500) return;
    std::string t; for (int i = 0; i < 16; i++) if (TEX[i]) t += " t" + std::to_string(i) + "=" + rtgRes(TEX[i], false);
    int wr = -1, vp = -1; if (vs) { auto it = g_vsRegs.find(vs->name); if (it != g_vsRegs.end()) { wr = it->second.world; vp = it->second.vp; } }
    Log("rtprobe %u vs %s ps %s rt %s %s %s %s ds %s world c%d vp c%d%s", n, vs ? vs->name.c_str() : "?", ps ? ps->name.c_str() : "?", rtgRes(RT[0], true).c_str(), rtgRes(RT[1], true).c_str(),
        rtgRes(RT[2], true).c_str(), rtgRes(RT[3], true).c_str(), rtgRes(DS, true).c_str(), wr, vp, t.c_str());
}

namespace rtg {
static int g_mode, g_q, g_mix = 1, g_foliage, g_sunSign = 1, g_check, g_budget = 48; static double g_trisCap = 8e6;   // from g_rtOpt (parseV)
static double nowMs() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
static bool g_tried, g_on;
// per frame
static uint32_t g_frameSeen = ~0u, g_shadowTex, g_depthRes; static bool g_haveCollect, g_done;
// 23.12 (2b): asynchronous ID3D11DeviceContext::Flush calls before the synchronous interop flush in rtvk::trace (FlushRenderingCommands
// waits until DXVK's CS thread has executed and submitted everything recorded so far). rt_eflush bits: 1 (default) = at the start of
// trace(), before the fence, the instance list and the command recording, so DXVK executes and submits the collect pass while that runs
// and the synchronous flush finds it done; 2 = also when the collect pass starts (submits the atlas pass early; measured: no gain)
static int g_eflush = 1, g_eflushed; static uint32_t g_collectN, g_collectPrev; static uint64_t g_eflushes, g_tkEflush;
static int g_dynOn, g_dynMax = 64; static double g_dynTrisCap = 2e5; static uint32_t g_dynFrameDraws; static double g_dynFrameTris; static size_t g_dynFrameBytes; constexpr size_t kDynBytesFrame = 4u << 20;
static uint64_t g_dynRecs, g_dynDecoded, g_dynCapped, g_dynTrisCapped, g_dynUncovered, g_dynOther, g_dynBytes;
static float g_vp[4][4], g_light[4], g_eye[4];
static rtgather::FlatMap g_instKeys{16384}; static uint32_t g_newThisFrame;   // (the instance list: FrameBuf::inst, filled by the worker)
// meshes: key -> rtvk mesh (-1 = not usable)
struct MeshRec { std::vector<std::pair<int, int>> pieces; uint32_t vbUp = 0, ibUp = 0; uint64_t content = 0; uint32_t last = 0; double tris = 0; float w = 1; bool pending = false, verify = false; };   /* draw range -> (bone or -1, rtvk mesh) pieces; w: raw position w (constant over the mesh); pending: missed this frame, decoded at the next frame start */
static std::unordered_map<uint64_t, MeshRec> g_mesh; static uint64_t g_reuseSame, g_rebuilt, g_evicted; static std::unordered_map<int, std::array<float, 6>> g_meshBox; static std::unordered_map<int, std::string> g_meshVs; static double g_tris;
static uint64_t g_alphaMeshes, g_skinPieces, g_skipDyn, g_skipSkin, g_skipPrim, g_skipFol, g_budgetWait;
static std::map<std::string, std::array<uint32_t, 3>> g_vsSeen;   // rt_check frame: vertex shader -> draws, new pieces, instances
static uint64_t g_geoDraws, g_allDraws;
// D3D11 side
static ComPtr<ID3D11Texture2D> g_mask, g_game; static ComPtr<ID3D11ShaderResourceView> g_maskSrv, g_gameSrv; static uint32_t g_mw, g_mh;
// object motion for the temporal filter (phase 4): each instance's world last frame, matched by (mesh, n-th instance of that mesh this frame)
static ComPtr<ID3D11Texture2D> g_motion; static ComPtr<ID3D11ShaderResourceView> g_motionSrv;
static rtgather::Worlds g_prevW, g_curW; static rtgather::Counter g_meshOcc; static bool g_motionOn;
static ComPtr<ID3D11VertexShader> g_vs; static ComPtr<ID3D11PixelShader> g_psMin, g_psRep, g_psMinDn, g_psRepDn; static ComPtr<ID3D11BlendState> g_bsRed;
static ComPtr<ID3D11DepthStencilState> g_dsOff; static ComPtr<ID3D11RasterizerState> g_rsOff;
// temporal (all qualities, rt_temporal=1): history ping-pong (RGBA16F: mask, 1 - z, frames accumulated), rt_compose.hlsl PSMinTa / PSReplaceTa
static ComPtr<ID3D11PixelShader> g_psMinTa, g_psRepTa; static ComPtr<ID3D11BlendState> g_bsTa; static ComPtr<ID3D11Buffer> g_cbTa; static ComPtr<ID3D11SamplerState> g_smpLin;
static ComPtr<ID3D11Texture2D> g_hist[2]; static ComPtr<ID3D11ShaderResourceView> g_histSrv[2]; static ComPtr<ID3D11RenderTargetView> g_histRtv[2];
static int g_histCur; static uint32_t g_histFrame = ~0u - 1; static float g_prevVP[4][4]; static bool g_temporal = true; static float g_far = 2000;
// stats
static double g_sumBlas, g_sumTlas, g_sumTrace, g_sumCpu; static uint32_t g_nFrames, g_sumInst, g_traced;

static bool endsWith(const std::string& s, const char* e) { const size_t n = strlen(e); return s.size() >= n && !s.compare(s.size() - n, n, e); }
static bool has(const std::string& s, const char* p) { return s.find(p) != std::string::npos; }
static void logLine(const char* s) { Log("%s", s); }

static void initGather();
// both backends read RT_DEBUG / RT_PLANT / RT_BIAS with getenv in rtvk::init (MSVC's getenv sees what _putenv_s set)
static void setEnvRt(const char* k, const char* v) {
#ifdef _WIN32
    _putenv_s(k, v);
#else
    setenv(k, v, 1);
#endif
}
static void init() {
    g_tried = true;
    if (g_rtOpt.dbg == 1) setEnvRt("RT_DEBUG", "dist");
    if (g_rtOpt.plant >= 1 && g_rtOpt.plant <= 3) setEnvRt("RT_PLANT", g_rtOpt.plant == 1 ? "transpose" : g_rtOpt.plant == 2 ? "noext" : "lowvram");   // rt_plant= checks
    if (g_rtOpt.plant == 5) setEnvRt("RT_PLANT", "lost");   // Windows backend: the D3D12 device fails after 60 traces
    { char b[64]; std::snprintf(b, sizeof b, "%g,%g", g_rtOpt.biasCm / 100.0, g_rtOpt.biasPerKmCm / 100000.0); setEnvRt("RT_BIAS", b); }   // rt_bias= cm, rt_biasd= cm per km   // rt_dbg=1: the mask is the distance to the blocker / 256 m (look at rt_mask_N.pgm with rt_check)
    if (g_vsRegs.empty()) loadVsRegs();   // registers of the vertex shaders (world, view-proj, scale, offset): vs_regs.tsv
    g_q = std::clamp(g_rtOpt.q, 0, 2); g_mix = g_rtOpt.mix; g_foliage = g_rtOpt.foliage; g_sunSign = g_rtOpt.sunSign < 0 ? -1 : 1; g_check = g_rtOpt.check;
    g_budget = std::max(1, g_rtOpt.budget); g_trisCap = std::max(1, g_rtOpt.trisM) * 1e6;
    g_dynOn = g_rtOpt.dyn; g_dynMax = std::max(1, g_rtOpt.dynMax); g_dynTrisCap = std::max(1, g_rtOpt.dynTrisK) * 1e3; g_eflush = g_rtOpt.eflush;
    const int act = rtvk::init(dev.Get(), g_mode ? rtvk::SHADOWS : rtvk::OFF, g_q, &logLine);
    if (act != rtvk::SHADOWS) { g_mode = 0; return; }
    if (FAILED(dev->CreateVertexShader(rtc_VSFull, sizeof rtc_VSFull, nullptr, &g_vs)) || FAILED(dev->CreatePixelShader(rtc_PSMin, sizeof rtc_PSMin, nullptr, &g_psMin)) ||
        FAILED(dev->CreatePixelShader(rtc_PSReplace, sizeof rtc_PSReplace, nullptr, &g_psRep)) || FAILED(dev->CreatePixelShader(rtc_PSMinDn, sizeof rtc_PSMinDn, nullptr, &g_psMinDn)) ||
        FAILED(dev->CreatePixelShader(rtc_PSReplaceDn, sizeof rtc_PSReplaceDn, nullptr, &g_psRepDn))) { Log("RT: compose shaders failed -> rt=off"); rtvk::shutdown(); g_mode = 0; return; }
    D3D11_BLEND_DESC bd{}; bd.RenderTarget[0].BlendEnable = FALSE; bd.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED; dev->CreateBlendState(&bd, &g_bsRed);
    g_temporal = g_rtOpt.temporal != 0; g_far = (float)std::max(0, g_rtOpt.farM); g_motionOn = g_temporal && g_rtOpt.objMotion;
    g_prevW.w.reserve(4096); g_curW.w.reserve(4096); initGather();
    {   // constant buffer + sampler of every compose variant (distance policy, temporal)
        D3D11_BUFFER_DESC cbd{}; cbd.ByteWidth = 160; cbd.Usage = D3D11_USAGE_DYNAMIC; cbd.BindFlags = D3D11_BIND_CONSTANT_BUFFER; cbd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        D3D11_SAMPLER_DESC sm{}; sm.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR; sm.AddressU = sm.AddressV = sm.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP; sm.MaxLOD = D3D11_FLOAT32_MAX;
        if (FAILED(dev->CreateBuffer(&cbd, nullptr, &g_cbTa)) || FAILED(dev->CreateSamplerState(&sm, &g_smpLin))) { Log("RT: compose constants failed -> rt=off"); rtvk::shutdown(); g_mode = 0; return; }
    }
    if (g_temporal) {
        D3D11_BLEND_DESC tb{}; tb.IndependentBlendEnable = TRUE; tb.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_RED; tb.RenderTarget[1].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
        if (FAILED(dev->CreateBlendState(&tb, &g_bsTa)) ||
            FAILED(dev->CreatePixelShader(rtc_PSMinTa, sizeof rtc_PSMinTa, nullptr, &g_psMinTa)) || FAILED(dev->CreatePixelShader(rtc_PSReplaceTa, sizeof rtc_PSReplaceTa, nullptr, &g_psRepTa))) {
            Log("RT: temporal objects failed -> spatial filter only"); g_temporal = false; }
    }
    D3D11_DEPTH_STENCIL_DESC dd{}; dd.DepthEnable = FALSE; dd.StencilEnable = FALSE; dev->CreateDepthStencilState(&dd, &g_dsOff);
    D3D11_RASTERIZER_DESC rd{}; rd.FillMode = D3D11_FILL_SOLID; rd.CullMode = D3D11_CULL_NONE; rd.DepthClipEnable = TRUE; dev->CreateRasterizerState(&rd, &g_rsOff);
    g_on = true; g_rtSkipAtlas = !g_mix && g_far <= 0;   // RT only without a distance limit: the cascade atlas is not drawn (its casters still feed the TLAS)
    publish();
    Log("RT 23.12: early D3D11 flush %s; dynamic vertex buffers %s (at most %d draws and %.0f k triangles a frame, BLAS built every frame)", g_eflush == 0 ? "off" : g_eflush == 1 ? "at the trace" : g_eflush == 2 ? "at the collect pass" : "at the collect pass + at the trace", g_dynOn ? "traced" : "skipped", g_dynMax, g_dynTrisCap / 1e3);
    Log("RT shadows on: quality %d%s, mix %s, foliage %s, sun sign %d, budget %d BLAS/frame, cap %.0f M triangles", g_q, g_temporal ? " + temporal" : g_q >= 1 ? " + spatial" : "", g_mix ? "min(RT, atlas)" : "RT only", g_foliage ? "opaque" : "atlas", g_sunSign, g_budget, g_trisCap / 1e6);
}

static const SkinRegs* skinRegs(const std::string& vn) {
    static std::unordered_map<std::string, const SkinRegs*> m;
    if (m.empty()) for (const auto& r : kSkinRegs) m[r.name] = &r;
    auto it = m.find(vn); return it == m.end() ? nullptr : it->second;
}
// weighted 4-bone skinning (skined*: ship hulls with moving parts, crew, ropes; skined6T3.vso): w = BLENDWEIGHT * C[ws] + C[wo],
// bone_i = floor(BLENDINDICES * C[is] + C[io]), p = sum w_i * palette(bone_i) * pos, then the 4x4 world rows C[world..+3]. For RT each triangle
// follows the bone with the largest weight of its first vertex (rigid split; bending parts are approximate, hull / turrets / masts are rigid).
struct SkinW { const char* name; int ws, wo, is, io, world, palette; };
static const SkinW kSkinW[] = {{"skined6T3.vso", 152, 157, 153, 158, 159, 77}, {"skined6F3.vso", 152, 157, 153, 158, 159, 77},
                               {"skinedshaT3.vso", 152, 157, 153, 158, 159, 77}, {"skinedshaF3.vso", 152, 157, 153, 158, 159, 77}};
static const SkinW* skinW(const std::string& vn) { for (const auto& k : kSkinW) if (vn == k.name) return &k; return nullptr; }
static bool decodeAny(uint32_t type, const uint8_t* p, float o[4]) {   // decodePos + D3DCOLOR (BGRA bytes, .x = R)
    if (type == D3DDECLTYPE_D3DCOLOR) { o[0] = p[2] / 255.f; o[1] = p[1] / 255.f; o[2] = p[0] / 255.f; o[3] = p[3] / 255.f; return true; }
    return decodePos(type, p, o);
}
static uint64_t hashf(uint64_t h, const void* p, size_t n) { return rtgather::hash(p, n, h); }   // 24.12: 8 bytes a step (was FNV, one byte a step: most of the worker's time)

// ---- phase 5: geometry gathering on a worker thread --------------------------------------------------------------------------------
// The renderer thread only SNAPSHOTS each caster draw into a GRec: the draw, the shader / declaration classification (cached per id,
// immutable once made), the position / index buffer ids, offsets and upload counters, and the constants the instance transform needs
// (scale / offset / world rows, the bone palette c77.. for skinned draws, copied once per palette change, the instance rows of
// hardware-instanced draws). It never decodes or hashes there.
// The WORKER owns the mesh cache (g_mesh) and the frame's instance list: per record it computes the mesh key, looks it up and on a hit
// appends the instances (dedup, object motion). A MISS (or a buffer re-uploaded since: content check) goes back to the renderer thread,
// which decodes it and calls rtvk::addMesh at the start of the NEXT frame (rtvk and Res::cpu stay renderer-thread only; the one frame
// without the new mesh is covered by the atlas with rt_mix=1). trace() waits until the worker has taken every record published so far
// (the per-frame fence), then uses that list. Exclusive phases: the renderer touches the worker's state only after draining it (frame
// start, trace); the worker touches no renderer state (records hold copies; the classification tables are never changed or freed).
// rt_worker=0: the same records, processed at once on the renderer thread. rt_plant=4 (race plant): trace() skips the fence and uses the
// previous frame's list; the race check ("RT RACE CHECK") must report stale lists.
static inline uint64_t tsc() { return __rdtsc(); }   // cheap clock for the per-draw timers (steady_clock was ~20 ns a read, 9,000 reads a frame)
static uint64_t g_tsc0; static double g_ms0, g_msPerTick = 1e-6;
static uint64_t g_tkRead;   // ticks between two clock reads with nothing between them (taken off the sampled per-draw times)
static void calibrate() { if (!g_tkRead) { g_tkRead = ~0ull; for (int i = 0; i < 64; i++) { const uint64_t a = tsc(), b = tsc(); g_tkRead = std::min(g_tkRead, b - a); } }
    const uint64_t t = tsc(); const double m = nowMs(); if (!g_tsc0) { g_tsc0 = t; g_ms0 = m; return; } if (t > g_tsc0 + 1000000 && m > g_ms0) g_msPerTick = (m - g_ms0) / (double)(t - g_tsc0); }

struct VsInfo { std::string name; bool excluded, alphaT, bush; const VsRegs* R; const SkinRegs* SK; const SkinW* SW; };
struct DeclInfo { bool pos = false, bi = false, bw = false, tc = false; int tIdx = -1; D3DVERTEXELEMENT9 pe{}, be{}, we{}, te{}; std::vector<D3DVERTEXELEMENT9> rowCand; };
static std::deque<VsInfo> g_vsInfo; static std::deque<DeclInfo> g_declInfo;   // records point at them until drained
static const VsInfo* vsInfo(uint32_t id, const Shader* vs) {
    static std::unordered_map<uint32_t, const VsInfo*> m; static uint32_t lastId = ~0u, lastGen = ~0u; static const VsInfo* last;
    if (!vs) { m.clear(); last = nullptr; lastId = lastGen = ~0u; g_vsInfo.clear(); return nullptr; }
    if (id == lastId && lastGen == g_shaderGen) return last;
    auto it = m.find(id);
    if (it == m.end() || it->second->name != vs->name) {
        const std::string& vn = vs->name;
        VsInfo c{vn, has(vn, "ocean") || has(vn, "sky") || has(vn, "fog") || has(vn, "particle") || camRelativeVs(vn), has(vn, "alphatest") || has(vn, "foliage"), has(vn, "bush"), nullptr, nullptr, nullptr};
        auto r = g_vsRegs.find(vn); if (r != g_vsRegs.end()) { c.R = &r->second; c.SK = c.R->skinned ? skinRegs(vn) : nullptr; c.SW = c.R->skinned && !c.SK ? skinW(vn) : nullptr; }
        g_vsInfo.push_back(std::move(c)); it = m.insert_or_assign(id, &g_vsInfo.back()).first;
    }
    lastId = id; lastGen = g_shaderGen; return last = it->second;
}
static const DeclInfo* declInfo(uint32_t id, bool forget = false) {
    static std::unordered_map<uint32_t, const DeclInfo*> m; struct Last { uint32_t id = ~0u; const DeclInfo* i = nullptr; }; static std::array<Last, 64> last; Last& L = last[id & 63];   // (24.12: the last one alone missed for every second draw)
    if (forget) { last = {}; m.clear(); g_declInfo.clear(); return nullptr; }
    if (id == L.id) return L.i;
    auto it = m.find(id);
    if (it == m.end()) {
        auto dc = g_decls.find(id); if (dc == g_decls.end()) return nullptr;
        DeclInfo c; int k = 0;
        for (auto& e : dc->second) {
            if (e.Stream == 0xFF) break;
            if (!c.pos && e.Usage == D3DDECLUSAGE_POSITION && e.UsageIndex == 0) { c.pos = true; c.pe = e; }
            if (!c.bi && e.Usage == D3DDECLUSAGE_BLENDINDICES && e.UsageIndex == 0) { c.bi = true; c.be = e; }
            if (!c.bw && e.Usage == D3DDECLUSAGE_BLENDWEIGHT && e.UsageIndex == 0) { c.bw = true; c.we = e; }
            if (!c.tc && e.Usage == D3DDECLUSAGE_TEXCOORD && e.UsageIndex == 0) { c.tc = true; c.te = e; c.tIdx = k; }
            if (e.Stream < 16 && e.Usage == D3DDECLUSAGE_TEXCOORD && e.UsageIndex >= 1 && e.UsageIndex <= 3) c.rowCand.push_back(e);
            k++;
        }
        g_declInfo.push_back(std::move(c)); it = m.emplace(id, &g_declInfo.back()).first;
    }
    L = {id, it->second}; return L.i;
}

// 23.12 (2b): the record is split. GRec (~190 bytes, was ~330) holds what every caster draw needs; the parts only skinned, alpha-tested,
// hardware-instanced or dynamic-VB draws need live in a GExt in the frame's arena (most draws have none). Fewer bytes written per draw.
struct GExt {
    uint32_t bS[3], wS[3], tS[3];                 // id, offset, stride of the blend-index / blend-weight / texcoord streams
    float uvSO[4], bsc, bof;                      // alpha UV scale / offset; rigid bone scale / offset
    const float (*pal)[4]; uint32_t palN;         // c77 .. c77 + palN - 1 (skinned), in the frame's arena
    const uint8_t* inst[3]; uint32_t instLen[3], instStride[3]; D3DVERTEXELEMENT9 rowE[3];   // instanced: rows TEXCOORD1..3, their stream bytes from instance 0
    const uint8_t* dv; const uint8_t* dix; uint32_t dvLen, dixLen;   // dynamic vertex buffer (23.12): the drawn vertex range and its indices, copied
};
struct GRec {   // one caster draw, as the worker needs it
    DrawIdxRec d; uint32_t frame; const VsInfo* vi; const DeclInfo* di;
    uint32_t vbId, vbOff, stride, ib, ibFmt, vbUp, ibUp, tex0, nInst;
    float S[4], O[4], W[4][4];                    // scale, offset, world rows (the VS's)
    GExt* x;                                      // nullptr for plain static draws
};
static const GExt kNoExt{};
struct Arena {   // per-frame bytes; chunks are kept (and never move) across frames
    std::vector<std::unique_ptr<uint8_t[]>> ch; size_t cur = 0, used = 0; static constexpr size_t kChunk = 1 << 20;
    void reset() { cur = 0; used = 0; }
    uint8_t* alloc(size_t n) {
        n = (n + 15) & ~(size_t)15; if (n > kChunk) return nullptr;
        if (cur < ch.size() && used + n > kChunk) { cur++; used = 0; }
        if (cur >= ch.size()) { ch.emplace_back(new uint8_t[kChunk]); cur = ch.size() - 1; used = 0; }
        uint8_t* p = ch[cur].get() + used; used += n; return p;
    }
};
struct MissRec { uint32_t rec; uint64_t key; };
struct FrameBuf {   // records of one frame (two: the misses of frame N are decoded at the start of N + 1 from N's records)
    static constexpr uint32_t kCh = 2048, kMaxCh = 64;
    GRec* ch[kMaxCh] = {}; uint32_t n = 0, frame = ~0u; uint64_t base = 0; Arena arena;
    std::vector<MissRec> misses, verifies; std::vector<rtvk::Instance> inst;   // filled by the worker
    struct DynGeo { std::vector<float> pos; std::vector<uint32_t> idx; float world[16]; };
    std::vector<DynGeo> dyn; uint32_t nDyn = 0;   // dynamic-VB geometry of this frame, decoded by the worker from the copies (vectors reused frame to frame)
    const float (*lastPal)[4] = nullptr; uint32_t lastPalN = 0; std::vector<uint32_t> dynRecs;   // dynRecs: this frame's dynamic-VB records (renderer thread)
    GRec* slot() { const uint32_t k = n / kCh; if (k >= kMaxCh) return nullptr; if (!ch[k]) ch[k] = new GRec[kCh]; return &ch[k][n % kCh]; }
    GRec& at(uint32_t i) { return ch[i / kCh][i % kCh]; }
};
static FrameBuf g_bufs[2]; static int g_fbIdx; static FrameBuf* g_fb = &g_bufs[0];
struct Worker {   // allocated once, never freed: the thread stays parked in wait() at process exit
    // 23.12 (2b): pub (renderer writes) and done (worker writes) on their own cache lines; before, both sat in one line with busy and were
    // written once per record by the two threads (the line moved between the cores on every draw: about half of the 140 ns a snapshot on pctest)
    alignas(64) std::atomic<uint64_t> pub{0};
    alignas(64) std::atomic<uint64_t> done{0};
    alignas(64) std::atomic<uint64_t> busy{0};
    alignas(64) std::atomic<bool> sleeping{false}; std::atomic<FrameBuf*> cur{nullptr};
    std::mutex m; std::condition_variable cv;
    std::mutex pm; std::atomic<bool> steal{false};   // pm: held while records are processed (worker or, at the fence, the renderer); steal: the renderer wants them
};
static uint64_t g_pubLocal, g_pubSent;   // records written / published (23.12: published in batches of kPubBatch, the rest at the fence)
static uint64_t g_wakes;                 // times the renderer had to wake the sleeping worker (a system call each)
constexpr uint64_t kPubBatch = 16;
static Worker* g_wk; static bool g_async;
static uint64_t g_palCopies, g_palBytes, g_skinRecs; static uint64_t g_recFull, g_raceChecked, g_raceStale; static uint64_t g_tkSnap, g_tkDrain, g_tkResolve, g_drainSpins;   // renderer-thread ticks a log period

// skip reasons: (reason, vertex shader) counted without building strings (names joined at log time). R = renderer thread, W = worker
struct SkipMap { std::map<std::pair<const char*, const VsInfo*>, uint64_t> m; uint64_t n = 0; void add(const char* w, const VsInfo* v, bool other = true) { if (other) n++; auto it = m.find({w, v}); if (it != m.end()) it->second++; else if (m.size() < 200) m[{w, v}] = 1; } };
static SkipMap g_skR, g_skW;
static uint32_t g_wFrame = ~0u;   // frame of the worker's per-frame state
static void process(FrameBuf& fb, uint32_t i);
static void workerMain() {
    Worker& w = *g_wk; uint64_t d = w.done.load();
    for (;;) {
        uint64_t p = w.pub.load(std::memory_order_acquire);
        if (d < p && !w.steal.load(std::memory_order_acquire)) {
            const uint64_t t0 = tsc();
            { std::lock_guard<std::mutex> l(w.pm); d = w.done.load(std::memory_order_relaxed); FrameBuf* fb = w.cur.load(std::memory_order_acquire);
              // only the records published before cur was read: once done reaches pub the renderer may switch buffers (frame start)
              for (; d < p && !w.steal.load(std::memory_order_relaxed); ) { process(*fb, (uint32_t)(d - fb->base)); w.done.store(++d, std::memory_order_release); } }
            w.busy.fetch_add(tsc() - t0, std::memory_order_relaxed); continue;
        }
        if (w.steal.load(std::memory_order_acquire)) { std::this_thread::yield(); d = w.done.load(std::memory_order_acquire); continue; }
        d = w.done.load(std::memory_order_acquire); if (d < w.pub.load(std::memory_order_acquire)) continue;
        bool more = false; const double until = nowMs() + 0.05;   // draws come in bursts: spin 50 us before sleeping
        while (!more && nowMs() < until) for (int k = 0; k < 64 && !more; k++) { _mm_pause(); more = w.pub.load(std::memory_order_acquire) != d; }
        if (more) continue;
        std::unique_lock<std::mutex> l(w.m); w.sleeping.store(true);
        while (w.pub.load() == d) w.cv.wait(l);
        w.sleeping.store(false);
    }
}
static void flushPub() {
    if (g_pubSent == g_pubLocal) return;
    g_wk->pub.store(g_pubSent = g_pubLocal);   // seq_cst: pairs with the worker's sleeping flag
    if (g_wk->sleeping.load()) { g_wakes++; std::lock_guard<std::mutex> l(g_wk->m); g_wk->cv.notify_one(); }
}
static void publishRec() {
    if (!g_async) { process(*g_fb, g_fb->n - 1); return; }
    if (++g_pubLocal - g_pubSent >= kPubBatch) flushPub();
}
static uint64_t g_steals, g_stolen;
static void drain() {   // the fence: every record written so far has been processed
    if (!g_async) return;
    flushPub();
    Worker& w = *g_wk; const uint64_t p = g_pubLocal; if (w.done.load(std::memory_order_acquire) == p) return;
    const uint64_t t0 = tsc(); const uint64_t spinUntil = t0 + (uint64_t)(0.01 / std::max(g_msPerTick, 1e-9));   // 10 us
    while (w.done.load(std::memory_order_acquire) != p && tsc() < spinUntil) { _mm_pause(); g_drainSpins++; }
    if (w.done.load(std::memory_order_acquire) != p) {   // the worker is behind (busy machine: it may not even be running): the rest here
        w.steal.store(true); { std::lock_guard<std::mutex> l(w.pm); uint64_t d = w.done.load(std::memory_order_relaxed); FrameBuf* fb = w.cur.load(std::memory_order_relaxed);
                               g_steals++; g_stolen += p - d; for (; d < p; d++) process(*fb, (uint32_t)(d - fb->base)); w.done.store(p, std::memory_order_release); }
        w.steal.store(false);
    }
    g_tkDrain += tsc() - t0;
}

// a DYNAMIC buffer RT reads (instance rows, a few index buffers): its uploads are mirrored in Res::cpu from the frame after the first ask
// (phase 5; before, every dynamic upload was copied with rt=1). True once the copy holds this frame's uploads.
static uint64_t g_mirrors, g_repeats; static rtgather::Recent g_recent;
static bool mirrored(Res* r) {
    if (r->cpu.empty()) { if (!r->isBuf || !r->bytes) return false; r->cpu.assign(r->bytes, 0); r->rtCov.assign(((size_t)r->bytes + 255) / 256 / 64 + 1, 0); r->rtCpuFrame = g_frame; g_mirrors++; return false; }
    return g_frame > r->rtCpuFrame;
}
// 23.12: a mirrored dynamic buffer's bytes [off, off + len) were all written since the mirror started (256-byte blocks, Res::rtCov)
static bool covered(const Res* r, size_t off, size_t len) {
    return rtcover::covered(r->rtCov, off, len);   // a static buffer has no bits: whole from creation
}
// dynamic vertex buffers (23.12, rt_dyn=1; default: on at High, rt_q=2): the casters the game draws from DYNAMIC buffers with the opaque
// "tree" shaders. 24.12: they are the SHIP FLAGS (clean/own/fx/flags.cpp: three shared 16 x 16 cloths, 512 vertices both sides, waved by the CPU every
// frame), one draw per flag, cascade and collect pass: ~7 draws a frame in IJN11 = 3 flags (the note of 23.12 called them "expanding bursts"; nothing
// else dynamic casts a shadow: with rt_dyn=1 no draw is skipped as dynamic). Positions change every frame: BLAS caches keyed by the raw bytes or by the
// decoded positions both had 0 hits in ~4,200 draws, so they are built every frame. The renderer copies the drawn vertex range + its indices into the frame's arena (only when
// every byte was written since the buffer's mirror started); the worker decodes the copy into a triangle list + world matrix; trace() hands
// the list to rtvk::setDynamic, which builds fast-build BLAS from a per-slot pool (no allocation, no compaction) in the same command buffer
// as the TLAS. Caps: rt_dyn_max draws a frame (64), rt_dyn_tris thousand triangles a frame (200), 4 MB copied a frame, rtvk's pool.
// where the time of a timed draw goes: 0 shader / declaration look-up, 1 duplicate key, 2 buffer checks, 3 record written, 4 copies (palette, rows, dynamic), 5 hand-over to the worker
static uint64_t g_mk[6], g_mkT; static bool g_samp;
#define MARK(i) do { if (g_samp) { const uint64_t t_ = tsc(); g_mk[i] += t_ - g_mkT; g_mkT = tsc(); } } while (0)
static void snap(const DrawIdxRec& d, const Shader* vs, const Shader* ps, const VsInfo* VI) {   // VI = vsInfo(curVS, vs), kept by onDraw
    if (!vs || !ps) { g_skR.add("noshader", nullptr); return; }
    const VsInfo& VC = *VI;
    if (VC.excluded) { g_skR.add("excluded", VI); return; }
    // foliage (phase 3): "tree" VS = trunks / crowns with position only (opaque), "foliage" / "alphatest" = alpha-tested cards (any-hit on the
    // texture's alpha, rt_foliage=1, default), "bush" = wind-bent billboards made in the VS: left to the atlas
    if (VC.bush || (VC.alphaT && !g_foliage)) { g_skipFol++; return; }
    if (!VC.R) { g_skR.add("novsregs", VI); return; }
    const VsRegs& R = *VC.R; const SkinRegs* SK = VC.SK; const SkinW* SW = VC.SW;
    if ((R.skinned && !SK && !SW) || R.moved) { g_skipSkin++; return; }
    if (d.type != D3DPT_TRIANGLELIST && d.type != D3DPT_TRIANGLESTRIP) { g_skipPrim++; return; }
    const DeclInfo* DI = curDecl ? declInfo(curDecl) : nullptr; if (!DI) { g_skR.add("nodecl", VI); return; }
    if ((SK || SW) && (!DI->bi || DI->be.Stream >= 16)) { g_skR.add("skin-nobi", VI); return; }
    if (SW && (!DI->bw || DI->we.Stream >= 16)) { g_skR.add("skin-nobw", VI); return; }
    // alpha-tested: TEXCOORD0 (its scale / offset registers follow the element's place in the declaration: texturedvcalphatestnomipsha
    // v1 -> C82 / C84 = scale + 1 / offset + 1; foliagesha v2 -> C83 / C87) and the texture of stage 0 (the alpha the game tests)
    if (VC.alphaT) { Res* atex = TEX[0] ? g_res.get(TEX[0]) : nullptr;
        if (!DI->tc || DI->te.Stream >= 16 || R.scale < 0 || R.offset < 0 || R.scale + DI->tIdx > 255 || R.offset + DI->tIdx > 255 || !atex || !atex->tex) { g_skR.add("alpha-nouv/tex", VI); return; } }
    const D3DVERTEXELEMENT9& pe = DI->pe;
    if (!DI->pos || pe.Stream >= 16 || (FREQ[pe.Stream] & D3DSTREAMSOURCE_INSTANCEDATA)) { g_skR.add("nopos", VI); return; }
    // hardware instancing (the game's buildings, texturedvc*): stream 0 INDEXEDDATA | n, the world rows per instance in TEXCOORD1..3 of an
    // INSTANCEDATA stream (texturedvc6T3.vso: world.x = dot(p, v1), .y = dot(p, v2), .z = dot(p, v3))
    const bool instanced = (FREQ[pe.Stream] & D3DSTREAMSOURCE_INDEXEDDATA) != 0;
    const D3DVERTEXELEMENT9* rows[3] = {};
    if (instanced) {
        for (auto& e : DI->rowCand) if (FREQ[e.Stream] & D3DSTREAMSOURCE_INSTANCEDATA) rows[e.UsageIndex - 1] = &e;
        if (!rows[0] || !rows[1] || !rows[2] || R.world >= 0) { g_skR.add("instanced-unknown", VI); return; }
    }
    static const float one[4] = {1, 1, 1, 1}, zero[4] = {0, 0, 0, 0}, ident[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    const float *cS = R.scale >= 0 ? VSC[R.scale] : one, *cO = R.offset >= 0 ? VSC[R.offset] : zero, *cW = R.world >= 0 && R.world <= 252 ? VSC[R.world] : ident;
    MARK(0);
    const bool plain = !SK && !SW && !VC.alphaT && !instanced; uint64_t key = 0;
    if (plain) {   // 24.12: a plain draw of static buffers recorded already this frame gives no new instance (only such draws enter g_recent, below)
        static_assert(sizeof d == 24, "DrawKey holds the whole draw record"); const auto& st = STREAM[pe.Stream];
        key = rtgather::hash(rtgather::DrawKey(&d, st.id, st.off, st.stride, curIB, (uint32_t)pe.Offset | (uint32_t)pe.Type << 16, g_frame, g_resGen, g_staticUps, cS, cO, cW));
        if (g_recent.seen(key)) { g_repeats++; MARK(1); return; }
    }
    MARK(1);
    Res* vb = res(STREAM[pe.Stream].id); Res* ib = res(curIB);
    if (ib && (ib->usage & D3DUSAGE_DYNAMIC) && !mirrored(ib)) { g_skR.add("mirror-start", VI); return; }
    const bool dynVb = vb && (vb->usage & D3DUSAGE_DYNAMIC);
    if (dynVb) {   // 23.12: dynamic vertex buffer (rt_dyn=1): plain opaque draws only (the ship parts are "tree" draws: position + world)
        if (!g_dynOn || SK || SW || VC.alphaT || instanced) { g_skipDyn++; g_skR.add("dynamic", VI, false); return; }
        if (g_dynFrameDraws >= (uint32_t)g_dynMax) { g_dynCapped++; return; }
        if (!mirrored(vb)) { g_skR.add("mirror-start", VI); return; }
    }
    if (!vb || !ib || vb->cpu.empty() || ib->cpu.empty() || !STREAM[pe.Stream].stride) { g_skipDyn++; g_skR.add(!vb || !ib ? "nobuf" : "nocpu", VI, false); return; }
    // B20.10 review item 2 / 10 (review_b2010/findings_render.md): a DYNAMIC buffer's mirror starts zero-filled, so mirrored() alone does not
    // mean its bytes are real. Every dynamic range the decode reads must also be covered (written since the mirror started): the index range
    // (here for the static-VB path; the dynamic-VB path checks it below), the bone / weight / UV ranges and the instance rows (loop below).
    // Not covered -> skipped ("uncovered") until it is. Before, such a draw built its BLAS from zeros (degenerate triangles, bone 0, zero rows)
    // and, with no later upload, M.ibUp never changed, so that mesh stayed cached and was never verified or rebuilt; now an uncovered range
    // makes no record, so no MeshRec is built from it. Static buffers have no bits: ready (rt_vk/rt_cover.h).
    auto ready = [](const Res* r, size_t off, size_t len) { return !r || rtcover::ready(r->rtCov, r->cpu.size(), off, len); };
    const uint32_t vFirst = (uint32_t)std::max(0, d.baseVertex + (int)d.minIndex);
    if (!dynVb) {
        const size_t isz = ib->ibFmt == D3DFMT_INDEX32 ? 4 : 2, n = d.type == D3DPT_TRIANGLELIST ? (size_t)d.primCount * 3 : (size_t)d.primCount + 2;
        if (!ready(ib, (size_t)d.startIndex * isz, n * isz)) { g_skR.add("uncovered", VI); return; }
    }
    {   // the other streams the decode reads (bones, weights, UVs): dynamic ones must be mirrored and the drawn vertex range covered
        uint32_t ss[3]; int k = 0; if (SK || SW) ss[k++] = DI->be.Stream; if (SW) ss[k++] = DI->we.Stream; if (VC.alphaT) ss[k++] = DI->te.Stream;
        for (int q = 0; q < k; q++) { Res* sr = res(STREAM[ss[q]].id); if (sr && (sr->usage & D3DUSAGE_DYNAMIC) && !mirrored(sr)) { g_skR.add("mirror-start", VI); return; }
            const size_t st = STREAM[ss[q]].stride;
            if (!ready(sr, (size_t)STREAM[ss[q]].off + (size_t)vFirst * st, (size_t)d.numVertices * st)) { g_skR.add("uncovered", VI); return; } }
    }
    FrameBuf& fb = *g_fb; MARK(2);
    GRec* gp = fb.slot(); if (!gp) { g_recFull++; return; }
    GRec& g = *gp;
    GExt* X = nullptr;
    if (SK || SW || VC.alphaT || instanced || dynVb) {
        X = (GExt*)fb.arena.alloc(sizeof(GExt)); if (!X) { g_recFull++; return; }
        memset(X, 0, sizeof *X);
    }
    if (dynVb) {   // the drawn vertex range and the index range, copied now (the game rewrites the buffer; the worker reads only the copies)
        const uint32_t stride = STREAM[pe.Stream].stride, first = (uint32_t)std::max(0, d.baseVertex + (int)d.minIndex);
        const size_t v0 = (size_t)STREAM[pe.Stream].off + (size_t)first * stride, vl = (size_t)d.numVertices * stride;
        const size_t isz = ib->ibFmt == D3DFMT_INDEX32 ? 4 : 2, n = d.type == D3DPT_TRIANGLELIST ? (size_t)d.primCount * 3 : (size_t)d.primCount + 2, i0 = (size_t)d.startIndex * isz, il = n * isz;
        if (!d.numVertices || v0 + vl > vb->cpu.size() || i0 + il > ib->cpu.size() || vl > Arena::kChunk || il > Arena::kChunk) { g_dynOther++; return; }
        if (!covered(vb, v0, vl) || !covered(ib, i0, il)) { g_dynUncovered++; return; }
        // 24.12: IJN11's ~7 dynamic draws a frame are ~3 ship flags (CPU cloth), drawn again for every cascade and the collect pass
        const uint8_t *lv = vb->cpu.data() + v0, *li = ib->cpu.data() + i0; const GRec* same = nullptr;
        for (uint32_t k : fb.dynRecs) { const GRec& q = fb.at(k);
            if (q.d.type != d.type || q.d.minIndex != d.minIndex || q.d.numVertices != d.numVertices || q.stride != stride || q.ibFmt != ib->ibFmt || q.di->pe.Offset != pe.Offset || q.di->pe.Type != pe.Type || q.x->dvLen != vl || q.x->dixLen != il) continue;
            if (same ? q.x->dv != same->x->dv : memcmp(q.x->dv, lv, vl) || memcmp(q.x->dix, li, il)) continue;
            same = &q; if (!memcmp(q.S, cS, 16) && !memcmp(q.O, cO, 16) && !memcmp(q.W, cW, 64)) { g_repeats++; return; } }
        if (same) { X->dv = same->x->dv; X->dix = same->x->dix; }
        else {
            if (g_dynFrameBytes + vl + il > kDynBytesFrame) { g_dynCapped++; return; }
            uint8_t* pv = fb.arena.alloc(vl); uint8_t* pi = pv ? fb.arena.alloc(il) : nullptr; if (!pv || !pi) { g_recFull++; return; }
            memcpy(pv, lv, vl); memcpy(pi, li, il); X->dv = pv; X->dix = pi; g_dynFrameBytes += vl + il; g_dynBytes += vl + il; }
        X->dvLen = (uint32_t)vl; X->dixLen = (uint32_t)il; g_dynFrameDraws++; g_dynRecs++; fb.dynRecs.push_back(fb.n);
    }
    g.d = d; g.frame = fb.frame; g.vi = VI; g.di = DI; g.x = X;
    g.vbId = STREAM[pe.Stream].id; g.vbOff = STREAM[pe.Stream].off; g.stride = STREAM[pe.Stream].stride; g.ib = curIB; g.ibFmt = ib->ibFmt; g.vbUp = vb->uploads; g.ibUp = ib->uploads; g.tex0 = TEX[0];
    g.nInst = 0;
    auto strm = [](uint32_t o[3], uint32_t s) { o[0] = STREAM[s].id; o[1] = STREAM[s].off; o[2] = STREAM[s].stride; };
    if (SK || SW) strm(X->bS, DI->be.Stream); if (SW) strm(X->wS, DI->we.Stream); if (VC.alphaT) strm(X->tS, DI->te.Stream);
    memcpy(g.S, cS, 16); memcpy(g.O, cO, 16); memcpy(g.W, cW, 64); MARK(3);
    if (VC.alphaT) { X->uvSO[0] = VSC[R.scale + DI->tIdx][0]; X->uvSO[1] = VSC[R.scale + DI->tIdx][1]; X->uvSO[2] = VSC[R.offset + DI->tIdx][0]; X->uvSO[3] = VSC[R.offset + DI->tIdx][1]; }
    if (SK) { X->bsc = VSC[SK->scale][SK->scaleComp]; X->bof = VSC[SK->offset][SK->offsetComp]; }
    if (SK || SW) {   // the palette (and the weighted shaders' weight / index / world rows c152..c162): c77 .. the shader's top, once per change
        const uint32_t top = std::min<uint32_t>(256, std::min(g_vscTop, vs->top));
        if (top <= 77) { g_skR.add("skin-pal", VI); return; }
        if (g_rtPalDirty || !fb.lastPal || fb.lastPalN != top - 77) {
            uint8_t* p = fb.arena.alloc((top - 77) * 16); if (!p) { g_recFull++; return; }
            memcpy(p, VSC[77], (top - 77) * 16); fb.lastPal = (const float(*)[4])p; fb.lastPalN = top - 77; g_rtPalDirty = false; g_palCopies++; g_palBytes += (top - 77) * 16;
        }
        X->pal = fb.lastPal; X->palN = fb.lastPalN; g_skinRecs++;
    }
    if (instanced) {   // the instance rows: bytes of each row stream from instance 0 (copied: the game rewrites these dynamic buffers every frame)
        const uint32_t n = std::max(1u, FREQ[pe.Stream] & 0x3FFFFFFFu); g.nInst = n;
        for (int r = 0; r < 3; r++) {
            const D3DVERTEXELEMENT9& e = *rows[r]; X->rowE[r] = e; X->instStride[r] = STREAM[e.Stream].stride;
            int same = -1; for (int q = 0; q < r; q++) if (rows[q]->Stream == e.Stream) same = q;
            if (same >= 0) { X->inst[r] = X->inst[same]; X->instLen[r] = X->instLen[same]; continue; }
            Res* sb = res(STREAM[e.Stream].id); const size_t off = STREAM[e.Stream].off;
            if (sb && (sb->usage & D3DUSAGE_DYNAMIC) && !mirrored(sb)) { g_skR.add("mirror-start", VI); return; }
            if (!sb || sb->cpu.empty() || !STREAM[e.Stream].stride || off >= sb->cpu.size()) { g_skR.add("instance-data", VI); return; }
            const size_t len = std::min<size_t>((size_t)n * STREAM[e.Stream].stride, sb->cpu.size() - off);
            if (!ready(sb, off, len)) { g_skR.add("uncovered", VI); return; }   // review item 10: dynamic rows written since the mirror started
            uint8_t* p = fb.arena.alloc(len); if (!p) { g_recFull++; return; }
            memcpy(p, sb->cpu.data() + off, len); X->inst[r] = p; X->instLen[r] = (uint32_t)len;
        }
    }
    if (plain && !((vb->usage | ib->usage) & D3DUSAGE_DYNAMIC)) g_recent.add(key);   // recorded: later copies of it this frame are left out
    MARK(4); fb.n++; publishRec(); MARK(5);
}

// worker: a dynamic-VB record's copied bytes -> positions (one w over the mesh) + a triangle list, as buildMesh does from Res::cpu
static bool decodeDyn(const GRec& g, std::vector<float>& pos, std::vector<uint32_t>& idx, float& vw) {
    const GExt& X = *g.x; const DrawIdxRec& d = g.d; const D3DVERTEXELEMENT9& pe = g.di->pe; const uint32_t nv = d.numVertices;
    pos.clear(); pos.reserve((size_t)nv * 3); bool wSet = false;
    for (uint32_t i = 0; i < nv; i++) {
        const size_t at = (size_t)i * g.stride + pe.Offset; float v[4];
        if (at + posBytes(pe.Type) > X.dvLen || !decodePos(pe.Type, X.dv + at, v)) return false;
        pos.insert(pos.end(), {v[0], v[1], v[2]});
        if (!wSet) { vw = v[3]; wSet = true; } else if (std::fabs(v[3] - vw) > 1e-5f) return false;
    }
    const bool i32 = g.ibFmt == D3DFMT_INDEX32; const size_t isz = i32 ? 4 : 2, n = X.dixLen / isz;
    std::vector<uint32_t> raw; raw.reserve(n); idx.clear();
    for (size_t i = 0; i < n; i++) { const uint8_t* q = X.dix + i * isz; uint32_t x; if (i32) memcpy(&x, q, 4); else { uint16_t y; memcpy(&y, q, 2); x = y; }
        if (x < d.minIndex || x - d.minIndex >= nv) return false; raw.push_back(x - d.minIndex); }
    if (d.type == D3DPT_TRIANGLELIST) idx = std::move(raw);
    else for (size_t i = 0; i + 2 < raw.size(); i++) { const uint32_t a = raw[i], b = raw[i + 1], c = raw[i + 2]; if (a == b || b == c || a == c) continue;
        if (i & 1) idx.insert(idx.end(), {b, a, c}); else idx.insert(idx.end(), {a, b, c}); }
    return !idx.empty();
}
// worker (or renderer with rt_worker=0): mesh key, cache lookup, instances
static void process(FrameBuf& fb, uint32_t i) {
    const GRec& g = fb.at(i); const VsInfo& VC = *g.vi; const DeclInfo& DI = *g.di; const VsRegs& R = *VC.R; const SkinRegs* SK = VC.SK; const SkinW* SW = VC.SW;
    const DrawIdxRec& d = g.d; const D3DVERTEXELEMENT9& pe = DI.pe; const bool alphaT = VC.alphaT;
    if (g.frame != g_wFrame) {   // first record of a frame: the worker's per-frame state (here, not on the renderer thread: these maps free ~1,000 nodes)
        g_wFrame = g.frame; g_instKeys.clear(); g_meshOcc.clear(); if (!g_curW.w.empty()) { std::swap(g_prevW, g_curW); g_curW.clear(); } g_newThisFrame = 0; g_dynFrameTris = 0; }
    const GExt& X = g.x ? *g.x : kNoExt;
    auto palRow = [&](int r) -> const float* { return r >= 77 && (uint32_t)(r - 77) < X.palN ? X.pal[r - 77] : nullptr; };
    // skinned: the bone of a vertex = floor(bi * C[scale] + C[offset]) -> those constants are part of the key
    float bsc = X.bsc, bof = X.bof;
    if (SW) { float k4[16]; const float* r4[4] = {palRow(SW->ws), palRow(SW->wo), palRow(SW->is), palRow(SW->io)};
              if (!r4[0] || !r4[1] || !r4[2] || !r4[3] || !palRow(SW->world + 3)) { g_skW.add("skin-pal", g.vi); return; }
              for (int k = 0; k < 4; k++) memcpy(k4 + 4 * k, r4[k], 16); const uint64_t h = rtgather::hash(k4, sizeof k4); bsc = (float)(h & 0xffffff); bof = (float)(h >> 40); }
    uint32_t bsU, boU; memcpy(&bsU, &bsc, 4); memcpy(&boU, &bof, 4);
    // (no upload counters in the key: the game re-uploads parts of big static buffers; a changed counter is checked by the content)
    const uint32_t kk[17] = {g.vbId, g.vbOff, g.stride, (uint32_t)pe.Offset | ((uint32_t)pe.Type << 16), 0u, g.ib, 0u, g.ibFmt,
                             d.startIndex, d.primCount, (uint32_t)d.baseVertex, d.minIndex, d.numVertices, d.type, bsU, boU, (SK || SW) ? (uint32_t)DI.be.Offset | ((uint32_t)DI.be.Type << 16) | ((uint32_t)DI.be.Stream << 24) : 0u};
    uint64_t mk = rtgather::hash(kk, sizeof kk);
    if (alphaT) mk = hashf(hashf(mk, X.uvSO, sizeof X.uvSO), &g.tex0, sizeof g.tex0);
    if (X.dv) {   // dynamic VB (23.12): decoded here into this frame's list; rtvk builds it in this frame's command buffer
        if (fb.nDyn >= fb.dyn.size()) fb.dyn.emplace_back();
        FrameBuf::DynGeo& G = fb.dyn[fb.nDyn]; float vw = 1;
        if (!decodeDyn(g, G.pos, G.idx, vw)) { g_skW.add("dyn-decode", g.vi); return; }
        if (g_dynFrameTris + G.idx.size() / 3 > g_dynTrisCap) { g_dynTrisCapped++; return; }
        float D[4][4] = {}; for (int c = 0; c < 3; c++) { D[c][c] = g.S[c]; D[c][3] = g.O[c]; } D[3][3] = vw * g.S[3] + g.O[3];
        float Mx[4][4]; for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) { float t = 0; for (int k = 0; k < 4; k++) t += g.W[r][k] * D[k][c]; Mx[r][c] = t; }
        if (std::fabs(Mx[3][0]) > 1e-6f || std::fabs(Mx[3][1]) > 1e-6f || std::fabs(Mx[3][2]) > 1e-6f || std::fabs(Mx[3][3]) < 1e-6f) { g_skW.add("projective", g.vi); return; }
        const float kk3 = Mx[3][3]; for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) G.world[c * 4 + r] = Mx[r][c] / kk3;   // D3D row-vector layout (rt_vk.h)
        G.world[3] = G.world[7] = G.world[11] = 0; G.world[15] = 1;
        g_dynFrameTris += G.idx.size() / 3; fb.nDyn++; g_dynDecoded++; return;
    }
    auto it = g_mesh.find(mk);
    if (it == g_mesh.end()) {   // new mesh: decoded by the renderer thread at the start of the next frame
        if (g_newThisFrame >= (uint32_t)g_budget) { g_budgetWait++; return; }   // spread the BLAS builds over frames
        g_newThisFrame++; MeshRec ph; ph.pending = true; g_mesh.emplace(mk, std::move(ph)); fb.misses.push_back({i, mk}); return;
    }
    MeshRec& M = it->second;
    if (M.pending) return;
    if ((M.vbUp != g.vbUp || M.ibUp != g.ibUp) && !M.verify) { M.verify = true; fb.verifies.push_back({i, mk}); }   // buffer written since: same bytes? (next frame)
    M.last = g.frame;
    if (g_check && g.frame == (uint32_t)g_check) { auto& c = g_vsSeen[VC.name]; c[0]++; c[2] += (uint32_t)M.pieces.size(); }
    if (M.pieces.empty()) return;
    for (const auto& [bone, id] : M.pieces) {
    // object -> world: p = v * scale + offset (COMPACT vertices, cVtxElemScale / Offset), then cWorldMat rows (none = world space already)
    // (x, y, z, 1) of the BLAS -> (v.xyz * s.xyz + o.xyz, w * s.w + o.w): the VS dots the whole float4 with the world rows (bterrain: w is not 1)
    float D[4][4] = {}; for (int c = 0; c < 3; c++) { D[c][c] = g.S[c]; D[c][3] = g.O[c]; }
    D[3][3] = M.w * g.S[3] + g.O[3];
    auto putM = [&](float Mx[4][4]) {
        // homogeneous world point: affine only when its w is the same for every vertex (row 3 = 0 0 0 k): divide by k
        if (std::fabs(Mx[3][0]) > 1e-6f || std::fabs(Mx[3][1]) > 1e-6f || std::fabs(Mx[3][2]) > 1e-6f || std::fabs(Mx[3][3]) < 1e-6f) { g_skW.add("projective", g.vi); return; }
        const float k = Mx[3][3]; if (k != 1.f) for (int r = 0; r < 3; r++) for (int c = 0; c < 4; c++) Mx[r][c] /= k;
        rtvk::Instance in{}; for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) in.world[c * 4 + r] = Mx[r][c];   // D3D row-vector layout (rt_vk.h)
        in.mesh = id; in.rgba = 0xffffffffu;
        if (g_instKeys.insert(hashf(rtgather::mix(mk, (uint32_t)id), Mx, sizeof(float) * 16), 0)) {
            if (!g_motionOn) { memcpy(in.prev, in.world, sizeof in.prev); fb.inst.push_back(in); return; }   // q0 / no temporal: no object motion
            const uint64_t ok = rtgather::mix(0, (uint64_t)(uint32_t)id << 32 | g_meshOcc.next((uint32_t)id));   // (mix: a bijection, so keys stay distinct)
            const float* pv = g_prevW.find(ok);   // a match more than 50 m away is another object of the same mesh: no motion
            memcpy(in.prev, pv && std::fabs(pv[12] - in.world[12]) + std::fabs(pv[13] - in.world[13]) + std::fabs(pv[14] - in.world[14]) < 50.f ? pv : in.world, sizeof in.prev);
            g_curW.add(ok, in.world);
            fb.inst.push_back(in);
        }
    };
    auto put = [&](const float W[4][4]) {   // M = W * D; W rows as the VS dots them
        float Mx[4][4]; for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) { float s = 0; for (int k = 0; k < 4; k++) s += W[r][k] * D[k][c]; Mx[r][c] = s; }
        if (bone >= 0) { Mx[3][0] = Mx[3][1] = Mx[3][2] = 0; Mx[3][3] = 1; }   // rigid skinned VS: world.w = 1 (def0.y), not dotted
        putM(Mx);
    };
    float W[4][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
    if (bone >= 0 && SK) { const float* pr = palRow(SK->palette + bone * SK->stride); if (!pr || !palRow(SK->palette + bone * SK->stride + 2)) { g_skW.add("skin-pal", g.vi); continue; }
        for (int r = 0; r < 3; r++) for (int c = 0; c < 4; c++) W[r][c] = pr[r * 4 + c]; put(W); continue; }   // palette rows (3x4)
    if (bone >= 0 && SW) {   // M = World * [bone rows * D with w = 1]: put() multiplies by D, so fold World into the bone rows and keep D's w
        const float* pr = palRow(SW->palette + bone * 3); if (!pr || !palRow(SW->palette + bone * 3 + 2)) { g_skW.add("skin-pal", g.vi); continue; }
        float B[4][4] = {}; for (int r = 0; r < 3; r++) for (int c = 0; c < 4; c++) B[r][c] = pr[r * 4 + c]; B[3][3] = 1;
        float BD[4][4]; for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) { float t = 0; for (int k = 0; k < 4; k++) t += B[r][k] * D[k][c]; BD[r][c] = t; }
        BD[3][0] = BD[3][1] = BD[3][2] = 0; BD[3][3] = 1;   // skinned p.w = 1 (def0.y)
        float Mx[4][4]; for (int r = 0; r < 4; r++) { const float* wr = palRow(SW->world + r); for (int c = 0; c < 4; c++) { float t = 0; for (int k = 0; k < 4; k++) t += wr[k] * BD[k][c]; Mx[r][c] = t; } }
        putM(Mx); continue; }
    if (!g.nInst) { put(g.W); continue; }
    for (uint32_t k = 0; k < g.nInst; k++) {
        bool ok = true;
        for (int r = 0; r < 3 && ok; r++) {
            const size_t at = (size_t)k * X.instStride[r] + X.rowE[r].Offset;
            if (at + posBytes(X.rowE[r].Type) > X.instLen[r] || !decodePos(X.rowE[r].Type, X.inst[r] + at, W[r])) ok = false;
        }
        if (!ok) { g_skW.add("instance-data", g.vi); return; }
        W[3][0] = W[3][1] = W[3][2] = 0; W[3][3] = 1; put(W);
    }
    }   // pieces
}

// renderer thread, start of a frame (worker drained): the bytes a record's mesh reads (position range + index range)
static uint64_t contentOf(const GRec& g, Res* vb, Res* ib) {
    const DrawIdxRec& d = g.d; const uint32_t first = (uint32_t)std::max(0, d.baseVertex + (int)d.minIndex);
    const size_t v0 = (size_t)g.vbOff + (size_t)first * g.stride, vn_ = (size_t)d.numVertices * g.stride;
    const size_t isz = ib->ibFmt == D3DFMT_INDEX32 ? 4 : 2, n = d.type == D3DPT_TRIANGLELIST ? d.primCount * 3 : d.primCount + 2, i0 = (size_t)d.startIndex * isz;
    if (v0 + vn_ > vb->cpu.size() || i0 + n * isz > ib->cpu.size()) return 0;
    return hashf(rtgather::hash(vb->cpu.data() + v0, vn_), ib->cpu.data() + i0, n * isz);
}
// renderer thread, start of a frame: decode a missed mesh from the live CPU copies -> BLAS pieces (rtvk::addMesh)
static void buildMesh(const GRec& g, MeshRec& rec) {
    const GExt& X = g.x ? *g.x : kNoExt;
    const VsInfo& VC = *g.vi; const DeclInfo& DI = *g.di; const SkinRegs* SK = VC.SK; const SkinW* SW = VC.SW; const std::string& vn = VC.name;
    const DrawIdxRec& d = g.d; const D3DVERTEXELEMENT9& pe = DI.pe; const bool alphaT = VC.alphaT;
    rec.pending = false; rec.last = g.frame;
    Res* vb = res(g.vbId); Res* ib = res(g.ib);
    if (!vb || !ib || vb->cpu.empty() || ib->cpu.empty()) { g_skR.add("gone", g.vi); return; }
    const uint32_t stride = g.stride, first = (uint32_t)std::max(0, d.baseVertex + (int)d.minIndex);
    std::vector<std::pair<int, int>> pieces; const double trisBefore = g_tris;
    std::vector<float> pos; pos.reserve(d.numVertices * 3); bool ok = d.numVertices > 0; float vw = 1; bool wSet = false;
    const size_t base = (size_t)g.vbOff + pe.Offset;
    for (uint32_t i = 0; i < d.numVertices && ok; i++) {
        const size_t at = base + (size_t)(first + i) * stride; float v[4];
        if (at + posBytes(pe.Type) > vb->cpu.size() || !decodePos(pe.Type, vb->cpu.data() + at, v)) { ok = false; g_skR.add(at + posBytes(pe.Type) > vb->cpu.size() ? "pos-range" : "pos-type", g.vi); break; }
        pos.insert(pos.end(), {v[0], v[1], v[2]});
        if (!wSet) { vw = v[3]; wSet = true; } else if (std::fabs(v[3] - vw) > 1e-5f) { ok = false; g_skR.add("w-varies", g.vi); break; }   // the VS dots all four components
    }
    std::vector<uint32_t> idx; const bool i32 = ib->ibFmt == D3DFMT_INDEX32; const size_t isz = i32 ? 4 : 2;
    const uint32_t n = d.type == D3DPT_TRIANGLELIST ? d.primCount * 3 : d.primCount + 2;
    if ((size_t)(d.startIndex + n) * isz > ib->cpu.size()) { ok = false; g_skR.add("ib-range", g.vi); }
    std::vector<uint32_t> raw; raw.reserve(n);
    for (uint32_t i = 0; i < n && ok; i++) {
        const uint8_t* q = ib->cpu.data() + (size_t)(d.startIndex + i) * isz; const uint32_t x = i32 ? *(const uint32_t*)q : *(const uint16_t*)q;
        if (x < d.minIndex || x - d.minIndex >= d.numVertices) { ok = false; g_skR.add("index-range", g.vi); break; } raw.push_back(x - d.minIndex);
    }
    if (ok && d.type == D3DPT_TRIANGLELIST) idx = std::move(raw);
    else if (ok) for (uint32_t i = 0; i + 2 < raw.size(); i++) {   // strip -> list, degenerate triangles dropped
        const uint32_t a = raw[i], b = raw[i + 1], c = raw[i + 2]; if (a == b || b == c || a == c) continue;
        if (i & 1) idx.insert(idx.end(), {b, a, c}); else idx.insert(idx.end(), {a, b, c});
    }
    // bone of every vertex (skinned): rigid one-bone skinning, so the mesh splits into one rigid BLAS per bone (a triangle goes with
    // its first vertex's bone); per frame each piece is an instance with that bone's palette rows. No per-frame BLAS rebuild or refit.
    std::vector<int> bone;
    auto palRow = [&](int r) -> const float* { return r >= 77 && (uint32_t)(r - 77) < X.palN ? X.pal[r - 77] : nullptr; };
    if (ok && (SK || SW)) {
        const D3DVERTEXELEMENT9& be = DI.be; const D3DVERTEXELEMENT9& we = DI.we;
        Res* bb = res(X.bS[0]); const uint32_t bst = X.bS[2];
        Res* wb = SW ? res(X.wS[0]) : nullptr; const uint32_t wst = SW ? X.wS[2] : 0;
        const float *sws = SW ? palRow(SW->ws) : nullptr, *swo = SW ? palRow(SW->wo) : nullptr, *sis = SW ? palRow(SW->is) : nullptr, *sio = SW ? palRow(SW->io) : nullptr;
        if (!bb || bb->cpu.empty() || !bst || (SW && (!wb || wb->cpu.empty() || !wst || !sws || !swo || !sis || !sio))) ok = false;
        for (uint32_t i = 0; i < d.numVertices && ok; i++) {
            const size_t at = (size_t)X.bS[1] + be.Offset + (size_t)(first + i) * bst; float v[4];
            if (at + 4 > bb->cpu.size() || !decodeAny(be.Type, bb->cpu.data() + at, v)) { ok = false; break; }
            int b;
            if (SK) b = (int)std::floor(v[SK->inComp] * X.bsc + X.bof);
            else {
                const size_t aw = (size_t)X.wS[1] + we.Offset + (size_t)(first + i) * wst; float w[4];
                if (aw + posBytes(we.Type) > wb->cpu.size() || !decodeAny(we.Type, wb->cpu.data() + aw, w)) { ok = false; break; }
                int best = 0; float bw = -1e30f;
                for (int k = 0; k < 4; k++) { const float wk = w[k] * sws[k] + swo[k]; if (wk > bw) { bw = wk; best = k; } }
                b = (int)std::floor(v[best] * sis[best] + sio[best]);
            }
            const int pal = SK ? SK->palette : SW->palette, str = SK ? SK->stride : 3;
            if (b < 0 || pal + b * str + 2 > 255) { ok = false; break; }
            bone.push_back(b);
        }
        if (!ok) g_skR.add("skin-bones", g.vi);
    }
    auto addPiece = [&](int b, const std::vector<uint32_t>& ix) {   // compact the vertices of this piece, BLAS, bookkeeping
        std::vector<uint32_t> remap(d.numVertices, ~0u), li; std::vector<float> lp; li.reserve(ix.size());
        for (uint32_t v : ix) { if (remap[v] == ~0u) { remap[v] = (uint32_t)(lp.size() / 3); lp.insert(lp.end(), {pos[v * 3], pos[v * 3 + 1], pos[v * 3 + 2]}); } li.push_back(remap[v]); }
        if (g_tris + li.size() / 3 > g_trisCap) return;
        const int id = rtvk::addMesh(lp.data(), (uint32_t)(lp.size() / 3), li.data(), (uint32_t)li.size());
        if (id < 0) return;
        g_tris += li.size() / 3; std::array<float, 6> bx{1e30f, 1e30f, 1e30f, -1e30f, -1e30f, -1e30f};
        for (size_t k = 0; k < lp.size(); k += 3) for (int c = 0; c < 3; c++) { bx[c] = std::min(bx[c], lp[k + c]); bx[3 + c] = std::max(bx[3 + c], lp[k + c]); }
        g_meshBox[id] = bx; g_meshVs[id] = vn; pieces.push_back({b, id});
    };
    if (ok && !idx.empty()) {
        std::vector<float> uvs; Res* atex = alphaT ? res(g.tex0) : nullptr;
        if (alphaT) {   // UVs of the range, in texture space
            const D3DVERTEXELEMENT9& te = DI.te; Res* tb = res(X.tS[0]); const uint32_t tst = X.tS[2]; uvs.reserve(d.numVertices * 2);
            for (uint32_t i = 0; i < d.numVertices && tb && !tb->cpu.empty() && tst; i++) {
                const size_t at = (size_t)X.tS[1] + te.Offset + (size_t)(first + i) * tst; float v[4];
                if (at + posBytes(te.Type) > tb->cpu.size() || !decodeAny(te.Type, tb->cpu.data() + at, v)) break;
                uvs.push_back(v[0] * X.uvSO[0] + X.uvSO[2]); uvs.push_back(v[1] * X.uvSO[1] + X.uvSO[3]);
            }
            if (uvs.size() != (size_t)d.numVertices * 2 || !atex || !atex->tex) { g_skR.add("alpha-uvdecode", g.vi); uvs.clear(); }
        }
        if (alphaT && uvs.empty()) { /* nothing: no UVs, no mesh */ }
        else if (!SK && !SW) { if (g_tris + idx.size() / 3 <= g_trisCap) {
            ComPtr<ID3D11Texture2D> t2; if (alphaT) atex->tex.As(&t2);
            int id = alphaT && t2 ? rtvk::addMeshAlpha(pos.data(), uvs.data(), d.numVertices, idx.data(), (uint32_t)idx.size(), t2.Get()) : -3;
            if (id == -3 || id == -2) id = rtvk::addMesh(pos.data(), d.numVertices, idx.data(), (uint32_t)idx.size());   // opaque (or the alpha table is full)
            else if (alphaT && id >= 0) g_alphaMeshes++;
            if (id >= 0) { g_tris += idx.size() / 3; std::array<float, 6> bx{1e30f, 1e30f, 1e30f, -1e30f, -1e30f, -1e30f};
                for (size_t k = 0; k < pos.size(); k += 3) for (int c = 0; c < 3; c++) { bx[c] = std::min(bx[c], pos[k + c]); bx[3 + c] = std::max(bx[3 + c], pos[k + c]); }
                g_meshBox[id] = bx; g_meshVs[id] = vn; pieces.push_back({-1, id}); } } }
        else { std::map<int, std::vector<uint32_t>> byBone; for (size_t t = 0; t + 2 < idx.size(); t += 3) { auto& v = byBone[bone[idx[t]]]; v.insert(v.end(), {idx[t], idx[t + 1], idx[t + 2]}); }
               for (auto& [b, ix] : byBone) addPiece(b, ix);
               g_skinPieces += pieces.size(); }
    }
    rec.tris = g_tris - trisBefore; rec.pieces = std::move(pieces); rec.w = vw; rec.vbUp = vb->uploads; rec.ibUp = ib->uploads; rec.content = contentOf(g, vb, ib);
}
struct Cls { bool collectPs, noGeo; const VsInfo* vi; };   // (no Shader pointers: a handle can be released and its id reused)
static std::unordered_map<uint64_t, Cls> cls;
static void releasePieces(const MeshRec& mesh) {
    for (const auto& piece : mesh.pieces) {
        rtvk::removeMesh(piece.second);
        g_meshBox.erase(piece.second);
        g_meshVs.erase(piece.second);
    }
}
static void forgetWorld() {
    drain();
    for (auto& fb : g_bufs) {
        fb.inst.clear(); fb.misses.clear(); fb.verifies.clear();
        fb.dynRecs.clear(); fb.nDyn = 0; fb.lastPal = nullptr;
    }
    // Host bumped g_shaderGen before entering here, invalidating onDraw's fast slots.
    cls.clear();
    g_skR.m.clear(); g_skW.m.clear();
    vsInfo(0, nullptr);
    declInfo(0, true);   // no queued record can still read its declaration
    for (const auto& entry : g_mesh) releasePieces(entry.second);
    g_mesh.clear(); g_tris = 0;
    g_prevW.clear(); g_curW.clear();
    g_instKeys.clear(); g_meshOcc.clear();
    g_recent = {}; g_wFrame = ~0u;
    g_histFrame = ~0u - 1;
    g_haveCollect = g_done = false;
    g_rtPalDirty = true;
}
// start of a frame (worker drained): content checks and new meshes of the frame just finished
static void resolve(FrameBuf& pb) {
    for (const MissRec& v : pb.verifies) {
        auto it = g_mesh.find(v.key); if (it == g_mesh.end() || it->second.pending) continue;
        MeshRec& M = it->second; M.verify = false; const GRec& g = pb.at(v.rec); Res* vb = res(g.vbId); Res* ib = res(g.ib);
        if (vb && ib && contentOf(g, vb, ib) == M.content) { M.vbUp = vb->uploads; M.ibUp = ib->uploads; g_reuseSame++; }
        else { releasePieces(M); g_tris -= M.tris; g_mesh.erase(it); g_rebuilt++; }
    }
    for (const MissRec& m : pb.misses) {
        auto it = g_mesh.find(m.key); if (it == g_mesh.end() || !it->second.pending) continue;
        buildMesh(pb.at(m.rec), it->second);
    }
    pb.misses.clear(); pb.verifies.clear();
}
// timed for one draw in 13 (two clock reads for each of ~2,900 draws were ~0.03 ms a frame of their own); g_tkRead = what the reads cost, taken off
static uint64_t g_snapN;
static void addGeometry(const DrawIdxRec& d, const Shader* vs, const Shader* ps, const VsInfo* VI) {
    g_geoDraws++; if (!g_samp) { snap(d, vs, ps, VI); return; }
    const uint64_t t0 = g_mkT = tsc(); snap(d, vs, ps, VI); const uint64_t t = tsc() - t0; g_tkSnap += t - std::min(t, g_tkRead); g_snapN++; }
static const std::vector<rtvk::Instance>* g_traceList = &g_bufs[0].inst;
static void initGather() {
    for (auto& b : g_bufs) b.inst.reserve(4096);
    calibrate(); g_fb->frame = g_frame;
    if (g_rtOpt.worker) { g_wk = new Worker; g_wk->cur.store(g_fb); g_async = true; std::thread(workerMain).detach(); }   // phase 5: geometry on a worker thread
    Log("RT geometry: %s", g_async ? "worker thread (records snapshotted on the renderer thread, fence before the trace)" : "rt_worker=0: on the renderer thread");
}
static std::string skipLine() {   // (worker drained)
    std::map<std::string, uint64_t> all; for (const SkipMap* sm : {&g_skR, &g_skW}) for (auto& [k, n] : sm->m) all[std::string(k.first) + " " + (k.second ? k.second->name : std::string("-"))] += n;
    std::string w; for (auto& [k, n] : all) w += " [" + k + " " + std::to_string(n) + "]"; return w;
}

static bool inv4(const float m[4][4], double o[4][4]) {   // in double: the float version moved every reconstructed point a little each time the camera did
    double a[16], inv[16]; for (int i = 0; i < 16; i++) a[i] = (&m[0][0])[i];
    inv[0] = a[5]*a[10]*a[15]-a[5]*a[11]*a[14]-a[9]*a[6]*a[15]+a[9]*a[7]*a[14]+a[13]*a[6]*a[11]-a[13]*a[7]*a[10];
    inv[4] = -a[4]*a[10]*a[15]+a[4]*a[11]*a[14]+a[8]*a[6]*a[15]-a[8]*a[7]*a[14]-a[12]*a[6]*a[11]+a[12]*a[7]*a[10];
    inv[8] = a[4]*a[9]*a[15]-a[4]*a[11]*a[13]-a[8]*a[5]*a[15]+a[8]*a[7]*a[13]+a[12]*a[5]*a[11]-a[12]*a[7]*a[9];
    inv[12] = -a[4]*a[9]*a[14]+a[4]*a[10]*a[13]+a[8]*a[5]*a[14]-a[8]*a[6]*a[13]-a[12]*a[5]*a[10]+a[12]*a[6]*a[9];
    inv[1] = -a[1]*a[10]*a[15]+a[1]*a[11]*a[14]+a[9]*a[2]*a[15]-a[9]*a[3]*a[14]-a[13]*a[2]*a[11]+a[13]*a[3]*a[10];
    inv[5] = a[0]*a[10]*a[15]-a[0]*a[11]*a[14]-a[8]*a[2]*a[15]+a[8]*a[3]*a[14]+a[12]*a[2]*a[11]-a[12]*a[3]*a[10];
    inv[9] = -a[0]*a[9]*a[15]+a[0]*a[11]*a[13]+a[8]*a[1]*a[15]-a[8]*a[3]*a[13]-a[12]*a[1]*a[11]+a[12]*a[3]*a[9];
    inv[13] = a[0]*a[9]*a[14]-a[0]*a[10]*a[13]-a[8]*a[1]*a[14]+a[8]*a[2]*a[13]+a[12]*a[1]*a[10]-a[12]*a[2]*a[9];
    inv[2] = a[1]*a[6]*a[15]-a[1]*a[7]*a[14]-a[5]*a[2]*a[15]+a[5]*a[3]*a[14]+a[13]*a[2]*a[7]-a[13]*a[3]*a[6];
    inv[6] = -a[0]*a[6]*a[15]+a[0]*a[7]*a[14]+a[4]*a[2]*a[15]-a[4]*a[3]*a[14]-a[12]*a[2]*a[7]+a[12]*a[3]*a[6];
    inv[10] = a[0]*a[5]*a[15]-a[0]*a[7]*a[13]-a[4]*a[1]*a[15]+a[4]*a[3]*a[13]+a[12]*a[1]*a[7]-a[12]*a[3]*a[5];
    inv[14] = -a[0]*a[5]*a[14]+a[0]*a[6]*a[13]+a[4]*a[1]*a[14]-a[4]*a[2]*a[13]-a[12]*a[1]*a[6]+a[12]*a[2]*a[5];
    inv[3] = -a[1]*a[6]*a[11]+a[1]*a[7]*a[10]+a[5]*a[2]*a[11]-a[5]*a[3]*a[10]-a[9]*a[2]*a[7]+a[9]*a[3]*a[6];
    inv[7] = a[0]*a[6]*a[11]-a[0]*a[7]*a[10]-a[4]*a[2]*a[11]+a[4]*a[3]*a[10]+a[8]*a[2]*a[7]-a[8]*a[3]*a[6];
    inv[11] = -a[0]*a[5]*a[11]+a[0]*a[7]*a[9]+a[4]*a[1]*a[11]-a[4]*a[3]*a[9]-a[8]*a[1]*a[7]+a[8]*a[3]*a[5];
    inv[15] = a[0]*a[5]*a[10]-a[0]*a[6]*a[9]-a[4]*a[1]*a[10]+a[4]*a[2]*a[9]+a[8]*a[1]*a[6]-a[8]*a[2]*a[5];
    const double det = a[0] * inv[0] + a[1] * inv[4] + a[2] * inv[8] + a[3] * inv[12]; if (std::fabs(det) < 1e-30) return false;
    for (int i = 0; i < 16; i++) (&o[0][0])[i] = inv[i] / det; return true;
}

// read back the game's mask (.x of the copy) and the RT mask: agreement of shadow / lit over the pixels with depth (game .yzw != 0)
// rt_check: the RT mask against the game's own atlas mask; with the composed ShadowTexture and the depth (phase 4) also the distance
// policy: past rt_far the composed result must equal the atlas (no RT-only shadow there: the too-dark distant ships)
static void check(ID3D11Texture2D* depthTex = nullptr, ID3D11Resource* finalTex = nullptr, const float (*iv)[4] = nullptr) {
    D3D11_TEXTURE2D_DESC gd; g_game->GetDesc(&gd); D3D11_TEXTURE2D_DESC md; g_mask->GetDesc(&md);
    gd.Usage = md.Usage = D3D11_USAGE_STAGING; gd.BindFlags = md.BindFlags = 0; gd.CPUAccessFlags = md.CPUAccessFlags = D3D11_CPU_ACCESS_READ; gd.MiscFlags = md.MiscFlags = 0;
    ComPtr<ID3D11Texture2D> sg, sm; dev->CreateTexture2D(&gd, nullptr, &sg); dev->CreateTexture2D(&md, nullptr, &sm);
    if (!sg || !sm) return;
    rtvk::waitIdle(); ctx->CopyResource(sg.Get(), g_game.Get()); ctx->CopyResource(sm.Get(), g_mask.Get());
    D3D11_MAPPED_SUBRESOURCE a{}, b{}; if (FAILED(ctx->Map(sg.Get(), 0, D3D11_MAP_READ, 0, &a))) return; if (FAILED(ctx->Map(sm.Get(), 0, D3D11_MAP_READ, 0, &b))) { ctx->Unmap(sg.Get(), 0); return; }
    uint64_t n = 0, agree = 0, gs = 0, rs = 0, both = 0;
    std::vector<uint8_t> pa(gd.Width * gd.Height), pr(gd.Width * gd.Height);   // rt_check pictures: atlas mask, RT mask (PGM, in the run folder)
    for (uint32_t y = 0; y < gd.Height; y++) for (uint32_t x = 0; x < gd.Width; x++) {
        const uint8_t* g = (const uint8_t*)a.pData + y * a.RowPitch + x * 4; const float m = ((const float*)((const uint8_t*)b.pData + y * b.RowPitch))[x];
        // A8R8G8B8 in memory B G R A: the shader's .x (shadow) = R = byte 2, its .yzw (packed depth) = G B A = bytes 1 0 3
        if ((!g[0] && !g[1] && !g[3]) || (g[0] == 255 && g[1] == 255 && g[3] == 255)) continue;   // packed depth 0 or 1 = nothing drawn / sky
        pa[y * gd.Width + x] = g[2]; pr[y * gd.Width + x] = (uint8_t)std::clamp(m * 255.f + 0.5f, 0.f, 255.f);
        const bool gS = g[2] < 128, rS = m < 0.5f; n++; agree += gS == rS; gs += gS; rs += rS; both += gS && rS;
    }
    ctx->Unmap(sg.Get(), 0); ctx->Unmap(sm.Get(), 0);
    if (depthTex && finalTex && iv) {   // distance zones: near (< 0.75 far), blend, far (> far): RT-only shadow before / after the compose
        ComPtr<ID3D11Texture2D> sf, sdp; D3D11_TEXTURE2D_DESC dd; depthTex->GetDesc(&dd); dd.Usage = D3D11_USAGE_STAGING; dd.BindFlags = 0; dd.CPUAccessFlags = D3D11_CPU_ACCESS_READ; dd.MiscFlags = 0;
        dev->CreateTexture2D(&gd, nullptr, &sf); dev->CreateTexture2D(&dd, nullptr, &sdp);
        D3D11_MAPPED_SUBRESOURCE f{}, z{};
        if (sf && sdp && dd.Width == gd.Width && dd.Height == gd.Height) {
            ctx->CopyResource(sf.Get(), finalTex); ctx->CopyResource(sdp.Get(), depthTex);
            if (SUCCEEDED(ctx->Map(sf.Get(), 0, D3D11_MAP_READ, 0, &f))) { if (SUCCEEDED(ctx->Map(sdp.Get(), 0, D3D11_MAP_READ, 0, &z))) {
                uint64_t zn[3] = {}, rawOnly[3] = {}, finOnly[3] = {}, finDiff[3] = {}; std::vector<uint8_t> pf(gd.Width * gd.Height);
                for (uint32_t y = 0; y < gd.Height; y++) for (uint32_t x = 0; x < gd.Width; x++) {
                    const size_t i = y * gd.Width + x; const float zz = (((const uint32_t*)((const uint8_t*)z.pData + y * z.RowPitch))[x] & 0xFFFFFF) / 16777215.f;
                    const uint8_t fin = ((const uint8_t*)f.pData + y * f.RowPitch + x * 4)[2]; pf[i] = fin;
                    if (zz >= 1.f || (!pa[i] && !pr[i])) continue;
                    float v[4] = {(x + 0.5f) / gd.Width * 2 - 1, 1 - (y + 0.5f) / gd.Height * 2, zz, 1}, r[4] = {};
                    for (int a2 = 0; a2 < 4; a2++) for (int k = 0; k < 4; k++) r[a2] += iv[a2][k] * v[k];
                    const float d = std::sqrt(std::pow(r[0] / r[3] - g_eye[0], 2.f) + std::pow(r[1] / r[3] - g_eye[1], 2.f) + std::pow(r[2] / r[3] - g_eye[2], 2.f));
                    const int zi = g_far <= 0 || d < g_far * 0.75f ? 0 : d < g_far ? 1 : 2;
                    const bool aS = pa[i] < 128, rS = pr[i] < 128, fS = fin < 128;
                    zn[zi]++; rawOnly[zi] += rS && !aS; finOnly[zi] += fS && !aS; finDiff[zi] += std::abs((int)fin - (int)pa[i]) > 8;
                }
                ctx->Unmap(sdp.Get(), 0);
                if (FILE* fp = fopen(("rt_final_" + std::to_string(g_frame) + ".pgm").c_str(), "wb")) { fprintf(fp, "P5\n%u %u\n255\n", gd.Width, gd.Height); fwrite(pf.data(), 1, pf.size(), fp); fclose(fp); }
                auto pc = [&](uint64_t a2, int k) { return zn[k] ? 100.0 * a2 / zn[k] : 0.0; };
                Log("RT DISTANCE CHECK frame %u (rt_far %.0f m): near %llu px RT-only shadow %.2f%% -> composed %.2f%%; blend %llu px %.2f%% -> %.2f%%; far %llu px %.2f%% -> %.2f%%, composed differs from atlas %.2f%%",
                    g_frame, g_far, (unsigned long long)zn[0], pc(rawOnly[0], 0), pc(finOnly[0], 0), (unsigned long long)zn[1], pc(rawOnly[1], 1), pc(finOnly[1], 1),
                    (unsigned long long)zn[2], pc(rawOnly[2], 2), pc(finOnly[2], 2), pc(finDiff[2], 2));
            } ctx->Unmap(sf.Get(), 0); }
        }
    }
    for (int k = 0; k < 2; k++) { const std::string fn = std::string(k ? "rt_mask_" : "rt_atlas_") + std::to_string(g_frame) + ".pgm";
        if (FILE* f = fopen(fn.c_str(), "wb")) { fprintf(f, "P5\n%u %u\n255\n", gd.Width, gd.Height); fwrite((k ? pr : pa).data(), 1, pr.size(), f); fclose(f); } }
    const double ag = n ? 100.0 * agree / n : 0, iou = (gs + rs - both) ? 100.0 * both / (gs + rs - both) : 0;
    const std::vector<rtvk::Instance>& g_inst = *g_traceList;   // the list trace() used
    for (size_t k = 0, shown = 0; k < g_inst.size() && shown < 16; k++) {   // where the instances are: world box centre of the mesh box, size (skinned first)
        const rtvk::Instance& in = g_inst[k]; if (g_meshVs[in.mesh].find("indexed") != std::string::npos && g_meshVs[in.mesh].rfind("texturedvc", 0) == 0) continue; shown++; auto bx = g_meshBox[in.mesh]; float c[3] = {(bx[0] + bx[3]) / 2, (bx[1] + bx[4]) / 2, (bx[2] + bx[5]) / 2}, w[3];
        for (int r = 0; r < 3; r++) w[r] = in.world[0 * 4 + r] * c[0] + in.world[1 * 4 + r] * c[1] + in.world[2 * 4 + r] * c[2] + in.world[3 * 4 + r];
        Log("RT inst %zu: mesh %d (%s) local box %.1f..%.1f %.1f..%.1f %.1f..%.1f -> world centre %.1f %.1f %.1f, row0 %.3f %.3f %.3f %.1f", k, in.mesh, g_meshVs[in.mesh].c_str(), bx[0], bx[3], bx[1], bx[4], bx[2], bx[5], w[0], w[1], w[2],
            in.world[0], in.world[4], in.world[8], in.world[12]);
    }
    { std::string w; for (auto& [k, c] : g_vsSeen) w += " [" + k + " draws " + std::to_string(c[0]) + " pieces " + std::to_string(c[2]) + "]"; Log("RT check frame VS:%s", w.c_str()); }
    Log("RT GAME CHECK frame %u: %llu pixels with depth, atlas shadow %.2f%%, RT shadow %.2f%%, agreement %.2f%%, shadow IoU %.1f%%, %zu instances, %zu meshes, %.2f M triangles",
        g_frame, (unsigned long long)n, n ? 100.0 * gs / n : 0, n ? 100.0 * rs / n : 0, ag, iou, g_inst.size(), g_mesh.size(), g_tris / 1e6);
}

static void trace() {
    Res* st = g_res.get(g_shadowTex); Res* dr = g_res.get(g_depthRes);
    if (!st || !dr || !st->tex || !dr->tex || dr->samples > 1 || st->samples > 1) { static int w; if (w++ < 3) Log("RT: collect pass targets not usable (MSAA or missing) -> skipped this frame"); return; }
    ComPtr<ID3D11Texture2D> stT, drT; st->tex.As(&stT); dr->tex.As(&drT); if (!stT || !drT) return;
    D3D11_TEXTURE2D_DESC sd; stT->GetDesc(&sd);
    if (!g_mask || g_mw != sd.Width || g_mh != sd.Height) {
        g_mask.Reset(); g_maskSrv.Reset(); g_game.Reset(); g_gameSrv.Reset();
        D3D11_TEXTURE2D_DESC d{}; d.Width = sd.Width; d.Height = sd.Height; d.MipLevels = 1; d.ArraySize = 1; d.Format = DXGI_FORMAT_R32_FLOAT; d.SampleDesc.Count = 1;
        d.BindFlags = D3D11_BIND_UNORDERED_ACCESS | D3D11_BIND_SHADER_RESOURCE; dev->CreateTexture2D(&d, nullptr, &g_mask); if (g_mask) dev->CreateShaderResourceView(g_mask.Get(), nullptr, &g_maskSrv);
        D3D11_TEXTURE2D_DESC g = sd; g.BindFlags = D3D11_BIND_SHADER_RESOURCE; g.MiscFlags = 0; g.CPUAccessFlags = 0; g.Usage = D3D11_USAGE_DEFAULT; dev->CreateTexture2D(&g, nullptr, &g_game);
        if (g_game) { D3D11_SHADER_RESOURCE_VIEW_DESC v{}; v.Format = DXGI_FORMAT_B8G8R8A8_UNORM; v.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D; v.Texture2D.MipLevels = 1;
                      if (FAILED(dev->CreateShaderResourceView(g_game.Get(), sd.Format == DXGI_FORMAT_B8G8R8A8_TYPELESS || sd.Format == DXGI_FORMAT_R8G8B8A8_TYPELESS ? &v : nullptr, &g_gameSrv))) g_gameSrv.Reset(); }
        g_motion.Reset(); g_motionSrv.Reset();
        if (g_motionOn) { D3D11_TEXTURE2D_DESC mo = d; mo.Format = DXGI_FORMAT_R16G16B16A16_FLOAT; dev->CreateTexture2D(&mo, nullptr, &g_motion);
                          if (g_motion) dev->CreateShaderResourceView(g_motion.Get(), nullptr, &g_motionSrv); if (!g_motionSrv) g_motion.Reset(); }
        g_mw = sd.Width; g_mh = sd.Height;
        Log("RT: mask %ux%u (ShadowTexture res %u fmt %u, depth res %u)", sd.Width, sd.Height, g_shadowTex, (unsigned)sd.Format, g_depthRes);
    }
    if (!g_mask || !g_maskSrv || !g_game || !g_gameSrv) return;
    ctx->CopyResource(g_game.Get(), stT.Get());   // the atlas mask (and the packed depth), before RT writes .x
    if (g_eflush & 1) { const uint64_t t0 = tsc(); ctx->Flush(); g_eflushes++; g_tkEflush += tsc() - t0; }   // 2b: DXVK submits the collect pass while the rest of trace() runs
    // phase 5, the fence: every record published so far is processed before the list is used. rt_plant=4 (race plant) skips it and takes
    // the list of the frame before; the race check must catch that (list of another frame, or records not yet processed)
    const bool racePlant = g_rtOpt.plant == 4;
    if (!racePlant) drain();
    const FrameBuf& L = racePlant ? g_bufs[g_fbIdx ^ 1] : *g_fb; const std::vector<rtvk::Instance>& g_inst = L.inst; g_traceList = &L.inst;
    { g_raceChecked++; const uint64_t pb = g_async ? g_pubLocal : 0, dn = g_async ? g_wk->done.load(std::memory_order_acquire) : 0;
      if ((L.frame != g_fb->frame || pb != dn) && g_raceStale++ < 3)
          Log("RT RACE CHECK FAIL: frame %u traced with the instance list of frame %u (%zu instances; records published %llu, processed %llu)", g_fb->frame, L.frame, g_inst.size(), (unsigned long long)pb, (unsigned long long)dn); }
    rtvk::Frame f{}; float iv[4][4]; double ivd[4][4];
    if (!inv4(g_vp, ivd)) return;
    for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) iv[r][c] = (float)ivd[r][c];
    for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) f.invViewProj[c * 4 + r] = (float)(r < 3 ? ivd[r][c] - (double)g_eye[r] * ivd[3][c] : ivd[3][c]);   // column-major for GLSL, relative to the eye
    f.camRel = true;
    f.cam[0] = g_eye[0]; f.cam[1] = g_eye[1]; f.cam[2] = g_eye[2];
    float l = std::sqrt(g_light[0] * g_light[0] + g_light[1] * g_light[1] + g_light[2] * g_light[2]); if (l < 1e-12f) return;
    for (int i = 0; i < 3; i++) f.sunDir[i] = -g_sunSign * g_light[i] / l;
    f.waterY = 0; f.frame = g_frame;
    if (g_traced == 0 || (g_check && g_frame == (uint32_t)g_check)) {   // where the eye and the screen centre are in the world: is the matrix right?
        auto un = [&](float x, float y, float z, float o[3]) { float v[4] = {x, y, z, 1}, r[4] = {}; for (int i = 0; i < 4; i++) for (int k = 0; k < 4; k++) r[i] += iv[i][k] * v[k]; for (int i = 0; i < 3; i++) o[i] = r[i] / r[3]; };
        float n0[3], n1[3], c5[3]; un(0, 0, 0, n0); un(0, 0, 1, n1); un(0, 0, 0.99f, c5);
        Log("RT frame %u: eye %.1f %.1f %.1f, screen centre near %.1f %.1f %.1f far %.0f %.0f %.0f (z .99: %.1f %.1f %.1f), light row %.3f %.3f %.3f %.3f -> sun %.3f %.3f %.3f, %zu instances",
            g_frame, g_eye[0], g_eye[1], g_eye[2], n0[0], n0[1], n0[2], n1[0], n1[1], n1[2], c5[0], c5[1], c5[2], g_light[0], g_light[1], g_light[2], g_light[3], f.sunDir[0], f.sunDir[1], f.sunDir[2], g_inst.size());
        if (g_check && g_frame == (uint32_t)g_check) {   // depth at a few pixels -> world (D24 in the low 24 bits)
            D3D11_TEXTURE2D_DESC dd; drT->GetDesc(&dd); dd.Usage = D3D11_USAGE_STAGING; dd.BindFlags = 0; dd.CPUAccessFlags = D3D11_CPU_ACCESS_READ; dd.MiscFlags = 0;
            ComPtr<ID3D11Texture2D> sd2; dev->CreateTexture2D(&dd, nullptr, &sd2); D3D11_MAPPED_SUBRESOURCE m{};
            if (sd2) { ctx->CopyResource(sd2.Get(), drT.Get()); if (SUCCEEDED(ctx->Map(sd2.Get(), 0, D3D11_MAP_READ, 0, &m))) {
                for (float fy : {0.3f, 0.5f, 0.7f, 0.9f}) { const uint32_t px = dd.Width / 2, py = (uint32_t)(dd.Height * fy); const uint32_t raw = ((const uint32_t*)((const uint8_t*)m.pData + py * m.RowPitch))[px];
                    const float z = (raw & 0xFFFFFF) / 16777215.f; float o[3]; un((px + 0.5f) / dd.Width * 2 - 1, 1 - (py + 0.5f) / dd.Height * 2, z, o);
                    Log("RT depth fmt %u at %u,%u: raw %08X z %.6f -> world %.1f %.1f %.1f", (unsigned)dd.Format, px, py, raw, z, o[0], o[1], o[2]); }
                ctx->Unmap(sd2.Get(), 0); } }
        }
        if (!racePlant) { const std::string w = skipLine(); if (!w.empty()) Log("RT skipped draws by reason:%s", w.c_str()); }
    }
    rtvk::setInstances(g_inst.data(), (uint32_t)g_inst.size());
    {   // dynamic-VB geometry of this frame (23.12): built in this trace's command buffer, gone with its slot
        static std::vector<rtvk::DynMesh> dm; dm.clear();
        for (uint32_t k = 0; k < L.nDyn; k++) { const FrameBuf::DynGeo& G = L.dyn[k]; rtvk::DynMesh m{}; m.xyz = G.pos.data(); m.vc = (uint32_t)(G.pos.size() / 3); m.idx = G.idx.data(); m.ic = (uint32_t)G.idx.size(); memcpy(m.world, G.world, sizeof m.world); dm.push_back(m); }
        rtvk::setDynamic(dm.data(), (uint32_t)dm.size());
        if (g_check && g_frame == (uint32_t)g_check) for (uint32_t k = 0; k < L.nDyn && k < 24; k++) {   // where the dynamic meshes are (rt_check frame)
            const FrameBuf::DynGeo& G = L.dyn[k]; float bx[6] = {1e30f, 1e30f, 1e30f, -1e30f, -1e30f, -1e30f};
            for (size_t q = 0; q < G.pos.size(); q += 3) for (int c = 0; c < 3; c++) { bx[c] = std::min(bx[c], G.pos[q + c]); bx[3 + c] = std::max(bx[3 + c], G.pos[q + c]); }
            const float c3[3] = {(bx[0] + bx[3]) / 2, (bx[1] + bx[4]) / 2, (bx[2] + bx[5]) / 2}; float w[3];
            for (int r = 0; r < 3; r++) w[r] = G.world[0 * 4 + r] * c3[0] + G.world[1 * 4 + r] * c3[1] + G.world[2 * 4 + r] * c3[2] + G.world[3 * 4 + r];
            float ext[3]; for (int r = 0; r < 3; r++) ext[r] = std::fabs(G.world[0 * 4 + r]) * (bx[3] - bx[0]) + std::fabs(G.world[1 * 4 + r]) * (bx[4] - bx[1]) + std::fabs(G.world[2 * 4 + r]) * (bx[5] - bx[2]);
            Log("RT dyn %u: %zu verts %zu tris, local box %.2f..%.2f %.2f..%.2f %.2f..%.2f -> world centre %.1f %.1f %.1f, world size %.1f %.1f %.1f", k, G.pos.size() / 3, G.idx.size() / 3,
                bx[0], bx[3], bx[1], bx[4], bx[2], bx[5], w[0], w[1], w[2], ext[0], ext[1], ext[2]);
        }
    }
    const double t0 = nowMs();
    if (!rtvk::trace(drT.Get(), g_mask.Get(), f, g_motionOn ? g_motion.Get() : nullptr)) {
        if (rtvk::active() != rtvk::SHADOWS) {   // the backend gave up mid-game (it logged why, one line): raster shadows again from the next draw on
            g_mode = 0; g_on = false; g_rtSkipAtlas = false; publish(); }
        return;
    }
    g_sumCpu += nowMs() - t0;
    // compose: ShadowTexture.x = mask (or min with the atlas), .yzw untouched
    auto rv = st->rtv.find(0); if (rv == st->rtv.end() || !rv->second) { static int w; if (w++ < 3) Log("RT: ShadowTexture has no render target view yet"); return; }
    ID3D11RenderTargetView* v = rv->second.Get(); ctx->OMSetRenderTargets(1, &v, nullptr);
    D3D11_VIEWPORT vp{0, 0, (float)sd.Width, (float)sd.Height, 0, 1}; ctx->RSSetViewports(1, &vp); D3D11_RECT sc{0, 0, (LONG)sd.Width, (LONG)sd.Height}; ctx->RSSetScissorRects(1, &sc);
    ctx->OMSetBlendState(g_bsRed.Get(), nullptr, 0xFFFFFFFF); ctx->OMSetDepthStencilState(g_dsOff.Get(), 0); ctx->RSSetState(g_rsOff.Get());
    ctx->IASetInputLayout(nullptr); ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    const bool dn = (g_q >= 1 || g_temporal) && dr->srv;   // depth-aware 5x5 filter (q0 only with the temporal filter; rt_temporal=0 rt_q=0 = the raw hard ray)
    bool ta = dn && g_temporal;
    static UINT histW, histH; if (ta && (!g_hist[0] || histW != sd.Width || histH != sd.Height)) { histW = sd.Width; histH = sd.Height;   // sizes follow the ShadowTexture
        for (int k = 0; k < 2; k++) { g_hist[k].Reset(); g_histSrv[k].Reset(); g_histRtv[k].Reset();
            D3D11_TEXTURE2D_DESC h{}; h.Width = sd.Width; h.Height = sd.Height; h.MipLevels = 1; h.ArraySize = 1; h.Format = DXGI_FORMAT_R16G16B16A16_FLOAT; h.SampleDesc.Count = 1;
            h.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
            if (FAILED(dev->CreateTexture2D(&h, nullptr, &g_hist[k])) || FAILED(dev->CreateShaderResourceView(g_hist[k].Get(), nullptr, &g_histSrv[k])) || FAILED(dev->CreateRenderTargetView(g_hist[k].Get(), nullptr, &g_histRtv[k]))) { ta = false; g_temporal = false; Log("RT: history textures failed -> spatial only"); break; } }
        g_histFrame = ~0u - 1;
    }
    ctx->VSSetShader(g_vs.Get(), nullptr, 0);
    const int rd = g_histCur, wr = g_histCur ^ 1; const bool valid = g_histFrame + 1 == g_frame;   // history of the frame just before
    D3D11_MAPPED_SUBRESOURCE m{}; if (SUCCEEDED(ctx->Map(g_cbTa.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &m))) {   // cbRt (rt_compose.hlsl)
        float* c = (float*)m.pData;
        for (int r = 0; r < 4; r++) for (int k = 0; k < 4; k++) {   // both relative to this frame's eye
            c[r * 4 + k] = (float)(r < 3 ? ivd[r][k] - (double)g_eye[r] * ivd[3][k] : ivd[3][k]);
            c[16 + r * 4 + k] = k < 3 ? g_prevVP[r][k] : (float)((double)g_prevVP[r][3] + (double)g_prevVP[r][0] * g_eye[0] + (double)g_prevVP[r][1] * g_eye[1] + (double)g_prevVP[r][2] * g_eye[2]); }
        c[32] = std::clamp(g_rtOpt.alphaPct / 100.f, 0.02f, 1.f); c[33] = (float)sd.Width; c[34] = (float)sd.Height; c[35] = valid ? 1.f : 0.f;
        c[36] = g_eye[0]; c[37] = g_eye[1]; c[38] = g_eye[2]; c[39] = dr->srv ? g_far : 0.f; ctx->Unmap(g_cbTa.Get(), 0); }
    ID3D11Buffer* cb = g_cbTa.Get(); ctx->PSSetConstantBuffers(0, 1, &cb); ID3D11SamplerState* sp = g_smpLin.Get(); ctx->PSSetSamplers(0, 1, &sp);
    if (ta) {
        ID3D11RenderTargetView* rt2[2] = {v, g_histRtv[wr].Get()}; ctx->OMSetRenderTargets(2, rt2, nullptr); ctx->OMSetBlendState(g_bsTa.Get(), nullptr, 0xFFFFFFFF);
        ctx->PSSetShader(g_mix ? g_psMinTa.Get() : g_psRepTa.Get(), nullptr, 0);
        ID3D11ShaderResourceView* srv[5] = {g_maskSrv.Get(), g_gameSrv.Get(), dr->srv.Get(), g_histSrv[rd].Get(), g_motionOn ? g_motionSrv.Get() : nullptr};
        ctx->PSSetShaderResources(0, 5, srv);
        ctx->Draw(3, 0);
        g_histCur = wr; g_histFrame = g_frame;
    } else {
        ctx->PSSetShader(dn ? (g_mix ? g_psMinDn.Get() : g_psRepDn.Get()) : (g_mix ? g_psMin.Get() : g_psRep.Get()), nullptr, 0);
        ID3D11ShaderResourceView* srv[3] = {g_maskSrv.Get(), g_gameSrv.Get(), dr->srv ? dr->srv.Get() : nullptr}; ctx->PSSetShaderResources(0, 3, srv);
        ctx->Draw(3, 0);
    }
    memcpy(g_prevVP, g_vp, sizeof g_prevVP);
    ID3D11ShaderResourceView* none[5] = {}; ctx->PSSetShaderResources(0, 5, none); ctx->OMSetRenderTargets(0, nullptr, nullptr);
    invalidateBinds(); st->rsvDirty = true;
    g_traced++;
    if (g_check && g_frame == (uint32_t)g_check) { drain(); ComPtr<ID3D11Resource> fr; v->GetResource(&fr); check(drT.Get(), fr.Get(), iv); }
}

// ---- Video menu export (phase 3). Keys the menu writes (d3d9.ini options=, take effect at the next start: on Linux DXVK enables the
// ray-query extensions only when rt=1 is set before the device; on Windows rtvk::init, which makes the D3D12 RT objects, runs only with rt=1): rt=0|1, rt_q=0|1|2 (hard / soft / soft x8), rt_mix=1|0 (with the atlas / RT only),
// optional rt_foliage=1|0. What the menu reads: R4Header::reserved[kRtCapsIndex] (35; 36 = upscaler caps, 37 = r7s caps):
//   bit 15 valid; bit 0 the GPU + driver + VRAM can run RT (the option is selectable); bit 1 RT is running now; bits 2..3 quality running;
//   bit 4 mix (1 = min with the atlas); bit 5 foliage; bit 6 temporal; bits 8..11 reason code of rtvk::Avail (shared by both backends):
//   0 ok, 1 not a DXVK device (Linux), 2 no Vulkan loader (Linux), 3 GPU / driver lacks the RT extensions (Linux), 4 lacks the features,
//   5 VRAM < 6 GB, 6 capable but the device was made without RT -> restart with rt=1 (Linux), 7 no D3D12 device on that adapter (Windows),
//   8 GPU / driver lacks DXR 1.1 (Windows), 9 missing D3D11/D3D12 interop features: ID3D11Device5 shared fence, shader model 6.5 (Windows).
// The reason text is logged once: "RT probe: ...".
constexpr uint32_t kRtCapsIndex = 35;
static rtvk::Avail g_probe{false, {}, 1}; static bool g_probed;
static void publish() {
    if (!g_probed && dev) { g_probe = rtvk::probe(dev.Get()); g_probed = true;
        Log("RT probe: %s (code %d) -> %s", g_probe.why, g_probe.code, g_probe.ok ? "available" : g_probe.code == 6 ? "capable, needs rt=1 at start" : "unavailable"); }
    if (!H) return;
    const bool capable = g_probe.ok || g_probe.code == 6, run = g_on && rtvk::active() == rtvk::SHADOWS;
    H->reserved[kRtCapsIndex] = (1u << 15) | (capable ? 1u : 0u) | (run ? 2u : 0u) | ((uint32_t)(run ? g_q & 3 : 0) << 2) | (g_mix ? 16u : 0u) | (g_foliage ? 32u : 0u) |
                                (run && g_temporal ? 64u : 0u) | ((uint32_t)(g_probe.code & 15) << 8);
}

// every indexed draw (execDrawIdx, before any skip): frame bookkeeping, geometry, collect pass, trigger
static double g_sumFlush, g_sumWait, g_sumImg, g_sumPrep, g_sumRec;   // CPU of trace(): D3D11 flush + submit, slot wait, images, instances, record
// renderer-thread RT time (phase 5: tsc, not steady_clock): snapshots, frame start and trace() timed whole; the per-draw classification
// of every indexed draw is timed on one draw in 16 and scaled (two clock reads on each of ~3,200 draws cost more than the code they time)
static uint64_t g_tkTrace, g_tkCls, g_clsN; static uint64_t g_frStart, g_worst[4];   // the freeze meter: the frame with the most RT work of a log period; [3] = the longest wait for the D3D11 queue (its own backlog, not RT work)
static void frameStart() {   // first draw of a frame: the worker is drained, then the renderer owns the mesh cache until the first record
    const uint64_t t0 = tsc(); drain();
    if (g_frameSeen != ~0u && g_traced) {   // stats of the finished frame (GPU times of the frame before, two in flight)
        const auto& s = rtvk::stats(); g_sumTlas += s.tlasGpuMs; g_sumBlas += s.blasFrameGpuMs; g_sumTrace += s.traceGpuMs; g_sumInst += (uint32_t)g_fb->inst.size(); g_nFrames++;
        g_sumFlush += s.flushCpuMs; g_sumWait += s.waitCpuMs; g_sumImg += s.imgCpuMs; g_sumPrep += s.prepCpuMs; g_sumRec += s.recCpuMs;
        if (g_nFrames % 600 == 0) {
            calibrate(); const double k = g_msPerTick / 600; const uint64_t geoN = g_geoDraws; const double snapMs = g_snapN ? g_tkSnap * k * (double)g_geoDraws / g_snapN : 0; const uint64_t wb = g_async ? g_wk->busy.exchange(0) : 0;
            const double cls = g_clsN ? g_tkCls * k * (double)g_allDraws / g_clsN : 0, all = cls + snapMs + (g_tkResolve + g_tkTrace) * k + (g_eflush & 2 ? g_tkEflush * k : 0);   // (rt_eflush bit 1 runs inside trace(): it is in g_tkTrace already; until 24.12 it was counted twice)
            Log("RT shadows: last 600 frames: GPU blas %.3f + tlas %.3f + trace %.3f ms, CPU %.3f ms a frame (tlas %llu builds / %llu updates, compaction saved %.1f MB), %u instances, %zu meshes / %llu bone pieces / %llu alpha-tested (%.2f M tris, BLAS %.0f MB, TLAS %.1f MB), skipped (shader pairs for skinned / foliage, draws otherwise): dynamic %llu skinned %llu prim %llu foliage %llu other %llu, BLAS waiting %llu; meshes kept on re-upload %llu, rebuilt %llu, evicted %llu",
                g_sumBlas / 600, g_sumTlas / 600, g_sumTrace / 600, g_sumCpu / 600, (unsigned long long)s.tlasBuilds, (unsigned long long)s.tlasUpdates, s.compactSaved / 1048576.0, g_sumInst / 600, g_mesh.size(), (unsigned long long)g_skinPieces, (unsigned long long)g_alphaMeshes, g_tris / 1e6, s.blasBytes / 1048576.0, s.tlasBytes / 1048576.0,
                (unsigned long long)g_skipDyn, (unsigned long long)g_skipSkin, (unsigned long long)g_skipPrim, (unsigned long long)g_skipFol, (unsigned long long)(g_skR.n + g_skW.n), (unsigned long long)g_budgetWait, (unsigned long long)g_reuseSame, (unsigned long long)g_rebuilt, (unsigned long long)g_evicted);
            Log("RT CPU: %.0f draws a frame, %.0f of them RT geometry (%.0f repeats of a recorded draw left out, %.0f skinned, %.0f palette copies of %.1f KB)", g_allDraws / 600.0, g_geoDraws / 600.0, g_repeats / 600.0, g_skinRecs / 600.0, g_palCopies / 600.0, g_palBytes / 600.0 / 1024); g_allDraws = g_geoDraws = g_repeats = g_skinRecs = g_palCopies = g_palBytes = 0;
            Log("RT CPU: all RT work %.3f ms a frame on the renderer thread (classification %.3f, snapshots %.3f, frame start %.3f, trace + compose %.3f incl. fence wait %.3f; rtvk::trace %.3f = images %.3f + slot wait %.3f + instances %.3f + record %.3f + flush/submit %.3f); worker %.3f ms a frame (%s)",
                all, cls, snapMs, g_tkResolve * k, g_tkTrace * k, g_tkDrain * k, g_sumCpu / 600, g_sumImg / 600, g_sumWait / 600, g_sumPrep / 600, g_sumRec / 600, g_sumFlush / 600, wb * k, g_async ? "own thread" : "rt_worker=0: on the renderer thread, inside the snapshots");
            Log("RT CPU: longest frame of RT work %.1f ms (frame start %.1f, trace %.1f); longest wait for the D3D11 queue %.1f ms", g_worst[0] * g_msPerTick, g_worst[1] * g_msPerTick, g_worst[2] * g_msPerTick, g_worst[3] * g_msPerTick); g_worst[0] = g_worst[3] = 0;
            { const double q = g_snapN ? k * (double)geoN / g_snapN : 0; Log("RT CPU: snapshots by step: look-ups %.3f, duplicate key %.3f, buffer checks %.3f, record %.3f, copies %.3f, hand-over %.3f ms a frame; %.1f worker wake-ups a frame", g_mk[0] * q, g_mk[1] * q, g_mk[2] * q, g_mk[3] * q, g_mk[4] * q, g_mk[5] * q, g_wakes / 600.0);
              for (auto& x : g_mk) x = 0; g_wakes = 0; g_snapN = 0; }
            Log("RT CPU: early flush %.3f ms a frame (%llu flushes); dynamic VB: %.1f draws a frame recorded (%.1f KB copied), %.1f decoded (%.1f BLAS, %.0f triangles a frame, pool full %llu), capped %llu draws + %llu by triangles, range not yet written %llu, other %llu",
                g_tkEflush * k, (unsigned long long)g_eflushes, g_dynRecs / 600.0, g_dynBytes / 600.0 / 1024, g_dynDecoded / 600.0, s.dynBuilt / 600.0, s.dynTris / 600.0, (unsigned long long)s.dynSkipped, (unsigned long long)g_dynCapped, (unsigned long long)g_dynTrisCapped, (unsigned long long)g_dynUncovered, (unsigned long long)g_dynOther);
            g_eflushes = 0; g_dynRecs = g_dynBytes = g_dynDecoded = g_dynCapped = g_dynTrisCapped = g_dynUncovered = g_dynOther = 0; rtvk::resetDynStats();
            Log("RT RACE CHECK: %llu traces checked, %llu with a list of another frame or records not processed%s", (unsigned long long)g_raceChecked, (unsigned long long)g_raceStale, g_raceStale ? (g_rtOpt.plant == 4 ? " -> CAUGHT (race plant)" : " -> FAIL") : " -> ok");
            if (g_recFull) Log("RT: %llu draws not recorded (record buffer or arena full)", (unsigned long long)g_recFull);
            Log("RT: %llu dynamic buffers mirrored for RT (instance rows / index data); fence: the renderer finished the queue itself %llu times (%llu records)", (unsigned long long)g_mirrors, (unsigned long long)g_steals, (unsigned long long)g_stolen);
            g_sumTlas = g_sumTrace = g_sumCpu = g_sumBlas = g_sumFlush = g_sumWait = g_sumImg = g_sumPrep = g_sumRec = 0; g_sumInst = 0; g_tkTrace = g_tkCls = g_clsN = g_tkSnap = g_tkResolve = g_tkDrain = g_tkEflush = 0;
        }
    }
    resolve(*g_fb);   // new meshes and content checks of the frame just finished (rtvk + Res::cpu: renderer thread)
    if (g_frame % 300 == 0) {   // meshes not drawn for 20 s: BLAS freed (rtvk frees them once no frame in flight uses them)
        for (auto e = g_mesh.begin(); e != g_mesh.end();) if (!e->second.pending && g_frame - e->second.last > 1200) { releasePieces(e->second); g_tris -= e->second.tris; e = g_mesh.erase(e); g_evicted++; } else ++e;
    }
    // the other record buffer for this frame (the finished frame's records stay until its misses are decoded, next frame start)
    g_fbIdx ^= 1; g_fb = &g_bufs[g_fbIdx]; FrameBuf& fb = *g_fb;
    fb.n = 0; fb.frame = g_frame; fb.base = g_async ? g_pubLocal : 0; fb.arena.reset(); fb.misses.clear(); fb.verifies.clear(); fb.nDyn = 0; fb.dynRecs.clear(); fb.inst.clear(); fb.lastPal = nullptr; g_rtPalDirty = true;
    g_dynFrameDraws = 0; g_dynFrameBytes = 0; g_eflushed = 0; g_collectPrev = g_collectN; g_collectN = 0;
    if (g_async) g_wk->cur.store(g_fb, std::memory_order_release);
    g_frameSeen = g_frame; g_haveCollect = g_done = false;   // (dedup keys, motion maps, BLAS budget: reset by the worker at the frame's first record)
    g_frStart = tsc() - t0; g_tkResolve += g_frStart;
}
static void onDraw(const DrawIdxRec& d) {
    if (!g_tried && !g_rtOpt.mode) return;
    if (g_tried && !g_mode) return;
    if (!g_tried) g_mode = g_rtOpt.mode;
    if (!g_tried) { init(); if (!g_mode) return; }
    if (g_frameSeen != g_frame) frameStart();
    static int until = 13; g_allDraws++; const bool samp = g_samp = --until == 0; if (samp) until = 13;
    const uint64_t tc0 = samp ? tsc() : 0;
    auto clsDone = [&]() { if (samp) { const uint64_t t = tsc() - tc0; g_tkCls += t - std::min(t, g_tkRead); g_clsN++; } };
    // per shader pair, decided once (IJN11 has ~5000 foliage draws a frame: no string searches per draw); the last pair is kept
    const uint64_t ck = (uint64_t)curVS << 32 | curPS;
    static uint64_t lCk = ~0ull; static uint32_t lGen = ~0u; static const Shader *lV, *lP; static const Cls* lC;
    // 24.12: the game changes the pair about every second draw: the last 256 pairs keep their answers (three hash look-ups before)
    struct Last { uint64_t ck = ~0ull; uint32_t gen = ~0u; const Shader *V, *P; const Cls* C; uint32_t rt = 0, rgen = 0; bool atlas = false; }; static std::array<Last, 256> last;
    Last& L = last[(ck * 0x9E3779B97F4A7C15ull) >> 56];
    if ((ck != lCk || lGen != g_shaderGen) && L.ck == ck && L.gen == g_shaderGen) { lV = L.V; lP = L.P; lC = L.C; lCk = ck; lGen = g_shaderGen; }
    else if (ck != lCk || lGen != g_shaderGen) {
        auto vs = g_shaders.find(curVS), ps = g_shaders.find(curPS);
        lV = vs == g_shaders.end() ? nullptr : &vs->second; lP = ps == g_shaders.end() ? nullptr : &ps->second; lCk = ck; lGen = g_shaderGen; lC = nullptr;
        if (lP) {
            auto ci = cls.find(ck);
            if (ci == cls.end() || (lV && ci->second.vi && ci->second.vi->name != lV->name)) {
                Cls c{endsWith(lP->name, "6T3.pso") || endsWith(lP->name, "6F3.pso"), true, lV ? vsInfo(curVS, lV) : nullptr};
                if (lV) {
                    const std::string& vn = lV->name; auto rg = g_vsRegs.find(vn);
                    const bool fol = has(vn, "bush") || (!g_foliage && (has(vn, "alphatest") || has(vn, "foliage")));
                    c.noGeo = fol || rg == g_vsRegs.end() || (rg->second.skinned && !skinRegs(vn) && !skinW(vn)) || rg->second.moved;   // rigid skinned (ships, guns, aircraft) go in   // addGeometry would refuse it: counted there the first time only
                    if (c.noGeo) { if (fol) g_skipFol++; else if (rg != g_vsRegs.end()) { g_skipSkin++; g_skR.add(rg->second.moved ? "moved" : "skinned-unknown", c.vi, false); } else g_skR.add("novsregs", c.vi); }
                }
                ci = cls.insert_or_assign(ck, c).first;
            }
            lC = &ci->second;
        }
        L.ck = ck; L.gen = g_shaderGen; L.V = lV; L.P = lP; L.C = lC; L.rgen = 0;
    }
    auto atlas = [&]() { if (L.rgen != g_resGen || L.rt != RT[0]) { L.rgen = g_resGen; L.rt = RT[0]; L.atlas = isShadowAtlasDraw(); } return L.atlas; };   // shadow atlas draw? (render target + pixel shader)
    const Shader* V = lV; const Shader* P = lP;
    if (!P || !lC) { clsDone(); return; }
    const bool noGeo = lC->noGeo;
    const bool collect = RT[1] && lC->collectPs;
    if (collect) {
        g_collectN++;
        if ((g_eflush & 2) && !g_done && !g_eflushed) {
            const uint64_t t0 = tsc(); ctx->Flush(); g_eflushed++; g_eflushes++; g_tkEflush += tsc() - t0; }
        if (!g_done) { SurfRef s1{}, sd{}; Res* r1 = surfRes(RT[1], &s1); Res* rd = DS ? surfRes(DS, &sd) : nullptr;
            if (r1 && rd) {
                g_shadowTex = s1.res; g_depthRes = sd.res; g_haveCollect = true;
                if (lC->vi && lC->vi->R && lC->vi->R->vp >= 0 && lC->vi->R->vp <= 252) memcpy(g_vp, VSC[lC->vi->R->vp], sizeof g_vp);
                memcpy(g_light, VSC[55], sizeof g_light); memcpy(g_eye, VSC[6], sizeof g_eye);   // cascade 0 = rows c53..c56 (x, y, depth, w; bterrain6T3.vso): depth row c55 (shadow_zbias edits c55/59/63/67 .w); c6 = eye
            } }
        clsDone(); if (!noGeo) addGeometry(d, V, P, lC->vi);
    } else if (!noGeo && atlas()) { clsDone(); addGeometry(d, V, P, lC->vi); }
    else if (g_haveCollect && !g_done) {
        int hit = -1; for (int i = 0; i < 16; i++) if (TEX[i] == g_shadowTex) { hit = i; break; }
        clsDone(); if (hit >= 0) { g_done = true; const uint64_t t0 = tsc(); trace(); uint64_t t = tsc() - t0; g_tkTrace += t;
            const uint64_t w = std::min(t, (uint64_t)(rtvk::stats().flushCpuMs / g_msPerTick)); t -= w;
            if (g_check && g_frame == (uint32_t)g_check) return;   // the rt_check frame: its read-backs take 0.1 s
            g_worst[3] = std::max(g_worst[3], w); if (g_frStart + t > g_worst[0]) { g_worst[0] = g_frStart + t; g_worst[1] = g_frStart; g_worst[2] = t; } }
    } else clsDone();
}
}  // namespace rtg
