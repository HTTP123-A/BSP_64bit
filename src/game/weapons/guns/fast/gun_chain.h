// gun_chain.h - the per-gun chain of one frame as one plain C++ function (claude3 modern_algos_1312 p3, 13/12/2026).
// CHUA THU TRONG GAME. Switch: [fast_guns] enabled (features/fast_guns.cpp). Replaces, in one call without exe round trips:
//   85A270 TurningGun_Update -> 72B2D0 Gun_UpdateBarrelRecoil -> 43FF40 Gun_SyncAnimationToClock
//                            -> 859550 TurningGun_ApplyAnglesToNodes -> B6DB60 x2, vt[38h] = B6DB10 x2 -> 4134F0, B6DA30
// and (node setters) B6DB10 set_local, B6DB70 refresh_world, B6D4D0 compose, B6DA30 invalidate, with SSE.
// The film profile says: nearly all of the time is cache misses on ~14 lines per gun (gun object, mesh -> model -> track
// chain, two scene nodes). So: (1) every gun remembers which gun came after it last time and where its data was; those
// lines are PREFETCHED two guns ahead (hints only: a stale address is harmless, nothing is decided from it);
// (2) sin / cos are kept with the angle bits that made them; (3) a node whose rotation rows already hold the same bytes is
// not written and not invalidated again (proof in SetNodeRotation).
#pragma once
#include <intrin.h>
#include "../../../shared/low32.h"
#include <cmath>
#include <cstdint>
#include <cstring>
#include <algorithm>

namespace fg {
using u8 = uint8_t; using u32 = uint32_t; using i32 = int32_t;

enum : u32 {
    X_REFRESH_WORLD = ::game::exe::fn::node::refreshWorld,      // thiscall(node)
    X_SET_LOCAL = ::game::exe::fn::cameraInput::setLocalMatrix,          // thiscall(node, M), the only vt[38h] in the exe (28 vtables)
    X_GROUP_INVALIDATE = ::game::exe::fn::other::BSP_Transform_InvalidateBoundsAndNotifyGroup,   // thiscall(group): group vt[3Ch]: clear +138h bits 2..5, then the same for its group
    X_NODE_NOTIFY = ::game::exe::fn::other::BSP_Transform_NotifyWorldChanged,        // thiscall(node): node vt[40h]: clear +138h bits 4,5, then its group's vt[3Ch]
    X_WRECK_VIS = ::game::exe::fn::gun::showState, X_SHOW_MESH_HOLDER = ::game::exe::fn::gun::showWreck,   // thiscall(gun)
    X_INVALID_PARAM = ::game::exe::fn::crt::invalidParameter,      // CRT _invalid_parameter_noinfo
    A_CLOCK = ::game::exe::var::gameTime,              // float, animation clock
};
inline u32& U(uintptr_t a) { return *reinterpret_cast<u32*>(a); }   // guest addresses (u32) or a host buffer of the verify (17/12: no 32-bit cut)
inline u8& B(uintptr_t a) { return *reinterpret_cast<u8*>(a); }
inline float& R(uintptr_t a) { return *reinterpret_cast<float*>(a); }
inline u32 bits(float f) { u32 u; memcpy(&u, &f, 4); return u; }
inline u32 Vfn(u32 o, u32 off) { return U(U(o) + off); }
template <class... A> inline void Call(u32 fn, u32 self, A... a) { reinterpret_cast<void(__fastcall*)(u32, u32, A...)>(fn)(self, 0u, a...); }
template <class... A> inline u32 CallI(u32 fn, u32 self, A... a) { return reinterpret_cast<u32(__fastcall*)(u32, u32, A...)>(fn)(self, 0u, a...); }
inline void Pf(u32 a) { _mm_prefetch(reinterpret_cast<const char*>(a), _MM_HINT_T0); }

// ------------------------------------------------------------------ scene node (Transform)
// +30h parent, +34h first child, +3Ch next sibling, +5Ch flags (2 = world valid, 8 = inverse valid), +A0h group,
// +B0h local 4x4, +F0h world 4x4, +138h flags2 (30h = world sphere valid)
inline void InvalidateChildren(u32 node) {   // B6DA30
    for (u32 c = U(node + 0x34); c; c = U(c + 0x3C)) {
        const u32 f = U(c + 0x5C);
        if (!(f & 2)) continue;              // its subtree cannot be valid either
        U(c + 0x138) &= 0xFFFFFFCFu;
        U(c + 0x5C) = f & 0xFFFFFFF5u;
        if (U(c + 0x34)) InvalidateChildren(c);
    }
}
inline void NotifyGroup(u32 g) {             // group->vt[3Ch]()
    while (g) {
        const u32 fn = Vfn(g, 0x3C);
        if (fn != X_GROUP_INVALIDATE) { Call(fn, g); return; }
        U(g + 0x138) &= 0xFFFFFFC3u;
        g = U(g + 0xA0);
    }
}
inline void LocalChanged(u32 node) {         // B6DB10 after the copy
    if (!(B(node + 0x5C) & 0xA)) return;
    const u32 g = U(node + 0xA0);
    U(node + 0x138) &= 0xFFFFFFCFu;
    U(node + 0x5C) = 0;
    NotifyGroup(g);
    InvalidateChildren(node);
}
inline void CopyM44(float* b, u32 s) {       // 4134F0 (loads first: an overlapping copy is never asked for, equal is); b may be a host buffer (64-bit, 17/12)
    const float* a = reinterpret_cast<const float*>(s);
    const __m128 r0 = _mm_loadu_ps(a), r1 = _mm_loadu_ps(a + 4), r2 = _mm_loadu_ps(a + 8), r3 = _mm_loadu_ps(a + 12);
    _mm_storeu_ps(b, r0); _mm_storeu_ps(b + 4, r1); _mm_storeu_ps(b + 8, r2); _mm_storeu_ps(b + 12, r3);
}
inline void CopyM44(u32 d, u32 s) { CopyM44(reinterpret_cast<float*>(static_cast<uintptr_t>(d)), s); }
inline void SetLocal(u32 node, u32 M) {      // B6DB10; B6DAB0 SetLocalPosition passes the node's own matrix: nothing to copy
    if (M != node + 0xB0) CopyM44(node + 0xB0, M);
    LocalChanged(node);
}
inline void ComposeAffine(float* o, u32 L, u32 P) {   // B6D4D0: out = L * P, 4th column 0 0 0 1 (float steps = exe at PC24); o may be a host buffer (64-bit, 17/12)
    const float* l = reinterpret_cast<const float*>(L); const float* p = reinterpret_cast<const float*>(P);
    const __m128 xyz = _mm_castsi128_ps(_mm_set_epi32(0, -1, -1, -1));
    const __m128 p0 = _mm_and_ps(_mm_loadu_ps(p), xyz), p1 = _mm_and_ps(_mm_loadu_ps(p + 4), xyz);
    const __m128 p2 = _mm_and_ps(_mm_loadu_ps(p + 8), xyz), p3 = _mm_and_ps(_mm_loadu_ps(p + 12), xyz);
    __m128 r[4];
    for (int i = 0; i < 4; ++i)
        r[i] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_set1_ps(l[4 * i]), p0), _mm_mul_ps(_mm_set1_ps(l[4 * i + 1]), p1)),
                          _mm_mul_ps(_mm_set1_ps(l[4 * i + 2]), p2));
    r[3] = _mm_add_ps(r[3], p3);
    for (int i = 0; i < 4; ++i) _mm_storeu_ps(o + 4 * i, _mm_and_ps(r[i], xyz));   // the mask also drops 0 * inf = NaN
    o[15] = 1.0f;
}
inline void ComposeAffine(u32 out, u32 L, u32 P) { ComposeAffine(reinterpret_cast<float*>(static_cast<uintptr_t>(out)), L, P); }
inline void RefreshWorld(u32 node) {         // B6DB70
    const u32 p = U(node + 0x30);
    if (p) {
        if (!(B(p + 0x5C) & 2)) RefreshWorld(p);
        ComposeAffine(node + 0xF0, node + 0xB0, p + 0xF0);
    } else {
        CopyM44(node + 0xF0, node + 0xB0);
    }
    U(node + 0x5C) |= 2u;
}

inline void MulM44(u32 out, u32 A, u32 Bm) { // 413920: out = A * B, ((a0*b0 + a1*b1) + a2*b2) + a3*b3; out may be A or B
    const float* a = reinterpret_cast<const float*>(A); const float* b = reinterpret_cast<const float*>(Bm);
    const __m128 b0 = _mm_loadu_ps(b), b1 = _mm_loadu_ps(b + 4), b2 = _mm_loadu_ps(b + 8), b3 = _mm_loadu_ps(b + 12);
    __m128 r[4];
    for (int i = 0; i < 4; ++i)
        r[i] = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_set1_ps(a[4 * i]), b0), _mm_mul_ps(_mm_set1_ps(a[4 * i + 1]), b1)),
                                     _mm_mul_ps(_mm_set1_ps(a[4 * i + 2]), b2)), _mm_mul_ps(_mm_set1_ps(a[4 * i + 3]), b3));
    for (int i = 0; i < 4; ++i) _mm_storeu_ps(reinterpret_cast<float*>(out) + 4 * i, r[i]);
}
// B6E870 set_world. derive = the old B6E7E0, only needed when the parent's inverse is not cached (once per parent and change)
template <class Derive> inline void SetWorld(u32 node, u32 M, Derive derive) {
    if (M != node + 0xF0) CopyM44(node + 0xF0, M);       // B6DAE0 SetWorldPosition passes the node's own world matrix
    NotifyGroup(U(node + 0xA0));
    const u32 p = U(node + 0x30);
    if (!p) CopyM44(node + 0xB0, node + 0xF0);
    else if (B(p + 0x5C) & 8) MulM44(node + 0xB0, node + 0xF0, p + 0x60);
    else derive(node);
    InvalidateChildren(node);
    const u32 fn = Vfn(node, 0x40);
    if (fn == X_NODE_NOTIFY) { U(node + 0x138) &= 0xFFFFFFCFu; NotifyGroup(U(node + 0xA0)); }
    else Call(fn, node);
    U(node + 0x5C) = 2;
}

// ------------------------------------------------------------------ what we remember per gun
struct alignas(64) Rec {
    u32 gun;              // 0 = empty
    Rec* next;            // the gun updated after this one the last time (prefetch only)
    u32 yaw, pitch;       // angle bits that made the four values below (a pure function of them: no invalidation needed)
    float sy, cy, sp, cp; // sin / cos of -yaw, -pitch
    u32 pf[8];            // data addresses of the last update (prefetch only): +360h mesh, its +160h, +Ch model, +130h track, +2Ch;
                          // yaw node, pitch node, barrel records
};
static_assert(sizeof(Rec) == 64, "one cache line");
constexpr u32 kRecs = 8192, kWays = 4;       // hashed by gun address, 4 neighbouring slots; 1,900 guns in the film = 120 KB touched
struct Stats { long long guns, sameAngles, nodes, skipDirty, skipValid, animated, bad, checked; };
struct State { u32 tid, seen; Rec* last; Rec* tab /* kRecs + kWays */; Stats st; bool skipValid; };
extern State g;

inline void RecInit(Rec& r, u32 gun) { r = Rec{}; r.gun = gun; r.sy = r.sp = -0.0f; r.cy = r.cp = 1.0f; }   // = angles 0
__forceinline Rec* Slot(u32 gun) {           // the gun's slot, else the first empty one, else the home slot
    Rec* const h = g.tab + (((gun >> 4) * 0x9E3779B1u) >> 19);
    for (u32 i = 0; i < kWays; ++i) if (h[i].gun == gun || !h[i].gun) return h + i;
    return h;
}
__forceinline void PrefetchGun(const Rec* r) {
    const u32 q = r->gun;
    Pf(q); Pf(q + 0x360); Pf(q + 0x3BC); Pf(q + 0x3F4); Pf(q + 0x480);
    Pf(r->pf[0] + 0x160); Pf(r->pf[1] + 0xC); Pf(r->pf[2] + 0x130); Pf(r->pf[3] + 0x2C); Pf(r->pf[4] + 0x10);
    for (int i = 5; i < 7; ++i) { const u32 n = r->pf[i]; Pf(n); Pf(n + 0x5C); Pf(n + 0xB0); Pf(n + 0xD0); }
    Pf(r->pf[7]);
}
inline u32 Ticks() {                         // = GetTickCount, from KUSER_SHARED_DATA (TickCountMultiplier, TickCount low part)
    return static_cast<u32>((static_cast<unsigned long long>(*reinterpret_cast<volatile u32*>(0x7FFE0320)) * *reinterpret_cast<volatile u32*>(0x7FFE0004)) >> 24);
}
// tmp: used by any thread other than the one that called first (no such caller was seen in the profiles)
__forceinline Rec& Enter(u32 gun, Rec& tmp) {
    ++g.st.guns;
    const u32 tid = __readfsdword(0x24);
    if (tid != g.tid) {                      // rebind only when the owner was silent for 2 s (a loader thread came first)
        if (g.tid && Ticks() - g.seen < 2000) { RecInit(tmp, gun); return tmp; }
        g.tid = tid; g.seen = Ticks();
    } else if (!(g.st.guns & 15)) g.seen = Ticks();
    Rec& r = *Slot(gun);
    if (r.gun != gun) RecInit(r, gun);       // new gun (an old one in this slot loses only its hints and its sin / cos)
    Rec* const last = g.last;
    if (last != &r) { if (last && last->next != &r) last->next = &r; g.last = &r; }
    if (const Rec* a = r.next) if (const Rec* b = a->next) { _mm_prefetch(reinterpret_cast<const char*>(b->next), _MM_HINT_T0); PrefetchGun(b); }   // b->next: our record (host memory)
    return r;
}

// ------------------------------------------------------------------ 43FF40: play the gun model's animation at the clock
inline void SyncAnimation(u32 gun, Rec& r) {
    const u32 mesh = U(gun + 0x360);
    r.pf[0] = mesh;
    if (!mesh) return;
    const u32 inst = U(mesh + 0x160), model = U(inst + 0xC), track = U(model + 0x130);
    r.pf[1] = inst; r.pf[2] = model; r.pf[3] = track;
    if (!track) return;
    const u32 set = U(track + 0x2C);
    r.pf[4] = set;
    if (!U(set + 0x10)) return;
    ++g.st.animated;
    const double len = R(U(set + 0x14));     // B6DC90 -> B77480(0)
    const float t = static_cast<float>(std::fmod(static_cast<double>(R(A_CLOCK)), len));
    Call(Vfn(model, 0x24), model, 0u, t, 1u);
}

// ------------------------------------------------------------------ 72B2D0: visibility of wrecks, animation, recoil
inline void StepBarrel(uintptr_t r, u32 gun, float dt) {   // record: +4 pos, +8 speed, +Ch time, +10h moving
    constexpr float kStep = 0.00833333377f;          // 1/120 s
    if (R(r + 8) == 0.0f) { if (B(r + 0x10)) B(r + 0x10) = 0; return; }
    B(r + 0x10) = 1;
    float t = R(r + 0xC) + dt;
    R(r + 0xC) = t;
    if (!(t >= kStep)) return;
    const u32 cfg = U(gun + 0x3F4);
    do {
        t = R(r + 0xC) - kStep;
        const float v = R(r + 8);
        R(r + 0xC) = t;
        const float p = v + R(r + 4);
        R(r + 4) = p;
        if (0.0f > v) {
            R(r + 8) = v * R(cfg + 0xAC);
            if (R(cfg + 0xB0) >= p) R(r + 8) = R(cfg + 0xB4);
        } else if (p >= 0.0f) {
            R(r + 4) = 0.0f; R(r + 8) = 0.0f; R(r + 0xC) = 0.0f;
        }
    } while (R(r + 0xC) >= kStep);
}
inline i32 Count(u32 b, u32 e, i32 size) { return b ? static_cast<i32>(e - b) / size : 0; }
inline void BaseTick(u32 gun, float dt, Rec& r) {
    if (U(gun + 0x3C0)) {
        const u32 unit = U(gun + 0x3F0);
        if ((B(unit + 0x5D) || (CallI(Vfn(unit, 0x5C), unit, 8u) & 0xFF)) && U(U(gun + 0x3C0) + 0x30)) {
            const u32 node = U(gun + 0x3BC);
            if (!(B(node + 0x5C) & 2)) Call(X_REFRESH_WORLD, node);
            Call(0.0f > R(node + 0x124) ? X_WRECK_VIS : X_SHOW_MESH_HOLDER, gun);
        }
    }
    SyncAnimation(gun, r);
    const u32 b = U(gun + 0x3D4);
    r.pf[7] = b;
    const u32 n = static_cast<u32>(Count(b, U(gun + 0x3D8), 0x14));
    for (u32 i = 0; i < n; ++i) StepBarrel(b + 0x14 * i, gun, dt);
}

// ------------------------------------------------------------------ 859550: yaw / pitch into the two nodes
// The exe writes rotation rows + the node's OWN translation row: the translation never changes. So with equal rotation rows
// the stored matrix is byte for byte the same, and only B6DB10's flag part is left:
//   flags & 0Ah == 0 (world not valid: the ship moved, the usual case): the exe does nothing more. Skipping is identical.
//   flags & 0Ah != 0: the exe throws away world matrix, spheres and the subtree's, which are then computed again from the same
//   local and the same parent. All writers of parent / flags keep "valid world = local * parent world" (B6E010 attach, B6E690,
//   B6DB10, B6E870, B6DA30; only detach B6DFA0 leaves a valid flag with parent 0: excluded here). Nobody gets another value.
inline bool RowsEqual(u32 m, __m128 r0, __m128 r1, __m128 r2) {
    const __m128i* p = reinterpret_cast<const __m128i*>(m);
    const __m128i e = _mm_and_si128(_mm_and_si128(_mm_cmpeq_epi32(_mm_loadu_si128(p), _mm_castps_si128(r0)),
                                                  _mm_cmpeq_epi32(_mm_loadu_si128(p + 1), _mm_castps_si128(r1))),
                                    _mm_cmpeq_epi32(_mm_loadu_si128(p + 2), _mm_castps_si128(r2)));
    return _mm_movemask_epi8(e) == 0xFFFF;
}
enum Skip { WRITE, SAME_DIRTY, SAME_VALID };
inline Skip Judge(u32 node, __m128 r0, __m128 r1, __m128 r2, bool w1) {
    if (!RowsEqual(node + 0xB0, r0, r1, r2) || (w1 && U(node + 0xEC) != 0x3F800000u)) return WRITE;
    const u32 f = U(node + 0x5C);
    if (!(f & 0xA)) return SAME_DIRTY;
    if (g.skipValid && !(f & ~0xAu) && (f & 2) && U(node + 0x30)) return SAME_VALID;
    return WRITE;
}
inline void SetNodeRotation(u32 node, __m128 r0, __m128 r1, __m128 r2, bool w1) {
    ++g.st.nodes;
    const u32 fn = Vfn(node, 0x38);
    if (fn != X_SET_LOCAL) {                 // not in the exe today; keep the virtual call for a foreign class
        alignas(16) float m[16];
        _mm_store_ps(m, r0); _mm_store_ps(m + 4, r1); _mm_store_ps(m + 8, r2); memcpy(m + 12, &R(node + 0xE0), 16);
        if (w1) m[15] = 1.0f;
        Call(fn, node, x32::low32(m));                         // m: on the stack (below 4 GB)
        return;
    }
    switch (Judge(node, r0, r1, r2, w1)) {
    case SAME_DIRTY: ++g.st.skipDirty; return;
    case SAME_VALID: ++g.st.skipValid; return;
    default: break;
    }
    float* m = &R(node + 0xB0);
    _mm_storeu_ps(m, r0); _mm_storeu_ps(m + 4, r1); _mm_storeu_ps(m + 8, r2);
    if (w1) m[15] = 1.0f;
    LocalChanged(node);
}
inline void Trig(u32 gun, Rec& r) {
    const u32 y = U(gun + 0x480), p = U(gun + 0x484);
    if (r.yaw == y && r.pitch == p) { ++g.st.sameAngles; return; }
    if (r.yaw != y) { const double a = -0.0f - R(gun + 0x480); r.sy = (float)std::sin(a); r.cy = (float)std::cos(a); r.yaw = y; }
    if (r.pitch != p) { const double a = -0.0f - R(gun + 0x484); r.sp = (float)std::sin(a); r.cp = (float)std::cos(a); r.pitch = p; }
}
struct Rows { __m128 a, b, c; };
inline Rows YawRows(const Rec& r) { return {_mm_set_ps(0, -0.0f - r.sy, 0, r.cy), _mm_set_ps(0, 0, 1, 0), _mm_set_ps(0, r.cy, 0, r.sy)}; }
inline Rows PitchRows(const Rec& r) { return {_mm_set_ps(0, 0, 0, 1), _mm_set_ps(0, r.sp, r.cp, 0), _mm_set_ps(0, r.cp, -0.0f - r.sp, 0)}; }
inline Rows BothRows(const Rec& r) {         // RotX(-pitch) * RotY(-yaw): guns with one node
    const float ny = -0.0f - r.sy, np = -0.0f - r.sp;
    return {_mm_set_ps(0, ny, 0, r.cy), _mm_set_ps(0, r.sp * r.cy, r.cp, r.sp * r.sy), _mm_set_ps(0, r.cp * r.cy, np, r.cp * r.sy)};
}
inline void ApplyAngles(u32 gun, Rec& r) {
    const u32 ny = U(gun + 0x3BC), np = U(gun + 0x3C8);
    r.pf[5] = ny; r.pf[6] = np;
    if (!ny) return;
    Trig(gun, r);
    if (np) {
        const Rows y = YawRows(r); SetNodeRotation(ny, y.a, y.b, y.c, false);
        const Rows p = PitchRows(r); SetNodeRotation(np, p.a, p.b, p.c, false);
    } else {
        const Rows b = BothRows(r); SetNodeRotation(ny, b.a, b.b, b.c, true);
    }
}

// ------------------------------------------------------------------ entries
inline void Update(u32 gun, float dt) {      // 85A270
    Rec tmp; Rec& r = Enter(gun, tmp);
    BaseTick(gun, dt, r);
    if (0.0f >= dt) return;
    const u32 cls = U(gun + 0x3F4);
    u32 b = U(gun + 0x3D4);
    const u32 n = static_cast<u32>(Count(b, U(gun + 0x3D8), 0x14));
    for (u32 i = 0; i < n; ++i) {            // muzzle / barrel nodes that are recoiling: position = mount + axis * pos
        const u32 mb = U(cls + 0xBC);
        if (i >= static_cast<u32>(Count(mb, U(cls + 0xC0), 12))) Call(X_INVALID_PARAM, 0u);
        const u32 rec = b + 0x14 * i;
        if (!B(rec + 0x10)) continue;
        const u32 mount = mb + 12 * i, node = U(rec);
        const float s = R(rec + 4);
        float v[3];
        for (int k = 0; k < 3; ++k) v[k] = R(mount + 4 * k) + R(node + 0xB0 + 0x20 + 4 * k) * s;
        Call(Vfn(node, 0x2C), node, x32::low32(v));   // v: on the stack (below 4 GB)
    }
    ApplyAngles(gun, r);
}
inline void Recoil(u32 gun, float dt) { Rec tmp; Rec& r = Enter(gun, tmp); BaseTick(gun, dt, r); }                  // 72B2D0
inline void Angles(u32 gun) { Rec r; RecInit(r, gun); ApplyAngles(gun, r); }                                        // 859550
}  // namespace fg
