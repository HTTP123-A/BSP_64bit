// bsp_r4host_wake.inl - ship wake S2/S3 in the V5 ocean pass (16/12; replaces S1b). Included by bsp_r4host.cpp before namespace v5.
// Model: MOD\agents\claude1\wake_viz_1612\README.md (offline study, same formulas and names); shader code: ocean_v5\wake_s2.hlsli.
// In: OP_SHIP_WAKE (ship_wake_packet.h, version 1 or 2) from the module "ship_wake" (clean\own\fx\ship_wake.cpp). For the ocean draw:
//   - cbWake at b3 (PS, VS, CS) with the nearest ships (ocean_v5_wake_ships, 8): every constant of the model precomputed here (prepShip);
//   - the sea VS (ocean_vertexsampler0F3/0T3) recompiled with the wake height added to the displaced position (patchVs, ocean_v5_wake_vs=1);
//   - PS_OceanV5 built with V5_WAKE=1 (g_psOceanV5Wake): exact normal of the same height + foam from the history texture;
//   - CS_WakeFoam once per frame: the foam history (768 x 768 texels of 2 m round the camera, RGBA8 thick / thin / slick, ping-pong).
//   - v9 (21/12): the path each ship sailed (stepPaths, keyed by the sender's unit), 32 anchors per ship in cbWake: the Kelvin field, the
//     arms and the far wash are measured along it (offline proof: tools/wake_turn/wake_turn_render.py, snap_metric.py).
//   - v9b (Lenovo B10.49: -13 % fps from the per-pixel path walk): CS_WakeTrail writes each ship's trail coordinates (x, y, age) on a
//     128 x 128 map over its footprint after every cbWake upload (t15, Texture2DArray, RGBA32F); PS / VS / foam CS read 4 texels per ship.
// The game's own ship trails (WaterTracer BowWave_* / SternWave_*) are stopped by the module itself when this host draws the wake, so
// ocean_v5_wake_oldtrail (default 100) only scales what is left of ShadowTexture.rg: torpedo and periscope trails.
// Off (ocean_v5_wake=0), or no ship and no foam left: nothing is bound, the ocean draw keeps the very same PS_OceanV5 as before.
#include "ocean_v5/wake_s2_src.h"   // g_wakeS2Src: wake_s2.hlsli as text (renderer/build.py), for the VS patch
#include "ocean_v5/v5_wake_cs.h"    // g_csWakeFoam: CS_WakeFoam (wake_foam_cs.hlsl)
#include "ocean_v5/v5_wake_trail_cs.h"   // g_csWakeTrail: CS_WakeTrail (wake_trail_cs.hlsl), v9b
#include "ocean_v5/v5_wakebuf_cs.h"         // wakebuf 19/12: g_csWakeBuf (CS_WakeBuf, wake_buf_cs.hlsl): the per-ship wake terms once per texel of the cascades
#include "ocean_v5/v5_wakebuf_check_cs.h"   // wakebuf 19/12: g_csWakeBufCheck (CS_WakeBufCheck): startup self-test, buffer vs the analytic per-ship loop
// ---- trace state (tools/render_replay, 17/12): host passes that keep state from frame to frame (foam histories, clocks, ship paths) write
// it into a trace when the recording starts (OP_HOST_STATE: u32 kind + bytes), so a replay starts from what the game had, not from empty.
constexpr uint16_t OP_HOST_STATE = 0x1B3;   // only in traces (bsp_r4host traceBegin); the game never sends it
enum : uint32_t { HOST_STATE_WAKE = 1, HOST_STATE_V5 = 2 };
static bool hostTexRead(ID3D11Texture2D* t, UINT sub, std::vector<uint8_t>& out) {   // mip / slice 'sub' of a default texture, rows packed
    if (!t) return false; D3D11_TEXTURE2D_DESC d; t->GetDesc(&d); const UINT mip = sub % d.MipLevels, w = std::max(1u, d.Width >> mip), h = std::max(1u, d.Height >> mip);
    const UINT bpp = d.Format == DXGI_FORMAT_R8G8B8A8_UNORM ? 4 : d.Format == DXGI_FORMAT_R16G16B16A16_FLOAT ? 8 : 0; if (!bpp) return false;
    D3D11_TEXTURE2D_DESC sd{w, h, 1, 1, d.Format, {1, 0}, D3D11_USAGE_STAGING, 0, D3D11_CPU_ACCESS_READ, 0}; ComPtr<ID3D11Texture2D> st;
    if (FAILED(dev->CreateTexture2D(&sd, nullptr, &st))) return false;
    ctx->CopySubresourceRegion(st.Get(), 0, 0, 0, 0, t, sub, nullptr); D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(st.Get(), 0, D3D11_MAP_READ, 0, &ms))) return false;
    out.resize((size_t)w * h * bpp); for (UINT y = 0; y < h; y++) memcpy(out.data() + (size_t)y * w * bpp, (const uint8_t*)ms.pData + (size_t)y * ms.RowPitch, (size_t)w * bpp);
    ctx->Unmap(st.Get(), 0); return true;
}
static bool hostTexWrite(ID3D11Texture2D* t, UINT sub, const uint8_t* p, size_t n) {
    if (!t) return false; D3D11_TEXTURE2D_DESC d; t->GetDesc(&d); const UINT mip = sub % d.MipLevels, w = std::max(1u, d.Width >> mip), h = std::max(1u, d.Height >> mip);
    const UINT bpp = d.Format == DXGI_FORMAT_R8G8B8A8_UNORM ? 4 : d.Format == DXGI_FORMAT_R16G16B16A16_FLOAT ? 8 : 0; if (!bpp || n != (size_t)w * h * bpp) return false;
    ctx->UpdateSubresource(t, sub, nullptr, p, w * bpp, 0); return true;
}
struct StateOut { std::vector<uint8_t> b; template <class T> void put(const T& v) { const uint8_t* p = (const uint8_t*)&v; b.insert(b.end(), p, p + sizeof v); } void bytes(const std::vector<uint8_t>& v) { put((uint32_t)v.size()); b.insert(b.end(), v.begin(), v.end()); } };
struct StateIn { const uint8_t* p; size_t n, o = 0; bool ok = true; template <class T> T get() { T v{}; if (o + sizeof v > n) { ok = false; return v; } memcpy(&v, p + o, sizeof v); o += sizeof v; return v; }
                 const uint8_t* bytes(size_t& len) { len = get<uint32_t>(); if (!ok || o + len > n) { ok = false; return nullptr; } const uint8_t* q = p + o; o += len; return q; } };

namespace wakeh {
constexpr float g_wakeFadeEnd = 3500.f;   // camera distance (m) where the wake is gone (the PS fades it over the last 1000 m)
constexpr uint32_t kMost = 16, kStale = 1800;   // ships the cbuffer holds; frames after the last list that it still counts
static int kTex = 768; static float kTexel = 2.f;   // foam history: 768 x 2 m = 1536 m round the camera; J1 (22/12): [v] ocean_v5_wake_tex / ocean_v5_wake_texel, set in init()
constexpr int kPts = 32;   // v9: path anchors per ship in the cbuffer (WAKE_PTS): bow, midship now, then up to 30 laid anchors
struct Cb { float head[4], box[4], light[4], map[4], map2[4], decay[4], diff[4], a[kMost][4], b[kMost][4], c[kMost][4], d[kMost][4], e[kMost][4], f[kMost][4], h[kMost][4];   // h: v8 (wkH)
            float P[kMost * kPts][4], Q[kMost * kPts][4], M[kMost][4]; };   // v9: wkP (x, z, tangent), wkQ (metres behind the bow, age s); v9b: wkM (trail map)
static_assert(sizeof(Cb) == 7 * 16 + 8 * kMost * 16 + 2 * kMost * kPts * 16 && sizeof(Cb) <= 4096 * 16, "cbWake");
constexpr int kTrailN = 128;   // WAKE_TRAIL_N
static std::vector<wake::Ship2> g_ships; static wake::Head g_head{};
static uint32_t g_listFrame = 0, g_lists = 0, g_bad = 0, g_draws = 0, g_shipsDrawn = 0, g_csRuns = 0, g_lastShipFrame = 0; static std::atomic<uint32_t> g_vsPatched{0};   // from the shader threads
static bool g_have = false, g_failed = false, g_foamOk = false;
static ComPtr<ID3D11PixelShader> g_ps, g_psNoAT; static ComPtr<ID3D11Buffer> g_cb; static ComPtr<ID3D11ComputeShader> g_cs; static ComPtr<ID3D11SamplerState> g_smp;
static ComPtr<ID3D11ComputeShader> g_csTrail; static ComPtr<ID3D11Texture2D> g_trail; static ComPtr<ID3D11ShaderResourceView> g_trailSrv; static ComPtr<ID3D11UnorderedAccessView> g_trailUav;
static ComPtr<ID3D11Texture2D> g_foam[2]; static ComPtr<ID3D11ShaderResourceView> g_foamSrv[2]; static ComPtr<ID3D11UnorderedAccessView> g_foamUav[2];
static int g_cur = 0, g_ox = 0, g_oz = 0; static bool g_originSet = false; static uint32_t g_csFrame = ~0u;
static void stateApply();   // trace state (below): applied once init() has the textures
// ---- wakebuf 19/12 (ocean step 3, MOD\docs\perf\OCEAN_OPT_1219.md; spec E:/BSP_wt/wakebuf_art/SPEC.md): world-space wake buffer.
// The only wake path (19/12: the per-pixel loop over the ships and its ini switch are gone): CS_WakeBuf evaluates the per-ship wake code
// (height, arms, near foam, flow, far wash) once per texel of N camera-centred cascades (S x S texels, t_c = t0 4^c, RGBA16F
// Texture2DArray, 6 slices per cascade) after the trail maps; the sea PS (g_psOceanV5Wake: V5_WAKE=1) reads it at t16 with cbWakeBuf at b4.
// v2 (19/12, Lenovo A/B of v1: the fill wrote all 3 x 768^2 texels, 85 MB of stores, +1.1-1.3 ms a frame whatever was on screen, and salvo
// got 2.5 fps slower): one CS group per 8 x 8 tile, a tile is filled only when the PS can read it this frame (a ship's circle, inside the
// sea draw's frustum, not under the finer cascade) or is a neighbour of such a tile; a byte per tile (t17) tells the PS which tiles it
// reads (wake_buf.hlsli wbTileBits; the rest reads as "no wake", exactly what a full fill holds there).
// Guards (owner rule: bugs become checks): BSPCHECK wakebuf at startup (self-test: a synthetic ship; 64 texel centres vs the analytic
// loop; the PS read at 256 screen points of a synthetic camera, full fill vs culled fill over a NaN-cleared buffer, bit for bit; tile-mask
// scan: every mask byte this frame's, every neighbour of a read tile filled), per sea draw (buffer + mask filled this frame and bound at
// t16 / t17 / b4; the draw's view-projection the one the fill was culled with, else a full refill), per frame (the view-projection
// passes the eye test, else no view cull); FAIL logged once and counted, exit summary.
// Fault proofs (compile-time, default off): WAKEBUF_PLANT_NOFILL (no dispatch), WAKEBUF_PLANT_NOBIND (t16 not bound), WAKEBUF_PLANT_VPT
// (view-projection transposed), in HLSL WAKEBUF_PLANT_NODILATE (neighbours of a read tile not filled).
struct WbCb { float c[3][4], head[4], aa[4], test[4], cull[4], vp[4][4]; };   // cbWakeBuf (wake_buf.hlsli): wbC[3], wbHead, wbAa, wbTest, wbCull, wbVP
static_assert(sizeof(WbCb) == 176, "cbWakeBuf");
static ComPtr<ID3D11ComputeShader> g_csBuf, g_csBufChk; static ComPtr<ID3D11Buffer> g_bufCb;
static ComPtr<ID3D11Texture2D> g_buf, g_mask; static ComPtr<ID3D11ShaderResourceView> g_bufSrv, g_maskSrv; static ComPtr<ID3D11UnorderedAccessView> g_bufUav, g_maskUav;
static bool g_bufOk = false; static int g_bufTest = -1;   // -1 not run, 0 FAIL, 1 ok
static int g_bufS = 0, g_bufN = 0; static uint32_t g_bufFrame = ~0u, g_bufFills = 0, g_bufDraws = 0, g_bufFail = 0; static float g_bufWorst = 0.f;
static float g_bufVp[16]; static bool g_bufCulled = false;   // the view-projection the last fill was culled with (g_bufCulled = view cull on)
static uint32_t g_bufRefills = 0, g_bufVpBad = 0, g_bufNoCullUntil = 0, g_bufCulledFills = 0;   // full refills (a sea draw with another view), frames whose view failed the eye test
static bool bufActive() { return g_bufOk && g_bufTest == 1; }
static void bufInit();   // below (after prepShip / runTrail): called by init()

// v9 (21/12, owner on B10.47: the V turned with the ship and jumped after a turn): the path each ship really sailed. The midship
// (hull origin of the list) lays an anchor every ds metres of travel (ds = L / 4, 6..80 m); an anchor never moves; its tangent is the
// central difference of its neighbours (frozen once the next anchor exists); it keeps the wake clock time it was laid (age of the water).
// The shaders measure every wake coordinate along this path (wake_s2.hlsli wkTrailA), so a turning ship leaves a curved trail.
struct Anchor { float x, z, tx, tz; double odo, t; };
struct Path { std::deque<Anchor> a; float lx = 0, lz = 0, ds = 10; double odo = 0, t = 0; uint32_t seen = 0; int dir = 1; };   // a.front() = newest
static std::unordered_map<uint32_t, Path> g_paths; static std::vector<uint32_t> g_keys; static double g_clock = 0.0; static uint32_t g_pathList = ~0u, g_pathResets = 0;
static uint32_t shipKey(const wake::Ship2& s) { uint32_t k; memcpy(&k, &s.spare, 4); return k; }   // the sender's unit (v9); 0 = old sender
// a new / teleported / reversing ship: a straight path behind it (it was sailing before we saw it)
static void seedPath(Path& P, float x, float z, float mx, float mz, float L, float V) {
    P.a.clear(); P.ds = std::clamp(0.25f * L, 6.f, 80.f); P.lx = x; P.lz = z; P.odo = 0.0; P.t = g_clock;
    for (int k = 0; k < kPts - 2; k++) { const float b = (k + 1) * P.ds; P.a.push_back({x - mx * b, z - mz * b, mx, mz, -(double)b, g_clock - b / std::max(V, 1.f)}); }
}
static void stepPaths() {
    if (g_pathList == g_lists) return;
    g_pathList = g_lists; g_keys.assign(g_ships.size(), 0u);
    for (size_t si = 0; si < g_ships.size(); si++) {
        const wake::Ship2& s = g_ships[si];
        float fx = s.fwdX, fz = s.fwdZ; const float fl = sqrtf(fx * fx + fz * fz);
        if (!(fl > 1e-3f) || !std::isfinite(s.x) || !std::isfinite(s.z)) continue;
        fx /= fl; fz /= fl;
        const int dir = s.speed < 0.f ? -1 : 1; const float mx = fx * dir, mz = fz * dir, V = fabsf(s.speed);
        uint32_t key = shipKey(s);
        if (!key) {   // old sender: the nearest path within 60 m of this midship
            float best = 3600.f; for (auto& [k, P] : g_paths) { const float dx = P.lx - s.x, dz = P.lz - s.z; if (P.seen != g_lists && dx * dx + dz * dz < best) { best = dx * dx + dz * dz; key = k; } }
            if (!key) { key = 0x80000000u | (g_lists & 0x7FFFFFFFu); while (g_paths.count(key)) key++; }
        }
        g_keys[si] = key;
        Path& P = g_paths[key];
        const float dx = s.x - P.lx, dz = s.z - P.lz, step = sqrtf(dx * dx + dz * dz);
        if (P.a.empty() || P.dir != dir || step > std::max(60.f, 3.f * V) || g_lists - P.seen > 120) {   // new, astern / ahead, teleport, long unseen
            if (!P.a.empty()) g_pathResets++;
            seedPath(P, s.x, s.z, mx, mz, s.length, V);   // seeded water as old as at this speed
            P.dir = dir; P.seen = g_lists; continue;
        }
        P.seen = g_lists;
        if (step > 1e-4f) {
            const double odo0 = P.odo, odo1 = P.odo + step, t0 = P.t, t1 = g_clock;
            for (double m = (floor(odo0 / P.ds) + 1.0) * P.ds; m <= odo1; m += P.ds) {   // every multiple of ds crossed this step
                const float f = (float)((m - odo0) / step);
                Anchor A{P.lx + dx * f, P.lz + dz * f, mx, mz, m, t0 + (t1 - t0) * f};
                if (P.a.size() >= 2) {   // freeze the tangent of the previous newest: central difference
                    float tx = A.x - P.a[1].x, tz = A.z - P.a[1].z, tl = sqrtf(tx * tx + tz * tz);
                    if (tl > 1e-3f) { P.a[0].tx = tx / tl; P.a[0].tz = tz / tl; }
                }
                P.a.push_front(A);
                while ((int)P.a.size() > kPts - 2) P.a.pop_back();
            }
            P.odo = odo1; P.lx = s.x; P.lz = s.z; P.t = g_clock;
        }
        if (P.a.size() >= 2) {   // the newest anchor (not frozen yet): toward the midship now
            float tx = s.x - P.a[1].x, tz = s.z - P.a[1].z, tl = sqrtf(tx * tx + tz * tz);
            if (tl > 1e-3f) { P.a[0].tx = tx / tl; P.a[0].tz = tz / tl; }
        }
    }
    if (g_paths.size() > 2 * wake::kMaxShips) for (auto it = g_paths.begin(); it != g_paths.end();) it = g_lists - it->second.seen > 600 ? g_paths.erase(it) : std::next(it);
}

static void forgetSplashes();
static void forgetRendererWorld();
static void onRecord(const Rec* r) {
    const uint32_t n = r->size - (uint32_t)sizeof(Rec);
    const uint8_t* p = (const uint8_t*)(r + 1);
    if (n < sizeof(wake::Head)) { g_bad++; return; }
    wake::Head h; memcpy(&h, p, sizeof h);
    if (h.version == wake::kForgetWorld && !h.count && n == sizeof h) {
        g_paths.clear(); g_keys.clear(); g_ships.clear(); g_head = {};
        forgetRendererWorld();
        forgetSplashes();
        g_have = false;
        g_originSet = false;   // first foam dispatch shifts the whole old texture out
        g_csRuns = 0;
        g_csFrame = g_bufFrame = ~0u;
        return;
    }
    const uint32_t stride = h.version == 2 ? (uint32_t)sizeof(wake::Ship2) : (uint32_t)sizeof(wake::Ship);
    if ((h.version != 1 && h.version != 2) || h.count > wake::kMaxShips || n < sizeof h + h.count * stride) {
        g_bad++; WARN_ONCE("wakerec", "ship wake: list with unexpected layout (version %u, %u ships, %u bytes)", h.version, h.count, n); return; }
    g_head = h; g_ships.resize(h.count);
    for (uint32_t i = 0; i < h.count; i++) {
        wake::Ship2 s{}; memcpy(&s, p + sizeof h + i * stride, stride);
        if (h.version == 1) { s.mass = 0.f; s.yawRate = 0.f; }   // version 1: yaw rate of the body, sign unknown: drawn straight
        g_ships[i] = s;
    }
    g_listFrame = g_frame; g_have = true;
    if (g_lists++ == 0) Log("ship wake: first list, frame %u, %u ships (version %u), wave height %.2f, choppy %.2f%s", g_frame, h.count, h.version, h.waveHeight, h.choppy,
                            g_v.oceanV5 && g_v.oceanV5Wake ? "" : " (ocean_v5_wake is off: not drawn)");
}

// the translated sea VS + wake_s2.hlsli: the wake height goes on the displaced world position (r3) and on its eye-relative copy (r1),
// right after the game adds the wave displacement; everything after it (clip position, reflection and refraction coordinates, PS xz) follows.
static bool patchVs(Shader& s) {
    std::string src = vsText(s.name + ".hlsl");
    static const std::string anchor = "r1.xyz = (r0.xyzw + r2.xyzw).xyz;", before = "r3.xyz = (r1.xyzw + r2.xyzw).xyz;", mainAt = "DX9VO main(";
    const size_t a = src.find(anchor), b = src.find(before), m = src.find(mainAt);
    if (a == std::string::npos || b == std::string::npos || b > a || m == std::string::npos || m > b || src.find(anchor, a + 1) != std::string::npos) {
        Log("ship wake: %s does not have the expected lines: the sea VS is not patched (wake without vertex height)", s.name.c_str()); return false; }
    src.insert(a + anchor.size(), "\n    { float wkh_ = wkVsHeight(r3.xz, C[6].xyz); r3.y += wkh_; r1.y += wkh_; }   // ship wake S2 (host patch)");
    static const char* vsFn =
        "Texture2D tWakeFoamV : register(t14); SamplerState sWakeV : register(s13);\n"
        "float wkVsHeight(float2 xz, float3 eye) {\n"
        "    if ((wkHead.x < 0.5 && wkMap.w <= 0.0) || wkLight.z < 0.5) return 0.0;\n"
        "    float dist = length(xz - eye.xz), fade = saturate(1.0 - (dist - 600.0) / 900.0);\n"   // vertex height gone at 1.5 km (grid cells 20-50 m there)
        "    if (fade <= 0.0) return 0.0;\n"
        "    float aa = max(0.6 * dist * 0.008, 0.5), h = 0.0;\n"                                     // projected grid cell ~ 0.8 % of the distance
        "    if (all(xz >= wkBox.xy) && all(xz <= wkBox.zw)) {\n"
        "        h = wkStructArms(xz, aa).x;\n"   // hull + Kelvin + arm crests (v9: one path walk per ship)
        "    }\n"
        "    float2 fuv = (xz - wkMap.xy) * wkMap.w;\n"
        "    float ac = 0.0; [loop] for (int j = 0; j < (int)wkHead.x; j++) ac += wkD[j].w;\n"   // v9: mean as the PS (ship 0 swaps with the camera)
        "    if (all(fuv > 0.0) && all(fuv < 1.0)) h += wkChurn(xz, tWakeFoamV.SampleLevel(sWakeV, fuv, 0).r, ac / max(wkHead.x, 1.0), aa).x;\n"
        "    return h * fade;\n"
        "}\n";
    src.insert(m, std::string(g_wakeS2Src) + "\n" + vsFn);
    ComPtr<ID3DBlob> blob = compileByText("cso_wake", s.name, src, "vs_5_0", s.name + "|wake");
    if (!blob) { Log("ship wake: patched %s did not compile: the sea VS is not patched", s.name.c_str()); return false; }
    s.blob = blob; s.top = 256; g_vsPatched++;
    Log("ship wake: sea VS %s patched (vertex height, %zu bytes)", s.name.c_str(), blob->GetBufferSize());
    return true;
}

// ---- V6 (22/12, visual_realism_1222.md J6): splash foam. OP_SPLASH_FOAM (splash_foam_packet.h, module splash_foam) brings the seeds of one game
// update; they wait here (at most 2 x 32, 30 frames) until the next foam run, which takes at most 32 inside the history (cbSplash at b5 of
// CS_WakeFoam, centres in texels of that run's origin) and writes a soft white disc each; the history then ages them like the wake's foam.
// Off: ocean_v5_splash_foam=0 (no capability bit, the game sends nothing). No seed: cbSplash keeps count 0 (no upload), the CS skips it.
struct SpCb { float head[4]; float seed[splash::kMaxSeeds][4]; };   // cbSplash (wake_foam_cs.hlsl): spHead, spSeed[SPLASH_MAX]
static_assert(sizeof(SpCb) == 16 + 16 * splash::kMaxSeeds, "cbSplash");
constexpr uint32_t kSpPend = 2 * splash::kMaxSeeds, kSpStale = 30;   // seeds kept for the next foam run; frames after which a waiting seed is dropped
struct SpPend { splash::Seed s; uint32_t frame; };
static SpPend g_spPend[kSpPend]; static uint32_t g_spN = 0;
static void forgetSplashes() { g_spN = 0; }   // keep g_spCbLive: the next dispatch must upload zero seeds
static ComPtr<ID3D11Buffer> g_spCb; static bool g_spCbLive = false;   // g_spCbLive: the last upload had seeds (the next run must write count 0 once)
static uint32_t g_spRecs = 0, g_spBad = 0, g_spIn = 0, g_spFull = 0, g_spStaleN = 0, g_spOutside = 0, g_spApplied = 0, g_spRuns = 0, g_lastSplashFrame = 0, g_spSenderDropped = 0;
static void onSplash(const Rec* r) {
    const uint32_t n = r->size - (uint32_t)sizeof(Rec);
    const uint8_t* p = (const uint8_t*)(r + 1);
    splash::Head h{}; if (n >= sizeof h) memcpy(&h, p, sizeof h);
    if (n < sizeof h || h.version != splash::kVersion || !h.count || h.count > splash::kMaxSeeds || n < sizeof h + h.count * sizeof(splash::Seed)) {
        g_spBad++; WARN_ONCE("splashrec", "splash foam: record with unexpected layout (version %u, %u seeds, %u bytes)", h.version, h.count, n); return; }
    g_spSenderDropped = h.dropped;
    if (g_spRecs++ == 0) Log("splash foam: first seeds, frame %u, %u seeds (update %u)%s", g_frame, h.count, h.update, g_v.oceanV5SplashFoam ? "" : " (ocean_v5_splash_foam is off: not drawn)");
    if (!g_v.oceanV5SplashFoam) return;
    for (uint32_t i = 0; i < h.count; i++) {
        splash::Seed s; memcpy(&s, p + sizeof h + i * sizeof s, sizeof s);
        if (!std::isfinite(s.x) || !std::isfinite(s.z) || !(s.radius > 0.f) || !(s.radius < 1000.f) || !(s.strength > 0.f)) { g_spBad++; continue; }
        if (g_spN >= kSpPend) { g_spFull++; continue; }
        g_spPend[g_spN++] = {s, g_frame}; g_spIn++;
    }
}
// in runFoam, with the origin of this run: the seeds into cbSplash; returns how many this run writes
static uint32_t splashPrep(int ox, int oz) {
    if (!g_spCb) { g_spN = 0; return 0; }   // no cbSplash (creation failed / key off): nothing waits
    SpCb c{}; uint32_t n = 0, keep = 0;
    for (uint32_t i = 0; i < g_spN; i++) {
        const SpPend& q = g_spPend[i];
        if (g_frame - q.frame > kSpStale) { g_spStaleN++; continue; }
        if (n >= splash::kMaxSeeds) { g_spPend[keep++] = q; continue; }   // more than a run takes: the next frame
        const float tx = q.s.x / kTexel - (float)ox, ty = q.s.z / kTexel - (float)oz, rt = q.s.radius / kTexel, m = rt + 2.f;
        if (tx + m < 0.f || ty + m < 0.f || tx - m > (float)kTex || ty - m > (float)kTex) { g_spOutside++; continue; }   // outside the history (> ~768 m away)
        float* o = c.seed[n++]; o[0] = tx; o[1] = ty; o[2] = rt; o[3] = std::min(q.s.strength, 1.f);
    }
    g_spN = keep;
    if (!n && !g_spCbLive) return 0;   // cbSplash already says 0 seeds
    c.head[0] = (float)n; c.head[1] = kTexel;
    D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(g_spCb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) return 0;
    memcpy(ms.pData, &c, sizeof c); ctx->Unmap(g_spCb.Get(), 0);
    g_spCbLive = n > 0;
    if (n) { g_spApplied += n; g_spRuns++; g_lastSplashFrame = g_frame; }
    return n;
}

static bool init() {
    if (g_ps) return true;
    if (g_failed) return false;
    g_failed = true;
    const sealook::Blob &lw = sealook::ps(sealook::kWake, g_v.oceanV5Look), &lwn = sealook::ps(sealook::kWakeNoAT, g_v.oceanV5Look);   // lookrender: Off = the stock wake blobs
    if (FAILED(dev->CreatePixelShader(lw.p, lw.n, nullptr, &g_ps))) { Log("ship wake: CreatePixelShader failed: off"); return false; }
    if (!oceanPsCheck(lwn.p, lwn.n, false, "PS_OceanV5 wake no-discard") || FAILED(dev->CreatePixelShader(lwn.p, lwn.n, nullptr, &g_psNoAT))) g_psNoAT.Reset();   // oceanopt
    D3D11_BUFFER_DESC bd{sizeof(Cb), D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0};
    if (FAILED(dev->CreateBuffer(&bd, nullptr, &g_cb))) { g_ps.Reset(); Log("ship wake: constant buffer failed: off"); return false; }
    D3D11_SAMPLER_DESC sd{D3D11_FILTER_MIN_MAG_MIP_LINEAR, D3D11_TEXTURE_ADDRESS_CLAMP, D3D11_TEXTURE_ADDRESS_CLAMP, D3D11_TEXTURE_ADDRESS_CLAMP, 0, 1, D3D11_COMPARISON_NEVER, {0, 0, 0, 0}, 0, D3D11_FLOAT32_MAX};
    if (FAILED(dev->CreateSamplerState(&sd, &g_smp))) { g_ps.Reset(); Log("ship wake: sampler failed: off"); return false; }
    kTex = g_v.oceanV5WakeTex; kTexel = g_v.oceanV5WakeTexel / 100.f;   // J1: before the textures (state of a trace with another size: no history, see stateApply)
    g_foamOk = SUCCEEDED(dev->CreateComputeShader(g_csWakeFoam, sizeof g_csWakeFoam, nullptr, &g_cs));
    for (int i = 0; i < 2 && g_foamOk; i++) {
        D3D11_TEXTURE2D_DESC td{(UINT)kTex, (UINT)kTex, 1, 1, DXGI_FORMAT_R8G8B8A8_UNORM, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS, 0, 0};
        g_foamOk = SUCCEEDED(dev->CreateTexture2D(&td, nullptr, &g_foam[i])) && SUCCEEDED(dev->CreateShaderResourceView(g_foam[i].Get(), nullptr, &g_foamSrv[i]))
                && SUCCEEDED(dev->CreateUnorderedAccessView(g_foam[i].Get(), nullptr, &g_foamUav[i]));
        if (g_foamOk) { const float z[4] = {0, 0, 0, 0}; ctx->ClearUnorderedAccessViewFloat(g_foamUav[i].Get(), z); }
    }
    if (!g_foamOk) Log("ship wake: foam history (CS / textures) failed: wake without foam history");
    if (g_foamOk && g_v.oceanV5SplashFoam) {   // V6: cbSplash, created with count 0 (the CS reads it every run)
        static const SpCb zero{}; D3D11_BUFFER_DESC sb{sizeof(SpCb), D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0}; D3D11_SUBRESOURCE_DATA sd0{&zero, 0, 0};
        if (FAILED(dev->CreateBuffer(&sb, &sd0, &g_spCb))) { g_spCb.Reset(); Log("splash foam: constant buffer failed: no splash foam"); }
    }
    {   // v9b trail maps: without them there are no trail coordinates (no Kelvin field, arms, far wash): off
        D3D11_TEXTURE2D_DESC td{(UINT)kTrailN, (UINT)kTrailN, 1, (UINT)kMost, DXGI_FORMAT_R32G32B32A32_FLOAT, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS, 0, 0};
        if (FAILED(dev->CreateComputeShader(g_csWakeTrail, sizeof g_csWakeTrail, nullptr, &g_csTrail)) || FAILED(dev->CreateTexture2D(&td, nullptr, &g_trail))
            || FAILED(dev->CreateShaderResourceView(g_trail.Get(), nullptr, &g_trailSrv)) || FAILED(dev->CreateUnorderedAccessView(g_trail.Get(), nullptr, &g_trailUav))) {
            g_ps.Reset(); Log("ship wake: trail maps (CS / texture array) failed: off"); return false; }
    }
    g_failed = false;
    bufInit();   // wakebuf 19/12 (the only wake path): buffer, tile mask, shaders, startup self-test (needs g_cb + trail maps)
    stateApply();
    Log("ship wake: ready (PS %zu bytes, CS %zu bytes, foam %dx%d x %.2f m = %.1f MB, smooth read %d), at most %d ships, old trail %d%%, normal gain %d%%, foam %d%%, sea VS patched %u",
        sizeof g_psOceanV5Wake, sizeof g_csWakeFoam, kTex, kTex, kTexel, 2.0 * kTex * kTex * 4 / 1048576.0, g_v.oceanV5WakeSmooth, g_v.oceanV5WakeShips, g_v.oceanV5WakeOld, g_v.oceanV5WakeGain, g_v.oceanV5WakeFoam, g_vsPatched.load());
    return true;
}

static float smooth01(float a, float b, float x) { const float t = std::clamp((x - a) / (b - a), 0.f, 1.f); return t * t * (3.f - 2.f * t); }
// One ship, ready for the shaders: every constant of the README (derive()), the bounding circle of its footprint.
struct Prep { float d, D[2]; float a[4], b[4], c[4], dd[4], e[4], f[4], h[4], m[4]; float box[4]; float P[kPts][4], Q[kPts][4]; };
// v11 (owner on v10: still too wide): half-angle of the arm = the line of the highest crests, from the hull Froude number Fr = V / sqrt(g L).
// Kelvin 19.47 deg at low Fr; Mach-like at high Fr: sin a = c_g(k = 2 pi / L) / V = 1 / (2 sqrt(2 pi) Fr) (Rabaud & Moisy 2013, PRL 110
// 214503; Moisy & Rabaud 2014). Between the two: 1 / a^2 = 1 / a_K^2 + 1 / a_M^2 (both limits kept, smooth through Fr 0.3-0.6). The wake's
// outer edge stays at Kelvin (Darmon et al. 2014, JFM 738 R3) but is faint there. DD 30 kn ~15 deg, CA 25 kn ~17 deg, BB 18 kn ~19 deg.
static float armAngle(float Fr) {
    const float aK = 0.3398f, aM = asinf(std::min(1.f, 1.f / (2.f * sqrtf(2.f * 3.14159265f) * std::max(Fr, 0.02f))));
    return 1.f / sqrtf(1.f / (aK * aK) + 1.f / (aM * aM));
}
static bool prepShip(const wake::Ship2& s, uint32_t key, const float eye[3], Prep& o) {
    float fx = s.fwdX, fz = s.fwdZ; const float fl = sqrtf(fx * fx + fz * fz);
    if (!(fl > 1e-3f)) return false;
    fx /= fl; fz /= fl;
    float V = s.speed, om = s.yawRate;   // yawRate (version 2) = turn rate toward n = (fz, -fx) in rad/s, measured from the course
    if (V < 0.f) { V = -V; fx = -fx; fz = -fz; om = -om; }   // astern: the wake turns round (n flips with F, the turn centre stays)
    if (!(V >= 1.0f)) return false;
    const float g = 9.81f, L = std::max(s.length, 5.f), B = std::max(s.beam, 1.f);
    const float T = s.mass > 0.f ? std::clamp(s.mass / (1.025f * L * B * 0.55f), 0.2f * B, 0.45f * B) : 0.33f * B;   // draft from displacement
    const float Fr = V / sqrtf(g * L), k0 = g / (V * V), lam = 2.f * 3.14159265f / k0;
    const float e = std::clamp((B / L) / 0.1f, 0.6f, 1.6f), plane = smooth01(0.45f, 0.9f, Fr);
    const float hBow = std::min(0.18f * e * V * V / (2.f * g), 0.5f * T + 0.05f * B) * (1.f - 0.5f * plane);
    const float hMid = std::min({0.25f * V * V * B / (g * L), 0.4f * T, 1.5f});
    // v6 (19/12) SHIP_WAKE_K: hull fullness from the displacement-length ratio t / (L/100 m)^3 (DD ~1100-1400, CL ~2500, BB ~4200):
    // phi 0 = fine destroyer (narrow, long hull wave) .. 1 = battleship (wide); unknown mass -> 0.5. Used: w_r here, ridge spread / length in the shaders.
    constexpr float kDlrRef = 1000.f, kWrBase = 0.8f, kWrFull = 0.5f;
    const float phi = s.mass > 0.f ? std::clamp(log2f(std::max(s.mass / ((L / 100.f) * (L / 100.f) * (L / 100.f)), 1.f) / kDlrRef) / 2.f, 0.f, 1.f) : 0.5f;
    // turn: only for the hull-side foam seeds of the CS (outer band, stern skid); continuous in the turn rate (v9: no threshold, no clamp)
    float Rs = 0.f, turn = 0.f;
    // v12 (render_replay B10.63: a wide skid sheet behind a ship running straight): turn = how far the hull skids, from its drift angle
    // beta ~ 0.3 L / R (pivot point ~0.3 L from the bow): course keeping and sea yaw (beta < ~2 deg) leave none; a hard turn (beta 6-9 deg) full.
    // v11 had 2 L |om| / V: 0.01 rad/s of yaw already gave an Iowa a third of the skid, straight ahead
    if (std::isfinite(om) && om != 0.f) { Rs = V / om; turn = smooth01(0.04f, 0.15f, 0.3f * L * fabsf(om) / V); }
    float reach = std::clamp(std::max(5.f * L, 2.5f * lam), 60.f, 1500.f);
    const float bx = s.x + fx * 0.5f * L, bz = s.z + fz * 0.5f * L;   // record = hull origin (mid-ship): bow = origin + F L/2
    // v9 path: bow (0 m), midship now (L/2), then the laid anchors (L/2 + odometer since); the wake ends where the path does
    const Path* path = nullptr; { auto it = g_paths.find(key); if (it != g_paths.end() && it->second.seen == g_lists) path = &it->second; }
    int np = 0;
    auto put = [&](float x, float z, float tx, float tz, float behind, float age) { float* P = o.P[np]; P[0] = x; P[1] = z; P[2] = tx; P[3] = tz; float* Q = o.Q[np]; Q[0] = behind; Q[1] = age; Q[2] = Q[3] = 0.f; np++; };
    put(bx, bz, fx, fz, 0.f, -0.5f * L / V); put(s.x, s.z, fx, fz, 0.5f * L, 0.f);
    if (path) for (const Anchor& A : path->a) { if (np >= kPts) break; put(A.x, A.z, A.tx, A.tz, 0.5f * L + (float)(path->odo - A.odo), (float)(g_clock - A.t)); if (o.Q[np - 1][0] > reach + L) break; }
    else { put(s.x - fx * 2.f * reach, s.z - fz * 2.f * reach, fx, fz, 0.5f * L + 2.f * reach, 2.f * reach / V); }   // no path (cannot happen): straight
    reach = std::min(reach, o.Q[np - 1][0]);
    o.h[3] = (float)np;
    // bounding box of the footprint: every anchor up to the reach +- the Kelvin wedge there (0.36 x + 2 B + 0.3 L), the bow +- 0.3 L
    float x0 = bx, x1 = bx, z0 = bz, z1 = bz;
    for (int k = 0; k < np; k++) {
        const float e = 0.36f * std::min(o.Q[k][0], std::min(reach, 4.f * L)) + 2.f * B + 0.3f * L;   // v10: the Kelvin field ends at 4 L, past it the centre strip
        x0 = std::min(x0, o.P[k][0] - e); x1 = std::max(x1, o.P[k][0] + e); z0 = std::min(z0, o.P[k][1] - e); z1 = std::max(z1, o.P[k][1] + e);
        if (o.Q[k][0] >= reach) break;
    }
    const float cx = 0.5f * (x0 + x1), cz = 0.5f * (z0 + z1), r = 0.5f * sqrtf((x1 - x0) * (x1 - x0) + (z1 - z0) * (z1 - z0));
    // v9b trail map: square over the box, on a WORLD-fixed grid (texel 2^(k/4) m, origin a multiple of it): the texels of a spot of sea stay
    // the same from frame to frame, so the bilinear read cannot shimmer where two parts of the track meet (inside a tight turn)
    const float side = std::max(x1 - x0, z1 - z0) + 1.f, tex = exp2f(ceilf(4.f * log2f(side / (kTrailN - 2))) / 4.f);
    o.m[0] = floorf(x0 / tex) * tex; o.m[1] = floorf(z0 / tex) * tex; o.m[2] = tex; o.m[3] = 1.f / tex;
    const float ex = cx - eye[0], ez = cz - eye[2];
    if (sqrtf(ex * ex + ez * ez) - r > g_wakeFadeEnd) return false;   // the whole footprint is past the camera fade-out
    const float hx = s.x - eye[0], hz = s.z - eye[2];
    o.d = sqrtf(hx * hx + hz * hz);   // sort key: the hull
    o.a[0] = bx; o.a[1] = bz; o.a[2] = fx; o.a[3] = fz;
    o.b[0] = L; o.b[1] = B; o.b[2] = V; o.b[3] = k0;
    o.c[0] = 0.40f * hBow; o.c[1] = 0.25f * B; o.c[2] = hBow; o.c[3] = hMid;
    // v8 (20/12, owner on B10.42): at a slow speed the wash, its churn and slick are ~0 (Froude gate: Burke 154 m at 4 m/s Fr 0.10 -> 0.29,
    // cruise Fr >= 0.18 -> 1 = v7); the bow ridge x0.7 narrower (and x1.4 taller in the shader: a real ridge, not a smear); arm half-angle
    // Kelvin 19.47 deg up to Fr 0.59, then Rabaud-Moisy 0.2 / Fr rad (fast short hulls: PT boats)
    const float gate = smooth01(0.06f, 0.18f, Fr), tanArm = tanf(armAngle(Fr));
    o.dd[0] = 0.7f * std::min(0.25f * B + 0.03f * lam, 0.7f * B) * (kWrBase + kWrFull * phi); o.dd[1] = Rs; o.dd[2] = turn; o.dd[3] = (0.04f + 0.012f * V) * gate;
    o.e[0] = cx; o.e[1] = cz; o.e[2] = r * r; o.e[3] = 1.f - expf(-hBow / 0.9f);
    // e[3] = amount of the bow's broken water (25/12): follows the height of the bow wave (speed^2, beam, draft): Fubuki 0.28 at 6 m/s, 0.87 at 19,
    // Yamato 0.32 at 5, 0.84 at 11, 0.95 at 14. It was full from a height of 0.6 m on: every ship above 13 to 17 knots drew the same white
    o.f[0] = smooth01(1.f, 6.f, V) * gate; o.f[1] = plane; o.f[2] = phi; o.f[3] = reach;
    o.h[0] = tanArm; o.h[1] = Fr; o.h[2] = gate;   // h[3] = anchors (above)
    o.box[0] = cx - r; o.box[1] = cz - r; o.box[2] = cx + r; o.box[3] = cz + r;
    // spreading of thick foam and slick (m^2/s). v8c (Lenovo B10.45: a beige sheet 2-3 beams wide behind an Iowa at 31 kn): 0.025 B V was
    // 13 m^2/s for the Iowa (+23 m of width in 10 s); now ~1.2 B at the transom -> ~2 B after ~3 L, as in the photos of real wakes
    // v12 (render_replay B10.63): the thick foam spread 0.008 B V (Iowa 4.4 m2/s: +-16 m in 30 s) and filled a sheet ~3 B wide; the turbulent
    // wake widens slowly (~x^1/3), the foam on it far less: 0.002 B V (Iowa 1.2 m2/s, +-8 m in 30 s)
    o.D[0] = 0.002f * B * V + 0.1f; o.D[1] = 0.02f * B * V + 0.5f;
    return true;
}

static void unbindFoam() {
    ID3D11ShaderResourceView* z[2] = {nullptr, nullptr};
    ctx->PSSetShaderResources(14, 2, z); g_b.srv[14] = g_b.srv[15] = nullptr; ctx->VSSetShaderResources(14, 2, z);
}
// v9b: the trail maps of the ships in cbWake (b3 must hold this upload); before the foam CS, which reads them (wkShip)
static void runTrail(uint32_t ships) {
    if (!ships) return;
    unbindFoam();
    ID3D11UnorderedAccessView* out = g_trailUav.Get();
    ctx->CSSetShader(g_csTrail.Get(), nullptr, 0); ctx->CSSetConstantBuffers(3, 1, g_cb.GetAddressOf()); ctx->CSSetUnorderedAccessViews(0, 1, &out, nullptr);
    ctx->Dispatch((kTrailN + 7) / 8, (kTrailN + 7) / 8, ships);
    ID3D11UnorderedAccessView* nu = nullptr; ID3D11Buffer* nb = nullptr;
    ctx->CSSetUnorderedAccessViews(0, 1, &nu, nullptr); ctx->CSSetConstantBuffers(3, 1, &nb); ctx->CSSetShader(nullptr, nullptr, 0);
}
// once per frame: scroll + spread + decay + seed (CS_WakeFoam), from g_foam[g_cur] into g_foam[g_cur ^ 1]; uploads c (cbWake)
static bool runFoam(Cb& c, const float eye[3], float dt, float Hs, float Dthick, float Dslick) {
    GpuSection gpuTrails(PG_TRAILS);   // gpuprof: trail + foam CS go to "trails", not to the sea draw that asked for them
    const int ox = (int)floorf(eye[0] / kTexel) - kTex / 2, oz = (int)floorf(eye[2] / kTexel) - kTex / 2;
    const int sx = g_originSet ? ox - g_ox : kTex, sz = g_originSet ? oz - g_oz : kTex;   // first run: nothing to keep
    g_ox = ox; g_oz = oz; g_originSet = true;
    c.map[0] = ox * kTexel; c.map[1] = oz * kTexel; c.map[2] = kTexel; c.map[3] = 1.f / (kTex * kTexel);
    c.map2[0] = (float)std::clamp(sx, -kTex, kTex); c.map2[1] = (float)std::clamp(sz, -kTex, kTex); c.map2[2] = dt;   // map2[3] = real time: set by the caller
    const float tauT = 30.f / (1.f + Hs / 2.f), tauN = 3.f / (1.f + Hs / 2.f), tauS = 150.f / (1.f + Hs / 3.f);   // README: 20-40 s thick foam (wash only), 3 s breaking foam (18/12), faster in a rough sea
    c.decay[0] = expf(-dt / tauT); c.decay[1] = expf(-dt / tauN); c.decay[2] = expf(-dt / tauS); c.decay[3] = (float)kTex;
    const float k = dt / (kTexel * kTexel);
    c.diff[0] = std::min(Dthick * k, 0.2f); c.diff[1] = std::min(0.3f * k, 0.2f); c.diff[2] = std::min(Dslick * k, 0.2f);   // diff[3]: set by the caller (PS)
    D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(g_cb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) return false;
    memcpy(ms.pData, &c, sizeof c); ctx->Unmap(g_cb.Get(), 0);
    runTrail((uint32_t)c.head[0]);
    unbindFoam();
    ID3D11ShaderResourceView* in[2] = {g_foamSrv[g_cur].Get(), nullptr}; ID3D11UnorderedAccessView* out = g_foamUav[g_cur ^ 1].Get();
    in[1] = g_trailSrv.Get();
    splashPrep(ox, oz);   // V6: this run's splash seeds (cbSplash, b5); count 0 = the CS skips them
    ctx->CSSetShader(g_cs.Get(), nullptr, 0); ctx->CSSetConstantBuffers(3, 1, g_cb.GetAddressOf()); ctx->CSSetConstantBuffers(5, 1, g_spCb.GetAddressOf());
    ctx->CSSetShaderResources(0, 1, in); ctx->CSSetShaderResources(15, 1, in + 1); ctx->CSSetUnorderedAccessViews(0, 1, &out, nullptr);
    ctx->Dispatch((kTex + 7) / 8, (kTex + 7) / 8, 1);
    ID3D11UnorderedAccessView* nu = nullptr; ID3D11ShaderResourceView* ns = nullptr; ID3D11Buffer* nb = nullptr;
    ctx->CSSetUnorderedAccessViews(0, 1, &nu, nullptr); ctx->CSSetShaderResources(0, 1, &ns); ctx->CSSetShaderResources(15, 1, &ns); ctx->CSSetConstantBuffers(3, 1, &nb); ctx->CSSetConstantBuffers(5, 1, &nb); ctx->CSSetShader(nullptr, nullptr, 0);
    g_cur ^= 1; g_csRuns++;
    return true;
}

// The wake clock, once a frame: real seconds while the game runs (PSC[34][0] = the game's ocean dt, 0 = paused). It ages the paths (g_clock),
// decays / spreads the foam (g_foamDt, since the last foam run) and drives the flow phase (g_time, map2[3]). ocean_v5_wake_rate N (replay):
// dt = ocean dt / (N / 1000) instead, the same seconds the game had, at whatever speed the replay runs.
static double g_time = 0.0, g_foamDt = 0.0; static uint32_t g_tickFrame = ~0u;
static void wakeTick() {
    if (g_tickFrame == g_frame) return; g_tickFrame = g_frame;
    static LARGE_INTEGER f{}, last{}; static double ratio = 0.0; static uint32_t ratioN = 0; LARGE_INTEGER q; QueryPerformanceCounter(&q);
    if (!f.QuadPart) { QueryPerformanceFrequency(&f); last = q; }
    const double real = double(q.QuadPart - last.QuadPart) / double(f.QuadPart); last = q;
    const float og = PSC[34][0]; if (!(og > 0.f) || !std::isfinite(og)) return;   // paused
    if (real > 0.0 && real < 0.1 && ratioN < 600) { ratio += og / real; if (++ratioN == 600) Log("ship wake: game ocean dt / real dt = %.4f (600 frames; replay: ocean_v5_wake_rate=%d)", ratio / 600.0, (int)std::lround(ratio / 600.0 * 1000.0)); }
    const double d = std::min(g_v.oceanV5WakeRate > 0 ? og / (g_v.oceanV5WakeRate / 1000.0) : real, 0.1);
    if (d > 0.0) { g_clock += d; g_time += d; g_foamDt += d; }
}

// trace state of the wake (tools/render_replay): clocks, the paths, the foam history and where it lies
static std::vector<uint8_t> g_statePending;
static void stateSave(std::vector<uint8_t>& out) {
    StateOut o; o.put(g_clock); o.put(g_time); o.put(g_foamDt); o.put(g_ox); o.put(g_oz); o.put((uint32_t)g_originSet); o.put(g_csRuns);
    o.put((uint32_t)g_paths.size());
    for (auto& [k, P] : g_paths) { o.put(k); o.put(P.lx); o.put(P.lz); o.put(P.ds); o.put(P.odo); o.put(P.t); o.put(P.dir); o.put((uint32_t)P.a.size()); for (const Anchor& A : P.a) o.put(A); }
    std::vector<uint8_t> tex; if (!(g_foamOk && g_csRuns && hostTexRead(g_foam[g_cur].Get(), 0, tex))) tex.clear(); o.bytes(tex);
    out = std::move(o.b);
}
static void stateApply() {   // after init(): textures exist
    if (g_statePending.empty()) return;
    StateIn in{g_statePending.data(), g_statePending.size()};
    g_clock = in.get<double>(); g_time = in.get<double>(); g_foamDt = in.get<double>(); g_ox = in.get<int>(); g_oz = in.get<int>(); g_originSet = in.get<uint32_t>() != 0; g_csRuns = in.get<uint32_t>();
    g_paths.clear(); const uint32_t np = in.get<uint32_t>();
    for (uint32_t i = 0; i < np && in.ok; i++) {
        const uint32_t k = in.get<uint32_t>(); Path& P = g_paths[k]; P.lx = in.get<float>(); P.lz = in.get<float>(); P.ds = in.get<float>(); P.odo = in.get<double>(); P.t = in.get<double>(); P.dir = in.get<int>(); P.seen = g_lists;
        const uint32_t na = in.get<uint32_t>(); for (uint32_t j = 0; j < na && in.ok; j++) P.a.push_back(in.get<Anchor>());
    }
    size_t n = 0; const uint8_t* t = in.bytes(n);
    const bool tex = in.ok && n && g_foamOk && hostTexWrite(g_foam[g_cur].Get(), 0, t, n);
    Log("ship wake: state of the trace restored (%s): clock %.1f s, %zu paths, foam history %s", in.ok ? "ok" : "SHORT", g_clock, g_paths.size(), tex ? "yes" : "no");
    if (!tex) g_originSet = false;   // no history: start empty, as a live game would
    g_statePending.clear();
}
static void stateLoad(const uint8_t* p, size_t n) { g_statePending.assign(p, p + n); if (g_ps) stateApply(); }

// cbWake head + ships (beforeOcean and the wakebuf self-test)
static void fillShips(Cb& c, const Prep* pick, uint32_t n, float Hs) {
    c.head[0] = (float)n; c.head[1] = g_v.oceanV5WakeOld / 100.f; c.head[2] = g_v.oceanV5WakeGain / 100.f; c.head[3] = g_wakeFadeEnd - 1000.f;
    c.box[0] = c.box[1] = 1e30f; c.box[2] = c.box[3] = -1e30f;
    c.light[0] = 0.f; c.light[1] = g_v.oceanV5WakeFoam / 100.f; c.light[2] = g_v.oceanV5WakeVs ? 1.f : 0.f; c.light[3] = Hs;
    for (uint32_t k = 0; k < n; k++) {
        const Prep& p = pick[k];
        memcpy(c.P[k * kPts], p.P, sizeof p.P); memcpy(c.Q[k * kPts], p.Q, sizeof p.Q);   // v9 path (unused anchors: 0, wkH.w says how many)
        memcpy(c.M[k], p.m, 16);
        memcpy(c.a[k], p.a, 16); memcpy(c.b[k], p.b, 16); memcpy(c.c[k], p.c, 16); memcpy(c.d[k], p.dd, 16); memcpy(c.e[k], p.e, 16); memcpy(c.f[k], p.f, 16); memcpy(c.h[k], p.h, 16);
        c.box[0] = std::min(c.box[0], p.box[0]); c.box[1] = std::min(c.box[1], p.box[1]); c.box[2] = std::max(c.box[2], p.box[2]); c.box[3] = std::max(c.box[3], p.box[3]);
    }
}

// view-projection rows (clip_i = dot(row_i, (x, y, z, 1)), the sea VS's r3 . C[15..18]): inverse, NDC -> world
static bool vpInverse(const float m[16], double inv[16]) {   // Gauss-Jordan, partial pivot
    double a[4][8]; for (int r = 0; r < 4; r++) for (int c = 0; c < 8; c++) a[r][c] = c < 4 ? (double)m[r * 4 + c] : (c - 4 == r ? 1.0 : 0.0);
    for (int c = 0; c < 4; c++) {
        int p = c; for (int r = c + 1; r < 4; r++) if (fabs(a[r][c]) > fabs(a[p][c])) p = r;
        if (!(fabs(a[p][c]) > 1e-12)) return false;
        if (p != c) for (int k = 0; k < 8; k++) std::swap(a[p][k], a[c][k]);
        const double d = a[c][c]; for (int k = 0; k < 8; k++) a[c][k] /= d;
        for (int r = 0; r < 4; r++) if (r != c) { const double f = a[r][c]; if (f != 0.0) for (int k = 0; k < 8; k++) a[r][k] -= f * a[c][k]; }
    }
    for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) inv[r * 4 + c] = a[r][c + 4];
    return true;
}
static bool vpUnproject(const double inv[16], double x, double y, double z, double o[3]) {
    double v[4]; for (int r = 0; r < 4; r++) v[r] = inv[r * 4] * x + inv[r * 4 + 1] * y + inv[r * 4 + 2] * z + inv[r * 4 + 3];
    if (!(fabs(v[3]) > 1e-12)) return false;
    for (int k = 0; k < 3; k++) o[k] = v[k] / v[3];
    return std::isfinite(o[0]) && std::isfinite(o[1]) && std::isfinite(o[2]);
}
// BSPCHECK wakebuf (per frame, before the view cull is used): in the row convention CS_WakeBuf culls with, NDC (0, 0, 0) = the centre of
// the near plane lies next to the eye and NDC (0, 0, 0.9) straight ahead of it along the same ray as (0, 0, 0.5). A transposed / foreign
// matrix fails: the fill then runs without the view cull (correct, only slower)
static bool vpEyeOk(const float vp[16], const float eye[3]) {
    double inv[16], a[3], b[3], c[3]; if (!vpInverse(vp, inv) || !vpUnproject(inv, 0, 0, 0, a) || !vpUnproject(inv, 0, 0, 0.5, b) || !vpUnproject(inv, 0, 0, 0.9, c)) return false;
    double da = 0, db = 0, dc = 0, dot = 0;
    for (int k = 0; k < 3; k++) { da += (a[k] - eye[k]) * (a[k] - eye[k]); db += (b[k] - eye[k]) * (b[k] - eye[k]); dc += (c[k] - eye[k]) * (c[k] - eye[k]); dot += (b[k] - eye[k]) * (c[k] - eye[k]); }
    return da < 20.0 * 20.0 && dc > db && db > 0.0 && dot > 0.999 * sqrt(db * dc);
}
// ---- wakebuf: cascades + CS_WakeBuf (b3 = cbWake of this frame and its trail maps at t15 must be current)
// vp = the view-projection to cull with (nullptr = no view cull); inner = skip the tiles deep inside the finer cascade
static void bufCascades(WbCb& w, const float eye[3], const Prep* pick, uint32_t n, const float* vp, bool inner) {
    w = WbCb{};
    const float S = (float)g_bufS, t0 = g_v.oceanV5WakeBufNear / 100.f;
    float ox = 0.f, oz = 0.f;   // cascade 0: toward the nearest ship's midship (chase camera: the hull and the water before it), at most 0.3 S t0
    if (n) {
        const Prep& p = pick[0]; const float mx = p.a[0] - p.a[2] * 0.5f * p.b[0], mz = p.a[1] - p.a[3] * 0.5f * p.b[0];
        ox = mx - eye[0]; oz = mz - eye[2]; const float l = sqrtf(ox * ox + oz * oz), lim = 0.3f * S * t0;
        if (l > lim) { ox *= lim / l; oz *= lim / l; }
    }
    float ac = 0.f; for (uint32_t k = 0; k < n; k++) ac += pick[k].dd[3];
    for (int ci = 0; ci < g_bufN; ci++) {
        const float t = t0 * (float)(1 << (2 * ci)), cx = eye[0] + (ci == 0 ? ox : 0.f), cz = eye[2] + (ci == 0 ? oz : 0.f);
        w.c[ci][0] = floorf((cx - 0.5f * S * t) / t) * t; w.c[ci][1] = floorf((cz - 0.5f * S * t) / t) * t;   // corner on the cascade's world grid
        w.c[ci][2] = t; w.c[ci][3] = 1.f / (S * t);
        w.aa[ci] = 0.6f * t * g_v.oceanV5WakeBufAa / 100.f;
    }
    w.head[0] = S; w.head[1] = (float)g_bufN; w.head[2] = ac / std::max((float)n, 1.f); w.head[3] = 8.f; w.aa[3] = 1.f;
    // view cull: the sea's world xz (v5.zw) is the projected point itself; the slab +-30 m holds every wave and wake height, the 20 m
    // margin the pixel footprint and rounding
    w.cull[0] = vp ? 1.f : 0.f; w.cull[1] = 20.f; w.cull[2] = 30.f; w.cull[3] = inner ? 1.f : 0.f;
    if (vp) memcpy(w.vp, vp, 64);
}
static bool bufUpload(const WbCb& w) {
    D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(g_bufCb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) return false;
    memcpy(ms.pData, &w, sizeof w); ctx->Unmap(g_bufCb.Get(), 0); return true;
}
static void bufDispatch() {
    ID3D11ShaderResourceView* ns[2] = {nullptr, nullptr}; ctx->PSSetShaderResources(16, 2, ns);   // the UAVs are never bound while the PS still has the SRVs
    ID3D11UnorderedAccessView* out[2] = {g_bufUav.Get(), g_maskUav.Get()}; ID3D11ShaderResourceView* tr = g_trailSrv.Get(); ID3D11Buffer* cbs[2] = {g_cb.Get(), g_bufCb.Get()};
    ctx->CSSetShader(g_csBuf.Get(), nullptr, 0); ctx->CSSetConstantBuffers(3, 2, cbs); ctx->CSSetShaderResources(15, 1, &tr); ctx->CSSetUnorderedAccessViews(0, 2, out, nullptr);
    ctx->Dispatch((UINT)g_bufS / 8, (UINT)g_bufS / 8, (UINT)g_bufN);
    ID3D11UnorderedAccessView* nu[2] = {nullptr, nullptr}; ID3D11Buffer* nb[2] = {nullptr, nullptr};
    ctx->CSSetUnorderedAccessViews(0, 2, nu, nullptr); ctx->CSSetShaderResources(15, 1, ns); ctx->CSSetConstantBuffers(3, 2, nb); ctx->CSSetShader(nullptr, nullptr, 0);
}
// once per frame, after the cbWake upload + runTrail; vp = the sea draw's view-projection (nullptr = unknown). A later sea draw of the
// same frame with another view-projection than the one the fill was culled with: filled again without the view cull (and no view cull
// for the next 600 frames), so no draw ever reads a tile culled for another view
static void bufRun(const float eye[3], const Prep* pick, uint32_t n, const float* vp) {
    bool cull = vp != nullptr && g_frame >= g_bufNoCullUntil;
    if (g_bufFrame == g_frame) {
        if (!g_bufCulled || (vp && !memcmp(vp, g_bufVp, sizeof g_bufVp))) return;
        g_bufNoCullUntil = g_frame + 600u; cull = false;
        if (g_bufRefills++ == 0) Log("ship wake buffer: frame %u has sea draws with two views: filled again without the view cull (none for 600 frames)", g_frame);
    }
    float m[16] = {};
    if (cull) {
        memcpy(m, vp, sizeof m);
#ifdef WAKEBUF_PLANT_VPT
        for (int r = 0; r < 4; r++) for (int c = r + 1; c < 4; c++) std::swap(m[r * 4 + c], m[c * 4 + r]);   // fault proof: the matrix transposed
#endif
        if (!vpEyeOk(m, eye)) {
            cull = false;
            if (g_bufVpBad++ == 0) Log("BSPCHECK wakebuf FAIL: the sea draw's view-projection does not put the near plane at the eye %.1f %.1f %.1f (frame %u): filled without the view cull",
                                       eye[0], eye[1], eye[2], g_frame);
        }
    }
    GpuSection gpuTrails(PG_TRAILS);   // gpuprof: charged to "trails" with the trail / foam CS, not to the sea draw
    WbCb w; bufCascades(w, eye, pick, n, cull ? m : nullptr, true);
    if (!bufUpload(w)) return;
#ifndef WAKEBUF_PLANT_NOFILL
    bufDispatch();
    g_bufFrame = g_frame; g_bufFills++; g_bufCulled = cull; g_bufCulledFills += cull ? 1u : 0u;
    if (vp) memcpy(g_bufVp, vp, sizeof g_bufVp); else memset(g_bufVp, 0, sizeof g_bufVp);
#endif
}
// self-test helpers: run CS_WakeBufCheck (mode, points) into g_chk (+ counters), read back
static ComPtr<ID3D11Buffer> g_chkBuf, g_chkStage, g_cntBuf, g_cntStage, g_ptsBuf; static ComPtr<ID3D11UnorderedAccessView> g_chkUav, g_cntUav; static ComPtr<ID3D11ShaderResourceView> g_ptsSrv;
constexpr int kChk = 768;   // float4 entries: mode 0 2 x 64, mode 1 3 x 256
static bool bufCheckRun(WbCb w, float mode, float count, UINT groups, std::vector<float>& out, uint32_t cnt[4]) {
    w.test[0] = count; w.test[1] = mode; if (!bufUpload(w)) return false;
    const UINT zero[4] = {0, 0, 0, 0}; ctx->ClearUnorderedAccessViewUint(g_cntUav.Get(), zero);
    const float z4[4] = {0, 0, 0, 0}; ctx->ClearUnorderedAccessViewFloat(g_chkUav.Get(), z4);
    ID3D11ShaderResourceView* in[4] = {g_trailSrv.Get(), g_bufSrv.Get(), g_maskSrv.Get(), g_ptsSrv.Get()}; ID3D11UnorderedAccessView* o[2] = {g_chkUav.Get(), g_cntUav.Get()};
    ID3D11Buffer* cbs[2] = {g_cb.Get(), g_bufCb.Get()}; const UINT keep[2] = {0, 0};
    ctx->CSSetShader(g_csBufChk.Get(), nullptr, 0); ctx->CSSetConstantBuffers(3, 2, cbs); ctx->CSSetShaderResources(15, 4, in); ctx->CSSetSamplers(13, 1, g_smp.GetAddressOf());
    ctx->CSSetUnorderedAccessViews(2, 2, o, keep);
    ctx->Dispatch(groups, 1, 1);
    ID3D11UnorderedAccessView* nu[2] = {nullptr, nullptr}; ID3D11ShaderResourceView* ns[4] = {nullptr, nullptr, nullptr, nullptr}; ID3D11Buffer* nb[2] = {nullptr, nullptr};
    ctx->CSSetUnorderedAccessViews(2, 2, nu, nullptr); ctx->CSSetShaderResources(15, 4, ns); ctx->CSSetConstantBuffers(3, 2, nb); ctx->CSSetShader(nullptr, nullptr, 0);
    ctx->CopyResource(g_chkStage.Get(), g_chkBuf.Get()); ctx->CopyResource(g_cntStage.Get(), g_cntBuf.Get());
    D3D11_MAPPED_SUBRESOURCE ms;
    if (FAILED(ctx->Map(g_chkStage.Get(), 0, D3D11_MAP_READ, 0, &ms))) return false;
    out.assign((const float*)ms.pData, (const float*)ms.pData + kChk * 4); ctx->Unmap(g_chkStage.Get(), 0);
    if (FAILED(ctx->Map(g_cntStage.Get(), 0, D3D11_MAP_READ, 0, &ms))) return false;
    memcpy(cnt, ms.pData, 16); ctx->Unmap(g_cntStage.Get(), 0);
    return true;
}
// a synthetic camera in the sea VS's row convention (clip_i = dot(row_i, P), D3D clip: |x|, |y| <= w, 0 <= z <= w)
struct TestCam { float vp[16], eye[3], f[3], r[3], u[3], th, tv; };
static void testCamera(TestCam& k, const float eye[3], const float at[3], float fovV, float aspect) {
    float f[3] = {at[0] - eye[0], at[1] - eye[1], at[2] - eye[2]}; float l = sqrtf(f[0] * f[0] + f[1] * f[1] + f[2] * f[2]); for (float& x : f) x /= l;
    float r[3] = {f[2], 0.f, -f[0]}; l = sqrtf(r[0] * r[0] + r[2] * r[2]); r[0] /= l; r[2] /= l;   // up x f (LH: x right)
    const float u[3] = {f[1] * r[2] - f[2] * r[1], f[2] * r[0] - f[0] * r[2], f[0] * r[1] - f[1] * r[0]};   // f x r
    k.tv = tanf(0.5f * fovV); k.th = k.tv * aspect; const float sx = 1.f / k.th, sy = 1.f / k.tv, zn = 1.f, zf = 20000.f, A = zf / (zf - zn), B = -zn * A;
    auto d = [&](const float* v) { return v[0] * eye[0] + v[1] * eye[1] + v[2] * eye[2]; };
    const float rows[4][4] = {{r[0] * sx, r[1] * sx, r[2] * sx, -d(r) * sx}, {u[0] * sy, u[1] * sy, u[2] * sy, -d(u) * sy}, {f[0] * A, f[1] * A, f[2] * A, -d(f) * A + B}, {f[0], f[1], f[2], -d(f)}};
    memcpy(k.vp, rows, 64); memcpy(k.eye, eye, 12); memcpy(k.f, f, 12); memcpy(k.r, r, 12); memcpy(k.u, u, 12);
}
// startup self-test (BSPCHECK wakebuf): one synthetic ship at the origin (L 180, B 18, 15 m/s, straight: no path).
// 1. the buffer filled for it without view cull; CS_WakeBufCheck mode 0: 64 texel centres (cascade 0 / 1 / 2), the analytic per-ship
//    loop with the cascade's bake aa against the PS reconstruction; ok = all within 0.02 (height 0.02 + 1 %), >= 16 points non-trivial.
// 2. a synthetic camera looking down the wake: the PS read (wbSample) at a 16 x 16 grid of screen points (edges included) on the sea
//    after a full fill, then after a culled fill (view + inner cull) into a buffer cleared to NaN: bit-equal at every point (a tile the
//    PS reads that the culled fill skipped, or a stale tap, shows as a difference / NaN). ok = all equal, >= 128 points, >= 24 non-trivial.
// 3. CS_WakeBufCheck mode 2 on the culled fill: every mask byte this fill's, every neighbour of a CORE tile written, CORE tiles > 0.
static bool bufSelfTest() {
    wake::Ship2 s{}; s.x = 0.f; s.z = 0.f; s.fwdX = 0.f; s.fwdZ = 1.f; s.speed = 15.f; s.yawRate = 0.f; s.length = 180.f; s.beam = 18.f; s.mass = 0.f; s.spare = 0.f;
    const float eye[3] = {0.f, 30.f, 0.f}; Prep p{};
    if (!prepShip(s, 0u, eye, p)) { Log("BSPCHECK wakebuf FAIL: self-test ship refused by prepShip"); return false; }
    Cb c{}; fillShips(c, &p, 1, 1.5f);
    D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(g_cb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) { Log("BSPCHECK wakebuf FAIL: self-test map"); return false; }
    memcpy(ms.pData, &c, sizeof c); ctx->Unmap(g_cb.Get(), 0);
    runTrail(1);
    {   // check buffers: output (structured, 768 float4), counters (raw, 4 uint), points (structured, 256 float4), staging copies
        D3D11_BUFFER_DESC bd{kChk * 16, D3D11_USAGE_DEFAULT, D3D11_BIND_UNORDERED_ACCESS, 0, D3D11_RESOURCE_MISC_BUFFER_STRUCTURED, 16};
        D3D11_BUFFER_DESC cd{16, D3D11_USAGE_DEFAULT, D3D11_BIND_UNORDERED_ACCESS, 0, D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS, 0};
        D3D11_UNORDERED_ACCESS_VIEW_DESC ud{}; ud.Format = DXGI_FORMAT_R32_TYPELESS; ud.ViewDimension = D3D11_UAV_DIMENSION_BUFFER; ud.Buffer.NumElements = 4; ud.Buffer.Flags = D3D11_BUFFER_UAV_FLAG_RAW;
        D3D11_BUFFER_DESC sd = bd; sd.Usage = D3D11_USAGE_STAGING; sd.BindFlags = 0; sd.CPUAccessFlags = D3D11_CPU_ACCESS_READ; sd.MiscFlags = 0; sd.StructureByteStride = 0;
        D3D11_BUFFER_DESC sc = cd; sc.Usage = D3D11_USAGE_STAGING; sc.BindFlags = 0; sc.CPUAccessFlags = D3D11_CPU_ACCESS_READ; sc.MiscFlags = 0;
        if (FAILED(dev->CreateBuffer(&bd, nullptr, &g_chkBuf)) || FAILED(dev->CreateUnorderedAccessView(g_chkBuf.Get(), nullptr, &g_chkUav)) || FAILED(dev->CreateBuffer(&sd, nullptr, &g_chkStage))
            || FAILED(dev->CreateBuffer(&cd, nullptr, &g_cntBuf)) || FAILED(dev->CreateUnorderedAccessView(g_cntBuf.Get(), &ud, &g_cntUav)) || FAILED(dev->CreateBuffer(&sc, nullptr, &g_cntStage))) {
            Log("BSPCHECK wakebuf FAIL: self-test buffers"); return false; }
    }
    std::vector<float> r; uint32_t cnt[4] = {};
    // 1. analytic texel centres, full fill
    WbCb w; bufCascades(w, eye, &p, 1, nullptr, false); if (!bufUpload(w)) { Log("BSPCHECK wakebuf FAIL: self-test cbuffer"); return false; }
    bufDispatch();
    if (!bufCheckRun(w, 0.f, 64.f, 1, r, cnt)) { Log("BSPCHECK wakebuf FAIL: self-test read-back"); return false; }
    int used = 0, nontriv = 0, worstK = -1, bad = 0; float worst = 0.f; const char* what = "";
    static const char* kName[4] = {"height", "near foam", "arm foam", "arm slope"};
    for (int k = 0; k < 64; k++) {
        const int ci = k < 40 ? 0 : (k < 56 ? 1 : 2); if (ci >= g_bufN) continue;
        used++; const float* a = &r[(2 * k) * 4]; const float* b = &r[(2 * k + 1) * 4];
        if (fabsf(a[0]) > 0.01f || a[1] > 0.01f || a[2] > 0.01f) nontriv++;
        for (int j = 0; j < 4; j++) {
            const float tol = j == 0 ? 0.02f + 0.01f * fabsf(a[0]) : 0.02f, d = fabsf(a[j] - b[j]);
            const bool fin = std::isfinite(a[j]) && std::isfinite(b[j]);
            if (!fin || d > tol) bad++;
            const float e = fin ? d / tol : 1e9f; if (e > worst) { worst = e; worstK = k; what = kName[j]; }
        }
    }
    const bool ok1 = used > 0 && bad == 0 && nontriv >= 16;
    g_bufWorst = worst;
    Log("BSPCHECK wakebuf %s: %d texels vs the analytic wake (synthetic ship L 180 B 18 15 m/s, %d cascades of %d^2): %d out of tolerance, %d non-trivial (need 16), worst %.3g x tol (%s, point %d)",
        ok1 ? "ok" : "FAIL", used, g_bufN, g_bufS, bad, nontriv, worst, what, worstK);
    // 2. a camera 120 m up, off the starboard quarter, looking down the wake; 16 x 16 screen points on the sea plane
    TestCam k; { const float e2[3] = {150.f, 120.f, 120.f}, at[3] = {0.f, 0.f, -250.f}; testCamera(k, e2, at, 0.75f, 1.6f); }
    float pts[256][4] = {}; int np = 0;
    for (int j = 0; j < 16; j++) for (int i = 0; i < 16; i++) {
        const float nx = -0.995f + 1.99f * i / 15.f, ny = -0.995f + 1.99f * j / 15.f;
        float d[3]; for (int q = 0; q < 3; q++) d[q] = k.f[q] + k.r[q] * nx * k.th + k.u[q] * ny * k.tv;
        if (!(d[1] < -1e-3f)) continue;   // above the horizon
        const float t = -k.eye[1] / d[1], dist = t * sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        pts[np][0] = k.eye[0] + d[0] * t; pts[np][1] = k.eye[2] + d[2] * t; pts[np][2] = std::max(0.6f * dist * 0.0006f, 0.03f); np++;
    }
    {
        D3D11_BUFFER_DESC pd{256 * 16, D3D11_USAGE_IMMUTABLE, D3D11_BIND_SHADER_RESOURCE, 0, D3D11_RESOURCE_MISC_BUFFER_STRUCTURED, 16}; D3D11_SUBRESOURCE_DATA sd{pts, 0, 0};
        if (FAILED(dev->CreateBuffer(&pd, &sd, &g_ptsBuf)) || FAILED(dev->CreateShaderResourceView(g_ptsBuf.Get(), nullptr, &g_ptsSrv))) { Log("BSPCHECK wakebuf FAIL: self-test points"); return false; }
    }
    std::vector<float> full, culled;
    bufCascades(w, k.eye, &p, 1, nullptr, false); if (!bufUpload(w)) return false;
    bufDispatch();
    if (!bufCheckRun(w, 1.f, (float)np, 4, full, cnt)) { Log("BSPCHECK wakebuf FAIL: self-test read-back"); return false; }
    const float nan[4] = {NAN, NAN, NAN, NAN}; ctx->ClearUnorderedAccessViewFloat(g_bufUav.Get(), nan);
    bufCascades(w, k.eye, &p, 1, k.vp, true); if (!bufUpload(w)) return false;
    bufDispatch();
    if (!bufCheckRun(w, 1.f, (float)np, 4, culled, cnt)) { Log("BSPCHECK wakebuf FAIL: self-test read-back"); return false; }
    int diff = 0, firstDiff = -1, nt2 = 0;
    for (int q = 0; q < np; q++) {
        if (memcmp(&full[q * 12], &culled[q * 12], 48)) { diff++; if (firstDiff < 0) firstDiff = q; }
        const float* a = &full[q * 12]; if (fabsf(a[0]) > 0.01f || a[4] > 0.01f || a[7] > 0.01f) nt2++;
    }
    const bool ok2 = np >= 128 && diff == 0 && nt2 >= 24;
    Log("BSPCHECK wakebuf %s: culled fill vs full fill, PS read at %d screen points of a test camera: %d differ%s (first: point %d), %d non-trivial (need 24)",
        ok2 ? "ok" : "FAIL", np, diff, diff ? " (a read tile skipped, or a stale / NaN tap)" : "", firstDiff, nt2);
    // 3. tile-mask scan of the culled fill
    const int nT = g_bufS / 8, tiles = nT * nT * g_bufN;
    if (!bufCheckRun(w, 2.f, 0.f, (UINT)(tiles + 63) / 64, r, cnt)) { Log("BSPCHECK wakebuf FAIL: self-test read-back"); return false; }
    const bool ok3 = cnt[0] == 0 && cnt[1] == 0 && cnt[2] > 0;
    Log("BSPCHECK wakebuf %s: tile mask of the culled fill: %u of %d tiles read by the PS, %u filled (%.1f %%), %u neighbours of a read tile not filled, %u stale / wrong mask bytes",
        ok3 ? "ok" : "FAIL", cnt[2], tiles, cnt[3], 100.0 * cnt[3] / std::max(tiles, 1), cnt[0], cnt[1]);
    return ok1 && ok2 && ok3;
}
static void bufInit() {   // after init(): g_cb, g_trail exist. Any failure: no ship wake is drawn (one path, no fallback), BSPCHECK wakebuf FAIL
    if (g_bufOk || g_bufTest >= 0) return;
    g_bufTest = 0; g_bufS = g_v.oceanV5WakeBufTex; g_bufN = g_v.oceanV5WakeBufN;
    D3D11_TEXTURE2D_DESC td{(UINT)g_bufS, (UINT)g_bufS, 1, (UINT)(6 * g_bufN), DXGI_FORMAT_R16G16B16A16_FLOAT, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS, 0, 0};
    D3D11_TEXTURE2D_DESC md{(UINT)g_bufS / 8, (UINT)g_bufS / 8, 1, (UINT)g_bufN, DXGI_FORMAT_R8_UINT, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS, 0, 0};
    D3D11_BUFFER_DESC bd{sizeof(WbCb), D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0};
    if (FAILED(dev->CreateComputeShader(g_csWakeBuf, sizeof g_csWakeBuf, nullptr, &g_csBuf))
        || FAILED(dev->CreateComputeShader(g_csWakeBufCheck, sizeof g_csWakeBufCheck, nullptr, &g_csBufChk)) || FAILED(dev->CreateBuffer(&bd, nullptr, &g_bufCb))
        || FAILED(dev->CreateTexture2D(&td, nullptr, &g_buf)) || FAILED(dev->CreateShaderResourceView(g_buf.Get(), nullptr, &g_bufSrv)) || FAILED(dev->CreateUnorderedAccessView(g_buf.Get(), nullptr, &g_bufUav))
        || FAILED(dev->CreateTexture2D(&md, nullptr, &g_mask)) || FAILED(dev->CreateShaderResourceView(g_mask.Get(), nullptr, &g_maskSrv)) || FAILED(dev->CreateUnorderedAccessView(g_mask.Get(), nullptr, &g_maskUav))) {
        Log("BSPCHECK wakebuf FAIL: shaders / %dx%dx%d buffer / tile mask could not be created: no ship wake drawn", g_bufS, g_bufS, 6 * g_bufN); return; }
    g_bufOk = true;
    g_bufTest = bufSelfTest() ? 1 : 0;
    g_chkBuf.Reset(); g_chkStage.Reset(); g_cntBuf.Reset(); g_cntStage.Reset(); g_ptsBuf.Reset(); g_chkUav.Reset(); g_cntUav.Reset(); g_ptsSrv.Reset();   // self-test only
    Log("ship wake buffer: %s (%d cascades of %d x %d RGBA16F x 6 slices = %.1f MB, texel %.2f m x 4^c, filled per 8 x 8 tile)", g_bufTest == 1 ? "ready" : "self-test FAILED: no ship wake drawn (BSPCHECK wakebuf FAIL)",
        g_bufN, g_bufS, g_bufS, g_bufS * g_bufS * 6.0 * g_bufN * 8.0 / 1048576.0, g_v.oceanV5WakeBufNear / 100.0);
}

// called at the end of v5::beforeDraw: the ocean PS and its inputs are bound. eye = cEyePos (PS c6) of the ocean draw, vp = its
// cViewProjMat (VS constants, nullptr = unknown: the wake buffer is filled without the view cull)
static bool beforeOcean(const float eye[3], const float* vp) {   // true = the wake PS is bound for this draw
    static bool vsBound = false;
    const bool fresh = g_v.oceanV5Wake && g_have && g_frame - g_listFrame <= kStale;
    static Prep pick[wake::kMaxShips]; uint32_t n = 0;
    wakeTick();
    if (fresh) stepPaths();
    // v12: [109FF00] is the mission's Waves/WaveHeight, not metres (USN17: 150; ships/heel.cpp takes 0.005 x it for the wave size):
    // read as centimetres (USN17 1.5 m). v11 clamped 150 to Hs 6 m: Kelvin waves counted as drowned (wkVis) and foam aged 4x faster
    const float Hs = std::isfinite(g_head.waveHeight) ? std::clamp(0.01f * g_head.waveHeight, 0.f, 6.f) : 0.f;
    if (fresh) for (uint32_t i = 0; i < (uint32_t)g_ships.size() && n < wake::kMaxShips; i++) if (prepShip(g_ships[i], i < g_keys.size() ? g_keys[i] : 0u, eye, pick[n])) n++;
    if (n) g_lastShipFrame = g_frame;
    const bool foamLeft = g_foamOk && g_csRuns && g_frame - g_lastShipFrame < 60u * 120u;   // foam still fading for up to ~2 minutes after the last ship
    const bool splashLeft = g_v.oceanV5SplashFoam && (g_spN || (g_spRuns && g_frame - g_lastSplashFrame < 60u * 120u));   // V6: a splash waits, or its foam still fades
    if ((!n && !foamLeft && !splashLeft) || !g_v.oceanV5Wake || !init() || !bufActive()) {   // one path (19/12): no buffer = no wake drawn
        if (vsBound) { ID3D11Buffer* z = nullptr; ctx->VSSetConstantBuffers(3, 1, &z); vsBound = false; }   // the patched VS reads 0 ships
        return false;
    }
    const uint32_t most = (uint32_t)std::clamp(g_v.oceanV5WakeShips, 1, (int)kMost);
    if (n > most) { std::partial_sort(pick, pick + most, pick + n, [](const Prep& a, const Prep& b) { return a.d < b.d; }); n = most; }
    else std::sort(pick, pick + n, [](const Prep& a, const Prep& b) { return a.d < b.d; });
    Cb c{};
    fillShips(c, pick, n, Hs);
    c.diff[3] = g_v.oceanV5WakeSmooth ? 1.f : 0.f;   // J1 (22/12): cubic + warped read of the foam history in the PS (was the v12-unused foam luminance cap)
    // v7 (19/12): decay / spreading on the real clock. PSC[34][0] (cElapsedTime of the game's ocean pass) runs with the ocean time, which
    // is ~0.06 x real seconds in this game (memory: ocean time rate): foam then lived ~500 s instead of 30 s and spread into one wide flat
    // sheet. The game's value only gates it (0 = paused). map2[3] = real time mod 1024 s (CS dither, PS foam drift).
    const float dt = (float)std::min(g_foamDt, 0.1);   // wake clock since the last foam run (wakeTick)
    c.map2[3] = (float)fmod(g_time, 1024.0);
    bool uploaded = false;
    if (g_foamOk && g_csFrame != g_frame) { g_csFrame = g_frame; g_foamDt = 0.0; uploaded = runFoam(c, eye, dt, Hs, n ? pick[0].D[0] : 0.5f, n ? pick[0].D[1] : 1.f); }
    if (!uploaded) {   // second ocean draw of the frame (or no foam history): same origin, no CS
        c.map[0] = g_ox * kTexel; c.map[1] = g_oz * kTexel; c.map[2] = kTexel; c.map[3] = g_foamOk && g_originSet ? 1.f / (kTex * kTexel) : 0.f;
        D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(g_cb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) return false;
        memcpy(ms.pData, &c, sizeof c); ctx->Unmap(g_cb.Get(), 0);
        runTrail(n);
    }
    bufRun(eye, pick, n, vp);   // wakebuf: once per frame (again for another view), after the cbWake upload + trail maps above
    ctx->PSSetConstantBuffers(3, 1, g_cb.GetAddressOf()); ctx->VSSetConstantBuffers(3, 1, g_cb.GetAddressOf()); vsBound = true;
    ID3D11ShaderResourceView* fs[2] = {g_foamOk ? g_foamSrv[g_cur].Get() : nullptr, g_trailSrv.Get()};
    ctx->PSSetShaderResources(14, 2, fs); g_b.srv[14] = fs[0]; g_b.srv[15] = fs[1]; ctx->VSSetShaderResources(14, 2, fs);
    ctx->PSSetSamplers(13, 1, g_smp.GetAddressOf()); g_b.smp[13] = g_smp.Get(); ctx->VSSetSamplers(13, 1, g_smp.GetAddressOf());
    g_texDirty = true;
    ID3D11PixelShader* ps = g_v5NoAT && g_psNoAT ? g_psNoAT.Get() : g_ps.Get();   // oceanopt 19/12: no discard when the alpha test passes 1.0 (early Z)
    {   // wakebuf: b4 + t16 + t17 for the wake PS (no per-ship loop); check what the context really holds (BSPCHECK wakebuf)
        ctx->PSSetConstantBuffers(4, 1, g_bufCb.GetAddressOf());
        ID3D11ShaderResourceView* bs[2] = {g_bufSrv.Get(), g_maskSrv.Get()};
#ifdef WAKEBUF_PLANT_NOBIND
        bs[0] = nullptr;
#endif
        ctx->PSSetShaderResources(16, 2, bs);
        g_bufDraws++;
        ID3D11ShaderResourceView* gs[2] = {nullptr, nullptr}; ID3D11Buffer* gc = nullptr; ctx->PSGetShaderResources(16, 2, gs); ctx->PSGetConstantBuffers(4, 1, &gc);
        const bool bound = gs[0] && gs[0] == g_bufSrv.Get() && gs[1] && gs[1] == g_maskSrv.Get() && gc == g_bufCb.Get(), filled = g_bufFrame == g_frame;
        const bool sameView = !g_bufCulled || (vp && !memcmp(vp, g_bufVp, sizeof g_bufVp));   // a culled fill read by a draw of another view
        for (ID3D11ShaderResourceView* v : gs) if (v) v->Release(); if (gc) gc->Release();
        if (!bound || !filled || !sameView) {
            if (g_bufFail++ == 0) Log("BSPCHECK wakebuf FAIL: sea draw with the wake buffer %s (frame %u)",
                                      !filled ? "not filled this frame" : !bound ? "not bound at t16 / t17 / b4" : "culled for another view", g_frame);
        }
    }
    ctx->PSSetShader(ps, nullptr, 0); g_b.ps = ps;   // the next draw binds its own PS again (g_b.ps differs)
    g_draws++; g_shipsDrawn += n;
    if (g_v.oceanV5WakeLog > 0 && n && g_frame % (uint32_t)g_v.oceanV5WakeLog == 0) {   // ocean_v5_wake_log N (replays): the nearest ship's constants every N frames
        const Prep& p = pick[0]; auto v4 = [](const float* x) { static char b[4][96]; static int k; k = (k + 1) & 3; snprintf(b[k], 96, "%.4g %.4g %.4g %.4g", x[0], x[1], x[2], x[3]); return b[k]; };
        Log("wake const frame %u: a %s | b %s | c %s | d %s", g_frame, v4(p.a), v4(p.b), v4(p.c), v4(p.dd)); Log("wake const frame %u: e %s | f %s | h %s | Hs %.2f", g_frame, v4(p.e), v4(p.f), v4(p.h), Hs);
    }
    if (g_draws <= 2) Log("ship wake: ocean draw %u frame %u: %u of %zu ships, Hs %.2f, nearest %.0f m (L %.0f B %.1f v %.1f m/s, h_bow %.2f, turn radius %.0f), box %.0f..%.0f x %.0f..%.0f",
                          g_draws, g_frame, n, g_ships.size(), Hs, n ? pick[0].d : 0.f, n ? pick[0].b[0] : 0.f, n ? pick[0].b[1] : 0.f, n ? pick[0].b[2] : 0.f,
                          n ? pick[0].c[2] : 0.f, n ? pick[0].dd[1] : 0.f, c.box[0], c.box[2], c.box[1], c.box[3]);
    return true;
}
static void summary() {
    if (g_spRecs || g_v.oceanV5SplashFoam) Log("splash foam: %u records, %u seeds in, %u written in %u foam runs, %u outside the history, %u stale, %u queue full, %u bad, sender dropped %u (no capability / full update)",
                                              g_spRecs, g_spIn, g_spApplied, g_spRuns, g_spOutside, g_spStaleN, g_spFull, g_spBad, g_spSenderDropped);
    if (g_lists || g_v.oceanV5Wake) Log("ship wake: %u lists (%u refused), %u ocean draws with the wake, %.1f ships each, %u foam runs, sea VS patched %u", g_lists, g_bad, g_draws,
                                        g_draws ? g_shipsDrawn / double(g_draws) : 0.0, g_csRuns, g_vsPatched.load());
    if (g_v.oceanV5Wake) Log("ship wake buffer: %u sea draws with the buffer (no per-ship loop), %u fills (%u view-culled, %u full refills for a second view), %u draws not filled / not bound / other view, %u frames whose view failed the eye test, self-test %s (worst %.3g x tol)%s",
                             g_bufDraws, g_bufFills, g_bufCulledFills, g_bufRefills, g_bufFail, g_bufVpBad, g_bufTest == 1 ? "ok" : g_bufTest == 0 ? "FAIL" : "not run", g_bufWorst,
                             g_bufFail || g_bufVpBad || g_bufTest != 1 ? " - BSPCHECK wakebuf FAIL" : "");
}
}   // namespace wakeh
