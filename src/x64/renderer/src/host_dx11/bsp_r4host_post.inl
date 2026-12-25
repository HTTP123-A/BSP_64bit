// bsp_r4host_post.inl - native D3D11 post chain (R7.4b post: bloom / tone map / fog), OWNER: OCEAN-64 session (09/12).
// CHUA THU. Included by bsp_r4host.cpp just before bsp_r4host_r7g.inl (so it sees the whole host: g_v, RT/DS, TEX, g_shaders,
// D3DCompile helpers, Log/WARN_ONCE). DX11 keeps bsp_r4host.cpp / bsp_r4host_r7g.inl; the only calls into this file are:
//   r7post::onPostDraw  - bsp_r4host_r7g.inl r7gh::onD3dDraw, replace branch ([r7] post=2 / --v r7_post=2), for every engine
//                         draw of group G_POST (HDR luminance chain, bloom, blur, hdrfinalpass, ... see r7g_ipc.h kPost) BEFORE
//                         the host's own drawFromOp. Return true = this module drew it (or chose to drop it on purpose);
//                         false = the host draws it from the op as before (unknown keys still fall back to the D3D9 draw).
//   r7post::onFrameEnd  - once per host frame, after Present (bsp_r4host.cpp, before g_frame++).
//   r7post::summary     - at exit and every 100 replay frames (with r7gh::summary).
// Switch: [v] post_native=N (bsp_ultra.ini or --v "post_native=N"), default 0 = this module is never asked (L rule: new flags
// default 0). Rules: if the module cannot draw a pass it returns false (no lost image); it must not change any state the host
// mirrors (RS/SS/TEX/RT/DS/shader binds) without restoring it - call invalidateBinds() after drawing with its own objects.
//
// post_native=8: same, every native pass writes rgb * 0.5 (debug: proves in a replay diff that the native path draws).
// post_native=1 (09/12, OCEAN-64): the eight post materials the game draws every frame (r7g log 09/12: downscale4x4,
// sampleavglum, resampleavglum x2, resampleavglumexp, bloom x2, passtrough, dummy_passtrough, hdrfinalpass) get pixel shaders
// written here in plain SM5 HLSL from the .shfx sources (game shaderfx\postprocess\*.shfx), instead of the R3 asm->HLSL
// translations. The draw itself is the host's: r7gh::drawFromOp sets the op's pass / textures / streams / constants, our exec
// callbacks run the host's prepareDraw (targets, viewport, VS, input layout, samplers, constant ring, blend) and only swap the
// pixel shader before the D3D11 draw. So everything the host decides per draw stays as it is:
//   - [v] tonemap >= 2 (V3 overlay of hdrfinalpass): hdrfinalpass is NOT taken (the host's overlay shader draws it)
//   - [v] aa=1 (V4 FXAA after hdrfinalpass): prepareDraw still sees the game's hdrfinalpass shader -> g_aaPending as before
//   - [v] dof=0: only hdrfinalpass_dof, which this module does not take
//   - V7 render scale: viewport / targets come from prepareDraw
// Constants: same registers as the game (CTAB of shaders.bin): material constants from c77, system constants c0..c76.
// Materials not in the table (brightpassfilter, blur5x5, calculateadaptedlum, fakemotionblur, oldfilm, *_dof, *_wave,
// cleartargets, ...) return false -> the host draws them. Fog is not a post pass in this game (the scene shaders apply it:
// GetFog / cFogParams c35..c38), so there is nothing to take for it here.
namespace r7post {
int g_mode;                       // [v] post_native (0 off)
uint64_t g_asked, g_drawn;

enum Kind : uint8_t { K_NONE, K_DOWN4, K_SAMPLELUM, K_RESAMPLE, K_RESAMPLEEXP, K_BLOOM, K_PASS, K_DUMMYPASS, K_HDRFINAL, K_COUNT };
static const char* kKindName[K_COUNT] = {"-", "downscale4x4", "sampleavglum", "resampleavglum", "resampleavglumexp", "bloom", "passtrough", "dummy_passtrough", "hdrfinalpass"};
static const char* kKindDef[K_COUNT] = {nullptr, "P_DOWN4", "P_SAMPLELUM", "P_RESAMPLE", "P_RESAMPLEEXP", "P_BLOOM", "P_PASS", "P_DUMMYPASS", "P_HDRFINAL"};
ComPtr<ID3D11PixelShader> g_ps[K_COUNT];
bool g_inited, g_initOk;
uint64_t g_kDrawn[K_COUNT], g_kFallback[K_COUNT], g_notTaken, g_opFail, g_execFail;
std::unordered_map<std::string, uint8_t> g_kindOf;   // pixel shader file name -> kind (memo)

// One source, one entry per pass (selected by a define, so passtrough's 3D colour table can sit on t2 without clashing).
static const char* kSrc = R"(
cbuffer cbDX9 : register(b0) { float4 C[256]; };                  // DX9 constant file (c0..c76 system, c77.. material)
cbuffer cbFix : register(b1) { float4 g_fix; float4 g_clip[6]; };  // host: alpha test func/ref (g_fix.x/y)
Texture2D T0 : register(t0); SamplerState S0 : register(s0);
Texture2D T1 : register(t1); SamplerState S1 : register(s1);
#ifdef P_PASS
Texture3D T2 : register(t2); SamplerState S2 : register(s2);       // passtrough: ColorRemap (3D colour table)
#else
Texture2D T2 : register(t2); SamplerState S2 : register(s2);
#endif
struct PIn { float4 pos : SV_Position; float4 t0 : TEXCOORD0; };   // prefix of the host VS output (contract 6.5)
static const float3 LUM = float3(0.2125, 0.7154, 0.0721);
float4 alphaTest(float4 c) {   // same as the translations (post passes normally run with alpha test off)
    float a = c.w, r = g_fix.y; int f = (int)g_fix.x;
    bool p = f == 0 || f == 8 || (f == 2 && a < r) || (f == 3 && a == r) || (f == 4 && a <= r) || (f == 5 && a > r) || (f == 6 && a != r) || (f == 7 && a >= r);
    if (!p) discard;
    return c;
}
float3 hdrUnpack(float3 x) { float3 y = x * (1.0 / 23.0); y *= y; y *= y; return max(y, x * (1.0 / 120.0)); }   // max(pow(x/23,4), x/120)
float hdrUnpack1(float x) { float y = x * (1.0 / 23.0); y *= y; y *= y; return max(y, x * (1.0 / 120.0)); }

float4 main(PIn IN) : SV_Target0 {
    const float2 uv = IN.t0.xy;
    float4 o = 0;
#if defined(P_DOWN4)            // downscale4x4: 4x4 box around the pixel, cInvTextureSize c77.xy
    const float2 t = C[77].xy;
    [unroll] for (int y = 0; y < 4; y++) [unroll] for (int x = 0; x < 4; x++) o += T0.Sample(S0, uv + float2((x - 1.5) * t.x, (y - 1.5) * t.y));
    o *= 1.0 / 16.0;
#elif defined(P_SAMPLELUM)      // sampleavglum: mean log luminance of 9 taps, cSampleOffsets c77..c85
    float s = 0;
    [unroll] for (int i = 0; i < 9; i++) { const float3 v = T0.Sample(S0, uv + C[77 + i].xy).rgb; if (v.x > 0.0 && v.x < 32.0) s += log(max(dot(v, LUM), 0) + 0.01); }
    s *= 1.0 / 9.0; o = float4(s, s, s, 1);
#elif defined(P_RESAMPLE) || defined(P_RESAMPLEEXP)   // resampleavglum(exp): mean of 16 taps (.r), cSampleOffsets c77..c92
    float s = 0;
    [unroll] for (int i = 0; i < 16; i++) s += T0.Sample(S0, uv + C[77 + i].xy).r;
    s *= 1.0 / 16.0;
  #ifdef P_RESAMPLEEXP
    s = exp(s);
  #endif
    o = float4(s, s, s, 1);
#elif defined(P_BLOOM)          // bloom: 15-tap separable gaussian, cSampleOffsets c77..c91, cSampleWeights c92..c106 (cTextureOffset is VS-side)
    [unroll] for (int i = 0; i < 15; i++) o += C[92 + i] * T0.Sample(S0, uv + C[77 + i].xy);
#elif defined(P_PASS)           // passtrough: displaced scene (DisplaceTexture at t0.zw) through the 3D colour table
    const float2 d = T1.Sample(S1, IN.t0.zw).xy;
    o = T2.Sample(S2, T0.Sample(S0, uv + d).xyz);
#elif defined(P_DUMMYPASS)      // dummy_passtrough: copy
    o = T0.Sample(S0, uv);
#elif defined(P_HDRFINAL)       // hdrfinalpass: exp tone map with adapted luminance + bloom
    // cBloomScale c77.x, cBloomSampleOffset c78.xy, cSceneColorSampleOffset c79.xy, cNewHDRParams c80.xy;
    // cElapsedTime[1] = c34.y, cIsOverWave[0] = c75.x (system constants)
    float4 v = T0.Sample(S0, uv + C[79].xy);
    float lum = T2.Sample(S2, float2(0.5, 0.5)).r;
    const bool packed = C[34].y > 0.5 || C[75].x < 0.5;
    if (packed) { v.xyz = hdrUnpack(v.xyz); lum = hdrUnpack1(lum); }
    const float k = C[80].x / max(0.1, 1 + C[80].y * lum);
    v.xyz = 1 - exp(-k * v.xyz);
    const float3 b = T1.Sample(S1, uv + C[78].xy).xyz;
    v.xyz += C[77].x * (packed ? hdrUnpack(b) : b);
    o = v;
#endif
#ifdef P_MUTATE
    o.xyz *= 0.5;   // post_native=8: checks the checker (the replay diff must show the native path)
#endif
    return alphaTest(o);
}
)";

bool init() {
    if (g_inited) return g_initOk;
    g_inited = true; int ok = 0;
    for (int k = 1; k < K_COUNT; k++) {
        const D3D_SHADER_MACRO m[] = {{kKindDef[k], "1"}, {g_mode == 8 ? "P_MUTATE" : "P_NONE", "1"}, {nullptr, nullptr}};
        ComPtr<ID3DBlob> b, err;
        const HRESULT hr = bspCompile(kSrc, strlen(kSrc), (std::string("r7post_") + kKindName[k]).c_str(), m, "main", "ps_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3 | D3DCOMPILE_ENABLE_STRICTNESS, &b, &err);
        if (FAILED(hr)) { Log("r7post: compile %s failed: %s", kKindName[k], err ? (const char*)err->GetBufferPointer() : "?"); continue; }
        if (FAILED(dev->CreatePixelShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, &g_ps[k]))) { Log("r7post: CreatePixelShader %s failed", kKindName[k]); continue; }
        ok++;
    }
    g_initOk = ok > 0;
    Log("r7post: mode %d, native post shaders %d/%d ready (hdrfinalpass %s)", g_mode, ok, K_COUNT - 1, g_v.tonemap >= 2 ? "left to the V3 tonemap overlay" : "native");
    return g_initOk;
}
uint8_t kindOf(const char* ps) {
    auto it = g_kindOf.find(ps); if (it != g_kindOf.end()) return it->second;
    uint8_t k = K_NONE;
    const std::string n = ps;
    for (int i = 1; i < K_COUNT && !k; i++) { const std::string b = kKindName[i]; if (n == b + "0F3.pso" || n == b + "0T3.pso") k = (uint8_t)i; }
    if (k == K_HDRFINAL && g_v.tonemap >= 2) k = K_NONE;   // V3 tonemap overlay owns the final pass
    g_kindOf[n] = k;
    return k;
}

// exec callbacks for r7gh::drawFromOp: the host's own D3D9-draw path with only the pixel shader swapped
ID3D11PixelShader* g_cur; bool g_did;
void swapPS() { ctx->PSSetShader(g_cur, nullptr, 0); g_b.ps = g_cur; }   // memo knows: the next host draw rebinds its own PS
void execNative(uint32_t prim, uint32_t start, uint32_t count) {
    gpuDraw(curPS);
    uint32_t inst; if (!prepareDraw(prim, 0, 0, inst)) return;
    if (audit::frames) audit::rows[audit::view].draw(prim,count);
    swapPS(); ctx->Draw(vertsFor(prim, count), start); g_did = true;
}
void execNativeIdx(const DrawIdxRec& d) {
    Res* ib = res(curIB); if (!ib || !ib->buf) return;
    gpuDraw(curPS);
    uint32_t inst; if (!prepareDraw(d.type, 0, 0, inst)) return;
    bindIB(ib->buf.Get(), ib->ibFmt == D3DFMT_INDEX32 ? DXGI_FORMAT_R32_UINT : DXGI_FORMAT_R16_UINT, 0);
    swapPS();
    if (audit::frames) audit::rows[audit::view].draw(d.type,d.primCount,inst);
    if (inst > 1) ctx->DrawIndexedInstanced(vertsFor(d.type, d.primCount), inst, d.startIndex, d.baseVertex, 0);
    else ctx->DrawIndexed(vertsFor(d.type, d.primCount), d.startIndex, d.baseVertex);
    g_did = true;
}
}  // namespace r7post
namespace r7gh { bool drawFromOp(const r7g::G_Draw& op, const uint8_t* tail, void (*execIdx)(const DrawIdxRec&), void (*exec)(uint32_t, uint32_t, uint32_t)); }
namespace r7post {
bool onPostDraw(const r7g::G_Draw& op, const uint8_t* tail, const char* psName) {
    g_asked++;
    if ((g_mode != 1 && g_mode != 8) || !init()) return false;
    const uint8_t k = kindOf(psName ? psName : "");
    if (!k || !g_ps[k]) { g_notTaken++; return false; }
    g_cur = g_ps[k].Get(); g_did = false;
    if (!r7gh::drawFromOp(op, tail, &execNativeIdx, &execNative)) { g_opFail++; g_kFallback[k]++; return false; }   // keys unknown: host path (same answer)
    if (!g_did) { g_execFail++; g_kFallback[k]++; return false; }   // prepareDraw refused (state restored by drawFromOp): host tries its own way
    g_drawn++; g_kDrawn[k]++;
    return true;
}
void summary();
void onFrameEnd() {   // the replay kills the host at its end (no exit summary): a line every 100 frames there, every 10 s in the game
    static DWORD last; static uint32_t n;
    if (++n % 100 == 0 && (g_benchMode || GetTickCount() - last > 10000)) { last = GetTickCount(); summary(); }
}
void summary() {
    if (!g_mode) return;
    std::string per; for (int k = 1; k < K_COUNT; k++) if (g_kDrawn[k] || g_kFallback[k]) per += std::string(" ") + kKindName[k] + "=" + std::to_string(g_kDrawn[k]) + (g_kFallback[k] ? "/fb" + std::to_string(g_kFallback[k]) : "");
    Log("r7post: mode %d, post draws asked %llu, drawn natively %llu, not taken %llu (other materials), fallback op %llu exec %llu;%s", g_mode, (unsigned long long)g_asked, (unsigned long long)g_drawn,
        (unsigned long long)g_notTaken, (unsigned long long)g_opFail, (unsigned long long)g_execFail, per.c_str());
    // COMP line (MOD/native/COMP_LINE.md, 09/12): not taken = materials left to the host on purpose, not a fallback
    Log("COMP r7.post mode=%s calls=%llu fallback=%llu bad=0", (g_mode == 1 || g_mode == 8) ? "replace" : "off",
        (unsigned long long)g_drawn, (unsigned long long)(g_opFail + g_execFail));
}
}  // namespace r7post

namespace sunpost {
// Every pass shader takes SV_Position first: the shared vertex shader (kBlit) writes it to register 0 and TEXCOORD0 to register 1. Without it the compiler puts uv in
// register 0 and the pass reads pixel positions: no glare at all until 24.12, on both platforms (tools/checks/sun_post.py: signature + picture test with that plant).
static const char* source = R"(
cbuffer cb : register(b0) { float4 rect; float4 params; float4 z; };
Texture2D T : register(t0);
SamplerState S : register(s0);
float4 mask(float4 sv : SV_Position, float2 uv : TEXCOORD0) : SV_Target {
    float3 c = T.SampleLevel(S, uv, 0).rgb;
    if (params.x > 0) {
        float3 a = c / 23;
        c = max(a*a*a*a, c / 120);
    }
    return smoothstep(0.18, 0.95, dot(c, float3(0.3,0.6,0.1)));
}
float4 shafts(float4 sv : SV_Position, float2 uv : TEXCOORD0) : SV_Target {
    float2 d = uv - params.xy;
    float2 r = d * float2(params.z, 1);
    float radius = dot(r,r);
    if (radius >= 0.25) return 0;
    float sum = 0;
    [unroll] for (int i = 0; i < 32; ++i)
        sum += T.SampleLevel(S, uv - d * ((i + 0.5) / 36), 0).r;
    float disc = T.SampleLevel(S, params.xy, 0).r;
    float veil = disc * exp2(-65 * radius) * params.w;
    float rays = sum * (1.0 / 32) * exp2(-18 * radius) * z.x;
    return float4(float3(1,0.86,0.64) * (veil + rays) * saturate(5 - 20 * radius), 0);
}
)";
struct Surface {
    ComPtr<ID3D11RenderTargetView> target;
    ComPtr<ID3D11ShaderResourceView> view;
    bool make(UINT w, UINT h, DXGI_FORMAT format) {
        D3D11_TEXTURE2D_DESC d{w,h,1,1,format,{1,0},D3D11_USAGE_DEFAULT,
            D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE,0,0};
        ComPtr<ID3D11Texture2D> tex;
        return SUCCEEDED(dev->CreateTexture2D(&d, nullptr, &tex)) &&
               SUCCEEDED(dev->CreateRenderTargetView(tex.Get(), nullptr, &target)) &&
               SUCCEEDED(dev->CreateShaderResourceView(tex.Get(), nullptr, &view));
    }
};
static Surface mask, light;
static ComPtr<ID3D11PixelShader> maskPS, shaftsPS;
static ComPtr<ID3D11BlendState> add;
static UINT width, height;
static bool compile(const char* entry, ComPtr<ID3D11PixelShader>& shader) {
    ComPtr<ID3DBlob> code, error;
    if (FAILED(bspCompile(source, strlen(source), "sun", nullptr, entry, "ps_5_0",
                          D3DCOMPILE_OPTIMIZATION_LEVEL3, &code, &error))) {
        Log("sun %s: %s", entry, error ? (const char*)error->GetBufferPointer() : "compile failed");
        return false;
    }
    return SUCCEEDED(dev->CreatePixelShader(code->GetBufferPointer(), code->GetBufferSize(), nullptr, &shader));
}
static bool ready(UINT w, UINT h) {
    static bool failed; if (failed) return false;   // lxcache: said once (L20.11: 23400 lines, one a frame)
    if ((!maskPS && !compile("mask", maskPS)) || (!shaftsPS && !compile("shafts", shaftsPS))) { failed = true; return false; }
    if (!add) {
        D3D11_BLEND_DESC desc{};
        desc.RenderTarget[0] = {TRUE, D3D11_BLEND_ONE, D3D11_BLEND_ONE, D3D11_BLEND_OP_ADD,
            D3D11_BLEND_ZERO, D3D11_BLEND_ONE, D3D11_BLEND_OP_ADD, 7};
        if (FAILED(dev->CreateBlendState(&desc, &add))) return false;
    }
    if (width != w || height != h) {
        width = height = 0;
        if (!mask.make(w,h,DXGI_FORMAT_R8_UNORM) || !light.make(w,h,DXGI_FORMAT_R8G8B8A8_UNORM)) return false;
        width = w;
        height = h;
    }
    return true;
}
static void draw() {
    pending = false;
    auto* scene = g_b.srv[0];
    auto* dst = rtvOf(RT[0], g_tm.srgb != 0);
    // The size in D3D11 pixels: g_tm has the game's own, larger under a render scale (FSR 2, DLSS, scale=). With that the light was drawn 1 / scale too large and too
    // far out, and cut at the wrong place (24.12, RTX 3080: 1280 inside 1920). Judge: tools/visuals/sun_judge.py (place, straight step).
    const UINT w = (UINT)lroundf(g_tm.w * g_vsx), h = (UINT)lroundf(g_tm.h * g_vsy);
    if (!scene || !dst || !w || !h) return;
    if (!ready((w+3)/4, (h+3)/4)) { WARN_ONCE("sunpost", "Sun post resources unavailable"); return; }
    const float uv[] = {0,0,1,1};
    const float packed[] = {PSC[34][1] > 0.5f || PSC[75][0] < 0.5f ? 1.f : 0.f,0,0,0};
    const float params[] = {u,v,float(w)/h,fade * g_v.sunGlare * 0.0016f};
    D3D11_VIEWPORT vp{0,0,float(width),float(height),0,1};
    D3D11_RECT sc{0,0,(LONG)w,(LONG)h};   // rsBlit scissors: the game's scissor of the moment must not crop the passes
    ctx->RSSetScissorRects(1, &sc);
    ctx->RSSetViewports(1, &vp);
    ctx->OMSetDepthStencilState(dsOff.Get(), 0);
    ctx->OMSetBlendState(bsOff.Get(), nullptr, ~0u);
    ctx->OMSetRenderTargets(1, mask.target.GetAddressOf(), nullptr);
    fsQuad(maskPS.Get(), scene, sampLinear.Get(), uv, packed, 0);
    ctx->OMSetRenderTargets(1, light.target.GetAddressOf(), nullptr);
    fsQuad(shaftsPS.Get(), mask.view.Get(), sampLinear.Get(), uv, params, fade * g_v.sunRays * 0.00055f);
    // Limit the additive blend to the support of the radial kernel.
    float left = floorf(std::max(0.f, u*w - 0.5f*h));
    float right = ceilf(std::min(float(w), u*w + 0.5f*h));
    vp = {left,0,right-left,float(h),0,1};
    const float crop[] = {left/w,0,(right-left)/w,1};
    ctx->RSSetViewports(1, &vp);
    ctx->OMSetRenderTargets(1, &dst, nullptr);
    ctx->OMSetBlendState(add.Get(), nullptr, ~0u);
    fsQuad(blitPS.Get(), light.view.Get(), sampLinear.Get(), crop, params, 0);
    invalidateBinds();
}
} // namespace sunpost
