// thin_aa.inl (thinaa 22/12) - thin details that vanish or crawl at distance and at grazing angles: rigging, railings, antennas,
// mast edges, ropes. Included by bsp_r4host.cpp before prepareDraw. Keys in parseV ([v] / [render]): thin, thin_wire, thin_alpha,
// thin_spec, thin_mode, thin_world, thin_debug.
//
// What the game draws: wires, railings and antenna rods of ships are GEOMETRY (thin boxes / quads in the ship meshes, drawn by the
// ship / gun / airplane shaders; ropes are camera-facing ribbons of the rope shaders). Seen from far they get thinner than a pixel:
// the rasteriser then hits a pixel centre (or an MSAA sample) only now and then -> dashed lines that crawl when the camera moves.
//
// 1. Wires (thin_wire, Medium+): a geometry shader on the scene pass of those shader families. The VS (host patch) also writes its
//    world position into t7 (no game VS uses t7). Per triangle the GS tests the WORLD shape: thickness (altitude onto the longest
//    edge) under thin_world cm and length over 6x the thickness = a thin part (hull and deck triangles seen edge-on are not, they
//    are wide in the world). Such a triangle narrower than thin_wire/10 px on screen is widened to that width around its own middle
//    line, and carries its true coverage c = width / widened width in t7.x. The ship PS (host patch) turns c into:
//      MSAA target            -> not widened (shimmer 25.12: the samples already smooth thin parts; widened + masked, a lattice mast jumped twice as much from 0.6 km,
//                                10.7 against 4.3 % of its pixels at 0.9 km). thin_mode 1 (test only): SV_Coverage with c x samples samples, dithered, at least 1
//    c is the true coverage x thin_weight% (default 150: wires a bit stronger than their physical share, as artists draw them)
//      thin_mode 2 (test only) -> stochastic: drawn when a per-frame noise < max(c, 0.25), for a temporal upscaler's history to average (it left grain)
//      no MSAA                -> opaque, at least 1 px (no gaps, no crawl; slightly heavier lines) (thin_mode 3); under 0.3 px left as is
//    Overlapping triangles of one wire use the same mask at a pixel (the mask depends on the pixel only), so a wire is not counted twice.
// 2. Alpha-tested parts (thin_alpha, Low+): mip levels average the alpha down, the test then removes railings / nets at distance.
//    The PS scales the tested alpha by 1 + mip level x thin_alpha% (the "mip scale" of alpha-to-coverage practice, I. Castano 2010 /
//    B. Golus 2017), only the value the clip() tests - the colour and the written alpha stay.
// 3. Specular aliasing (thin_spec, Low+): the ship gloss lobe (shaders_sm5 ship / shipvcindexed: pw_) gets geometric specular AA
//    (Kaplanyan 2016 / Tokuyoshi 2019): roughness^2 += min(0.5 x |ddx n|^2 + |ddy n|^2, 0.18) -> sparkling edges of curved plates calm down.
// 4. Texture filtering: already done by V1 (aniso=16 on the world / ocean / sky / reflect / underwater samplers, the shipped OPT).
//
// Capability probe (once, thin::init): geometry shader compiled + created on this device (D3D 10+, Vulkan geometryShader under DXVK).
// No GS -> wires off (one log line), the rest still works. A patched shader that does not compile -> that shader stays as before (logged).
#include "hull_decal_vs.h"   // hulldecal::drawClass / addPlace: the same variant hands the hull marks their place (t8)
namespace thin {
static bool g_gsOk; static ComPtr<ID3D11GeometryShader> g_gs; static ComPtr<ID3D11Buffer> g_cb;
static bool g_gsBound; static float g_cbLast[16]; static bool g_cbValid;
static uint64_t g_drawsGs, g_drawsPs; static std::atomic<uint64_t> g_psPatched, g_vsPatched, g_psFailed, g_vsFailed, g_alphaClips, g_specPatched;   // atomic: patchPs / vsFor run on the shader threads
static int g_modeUsed[4];

static const char* kCb =
    "cbuffer cbThin : register(b7) { float4 tA; float4 tB; float4 tP; float4 tQ; };\n"
    // tA: x, y = half viewport (px), z = min width (px), w = thickest thin part (world units)
    // tB: x = min length / thickness, y = debug, z = thinnest true width widened (px), w = weight (coverage gain)
    // tP: x = mode (1 MSAA mask, 2 stochastic, 3 opaque), y = samples, z = frame, w = debug
    // tQ: x = alpha mip scale, y = specular AA kernel, z = specular AA clamp, w = 0
    ;
static const char* kGs =
    "struct DX9VO { float4 pos : SV_Position; float4 t0 : TEXCOORD0; float4 t1 : TEXCOORD1; float4 t2 : TEXCOORD2; float4 t3 : TEXCOORD3; float4 t4 : TEXCOORD4; float4 t5 : TEXCOORD5; float4 t6 : TEXCOORD6; float4 t7 : TEXCOORD7; float4 t8 : COLOR0; float4 cd0 : SV_ClipDistance0; float2 cd1 : SV_ClipDistance1; };\n"
    "[maxvertexcount(3)]\n"
    "void main(triangle DX9VO v[3], inout TriangleStream<DX9VO> os) {\n"
    "    DX9VO o0 = v[0], o1 = v[1], o2 = v[2];\n"
    "    float c = 1.0, mark = 0.0;\n"
    "    float3 e0 = v[1].t7.xyz - v[0].t7.xyz, e1 = v[2].t7.xyz - v[1].t7.xyz, e2 = v[0].t7.xyz - v[2].t7.xyz;\n"
    "    float L = sqrt(max(dot(e0, e0), max(dot(e1, e1), dot(e2, e2))));\n"
    "    float h = length(cross(e0, e2)) / max(L, 1e-6);\n"                                 // world thickness (altitude onto the longest edge)
    "    if (h < tA.w && L > tB.x * h && min(v[0].pos.w, min(v[1].pos.w, v[2].pos.w)) > 1e-4) {\n"
    "        float2 s0 = v[0].pos.xy / v[0].pos.w * tA.xy, s1 = v[1].pos.xy / v[1].pos.w * tA.xy, s2 = v[2].pos.xy / v[2].pos.w * tA.xy;\n"
    "        float2 d0 = s1 - s0, d1 = s2 - s1, d2 = s0 - s2; float q0 = dot(d0, d0), q1 = dot(d1, d1), q2 = dot(d2, d2);\n"
    "        int k = 2; float2 d = d0, sa = s0, sk = s2;\n"                                  // longest screen edge a-b, opposite vertex k
    "        if (q1 >= q0 && q1 >= q2) { k = 0; d = d1; sa = s1; sk = s0; } else if (q2 >= q0 && q2 >= q1) { k = 1; d = d2; sa = s2; sk = s1; }\n"
    "        float Ls = length(d);\n"
    "        if (Ls > 1e-3) {\n"
    "            float2 n = float2(-d.y, d.x) / Ls; float hs = dot(sk - sa, n); float sg = hs < 0.0 ? -1.0 : 1.0; hs = abs(hs);\n"
    "            if (hs < tA.z && hs >= tB.z) {\n"
    "                float2 m = n * (sg * 0.5 * (tA.z - hs)) / tA.xy; c = min(1.0, hs / tA.z * tB.w); mark = 1.0;\n"   // NDC offset per unit of w
    "                float3 sgn = k == 0 ? float3(1, -1, -1) : k == 1 ? float3(-1, 1, -1) : float3(-1, -1, 1);\n"
    "                o0.pos.xy += sgn.x * m * o0.pos.w; o1.pos.xy += sgn.y * m * o1.pos.w; o2.pos.xy += sgn.z * m * o2.pos.w;\n"
    "            }\n"
    "        }\n"
    "    }\n"
    "    float4 t = float4(c, mark * tB.y, 0, 1);\n"
    "    o0.t7 = t; o1.t7 = t; o2.t7 = t; os.Append(o0); os.Append(o1); os.Append(o2);\n"
    "}\n";
// PS helpers: coverage of a widened wire, alpha mip scale, specular AA
static const char* kPsFn =
    "uint thinCoverage(float c, float2 px) {\n"
    "    float2 q = px + (tP.x == 2.0 ? tP.z * 5.588238 : 0.0);\n"
    "    float ign = frac(52.9829189 * frac(dot(q, float2(0.06711056, 0.00583715))));\n"   // interleaved gradient noise (Jimenez 2014)
    "    if (tP.x == 1.0) { uint n = (uint)clamp(floor(c * tP.y + ign), 1.0, tP.y); return n >= 32u ? 0xFFFFFFFFu : (1u << n) - 1u; }\n"
    "    if (tP.x == 2.0) return ign < max(c, 0.25) ? 0xFFFFFFFFu : 0u;\n"
    "    return 0xFFFFFFFFu;\n"
    "}\n"
    "float thinAlphaMip(Texture2D t, SamplerState s, float2 uv) { return 1.0 + max(0.0, t.CalculateLevelOfDetail(s, uv)) * tQ.x; }\n"
    "float thinSpecAA(float pw, float3 n) {\n"
    "    float3 du = ddx(n), dv = ddy(n); float a2 = 2.0 / (pw + 2.0);\n"
    "    a2 = saturate(a2 + min(tQ.y * (dot(du, du) + dot(dv, dv)), tQ.z));\n"
    "    return max(2.0 / max(a2, 1e-4) - 2.0, 1.0);\n"
    "}\n";

static bool famWire(const std::string& n) {   // shader families whose thin geometry is widened (VS + PS of the same family)
    static const char* k[] = {"ship", "gun", "airplane", "rope"};
    for (const char* p : k) if (n.rfind(p, 0) == 0) {
        size_t d = n.find_first_of("0123456789"); if (d == std::string::npos || d < 3) return false;
        return n.compare(d - 3, 3, "sha") != 0;   // *sha = shadow-map casters
    }
    return false;
}
static bool famAlpha(const std::string& n) {   // alpha-tested families whose clip() alpha gets the mip scale (not plants, not particles)
    static const char* k[] = {"ship", "gun", "airplane", "rope", "flag", "rotoralpha", "alphatest", "texturedvcalphatest"};
    for (const char* p : k) if (n.rfind(p, 0) == 0) return true;
    return false;
}
static uint8_t passOf(const std::string& name) { auto it = g_passByName.find(name); return it == g_passByName.end() ? (uint8_t)P_WORLD : it->second; }

static ComPtr<ID3DBlob> compileKept(const std::string& src, const char* target, const std::string& name) {   // patched text -> blob, kept by its text
    return compileByText("cso_thin", name, src, target, name + "|thin");
}
static void insertBeforeMain(std::string& s, const char* mainSig, const std::string& text) { const size_t m = s.find(mainSig); if (m != std::string::npos) s.insert(m, text); }

// alpha mip scale on "rN.xyzw = rK.wwww + defX.c; clip((rN.xyzw).xyz);" when rK.w came straight from a texture sample
static int patchAlphaClips(std::string& s) {
    static const std::regex reDef(R"(^(\s*)(r\d+)\.xyzw = (r\d+)\.wwww \+ (def\d+\.[xyzw]{4});\s*$)"), reSample(R"(^\s*(r\d+)\.xyzw = (T\d+)\.Sample\((S\d+), (.+)\.xy\);\s*$)");
    std::vector<std::string> L; { size_t a = 0; while (a <= s.size()) { size_t e = s.find('\n', a); if (e == std::string::npos) e = s.size(); L.push_back(s.substr(a, e - a)); a = e + 1; } }
    int n = 0;
    for (size_t i = 0; i < L.size(); i++) {
        std::smatch mc; static const std::regex reClip(R"(^\s*clip\(\((r\d+)\.xyzw\)\.xyz\);)");
        if (!std::regex_search(L[i], mc, reClip)) continue;
        const std::string rn = mc[1];
        for (size_t j = i; j-- > 0 && j + 6 > i;) {
            std::smatch md; std::string lj = L[j]; if (!lj.empty() && lj.back() == '\r') lj.pop_back();
            if (!std::regex_match(lj, md, reDef) || md[2] != rn) continue;
            const std::string rk = md[3];
            for (size_t k = j; k-- > 0;) {   // the last write of rk.w before j must be the sample
                std::string lk = L[k]; if (!lk.empty() && lk.back() == '\r') lk.pop_back();
                const size_t at = lk.find(rk + "."); if (at == std::string::npos || lk.find_first_not_of(" \t") != at) continue;
                const size_t eq = lk.find(" = ", at); if (eq == std::string::npos) continue;
                const std::string mask = lk.substr(at + rk.size() + 1, eq - at - rk.size() - 1); if (mask.find('w') == std::string::npos) continue;
                std::smatch ms; if (std::regex_match(lk, ms, reSample) && ms[1] == rk) {
                    const std::string tex = ms[2], smp = ms[3], uv = ms[4];
                    L[j] = std::string(md[1]) + rn + ".xyzw = " + rk + ".wwww * thinAlphaMip(" + tex + ", " + smp + ", " + uv + ".xy) + " + std::string(md[4]) + ";   // thinaa alpha mip scale" + (L[j].back() == '\r' ? "\r" : "");
                    n++;
                }
                break;
            }
            break;
        }
    }
    if (n) { s.clear(); for (size_t i = 0; i < L.size(); i++) { s += L[i]; if (i + 1 < L.size()) s += '\n'; } }
    return n;
}

// PS (makeShader): coverage of widened wires + alpha mip scale + specular AA. Not for overlay / V5 shaders.
static bool patchPs(Shader& s) {
    if (s.stage != 1 || s.blob || s.v5 || !g_v.thin) return false;
    const uint8_t pass = passOf(s.name);
    // shimmer 25.12: railings and nets (alpha test) are see-through pictures on flat planes, nothing to widen; with the wire step they came out solid black (hospital ship, deck and roof edges)
    const bool wire = g_v.thinWire && g_gsOk && famWire(s.name) && s.name.find("alphatest") == std::string::npos && pass == P_WORLD, alpha = g_v.thinAlpha && famAlpha(s.name) && pass != P_SHADOW,
               spec = g_v.thinSpec && (s.name.rfind("ship", 0) == 0) && pass == P_WORLD;
    if (!wire && !alpha && !spec) return false;
    std::string src = readText(g_analysis / "shaders_sm5" / (s.name + ".hlsl")); if (src.empty()) return false;
    depthPackApply(src, s.name); src = patchAlphaTest(std::move(src));   // same text as compileCached makes (depth pack, V4 sharpened A2C switch)
    int clips = 0; bool sp = false, cov = false;
    if (alpha) clips = patchAlphaClips(src);
    if (spec) {
        static const std::regex reNh(R"(float nh_ = saturate\(dot\(\((r\d+)\.xyzw\)\.xyz, )");
        std::smatch m; const size_t at = src.find("float nh_ = ");
        if (at != std::string::npos && src.find("float pw_ = exp2(") != std::string::npos && std::regex_search(src, m, reNh)) {
            const size_t eol = src.find('\n', at);
            if (eol != std::string::npos) { src.insert(eol + 1, "    pw_ = thinSpecAA(pw_, (" + std::string(m[1]) + ".xyzw).xyz);   // thinaa specular AA\n"); sp = true; }
        }
    }
    if (wire && src.find("IN.t7") == std::string::npos) {
        static const std::string outInit = "PSOUT OUT = (PSOUT)0;", ret = "    return OUT;";
        const size_t ps = src.find("struct PSOUT {"), pe = ps == std::string::npos ? ps : src.find("};", ps), oi = src.find(outInit), rt = src.rfind(ret);
        if (pe != std::string::npos && oi != std::string::npos && rt != std::string::npos && rt > oi && src.find(ret) == rt) {
            src.insert(rt, "    if (IN.t7.w > 0.5) { if (IN.t7.x < 0.999) { uint m_ = thinCoverage(IN.t7.x, IN.pos.xy); if (m_ == 0u) discard; OUT.thinCov = m_; }\n"
                           "                          if (tP.w > 0.5 && IN.t7.y > 0.5) OUT.oC0.xyz = float3(1, 0, 1); }   // thinaa wire coverage\n");
            src.insert(oi + outInit.size(), " OUT.thinCov = 0xFFFFFFFFu;");
            src.insert(pe, " uint thinCov : SV_Coverage; ");
            cov = true;
        }
    }
    if (!clips && !sp && !cov) return false;
    insertBeforeMain(src, "PSOUT main(", std::string(kCb) + kPsFn);
    ComPtr<ID3DBlob> b = compileKept(src, "ps_5_0", s.name);
    if (!b) { ++g_psFailed; WARN_ONCE("thinps" + s.name, "thin: patched %s did not compile: left as it was", s.name.c_str()); return false; }
    s.blob = b; s.top = 256; s.thinCov = cov; s.thinAny = true; ++g_psPatched; g_alphaClips += clips; g_specPatched += sp;
    if (g_psPatched <= 40) Log("thin: %s patched (%s%s%s)", s.name.c_str(), cov ? "wire coverage " : "", clips ? "alpha mip scale " : "", sp ? "specular AA" : "");
    return true;
}

// VS variant of a wire family with t7 = world position, and of every ship colour shader with t8 = place from the camera and bone (hull marks,
// hull_decal_vs.h); same integer-input variant as the layout's VS (vsVariant)
static std::unordered_set<ID3D11VertexShader*> g_placeVs; static std::atomic<uint32_t> g_placeFailed;   // g_placeVs: the renderer's thread only (hh::adopt)
static ID3D11VertexShader* vsFor(Shader& vs, const Layout& L) {
    if (vs.thinVsOk == 2) return nullptr;
    if (!vs.thinVsOk) vs.thinVsOk = famWire(vs.name) ? 1 : hulldecal::drawClass(vs.name) ? 3 : 2;   // 3: only the place, no wire GS
    if (vs.thinVsOk == 2) return nullptr;
    auto it = vs.thinVs.find(L.ikey); if (it != vs.thinVs.end()) return it->second.Get();
    hh::Making _mk("thin:" + vs.name); ComPtr<ID3D11VertexShader> out; const bool wire = vs.thinVsOk == 1; const int marks = hulldecal::drawClass(vs.name);
    std::string src = vsText(vs.name + ".hlsl");
    for (auto& t : L.ints) { std::regex re("float4 (v\\d+) : " + t.first + ";"); src = std::regex_replace(src, re, std::string(t.second) + " $1 : " + t.first + ";"); }
    static const std::regex reW(R"(= dot\((r\d+)\.xyzw, C\[15\]\.xyzw\);)");
    std::smatch m; const size_t ret = src.rfind("    return OUT;");
    if (std::regex_search(src, m, reW) && ret != std::string::npos && src.find("OUT.t7") == std::string::npos) {
        if (wire) {
            const size_t eol = src.find('\n', m.position(0)), top = src.find("DX9VO OUT = (DX9VO)0;");
            src.insert(ret, "    OUT.t7 = float4(thinW_.xyz, 0);   // thinaa: world position for the wire GS\n");
            src.insert(eol + 1, "    thinW_ = " + std::string(m[1]) + ";\n");
            if (top != std::string::npos && top < eol) src.insert(top + 21, " float4 thinW_ = 0;");
        }
        const bool place = marks && hulldecal::addPlace(src, marks);
        if (marks && !place) { ++g_placeFailed; WARN_ONCE("hdvs" + vs.name, "hull decals: VS %s has no place for the marks: none on its draws", vs.name.c_str()); }
        ComPtr<ID3DBlob> b = wire || place ? compileKept(src, "vs_5_0", vs.name + (L.ikey.empty() ? "" : "_i" + std::to_string(fnv(L.ikey.data(), L.ikey.size()) & 0xFFFF))) : nullptr;
        if (b && !dev) return nullptr;   // no device: shader_sweep.inl only wants the request
        if (b && SUCCEEDED(dev->CreateVertexShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, &out))) {
            ++g_vsPatched; if (place) { vs.thinPlace.push_back(out.Get()); if (!hh::t_pre) g_placeVs.insert(out.Get()); }
            Log("thin: %s VS writes %s%s%s", vs.name.c_str(), wire ? "its world position (wire GS)" : "", place ? wire ? " and its place for the hull marks" : "its place for the hull marks" : "", L.ikey.empty() ? "" : " (integer inputs)"); }
        else { ++g_vsFailed; if (place) ++g_placeFailed; WARN_ONCE("thinvs" + vs.name, "thin: patched VS %s did not compile / create: no wire widening and no hull marks with it", vs.name.c_str()); out.Reset(); }
    } else { if (marks) ++g_placeFailed; WARN_ONCE("thinvsx" + vs.name, "thin: VS %s has no world position line: no wire widening and no hull marks with it", vs.name.c_str()); }
    vs.thinVs[L.ikey] = out; return out.Get();
}
static bool givesPlace(ID3D11VertexShader* bound) {   // does the bound VS hand the hull marks their place
    static ID3D11VertexShader* mVs; static size_t mN; static bool mOk;
    if (bound != mVs || mN != g_placeVs.size()) { mVs = bound; mN = g_placeVs.size(); mOk = g_placeVs.count(bound) != 0; }
    return mOk;
}

static int modeNow() {   // 1 MSAA mask, 2 stochastic, 3 opaque
    if (g_v.thinMode) return g_v.thinMode == 1 && g_rtSamples < 2 ? 3 : g_v.thinMode;
    if (g_rtSamples > 1) return 1;
    return 3;   // shimmer 25.12: under TAA / FSR 2 / DLSS too. The noise of mode 2 (new each frame) stood as grain around the masts whenever the camera turned: ghost 7.1 -> 5.2 %
}
static void writeCb(float vpw, float vph) {
    const int mode = modeNow();
    const float c[16] = {vpw * 0.5f, vph * 0.5f, g_v.thinWire / 10.f, g_v.thinWorld / 100.f,
                         6.f, g_v.thinDebug ? 1.f : 0.f, mode == 3 ? 0.3f : 0.f, g_v.thinWeight / 100.f,
                         (float)mode, (float)std::max(1u, g_rtSamples), mode == 2 ? (float)(g_frame & 1023) : 0.f, g_v.thinDebug ? 1.f : 0.f,
                         g_v.thinAlpha / 100.f, 0.5f, 0.18f, 0.f};
    if (g_cbValid && !memcmp(c, g_cbLast, sizeof c)) return;
    D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(g_cb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) return;
    memcpy(ms.pData, c, sizeof c); ctx->Unmap(g_cb.Get(), 0); memcpy(g_cbLast, c, sizeof c); g_cbValid = true; g_modeUsed[mode]++;
}
// prepareDraw, after the targets / viewport: returns the VS to bind (the world-position variant when the wire GS runs)
static ID3D11VertexShader* onDraw(Shader& vs, Shader& ps, const Layout& L, const D3D11_VIEWPORT& vp, bool all) {
    ID3D11VertexShader* out = L.vs; bool gs = false;
    if (ps.thinAny && g_gsOk && vp.Width * 2 >= (float)g_bbW * g_rscale * 0.99f) {   // scene-size viewport (not the reflection / small targets)
        if (ID3D11VertexShader* t = vsFor(vs, L)) { out = t; gs = ps.thinCov && vs.thinVsOk == 1 && (g_v.thinMode || g_rtSamples < 2); }   // the VS variant always (the hull marks need its t8), the widening only without MSAA
    }
    if (ps.thinAny) {   // any patched PS reads cbThin
        writeCb(vp.Width, vp.Height);
        static ID3D11Buffer* boundPs; if (all || boundPs != g_cb.Get()) { ctx->PSSetConstantBuffers(7, 1, g_cb.GetAddressOf()); boundPs = g_cb.Get(); }
    }
    if (gs != g_gsBound || all) { ctx->GSSetShader(gs ? g_gs.Get() : nullptr, nullptr, 0); if (gs) ctx->GSSetConstantBuffers(7, 1, g_cb.GetAddressOf()); g_gsBound = gs; }
    if (gs) ++g_drawsGs; else if (ps.thinCov) ++g_drawsPs;
    return out;
}
static void unbindGs() { if (g_gsBound) { ctx->GSSetShader(nullptr, nullptr, 0); g_gsBound = false; } }   // the host's own draws (fsQuad)

static void init() {
    g_gsOk = false; if (!g_v.thin) { Log("thin: off"); return; }
    { D3D11_BUFFER_DESC d{64, D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0}; dev->CreateBuffer(&d, nullptr, &g_cb); }
    if (g_v.thinWire) {   // capability probe: a geometry shader on this device (compiled here: also proves the compiler of the platform takes it)
        const std::string src = std::string(kCb) + kGs; ComPtr<ID3DBlob> b, e; const D3D_FEATURE_LEVEL fl = dev->GetFeatureLevel();
        const bool built = fl >= D3D_FEATURE_LEVEL_10_1 && SUCCEEDED(bspCompile(src.data(), src.size(), "thin_gs", nullptr, "main", "gs_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3, &b, &e));
        g_gsOk = built && SUCCEEDED(dev->CreateGeometryShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, &g_gs));
        if (!g_gsOk) Log("thin: geometry shader not available (feature level %X%s%s): wires stay as drawn, alpha / specular AA still on", (unsigned)fl, e ? ": " : "", e ? (const char*)e->GetBufferPointer() : "");
    }
    Log("thin: level %d, wires %s (min %.1f px, weight %d%%, parts under %d cm, mode %s), alpha mip scale %d%%, specular AA %d%s", g_v.thin, g_gsOk ? "on" : "off", g_v.thinWire / 10.f, g_v.thinWeight, g_v.thinWorld,
        g_v.thinMode == 0 ? "auto: not under MSAA / opaque" : g_v.thinMode == 1 ? "MSAA mask" : g_v.thinMode == 2 ? "stochastic" : "opaque", g_v.thinAlpha, g_v.thinSpec, g_v.thinDebug ? ", DEBUG magenta" : "");
}
static void summary() {
    if (!g_v.thin) return;
    Log("thin: %llu draws widened by the GS, %llu ship draws without it; PS patched %llu (%llu alpha clips, %llu specular), VS %llu, failed PS %llu VS %llu; modes mask %d stochastic %d opaque %d",
        (unsigned long long)g_drawsGs, (unsigned long long)g_drawsPs, (unsigned long long)g_psPatched, (unsigned long long)g_alphaClips, (unsigned long long)g_specPatched,
        (unsigned long long)g_vsPatched, (unsigned long long)g_psFailed, (unsigned long long)g_vsFailed, g_modeUsed[1], g_modeUsed[2], g_modeUsed[3]);
    Log("BSPCHECK thin level=%d gs=%d gs_draws=%llu ps_patched=%llu vs_patched=%llu failed=%llu", g_v.thin, (int)g_gsOk, (unsigned long long)g_drawsGs, (unsigned long long)g_psPatched, (unsigned long long)g_vsPatched,
        (unsigned long long)(g_psFailed + g_vsFailed));
}
}   // namespace thin
