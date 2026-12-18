// lg_sensor.h - LOGIC64 module B14 SENSOR64 (claude2 b14_sensor_bit64, 09/12/2026, CHUA THU trong game / NOT YET TESTED in game).
// The sensor rule 0x8048A0 BSP_Recon_EvaluateSensors of a whole recon rebuild 0x8073C0 (one side) is answered by the 64-bit
// worker in ONE round trip: the 32-bit adapter (adapter32\sensorshadow.cpp, [sensor] replace=1 replace64=1) walks the 194
// sensor passes 0x806840 of that rebuild at the start of the first pass, gathers every (observer, target) call in the
// exe's order with its callee answers, posts one OP_SENSOR_PLAN record, waits for OP_SENSOR_RES, and then answers each
// 0x8048A0 call of the real passes from it after re-reading and comparing every memory input and (recheck_calls=1,
// default) asking the exe's callees again in the exe's order (else: local C++ core). SensorRes flags >> 8 = number of arc
// tests (observer vt[50h] + atan2) the replay of that call reached, so the adapter makes exactly the exe's callee calls.
//
// Why a plan and not just the calls: 0x806840 changes an input of later calls while it runs. After each target it calls
// 0x805AF0 BSP_Recon_AccumulateDetection (slot += best, clamp [0, [0xD7A24C] = 1.0]) or 0x805BE0 BSP_Recon_ResetDetection
// (slot = 0) on the slot tgt + side*34h + 1E8h, and +0Ch of that slot (tgt + 1F4h + 34h*side) is the tgtSlot input of
// 0x8048A0 (0x804B45). A target in several of the 194 lists sees the slot of its earlier passes. The worker replays that
// accumulation (x87 fadd at the thread's precision + the SSE clamp of 0x805B20) and returns, for each call, the slot value
// it assumed (SensorRes::slotIn); the adapter uses the answer only if the slot in memory has exactly those bits.
//
// Ops (block 0x2D0..0x2DF, proposed for B14; 0x2C0..0x2CF left for B9 anim):
//   OP_SENSOR_PLAN 0x2D0  adapter -> worker, count = 1. Payload: SensorPlanHdr, SensorSlot[nSlots], SensorGroup[nGroups],
//                         SensorItem[nItems], Legacy32_SensorEntry[nEntries] (entry pool, deduplicated per list).
//   OP_SENSOR_RES  0x2D1  worker -> adapter, count = 1. Payload: SensorResHdr, SensorRes[nItems] (same order as the items).
// Rules (lg_ipc.h, MIGRATE_MAP 11): fixed-width types only, no pointers / size_t / bool; every 32-bit game address is an
// opaque uint32 key, never dereferenced by the worker; same sizes in x86 and x64 (static_assert below).
// x87: SensorPlanHdr::pc = precision of the game thread that runs the rebuild (fnstcw at the first pass): 24 -> the PC24
// path of the DLL (bsr_plain_exact ? bsr_evaluate_ex : bsr_evaluate_x87(.., 24)), 53 -> bsr_evaluate_pc53. Same choice as
// the DLL's local replace path (sensorshadow.cpp Compute), so both builds give the same bits (test\sensor64_test.cpp).
#pragma once
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "bsp_sensor.h"      // MOD\migrate\sensor\include: BsrIn, BsrEntry, bsr_evaluate_* (sensor_eval.cpp)

// LG_SENSOR_MUT (offline test builds only, build.ps1 -Mutants): 1 slot not carried, 2 no clamp, 3 PC53 -> float core,
// 4 best >= instead of >, 5 no reset when nothing found, 6 stale out taken as known 0. 0 (default) = the real replay.
#ifndef LG_SENSOR_MUT
#define LG_SENSOR_MUT 0
#endif

namespace lg {

enum : uint16_t { OP_SENSOR_PLAN = 0x2D0, OP_SENSOR_RES = 0x2D1 };
constexpr uint32_t kSensorPlanMagic = 0x31504E53;   // 'SNP1'
constexpr uint32_t kSensorResMagic = 0x31524E53;    // 'SNR1'
constexpr uint32_t kSensorMaxItems = 1u << 20, kSensorMaxEntries = 1u << 20, kSensorMaxSlots = 1u << 20;

#pragma pack(push, 1)
// exe record, 1Ch bytes: list [[obs+538h]+B4h] + 8 + (catObs*8 + catTgt)*0Ch = {begin, count, cap}; 0x804A82..0x804A95
struct Legacy32_SensorEntry {
    float dist;          // +00  not read by 0x8048A0
    float rangeSq;       // +04  0x804AB0 fld [esi+4]
    float rangeFactor;   // +08  0x804B32 fld [esi+8]
    float cap;           // +0C  0x804B5A fld [esi+0Ch]
    int32_t kindBit;     // +10  0x804AC1 mov ecx, [esi+10h] ; shl eax, cl
    float halfArc;       // +14  0x804B18 fld [esi+14h]
    uint8_t hasArc;      // +18  0x804AD7 cmp byte [esi+18h], 0
    uint8_t pad[3];      // +19
};
static_assert(offsetof(Legacy32_SensorEntry, dist) == 0, "Legacy32_SensorEntry.dist");
static_assert(offsetof(Legacy32_SensorEntry, pad) == 25, "Legacy32_SensorEntry.pad");
#pragma pack(pop)
static_assert(sizeof(Legacy32_SensorEntry) == 0x1C, "Legacy32_SensorEntry");
static_assert(offsetof(Legacy32_SensorEntry, rangeSq) == 0x04 && offsetof(Legacy32_SensorEntry, rangeFactor) == 0x08 &&
              offsetof(Legacy32_SensorEntry, cap) == 0x0C && offsetof(Legacy32_SensorEntry, kindBit) == 0x10 &&
              offsetof(Legacy32_SensorEntry, halfArc) == 0x14 && offsetof(Legacy32_SensorEntry, hasArc) == 0x18, "Legacy32_SensorEntry");
static_assert(sizeof(BsrEntry) == sizeof(Legacy32_SensorEntry) && offsetof(BsrEntry, hasArc) == 0x18, "BsrEntry = exe record");
// BsrIn (bsp_sensor.h, pack 4, fixed-width members only) travels inside SensorItem
static_assert(sizeof(BsrIn) == 56 && offsetof(BsrIn, tgtSig) == 8 && offsetof(BsrIn, tgtSlot) == 44 && offsetof(BsrIn, scale) == 52, "BsrIn");

#pragma pack(push, 4)
struct SensorPlanHdr {          // 48 B
    uint32_t magic;             // kSensorPlanMagic
    uint32_t seq;               // adapter's plan number (echoed)
    uint32_t pc;                // 24 / 53: x87 precision control of the game thread
    uint32_t passKey;           // 32-bit `this` of 0x8073C0 / 0x806840 (id only)
    uint32_t nSlots, nGroups, nItems, nEntries;
    float clampMax;             // [0xD7A24C] (0x805B2D)
    uint32_t side;              // [this+28h]: the slot side 0x806840 accumulates
    uint32_t mirrorFrame;       // C1 readers: worker frame number of the world mirror written for this plan
    uint32_t _pad;
};
static_assert(offsetof(SensorPlanHdr, magic) == 0, "SensorPlanHdr.magic");
static_assert(offsetof(SensorPlanHdr, seq) == 4, "SensorPlanHdr.seq");
static_assert(offsetof(SensorPlanHdr, pc) == 8, "SensorPlanHdr.pc");
static_assert(offsetof(SensorPlanHdr, passKey) == 12, "SensorPlanHdr.passKey");
static_assert(offsetof(SensorPlanHdr, nSlots) == 16, "SensorPlanHdr.nSlots");
static_assert(offsetof(SensorPlanHdr, nGroups) == 20, "SensorPlanHdr.nGroups");
static_assert(offsetof(SensorPlanHdr, nItems) == 24, "SensorPlanHdr.nItems");
static_assert(offsetof(SensorPlanHdr, nEntries) == 28, "SensorPlanHdr.nEntries");
static_assert(offsetof(SensorPlanHdr, clampMax) == 32, "SensorPlanHdr.clampMax");
static_assert(offsetof(SensorPlanHdr, side) == 36, "SensorPlanHdr.side");
static_assert(offsetof(SensorPlanHdr, mirrorFrame) == 40 && offsetof(SensorPlanHdr, _pad) == 44, "SensorPlanHdr.mirrorFrame");
struct SensorSlot {             // 16 B: one detection slot (target, side) at the first pass
    uint32_t tgtKey;            // target address (id)
    uint32_t side;
    float value;                // [tgt + 1F4h + 34h*side]
    uint32_t _pad;
};
static_assert(offsetof(SensorSlot, tgtKey) == 0, "SensorSlot.tgtKey");
static_assert(offsetof(SensorSlot, side) == 4, "SensorSlot.side");
static_assert(offsetof(SensorSlot, value) == 8, "SensorSlot.value");
static_assert(offsetof(SensorSlot, _pad) == 12, "SensorSlot._pad");
enum : uint32_t { SG_PASS_START = 1 };   // first group of a 0x806840 call: the out local [esp+14h] of 0x806840 is unknown
struct SensorGroup {            // 16 B: one target of one pass = the inner observer loop 0x8068B7..0x806915
    uint32_t firstItem, nItems;
    uint32_t accSlot;           // slot index 0x805AF0 / 0x805BE0 work on after the loop (tgt, [this+28h])
    uint32_t flags;             // SG_*
};
static_assert(offsetof(SensorGroup, firstItem) == 0, "SensorGroup.firstItem");
static_assert(offsetof(SensorGroup, nItems) == 4, "SensorGroup.nItems");
static_assert(offsetof(SensorGroup, accSlot) == 8, "SensorGroup.accSlot");
static_assert(offsetof(SensorGroup, flags) == 12, "SensorGroup.flags");
enum : uint32_t {
    SI_TABLE = 1,               // [[obs+538h]+B4h] != 0: the rule runs (else AL = 0, *out not written: 0x8048C1)
    SI_LOCAL = 2,               // the adapter could not gather this call safely: the call runs in the DLL (no answer)
    SI_ARC = 4,                 // an entry of the list has an arc: heading / bearing are valid
    // C1 readers: in.tx / tz / ox / oz and bearing of a SI_TABLE item are never sent (0): the worker takes them from the world mirror
    SI_NOPOS_SHIFT = 8,         // worker only: flags >> 8 = why the mirror had no position for the item (SN_*), 0 = it had
};
struct SensorItem {             // 88 B: one 0x8048A0 call in the exe's order
    uint32_t obsKey, tgtKey;    // ids
    uint32_t slot;              // index of the slot read as tgtSlot (tgt, [obs+54h])
    uint32_t entryFirst, nEntries;
    uint32_t flags;             // SI_*
    BsrIn in;                   // in.tgtSlot is ignored: the worker puts the slot value it carries
    float heading;              // observer vt[50h]() (0x804AE4), called once per call by the adapter
    float bearing;              // CRT atan2(dx, dz) 0xBF701A on the game thread, dx = tx - ox, dz = tz - oz as float
};
static_assert(offsetof(SensorItem, obsKey) == 0, "SensorItem.obsKey");
static_assert(offsetof(SensorItem, tgtKey) == 4, "SensorItem.tgtKey");
static_assert(offsetof(SensorItem, slot) == 8, "SensorItem.slot");
static_assert(offsetof(SensorItem, entryFirst) == 12, "SensorItem.entryFirst");
static_assert(offsetof(SensorItem, nEntries) == 16, "SensorItem.nEntries");
static_assert(offsetof(SensorItem, flags) == 20, "SensorItem.flags");
static_assert(offsetof(SensorItem, heading) == 80, "SensorItem.heading");
struct SensorResHdr {           // 16 B
    uint32_t magic;             // kSensorResMagic
    uint32_t seq;               // = SensorPlanHdr::seq
    uint32_t nItems;
    uint32_t bad;               // 1 = plan rejected (sizes); every SensorRes is then 0
};
static_assert(offsetof(SensorResHdr, magic) == 0, "SensorResHdr.magic");
static_assert(offsetof(SensorResHdr, seq) == 4, "SensorResHdr.seq");
static_assert(offsetof(SensorResHdr, nItems) == 8, "SensorResHdr.nItems");
static_assert(offsetof(SensorResHdr, bad) == 12, "SensorResHdr.bad");
enum : uint32_t {
    SR_OK = 1,                  // found / best / slotIn are the answer for the inputs of the item and slotIn
    SR_NOSLOT = 2,              // no answer: the slot value is unknown here (an earlier call of that target was not answered)
    SR_NOPOS = 8,               // no answer: the mirror has no positions for the item; SensorRes::found = SN_* (the call runs in the DLL)
    SR_ARGS = 4,                // no answer: the core asked atan2 for other arguments than the adapter's (NaN dx / dz)
};
// C1 readers: why the mirror could not give an item its positions (SensorRes::found of an SR_NOPOS answer)
enum : uint32_t { SN_NO_MIRROR = 1, SN_LATE = 2, SN_TGT_MISSING = 3, SN_OBS_MISSING = 4, SN_TGT_STALE = 5, SN_OBS_STALE = 6, SN_ATAN = 7, SN_COUNT = 8 };
constexpr uint32_t kSensorMirrorMagic = 0x314D4E53u;   // 'SNM1'
constexpr uint32_t kSensorMissKeys = 8;
struct SensorMirrorSum {        // 84 B, after the SensorRes[]
    uint32_t magic;
    uint32_t items;             // SI_TABLE items
    uint32_t noPos;             // items without mirror positions (reasons below)
    uint32_t why[SN_COUNT];
    uint32_t waitedUs;          // wait for the mirror frame
    uint32_t lookupNs;
    uint32_t missKey[kSensorMissKeys];   // first distinct units without a row in the mirror (exe addresses, 0 = none): the DLL logs their class
};
static_assert(sizeof(SensorMirrorSum) == 84 && offsetof(SensorMirrorSum, missKey) == 52 && offsetof(SensorMirrorSum, why) == 12, "SensorMirrorSum");
constexpr uint32_t kSensorArcShift = 8;   // SensorRes::flags >> 8 = arc tests done (observer vt[50h] + atan2 pairs the exe calls)
struct SensorRes {              // 16 B
    uint32_t found;             // AL
    float best;                 // *out (table path)
    float slotIn;               // tgtSlot assumed (bits compared by the adapter)
    uint32_t flags;             // SR_* | arc tests << kSensorArcShift
};
static_assert(offsetof(SensorRes, found) == 0, "SensorRes.found");
static_assert(offsetof(SensorRes, best) == 4, "SensorRes.best");
static_assert(offsetof(SensorRes, slotIn) == 8, "SensorRes.slotIn");
static_assert(offsetof(SensorRes, flags) == 12, "SensorRes.flags");
#pragma pack(pop)
static_assert(sizeof(SensorPlanHdr) == 48 && sizeof(SensorSlot) == 16 && sizeof(SensorGroup) == 16, "lg_sensor records");
static_assert(sizeof(SensorItem) == 88 && offsetof(SensorItem, in) == 24 && offsetof(SensorItem, bearing) == 84, "lg_sensor records");
static_assert(sizeof(SensorResHdr) == 16 && sizeof(SensorRes) == 16, "lg_sensor records");

// ---- x87 helpers (force-inlined: an x86 MSVC call returning float/double through ST(0) would round on the x87, lg_math.h)
#if defined(_MSC_VER)
#define LGS_INLINE __forceinline
#else
#define LGS_INLINE inline __attribute__((always_inline))
#endif
LGS_INLINE uint32_t SensorBits(float f) { uint32_t u; std::memcpy(&u, &f, 4); return u; }
LGS_INLINE uint64_t SensorBits64(double d) { uint64_t u; std::memcpy(&u, &d, 8); return u; }
// two NaN operands on the x87 (sensor_eval.cpp X87::Nan, measured: replace_act_sensor\tools\exp\nanrule.txt): larger
// significand, tie -> the positive one; one NaN -> that NaN, quiet
LGS_INLINE double SensorX87Nan(double a, double b) {
    if (!std::isnan(a)) return b + 0.0;
    if (!std::isnan(b)) return a + 0.0;
    const uint64_t fa = SensorBits64(a) & 0x000FFFFFFFFFFFFFull, fb = SensorBits64(b) & 0x000FFFFFFFFFFFFFull;
    if (fa != fb) return fa > fb ? a : b;
    return (SensorBits64(a) >> 63) ? b : a;
}
// 0x805B09: fld dword [slot] ; fadd dword [best] ; fstp dword [slot] at x87 precision pc (24 / 53). The exact sum of two
// floats rounded to 53 bits and then to pc bits is the x87 register value (double rounding of a float sum is harmless,
// 53 >= 2*24+2); the register exponent is unbounded, fstp rounds once more to float (denormal grid, overflow -> inf).
LGS_INLINE float SensorAddX87(float slot, float best, uint32_t pc) {
    const double a = double(slot), b = double(best);   // fld m32: a signaling NaN becomes quiet
    if (std::isnan(a) || std::isnan(b)) return float(SensorX87Nan(a, b));
    double s = a + b;
    if (pc < 53 && s != 0.0 && s - s == 0.0) { int ex; const double m = std::frexp(s, &ex); s = std::ldexp(double(float(m)), ex); }
    return float(s);
}
// 0x805B20..0x805B48: movss xmm1, slot ; xorps xmm0 ; comiss xmm0, xmm1 ; ja -> 0 ; comiss xmm1, [D7A24C] ; ja -> max ; else slot
LGS_INLINE float SensorClamp(float v, float mx) { return (0.0f > v) ? 0.0f : (v > mx ? mx : v); }

// ---- the plan replay (worker x64; the offline test also runs it x86 with the real x87 fadd as AddFn)
struct SensorPlanView {
    const SensorPlanHdr* h;
    const SensorSlot* slot;
    const SensorGroup* group;
    const SensorItem* item;
    const Legacy32_SensorEntry* entry;
};
// payload of OP_SENSOR_PLAN -> view; false = sizes / indices do not fit
inline bool SensorPlanParse(const uint8_t* p, uint64_t bytes, SensorPlanView& v) {
    if (bytes < sizeof(SensorPlanHdr)) return false;
    v.h = reinterpret_cast<const SensorPlanHdr*>(p);
    const SensorPlanHdr& h = *v.h;
    if (h.magic != kSensorPlanMagic || (h.pc != 24 && h.pc != 53) || h.nSlots > kSensorMaxSlots || h.nItems > kSensorMaxItems ||
        h.nGroups > kSensorMaxItems || h.nEntries > kSensorMaxEntries)
        return false;
    const uint64_t need = sizeof h + uint64_t(h.nSlots) * sizeof(SensorSlot) + uint64_t(h.nGroups) * sizeof(SensorGroup) +
                          uint64_t(h.nItems) * sizeof(SensorItem) + uint64_t(h.nEntries) * sizeof(Legacy32_SensorEntry);
    if (need > bytes) return false;
    v.slot = reinterpret_cast<const SensorSlot*>(p + sizeof h);
    v.group = reinterpret_cast<const SensorGroup*>(v.slot + h.nSlots);
    v.item = reinterpret_cast<const SensorItem*>(v.group + h.nGroups);
    v.entry = reinterpret_cast<const Legacy32_SensorEntry*>(v.item + h.nItems);
    uint64_t next = 0;
    for (uint32_t g = 0; g < h.nGroups; ++g) {
        const SensorGroup& G = v.group[g];
        if (G.firstItem != next || uint64_t(G.firstItem) + G.nItems > h.nItems || G.accSlot >= h.nSlots) return false;
        next = uint64_t(G.firstItem) + G.nItems;
    }
    if (next != h.nItems) return false;
    for (uint32_t i = 0; i < h.nItems; ++i) {
        const SensorItem& it = v.item[i];
        if (it.slot >= h.nSlots || uint64_t(it.entryFirst) + it.nEntries > h.nEntries) return false;
    }
    return true;
}

struct SensorCbCtx { const SensorItem* it; uint32_t argBad, heads; };
inline float SensorHeadCb(void* c) { SensorCbCtx* k = static_cast<SensorCbCtx*>(c); ++k->heads; return k->it->heading; }
inline float SensorAtanCb(void* c, float y, float x) {
    SensorCbCtx* k = static_cast<SensorCbCtx*>(c);
    const BsrIn& in = k->it->in;
    const float dx = in.tx - in.ox, dz = in.tz - in.oz;   // what the adapter gave the CRT
    if (SensorBits(y) != SensorBits(dx) || SensorBits(x) != SensorBits(dz)) k->argBad = 1;
    return k->it->bearing;
}
// one 0x8048A0 call: the core the DLL uses for this precision (sensorshadow.cpp Compute)
inline int SensorCore(uint32_t pc, const BsrIn& in, const Legacy32_SensorEntry* e, uint32_t n, SensorCbCtx& cb, float& best) {
    const BsrEntry* be = reinterpret_cast<const BsrEntry*>(e);
    best = 0.0f;
#if LG_SENSOR_MUT == 3
    if (pc == 53) return bsr_evaluate_ex(&in, be, int(n), SensorAtanCb, SensorHeadCb, &cb, &best);
#endif
    if (pc == 53) return bsr_evaluate_pc53(&in, be, int(n), SensorAtanCb, SensorHeadCb, &cb, &best);
    if (bsr_plain_exact(&in, be, int(n))) return bsr_evaluate_ex(&in, be, int(n), SensorAtanCb, SensorHeadCb, &cb, &best);
    return bsr_evaluate_x87(&in, be, int(n), SensorAtanCb, SensorHeadCb, &cb, &best, 24);
}
// The 0x806840 loop over the groups: per call the core with the slot value carried so far; per group the stale out local,
// AL accumulation (0x8068F4 or bl, al), best (0x8068F6 fcompi: out > best), then 0x805AF0 (found) / 0x805BE0 (not found).
// slots: scratch of nSlots floats, known: nSlots bytes. AddFn: float(float slot, float best, uint32_t pc).
template <class AddFn>
inline void SensorPlanRun(const SensorPlanView& v, SensorRes* res, float* slots, uint8_t* known, AddFn add) {
    const SensorPlanHdr& h = *v.h;
    for (uint32_t s = 0; s < h.nSlots; ++s) { slots[s] = v.slot[s].value; known[s] = 1; }
#if LG_SENSOR_MUT == 6
    bool staleKnown = true;
#else
    bool staleKnown = false;   // [esp+14h] of 0x806840: last *out written in this pass
#endif
    float stale = 0.0f;
    for (uint32_t g = 0; g < h.nGroups; ++g) {
        const SensorGroup& G = v.group[g];
#if LG_SENSOR_MUT != 6
        if (G.flags & SG_PASS_START) staleKnown = false;
#endif
        bool unknown = false, any = false;
        float best = 0.0f;                                     // 0x8068A3 [esp+10h] = 0
        for (uint32_t i = G.firstItem; i < G.firstItem + G.nItems; ++i) {
            const SensorItem& it = v.item[i];
            SensorRes& r = res[i];
            r = SensorRes{0, 0.0f, 0.0f, 0};
            if (it.flags & SI_LOCAL) { unknown = true; staleKnown = false; continue; }
            if (it.flags >> SI_NOPOS_SHIFT) { r.found = it.flags >> SI_NOPOS_SHIFT; r.flags = SR_NOPOS; unknown = true; staleKnown = false; continue; }
            if (!(it.flags & SI_TABLE)) {                          // AL = 0, out not written: the caller compares the stale value
                r.flags = SR_OK;
                if (!staleKnown) unknown = true;
                else if (stale > best) best = stale;
                continue;
            }
            if (!known[it.slot]) { r.flags = SR_NOSLOT; unknown = true; staleKnown = false; continue; }
            BsrIn in = it.in;
#if LG_SENSOR_MUT == 1
            in.tgtSlot = v.slot[it.slot].value;
#else
            in.tgtSlot = slots[it.slot];
#endif
            SensorCbCtx cb{&it, 0, 0};
            float b = 0.0f;
            const int f = SensorCore(h.pc, in, v.entry + it.entryFirst, it.nEntries, cb, b);
            if (cb.argBad) { r.flags = SR_ARGS; unknown = true; staleKnown = false; continue; }
            r.found = f ? 1u : 0u;
            r.best = b;
            r.slotIn = in.tgtSlot;
            r.flags = SR_OK | (cb.heads << kSensorArcShift);   // the adapter repeats vt[50h] + atan2 this often (exe order)
            any = any || f;
            stale = b; staleKnown = true;
#if LG_SENSOR_MUT == 4
            if (b >= best) best = b;
#else
            if (b > best) best = b;                             // 0x8068FA jbe: only a strictly larger out (NaN never)
#endif
        }
        const uint32_t s = G.accSlot;
        if (unknown) known[s] = 0;
        else if (any) {                                                                                  // 0x80693D
#if LG_SENSOR_MUT == 2
            if (known[s]) slots[s] = add(slots[s], best, h.pc);
#else
            if (known[s]) slots[s] = SensorClamp(add(slots[s], best, h.pc), h.clampMax);
#endif
        } else {                                                                                         // 0x806957
#if LG_SENSOR_MUT != 5
            slots[s] = 0.0f; known[s] = 1;
#endif
        }
    }
}

}  // namespace lg

// ---- worker side (x64): op registration. Include with lg_worker.h available (worker build only).
#ifdef LG_SENSOR_WORKER
#include <vector>
#include "lg_worker.h"
#include "sensor_mirror.h"   // C1 readers: positions from the world mirror
namespace lg {
struct SensorModule {
    std::vector<SensorItem> items2;   // the items with the positions filled in
    uint64_t plans = 0, items = 0, answered = 0, bad = 0;
    std::vector<float> slots;
    std::vector<uint8_t> known;
};
inline void RegisterSensor(Worker& w, SensorModule& m) {
    w.OnReset([](void* p) { auto& m = *static_cast<SensorModule*>(p); m.slots.clear(); m.known.clear(); }, &m);
    w.RegisterOp(OP_SENSOR_PLAN, [](void* p, const LgRec* r, RingW& out) {
        auto& m = *static_cast<SensorModule*>(p);
        SensorPlanView v{};
        const bool ok = r->count == 1 && SensorPlanParse(reinterpret_cast<const uint8_t*>(r + 1), r->size - sizeof(LgRec), v);
        const uint32_t n = ok ? v.h->nItems : 0;
        LgRec* res = out.Reserve(OP_SENSOR_RES, uint32_t(sizeof(SensorResHdr) + uint64_t(n) * sizeof(SensorRes) + (ok ? sizeof(SensorMirrorSum) : 0)), r->tick, 1);
        if (!res) return;   // ring full: the tick ends failed, the adapter answers locally
        auto* rh = Payload<SensorResHdr>(res);
        *rh = SensorResHdr{kSensorResMagic, ok ? v.h->seq : 0u, n, ok ? 0u : 1u};
        if (!ok) { ++m.bad; return; }
        SensorRes* rs = reinterpret_cast<SensorRes*>(rh + 1);
        SensorMirrorSum ms;
        SensorMirrorResolve(v, m.items2, ms);
        std::memcpy(rs + n, &ms, sizeof ms);
        m.slots.resize(v.h->nSlots ? v.h->nSlots : 1);
        m.known.resize(v.h->nSlots ? v.h->nSlots : 1);
        SensorPlanRun(v, rs, m.slots.data(), m.known.data(), [](float a, float b, uint32_t pc) { return SensorAddX87(a, b, pc); });
        ++m.plans;
        m.items += n;
        for (uint32_t i = 0; i < n; ++i) m.answered += (rs[i].flags & SR_OK) ? 1u : 0u;
    }, &m);
}
}  // namespace lg
#endif
