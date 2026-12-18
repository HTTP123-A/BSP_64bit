// ai64_pairs.h - C1 readers (claude_sub world_readers, 14/12/2026): the bots' distances, x64 side.
// Gunbot scores (owner, candidate) pairs; the only thing the score needs positions for is their distance. This takes both positions from
// BSP.exe's world mirror, from exactly the frame the DLL wrote at the start of this fixed step, and answers the distance with the same
// kernel as the DLL (gb_dist, shared\gunbot_core.cpp) at both x87 precisions.
#pragma once
#include <chrono>
#include <cstdint>
#include <cstring>
#include "gunbot_core.h"
#include "lg_ai64.h"
#include "../../../entry_x64/common/world_wait.h"

namespace ai64 {

inline uint32_t PairsCount(const uint8_t* p, uint32_t size) {
    lg::Ai64PairsHdr h;
    if (size < sizeof h) return 0;
    std::memcpy(&h, p, sizeof h);
    if (h.magic != lg::kAi64PairsMagic || h.n > lg::kAi64MaxPairs || size - sizeof h < uint64_t(h.n) * sizeof(lg::Ai64Pair)) return 0;
    return h.n;
}

// p = payload of OP_AI64_PAIRS_IN, n = PairsCount(p), dst = room for Ai64PairsOutHdr + n x Ai64PairDist
inline void PairsAnswer(const uint8_t* p, uint32_t n, uint8_t* dst) {
    lg::Ai64PairsHdr h{};
    if (n) std::memcpy(&h, p, sizeof h);
    struct C { const uint8_t* pair; lg::Ai64PairDist* out; uint32_t n, ns; };
    C c{p + sizeof h, reinterpret_cast<lg::Ai64PairDist*>(dst + sizeof(lg::Ai64PairsOutHdr)), n, 0};
    if (n) std::memset(c.out, 0, n * sizeof(lg::Ai64PairDist));
    const wacc::FrameWait w = wacc::ReadFrame(h.frame, h.waitUs, [](const w64::World& world, void* ctx) {
        C& c = *static_cast<C*>(ctx);
        const auto t0 = std::chrono::steady_clock::now();
        for (uint32_t i = 0; i < c.n; ++i) {
            lg::Ai64Pair q;
            std::memcpy(&q, c.pair + i * sizeof q, sizeof q);
            lg::Ai64PairDist& d = c.out[i];
            uint32_t wo = 0, wc = 0;
            const float* a = wacc::RowPos(world, q.owner, wo);
            const float* b = wacc::RowPos(world, q.cand, wc);
            if (!a) d.state = wo == wacc::kRowMissing ? lg::PD_OWNER_MISSING : lg::PD_OWNER_STALE;
            else if (!b) d.state = wc == wacc::kRowMissing ? lg::PD_CAND_MISSING : lg::PD_CAND_STALE;
            else { d.d24 = gb_dist(a, b, 0); d.d53 = gb_dist(a, b, 1); d.state = lg::PD_OK; }
        }
        c.ns = uint32_t(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - t0).count());
    }, &c);
    const lg::Ai64PairsOutHdr o{lg::kAi64PairsMagic, n, h.step, w.result, w.haveFrame, w.waitedUs, c.ns, 0};
    std::memcpy(dst, &o, sizeof o);
}

}  // namespace ai64
