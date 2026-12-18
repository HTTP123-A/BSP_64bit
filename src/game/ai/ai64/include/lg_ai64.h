// lg_ai64.h - LOGIC64 AI64: the bots' target scores take their distances from the 64-bit world. Always on (no switch).
//   OP_AI64_PAIRS_IN   0x303  DLL -> 64-bit side, right after the mirror frame `frame` was written (after wave 1 of a fixed step):
//                             Ai64PairsHdr + n x Ai64Pair {owner, candidate}: the pairs gunbot is expected to score in this step
//   OP_AI64_PAIRS_OUT  0x304  back: Ai64PairsOutHdr + n x Ai64PairDist: the distance owner - candidate (the only part of the score
//                             0x9F5B70 that needs positions) at both x87 precisions, from mirror frame `frame` and no other
//   0x305 / 0x306: the whole choice of a gun's target ([ai_clean] target), see lg_choice.h
// Rules of lg_ipc.h: fixed-width types, pack(1), static_assert, no pointers (keys are 32-bit addresses used as ids only). No state.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "lg_ipc.h"

namespace lg {

enum : uint16_t { OP_AI64_PAIRS_IN = 0x303, OP_AI64_PAIRS_OUT = 0x304 };
constexpr uint16_t kAi64OpFirst = 0x300, kAi64OpLast = 0x31F;   // 0x300..0x302 were the memo / trace records, free now

constexpr uint32_t kAi64PairsMagic = 0x52494150u;    // 'PAIR'
constexpr uint32_t kAi64MaxPairs = 8192;
enum : uint32_t { PD_OK = 0, PD_OWNER_MISSING = 1, PD_CAND_MISSING = 2, PD_OWNER_STALE = 3, PD_CAND_STALE = 4 };
#pragma pack(push, 1)
struct Ai64PairsHdr { uint32_t magic, n, frame, step, waitUs, _pad; };
struct Ai64Pair { uint32_t owner, cand; };           // exe object addresses (= WorldMirror Unit.key), never dereferenced
struct Ai64PairsOutHdr {
    uint32_t magic, n, step;
    uint32_t result;                                 // wacc::kFrame*: != 0 -> nothing answered (no mirror here / frame late / newer)
    uint32_t haveFrame, waitedUs, lookupNs, _pad;
};
struct Ai64PairDist { float d24, d53; uint32_t state, _pad; };   // state PD_*
#pragma pack(pop)
static_assert(sizeof(Ai64PairsHdr) == 24 && offsetof(Ai64PairsHdr, frame) == 8 && offsetof(Ai64PairsHdr, waitUs) == 16, "Ai64PairsHdr");
static_assert(sizeof(Ai64Pair) == 8 && offsetof(Ai64Pair, cand) == 4, "Ai64Pair");
static_assert(sizeof(Ai64PairsOutHdr) == 32 && offsetof(Ai64PairsOutHdr, result) == 12 && offsetof(Ai64PairsOutHdr, lookupNs) == 24, "Ai64PairsOutHdr");
static_assert(sizeof(Ai64PairDist) == 16 && offsetof(Ai64PairDist, d53) == 4 && offsetof(Ai64PairDist, state) == 8, "Ai64PairDist");

}  // namespace lg

// ---------------------------------------------------------------- 64-bit side: op registration
#ifdef LG_AI64_WORKER
#include "lg_worker.h"
#include "ai64_pairs.h"
#define BSP_CHOICE_HOST
#include "lg_choice.h"

namespace lg {

inline void RegisterAi64(Worker& w) {
    w.RegisterOp(OP_AI64_PAIRS_IN, [](void*, const LgRec* r, RingW& out) {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(r + 1);
        const uint32_t n = ai64::PairsCount(p, r->size - uint32_t(sizeof(LgRec)));
        LgRec* o = out.Reserve(OP_AI64_PAIRS_OUT, uint32_t(sizeof(Ai64PairsOutHdr) + n * sizeof(Ai64PairDist)), r->tick, n);
        if (o) ai64::PairsAnswer(p, n, reinterpret_cast<uint8_t*>(o + 1));   // ring full: no answer, the DLL computes (counted)
    }, nullptr);
    w.RegisterOp(OP_AI64_CHOICE_IN, [](void*, const LgRec* r, RingW& out) {          // [ai_clean] target=1
        const uint8_t* p = reinterpret_cast<const uint8_t*>(r + 1);
        const uint32_t n = ChoiceGuns(p, r->size - uint32_t(sizeof(LgRec)));
        LgRec* o = out.Reserve(OP_AI64_CHOICE_OUT, uint32_t(sizeof(ChoiceOutHdr) + n * sizeof(ChoiceAnswer)), r->tick, n);
        if (o) ai64::AnswerChoices(p, n, reinterpret_cast<uint8_t*>(o + 1));
    }, nullptr);
}

}  // namespace lg
#endif
