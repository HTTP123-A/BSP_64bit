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
// The worker module (LG_DT64_WORKER, RegisterDt64) was never built in the one exe: removed 23.12 (tidy2); git history keeps it. It needed vdr_core.h and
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

// ------------------------------------------------------------------ slice (.bspd with one scene or none), both sides
namespace dt64 {
// An answer payload is the record size - 16: the ring rounds records up to 8 bytes, so up to 7 padding bytes follow.
inline bool FitsPadded(uint64_t used, size_t got) { return used <= got && got - used < kAlign; }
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

}  // namespace lg
