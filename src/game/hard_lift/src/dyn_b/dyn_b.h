// dyn_b.h - hard_lift group dyn_b (namespace hl::dyn_b): physics world step orchestration. CHUA THU trong game.
//   00C5C540 DYN_PhysicsWorld_Simulate            thiscall(world, float dt)          ret 4
//   00C5BB30 Dyn_World_Substep                    stdcall(world, float dt)           ret 8
//   00C57070 Dyn_Scene_RunCollisionPass           stdcall(scene)                     ret 4
//   00C5A8B0 Dyn_SAPRadixBroadPhaseManager_vslot3 thiscall(sap)                      ret 0
// Profiler (global 0x109E9F8): scope = node from slot [P+off] (or AppendChild 0xC50390, ESI = [P+4]),
//   node[0] = [P+4], [P+4] = node, start = rdtsc; end: d = rdtsc - start, node[0x38] += d (u64), node[0x30] = d,
//   node[0x40]++, [P+4] = [[P+4]].
// rdtsc: Game32 uses __rdtsc(); the harness Env reads a deterministic counter at kTscCell (u64, += u32 step at +8),
//   the Unicorn side hooks every rdtsc of these 4 functions with the same counter (test/cases_dyn_b.py).
// Leaf children inlined (no observable effect besides the value): BSP_Math_AbsFloat 0x401170 (fabs of a float),
//   _memset 0xBF79F0 and _chkstk 0xBF9410 on the local radix histogram (vslot3).
#pragma once
#include "hl_core.h"
#if defined(_MSC_VER)
#include <intrin.h>
#endif
namespace hl {
namespace dyn_b {

constexpr u32 kProf = 0x109E9F8;     // Dyn profiler (current node at +4, scope slots +0x10..)
constexpr u32 kSched = 0x109E9FC;    // task manager (+0xC profiler root holder, +0x10 scheduler)
constexpr u32 kTscCell = 0x109EA00;  // HARNESS ONLY: deterministic rdtsc counter (u64) + step (u32 at +8)

template <class E> inline u64 tsc(E&) { return __rdtsc(); }
inline u64 tsc(HarnessEnv& e) {
    u64 v = e.r64(kTscCell) + (u64)e.r32(kTscCell + 8);
    e.w64(kTscCell, v);
    return v;
}

// scope begin (inline pattern): returns node; caller takes tsc() right after
template <class E> inline u32 prof_node(E& e, u32 off, u32 name, u32 id) {
    u32 P = e.r32(kProf);
    const u32 slot = P + off;
    if (e.r32(slot) == 0) {
        const u32 a[2] = {name, id};
        const u32 n = e.callx(0xC50390, Regs{0, 0, 0, 0, e.r32(P + 4), 0}, a, 2, RET_EAX).eax;
        P = e.r32(kProf);
        e.w32(slot, n);
    }
    const u32 node = e.r32(slot);
    e.w32(node, e.r32(P + 4));
    e.w32(P + 4, node);
    return node;
}

template <class E> inline void prof_end(E& e, u32 node, u64 start) {
    const u64 d = tsc(e) - start;
    e.w64(node + 0x38, e.r64(node + 0x38) + d);
    e.w32(node + 0x30, (u32)d);
    e.w32(node + 0x34, (u32)(d >> 32));
    e.w32(node + 0x40, e.r32(node + 0x40) + 1);
    const u32 P = e.r32(kProf);
    e.w32(P + 4, e.r32(e.r32(P + 4)));
}

// ------------------------------------------------------------------ 00C5C540 DYN_PhysicsWorld_Simulate
template <class R, class E>
void simulate_c5c540(E& e, u32 world, u32 dtb) {
    const u32 holder = e.r32(e.r32(kSched) + 0xC);
    const u32 root = e.r32(holder);
    for (u32 p = e.r32(root + 4); p != e.r32(root + 4) + e.r32(root + 8) * 4; p += 4)
        call_v(e, 0xC321B0, e.r32(p), {});                            // Dyn_Profiler_ResetCounterTree
    e.w32(root + 0x38, 0);
    e.w32(root + 0x3C, 0);
    e.w32(root + 0x40, 0);
    e.w32(holder + 8, e.r32(holder + 8) + 1);
    const u32 node = prof_node(e, 0x10, 0xD79F18, 1);
    const u64 t0 = tsc(e);
    (void)tsc(e);                                                      // second rdtsc, only EDX kept (unused)
    e.w32(world + 0x2C, e.r32(world + 0x2C) + 1);
    call_v(e, 0xC4D980, world, {});                                   // Dyn_World_FlushPendingBodyRemovals
    for (u32 n = e.r32(world + 0x204); n != world + 0x208; n = e.r32(n + 0x84)) {
        const u32 d = e.r32(n + 4) + 0x84;
        for (u32 k = 0; k < 12; ++k) e.w32(d + 4 * k, e.r32(n + 8 + 4 * k));   // rep movsd
    }
    u32 cnt = e.r32(world + 0x34);
    const float acc = F<R>(L<R>(fb(dtb)) + L<R>(e.rf(world + 0x48)));
    e.wf(world + 0x48, acc);
    u32 hb = xcopy(e.r32(world));                                     // fld [world] / fstp / fld
    if (acc > fb(hb)) {
        for (;;) {
            if (cnt == 0) goto done;
            call_v(e, 0xC5BB30, 0, {world, hb});                      // Dyn_World_Substep(world, h)
            hb = xcopy(e.r32(world));
            --cnt;
            e.wf(world + 0x48, F<R>(L<R>(e.rf(world + 0x48)) - L<R>(fb(hb))));
            const float h2 = e.rf(world), a2 = e.rf(world + 0x48);
            if (!(a2 > h2)) break;
        }
    }
    if (cnt != 0) {
        const u32 ab = xcopy(e.r32(world + 0x48));
        if ((double)fb(ab) > 4.9999998736893758e-05) call_v(e, 0xC5BB30, 0, {world, ab});
    }
done:
    e.wf(world + 0x48, 0.0f);
    prof_end(e, node, t0);
}

// ------------------------------------------------------------------ 00C5BB30 Dyn_World_Substep
// contact transform: r = M(3x4 at +8) * (x, y, z) + t, one x87 rounding per op
template <class R, class E>
inline void xform(E& e, u32 out, u32 M, float x, float y, float z) {
    const R X = (R)x, Y = (R)y, Z = (R)z;
    const float rx = F<R>(((R)e.rf(M + 0x08) * X + (R)e.rf(M + 0x14) * Y + (R)e.rf(M + 0x20) * Z) + (R)e.rf(M + 0x2C));
    const float ry = F<R>(((R)e.rf(M + 0x0C) * X + (R)e.rf(M + 0x18) * Y + (R)e.rf(M + 0x24) * Z) + (R)e.rf(M + 0x30));
    const float rz = F<R>(((R)e.rf(M + 0x10) * X + (R)e.rf(M + 0x1C) * Y + (R)e.rf(M + 0x28) * Z) + (R)e.rf(M + 0x34));
    e.wf(out, rx);
    e.wf(out + 4, ry);
    e.wf(out + 8, rz);
}

template <class R, class E>
void substep_c5bb30(E& e, const Regs& r, u32 world, u32 dtb) {
    {
        const u32 a[1] = {xcopy(dtb)};
        e.callx(0xC41550, Regs{0, r.ecx, 0, 0, world, 0}, a, 1, RET_VOID);   // Dyn_World_IntegrateVelocities (ESI)
    }
    call_v(e, 0xC57070, 0, {e.r32(world + 0x444)});                   // Dyn_Scene_RunCollisionPass
    const u32 node = prof_node(e, 0x64, 0xD79F24, 0x16);
    const u64 t0 = tsc(e);
    call_v(e, 0xC4B610, 0, {world + 0x448});                          // Dyn_World_CreateContactGroups
    prof_end(e, node, t0);
    const u32 mode = e.r32(world + 0x10);
    if (mode == 0 || mode == 1) {
        const bool A = mode == 0;
        const u32 n = e.r32(world + 0x458);
        if (n != 0) {
            // exe frame: [esp+4C] start lo, [50] hi, [5C] node; Dyn_ProfileScope_Enter(EAX=0x18, EDI=&frame) rewrites them
            const u32 m = e.local_mark();
            const u32 fr = e.local(0x20);
            e.w32(fr, (u32)t0);
            e.w32(fr + 4, (u32)(t0 >> 32));
            e.w32(fr + 0x10, node);
            {
                const u32 a[1] = {0xD79F34};
                e.callx(0xC57020, Regs{0x18, 0, 0, 0, 0, fr}, a, 1, RET_EAX);   // Dyn_ProfileScope_Enter
            }
            const i32 th = (i32)e.r32(world + (A ? 0x460 : 0x478)), nn = (i32)n;
            const i32 T = th < nn ? th : nn;
            const i32 q = nn / T;
            const u32 toff = A ? 0x45C : 0x474;
            i32 start = 0;
            for (i32 k = 0; k < T - 1; ++k) {
                const u32 t = e.r32(world + toff) + (u32)k * 0x18;
                e.w32(t + 0xC, (u32)start);
                e.w32(t + 0x10, (u32)(q + start - 1));
                e.w32(t + 0x14, dtb);                                     // movss: raw bits
                start += q;
            }
            const u32 last = e.r32(world + toff) + (u32)(T - 1 > 0 ? T - 1 : 0) * 0x18;
            e.w32(last + 0x10, n - 1);
            e.w32(last + 0xC, (u32)start);
            e.w32(last + 0x14, dtb);
            const u32 sch = e.r32(e.r32(kSched) + 0x10);
            {
                const u32 a[1] = {(u32)T};
                e.callx(0xC33140, Regs{e.r32(world + (A ? 0x468 : 0x480)), sch, 0, 0, sch, 0}, a, 1, RET_VOID);
            }
            const u64 st = (u64)e.r32(fr) | ((u64)e.r32(fr + 4) << 32);
            prof_end(e, e.r32(fr + 0x10), st);
            e.local_release(m);
        }
        const u32 cs = e.r32(world + 0x24);
        if (cs != 0) {
            u32 buf = 0;
            const i32 c4 = (i32)(e.r32(e.r32(e.r32(world + 0x444) + 0xB0) + 0x1D0) * 4u);
            if (c4 > 0) {
                const u64 pr = (u64)(u32)c4 * 0x58u;
                buf = call_i(e, 0xBF55BE, 0, {(pr >> 32) ? 0xFFFFFFFFu : (u32)pr});   // operator new
            }
            u32 idx = 0;
            for (u32 nd = e.r32(e.r32(e.r32(world + 0x444) + 0xB0) + 0xEC);
                 nd != e.r32(e.r32(world + 0x444) + 0xB0) + 0xF0; nd = e.r32(nd + 0xDC)) {
                for (i32 j = 0; j < (i32)e.r32(nd + 0xC8); ++j, ++idx) {
                    const u32 rec = buf + idx * 0x58;
                    const u32 c = nd + 0x1C + (u32)j * 0x30;
                    xform<R>(e, rec, e.r32(nd + 0xCC), e.rf(c - 8), e.rf(c - 4), e.rf(c));
                    xform<R>(e, rec + 0xC, e.r32(nd + 0xD0), e.rf(c + 4), e.rf(c + 8), e.rf(c + 0xC));
                    e.w32(rec + 0x18, e.r32(c - 0x14));
                    e.w32(rec + 0x1C, e.r32(c - 0x10));
                    e.w32(rec + 0x20, e.r32(c - 0xC));
                    const R s = (R)e.rf(c + 0x10);
                    e.wf(rec + 0x24, F<R>(s * (R)e.rf(c - 0x14)));
                    e.wf(rec + 0x28, F<R>(s * (R)e.rf(c - 0x10)));
                    e.wf(rec + 0x2C, F<R>(s * (R)e.rf(c - 0xC)));
                    const R ns = (R)(-e.rf(c + 0x10));
                    e.wf(rec + 0x30, F<R>(ns * (R)e.rf(c - 0x14)));
                    e.wf(rec + 0x34, F<R>(ns * (R)e.rf(c - 0x10)));
                    e.wf(rec + 0x38, F<R>(ns * (R)e.rf(c - 0xC)));
                    for (u32 k = 0x3C; k <= 0x50; k += 4) e.w32(rec + k, 0);
                }
            }
            const u32 cs2 = e.r32(world + 0x24);
            const u32 a[2] = {buf, idx};
            e.call(vfn(e, cs2, 0), cs2, a, 2, RET_VOID);                  // solver vslot0(records, count), ret 8
            if (buf) call_v(e, 0xBF6989, 0, {buf});                      // free
        }
    }
    {
        const u32 n2 = prof_node(e, 0x78, 0xD79F3C, 0x1B);
        const u64 t2 = tsc(e);
        const u32 a[1] = {xcopy(dtb)};
        e.callx(0xC5B1B0, Regs{0, 0, 0, world, 0, 0}, a, 1, RET_VOID);   // Dyn_World_IntegratePositions (EBX)
        prof_end(e, n2, t2);
    }
    const u32 n3 = prof_node(e, 0x7C, 0xD79F4C, 0x1C);
    const u64 t3 = tsc(e);
    call_v(e, 0xC4B550, 0, {world + 0x448});                          // Dyn_World_SleepContactGroups
    prof_end(e, n3, t3);
}

// ------------------------------------------------------------------ 00C57070 Dyn_Scene_RunCollisionPass
template <class R, class E>
void body_aabb(E& e, u32 b) {
    const R H = (R)0.5;
    const float mnx = e.rf(b + 0x38), mny = e.rf(b + 0x3C), mnz = e.rf(b + 0x40);
    const float mxx = e.rf(b + 0x44), mxy = e.rf(b + 0x48), mxz = e.rf(b + 0x4C);
    const float cx = F<R>((R)F<R>((R)mnx + (R)mxx) * H);
    const float cy = F<R>((R)F<R>((R)mxy + (R)mny) * H);
    const float cz = F<R>((R)F<R>((R)mxz + (R)mnz) * H);
    const float hx = F<R>((R)F<R>((R)mxx - (R)mnx) * H);
    const float hy = F<R>((R)F<R>((R)mxy - (R)mny) * H);
    const float hz = F<R>(H * (R)F<R>((R)mxz - (R)mnz));
    float m[9];
    for (int k = 0; k < 9; ++k) m[k] = e.rf(b + 8 + 4 * k);          // M8 Mc M10 M14 M18 M1c M20 M24 M28
    const float wx = F<R>(((R)m[0] * cx + (R)m[3] * cy + (R)m[6] * cz) + (R)e.rf(b + 0x2C));
    const float wy = F<R>(((R)m[1] * cx + (R)m[4] * cy + (R)m[7] * cz) + (R)e.rf(b + 0x30));
    const float wz = F<R>(((R)m[2] * cx + (R)m[5] * cy + (R)m[8] * cz) + (R)e.rf(b + 0x34));
    float a[9];
    for (int k = 0; k < 9; ++k) a[k] = std::fabs(m[k]);               // BSP_Math_AbsFloat x9 (inlined)
    const float ex = F<R>(((R)a[3] * hy + (R)hx * a[0]) + (R)a[6] * hz);
    const float ey = F<R>(((R)a[1] * hx + (R)a[4] * hy) + (R)a[7] * hz);
    const float ez = F<R>(((R)hx * a[2] + (R)a[5] * hy) + (R)a[8] * hz);
    const u32 o = e.r32(b + 0x60) + 4;
    e.wf(o, F<R>((R)wx - (R)ex));
    e.wf(o + 4, F<R>((R)wy - (R)ey));
    e.wf(o + 8, F<R>((R)wz - (R)ez));
    e.wf(o + 0xC, F<R>((R)wx + (R)ex));
    e.wf(o + 0x10, F<R>((R)wy + (R)ey));
    e.wf(o + 0x14, F<R>((R)wz + (R)ez));
}

template <class R, class E>
void collision_pass_c57070(E& e, u32 scene) {
    const u32 n1 = prof_node(e, 0x14, 0xD79D50, 2);
    const u64 t1 = tsc(e);
    const u32 n2 = prof_node(e, 0x18, 0xD79D58, 3);
    const u64 t2 = tsc(e);
    for (u32 b = e.r32(e.r32(scene + 0xA8) + 0x204); b != e.r32(scene + 0xA8) + 0x208; b = e.r32(b + 0x84)) {
        const u32 fl = e.r32(b + 0x50);
        if (!(fl & 8) || (fl & 0x10)) continue;
        body_aabb<R>(e, b);
    }
    {
        const u32 n3 = prof_node(e, 0x1C, 0xD79D64, 4);
        const u64 t3 = tsc(e);
        const u32 bp = e.r32(scene + 0xAC);
        e.call(vfn(e, bp, 0xC), bp, nullptr, 0, RET_VOID);            // broad phase vslot3 (update)
        prof_end(e, n3, t3);
    }
    prof_end(e, n2, t2);
    {
        const u32 n4 = prof_node(e, 0x44, 0xD79D78, 0xE);
        const u64 t4 = tsc(e);
        call_v(e, 0xC549D0, 0, {e.r32(scene + 0xB0)});              // Dyn_Scene_UpdateManifolds
        prof_end(e, n4, t4);
    }
    u32 bp = e.r32(scene + 0xAC);
    const u32 cnt = e.call(vfn(e, bp, 0x10), bp, nullptr, 0, RET_EAX).eax;   // pair count
    e.w32(scene + 0xDC, 0);
    u32 nkeep = 0;
    if (cnt != 0) {
        const u32 n5 = prof_node(e, 0x48, 0xD79D88, 0xF);
        const u64 t5 = tsc(e);
        const u32 n6 = prof_node(e, 0x4C, 0xD79D98, 0x10);
        const u64 t6 = tsc(e);
        if (cnt > e.r32(scene + 0xB8)) {
            if (cnt > e.r32(scene + 0xBC)) {
                e.w32(scene + 0xBC, cnt);
                const u32 nb = call_i(e, 0xBF55BE, 0, {cnt * 4});       // operator new
                for (u32 i = 0; i < e.r32(scene + 0xB8); ++i)
                    if (nb + 4 * i) e.w32(nb + 4 * i, e.r32(e.r32(scene + 0xB4) + 4 * i));
                const u32 old = e.r32(scene + 0xB4);
                if (old) call_v(e, 0xBF6989, 0, {old});                // free
                e.w32(scene + 0xB4, nb);
            }
            for (u32 i = e.r32(scene + 0xB8); i < cnt; ++i) {
                const u32 p = e.r32(scene + 0xB4) + 4 * i;
                if (p) e.w32(p, 0);
            }
        }
        e.w32(scene + 0xB8, cnt);
        bp = e.r32(scene + 0xAC);
        u32 pair = e.call(vfn(e, bp, 0x14), bp, nullptr, 0, RET_EAX).eax;   // first pair
        if ((i32)cnt > 0) {
            for (u32 k = cnt; k != 0; --k) {
                const u32 b2 = e.r32(e.r32(pair + 4)), b1 = e.r32(e.r32(pair));
                if (!((e.r32(b2 + 0x50) & e.r32(b1 + 0x50)) & 0x10)) {
                    e.w32(e.r32(scene + 0xB4) + 4 * nkeep, pair);
                    ++nkeep;
                }
                bp = e.r32(scene + 0xAC);
                const u32 a[1] = {pair};
                pair = e.call(vfn(e, bp, 0x18), bp, a, 1, RET_EAX).eax;   // next pair, ret 4
            }
        }
        prof_end(e, n6, t6);
        if (nkeep != 0) {
            const i32 th = (i32)e.r32(scene + 0xC4), nk = (i32)nkeep;
            const i32 T = th < nk ? th : nk;
            const i32 q = nk / T;
            i32 start = 0;
            for (i32 k = 0; k < T - 1; ++k) {
                const u32 t = e.r32(scene + 0xC0) + (u32)k * 0x14;
                e.w32(t + 0xC, (u32)start);
                e.w32(t + 0x10, (u32)(q + start - 1));
                start += q;
            }
            const u32 last = e.r32(scene + 0xC0) + (u32)(T - 1 > 0 ? T - 1 : 0) * 0x14;
            e.w32(last + 0xC, (u32)start);
            e.w32(last + 0x10, nkeep - 1);
            const u32 sch = e.r32(e.r32(kSched) + 0x10);
            const u32 a[1] = {(u32)T};
            e.callx(0xC33140, Regs{e.r32(scene + 0xCC), e.r32(kSched), 0, 0, sch, 0}, a, 1, RET_VOID);
        }
        prof_end(e, n5, t5);
    }
    call_v(e, 0xC35480, 0, {scene});                                  // Dyn_Scene_DispatchContactEvents
    prof_end(e, n1, t1);
}

// ------------------------------------------------------------------ 00C5A8B0 Dyn_SAPRadixBroadPhaseManager_vslot3
inline u32 flipkey(u32 u) { return u ^ ((0u - (u >> 31)) | 0x80000000u); }

template <class R, class E>
void sap_vslot3_c5a8b0(E& e, u32 o) {
    const i32 n = (i32)e.r32(o + 8);
    i32 i = 0;
    if (n >= 4) {
        do {
            for (i32 j = 0; j < 4; ++j) {
                const u32 ent = e.r32(o + 4) + (u32)(i + j) * 8;
                u32 v = e.r32(e.r32(ent + 4) + e.r32(o + 0x28) * 4 + 4);
                if (j < 3) v = xcopy(v);                                 // fld/fstp (3 of 4), movss (4th)
                e.w32(ent, flipkey(v));
            }
            i += 4;
        } while (i < n - 3);
    }
    for (; i < n; ++i) {
        const u32 ent = e.r32(o + 4) + (u32)i * 8;
        e.w32(ent, flipkey(e.r32(e.r32(ent + 4) + e.r32(o + 0x28) * 4 + 4)));
    }
    const u32 un = (u32)n;
    if (un > e.r32(o + 0x14) && un > e.r32(o + 0x18)) {
        e.w32(o + 0x18, un);
        const u32 nb = call_i(e, 0xBF55BE, 0, {un * 8});
        for (u32 k = 0; k < e.r32(o + 0x14); ++k)
            if (nb + 8 * k) {
                const u32 s = e.r32(o + 0x10) + 8 * k;
                e.w32(nb + 8 * k, e.r32(s));
                e.w32(nb + 8 * k + 4, e.r32(s + 4));
            }
        const u32 old = e.r32(o + 0x10);
        if (old) call_v(e, 0xBF6989, 0, {old});
        e.w32(o + 0x10, nb);
    }
    e.w32(o + 0x14, un);
    // ---- radix sort (4 x 8 bit) keys <-> temp
    {
        const u32 nA = prof_node(e, 0x30, 0xD79C80, 9);
        const u64 tA = tsc(e);
        const u32 keys = e.r32(o + 4), tmp = e.r32(o + 0x10);
        u32 h[256][4];
        std::memset(h, 0, sizeof(h));                                   // _memset (inlined)
        for (i32 c = 0; c < n; ++c) {
            const u32 k = e.r32(keys + 8 * c);
            ++h[k & 0xFF][0];
            ++h[(k >> 8) & 0xFF][1];
            ++h[(k >> 16) & 0xFF][2];
            ++h[k >> 24][3];
        }
        u32 s[4] = {0, 0, 0, 0};
        for (int v = 0; v < 256; ++v)
            for (int b = 0; b < 4; ++b) {
                const u32 c = h[v][b];
                h[v][b] = s[b];
                s[b] += c;
            }
        for (int pass = 0; pass < 4 && n > 0; ++pass) {
            const u32 src = (pass & 1) ? tmp : keys, dst = (pass & 1) ? keys : tmp;
            for (i32 c = 0; c < n; ++c) {
                const u32 a = src + 8 * c;
                const u32 k = e.r32(a);
                const u32 pos = h[(k >> (8 * pass)) & 0xFF][pass]++;
                e.w32(dst + pos * 8, k);
                e.w32(dst + pos * 8 + 4, e.r32(a + 4));
            }
        }
        prof_end(e, nA, tA);
    }
    // ---- sweep: pairs + axis variance
    const u32 nB = prof_node(e, 0x34, 0xD79C88, 0xA);
    const u64 tB = tsc(e);
    if (e.r32(o + 0x20) != 0) e.w32(o + 0x20, 0);
    float Sx = 0, Sy = 0, Sz = 0, Qx = 0, Qy = 0, Qz = 0;
    for (i32 ii = 0; ii < n; ++ii) {
        const u32 nC = prof_node(e, 0x38, 0xD79C94, 0xB);
        const u64 tC = tsc(e);
        e.w16(e.r32(e.r32(o + 4) + (u32)ii * 8 + 4) + 0x20, (u16)ii);
        const u32 b = e.r32(e.r32(o + 4) + (u32)ii * 8 + 4) + 4;       // b[0..2] min, b[3..5] max
        const R H = (R)0.5;
        const float cx = F<R>((R)F<R>((R)e.rf(b) + (R)e.rf(b + 0xC)) * H);
        const float cy = F<R>((R)F<R>((R)e.rf(b + 0x10) + (R)e.rf(b + 4)) * H);
        const float cz = F<R>(H * (R)F<R>((R)e.rf(b + 0x14) + (R)e.rf(b + 8)));
        Sx = F<R>((R)cx + (R)Sx);
        Sy = F<R>((R)cy + (R)Sy);
        Sz = F<R>((R)cz + (R)Sz);
        Qx = F<R>((R)cx * (R)cx + (R)Qx);
        Qy = F<R>((R)cy * (R)cy + (R)Qy);
        Qz = F<R>((R)cz * (R)cz + (R)Qz);
        for (i32 j = ii + 1; j < n; ++j) {
            const u32 pj = e.r32(e.r32(o + 4) + (u32)j * 8 + 4) + 4;
            const u32 ax = e.r32(o + 0x28);
            if (e.rf(pj + ax * 4) > e.rf(b + ax * 4 + 0xC)) break;     // sorted: no later overlap on axis
            const u32 nD = prof_node(e, 0x3C, 0xD79CA4, 0xC);
            const u64 tD = tsc(e);
            const bool sep = e.rf(pj) > e.rf(b + 0xC) || e.rf(pj + 4) > e.rf(b + 0x10) ||
                             e.rf(pj + 8) > e.rf(b + 0x14) || e.rf(b) > e.rf(pj + 0xC) ||
                             e.rf(b + 4) > e.rf(pj + 0x10) || e.rf(b + 8) > e.rf(pj + 0x14);
            if (!sep) {
                const u32 nE = prof_node(e, 0x40, 0xD79CB8, 0xD);
                const u64 tE = tsc(e);
                const u32 pjo = e.r32(e.r32(o + 4) + (u32)j * 8 + 4), pio = e.r32(e.r32(o + 4) + (u32)ii * 8 + 4);
                const u32 lo = pio < pjo ? pio : pjo, hi = pio < pjo ? pjo : pio;
                if (e.r32(o + 0x20) == e.r32(o + 0x24)) {
                    const u32 cap = e.r32(o + 0x24) * 2 + 2;
                    e.w32(o + 0x24, cap);
                    const u32 nb = call_i(e, 0xBF55BE, 0, {cap * 8});
                    for (u32 k = 0; k < e.r32(o + 0x20); ++k)
                        if (nb + 8 * k) {
                            const u32 s = e.r32(o + 0x1C) + 8 * k;
                            e.w32(nb + 8 * k, e.r32(s));
                            e.w32(nb + 8 * k + 4, e.r32(s + 4));
                        }
                    const u32 old = e.r32(o + 0x1C);
                    if (old) call_v(e, 0xBF6989, 0, {old});
                    e.w32(o + 0x1C, nb);
                }
                const u32 p = e.r32(o + 0x1C) + e.r32(o + 0x20) * 8;
                if (p) {
                    e.w32(p, lo);
                    e.w32(p + 4, hi);
                }
                e.w32(o + 0x20, e.r32(o + 0x20) + 1);
                prof_end(e, nE, tE);
            }
            prof_end(e, nD, tD);
        }
        prof_end(e, nC, tC);
    }
    e.w32(o + 0x28, 0);
    float v[3];
    v[0] = F<R>((R)Qx - (R)Sx * (R)Sx);
    v[1] = F<R>((R)Qy - (R)Sy * (R)Sy);
    v[2] = F<R>((R)Qz - (R)Sz * (R)Sz);
    if (v[1] > v[0]) e.w32(o + 0x28, 1);
    if (v[2] > v[e.r32(o + 0x28)]) e.w32(o + 0x28, 2);
    prof_end(e, nB, tB);
}

}  // namespace dyn_b
}  // namespace hl
