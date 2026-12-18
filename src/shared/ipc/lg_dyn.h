// lg_dyn.h - LOGIC64 module 2: Dyn collision / contact (collide-cpp B7) as worker ops 0x220..0x23F.
// Records in: MOD\migrate\collide\include\dyn_cap.h (Legacy32_DynCap*, pack 4, "key" = old 32-bit address, never
// dereferenced). This header (luong G) owns only the routing: record parsing + size checks, then calls the DynOps*
// functions implemented in win\lg_dyn_ops.cpp (owned by collide-cpp, links dync from MOD\migrate\collide\src).
//
// Ops (lg_ipc.h):
//   OP_DYN_LIB      count chunks, each {Legacy32_DynCapChunk{type, bytes}, bytes} exactly as in dyncap.bin (no padding);
//                   type DC_HULL / DC_TERRAIN. flags bit0 = drop the whole library first. Library lives until OP_RESET
//                   (worker start / fault / lost tick): the adapter re-sends it when Client::epoch changes.
//   OP_DYN_STEP_IN  count = 1. Payload = one DC_FRAME body: World, Body[n_body], Shape[n_shape], Manifold[n_manifold].
//   OP_DYN_STEP_OUT (worker) count = 1. Payload = World (phase 2, n_* of the answer) + Manifold[n_manifold] +
//                   DynVel[n_body] (bodies in the order of STEP_IN).
//   OP_DYN_STATS    adapter: no payload; worker answers OP_DYN_STATS count = 1, one DynStatsRec (totals since OP_RESET).
// A malformed record (sizes / counts not matching) is dropped and counted in DynStatsRec::bad.
#pragma once
#include <cstdint>
#include <cstring>
#include "dyn_cap.h"     // MOD\migrate\collide\include (owned by collide-cpp)
#include "lg_worker.h"

namespace lg {

#pragma pack(push, 4)
struct DynVel { uint32_t key; float v[3], w[3]; };                       // 28 B: body velocity after solve
static_assert(offsetof(DynVel, key) == 0, "DynVel.key");
static_assert(offsetof(DynVel, v) == 4, "DynVel.v");
static_assert(offsetof(DynVel, w) == 16, "DynVel.w");
struct DynStatsRec {                                                      // 64 B
    uint32_t steps, bad, libItems, bodies, pairs, shapeTests, hits, pointsNew, pointsKept, pointsDropped, unsupported, rows;
    float usUpdate, usBroad, usNarrow, usSolve;
};
static_assert(offsetof(DynStatsRec, steps) == 0, "DynStatsRec.steps");
static_assert(offsetof(DynStatsRec, bad) == 4, "DynStatsRec.bad");
static_assert(offsetof(DynStatsRec, libItems) == 8, "DynStatsRec.libItems");
static_assert(offsetof(DynStatsRec, bodies) == 12, "DynStatsRec.bodies");
static_assert(offsetof(DynStatsRec, pairs) == 16, "DynStatsRec.pairs");
static_assert(offsetof(DynStatsRec, shapeTests) == 20, "DynStatsRec.shapeTests");
static_assert(offsetof(DynStatsRec, hits) == 24, "DynStatsRec.hits");
static_assert(offsetof(DynStatsRec, pointsNew) == 28, "DynStatsRec.pointsNew");
static_assert(offsetof(DynStatsRec, pointsKept) == 32, "DynStatsRec.pointsKept");
static_assert(offsetof(DynStatsRec, pointsDropped) == 36, "DynStatsRec.pointsDropped");
static_assert(offsetof(DynStatsRec, unsupported) == 40, "DynStatsRec.unsupported");
static_assert(offsetof(DynStatsRec, rows) == 44, "DynStatsRec.rows");
static_assert(offsetof(DynStatsRec, usUpdate) == 48, "DynStatsRec.usUpdate");
static_assert(offsetof(DynStatsRec, usBroad) == 52, "DynStatsRec.usBroad");
static_assert(offsetof(DynStatsRec, usNarrow) == 56, "DynStatsRec.usNarrow");
static_assert(offsetof(DynStatsRec, usSolve) == 60, "DynStatsRec.usSolve");
#pragma pack(pop)
static_assert(sizeof(DynVel) == 28 && sizeof(DynStatsRec) == 64, "lg_dyn records");

struct DynStepView {     // pointers into the request ring, valid only during DynOpsStep
    const Legacy32_DynCapWorld* w;
    const Legacy32_DynCapBody* body;
    const Legacy32_DynCapShape* shape;
    const Legacy32_DynCapManifold* man;
};

// ---- implemented in win\lg_dyn_ops.cpp (collide-cpp)
struct DynOps;
DynOps* DynOpsCreate();
void DynOpsReset(DynOps*);                                                // OP_RESET: forget library + all state
void DynOpsClearLib(DynOps*);
bool DynOpsLib(DynOps*, uint32_t type, const uint8_t* data, uint32_t bytes);   // one DC_HULL / DC_TERRAIN chunk body
// One substep: write the answer with out.Reserve(OP_DYN_STEP_OUT, ...) (nullptr = ring full: just return).
void DynOpsStep(DynOps*, const DynStepView& in, RingW& out, uint32_t tick);
void DynOpsStats(DynOps*, DynStatsRec& s);                                // fill everything except bad / libItems

struct DynModule {
    DynOps* ops = nullptr;
    uint32_t bad = 0, libItems = 0;
};

inline void RegisterDyn(Worker& w, DynModule& m) {
    if (!m.ops) m.ops = DynOpsCreate();
    w.OnReset([](void* p) { auto& m = *static_cast<DynModule*>(p); DynOpsReset(m.ops); m.bad = 0; m.libItems = 0; }, &m);
    w.RegisterOp(OP_DYN_LIB, [](void* p, const LgRec* r, RingW&) {
        auto& m = *static_cast<DynModule*>(p);
        if (r->flags & 1) { DynOpsClearLib(m.ops); m.libItems = 0; }
        const uint8_t* q = reinterpret_cast<const uint8_t*>(r + 1);
        uint32_t left = r->size - uint32_t(sizeof(LgRec));
        for (uint32_t i = 0; i < r->count; ++i) {
            Legacy32_DynCapChunk c;
            if (left < sizeof c) { ++m.bad; return; }
            std::memcpy(&c, q, sizeof c); q += sizeof c; left -= sizeof c;
            if (c.bytes > left || (c.type != DC_HULL && c.type != DC_TERRAIN)) { ++m.bad; return; }
            if (DynOpsLib(m.ops, c.type, q, c.bytes)) ++m.libItems; else ++m.bad;
            q += c.bytes; left -= c.bytes;
        }
    }, &m);
    w.RegisterOp(OP_DYN_STEP_IN, [](void* p, const LgRec* r, RingW& out) {
        auto& m = *static_cast<DynModule*>(p);
        const uint64_t have = r->size - sizeof(LgRec);
        if (r->count != 1 || have < sizeof(Legacy32_DynCapWorld)) { ++m.bad; return; }
        const auto* w = Payload<Legacy32_DynCapWorld>(r);
        const uint64_t need = sizeof *w + uint64_t(w->n_body) * sizeof(Legacy32_DynCapBody) +
                              uint64_t(w->n_shape) * sizeof(Legacy32_DynCapShape) + uint64_t(w->n_manifold) * sizeof(Legacy32_DynCapManifold);
        if (need > have) { ++m.bad; return; }
        DynStepView v;
        v.w = w;
        v.body = reinterpret_cast<const Legacy32_DynCapBody*>(w + 1);
        v.shape = reinterpret_cast<const Legacy32_DynCapShape*>(v.body + w->n_body);
        v.man = reinterpret_cast<const Legacy32_DynCapManifold*>(v.shape + w->n_shape);
        DynOpsStep(m.ops, v, out, r->tick);
    }, &m);
    w.RegisterOp(OP_DYN_STATS, [](void* p, const LgRec* r, RingW& out) {
        auto& m = *static_cast<DynModule*>(p);
        LgRec* res = out.Reserve(OP_DYN_STATS, sizeof(DynStatsRec), r->tick, 1);
        if (!res) return;
        DynStatsRec s{};
        DynOpsStats(m.ops, s);
        s.bad = m.bad; s.libItems = m.libItems;
        std::memcpy(Payload<DynStatsRec>(res), &s, sizeof s);
    }, &m);
}

}  // namespace lg
