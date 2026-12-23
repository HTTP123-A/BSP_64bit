// bsp_r4host_hulldecal.inl - hull damage decals (hull_decal_packet.h), included by bsp_r4host.cpp before execDrawIdx.
// In: OP_HULL_DECALS from clean/own/fx/hull_decals.cpp after each game update, only while this host sets kHostCapHullDecals ([v] hull_decals=1).
// Out: after a colour draw of a ship that has decals (VS tree/ship 0-4 with cWorldMat, or a rigid "indexed" VS with the bone palette at c77),
//   the same DrawIndexed again with PS_HullDecal (hull_decal_ps.hlsl): same VS, input layout, buffers and constants, so the depth is the same
//   to the bit -> depth EQUAL, no depth write, colour x decal colour (RGB only; the other render targets untouched).
// The ship's frame: the physics body of the packet (rows right, up, forward, position, where the hits were made local), moved by the offset the
//   renderer measures each frame between that body and the ship's hull draw (cWorldMat of the "tree" draw with the same axes nearest to it):
//   the decals sit on the hull as drawn this frame even if the picture's transform is a step behind the physics. A part of the ship (turret,
//   mast, other node) uses the same hull frame, so a mark on it stays where the shell hit. [v] hull_decals_attach=0: the body alone (test).
// Cost: nothing without a ship that has decals; per matched draw one 112-byte constant upload + the redraw of that mesh; the decal list is
//   uploaded once per change. Beyond the ship's lod_m nothing is drawn; the last 20 % of it fades.
#include "hull_decal_packet.h"
#include "hulldecal/hull_decal_ps.h"   // g_psHullDecal (renderer/build.py, fxc ps_5_0)
namespace hdecal {
using namespace hulldecal;
struct HostShip {
    uint32_t key = 0, gen = ~0u, seenPkt = 0, quality = 2;
    float m[12]{}, length = 0.f, lodM = 2500.f;
    int count = 0; Decal d[kMostPerShip]{};
    uint32_t listGen = ~0u, cbGen = ~1u;
    ComPtr<ID3D11Buffer> cb;
    float off[3]{}, offFrame[3]{}, bestApart = 1e30f; bool offSeen = false, offFresh = false;   // measured body -> hull draw offset (ship-local), this frame's best
    float prevPos[3]{}; bool prevOk = false; float offStill[3]{}; uint32_t stillN = 0;   // the offset while the ship stands still (static model offset)
    uint64_t draws = 0;
};
static HostShip g_s[kMaxShips];
static int g_active;                                  // slots in use
static uint32_t g_pkts, g_bad, g_lists, g_frameOfPkt = ~0u, g_pktNo;
static uint64_t g_redraws, g_refusedFmt, g_tooFar, g_matchedTree, g_offN; static double g_offSum, g_offMax, g_stillSum; static uint32_t g_stillN;
static bool g_dead;
static ComPtr<ID3D11PixelShader> g_ps; static ComPtr<ID3D11BlendState> g_bs; static ComPtr<ID3D11DepthStencilState> g_dss; static ComPtr<ID3D11Buffer> g_cbDraw;
static bool on() { return g_v.hullDecals != 0 && !g_dead; }
static HostShip* find(uint32_t key) { for (HostShip& s : g_s) if (s.key == key) return &s; return nullptr; }
static HostShip* slotFor(uint32_t key) {
    if (HostShip* s = find(key)) return s;
    HostShip* old = nullptr;
    for (HostShip& s : g_s) { if (!s.key) { old = &s; break; } if (!old || s.seenPkt < old->seenPkt) old = &s; }
    *old = HostShip{}; old->key = key; old->cb = nullptr;
    return old;
}
// the measured offset of last frame becomes this frame's (the packet comes once per game update, before that update's draws)
static void newFrame() {
    for (HostShip& s : g_s) {
        if (!s.key) continue;
        if (s.offSeen) {
            memcpy(s.off, s.offFrame, sizeof s.off);
            const double a = std::sqrt((double)s.off[0] * s.off[0] + (double)s.off[1] * s.off[1] + (double)s.off[2] * s.off[2]);
            g_offSum += a; g_offMax = std::max(g_offMax, a); g_offN++;
        }
        s.offFresh = s.offSeen; s.offSeen = false; s.bestApart = 1e30f;
    }
}
static void onRecord(const Rec* r) {
    const uint8_t* p = (const uint8_t*)(r + 1); const size_t n = r->size - sizeof(Rec);
    if (n < sizeof(Head)) { g_bad++; return; }
    Head h; memcpy(&h, p, sizeof h);
    if (h.version != hulldecal::kVersion || h.ships > (uint32_t)kMaxShips || h.lists > (uint32_t)kMaxShips || sizeof(Head) + h.ships * sizeof(ShipPose) > n) { g_bad++; WARN_ONCE("hdver", "hull decals: packet version %u / %u ships / %u lists not understood, ignored", h.version, h.ships, h.lists); return; }
    newFrame(); g_pkts++; g_pktNo++;
    size_t at = sizeof(Head);
    for (uint32_t i = 0; i < h.ships; i++, at += sizeof(ShipPose)) {
        ShipPose sp; memcpy(&sp, p + at, sizeof sp);
        HostShip* s = slotFor(sp.key);
        const float* pos = sp.m + 9;
        if (s->prevOk) {                                                    // standing still (or the game paused): the offset is the model's own
            const float dx = pos[0] - s->prevPos[0], dy = pos[1] - s->prevPos[1], dz = pos[2] - s->prevPos[2];
            if (dx * dx + dy * dy + dz * dz < 1e-4f && s->offFresh) {      // the hull draw of last frame was measured: average it (64 samples)
                const float w = 1.f / (float)std::min<uint32_t>(++s->stillN, 64u);
                for (int k = 0; k < 3; k++) s->offStill[k] += (s->off[k] - s->offStill[k]) * w;
                g_stillN++; g_stillSum += std::sqrt(s->offStill[0] * s->offStill[0] + s->offStill[1] * s->offStill[1] + s->offStill[2] * s->offStill[2]);
            }
        }
        memcpy(s->prevPos, pos, sizeof s->prevPos); s->prevOk = true;
        memcpy(s->m, sp.m, sizeof s->m); s->length = sp.length; s->lodM = sp.lodM; s->gen = sp.gen; s->seenPkt = g_pktNo; s->quality = h.quality;
    }
    for (uint32_t i = 0; i < h.lists; i++) {
        if (at + sizeof(ListHead) > n) { g_bad++; return; }
        ListHead lh; memcpy(&lh, p + at, sizeof lh); at += sizeof lh;
        if (lh.count > (uint32_t)kMostPerShip || at + lh.count * sizeof(Decal) > n) { g_bad++; return; }
        HostShip* s = find(lh.key);
        if (s) { s->count = (int)lh.count; memcpy(s->d, p + at, lh.count * sizeof(Decal)); s->listGen = lh.gen; g_lists++; }
        at += lh.count * sizeof(Decal);
    }
    g_active = 0;
    for (HostShip& s : g_s) { if (s.key && g_pktNo - s.seenPkt > kStaleUpdates) { s = HostShip{}; } if (s.key) g_active++; }
    g_frameOfPkt = g_frame;
}
static bool make() {
    if (g_ps) return true;
    if (g_dead) return false;
    D3D11_BLEND_DESC bd{}; bd.IndependentBlendEnable = TRUE;
    bd.RenderTarget[0] = {TRUE, D3D11_BLEND_ZERO, D3D11_BLEND_SRC_COLOR, D3D11_BLEND_OP_ADD, D3D11_BLEND_ZERO, D3D11_BLEND_ONE, D3D11_BLEND_OP_ADD, D3D11_COLOR_WRITE_ENABLE_RED | D3D11_COLOR_WRITE_ENABLE_GREEN | D3D11_COLOR_WRITE_ENABLE_BLUE};
    for (int i = 1; i < 8; i++) bd.RenderTarget[i].RenderTargetWriteMask = 0;
    D3D11_DEPTH_STENCIL_DESC dd{}; dd.DepthEnable = TRUE; dd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO; dd.DepthFunc = D3D11_COMPARISON_EQUAL; dd.StencilEnable = FALSE;
    D3D11_BUFFER_DESC cd{112, D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0};
    if (FAILED(dev->CreatePixelShader(g_psHullDecal, sizeof g_psHullDecal, nullptr, &g_ps)) || FAILED(dev->CreateBlendState(&bd, &g_bs)) ||
        FAILED(dev->CreateDepthStencilState(&dd, &g_dss)) || FAILED(dev->CreateBuffer(&cd, nullptr, &g_cbDraw))) {
        Log("hull decals: shader / state / buffer failed: off"); g_dead = true; g_ps = nullptr; return false;
    }
    Log("hull decals: ready (PS %u bytes, blend dest x src RGB, depth EQUAL no write)", (unsigned)sizeof g_psHullDecal);
    return true;
}
// what a vertex shader is to this pass: 0 not a ship colour draw, 1 cWorldMat (tree / ship / shipalphatest 0-4), 2 rigid palette at c77 (indexed 0-4)
static int vsClass(const VsRegs** regs) {
    static uint32_t mVS = ~0u, mGen = ~0u; static int mCls; static const VsRegs* mR;
    if (curVS == mVS && g_shaderGen == mGen) { *regs = mR; return mCls; }
    mVS = curVS; mGen = g_shaderGen; mCls = 0; mR = nullptr;
    static bool tried = false; if (g_vsRegs.empty() && !tried) { tried = true; loadVsRegs(); }
    auto it = g_shaders.find(curVS); if (it == g_shaders.end()) return 0;
    const std::string& nm = it->second.name;
    auto rg = g_vsRegs.find(nm); if (rg == g_vsRegs.end() || rg->second.vp < 0 || rg->second.vp > 252) return 0;
    const size_t k = nm.size(); if (k < 8 || nm.compare(k - 6, 6, "T3.vso") && nm.compare(k - 6, 6, "F3.vso")) return 0;
    const char v = nm[k - 7];
    if (v < '0' || v > '5') return 0;                                       // 6 = shadow collect, sha = shadow atlas: not colour
    const bool indexed = nm.find("indexed") != std::string::npos;
    if (!indexed && (!nm.compare(0, 4, "tree") || (!nm.compare(0, 4, "ship") && nm.compare(0, 10, "shipnumber") && nm.compare(0, 10, "shipwindow")))) { if (rg->second.world < 0 || rg->second.world > 252) return 0; mCls = 1; }
    else if (indexed && (!nm.compare(0, 4, "ship") || !nm.compare(0, 3, "gun") || !nm.compare(0, 15, "noshadowindexed")) && nm.compare(0, 10, "shipnumber")) mCls = 2;
    mR = &rg->second; *regs = mR;
    return mCls;
}
static bool targetBlends() {
    static uint32_t mRt = ~0u, mGen = ~0u; static bool mOk;
    if (RT[0] == mRt && g_shaderGen == mGen) return mOk;
    mRt = RT[0]; mGen = g_shaderGen; SurfRef sr; Res* r = surfRes(RT[0], &sr);
    switch (r ? r->fmt : 0u) { case D3DFMT_A8R8G8B8: case D3DFMT_X8R8G8B8: case D3DFMT_A16B16G16R16F: case D3DFMT_A2R10G10B10: case D3DFMT_A2B10G10R10:
        case D3DFMT_A32B32G32R32F: case D3DFMT_A16B16G16R16: case D3DFMT_A8B8G8R8: case D3DFMT_X8B8G8R8: mOk = true; break; default: mOk = false; }
    return mOk;
}
static void shipCb(HostShip& s) {
    if (s.cb && s.cbGen == s.listGen) return;
    float c[kMostPerShip * 3][4] = {};
    for (int i = 0; i < s.count; i++) {
        const Decal& d = s.d[i]; float* a = c[3 * i]; float* b = c[3 * i + 1]; float* e = c[3 * i + 2];
        a[0] = d.x; a[1] = d.y; a[2] = d.z; a[3] = d.radius;
        float ax = d.nx / 127.f, ay = d.ny / 127.f, az = d.nz / 127.f; const float l = std::sqrt(ax * ax + ay * ay + az * az); if (l > 1e-6f) { ax /= l; ay /= l; az /= l; }
        b[0] = ax; b[1] = ay; b[2] = az; b[3] = d.soot;
        e[0] = (float)(d.kind & kKindMask); e[1] = d.strength; e[2] = (d.seed & 0xFFFF) / 65536.f; e[3] = (d.kind & kFire) ? 1.f : 0.f;
    }
    if (!s.cb) { D3D11_BUFFER_DESC bd{sizeof c, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0}; if (FAILED(dev->CreateBuffer(&bd, nullptr, &s.cb))) return; }
    ctx->UpdateSubresource(s.cb.Get(), 0, nullptr, c, 0, 0); s.cbGen = s.listGen;
}
// after the game's DrawIndexed of this draw (execDrawIdx / quickDraw): its decal pass, if it is a ship colour draw near a ship with decals
static void afterDraw(const DrawIdxRec& d, uint32_t inst) {
    if (!g_active || inst != 1 || !on()) return;
    const VsRegs* R = nullptr; const int cls = vsClass(&R); if (!cls) return;
    float rows[3][4]; const int base = cls == 1 ? R->world : 77;
    for (int i = 0; i < 3; i++) memcpy(rows[i], VSC[base + i], 16);
    HostShip* s = nullptr; float best = 1e30f;
    for (HostShip& h : g_s) {
        if (!h.key || !h.count) continue;
        const float dx = rows[0][3] - h.m[9], dy = rows[1][3] - h.m[10], dz = rows[2][3] - h.m[11], q = dx * dx + dy * dy + dz * dz, reach = 0.6f * h.length + 20.f;
        if (q < reach * reach && q < best) { best = q; s = &h; }
    }
    if (!s) return;
    if (cls == 1) {                                                          // the hull draw: same axes as the body, origin nearest -> this frame's offset
        float apart; if (sameFrame(rows, s->m, 0.5f * s->length + 5.f, &apart) && apart < s->bestApart) {
            const float t[3] = {rows[0][3], rows[1][3], rows[2][3]}; toLocal(s->m, t, s->offFrame); s->bestApart = apart; s->offSeen = true; g_matchedTree++;
        }
    }
    const float* eye = VSC[6]; const float ex = eye[0] - s->m[9], ey = eye[1] - s->m[10], ez = eye[2] - s->m[11];
    const float dist = std::sqrt(ex * ex + ey * ey + ez * ez), lod = s->lodM > 0.f ? s->lodM : 2500.f;
    if (!(dist < lod)) { g_tooFar++; return; }
    if (!targetBlends()) { g_refusedFmt++; WARN_ONCE("hdfmt", "hull decals: render target format of a ship draw does not blend, decals skipped there"); return; }
    if (!make()) return;
    float off[3] = {0, 0, 0};
    if (g_v.hullDecalsAttach) for (int k = 0; k < 3; k++) off[k] = s->off[k] - s->offStill[k];
    float vp[4][4]; for (int i = 0; i < 4; i++) memcpy(vp[i], VSC[R->vp + i], 16);
    struct { float L[4][4]; float vpx[4]; float z[4]; float n[4]; } cbd;
    if (!localFromNdc(vp, frameOf(s->m, off), cbd.L)) return;
    const D3D11_VIEWPORT& v = g_b.vp;
    if (!(v.Width > 0 && v.Height > 0)) return;
    cbd.vpx[0] = v.TopLeftX; cbd.vpx[1] = v.TopLeftY; cbd.vpx[2] = 2.f / v.Width; cbd.vpx[3] = 2.f / v.Height;
    cbd.z[0] = v.MinDepth; cbd.z[1] = v.MaxDepth > v.MinDepth ? 1.f / (v.MaxDepth - v.MinDepth) : 1.f; cbd.z[2] = std::clamp((lod - dist) / (0.2f * lod), 0.f, 1.f); cbd.z[3] = (float)g_v.hullDecalsDbg;
    const int q = (int)std::clamp<uint32_t>(s->quality, 1u, 3u);
    cbd.n[0] = (float)std::min(s->count, drawnFor(q)); cbd.n[1] = (float)q; cbd.n[2] = q >= 2 ? 1.f : 0.f; cbd.n[3] = 0.f;
    static_assert(sizeof cbd == 112, "cbHullDecalDraw");
    shipCb(*s); if (!s->cb) return;
    D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(g_cbDraw.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) return;
    memcpy(ms.pData, &cbd, sizeof cbd); ctx->Unmap(g_cbDraw.Get(), 0);
    ID3D11Buffer* cbs[2] = {g_cbDraw.Get(), s->cb.Get()};
    ctx->PSSetShader(g_ps.Get(), nullptr, 0); ctx->PSSetConstantBuffers(8, 2, cbs);
    ctx->OMSetBlendState(g_bs.Get(), nullptr, 0xFFFFFFFF); ctx->OMSetDepthStencilState(g_dss.Get(), 0);
    ctx->DrawIndexed(vertsFor(d.type, d.primCount), d.startIndex, d.baseVertex);
    g_b.ps = g_ps.Get(); g_b.bs = g_bs.Get(); g_b.dss = g_dss.Get(); g_quick.gen = 0;   // the next draw binds the game's own again
    g_redraws++; s->draws++;
}
static void summary() {
    if (!on() && !g_pkts) return;
    int ships = 0, decals = 0; for (HostShip& s : g_s) if (s.key) { ships++; decals += s.count; }
    Log("hull decals: %u packets (%u bad), %u lists, %d ships / %d decals at the end; %llu decal draws, %llu beyond lod, %llu on a target that does not blend; "
        "hull draws matched %llu, body -> hull draw offset mean %.2f m max %.2f m over %llu frames, standing-still offset samples %u (mean %.2f m) (attach %d)",
        g_pkts, g_bad, g_lists, ships, decals, (unsigned long long)g_redraws, (unsigned long long)g_tooFar, (unsigned long long)g_refusedFmt,
        (unsigned long long)g_matchedTree, g_offN ? g_offSum / g_offN : 0.0, g_offMax, (unsigned long long)g_offN, g_stillN, g_stillN ? g_stillSum / g_stillN : 0.0, g_v.hullDecalsAttach);
}
}  // namespace hdecal
