// dyn_a.h - hard_lift group dyn_a (namespace hl::dyn_a): physics SAP broad phase. CHUA THU trong game.
//
// Shared radix sort: 4 stable LSD passes on the low/high bytes of a u32 key, 8-byte records (key, value), histogram
// h[256][4] (byte b, column c = h[b*4+c]), exclusive prefix per column. Float keys are made sortable with
// flip(u) = u ^ (sign ? 0xFFFFFFFF : 0x80000000) (all 4 exe copies compute exactly this per byte).
// Scratch arrays that the exe keeps on its own stack (alloca / frame) live in host std::vector here: they are never
// seen by a child call, so only the exe-memory arrays are written through the Env (same final contents, same order
// of passes).
#pragma once
#include "hl_core.h"
#include <vector>
namespace hl {
namespace dyn_a {

inline u32 flip(u32 u) { return u ^ ((u >> 31) ? 0xFFFFFFFFu : 0x80000000u); }

// dword array in exe memory
template <class E>
struct MemArr {
    E* e;
    u32 base;
    u32 get(u32 i) { return e->r32(base + 4u * i); }
    void set(u32 i, u32 v) { e->w32(base + 4u * i, v); }
};
// dword array on the host (exe stack scratch)
struct VecArr {
    std::vector<u32>* v;
    u32 get(u32 i) { return i < v->size() ? (*v)[i] : 0u; }
    void set(u32 i, u32 x) {
        if (i >= v->size()) v->resize((size_t)i + 1, 0u);
        (*v)[i] = x;
    }
};
// either (Batch: alloca <= 0x400 bytes -> host, else malloc'd exe heap)
template <class E>
struct AnyArr {
    E* e;
    u32 base;               // exe address of the data (heap path)
    std::vector<u32>* v;    // host path when non-null
    u32 get(u32 i) { return v ? VecArr{v}.get(i) : e->r32(base + 4u * i); }
    void set(u32 i, u32 x) {
        if (v) VecArr{v}.set(i, x);
        else e->w32(base + 4u * i, x);
    }
};

// histogram of n records of src (key = dword 2i, flipped when fl), then exclusive prefix per column
template <class S>
inline void rhist(S& src, i32 n, u32* h, bool fl) {
    std::memset(h, 0, 1024 * 4);
    for (i32 i = 0; i < n; ++i) {
        u32 k = src.get(2u * (u32)i);
        if (fl) k = flip(k);
        h[(k & 0xFFu) * 4 + 0]++;
        h[((k >> 8) & 0xFFu) * 4 + 1]++;
        h[((k >> 16) & 0xFFu) * 4 + 2]++;
        h[(k >> 24) * 4 + 3]++;
    }
    u32 s[4] = {0, 0, 0, 0};
    for (u32 b = 0; b < 256; ++b)
        for (u32 c = 0; c < 4; ++c) {
            u32 t = h[b * 4 + c];
            h[b * 4 + c] = s[c];
            s[c] += t;
        }
}
// one pass: returns the position of the last record (exe eax after the 0x40BB10 tail loop)
template <class S, class D>
inline u32 rpass(S& src, D& dst, i32 n, u32* h, int col, bool fl) {
    u32 pos = 0;
    for (i32 i = 0; i < n; ++i) {
        const u32 si = 2u * (u32)i;
        u32 k = src.get(si);
        if (fl) k = flip(k);
        pos = h[((k >> (8 * col)) & 0xFFu) * 4 + col]++;
        dst.set(2u * pos, src.get(si));
        dst.set(2u * pos + 1u, src.get(si + 1u));
    }
    return pos;
}
// a -> b -> a -> b -> a (result in a)
template <class A, class B>
inline u32 rsort(A& a, B& b, i32 n, bool fl) {
    u32 h[1024];
    rhist(a, n, h, fl);
    rpass(a, b, n, h, 0, fl);
    rpass(b, a, n, h, 1, fl);
    rpass(a, b, n, h, 2, fl);
    return rpass(b, a, n, h, 3, fl);
}

// ------------------------------------------------------------------------------------------------------------------
// 0040BB10 DYN_RadixSort_FloatKey: ESI = data (count x {float key, u32}), ECX = temp (same size), [esp+4] = count
// (signed). ret 4. Sorted ascending by float key (sign-flip order), stable; result in data, temp holds pass 2.
// EAX at ret (exe tail loops): count<=0 -> 0; count%4==0 -> count; else position of the last record in pass 3.
template <class E>
u32 radix_sort_40bb10(E& e, u32 data, u32 tmp, u32 count) {
    const i32 n = (i32)count;
    MemArr<E> a{&e, data}, b{&e, tmp};
    const u32 last = rsort(a, b, n, true);
    if (n <= 0) return 0;
    if ((n & 3) != 0) return last;
    return (u32)n;
}

// ------------------------------------------------------------------------------------------------------------------
// 00C4C2A0 DYN_SAPBroadPhaseManager2_InsertPending: ESI = manager (custom), no stack args, ret 0.
// For each pending handle (count +0x240, array +0x23C): AllocateAxisEndpoints x3 (thiscall), InsertAxisEndpoints
// axis 0/1 (EAX = handle, ECX = axis, push manager), MoveAxisEndpoints(mgr, h, 2), h+0x38 = 1. count = 0.
// EAX at ret = last MoveAxisEndpoints result (entry EAX when nothing pending).
template <class E>
u32 insert_pending_c4c2a0(E& e, u32 mgr, u32 eax_in, u32 ebx_in) {
    u32 eax = eax_in;
    if (e.r32(mgr + 0x240u) != 0) {
        u32 i = 0;
        do {
            const u32 h = e.r32(e.r32(mgr + 0x23Cu) + 4u * i);
            call_v(e, 0xC36C30, mgr, {h, 0u});
            call_v(e, 0xC36C30, mgr, {h, 1u});
            call_v(e, 0xC36C30, mgr, {h, 2u});
            {
                const u32 a[1] = {mgr};
                e.callx(0xC36E20, Regs{h, 0u, 0u, ebx_in, mgr, h}, a, 1, RET_EAX);
                e.callx(0xC36E20, Regs{h, 1u, 0u, ebx_in, mgr, h}, a, 1, RET_EAX);
            }
            eax = call_i(e, 0xC4BE10, 1u, {mgr, h, 2u});
            ++i;
            e.w8(h + 0x38u, 1);
        } while (i < e.r32(mgr + 0x240u));
    }
    e.w32(mgr + 0x240u, 0);
    return eax;
}

// ------------------------------------------------------------------------------------------------------------------
// 00C40140 DYN_SAPBroadPhaseManager2_BatchPending: ECX = manager, ret 0. EAX = 0 (nothing pending) or mgr+0x24.
// Manager: +0x130/+0x134 and +0x1E4/+0x1E8 handle lists (next +0x4C, clears +0x40); axis a at ax = mgr+0x24+0x34a:
// node pool {blocks[] -0x20, count -0x1C, cap -0x18, free -0x14}, head sentinel ax-0x10, tail sentinel ax (prev +8,
// next +0xC), endpoint count ax+0x10. Endpoint node {float key, tag (h|1 = min, h = max), prev, next}.
// Handle: +4 min xyz, +0x10 max xyz, +0x1C static byte, +0x20/+0x2C min/max endpoint per axis, +0x38 inserted.
// Pending (+0x23C array, +0x240 count) endpoints are radix sorted per axis, appended, then moved back to their place
// searching from the previously inserted node; then the free list at +0xBC is spliced onto +0xAC and the axis-0 list
// is swept for overlapping AABBs -> CreatePair(h, h2) (EDI = manager).
template <class E>
u32 batch_pending_c40140(E& e, u32 mgr) {
    const u32 n = e.r32(mgr + 0x240u);
    if (n == 0) return 0;
    const u32 size = n * 16u + 8u;
    std::vector<u32> hv1, hv2;
    AnyArr<E> b1{&e, 0, nullptr}, b2{&e, 0, nullptr};
    // two buffers: alloca (header 0xCCCC on the exe stack) or malloc (header 0xDDDD, data at +8)
    for (int k = 0; k < 2; ++k) {
        AnyArr<E>& b = k ? b2 : b1;
        std::vector<u32>& hv = k ? hv2 : hv1;
        if (size <= 0x400u) {
            hv.assign((size_t)n * 4u, 0u);
            b.v = &hv;
        } else {
            u32 p = call_i(e, 0xBF9F1A, 0u, {size});   // _malloc (cdecl)
            if (p != 0) {
                e.w32(p, 0xDDDDu);
                p += 8u;
            }
            b.base = p;
        }
    }
    for (u32 p = e.r32(mgr + 0x1E4u); p != mgr + 0x1E8u; p = e.r32(p + 0x4Cu)) e.w32(p + 0x40u, 0);
    for (u32 p = e.r32(mgr + 0x130u); p != mgr + 0x134u; p = e.r32(p + 0x4Cu)) e.w32(p + 0x40u, 0);

    const i32 ni = (i32)n;
    u32 ax = mgr + 0x24u;
    for (u32 ko = 0x20u; ko < 0x2Cu; ko += 4u, ax += 0x34u) {
        for (i32 i = 0; i < ni; ++i) {
            const u32 ui = (u32)i;
            e.w8(e.r32(e.r32(mgr + 0x23Cu) + 4u * ui) + 0x38u, 1);
            const u32 hp = e.r32(e.r32(mgr + 0x23Cu) + 4u * ui) + 4u;
            b1.set(4u * ui + 1u, e.r32(e.r32(mgr + 0x23Cu) + 4u * ui) | 1u);
            b1.set(4u * ui + 3u, e.r32(e.r32(mgr + 0x23Cu) + 4u * ui));
            b1.set(4u * ui + 0u, xcopy(e.r32(hp + ko - 0x20u)));   // fld / fstp dword (min on this axis)
            b1.set(4u * ui + 2u, xcopy(e.r32(hp + ko - 0x14u)));   // max
        }
        const i32 m2 = (i32)(n + n);
        rsort(b1, b2, m2, true);
        if (m2 <= 0) continue;
        u32 cur = ax;
        for (i32 j = m2 - 1; j >= 0; --j) {
            if (e.r32(ax - 0x14u) == 0) {
                const u32 blk = call_i(e, 0xBF9F1A, 0u, {0x3E80u});   // _malloc: 1000 nodes
                for (u32 q = 0; q < 999u; ++q) e.w32(blk + 0xCu + 16u * q, blk + 0x10u + 16u * q);
                e.w32(blk + 0x3E7Cu, 0);
                const u32 cap = e.r32(ax - 0x18u);
                const bool full = e.r32(ax - 0x1Cu) == cap;
                e.w32(ax - 0x14u, blk);
                if (full) {
                    const u32 nc = cap + cap + 2u;
                    e.w32(ax - 0x18u, nc);
                    const u32 arr = call_i(e, 0xBF55BE, 0u, {nc * 4u});   // operator new (cdecl)
                    u32 q = 0;
                    if (e.r32(ax - 0x1Cu) > 0u) {
                        u32 dp = arr;
                        do {
                            if (dp != 0) e.w32(dp, e.r32(e.r32(ax - 0x20u) + 4u * q));
                            ++q;
                            dp += 4u;
                        } while (q < e.r32(ax - 0x1Cu));
                    }
                    const u32 old = e.r32(ax - 0x20u);
                    if (old != 0) call_v(e, 0xBF6989, 0u, {old});   // free (cdecl)
                    e.w32(ax - 0x20u, arr);
                }
                const u32 slot = e.r32(ax - 0x20u) + 4u * e.r32(ax - 0x1Cu);
                if (slot != 0) e.w32(slot, blk);
                e.w32(ax - 0x1Cu, e.r32(ax - 0x1Cu) + 1u);
            }
            const u32 nd = e.r32(ax - 0x14u);
            e.w32(ax - 0x14u, e.r32(nd + 0xCu));
            e.w32(ax + 0x10u, e.r32(ax + 0x10u) + 1u);
            e.w32(nd + 0xCu, ax);
            e.w32(nd + 8u, e.r32(ax + 8u));
            e.w32(e.r32(ax + 8u) + 0xCu, nd);
            e.w32(ax + 8u, nd);
            const u32 uj = (u32)j;
            e.w32(nd, b1.get(2u * uj));
            const u32 tag = b1.get(2u * uj + 1u);
            e.w32(nd + 4u, tag);
            if (tag & 1u) e.w32((tag & ~1u) + ko, nd);
            else e.w32((tag & ~1u) + ko + 0xCu, nd);
            u32 ed = (cur == ax) ? nd : cur;
            u32 ei = e.r32(ed + 8u);
            const u32 stop = ax - 0x10u;
            if (ei != stop) {
                const float nk = e.rf(nd);
                for (;;) {
                    if (!(e.rf(ei) > nk)) break;
                    ei = e.r32(ei + 8u);
                    ed = e.r32(ed + 8u);
                    if (ei == stop) break;
                }
            }
            if (ed != nd && e.r32(ed + 8u) != nd) {
                e.w32(e.r32(nd + 8u) + 0xCu, e.r32(nd + 0xCu));
                e.w32(e.r32(nd + 0xCu) + 8u, e.r32(nd + 8u));
                e.w32(nd + 0xCu, ed);
                e.w32(nd + 8u, e.r32(ed + 8u));
                e.w32(e.r32(ed + 8u) + 0xCu, nd);
                e.w32(ed + 8u, nd);
            }
            cur = nd;
        }
    }
    for (int k = 0; k < 2; ++k) {   // buffer 1 then 2: free the malloc'd ones (header 0xDDDD)
        AnyArr<E>& b = k ? b2 : b1;
        if (b.v == nullptr && b.base != 0 && e.r32(b.base - 8u) == 0xDDDDu) call_v(e, 0xBF9DC8, 0u, {b.base - 8u});
    }
    e.w32(mgr + 0x240u, 0);
    if (e.r32(mgr + 0xD0u) != 0) {
        const u32 sent = mgr + 0xC0u;
        u32 p = e.r32(mgr + 0xBCu);
        while (e.r32(p + 0xCu) != sent) p = e.r32(p + 0xCu);
        e.w32(p + 0xCu, e.r32(mgr + 0xACu));
        const u32 first = e.r32(mgr + 0xBCu);
        e.w32(mgr + 0xBCu, sent);
        e.w32(mgr + 0xACu, first);
        e.w32(mgr + 0xC8u, mgr + 0xB0u);
        e.w32(mgr + 0xD0u, 0);
    }
    const u32 end = mgr + 0x24u;
    for (u32 nd = e.r32(mgr + 0x20u); nd != end; nd = e.r32(nd + 0xCu)) {
        const u32 tag = e.r32(nd + 4u);
        if (!(tag & 1u)) continue;
        const u32 hs = (tag & ~1u) + 4u;
        for (u32 bx = e.r32(nd + 0xCu); bx != end; bx = e.r32(bx + 0xCu)) {
            const u32 t2 = e.r32(bx + 4u);
            if (!(t2 & 1u)) continue;
            const u32 h2 = t2 & ~1u;
            const float a = e.rf(h2 + 4u), b = e.rf(hs + 0xCu);
            if (a > b) break;
            const u32 h = e.r32(nd + 4u) & ~1u;
            if (e.r8(h + 0x1Cu) != 0 && e.r8(h2 + 0x1Cu) != 0) continue;
            if (a > b) continue;
            if (e.rf(h2 + 8u) > e.rf(hs + 0x10u)) continue;
            if (e.rf(h2 + 0xCu) > e.rf(hs + 0x14u)) continue;
            if (e.rf(hs) > e.rf(h2 + 0x10u)) continue;
            if (e.rf(hs + 4u) > e.rf(h2 + 0x14u)) continue;
            if (e.rf(hs + 8u) > e.rf(h2 + 0x18u)) continue;
            const u32 ca[2] = {h, h2};
            e.call(0xC3FFE0, h2, ca, 2, RET_EAX, h, mgr);   // CreatePair (EDI = manager), ret 8
        }
    }
    return end;
}

// ------------------------------------------------------------------------------------------------------------------
// 00C54DA0 BSP_DynSap_RebuildRadixPairs: ECX = DynSap, ret 0 (EAX = rdtsc, not a result).
// 1. lists +0xAC/+0xB0 (count +0xF4) and +0x148/+0x14C (count +0x190), next +0x40: clear +0x34, collect handles,
//    mean / mean-square of the AABB centres (x87) -> sweep axis = largest variance (ties keep the lower axis).
// 2. radix sort the handles by min on that axis, splice free list +0x44 onto +0x34 when +0x58, sweep and prune ->
//    AddPair(hA, hB) (EDI = DynSap) for every overlapping pair (both static +0x1C skipped).
// 3. pending (+0x194 array, +0x198 count): AppendAxisEndpoints(h, 0..2), h+0x2C = 1; count = 0.
// 4. endpoint arrays +4/+0x10/+0x1C (count +8): refresh flipped keys from the handles, radix sort each, store the
//    u16 rank in the handle (+0x20/+0x22/+0x24 min, +0x26/+0x28/+0x2A max).
template <class R, class E>
void rebuild_radix_pairs_c54da0(E& e, u32 ds) {
    const i32 N = (i32)(e.r32(ds + 0xF4u) + e.r32(ds + 0x190u));
    const float Nf = (float)N;   // cvtsi2ss
    const R half = (R)0.5;
    float sx = 0.f, sy = 0.f, sz = 0.f, qx = 0.f, qy = 0.f, qz = 0.f;
    std::vector<u32> av((size_t)(N > 0 ? N : 0) * 2u, 0u), bv;
    VecArr A{&av};
    u32 cnt = 0;
    const u32 heads[2][2] = {{ds + 0xACu, ds + 0xB0u}, {ds + 0x148u, ds + 0x14Cu}};
    for (int l = 0; l < 2; ++l) {
        for (u32 nd = e.r32(heads[l][0]); nd != heads[l][1];) {
            e.w32(nd + 0x34u, 0);
            A.set(2u * cnt + 1u, nd);
            ++cnt;
            float cx = (float)((R)e.rf(nd + 4u) + (R)e.rf(nd + 0x10u));
            float cy = (float)((R)e.rf(nd + 0x14u) + (R)e.rf(nd + 8u));
            float cz = (float)((R)e.rf(nd + 0x18u) + (R)e.rf(nd + 0xCu));
            nd = e.r32(nd + 0x40u);
            cx = (float)((R)cx * half);
            cy = (float)((R)cy * half);
            cz = (float)((R)cz * half);
            const float cxn = (float)((R)cx / (R)Nf);
            const float cyn = (float)((R)cy / (R)Nf);
            const float czn = (float)((R)cz / (R)Nf);
            sx = (float)((R)cxn + (R)sx);
            sy = (float)((R)cyn + (R)sy);
            sz = (float)((R)czn + (R)sz);
            R t = (R)cx * (R)cx;
            t = t / (R)Nf;
            qx = (float)(t + (R)qx);
            t = (R)cy * (R)cy;
            t = t / (R)Nf;
            qy = (float)(t + (R)qy);
            t = (R)cz * (R)cz;
            t = t / (R)Nf;
            qz = (float)(t + (R)qz);
        }
    }
    float var[3];
    {
        R t = (R)sx * (R)sx;
        var[0] = (float)((R)qx - t);
        t = (R)sy * (R)sy;
        var[1] = (float)((R)qy - t);
        t = (R)sz * (R)sz;
        var[2] = (float)((R)qz - t);
    }
    u32 axis = 0;
    if (var[1] > var[0]) axis = 1;
    if (var[2] > var[axis]) axis = 2;
    for (u32 i = 0; i < cnt; ++i) {
        const u32 nd = A.get(2u * i + 1u);
        A.set(2u * i, flip(xcopy(e.r32(nd + 4u * axis + 4u))));   // fld / fstp dword, then flip
    }
    bv.assign(av.size(), 0u);
    VecArr B{&bv};
    rsort(A, B, N, false);
    if (e.r32(ds + 0x58u) != 0) {
        const u32 sent = ds + 0x48u;
        u32 p = e.r32(ds + 0x44u);
        while (e.r32(p + 0xCu) != sent) p = e.r32(p + 0xCu);
        e.w32(p + 0xCu, e.r32(ds + 0x34u));
        const u32 first = e.r32(ds + 0x44u);
        e.w32(ds + 0x44u, sent);
        e.w32(ds + 0x34u, first);
        e.w32(ds + 0x50u, ds + 0x38u);
        e.w32(ds + 0x58u, 0);
    }
    for (i32 i = 0; i < N; ++i) {
        const u32 hA = A.get(2u * (u32)i + 1u);
        const u32 hs = hA + 4u;
        for (i32 j = i + 1; j < N; ++j) {
            const u32 hB = A.get(2u * (u32)j + 1u);
            if (e.rf(hB + 4u * axis + 4u) > e.rf(hs + 4u * axis + 0xCu)) break;
            if (e.r8(hA + 0x1Cu) != 0 && e.r8(hB + 0x1Cu) != 0) continue;
            if (e.rf(hB + 4u) > e.rf(hs + 0xCu)) continue;
            if (e.rf(hB + 8u) > e.rf(hs + 0x10u)) continue;
            if (e.rf(hB + 0xCu) > e.rf(hs + 0x14u)) continue;
            if (e.rf(hs) > e.rf(hB + 0x10u)) continue;
            if (e.rf(hs + 4u) > e.rf(hB + 0x14u)) continue;
            if (e.rf(hs + 8u) > e.rf(hB + 0x18u)) continue;
            const u32 ca[2] = {hA, hB};
            e.call(0xC40A30, hB, ca, 2, RET_EAX, hA, ds);   // AddPair (EDI = DynSap), ret 8
        }
    }
    for (u32 k = 0; k < e.r32(ds + 0x198u); ++k) {
        const u32 h = e.r32(e.r32(ds + 0x194u) + 4u * k);
        call_v(e, 0xC40900, ds, {h, 0u});
        call_v(e, 0xC40900, ds, {h, 1u});
        call_v(e, 0xC40900, ds, {h, 2u});
        e.w8(h + 0x2Cu, 1);
    }
    e.w32(ds + 0x198u, 0);
    const i32 M = (i32)e.r32(ds + 8u);
    static const u32 aoff[3] = {4u, 0x10u, 0x1Cu};
    for (i32 i = 0; i < M; ++i) {
        for (u32 a = 0; a < 3; ++a) {
            const u32 arr = e.r32(ds + aoff[a]);
            const u32 r = arr + 8u * (u32)i;
            const u32 h = e.r32(r + 4u) & ~1u;
            const u32 v = (e.r8(r + 4u) & 1u) ? e.r32(h + 4u + 4u * a) : e.r32(h + 0x10u + 4u * a);   // movss
            e.w32(r, v);
            e.w32(r, flip(e.r32(r)));
        }
    }
    std::vector<u32> tv((size_t)(M > 0 ? M : 0) * 2u, 0u);
    VecArr T{&tv};
    for (u32 a = 0; a < 3; ++a) {
        MemArr<E> arr{&e, e.r32(ds + aoff[a])};
        rsort(arr, T, M, false);
    }
    for (i32 i = 0; i < M; ++i) {
        const u16 cx = (u16)i;
        for (u32 a = 0; a < 3; ++a) {
            const u32 r = e.r32(ds + aoff[a]) + 8u * (u32)i;
            const u32 h = e.r32(r + 4u) & ~1u;
            if (e.r8(r + 4u) & 1u) e.w16(h + 0x20u + 2u * a, cx);
            else e.w16(h + 0x26u + 2u * a, cx);
        }
    }
}

}  // namespace dyn_a
}  // namespace hl
