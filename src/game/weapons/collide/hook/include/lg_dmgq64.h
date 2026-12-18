// lg_dmgq64.h - LOGIC64 module DMGQ64 (collide-cpp B6, 09/12/2026, CHUA THU trong game / NOT YET TESTED in game).
// The damage maths of the unit hit handler 0x8777D0 (hull 0x470510, parts 0x4705C0 + best part) runs in the 64-bit worker
// bsp_logic64.exe. The exe calls of the handler (unit vt[5Ch], [unit+354h]->vt[24h], ProductForUnit 0x8E6430, shot vt[58h] /
// vt[108h], AddDamage vt[1ACh]) stay in the 32-bit DLL (hook\dmgq.cpp, [dmgq] replace=1 + [dmgq64] enabled=1), in the exe's order.
//
// Once per drain of the hit queue (0x926700, one per game tick): the adapter walks the queued hits whose entity handler
// vt[ECh] is 0x8777D0, gathers each one's inputs (same getters as the handler), posts ONE OP_DMGQ_PLAN and keeps the
// OP_DMGQ_RES answers. At each real handler call it gathers the inputs again in the exe's order (authoritative) and takes the
// worker's answer only if every input has exactly the planned bits (the answer is a pure function of them). Otherwise (hit
// pushed during the drain, parent-chain call, inputs changed by an earlier AddDamage) that pass goes in a one-item plan
// (sync round trip). Worker down / busy / timeout -> the local C++ core (same bits), counted as fallback.
//
// Ops (block 0x370..0x37F, coordinator 09/12):
//   OP_DMGQ_PLAN 0x370  adapter -> worker, count = 1. Payload: DmgqPlanHdr, DmgqItem[nItems], DmgqPart[nParts].
//   OP_DMGQ_RES  0x371  worker -> adapter, count = 1. Payload: DmgqResHdr, DmgqRes[nItems] (same order as the items).
// Rules (lg_ipc.h, MIGRATE_MAP 11): fixed-width types only, no pointers / size_t / bool; game addresses are opaque uint32
// keys, never dereferenced by the worker; same sizes in x86 and x64 (static_assert). The maths is dmg_core.cpp in both
// builds (SSE scalar float, no contraction): tools\dmgq64_test.cpp checks x86 == x64 bit for bit.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace lg {

enum : uint16_t { OP_DMGQ_PLAN = 0x370, OP_DMGQ_RES = 0x371 };
constexpr uint32_t kDmgqPlanMagic = 0x31505144u;   // 'DQP1'
constexpr uint32_t kDmgqResMagic = 0x31525144u;    // 'DQR1'
enum : uint32_t { DQI_HULL = 1, DQI_PARTS = 2 };    // DmgqItem::flags: which pass(es) to compute
enum : uint32_t { DQR_HULL = 1, DQR_PARTS = 2 };    // DmgqRes::flags: computed

#pragma pack(push, 4)
struct DmgqPlanHdr {       // 16 B
    uint32_t magic, seq, nItems, nParts;
};
struct DmgqItem {          // 48 B
    uint32_t key;          // rec address (opaque)
    uint32_t flags;        // DQI_*
    float hull_base;       // rec+14h
    float hull_scaled;     // armour * ProductForUnit(2) of the hull pass
    float hull_ws;         // shot vt[58h]() of the hull pass (1.0 without shot)
    float hull_om;         // ProductForUnit(1, owner) of the hull pass (1.0 when off / no owner)
    float part_base;       // rec+28h
    float radius;          // rec+24h
    uint32_t ignore_falloff;   // rec+2Ch (byte)
    float minf;            // [D7A244h], start value of best
    uint32_t partFirst, nParts;
};
struct DmgqPart {          // 32 B, one per PartHit of the record (part == -1: skipped, no getter asked)
    int32_t kind, part;
    float distance;
    float scaled, ws, om;  // getters asked for this part (0 when part == -1)
    uint32_t _pad[2];
};
struct DmgqResHdr {        // 16 B
    uint32_t magic, seq, nItems, bad;
};
struct DmgqRes {           // 16 B
    float hull;            // 0x470510 value (applied by the adapter when > 0)
    float best;            // best part value ([D7A244h] when none)
    int32_t idx;           // best part index, -1 = none
    uint32_t flags;        // DQR_*
};
#pragma pack(pop)
static_assert(sizeof(DmgqPlanHdr) == 16 && sizeof(DmgqItem) == 48 && sizeof(DmgqPart) == 32, "lg_dmgq64 records");
static_assert(sizeof(DmgqResHdr) == 16 && sizeof(DmgqRes) == 16 && offsetof(DmgqItem, partFirst) == 40, "lg_dmgq64 records");

struct DmgqPlanView {
    const DmgqPlanHdr* h;
    const DmgqItem* items;
    const DmgqPart* parts;
};
inline bool DmgqPlanParse(const uint8_t* p, uint64_t bytes, DmgqPlanView& v) {
    if (bytes < sizeof(DmgqPlanHdr)) return false;
    v.h = reinterpret_cast<const DmgqPlanHdr*>(p);
    if (v.h->magic != kDmgqPlanMagic || v.h->nItems > (1u << 20) || v.h->nParts > (1u << 22)) return false;
    if (bytes < sizeof(DmgqPlanHdr) + uint64_t(v.h->nItems) * sizeof(DmgqItem) + uint64_t(v.h->nParts) * sizeof(DmgqPart)) return false;
    v.items = reinterpret_cast<const DmgqItem*>(v.h + 1);
    v.parts = reinterpret_cast<const DmgqPart*>(v.items + v.h->nItems);
    for (uint32_t i = 0; i < v.h->nItems; ++i)
        if (uint64_t(v.items[i].partFirst) + v.items[i].nParts > v.h->nParts) return false;
    return true;
}

}  // namespace lg

// ---- the maths, both builds (needs dmg_core.h's dmg::hull_damage / part_damage linked in: dmgq.cpp includes dmg_core.cpp,
// the worker gets it from LG_DMGQ64_WORKER below)
#include "../damage/dmg_core.h"
namespace lg {
inline DmgqRes DmgqCompute(const DmgqItem& it, const DmgqPart* parts) {
    DmgqRes o{0.0f, it.minf, -1, 0};
    Legacy32_HitRecord r{};
    r.hull_base = it.hull_base; r.part_base = it.part_base; r.radius = it.radius; r.ignore_falloff = uint8_t(it.ignore_falloff);
    if (it.flags & DQI_HULL) {
        dmg::HitContext c; c.weapon_scale = it.hull_ws; c.owner_mod_dmg = it.hull_om;
        o.hull = dmg::hull_damage(r, it.hull_scaled, c);
        o.flags |= DQR_HULL;
    }
    if (it.flags & DQI_PARTS) {
        float best = it.minf;
        int32_t idx = -1;
        for (uint32_t i = 0; i < it.nParts; ++i) {
            const DmgqPart& p = parts[it.partFirst + i];
            if (p.part == -1) continue;
            Legacy32_PartHit e{}; e.kind = p.kind; e.part = p.part; e.distance = p.distance;
            dmg::HitContext c; c.weapon_scale = p.ws; c.owner_mod_dmg = p.om;
            const float v = dmg::part_damage(r, e, p.scaled, c);
            if (v > best) { best = v; idx = int32_t(i); }
        }
        o.best = best; o.idx = idx;
        o.flags |= DQR_PARTS;
    }
    return o;
}
}  // namespace lg

// ---- worker side (x64): op registration. Define LG_DMGQ64_WORKER in exactly one TU of the worker (bsp_logic64.cpp).
#ifdef LG_DMGQ64_WORKER
#define DMG_NO_CAPI
#include "../damage/dmg_core.cpp"
#include "lg_worker.h"
namespace lg {
struct DmgqModule {
    uint64_t plans = 0, items = 0, bad = 0;
};
inline void RegisterDmgq(Worker& w, DmgqModule& m) {
    w.RegisterOp(OP_DMGQ_PLAN, [](void* p, const LgRec* r, RingW& out) {
        auto& m = *static_cast<DmgqModule*>(p);
        DmgqPlanView v{};
        const bool ok = r->count == 1 && DmgqPlanParse(reinterpret_cast<const uint8_t*>(r + 1), r->size - sizeof(LgRec), v);
        const uint32_t n = ok ? v.h->nItems : 0;
        LgRec* res = out.Reserve(OP_DMGQ_RES, uint32_t(sizeof(DmgqResHdr) + uint64_t(n) * sizeof(DmgqRes)), r->tick, 1);
        if (!res) return;   // ring full: the tick ends failed, the adapter computes locally
        auto* rh = Payload<DmgqResHdr>(res);
        *rh = DmgqResHdr{kDmgqResMagic, ok ? v.h->seq : 0u, n, ok ? 0u : 1u};
        if (!ok) { ++m.bad; return; }
        DmgqRes* rs = reinterpret_cast<DmgqRes*>(rh + 1);
        for (uint32_t i = 0; i < n; ++i) rs[i] = DmgqCompute(v.items[i], v.parts);
        ++m.plans;
        m.items += n;
    }, &m);
}
}  // namespace lg
#endif
