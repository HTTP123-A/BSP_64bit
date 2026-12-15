// r7s_enc.h (B1 / R7.3, 09/12, CHUA THU trong game): R7.3 encoder, header only, x86 (bsp_ultra.dll, r7scene.cpp) and x64
// (r7s_tool.exe offline, same code). Turns the D3D9 binding / constant / draw calls of engine draws into SOP_MESH_DEF +
// SOP_DRAW (r7s_ipc.h). Everything else passes through unchanged and in order.
//
// Model. `cur` = the draw state the host WOULD have if it had received every original record; `hst` = the state the host
// has from what was actually sent. Binding and constant calls only change `cur` (deferred: they matter only at a draw).
// At every draw both are made equal again, either with one SOP_DRAW (engine draw) or with the D3D9 records of the
// differences (any other draw), so after each draw cur == hst (invariant) and the host draws from the same state.
// Records that change the host's binding state by themselves (UP draws: stream 0 / indices cleared; RESET: defaults) are
// barriers: pending differences are sent as D3D9 records first, then the same effect is applied to cur and hst.
// Constant values are only copied / compared as 32-bit words (never loaded as float: x87 at PC24/PC53, sNaN payloads).
// Not thread-safe: the caller holds the recorder lock (r4shadow g_cs) around every call.
#pragma once
#include <cstdint>
#include <cstring>
#include <unordered_map>
#include <vector>
#include <emmintrin.h>   // SSE2 integer compares (x86 bsp_ultra.dll is built with SSE2, x64 always has it)
#include "r4_ipc.h"
#include "r7_ipc.h"
#include "r7s_ipc.h"

#ifdef R7S_PROF   // bench only: cycles per phase of draw()
#include <intrin.h>
#define R7S_T(i) do { const unsigned long long t_ = __rdtsc(); prof[i] += t_ - pt_; pt_ = t_; } while (0)
#else
#define R7S_T(i) do {} while (0)
#endif
namespace r7s {
// 16-byte equality as integers (a constant register; no float load)
static inline bool eq16(const void* a, const void* b) {
    return _mm_movemask_epi8(_mm_cmpeq_epi8(_mm_loadu_si128(static_cast<const __m128i*>(a)), _mm_loadu_si128(static_cast<const __m128i*>(b)))) == 0xFFFF;
}

// The binding part of the host's D3D9 state (bsp_r4host.cpp: STREAM / FREQ / curIB / curDecl / curFVF, resetState).
struct BindState {
    uint32_t stream[16][3];   // id, offset, stride
    uint32_t freq[16];
    uint32_t ib, decl, fvf;
    void defaults() { memset(stream, 0, sizeof stream); for (auto& f : freq) f = 1; ib = decl = fvf = 0; }
    // the effect of a record on this state, exactly as the host's dispatch() does it
    void apply(const r4::Rec* r) {
        const uint32_t* u = reinterpret_cast<const uint32_t*>(r + 1);
        switch (r->op) {
        case r4::OP_SET_STREAM: if (u[0] < 16) { stream[u[0]][0] = u[1]; stream[u[0]][1] = u[2]; stream[u[0]][2] = u[3]; } break;
        case r4::OP_SET_FREQ: if (u[0] < 16) freq[u[0]] = u[1]; break;
        case r4::OP_SET_INDICES: ib = u[0]; break;
        case r4::OP_SET_DECL: decl = u[0]; if (u[0]) fvf = 0; break;
        case r4::OP_SET_FVF: fvf = u[0]; decl = 0; break;
        case r4::OP_DRAW_UP: stream[0][0] = stream[0][1] = stream[0][2] = 0; break;
        case r4::OP_DRAW_IDX_UP: stream[0][0] = stream[0][1] = stream[0][2] = 0; ib = 0; break;
        case r4::OP_RESET: defaults(); break;
        default: break;
        }
    }
};

// Where finished records go. begin() reserves a record (header written by the sink) and returns the payload pointer, or
// nullptr (ring stopped). The previous record is complete when begin() is called again.
struct EncSink { virtual uint8_t* begin(uint16_t op, uint32_t payloadBytes) = 0; };

// Per-(pass, material) constant cache: one register range per stage, values as words. Must stay identical to the
// decoder's view for every register the encoder marks "from cache" (see Encoder::draw).
struct CbEntry {
    uint16_t lo[2] = {0, 0}, n[2] = {0, 0};
    std::vector<uint32_t> v[2];      // n * 4 words
    std::vector<uint8_t> valid[2];
    std::vector<S_St> st;            // R7.4a: the key's material state block (slot -> value), <= kMaxKeyState, same on both sides
};

struct EncStats { uint64_t compact, passD3d9, meshDefs, offsetOverrides, cIn, cSent, cFromCache, resets, eopRaw, recsOut, bytesOut, stIn, stSent, stKey, stRaw; };

class Encoder {
public:
    static constexpr uint32_t kMaxMeshes = 65536, kMaxCbWords = (8u << 20) / 4, kMaxRange = 160;
    EncStats st{};
#ifdef R7S_PROF
    unsigned long long prof[8]{};   // 0 limits+key, 1 mesh lookup, 2 offsets+cb lookup, 3 spans, 4 cache store, 5 record+host copy, 6 clear
#endif

    void init(EncSink* s, int mode = 1) {   // mode 0 = no constant cache (differences against the host only), 1 = cache per key
        sink_ = s; mode_ = mode; st = EncStats{}; cur_.defaults(); hst_.defaults();
        memset(cC_, 0, sizeof cC_); memset(hC_, 0, sizeof hC_); clearWritten(); have_ = false;
        clearTables(); cbWords_ = 0; nextMesh_ = 1;
        memset(ck_, 0, sizeof ck_); memset(hk_, 0, sizeof hk_); memset(inDl_, 0, sizeof inDl_); nDl_ = 0; memset(mark_, 0, sizeof mark_); stamp_ = 0;
    }
    // R7.4a: render / sampler states, textures and shaders deferred too (only with a host that has kHostCapState)
    void setStateOn(bool on) { if (!on && stateOn_) flushState(); stateOn_ = on; }
    bool stateOn() const { return stateOn_; }
    // slot of a state record (r4 op + payload words), kSlots = not tracked (the record goes out as is)
    static uint32_t slotOf(uint16_t op, const uint32_t* u) {
        switch (op) {
        case r4::OP_SET_RS: return u[0] < 256 ? kSlotRS + u[0] : kSlots;
        case r4::OP_SET_SS: { const uint32_t i = samplerIndex(u[0]); return i < kSamplers && u[1] && u[1] < kSSTypes ? kSlotSS + i * kSSTypes + u[1] : kSlots; }
        case r4::OP_SET_TEX: { const uint32_t i = samplerIndex(u[0]); return i < kSamplers ? kSlotTex + i : kSlots; }
        case r4::OP_SET_VS: return kSlotVS;
        case r4::OP_SET_PS: return kSlotPS;
        default: return kSlots;
        }
    }
    static uint32_t valueOf(uint16_t op, const uint32_t* u) { return op == r4::OP_SET_SS ? u[2] : (op == r4::OP_SET_VS || op == r4::OP_SET_PS) ? u[0] : u[1]; }
    void state(uint32_t slot, uint32_t v) {
        sc_[slot] = v; ck_[slot] = 1; st.stIn++;
        if (!inDl_[slot]) { inDl_[slot] = 1; dl_[nDl_++] = static_cast<uint16_t>(slot); }
    }
    // Both sides forget mesh ids and caches (does not change any D3D9 state). reason: S_Reset.reason
    void reset(uint32_t reason) {
        clearTables(); cbWords_ = 0; nextMesh_ = 1; st.resets++;
        if (uint8_t* p = begin(SOP_RESET, sizeof(S_Reset))) { S_Reset r{reason, 0}; memcpy(p, &r, sizeof r); }
    }
    // buffer usage (D3DUSAGE_DYNAMIC 0x200): stream offsets of dynamic vertex buffers are not part of a mesh key (the game
    // refills its dynamic VB front to back every frame); static buffers shared by many meshes keep offset in the key
    void bufferInfo(uint32_t id, uint32_t usage) {
        if (id >= dyn_.size()) dyn_.resize(id + 4096, 0);
        dyn_[id] = (usage & 0x200) ? 1 : 0;
    }
    uint32_t meshCount() const { return mtCount_; }
    size_t cbKeys() const { return cbe_.size(); }

    // ---- deferred calls (the recorder does not write a record for them)
    void stream(uint32_t s, uint32_t id, uint32_t off, uint32_t stride) { if (s < 16) { cur_.stream[s][0] = id; cur_.stream[s][1] = off; cur_.stream[s][2] = stride; hiDirty_ |= s >= kStreams; } }
    void freq(uint32_t s, uint32_t v) { if (s < 16) { cur_.freq[s] = v; hiDirty_ |= s >= kStreams; } }
    void indices(uint32_t id) { cur_.ib = id; }
    void decl(uint32_t id) { cur_.decl = id; if (id) cur_.fvf = 0; }
    void fvf(uint32_t f) { cur_.fvf = f; cur_.decl = 0; }
    void consts(int stage, uint32_t start, const void* data, uint32_t n) {   // same clamp as the recorder / host
        if (start >= 256 || !n) return;
        if (n > 256 - start) n = 256 - start;
        memcpy(cC_[stage][start], data, n * 16);
        for (uint32_t r = start, e = start + n; r < e;) {   // written bits, a 32-register word at a time
            const uint32_t b = r & 31, c = (e - r < 32 - b) ? e - r : 32 - b;
            wr_[stage][r >> 5] |= (c == 32 ? 0xFFFFFFFFu : ((1u << c) - 1u)) << b; r += c;
        }
        if (start < wlo_[stage]) wlo_[stage] = start;
        if (start + n > whi_[stage]) whi_[stage] = start + n;
        st.cIn += n;
    }
    // ---- engine draw record of R7.2 (r7rec::Emit): kept until its D3D9 draw arrives
    void engineDraw(const r7::E_Draw& e) {
        if (have_) emitEop(eop_);   // the previous one never got its draw: send it as before (host counts it as orphan)
        eop_ = e; have_ = true;
    }
    // ---- a record the recorder is about to write itself (everything that is not deferred / a draw above)
    void barrier(uint16_t op) {
        if (op == r4::OP_DRAW_UP || op == r4::OP_DRAW_IDX_UP || op == r4::OP_RESET) {
            if (have_) { emitEop(eop_); have_ = false; }
            flush();
            r4::Rec h{op, 0, 0}; cur_.apply(&h); hst_.apply(&h);
            if (op == r4::OP_RESET) stateReset();
        } else if (stateOn_ && nDl_ && !stateSafe(op)) flushState();   // R7.4a: keep the order against everything that may read state
    }
    // records that neither read nor change render / sampler state, textures or shaders: deferred state may pass them
    static bool stateSafe(uint16_t op) {
        switch (op) {
        case r4::OP_CREATE_TEX: case r4::OP_SURFACE: case r4::OP_UPLOAD_TEX: case r4::OP_CREATE_BUF: case r4::OP_UPLOAD_BUF:
        case r4::OP_CREATE_SHADER: case r4::OP_CREATE_DECL: case r4::OP_NOTE: case r4::OP_SET_VSC: case r4::OP_SET_PSC:
        case r4::OP_SET_STREAM: case r4::OP_SET_FREQ: case r4::OP_SET_INDICES: case r4::OP_SET_DECL: case r4::OP_SET_FVF: return true;
        default: return op >= r7::EOP_FIRST && op < r7::EOP_LAST_;   // R7.2 engine records (EOP_DRAW is handled by draw())
        }
    }
    // ---- DrawPrimitive / DrawIndexedPrimitive. Writes the record(s) itself.
    void draw(bool indexed, uint32_t prim, int32_t baseVertex, uint32_t minIndex, uint32_t numVertices, uint32_t start, uint32_t primCount) {
        const bool eng = have_ && eop_.indexed == (indexed ? 1 : 0) && eop_.prim == prim && eop_.startIndex == start && eop_.primCount == primCount &&
                         (!indexed || (eop_.minVertex == minIndex && eop_.numVertices == numVertices));
        if (!eng) {
            if (have_) { emitEop(eop_); have_ = false; }
            flush(); d3d9Draw(indexed, prim, baseVertex, minIndex, numVertices, start, primCount); st.passD3d9++; return;
        }
        have_ = false;
#ifdef R7S_PROF
        unsigned long long pt_ = __rdtsc();
#endif
        if (mtCount_ >= kMaxMeshes || cbWords_ > kMaxCbWords) reset(2);   // limits: before any id of this draw is used
        // streams 4..15 are not part of a mesh: differences there go as D3D9 records (the game never uses them)
        if (hiDirty_) { for (uint32_t s = kStreams; s < 16; s++) syncStream(s); hiDirty_ = false; }
        S_MeshDef m{};
        m.decl = cur_.decl; m.fvf = cur_.fvf; m.ib = cur_.ib;
        for (uint32_t s = 0; s < kStreams; s++) m.s[s] = {cur_.stream[s][0], cur_.stream[s][1], cur_.stream[s][2], cur_.freq[s]};
        R7S_T(0);
        MeshVal mvv; const MeshVal* mv = meshFor(m, mvv) ? &mvv : nullptr;
        R7S_T(1);
        if (!mv) { emitEop(eop_); flush(); d3d9Draw(indexed, prim, baseVertex, minIndex, numVertices, start, primCount); st.passD3d9++; return; }
        const uint32_t meshId = mv->id;
        uint8_t offMask = 0; uint32_t offs[kStreams]; uint32_t nOff = 0;
        for (uint32_t s = 0; s < kStreams; s++) if (cur_.stream[s][1] != mv->off[s]) { offMask |= static_cast<uint8_t>(SD_OFFSET0 << s); offs[nOff++] = cur_.stream[s][1]; }
        if (offMask) st.offsetOverrides++;
#ifdef R7S_DEBUG
        if (offMask && st.offsetOverrides < 8) for (uint32_t s = 0; s < kStreams; s++) printf("  override: mesh %u stream %u vb %u off %u (def %u) dyn %d\n", meshId, s, cur_.stream[s][0], cur_.stream[s][1], mv->off[s], (int)isDyn(cur_.stream[s][0]));
#endif
        for (uint32_t s = 0; s < kStreams; s++) { memcpy(hst_.stream[s], cur_.stream[s], 12); hst_.freq[s] = cur_.freq[s]; }
        hst_.decl = cur_.decl; hst_.fvf = cur_.fvf; hst_.ib = cur_.ib;
        // constants: registers written since the last draw that differ from the host
        const uint32_t key = mode_ ? cbKeyOf(eop_.passId, eop_.material) : kNoKey;
        CbEntry* ce = key ? cacheFor(key) : nullptr;
        R7S_T(2);
        nSpans_ = 0; nData_ = 0;
        for (int sg = 0; sg < 2; sg++) buildSpans(sg, ce);
        R7S_T(3);
        if (ce) for (int sg = 0; sg < 2; sg++) storeSpans(sg, ce);
        R7S_T(4);
        if (stateOn_) buildState(ce);
        S_Draw d{};
        d.meshId = meshId; d.cbKey = ce ? key : kNoKey; d.flags = static_cast<uint8_t>((indexed ? SD_INDEXED : 0) | SD_ENGINE | (stateOn_ ? SD_STATE : 0) | offMask); d.prim = static_cast<uint8_t>(prim);
        d.spanCount = static_cast<uint16_t>(nSpans_); d.baseVertex = baseVertex; d.minIndex = minIndex; d.numVertices = numVertices;
        d.start = start; d.primCount = primCount; d.seq = eop_.seq; d.passId = eop_.passId; d.material = eop_.material; d.entry = eop_.instanceCount;
        const uint32_t stBytes = stateOn_ ? static_cast<uint32_t>(4 + nSt_ * sizeof(S_St)) : 0;
        const uint32_t bytes = static_cast<uint32_t>(sizeof d + nOff * 4 + stBytes + nSpans_ * sizeof(S_Span) + nData_ * 4);
        if (uint8_t* p = begin(SOP_DRAW, bytes)) {
            memcpy(p, &d, sizeof d); p += sizeof d;
            if (nOff) { memcpy(p, offs, nOff * 4); p += nOff * 4; }
            if (stateOn_) { memcpy(p, &nSt_, 4); p += 4; if (nSt_) { memcpy(p, st_, nSt_ * sizeof(S_St)); p += nSt_ * sizeof(S_St); } }
            if (nSpans_) { memcpy(p, spans_, nSpans_ * sizeof(S_Span)); p += nSpans_ * sizeof(S_Span); }
            if (nData_) memcpy(p, data_, nData_ * 4);
        }
        for (int sg = 0; sg < 2; sg++) {   // host has every written register now
            if (whi_[sg] > wlo_[sg]) memcpy(hC_[sg][wlo_[sg]], cC_[sg][wlo_[sg]], (whi_[sg] - wlo_[sg]) * 16);
        }
        R7S_T(5);
        clearWritten(); st.compact++;
        R7S_T(6);
    }
    // ---- offline (r7s_tool): the record stream of a trace
    void passthrough(const r4::Rec* r) {   // snapshot: sent as is, both models follow
        if (r->op == r4::OP_CREATE_BUF) { const auto& b = *reinterpret_cast<const r4::BufRec*>(r + 1); if (b.kind == 0) bufferInfo(b.id, b.usage); }
        cur_.apply(r); hst_.apply(r); applyConstsBoth(r);
        { const uint32_t* u = reinterpret_cast<const uint32_t*>(r + 1); const uint32_t sl = slotOf(r->op, u); if (sl < kSlots) { sc_[sl] = sh_[sl] = valueOf(r->op, u); ck_[sl] = hk_[sl] = 1; } }
        if (r->op == r4::OP_RESET) stateReset();
        copyOut(r);
    }
    void record(const r4::Rec* r) {
        const uint32_t* u = reinterpret_cast<const uint32_t*>(r + 1);
        switch (r->op) {
        case r4::OP_SET_STREAM: stream(u[0], u[1], u[2], u[3]); return;
        case r4::OP_SET_FREQ: freq(u[0], u[1]); return;
        case r4::OP_SET_INDICES: indices(u[0]); return;
        case r4::OP_SET_DECL: decl(u[0]); return;
        case r4::OP_SET_FVF: fvf(u[0]); return;
        case r4::OP_SET_VSC: consts(0, u[0], u + 2, u[1]); return;
        case r4::OP_SET_PSC: consts(1, u[0], u + 2, u[1]); return;
        case r4::OP_SET_RS: case r4::OP_SET_SS: case r4::OP_SET_TEX: case r4::OP_SET_VS: case r4::OP_SET_PS:
            if (stateOn_) { const uint32_t sl = slotOf(r->op, u); if (sl < kSlots) { state(sl, valueOf(r->op, u)); return; } }
            break;
        case r4::OP_DRAW: draw(false, u[0], 0, 0, 0, u[1], u[2]); return;
        case r4::OP_DRAW_IDX: { const auto& d = *reinterpret_cast<const r4::DrawIdxRec*>(u); draw(true, d.type, d.baseVertex, d.minIndex, d.numVertices, d.startIndex, d.primCount); } return;
        case r7::EOP_DRAW: if (r->size >= sizeof(r4::Rec) + sizeof(r7::E_Draw)) { engineDraw(*reinterpret_cast<const r7::E_Draw*>(u)); return; } break;
        case r4::OP_CREATE_BUF: { const auto& b = *reinterpret_cast<const r4::BufRec*>(u); if (b.kind == 0) bufferInfo(b.id, b.usage); } break;
        default: break;
        }
        barrier(r->op);
        copyOut(r);
    }
    void finish() { if (have_) { emitEop(eop_); have_ = false; } flush(); }
    // all differences out as D3D9 records (also used by the DLL before it stops / when it turns the encoder off)
    void flush() {
        for (uint32_t s = 0; s < 16; s++) syncStream(s);
        hiDirty_ = false;
        if (cur_.ib != hst_.ib) put1(r4::OP_SET_INDICES, cur_.ib), hst_.ib = cur_.ib;
        syncDecl();
        for (int sg = 0; sg < 2; sg++) flushConsts(sg);
        clearWritten();
        flushState();
    }
    // R7.4a: pending state differences out as D3D9 records
    void flushState() {
        for (uint32_t i = 0; i < nDl_; i++) {
            const uint32_t sl = dl_[i]; inDl_[sl] = 0;
            if (ck_[sl] && (!hk_[sl] || sh_[sl] != sc_[sl])) { emitStateRec(sl, sc_[sl]); sh_[sl] = sc_[sl]; hk_[sl] = 1; st.stRaw++; }
        }
        nDl_ = 0;
    }

private:
    EncSink* sink_ = nullptr; int mode_ = 1;
    BindState cur_{}, hst_{};
    uint32_t cC_[2][256][4], hC_[2][256][4];   // constants as words: cur / host
    uint32_t wr_[2][8]{}, wlo_[2]{}, whi_[2]{};
    bool have_ = false; r7::E_Draw eop_{};
    // mesh key = S_MeshDef without id (dynamic VB offsets zeroed), 19 words; open addressing, linear probe, load <= 1/2
    static constexpr uint32_t kKeyWords = (sizeof(S_MeshDef) - 4) / 4;
    struct MeshVal { uint32_t id; uint32_t off[kStreams]; };
    struct MeshSlot { uint32_t k[kKeyWords]; MeshVal v; uint32_t used; };
    std::vector<MeshSlot> mt_; uint32_t mtMask_ = 0, mtCount_ = 0;
    struct CbSlot { uint32_t key, idx; };                       // key 0 = empty (cbKeyOf never returns 0)
    std::vector<CbSlot> ct_; uint32_t ctMask_ = 0; std::vector<CbEntry> cbe_;
    static uint32_t keyHash(const uint32_t* w) {               // independent multiplies (no dependent chain), then a mix
        static const uint32_t K[kKeyWords] = {0x9E3779B1u, 0x85EBCA77u, 0xC2B2AE3Du, 0x27D4EB2Fu, 0x165667B1u, 0xD3A2646Du, 0xFD7046C5u, 0xB55A4F09u, 0x2545F491u, 0x9E3779B9u,
                                              0x7FEB352Du, 0x846CA68Bu, 0x68E31DA5u, 0xA0761D65u, 0xE7037ED1u, 0x8EBC6AF1u, 0x589965CDu, 0x1D8E4E27u, 0xEB44ACCBu};
        uint32_t h0 = 0, h1 = 0;
        for (uint32_t i = 0; i < kKeyWords; i += 2) { h0 += (w[i] ^ (w[i] >> 15)) * K[i]; if (i + 1 < kKeyWords) h1 += (w[i + 1] ^ (w[i + 1] >> 13)) * K[i + 1]; }
        uint32_t h = h0 ^ (h1 * 0x2C1B3C6Du); h ^= h >> 15; h *= 0x297A2D39u; h ^= h >> 12; return h;
    }
    static bool keyEq(const uint32_t* a, const uint32_t* b) {   // 76 bytes: 4 x 16 + 12
        return eq16(a, b) && eq16(a + 4, b + 4) && eq16(a + 8, b + 8) && eq16(a + 12, b + 12) && a[16] == b[16] && a[17] == b[17] && a[18] == b[18];
    }
    void clearTables() {
        mt_.assign(4096, MeshSlot{}); mtMask_ = 4095; mtCount_ = 0;
        ct_.assign(4096, CbSlot{0, 0}); ctMask_ = 4095; cbe_.clear();
    }
    void meshInsert(const MeshSlot& e) {
        uint32_t i = keyHash(e.k) & mtMask_; while (mt_[i].used) i = (i + 1) & mtMask_;
        mt_[i] = e;
    }
    void cbInsert(CbSlot e) { uint32_t i = (e.key * 0x9E3779B1u) >> 7 & ctMask_; while (ct_[i].key) i = (i + 1) & ctMask_; ct_[i] = e; }
    uint32_t cbWords_ = 0, nextMesh_ = 1;
    S_Span spans_[2 * 256]; uint32_t nSpans_ = 0;            // one draw's spans (at most one per register)
    uint32_t data_[2 * 256 * 4]; uint32_t nData_ = 0;        // and their words
    bool hiDirty_ = false;                                   // a stream >= kStreams changed since the last sync
    std::vector<uint8_t> dyn_;
    // ---- R7.4a material state: cur (sc_/ck_) and host (sh_/hk_) value + known flag per slot, dirty list since the last sync
    bool stateOn_ = false;
    uint32_t sc_[kSlots], sh_[kSlots]; uint8_t ck_[kSlots], hk_[kSlots], inDl_[kSlots];
    uint16_t dl_[kSlots]; uint32_t nDl_ = 0;
    uint32_t mark_[kSlots], stamp_ = 0;
    S_St st_[kSlots]; uint32_t nSt_ = 0;
    void stateReset() {   // device reset: the host's state is back to defaults (unknown here); both sides drop the key blocks
        memset(ck_, 0, sizeof ck_); memset(hk_, 0, sizeof hk_);
        for (uint32_t i = 0; i < nDl_; i++) inDl_[dl_[i]] = 0;
        nDl_ = 0;
        for (CbEntry& c : cbe_) c.st.clear();
    }
    void emitStateRec(uint32_t sl, uint32_t v) {
        if (sl < kSlotSS) put2(r4::OP_SET_RS, sl, v);
        else if (sl < kSlotTex) { const uint32_t i = (sl - kSlotSS) / kSSTypes, t = (sl - kSlotSS) % kSSTypes; if (uint8_t* p = begin(r4::OP_SET_SS, 12)) { const uint32_t w[3] = {samplerOf(i), t, v}; memcpy(p, w, 12); } }
        else if (sl < kSlotVS) put2(r4::OP_SET_TEX, samplerOf(sl - kSlotTex), v);
        else put1(sl == kSlotVS ? r4::OP_SET_VS : r4::OP_SET_PS, v);
    }
    // the explicit entries of an engine draw: the host applies the key's block first, then these (r7s_dec.h does the same)
    void buildState(CbEntry* ce) {
        nSt_ = 0; if (++stamp_ == 0) { memset(mark_, 0, sizeof mark_); stamp_ = 1; }
        if (ce) for (const S_St& e : ce->st) { mark_[e.slot] = stamp_; if (sc_[e.slot] != e.value) st_[nSt_++] = S_St{e.slot, 0, sc_[e.slot]}; else st.stKey++; }
        for (uint32_t i = 0; i < nDl_; i++) {
            const uint32_t sl = dl_[i]; inDl_[sl] = 0;
            if (mark_[sl] == stamp_ || !ck_[sl]) continue;
            if (!hk_[sl] || sh_[sl] != sc_[sl]) st_[nSt_++] = S_St{static_cast<uint16_t>(sl), 0, sc_[sl]};
        }
        nDl_ = 0; st.stSent += nSt_;
        if (ce) keyLearn(ce->st, st_, nSt_);
        if (ce) for (const S_St& e : ce->st) { sh_[e.slot] = sc_[e.slot]; hk_[e.slot] = 1; }
        for (uint32_t i = 0; i < nSt_; i++) { sh_[st_[i].slot] = st_[i].value; hk_[st_[i].slot] = 1; }
    }
public:
    // shared rule (encoder and decoder): an explicit entry replaces the key's value or joins the block while it has room
    static void keyLearn(std::vector<S_St>& blk, const S_St* e, uint32_t n) {
        for (uint32_t i = 0; i < n; i++) {
            bool found = false;
            for (S_St& b : blk) if (b.slot == e[i].slot) { b.value = e[i].value; found = true; break; }
            if (!found && blk.size() < kMaxKeyState) blk.push_back(S_St{e[i].slot, 0, e[i].value});
        }
    }
private:
    bool isDyn(uint32_t id) const { return id < dyn_.size() && dyn_[id]; }

    uint8_t* begin(uint16_t op, uint32_t bytes) {
        uint8_t* p = sink_ ? sink_->begin(op, bytes) : nullptr;
        if (p) { st.recsOut++; st.bytesOut += r4::AlignUp(static_cast<uint32_t>(sizeof(r4::Rec)) + bytes); }
        return p;
    }
    void copyOut(const r4::Rec* r) { if (uint8_t* p = begin(r->op, r->size - static_cast<uint32_t>(sizeof(r4::Rec)))) { memcpy(p, r + 1, r->size - sizeof(r4::Rec)); reinterpret_cast<r4::Rec*>(p - sizeof(r4::Rec))->flags = r->flags; } }
    void put1(uint16_t op, uint32_t a) { if (uint8_t* p = begin(op, 4)) memcpy(p, &a, 4); }
    void put2(uint16_t op, uint32_t a, uint32_t b) { if (uint8_t* p = begin(op, 8)) { uint32_t v[2] = {a, b}; memcpy(p, v, 8); } }
    void emitEop(const r7::E_Draw& e) {
        if (uint8_t* p = begin(r7::EOP_DRAW, sizeof e)) { memcpy(p, &e, sizeof e); reinterpret_cast<r4::Rec*>(p - sizeof(r4::Rec))->flags = r7::EFLAG_SHADOW; }
        st.eopRaw++;
    }
    void d3d9Draw(bool indexed, uint32_t prim, int32_t bv, uint32_t mi, uint32_t nv, uint32_t start, uint32_t n) {
        if (indexed) { if (uint8_t* p = begin(r4::OP_DRAW_IDX, sizeof(r4::DrawIdxRec))) { r4::DrawIdxRec d{prim, bv, mi, nv, start, n}; memcpy(p, &d, sizeof d); } }
        else if (uint8_t* p = begin(r4::OP_DRAW, 12)) { uint32_t v[3] = {prim, start, n}; memcpy(p, v, 12); }
    }
    void syncStream(uint32_t s) {
        if (memcmp(cur_.stream[s], hst_.stream[s], 12)) {
            if (uint8_t* p = begin(r4::OP_SET_STREAM, 16)) { uint32_t v[4] = {s, cur_.stream[s][0], cur_.stream[s][1], cur_.stream[s][2]}; memcpy(p, v, 16); }
            memcpy(hst_.stream[s], cur_.stream[s], 12);
        }
        if (cur_.freq[s] != hst_.freq[s]) { put2(r4::OP_SET_FREQ, s, cur_.freq[s]); hst_.freq[s] = cur_.freq[s]; }
    }
    void syncDecl() {   // (decl, fvf) pairs reachable: (d, 0), (0, f) and (0, 0); SET_DECL d!=0 clears fvf, SET_FVF clears decl
        if (cur_.decl == hst_.decl && cur_.fvf == hst_.fvf) return;
        if (cur_.decl) put1(r4::OP_SET_DECL, cur_.decl); else put1(r4::OP_SET_FVF, cur_.fvf);
        hst_.decl = cur_.decl; hst_.fvf = cur_.fvf;
        if (cur_.decl && cur_.fvf) { /* not reachable through the recorder; keep the models equal anyway */ hst_.fvf = 0; cur_.fvf = 0; }
    }
    void clearWritten() { memset(wr_, 0, sizeof wr_); wlo_[0] = wlo_[1] = 256; whi_[0] = whi_[1] = 0; }
    bool written(int sg, uint32_t r) const { return (wr_[sg][r >> 5] >> (r & 31)) & 1; }
    bool differs(int sg, uint32_t r) const { return !eq16(cC_[sg][r], hC_[sg][r]); }
    void flushConsts(int sg) {   // D3D9 records for the written registers that differ (runs)
        uint32_t r = wlo_[sg];
        while (r < whi_[sg]) {
            if (!written(sg, r) || !differs(sg, r)) { r++; continue; }
            uint32_t e = r + 1; while (e < whi_[sg] && written(sg, e) && differs(sg, e)) e++;
            if (uint8_t* p = begin(sg ? r4::OP_SET_PSC : r4::OP_SET_VSC, 8 + (e - r) * 16)) { uint32_t h[2] = {r, e - r}; memcpy(p, h, 8); memcpy(p + 8, cC_[sg][r], (e - r) * 16); }
            memcpy(hC_[sg][r], cC_[sg][r], (e - r) * 16); st.cSent += e - r;
            r = e;
        }
    }
    static uint32_t cbKeyOf(uint32_t pass, uint32_t mat) { uint32_t h = (pass * 0x9E3779B1u) ^ (mat + 0x7F4A7C15u + (pass << 6) + (pass >> 2)); return h ? h : 1u; }
    bool meshFor(const S_MeshDef& m, MeshVal& out) {
        S_MeshDef km = m; for (uint32_t s = 0; s < kStreams; s++) if (isDyn(m.s[s].vb)) km.s[s].offset = 0;
        const uint32_t* k = &km.decl;
        if (mt_.empty()) clearTables();
        uint32_t i = keyHash(k) & mtMask_;
        for (; mt_[i].used; i = (i + 1) & mtMask_) if (keyEq(mt_[i].k, k)) { out = mt_[i].v; return true; }
        MeshVal v{nextMesh_, {}}; for (uint32_t s = 0; s < kStreams; s++) v.off[s] = m.s[s].offset;
        S_MeshDef d = m; d.id = v.id;
        uint8_t* p = begin(SOP_MESH_DEF, sizeof(S_MeshDef));
        if (!p) return false;   // ring stopped: nothing will be read anyway
        memcpy(p, &d, sizeof d);
        nextMesh_++; st.meshDefs++;
        MeshSlot e{}; memcpy(e.k, k, sizeof e.k); e.v = v; e.used = 1;
        mt_[i] = e; mtCount_++;
        if (mtCount_ * 2 > mt_.size()) {   // grow x2 and rehash
            std::vector<MeshSlot> old; old.swap(mt_); mt_.assign(old.size() * 2, MeshSlot{}); mtMask_ = static_cast<uint32_t>(mt_.size() - 1);
            for (const MeshSlot& o : old) if (o.used) meshInsert(o);
        }
        out = v; return true;
    }
    CbEntry* cacheFor(uint32_t key) {
        if (ct_.empty()) clearTables();
        uint32_t i = (key * 0x9E3779B1u) >> 7 & ctMask_;
        for (; ct_[i].key; i = (i + 1) & ctMask_) if (ct_[i].key == key) return &cbe_[ct_[i].idx];
        ct_[i] = {key, static_cast<uint32_t>(cbe_.size())}; cbe_.emplace_back();
        if (cbe_.size() * 2 > ct_.size()) {
            std::vector<CbSlot> old; old.swap(ct_); ct_.assign(old.size() * 2, CbSlot{0, 0}); ctMask_ = static_cast<uint32_t>(ct_.size() - 1);
            for (const CbSlot& o : old) if (o.key) cbInsert(o);
        }
        return &cbe_.back();
    }
    // spans of the registers to send for one stage; bit set = the key's cache holds the value already
    // A register inside the key's existing range is stored at once (storeSpans would write the same value there).
    void buildSpans(int sg, CbEntry* ce) {
        const uint32_t clo = ce ? ce->lo[sg] : 0, cn = ce ? ce->n[sg] : 0;
        uint32_t* cv = cn ? ce->v[sg].data() : nullptr; uint8_t* ok = cn ? ce->valid[sg].data() : nullptr;
        uint32_t r = wlo_[sg];
        while (r < whi_[sg]) {
            if (!written(sg, r) || !differs(sg, r)) { r++; continue; }
            S_Span sp{static_cast<uint16_t>(r), 0, static_cast<uint8_t>(sg), 0};
            while (r < whi_[sg] && sp.count < kMaxSpanRegs && written(sg, r) && differs(sg, r)) {
                bool hit = false;
                const uint32_t i = r - clo;   // wraps when r < clo
                if (i < cn) {
                    hit = ok[i] && eq16(cv + i * 4, cC_[sg][r]);
                    if (!hit) { memcpy(cv + i * 4, cC_[sg][r], 16); ok[i] = 1; }
                }
                if (hit) { sp.cacheMask |= 1u << sp.count; st.cFromCache++; }
                else { memcpy(&data_[nData_], cC_[sg][r], 16); nData_ += 4; st.cSent++; }
                sp.count++; r++;
            }
            spans_[nSpans_++] = sp;
        }
    }
    // the key's cache takes every register of this draw's spans (the decoder does the same)
    void storeSpans(int sg, CbEntry* ce) {
        uint32_t lo = 256, hi = 0;
        for (uint32_t j = 0; j < nSpans_; j++) { const S_Span& s = spans_[j]; if (s.stage != sg) continue; if (s.first < lo) lo = s.first; if (static_cast<uint32_t>(s.first + s.count) > hi) hi = static_cast<uint32_t>(s.first + s.count); }
        if (hi <= lo) return;
        if (ce->n[sg] && lo >= ce->lo[sg] && hi <= static_cast<uint32_t>(ce->lo[sg] + ce->n[sg])) return;   // all stored by buildSpans
        if (ce->n[sg] == 0) {
            if (hi - lo > kMaxRange) return;   // too wide to keep (bones): never cached, never marked
            ce->lo[sg] = static_cast<uint16_t>(lo); ce->n[sg] = static_cast<uint16_t>(hi - lo);
            ce->v[sg].assign((hi - lo) * 4, 0); ce->valid[sg].assign(hi - lo, 0); cbWords_ += (hi - lo) * 4;
        } else if (lo < ce->lo[sg] || hi > static_cast<uint32_t>(ce->lo[sg] + ce->n[sg])) {
            const uint32_t nlo = lo < ce->lo[sg] ? lo : ce->lo[sg], nhi = hi > static_cast<uint32_t>(ce->lo[sg] + ce->n[sg]) ? hi : static_cast<uint32_t>(ce->lo[sg] + ce->n[sg]);
            if (nhi - nlo <= kMaxRange) {   // grow: keep the old values at their registers
                std::vector<uint32_t> v((nhi - nlo) * 4, 0); std::vector<uint8_t> ok(nhi - nlo, 0);
                const uint32_t sh = ce->lo[sg] - nlo;
                memcpy(&v[sh * 4], ce->v[sg].data(), ce->v[sg].size() * 4); memcpy(&ok[sh], ce->valid[sg].data(), ce->valid[sg].size());
                cbWords_ += (nhi - nlo - ce->n[sg]) * 4;
                ce->v[sg].swap(v); ce->valid[sg].swap(ok); ce->lo[sg] = static_cast<uint16_t>(nlo); ce->n[sg] = static_cast<uint16_t>(nhi - nlo);
            }
        }
        for (uint32_t j = 0; j < nSpans_; j++) if (spans_[j].stage == sg)
            for (uint32_t k = 0, f = spans_[j].first; k < spans_[j].count; k++) {
                const uint32_t r = f + k;
                if (r < ce->lo[sg] || r >= static_cast<uint32_t>(ce->lo[sg] + ce->n[sg])) continue;   // outside: stays invalid
                const uint32_t i = r - ce->lo[sg];
                memcpy(&ce->v[sg][i * 4], cC_[sg][r], 16); ce->valid[sg][i] = 1;
            }
    }
    void applyConstsBoth(const r4::Rec* r) {
        if (r->op != r4::OP_SET_VSC && r->op != r4::OP_SET_PSC) return;
        const uint32_t* u = reinterpret_cast<const uint32_t*>(r + 1); const int sg = r->op == r4::OP_SET_PSC;
        if (u[0] >= 256) return;
        const uint32_t n = u[1] < 256 - u[0] ? u[1] : 256 - u[0];
        memcpy(cC_[sg][u[0]], u + 2, n * 16); memcpy(hC_[sg][u[0]], u + 2, n * 16);
    }
};
}  // namespace r7s
