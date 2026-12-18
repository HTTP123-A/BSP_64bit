// fast_scene.h (claude3 modern_algos_1312 p6, 13/12/2026; CHUA THU in game). x86 only.
// The scene walk of one view: which nodes are visible, and one 40-byte draw entry per visible surface into the render queue.
//   0xB72190 Scene_TraverseVisibleNodes -> virtual +20h per node: 0xB6D990 plain node, 0xB8EF10 group, 0xB748E0 mesh object,
//   0xAF73A0 particle model, 0xAE23F0 LOD node -> 0xB72F80 entries of one mesh -> 0xB1DFF0 sort an entry into its batch.
// Written from the exe's bytes (xd.py). Same order of entries, same values (float SSE = the x87 steps at 24 bits); what is
// different: these functions call each other directly (no lift stack, no exe bridge) while the jump at the exe address is
// ours, view depth and camera distance are computed once per mesh instead of once per surface, and the order of the last
// walk of the same camera is kept only to prefetch. Every value that decides something is read live.
#pragma once
#include <cstdint>
#include <emmintrin.h>
#include <intrin.h>

namespace fast_scene {
using u32 = uint32_t; using i32 = int32_t; using u8 = uint8_t;

enum Part : u32 { P_TRAVERSE = 1, P_NODE = 2, P_GROUP = 4, P_OBJECT = 8, P_MESH = 16, P_COLLECT = 32, P_PARTICLE = 64, P_LOD = 128 };
struct Stats { long walks, nodes, groups, objects, meshes, entries, particles, lods, slow, checks, bad; unsigned long long steps, hits; };
extern Stats st;
extern long mode, prefetch;        // [fast_scene] enabled (0 / 1 / 2 = compare with the exe's small functions), prefetch
extern u32 live;                   // parts whose jump is in place right now (refreshed at every walk)
extern u32 origCollect, origParticle;   // what the exe address ran before us (C++ port or a copy of its first bytes)

// ------------------------------------------------------------------------------------------------------- memory, calls
template <class T> __forceinline T Rd(u32 a) { return *reinterpret_cast<const volatile T*>(static_cast<uintptr_t>(a)); }
template <class T> __forceinline void Wr(u32 a, T v) { *reinterpret_cast<volatile T*>(static_cast<uintptr_t>(a)) = v; }
__forceinline u32 R(u32 a) { return Rd<u32>(a); }
__forceinline float F(u32 a) { return Rd<float>(a); }
__forceinline const float* P(u32 a) { return reinterpret_cast<const float*>(static_cast<uintptr_t>(a)); }
__forceinline void Pf(u32 a) { _mm_prefetch(reinterpret_cast<const char*>(static_cast<uintptr_t>(a)), _MM_HINT_T0); }
template <class Ret, class... A> __forceinline Ret Exe(u32 fn, u32 self, A... a) {   // thiscall
    return reinterpret_cast<Ret(__thiscall*)(u32, A...)>(static_cast<uintptr_t>(fn))(self, a...);
}
__forceinline float Sqrt(float v) { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(v))); }
__forceinline float Abs(float v) { return _mm_cvtss_f32(_mm_and_ps(_mm_set_ss(v), _mm_castsi128_ps(_mm_cvtsi32_si128(0x7FFFFFFF)))); }

// ------------------------------------------------------------------------------------------- prefetch by last walk's order
// Three arrays per camera: the top list, all nodes looked at (parents and children in walk order), all entries. The top list
// keeps the positions of the other two, so a group that appears or disappears costs the hints of one top node only.
template <u32 N, u32 Cap> struct Trail {
    struct Ent { u32 w[N]; };
    static constexpr u32 kCap = Cap;
    Ent buf[2][Cap]; u32 count[2], cur;
};
template <class T, u32 Ahead> struct Cursor {
    using Ent = typename T::Ent;
    T* t; const Ent* old; Ent* now; u32 oldN, pos, w, far_; Ent none;
    void begin(T* tr) {
        t = tr; old = tr->buf[tr->cur]; now = tr->buf[tr->cur ^ 1]; oldN = tr->count[tr->cur]; pos = w = far_ = 0;
    }
    template <class PfFn> Ent& step(u32 key, PfFn pf) {
        if (pos < oldN) {
            if (old[pos].w[0] == key) { ++pos; ++st.hits; }
            else {                                             // look a little further on: elements that went away
                const u32 lim = oldN - pos < 9 ? oldN - pos : 9; u32 k = 1;
                while (k < lim && old[pos + k].w[0] != key) ++k;
                if (k < lim) pos += k + 1;                     // else a new element: the old order goes on at pos
            }
            if constexpr (Ahead > 0) {
                const u32 to = pos + Ahead < oldN ? pos + Ahead : oldN;
                if (far_ < pos) far_ = pos;
                for (u32 k = 0; far_ < to && k < 3; ++k) pf(old[far_++]);   // every element once, at most 3 per step
            }
        }
        Ent& e = w < T::kCap ? now[w++] : none;
        e.w[0] = key;
        return e;
    }
    void at(u32 p) { pos = p < oldN ? p : oldN; if (far_ > pos + Ahead) far_ = pos; }   // known position of this top node
    void end() { st.steps += w; t->count[t->cur ^ 1] = w; t->cur ^= 1; t = nullptr; }
};
using TopTrail = Trail<3, 4096>;                               // top node, its index in the node trail, in the entry trail
using NodeTrail = Trail<2, 8192>;                              // node, its mesh / particle description (0 = masked out last time)
using EntTrail = Trail<4, 2048>;                               // surface, material, shader, its parameters
constexpr u32 kViews = 12;
struct View { u32 cam, busy;   // busy = stack address of the walk that uses it
    TopTrail top; NodeTrail nodes; EntTrail ents; };
struct Walk { Cursor<TopTrail, 0> top; Cursor<NodeTrail, 10> nodes; Cursor<EntTrail, 6> ents; };
extern Walk walk;
extern volatile long walkTid;                                  // thread whose walk uses `walk`, 0 = none

__forceinline void PfNode(const NodeTrail::Ent& e) {
    const u32 n = e.w[0];
    Pf(n); Pf(n + 0x48);
    if (const u32 x = e.w[1]) { Pf(n + 0xAC); Pf(n + 0x138); Pf(n + 0x184); Pf(x + 0x10); Pf(x + 0x54); Pf(x + 0x80); }
}
__forceinline void PfEnt(const EntTrail::Ent& e) { Pf(e.w[0] + 0x18); Pf(e.w[0] + 0x5C); Pf(e.w[1] + 0x7C); Pf(e.w[2] + 0xC4); Pf(e.w[3] + 0x16); }
__forceinline bool Walking() { return walkTid == static_cast<long>(__readfsdword(0x24)); }   // inside a walk with prefetch, on its thread
extern u32 g_noHint;
__forceinline u32* NodeStep(u32 n) {                           // remembers n; the returned word takes what Draw wants prefetched
    if (!Walking()) return &g_noHint;
    NodeTrail::Ent& e = walk.nodes.step(n, PfNode);
    e.w[1] = 0;
    return &e.w[1];
}

// --------------------------------------------------------------------------------------------------------------- leaves
extern "C" void fast_scene_differs(const char* what, u32 a, u32 b);
__forceinline bool Near(float a, float b) {
    if (a == b) return true;
    const float d = Abs(a - b), m = Abs(a) > Abs(b) ? Abs(a) : Abs(b);
    return (a != a && b != b) || d <= m * 1e-5f;
}
__forceinline u32 Bits(float f) { return static_cast<u32>(_mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(f)))); }

__forceinline void Refresh(u32 n) { if (!(Rd<u8>(n + 0x5C) & 2)) Exe<void>(0xB6DB70, n); }   // world matrix +F0h

// longest row of the 3x3 part (0x7BB620), NaN choices as the exe's compares
__forceinline float RowMax2(const float* m) {
    const __m128 a = _mm_loadu_ps(m), b = _mm_loadu_ps(m + 4), c = _mm_loadu_ps(m + 8), z = _mm_setzero_ps();
    const __m128 ab = _mm_unpacklo_ps(a, b), cc = _mm_unpacklo_ps(c, z);                      // x x y y
    const __m128 x = _mm_movelh_ps(ab, cc), y = _mm_movehl_ps(cc, ab), w = _mm_movelh_ps(_mm_unpackhi_ps(a, b), _mm_unpackhi_ps(c, z));
    const __m128 l = _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, x), _mm_mul_ps(y, y)), _mm_mul_ps(w, w));
    const float r0 = _mm_cvtss_f32(l), r1 = _mm_cvtss_f32(_mm_shuffle_ps(l, l, 1)), r2 = _mm_cvtss_f32(_mm_movehl_ps(l, l));
    const float t = r0 >= r1 ? r0 : r1;
    return t >= r2 ? t : r2;
}
// sphere x matrix (0x7C1180): centre x matrix, radius x longest row
__forceinline void SphereXform(const float* s, const float* m, float* out) {
    const __m128 v = _mm_loadu_ps(s);
    __m128 r = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), _mm_loadu_ps(m)), _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), _mm_loadu_ps(m + 4)));
    r = _mm_add_ps(_mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xAA), _mm_loadu_ps(m + 8))), _mm_loadu_ps(m + 12));
    const float rad = Sqrt(RowMax2(m)) * s[3];
    _mm_storeu_ps(out, r);
    out[3] = rad;
}
__forceinline float DepthOf(const float* s, const float* m) { return ((s[0] * m[2] + s[1] * m[6]) + s[2] * m[10]) + m[14]; }

// world sphere of a node (virtual +48h; 0xB6E8C0 and 0xB8F100 keep it at +13Ch, valid while +138h & 30h)
__forceinline u32 Sphere(u32 n) {
    const u32 fn = R(R(n) + 0x48);
    if (fn == 0xB6E8C0 || fn == 0xB8F100) {
        if (Rd<u8>(n + 0x138) & 0x30) return n + 0x13C;
        if (fn == 0xB6E8C0 || !Rd<u8>(n + 0x175)) {
            Refresh(n);
            SphereXform(P(n + 8), P(n + 0xF0), const_cast<float*>(P(n + 0x13C)));
            Wr<u32>(n + 0x138, R(n + 0x138) | 0x30);
            return n + 0x13C;
        }
    }
    return Exe<u32>(fn, n);
}

// 0xB71530 + 0xB651E0: 0xAAA = outside a plane, else bit 2i for every plane i the sphere is completely inside of
extern const uint16_t kEven[256];
__forceinline u32 ClassifyPlanes(u32 set, const float* s) {
    const u32 n = R(set + 0x140);
    const float rr = s[3], nr = 0.0f - rr;
    if (n - 1u < 8u) {                                         // 1..8 planes of 5 floats, always room for 16 in the camera
        const float* p = P(set);
        const __m128 x = _mm_set1_ps(s[0]), y = _mm_set1_ps(s[1]), z = _mm_set1_ps(s[2]), r = _mm_set1_ps(rr), m = _mm_set1_ps(nr);
        u32 out = 0, in = 0;
        for (u32 k = 0; k < n; k += 4, p += 20) {
            __m128 a = _mm_loadu_ps(p), b = _mm_loadu_ps(p + 5), c = _mm_loadu_ps(p + 10), d = _mm_loadu_ps(p + 15);
            _MM_TRANSPOSE4_PS(a, b, c, d);
            const __m128 q = _mm_sub_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(b, y), _mm_mul_ps(a, x)), _mm_mul_ps(c, z)), d);
            out |= static_cast<u32>(_mm_movemask_ps(_mm_cmpgt_ps(m, q))) << k;
            in |= static_cast<u32>(_mm_movemask_ps(_mm_cmpgt_ps(q, r))) << k;
        }
        const u32 use = (1u << n) - 1u;
        return out & use ? 0xAAA : kEven[in & use];
    }
    u32 m = 0;
    for (i32 i = 0; i < static_cast<i32>(n); ++i) {
        const float* p = P(set + static_cast<u32>(i) * 20);
        const float q = ((p[1] * s[1] + p[0] * s[0]) + p[2] * s[2]) - p[3];
        if (nr > q) return 0xAAA;
        if (q > rr) m |= 1u << ((2 * i) & 31);
    }
    return m;
}
__forceinline u32 Classify(u32 cam, const float* s) {
    const u32 sa = static_cast<u32>(reinterpret_cast<uintptr_t>(s));
    if (!(R(cam + 0x2F0) & 4)) return Exe<u32>(0xB71530, cam, sa);   // planes out of date: the full function
    const u32 c = ClassifyPlanes(cam + 0x2F4, s);
    if (mode > 1) { ++st.checks; const u32 o = Exe<u32>(0xB71530, cam, sa); if (o != c) fast_scene_differs("frustum", o, c); }
    return c;
}

// 1 - size on screen of the node's sphere, 0..1: the value the LOD records and the fade use
__forceinline float Cutoff(u32 view, u32 sphere) {
    const float* m = P(Rd<u8>(view + 0x2F0) & 0x10 ? view + 0x220 : Exe<u32>(0xB70490, view));
    const float* s = P(sphere);
    const float z = DepthOf(s, m), r = Sqrt(RowMax2(m)) * s[3];
    if (mode > 1) {
        float o[4]; ++st.checks;
        Exe<u32>(0x7C1180, sphere, static_cast<u32>(reinterpret_cast<uintptr_t>(o)), static_cast<u32>(reinterpret_cast<uintptr_t>(m)));
        if (!Near(o[2], z) || !Near(o[3], r)) fast_scene_differs("sphere", Bits(o[3]), Bits(r));
    }
    const float lo = F(0xD7A238), c = 1.0f - F(view + 0x4C) * Abs(r / (z > lo ? z : lo));
    return c < 0.0f ? 0.0f : c > 1.0f ? 1.0f : c;
}

// --------------------------------------------------------------------------------------------------------- render queue
__forceinline void Append(u32 list, u32 entry, u32 grow, i32 least) {   // {entries, count, capacity}
    if (R(list + 4) == R(list + 8)) {
        const i32 c = static_cast<i32>(R(list + 8) * 2);
        Exe<void>(grow, list, c > least ? c : least);
    }
    const u32 n = R(list + 4), slot = R(list) + n * 4;
    if (slot) Wr<u32>(slot, entry);
    Wr<u32>(list + 4, n + 1);
}
struct PerMesh { float z, dist; bool zOk, distOk; u32 cam; };  // same for all surfaces of one mesh call

// 0xB1DFF0 (renderer list, entry): fade the entry by distance, drop it when invisible, else append it to its batch
inline void Collect(u32 list, u32 e, PerMesh& pm) {
    const u32 surf = R(e + 4), mat = R(surf + 0x20), shader = R(mat + 0x7C), par = R(shader + 0xC4), inst = R(surf + 0x5C);
    if (Walking()) {
        EntTrail::Ent& t = walk.ents.step(surf, PfEnt);
        t.w[1] = mat; t.w[2] = shader; t.w[3] = par;
    }
    u32 group = 0;
    if (inst) {                                                // instancing group exists already? (else the exe makes it)
        const i32 id = static_cast<i32>(R(inst + 8));
        if (id < static_cast<i32>(R(list + 0x30))) group = R(R(list + 0x2C) + static_cast<u32>(id) * 4);
        if (!group) { ++st.slow; Exe<void>(origCollect, list, e); return; }
    }
    if (Rd<u8>(par + 0x16)) {
        const u32 cam = R(R(list + 0x28) + 8), node = R(e + 0xC);
        if (!pm.distOk || pm.cam != cam) {
            Refresh(cam); Refresh(node);
            const float x = F(node + 0x120) - F(cam + 0x120), y = F(node + 0x124) - F(cam + 0x124), z = F(node + 0x128) - F(cam + 0x128);
            pm.dist = Sqrt((x * x + y * y) + z * z); pm.distOk = true; pm.cam = cam;
        }
        float fade = 1.0f;
        if ((1u << (R(cam + 0x198) & 31)) & 0x17) {            // view kinds 0, 1, 2, 4: fade over the last 200 m
            const float v = (F(cam + 0x178) - pm.dist) / static_cast<float>(Rd<double>(0xCE4D70));
            fade = v < 0.0f ? 0.0f : v > 1.0f ? 1.0f : v;
        }
        // 0xB73770: how far the size value is into the last part of the mesh's LOD range
        const u32 mesh = R(e + 8), n = R(mesh + 0x50);
        const float lim = n ? F(mesh + n * 16 + 4) : F(0xCE77DC), zone = lim * F(par + 0x18);
        float t = 1.0f - (F(e) - (lim - zone)) * (1.0f / zone);
        t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        const float op = (t * F(e + 0x18)) * fade;
        if (mode > 1) {
            const float d[3] = {F(node + 0x120) - F(cam + 0x120), F(node + 0x124) - F(cam + 0x124), F(node + 0x128) - F(cam + 0x128)};
            const float od = Exe<float>(0x419440, static_cast<u32>(reinterpret_cast<uintptr_t>(d))), ot = Exe<float>(0xB73770, mesh, F(e), F(par + 0x18));
            ++st.checks;
            if (!Near(od, pm.dist) || !Near(ot, t)) fast_scene_differs("fade", Bits(ot), Bits(t));
        }
        Wr<float>(e + 0x18, op);
        if (static_cast<double>(op) < Rd<double>(0xCEB690)) return;
    }
    if (!inst) {                                               // blended entries to batch 0, the others by shader class
        const u32 batch = F(e + 0x18) < 1.0f ? R(list + 0x10) : R(list + R(shader + 0xAC) * 4 + 0xC);
        Append(batch + 0xC, e, 0xB51B50, 0x100);
        return;
    }
    const float op = F(e + 0x18);
    const u32 whole = op >= 0.0f && op < 2.0e9f ? static_cast<u32>(_mm_cvttss_si32(_mm_set_ss(op))) : static_cast<u32>(static_cast<long long>(op));
    const bool solid = whole != 0;                             // (> 1 counts as 1)
    const u32 cnt = group + (solid ? 0xC : 0x10);
    Wr<u32>(cnt, R(cnt) + 1);
    Append(group + (solid ? 0x24 : 0x30), e, 0xB1C500, 1);
}

// one entry: what 0xB72F80 pushes, 0xB51A20 stores and 0xB1DFF0 sorts in
__forceinline void Emit(u32 surf, u32 mesh, u32 ctx, u32 cam, u32 node, float value, float second, u32 tag, PerMesh& pm) {
    const u32 pool = R(0x108FE88) + 4;
    const u32 i = reinterpret_cast<u32(__stdcall*)(u32)>(static_cast<uintptr_t>(R(0xCE221C)))(pool + 4);   // InterlockedIncrement (import slot: [exefix] drawlist_bound)
    const u32 e = R(pool) + i * 40 - 40;
    if (!pm.zOk) {
        const u32 v = Rd<u8>(cam + 0x5C) & 8 ? cam + 0x60 : Exe<u32>(0xB6FCB0, cam);
        pm.z = DepthOf(P(Sphere(node)), P(v)); pm.zOk = true;
    }
    Wr<float>(e, value); Wr<u32>(e + 4, surf); Wr<u32>(e + 8, mesh); Wr<u32>(e + 0xC, node); Wr<u32>(e + 0x10, cam);
    Wr<float>(e + 0x14, F(surf + 0x34) + pm.z); Wr<float>(e + 0x18, second); Wr<u32>(e + 0x1C, tag);
    ++st.entries;
    if (mode > 1) {
        u32 o[10]; ++st.checks;
        Exe<void>(0xB51A20, static_cast<u32>(reinterpret_cast<uintptr_t>(o)), value, surf, mesh, node, cam, second, 0.0f, tag);
        for (u32 k = 0; k < 8; ++k)
            if (k == 5 ? !Near(reinterpret_cast<const float*>(o)[5], F(e + 0x14)) : o[k] != R(e + k * 4)) { fast_scene_differs("entry", o[k], R(e + k * 4)); break; }
    }
    const u32 list = R(ctx + 0x10);
    if (live & P_COLLECT) Collect(list, e, pm); else Exe<void>(0xB1DFF0, list, e);
}

// 0xB72F80 (mesh; ctx, node, size value, opacity, frustum class): own sphere test, LOD record, entries of its surfaces
inline void DrawMesh(u32 mesh, u32 ctx, u32 node, float value, float second, u32 flags) {
    ++st.meshes;
    const u32 cam = R(ctx + 8);
    u32 tag = flags;
    if ((flags & 0x555) != 0x555 && Rd<u8>(mesh + 0x80)) {
        float s[4];
        Refresh(node);
        SphereXform(P(mesh + 0x84), P(node + 0xF0), s);
        tag = Classify(cam, s);
    }
    if (tag == 0xAAA) return;
    PerMesh pm; pm.zOk = pm.distOk = false;
    const auto emit = [&](u32 surf) {
        if (!R(surf + 0x18)) return;
        for (; surf; surf = R(surf + 0x38)) Emit(surf, mesh, ctx, cam, node, value, second, tag, pm);
    };
    if (const u32 n = R(mesh + 0x50)) {
        u32 rec = mesh + 0x10; const u32 end = rec + n * 16;
        while (!(value >= F(rec) && F(rec + 4) >= value)) if ((rec += 16) == end) return;
        for (i32 i = static_cast<i32>(R(rec + 8)); i <= static_cast<i32>(R(rec + 0xC)); ++i)
            if (i < static_cast<i32>(R(mesh + 0x58))) emit(R(R(mesh + 0x54) + static_cast<u32>(i) * 4));
    } else {
        u32 p = R(mesh + 0x54); const u32 end = p + R(mesh + 0x58) * 4;
        for (; p != end; p += 4) emit(R(p));
    }
}
__forceinline void CallMesh(u32 mesh, u32 ctx, u32 node, float value, float second, u32 flags) {
    if (live & P_MESH) DrawMesh(mesh, ctx, node, value, second, flags);
    else Exe<void>(0xB72F80, mesh, ctx, node, value, second, flags);
}

// --------------------------------------------------------------------------------------------------------------- nodes
void Draw(u32 n, u32 ctx, float a, float b, u32 flags, u32* hint);   // virtual +20h

// 0xB6D990 plain node: all children, opacity x own factor
inline void DrawNode(u32 n, u32 ctx, float a, float b, u32 flags) {
    ++st.nodes;
    if (!(F(n + 0xAC) > 0.0f)) return;
    for (u32 c = R(n + 0x34); c; c = R(c + 0x3C)) {
        Draw(c, ctx, a, b * F(n + 0xAC), flags, NodeStep(c));
    }
}
// 0xB8EF10 group: sphere against the frustum, then size on screen against its threshold +184h, then the children
inline void DrawGroup(u32 n, u32 ctx, float b, u32 flags) {
    ++st.groups;
    const u32 cam = R(ctx + 8), view = R(ctx + 0xC);
    if (!(F(n + 0xAC) > 0.0f)) return;
    u32 cls = flags, s = 0;
    if ((flags & 0x555) != 0x555 && (Rd<u8>(n + 0x138) & 3)) cls = Classify(cam, P(s = Sphere(n)));
    if (cls == 0xAAA) return;
    const float cut = Cutoff(view, s ? s : Sphere(n));
    if (!(F(n + 0x184) > cut)) return;
    for (u32 c = R(n + 0x34); c; c = R(c + 0x3C)) {
        u32* hint = NodeStep(c);
        if (R(cam + 0x19C) & R(c + 0x48)) Draw(c, ctx, cut, F(n + 0xAC) * b, flags, hint);
    }
}
// 0xB748E0 mesh object: distance limit (view kind 2), sphere, size on screen, its mesh, then the children (also when outside)
inline void DrawObject(u32 n, u32 ctx, float a, float b, u32 flags) {
    ++st.objects;
    const u32 cam = R(ctx + 8), view = R(ctx + 0xC);
    if (!(F(n + 0xAC) > 0.0f)) return;
    if (R(cam + 0x198) == 2) {
        Refresh(cam); Refresh(n);
        const float x = F(n + 0x120) - F(cam + 0x120), y = F(n + 0x124) - F(cam + 0x124), z = F(n + 0x128) - F(cam + 0x128);
        if (Sqrt((x * x + y * y) + z * z) > F(n + 0x50)) return;
    }
    u32 cls = flags;
    if ((flags & 0x555) != 0x555 && (Rd<u8>(n + 0x138) & 3)) cls = Classify(cam, P(Sphere(n)));
    if (cls != 0xAAA) {
        const float cut = R(n + 0xA0) ? a : Cutoff(view, Sphere(n));
        const u32 ready = R(R(n) + 0x58);                      // 0x6EF890 = "return true"
        if (ready == 0x6EF890 || static_cast<u8>(Exe<u32>(ready, n, cam, cut)))
            if (const u32 mesh = R(n + 0x180)) CallMesh(mesh, ctx, n, cut, F(n + 0xAC) * b, cls);
    }
    for (u32 c = R(n + 0x34); c; c = R(c + 0x3C)) {
        u32* hint = NodeStep(c);
        if (R(cam + 0x19C) & R(c + 0x48)) Draw(c, ctx, a, F(n + 0xAC) * b, flags, hint);
    }
}
// 0xAF73A0 particle model: per view kind, switch of the effect options, frustum, then its mesh
inline void DrawParticles(u32 n, u32 ctx, float a, float b, u32 flags) {
    ++st.particles;
    const u32 cam = R(ctx + 8), kind = R(cam + 0x198);
    if (kind == 2) return;
    const u32 desc = R(n + 0x18C);
    if (kind == 1 && !Rd<u8>(desc + 0x7A)) return;
    if (Rd<u8>(desc + 0x70) == 1 && kind != 3) return;
    const u32 opt = R(0xF8C27C);
    if (Rd<u8>((opt ? opt : Exe<u32>(0x51F6B0, 0)) + 5)) return;
    if (Classify(cam, P(Sphere(n))) == 0xAAA) return;
    if (!(static_cast<double>(F(n + 0x1D8)) > Rd<double>(0xCF6548))) return;
    const u32 dbg = R(0x10901CC);
    if (Rd<u8>((dbg ? dbg : Exe<u32>(0x51F520, 0)) + 4)) { Exe<void>(origParticle, n, ctx, a, b, flags); return; }   // debug spheres on
    const u32 mesh = R(n + 0x1B4);
    if (R(R(R(mesh + 0x54)) + 0x10)) CallMesh(mesh, ctx, n, 1.0f, F(0xD5DAAC), 0);
}
// 0xAE23F0 LOD node: the model 0xAE1FB0 picks for this camera
inline void DrawLod(u32 n, u32 ctx, float a, float b, u32 flags) {
    ++st.lods;
    const u32 cam = R(ctx + 8);
    if (R(cam + 0x198) == 2 && !static_cast<u8>(Exe<u32>(0xAD5760, R(0xF8C210)))) return;
    if (const u32 set = R(n + 0x184)) { const u32 m = Exe<u32>(0xAE1FB0, set, cam); Draw(m, ctx, a, b, flags, NodeStep(m)); }
}
// 0xB72190: every top node the camera's mask lets through
void Traverse(u32 scene, u32 ctx);
void CheckLive();

void Install();
}  // namespace fast_scene
