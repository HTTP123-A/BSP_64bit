// fp_host_core.h (parallel_frame_1312, 13/12/2026, v2 render64_e2_1312 14/12, CHUA THU in game): the host side of the FRAME
// PACKET (shared\frame_packet.h) without Direct3D, so it can be tested offline (render64_e2_1312\work\host_test).
// bsp_r4host_fp.inl owns the mapping and the drawing; everything that decides something lives here:
//   PacketView  pointers into the mapping "Local\bsp_fp_<game pid>" (header, slots, SoA arrays, mesh / material tables)
//   Mirror      an owning copy of the host's D3D9-level state mirror (render / sampler states, textures, constant files, ...)
//   StateRef    pointers to a state mirror: the host's globals (RS, SS, TEX, VSC, ...) or a Mirror (tests)
//   Session     ring events OP_FP_FRAME / OP_FP_RANGE / OP_FP_CASCADE / old-way draw / OP_FRAME_END: range bookkeeping,
//               template per (camera, passGroup) per frame, compare of a packet object with the old-way draw, counters (also
//               per pass), materialBad, slot release, generation change, instancing groups (only counted); cascades (E2):
//               sorted jobs, or the multiset compare with the old-way draws of that camera
//   NewDrawer   MODE_NEW: save the mirror once per range, set template + material + mesh + object constants, restore
//   EmitDiff    the D3D9 records that turn one mirror into another (trace recording of packet draws)
// Rules: readable C++17, no windows.h / D3D11 here, no identifiers that clash with windows.h macros (min, max, near, far, ...).
#pragma once
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <intrin.h>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include "shared/frame_packet.h"
#include "shared/r4_ipc.h"

namespace fph {

// ------------------------------------------------------------------ the D3D9-level state mirror
constexpr uint32_t kRS = 256, kSamplers = 20, kSSTypes = 16, kRegs = 256, kStreams = 16, kClipPlanes = 6;
constexpr uint32_t kVertexSampler0 = 257;   // D3DVERTEXTEXTURESAMPLER0: host sampler slots 16..19 are 257..260 in records
struct Stream { uint32_t id, off, stride; };
struct Mirror {
    uint32_t rs[kRS];
    uint32_t ss[kSamplers][kSSTypes];
    uint32_t tex[kSamplers];
    float vsc[kRegs][4], psc[kRegs][4];
    float clip[kClipPlanes][4];
    uint32_t vs, ps, decl, fvf, ib;
    Stream stream[kStreams];
    uint32_t freq[kStreams];
    uint32_t rt[4], ds;
    float vp[6];          // x, y, w, h, minZ, maxZ (D3D11_VIEWPORT layout)
    int32_t scissor[4];   // left, top, right, bottom (D3D11_RECT layout)
};
struct StateRef {
    uint32_t* rs; uint32_t (*ss)[kSSTypes]; uint32_t* tex;
    float (*vsc)[4]; float (*psc)[4]; float (*clip)[4];
    uint32_t *vs, *ps, *decl, *fvf, *ib;
    Stream* stream; uint32_t* freq; uint32_t* rt; uint32_t* ds;
    float* vp; int32_t* scissor;
};
inline StateRef RefOf(Mirror& m) {
    return StateRef{m.rs, m.ss, m.tex, m.vsc, m.psc, m.clip, &m.vs, &m.ps, &m.decl, &m.fvf, &m.ib, m.stream, m.freq, m.rt, &m.ds, m.vp, m.scissor};
}
inline void Capture(const StateRef& s, Mirror& m) {
    memcpy(m.rs, s.rs, sizeof m.rs); memcpy(m.ss, s.ss, sizeof m.ss); memcpy(m.tex, s.tex, sizeof m.tex);
    memcpy(m.vsc, s.vsc, sizeof m.vsc); memcpy(m.psc, s.psc, sizeof m.psc); memcpy(m.clip, s.clip, sizeof m.clip);
    m.vs = *s.vs; m.ps = *s.ps; m.decl = *s.decl; m.fvf = *s.fvf; m.ib = *s.ib;
    memcpy(m.stream, s.stream, sizeof m.stream); memcpy(m.freq, s.freq, sizeof m.freq);
    memcpy(m.rt, s.rt, sizeof m.rt); m.ds = *s.ds; memcpy(m.vp, s.vp, sizeof m.vp); memcpy(m.scissor, s.scissor, sizeof m.scissor);
}
inline void Restore(const Mirror& m, const StateRef& s) {
    memcpy(s.rs, m.rs, sizeof m.rs); memcpy(s.ss, m.ss, sizeof m.ss); memcpy(s.tex, m.tex, sizeof m.tex);
    memcpy(s.vsc, m.vsc, sizeof m.vsc); memcpy(s.psc, m.psc, sizeof m.psc); memcpy(s.clip, m.clip, sizeof m.clip);
    *s.vs = m.vs; *s.ps = m.ps; *s.decl = m.decl; *s.fvf = m.fvf; *s.ib = m.ib;
    memcpy(s.stream, m.stream, sizeof m.stream); memcpy(s.freq, m.freq, sizeof m.freq);
    memcpy(s.rt, m.rt, sizeof m.rt); *s.ds = m.ds; memcpy(s.vp, m.vp, sizeof m.vp); memcpy(s.scissor, m.scissor, sizeof m.scissor);
}

// ------------------------------------------------------------------ draws, objects, shader registers
enum : uint32_t { DK_NONE = 0, DK_SEQ = 1, DK_INDEXED = 2, DK_UP = 3 };   // DrawPrimitive, DrawIndexedPrimitive, *UP
struct DrawArgs { uint32_t kind, prim; int32_t baseVertex; uint32_t minIndex, numVertices, startIndex, primCount; };
// ------------------------------------------------------------------ what a DX9 shader reads (stale registers)
// A D3D9 draw keeps every constant register / texture the earlier draws left; a shader only reads some of them. Compare and
// materialBad must look only at those (registers of other passes hold stale values that differ from draw to draw).
struct RegMask {
    uint32_t bits[kRegs / 32] = {};
    void Set(uint32_t r) { if (r < kRegs) bits[r >> 5] |= 1u << (r & 31); }
    void SetRange(uint32_t first, uint32_t n) { for (uint32_t r = first; r < first + n && r < kRegs; r++) Set(r); }
    void SetAll() { memset(bits, 0xFF, sizeof bits); }
    bool Has(uint32_t r) const { return r < kRegs && ((bits[r >> 5] >> (r & 31)) & 1u) != 0; }
};
struct ShaderRead {
    bool known = false;     // false = unknown: every register / sampler counts as read (the old behaviour)
    RegMask consts;         // float constant registers c0..c255 the shader reads from the constant file (def'd registers excluded)
    uint32_t samplers = 0;  // mirror sampler slots: bit s = s0..s15 of a PS, bit 16 + s = vertex texture sampler s of a VS
};
constexpr uint32_t kFourccCTAB = 0x42415443;   // 'CTAB' comment block (D3DX constant table)
inline uint32_t Dx9RegType(uint32_t t) { return ((t >> 28) & 7u) | ((t >> 8) & 0x18u); }
// float4 register ranges of the CTAB comment (data = bytes after the FOURCC token): used for relative addressing c[a0 + n]
inline void Dx9CtabRanges(const uint8_t* d, size_t bytes, std::vector<std::pair<uint32_t, uint32_t>>& out) {
    auto u32 = [&](size_t o) { uint32_t v = 0; if (o + 4 <= bytes) memcpy(&v, d + o, 4); return v; };
    auto u16 = [&](size_t o) { uint16_t v = 0; if (o + 2 <= bytes) memcpy(&v, d + o, 2); return (uint32_t)v; };
    if (bytes < 28) return;
    const uint32_t count = u32(12), info = u32(16);
    for (uint32_t i = 0; i < count && info + 20ull * (i + 1) <= bytes; i++) {
        const size_t o = info + 20ull * i;
        if (u16(o + 4) == 2 /* D3DXRS_FLOAT4 */) out.push_back({u16(o + 6), u16(o + 8)});
    }
}
// Scan DX9 shader bytecode (SM2 / SM3: instruction lengths are encoded) for the constant registers and samplers it reads.
// Source operands of type CONST mark their register; a relatively addressed c[a0 + n] marks the CTAB constant that holds n
// (no CTAB entry: n..c255). When c[n] itself is a "def" the array is a literal table of the shader (bush*: 20 shaders index such a
// table, the registers behind it are never read). Registers written by "def" are not read from the constant file. SM1, CONST2..4 operands or
// broken bytecode: known = false (everything counts as read).
inline bool ScanShaderReads(const uint32_t* tok, size_t n, ShaderRead& out) {
    out = ShaderRead{};
    if (!tok || n < 2) return false;
    const uint32_t ver = tok[0], kind = ver >> 16, major = (ver >> 8) & 0xFF;
    if ((kind != 0xFFFF && kind != 0xFFFE) || major < 2) return false;
    const bool isVS = kind == 0xFFFE;
    std::vector<std::pair<uint32_t, uint32_t>> ctab; std::vector<uint32_t> rel; RegMask defined; ShaderRead r;
    auto sampler = [&](uint32_t reg) { const uint32_t s = isVS ? 16 + reg : reg; if (s < kSamplers) r.samplers |= 1u << s; };
    for (size_t i = 1; i < n;) {
        const uint32_t t = tok[i], op = t & 0xFFFF;
        if (t == 0x0000FFFF) {   // end
            for (uint32_t base : rel) {
                bool found = false;
                for (auto& c : ctab) if (base >= c.first && base < c.first + c.second) { r.consts.SetRange(c.first, c.second); found = true; }
                if (!found && !defined.Has(base)) r.consts.SetRange(base, kRegs - (base < kRegs ? base : kRegs));
            }
            for (uint32_t w = 0; w < kRegs / 32; w++) r.consts.bits[w] &= ~defined.bits[w];
            r.known = true; out = r; return true;
        }
        if (op == 0xFFFE) {      // comment: length in bits 16..30
            const size_t len = (t >> 16) & 0x7FFF;
            if (i + 1 + len > n) return false;
            if (len >= 1 && tok[i + 1] == kFourccCTAB) Dx9CtabRanges(reinterpret_cast<const uint8_t*>(tok + i + 2), (len - 1) * 4, ctab);
            i += 1 + len; continue;
        }
        const size_t len = (t >> 24) & 0x0F;
        if (i + 1 + len > n) return false;
        const uint32_t* p = tok + i + 1;
        if (op == 0x51) { if (len >= 1 && Dx9RegType(p[0]) == 2) defined.Set(p[0] & 0x7FF); }          // def c#, 4 literals
        else if (op == 0x1F) { if (len >= 2 && Dx9RegType(p[1]) == 10) sampler(p[1] & 0x7FF); }       // dcl: usage token, register
        else if (op != 0x2F && op != 0x30) {                                                            // not defb / defi (literals)
            for (size_t k = 0; k < len; k++) {
                const uint32_t pt = p[k], type = Dx9RegType(pt), reg = pt & 0x7FF;
                if (type == 2) { if (pt & (1u << 13)) rel.push_back(reg); else r.consts.Set(reg); }
                else if (type == 11 || type == 12 || type == 13) return false;                          // CONST2..4: give up
                else if (type == 10) sampler(reg);
                if (pt & (1u << 13)) k++;                                                               // relative address token
            }
        }
        i += 1 + len;
    }
    return false;   // no end token
}

// first register of cWorldMat of a VS (vs_regs.tsv), -1 = unknown; read = what the shader reads (VS or PS id)
struct ShaderRegs { int world = -1; ShaderRead read; };
inline bool RegsOk(int first) { return first >= 0 && first <= (int)kRegs - 4; }

constexpr uint32_t kTexStages = 8;        // MaterialDesc::tex: texture stages 0..7 belong to the material
constexpr uint32_t kNoReg = 255;          // MaterialDesc registers: the shader has none
constexpr uint32_t kObjLights = 4;        // light indices of one object (ObjExtra::light), cPointLightsData[4] of the shaders
constexpr uint32_t kObjBlocks = 2;        // constant blocks of one object (VS, PS)
constexpr uint32_t kMaskCameras = 4;      // E2: cameras an OF_MULTI object can name (bits 12..15)
constexpr uint32_t kOwnConsts = 2 * fp::kElemPairs + 1 + 2 * kObjLights + 3;   // most registers EachConst can write

struct Object {
    uint32_t slot = 0, index = 0;
    uint32_t mesh = 0, material = 0, flags = 0, order = 0;
    uint32_t cam = 0;                     // camera it is drawn for: flag bits 8..11, or CascadeRec::camera for an E2 object
    float row[3][4] = {};                 // world rows (OF_STATIC: already fetched)
    float visibility[4] = {};             // cVisibility: {ObjExtra::visibility, 0, 0, 0}
    float fade[4] = {};                   // cLodFade: {ObjExtra::fade, 0, 0, 0}
    fp::MeshDesc md{}; fp::MaterialDesc mat{};
    // checked pointers into the mapping (tables are append-only within a generation, the slot is ours until hostFramesDone)
    uint32_t freq[2] = {1, 1};            // SetStreamSourceFreq of streams 0, 1 (instanced objects bring their own)
    uint32_t elems = 0; const fp::ElemDesc* elem = nullptr;
    uint32_t lights = 0; const fp::LightDesc* light[kObjLights] = {};
    uint32_t blocks = 0; struct { uint32_t reg, count; bool ps; const float (*v)[4]; } block[kObjBlocks] = {};   // constant blocks
    bool indexed() const { return (flags & fp::OF_INDEXED) != 0; }
    DrawArgs args() const {
        if (indexed()) return DrawArgs{DK_INDEXED, md.prim, md.baseVertex, md.minIndex, md.numVertices, md.startIndex, md.primCount};
        return DrawArgs{DK_SEQ, md.prim, 0, 0, 0, md.startIndex, md.primCount};
    }
};
// MODE_NEW: one object the host draws (regs.world = resolved). constStart != 0 = the live rule (shared\frame_packet.h v3): only the constants
// from that register on come from the template, everything else is the mirror as the range record found it.
// tmpl = nullptr (MF_SELF, v5): those constants are all the object's own (a register it does not bring is read by no shader of it).
struct Job { Object obj; const Mirror* tmpl = nullptr; ShaderRegs regs; uint32_t constStart = 0; bool snap = false; };   // snap: JobState() after Set

// The constants an object brings besides its world rows: f(isPS, register, const float[4]) for the element scale / offset of
// its mesh, the light count, the data of its lights and its visibility. NewDrawer writes them, Compare expects them.
// The pointers stay valid as long as the object.
template <class F> inline void EachConst(const Object& o, F&& f) {
    static const float kCount[kObjLights + 1][4] = {{0, 0, 0, 0}, {1, 0, 0, 0}, {2, 0, 0, 0}, {3, 0, 0, 0}, {4, 0, 0, 0}};
    const fp::MaterialDesc& m = o.mat;
    for (uint32_t i = 0; i < o.elems; i++) {
        if (m.scaleReg != kNoReg) f(false, (uint32_t)m.scaleReg + i, o.elem->scale[i]);
        if (m.offsetReg != kNoReg) f(false, (uint32_t)m.offsetReg + i, o.elem->offset[i]);
    }
    if (m.lightCountReg != kNoReg) {
        f(false, (uint32_t)m.lightCountReg, kCount[o.lights]);
        for (uint32_t i = 0; i < o.lights && m.lightDataReg != kNoReg; i++) {
            f(false, (uint32_t)m.lightDataReg + 2 * i, o.light[i]->a);
            f(false, (uint32_t)m.lightDataReg + 2 * i + 1, o.light[i]->b);
        }
    }
    if (m.fadeRegPS) f(true, m.fadeRegPS, o.fade);
    if (m.visRegPS != kNoReg) f(true, (uint32_t)m.visRegPS, o.visibility);
    if (m.visRegVS != kNoReg) f(false, (uint32_t)m.visRegVS, o.visibility);
}
// first register of cWorldMat for a material: the DLL's worldReg, else the host's own CTAB lookup (vs_regs.tsv);
// both known and different = nobody knows what is right: kWorldConflict (not drawn, material bad)
constexpr int kWorldConflict = -2;
inline int WorldReg(const fp::MaterialDesc& m, int hostReg) {
    if (m.flags & fp::MF_NO_WORLD) return RegsOk(hostReg) ? kWorldConflict : -1;   // (-1 is right there: NoWorld below)
    if (m.worldReg == kNoReg) return hostReg;
    if (RegsOk(hostReg) && hostReg != (int)m.worldReg) return kWorldConflict;
    return (int)m.worldReg;
}

inline bool NoWorld(const fp::MaterialDesc& m, int reg) { return (m.flags & fp::MF_NO_WORLD) && reg == -1; }

// ------------------------------------------------------------------ the mapping
struct PacketView {
    uint8_t* base = nullptr; size_t bytes = 0;
    fp::Header* hdr() const { return reinterpret_cast<fp::Header*>(base); }
    fp::SlotHeader* slot(uint32_t s) const { return reinterpret_cast<fp::SlotHeader*>(base + fp::SlotOffset(s)); }
    template <class T> T* soa(uint32_t s, uint32_t off) const { return reinterpret_cast<T*>(base + fp::SlotOffset(s) + off); }
    const fp::MeshDesc* meshes() const { return reinterpret_cast<const fp::MeshDesc*>(base + fp::kMeshTableOffset); }
    const fp::MaterialDesc* materials() const { return reinterpret_cast<const fp::MaterialDesc*>(base + fp::kMaterialTableOffset); }
    const fp::ElemDesc* elems() const { return reinterpret_cast<const fp::ElemDesc*>(base + fp::kElemTableOffset); }
    const fp::StaticWorld* statics() const { return reinterpret_cast<const fp::StaticWorld*>(base + fp::kStaticTableOffset); }
    const fp::LightDesc* lights(uint32_t s) const { return soa<const fp::LightDesc>(s, fp::SlotLayout::kLights); }
};
// magic / version / sizes of a mapping the DLL made; false + reason when the host must not use it
inline bool CheckHeader(const uint8_t* base, size_t bytes, uint32_t gamePid, std::string& why) {
    char b[192];
    if (!base || bytes < fp::kMappingBytes) { snprintf(b, sizeof b, "mapping %zu bytes, need %u", bytes, fp::kMappingBytes); why = b; return false; }
    const fp::Header& h = *reinterpret_cast<const fp::Header*>(base);
    if (h.magic != fp::kMagic || h.version != fp::kVersion) { snprintf(b, sizeof b, "magic %08X version %u (host knows %08X version %u)", h.magic, h.version, fp::kMagic, fp::kVersion); why = b; return false; }
    if (h.headerBytes != fp::kHeaderBytes || h.slotBytes != fp::SlotLayout::kBytes || h.maxObjects != fp::kMaxObjects || h.maxMeshes != fp::kMaxMeshes ||
        h.maxMaterials != fp::kMaxMaterials || h.maxCameras != fp::kMaxCameras) {
        snprintf(b, sizeof b, "sizes differ: header %u slot %u objects %u meshes %u materials %u cameras %u", h.headerBytes, h.slotBytes, h.maxObjects, h.maxMeshes, h.maxMaterials, h.maxCameras);
        why = b; return false;
    }
    if (gamePid && h.gamePid && h.gamePid != gamePid) { snprintf(b, sizeof b, "game pid %u, ring says %u", h.gamePid, gamePid); why = b; return false; }
    return true;
}

// ------------------------------------------------------------------ small pure helpers
// world rows: bit-exact is expected; within 4 ULP or 1e-6 relative is accepted (and counted as inexact)
inline bool WorldClose(float a, float b, bool& exact) {
    uint32_t ua, ub; memcpy(&ua, &a, 4); memcpy(&ub, &b, 4);
    if (ua == ub) return true;
    exact = false;
    if (std::isnan(a) || std::isnan(b)) return false;
    if (a == b) return true;                                            // +0 / -0
    if (((ua ^ ub) >> 31) == 0 && (ua > ub ? ua - ub : ub - ua) <= 4) return true;
    const float big = std::fabs(a) > std::fabs(b) ? std::fabs(a) : std::fabs(b);
    return std::fabs(a - b) <= 1e-6f * big;
}
// (mesh, material) groups with at least 2 objects in `keys` (sorted in place): instancing candidates, counted only
inline void CountGroups(std::vector<uint64_t>& keys, uint64_t& groups, uint64_t& objects) {
    std::sort(keys.begin(), keys.end());
    for (size_t i = 0; i < keys.size();) {
        size_t j = i + 1; while (j < keys.size() && keys[j] == keys[i]) ++j;
        if (j - i >= 2) { groups++; objects += j - i; }
        i = j;
    }
}

// ------------------------------------------------------------------ counters
struct Counters {
    // written into fp::Header by Publish() (the DLL logs them)
    uint32_t cmpFrames = 0, cmpDraws = 0, cmpMatched = 0, cmpBad = 0, cmpMissing = 0, cmpExtra = 0;
    uint32_t cmpBadMesh = 0, cmpBadArgs = 0, cmpBadWorld = 0, cmpBadOrder = 0, cmpBadConst = 0, cmpBadShader = 0;
    uint32_t newDraws = 0, newRanges = 0, newSkipped = 0, newNoTemplate = 0;   // (newSkipped: nothing is culled here, stays 0)
    uint32_t passBad[8] = {}, passMatched[8] = {}, passNew[8] = {}, passNotDrawn[8] = {};   // by RangeRec::pass (0 = unknown id)
    uint32_t e2Cmp = 0, e2CmpBad = 0, e2Draws = 0, e2NotDrawn = 0, e2Ranges = 0;            // OP_FP_CASCADE (E2)
    // host only (log lines)
    uint64_t frames = 0, packetFrames = 0, badFrames = 0, rangesNew = 0, rangesCmp = 0, rangesBad = 0, objectsBad = 0;
    uint64_t staleRanges = 0, staleObjects = 0, genChanges = 0, droppedAtGen = 0;
    uint64_t templates = 0, templateNoDraw = 0, cmpNoTemplate = 0, cmpState = 0, cmpWorldInexact = 0, cmpWorldNoReg = 0;
    uint64_t newNoWorld = 0, newOrderBad = 0, windowOther = 0, materialsMarked = 0, materialsForgiven = 0, hidden = 0;
    uint64_t rangeGroups = 0, rangeGroupObjs = 0, frameGroups = 0, frameGroupObjs = 0;
    uint64_t constRegDiff[2][kRegs] = {};   // compare: how often each VS [0] / PS [1] register differed from the template
    // stale: differences in registers / samplers the draw's shaders do not read (log only, never bad)
    uint64_t staleRegDiffs = 0, staleSamplerDiffs = 0, cmpStaleOnly = 0, readUnknown = 0;
    uint64_t cmpOwnConst = 0;               // compared draws whose element / light / visibility constants were not the packet's
    uint64_t cmpElemPast = 0;               // scale / offset registers the VS reads past the mesh's element count (old way: left over
                                            // from the previous draw) that differed from the template: these materials get marked bad
    uint64_t worldConflict = 0;             // objects whose worldReg is not the host's cWorldMat register
    // E2: in a cascade range but not of that camera; matched by WorldClose only; only in another pass group; only a draw its own
    // range compare found bad; old-way draws (no templates) of a compared camera that no E2 object claimed (MODE_NEW would lose them)
    uint64_t e2Masked = 0, e2Inexact = 0, e2OtherGroup = 0, e2OnlyBadDraw = 0, e2OldUnclaimed = 0;
};

// difference reasons of one compared draw
enum : uint32_t { R_MESH = 1, R_ARGS = 2, R_WORLD = 4, R_ORDER = 8, R_CONST = 16, R_SHADER = 32, R_STATE = 64, R_NOTEMPLATE = 128 };

using RegsFn = ShaderRegs (*)(void* ctx, uint32_t vsId);
using LogFn = void (*)(void* ctx, const char* line);

// ------------------------------------------------------------------ the session (one per open mapping)
class Session {
public:
    PacketView pv;
    Counters c;
    RegsFn regsOf = nullptr; void* regsCtx = nullptr;
    LogFn log = nullptr; void* logCtx = nullptr;
    const char* (*nameOf)(uint32_t shader) = nullptr;   // shader name for the log
    uint32_t diffLogLimit = 40;   // differences / missing / extra logged with details (then only counted)

    bool Attach(uint8_t* base, size_t bytes, uint32_t gamePid, std::string& why) {
        if (!CheckHeader(base, bytes, gamePid, why)) return false;
        pv.base = base; pv.bytes = bytes;
        fp::Header& h = *pv.hdr();
        // a restarted host continues the DLL-visible counters instead of resetting them
        c.cmpFrames = h.cmpFrames; c.cmpDraws = h.cmpDraws; c.cmpMatched = h.cmpMatched; c.cmpBad = h.cmpBad; c.cmpMissing = h.cmpMissing; c.cmpExtra = h.cmpExtra;
        c.cmpBadMesh = h.cmpBadMesh; c.cmpBadArgs = h.cmpBadArgs; c.cmpBadWorld = h.cmpBadWorld; c.cmpBadOrder = h.cmpBadOrder; c.cmpBadConst = h.cmpBadConst;
        c.cmpBadShader = h.cmpBadShader; c.newDraws = h.newDraws; c.newRanges = h.newRanges; c.newSkipped = h.newSkipped; c.newNoTemplate = h.newNoTemplate;
        for (int p = 0; p < 8; p++) { c.passBad[p] = h.passBad[p]; c.passMatched[p] = h.passMatched[p]; c.passNew[p] = h.passNew[p]; c.passNotDrawn[p] = h.passNotDrawn[p]; }
        c.e2Cmp = h.e2Cmp; c.e2CmpBad = h.e2CmpBad; c.e2Draws = h.e2Draws; c.e2NotDrawn = h.e2NotDrawn; c.e2Ranges = h.e2Ranges;
        gen_ = h.generation; frame_ = FrameState{}; ResetFrameState();
        std::atomic_thread_fence(std::memory_order_seq_cst);
        h.hostOpen = 1;
        return true;
    }
    void Detach() {
        if (!pv.base) return;
        Publish();
        pv.hdr()->hostOpen = 0;
        pv = PacketView{};
    }
    bool Attached() const { return pv.base != nullptr; }
    uint32_t Generation() const { return gen_; }

    // OP_FP_FRAME: slot `slot` holds frame `frame`
    void OnFrame(const fp::FrameRec& f) {
        if (!Attached()) return;
        CheckGeneration();
        EndWindow(true);
        frame_ = FrameState{};
        ResetFrameState();
        serial_++;
        if (f.slot >= fp::kSlots) { c.badFrames++; Diff("frame record with slot %u (frame %u): ranges of this frame ignored", f.slot, f.frame); return; }
        const fp::SlotHeader& sh = *pv.slot(f.slot);
        if (sh.frame != f.frame) { c.badFrames++; Diff("slot %u holds frame %u, record says %u: ranges of this frame ignored", f.slot, sh.frame, f.frame); return; }
        frame_.valid = true; frame_.slot = f.slot; frame_.frame = f.frame; frame_.gen = gen_;
    }

    // OP_FP_RANGE. MODE_COMPARE: the objects wait for the next old-way draws. MODE_NEW: `jobs` = the objects the host draws
    // now (a template of their (camera, passGroup) exists this frame); OF_TEMPLATE objects arm the capture of the next draw.
    // live = the state mirror at this record (the live rule, MaterialDesc::constStart); nullptr = everything from the template.
    void OnRange(const fp::RangeRec& r, std::vector<Job>& jobs, const StateRef* live = nullptr) {
        jobs.clear();
        haveRangeState_ = false;
        if (!Attached()) return;
        const bool isNew = r.mode == fp::MODE_NEW;
        const uint32_t pass = r.pass < 8 ? r.pass : 0, claimed = (std::min)(r.count, fp::kMaxObjects);
        const bool genChanged = CheckGeneration();   // first: objects of an old generation are dropped, not missing
        EndWindow(true);
        if (genChanged || !frame_.valid || frame_.gen != gen_) {   // tables may have restarted since the frame began
            c.staleRanges++; c.staleObjects += claimed; if (isNew) NotDrawn(pass, claimed);
            return;
        }
        if ((r.mode != fp::MODE_NEW && r.mode != fp::MODE_COMPARE) || !SpanOk(r.slot, r.first, r.count) || HasMulti(r.first, r.count)) {
            c.rangesBad++; if (isNew) NotDrawn(pass, claimed); else Missing(pass, claimed);
            Diff("bad range: slot %u first %u count %u mode %u pass %u (frame slot %u, %u objects; or an OF_MULTI object inside)", r.slot, r.first, r.count, r.mode, r.pass, frame_.slot, pv.slot(frame_.slot)->objects);
            return;
        }
        if (isNew) { c.rangesNew++; c.newRanges++; } else { c.rangesCmp++; frame_.cmp = true; }
        if (!isNew && live) { Capture(*live, rangeState_); rangeState_.freq[0] = rangeState_.freq[1] = 1; haveRangeState_ = true; }   // what MODE_NEW would draw with
        const Limits lim = CurrentLimits();
        rangeKeys_.clear();
        for (uint32_t i = r.first; i < r.first + r.count; i++) {
            Object o;
            if (!Read(i, lim, o)) {
                c.objectsBad++; if (isNew) NotDrawn(pass, 1); else Missing(pass, 1);
                Diff("bad object: frame %u obj %u (mesh %u, material %u, flags %X): an index or register out of its table, %s", frame_.frame, i, o.mesh, o.material, o.flags, isNew ? "not drawn" : "not compared");
                continue;
            }
            const bool orderBad = frame_.haveOrder[pass] && o.order <= frame_.lastOrder[pass];
            frame_.haveOrder[pass] = true; frame_.lastOrder[pass] = o.order;
            const uint64_t key = ((uint64_t)o.mesh << 32) | o.material;
            rangeKeys_.push_back(key); frameKeys_.push_back(key);
            if (!isNew) { pending_.push_back(Pending{o, orderBad, pass}); continue; }
            if (orderBad) c.newOrderBad++;
            if ((o.flags & (fp::OF_TEMPLATE | fp::OF_SELF)) == fp::OF_TEMPLATE) {   // drawn the old way right after this range: snapshot its state there
                if (armed_) c.templateNoDraw++;
                armed_ = true; armedKey_ = TemplateKey(o.cam, o.mat.passGroup);
                continue;
            }
            const bool self = live && (o.mat.flags & fp::MF_SELF) && o.mat.constStart;
            const Template* t = self ? nullptr : FindTemplate(o.cam, o.mat.passGroup);
            if (!t && !self) { NotDrawn(pass, 1); Diff("new: no template for camera %u group %u (frame %u, obj %u, material %u): not drawn", o.cam, o.mat.passGroup, frame_.frame, o.index, o.material); continue; }
            ShaderRegs rg;
            if (!PlaceWorld(o, rg)) { NotDrawn(pass, 1); continue; }
            jobs.push_back(Job{o, t ? &t->state : nullptr, rg, live ? o.mat.constStart : 0u, self && (o.flags & fp::OF_TEMPLATE)});
            c.newDraws++; c.passNew[pass]++;
        }
        CountGroups(rangeKeys_, c.rangeGroups, c.rangeGroupObjs);
    }

    // the mirror as Set left it for a job with snap = the template of its (camera, passGroup)
    void JobState(const Job& j, const StateRef& live) { Snapshot(TemplateKey(j.obj.cam, j.obj.mat.passGroup), live); }

    // OP_FP_CASCADE (E2): the OF_MULTI objects of [first, first + count) whose mask has bit `camera`.
    // MODE_NEW: `jobs` = these objects with the templates of that camera, sorted by (passGroup, material, mesh) to save state
    // changes (depth only: the order does not matter). MODE_COMPARE: the old way drew the whole cascade before this record; every
    // object must find its own equal old-way draw of that camera (CompareCascade).
    void OnCascade(const fp::CascadeRec& r, std::vector<Job>& jobs) {
        jobs.clear();
        if (!Attached()) return;
        const bool isNew = r.mode == fp::MODE_NEW;
        const uint32_t claimed = (std::min)(r.count, fp::kMaxObjects);
        const bool genChanged = CheckGeneration();
        EndWindow(true);   // a template still armed or objects still waiting: their draw should have come before this record
        if (genChanged || !frame_.valid || frame_.gen != gen_) {
            c.staleRanges++; c.staleObjects += claimed; if (isNew) c.e2NotDrawn += claimed;
            return;
        }
        if ((r.mode != fp::MODE_NEW && r.mode != fp::MODE_COMPARE) || !SpanOk(r.slot, r.first, r.count) || r.camera >= kMaskCameras) {
            c.rangesBad++; if (isNew) c.e2NotDrawn += claimed; else { c.e2Cmp += claimed; c.e2CmpBad += claimed; }
            DiffE2("bad cascade range: slot %u first %u count %u camera %u mode %u (frame slot %u, %u objects)", r.slot, r.first, r.count, r.camera, r.mode, frame_.slot, pv.slot(frame_.slot)->objects);
            return;
        }
        c.e2Ranges++;
        const Limits lim = CurrentLimits();
        const uint32_t bit = 1u << (fp::OF_MASK_SHIFT + r.camera);
        const uint32_t* flags = pv.soa<const uint32_t>(frame_.slot, fp::SlotLayout::kFlags);
        const uint32_t* mesh = pv.soa<const uint32_t>(frame_.slot, fp::SlotLayout::kMesh);
        const uint32_t* material = pv.soa<const uint32_t>(frame_.slot, fp::SlotLayout::kMaterial);
        e2Keys_.clear();
        for (uint32_t i = r.first; i < r.first + r.count; i++) {
            if (!(flags[i] & fp::OF_MULTI) || !(flags[i] & bit)) { c.e2Masked++; continue; }
            e2Keys_.push_back(E2Key{material[i] < lim.materials ? pv.materials()[material[i]].passGroup : 0, material[i], mesh[i], i});
        }
        std::sort(e2Keys_.begin(), e2Keys_.end(), [](const E2Key& a, const E2Key& b) {
            if (a.group != b.group) return a.group < b.group;
            if (a.material != b.material) return a.material < b.material;
            return a.mesh != b.mesh ? a.mesh < b.mesh : a.index < b.index;
        });
        e2Objs_.clear();
        for (const E2Key& k : e2Keys_) {
            Object o;
            const bool ok = Read(k.index, lim, o);
            o.cam = r.camera;
            if (!isNew) c.e2Cmp++;
            if (!ok) {
                c.objectsBad++; if (isNew) c.e2NotDrawn++; else c.e2CmpBad++;
                DiffE2("bad object: frame %u obj %u (mesh %u, material %u, flags %X): an index or register out of its table", frame_.frame, o.index, o.mesh, o.material, o.flags);
                continue;
            }
            const Template* t = FindTemplate(o.cam, o.mat.passGroup);
            if (isNew && !t) {
                c.e2NotDrawn++;
                DiffE2("no template for camera %u group %u (frame %u, obj %u, material %u): not drawn", o.cam, o.mat.passGroup, frame_.frame, o.index, o.material);
                continue;
            }
            ShaderRegs rg;
            if (!PlaceWorld(o, rg)) { if (isNew) c.e2NotDrawn++; else c.e2CmpBad++; continue; }
            if (isNew) { jobs.push_back(Job{o, &t->state, rg}); c.e2Draws++; }
            else e2Objs_.push_back(o);
        }
        if (!isNew) { frame_.cmp = true; frame_.e2Cameras |= 1u << r.camera; CompareCascade(); }
    }

    // every old-way draw the host executes (D3D9-level, after r7s expansion), with the live mirror at that draw
    void OnOldDraw(const StateRef& live, const DrawArgs& a) {
        if (!Attached() || !frame_.valid) return;
        if ((armed_ || window_ || !pending_.empty()) && CheckGeneration()) return;   // waiting objects of an old generation: dropped
        if (armed_) { armed_ = false; Snapshot(armedKey_, live); }
        if (!pending_.empty()) {
            const Pending e = pending_.front(); pending_.erase(pending_.begin());
            if (e.obj.flags & fp::OF_TEMPLATE) Snapshot(TemplateKey(e.obj.cam, e.obj.mat.passGroup), live);
            Compare(e, live, a);
            window_ = true; windowId_ = IdOf(live, a); windowPass_ = e.pass;
            return;
        }
        if (window_) {
            if (SameId(windowId_, IdOf(live, a))) { c.cmpExtra++; c.passBad[windowPass_]++; DiffTo(extraLogged_, "extra ", "frame %u, the draw of the last compared object came again (prim %u start %u count %u)", frame_.frame, a.prim, a.startIndex, a.primCount); }
            else c.windowOther++;
        }
    }

    // OP_FRAME_END of game frame `frame` (u32 of the record): missing objects, slot released, hostFramesDone
    void OnFrameEnd(uint32_t frame) {
        if (!Attached()) return;
        CheckGeneration();
        EndWindow(true);
        CountGroups(frameKeys_, c.frameGroups, c.frameGroupObjs);
        CountUnclaimed();
        if (frame_.cmp) c.cmpFrames++;
        c.frames++;
        Forgive();
        if (frame_.valid) {
            c.packetFrames++;
            fp::SlotHeader& sh = *pv.slot(frame_.slot);
            if (frame_.frame != frame) Diff("frame end %u but the packet frame was %u", frame, frame_.frame);
            if (sh.frame == frame_.frame) sh.state = 0;
        }
        std::atomic_thread_fence(std::memory_order_seq_cst);   // slot free before the DLL may see the frame as done
        pv.hdr()->hostFramesDone = frame;
        frame_ = FrameState{};
        Publish();
    }

    void Publish() {
        if (!Attached()) return;
        fp::Header& h = *pv.hdr();
        h.cmpFrames = c.cmpFrames; h.cmpDraws = c.cmpDraws; h.cmpMatched = c.cmpMatched; h.cmpBad = c.cmpBad; h.cmpMissing = c.cmpMissing; h.cmpExtra = c.cmpExtra;
        h.cmpBadMesh = c.cmpBadMesh; h.cmpBadArgs = c.cmpBadArgs; h.cmpBadWorld = c.cmpBadWorld; h.cmpBadOrder = c.cmpBadOrder; h.cmpBadConst = c.cmpBadConst;
        h.cmpBadShader = c.cmpBadShader; h.newDraws = c.newDraws; h.newRanges = c.newRanges; h.newSkipped = c.newSkipped; h.newNoTemplate = c.newNoTemplate;
        for (int p = 0; p < 8; p++) { h.passBad[p] = c.passBad[p]; h.passMatched[p] = c.passMatched[p]; h.passNew[p] = c.passNew[p]; h.passNotDrawn[p] = c.passNotDrawn[p]; }
        h.e2Cmp = c.e2Cmp; h.e2CmpBad = c.e2CmpBad; h.e2Draws = c.e2Draws; h.e2NotDrawn = c.e2NotDrawn; h.e2Ranges = c.e2Ranges;
    }
    // everything that must stay 0 (ranges of every pass + cascades)
    uint64_t BadTotal() const { return (uint64_t)c.cmpBad + c.cmpMissing + c.cmpExtra + c.newNoTemplate + c.e2CmpBad + c.e2NotDrawn; }
    // test / log access
    size_t PendingCount() const { return pending_.size(); }
    const Mirror* TemplateOf(uint32_t camera, uint32_t group) const { const Template* t = FindTemplate(camera, group); return t ? &t->state : nullptr; }
    // A marked material goes the old way. After 120, 240, ... 1920 frames the mark is taken off again: the DLL then has the material compared
    // before it uses it (key_check), so one odd draw does not cost it for the rest of the mission.
    void MarkMaterialBad(uint32_t m) {
        if (!Attached() || m >= fp::kMaxMaterials) return;
        if (bad_.size() < fp::kMaxMaterials) bad_.resize(fp::kMaxMaterials);
        BadMark& b = bad_[m];
        if (!b.until) { b.until = c.frames + (120ull << (b.strikes < 4 ? b.strikes : 4)); b.strikes++; marked_.push_back(m); }
        // (interlocked: the DLL takes a mark off once its objects bring every register, DRAFT_7)
        // LONG: the 32-bit word of the mark (a long was 8 bytes on Linux: the And below cleared the next 32 marks too)
        volatile LONG& w = reinterpret_cast<volatile LONG&>(pv.hdr()->materialBad[m >> 5]);
        const LONG bit = static_cast<LONG>(1u << (m & 31));
        if (!(w & bit)) { _InterlockedOr(&w, bit); c.materialsMarked++; }
    }

private:
    struct Template { uint64_t serial = 0; Mirror state; };
    struct Pending { Object obj; bool orderBad; uint32_t pass; };
    struct Limits { uint32_t meshes, materials, elems, statics, lights; };   // published table sizes (clamped to the tables)
    struct E2Key { uint32_t group, material, mesh, index; };
    // What a draw of one camera is, besides its pass group and world rows. `own` = the constants of EachConst: the CONTENT of the
    // element block, the visibility, ..., so equal draws through different table indices are equal. Compared with memcmp.
    struct DrawContent { uint32_t cam, vs, ps, tex[kTexStages], indexed; fp::MeshDesc md; };
    struct OwnConsts { uint32_t n, reg[kOwnConsts]; float v[kOwnConsts][4]; };
    struct DrawKey { DrawContent dc; OwnConsts own; };
    struct OldDraw { uint64_t hash; DrawKey key; uint32_t group, index; float row[3][4]; bool clean, tmpl, used; };
    struct FrameState { bool valid = false, cmp = false; uint32_t slot = 0, frame = 0, gen = 0, e2Cameras = 0; bool haveOrder[8] = {}; uint32_t lastOrder[8] = {}; };
    struct DrawId { Stream s0, s1; uint32_t ib, decl, fvf, vs, ps, rt0, ds; float vp[6]; DrawArgs a; };

    uint32_t gen_ = 0;
    uint64_t serial_ = 1;   // frame serial: templates are valid only in the frame they were captured in
    FrameState frame_;
    std::unordered_map<uint64_t, std::unique_ptr<Template>> templates_;   // by TemplateKey; an entry is reused every frame
    std::vector<Pending> pending_;
    bool armed_ = false; uint64_t armedKey_ = 0;
    bool window_ = false; DrawId windowId_{}; uint32_t windowPass_ = 0;
    std::vector<uint64_t> rangeKeys_, frameKeys_;
    std::unordered_map<uint64_t, uint32_t> diffSeen_;          // logged differences: how often (pass group, reason, start of the text)
    uint32_t diffLogged_ = 0, e2Logged_ = 0; uint32_t extraLogged_ = 0;
    std::vector<E2Key> e2Keys_; std::vector<Object> e2Objs_;   // E2 scratch of one cascade record
    std::vector<OldDraw> old_;                                 // E2 compare: the compared old-way draws of cameras 0..3 of this frame

    struct BadMark { uint64_t until = 0; uint32_t strikes = 0; };
    std::vector<BadMark> bad_; std::vector<uint32_t> marked_;   // by material; materials with a running mark
    Mirror rangeState_{}; bool haveRangeState_ = false;         // compare: the live state at the last range record
    void Forgive() {
        for (size_t i = 0; i < marked_.size();) {
            const uint32_t m = marked_[i];
            if (bad_[m].until > c.frames) { i++; continue; }
            bad_[m].until = 0; c.materialsForgiven++;
            _InterlockedAnd(reinterpret_cast<volatile LONG*>(&pv.hdr()->materialBad[m >> 5]), static_cast<LONG>(~(1u << (m & 31))));
            marked_[i] = marked_.back(); marked_.pop_back();
        }
    }

    static uint64_t TemplateKey(uint32_t camera, uint32_t group) { return ((uint64_t)camera << 32) | group; }
    void ResetFrameState() { pending_.clear(); armed_ = false; window_ = false; frameKeys_.clear(); old_.clear(); }

    // true = the DLL started a new generation (Reset / mission change): every cache is dropped
    bool CheckGeneration() {
        const uint32_t g = pv.hdr()->generation;
        if (g == gen_) return false;
        c.genChanges++; c.droppedAtGen += pending_.size();
        Diff("generation %u -> %u: templates, pending compare objects and materialBad dropped", gen_, g);
        gen_ = g; serial_++;
        templates_.clear(); bad_.clear(); marked_.clear();
        pending_.clear(); armed_ = false; window_ = false; old_.clear();
        fp::Header& h = *pv.hdr();
        for (auto& w : h.materialBad) w = 0;
        return true;
    }
    // close the window of the last compared object; leftover compare objects never met their draw = missing
    void EndWindow(bool missing) {
        window_ = false;
        if (armed_) { armed_ = false; c.templateNoDraw++; }
        if (!missing) return;
        for (const Pending& p : pending_) {
            Missing(p.pass, 1);
            Diff("missing: frame %u obj %u (order %u, mesh %u, material %u): no old-way draw before the next range / frame end", frame_.frame, p.obj.index, p.obj.order, p.obj.mesh, p.obj.material);
        }
        pending_.clear();
    }
    // sampler slots the two shaders sample (bit per mirror slot); a shader with unknown reads: all
    uint32_t UsedSamplers(uint32_t vs, uint32_t ps) const {
        const ShaderRead v = Regs(vs).read, p = Regs(ps).read;
        return v.known && p.known ? (v.samplers | p.samplers) : ~0u;
    }
    void NotDrawn(uint32_t pass, uint32_t n) { c.newNoTemplate += n; c.passNotDrawn[pass] += n; }
    void Missing(uint32_t pass, uint32_t n) { c.cmpMissing += n; c.passBad[pass] += n; }
    Limits CurrentLimits() const {
        const fp::Header& h = *pv.hdr();
        return Limits{(std::min)((uint32_t)h.meshCount, fp::kMaxMeshes), (std::min)((uint32_t)h.materialCount, fp::kMaxMaterials), (std::min)((uint32_t)h.elemCount, fp::kMaxElems),
                      (std::min)((uint32_t)h.staticCount, fp::kMaxStatic), (std::min)((uint32_t)pv.slot(frame_.slot)->lights, fp::kMaxLights)};
    }
    bool SpanOk(uint32_t slot, uint32_t first, uint32_t count) const {
        return slot == frame_.slot && first <= fp::kMaxObjects && count <= fp::kMaxObjects - first && first + count <= pv.slot(slot)->objects;
    }
    bool HasMulti(uint32_t first, uint32_t count) const {
        const uint32_t* f = pv.soa<const uint32_t>(frame_.slot, fp::SlotLayout::kFlags);
        for (uint32_t i = first; i < first + count; i++) if (f[i] & fp::OF_MULTI) return true;
        return false;
    }
    // object i of the frame's slot with everything it refers to; false = an index or a register outside its table
    bool Read(uint32_t i, const Limits& lim, Object& o) const {
        const uint32_t s = frame_.slot;
        o.slot = s; o.index = i;
        o.mesh = pv.soa<const uint32_t>(s, fp::SlotLayout::kMesh)[i];
        o.material = pv.soa<const uint32_t>(s, fp::SlotLayout::kMaterial)[i];
        o.flags = pv.soa<const uint32_t>(s, fp::SlotLayout::kFlags)[i];
        o.order = pv.soa<const uint32_t>(s, fp::SlotLayout::kOrder)[i];
        o.cam = (o.flags & fp::OF_CASCADE_MASK) >> fp::OF_CASCADE_SHIFT;
        if (o.mesh >= lim.meshes || o.material >= lim.materials || o.cam >= fp::kMaxCameras) return false;
        o.md = pv.meshes()[o.mesh]; o.mat = pv.materials()[o.material];
        // world rows: in the slot, or row0[0] = index into the static world table
        const float* row0 = pv.soa<const float>(s, fp::SlotLayout::kRow0) + 4 * (size_t)i;
        if (o.flags & fp::OF_STATIC) {
            uint32_t w; memcpy(&w, row0, 4);
            if (w >= lim.statics) return false;
            memcpy(o.row, pv.statics()[w].row, 48);
        } else {
            memcpy(o.row[0], row0, 16);
            memcpy(o.row[1], pv.soa<const float>(s, fp::SlotLayout::kRow1) + 4 * (size_t)i, 16);
            memcpy(o.row[2], pv.soa<const float>(s, fp::SlotLayout::kRow2) + 4 * (size_t)i, 16);
        }
        // visibility and point lights (indices + 1, the first 0 ends the list)
        fp::ObjExtra x; memcpy(&x, pv.soa<const fp::ObjExtra>(s, fp::SlotLayout::kExtra) + i, sizeof x);
        memcpy(&o.visibility[0], &x.visibility, 4); memcpy(&o.fade[0], &x.fade, 4);
        if (o.flags & fp::OF_LIGHTS) while (o.lights < kObjLights && x.light[o.lights]) {
            const uint32_t ix = x.light[o.lights];
            if (ix > lim.lights) return false;
            o.light[o.lights++] = pv.lights(s) + (ix - 1);
        }
        // vertex element constants of the mesh
        if (o.md.elems) {
            if (o.md.elems > lim.elems) return false;
            o.elem = pv.elems() + (o.md.elems - 1); o.elems = o.elem->count;
            if (o.elems > fp::kElemPairs) return false;
        }
        // constant blocks (bones, inverse world matrix) in the slot's pool
        if (const uint32_t b = pv.soa<const uint32_t>(s, fp::SlotLayout::kBlock)[i]) {
            const float (*pool)[4] = reinterpret_cast<const float (*)[4]>(pv.soa<const float>(s, fp::SlotLayout::kPool));
            const uint32_t used = (std::min)((uint32_t)pv.slot(s)->consts, fp::kMaxConsts);
            for (uint32_t at = b - 1, more = 1; more;) {
                fp::ConstBlock h;
                if (at >= used) return false;
                memcpy(&h, pool[at], sizeof h);
                if (h.ps == 2) {                                        // the object's own mesh description, always the first block
                    if (at != b - 1 || h.count != 5 || used - at < 6) return false;
                    memcpy(&o.md, pool[at + 1], sizeof o.md); o.md.elems = 0;
                    memcpy(o.freq, pool[at + 5], sizeof o.freq);
                    at += 6; more = h.more; continue;
                }
                if (o.blocks >= kObjBlocks) return false;
                if (h.reg >= kRegs || h.count > kRegs - h.reg || h.count > used - at - 1) return false;
                o.block[o.blocks].reg = h.reg; o.block[o.blocks].count = h.count; o.block[o.blocks].ps = h.ps != 0; o.block[o.blocks++].v = pool + at + 1;
                at += 1 + h.count; more = h.more;
            }
        }
        bool fits = true;
        EachConst(o, [&](bool, uint32_t reg, const float*) { fits &= reg < kRegs; });
        return fits;
    }
    // where the world rows of an object go (rg.world); false = unknown or the two sides disagree: not drawn, the material is
    // marked bad and the DLL sends it the old way
    bool PlaceWorld(const Object& o, ShaderRegs& rg) {
        rg = Regs(o.mat.vs);
        const int host = rg.world; rg.world = WorldReg(o.mat, host);
        if (RegsOk(rg.world) || NoWorld(o.mat, rg.world)) return true;
        c.newNoWorld++; if (rg.world == kWorldConflict) c.worldConflict++;
        MarkMaterialBad(o.material);
        Diff("new: vs %u of material %u: cWorldMat register %s (packet c%u, host c%d): not drawn, material marked bad", o.mat.vs, o.material,
             rg.world == kWorldConflict ? "differs" : "unknown", (uint32_t)o.mat.worldReg, host);
        return false;
    }
    ShaderRegs Regs(uint32_t vs) const { return regsOf ? regsOf(regsCtx, vs) : ShaderRegs{}; }
    const Template* FindTemplate(uint32_t camera, uint32_t group) const {
        const auto it = templates_.find(TemplateKey(camera, group));
        return it != templates_.end() && it->second->serial == serial_ ? it->second.get() : nullptr;   // only of this frame
    }
    void Snapshot(uint64_t key, const StateRef& live) {
        std::unique_ptr<Template>& t = templates_[key];
        if (!t) t = std::make_unique<Template>();
        t->serial = serial_; Capture(live, t->state);
        c.templates++;
    }
    static DrawId IdOf(const StateRef& s, const DrawArgs& a) {
        DrawId d{s.stream[0], s.stream[1], *s.ib, *s.decl, *s.fvf, *s.vs, *s.ps, s.rt[0], *s.ds, {}, a};
        memcpy(d.vp, s.vp, sizeof d.vp);
        return d;
    }
    static bool SameId(const DrawId& x, const DrawId& y) { return memcmp(&x, &y, sizeof x) == 0; }

    void Compare(const Pending& e, const StateRef& live, const DrawArgs& a) {
        const Object& o = e.obj; const fp::MeshDesc& m = o.md;
        c.cmpDraws++;
        uint32_t why = 0; std::string det;   // reasons; details of the first difference of each reason (log only)
        bool stale = false;                  // a register / sampler the shaders do not read differed (log only)
        auto note = [&](uint32_t r, const char* fmt, auto... v) {
            if (!(why & r) && det.size() < 400) { char b[160]; snprintf(b, sizeof b, fmt, v...); det += b; }
            why |= r;
        };
        // mesh: streams 0 (and 1 when the packet uses it), index buffer, declaration
        const Stream& s0 = live.stream[0]; const Stream& s1 = live.stream[1];
        if (a.kind == DK_UP) note(R_MESH, " mesh(UP draw)");
        if (s0.id != m.vb[0] || s0.off != m.vbOffset[0] || s0.stride != m.vbStride[0]) note(R_MESH, " mesh(s0 %u+%u/%u, packet %u+%u/%u)", s0.id, s0.off, s0.stride, m.vb[0], m.vbOffset[0], m.vbStride[0]);
        if (m.vb[1] && (s1.id != m.vb[1] || s1.off != m.vbOffset[1] || s1.stride != m.vbStride[1])) note(R_MESH, " mesh(s1 %u+%u/%u, packet %u+%u/%u)", s1.id, s1.off, s1.stride, m.vb[1], m.vbOffset[1], m.vbStride[1]);
        if (o.indexed() && *live.ib != m.ib) note(R_MESH, " mesh(ib %u, packet %u)", *live.ib, m.ib);
        if (m.decl && *live.decl != m.decl) note(R_MESH, " mesh(decl %u, packet %u)", *live.decl, m.decl);
        // draw arguments
        const DrawArgs x = o.args();
        if (a.kind != x.kind || a.prim != x.prim || a.startIndex != x.startIndex || a.primCount != x.primCount ||
            (x.kind == DK_INDEXED && (a.baseVertex != x.baseVertex || a.minIndex != x.minIndex || a.numVertices != x.numVertices)))
            note(R_ARGS, " args(kind %u prim %u base %d min %u num %u start %u count %u, packet %u %u %d %u %u %u %u)", a.kind, a.prim, a.baseVertex, a.minIndex, a.numVertices,
                 a.startIndex, a.primCount, x.kind, x.prim, x.baseVertex, x.minIndex, x.numVertices, x.startIndex, x.primCount);
        // material: shaders + textures 0..7
        if (*live.vs != o.mat.vs || *live.ps != o.mat.ps) note(R_SHADER, " shader(vs %u ps %u, packet %u %u)", *live.vs, *live.ps, o.mat.vs, o.mat.ps);
        const uint32_t used = UsedSamplers(*live.vs, *live.ps);   // a stage no shader samples holds whatever another pass left: stale
        for (uint32_t t = 0; t < kTexStages; t++) if (live.tex[t] != o.mat.tex[t]) {
            if ((used >> t) & 1u) note(R_SHADER, " tex(s%u %u, packet %u)", t, live.tex[t], o.mat.tex[t]);
            else { c.staleSamplerDiffs++; stale = true; }
        }
        // world: cWorldMat rows of the VS that really drew
        ShaderRegs rg = Regs(*live.vs); const int hostWorld = rg.world;
        if (*live.vs == o.mat.vs) rg.world = WorldReg(o.mat, hostWorld);   // (another VS drew: the packet's register is not its)
        if (rg.world == kWorldConflict) { c.worldConflict++; note(R_WORLD, " world(vs %u: cWorldMat c%d, packet c%u)", *live.vs, hostWorld, (uint32_t)o.mat.worldReg); }
        else if (NoWorld(o.mat, rg.world)) {}
        else if (!RegsOk(rg.world)) { c.cmpWorldNoReg++; note(R_WORLD, " world(vs %u: cWorldMat register unknown)", *live.vs); }
        else {
            bool exact = true;
            for (int r = 0; r < 3; r++) for (int k = 0; k < 4; k++)
                if (!WorldClose(live.vsc[rg.world + r][k], o.row[r][k], exact)) note(R_WORLD, " world(c%d.%c %.9g, packet %.9g)", rg.world + r, "xyzw"[k], live.vsc[rg.world + r][k], o.row[r][k]);
            if (!exact && !(why & R_WORLD)) c.cmpWorldInexact++;
        }
        if (e.orderBad) note(R_ORDER, " order(%u not after the previous object)", o.order);
        // expected constants = template of (camera, passGroup) + the object's own registers (world above, EachConst). The object
        // that IS the template is checked the same way: its own registers must hold the packet's values too.
        const uint32_t start = haveRangeState_ && o.mat.constStart < kRegs ? o.mat.constStart : 0;   // live rule: != 0
        const bool self = start && (o.mat.flags & fp::MF_SELF);
        const Template* t = self ? nullptr : FindTemplate(o.cam, o.mat.passGroup);
        if (!t && !self) { c.cmpNoTemplate++; note(R_NOTEMPLATE, " template(none for camera %u group %u this frame)", o.cam, o.mat.passGroup); }
        const float* own[2][kRegs] = {};     // [0] VS, [1] PS
        for (uint32_t b = 0; b < o.blocks; b++) for (uint32_t r = 0; r < o.block[b].count; r++) own[o.block[b].ps ? 1 : 0][o.block[b].reg + r] = o.block[b].v[r];
        EachConst(o, [&](bool ps, uint32_t r, const float* v) { own[ps ? 1 : 0][r] = v; });
        static const float kRow4[4] = {0, 0, 0, 1};
        if ((o.mat.flags & fp::MF_WORLD4) && RegsOk(rg.world)) own[0][rg.world + 3] = kRow4;
        // Light data past the count: whatever earlier draws left there. The shaders read all 4 lights and multiply by
        // (i < cPointLightCount), so these registers are read but mean nothing: not compared.
        const bool hasLights = o.mat.lightCountReg != kNoReg && o.mat.lightDataReg != kNoReg;
        const uint32_t idle0 = hasLights ? o.mat.lightDataReg + 2 * o.lights : 0, idle1 = hasLights ? o.mat.lightDataReg + 2 * kObjLights : 0;
        // only the registers / samplers the live VS and PS read count (unknown shader = all of them); the rest is stale
        const ShaderRead& vr = rg.read; const ShaderRead pr = Regs(*live.ps).read;
        if (!vr.known || !pr.known) c.readUnknown++;
        const uint32_t pairRegs = o.elems && o.mat.scaleReg != kNoReg && o.mat.offsetReg > o.mat.scaleReg ? o.mat.offsetReg - o.mat.scaleReg : 0;
        auto pastElems = [&](uint32_t r) {   // (log only: see Counters::cmpElemPast)
            const uint32_t i = r - o.mat.scaleReg; return r >= o.mat.scaleReg && i < 2 * pairRegs && i % pairRegs >= o.elems;
        };
        bool ownBad = false;
        auto checkFile = [&](int f, const float (*have)[4], const float (*tmpl)[4], const float (*range)[4], const ShaderRead& read) {
            for (uint32_t r = 0; r < kRegs; r++) {
                if (f == 0 && RegsOk(rg.world) && r >= (uint32_t)rg.world && r < (uint32_t)rg.world + 3) continue;   // compared above
                const float* want = own[f][r] ? own[f][r] : r < start ? range[r] : tmpl ? tmpl[r] : nullptr;
                if (!want && self && read.known && read.consts.Has(r) && !(f == 0 && r >= idle0 && r < idle1)) {   // MF_SELF: nobody brings this register
                    c.constRegDiff[f][r]++;
                    note(R_CONST, " const(%s c%u is read but not in the packet)", f ? "ps" : "vs", r);
                    continue;
                }
                if (!want || !memcmp(have[r], want, 16)) continue;
                if (f == 0 && !own[f][r] && r >= idle0 && r < idle1) continue;
                if (read.known && !read.consts.Has(r)) { c.staleRegDiffs++; stale = true; continue; }
                c.constRegDiff[f][r]++; if (own[f][r]) ownBad = true; else if (f == 0 && pairRegs && pastElems(r)) c.cmpElemPast++;
                note(R_CONST, " const(%s c%u (%g %g %g %g), %s (%g %g %g %g))", f ? "ps" : "vs", r, have[r][0], have[r][1], have[r][2], have[r][3], own[f][r] ? "packet" : r < start ? "range" : "template", want[0], want[1], want[2], want[3]);
            }
        };
        checkFile(0, live.vsc, t ? t->state.vsc : nullptr, rangeState_.vsc, vr);
        checkFile(1, live.psc, t ? t->state.psc : nullptr, rangeState_.psc, pr);
        if (ownBad) c.cmpOwnConst++;
        if (start || t) {
            if (start) { rangeState_.freq[0] = o.freq[0]; rangeState_.freq[1] = o.freq[1]; }
            const std::string st = StateDiff(live, start ? rangeState_ : t->state, used, c.staleSamplerDiffs, stale);
            if (!st.empty()) note(R_STATE, " state(%s differs from the %s)", st.c_str(), start ? "range record" : "template");
        }
        if (o.cam < kMaskCameras) RememberOldDraw(o, live, rg.world, (why & ~R_ORDER) == 0);
        if (!why) { c.cmpMatched++; c.passMatched[e.pass]++; if (stale) c.cmpStaleOnly++; return; }
        c.cmpBad++; c.passBad[e.pass]++;
        if (why & R_MESH) c.cmpBadMesh++;
        if (why & R_ARGS) c.cmpBadArgs++;
        if (why & R_WORLD) c.cmpBadWorld++;
        if (why & R_ORDER) c.cmpBadOrder++;
        if (why & (R_CONST | R_STATE | R_NOTEMPLATE)) c.cmpBadConst++;   // header has no state / no-template counter: both count as const
        if (why & R_STATE) c.cmpState++;
        if (why & R_SHADER) c.cmpBadShader++;
        // the material cannot be drawn from its template: the DLL sends it the old way from now on (until a generation change)
        if (why & (R_CONST | R_STATE | R_SHADER)) MarkMaterialBad(o.material);
        if (!RegsOk(rg.world) && !NoWorld(o.mat, rg.world)) MarkMaterialBad(o.material);
        // the same difference of one pass group is logged twice, then only counted: 40 lines name 20 and more causes
        uint64_t h = 1469598103934665603ull ^ ((uint64_t)o.mat.passGroup << 32 | why);
        for (size_t i = 0; i < det.size() && i < 14; i++) h = (h ^ (uint8_t)det[i]) * 1099511628211ull;
        if (++diffSeen_[h] > 2) return;
        Diff("differs: frame %u obj %u (order %u, mesh %u, material %u, pass %u, camera %u, group %u, vs %u %s, ps %u, blocks %u, elems %u, lights %u):%s", frame_.frame, o.index, o.order, o.mesh, o.material, e.pass, o.cam,
             o.mat.passGroup, o.mat.vs, nameOf ? nameOf(o.mat.vs) : "", o.mat.ps, o.blocks, o.elems, o.lights, det.c_str());
    }
    // first state field that differs between a draw and its template (textures 0..7 and the mesh streams belong to the object).
    // Sampler states / textures 8..19 count only for samplers in `used` (bit per mirror sampler slot); others are stale.
    static std::string StateDiff(const StateRef& s, const Mirror& m, uint32_t used, uint64_t& staleSamplers, bool& stale) {
        char b[96];
        if (memcmp(s.rs, m.rs, sizeof m.rs)) {
            for (uint32_t i = 0; i < kRS; i++) if (s.rs[i] != m.rs[i]) { snprintf(b, sizeof b, "render state %u = %X, want %X,", i, s.rs[i], m.rs[i]); return b; }
        }
        std::string bad;
        for (uint32_t i = 0; i < kSamplers && bad.empty(); i++) {
            const bool ssDiff = memcmp(s.ss[i], m.ss[i], sizeof m.ss[i]) != 0, texDiff = i >= kTexStages && s.tex[i] != m.tex[i];
            if (!ssDiff && !texDiff) continue;
            if (!((used >> i) & 1u)) { staleSamplers++; stale = true; continue; }
            if (!ssDiff) { snprintf(b, sizeof b, "texture s%u = %u, want %u,", i, s.tex[i], m.tex[i]); bad = b; break; }
            for (uint32_t t = 0; t < kSSTypes; t++) if (s.ss[i][t] != m.ss[i][t]) { snprintf(b, sizeof b, "sampler state s%u type %u = %X, want %X,", i, t, s.ss[i][t], m.ss[i][t]); bad = b; break; }
        }
        if (!bad.empty()) return bad;
        // a plane whose bit in D3DRS_CLIPPLANEENABLE (152, equal in both: checked above) is off is not used: left over from another pass
        for (uint32_t i = 0; i < 6; i++) if (((uint32_t)m.rs[152] >> i & 1u) && memcmp(s.clip[i], m.clip[i], sizeof m.clip[i])) { snprintf(b, sizeof b, "clip plane %u (%g %g %g %g), want (%g %g %g %g),", i, s.clip[i][0], s.clip[i][1], s.clip[i][2], s.clip[i][3], m.clip[i][0], m.clip[i][1], m.clip[i][2], m.clip[i][3]); return b; }
        if (memcmp(s.freq, m.freq, sizeof m.freq)) return "stream frequency";
        if (memcmp(s.stream + 2, m.stream + 2, sizeof m.stream - 2 * sizeof m.stream[0])) return "stream 2..15";
        if (memcmp(s.rt, m.rt, sizeof m.rt) || *s.ds != m.ds) return "render target / depth";
        if (memcmp(s.vp, m.vp, sizeof m.vp)) return "viewport";
        if (memcmp(s.scissor, m.scissor, sizeof m.scissor)) return "scissor";
        return {};
    }

    // ---- E2 compare
    DrawKey KeyOf(const Object& o) const {
        static_assert(sizeof(DrawKey) == 12 * 4 + 64 + 4 + 20 * kOwnConsts, "DrawKey: no padding (memcmp, hash)");
        DrawKey k; memset(&k, 0, sizeof k);
        k.dc.cam = o.cam; k.dc.vs = o.mat.vs; k.dc.ps = o.mat.ps; k.dc.indexed = o.indexed() ? 1 : 0;
        const uint32_t used = UsedSamplers(o.mat.vs, o.mat.ps);
        for (uint32_t t = 0; t < kTexStages; t++) if ((used >> t) & 1u) k.dc.tex[t] = o.mat.tex[t];   // only what is sampled
        k.dc.md = o.md; k.dc.md.key = 0; k.dc.md.elems = 0;   // the element block is compared by content (own)
        EachConst(o, [&](bool ps, uint32_t r, const float* v) { k.own.reg[k.own.n] = r | (ps ? 0x10000u : 0u); memcpy(k.own.v[k.own.n++], v, 16); });
        return k;
    }
    static uint64_t HashOf(const DrawKey& k) {
        uint32_t w[sizeof(DrawKey) / 4]; memcpy(w, &k, sizeof w);
        uint64_t h = 1469598103934665603ull; for (uint32_t x : w) h = (h ^ x) * 1099511628211ull;
        return h;
    }
    static bool SameWorld(const float a[3][4], const float b[3][4], bool bitExact) {
        if (bitExact) return !memcmp(a, b, 48);
        bool exact = true;
        for (int r = 0; r < 3; r++) for (int k = 0; k < 4; k++) if (!WorldClose(a[r][k], b[r][k], exact)) return false;
        return true;
    }
    // a compared old-way draw of camera 0..3: what the cascade compare looks for (world = what the old way really used)
    void RememberOldDraw(const Object& o, const StateRef& live, int world, bool clean) {
        OldDraw d;
        d.key = KeyOf(o); d.hash = HashOf(d.key); d.group = o.mat.passGroup; d.index = o.index;
        memcpy(d.row, RegsOk(world) ? live.vsc[world] : o.row[0], 48);
        d.clean = clean; d.tmpl = (o.flags & fp::OF_TEMPLATE) != 0; d.used = false;
        old_.push_back(d);
    }
    // e2Objs_ (one camera) against the old-way draws: a multiset, each old draw serves one object. Bit-exact worlds first for all
    // objects, so an object that is merely close never takes the draw of another one.
    void CompareCascade() {
        std::vector<std::pair<uint64_t, uint32_t>> ix; ix.reserve(old_.size());
        for (uint32_t i = 0; i < old_.size(); i++) ix.push_back({old_[i].hash, i});
        std::sort(ix.begin(), ix.end());
        auto find = [&](const Object& o, bool bitExact) {
            const DrawKey k = KeyOf(o); const uint64_t h = HashOf(k);
            for (auto it = std::lower_bound(ix.begin(), ix.end(), std::make_pair(h, 0u)); it != ix.end() && it->first == h; ++it) {
                OldDraw& d = old_[it->second];
                if (d.used || !d.clean || d.group != o.mat.passGroup || memcmp(&d.key, &k, sizeof k) || !SameWorld(d.row, o.row, bitExact)) continue;
                d.used = true; return true;
            }
            return false;
        };
        std::vector<const Object*> left;
        for (const Object& o : e2Objs_) if (!find(o, true)) left.push_back(&o);
        for (const Object* o : left) {
            if (find(*o, false)) { c.e2Inexact++; continue; }
            c.e2CmpBad++;
            const char* why = WhyNoOldDraw(*o);
            DiffE2("no equal old-way draw: frame %u camera %u obj %u (mesh %u, material %u, group %u, vs %u, world (%.9g %.9g %.9g)): %s", frame_.frame, o->cam, o->index, o->mesh, o->material,
                   o->mat.passGroup, o->mat.vs, o->row[0][3], o->row[1][3], o->row[2][3], why);
        }
    }
    const char* WhyNoOldDraw(const Object& o) {   // for the log and the two reason counters
        const DrawKey k = KeyOf(o); bool content = false, place = false, used = false, bad = false, group = false;
        for (const OldDraw& d : old_) {
            if (memcmp(&d.key.dc, &k.dc, sizeof k.dc)) continue;
            content = true;
            if (!SameWorld(d.row, o.row, false)) continue;
            place = true;
            if (memcmp(&d.key.own, &k.own, sizeof k.own)) continue;
            if (d.group != o.mat.passGroup) group = true; else if (!d.clean) bad = true; else used = true;
        }
        if (used) return "more E2 objects than old-way draws";
        if (bad) { c.e2OnlyBadDraw++; return "its old-way draw did not match its own range object"; }
        if (group) { c.e2OtherGroup++; return "it was drawn with another pass group"; }
        return place ? "drawn there with other element / light / visibility constants" : content ? "same mesh + material drawn, but only at other places" : "mesh + material never drawn in this camera";
    }
    // frame end: compared old-way draws of the E2 cameras that no E2 object claimed (log only: MODE_NEW must draw these the old way)
    void CountUnclaimed() {
        if (!frame_.e2Cameras) return;
        for (const OldDraw& d : old_) {
            if (d.used || d.tmpl || !((frame_.e2Cameras >> d.key.dc.cam) & 1u)) continue;
            c.e2OldUnclaimed++;
            DiffE2("old-way draw without an E2 object: frame %u camera %u obj %u (group %u, vs %u, vb %u, world (%.9g %.9g %.9g))", frame_.frame, d.key.dc.cam, d.index, d.group, d.key.dc.vs,
                   d.key.dc.md.vb[0], d.row[0][3], d.row[1][3], d.row[2][3]);
        }
    }
    // two budgets: differences of ranges and of cascades do not eat each other's log lines
    template <class... A> void Diff(const char* fmt, A... v) { DiffTo(diffLogged_, "", fmt, v...); }
    template <class... A> void DiffE2(const char* fmt, A... v) { DiffTo(e2Logged_, "e2 ", fmt, v...); }
    template <class... A> void DiffTo(uint32_t& logged, const char* what, const char* fmt, A... v) {
        if (!log || logged >= diffLogLimit) return;
        char b[640]; int n = snprintf(b, sizeof b, "fp: %s[%u] ", what, ++logged);
        if (n > 0 && n < (int)sizeof b) snprintf(b + n, sizeof b - n, fmt, v...);
        log(logCtx, b);
        if (logged == diffLogLimit) { snprintf(b, sizeof b, "fp: %sdifference log limit reached, only counted from now on", what); log(logCtx, b); }
    }
};

// ------------------------------------------------------------------ MODE_NEW: state for one packet draw
enum : uint32_t { CH_TEX = 1, CH_VSC = 2, CH_PSC = 4, CH_TEMPLATE = 8 };
class NewDrawer {
public:
    // once per range, before the first object: the live mirror as the ring left it
    void Begin(const StateRef& live) { Capture(live, save_); applied_ = nullptr; start_ = 0; touched_ = 0; blocks_ = 0; }
    // template of the job (whole mirror, only when it changes) + material (VS/PS, textures 0..7) + mesh (streams 0..1, IB,
    // declaration) + the object's constants (world rows, EachConst: VS and PS registers). Returns CH_* = what changed (the host
    // marks its upload / binding caches dirty).
    uint32_t Set(const StateRef& live, const Job& j) {
        uint32_t ch = CH_VSC;
        for (uint32_t b = 0; b < blocks_; b++) {   // constant blocks of the previous object back (a new template below overwrites its part again)
            for (uint32_t r = block_[b].reg; r < block_[b].reg + block_[b].count; r++) {
                const Mirror& base = r < start_ || !applied_ ? save_ : *applied_;
                if (block_[b].ps) memcpy(live.psc[r], base.psc[r], 16); else memcpy(live.vsc[r], base.vsc[r], 16);
            }
            if (block_[b].ps) ch |= CH_PSC;
        }
        blocks_ = 0;
        const uint32_t start = j.constStart < kRegs ? j.constStart : 0;
        if (applied_ != j.tmpl || start != start_) {
            if (start && !j.tmpl) {   // MF_SELF: back to the mirror as Begin found it
                if (applied_) { Restore(save_, live); ch |= CH_TEMPLATE | CH_TEX | CH_PSC; }
                live.freq[0] = live.freq[1] = 1;
            } else if (start) {   // live rule: the mirror as Begin found it, only the per-draw constants from the template
                if (applied_ && !start_) { Restore(save_, live); ch |= CH_TEMPLATE | CH_TEX; }
                else for (uint32_t i = 0; i < touched_; i++) if (reg_[i].reg < start) { const uint32_t r = reg_[i].reg; memcpy(reg_[i].ps ? live.psc[r] : live.vsc[r], reg_[i].ps ? save_.psc[r] : save_.vsc[r], 16); }
                memcpy(live.vsc[start], j.tmpl->vsc[start], (kRegs - start) * 16); memcpy(live.psc[start], j.tmpl->psc[start], (kRegs - start) * 16);
                live.freq[0] = live.freq[1] = 1;   // (the old way sets both for every draw that is not instanced)
                ch |= CH_PSC;
            } else { Restore(*j.tmpl, live); ch |= CH_TEMPLATE | CH_TEX | CH_PSC; }
            applied_ = j.tmpl; start_ = start;
        }
        else for (uint32_t i = 0; i < touched_; i++) {   // registers of the previous object back to the template's
            const uint32_t r = reg_[i].reg; const Mirror& base = r < start_ || !applied_ ? save_ : *applied_;
            if (reg_[i].ps) { memcpy(live.psc[r], base.psc[r], 16); ch |= CH_PSC; } else memcpy(live.vsc[r], base.vsc[r], 16);
        }
        touched_ = 0;
        const fp::MaterialDesc& mt = j.obj.mat; const fp::MeshDesc& m = j.obj.md;
        *live.vs = mt.vs; *live.ps = mt.ps;
        for (uint32_t t = 0; t < kTexStages; t++) if (live.tex[t] != mt.tex[t]) { live.tex[t] = mt.tex[t]; ch |= CH_TEX; }
        for (int s = 0; s < 2; s++) live.stream[s] = Stream{m.vb[s], m.vbOffset[s], m.vbStride[s]};
        live.freq[0] = j.obj.freq[0]; live.freq[1] = j.obj.freq[1];
        *live.ib = m.ib;
        if (m.decl) { *live.decl = m.decl; *live.fvf = 0; } else { const Mirror& base = start_ || !applied_ ? save_ : *applied_; *live.decl = base.decl; *live.fvf = base.fvf; }
        auto put = [&](bool ps, uint32_t r, const float* v) {
            memcpy(ps ? live.psc[r] : live.vsc[r], v, 16); if (ps) ch |= CH_PSC;
            reg_[touched_++] = Touched{(uint16_t)r, ps};
        };
        for (uint32_t b = 0; b < j.obj.blocks; b++) {   // first: the object's other constants may lie inside a block
            const auto& k = j.obj.block[b];
            memcpy(k.ps ? live.psc[k.reg] : live.vsc[k.reg], k.v, 16 * (size_t)k.count); if (k.ps) ch |= CH_PSC;
            block_[blocks_].reg = k.reg; block_[blocks_].ps = k.ps; block_[blocks_++].count = k.count;
        }
        static const float kRow4[4] = {0, 0, 0, 1};
        if (RegsOk(j.regs.world)) {
            for (uint32_t r = 0; r < 3; r++) put(false, (uint32_t)j.regs.world + r, j.obj.row[r]);
            if (mt.flags & fp::MF_WORLD4) put(false, (uint32_t)j.regs.world + 3, kRow4);
        }
        EachConst(j.obj, put);
        return ch;
    }
    // after the last object: the mirror exactly as before Begin (later ring records find the old way's state)
    void End(const StateRef& live) { Restore(save_, live); applied_ = nullptr; touched_ = 0; blocks_ = 0; }
    const Mirror& Saved() const { return save_; }
private:
    struct Touched { uint16_t reg; bool ps; };
    Mirror save_{};
    const Mirror* applied_ = nullptr;
    uint32_t start_ = 0;                 // live rule of applied_: first template register (0 = the template is the whole state)
    Touched reg_[4 + kOwnConsts] = {};   // registers the last object wrote
    uint32_t touched_ = 0;
    struct { uint32_t reg, count; bool ps; } block_[kObjBlocks] = {};   // and the blocks it wrote
    uint32_t blocks_ = 0;
};

// ------------------------------------------------------------------ trace: records that turn `traced` into `to`
// (the host writes them into a .bsptrace before each packet draw and after the range, so a replay without the packet draws
// the same; `traced` is updated). Op payloads as r4_ipc.h / the host's dispatch read them.
using EmitFn = void (*)(void* ctx, uint16_t op, const void* payload, uint32_t bytes);
inline void EmitDiff(Mirror& traced, const StateRef& to, EmitFn emit, void* ctx) {
    auto u = [&](uint16_t op, std::initializer_list<uint32_t> v) { emit(ctx, op, v.begin(), (uint32_t)(v.size() * 4)); };
    auto smp = [](uint32_t s) { return s < 16 ? s : kVertexSampler0 + (s - 16); };
    bool rt0 = false;
    for (uint32_t i = 0; i < 4; i++) if (to.rt[i] != traced.rt[i]) { u(r4::OP_SET_RT, {i, to.rt[i]}); rt0 |= i == 0; }   // before viewport: SET_RT 0 resets it
    if (*to.ds != traced.ds) u(r4::OP_SET_DS, {*to.ds});
    if (rt0 || memcmp(to.vp, traced.vp, sizeof traced.vp)) {
        uint32_t v[6] = {(uint32_t)to.vp[0], (uint32_t)to.vp[1], (uint32_t)to.vp[2], (uint32_t)to.vp[3]}; memcpy(&v[4], &to.vp[4], 8);
        emit(ctx, r4::OP_VIEWPORT, v, 24);
    }
    if (rt0 || memcmp(to.scissor, traced.scissor, sizeof traced.scissor)) emit(ctx, r4::OP_SCISSOR, to.scissor, 16);
    for (uint32_t i = 0; i < kRS; i++) if (to.rs[i] != traced.rs[i]) u(r4::OP_SET_RS, {i, to.rs[i]});
    for (uint32_t s = 0; s < kSamplers; s++) {
        for (uint32_t t = 0; t < kSSTypes; t++) if (to.ss[s][t] != traced.ss[s][t]) u(r4::OP_SET_SS, {smp(s), t, to.ss[s][t]});
        if (to.tex[s] != traced.tex[s]) u(r4::OP_SET_TEX, {smp(s), to.tex[s]});
    }
    auto consts = [&](uint16_t op, const float (*want)[4], const float (*have)[4]) {
        for (uint32_t r = 0; r < kRegs;) {
            if (!memcmp(want[r], have[r], 16)) { r++; continue; }
            uint32_t e = r + 1; while (e < kRegs && memcmp(want[e], have[e], 16)) e++;
            std::vector<uint8_t> b(8 + 16 * (size_t)(e - r)); const uint32_t h[2] = {r, e - r};
            memcpy(b.data(), h, 8); memcpy(b.data() + 8, want[r], 16 * (size_t)(e - r));
            emit(ctx, op, b.data(), (uint32_t)b.size());
            r = e;
        }
    };
    consts(r4::OP_SET_VSC, to.vsc, traced.vsc); consts(r4::OP_SET_PSC, to.psc, traced.psc);
    for (uint32_t i = 0; i < kClipPlanes; i++) if (memcmp(to.clip[i], traced.clip[i], 16)) { uint8_t b[20]; memcpy(b, &i, 4); memcpy(b + 4, to.clip[i], 16); emit(ctx, r4::OP_CLIPPLANE, b, 20); }
    if (*to.vs != traced.vs) u(r4::OP_SET_VS, {*to.vs});
    if (*to.ps != traced.ps) u(r4::OP_SET_PS, {*to.ps});
    if (*to.decl != traced.decl || *to.fvf != traced.fvf) { if (*to.decl) u(r4::OP_SET_DECL, {*to.decl}); else u(r4::OP_SET_FVF, {*to.fvf}); }
    for (uint32_t s = 0; s < kStreams; s++) {
        if (memcmp(&to.stream[s], &traced.stream[s], sizeof(Stream))) u(r4::OP_SET_STREAM, {s, to.stream[s].id, to.stream[s].off, to.stream[s].stride});
        if (to.freq[s] != traced.freq[s]) u(r4::OP_SET_FREQ, {s, to.freq[s]});
    }
    if (*to.ib != traced.ib) u(r4::OP_SET_INDICES, {*to.ib});
    Capture(to, traced);
}

}  // namespace fph
