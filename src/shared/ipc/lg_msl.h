// lg_msl.h - LOGIC64 module 1: MSL step 1 guidance (msl::GuideStep, MOD\native\src\shared\msl_core.h) as worker ops.
// Records (shared by both sides) + MslCore (portable, no WinAPI): per-missile state table, same semantics as
// features\msl.cpp Find(): key = unit.ID as Lua number; "game time went back by > 1 s" = a new missile under an old key.
// Difference by design: the DLL keeps 512 slots (evicts the oldest); the 64-bit table has no limit (Sweep drops old keys).
// Checkpoint: OP_MSL_SEED carries the adapter's state of a key (after its GuideStep of this call), so a restarted worker
// or a key evicted on one side continues bit-exactly from the next call (adapter uses a key's answers only once seeded).
#pragma once
#include <cstdint>
#include <unordered_map>
// LG_DET_MATH: msl_core.h with MSL_MATH = lgm (lg_math.h): x86 (also PC24), x64 and gcc give the same bits. The DLL must
// be built the same way (MOD\migrate\logic64\build_dll.ps1 does: /FI lg_math.h /DMSL_MATH=lgm for every file).
#ifdef LG_DET_MATH
#include "lg_math.h"
#ifndef MSL_MATH
#define MSL_MATH lgm
#endif
#endif
#include "msl_core.h"   // MOD\native\src\shared (owned by native-logic)
#include "lg_worker.h"

namespace lg {

#pragma pack(push, 1)
struct MslCfgRec { uint32_t idx, _pad; msl::GuideCfg cfg; };                  // 56 B
#pragma pack(pop)
static_assert(offsetof(MslCfgRec, idx) == 0, "MslCfgRec.idx");
static_assert(offsetof(MslCfgRec, _pad) == 4, "MslCfgRec._pad");
static_assert(offsetof(MslCfgRec, cfg) == 8, "MslCfgRec.cfg");
#pragma pack(push, 1)
struct MslReq { double key; msl::GuideIn in; uint32_t cfgIdx, _pad; };       // 96 B
#pragma pack(pop)
static_assert(offsetof(MslReq, key) == 0, "MslReq.key");
static_assert(offsetof(MslReq, in) == 8, "MslReq.in");
static_assert(offsetof(MslReq, _pad) == 92, "MslReq._pad");
#pragma pack(push, 1)
struct MslRes { double key; msl::GuideOut out; };                             // 48 B
#pragma pack(pop)
static_assert(offsetof(MslRes, key) == 0, "MslRes.key");
static_assert(offsetof(MslRes, out) == 8, "MslRes.out");
#pragma pack(push, 1)
struct MslSeedRec { double key, last; msl::GuideState st; };                  // 104 B
#pragma pack(pop)
static_assert(offsetof(MslSeedRec, key) == 0, "MslSeedRec.key");
static_assert(offsetof(MslSeedRec, last) == 8, "MslSeedRec.last");
static_assert(sizeof(MslCfgRec) == 56 && sizeof(MslReq) == 96 && sizeof(MslRes) == 48 && sizeof(MslSeedRec) == 104, "lg_msl records");
static_assert(offsetof(MslReq, cfgIdx) == 88 && offsetof(MslSeedRec, st) == 16, "lg_msl records");
static_assert(sizeof(msl::GuideIn) == 80 && sizeof(msl::GuideCfg) == 48 && sizeof(msl::GuideOut) == 40 && sizeof(msl::GuideState) == 88, "msl_core layout");

constexpr uint32_t kMslMaxCfg = 16;

class MslCore {
public:
    void Reset() { slots_.clear(); nowSeen_ = -1e300; }
    void SetCfg(uint32_t idx, const msl::GuideCfg& c) { if (idx < kMslMaxCfg) cfg_[idx] = c; }
    const msl::GuideCfg& Cfg(uint32_t idx) const { return cfg_[idx < kMslMaxCfg ? idx : 0]; }
    void Step(const MslReq& q, MslRes& r) {   // one missile, as Ultra.MslGuide
        Slot& s = Find(q.key, q.in.now);
        s.last = q.in.now;
        r.key = q.key;
        msl::GuideStep(s.st, q.in, Cfg(q.cfgIdx), r.out);
        nowSeen_ = q.in.now;   // latest game time (goes back on a new mission: old keys are then kept, never wrongly dropped)
    }
    void Seed(const MslSeedRec& s) { slots_[s.key] = Slot{s.last, s.st}; }
    size_t Live() const { return slots_.size(); }
    void Sweep(double age) {   // drop states not touched for `age` s of game time
        for (auto it = slots_.begin(); it != slots_.end();) it = (nowSeen_ - it->second.last > age) ? slots_.erase(it) : std::next(it);
    }
    uint32_t steps = 0;

private:
    struct Slot { double last = 0; msl::GuideState st{}; };
    Slot& Find(double key, double now) {
        auto it = slots_.find(key);
        if (it != slots_.end()) {
            if (now + 1.0 < it->second.last) it->second = Slot{};
            return it->second;
        }
        return slots_[key];
    }
    std::unordered_map<double, Slot> slots_;
    msl::GuideCfg cfg_[kMslMaxCfg]{};
    double nowSeen_ = -1e300;
};

// Worker side: OP_MSL_CFG / OP_MSL_GUIDE (-> OP_MSL_GUIDE_RES) / OP_MSL_SEED; OP_RESET clears the table.
inline void RegisterMsl(Worker& w, MslCore& core) {
    w.OnReset([](void* p) { static_cast<MslCore*>(p)->Reset(); }, &core);
    w.RegisterOp(OP_MSL_CFG, [](void* p, const LgRec* r, RingW&) {
        if (r->count > (r->size - sizeof(LgRec)) / sizeof(MslCfgRec)) return;
        const MslCfgRec* c = Payload<MslCfgRec>(r);
        for (uint32_t i = 0; i < r->count; ++i) static_cast<MslCore*>(p)->SetCfg(c[i].idx, c[i].cfg);
    }, &core);
    w.RegisterOp(OP_MSL_SEED, [](void* p, const LgRec* r, RingW&) {
        if (r->count > (r->size - sizeof(LgRec)) / sizeof(MslSeedRec)) return;
        const MslSeedRec* s = Payload<MslSeedRec>(r);
        for (uint32_t i = 0; i < r->count; ++i) static_cast<MslCore*>(p)->Seed(s[i]);
    }, &core);
    w.RegisterOp(OP_MSL_GUIDE, [](void* p, const LgRec* r, RingW& out) {
        if (r->count > (r->size - sizeof(LgRec)) / sizeof(MslReq)) return;
        MslCore& c = *static_cast<MslCore*>(p);
        LgRec* res = out.Reserve(OP_MSL_GUIDE_RES, r->count * uint32_t(sizeof(MslRes)), r->tick, r->count);
        const MslReq* q = Payload<MslReq>(r);
        MslRes discard{};
        for (uint32_t i = 0; i < r->count; ++i) c.Step(q[i], res ? Payload<MslRes>(res)[i] : discard);
        if ((++c.steps & 1023) == 0) c.Sweep(600);
    }, &core);
}

}  // namespace lg
