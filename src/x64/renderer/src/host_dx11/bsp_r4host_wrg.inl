// bsp_r4host_wrg.inl (DX11 09/12 16:30, CHUA THU in game) - white-rect guard, included by bsp_r4host.cpp after the r7g pass.
// The user saw a large opaque pure-white rectangle on main (B-17 view, Training Ground), with r7g gui=replace (hosts 1420/1530).
// Every N frames ([v] white_guard=N, default 30, 0 = off) a compute pass over the frame that is shown (after the GUI, before
// Present) counts the pixels that are exactly white (rgb >= 0.998, every 4th pixel each way) and their bounding box. The result is
// read back a few frames later without stalling (D3D11_MAP_FLAG_DO_NOT_WAIT). A hit is > 2% of the screen white with the box
// more than 80% filled (a solid rectangle; sky and clouds are not exact white over a solid box). Two hits in a row = an event:
//   - log "white-rect guard: event ..." with the box and the r7g modes, and the engine passes replaced in the checked frame;
//   - dump analysis\whiterect\<time>_f<frame>\frame.png + replaced.tsv (at most 5 dumps per session);
//   - [v] white_heal=1 (default 0 since 16:30, user: keep the white visible for debugging): every r7g group in replace mode and post_native go back to the D3D9 records for the rest of
//     the session. An event after that means the white does not come from an r7g replace draw (logged as such).
// COMP r7.whiterect: calls = checks, fallback = 1 once healed, bad = events (MOD/native/COMP_LINE.md; the pipeline wants 0).
#include "wrg_bigblock.h"   // BigBlockIndex (L 11/12)
namespace wrg {
int g_every = 30, g_heal = 0, g_test = 0;   // g_test ([v] white_test): 1 = every pixel counts as white (big event path), 2 = every 16x16 tile counts as white, big rule unchanged (small-block path)
static const char* kCs = R"(
Texture2D<float4> t : register(t0); RWByteAddressBuffer o : register(u0);
cbuffer C : register(b0) { uint W, H, S; float T; };
[numthreads(16, 16, 1)] void main(uint3 id : SV_DispatchThreadID) {
    uint x = id.x * S, y = id.y * S; if (x >= W || y >= H) return;
    float4 c = t.Load(int3(x, y, 0)); float th = abs(T);   // T < 0: alpha must be white too (texture report)
    if (all(c.rgb >= th) && (T >= 0 || c.a >= th)) { uint d; o.InterlockedAdd(0, 1, d); o.InterlockedMin(4, x, d); o.InterlockedMin(8, y, d); o.InterlockedMax(12, x, d); o.InterlockedMax(16, y, d); }
})";
// DX11 09/12 18:00 (user: "lon hon 4 hay 16 pixels"): small-block mode. Bit per side x side tile ([v] white_min_side, default 4)
// whose every pixel is exact white; the CPU joins set tiles into 4-connected blocks and keeps the axis-aligned solid ones:
// fill >= [v] white_fill % (default 95) of the box, both sides >= white_min_side, area >= [v] white_min_px (default 16).
// A block seen again (overlapping) at the next check = "SMALL white block event" (log + dump; not counted in COMP bad).
static const char* kCsBits = R"(
Texture2D<float4> t : register(t0); RWByteAddressBuffer o : register(u1);
cbuffer C : register(b0) { uint W, H, S; float T; float T2; uint side, TW, TH; };
[numthreads(8, 8, 1)] void main(uint3 id : SV_DispatchThreadID) {
    if (id.x >= TW || id.y >= TH) return;
    uint x0 = id.x * side, y0 = id.y * side;
    for (uint y = 0; y < side; y++) for (uint x = 0; x < side; x++) if (!all(t.Load(int3(x0 + x, y0 + y, 0)).rgb >= T2)) return;
    uint bit = id.y * TW + id.x, d; o.InterlockedOr((bit >> 5) * 4, 1u << (bit & 31), d);
})";
int g_minSide = 4, g_minPx = 16, g_fillPct = 95;
// DX11 09/12 19:30 (B17T3: white stays after heal -> drawn by a D3D9 record, GUI textures/constants normal): on the first big
// event, the host's own frame dump (every command + every draw's state, a pixel probe after each draw, a PNG of each target
// when it changes, max 80) runs on the next frame with the probe inside the white box -> the draw / clear / copy that turns
// that pixel white is the line before the probe reads FF FF FF. [v] white_dump=0 turns it off. Output: host log + <dump>/frame_dump/.
int g_frameDump = 1; bool g_frameDumped;
// L 10/12 (user 148_trn_whitebox: 12x12 white at the top-left of "Training Ground Progress", TRN3): [v] white_dump_small=N arms
// the same frame dump for a SMALL block whose sides are both >= N px (0 = off, default), probe at the block's centre.
int g_dumpSmall = 0;
constexpr uint32_t kBitBytes = 1u << 20;   // bit buffer capacity: 8M tiles
constexpr uint32_t kStep = 4, kSlots = 3;
ComPtr<ID3D11ComputeShader> cs, csBits; ComPtr<ID3D11Buffer> buf, cb, stage[kSlots], bits, bitStage[kSlots]; ComPtr<ID3D11UnorderedAccessView> uav, bitUav;
uint32_t stSide[kSlots], stTW[kSlots], stTH[kSlots];
struct Blk { uint32_t x0, y0, x1, y1, tiles; };
std::vector<Blk> g_prevBlocks;
// DX11 09/12 19:00 (B17T2: big white GUI panel for a whole mission after the device reset, every op field = D3D9): on a white event,
// record every texture the GUI-group draws of the NEXT frame bind (D3D9 path and op path alike: hooked in prepareDraw), then
// report each one: desc, usage/pool, uploads, never-uploaded levels, texhd replacement, and the share of exact-white texels
// (+ PNG when BGRA8) -> whiterect\<dump>\gui_textures.tsv. A texture that is ~100% white is the panel's source.
bool g_recTex, g_pendingHeal; uint32_t g_texArmFrame = 0xFFFFFFFFu, g_texReports; fs::path g_lastDir;
std::map<uint32_t, std::map<std::string, uint32_t>> g_texUse; uint64_t g_texDraws;
std::map<std::string, uint32_t> g_constUse;   // gui ps + c77..c84 (cOverbrightFactor, cLowColor, cHighColor, cBlendFactor, cClip.. in guidefault_point/guifontbilinear)
ComPtr<ID3D11Buffer> stageSync;
void noteDraw(const char* psName) {
    if (r7gh::groupOfShader(curPS) != 3) return;   // gui
    g_texDraws++;
    if (g_constUse.size() < 300) { char k[400]; const float* c = PSC[77];
        snprintf(k, sizeof k, "%s c77 %.3g | c78 %.3g %.3g %.3g %.3g | c79 %.3g %.3g %.3g %.3g | c80 %.3g | c81 %.3g | tex0 %s", psName, c[0], c[4], c[5], c[6], c[7], c[8], c[9], c[10], c[11], c[12], c[16],
            TEX[0] ? texDesc(TEX[0]).c_str() : "-"); g_constUse[k]++; }
    const uint32_t use = (r7gh::texUse(curPS) & 0xFFFFu) | ((r7gh::texUse(curVS) & 0xFu) << 16);   // only textures the shaders sample
    for (int i = 0; i < 20; i++) if (TEX[i] && ((use >> i) & 1) && g_texUse.size() < 400) g_texUse[TEX[i]][std::string(psName) + "/s" + std::to_string(i)]++;
}
static double whiteShare(Res* r) {   // exact-white texels of mip 0 (every texel), -1 = cannot tell
    if (!r || !r->tex || r->fm.depth || r->type == RT_CUBE || r->type == RT_VOLUME || !r->w11 || !r->h11) return -1;
    ID3D11Resource* t = nullptr; ID3D11ShaderResourceView* v = nullptr; if (!resolve(r, &t, &v) || !v) return -1;
    if (!stageSync) { D3D11_BUFFER_DESC s{64, D3D11_USAGE_STAGING, 0, D3D11_CPU_ACCESS_READ, 0, 0}; if (FAILED(dev->CreateBuffer(&s, nullptr, &stageSync))) return -1; }
    const float thr = -0.998f; uint32_t tb; memcpy(&tb, &thr, 4);
    const uint32_t z[16] = {0, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0, 0, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0, 0, 0, 0, 0, 0, 0}; uint32_t c[8] = {r->w11, r->h11, 1, tb, tb, 1, 0, 0};
    ctx->UpdateSubresource(buf.Get(), 0, nullptr, z, 0, 0); ctx->UpdateSubresource(cb.Get(), 0, nullptr, c, 0, 0);
    ctx->CSSetShader(cs.Get(), nullptr, 0); ctx->CSSetConstantBuffers(0, 1, cb.GetAddressOf());
    ctx->CSSetShaderResources(0, 1, &v); ctx->CSSetUnorderedAccessViews(0, 1, uav.GetAddressOf(), nullptr);
    ctx->Dispatch((r->w11 + 15) / 16, (r->h11 + 15) / 16, 1);
    ID3D11UnorderedAccessView* nu = nullptr; ID3D11ShaderResourceView* ns = nullptr;
    ctx->CSSetUnorderedAccessViews(0, 1, &nu, nullptr); ctx->CSSetShaderResources(0, 1, &ns); ctx->CSSetShader(nullptr, nullptr, 0);
    ctx->CopyResource(stageSync.Get(), buf.Get());
    D3D11_MAPPED_SUBRESOURCE m; if (FAILED(ctx->Map(stageSync.Get(), 0, D3D11_MAP_READ, 0, &m))) return -1;
    uint32_t n; memcpy(&n, m.pData, 4); ctx->Unmap(stageSync.Get(), 0);
    return n / (double(r->w11) * r->h11);
}
static void heal();
static void texReport() {
    g_recTex = false; g_texReports++;
    Log("white-rect guard: GUI textures of frame %u (%llu gui draws, %zu textures):", g_texArmFrame + 1, (unsigned long long)g_texDraws, g_texUse.size());
    std::error_code ec; fs::create_directories(g_lastDir, ec);
    std::ofstream f(g_lastDir / "gui_textures.tsv");
    f << "# white_share = texels of mip 0 with rgba all >= 0.998 (opaque exact white)" << std::endl;
    f << "tex\tdesc\tusage\tpool\tlevels\tuploads\tupMask\tcopiesIn\ttexhd\twhite_share\tused_by\n";
    std::vector<std::pair<double, uint32_t>> order;
    for (auto& [id, u] : g_texUse) order.push_back({whiteShare(res(id)), id});
    std::sort(order.begin(), order.end(), [](auto& a, auto& b) { return a.first > b.first; });
    int logged = 0;
    for (auto& [w, id] : order) {
        Res* r = res(id); std::string by; for (auto& [k, n] : g_texUse[id]) by += (by.empty() ? "" : " ") + k + "x" + std::to_string(n);
        char line[512]; snprintf(line, sizeof line, "%u\t%s\t%X\t%u\t%u\t%u\t%llX\t%u\t%d\t%.4f\t", id, texDesc(id).c_str(), r ? r->usage : 0, r ? r->pool : 0, r ? r->levels : 0,
            r ? r->uploads : 0, r ? (unsigned long long)r->upMask : 0ull, r ? r->copiesIn : 0, r && r->hdSrv ? 1 : 0, w);
        f << line << by << "\n";
        if (logged < 12 && (w > 0.5 || logged < 4)) { logged++; Log("white-rect guard:   tex %s white %.1f%% usage %X pool %u uploads %u upMask %llX copiesIn %u texhd %d, used by %s", texDesc(id).c_str(), 100.0 * w,
            r ? r->usage : 0, r ? r->pool : 0, r ? r->uploads : 0, r ? (unsigned long long)r->upMask : 0ull, r ? r->copiesIn : 0, r && r->hdSrv ? 1 : 0, by.substr(0, 300).c_str()); }
        if (r && w > 0.5 && r->fm.lin == DXGI_FORMAT_B8G8R8A8_UNORM && r->samples <= 1) savePNG(r, (g_lastDir / ("tex_" + std::to_string(id) + ".png")).string());
    }
    {   std::ofstream fc(g_lastDir / "gui_consts.tsv"); fc << "draws\tps c77 (overbright: 1 = exact white) | c78 low colour | c79 high colour | c80 blend | c81 clip | tex0\n";
        int n = 0; for (auto& [k, c] : g_constUse) { fc << c << "\t" << k << "\n"; const float ob = (float)atof(k.c_str() + k.find(" c77 ") + 5);
            if (ob > 0.5f && n < 8) { n++; Log("white-rect guard:   OVERBRIGHT gui draws x%u: %s", c, k.c_str()); } }
        Log("white-rect guard:   %zu distinct gui ps/constant sets in that frame, %d with c77 > 0.5 (gui_consts.tsv)", g_constUse.size(), n); g_constUse.clear(); }
    g_texUse.clear(); g_texDraws = 0;
    if (g_pendingHeal) { g_pendingHeal = false; heal(); }
}

uint32_t stFrame[kSlots], stW[kSlots], stH[kSlots]; bool stBusy[kSlots], g_failed, g_init, g_healed;
std::map<std::tuple<uint8_t, uint32_t, uint32_t>, uint32_t> g_snap[kSlots], g_snapMask[kSlots];
uint32_t g_smallDumps;   // own quota (3): HUD text / compass ticks fire small events from frame 30 (B18), they must not use the 5 big-event dumps
uint64_t g_checks, g_hits, g_events, g_eventsAfterHeal, g_smallHits, g_smallEvents, g_bigFromBlocks; uint32_t g_consec, g_sconsec, g_lastEvent = 0xFFFFFFFFu, g_lastSmall = 0xFFFFFFFFu, g_dumps;

static bool init() {
    g_init = true;
    ComPtr<ID3DBlob> b = compileSrc(kCs, "cs_5_0", "white_rect_guard");
    if (!b || FAILED(dev->CreateComputeShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, &cs))) return false;
    ComPtr<ID3DBlob> b2 = compileSrc(kCsBits, "cs_5_0", "white_rect_guard_bits");
    if (!b2 || FAILED(dev->CreateComputeShader(b2->GetBufferPointer(), b2->GetBufferSize(), nullptr, &csBits))) return false;
    D3D11_BUFFER_DESC bd{kBitBytes, D3D11_USAGE_DEFAULT, D3D11_BIND_UNORDERED_ACCESS, 0, D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS, 0};
    if (FAILED(dev->CreateBuffer(&bd, nullptr, &bits))) return false;
    D3D11_UNORDERED_ACCESS_VIEW_DESC bu{}; bu.Format = DXGI_FORMAT_R32_TYPELESS; bu.ViewDimension = D3D11_UAV_DIMENSION_BUFFER; bu.Buffer.NumElements = kBitBytes / 4; bu.Buffer.Flags = D3D11_BUFFER_UAV_FLAG_RAW;
    if (FAILED(dev->CreateUnorderedAccessView(bits.Get(), &bu, &bitUav))) return false;
    D3D11_BUFFER_DESC bs{kBitBytes, D3D11_USAGE_STAGING, 0, D3D11_CPU_ACCESS_READ, 0, 0};
    for (auto& st : bitStage) if (FAILED(dev->CreateBuffer(&bs, nullptr, &st))) return false;
    D3D11_BUFFER_DESC d{64, D3D11_USAGE_DEFAULT, D3D11_BIND_UNORDERED_ACCESS, 0, D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS, 0};
    if (FAILED(dev->CreateBuffer(&d, nullptr, &buf))) return false;
    D3D11_UNORDERED_ACCESS_VIEW_DESC u{}; u.Format = DXGI_FORMAT_R32_TYPELESS; u.ViewDimension = D3D11_UAV_DIMENSION_BUFFER; u.Buffer.NumElements = 16; u.Buffer.Flags = D3D11_BUFFER_UAV_FLAG_RAW;
    if (FAILED(dev->CreateUnorderedAccessView(buf.Get(), &u, &uav))) return false;
    D3D11_BUFFER_DESC c{32, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0};
    if (FAILED(dev->CreateBuffer(&c, nullptr, &cb))) return false;
    D3D11_BUFFER_DESC s{64, D3D11_USAGE_STAGING, 0, D3D11_CPU_ACCESS_READ, 0, 0};
    for (auto& st : stage) if (FAILED(dev->CreateBuffer(&s, nullptr, &st))) return false;
    Log("white-rect guard: on, every %d frames, heal %d; small blocks: side >= %d px, area >= %d px, fill >= %d%%%s", g_every, g_heal, g_minSide, g_minPx, g_fillPct,
        g_test == 1 ? " - TEST 1: every pixel counts as white" : g_test == 2 ? " - TEST 2: every small tile counts as white" : "");
    return true;
}

static std::string maskNames(uint32_t m) {
    static const char* kn[] = {"texture", "stream", "ib", "const", "shader", "decl", "rs", "ss", "freq"}; std::string r;
    for (int i = 0; i < 9; i++) if ((m >> i) & 1) r += (r.empty() ? "" : ",") + std::string(kn[i]);
    return r.empty() ? "-" : r;
}
// DX11 12/12 (A19i USN01: SMALL 12x4 block = the selected target's ship icon, which the minimap draws white): attribution.
// On a SMALL event, the next frame reads the block-centre pixel of the back buffer after every draw INTO the back buffer
// (GUI and post: about 100 draws, one 1x1 staging read each, that frame only) and keeps the last draw that turned it exact white.
// That draw is from a GUI-group pass whose pixel shader samples a texture with exact-white texels -> HUD art drawn by the game
// (white_small_hud). Anything else (scene/post writer, an untextured GUI quad such as guicursor, no draw = clear/copy)
// -> white_small_unexplained, the case that needs a look. Pass-based, so it holds for any resolution and HUD layout.
// [v] white_attr=1 turns it on (default 0).
int g_attr = 0;   // default 0 (rule: new flags off); test copies set [v] white_attr=1
bool g_attrOn, g_attrPending, g_attrWasWhite; int g_attrX = -1, g_attrY = -1, g_attrGroup = -1; uint32_t g_attrFrame, g_attrRuns, g_attrTex, g_attrDraw, g_attrUse;
std::string g_attrPs, g_attrBlk, g_curPs; uint32_t g_curTex0, g_curUse0; int g_curGroup;
uint64_t g_smallHud, g_smallUnexpl;
ComPtr<ID3D11Texture2D> g_attrStg; DXGI_FORMAT g_attrStgFmt = DXGI_FORMAT_UNKNOWN;
// Reads the probe pixel of surface `surf` (0 = not readable): 1 = exact white, -1 = other.
static int attrRead(uint32_t surf) {
    SurfRef s; Res* r = surfRes(surf, &s);
    if (!r || !r->tex || r->type == RT_CUBE || r->type == RT_VOLUME) return 0;
    const UINT w = std::max(1u, r->w >> s.level), h = std::max(1u, r->h >> s.level);
    if (g_attrX < 0 || (UINT)g_attrX >= w || (UINT)g_attrY >= h) return 0;
    D3D11_TEXTURE2D_DESC td; ((ID3D11Texture2D*)r->tex.Get())->GetDesc(&td);
    if (!g_attrStg || g_attrStgFmt != td.Format) {
        td.Width = td.Height = 1; td.MipLevels = td.ArraySize = 1; td.SampleDesc = {1, 0}; td.Usage = D3D11_USAGE_STAGING; td.BindFlags = 0; td.CPUAccessFlags = D3D11_CPU_ACCESS_READ; td.MiscFlags = 0;
        g_attrStg.Reset(); if (FAILED(dev->CreateTexture2D(&td, nullptr, &g_attrStg))) return 0; g_attrStgFmt = td.Format;
    }
    // MSAA back buffer: resolve() refreshes r->resolved (the resolve cache, when on, is keyed by rsvDirty, set by every draw
    // to the source, so a later real resolve in the frame never reuses this mid-frame copy stale)
    ID3D11Resource* rtex = nullptr; ID3D11ShaderResourceView* rsrv = nullptr; if (!resolve(r, &rtex, &rsrv)) return 0;
    D3D11_BOX b{(UINT)g_attrX, (UINT)g_attrY, 0, (UINT)g_attrX + 1, (UINT)g_attrY + 1, 1};
    ctx->CopySubresourceRegion(g_attrStg.Get(), 0, 0, 0, 0, rtex, D3D11CalcSubresource(s.level, s.face, r->levels), &b);
    D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(g_attrStg.Get(), 0, D3D11_MAP_READ, 0, &ms))) return 0;
    bool white;
    if (r->fmt == D3DFMT_A16B16G16R16F) { const uint16_t* q = (const uint16_t*)ms.pData; white = half2f(q[0]) >= 0.998f && half2f(q[1]) >= 0.998f && half2f(q[2]) >= 0.998f; }
    else { const uint8_t* p = (const uint8_t*)ms.pData; white = p[0] == 0xFF && p[1] == 0xFF && p[2] == 0xFF; }
    ctx->Unmap(g_attrStg.Get(), 0);
    return white ? 1 : -1;
}
// L review 12/12: a clear / copy / StretchRect / resolve into the back buffer can turn the pixel white between draws. So the pixel
// is read BEFORE each back-buffer draw too: white before but not after the previous draw = a non-draw write (blamed as
// "<non-draw write>", group none -> unexplained), and a draw is blamed only when the pixel was not white before it and is after.
// Known limit: overdraw white-on-white (e.g. an untextured guicursor quad over a white icon) keeps the blame on the first writer;
// neither read can see it. whiteShare is over the whole s0 texture (an atlas with any white texel passes).
static void attrNonDraw(int white) {
    if (white > 0 && !g_attrWasWhite) { g_attrPs = "<non-draw write: clear / copy / resolve>"; g_attrTex = g_attrUse = 0; g_attrGroup = r7g::G_NONE; g_attrDraw = g_frameDraws; }
    if (white < 0) g_attrPs.clear();
    if (white) g_attrWasWhite = white > 0;
}
void attrNote(const char* psName) {   // prepareDraw, attribution frame only, before the draw is issued
    if (RT[0] != kIdBackBuffer) return;
    attrNonDraw(attrRead(kIdBackBuffer));
    g_curPs = psName; g_curTex0 = TEX[0]; g_curUse0 = r7gh::texUse(curPS) & 1u; g_curGroup = r7gh::groupOfShader(curPS); g_attrPending = true;
}
void attrAfterDraw() {   // after the draw that attrNote saw
    g_attrPending = false;
    const int w = attrRead(kIdBackBuffer); if (!w) return;
    const bool white = w > 0;
    if (white && !g_attrWasWhite) { g_attrPs = g_curPs; g_attrTex = g_curTex0; g_attrUse = g_curUse0; g_attrGroup = g_curGroup; g_attrDraw = g_frameDraws; }
    if (!white) g_attrPs.clear();
    g_attrWasWhite = white;
}
static void attrFinish() {
    g_attrOn = g_attrPending = false;
    attrNonDraw(attrRead(kIdBackBuffer));   // a write after the last back-buffer draw of the frame
    const double ws = g_attrUse && g_attrTex ? whiteShare(res(g_attrTex)) : -1;
    if (!g_attrPs.empty() && g_attrGroup == r7g::G_GUI && ws > 0) {
        g_smallHud++;
        Log("white-rect guard: SMALL block%s = HUD art: draw %u (%s, s0 %s with %.2f%% exact-white texels) turns the probe %d,%d white - drawn white by the game, not a defect",
            g_attrBlk.c_str(), g_attrDraw, g_attrPs.c_str(), texDesc(g_attrTex).c_str(), 100.0 * ws, g_attrX, g_attrY);
    } else {
        g_smallUnexpl++;
        Log("white-rect guard: SMALL block%s NOT explained as HUD art: last white writer %s (group %d, s0 %s, sampled %u, exact-white texels %.2f%%) at probe %d,%d - look at the dump",
            g_attrBlk.c_str(), g_attrPs.empty() ? "none (still white before the first back-buffer draw, or not white on that frame)" : g_attrPs.c_str(), g_attrGroup,
            g_attrTex ? texDesc(g_attrTex).c_str() : "-", g_attrUse, ws < 0 ? -1.0 : 100.0 * ws, g_attrX, g_attrY);
    }
}

static void event(Res* bb, int slot, const uint32_t* u, double frac, double fill, bool isSmall = false, const std::vector<Blk>* blks = nullptr) {
    std::string bl; if (blks) for (size_t k = 0; k < blks->size() && k < 12; k++) { const Blk& q = (*blks)[k]; char t[64]; snprintf(t, sizeof t, " %u,%u-%u,%u(%ux%u)", q.x0, q.y0, q.x1, q.y1, q.x1 - q.x0 + 1, q.y1 - q.y0 + 1); bl += t; }
    if (isSmall) {
        g_smallEvents++; g_lastSmall = stFrame[slot];
        Log("white-rect guard: SMALL white block event %llu, frame %u: %zu solid exact-white block(s) seen at 2 checks:%s; r7g modes terrain %u weather %u gui %u post %u (not counted in COMP bad)",
            (unsigned long long)g_smallEvents, stFrame[slot], blks ? blks->size() : 0, bl.c_str(), r7gh::g_mode[1], r7gh::g_mode[2], r7gh::g_mode[3], r7gh::g_mode[4]);
    } else {
    g_events++; g_lastEvent = stFrame[slot]; if (g_healed) g_eventsAfterHeal++;
    Log("white-rect guard: event %llu, frame %u: %.1f%% of the %ux%u frame exact white, box %u,%u-%u,%u fill %.2f; r7g modes terrain %u weather %u gui %u post %u, post_native %d%s",
        (unsigned long long)g_events, stFrame[slot], 100.0 * frac, stW[slot], stH[slot], u[1], u[2], u[3], u[4], fill,
        r7gh::g_mode[1], r7gh::g_mode[2], r7gh::g_mode[3], r7gh::g_mode[4], r7post::g_mode, g_healed ? " - r7g replace is already off: the white does NOT come from an r7g replace draw" : "");
    }
    g_lastDir.clear();
    std::vector<std::pair<uint32_t, std::tuple<uint8_t, uint32_t, uint32_t>>> v;
    for (auto& [k, n] : g_snap[slot]) v.push_back({n, k});
    std::sort(v.begin(), v.end(), [](auto& a, auto& b) { return a.first > b.first; });
    auto psName = [](uint32_t id) { auto s = g_shaders.find(id); return s != g_shaders.end() ? s->second.name : std::string("?"); };
    std::string top, bad; for (size_t i = 0; i < v.size() && i < 8; i++) top += " " + std::string(r7g::GroupName(std::get<0>(v[i].second))) + "/" + psName(std::get<2>(v[i].second)) + "x" + std::to_string(v[i].first);
    for (auto& [n, k] : v) { const uint32_t m = g_snapMask[slot][k]; if (m) { char p[16]; snprintf(p, sizeof p, "%08X", std::get<1>(k)); bad += " " + std::string(r7g::GroupName(std::get<0>(k))) + "/" + p + "/" + psName(std::get<2>(k)) + "x" + std::to_string(n) + "[" + maskNames(m) + "]"; } }
    Log("white-rect guard: %zu engine passes replaced in that frame:%s", v.size(), top.c_str());
    Log("white-rect guard: replaced with op state != D3D9 state in that frame:%s", bad.empty() ? " none" : bad.substr(0, 1500).c_str());
    if (isSmall ? g_smallDumps < 3 : g_dumps < 5) {
        char ts[32]; SYSTEMTIME t; GetLocalTime(&t); snprintf(ts, sizeof ts, isSmall ? "%04u%02u%02u_%02u%02u%02u_f%u_small" : "%04u%02u%02u_%02u%02u%02u_f%u", t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond, stFrame[slot]);
        std::error_code ec; const fs::path dir = g_out / "whiterect" / ts; fs::create_directories(dir, ec); g_lastDir = dir;
        const bool png = bb && savePNG(bb, (dir / "frame.png").string());
        std::ofstream f(dir / "replaced.tsv");
        if (isSmall) f << "# white-rect guard frame " << stFrame[slot] << " SMALL blocks (x0,y0-x1,y1 in frame pixels, crop frame.png there):" << bl << "\n";
        else f << "# white-rect guard frame " << stFrame[slot] << " box " << u[1] << "," << u[2] << "-" << u[3] << "," << u[4] << " fill " << fill << " white " << frac << "\n";
        f << "group\tpass\tps\tdraws\top_state_differs\n";
        for (auto& [n, k] : v) { char p[16]; snprintf(p, sizeof p, "%08X", std::get<1>(k)); f << r7g::GroupName(std::get<0>(k)) << "\t" << p << "\t" << psName(std::get<2>(k)) << "\t" << n << "\t" << maskNames(g_snapMask[slot][k]) << "\n"; }
        (isSmall ? g_smallDumps : g_dumps)++; Log("white-rect guard: dump %s (frame.png %s, taken %u frames after the check)", dir.string().c_str(), png ? "written" : "NOT written", g_frame - stFrame[slot]);
    }
    if (isSmall && g_attr && !g_attrOn && blks && !blks->empty() && g_attrRuns < 16) {   // DX11 12/12: attribution of the biggest block (next frame)
        const Blk* ab = &(*blks)[0]; for (const Blk& q : *blks) if (q.tiles > ab->tiles) ab = &q;
        Res* b0 = res(kIdBackBuffer); const uint32_t px = (ab->x0 + ab->x1) / 2, py = (ab->y0 + ab->y1) / 2;
        g_attrX = b0 && stW[slot] ? (int)((uint64_t)px * b0->w / stW[slot]) : (int)px; g_attrY = b0 && stH[slot] ? (int)((uint64_t)py * b0->h / stH[slot]) : (int)py;
        char t[96]; snprintf(t, sizeof t, " %u,%u-%u,%u (frame %u)", ab->x0, ab->y0, ab->x1, ab->y1, stFrame[slot]); g_attrBlk = t;
        g_attrOn = true; g_attrPending = g_attrWasWhite = false; g_attrPs.clear(); g_attrTex = g_attrUse = g_attrDraw = 0; g_attrGroup = -1; g_attrFrame = g_frame; g_attrRuns++;
    }
    const Blk* sb = nullptr;   // small block for the probe: the biggest with both sides >= white_dump_small
    if (isSmall && g_dumpSmall > 0 && blks) for (const Blk& q : *blks)
        if (q.x1 - q.x0 + 1 >= (uint32_t)g_dumpSmall && q.y1 - q.y0 + 1 >= (uint32_t)g_dumpSmall && (!sb || q.tiles > sb->tiles)) sb = &q;
    if ((!isSmall || sb) && g_frameDump && !g_frameDumped && !g_dump) {
        g_frameDumped = true; Res* b0 = res(kIdBackBuffer);
        const uint32_t px = sb ? (sb->x0 + sb->x1) / 2 : u[1] + (u[3] - u[1]) / 4, py = sb ? (sb->y0 + sb->y1) / 2 : u[2] + (u[4] - u[2]) / 4;   // big: a quarter in, clear of centred banners / text
        g_wrgProbeX = b0 && stW[slot] ? (int)((uint64_t)px * b0->w / stW[slot]) : (int)px; g_wrgProbeY = b0 && stH[slot] ? (int)((uint64_t)py * b0->h / stH[slot]) : (int)py;
        std::error_code ec; const fs::path dd = (g_lastDir.empty() ? g_analysis / "whiterect" : g_lastDir) / "frame_dump"; fs::create_directories(dd, ec); g_dumpDir = dd.string();
        g_dump = 2; Log("white-rect guard: frame dump armed (next frame), probe %d,%d of the back buffer (%u,%u of the checked %ux%u frame) -> %s", g_wrgProbeX, g_wrgProbeY, px, py, stW[slot], stH[slot], g_dumpDir.c_str());
    }
    // 09/12 19:00 (B18): small HUD blocks must not use up the reports of a big panel.
    // claude3 WP1012 fix (merged by L 10/12): since host 1910 the arming statements sat INSIDE this comment, so g_recTex was never
    // set and gui_textures.tsv / gui_consts.tsv were never written. They are code again.
    if (!isSmall && g_texReports < 4 && !g_recTex) {
        g_recTex = true; g_texArmFrame = g_frame; g_texUse.clear(); g_constUse.clear(); g_texDraws = 0;
        if (g_lastDir.empty()) { char ts[40]; SYSTEMTIME t; GetLocalTime(&t); snprintf(ts, sizeof ts, "%04u%02u%02u_%02u%02u%02u_f%u_tex", t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond, stFrame[slot]); g_lastDir = g_out / "whiterect" / ts; } }   // B20.9: g_out, as the dumps above (not the package folder)
    if (g_heal && !g_healed && !isSmall && g_recTex) { g_pendingHeal = true; return; }
    if (g_heal && !g_healed && !isSmall) {
        g_healed = true; std::string gs;
        for (int g = 1; g < r7g::G_COUNT; g++) if (r7gh::g_mode[g] == r7g::GM_REPLACE) { r7gh::g_mode[g] = 0; gs += std::string(" ") + r7g::GroupName((uint8_t)g); }
        const int pn = r7post::g_mode; r7post::g_mode = 0;
        Log("white-rect guard: heal - r7g replace groups%s and post_native %d -> D3D9 records for the rest of the session", gs.empty() ? " (none)" : gs.c_str(), pn);
    }
}

static void heal() {
    if (g_healed) return;
    g_healed = true; std::string gs;
    for (int g = 1; g < r7g::G_COUNT; g++) if (r7gh::g_mode[g] == r7g::GM_REPLACE) { r7gh::g_mode[g] = 0; gs += std::string(" ") + r7g::GroupName((uint8_t)g); }
    const int pn = r7post::g_mode; r7post::g_mode = 0;
    Log("white-rect guard: heal - r7g replace groups%s and post_native %d -> D3D9 records for the rest of the session", gs.empty() ? " (none)" : gs.c_str(), pn);
}
void onPresent(Res* bb, ID3D11ShaderResourceView* srv) {
    if (g_recTex && g_frame != g_texArmFrame) texReport();
    if (g_attrOn && g_frame != g_attrFrame) attrFinish();   // the frame after the arming present has been drawn
    r7gh::g_recRep = g_every > 0 && !g_failed;
    if (!r7gh::g_recRep) { r7gh::g_rep.clear(); return; }
    if (!g_init && !init()) { g_failed = true; Log("white-rect guard: init failed - off"); r7gh::g_rep.clear(); return; }
    for (uint32_t i = 0; i < kSlots; i++) if (stBusy[i]) {
        D3D11_MAPPED_SUBRESOURCE m; const HRESULT hr = ctx->Map(stage[i].Get(), 0, D3D11_MAP_READ, D3D11_MAP_FLAG_DO_NOT_WAIT, &m);
        if (hr == DXGI_ERROR_WAS_STILL_DRAWING) { if (g_frame - stFrame[i] > 120) stBusy[i] = false; continue; }
        stBusy[i] = false; if (FAILED(hr)) continue;
        uint32_t u[10]; memcpy(u, m.pData, sizeof u); ctx->Unmap(stage[i].Get(), 0);
        std::vector<Blk> blks; const uint32_t TW = stTW[i], TH = stTH[i], sd = stSide[i];
        D3D11_MAPPED_SUBRESOURCE mb;
        if (TW && SUCCEEDED(ctx->Map(bitStage[i].Get(), 0, D3D11_MAP_READ, 0, &mb))) {
            const uint32_t* w = (const uint32_t*)mb.pData; const uint32_t n = TW * TH;
            std::vector<uint8_t> seen; std::vector<uint32_t> q;
            for (uint32_t wi = 0; wi < (n + 31) / 32 && blks.size() < 64; wi++) if (w[wi]) for (uint32_t bi = 0; bi < 32; bi++) {
                const uint32_t t0 = wi * 32 + bi; if (t0 >= n || !((w[wi] >> bi) & 1)) continue;
                if (seen.empty()) seen.assign(n, 0);
                if (seen[t0]) continue;
                Blk k{t0 % TW, t0 / TW, t0 % TW, t0 / TW, 0}; q.assign(1, t0); seen[t0] = 1;
                while (!q.empty() && k.tiles < 200000) {
                    const uint32_t c = q.back(); q.pop_back(); k.tiles++;
                    const uint32_t cx = c % TW, cy = c / TW;
                    k.x0 = std::min(k.x0, cx); k.x1 = std::max(k.x1, cx); k.y0 = std::min(k.y0, cy); k.y1 = std::max(k.y1, cy);
                    const uint32_t nb[4] = {cx ? c - 1 : ~0u, cx + 1 < TW ? c + 1 : ~0u, cy ? c - TW : ~0u, cy + 1 < TH ? c + TW : ~0u};
                    for (uint32_t m2 : nb) if (m2 != ~0u && !seen[m2] && ((w[m2 >> 5] >> (m2 & 31)) & 1)) { seen[m2] = 1; q.push_back(m2); }
                }
                const uint32_t bw = (k.x1 - k.x0 + 1) * sd, bh = (k.y1 - k.y0 + 1) * sd;
                const double fl = double(k.tiles) / ((k.x1 - k.x0 + 1) * double(k.y1 - k.y0 + 1));
                if (fl * 100.0 >= g_fillPct && bw >= (uint32_t)g_minSide && bh >= (uint32_t)g_minSide && double(k.tiles) * sd * sd >= g_minPx)
                    blks.push_back({k.x0 * sd, k.y0 * sd, (k.x1 + 1) * sd - 1, (k.y1 + 1) * sd - 1, k.tiles});
            }
            ctx->Unmap(bitStage[i].Get(), 0);
        }
        const double total = double((stW[i] + kStep - 1) / kStep) * double((stH[i] + kStep - 1) / kStep);
        const double frac = total > 0 ? u[0] / total : 0;
        double fill = 0; if (u[0] && u[3] >= u[1] && u[4] >= u[2]) fill = u[0] / (double((u[3] - u[1]) / kStep + 1) * double((u[4] - u[2]) / kStep + 1));
        if (!(frac > 0.02 && fill > 0.8)) {
            g_consec = 0;
            std::vector<Blk> again;   // blocks that overlap (>= half of the smaller) a block of the previous check
            for (const Blk& c : blks) for (const Blk& o : g_prevBlocks) {
                const int64_t ix = int64_t(std::min(c.x1, o.x1)) - std::max(c.x0, o.x0) + 1, iy = int64_t(std::min(c.y1, o.y1)) - std::max(c.y0, o.y0) + 1;
                const int64_t ac = int64_t(c.x1 - c.x0 + 1) * (c.y1 - c.y0 + 1), ao = int64_t(o.x1 - o.x0 + 1) * (o.y1 - o.y0 + 1);
                if (ix > 0 && iy > 0 && 2 * ix * iy >= std::min(ac, ao)) { again.push_back(c); break; }
            }
            g_prevBlocks = blks;
            if (blks.empty()) continue;
            {   // DX11/L 11/12 (wrg_bigblock.h): a big solid block seen at 2 checks is a BIG event even when the frame bbox is sparse
                std::vector<Box> ab; ab.reserve(again.size());
                for (const Blk& c : again) ab.push_back({c.x0, c.y0, c.x1, c.y1});
                const int bi = ab.empty() ? -1 : BigBlockIndex(ab.data(), ab.size(), stW[i], stH[i]);
                if (bi >= 0) {
                    const Blk& big = again[bi];
                    g_hits++; g_bigFromBlocks++;
                    if (g_lastEvent == 0xFFFFFFFFu || stFrame[i] - g_lastEvent >= 600) {
                        const uint32_t ub[5] = {u[0], big.x0, big.y0, big.x1, big.y1};
                        const double area = double(big.x1 - big.x0 + 1) * double(big.y1 - big.y0 + 1);
                        Log("white-rect guard: big solid block %u,%u-%u,%u (%ux%u) in a sparse frame -> BIG event", big.x0, big.y0, big.x1, big.y1, big.x1 - big.x0 + 1, big.y1 - big.y0 + 1);
                        event(bb, (int)i, ub, area / (double(stW[i]) * stH[i]), double(big.tiles) * sd * sd / area);
                    }
                    continue;
                }
            }
            g_smallHits++;
            if (!again.empty() && (g_lastSmall == 0xFFFFFFFFu || stFrame[i] - g_lastSmall >= 600)) event(bb, (int)i, u, frac, fill, true, &again);
            continue;
        }
        g_prevBlocks.clear(); g_hits++;
        if (++g_consec < 2) continue;
        if (g_lastEvent != 0xFFFFFFFFu && stFrame[i] - g_lastEvent < 600) continue;   // one event per ~10 s of white
        event(bb, (int)i, u, frac, fill);
    }
    if (srv && g_frame % (uint32_t)g_every == 0) {
        int slot = -1; for (uint32_t i = 0; i < kSlots; i++) if (!stBusy[i]) { slot = (int)i; break; }
        D3D11_SHADER_RESOURCE_VIEW_DESC sd; srv->GetDesc(&sd);
        ComPtr<ID3D11Resource> r; srv->GetResource(&r); ComPtr<ID3D11Texture2D> t;
        if (slot >= 0 && sd.ViewDimension == D3D11_SRV_DIMENSION_TEXTURE2D && SUCCEEDED(r.As(&t))) {
            D3D11_TEXTURE2D_DESC td; t->GetDesc(&td);
            const float thr = g_test == 1 ? 0.f : 0.998f, thr2 = g_test == 2 ? 0.f : 0.998f; uint32_t tb, tb2; memcpy(&tb, &thr, 4); memcpy(&tb2, &thr2, 4);
            const uint32_t z[16] = {0, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0, 0, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0, 0, 0, 0, 0, 0, 0}; uint32_t c[8] = {td.Width, td.Height, kStep, tb, tb2, 0, 0, 0};
            uint32_t sd = (uint32_t)std::max(1, g_minSide), tw = td.Width / sd, th = td.Height / sd;
            while ((uint64_t)tw * th > (uint64_t)kBitBytes * 8) { sd *= 2; tw = td.Width / sd; th = td.Height / sd; }
            c[5] = sd; c[6] = tw; c[7] = th;
            ID3D11UnorderedAccessView* nu = nullptr; ID3D11ShaderResourceView* ns = nullptr;
            ctx->UpdateSubresource(buf.Get(), 0, nullptr, z, 0, 0); ctx->UpdateSubresource(cb.Get(), 0, nullptr, c, 0, 0);
            ctx->CSSetShader(cs.Get(), nullptr, 0); ctx->CSSetConstantBuffers(0, 1, cb.GetAddressOf());
            ctx->CSSetShaderResources(0, 1, &srv); ctx->CSSetUnorderedAccessViews(0, 1, uav.GetAddressOf(), nullptr);
            const uint32_t gx = ((td.Width + kStep - 1) / kStep + 15) / 16, gy = ((td.Height + kStep - 1) / kStep + 15) / 16;
            ctx->Dispatch(gx, gy, 1);
            const UINT zero4[4] = {0, 0, 0, 0}; ctx->ClearUnorderedAccessViewUint(bitUav.Get(), zero4);
            ctx->CSSetUnorderedAccessViews(1, 1, bitUav.GetAddressOf(), nullptr);
            ctx->CSSetShader(csBits.Get(), nullptr, 0); ctx->Dispatch((tw + 7) / 8, (th + 7) / 8, 1);
            ctx->CSSetUnorderedAccessViews(1, 1, &nu, nullptr);
            ctx->CSSetUnorderedAccessViews(0, 1, &nu, nullptr); ctx->CSSetShaderResources(0, 1, &ns); ctx->CSSetShader(nullptr, nullptr, 0);
            ctx->CopyResource(stage[slot].Get(), buf.Get());
            { const UINT bytes = std::min<UINT>(kBitBytes, ((tw * th + 31) / 32) * 4); D3D11_BOX bx{0, 0, 0, std::max<UINT>(4, bytes), 1, 1}; ctx->CopySubresourceRegion(bitStage[slot].Get(), 0, 0, 0, 0, bits.Get(), 0, &bx); }
            stSide[slot] = sd; stTW[slot] = tw; stTH[slot] = th;
            stBusy[slot] = true; stFrame[slot] = g_frame; stW[slot] = td.Width; stH[slot] = td.Height; g_snap[slot] = r7gh::g_rep; g_snapMask[slot] = r7gh::g_repMask; g_checks++;
        }
    }
    r7gh::g_rep.clear(); r7gh::g_repMask.clear();
}

void summary() {
    if (!g_init) return;
    Log("white-rect guard: %llu checks, %llu white hits, %llu events (%llu after heal), small blocks: %llu hits %llu events (%u dumps), %u dumps", (unsigned long long)g_checks, (unsigned long long)g_hits,
        (unsigned long long)g_events, (unsigned long long)g_eventsAfterHeal, (unsigned long long)g_smallHits, (unsigned long long)g_smallEvents, g_smallDumps, g_dumps);
    Log("BSPCHECK white_big_events=%llu white_big_from_blocks=%llu white_small_events=%llu white_small_hud=%llu white_small_unexplained=%llu", (unsigned long long)g_events,
        (unsigned long long)g_bigFromBlocks, (unsigned long long)g_smallEvents, (unsigned long long)g_smallHud, (unsigned long long)g_smallUnexpl);
    Log("COMP r7.whiterect mode=%s calls=%llu fallback=%d bad=%llu", g_healed ? "healed" : "detect", (unsigned long long)g_checks, g_healed ? 1 : 0, (unsigned long long)g_events);
}
}  // namespace wrg
