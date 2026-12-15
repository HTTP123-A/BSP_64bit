// tick_walk_core.h (claude2 many_ship_loops_1312 item tick_walk, 13/12/2026; CHUA THU in game)
// The tick-group walks of 0x875BB0 BSP_Game_RunFixedSimulationSteps, as C++, with software prefetch driven by a hint
// array (the node/element sequence seen by the previous walk). Header only: used by the DLL (tick_walk.cpp, exe
// addresses) and by the offline test (test\tw_test.cpp, test memory). x86 only (pointers are 32-bit like the exe).
//
// Exe walk (bytes 0x875CAA..0x875DF9 = 3 job waves, 0x875F55..0x875FC0 = interpolation walk; vanilla md5 06154a80):
//   for k in 0..4: S = 0xF876F4 + 0x68*k (tail sentinel), n = [S-2Ch] (= [G+8], G = 0xF876C0 + 0x68*k head sentinel)
//     cnt = 0
//     while n != S: e = [n+28h]
//        wave 1 / 3 (0x875CC3 / 0x875DA3): take = byte[e+5Eh]==0 && byte[e+BDh]!=0      (5Eh read first)
//        wave 2     (0x875D33)           : take = byte[e+BDh]!=0 && byte[e+5Eh]==0      (BDh read first)
//        interp     (0x875F73)           : take = byte[e+5Eh]==0
//        if take: ++cnt; q = 0x4C1130() + 4; d = getter(); [[q]+4](q; d, n)  (thiscall, ret 8 = 0xBE3020 enqueue)
//        n = [n+8]                       (read AFTER the call, as the exe does)
//     if cnt: q = 0x4C1130() + 4; [[q]+8](q; byte[0xE0B6CE])                    (thiscall, ret 4 = 0xBE3150 dispatch)
//
// EXACTNESS: every value the exe reads (head, [n+28h], both flags, [n+8], pool, getter result, both vtable slots, the
// dispatch byte) is read here LIVE, at the same point of the sequence, through volatile loads. The hint array is used
// ONLY as addresses for _mm_prefetch (a hint never faults, even on freed memory, and never changes a value). So the
// set of taken elements, the order of the calls and their arguments are those of the exe by construction, whoever
// writes the lists (no writer hook is needed and a stale hint costs only a useless prefetch). Proven offline against
// the exe bytes under Unicorn (test\uc_walk.py vs test\tw_test.cpp) with lists and flags changed between groups.
#pragma once
#include <cstdint>
#include <xmmintrin.h>

namespace tickwalk {
using u32 = uint32_t;
using u8 = uint8_t;
using Getter = uintptr_t(__cdecl*)();                               // 0x4C1130 / 0x8755A0 / 0x875750 / 0x8754D0 / 0x875670: ret 0, no register input
using FnEnq = void(__thiscall*)(uintptr_t q, uintptr_t d, uintptr_t n);   // [[q]+4], ret 8
using FnDisp = void(__thiscall*)(uintptr_t q, u32 flag);              // [[q]+8], ret 4 (flag = movzx of a byte)

struct Env {
    uintptr_t sent0;      // 0xF876F4: tail sentinel of group 0
    uintptr_t stride;     // 0x68
    uintptr_t flagAddr;   // 0xE0B6CE: dispatch argument (byte)
    Getter pool;          // 0x4C1130 BSP_FrameJobPool_GetSingleton
};
constexpr u32 kGroups = 5;
enum Kind { kWave5EFirst = 0, kWaveBDFirst = 1, kInterp = 2 };

#ifndef TICKWALK_AHEAD
#define TICKWALK_AHEAD 8
#endif
constexpr u32 kAhead = TICKWALK_AHEAD;   // entries prefetched ahead (benchmark: test\bench_*.txt)
constexpr u32 kHintCap = 8192;           // all 5 groups together; more nodes than that: the rest is walked without hints
static_assert(kAhead > 0 && kAhead < kHintCap, "prefetch distance");

struct Hints {
    uintptr_t node[kHintCap];
    uintptr_t elem[kHintCap];
    u32 n;   // entries valid from the previous walk (0 = none)
#ifdef TICKWALK_PLANT_FAULT
    u8 bd[kHintCap];   // planted fault for the test: +BDh read once in wave 1 and reused by the later waves
#endif
};
struct Stats {
    unsigned long long walks, elems, taken, hintHit, dispatches;
};

template <class T> inline T Rd(uintptr_t a) { return *reinterpret_cast<const volatile T*>(a); }

template <Kind K> inline void Pf(const Hints& h, u32 j) {
    const char* n = reinterpret_cast<const char*>(h.node[j]);
    const char* e = reinterpret_cast<const char*>(h.elem[j]);
    _mm_prefetch(n + 0x08, _MM_HINT_T0);   // next
    _mm_prefetch(n + 0x28, _MM_HINT_T0);   // element pointer (other line when n+8 is in the last 32 bytes of a line)
    _mm_prefetch(e + 0x5E, _MM_HINT_T0);
    if constexpr (K != kInterp) _mm_prefetch(e + 0xBD, _MM_HINT_T0);
}

// One walk over the 5 groups. Returns the count of the LAST group (the EBP / EBX value the exe leaves).
template <Kind K> inline u32 Walk(const Env& env, Getter getter, Hints& h, Stats& st) {
    const u32 hn = h.n;
    for (u32 j = 0; j < kAhead && j < hn; ++j) Pf<K>(h, j);
    u32 g = 0, cnt = 0;
    for (u32 k = 0; k < kGroups; ++k) {
        const uintptr_t s = env.sent0 + env.stride * k;
        cnt = 0;
        uintptr_t n = Rd<uintptr_t>(s - 0x2C);
        while (n != s) {
            if (g + kAhead < hn) Pf<K>(h, g + kAhead);
            const uintptr_t e = Rd<uintptr_t>(n + 0x28);
            bool take;
            if constexpr (K == kInterp) {
                take = Rd<u8>(e + 0x5E) == 0;
            } else if constexpr (K == kWave5EFirst) {
#ifdef TICKWALK_PLANT_FAULT
                if (g < kHintCap) h.bd[g] = Rd<u8>(e + 0xBD);   // remembered for the FAULT in wave 2
#endif
                take = Rd<u8>(e + 0x5E) == 0 && Rd<u8>(e + 0xBD) != 0;
            } else {
#ifdef TICKWALK_PLANT_FAULT
                take = (g < kHintCap ? h.bd[g] != 0 : Rd<u8>(e + 0xBD) != 0) && Rd<u8>(e + 0x5E) == 0;   // FAULT: stale +BDh
#else
                take = Rd<u8>(e + 0xBD) != 0 && Rd<u8>(e + 0x5E) == 0;
#endif
            }
            if (g < kHintCap) {
                st.hintHit += (g < hn && h.node[g] == n) ? 1u : 0u;
                h.node[g] = n;   // entry g was last read as a hint at step g - kAhead: no conflict
                h.elem[g] = e;
            }
            if (take) {
                ++cnt;
                const uintptr_t q = env.pool() + 4;
                const uintptr_t d = getter();
                const FnEnq f = reinterpret_cast<FnEnq>(Rd<uintptr_t>(Rd<uintptr_t>(q) + 4));
                f(q, d, n);
            }
            n = Rd<uintptr_t>(n + 8);
            ++g;
        }
        st.taken += cnt;
        if (cnt) {
            const uintptr_t q = env.pool() + 4;
            const FnDisp f = reinterpret_cast<FnDisp>(Rd<uintptr_t>(Rd<uintptr_t>(q) + 8));
            f(q, Rd<u8>(env.flagAddr));
            ++st.dispatches;
        }
    }
    h.n = g < kHintCap ? g : kHintCap;
    st.elems += g;
    ++st.walks;
    return cnt;
}

// The exe's own walk, line by line (no hints, no prefetch): reference for the offline benchmark only.
template <Kind K> inline u32 WalkNaive(const Env& env, Getter getter) {
    u32 cnt = 0;
    for (u32 k = 0; k < kGroups; ++k) {
        const uintptr_t s = env.sent0 + env.stride * k;
        cnt = 0;
        for (uintptr_t n = Rd<uintptr_t>(s - 0x2C); n != s; n = Rd<uintptr_t>(n + 8)) {
            const uintptr_t e = Rd<uintptr_t>(n + 0x28);
            const bool take = K == kInterp ? Rd<u8>(e + 0x5E) == 0
                              : K == kWave5EFirst ? (Rd<u8>(e + 0x5E) == 0 && Rd<u8>(e + 0xBD) != 0)
                                                  : (Rd<u8>(e + 0xBD) != 0 && Rd<u8>(e + 0x5E) == 0);
            if (!take) continue;
            ++cnt;
            const uintptr_t q = env.pool() + 4;
            const uintptr_t d = getter();
            reinterpret_cast<FnEnq>(Rd<uintptr_t>(Rd<uintptr_t>(q) + 4))(q, d, n);
        }
        if (cnt) {
            const uintptr_t q = env.pool() + 4;
            reinterpret_cast<FnDisp>(Rd<uintptr_t>(Rd<uintptr_t>(q) + 8))(q, Rd<u8>(env.flagAddr));
        }
    }
    return cnt;
}
}  // namespace tickwalk
