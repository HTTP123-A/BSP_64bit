// bsp_r4host_hulldecal.inl - hull damage decals (hull_decal_packet.h), included by bsp_r4host.cpp before execDrawIdx.
// In: OP_HULL_DECALS from clean/own/fx/hull_decals.cpp before the first scene walk of a picture, only while this host sets kHostCapHullDecals ([v] hull_decals=1).
// Out: after a colour draw of a ship that has decals (VS tree/ship 0-5 with cWorldMat, or a rigid "indexed" VS with the bone palette at c77),
//   the same DrawIndexed again with PS_HullDecal (hull_decal_ps.hlsl): same VS, input layout, buffers and constants, so the depth is the same
//   to the bit -> depth EQUAL, no depth write, colour x decal colour (RGB only; the other render targets untouched).
// Where a pixel is on the ship: the vertex shader says it (thin_aa.inl vsFor: the game's text + t8 = place from the camera, bone; hull_decal_vs.h). All ship colour
//   draws use that variant while hull_decals is on. (Until 25.12 rebuilt from the depth: coarse far from the map's centre, the marks trembled there.)
// The ship's frame: the pose in the packet is the world matrix of the ship's model node in this very picture, the one her draws are made with. Nothing
//   is measured or carried over from the frame before. (Until 25.12 the packet held the physics body, which moves 20 times a second, and this file added
//   the distance to the hull draw of the LAST frame: the marks shook. hull_decal_shake.h measures it, [v] hull_decals_probe=1.)
// Moving parts (hull_decal_parts.h): every world matrix of such a draw (each bone of a palette) is followed against the ship's. While none has moved since the marks
//   came, all is as above. Else PS_HullDecalParts: the pixels of a moved part look for the marks where the part stood when they came; the bone of a pixel
//   comes with t8. The bones and
//   triangles of a mesh are read once from its buffers: from the CPU copy where one is kept, else copied back by the GPU and mapped some pictures later
//   without waiting; until then that mesh is drawn with the ship's list.
// Cost: nothing without a ship that has decals; per matched draw one 80-byte constant upload + the redraw of that mesh (+ 128 bytes + 64 a group with moved
//   parts; nothing at all for a draw whose parts have all moved and carry no mark); the decal list is uploaded once per change. Beyond the ship's lod_m nothing is drawn; the last 20 % of it fades.
#include "hull_decal_packet.h"
#include "hull_decal_parts.h"
#include "hull_decal_shake.h"
#include "hulldecal/hull_decal_ps.h"   // g_psHullDecal (renderer/build.py, fxc ps_5_0)
#include "hulldecal/hull_decal_parts_ps.h"   // g_psHullDecalParts
namespace hdecal {
using namespace hulldecal;
struct HostShip {
    uint32_t key = 0, gen = ~0u, seenPkt = 0, quality = 2;
    float m[12]{}, length = 0.f, lodM = 2500.f;
    int count = 0; Decal d[kMostPerShip]{};
    uint32_t listGen = ~0u, cbGen = ~1u;
    ComPtr<ID3D11Buffer> cb;
    float before[12]{}; bool hasBefore = false;   // the pose of the packet before (the planted fault only)
    uint64_t draws = 0;
    ShipFrame frame; ShipParts parts;             // where the ship is, and where her parts stood when the marks came
};
static HostShip g_s[kMaxShips];
static int g_active;                                  // slots in use
static uint32_t g_pkts, g_bad, g_lists, g_frameOfPkt = ~0u, g_pktNo;
static uint64_t g_redraws, g_refusedFmt, g_tooFar, g_matchedTree; static double g_offSum, g_offMax;
static float g_sootMost; static int g_sootMarks;   // the run's longest soot streak (m) and the most streaks at one time: a burning ship must show some
static bool g_dead;
static ComPtr<ID3D11PixelShader> g_ps, g_psParts; static ComPtr<ID3D11Buffer> g_cbParts; static ComPtr<ID3D11BlendState> g_bs; static ComPtr<ID3D11DepthStencilState> g_dss; static ComPtr<ID3D11Buffer> g_cbDraw;
static ShakeMeter g_shake; static uint32_t g_shakeFrame = ~0u, g_shakeLines; static double g_shakeWorst; static long long g_shakeClock;   // [v] hull_decals_probe: do the marks stand still on their plates
// the first measured draw of a frame closes the frame before: one line of it while hull_decals_probe lines are left
static void shakeFrame() {
    if (g_shakeFrame == g_frame) return;
    const long long now = gpuQpc(); const double ms = g_shakeClock ? gpuQpcMs(g_shakeClock, now) : 0.0; g_shakeClock = now;
    g_shake.endFrame();                                                      // first this: the figures of a frame are known when all its draws are in
    if (g_shake.doneN && g_shakeLines < (uint32_t)g_v.hullDecalsProbe) { g_shakeLines++; Log("hdshake frame %u ms %.2f marks %u hull %.4f px parts %.4f px", g_shakeFrame, ms, g_shake.doneN, g_shake.doneHull, g_shake.doneParts); }
    if (g_frame != g_shakeFrame + 1) g_shake.endFrame();   // a frame without marks lies between: nothing to compare with
    g_shakeFrame = g_frame;
}
static bool on() { return g_v.hullDecals != 0 && !g_dead; }
static HostShip* find(uint32_t key) { for (HostShip& s : g_s) if (s.key == key) return &s; return nullptr; }
static HostShip* slotFor(uint32_t key) {
    if (HostShip* s = find(key)) return s;
    HostShip* old = nullptr;
    for (HostShip& s : g_s) { if (!s.key) { old = &s; break; } if (!old || s.seenPkt < old->seenPkt) old = &s; }
    *old = HostShip{}; old->key = key; old->cb = nullptr;
    return old;
}
static void forgetMeshes();
static void onRecord(const Rec* r) {
    const uint8_t* p = (const uint8_t*)(r + 1); const size_t n = r->size - sizeof(Rec);
    if (n < sizeof(Head)) { g_bad++; return; }
    Head h; memcpy(&h, p, sizeof h);
    if (h.version != hulldecal::kVersion || h.ships > (uint32_t)kMaxShips || h.lists > (uint32_t)kMaxShips || sizeof(Head) + h.ships * sizeof(ShipPose) > n) { g_bad++; WARN_ONCE("hdver", "hull decals: packet version %u / %u ships / %u lists not understood, ignored", h.version, h.ships, h.lists); return; }
    g_pkts++; g_pktNo++; if (g_pktNo % 1024 == 0) forgetMeshes();
    size_t at = sizeof(Head);
    for (uint32_t i = 0; i < h.ships; i++, at += sizeof(ShipPose)) {
        ShipPose sp; memcpy(&sp, p + at, sizeof sp);
        HostShip* s = slotFor(sp.key);
        memcpy(s->before, s->hasBefore ? s->m : sp.m, sizeof s->before); s->hasBefore = true;
        memcpy(s->m, sp.m, sizeof s->m); s->length = sp.length; s->lodM = sp.lodM; s->gen = sp.gen; s->seenPkt = g_pktNo; s->quality = h.quality; s->frame = shipFrame(s->m);
    }
    for (uint32_t i = 0; i < h.lists; i++) {
        if (at + sizeof(ListHead) > n) { g_bad++; return; }
        ListHead lh; memcpy(&lh, p + at, sizeof lh); at += sizeof lh;
        if (lh.count > (uint32_t)kMostPerShip || at + lh.count * sizeof(Decal) > n) { g_bad++; return; }
        HostShip* s = find(lh.key);
        if (s) { s->count = (int)lh.count; memcpy(s->d, p + at, lh.count * sizeof(Decal)); s->listGen = lh.gen; s->parts.marks.take(s->d, s->count); g_lists++; int k = 0; for (int j = 0; j < s->count; j++) if (s->d[j].soot > 0.f) { k++; g_sootMost = std::max(g_sootMost, s->d[j].soot); } g_sootMarks = std::max(g_sootMarks, k); }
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
    D3D11_BUFFER_DESC cd{80, D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE, 0, 0};
    if (FAILED(dev->CreatePixelShader(g_psHullDecal, sizeof g_psHullDecal, nullptr, &g_ps)) || FAILED(dev->CreateBlendState(&bd, &g_bs)) ||
        FAILED(dev->CreateDepthStencilState(&dd, &g_dss)) || FAILED(dev->CreateBuffer(&cd, nullptr, &g_cbDraw)) ||
        (cd.ByteWidth = sizeof(PartsCb), FAILED(dev->CreateBuffer(&cd, nullptr, &g_cbParts))) || FAILED(dev->CreatePixelShader(g_psHullDecalParts, sizeof g_psHullDecalParts, nullptr, &g_psParts))) {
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
    const std::string& nm = it->second.name; const int cls = hulldecal::drawClass(nm);
    auto rg = g_vsRegs.find(nm); if (!cls || rg == g_vsRegs.end() || rg->second.vp < 0 || rg->second.vp > 252) return 0;
    if (cls == 1 && rg->second.world != kWorldReg) return 0;               // hull_decal_vs.h reads the same registers
    mCls = cls;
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
// ---------------------------------------------------------------- the triangles of a ship mesh by bone (hull_decal_parts.h Geo), read once from its buffers
struct Mesh {
    enum State : uint8_t { New, Reading, Ready, Refused } state = New;
    Geo geo; ComPtr<ID3D11Buffer> back; uint32_t order = 0;   // back: the staging copy on its way, order: its value of the fence
    uint32_t vb = 0, bb = 0, ib = 0, vbUp = 0, bbUp = 0, ibUp = 0, asked = 0, seen = 0;
    size_t v0 = 0, vBytes = 0, b0 = 0, bBytes = 0, i0 = 0, iBytes = 0; uint32_t stride = 0, bStride = 0, posAt = 0, boneAt = 0, posType = 0, boneType = 0, nv = 0, n = 0, minIndex = 0;
    bool strip = false, wide = false, bones = false; float S[4], O[4], bs = 1.f, bo = 0.f;
};
static std::unordered_map<uint64_t, Mesh> g_meshes;
static uint64_t g_unmeasured, g_noPlace, g_geoFull; static uint32_t g_meshForgot, g_meshAgain; static uint32_t g_readPkt, g_readVerts, g_meshRead, g_meshRefused; static uint64_t g_partDraws, g_partGroups, g_partSkipped, g_partUnknown, g_partLeft; static size_t g_geoBytes;
constexpr uint32_t kReadVertsAPicture = 40000;     // vertices decoded in one picture (~0.3 ms), one mesh at least
constexpr size_t kMostGeoBytes = 96u << 20;
static uint64_t mix(uint64_t h, uint64_t v) { h ^= v; h *= 0x9E3779B97F4A7C15ull; return h ^ (h >> 29); }
static void refuse(Mesh& m, const char* why) { m.state = Mesh::Refused; m.back = nullptr; g_geoBytes -= std::min(g_geoBytes, m.geo.bytes()); m.geo = Geo{}; g_meshRefused++; if (g_meshRefused <= 20) Log("hull decals: mesh vb %u ib %u (%u vertices) cannot be split into parts: %s; marks on its moving parts stay with the ship", m.vb, m.ib, m.nv, why); }
// the draw's mesh: what is drawn from which buffers, and how the vertex shader decodes place and bone. The bone is the last input element of every ship "indexed"
// shader (36 of them read, 25.12: scale c[R.scale + n - 1].x, shift c[R.offset + n - 1].x, n = R.offset - R.scale inputs)
static void meshStreams(uint32_t* pos, uint32_t* bone) {                    // which streams hold them (the declaration says it; ~0 = none)
    static uint32_t mDecl = ~0u, mGen = ~0u, mPos, mBone;
    if (curDecl != mDecl || g_shaderGen != mGen) {
        mDecl = curDecl; mGen = g_shaderGen; mPos = mBone = ~0u; auto dc = g_decls.find(curDecl);
        if (curDecl && dc != g_decls.end()) for (auto& e : dc->second) { if (e.Stream == 0xFF) break; if (e.UsageIndex || e.Stream >= 16) continue; if (e.Usage == D3DDECLUSAGE_POSITION && mPos == ~0u) mPos = e.Stream; if (e.Usage == D3DDECLUSAGE_BLENDINDICES && mBone == ~0u) mBone = e.Stream; }
    }
    *pos = mPos; *bone = mBone;
}
static uint64_t meshKey(const DrawIdxRec& d, const VsRegs& R, bool bones) {
    uint32_t ps, bs; meshStreams(&ps, &bs); uint64_t h = 1469598103934665603ull;   // only the streams it reads: another one still holds the draw before's (25.12: the same mesh was a new one again and again)
    for (uint32_t k : {ps, bones ? bs : ~0u}) if (k != ~0u) h = mix(mix(h, (uint64_t)STREAM[k].id << 32 | STREAM[k].off), STREAM[k].stride);
    h = mix(mix(h, curIB), (uint64_t)d.startIndex << 32 | (uint32_t)d.baseVertex); h = mix(mix(h, (uint64_t)d.primCount << 32 | d.type << 1 | (uint32_t)bones), (uint64_t)curDecl << 32 | d.minIndex); h = mix(h, d.numVertices);
    if (R.scale >= 0 && R.offset >= 0 && R.scale < 250 && R.offset < 250) { uint64_t w[2]; memcpy(w, VSC[R.scale], 16); h = mix(mix(h, w[0]), w[1]); memcpy(w, VSC[R.offset], 16); h = mix(mix(h, w[0]), w[1]); }
    return h;
}
static void describe(Mesh& m, const DrawIdxRec& d, const VsRegs& R, bool bones) {
    m.bones = bones; m.vb = STREAM[0].id; m.ib = curIB; m.nv = d.numVertices; m.minIndex = d.minIndex;
    if (d.type != D3DPT_TRIANGLELIST && d.type != D3DPT_TRIANGLESTRIP) return refuse(m, "no triangle list or strip");
    auto dc = g_decls.find(curDecl); if (!curDecl || dc == g_decls.end()) return refuse(m, "no declaration");
    const D3DVERTEXELEMENT9 *pe = nullptr, *be = nullptr;
    for (auto& e : dc->second) { if (e.Stream == 0xFF) break; if (e.UsageIndex) continue; if (e.Usage == D3DDECLUSAGE_POSITION && !pe) pe = &e; if (e.Usage == D3DDECLUSAGE_BLENDINDICES && !be) be = &e; }
    if (!pe || pe->Stream >= 16 || (bones && (!be || be->Stream >= 16))) return refuse(m, "no place or bone in the declaration");
    if ((FREQ[pe->Stream] | (bones ? FREQ[be->Stream] : 0)) & 0xC0000000u) return refuse(m, "instanced");
    const int n = R.offset - R.scale; if (bones && (n < 2 || R.scale < 0 || R.offset + n > 256)) return refuse(m, "no scale / shift registers");
    m.vb = STREAM[pe->Stream].id; m.stride = STREAM[pe->Stream].stride; m.posAt = pe->Offset; m.posType = pe->Type;
    for (int i = 0; i < 4; i++) { m.S[i] = R.scale >= 0 ? VSC[R.scale][i] : 1.f; m.O[i] = R.offset >= 0 ? VSC[R.offset][i] : 0.f; }
    const int64_t first = (int64_t)d.baseVertex + d.minIndex; if (first < 0 || !m.stride || !m.nv || m.nv > 400000) return refuse(m, "vertex range");
    m.v0 = (size_t)STREAM[pe->Stream].off + (size_t)first * m.stride; m.vBytes = (size_t)m.nv * m.stride;
    if (bones) {
        m.bb = STREAM[be->Stream].id; m.bStride = STREAM[be->Stream].stride; m.boneAt = be->Offset; m.boneType = be->Type; m.bs = VSC[R.scale + n - 1][0]; m.bo = VSC[R.offset + n - 1][0];
        m.b0 = (size_t)STREAM[be->Stream].off + (size_t)first * m.bStride; m.bBytes = (size_t)m.nv * m.bStride; if (!m.bStride) return refuse(m, "vertex range");
    }
    const Res* ib = res(curIB); if (!ib) return refuse(m, "no index buffer");
    m.strip = d.type == D3DPT_TRIANGLESTRIP; m.wide = ib->ibFmt == D3DFMT_INDEX32; m.n = m.strip ? d.primCount + 2 : d.primCount * 3;
    m.i0 = (size_t)d.startIndex * (m.wide ? 4 : 2); m.iBytes = (size_t)m.n * (m.wide ? 4 : 2);
    for (uint32_t id : {m.vb, m.bones ? m.bb : m.vb, m.ib}) { const Res* r = res(id); if (!r || !r->buf) return refuse(m, "a buffer is missing"); if (r->usage & D3DUSAGE_DYNAMIC) return refuse(m, "a buffer the game rewrites"); }
    if (m.v0 + m.vBytes > res(m.vb)->bytes || m.i0 + m.iBytes > res(m.ib)->bytes || (bones && m.b0 + m.bBytes > res(m.bb)->bytes)) return refuse(m, "range outside of its buffer");
}
static void decode(Mesh& m, const uint8_t* v, const uint8_t* b, const uint8_t* ix) {
    std::vector<float> pos(3 * (size_t)m.nv); std::vector<uint8_t> bone(m.bones ? m.nv : 0); std::vector<uint32_t> idx(m.n);
    for (uint32_t i = 0; i < m.nv; i++) {
        float p[4]; const size_t at = (size_t)i * m.stride + m.posAt; if (at + posBytes(m.posType) > m.vBytes || !decodePos(m.posType, v + at, p)) return refuse(m, "place format");
        if (!(std::fabs(p[3] * m.S[3] + m.O[3] - 1.f) < 1e-3f)) return refuse(m, "w of a place is not 1");
        for (int k = 0; k < 3; k++) pos[3 * (size_t)i + k] = p[k] * m.S[k] + m.O[k];
        if (!m.bones) continue;
        const size_t bt = (size_t)i * m.bStride + m.boneAt; if (bt + posBytes(m.boneType) > m.bBytes || !rtg::decodeAny(m.boneType, b + bt, p)) return refuse(m, "bone format");
        const float q = std::floor(p[0] * m.bs + m.bo + 1e-3f);   // whole numbers but for rounding if (!(q >= 0.f && q < (float)kMostBones)) return refuse(m, "a bone outside of the palette");
        bone[i] = (uint8_t)q;
    }
    for (uint32_t i = 0; i < m.n; i++) { uint32_t x = 0; memcpy(&x, ix + (size_t)i * (m.wide ? 4 : 2), m.wide ? 4 : 2); if (x < m.minIndex || x - m.minIndex >= m.nv) return refuse(m, "an index outside of the vertex range"); idx[i] = x - m.minIndex; }
    g_geoBytes -= std::min(g_geoBytes, m.geo.bytes());
    if (!buildGeo(m.geo, std::move(pos), m.bones ? bone.data() : nullptr, idx.data(), m.n, m.strip)) return refuse(m, "no triangles");
    g_geoBytes += m.geo.bytes();
    m.state = Mesh::Ready; g_meshRead++;
    if (m.geo.mixed) WARN_ONCE("hdmixed", "hull decals: %u triangles of mesh vb %u reach over two bones (they go with the first)", m.geo.mixed, m.vb);
}
static bool mayRead(const Mesh& m) { if (g_readPkt != g_pktNo) { g_readPkt = g_pktNo; g_readVerts = 0; } if (g_readVerts && g_readVerts + m.nv > kReadVertsAPicture) return false; g_readVerts += m.nv; return true; }
// meshes whose buffers the game has given back (another mission); an id is never used twice. Between the draws only: a draw holds a reference to its mesh
static void forgetMeshes() {
    for (auto i = g_meshes.begin(); i != g_meshes.end();) { const Mesh& m = i->second; if (res(m.ib) && res(m.vb) && (!m.bb || res(m.bb))) { ++i; continue; } g_geoBytes -= std::min(g_geoBytes, m.geo.bytes()); i = g_meshes.erase(i); }
}
// the memory is full: the triangles of meshes that have not been drawn for ten seconds go; they are read again when they are wanted
static void forgetOldGeo() {
    static uint32_t last; if (g_pktNo - last < 60) return; last = g_pktNo;
    for (auto& [k, m] : g_meshes) if (m.state == Mesh::Ready && g_pktNo - m.seen > 600) { g_geoBytes -= std::min(g_geoBytes, m.geo.bytes()); m.geo = Geo{}; m.state = Mesh::New; g_meshForgot++; }
}
// The copies are waited for by a fence (its value is memory only): a Map with DO_NOT_WAIT alone waits for DXVK's worker on Linux (foamTileRead). No fence: by age
static ComPtr<ID3D11Fence> g_copied; static ComPtr<ID3D11DeviceContext4> g_copied4; static uint32_t g_copyOrder; static bool g_copiedAsked;
static void copySent(Mesh& m) {
    if (!g_copiedAsked) {
        g_copiedAsked = true; ComPtr<ID3D11Device5> d5;
        if (FAILED(dev->QueryInterface(__uuidof(ID3D11Device5), (void**)d5.GetAddressOf())) || FAILED(ctx->QueryInterface(__uuidof(ID3D11DeviceContext4), (void**)g_copied4.ReleaseAndGetAddressOf()))
            || FAILED(d5->CreateFence(0, D3D11_FENCE_FLAG_NONE, __uuidof(ID3D11Fence), (void**)g_copied.ReleaseAndGetAddressOf()))) g_copied.Reset();
        Log("hull decals: meshes are read back by %s", g_copied ? "fence" : "age");
    }
    m.order = ++g_copyOrder; if (g_copied && FAILED(g_copied4->Signal(g_copied.Get(), m.order))) g_copied.Reset();
}
// one step toward the mesh's triangles; called from its draws while they are wanted
static void readMesh(Mesh& m) {
    if (m.state == Mesh::Refused || m.state == Mesh::Ready) return;
    const Res *v = res(m.vb), *b = m.bones ? res(m.bb) : nullptr, *x = res(m.ib); if (!v || !x || (m.bones && !b)) return refuse(m, "a buffer is gone");
    if (m.state == Mesh::New) {
        if (g_geoBytes > kMostGeoBytes) forgetOldGeo();
        if (g_geoBytes > kMostGeoBytes) { g_geoFull++; WARN_ONCE("hdgeo", "hull decals: triangles of ship meshes over %u MB, no more are read", (unsigned)(kMostGeoBytes >> 20)); return; }
        if (!mayRead(m)) return;
        m.vbUp = v->uploads; m.ibUp = x->uploads; m.bbUp = b ? b->uploads : 0;
        if (m.v0 + m.vBytes <= v->cpu.size() && m.i0 + m.iBytes <= x->cpu.size() && (!b || m.b0 + m.bBytes <= b->cpu.size())) return decode(m, v->cpu.data() + m.v0, b ? b->cpu.data() + m.b0 : nullptr, x->cpu.data() + m.i0);
        D3D11_BUFFER_DESC bd{(UINT)((m.vBytes + m.bBytes + m.iBytes + 15) & ~(size_t)15), D3D11_USAGE_STAGING, 0, D3D11_CPU_ACCESS_READ, 0, 0};
        if (FAILED(dev->CreateBuffer(&bd, nullptr, &m.back))) return refuse(m, "staging buffer");
        auto copy = [&](const Res* r, size_t from, size_t bytes, size_t to) { if (!bytes) return; const D3D11_BOX box{(UINT)from, 0, 0, (UINT)(from + bytes), 1, 1}; ctx->CopySubresourceRegion(m.back.Get(), 0, (UINT)to, 0, 0, r->buf.Get(), 0, &box); };
        copy(v, m.v0, m.vBytes, 0); if (b) copy(b, m.b0, m.bBytes, m.vBytes); copy(x, m.i0, m.iBytes, m.vBytes + m.bBytes);
        copySent(m); m.state = Mesh::Reading; m.asked = g_pktNo; return;
    }
    if (!(g_copied ? g_copied->GetCompletedValue() >= m.order : g_pktNo - m.asked >= 16)) return;   // Reading: the GPU needs a picture or two; never waited for
    if (!mayRead(m)) return;
    D3D11_MAPPED_SUBRESOURCE ms; const HRESULT hr = ctx->Map(m.back.Get(), 0, D3D11_MAP_READ, D3D11_MAP_FLAG_DO_NOT_WAIT, &ms);
    if (hr == DXGI_ERROR_WAS_STILL_DRAWING) return;
    if (FAILED(hr)) return refuse(m, "staging map");
    const uint8_t* p = (const uint8_t*)ms.pData; const ComPtr<ID3D11Buffer> keep = m.back;
    decode(m, p, p + m.vBytes, p + m.vBytes + m.bBytes); ctx->Unmap(keep.Get(), 0); m.back = nullptr;
}
static Mesh& meshOf(uint64_t key, const DrawIdxRec& d, const VsRegs& R, bool bones) {
    auto [it, made] = g_meshes.try_emplace(key); Mesh& m = it->second; if (made) describe(m, d, R, bones); m.seen = g_pktNo;
    if (m.state == Mesh::Ready && g_pktNo - m.asked > 300) {               // written to since (another mesh of the same buffer, mostly): read once more, the old triangles serve until then
        const Res *v = res(m.vb), *b = m.bones ? res(m.bb) : nullptr, *x = res(m.ib); if ((v && v->uploads != m.vbUp) || (x && x->uploads != m.ibUp) || (b && b->uploads != m.bbUp)) { m.asked = g_pktNo; m.state = Mesh::New; g_meshAgain++; }
    }
    return m;
}
// [v] hull_decals_probe: the marks of every part of this draw, through the constants as the shader gets them
static void measure(HostShip& s, uint64_t key, Mesh& m, const Plan& p, bool whole, const float (*w)[4], const float P[3][4], const float eye[3], const float vp[4][4], int drawn) {
    shakeFrame(); if (!p.instance || !m.geo.ok) { g_unmeasured++; return; }
    for (int b = 0; b < (int)p.instance->bones.size() && b < kMostBones; b++) {
        Track& t = p.instance->bones[b]; if (!(m.geo.used >> b & 1) || !t.placed) continue;
        const float (*rows)[4] = w + 3 * b; float apart; const bool near_ = sameFrame(rows, s.m, hullReach(s.length), &apart);
        for (Group& g : t.groups) {
            const uint64_t on = s.parts.marks.inList(s.parts.lying(g, b, m.geo), drawn); if (!on) continue;
            float back[3][4]; const bool moved = p.way == Way::Own && (p.moved >> b & 1); if (moved && !backTo(g.then, t.last, back)) continue;
            g_shake.draw(s.key, mix(key, b + 1), m.geo.first[b + 1] - m.geo.first[b], s.listGen, s.d, drawn, P, moved ? back : nullptr, eye, vp, rows, g_b.vp.Width, g_b.vp.Height, whole && near_, on, curVS, apart);
        }
        if (whole && near_ && t.groups.empty()) g_shake.stands(s.key, m.geo.first[b + 1] - m.geo.first[b], rows);
    }
}
// after the game's DrawIndexed of this draw (execDrawIdx / quickDraw): its decal pass, if it is a ship colour draw near a ship with decals
static void afterDraw(const DrawIdxRec& d, uint32_t inst) {
    if (!g_active || inst != 1 || !on() || !g_b.valid) return;   // g_b not valid: someone bound their own pipeline, the game's is not known here
    const VsRegs* R = nullptr; const int cls = vsClass(&R); if (!cls) return;
    float rows[3][4]; int base = cls == 1 ? kWorldReg : kPaletteReg; const float* eye = VSC[6];
    if (cls == 2) {                                                          // the first bone may be one that is put away: then the first of the mesh's own that is not (the registers after its last bone are another draw's)
        const auto there = [&](int r) { for (int i = 0; i < 3; i++) if (!(std::fabs(VSC[r + i][3] - eye[i]) < kAway)) return false; return true; };
        if (!there(base)) {
            Mesh& m = meshOf(meshKey(d, *R, true), d, *R, true); readMesh(m); int b = 0;
            while (b < kMostBones && !((m.geo.used >> b & 1) && there(77 + 3 * b))) b++;
            if (b == kMostBones) return; base = 77 + 3 * b;
        }
    }
    for (int i = 0; i < 3; i++) memcpy(rows[i], VSC[base + i], 16);
    HostShip* s = nullptr; float best = 1e30f;
    for (HostShip& h : g_s) {
        if (!h.key || !h.count) continue;
        const float dx = rows[0][3] - h.m[9], dy = rows[1][3] - h.m[10], dz = rows[2][3] - h.m[11], q = dx * dx + dy * dy + dz * dz, reach = 0.6f * h.length + 20.f;
        if (q < reach * reach && q < best) { best = q; s = &h; }
    }
    if (!s) return;
    if (!thin::givesPlace(g_b.vs)) { g_noPlace++; WARN_ONCE("hdplace", "hull decals: a ship draw (%s) whose vertex shader does not hand on its place: no marks on it", g_shaders.find(curVS)->second.name.c_str()); return; }
    if (cls == 1) {                                                          // the hull draw: same axes as the ship; how far its origin is from hers (the model's own offset, for the log)
        float apart; if (sameFrame(rows, s->m, hullReach(s->length), &apart)) { g_matchedTree++; g_offSum += apart; g_offMax = std::max(g_offMax, (double)apart); }
    }
    const float ex = eye[0] - s->m[9], ey = eye[1] - s->m[10], ez = eye[2] - s->m[11];
    const float dist = std::sqrt(ex * ex + ey * ey + ez * ez), lod = s->lodM > 0.f ? s->lodM : 2500.f;
    if (!(dist < lod)) { g_tooFar++; return; }
    if (!targetBlends()) { g_refusedFmt++; WARN_ONCE("hdfmt", "hull decals: render target format of a ship draw does not blend, decals skipped there"); return; }
    if (!make()) return;
    const int q = (int)std::clamp<uint32_t>(s->quality, 1u, 3u), drawn = std::min(s->count, drawnFor(q));
    static Plan plan; const float (*w)[4] = &VSC[cls == 1 ? kWorldReg : kPaletteReg];   // its parts: have they moved since the marks came
    const uint64_t key = meshKey(d, *R, cls == 2); Mesh& mesh = meshOf(key, d, *R, cls == 2);
    if (cls == 2 || g_v.hullDecalsProbe) readMesh(mesh);                    // a palette: which bones are this mesh's is known only from its vertices
    s->parts.draw(g_pktNo, key, s->frame, w, cls == 1 ? 1u : mesh.geo.used, mesh.geo.ok ? &mesh.geo : nullptr, drawn, plan);
    if (plan.way == Way::NeedGeo) { readMesh(mesh); g_partUnknown++; }
    if (g_v.hullDecalsPlant == 2) plan.way = Way::Shared;                   // planted fault: parts drawn as if they stood still
    if (plan.way == Way::Nothing && !g_v.hullDecalsProbe) { g_partSkipped++; return; }
    const bool own = plan.way == Way::Own;
    float vp[4][4]; for (int i = 0; i < 4; i++) memcpy(vp[i], VSC[R->vp + i], 16);
    struct { float P[3][4]; float n[4]; float f[4]; } cbd;
    if (!placeToLocal(frameOf(g_v.hullDecalsPlant == 1 ? s->before : s->m), eye, cbd.P)) return;
    if (!(g_b.vp.Width > 0 && g_b.vp.Height > 0)) return;
    cbd.n[0] = (float)drawn; cbd.n[1] = (float)q; cbd.n[2] = q >= 2 ? 1.f : 0.f; cbd.n[3] = (float)g_v.hullDecalsDbg;
    cbd.f[0] = std::clamp((lod - dist) / (0.2f * lod), 0.f, 1.f); cbd.f[1] = cbd.f[2] = cbd.f[3] = 0.f;
    static_assert(sizeof cbd == 80, "cbHullDecalDraw");
    shipCb(*s); if (!s->cb) return;
    if (g_v.hullDecalsProbe) { measure(*s, key, mesh, plan, cls == 1, w, cbd.P, eye, vp, drawn); if (plan.way == Way::Nothing) { g_partSkipped++; return; } }
    D3D11_MAPPED_SUBRESOURCE ms; if (FAILED(ctx->Map(g_cbDraw.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) return;
    memcpy(ms.pData, &cbd, sizeof cbd); ctx->Unmap(g_cbDraw.Get(), 0);
    ID3D11Buffer* cbs[2] = {g_cbDraw.Get(), s->cb.Get()};
    // its PS, b8 / b9, blend and depth, the draw, then the game's PS / blend / depth back from g_b (hull_decal_packet.h drawPassRestoring):
    // the pipeline is left as the game's draw left it and g_b stays true, so quickDraw / the lean memo of bindState stay valid
    if (own) {
        if (FAILED(ctx->Map(g_cbParts.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) return;
        memcpy(ms.pData, &plan.cb, plan.bytes()); ctx->Unmap(g_cbParts.Get(), 0); g_partDraws++; g_partGroups += plan.groups - 1; g_partLeft += plan.left;
        drawPartsPassRestoring(*ctx.Get(), g_b, g_psParts.Get(), g_bs.Get(), g_dss.Get(), cbs, g_cbParts.Get(), vertsFor(d.type, d.primCount), d.startIndex, d.baseVertex);
    } else drawPassRestoring(*ctx.Get(), g_b, g_ps.Get(), g_bs.Get(), g_dss.Get(), cbs, vertsFor(d.type, d.primCount), d.startIndex, d.baseVertex);
    g_redraws++; s->draws++;
}
static void summary() {
    if (!on() && !g_pkts) return;
    int ships = 0, decals = 0; for (HostShip& s : g_s) if (s.key) { ships++; decals += s.count; }
    Log("hull decals: %u packets (%u bad), %u lists, %d ships / %d decals at the end; %llu decal draws, %llu beyond lod, %llu on a target that does not blend; "
        "hull draws matched %llu, ship pose -> hull draw offset mean %.3f m max %.3f m; soot streaks at most %d on a ship, longest %.1f m",
        g_pkts, g_bad, g_lists, ships, decals, (unsigned long long)g_redraws, (unsigned long long)g_tooFar, (unsigned long long)g_refusedFmt,
        (unsigned long long)g_matchedTree, g_matchedTree ? g_offSum / g_matchedTree : 0.0, g_offMax, g_sootMarks, g_sootMost);
    uint64_t tests = 0, taken = 0; for (HostShip& s : g_s) { tests += s.parts.touchTests; taken += s.parts.inherited; }
    Log("hull decals: moving parts: %llu draws with parts that moved (%llu part poses with marks, %llu left out), %llu draws without any mark on them, %llu before their mesh was read; meshes read %u (%u different, %u again, %u forgotten), refused %u, %.1f MB -> BSPCHECK hull_mesh %s; "
        "marks tested against a part %llu, taken over between levels of detail %llu", (unsigned long long)g_partDraws, (unsigned long long)g_partGroups, (unsigned long long)g_partLeft, (unsigned long long)g_partSkipped,
        (unsigned long long)g_partUnknown, g_meshRead, (unsigned)g_meshes.size(), g_meshAgain, g_meshForgot, g_meshRefused, g_geoBytes / 1048576.0, g_geoFull ? "FAIL" : "ok", (unsigned long long)tests, (unsigned long long)taken);
    Log("hull decals: %llu ship draws whose vertex shader gave no place, %u shaders without it -> BSPCHECK hull_place %s", (unsigned long long)g_noPlace, thin::g_placeFailed.load(), g_noPlace || thin::g_placeFailed ? "FAIL" : "ok");
    if (g_v.hullDecalsProbe) Log("hull decals: shake meter: %llu ship frames without a hull reference (another ship within reach of the marks): %llu samples, most %.3f px, not in the two figures below; %llu draws before their triangles were read or refused",
                                 (unsigned long long)g_shake.noReference, (unsigned long long)g_shake.strange.samples, g_shake.strange.most, (unsigned long long)g_unmeasured);
    if (g_v.hullDecalsProbe) for (const ShakeStats* t : {&g_shake.hull, &g_shake.parts}) {
        const bool hull = t == &g_shake.hull;
        Log("hull decals: shake of the marks on %s: %llu samples in %llu frames, mean %.4f px a frame, 99 %% under %.2f, most %.3f px (%.3f m), over %.1f px: %llu -> BSPCHECK hull_shake_%s %s", hull ? "the hull" : "turned parts",
            (unsigned long long)t->samples, (unsigned long long)g_shake.hull.frames, t->samples ? t->sum / t->samples : 0.0, t->share(0.99), t->most, t->mostM, kShakeGatePx, (unsigned long long)t->over, hull ? "hull" : "parts",
            t->over ? "FAIL" : t->samples < 1000 ? "too few samples" : "ok");
    }
}
}  // namespace hdecal
