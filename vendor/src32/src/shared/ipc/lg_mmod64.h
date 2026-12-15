// lg_mmod64.h - LOGIC64 MMOD64 (logic-64, 09/12/2026): B11 .mmod parse + expectation on the 64-bit worker.
// CHUA THU trong game.
//
// [mmodload] remote64=1 (mmod_hook\mmodload_r64.cpp): at the exit of 0xB80720 the DLL reads the file bytes from its
// source (VFS / loose file, unchanged) and posts them; the worker runs mmodlib's parse + mmodload::BuildExpect (x64 build
// of mmod_hook\mmodload_core.cpp, MMODLOAD_EXPECT_ONLY) and answers with the Expect serialised; the DLL compares it
// with the exe's resource as before (Compare reads 32-bit exe memory: it stays in the DLL).
// Bit-exactness on x64: X87CopyF = bit copy + SNaN quieted (fld/fstp dword), SphereToBox = SSE float add/sub (the sum of
// two floats rounded once at PC24, or twice through 53/64 bits, equals the float sum; a denormal sum is exact). An item
// with a NaN sphere (x87 NaN choice differs from SSE) sets needLocal: the DLL builds that file locally.
//
// Ops (0x360..0x363 of the free block 0x360..0x3FF, lg_ipc.h):
//   OP_MMOD_REQ 0x360  adapter -> worker, count 1: MmodReq + `bytes` file bytes
//   OP_MMOD_EXP 0x361  worker -> adapter, count 1: MmodExpHdr + payload (layout below)
// Rules of lg_ipc.h: fixed-width types, packed, same size x86 / x64, no pointers.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include "lg_ipc.h"
#include "mmodload_core.h"

namespace lg {

enum : uint16_t { OP_MMOD_REQ = 0x360, OP_MMOD_EXP = 0x361 };
enum MmodStatus : uint32_t { MM_OK = 0, MM_NOTMMOD = 1, MM_BUILD = 2, MM_EXCEPTION = 3, MM_TOOBIG = 4, MM_BADREQ = 5 };

#pragma pack(push, 1)
struct MmodReq {
    uint32_t seq;
    uint16_t cw;          // x87 control word of the loading thread (RC must be nearest; checked by the DLL)
    uint16_t _pad;
    float lo, hi;         // mmodload::Consts
    uint32_t bytes;       // file bytes that follow
};
static_assert(offsetof(MmodReq, seq) == 0, "MmodReq.seq");
static_assert(offsetof(MmodReq, cw) == 4, "MmodReq.cw");
static_assert(offsetof(MmodReq, _pad) == 6, "MmodReq._pad");
static_assert(offsetof(MmodReq, lo) == 8, "MmodReq.lo");
static_assert(offsetof(MmodReq, hi) == 12, "MmodReq.hi");
static_assert(offsetof(MmodReq, bytes) == 16, "MmodReq.bytes");
struct MmodExpHdr {
    uint32_t seq, status, needLocal, version;
    uint32_t nGeom, nConvex, nAux, hasRootBox;
    float rootBox[6];
    uint64_t rootSize;
    uint32_t nTags, nHier, nKids, whyLen, rootNameLen, usParse;
};
static_assert(offsetof(MmodExpHdr, seq) == 0, "MmodExpHdr.seq");
static_assert(offsetof(MmodExpHdr, status) == 4, "MmodExpHdr.status");
static_assert(offsetof(MmodExpHdr, needLocal) == 8, "MmodExpHdr.needLocal");
static_assert(offsetof(MmodExpHdr, version) == 12, "MmodExpHdr.version");
static_assert(offsetof(MmodExpHdr, nGeom) == 16, "MmodExpHdr.nGeom");
static_assert(offsetof(MmodExpHdr, nConvex) == 20, "MmodExpHdr.nConvex");
static_assert(offsetof(MmodExpHdr, nAux) == 24, "MmodExpHdr.nAux");
static_assert(offsetof(MmodExpHdr, hasRootBox) == 28, "MmodExpHdr.hasRootBox");
static_assert(offsetof(MmodExpHdr, rootBox) == 32, "MmodExpHdr.rootBox");
static_assert(offsetof(MmodExpHdr, rootSize) == 56, "MmodExpHdr.rootSize");
static_assert(offsetof(MmodExpHdr, nTags) == 64, "MmodExpHdr.nTags");
static_assert(offsetof(MmodExpHdr, nHier) == 68, "MmodExpHdr.nHier");
static_assert(offsetof(MmodExpHdr, nKids) == 72, "MmodExpHdr.nKids");
static_assert(offsetof(MmodExpHdr, whyLen) == 76, "MmodExpHdr.whyLen");
static_assert(offsetof(MmodExpHdr, rootNameLen) == 80, "MmodExpHdr.rootNameLen");
static_assert(offsetof(MmodExpHdr, usParse) == 84, "MmodExpHdr.usParse");
struct MmodExpItem {
    int32_t parent;
    uint32_t nameLen;
    uint8_t hasName, hasMatrix;
    uint16_t _pad;
    float matrix[16];
    uint32_t flags;
    float sphere[4];
    float box[6];
    uint32_t nRes;
};
static_assert(offsetof(MmodExpItem, parent) == 0, "MmodExpItem.parent");
static_assert(offsetof(MmodExpItem, nameLen) == 4, "MmodExpItem.nameLen");
static_assert(offsetof(MmodExpItem, hasName) == 8, "MmodExpItem.hasName");
static_assert(offsetof(MmodExpItem, hasMatrix) == 9, "MmodExpItem.hasMatrix");
static_assert(offsetof(MmodExpItem, _pad) == 10, "MmodExpItem._pad");
static_assert(offsetof(MmodExpItem, matrix) == 12, "MmodExpItem.matrix");
static_assert(offsetof(MmodExpItem, flags) == 76, "MmodExpItem.flags");
static_assert(offsetof(MmodExpItem, sphere) == 80, "MmodExpItem.sphere");
static_assert(offsetof(MmodExpItem, box) == 96, "MmodExpItem.box");
static_assert(offsetof(MmodExpItem, nRes) == 120, "MmodExpItem.nRes");
struct MmodExpKid {
    uint64_t size;
    int32_t kind, hier;
    uint32_t boxOk;
    float box[6];
    uint32_t nameLen;
};
static_assert(offsetof(MmodExpKid, size) == 0, "MmodExpKid.size");
static_assert(offsetof(MmodExpKid, kind) == 8, "MmodExpKid.kind");
static_assert(offsetof(MmodExpKid, hier) == 12, "MmodExpKid.hier");
static_assert(offsetof(MmodExpKid, boxOk) == 16, "MmodExpKid.boxOk");
static_assert(offsetof(MmodExpKid, box) == 20, "MmodExpKid.box");
static_assert(offsetof(MmodExpKid, nameLen) == 44, "MmodExpKid.nameLen");
#pragma pack(pop)
static_assert(sizeof(MmodReq) == 20 && sizeof(MmodExpHdr) == 88 && sizeof(MmodExpItem) == 124 && sizeof(MmodExpKid) == 48,
              "lg_mmod64 records");

// ---------------------------------------------------------------- serialise (worker) / parse (adapter)
// payload after MmodExpHdr: why, rootName; nTags x {u32 len, bytes}; nHier x {u32 count, count x {MmodExpItem, name,
// nRes x u32}}; nKids x {MmodExpKid, name}
namespace mmodser {
inline void Put(std::vector<uint8_t>& o, const void* p, size_t n) { const auto* b = static_cast<const uint8_t*>(p); o.insert(o.end(), b, b + n); }
inline void PutU(std::vector<uint8_t>& o, uint32_t v) { Put(o, &v, 4); }
struct Rd {
    const uint8_t* p; size_t n; bool ok = true;
    bool Get(void* d, size_t k) { if (!ok || k > n) { ok = false; return false; } std::memcpy(d, p, k); p += k; n -= k; return true; }
    uint32_t U() { uint32_t v = 0; Get(&v, 4); return v; }
    std::string S(uint32_t len) { std::string s; if (!ok || len > n) { ok = false; return s; } s.assign(reinterpret_cast<const char*>(p), len); p += len; n -= len; return s; }
};
}  // namespace mmodser

inline void MmodSerialize(const ::mmodload::Expect& e, uint32_t seq, uint32_t status, uint32_t needLocal, uint32_t us,
                          std::vector<uint8_t>& o) {
    using namespace mmodser;
    o.clear();
    MmodExpHdr h{};
    h.seq = seq; h.status = status; h.needLocal = needLocal; h.version = e.version;
    h.nGeom = e.nGeom; h.nConvex = e.nConvex; h.nAux = e.nAux; h.hasRootBox = e.hasRootBox ? 1u : 0u;
    std::memcpy(h.rootBox, e.rootBox, sizeof h.rootBox);
    h.rootSize = e.rootSize;
    h.nTags = uint32_t(e.resTags.size()); h.nHier = uint32_t(e.hier.size()); h.nKids = uint32_t(e.kids.size());
    h.whyLen = uint32_t(e.why.size()); h.rootNameLen = uint32_t(e.rootName.size()); h.usParse = us;
    Put(o, &h, sizeof h);
    Put(o, e.why.data(), e.why.size());
    Put(o, e.rootName.data(), e.rootName.size());
    for (const std::string& t : e.resTags) { PutU(o, uint32_t(t.size())); Put(o, t.data(), t.size()); }
    for (const auto& list : e.hier) {
        PutU(o, uint32_t(list.size()));
        for (const ::mmodload::ExpItem& x : list) {
            MmodExpItem it{};
            it.parent = x.parent; it.nameLen = uint32_t(x.name.size()); it.hasName = x.hasName; it.hasMatrix = x.hasMatrix;
            std::memcpy(it.matrix, x.matrix, sizeof it.matrix);
            it.flags = x.flags;
            std::memcpy(it.sphere, x.sphere, sizeof it.sphere);
            std::memcpy(it.box, x.box, sizeof it.box);
            it.nRes = uint32_t(x.res.size());
            Put(o, &it, sizeof it);
            Put(o, x.name.data(), x.name.size());
            if (!x.res.empty()) Put(o, x.res.data(), 4 * x.res.size());
        }
    }
    for (const ::mmodload::RootKid& k : e.kids) {
        MmodExpKid r{};
        r.size = k.size; r.kind = k.kind; r.hier = k.hier; r.boxOk = k.boxOk ? 1u : 0u;
        std::memcpy(r.box, k.box, sizeof r.box);
        r.nameLen = uint32_t(k.name.size());
        Put(o, &r, sizeof r);
        Put(o, k.name.data(), k.name.size());
    }
}

// false = malformed (the adapter then builds locally)
inline bool MmodParse(const void* data, size_t n, MmodExpHdr& h, ::mmodload::Expect& e) {
    mmodser::Rd r{static_cast<const uint8_t*>(data), n};
    if (!r.Get(&h, sizeof h)) return false;
    if (h.nTags > (1u << 20) || h.nHier > (1u << 16) || h.nKids > (1u << 20)) return false;
    e = ::mmodload::Expect{};
    e.ok = h.status == MM_OK;
    e.version = h.version;
    e.nGeom = h.nGeom; e.nConvex = h.nConvex; e.nAux = h.nAux;
    e.hasRootBox = h.hasRootBox != 0;
    std::memcpy(e.rootBox, h.rootBox, sizeof e.rootBox);
    e.rootSize = h.rootSize;
    e.why = r.S(h.whyLen);
    e.rootName = r.S(h.rootNameLen);
    e.resTags.reserve(h.nTags);
    for (uint32_t i = 0; i < h.nTags && r.ok; ++i) e.resTags.push_back(r.S(r.U()));
    e.hier.resize(h.nHier);
    for (uint32_t l = 0; l < h.nHier && r.ok; ++l) {
        const uint32_t cnt = r.U();
        if (!r.ok || cnt > r.n / sizeof(MmodExpItem)) return false;
        auto& list = e.hier[l];
        list.resize(cnt);
        for (uint32_t i = 0; i < cnt && r.ok; ++i) {
            MmodExpItem it;
            if (!r.Get(&it, sizeof it)) return false;
            ::mmodload::ExpItem& x = list[i];
            x.parent = it.parent; x.hasName = it.hasName != 0; x.hasMatrix = it.hasMatrix != 0;
            std::memcpy(x.matrix, it.matrix, sizeof x.matrix);
            x.flags = it.flags;
            std::memcpy(x.sphere, it.sphere, sizeof x.sphere);
            std::memcpy(x.box, it.box, sizeof x.box);
            x.name = r.S(it.nameLen);
            if (it.nRes > r.n / 4) return false;
            x.res.resize(it.nRes);
            if (it.nRes) r.Get(x.res.data(), 4 * size_t(it.nRes));
        }
    }
    e.kids.resize(h.nKids);
    for (uint32_t i = 0; i < h.nKids && r.ok; ++i) {
        MmodExpKid k;
        if (!r.Get(&k, sizeof k)) return false;
        ::mmodload::RootKid& d = e.kids[i];
        d.size = k.size; d.kind = k.kind; d.hier = k.hier; d.boxOk = k.boxOk != 0;
        std::memcpy(d.box, k.box, sizeof d.box);
        d.name = r.S(k.nameLen);
    }
    return r.ok && r.n < 8;   // ring records are padded to 8 bytes (lg_ipc.h AlignUp)
}

inline bool MmodNaN(float f) { uint32_t u; std::memcpy(&u, &f, 4); return (u & 0x7F800000u) == 0x7F800000u && (u & 0x7FFFFFu); }

#ifdef LG_MMOD64_WORKER
// worker side (x64): mmod::parse + BuildExpect, built from mmod\mmod.cpp + mmod_hook\mmodload_core.cpp (EXPECT_ONLY)
struct MmodModule { uint64_t calls = 0, bad = 0, tooBig = 0; };


inline void RegisterMmod(Worker& w, MmodModule& m) {
    w.RegisterOp(OP_MMOD_REQ, [](void* p, const LgRec* r, RingW& out) {
        auto& m = *static_cast<MmodModule*>(p);
        const uint64_t have = r->size - sizeof(LgRec);
        std::vector<uint8_t> blob;
        ::mmodload::Expect e;
        uint32_t seq = 0, status = MM_OK, needLocal = 0;
        LARGE_INTEGER f, t0, t1;
        QueryPerformanceFrequency(&f);
        QueryPerformanceCounter(&t0);
        if (r->count != 1 || have < sizeof(MmodReq)) status = MM_BADREQ;
        else {
            MmodReq q;
            std::memcpy(&q, Payload<MmodReq>(r), sizeof q);
            seq = q.seq;
            if (uint64_t(q.bytes) > have - sizeof(MmodReq)) status = MM_BADREQ;
            else {
                try {
                    const uint8_t* b = reinterpret_cast<const uint8_t*>(Payload<MmodReq>(r) + 1);
                    mmod::Bytes bytes(b, b + q.bytes);
                    const mmod::File file = mmod::parse(bytes);
                    if (!file.chunked) status = MM_NOTMMOD;
                    else {
                        ::mmodload::Consts c;
                        c.lo = q.lo; c.hi = q.hi;
                        if (!::mmodload::BuildExpect(file, c, q.cw, e)) status = MM_BUILD;
                        for (const auto& list : e.hier)
                            for (const auto& x : list)
                                for (float s : x.sphere) if (MmodNaN(s)) needLocal = 1;
                    }
                } catch (...) { status = MM_EXCEPTION; e = ::mmodload::Expect{}; }
            }
        }
        QueryPerformanceCounter(&t1);
        const uint32_t us = uint32_t((t1.QuadPart - t0.QuadPart) * 1000000 / f.QuadPart);
        MmodSerialize(e, seq, status, needLocal, us, blob);
        if (blob.size() + 2 * sizeof(LgRec) + 64 > out.bytes / 2) {   // keep the ring usable: answer "too big", DLL builds it
            ++m.tooBig;
            MmodSerialize(::mmodload::Expect{}, seq, MM_TOOBIG, 0, us, blob);
        }
        LgRec* res = out.Reserve(OP_MMOD_EXP, uint32_t(blob.size()), r->tick, 1);
        if (!res) return;
        std::memcpy(Payload<uint8_t>(res), blob.data(), blob.size());
        if (status == MM_OK) ++m.calls; else ++m.bad;
    }, &m);
}
#endif

}  // namespace lg
