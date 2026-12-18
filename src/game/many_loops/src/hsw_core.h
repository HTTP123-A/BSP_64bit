// hsw_core.h - candidate cache for the HUD support-manager walk (many_ship_loops_1312, item hud_support_walk, claude2 13/12).
// Shared by the DLL (hud_support_walk.cpp) and the offline test (test\hsw_test.cpp): 32-bit only (exe addresses = pointers).
//
// The exe walk 0x668866..0x668A58 of 0x668770 BSP_HudSupportManagerScreen_RebuildUnitMarkers runs over the world's
// ALL-entity list L = [[0xE188A8]+19CCh]+24h (UnitList {count +0, head +4, tail +8}; node {prev +0, next +4, entity +8}).
// An entity reaches the candidate work (0x66893C) only if  side ok  && [e+5Dh]==0  && (IsKindOf(46h)||IsKindOf(9)||IsKindOf(45h)).
// IsKindOf = vt[+5Ch]; all 61 implementations reachable from entity vtables are pure functions of (arg, [e+0C4h]) and [e+0C4h]
// is written only by constructors (tools\purity.out, tools\scan_c4_named.out) -> the kind part is constant per entity.
// Cache = the nodes whose entity passes the kind part, in list order. The exe body still runs for every cached node and
// re-checks side, +5Dh and the kinds itself; skipped nodes are exactly those the body skips after reads + pure calls only.
// Kept current by hooks on the only writers of L (tools\scan_*.out): 0x484540 PushBack (via 0x928560) and 0x4837D0 EraseNode
// (via 0x928570 and hybrid ports), 0x4BF8E0 Clear (world teardown); guard: expected count (+ tail after appends) re-checked.
#pragma once
#include <cstdint>
#include <cstring>

namespace hsw {

typedef uint32_t u32;
inline u32 R32(u32 a) { return *reinterpret_cast<const volatile u32*>(a); }

typedef bool(__thiscall* IsKindOfFn)(void* self, int kind);
// exe order 0x6688B7..0x6688E5: 46h, then 9, then 45h (pure, order irrelevant for the result)
inline bool KindPass(u32 e) {
    if (!e) return true;                          // the exe would fault on it: keep it so the exe body meets it as today
    const u32 vt = R32(e);
    IsKindOfFn f = reinterpret_cast<IsKindOfFn>(R32(vt + 0x5C));
    void* self = reinterpret_cast<void*>(e);
    return f(self, 0x46) || f(self, 9) || f(self, 0x45);
}

enum { kPend = 256, kCandMax = 4096 };

struct Stats { long long calls = 0, hits = 0, rebuilds = 0, guards = 0, exe_mode = 0, cand_sum = 0, nodes_rebuilt = 0, pushes = 0, erases = 0, clears = 0; };

struct State {
    volatile u32 watch = 0;          // == list while the cache is valid; the writer hooks compare ECX with it
    u32 count = 0;                   // expected [list+0]
    u32 tail = 0;                    // expected [list+8] when known (0 = unknown)
    u32 ncand = 0;
    u32 cand[kCandMax];              // candidate nodes, list order
    u32 npend = 0;
    u32 pend[kPend];                 // nodes pushed since the last walk (list order), not classified yet
    bool overflow = false;
    volatile long gen = 0;           // bumped by every hooked write of the watched list
    long walk_gen = 0;
    u32 idx = 0;
    bool exe_mode = false;           // list changed during the walk: the rest follows node->next like the exe
    bool fault_skip_push = false;    // test only: planted fault (a push not recorded)
    Stats st;
};

// ---- writer hooks (called only when ECX == watch)
inline void OnPush(State& s, u32 node) {
    ++s.gen; ++s.st.pushes;
    if (s.fault_skip_push) { s.fault_skip_push = false; ++s.count; s.tail = node; return; }   // planted fault: count kept, node lost
    ++s.count; s.tail = node;
    if (s.npend < kPend) s.pend[s.npend++] = node; else s.overflow = true;
}
inline void OnErase(State& s, u32 node) {
    ++s.gen; ++s.st.erases;
    --s.count;
    if (node == s.tail) s.tail = 0;
    for (u32 i = 0; i < s.npend; ++i)
        if (s.pend[i] == node) { memmove(&s.pend[i], &s.pend[i + 1], (s.npend - i - 1) * 4); --s.npend; return; }
    for (u32 i = 0; i < s.ncand; ++i)
        if (s.cand[i] == node) { memmove(&s.cand[i], &s.cand[i + 1], (s.ncand - i - 1) * 4); --s.ncand; return; }
}
inline void OnClear(State& s) { ++s.gen; ++s.st.clears; s.watch = 0; }

inline void Rebuild(State& s, u32 list) {
    ++s.st.rebuilds;
    s.ncand = 0; s.npend = 0; s.overflow = false;
    bool full = false;
    for (u32 n = R32(list + 4); n; n = R32(n + 4)) {
        ++s.st.nodes_rebuilt;
        if (KindPass(R32(n + 8))) { if (s.ncand < kCandMax) s.cand[s.ncand++] = n; else full = true; }
    }
    s.count = R32(list); s.tail = R32(list + 8);
    s.watch = full ? 0 : list;       // too many candidates: no cache, the walk follows the list (exe_mode)
}

// at 0x668866: returns the first node to process (0 = none) and stores it to *slot ([esp+18h]).
inline u32 Begin(State& s, u32 world, u32* slot) {
    ++s.st.calls;
    const u32 list = world + 0x24;
    if (s.watch != list || s.overflow) Rebuild(s, list);
    else if (R32(list) != s.count || (s.tail && R32(list + 8) != s.tail)) { ++s.st.guards; Rebuild(s, list); }
    else {
        ++s.st.hits;
        for (u32 i = 0; i < s.npend; ++i) {
            const u32 n = s.pend[i];
            if (KindPass(R32(n + 8))) { if (s.ncand < kCandMax) s.cand[s.ncand++] = n; else { Rebuild(s, list); break; } }
        }
        s.npend = 0;
        s.tail = R32(list + 8);
    }
    s.walk_gen = s.gen; s.idx = 0;
    s.exe_mode = (s.watch != list);
    const u32 first = s.exe_mode ? R32(list + 4) : (s.ncand ? s.cand[0] : 0);
    if (s.exe_mode) ++s.st.exe_mode;
    s.st.cand_sum += s.ncand;
    *slot = first;
    return first;
}
// at 0x668A4B: next node after *slot (0 = end).
inline u32 Next(State& s, u32* slot) {
    if (!s.exe_mode && s.gen != s.walk_gen) { s.exe_mode = true; ++s.st.exe_mode; }
    u32 n;
    if (s.exe_mode) n = R32(*slot + 4);
    else { ++s.idx; n = s.idx < s.ncand ? s.cand[s.idx] : 0; }
    *slot = n;
    return n;
}

}  // namespace hsw
