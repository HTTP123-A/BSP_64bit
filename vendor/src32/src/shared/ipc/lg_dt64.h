// logic-64 merge 09/12: copy of agents\claude2\b10_b13_bit64\include\lg_dt64.h, OP_VDC_* renamed OP_DT_VDC_*, the VDC op
// registered only without LG_DT64_NO_VDC (bsp_logic64.cpp defines it). B13 missionload: 0x366..0x369.
// lg_dt64.h - DATA64 (claude2 b10_b13_bit64, 09/12/2026): B10 vdclass + B13 missionload data parsed in the 64-bit worker.
// CHUA THU trong game / NOT YET TESTED in game.
//
// Same pattern as B11 mmodload (0x360/0x361, logic-64): the worker parses the data on x64 and sends the result back
// serialized; the DLL compares it with its own 32-bit result (shadow) or uses it (replace = remote64).
//   B10 vdclass:    DLL serializes DeviceClass[id] (vdr_walk.h, the live Lua heap) -> 0x364 -> worker runs the B10
//                   planner (vdr_core.h) at the caller's PC24/PC53 -> 0x365 = verdict + plan bytes (vdr_plan.h) + why.
//   B13 missionload: 0x366 OPEN: worker opens missions_game.bspd (16.5 MB stays in the x64 process, sources hashed
//                   there) -> 0x367 = status + an SRCS-only slice (HasSource in the DLL).
//                   0x368 SCENE (FNV-1a 64 + size of the .scn buffer) -> 0x369 = a .bspd SLICE holding that one scene
//                   (SCEN 1, its RDRS, OPS, PRE, BLOB, STRS, SRCS); the DLL opens it with MissionData::OpenSlice and runs
//                   the unchanged b13 core (Decide / Apply / Compare) on it.
// Ops 0x364..0x36F (0x36A..0x36F reserved, no handler). Records: pack(1), fixed width, no pointers, static_assert.
// Rules: MOD\migrate\logic64\include\lg_ipc.h, memory bsp-64bit-ipc-rules.
//
// #define LG_DT64_WORKER before including -> the worker module (RegisterDt64); it needs vdr_core.h (B10 planner) and
// bspdata.h/.cpp (MOD\migrate\data, with the OpenSlice patch of this folder) on the include path / in the build.
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "lg_ipc.h"
#include "bspdata.h"

namespace lg {

enum : uint16_t {
    OP_DT_VDC_PLAN = 0x364,       // adapter -> worker: Legacy32_VdcReq + row bytes
    OP_DT_VDC_PLAN_RES = 0x365,   // worker -> adapter: Legacy32_VdcRes + plan + why
    OP_MSN_OPEN = 0x366,       // adapter -> worker: Legacy32_MsnOpen + path + gameDir
    OP_MSN_OPEN_RES = 0x367,   // worker -> adapter: Legacy32_MsnOpenRes + detail + SRCS slice
    OP_MSN_SCENE = 0x368,      // adapter -> worker: Legacy32_MsnScene
    OP_MSN_SCENE_RES = 0x369,  // worker -> adapter: Legacy32_MsnSceneRes + slice
    // 0x36A..0x36F: reserved for DATA64 (B10 bullets / vehicles later)
};

#pragma pack(push, 1)
struct Legacy32_VdcReq {   // 16 + rowLen
    uint32_t seq;
    int32_t id;            // ECX of 0x443090
    uint8_t retain;        // DL
    uint8_t pc53;          // 1: caller's x87 PC = 53 bits (worker thread), 0: PC24 (device thread)
    uint8_t pad[2];
    uint32_t rowLen;       // 'VROW' value bytes (vdr_core.h)
};
static_assert(offsetof(Legacy32_VdcReq, seq) == 0, "Legacy32_VdcReq.seq");
static_assert(offsetof(Legacy32_VdcReq, id) == 4, "Legacy32_VdcReq.id");
static_assert(offsetof(Legacy32_VdcReq, retain) == 8, "Legacy32_VdcReq.retain");
static_assert(offsetof(Legacy32_VdcReq, pc53) == 9, "Legacy32_VdcReq.pc53");
static_assert(offsetof(Legacy32_VdcReq, pad) == 10, "Legacy32_VdcReq.pad");
static_assert(offsetof(Legacy32_VdcReq, rowLen) == 12, "Legacy32_VdcReq.rowLen");
struct Legacy32_VdcRes {   // 24 + planLen + whyLen
    uint32_t seq;
    int32_t id;
    uint8_t verdict;       // vdr::Verdict (0 Ok, 1 Null, 2 Fallback)
    uint8_t status;        // Dt64Status
    uint8_t pad[2];
    int32_t typeIndex;
    uint32_t planLen, whyLen;
};
static_assert(offsetof(Legacy32_VdcRes, seq) == 0, "Legacy32_VdcRes.seq");
static_assert(offsetof(Legacy32_VdcRes, id) == 4, "Legacy32_VdcRes.id");
static_assert(offsetof(Legacy32_VdcRes, verdict) == 8, "Legacy32_VdcRes.verdict");
static_assert(offsetof(Legacy32_VdcRes, status) == 9, "Legacy32_VdcRes.status");
static_assert(offsetof(Legacy32_VdcRes, pad) == 10, "Legacy32_VdcRes.pad");
static_assert(offsetof(Legacy32_VdcRes, planLen) == 16, "Legacy32_VdcRes.planLen");
static_assert(offsetof(Legacy32_VdcRes, whyLen) == 20, "Legacy32_VdcRes.whyLen");
struct Legacy32_MsnOpen {  // 16 + pathLen + dirLen
    uint32_t seq;
    uint32_t verify;       // 1: hash the library sources (bspdata::DiskReader(gameDir))
    uint32_t pathLen, dirLen;
};
static_assert(offsetof(Legacy32_MsnOpen, seq) == 0, "Legacy32_MsnOpen.seq");
static_assert(offsetof(Legacy32_MsnOpen, verify) == 4, "Legacy32_MsnOpen.verify");
static_assert(offsetof(Legacy32_MsnOpen, pathLen) == 8, "Legacy32_MsnOpen.pathLen");
static_assert(offsetof(Legacy32_MsnOpen, dirLen) == 12, "Legacy32_MsnOpen.dirLen");
struct Legacy32_MsnOpenRes {   // 24 + detailLen + sliceLen
    uint32_t seq;
    uint32_t status;       // bspdata::Status (0 Ok)
    uint32_t scenes;       // scenes in the full file
    uint32_t openMs;       // time the worker spent opening (0 = already open)
    uint32_t detailLen, sliceLen;
};
static_assert(offsetof(Legacy32_MsnOpenRes, seq) == 0, "Legacy32_MsnOpenRes.seq");
static_assert(offsetof(Legacy32_MsnOpenRes, status) == 4, "Legacy32_MsnOpenRes.status");
static_assert(offsetof(Legacy32_MsnOpenRes, scenes) == 8, "Legacy32_MsnOpenRes.scenes");
static_assert(offsetof(Legacy32_MsnOpenRes, openMs) == 12, "Legacy32_MsnOpenRes.openMs");
static_assert(offsetof(Legacy32_MsnOpenRes, detailLen) == 16, "Legacy32_MsnOpenRes.detailLen");
static_assert(offsetof(Legacy32_MsnOpenRes, sliceLen) == 20, "Legacy32_MsnOpenRes.sliceLen");
struct Legacy32_MsnScene { // 16
    uint32_t seq;
    uint32_t size;         // .scn buffer size
    uint64_t hash;         // Fnv1a64 of the buffer
};
static_assert(offsetof(Legacy32_MsnScene, seq) == 0, "Legacy32_MsnScene.seq");
static_assert(offsetof(Legacy32_MsnScene, size) == 4, "Legacy32_MsnScene.size");
struct Legacy32_MsnSceneRes {  // 16 + sliceLen
    uint32_t seq;
    uint32_t status;       // Dt64Status
    uint32_t sliceLen;
    uint32_t pad;
};
static_assert(offsetof(Legacy32_MsnSceneRes, seq) == 0, "Legacy32_MsnSceneRes.seq");
static_assert(offsetof(Legacy32_MsnSceneRes, status) == 4, "Legacy32_MsnSceneRes.status");
static_assert(offsetof(Legacy32_MsnSceneRes, sliceLen) == 8, "Legacy32_MsnSceneRes.sliceLen");
static_assert(offsetof(Legacy32_MsnSceneRes, pad) == 12, "Legacy32_MsnSceneRes.pad");
#pragma pack(pop)
static_assert(sizeof(Legacy32_VdcReq) == 16 && sizeof(Legacy32_VdcRes) == 24, "DATA64 vdc records");
static_assert(sizeof(Legacy32_MsnOpen) == 16 && sizeof(Legacy32_MsnOpenRes) == 24, "DATA64 open records");
static_assert(sizeof(Legacy32_MsnScene) == 16 && sizeof(Legacy32_MsnSceneRes) == 16, "DATA64 scene records");
static_assert(offsetof(Legacy32_VdcRes, typeIndex) == 12 && offsetof(Legacy32_MsnScene, hash) == 8, "DATA64 layout");

enum Dt64Status : uint8_t { DT_OK = 0, DT_NOSCENE = 1, DT_NODATA = 2, DT_TOOBIG = 3, DT_BADREQ = 4, DT_ERROR = 5 };
inline const char* Dt64StatusName(uint32_t s) {
    static const char* n[] = {"ok", "noscene", "nodata", "toobig", "badreq", "error"};
    return s < 6 ? n[s] : "?";
}

// ------------------------------------------------------------------ slice (.bspd with one scene or none), both sides
namespace dt64 {
// An answer payload is the record size - 16: the ring rounds records up to 8 bytes, so up to 7 padding bytes follow.
inline bool FitsPadded(uint64_t used, size_t got) { return used <= got && got - used < kAlign; }
template <class T> inline void PutRaw(std::vector<uint8_t>& o, const T& v) {
    const uint8_t* p = reinterpret_cast<const uint8_t*>(&v);
    o.insert(o.end(), p, p + sizeof v);
}
struct SliceWriter {
    const bspdata::MissionData& d;
    std::vector<uint8_t> strs, blob;
    bspdata::StrRef Str(bspdata::StrRef r) {
        if (r.len == bspdata::kNullLen) return r;
        const std::string s = d.Str(r);
        bspdata::StrRef o{uint32_t(strs.size()), uint32_t(s.size())};
        strs.insert(strs.end(), s.begin(), s.end());
        strs.push_back(0);
        return o;
    }
    bool Blob(bspdata::BlobRef r, bspdata::BlobRef* o) {
        const uint8_t* b = d.Blob(r);
        if (!b && r.len) return false;
        o->off = uint32_t(blob.size());
        o->len = r.len;
        if (r.len) blob.insert(blob.end(), b, b + r.len);
        return true;
    }
};
// scene == nullptr: SRCS only (open answer). false: the source data is inconsistent (blob out of range).
inline bool BuildSlice(const bspdata::MissionData& d, const bspdata::SceneRec* scene, std::vector<uint8_t>* out) {
    using namespace bspdata;
    SliceWriter w{d, {}, {}};
    std::vector<SourceFile> srcs;
    uint32_t n = 0;
    const SourceFile* s = d.Array<SourceFile>("SRCS", &n);
    for (uint32_t i = 0; i < n; ++i) { SourceFile f = s[i]; f.path = w.Str(f.path); srcs.push_back(f); }
    std::vector<SceneRec> scen;
    std::vector<ReaderRec> rdrs;
    std::vector<OpRec> ops;
    std::vector<PreRec> pre;
    if (scene) {
        SceneRec sc = *scene;
        sc.relPath = w.Str(sc.relPath);
        sc.rootBag = kNone;                 // BAGS / PREC are not part of a slice (the hook does not use them)
        uint32_t nr = 0;
        const ReaderRec* rr = d.Array<ReaderRec>("RDRS", &nr);
        if (uint64_t(scene->readers.first) + scene->readers.count > nr) return false;
        sc.readers = Range{0, scene->readers.count};
        for (uint32_t i = 0; i < scene->readers.count; ++i) {
            ReaderRec r = rr[scene->readers.first + i];
            uint32_t no = 0, np = 0;
            const OpRec* o = d.Ops(r, &no);
            const PreRec* p = d.Pre(r, &np);
            if ((r.ops.count && (!o || no != r.ops.count)) || (r.pre.count && (!p || np != r.pre.count))) return false;
            r.ops = Range{uint32_t(ops.size()), no};
            r.pre = Range{uint32_t(pre.size()), np};
            for (uint32_t k = 0; k < no; ++k) { OpRec x = o[k]; if (!w.Blob(o[k].data, &x.data)) return false; ops.push_back(x); }
            for (uint32_t k = 0; k < np; ++k) { PreRec x = p[k]; if (!w.Blob(p[k].expect, &x.expect)) return false; pre.push_back(x); }
            rdrs.push_back(r);
        }
        scen.push_back(sc);
    }
    struct Sec { const char* tag; uint32_t count; const void* p; size_t size; };
    const Sec secs[] = {
        {"SRCS", uint32_t(srcs.size()), srcs.data(), srcs.size() * sizeof(SourceFile)},
        {"SCEN", uint32_t(scen.size()), scen.data(), scen.size() * sizeof(SceneRec)},
        {"RDRS", uint32_t(rdrs.size()), rdrs.data(), rdrs.size() * sizeof(ReaderRec)},
        {"OPS ", uint32_t(ops.size()), ops.data(), ops.size() * sizeof(OpRec)},
        {"PRE ", uint32_t(pre.size()), pre.data(), pre.size() * sizeof(PreRec)},
        {"STRS", 0, w.strs.data(), w.strs.size()},
        {"BLOB", 0, w.blob.data(), w.blob.size()},
    };
    constexpr uint32_t nsec = uint32_t(sizeof secs / sizeof secs[0]);
    std::vector<uint8_t>& o = *out;
    o.assign(sizeof(FileHeader) + nsec * sizeof(SectionEntry), 0);
    for (uint32_t i = 0; i < nsec; ++i) {
        while (o.size() & 7) o.push_back(0);
        SectionEntry e{};
        std::memcpy(e.tag, secs[i].tag, 4);
        e.count = secs[i].count;
        e.offset = o.size();
        e.size = secs[i].size;
        std::memcpy(o.data() + sizeof(FileHeader) + i * sizeof(SectionEntry), &e, sizeof e);
        if (secs[i].size) o.insert(o.end(), static_cast<const uint8_t*>(secs[i].p), static_cast<const uint8_t*>(secs[i].p) + secs[i].size);
    }
    FileHeader h = d.Header();               // magic, version, kind, gameMode, flags, sourceSetHash of the full file
    h.headerSize = sizeof(FileHeader);
    h.sectionCount = nsec;
    h.fileSize = o.size();
    std::memset(h.generator, 0, sizeof h.generator);
    std::memcpy(h.generator, "dt64slice", 9);
    h.payloadHash = Fnv1a64(o.data() + sizeof(FileHeader), o.size() - sizeof(FileHeader));
    std::memcpy(o.data(), &h, sizeof h);
    return true;
}

// "" = same. Every field the b13 core reads (Decide / Apply / BuildExpect / CheckPre / log), byte for byte.
inline std::string CompareScene(const bspdata::MissionData& a, const bspdata::SceneRec& sa, const bspdata::MissionData& b,
                                const bspdata::SceneRec& sb) {
    using namespace bspdata;
    char t[200];
    if (sa.contentHash != sb.contentHash || sa.size != sb.size) return "scene hash/size";
    if (a.Str(sa.relPath) != b.Str(sb.relPath)) return "relPath";
    if (sa.hdrOk != sb.hdrOk || sa.precache != sb.precache || sa.hasUid != sb.hasUid || sa.uid != sb.uid ||
        sa.nextUid != sb.nextUid || sa.hdrErrors != sb.hdrErrors)
        return "scene fields";
    if (sa.readers.count != sb.readers.count) return "reader count";
    uint32_t na = 0, nb = 0;
    const ReaderRec* ra = a.Array<ReaderRec>("RDRS", &na);
    const ReaderRec* rb = b.Array<ReaderRec>("RDRS", &nb);
    if (uint64_t(sa.readers.first) + sa.readers.count > na || uint64_t(sb.readers.first) + sb.readers.count > nb) return "reader range";
    auto blobEq = [&](BlobRef x, BlobRef y) {
        if (x.len != y.len) return false;
        const uint8_t* p = a.Blob(x);
        const uint8_t* q = b.Blob(y);
        if (!x.len) return true;
        return p && q && !std::memcmp(p, q, x.len);
    };
    for (uint32_t i = 0; i < sa.readers.count; ++i) {
        const ReaderRec& x = ra[sa.readers.first + i];
        const ReaderRec& y = rb[sb.readers.first + i];
        if (x.reader != y.reader || x.linearize != y.linearize || x.fpcw != y.fpcw || x.flags != y.flags || x.errors != y.errors ||
            x.ops.count != y.ops.count || x.pre.count != y.pre.count) {
            std::snprintf(t, sizeof t, "reader record %u (%s)", i, ReaderName(x.reader));
            return t;
        }
        uint32_t n1 = 0, n2 = 0;
        const OpRec* o1 = a.Ops(x, &n1);
        const OpRec* o2 = b.Ops(y, &n2);
        if (n1 != n2) return "op range";
        for (uint32_t k = 0; k < n1; ++k)
            if (o1[k].kind != o2[k].kind || o1[k].addr != o2[k].addr || !blobEq(o1[k].data, o2[k].data)) {
                std::snprintf(t, sizeof t, "reader %u (%s) op %u", i, ReaderName(x.reader), k);
                return t;
            }
        const PreRec* p1 = a.Pre(x, &n1);
        const PreRec* p2 = b.Pre(y, &n2);
        if (n1 != n2) return "pre range";
        for (uint32_t k = 0; k < n1; ++k)
            if (p1[k].kind != p2[k].kind || p1[k].addr != p2[k].addr || !blobEq(p1[k].expect, p2[k].expect)) {
                std::snprintf(t, sizeof t, "reader %u (%s) pre %u", i, ReaderName(x.reader), k);
                return t;
            }
    }
    return std::string();
}
inline std::string CompareSources(const bspdata::MissionData& a, const bspdata::MissionData& b) {
    uint32_t na = 0, nb = 0;
    const bspdata::SourceFile* x = a.Array<bspdata::SourceFile>("SRCS", &na);
    const bspdata::SourceFile* y = b.Array<bspdata::SourceFile>("SRCS", &nb);
    if (na != nb) return "source count";
    for (uint32_t i = 0; i < na; ++i)
        if (a.Str(x[i].path) != b.Str(y[i].path) || x[i].size != y[i].size || x[i].hash != y[i].hash || x[i].flags != y[i].flags)
            return "source " + a.Str(x[i].path);
    if (a.Header().sourceSetHash != b.Header().sourceSetHash) return "source set hash";
    return std::string();
}
}  // namespace dt64

// ------------------------------------------------------------------ worker module
#ifdef LG_DT64_WORKER
}  // namespace lg
#include <chrono>
#include <memory>
#include "vdr_core.h"
#include "lg_worker.h"
namespace lg {

struct Dt64Module {
    std::unique_ptr<bspdata::MissionData> msn;
    std::string path, dir;
    uint32_t verify = 0, status = uint32_t(bspdata::Status::Missing), scenes = 0;
    std::string detail;
    uint64_t vdcPlans = 0, scenesServed = 0, opens = 0;
};

namespace dt64 {
// payload too big for half the answer ring -> a header-only answer with DT_TOOBIG (the tick stays good)
inline LgRec* ReserveAnswer(RingW& out, uint16_t op, uint32_t tick, uint32_t bytes) {
    if (bytes > out.bytes / 2) return nullptr;
    return out.Reserve(op, bytes, tick, 1);
}
inline void VdcPlan(void*, const LgRec* r, RingW& out) {
    Legacy32_VdcRes res{};
    vdr::PlanResult pr;
    const uint32_t pay = r->size - uint32_t(sizeof(LgRec));
    const auto* q = Payload<Legacy32_VdcReq>(r);
    if (pay < sizeof(Legacy32_VdcReq) || q->rowLen > pay - sizeof(Legacy32_VdcReq)) {
        res.status = DT_BADREQ;
        pr.why = "bad request";
    } else {
        res.seq = q->seq;
        res.id = q->id;
        b10vdr::g_x87Pc24 = q->pc53 == 0;   // thread_local: the device thread is PC24, the game's workers PC53
        pr = vdr::BuildPlan(reinterpret_cast<const uint8_t*>(q + 1), q->rowLen, q->id, q->retain != 0);
        b10vdr::g_x87Pc24 = true;
    }
    res.verdict = uint8_t(pr.verdict);
    res.typeIndex = pr.typeIndex;
    res.planLen = uint32_t(pr.plan.size());
    res.whyLen = uint32_t(pr.why.size());
    LgRec* a = ReserveAnswer(out, OP_DT_VDC_PLAN_RES, r->tick, uint32_t(sizeof res) + res.planLen + res.whyLen);
    if (!a) {
        res.status = DT_TOOBIG;
        res.planLen = res.whyLen = 0;
        a = out.Reserve(OP_DT_VDC_PLAN_RES, sizeof res, r->tick, 1);
        if (!a) return;   // ring full: the tick ends with an error flag (Worker::Finish)
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(a + 1);
    std::memcpy(p, &res, sizeof res);
    if (res.planLen) std::memcpy(p + sizeof res, pr.plan.data(), res.planLen);
    if (res.whyLen) std::memcpy(p + sizeof res + res.planLen, pr.why.data(), res.whyLen);
}
inline void MsnOpen(void* ctx, const LgRec* r, RingW& out) {
    auto& m = *static_cast<Dt64Module*>(ctx);
    Legacy32_MsnOpenRes res{};
    const uint32_t pay = r->size - uint32_t(sizeof(LgRec));
    const auto* q = Payload<Legacy32_MsnOpen>(r);
    std::vector<uint8_t> slice;
    std::string detail;
    if (pay < sizeof *q || uint64_t(q->pathLen) + q->dirLen > pay - sizeof *q) {
        res.status = uint32_t(bspdata::Status::BadHeader);
        detail = "bad request";
    } else {
        res.seq = q->seq;
        const char* s = reinterpret_cast<const char*>(q + 1);
        const std::string path(s, q->pathLen), dir(s + q->pathLen, q->dirLen);
        if (!m.msn || path != m.path || dir != m.dir || q->verify != m.verify) {
            const auto t0 = std::chrono::steady_clock::now();
            m.msn = std::make_unique<bspdata::MissionData>();
            m.path = path; m.dir = dir; m.verify = q->verify;
            bspdata::SourceReader rd = bspdata::DiskReader(dir);
            m.status = uint32_t(m.msn->Open(path, q->verify ? &rd : nullptr));
            m.detail = m.msn->Detail();
            m.scenes = 0;
            if (m.status == uint32_t(bspdata::Status::Ok)) m.msn->Scenes(&m.scenes);
            else m.msn.reset();
            ++m.opens;
            res.openMs = uint32_t(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count()) + 1;
        }
        res.status = m.status;
        res.scenes = m.scenes;
        detail = m.detail;
        if (m.msn && !BuildSlice(*m.msn, nullptr, &slice)) { res.status = uint32_t(bspdata::Status::Corrupt); detail = "slice"; slice.clear(); }
    }
    res.detailLen = uint32_t(detail.size());
    res.sliceLen = uint32_t(slice.size());
    LgRec* a = ReserveAnswer(out, OP_MSN_OPEN_RES, r->tick, uint32_t(sizeof res) + res.detailLen + res.sliceLen);
    if (!a) {
        res.status = uint32_t(bspdata::Status::Corrupt);
        res.detailLen = res.sliceLen = 0;
        a = out.Reserve(OP_MSN_OPEN_RES, sizeof res, r->tick, 1);
        if (!a) return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(a + 1);
    std::memcpy(p, &res, sizeof res);
    if (res.detailLen) std::memcpy(p + sizeof res, detail.data(), res.detailLen);
    if (res.sliceLen) std::memcpy(p + sizeof res + res.detailLen, slice.data(), res.sliceLen);
}
inline void MsnScene(void* ctx, const LgRec* r, RingW& out) {
    auto& m = *static_cast<Dt64Module*>(ctx);
    Legacy32_MsnSceneRes res{};
    std::vector<uint8_t> slice;
    const auto* q = Payload<Legacy32_MsnScene>(r);
    if (r->size - uint32_t(sizeof(LgRec)) < sizeof *q) res.status = DT_BADREQ;
    else {
        res.seq = q->seq;
        if (!m.msn) res.status = DT_NODATA;
        else if (const bspdata::SceneRec* s = m.msn->FindSceneHash(q->hash, q->size)) {
            res.status = BuildSlice(*m.msn, s, &slice) ? DT_OK : DT_ERROR;
            if (res.status != DT_OK) slice.clear();
            ++m.scenesServed;
        } else res.status = DT_NOSCENE;
    }
    res.sliceLen = uint32_t(slice.size());
    LgRec* a = ReserveAnswer(out, OP_MSN_SCENE_RES, r->tick, uint32_t(sizeof res) + res.sliceLen);
    if (!a) {
        res.status = DT_TOOBIG;
        res.sliceLen = 0;
        a = out.Reserve(OP_MSN_SCENE_RES, sizeof res, r->tick, 1);
        if (!a) return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(a + 1);
    std::memcpy(p, &res, sizeof res);
    if (res.sliceLen) std::memcpy(p + sizeof res, slice.data(), res.sliceLen);
}
}  // namespace dt64

// The opened mission file survives OP_RESET on purpose (it is a pure function of path / dir / verify; the adapter
// re-sends OPEN after a new epoch anyway and gets the cached answer).
inline void RegisterDt64(Worker& w, Dt64Module& m) {
#ifndef LG_DT64_NO_VDC   // logic-64 09/12: the real worker plans B10 with lg_vdc64.h (OP_VDC_REQ 0x364); B13 only here
    w.RegisterOp(OP_DT_VDC_PLAN, &dt64::VdcPlan, &m);
#endif
    w.RegisterOp(OP_MSN_OPEN, &dt64::MsnOpen, &m);
    w.RegisterOp(OP_MSN_SCENE, &dt64::MsnScene, &m);
}
#endif  // LG_DT64_WORKER

}  // namespace lg
