// r7s_dec.h (B1 / R7.3, 09/12, CHUA THU trong game): host side of r7s_ipc.h, header only (bsp_r4host.exe x64 and
// r7s_tool.exe). Keeps the mesh table and the constant cache per key, and expands every SOP_DRAW into the D3D9 records
// of the state it stands for (only what differs from the host's current binding state + the constant spans), then the
// EOP_DRAW of R7.2 and the draw itself. The host dispatches the expanded records like any other, so its draw path, R7.2
// check, scene cull, captures and traces (written as D3D9 records = replayable by bsp_r4replay --d3d9) are unchanged.
#pragma once
#include <cstdint>
#include <cstring>
#include <unordered_map>
#include <vector>
#include "r4_ipc.h"
#include "r7_ipc.h"
#include "r7s_ipc.h"
#include "r7s_enc.h"   // BindState, CbEntry

namespace r7s {
struct DecSink { virtual void rec(const r4::Rec* r) = 0; };

class Decoder {
public:
    uint64_t draws = 0, meshDefs = 0, resets = 0, errors = 0, expandedRecs = 0, stateRecs = 0;
    void init(DecSink* s) { sink_ = s; bs_.defaults(); meshes_.clear(); cache_.clear(); memset(mk_, 0, sizeof mk_); }
    static bool handles(uint16_t op) { return op >= SOP_FIRST && op < SOP_LAST_; }
    // every record the host dispatches that did NOT come out of expand() (keeps the binding mirror equal to the host)
    void observe(const r4::Rec* r) { bs_.apply(r); stateApply(r); }
    // offline: the whole stream
    void record(const r4::Rec* r) { if (handles(r->op)) expand(r); else { observe(r); sink_->rec(r); } }

    void expand(const r4::Rec* r) {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(r + 1);
        const uint32_t payload = r->size - static_cast<uint32_t>(sizeof(r4::Rec));
        switch (r->op) {
        case SOP_RESET: meshes_.clear(); cache_.clear(); resets++; return;
        case SOP_MESH_DEF: {
            if (payload < sizeof(S_MeshDef)) { errors++; return; }
            S_MeshDef m; memcpy(&m, p, sizeof m);
            if (m.id >= meshes_.size()) meshes_.resize(m.id + 1024);
            meshes_[m.id] = m; meshDefs++;
        } return;
        case SOP_DRAW: break;
        default: return;
        }
        if (payload < sizeof(S_Draw)) { errors++; return; }
        S_Draw d; memcpy(&d, p, sizeof d);
        uint32_t nOff = 0; for (uint32_t s = 0; s < kStreams; s++) nOff += (d.flags >> (4 + s)) & 1;
        const uint32_t* offs = reinterpret_cast<const uint32_t*>(p + sizeof d);
        // R7.4a: u32 n + S_St[n] after the offsets (SD_STATE)
        uint32_t nSt = 0; const uint8_t* stp = p + sizeof d + nOff * 4;
        if (d.flags & SD_STATE) { if (payload < sizeof d + nOff * 4 + 4) { errors++; return; } memcpy(&nSt, stp, 4); stp += 4; if (nSt > kSlots) { errors++; return; } }
        const uint32_t stBytes = (d.flags & SD_STATE) ? 4 + nSt * static_cast<uint32_t>(sizeof(S_St)) : 0;
        const uint32_t head = static_cast<uint32_t>(sizeof d + nOff * 4 + stBytes + d.spanCount * sizeof(S_Span));
        const S_Span* sp = reinterpret_cast<const S_Span*>(p + sizeof d + nOff * 4 + stBytes);
        const uint32_t* data = reinterpret_cast<const uint32_t*>(p + head);
        if (head > payload || d.meshId == 0 || d.meshId >= meshes_.size() || meshes_[d.meshId].id != d.meshId) { errors++; return; }
        S_MeshDef m = meshes_[d.meshId];
        for (uint32_t s = 0, k = 0; s < kStreams; s++) if (d.flags & (SD_OFFSET0 << s)) m.s[s].offset = offs[k++];
        // 1. binding: only what differs from the host
        for (uint32_t s = 0; s < kStreams; s++) {
            if (bs_.stream[s][0] != m.s[s].vb || bs_.stream[s][1] != m.s[s].offset || bs_.stream[s][2] != m.s[s].stride) { const uint32_t v[4] = {s, m.s[s].vb, m.s[s].offset, m.s[s].stride}; emit(r4::OP_SET_STREAM, v, 16); }
            if (bs_.freq[s] != m.s[s].freq) { const uint32_t v[2] = {s, m.s[s].freq}; emit(r4::OP_SET_FREQ, v, 8); }
        }
        if (bs_.ib != m.ib) emit(r4::OP_SET_INDICES, &m.ib, 4);
        if (bs_.decl != m.decl || bs_.fvf != m.fvf) { if (m.decl) emit(r4::OP_SET_DECL, &m.decl, 4); else emit(r4::OP_SET_FVF, &m.fvf, 4); }
        // 2. constants: one SET_VSC / SET_PSC per span, values from the data or from the key's cache
        CbEntry* ce = d.cbKey != kNoKey ? &cache_[d.cbKey] : nullptr;
        uint32_t di = 0;
        vals_[0].clear(); vals_[1].clear();
        for (uint32_t i = 0; i < d.spanCount; i++) {
            const S_Span& s = sp[i];
            if (s.stage > 1 || !s.count || s.count > kMaxSpanRegs || s.first + s.count > 256) { errors++; return; }
            buf_.resize(8 + s.count * 16);
            const uint32_t h[2] = {s.first, s.count}; memcpy(buf_.data(), h, 8);
            for (uint32_t k = 0; k < s.count; k++) {
                uint32_t* dst = reinterpret_cast<uint32_t*>(buf_.data() + 8 + k * 16);
                const uint32_t reg = s.first + k;
                if (s.cacheMask & (1u << k)) {
                    if (!ce || reg < ce->lo[s.stage] || reg >= static_cast<uint32_t>(ce->lo[s.stage] + ce->n[s.stage]) || !ce->valid[s.stage][reg - ce->lo[s.stage]]) { errors++; memset(dst, 0, 16); }
                    else memcpy(dst, &ce->v[s.stage][(reg - ce->lo[s.stage]) * 4], 16);
                } else {
                    if (head + (di + 4) * 4 > payload) { errors++; return; }
                    memcpy(dst, data + di, 16); di += 4;
                }
            }
            if (ce) for (uint32_t k = 0; k < s.count; k++) { Val v; v.reg = s.first + k; memcpy(v.w, buf_.data() + 8 + k * 16, 16); vals_[s.stage].push_back(v); }
            emit(s.stage ? r4::OP_SET_PSC : r4::OP_SET_VSC, buf_.data(), 8 + s.count * 16);
        }
        if (ce) for (int sg = 0; sg < 2; sg++) store(ce, sg);
        // 2b. R7.4a material state: the key's block, then the explicit entries (only what differs from the host)
        if (d.flags & SD_STATE) {
            st_.resize(nSt); if (nSt) memcpy(st_.data(), stp, nSt * sizeof(S_St));
            for (const S_St& e : st_) if (e.slot >= kSlots) { errors++; return; }
            if (ce) for (const S_St& b : ce->st) {
                bool over = false; for (const S_St& e : st_) if (e.slot == b.slot) { over = true; break; }
                if (!over) setSlot(b.slot, b.value);
            }
            for (const S_St& e : st_) setSlot(e.slot, e.value);
            if (ce) Encoder::keyLearn(ce->st, st_.data(), nSt);
        }
        // 3. engine record (R7.2 check / scene cull) and the draw
        if (d.flags & SD_ENGINE) {
            r7::E_Draw e{}; e.seq = d.seq; e.passId = d.passId; e.material = d.material; e.instanceCount = d.entry; e.prim = d.prim; e.indexed = (d.flags & SD_INDEXED) ? 1 : 0;
            e.minVertex = d.minIndex; e.numVertices = d.numVertices; e.startIndex = d.start; e.primCount = d.primCount; e.stencilRef = -1;
            emit(r7::EOP_DRAW, &e, sizeof e, r7::EFLAG_SHADOW);
        }
        if (d.flags & SD_INDEXED) { const r4::DrawIdxRec x{d.prim, d.baseVertex, d.minIndex, d.numVertices, d.start, d.primCount}; emit(r4::OP_DRAW_IDX, &x, sizeof x); }
        else { const uint32_t v[3] = {d.prim, d.start, d.primCount}; emit(r4::OP_DRAW, v, 12); }
        draws++;
    }

private:
    struct Val { uint32_t reg; uint32_t w[4]; };
    DecSink* sink_ = nullptr;
    BindState bs_{};
    std::vector<S_MeshDef> meshes_;
    std::unordered_map<uint32_t, CbEntry> cache_;
    std::vector<uint8_t> rec_, buf_;
    std::vector<Val> vals_[2];
    std::vector<S_St> st_;
    uint32_t ms_[kSlots]; uint8_t mk_[kSlots];   // R7.4a: the host's state per slot (value, known)
    void stateApply(const r4::Rec* r) {
        if (r->op == r4::OP_RESET) { memset(mk_, 0, sizeof mk_); for (auto& kv : cache_) kv.second.st.clear(); return; }
        const uint32_t* u = reinterpret_cast<const uint32_t*>(r + 1);
        const uint32_t sl = Encoder::slotOf(r->op, u); if (sl < kSlots) { ms_[sl] = Encoder::valueOf(r->op, u); mk_[sl] = 1; }
    }
    void setSlot(uint32_t sl, uint32_t v) {
        if (mk_[sl] && ms_[sl] == v) return;
        stateRecs++;
        if (sl < kSlotSS) { const uint32_t w[2] = {sl, v}; emit(r4::OP_SET_RS, w, 8); }
        else if (sl < kSlotTex) { const uint32_t i = (sl - kSlotSS) / kSSTypes, t = (sl - kSlotSS) % kSSTypes; const uint32_t w[3] = {samplerOf(i), t, v}; emit(r4::OP_SET_SS, w, 12); }
        else if (sl < kSlotVS) { const uint32_t w[2] = {samplerOf(sl - kSlotTex), v}; emit(r4::OP_SET_TEX, w, 8); }
        else emit(sl == kSlotVS ? r4::OP_SET_VS : r4::OP_SET_PS, &v, 4);
    }
    void emit(uint16_t op, const void* payload, uint32_t bytes, uint16_t flags = 0) {
        const uint32_t size = r4::AlignUp(static_cast<uint32_t>(sizeof(r4::Rec)) + bytes);
        rec_.assign(size, 0);
        r4::Rec h{op, flags, size}; memcpy(rec_.data(), &h, sizeof h); memcpy(rec_.data() + sizeof h, payload, bytes);
        const r4::Rec* r = reinterpret_cast<const r4::Rec*>(rec_.data());
        bs_.apply(r); stateApply(r); expandedRecs++;
        sink_->rec(r);
    }
    // same storage rule as Encoder::storeSpans (range per stage, grown up to kMaxRange, never shrunk)
    void store(CbEntry* ce, int sg) {
        const std::vector<Val>& vs = vals_[sg]; if (vs.empty()) return;
        uint32_t lo = 256, hi = 0;
        for (const Val& v : vs) { if (v.reg < lo) lo = v.reg; if (v.reg + 1 > hi) hi = v.reg + 1; }
        if (ce->n[sg] == 0) {
            if (hi - lo > Encoder::kMaxRange) return;
            ce->lo[sg] = static_cast<uint16_t>(lo); ce->n[sg] = static_cast<uint16_t>(hi - lo); ce->v[sg].assign((hi - lo) * 4, 0); ce->valid[sg].assign(hi - lo, 0);
        } else if (lo < ce->lo[sg] || hi > static_cast<uint32_t>(ce->lo[sg] + ce->n[sg])) {
            const uint32_t nlo = lo < ce->lo[sg] ? lo : ce->lo[sg], nhi = hi > static_cast<uint32_t>(ce->lo[sg] + ce->n[sg]) ? hi : ce->lo[sg] + ce->n[sg];
            if (nhi - nlo <= Encoder::kMaxRange) {
                std::vector<uint32_t> v((nhi - nlo) * 4, 0); std::vector<uint8_t> ok(nhi - nlo, 0); const uint32_t sh = ce->lo[sg] - nlo;
                memcpy(&v[sh * 4], ce->v[sg].data(), ce->v[sg].size() * 4); memcpy(&ok[sh], ce->valid[sg].data(), ce->valid[sg].size());
                ce->v[sg].swap(v); ce->valid[sg].swap(ok); ce->lo[sg] = static_cast<uint16_t>(nlo); ce->n[sg] = static_cast<uint16_t>(nhi - nlo);
            }
        }
        for (const Val& v : vs) {
            if (v.reg < ce->lo[sg] || v.reg >= static_cast<uint32_t>(ce->lo[sg] + ce->n[sg])) continue;
            const uint32_t i = v.reg - ce->lo[sg]; memcpy(&ce->v[sg][i * 4], v.w, 16); ce->valid[sg][i] = 1;
        }
    }
};
}  // namespace r7s
