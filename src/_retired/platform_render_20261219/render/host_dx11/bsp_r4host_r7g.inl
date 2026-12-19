// bsp_r4host_r7g.inl (B2 render passes, 09/12, CHUA THU in game) - included by bsp_r4host.cpp after namespace r7h.
// Engine-level group ops (r7g_ipc.h, DLL r7groups.cpp) for terrain / weather / GUI / post. Modes per group
// ([r7] terrain/weather/gui/post in bsp_ultra.ini, or --v "r7_terrain=N,r7_weather=N,r7_gui=N,r7_post=N"):
//   0 off      the D3D9-level records draw (as before); ops are only counted
//   1 shadow   draw BOTH: the group's draw from the engine op into copies of the bound targets, the D3D9 draw into the real
//              targets; at the end of each run of the group's draws the targets are compared pixel by pixel (r7_every=N:
//              only every N-th frame, the read-back stalls the GPU)
//   2 replace  the group's draw comes from the engine op (host-held shaders / meshes / textures looked up by engine key);
//              the paired D3D9 draw is skipped. A draw whose keys are not known yet falls back to the D3D9 draw.
// The engine keys (pass, texture wrapper, physical vertex / index buffer, logical stream) are bound to the host's objects
// by pairing each op with the D3D9 draw that follows it (the DLL writes the op BEFORE the draw's D3D9 records); later
// pairings check that a key still means the same object / state (counted as differences).
// r7_synth=1 (offline, traces recorded without ops): the host makes the op itself from the D3D9 state, with keys of the
// same kind (pass = shaders + declaration + pass-owned render / sampler states; textures, buffers, streams by id), and then
// runs exactly the same path. That proves the op carries everything a draw needs and that drawing from it leaves the rest
// of the frame untouched; the engine-side keys themselves are checked by the DLL selftest and, later, in the game.
namespace r7gh {
using namespace r7g;
uint8_t g_mode[G_COUNT]; bool g_synth, g_on; uint32_t g_every = 30;
// r7_synth_check=1 (DX11 10/12, coordinator condition (a)): for every D3D9 draw that has a DLL op, synth() builds its own op
// for the same draw into a separate buffer (never fed to onEngine) and every field is compared with the DLL op. Keys (pass,
// texture, stream, index stream) are numbers of different kinds on the two sides (GameAddr32 vs host ids), so for them the
// check is that the DLL key -> synth key mapping stays one-to-one in both directions. Summary: "r7g synth-check: ...".
bool g_synthCheck;
// r7_synth_check=2 (DX11 10/12): also a second .bsptrace with every incoming record, the DLL's GOP_SYS / GOP_DRAW replaced by
// synth's (GF_SYNTH, written right before the D3D9 draw they belong to): native64 tools\gopdump diffs it with the original.
void (*g_scOut)(const void* rec, uint32_t bytes);   // set by the host when the file is open
float g_scOutVs[kSysRegs][4], g_scOutPs[kSysRegs][4]; bool g_scOutSys;
void scWrite(uint16_t op, const uint8_t* p, size_t n) {
    std::vector<uint8_t> rec(AlignUp((uint32_t)(sizeof(Rec) + n)));
    Rec h{op, GF_SYNTH, (uint32_t)rec.size()}; memcpy(rec.data(), &h, sizeof h); memcpy(rec.data() + sizeof h, p, n);
    g_scOut(rec.data(), (uint32_t)rec.size());
}
// synth's op for this draw as r7_synth would emit it: GOP_SYS when c0..c76 changed, then GOP_DRAW with synth's own group
void scWriteOp(uint8_t group, std::vector<uint8_t>& draw) {
    if (!g_scOut) return;
    if (!g_scOutSys || memcmp(g_scOutVs, VSC, sizeof g_scOutVs) || memcmp(g_scOutPs, PSC, sizeof g_scOutPs)) {
        memcpy(g_scOutVs, VSC, sizeof g_scOutVs); memcpy(g_scOutPs, PSC, sizeof g_scOutPs); g_scOutSys = true;
        std::vector<uint8_t> b(sizeof(G_Sys) + 2 * kSysRegs * 16); G_Sys h{0, kSysRegs}; memcpy(b.data(), &h, sizeof h);
        memcpy(b.data() + sizeof h, VSC, kSysRegs * 16); memcpy(b.data() + sizeof h + kSysRegs * 16, PSC, kSysRegs * 16); scWrite(GOP_SYS, b.data(), b.size());
    }
    ((G_Draw*)draw.data())->group = group; scWrite(GOP_DRAW, draw.data(), draw.size());
}
enum { SC_NOOP, SC_GROUP, SC_GUIMAP, SC_PRIM, SC_INDEXED, SC_ARGS, SC_STENCIL, SC_PASS, SC_TEXSLOTS, SC_TEXKEY, SC_STREAMS, SC_STREAMKEY, SC_OFFSET,
       SC_IBKEY, SC_VSCOUNT, SC_PSCOUNT, SC_VSCONST, SC_PSCONST, SC_SYSVS, SC_SYSPS, SC_EXTRA, SC_TAIL, SC_THEAD, SC_TDECL, SC_TSS, SC_TRS, SC_N };
const char* const kScName[SC_N] = {"synth-no-op", "group", "group-gui-map", "prim", "indexed", "draw-args", "stencilref", "pass-key", "tex-slots", "tex-key", "stream-slots",
    "stream-key", "stream-offset", "ib-key", "vs-count", "ps-count", "vs-const", "ps-const", "sys-vs", "sys-ps", "synth-extra-op", "tail-presence", "tail-head", "tail-decl", "tail-ss", "tail-rs"};
uint64_t g_scDraws, g_scEqual, g_scField[SC_N]; uint32_t g_scLogged;
// L 10/12 (DX11: explain every differing field from code before any fix): who differs, per shader / slot (synth check only)
std::map<std::string, uint64_t> g_scWhy;   // "<field> <detail>" -> draws
uint64_t g_scPassSplit, g_scPassMerge;   // pass-key differences by kind (see synthCheck)
uint64_t g_scStrDll[4], g_scStrSyn[4], g_scStrSynDecl[4];   // stream slot only in the DLL op / only in synth / synth-only slot the decl reads
std::string scName(uint32_t id) { auto it = g_shaders.find(id); return it != g_shaders.end() ? it->second.name : std::string("?"); }
void scWhy(const char* f, const std::string& d) { if (g_scWhy.size() < 4000) g_scWhy[std::string(f) + " " + d]++; }
bool scDeclReads(uint32_t slot) {   // the bound declaration (or FVF = stream 0) has an element on this stream
    if (!curDecl) return slot == 0 && curFVF != 0;
    auto dc = g_decls.find(curDecl); if (dc == g_decls.end()) return false;
    for (const auto& e : dc->second) { if (e.Stream == 0xFF) break; if (e.Stream == slot) return true; }
    return false;
}
std::unordered_map<uint64_t, uint32_t> g_scFwd[4], g_scBack[4];   // per key kind (pass, tex, stream, ib): DLL -> synth, synth -> DLL
std::vector<uint8_t> g_scBuf;
int g_mutate;   // debug (checks the checker): 1 = PS material constants of the op zeroed, 2 = texture slot 0 of the op unbound; diagnostics: 3 = shadow runs without the op draw, 4 = shadow without the pixel compare
std::unordered_map<std::string, uint8_t> g_groupOfShader;   // shader file -> group (report.csv material -> GroupOfMaterial)
std::unordered_map<std::string, std::string> g_matOfShader;  // shader file -> material
struct PassInfo { uint32_t vs, ps, decl, fvf; uint32_t rs[256]; uint32_t ss[20][16]; uint32_t freq[16]; };
std::unordered_map<uint32_t, PassInfo> g_pass;
std::unordered_map<uint32_t, uint32_t> g_tex, g_vb, g_ib, g_stride;
std::unordered_map<uint32_t, std::string> g_eff;
float g_sysVs[kSysRegs][4], g_sysPs[kSysRegs][4]; bool g_haveSys;
std::vector<uint8_t> g_pend; bool g_have; uint32_t g_pendFrame;   // an op pairs only inside the frame it arrived in
struct GStat { uint64_t ops, paired, unpaired, groupDiff, passDiff, texDiff, vbDiff, offDiff, constDiff, drawDiff, replaced, fallback, shadowDraws, runs, runsCmp, runsDiff, targets, pixDiff, pixTotal; double maxDiff;
               uint64_t sumTex, texRt, texVs, sumVs, sumPs, sumStreams, streamOff, indexed; } g_st[G_COUNT];   // + what one draw of the group carries
std::set<uint32_t> g_passesOf[G_COUNT], g_texOf[G_COUNT]; std::map<std::string, uint64_t> g_matsOf[G_COUNT];
uint64_t g_sys, g_effects, g_synthOps; DWORD g_lastLog;
int g_classified;   // BSPCHECK shaders_classified (L 10/12, pipeline numeric checks)
uint64_t g_cdVs[G_COUNT][256], g_cdPs[G_COUNT][256];   // diag 09/12: which constant registers differ (op/sys vs the D3D9 draw)
uint32_t g_diffLogs[G_COUNT];
enum { MM_TEX, MM_STREAM, MM_IB, MM_CONST, MM_SHADER, MM_DECL, MM_RS, MM_SS, MM_FREQ, MM_COUNT };   // replace refused (see texUse / refuse)
uint64_t g_mm[G_COUNT][MM_COUNT]; uint32_t g_mmLogs[G_COUNT][MM_COUNT];
uint64_t g_tailOps[G_COUNT], g_tailBad[G_COUNT];
std::map<std::tuple<uint8_t, uint32_t, uint32_t>, uint32_t> g_rep; bool g_recRep;   // replaced draws of this frame (group, pass, ps) for the white-rect guard (bsp_r4host_wrg.inl)
// diag (review 09/12): what the "vb" and "pass-state" differences are made of
uint64_t g_kVb[G_COUNT], g_kStride[G_COUNT], g_kIb[G_COUNT], g_pdShader[G_COUNT], g_pdDecl[G_COUNT], g_pdSampler[G_COUNT], g_pdFreq[G_COUNT], g_pdRs[G_COUNT][256];
// R7 states that belong to the target / command, not to the pass (taken from the current state when drawing from an op)
inline bool rsNotPass(uint32_t s) { return s == D3DRS_STENCILREF || s == D3DRS_CLIPPLANEENABLE || s == D3DRS_SRGBWRITEENABLE; }

void load() {
    // L 10/12: <analysis>\shfx_report.csv (copy in the out\game layer R4_ANALYSIS) first, then the dev tree migrate\shfx\out\report.csv
    std::ifstream f(g_analysis / "shfx_report.csv"); if (!f) f.open(g_analysis.parent_path() / "migrate" / "shfx" / "out" / "report.csv");
    std::string line; int n = 0;
    std::getline(f, line);
    while (std::getline(f, line)) {
        const size_t a = line.find(','), b = line.find(',', a + 1), c = line.find(',', b + 1);
        if (a == std::string::npos || c == std::string::npos) continue;
        g_groupOfShader[line.substr(0, a)] = GroupOfMaterial(line.substr(b + 1, c - b - 1).c_str()); g_matOfShader[line.substr(0, a)] = line.substr(b + 1, c - b - 1); n++;
    }
    if (!n) Log("r7g: migrate/shfx/out/report.csv not found: shaders are classified by their file name");
    g_classified = n; Log("BSPCHECK shaders_classified=%d", n);
    Log("r7g: modes terrain %u weather %u gui %u post %u (0 off 1 shadow 2 replace), synth %d, shadow compare every %u frames; %d shaders classified%s",
        g_mode[1], g_mode[2], g_mode[3], g_mode[4], (int)g_synth, g_every, n, g_mutate ? " - DEBUG MUTATION ON (op path deliberately wrong)" : "");
}
uint8_t groupOfShader(uint32_t id) {
    auto it = g_shaders.find(id); if (it == g_shaders.end()) return G_NONE;
    // without report.csv (test machines) the file name itself starts with the material name ("guidefault0F3.pso")
    if (g_groupOfShader.empty()) return GroupOfMaterial(it->second.name.c_str());
    auto g = g_groupOfShader.find(it->second.name); return g == g_groupOfShader.end() ? G_NONE : g->second;
}
void summary(bool force) {
    if (force && g_synthCheck) {
        std::string f; for (int i = 0; i < SC_N; i++) if (g_scField[i]) { char b[48]; sprintf_s(b, " %s %llu", kScName[i], (unsigned long long)g_scField[i]); f += b; }
        Log("r7g synth-check: %llu draws, %llu equal, %llu differ (fields%s) [draws = DLL ops + synth-extra-op]", (unsigned long long)g_scDraws, (unsigned long long)g_scEqual,
            (unsigned long long)(g_scDraws - g_scEqual), f.empty() ? " none" : f.c_str());
        Log("r7g synth-check pass-key split %llu merge %llu (split: no other draw state possible; merge would be)", (unsigned long long)g_scPassSplit, (unsigned long long)g_scPassMerge);
        for (int s = 0; s < 4; s++) if (g_scStrDll[s] || g_scStrSyn[s])
            Log("r7g synth-check streams: slot %d only in DLL op %llu, only in synth %llu (of these, the declaration reads the slot %llu)", s,
                (unsigned long long)g_scStrDll[s], (unsigned long long)g_scStrSyn[s], (unsigned long long)g_scStrSynDecl[s]);
        std::vector<std::pair<uint64_t, std::string>> w; for (const auto& kv : g_scWhy) w.push_back({kv.second, kv.first});
        std::sort(w.begin(), w.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        for (size_t i = 0; i < w.size() && i < 60; i++) Log("r7g synth-check why: %llu x %s", (unsigned long long)w[i].first, w[i].second.c_str());
    }
    if (!g_on || (!force && GetTickCount() - g_lastLog < 10000)) return;
    g_lastLog = GetTickCount();
    Log("r7g: %llu effects named, %llu system-constant blocks, %llu synthetic ops; keys: %zu passes, %zu textures, %zu VBs, %zu IBs, %zu streams", g_effects, g_sys, g_synthOps, g_pass.size(), g_tex.size(), g_vb.size(), g_ib.size(), g_stride.size());
    {   // MOD/native/COMP_LINE.md (host log): calls = drawn from ops (replace) or into the copies (shadow), fallback = D3D9 draw
        uint64_t c = 0, f = 0, b = 0; bool rep = false;
        for (int g = 1; g < G_COUNT; g++) { c += g_st[g].replaced + g_st[g].shadowDraws; f += g_st[g].fallback; b += g_st[g].runsDiff; rep |= g_mode[g] == GM_REPLACE; }
        Log("COMP r7.groups.host mode=%s calls=%llu fallback=%llu bad=%llu", rep ? "replace" : "shadow", c, f, b);
    }
    for (int g = 1; g < G_COUNT; g++) { uint64_t t = 0; for (int k = 0; k < MM_COUNT; k++) t += g_mm[g][k]; if (t)
        Log("r7g %-7s op state differs from D3D9 (strict: refused): texture %llu, stream %llu, index buffer %llu, material constants %llu, shader %llu, decl/fvf %llu, render state %llu, sampler %llu, freq %llu", GroupName((uint8_t)g),
            g_mm[g][MM_TEX], g_mm[g][MM_STREAM], g_mm[g][MM_IB], g_mm[g][MM_CONST], g_mm[g][MM_SHADER], g_mm[g][MM_DECL], g_mm[g][MM_RS], g_mm[g][MM_SS], g_mm[g][MM_FREQ]); }
    for (int g = 1; g < G_COUNT; g++) if (g_tailOps[g] + g_tailBad[g]) Log("r7g %-7s pass-state tail (GD_STATE): used %llu, malformed %llu, r7_strict %d", GroupName((uint8_t)g), g_tailOps[g], g_tailBad[g], g_strict);
    for (int g = 1; g < G_COUNT; g++) { const GStat& s = g_st[g]; if (!s.ops) continue;
        Log("r7g %-7s mode %u: ops %llu paired %llu unpaired %llu | differences: group %llu pass-state %llu texture %llu vb %llu offset %llu const %llu draw-args %llu | replaced %llu fallback %llu | shadow draws %llu, runs %llu compared %llu with pixel differences %llu (targets %llu, pixels %llu of %llu differ, max %.4f)",
            GroupName((uint8_t)g), g_mode[g], s.ops, s.paired, s.unpaired, s.groupDiff, s.passDiff, s.texDiff, s.vbDiff, s.offDiff, s.constDiff, s.drawDiff, s.replaced, s.fallback, s.shadowDraws, s.runs, s.runsCmp, s.runsDiff, s.targets, s.pixDiff, s.pixTotal, s.maxDiff);
        if (s.paired) {   // per-draw data of the group (synth: constant counts are the registers set so far, an upper bound of the material range)
            std::vector<std::pair<uint64_t, std::string>> m; for (auto& [k, v] : g_matsOf[g]) m.push_back({v, k}); std::sort(m.rbegin(), m.rend());
            std::string ms; for (size_t i = 0; i < m.size() && i < 8; i++) ms += " " + m[i].second + "=" + std::to_string(m[i].first);
            const double n = (double)s.paired;
            Log("r7g %-7s data/draw: textures %.2f (render targets %.2f, vertex %.2f), VS regs c77+ %.1f, PS regs c77+ %.1f, streams %.2f (offset != 0: %.0f%%), indexed %.0f%%; %zu passes, %zu textures; materials:%s",
                GroupName((uint8_t)g), s.sumTex / n, s.texRt / n, s.texVs / n, s.sumVs / n, s.sumPs / n, s.sumStreams / n, s.sumStreams ? 100.0 * s.streamOff / s.sumStreams : 0.0, 100.0 * s.indexed / n,
                g_passesOf[g].size(), g_texOf[g].size(), ms.c_str());
        }
        for (int k = 0; k < 2; k++) {   // diag: registers that differ most often
            const uint64_t* c = k ? g_cdPs[g] : g_cdVs[g]; std::vector<std::pair<uint64_t, int>> v; for (int r = 0; r < 256; r++) if (c[r]) v.push_back({c[r], r});
            if (v.empty()) continue; std::sort(v.rbegin(), v.rend()); std::string t; for (size_t i = 0; i < v.size() && i < 12; i++) t += " c" + std::to_string(v[i].second) + "=" + std::to_string(v[i].first);
            Log("r7g %-7s const diff %s (%zu regs):%s", GroupName((uint8_t)g), k ? "PS" : "VS", v.size(), t.c_str());
        }
        if (s.vbDiff || s.passDiff) {
            std::vector<std::pair<uint64_t, int>> v; for (int r = 0; r < 256; r++) if (g_pdRs[g][r]) v.push_back({g_pdRs[g][r], r});
            std::sort(v.rbegin(), v.rend()); std::string t; for (size_t i = 0; i < v.size() && i < 8; i++) t += " D3DRS" + std::to_string(v[i].second) + "=" + std::to_string(v[i].first);
            Log("r7g %-7s key diff: vb %llu stride %llu ib %llu | pass: shaders %llu decl/fvf %llu sampler %llu freq %llu, render states:%s", GroupName((uint8_t)g),
                g_kVb[g], g_kStride[g], g_kIb[g], g_pdShader[g], g_pdDecl[g], g_pdSampler[g], g_pdFreq[g], t.empty() ? " none" : t.c_str());
        } }
}

// ---------------------------------------------------------------- shadow targets (copies of the bound targets of a run)
struct Clone { ComPtr<ID3D11Texture2D> tex; D3D11_TEXTURE2D_DESC desc{}; std::map<std::string, ComPtr<ID3D11View>> views; };
std::unordered_map<ID3D11Resource*, Clone> g_clones;
struct Run { bool active = false, tainted = false; uint8_t group = 0; uint32_t rt[4], ds; ComPtr<ID3D11RenderTargetView> rtv[4]; ComPtr<ID3D11DepthStencilView> dsv;
             ComPtr<ID3D11Resource> orig[4]; ID3D11Texture2D* clone[4]; uint32_t draws = 0; std::string mats; } g_run;
Clone* cloneOf(ID3D11Resource* r) {
    ComPtr<ID3D11Texture2D> t; if (FAILED(r->QueryInterface(IID_PPV_ARGS(&t)))) return nullptr;
    D3D11_TEXTURE2D_DESC d; t->GetDesc(&d);
    Clone& c = g_clones[r];
    if (!c.tex || memcmp(&c.desc, &d, sizeof d)) {
        c = Clone(); c.desc = d; D3D11_TEXTURE2D_DESC cd = d; cd.MiscFlags &= ~D3D11_RESOURCE_MISC_GENERATE_MIPS;
        if (FAILED(dev->CreateTexture2D(&cd, nullptr, &c.tex))) { g_clones.erase(r); return nullptr; }
    }
    return &c;
}
template <class V, class Desc> V* viewOn(Clone& c, const Desc& vd, bool depth) {
    std::string k((const char*)&vd, sizeof vd); k += depth ? 'd' : 'r';
    auto it = c.views.find(k); if (it != c.views.end()) return static_cast<V*>(it->second.Get());
    ComPtr<ID3D11View> v;
    if (depth) { ComPtr<ID3D11DepthStencilView> x; dev->CreateDepthStencilView(c.tex.Get(), (const D3D11_DEPTH_STENCIL_VIEW_DESC*)&vd, &x); v = x; }
    else { ComPtr<ID3D11RenderTargetView> x; dev->CreateRenderTargetView(c.tex.Get(), (const D3D11_RENDER_TARGET_VIEW_DESC*)&vd, &x); v = x; }
    c.views[k] = v; return static_cast<V*>(v.Get());
}
bool startRun(uint8_t group) {
    uint32_t W, Hh, bits; bindTargets(W, Hh, bits); invalidateBinds();   // what the D3D9 draw will use (incl. a proxy depth)
    ID3D11RenderTargetView* rtv[4] = {}; ID3D11DepthStencilView* dsv = nullptr;
    ctx->OMGetRenderTargets(4, rtv, &dsv);
    g_run = Run(); g_run.active = true; g_run.group = group; memcpy(g_run.rt, RT, sizeof RT); g_run.ds = DS;
    bool ok = true;
    for (int i = 0; i < 4; i++) {
        g_run.clone[i] = nullptr; g_r7RtvOvr[i] = nullptr;
        if (!rtv[i]) continue;
        g_run.rtv[i].Attach(rtv[i]); rtv[i]->GetResource(&g_run.orig[i]);
        Clone* c = cloneOf(g_run.orig[i].Get()); if (!c) { ok = false; continue; }
        ctx->CopyResource(c->tex.Get(), g_run.orig[i].Get());
        D3D11_RENDER_TARGET_VIEW_DESC vd; rtv[i]->GetDesc(&vd);
        g_r7RtvOvr[i] = viewOn<ID3D11RenderTargetView>(*c, vd, false); g_run.clone[i] = c->tex.Get();
    }
    g_r7DsvOvr = nullptr;
    if (dsv) {
        g_run.dsv.Attach(dsv); ComPtr<ID3D11Resource> o; dsv->GetResource(&o);
        if (Clone* c = cloneOf(o.Get())) { ctx->CopyResource(c->tex.Get(), o.Get()); D3D11_DEPTH_STENCIL_VIEW_DESC vd; dsv->GetDesc(&vd); g_r7DsvOvr = viewOn<ID3D11DepthStencilView>(*c, vd, true); }
        else ok = false;
    }
    g_run.tainted = !ok;
    g_st[group].runs++;
    return ok;
}
// format -> how to compare texels: 0 bytes exact, 1 unorm8 x n, 2 half x n, 3 float x n
struct FmtCmp { uint32_t bpp, kind, n; };
FmtCmp fmtCmp(DXGI_FORMAT f) {
    switch (f) {
    case DXGI_FORMAT_R8G8B8A8_TYPELESS: case DXGI_FORMAT_R8G8B8A8_UNORM: case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB: case DXGI_FORMAT_B8G8R8A8_TYPELESS:
    case DXGI_FORMAT_B8G8R8A8_UNORM: case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB: case DXGI_FORMAT_B8G8R8X8_TYPELESS: case DXGI_FORMAT_B8G8R8X8_UNORM:
    case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB: return {4, 1, 4};
    case DXGI_FORMAT_R16G16B16A16_TYPELESS: case DXGI_FORMAT_R16G16B16A16_FLOAT: return {8, 2, 4};
    case DXGI_FORMAT_R16G16_FLOAT: case DXGI_FORMAT_R16G16_TYPELESS: return {4, 2, 2};
    case DXGI_FORMAT_R16_FLOAT: case DXGI_FORMAT_R16_TYPELESS: return {2, 2, 1};
    case DXGI_FORMAT_R32_FLOAT: case DXGI_FORMAT_R32_TYPELESS: return {4, 3, 1};
    case DXGI_FORMAT_R32G32_FLOAT: case DXGI_FORMAT_R32G32_TYPELESS: return {8, 3, 2};
    case DXGI_FORMAT_R32G32B32A32_FLOAT: case DXGI_FORMAT_R32G32B32A32_TYPELESS: return {16, 3, 4};
    case DXGI_FORMAT_R8_UNORM: case DXGI_FORMAT_A8_UNORM: case DXGI_FORMAT_R8_TYPELESS: return {1, 1, 1};
    case DXGI_FORMAT_R8G8_UNORM: case DXGI_FORMAT_R8G8_TYPELESS: return {2, 1, 2};
    case DXGI_FORMAT_R10G10B10A2_UNORM: case DXGI_FORMAT_R10G10B10A2_TYPELESS: case DXGI_FORMAT_R11G11B10_FLOAT: return {4, 0, 1};
    default: return {0, 0, 0};
    }
}
// copies one subresource of tex (resolving MSAA with fmt) into a CPU-readable staging texture
bool readSub(ID3D11Texture2D* tex, UINT sub, DXGI_FORMAT fmt, std::vector<uint8_t>& out, UINT& w, UINT& h, UINT& rowBytes) {
    D3D11_TEXTURE2D_DESC d; tex->GetDesc(&d);
    const UINT mip = sub % d.MipLevels; w = std::max(1u, d.Width >> mip); h = std::max(1u, d.Height >> mip);
    D3D11_TEXTURE2D_DESC sd{}; sd.Width = w; sd.Height = h; sd.MipLevels = 1; sd.ArraySize = 1; sd.SampleDesc.Count = 1;
    sd.Format = d.SampleDesc.Count > 1 ? fmt : d.Format; sd.Usage = D3D11_USAGE_STAGING; sd.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    ComPtr<ID3D11Texture2D> st; if (FAILED(dev->CreateTexture2D(&sd, nullptr, &st))) return false;
    if (d.SampleDesc.Count > 1) {
        D3D11_TEXTURE2D_DESC rd = sd; rd.Usage = D3D11_USAGE_DEFAULT; rd.CPUAccessFlags = 0;
        ComPtr<ID3D11Texture2D> r; if (FAILED(dev->CreateTexture2D(&rd, nullptr, &r))) return false;
        ctx->ResolveSubresource(r.Get(), 0, tex, sub, fmt); ctx->CopyResource(st.Get(), r.Get());
    } else ctx->CopySubresourceRegion(st.Get(), 0, 0, 0, 0, tex, sub, nullptr);
    D3D11_MAPPED_SUBRESOURCE m; if (FAILED(ctx->Map(st.Get(), 0, D3D11_MAP_READ, 0, &m))) return false;
    const FmtCmp fc = fmtCmp(sd.Format); rowBytes = fc.bpp ? fc.bpp * w : m.RowPitch;
    out.resize((size_t)rowBytes * h);
    for (UINT y = 0; y < h; y++) memcpy(out.data() + (size_t)y * rowBytes, (const uint8_t*)m.pData + (size_t)y * m.RowPitch, rowBytes);
    ctx->Unmap(st.Get(), 0); return true;
}
void compareTarget(GStat& s, ID3D11Texture2D* real, ID3D11Texture2D* copy, UINT sub, DXGI_FORMAT fmt) {
    std::vector<uint8_t> a, b; UINT w, h, rb, w2, h2, rb2;
    if (!readSub(real, sub, fmt, a, w, h, rb) || !readSub(copy, sub, fmt, b, w2, h2, rb2) || a.size() != b.size()) return;
    D3D11_TEXTURE2D_DESC d; real->GetDesc(&d);
    const FmtCmp fc = fmtCmp(d.SampleDesc.Count > 1 ? fmt : d.Format);
    uint64_t diff = 0; double mx = 0; UINT x0 = ~0u, y0 = ~0u, x1 = 0, y1 = 0;
    const UINT bpp = fc.bpp ? fc.bpp : 1;
    for (size_t p = 0; p + bpp <= a.size(); p += bpp) {
        if (!memcmp(&a[p], &b[p], bpp)) continue;
        diff++;
        { const UINT px = (UINT)((p % rb) / bpp), py = (UINT)(p / rb); x0 = std::min(x0, px); y0 = std::min(y0, py); x1 = std::max(x1, px); y1 = std::max(y1, py); }
        for (uint32_t c = 0; c < fc.n; c++) {
            double x = 0, y = 0;
            if (fc.kind == 1) { x = a[p + c] / 255.0; y = b[p + c] / 255.0; }
            else if (fc.kind == 2) { uint16_t u, v; memcpy(&u, &a[p + 2 * c], 2); memcpy(&v, &b[p + 2 * c], 2); x = half2f(u); y = half2f(v); }
            else if (fc.kind == 3) { float u, v; memcpy(&u, &a[p + 4 * c], 4); memcpy(&v, &b[p + 4 * c], 4); x = u; y = v; }
            else { x = 1; y = 0; }
            if (std::isfinite(x) && std::isfinite(y)) mx = std::max(mx, std::fabs(x - y)); else mx = std::max(mx, 1e9);
        }
        if (!fc.n) mx = std::max(mx, 1.0);
    }
    s.targets++; s.pixTotal += a.size() / bpp; s.pixDiff += diff; s.maxDiff = std::max(s.maxDiff, mx);
    if (diff && g_diffLogs[g_run.group]++ < 12)
        Log("r7g %s: shadow run frame %u target %ux%u fmt %u samples %u: %llu of %u pixels differ (max %.4f) box %u,%u-%u,%u; run %u draws:%s",
            GroupName(g_run.group), g_frame, w, h, (unsigned)d.Format, d.SampleDesc.Count, (unsigned long long)diff, w * h, mx, x0, y0, x1, y1, g_run.draws, g_run.mats.c_str());
}
UINT subOf(ID3D11RenderTargetView* v, ID3D11Texture2D* t) {
    D3D11_RENDER_TARGET_VIEW_DESC vd; v->GetDesc(&vd); D3D11_TEXTURE2D_DESC d; t->GetDesc(&d);
    if (vd.ViewDimension == D3D11_RTV_DIMENSION_TEXTURE2D) return vd.Texture2D.MipSlice;
    if (vd.ViewDimension == D3D11_RTV_DIMENSION_TEXTURE2DARRAY) return D3D11CalcSubresource(vd.Texture2DArray.MipSlice, vd.Texture2DArray.FirstArraySlice, d.MipLevels);
    return 0;
}
void endRun() {
    if (!g_run.active) return;
    g_run.active = false;
    GStat& s = g_st[g_run.group];
    if (!g_run.tainted && g_mutate != 4) {
        uint64_t before = s.pixDiff; s.runsCmp++;
        for (int i = 0; i < 4; i++) if (g_run.rtv[i] && g_run.clone[i]) {
            ComPtr<ID3D11Texture2D> t; if (FAILED(g_run.orig[i].As(&t))) continue;
            D3D11_RENDER_TARGET_VIEW_DESC vd; g_run.rtv[i]->GetDesc(&vd);
            compareTarget(s, t.Get(), g_run.clone[i], subOf(g_run.rtv[i].Get(), t.Get()), vd.Format);
        }
        if (s.pixDiff != before) s.runsDiff++;
    }
    g_run = Run(); for (auto& v : g_r7RtvOvr) v = nullptr; g_r7DsvOvr = nullptr;
}

// ---------------------------------------------------------------- draw from an op
struct Saved { uint32_t rs[256], ss[20][16], tex[20], vs, ps, decl, fvf, ib, freq[16]; std::remove_reference_t<decltype(STREAM[0])> st[16]; float vsc[256][4], psc[256][4]; uint32_t vtop, ptop; };
Saved g_save;
// DX11 09/12 (main, B-17 view: large opaque white rectangle under the compass): replace a D3D9 draw only when the op
// resolves to exactly the resources that draw has bound - every texture slot its shaders sample, the vertex streams,
// the index buffer and the material constants. Anything else falls back to the D3D9 draw (which is always correct) and
// is counted / logged once per group and kind ("r7g <group> replace refused").
std::unordered_map<uint32_t, uint32_t> g_texUse;   // shader id -> texture registers it samples (bit n = t<n>), from reflection
uint32_t texUse(uint32_t id) {
    auto m = g_texUse.find(id); if (m != g_texUse.end()) return m->second;
    uint32_t mask = 0xFFFFFFFFu;   // unknown shader: compare every slot
    auto it = g_shaders.find(id);
    if (it != g_shaders.end() && it->second.blob) {
        ComPtr<ID3D11ShaderReflection> rf;
        if (SUCCEEDED(D3DReflect(it->second.blob->GetBufferPointer(), it->second.blob->GetBufferSize(), IID_PPV_ARGS(&rf)))) {
            D3D11_SHADER_DESC d{}; rf->GetDesc(&d); mask = 0;
            for (UINT i = 0; i < d.BoundResources; i++) {
                D3D11_SHADER_INPUT_BIND_DESC b{}; if (FAILED(rf->GetResourceBindingDesc(i, &b)) || b.Type != D3D_SIT_TEXTURE) continue;
                for (UINT k = 0; k < std::max(1u, b.BindCount); k++) if (b.BindPoint + k < 32) mask |= 1u << (b.BindPoint + k);
            }
        }
    }
    g_texUse[id] = mask; return mask;
}
int g_strict = 0, g_useTail = 1;   // [v] r7_strict (1 = refuse on a difference), r7_tail (use the GD_STATE pass-state tail)
uint32_t g_curMask;                 // fields that differed for the op drawn last (bit = MM_*)
std::map<std::tuple<uint8_t, uint32_t, uint32_t>, uint32_t> g_repMask;   // white-rect guard: fields that differed per (group, pass, ps) this frame
static bool declEq(const std::vector<D3DVERTEXELEMENT9>& v, const G_VElem* e, uint32_t n) {
    uint32_t m = 0;
    for (const auto& x : v) { if (x.Stream == 0xFF || x.Type == D3DDECLTYPE_UNUSED) continue; if (m >= n || memcmp(&x, &e[m], 8)) return false; m++; }
    return m == n;
}
bool declSame(uint32_t a, uint32_t b) {   // two declaration ids with the same elements
    auto x = g_decls.find(a), y = g_decls.find(b); if (x == g_decls.end() || y == g_decls.end()) return false;
    std::vector<G_VElem> e; for (const auto& v : y->second) if (v.Stream != 0xFF && v.Type != D3DDECLTYPE_UNUSED) { G_VElem q; memcpy(&q, &v, 8); e.push_back(q); }
    return declEq(x->second, e.data(), (uint32_t)e.size());
}
uint32_t declOfTail(const G_VElem* e, uint32_t n) {   // a host declaration id with these elements (made if none: ids from 0xFE000000)
    static std::map<std::vector<uint64_t>, uint32_t> cache; static uint32_t next = 0xFE000000u;
    std::vector<uint64_t> k(n); for (uint32_t i = 0; i < n; i++) memcpy(&k[i], &e[i], 8);
    auto c = cache.find(k); if (c != cache.end()) { auto d = g_decls.find(c->second); if (d != g_decls.end() && declEq(d->second, e, n)) return c->second; }
    for (const auto& [id, v] : g_decls) if (declEq(v, e, n)) { cache[k] = id; return id; }
    const uint32_t id = next++; auto& v = g_decls[id]; v.assign((const D3DVERTEXELEMENT9*)e, (const D3DVERTEXELEMENT9*)e + n);
    v.push_back(D3DVERTEXELEMENT9{0xFF, 0, D3DDECLTYPE_UNUSED, 0, 0, 0}); cache[k] = id; g_shaderGen++; return id;
}
bool refuse(const G_Draw& op, int kind, int slot, uint32_t opId, uint32_t d3dId) {
    g_mm[op.group][kind]++;
    if (g_mmLogs[op.group][kind]++ < 3) {
        static const char* kn[MM_COUNT] = {"texture", "stream", "index buffer", "material constants", "shader", "vertex decl/fvf", "render state", "sampler state", "stream freq"};
        auto sh = g_shaders.find(curPS);
        Log("r7g %s op state differs (%s, slot %d): op -> %s, D3D9 draw has %s; ps %s, pass %08X, prim %u count %u, tail %d - %s",
            GroupName(op.group), kn[kind], slot, kind == MM_TEX ? texDesc(opId).c_str() : std::to_string(opId).c_str(),
            kind == MM_TEX ? texDesc(d3dId).c_str() : std::to_string(d3dId).c_str(), sh != g_shaders.end() ? sh->second.name.c_str() : "?", op.pass, op.prim, op.primCount, (int)(op.reserved & GD_STATE), g_strict ? "drawn from the D3D9 records" : "drawn from the op anyway (r7_strict=0)");
    }
    return false;
}
// L 10/12 (DX11: GUI fallbacks at mission start, root cause): why the last drawFromOp gave up (logged for the first fallbacks)
const char* g_dfoWhy = "";
bool drawFromOp(const G_Draw& op, const uint8_t* tail, void (*execIdx)(const DrawIdxRec&), void (*exec)(uint32_t, uint32_t, uint32_t)) {
    g_dfoWhy = "";
    auto pi = g_pass.find(op.pass); if (pi == g_pass.end() || !g_haveSys) { g_dfoWhy = pi == g_pass.end() ? "pass not learned" : "no system constants yet"; return false; }
    const PassInfo& P = pi->second;
    const G_Tex* tx = (const G_Tex*)tail; const G_Stream* sx = (const G_Stream*)(tx + op.texCount);
    const float* vc = (const float*)(sx + op.streamCount); const float* pc = vc + 4 * op.vsCount;
    uint32_t tex[20] = {}; for (uint32_t i = 0; i < op.texCount; i++) { if (tx[i].slot >= 20 || !tx[i].tex) continue; auto t = g_tex.find(tx[i].tex); if (t == g_tex.end()) { g_dfoWhy = "texture key unknown"; return false; } tex[tx[i].slot] = t->second; }
    struct { uint32_t id, off, stride; } st[4] = {};
    for (uint32_t i = 0; i < op.streamCount; i++) { if (sx[i].index >= 4) { g_dfoWhy = "stream index >= 4"; return false; } auto v = g_vb.find(sx[i].physical); auto s = g_stride.find(sx[i].stream);
        if (v == g_vb.end() || s == g_stride.end()) { g_dfoWhy = v == g_vb.end() ? "vertex buffer key unknown" : "stream stride unknown"; return false; } st[sx[i].index] = {v->second, sx[i].byteOffset, s->second}; }
    uint32_t ib = 0; if (op.indexed) { auto b = g_ib.find(op.indexPhysical); if (b == g_ib.end()) { g_dfoWhy = "index buffer key unknown"; return false; } ib = b->second; }
    // DX11 09/12 16:30 (user: keep gui=replace, find the field): the state the op is drawn with = its pass (P), overridden by the
    // pass-state tail the DLL sends with state_op=1 (GD_STATE: decl, sampler and render states the device really had at the D3D9
    // draw; r7_tail=1 default). Every field is compared with the D3D9 state bound now; r7_strict=1 refuses on a difference
    // (D3D9 draw instead), r7_strict=0 (default) draws from the op anyway and only records which fields differed (g_curMask,
    // the white-rect guard dumps it per engine pass).
    static uint32_t ERS[256], ESS[20][16]; uint32_t eDecl = P.decl, eFvf = P.fvf;
    memcpy(ERS, P.rs, sizeof ERS); memcpy(ESS, P.ss, sizeof ESS);
    g_curMask = 0;
    const uint8_t* stEnd = g_pend.data() + g_pend.size(); const uint8_t* sp = (const uint8_t*)(pc + 4 * op.psCount);
    if ((op.reserved & GD_STATE) && g_useTail && sp + sizeof(G_StateHead) <= stEnd && ((const G_StateHead*)sp)->magic == kStateMagic) {
        const G_StateHead& h = *(const G_StateHead*)sp; const G_VElem* ve = (const G_VElem*)(sp + sizeof h);
        const G_SS* ss = (const G_SS*)(ve + h.declCount); const G_RS* rs = (const G_RS*)(ss + h.ssCount);
        if ((const uint8_t*)(rs + h.rsCount) <= stEnd && h.declCount <= kStateMaxDecl) {
            g_tailOps[op.group]++;
            for (uint32_t i = 0; i < h.rsCount; i++) if (rs[i].state < 256) ERS[rs[i].state] = rs[i].value;
            for (uint32_t i = 0; i < h.ssCount; i++) if (ss[i].slot < 20) for (int k = 0; k < 13; k++) ESS[ss[i].slot][k + 1] = ss[i].v[k];
            if (h.declCount) { eDecl = declOfTail(ve, h.declCount); eFvf = 0; } else { eDecl = 0; eFvf = h.fvf; }
        } else g_tailBad[op.group]++;
    }
    if (!g_mutate) {   // see texUse: the op must resolve to what the D3D9 draw has bound (g_mutate: the checker's own tests)
        bool ok = true;
        auto miss = [&](int kind, int slot, uint32_t a, uint32_t b) { g_curMask |= 1u << kind; refuse(op, kind, slot, a, b); if (g_strict) ok = false; };
        if (P.vs != curVS || P.ps != curPS) miss(MM_SHADER, 0, P.ps, curPS);
        if (eDecl != curDecl && !declSame(eDecl, curDecl)) miss(MM_DECL, 0, eDecl, curDecl);
        else if (!eDecl && eFvf != curFVF) miss(MM_DECL, 1, eFvf, curFVF);
        for (uint32_t r = 0; r < 256; r++) if (!rsNotPass(r) && ERS[r] != RS[r]) { miss(MM_RS, (int)r, ERS[r], RS[r]); break; }
        const uint32_t use = (texUse(P.ps) & 0xFFFFu) | ((texUse(P.vs) & 0xFu) << 16);
        for (int t = 0; t < 20; t++) if (((use >> t) & 1) && memcmp(ESS[t], SS[t], sizeof SS[t])) { miss(MM_SS, t, 0, 0); break; }
        if (memcmp(P.freq, FREQ, sizeof FREQ)) miss(MM_FREQ, 0, P.freq[0], FREQ[0]);
        for (int t = 0; t < 20; t++) if (((use >> t) & 1) && tex[t] != TEX[t]) { miss(MM_TEX, t, tex[t], TEX[t]); break; }
        uint32_t streams = 0xFu;   // the streams the draw's vertex declaration reads (FVF draws: stream 0); stale bindings elsewhere do not matter
        if (eDecl) { auto dc = g_decls.find(eDecl); if (dc != g_decls.end()) { streams = 0; for (const auto& e : dc->second) if (e.Stream < 4 && e.Type != D3DDECLTYPE_UNUSED) streams |= 1u << e.Stream; } }
        else streams = 1u;
        for (int t = 0; t < 4; t++) if (((streams >> t) & 1) && (st[t].id != STREAM[t].id || (st[t].id && (st[t].off != STREAM[t].off || st[t].stride != STREAM[t].stride)))) { miss(MM_STREAM, t, st[t].id, STREAM[t].id); break; }
        if (op.indexed && ib != curIB) miss(MM_IB, 0, ib, curIB);
        if ((op.vsCount && memcmp(vc, VSC[kSysRegs], 16u * op.vsCount)) || (op.psCount && memcmp(pc, PSC[kSysRegs], 16u * op.psCount))) miss(MM_CONST, 0, 0, 0);
        if (!ok) { g_dfoWhy = "strict check: state differs (see r7_strict miss lines)"; return false; }
    }
    Saved& S = g_save;
    memcpy(S.rs, RS, sizeof RS); memcpy(S.ss, SS, sizeof SS); memcpy(S.tex, TEX, sizeof TEX); memcpy(S.freq, FREQ, sizeof FREQ); memcpy(S.st, STREAM, sizeof STREAM);
    memcpy(S.vsc, VSC, sizeof VSC); memcpy(S.psc, PSC, sizeof PSC); S.vtop = g_vscTop; S.ptop = g_pscTop;
    S.vs = curVS; S.ps = curPS; S.decl = curDecl; S.fvf = curFVF; S.ib = curIB;
    for (uint32_t s = 0; s < 256; s++) if (!rsNotPass(s)) RS[s] = ERS[s];
    if (op.stencilRef >= 0) RS[D3DRS_STENCILREF] = (uint32_t)op.stencilRef;
    memcpy(SS, ESS, sizeof SS); memcpy(TEX, tex, sizeof TEX); memcpy(FREQ, P.freq, sizeof FREQ);
    for (int s = 0; s < 16; s++) STREAM[s] = {0, 0, 0};
    for (int s = 0; s < 4; s++) STREAM[s] = {st[s].id, st[s].off, st[s].stride};
    curVS = P.vs; curPS = P.ps; curDecl = eDecl; curFVF = eFvf; curIB = ib;
    memcpy(VSC, g_sysVs, sizeof g_sysVs); memcpy(PSC, g_sysPs, sizeof g_sysPs);
    memcpy(VSC[kSysRegs], vc, 16 * op.vsCount); memcpy(PSC[kSysRegs], pc, 16 * op.psCount);
    if (g_mutate == 1) memset(PSC[kSysRegs], 0, 16 * op.psCount);
    if (g_mutate == 2) TEX[0] = 0;
    g_vscTop = std::max(g_vscTop, (kSysRegs + op.vsCount + 15) & ~15u); g_pscTop = std::max(g_pscTop, (kSysRegs + op.psCount + 15) & ~15u);
    vscDirty = pscDirty = true; g_texDirty = true; invalidateBinds();
    if (op.indexed) { DrawIdxRec d{op.prim, op.baseVertex, op.minVertex, op.numVertices, op.startIndex, op.primCount}; execIdx(d); }
    else exec(op.prim, op.startIndex, op.primCount);
    memcpy(RS, S.rs, sizeof RS); memcpy(SS, S.ss, sizeof SS); memcpy(TEX, S.tex, sizeof TEX); memcpy(FREQ, S.freq, sizeof FREQ); memcpy(STREAM, S.st, sizeof STREAM);
    memcpy(VSC, S.vsc, sizeof VSC); memcpy(PSC, S.psc, sizeof PSC); g_vscTop = S.vtop; g_pscTop = S.ptop;
    curVS = S.vs; curPS = S.ps; curDecl = S.decl; curFVF = S.fvf; curIB = S.ib;
    vscDirty = pscDirty = true; g_texDirty = true; invalidateBinds();
    return true;
}

// ---------------------------------------------------------------- ops from the ring (or made by synth)
void onEngine(const Rec* r) {
    const uint8_t* p = (const uint8_t*)(r + 1); const uint32_t n = r->size - (uint32_t)sizeof(Rec);
    switch (r->op) {
    case GOP_EFFECT: if (n >= sizeof(G_Effect)) { auto* e = (const G_Effect*)p; g_eff[e->effect] = std::string((const char*)(e + 1), strnlen((const char*)(e + 1), n - sizeof *e)); g_effects++; } break;
    case GOP_SYS: if (n >= sizeof(G_Sys) + 2 * kSysRegs * 16) { memcpy(g_sysVs, p + sizeof(G_Sys), sizeof g_sysVs); memcpy(g_sysPs, p + sizeof(G_Sys) + sizeof g_sysVs, sizeof g_sysPs); g_haveSys = true; g_sys++;
        // DX11 09/12: the host's own VS constant tweak on OP_SET_VSC ([v] shadow_zbias: c55/59/63/67.w) applies to the engine's
        // system block too, else the op draw uses the raw shadow matrices (in game: terrain shadow-edge pixels, every op "const")
        if (!(r->flags & GF_SYNTH) && g_v.dbgShadowZBias > 0) for (uint32_t i = 55; i <= 67; i += 4) g_sysVs[i][3] -= g_v.dbgShadowZBias;
    } break;
    case GOP_DRAW: if (n >= sizeof(G_Draw)) {
        auto* d = (const G_Draw*)p; if (d->group >= G_COUNT) break;
        if (kSysRegs + d->vsCount > 256 || kSysRegs + d->psCount > 256
            || n < sizeof(G_Draw) + d->texCount * sizeof(G_Tex) + d->streamCount * sizeof(G_Stream) + 16u * (d->vsCount + d->psCount)) break;   // truncated / bad
        if (g_have) g_st[((const G_Draw*)g_pend.data())->group].unpaired++;
        g_pend.assign(p, p + n); g_have = true; g_pendFrame = g_frame; g_st[d->group].ops++;
    } break;
    default: break;
    }
}
uint32_t g_synthSeq, g_synthFrame = ~0u; float g_lastSysVs[kSysRegs][4], g_lastSysPs[kSysRegs][4]; bool g_lastSys;
std::unordered_map<uint64_t, uint32_t> g_synthPass;
std::vector<uint8_t> g_synthBuf;
void synthEmit(uint16_t op, const std::vector<uint8_t>& payload) {
    std::vector<uint8_t> rec(AlignUp((uint32_t)(sizeof(Rec) + payload.size())));
    Rec h{op, GF_SYNTH, (uint32_t)rec.size()}; memcpy(rec.data(), &h, sizeof h); memcpy(rec.data() + sizeof h, payload.data(), payload.size());
    onEngine((const Rec*)rec.data());
}
void synthMake(uint8_t group, const DrawIdxRec* di, uint32_t prim, uint32_t start, uint32_t count, std::vector<uint8_t>& b);
void synth(uint8_t group, const DrawIdxRec* di, uint32_t prim, uint32_t start, uint32_t count) {
    if (!g_lastSys || memcmp(g_lastSysVs, VSC, sizeof g_lastSysVs) || memcmp(g_lastSysPs, PSC, sizeof g_lastSysPs)) {   // GOP_SYS when c0..c76 changed
        memcpy(g_lastSysVs, VSC, sizeof g_lastSysVs); memcpy(g_lastSysPs, PSC, sizeof g_lastSysPs); g_lastSys = true;
        std::vector<uint8_t> b(sizeof(G_Sys) + 2 * kSysRegs * 16); G_Sys h{0, kSysRegs}; memcpy(b.data(), &h, sizeof h);
        memcpy(b.data() + sizeof h, VSC, kSysRegs * 16); memcpy(b.data() + sizeof h + kSysRegs * 16, PSC, kSysRegs * 16); synthEmit(GOP_SYS, b);
    }
    synthMake(group, di, prim, start, count, g_synthBuf);
    g_synthOps++;
    synthEmit(GOP_DRAW, g_synthBuf);
}
// the G_Draw (+ tails) synth makes for the current D3D9 state; r7_synth emits it, r7_synth_check compares it with the DLL op
// GD_STATE tail of synth (user 10/12: synth fills what the DLL sends): same bytes as the DLL's OnD3DDraw (r7groups.cpp), from
// the host's D3D9 state at the draw: head (fvf, viewport as D3DVIEWPORT9, scissor), the declaration's elements, one G_SS per
// texture slot of the op (sampler states 1..13), kStateRs render states. [v] r7_synth_tail_groups = the DLL's [r7]
// state_op_groups (default 8 = GUI: bit per group).
uint32_t g_synthTailGroups = 8;
// D3D9 builds a declaration for an FVF (GetVertexDeclaration after SetFVF), and the DLL reads that: the same elements here
static void fvfElems(uint32_t fvf, std::vector<G_VElem>& v) {
    uint16_t off = 0; auto add = [&](uint8_t type, uint8_t usage, uint8_t ui, uint16_t bytes) { v.push_back(G_VElem{0, off, type, D3DDECLMETHOD_DEFAULT, usage, ui}); off += bytes; };
    switch (fvf & D3DFVF_POSITION_MASK) {
    case D3DFVF_XYZ: add(D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_POSITION, 0, 12); break;
    case D3DFVF_XYZRHW: add(D3DDECLTYPE_FLOAT4, D3DDECLUSAGE_POSITIONT, 0, 16); break;
    case D3DFVF_XYZW: add(D3DDECLTYPE_FLOAT4, D3DDECLUSAGE_POSITION, 0, 16); break;
    default: if ((fvf & D3DFVF_POSITION_MASK) >= D3DFVF_XYZB1 && (fvf & D3DFVF_POSITION_MASK) <= D3DFVF_XYZB5) {
        add(D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_POSITION, 0, 12);
        const int nb = (((fvf & D3DFVF_POSITION_MASK) - D3DFVF_XYZB1) >> 1) + 1;   // XYZB1..5 -> 1..5 floats
        const int nw = (fvf & D3DFVF_LASTBETA_UBYTE4) || (fvf & D3DFVF_LASTBETA_D3DCOLOR) ? nb - 1 : nb;
        if (nw > 0) add((uint8_t)(D3DDECLTYPE_FLOAT1 + nw - 1), D3DDECLUSAGE_BLENDWEIGHT, 0, (uint16_t)(4 * nw));
        if (nw < nb) add((fvf & D3DFVF_LASTBETA_UBYTE4) ? D3DDECLTYPE_UBYTE4 : D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_BLENDINDICES, 0, 4);
    } }
    if (fvf & D3DFVF_NORMAL) add(D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_NORMAL, 0, 12);
    if (fvf & D3DFVF_PSIZE) add(D3DDECLTYPE_FLOAT1, D3DDECLUSAGE_PSIZE, 0, 4);
    if (fvf & D3DFVF_DIFFUSE) add(D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_COLOR, 0, 4);
    if (fvf & D3DFVF_SPECULAR) add(D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_COLOR, 1, 4);
    const uint32_t nt = (fvf & D3DFVF_TEXCOUNT_MASK) >> D3DFVF_TEXCOUNT_SHIFT;
    for (uint32_t i = 0; i < nt && i < 8; i++) {
        const uint32_t f = (fvf >> (16 + 2 * i)) & 3;   // D3DFVF_TEXCOORDSIZE: 0 = 2, 1 = 3, 2 = 4, 3 = 1 floats
        const uint8_t n = f == 0 ? 2 : f == 1 ? 3 : f == 2 ? 4 : 1;
        add((uint8_t)(D3DDECLTYPE_FLOAT1 + n - 1), D3DDECLUSAGE_TEXCOORD, (uint8_t)i, (uint16_t)(4 * n));
    }
}
static void synthTail(const std::vector<G_Tex>& tx, std::vector<uint8_t>& out) {
    G_StateHead h{}; h.magic = kStateMagic; h.fvf = curDecl ? 0 : curFVF;
    h.viewport[0] = (uint32_t)VP.TopLeftX; h.viewport[1] = (uint32_t)VP.TopLeftY; h.viewport[2] = (uint32_t)VP.Width; h.viewport[3] = (uint32_t)VP.Height;
    memcpy(&h.viewport[4], &VP.MinDepth, 4); memcpy(&h.viewport[5], &VP.MaxDepth, 4);
    h.scissor[0] = SCISSOR.left; h.scissor[1] = SCISSOR.top; h.scissor[2] = SCISSOR.right; h.scissor[3] = SCISSOR.bottom;
    std::vector<G_VElem> ve;
    if (curDecl) { auto dc = g_decls.find(curDecl); if (dc != g_decls.end()) for (const auto& e : dc->second) { if (e.Stream == 0xFF || ve.size() >= kStateMaxDecl) break;
        ve.push_back(G_VElem{e.Stream, e.Offset, e.Type, e.Method, e.Usage, e.UsageIndex}); } }
    else if (curFVF) fvfElems(curFVF, ve);
    if (ve.size() > kStateMaxDecl) ve.resize(kStateMaxDecl);
    std::vector<G_SS> ss;
    for (const G_Tex& x : tx) { if (x.slot >= 20) continue; G_SS s{}; s.slot = x.slot; for (int k = 0; k < 13; k++) s.v[k] = SS[x.slot][k + 1]; ss.push_back(s); }
    h.declCount = (uint16_t)ve.size(); h.ssCount = (uint16_t)ss.size(); h.rsCount = (uint16_t)kStateRsCount;
    out.resize(sizeof h + ve.size() * sizeof(G_VElem) + ss.size() * sizeof(G_SS) + kStateRsCount * sizeof(G_RS));
    uint8_t* q = out.data(); memcpy(q, &h, sizeof h); q += sizeof h;
    if (!ve.empty()) { memcpy(q, ve.data(), ve.size() * sizeof(G_VElem)); q += ve.size() * sizeof(G_VElem); }
    if (!ss.empty()) { memcpy(q, ss.data(), ss.size() * sizeof(G_SS)); q += ss.size() * sizeof(G_SS); }
    for (uint32_t i = 0; i < kStateRsCount; i++) { G_RS r{kStateRs[i], RS[kStateRs[i]]}; memcpy(q, &r, sizeof r); q += sizeof r; }
}
void synthMake(uint8_t group, const DrawIdxRec* di, uint32_t prim, uint32_t start, uint32_t count, std::vector<uint8_t>& b) {
    // the "pass": shaders, declaration and the render / sampler states a MaterialPass owns
    uint32_t rs[256]; memcpy(rs, RS, sizeof rs); for (uint32_t s = 0; s < 256; s++) if (rsNotPass(s)) rs[s] = 0;
    uint64_t k = fnv(rs, sizeof rs) ^ (fnv(SS, sizeof SS) * 31) ^ ((uint64_t)curVS << 32) ^ ((uint64_t)curPS << 12) ^ ((uint64_t)curDecl << 48) ^ curFVF ^ (fnv(FREQ, sizeof FREQ) * 7);
    auto it = g_synthPass.find(k); const uint32_t passKey = it != g_synthPass.end() ? it->second : (g_synthPass[k] = 0x70000000u + (uint32_t)g_synthPass.size());
    if (g_synthFrame != g_frame) { g_synthFrame = g_frame; g_synthSeq = 0; }
    G_Draw d{}; d.seq = g_synthSeq++; d.group = group; d.mode = 0xFF; d.prim = (uint8_t)prim; d.indexed = di ? 1 : 0; d.pass = passKey;
    d.stencilRef = (int32_t)RS[D3DRS_STENCILREF];
    if (di) { d.indexStream = d.indexPhysical = 0x60000000u ^ curIB; d.baseVertex = di->baseVertex; d.minVertex = di->minIndex; d.numVertices = di->numVertices; d.startIndex = di->startIndex; d.primCount = di->primCount; }
    else { d.startIndex = start; d.primCount = count; }
    std::vector<G_Tex> tx; for (uint32_t s = 0; s < 20; s++) if (TEX[s]) { G_Tex t{}; t.slot = (uint8_t)s; t.tex = 0x40000000u ^ TEX[s]; tx.push_back(t); }
    // only the streams the bound declaration (FVF: stream 0) reads, as the DLL lists the streams the renderer bound for this draw
    // (L 10/12, synth-check LG f1762/f1994: slot 1 was in synth only, 3648 draws, and the declaration read it in none: a stream
    // left bound by an earlier instanced draw)
    std::vector<G_Stream> sx; for (uint32_t s = 0; s < 4; s++) if (STREAM[s].id && scDeclReads(s)) { G_Stream x{}; x.index = (uint8_t)s; x.stream = 0x50000000u ^ (STREAM[s].id * 256 + STREAM[s].stride); x.physical = 0x58000000u ^ STREAM[s].id; x.byteOffset = STREAM[s].off; sx.push_back(x); }
    d.texCount = (uint8_t)tx.size(); d.streamCount = (uint8_t)sx.size();
    d.vsCount = (uint16_t)(g_vscTop > kSysRegs ? g_vscTop - kSysRegs : 0); d.psCount = (uint16_t)(g_pscTop > kSysRegs ? g_pscTop - kSysRegs : 0);
    static std::vector<uint8_t> tail; tail.clear();
    if (group < 8 && (g_synthTailGroups & (1u << group))) { synthTail(tx, tail); d.reserved |= GD_STATE; }
    b.resize(sizeof d + tx.size() * sizeof(G_Tex) + sx.size() * sizeof(G_Stream) + 16u * (d.vsCount + d.psCount) + tail.size());
    uint8_t* q = b.data(); memcpy(q, &d, sizeof d); q += sizeof d;
    if (!tx.empty()) { memcpy(q, tx.data(), tx.size() * sizeof(G_Tex)); q += tx.size() * sizeof(G_Tex); }
    if (!sx.empty()) { memcpy(q, sx.data(), sx.size() * sizeof(G_Stream)); q += sx.size() * sizeof(G_Stream); }
    memcpy(q, VSC[kSysRegs], 16u * d.vsCount); q += 16u * d.vsCount; memcpy(q, PSC[kSysRegs], 16u * d.psCount); q += 16u * d.psCount;
    if (!tail.empty()) memcpy(q, tail.data(), tail.size());
}
// ---- r7_synth_check
// true = the pair keeps the mapping one-to-one (a key seen first binds; 0 only pairs with 0)
bool scKey(int kind, uint32_t dll, uint32_t syn) {
    if (!dll || !syn) return !dll && !syn;
    auto f = g_scFwd[kind].find(dll), r = g_scBack[kind].find(syn);
    if (f == g_scFwd[kind].end() && r == g_scBack[kind].end()) { g_scFwd[kind][dll] = syn; g_scBack[kind][syn] = dll; return true; }
    return f != g_scFwd[kind].end() && f->second == syn && r != g_scBack[kind].end() && r->second == dll;
}
void synthCheck(const G_Draw& op, const uint8_t* tail, const DrawIdxRec* di, uint32_t prim, uint32_t start, uint32_t count) {
    const uint8_t g = groupOfShader(curPS);
    // built with the DLL op's group, so the other fields are compared even when synth would not emit an op for this draw
    synthMake(op.group, di, prim, start, count, g_scBuf);   // own buffer: never onEngine, the frame is untouched
    const G_Draw& s = *(const G_Draw*)g_scBuf.data();
    bool bad[SC_N] = {};
    // r7_synth emits an op only when the shader's group is known and on (onD3dDraw): else this DLL op has no synth twin
    bad[SC_NOOP] = !g || !g_mode[g];
    // a different group: the GUI renderer drawing the tactical map with world materials is counted on its own (DX11 09/12)
    if (!bad[SC_NOOP] && g != op.group) { if (op.group == G_GUI) bad[SC_GUIMAP] = true; else bad[SC_GROUP] = true; }
    if (bad[SC_NOOP]) scWhy("synth-no-op", "ps " + scName(curPS) + " group " + std::to_string(g) + " dll group " + std::to_string(op.group));
    if (bad[SC_GUIMAP] || bad[SC_GROUP]) { char b[96]; sprintf_s(b, " rt %ux%u vp %ux%u dll group %u synth %u", RT[0] ? res(RT[0]) ? res(RT[0])->w11 : 0 : 0,
        RT[0] ? res(RT[0]) ? res(RT[0])->h11 : 0 : 0, (unsigned)VP.Width, (unsigned)VP.Height, op.group, g);
        scWhy(bad[SC_GUIMAP] ? "group-gui-map" : "group", "vs " + scName(curVS) + " ps " + scName(curPS) + b); }
    bad[SC_PRIM] = s.prim != op.prim;
    bad[SC_INDEXED] = s.indexed != op.indexed;
    bad[SC_ARGS] = s.primCount != op.primCount || s.startIndex != op.startIndex
                   || (op.indexed && (s.baseVertex != op.baseVertex || s.minVertex != op.minVertex || s.numVertices != op.numVertices));
    bad[SC_STENCIL] = op.stencilRef != -1 && s.stencilRef != op.stencilRef;   // -1: the material does not set it
    // pass-key (DX11 10/12, accepted from code): the host uses op.pass only as the key of g_pass = PassInfo {vs, ps, decl, fvf,
    // rs, ss, freq} learned at the first pairing (drawFromOp / learn). Synth's key is a hash of exactly that state, so one synth
    // key = one PassInfo; a "split" (one DLL pass object, several synth keys) cannot make the host draw another state, a
    // "merge" could. Counted apart: g_scPassSplit / g_scPassMerge (summary line "pass-key split N merge N").
    bad[SC_PASS] = !scKey(0, op.pass, s.pass);
    if (bad[SC_PASS]) { auto f = g_scFwd[0].find(op.pass); auto r = g_scBack[0].find(s.pass);
        const char* how = f != g_scFwd[0].end() && f->second != s.pass ? "split (one DLL pass, several synth keys)" : r != g_scBack[0].end() && r->second != op.pass ? "merge (several DLL passes, one synth key)" : "?";
        if (how[0] == 's') g_scPassSplit++; else if (how[0] == 'm') g_scPassMerge++;
        scWhy("pass-key", std::string(how) + " ps " + scName(curPS)); }
    bad[SC_IBKEY] = !scKey(3, op.indexed ? op.indexStream : 0, s.indexed ? s.indexStream : 0);
    const G_Tex* ot = (const G_Tex*)tail; const G_Tex* st = (const G_Tex*)(g_scBuf.data() + sizeof(G_Draw));
    uint32_t om = 0, sm = 0;
    for (uint32_t i = 0; i < op.texCount; i++) if (ot[i].tex) om |= 1u << ot[i].slot;
    for (uint32_t i = 0; i < s.texCount; i++) sm |= 1u << st[i].slot;
    bad[SC_TEXSLOTS] = om != sm;
    for (uint32_t i = 0; i < op.texCount; i++) for (uint32_t j = 0; j < s.texCount; j++)
        if (ot[i].tex && ot[i].slot == st[j].slot && !scKey(1, ot[i].tex, st[j].tex)) bad[SC_TEXKEY] = true;
    const G_Stream* os = (const G_Stream*)(tail + op.texCount * sizeof(G_Tex));
    const G_Stream* ss = (const G_Stream*)(g_scBuf.data() + sizeof(G_Draw) + s.texCount * sizeof(G_Tex));
    om = sm = 0;
    for (uint32_t i = 0; i < op.streamCount; i++) if (os[i].stream) om |= 1u << os[i].index;
    for (uint32_t i = 0; i < s.streamCount; i++) sm |= 1u << ss[i].index;
    bad[SC_STREAMS] = om != sm;
    for (int q = 0; q < 4; q++) { if ((om & ~sm) & (1u << q)) g_scStrDll[q]++; if ((sm & ~om) & (1u << q)) { g_scStrSyn[q]++; if (scDeclReads(q)) g_scStrSynDecl[q]++; } }
    if (bad[SC_STREAMS]) { char b[48]; sprintf_s(b, " dll %X synth %X", om, sm); scWhy("stream-slots", "ps " + scName(curPS) + b); }
    for (uint32_t i = 0; i < op.streamCount; i++) for (uint32_t j = 0; j < s.streamCount; j++)
        if (os[i].stream && os[i].index == ss[j].index) {
            if (!scKey(2, os[i].physical, ss[j].physical)) bad[SC_STREAMKEY] = true;
            if (os[i].byteOffset != ss[j].byteOffset) bad[SC_OFFSET] = true;
        }
    // material constants: both tails start at c77 = kSysRegs (G_Draw has no start-register field; the DLL's 0xE13078 = 4Dh is
    // the first material register, synth copies VSC/PSC[kSysRegs]); synth's counts are the registers set so far (an upper
    // bound), so the DLL's range is compared
    bad[SC_VSCOUNT] = s.vsCount < op.vsCount; bad[SC_PSCOUNT] = s.psCount < op.psCount;
    const uint8_t* oc = tail + op.texCount * sizeof(G_Tex) + op.streamCount * sizeof(G_Stream);
    const uint8_t* sc = (const uint8_t*)(ss + s.streamCount);
    bad[SC_VSCONST] = memcmp(oc, sc, 16u * std::min(op.vsCount, s.vsCount)) != 0;
    bad[SC_PSCONST] = memcmp(oc + 16u * op.vsCount, sc + 16u * s.vsCount, 16u * std::min(op.psCount, s.psCount)) != 0;
    // system constants: the DLL's last GOP_SYS against c0..c76 of the D3D9 state at this draw
    bad[SC_SYSVS] = g_haveSys && memcmp(g_sysVs, VSC, sizeof g_sysVs) != 0;
    bad[SC_SYSPS] = g_haveSys && memcmp(g_sysPs, PSC, sizeof g_sysPs) != 0;
    // GD_STATE tail (user 10/12: synth emits it too, for r7_synth_tail_groups): head, declaration, sampler states, render states
    {   const uint8_t* ot0 = oc + 16u * (op.vsCount + op.psCount); const uint8_t* oe = g_pend.data() + g_pend.size();
        const uint8_t* st0 = sc + 16u * (s.vsCount + s.psCount); const uint8_t* se = g_scBuf.data() + g_scBuf.size();
        const bool ho = (op.reserved & GD_STATE) && ot0 + sizeof(G_StateHead) <= oe, hs = (s.reserved & GD_STATE) && st0 + sizeof(G_StateHead) <= se;
        bad[SC_TAIL] = ho != hs;
        if (ho && hs) {
            const G_StateHead& a = *(const G_StateHead*)ot0; const G_StateHead& c = *(const G_StateHead*)st0;
            bad[SC_THEAD] = a.magic != c.magic || a.fvf != c.fvf || memcmp(a.viewport, c.viewport, sizeof a.viewport) || memcmp(a.scissor, c.scissor, sizeof a.scissor);
            const uint8_t* pa = ot0 + sizeof a; const uint8_t* pc2 = st0 + sizeof c;
            bad[SC_TDECL] = a.declCount != c.declCount || (pa + a.declCount * sizeof(G_VElem) <= oe && memcmp(pa, pc2, sizeof(G_VElem) * std::min(a.declCount, c.declCount)) != 0);
            pa += a.declCount * sizeof(G_VElem); pc2 += c.declCount * sizeof(G_VElem);
            // sampler states by slot (the DLL writes one per op texture entry, also unbound ones; synth one per bound slot)
            const G_SS* sa = (const G_SS*)pa; const G_SS* sb = (const G_SS*)pc2;
            for (uint32_t i = 0; i < a.ssCount && (const uint8_t*)(sa + i + 1) <= oe; i++) {
                const G_Tex* otx = (const G_Tex*)tail; bool bound = false;
                for (uint32_t k = 0; k < op.texCount; k++) if (otx[k].slot == sa[i].slot && otx[k].tex) bound = true;
                bool found = false; for (uint32_t j = 0; j < c.ssCount; j++) if (sb[j].slot == sa[i].slot) { found = true; if (memcmp(sa[i].v, sb[j].v, sizeof sa[i].v)) bad[SC_TSS] = true; }
                if (!found && bound) bad[SC_TSS] = true;
            }
            const G_RS* ra = (const G_RS*)(sa + a.ssCount); const G_RS* rb = (const G_RS*)(sb + c.ssCount);
            bad[SC_TRS] = a.rsCount != c.rsCount || ((const uint8_t*)(ra + a.rsCount) <= oe && memcmp(ra, rb, sizeof(G_RS) * std::min(a.rsCount, c.rsCount)) != 0);
        }
    }
    if (!bad[SC_NOOP]) scWriteOp(g, g_scBuf);
    g_scDraws++; std::string f;
    for (int i = 0; i < SC_N; i++) if (bad[i]) { g_scField[i]++; f += " "; f += kScName[i]; }
    if (f.empty()) { g_scEqual++; return; }
    if (g_scLogged < 40) { g_scLogged++;
        Log("r7g synth-check: frame %u seq %u group %u pass %08X ps %s differs:%s", g_frame, op.seq, op.group, op.pass,
            g_shaders.count(curPS) ? g_shaders[curPS].name.c_str() : "?", f.c_str()); }
}
// pairing: bind the op's keys to the host objects of the D3D9 draw that follows it, check the ones already bound
bool learn(GStat& s, const G_Draw& op, const uint8_t* tail, const DrawIdxRec* di, uint32_t prim, uint32_t start, uint32_t count) {
    auto pi = g_pass.find(op.pass);
    if (pi == g_pass.end()) {
        PassInfo P{}; P.vs = curVS; P.ps = curPS; P.decl = curDecl; P.fvf = curFVF; memcpy(P.rs, RS, sizeof RS); memcpy(P.ss, SS, sizeof SS); memcpy(P.freq, FREQ, sizeof FREQ);
        g_pass.emplace(op.pass, P);
    } else {
        PassInfo& P = pi->second; bool d = P.vs != curVS || P.ps != curPS || P.decl != curDecl || P.fvf != curFVF || memcmp(P.ss, SS, sizeof SS) || memcmp(P.freq, FREQ, sizeof FREQ);
        for (uint32_t r = 0; r < 256 && !d; r++) if (!rsNotPass(r) && P.rs[r] != RS[r]) d = true;
        if (d) {
            const uint8_t g = op.group;
            g_pdShader[g] += P.vs != curVS || P.ps != curPS; g_pdDecl[g] += P.decl != curDecl || P.fvf != curFVF;
            g_pdSampler[g] += memcmp(P.ss, SS, sizeof SS) != 0; g_pdFreq[g] += memcmp(P.freq, FREQ, sizeof FREQ) != 0;
            for (uint32_t r = 0; r < 256; r++) if (!rsNotPass(r) && P.rs[r] != RS[r]) g_pdRs[g][r]++;
        }
        if (d) { s.passDiff++; P.vs = curVS; P.ps = curPS; P.decl = curDecl; P.fvf = curFVF; memcpy(P.rs, RS, sizeof RS); memcpy(P.ss, SS, sizeof SS); memcpy(P.freq, FREQ, sizeof FREQ); }
    }
    const G_Tex* tx = (const G_Tex*)tail; const G_Stream* sx = (const G_Stream*)(tx + op.texCount);
    {   // what the draw carries (B2 "data per frame" table)
        const uint8_t g = op.group; s.sumTex += op.texCount; s.sumVs += op.vsCount; s.sumPs += op.psCount; s.sumStreams += op.streamCount; s.indexed += op.indexed;
        for (uint32_t i = 0; i < op.texCount; i++) if (tx[i].slot < 20) { Res* r = res(TEX[tx[i].slot]); if (r && (r->usage & D3DUSAGE_RENDERTARGET)) s.texRt++; if (tx[i].slot >= 16) s.texVs++; if (g_texOf[g].size() < 200000) g_texOf[g].insert(tx[i].tex); }
        for (uint32_t i = 0; i < op.streamCount; i++) if (sx[i].byteOffset) s.streamOff++;
        if (g_passesOf[g].size() < 200000) g_passesOf[g].insert(op.pass);
        auto sh = g_shaders.find(curPS); if (sh != g_shaders.end()) { auto m = g_matOfShader.find(sh->second.name); g_matsOf[g][m != g_matOfShader.end() ? m->second : sh->second.name]++; }
    }
    for (uint32_t i = 0; i < op.texCount; i++) if (tx[i].slot < 20 && tx[i].tex) { auto [it, nw] = g_tex.emplace(tx[i].tex, TEX[tx[i].slot]); if (!nw && it->second != TEX[tx[i].slot]) { s.texDiff++; it->second = TEX[tx[i].slot]; } }
    for (uint32_t i = 0; i < op.streamCount; i++) if (sx[i].index < 4) {
        const auto& S = STREAM[sx[i].index];
        auto [v, nv] = g_vb.emplace(sx[i].physical, S.id); if (!nv && v->second != S.id) { s.vbDiff++; g_kVb[op.group]++; v->second = S.id; }
        auto [t, nt] = g_stride.emplace(sx[i].stream, S.stride); if (!nt && t->second != S.stride) { s.vbDiff++; g_kStride[op.group]++; t->second = S.stride; }
        if (S.off != sx[i].byteOffset) s.offDiff++;
    }
    if (di) { auto [b, nb] = g_ib.emplace(op.indexPhysical, curIB); if (!nb && b->second != curIB) { s.vbDiff++; g_kIb[op.group]++; b->second = curIB; } }
    {   // constants of the op = what the D3D9 draw has
        const float* vc = (const float*)(sx + op.streamCount); const float* pc = vc + 4 * op.vsCount;
        bool cd = (op.vsCount && memcmp(vc, VSC[kSysRegs], 16u * op.vsCount)) || (op.psCount && memcmp(pc, PSC[kSysRegs], 16u * op.psCount));
        if (g_haveSys && (memcmp(g_sysVs, VSC, sizeof g_sysVs) || memcmp(g_sysPs, PSC, sizeof g_sysPs))) cd = true;
        if (cd) {   // diag: which registers
            const uint8_t g = op.group;
            for (uint32_t r = 0; r < kSysRegs; r++) { if (g_haveSys && memcmp(g_sysVs[r], VSC[r], 16)) g_cdVs[g][r]++; if (g_haveSys && memcmp(g_sysPs[r], PSC[r], 16)) g_cdPs[g][r]++; }
            for (uint32_t r = 0; r < op.vsCount && kSysRegs + r < 256; r++) if (memcmp(vc + 4 * r, VSC[kSysRegs + r], 16)) g_cdVs[g][kSysRegs + r]++;
            for (uint32_t r = 0; r < op.psCount && kSysRegs + r < 256; r++) if (memcmp(pc + 4 * r, PSC[kSysRegs + r], 16)) g_cdPs[g][kSysRegs + r]++;
        }
        s.constDiff += cd;
    }
    const bool dd = (op.indexed != 0) != (di != nullptr) || op.prim != (di ? di->type : prim) || op.primCount != (di ? di->primCount : count) || op.startIndex != (di ? di->startIndex : start)
                    || (di && (op.baseVertex != di->baseVertex || op.minVertex != di->minIndex || op.numVertices != di->numVertices));
    s.drawDiff += dd;
    return !dd;
}
// every op that can change what the bound targets hold ends the current shadow run (both copies must see the same writes)
void boundary() { if (g_run.active) endRun(); }
// called for each D3D9 draw (before it runs); true = skip it (the op drew instead)
bool onD3dDraw(const DrawIdxRec* di, uint32_t prim, uint32_t start, uint32_t count, void (*execIdx)(const DrawIdxRec&), void (*exec)(uint32_t, uint32_t, uint32_t)) {
    if (g_synth) { const uint8_t g = groupOfShader(curPS); if (g && g_mode[g]) synth(g, di, prim, start, count); }
    if (g_have && g_pendFrame != g_frame) { g_st[((const G_Draw*)g_pend.data())->group].unpaired++; g_have = false; }
    if (!g_have) {
        if (g_synthCheck && !g_synth) { const uint8_t g = groupOfShader(curPS);   // r7_synth would emit an op here, the DLL did not
            if (g && g_mode[g]) { g_scDraws++; g_scField[SC_EXTRA]++;
                { char b[64]; sprintf_s(b, " group %u prim %u count %u %s", g, prim, di ? di->primCount : count, di ? "indexed" : "plain");
                  scWhy("synth-extra-op", "vs " + scName(curVS) + " ps " + scName(curPS) + b); }
                if (g_scOut) { synthMake(g, di, prim, start, count, g_scBuf); scWriteOp(g, g_scBuf); }
                if (g_scLogged < 40) { g_scLogged++; Log("r7g synth-check: frame %u group %u ps %s: synth-extra-op (no DLL op for this draw)", g_frame, g,
                    g_shaders.count(curPS) ? g_shaders[curPS].name.c_str() : "?"); } } }
        boundary(); return false;
    }
    g_have = false;
    const G_Draw op = *(const G_Draw*)g_pend.data(); const uint8_t* tail = g_pend.data() + sizeof(G_Draw);
    if (g_synthCheck && !g_synth) synthCheck(op, tail, di, prim, start, count);   // (with r7_synth the pending op IS synth's)
    GStat& s = g_st[op.group]; s.paired++;
    // the op's group is the engine renderer that issued it (the GUI renderer also draws the tactical map with world
    // materials: textured_editor, tree, ...), the host's is the shader's material. A different group is still the same
    // draw when the op's pass key was already bound to exactly these shaders (DX11 09/12, main R7_B10_H1230: 11748 GUI map
    // draws fell back). Checked before learn(), which rebinds the pass on a difference.
    auto pk = g_pass.find(op.pass);
    const bool passSame = pk != g_pass.end() && pk->second.vs == curVS && pk->second.ps == curPS;
    const bool sameGroup = groupOfShader(curPS) == op.group || passSame;
    if (groupOfShader(curPS) != op.group) s.groupDiff++;
    const bool sameArgs = learn(s, op, tail, di, prim, start, count);
    const uint8_t mode = g_mode[op.group];
    if (mode == GM_SHADOW && g_every && g_frame % g_every == 0) {
        if (g_run.active && (g_run.group != op.group || memcmp(g_run.rt, RT, sizeof RT) || g_run.ds != DS)) endRun();
        if (!g_run.active) startRun(op.group);
        g_run.draws++;
        if (g_run.mats.size() < 300) { auto sh = g_shaders.find(curPS); const std::string n = sh != g_shaders.end() ? sh->second.name : "?"; if (g_run.mats.find(n) == std::string::npos) g_run.mats += " " + n; }
        g_r7Ovr = true; invalidateBinds();
        const bool ok = g_mutate == 3 ? true : drawFromOp(op, tail, execIdx, exec);   // 3: diagnostic, runs without the op draw
        g_r7Ovr = false; invalidateBinds();
        if (ok) s.shadowDraws++; else { s.fallback++; g_run.tainted = true; }   // the copy misses this draw: no verdict for the run
        return false;
    }
    boundary();
    // replace only the draw the op describes: an op whose engine draw produced no D3D9 draw (device lost etc.) must not
    // swallow the next, unrelated one
    if (mode == GM_REPLACE && sameGroup && sameArgs && op.group == G_POST && r7post::g_mode) {   // R7.4b: native post chain first (bsp_r4host_post.inl)
        auto sh = g_shaders.find(curPS);
        if (r7post::onPostDraw(op, tail, sh != g_shaders.end() ? sh->second.name.c_str() : "")) { s.replaced++; if (g_recRep) g_rep[{op.group, op.pass, curPS}]++; return true; }
    }
    if (mode == GM_REPLACE) { if (sameGroup && sameArgs && drawFromOp(op, tail, execIdx, exec)) { s.replaced++; if (g_recRep) { g_rep[{op.group, op.pass, curPS}]++; g_repMask[{op.group, op.pass, curPS}] |= g_curMask; } return true; }
        s.fallback++;
        static int fbLogged = 0;   // L 10/12: the first fallbacks with their reason (DX11: root cause, gate r7_fallback==0)
        if (fbLogged < 10) { fbLogged++;
            auto sv = g_shaders.find(curVS), sp = g_shaders.find(curPS);
            Log("r7g fallback #%d frame %u group %s op seq %u pass %08X: %s | vs %s ps %s (shader group %d) | rt 0x%X vp %ux%u",
                fbLogged, g_frame, GroupName(op.group), op.seq, op.pass,
                !sameGroup ? "group differs and the pass is not bound to these shaders" : !sameArgs ? "draw arguments differ" : (g_dfoWhy[0] ? g_dfoWhy : "drawFromOp false"),
                sv != g_shaders.end() ? sv->second.name.c_str() : "?", sp != g_shaders.end() ? sp->second.name.c_str() : "?", (int)groupOfShader(curPS),
                (unsigned)RT[0], (unsigned)VP.Width, (unsigned)VP.Height); } }
    return false;
}
}  // namespace r7gh
