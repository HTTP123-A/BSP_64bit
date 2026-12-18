// geom2_entries.h - [math_geom] geom2: x86 entries of the 10 clean functions of modules/math_geom/src/mgf_geom2.h at the exe ABI
// + rows 10..12 = 3 clean functions of mgf_geom3.h (85E4D0, 480A90, 92D000; stage11_wire_1412 agent E; 6058A0 not wired: see work\E_geom3wire\NOTES.md)
// (stage11_wire_1412, agent B, 14/12/2026). CHUA THU trong game. Used by geom2_install.cpp and by the offline test (work\B_geom2\test).
// One naked thunk per function and mode (r = replace, c = compare). Each thunk:
//   - keeps eax (when it is not the result), ecx, edx and xmm0-7 (the exe functions keep edx / eax / ecx for some callers:
//     keepregs.inc 0xB63D50 = 7, 0x71CF30 = 6, 0x85DF60 = 2; LTCG callers may hold xmm values across the call), ebx/esi/edi/ebp
//     by the C convention of the body;
//   - hands the body a Frame* {edx, ecx, eax, return address, stack args}; the body reads the caller's x87 control word
//     (fnstcw, the CW is not changed): precision bits 2/3 -> R = double (PC53), else R = float (PC24), like rest_lift EnterPc;
//   - result: ST0 (body returns double -> fld qword; the clean value is a float, so the double is exact), eax, or al (eax = 0 / 1);
//   - `ret N` = the exe's ret N (static_assert against 4 x stack words of the row).
// Compare (mode 2): the clean function runs first on an Env that reads the game's memory and keeps its writes (CapEnv), then the
// old target (rest_lift entry, or a trampoline of the exe's own code) runs on the real memory with the same registers / args;
// every word the clean function would write is compared bit for bit with what the old one wrote (NaN bits included), and the
// return (ST0 as double bits, eax, or al). The game gets the OLD result.
#pragma once
#if !defined(_M_IX86)
#error geom2_entries.h is x86 only
#endif
#include <cstdint>
#include <cstring>
#include "../../modules/math_geom/src/mg_geom2.h"
#include "../../modules/math_geom/src/mg_geom3.h"   // stage11_wire_1412 agent E: rows 10..12 (mgf_geom3.h, agent D)
#include "../../modules/math_geom/include/mg_env.h"   // Game32Env: row 12 calls the exe child 00903860

namespace geom2 {
using u32 = uint32_t;
using u64 = uint64_t;
struct Frame { u32 edx, ecx, eax, ret, a[6]; };   // pushed by the thunk (edx at the lowest address), then the caller's frame
static_assert(sizeof(Frame) == 40, "Frame");
struct Counters { volatile long calls, diff; uintptr_t old; };
constexpr int kRows = 13;
inline Counters g_count[kRows];
static_assert(sizeof(g_count) / sizeof(g_count[0]) == kRows, "one counter per row");
// called for a difference in compare mode (geom2_install.cpp logs the first 20); what = "ret" / "st0" / "mem"
inline void(__cdecl* g_diff)(int row, const char* what, u32 at, u64 old, u64 now) = nullptr;
// geom2_diff_1412: inputs of the first calls that differ (compare mode). Taken BEFORE the old target runs (out may alias in).
// cw = caller's x87 control word, f = registers + 6 stack words, w = words at a known input pointer (row 10: the 16 floats of
// `in` at edx; row 12: the 3 words of step and start; else none).
struct Snap { unsigned short cw; Frame f; int n; u32 w[16]; };
inline void(__cdecl* g_inputs)(int row, const Snap& s) = nullptr;
inline volatile long g_inLogs = 0;
constexpr long kInLogs = 5;
template <int I> inline bool TakeSnap(const Frame* f, Snap& s) {
    if (!g_inputs || g_inLogs >= kInLogs) return false;
    unsigned short cw;
    __asm fnstcw cw
    s.cw = cw; s.f = *f; s.n = 0;
    const auto rd = [](u32 a) { return *reinterpret_cast<const volatile u32*>(static_cast<uintptr_t>(a)); };
    if constexpr (I == 10) { for (int k = 0; k < 16; ++k) s.w[k] = rd(f->edx + 4u * k); s.n = 16; }
    else if constexpr (I == 12) { for (int k = 0; k < 3; ++k) { s.w[k] = rd(f->a[0] + 4u * k); s.w[3 + k] = rd(f->a[1] + 4u * k); } s.n = 6; }
    return true;
}
inline void LogSnap(int row, bool took, long diffBefore, const Snap& s) {
    if (took && g_count[row].diff != diffBefore && _InterlockedIncrement(&g_inLogs) <= kInLogs) g_inputs(row, s);
}

// x87 precision of the caller: PC field (CW bits 8-9) 2 / 3 -> PC53 (R = double), 0 / 1 -> PC24 (R = float)
__forceinline bool Pc53() {
#if defined(GEOM2_TEST_BREAK) && GEOM2_TEST_BREAK == 2   // offline test: deliberate break "always float"
    return false;
#else
    unsigned short cw;
    __asm fnstcw cw
    return ((cw >> 8) & 2u) != 0;
#endif
}
struct NEnv {   // the game's memory, address = pointer
    u32 r32(u32 a) { return *reinterpret_cast<const volatile u32*>(static_cast<uintptr_t>(a)); }
    void w32(u32 a, u32 v) { *reinterpret_cast<volatile u32*>(static_cast<uintptr_t>(a)) = v; }
};
struct CapEnv {   // reads the game's memory (or its own earlier write), keeps the writes
    static constexpr int kMax = 40;   // largest writer: 0xB63D50 = 16 words
    u32 at[kMax], val[kMax];
    int n = 0;
    u32 r32(u32 a) {
        for (int i = n - 1; i >= 0; --i) if (at[i] == a) return val[i];
        return *reinterpret_cast<const volatile u32*>(static_cast<uintptr_t>(a));
    }
    void w32(u32 a, u32 v) { if (n < kMax) { at[n] = a; val[n] = v; } ++n; }
};

enum Kind { K_VOID, K_ST0, K_EAX, K_AL };
template <int I> struct Fn;
#define G2_PCR(F, ...) (d ? F<double>(__VA_ARGS__) : F<float>(__VA_ARGS__))
// 00B63D50 Matrix_BuildOrthogonalScaledAffineInverse: ecx = out, edx = in; ret 0
template <> struct Fn<0> {
    static constexpr u32 va = 0xB63D50, pop = 0, words = 0; static constexpr Kind kind = K_VOID; using Ret = void;
    template <class E> static void clean(E& e, const Frame* f, bool d) { G2_PCR(mg::affine_inverse_b63d50, e, f->ecx, f->edx); }
    static void old(uintptr_t p, const Frame* f) { reinterpret_cast<void(__fastcall*)(u32, u32)>(p)(f->ecx, f->edx); }
};
// 009D7780 OrientedRect_DistanceToPoint: ecx = owner (rect at +20h), [4] = p; ret 4; ST0
template <> struct Fn<1> {
    static constexpr u32 va = 0x9D7780, pop = 4, words = 1; static constexpr Kind kind = K_ST0; using Ret = double;
    template <class E> static double clean(E& e, const Frame* f, bool d) { return G2_PCR(mg::oriented_rect_distance_9d7780, e, f->ecx, f->a[0]); }
    static double old(uintptr_t p, const Frame* f) { return reinterpret_cast<double(__fastcall*)(u32, u32, u32)>(p)(f->ecx, f->edx, f->a[0]); }
};
// 0071CF30 OrientedRect_ClampPoint: ecx = box, [4] = out, [8] p.x, [C] p.y, [10] d.x, [14] d.y; ret 14h; eax = out
template <> struct Fn<2> {
    static constexpr u32 va = 0x71CF30, pop = 20, words = 5; static constexpr Kind kind = K_EAX; using Ret = u32;
    template <class E> static u32 clean(E& e, const Frame* f, bool d) {
        return G2_PCR(mg::oriented_box_clamp_71cf30, e, f->ecx, f->a[0], f->a[1], f->a[2], f->a[3], f->a[4]);
    }
    static u32 old(uintptr_t p, const Frame* f) {
        return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32, u32, u32, u32)>(p)(f->ecx, f->edx, f->a[0], f->a[1], f->a[2], f->a[3], f->a[4]);
    }
};
// 0085CDB0 Geometry_SegmentBoxHit: ecx = out, edx = min, [4] = max, [8] = a, [C] = b; ret 0Ch; al
template <> struct Fn<3> {
    static constexpr u32 va = 0x85CDB0, pop = 12, words = 3; static constexpr Kind kind = K_AL; using Ret = u32;
    template <class E> static u32 clean(E& e, const Frame* f, bool d) { return G2_PCR(mg::segment_box_hit_85cdb0, e, f->ecx, f->edx, f->a[0], f->a[1], f->a[2]); }
    static u32 old(uintptr_t p, const Frame* f) { return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32, u32)>(p)(f->ecx, f->edx, f->a[0], f->a[1], f->a[2]); }
};
// 0085DF60 Geometry_SphereTriangleDistance: ecx = p, edx = v0, [4] = v1, [8] = v2; ret 8; ST0
template <> struct Fn<4> {
    static constexpr u32 va = 0x85DF60, pop = 8, words = 2; static constexpr Kind kind = K_ST0; using Ret = double;
#if defined(GEOM2_TEST_BREAK) && GEOM2_TEST_BREAK == 3   // offline test: deliberate break, v1 / v2 swapped
    template <class E> static double clean(E& e, const Frame* f, bool d) { return G2_PCR(mg::sphere_triangle_85df60, e, f->ecx, f->edx, f->a[1], f->a[0]); }
#else
    template <class E> static double clean(E& e, const Frame* f, bool d) { return G2_PCR(mg::sphere_triangle_85df60, e, f->ecx, f->edx, f->a[0], f->a[1]); }
#endif
    static double old(uintptr_t p, const Frame* f) { return reinterpret_cast<double(__fastcall*)(u32, u32, u32, u32)>(p)(f->ecx, f->edx, f->a[0], f->a[1]); }
};
// 0046FF70 Geometry_PointSegmentDistance: ecx = p, edx = a, [4] = b; ret 4; ST0
template <> struct Fn<5> {
    static constexpr u32 va = 0x46FF70, pop = 4, words = 1; static constexpr Kind kind = K_ST0; using Ret = double;
    template <class E> static double clean(E& e, const Frame* f, bool d) { return G2_PCR(mg::point_segment_distance_46ff70, e, f->ecx, f->edx, f->a[0]); }
    static double old(uintptr_t p, const Frame* f) { return reinterpret_cast<double(__fastcall*)(u32, u32, u32)>(p)(f->ecx, f->edx, f->a[0]); }
};
// 00470150 Geometry_PointProjectsOntoSegment: ecx = p, edx = a, [4] = b; ret 4; al
template <> struct Fn<6> {
    static constexpr u32 va = 0x470150, pop = 4, words = 1; static constexpr Kind kind = K_AL; using Ret = u32;
    template <class E> static u32 clean(E& e, const Frame* f, bool d) { return G2_PCR(mg::point_projects_470150, e, f->ecx, f->edx, f->a[0]); }
    static u32 old(uintptr_t p, const Frame* f) { return reinterpret_cast<u32(__fastcall*)(u32, u32, u32)>(p)(f->ecx, f->edx, f->a[0]); }
};
// 004F4B50 Segment2f_ClampedClosestPoint: ecx = segment, [4] = out, [8] = p; ret 8; eax = out
template <> struct Fn<7> {
    static constexpr u32 va = 0x4F4B50, pop = 8, words = 2; static constexpr Kind kind = K_EAX; using Ret = u32;
    template <class E> static u32 clean(E& e, const Frame* f, bool d) { return G2_PCR(mg::segment_closest_4f4b50, e, f->ecx, f->a[0], f->a[1]); }
    static u32 old(uintptr_t p, const Frame* f) { return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32)>(p)(f->ecx, f->edx, f->a[0], f->a[1]); }
};
// 004F4520 Circle2f_IntersectionsByCenters: ecx = c0, edx = c1, [4] r0, [8] r1, [C] out1, [10] out2; ret 10h; eax = 2/1/0/-1/-2
template <> struct Fn<8> {
    static constexpr u32 va = 0x4F4520, pop = 16, words = 4; static constexpr Kind kind = K_EAX; using Ret = u32;
    template <class E> static u32 clean(E& e, const Frame* f, bool d) {
        return G2_PCR(mg::circle_intersections_4f4520, e, f->ecx, f->edx, f->a[0], f->a[1], f->a[2], f->a[3]);
    }
    static u32 old(uintptr_t p, const Frame* f) {
        return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32, u32, u32)>(p)(f->ecx, f->edx, f->a[0], f->a[1], f->a[2], f->a[3]);
    }
};
// 0046F940 Geometry_ClosestPointsBetweenLines: ecx = o1, edx = d1, [4] = o2, [8..10] = d2 by value, [14] = out1 / 0, [18] = out2 / 0;
// ret 18h; ST0
template <> struct Fn<9> {
    static constexpr u32 va = 0x46F940, pop = 24, words = 6; static constexpr Kind kind = K_ST0; using Ret = double;
    template <class E> static double clean(E& e, const Frame* f, bool d) {
        return G2_PCR(mg::closest_lines_46f940, e, f->ecx, f->edx, f->a[0], f->a[1], f->a[2], f->a[3], f->a[4], f->a[5]);
    }
    static double old(uintptr_t p, const Frame* f) {
        return reinterpret_cast<double(__fastcall*)(u32, u32, u32, u32, u32, u32, u32, u32)>(p)(f->ecx, f->edx, f->a[0], f->a[1], f->a[2], f->a[3], f->a[4], f->a[5]);
    }
};
// ---- rows 10..12 (stage11_wire_1412 agent E): clean functions of mgf_geom3.h through the mg_geom3.h adapters (agent D)
// 0085E4D0 Matrix_RotateByAngularVelocity: ecx = out, edx = in, [4..C] = w by value, [10] = dt; ret 10h; no result.
// The look-at eye = exe global vec3 0xF87574 (const zero, read from memory by the adapter). out untouched when |w| ~ 0.
template <> struct Fn<10> {
    static constexpr u32 va = 0x85E4D0, pop = 16, words = 4; static constexpr Kind kind = K_VOID; using Ret = void;
#if defined(GEOM2_TEST_BREAK) && GEOM2_TEST_BREAK == 5   // offline test: deliberate break, w.x / w.y swapped
    template <class E> static void clean(E& e, const Frame* f, bool d) { G2_PCR(mg::rotate_angvel_85e4d0, e, f->ecx, f->edx, f->a[1], f->a[0], f->a[2], f->a[3]); }
#else
    template <class E> static void clean(E& e, const Frame* f, bool d) { G2_PCR(mg::rotate_angvel_85e4d0, e, f->ecx, f->edx, f->a[0], f->a[1], f->a[2], f->a[3]); }
#endif
    static void old(uintptr_t p, const Frame* f) { reinterpret_cast<void(__fastcall*)(u32, u32, u32, u32, u32, u32)>(p)(f->ecx, f->edx, f->a[0], f->a[1], f->a[2], f->a[3]); }
};
// 00480A90 WeightedIndex_PickBySeed: ecx = seed, edx = std::vector<float>*; ret 0; eax = index (precision-free, R kept for the rule)
template <> struct Fn<11> {
    static constexpr u32 va = 0x480A90, pop = 0, words = 0; static constexpr Kind kind = K_EAX; using Ret = u32;
    template <class E> static u32 clean(E& e, const Frame* f, bool d) { return G2_PCR(mg::weighted_pick_480a90, e, f->ecx, f->edx); }
    static u32 old(uintptr_t p, const Frame* f) { return reinterpret_cast<u32(__fastcall*)(u32, u32)>(p)(f->ecx, f->edx); }
};
// 0092D000 GroundRayMarch: ecx = self, [4] = step, [8] = start, [C] = out; ret 0Ch; eax = eax of the last 00903860 call (0 / 1).
// Calls the exe child 00903860 World_GroundHeightAt (reads the point at `out`, writes only *h = a local, terrain vcall +28 per
// patch): runs on Game32Env (real memory, locals in the Env), also in compare mode -> see Live<12> below.
template <> struct Fn<12> {
    static constexpr u32 va = 0x92D000, pop = 12, words = 3; static constexpr Kind kind = K_EAX; using Ret = u32;
#if defined(GEOM2_TEST_BREAK) && GEOM2_TEST_BREAK == 6   // offline test: deliberate break, start read from the step argument
    template <class E> static u32 clean(E& e, const Frame* f, bool d) { return G2_PCR(mg::ground_march_92d000, e, f->ecx, f->a[0], f->a[0], f->a[2]); }
#else
    template <class E> static u32 clean(E& e, const Frame* f, bool d) { return G2_PCR(mg::ground_march_92d000, e, f->ecx, f->a[0], f->a[1], f->a[2]); }
#endif
    static u32 old(uintptr_t p, const Frame* f) { return reinterpret_cast<u32(__fastcall*)(u32, u32, u32, u32, u32)>(p)(f->ecx, f->edx, f->a[0], f->a[1], f->a[2]); }
    static u32 out(const Frame* f) { return f->a[2]; }   // the only game words it writes: out (3 words)
};
#undef G2_PCR

// Live<I>: the clean function calls exe code, so it cannot run on CapEnv (the child reads what the clean one wrote). Replace and
// compare run it on Game32Env. Compare: out is saved, the clean one writes it, its words are kept, out is put back, then the old
// target runs on the same input (also when out aliases step / start) -> the exe child runs twice per call: allowed only for a child
// that writes nothing but its own outputs (00903860: *h, a local of the caller).
template <int I> struct Live { static constexpr bool on = false; using Env = NEnv; };
template <> struct Live<12> { static constexpr bool on = true; static constexpr int outWords = 3; using Env = mg::Game32Env; };

template <int I> inline typename Fn<I>::Ret Replace(const Frame* f) {
    _InterlockedIncrement(&g_count[I].calls);
    typename Live<I>::Env e;
    return Fn<I>::clean(e, f, Pc53());
}
inline void Diff(int row, const char* what, u32 at, u64 old, u64 now) {
    _InterlockedIncrement(&g_count[row].diff);
    if (g_diff) g_diff(row, what, at, old, now);
}
template <int I> inline void CheckWrites(const CapEnv& c) {
    if (c.n > CapEnv::kMax) Diff(I, "mem_overflow", 0, 0, static_cast<u64>(c.n));
    for (int i = 0; i < c.n && i < CapEnv::kMax; ++i) {
        const u32 was = *reinterpret_cast<const volatile u32*>(static_cast<uintptr_t>(c.at[i]));
        if (was != c.val[i]) Diff(I, "mem", c.at[i], was, c.val[i]);
    }
}
template <int I> inline typename Fn<I>::Ret CompareLive(const Frame* f) {
    _InterlockedIncrement(&g_count[I].calls);
    Snap snap;
    const long diff0 = g_count[I].diff;
    const bool took = TakeSnap<I>(f, snap);
    constexpr int W = Live<I>::outWords;
    const u32 o = Fn<I>::out(f);
    NEnv m;
    u32 keep[W], clean[W];
    for (int i = 0; i < W; ++i) keep[i] = m.r32(o + 4 * i);
    typename Live<I>::Env e;
    const auto now = Fn<I>::clean(e, f, Pc53());
    for (int i = 0; i < W; ++i) { clean[i] = m.r32(o + 4 * i); m.w32(o + 4 * i, keep[i]); }
    const auto before = Fn<I>::old(g_count[I].old, f);
    for (int i = 0; i < W; ++i) {
        const u32 was = m.r32(o + 4 * i);
        if (was != clean[i]) Diff(I, "mem", o + 4 * i, was, clean[i]);
    }
    static_assert(Fn<I>::kind == K_EAX, "live rows: eax result");
    if (before != now) Diff(I, "eax", 0, before, now);
    LogSnap(I, took, diff0, snap);
    return before;
}
template <int I> inline typename Fn<I>::Ret CompareCap(const Frame* f) {
    _InterlockedIncrement(&g_count[I].calls);
    CapEnv c;
    const bool d = Pc53();
    Snap snap;
    const long diff0 = g_count[I].diff;
    const bool took = TakeSnap<I>(f, snap);
    if constexpr (Fn<I>::kind == K_VOID) {
        Fn<I>::clean(c, f, d);
        Fn<I>::old(g_count[I].old, f);
        CheckWrites<I>(c);
        LogSnap(I, took, diff0, snap);
    } else {
        const auto now = Fn<I>::clean(c, f, d);
        const auto before = Fn<I>::old(g_count[I].old, f);
        CheckWrites<I>(c);
        if constexpr (Fn<I>::kind == K_ST0) {
            u64 a, b;
            std::memcpy(&a, &before, 8); std::memcpy(&b, &now, 8);
            if (a != b) Diff(I, "st0", 0, a, b);
        } else if constexpr (Fn<I>::kind == K_AL) {
            if ((before & 0xFFu) != (now & 0xFFu)) Diff(I, "al", 0, before & 0xFFu, now & 0xFFu);
        } else {
            if (before != now) Diff(I, "eax", 0, before, now);
        }
        LogSnap(I, took, diff0, snap);
        return before;
    }
}
template <int I> inline typename Fn<I>::Ret Compare(const Frame* f) {
    if constexpr (Live<I>::on) return CompareLive<I>(f);
    else return CompareCap<I>(f);
}
}  // namespace geom2

// ---- __cdecl bodies (named from the asm below)
#define G2_BODY(I)                                                                                   \
    static geom2::Fn<I>::Ret __cdecl g2_r##I(const geom2::Frame* f) { return geom2::Replace<I>(f); } \
    static geom2::Fn<I>::Ret __cdecl g2_c##I(const geom2::Frame* f) { return geom2::Compare<I>(f); }
G2_BODY(0) G2_BODY(1) G2_BODY(2) G2_BODY(3) G2_BODY(4) G2_BODY(5) G2_BODY(6) G2_BODY(7) G2_BODY(8) G2_BODY(9)
G2_BODY(10) G2_BODY(11) G2_BODY(12)
#undef G2_BODY

// ---- naked entries at the exe ABI. KEEPEAX 1 = eax comes back as the caller had it (result in ST0 / none), 0 = eax = result.
#define G2_SAVE                                                                                                     \
    __asm push eax __asm push ecx __asm push edx __asm sub esp, 128                                                \
    __asm movups xmmword ptr [esp], xmm0 __asm movups xmmword ptr [esp + 16], xmm1                                 \
    __asm movups xmmword ptr [esp + 32], xmm2 __asm movups xmmword ptr [esp + 48], xmm3                            \
    __asm movups xmmword ptr [esp + 64], xmm4 __asm movups xmmword ptr [esp + 80], xmm5                            \
    __asm movups xmmword ptr [esp + 96], xmm6 __asm movups xmmword ptr [esp + 112], xmm7
#define G2_LOAD                                                                                                     \
    __asm movups xmm0, xmmword ptr [esp] __asm movups xmm1, xmmword ptr [esp + 16]                                 \
    __asm movups xmm2, xmmword ptr [esp + 32] __asm movups xmm3, xmmword ptr [esp + 48]                            \
    __asm movups xmm4, xmmword ptr [esp + 64] __asm movups xmm5, xmmword ptr [esp + 80]                            \
    __asm movups xmm6, xmmword ptr [esp + 96] __asm movups xmm7, xmmword ptr [esp + 112] __asm add esp, 128         \
    __asm pop edx __asm pop ecx
#define G2_EAX_1 __asm pop eax
#define G2_EAX_0 __asm add esp, 4
#define G2_THUNK(NAME, BODY, RETN, KEEPEAX)                                                     \
    extern "C" __declspec(naked) void NAME() {                                                  \
        G2_SAVE __asm lea eax, [esp + 128] __asm push eax __asm call BODY __asm add esp, 4       \
        G2_LOAD G2_EAX_##KEEPEAX __asm ret RETN                                                 \
    }
#define G2_PAIR(I, RETN, KEEPEAX)                                                                 \
    static_assert(RETN == geom2::Fn<I>::pop && RETN == 4 * geom2::Fn<I>::words, "ret N of row " #I); \
    static_assert((KEEPEAX == 1) == (geom2::Fn<I>::kind == geom2::K_VOID || geom2::Fn<I>::kind == geom2::K_ST0), "eax of row " #I); \
    G2_THUNK(g2_entry_r##I, g2_r##I, RETN, KEEPEAX) G2_THUNK(g2_entry_c##I, g2_c##I, RETN, KEEPEAX)
G2_PAIR(0, 0, 1)
G2_PAIR(1, 4, 1)
G2_PAIR(2, 20, 0)
G2_PAIR(3, 12, 0)
G2_PAIR(4, 8, 1)
#if defined(GEOM2_TEST_BREAK) && GEOM2_TEST_BREAK == 1   // offline test: deliberate break, ret 8 instead of ret 4 (static_assert off)
G2_THUNK(g2_entry_r5, g2_r5, 8, 1) G2_THUNK(g2_entry_c5, g2_c5, 8, 1)
#else
G2_PAIR(5, 4, 1)
#endif
G2_PAIR(6, 4, 0)
G2_PAIR(7, 8, 0)
G2_PAIR(8, 16, 0)
G2_PAIR(9, 24, 1)
G2_PAIR(10, 16, 1)
G2_PAIR(11, 0, 0)
#if defined(GEOM2_TEST_BREAK) && GEOM2_TEST_BREAK == 4   // offline test: deliberate break, ret 8 instead of ret 0Ch at 92D000
G2_THUNK(g2_entry_r12, g2_r12, 8, 0) G2_THUNK(g2_entry_c12, g2_c12, 8, 0)
#else
G2_PAIR(12, 12, 0)
#endif
#undef G2_PAIR
#undef G2_THUNK

namespace geom2 {
struct Row { u32 va; const char* name; void (*replace)(); void (*compare)(); uint8_t n; uint8_t prolog[8]; };
// prolog = vanilla bytes (work\ag_rl\NOTES_rl.md = rest_lift rl32_sites prolog), n bytes copied by the trampoline of an exe-original hook
inline const Row kRow[kRows] = {
    {0xB63D50, "Matrix_BuildOrthogonalScaledAffineInverse", &g2_entry_r0, &g2_entry_c0, 6, {0x83, 0xEC, 0x18, 0xD9, 0x42, 0x04}},
    {0x9D7780, "OrientedRect_DistanceToPoint", &g2_entry_r1, &g2_entry_c1, 7, {0x83, 0xEC, 0x20, 0x8B, 0x44, 0x24, 0x24}},
    {0x71CF30, "OrientedRect_ClampPoint", &g2_entry_r2, &g2_entry_c2, 7, {0x83, 0xEC, 0x20, 0xD9, 0x44, 0x24, 0x28}},
    {0x85CDB0, "Geometry_SegmentBoxHit", &g2_entry_r3, &g2_entry_c3, 6, {0x83, 0xEC, 0x24, 0x0F, 0x57, 0xC0}},
    {0x85DF60, "Geometry_SphereTriangleDistance", &g2_entry_r4, &g2_entry_c4, 7, {0x83, 0xEC, 0x30, 0x8B, 0x44, 0x24, 0x34}},
    {0x46FF70, "Geometry_PointSegmentDistance", &g2_entry_r5, &g2_entry_c5, 7, {0x83, 0xEC, 0x3C, 0x8B, 0x44, 0x24, 0x40}},
    {0x470150, "Geometry_PointProjectsOntoSegment", &g2_entry_r6, &g2_entry_c6, 7, {0x83, 0xEC, 0x30, 0x8B, 0x44, 0x24, 0x34}},
    {0x4F4B50, "Segment2f_ClampedClosestPoint", &g2_entry_r7, &g2_entry_c7, 6, {0x83, 0xEC, 0x20, 0x56, 0x8B, 0xF1}},
    {0x4F4520, "Circle2f_IntersectionsByCenters", &g2_entry_r8, &g2_entry_c8, 5, {0x83, 0xEC, 0x28, 0xD9, 0x01}},
    {0x46F940, "Geometry_ClosestPointsBetweenLines", &g2_entry_r9, &g2_entry_c9, 5, {0x83, 0xEC, 0x58, 0xD9, 0x02}},
    // rows 10..12: prologs = rest_lift rl_game32.cpp sites 41 / 11 / 47 (= agent D hook data)
    {0x85E4D0, "Matrix_RotateByAngularVelocity", &g2_entry_r10, &g2_entry_c10, 6, {0x81, 0xEC, 0xCC, 0x01, 0x00, 0x00}},
    {0x480A90, "WeightedIndex_PickBySeed", &g2_entry_r11, &g2_entry_c11, 5, {0x83, 0xEC, 0x08, 0x8B, 0xC1}},
    {0x92D000, "GroundRayMarch", &g2_entry_r12, &g2_entry_c12, 7, {0x83, 0xEC, 0x2C, 0x8B, 0x44, 0x24, 0x34}},
};
static_assert(Fn<0>::va == 0xB63D50 && Fn<1>::va == 0x9D7780 && Fn<2>::va == 0x71CF30 && Fn<3>::va == 0x85CDB0 && Fn<4>::va == 0x85DF60 &&
              Fn<5>::va == 0x46FF70 && Fn<6>::va == 0x470150 && Fn<7>::va == 0x4F4B50 && Fn<8>::va == 0x4F4520 && Fn<9>::va == 0x46F940 &&
              Fn<10>::va == 0x85E4D0 && Fn<11>::va == 0x480A90 && Fn<12>::va == 0x92D000, "row order");
}  // namespace geom2
