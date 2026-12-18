// wgeo_l5_flare.h - world_geo luot 5, group FLARE (port_world_geo_1211, 11/12/2026). CHUA THU trong game.
// fn 87 00B8DD60 BSP_Flare_BuildGeometry, fn 88 00B91D70 BSP_QuadTreeNode_Build. capstone listings in
// MOD\agents\claude3\port_world_geo_1211\asm. rnd3() = one x87 rounding at the caller's precision, st() = FSTP dword.
// Both exe functions carry an SEH frame (state byte only: unwind frees the local NativeStrings / pointer array when a
// child throws). The port has none (HOOK_NOTES "SEH functions"): only matters on out-of-memory inside a child.
#pragma once
#include "wgeo_l4.h"

namespace wgeo {

// NativeString {u32 len, char* data}: zero, 0x41DD40 Resize(ecx &S; n, 1), data != 0 -> memcpy(data, text, len + 1).
template <class E>
u32 nstr_make(E& e, u32 S, u32 n, u32 text) {
    e.w32(S, 0);
    e.w32(S + 4, 0);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, S, {n, 1});
    const u32 p = e.r32(S + 4);
    if (p) call_v(e, kMemcpy, 0, {p, text, e.r32(S) + 1});
    return p;
}
// destructor: data / len re-read from the string, data != 0 -> GetSingleton() + ReturnBlock(data, len + 1, 1)
template <class E>
void nstr_free(E& e, u32 S) {
    const u32 p = e.r32(S + 4);
    if (p) pool_return_block(e, p, e.r32(S) + 1);
}

// ------------------------------------------------------------------ 00B8DD60 BSP_Flare_BuildGeometry(recs) (thiscall, ret 4)
// this+18C = PointerVector_Assign(a0) (B8D850); mesh = MeshObject_AllocationContextEntry (B73B60, ecx 0BCh unused by the
// wrapper) -> != 0 ? MeshObject_Construct (B73D70) : 0. dev = [F8D394] (re-read before every vcall):
//   decl = dev->vt38(&S D5EEBC, 11h chars); vb = dev->vt5C(n*4, 1, decl); release(decl);
//   this+1CC = dev->vt40(&{decl, +10h: 1}) (the stale decl pointer, as the exe; bytes +4..+F are exe stack garbage);
//   Geometry_SetVertexStream(mesh; 0, vb) (B73BB0); release(vb); ib = dev->vt60(n*6, 1, 65h); idx = ib->vtC(0, 0, 0).
// n = this+190 re-read by every loop test. Per record i (rec = [this+18C][i]): 6 words (4i, 4i+1, 4i+2, 4i+2, 4i+3, 4i)
// at idx + 12i; for k = 0, 1 (string at rec+48+8k {len, data}, out rec+58+4k): local S = Resize(0, 1) + memcpy("" CE3A0C);
// ne = rec.len == 0 ? S.len != 0 : (S.len == 0 ? 1 : _stricmp(rec.data, S.data) != 0); free S; ne ->
// TextureAtlas_FindItem([F8C26C]; rec.data ?: 10902A4) (AEFB20) else 0 -> rec+58+4k. Then rec+34/+38 = FLD/FSTP rec+8/+C.
// ib->vt10() (Unlock), Geometry_SetIndexStream(mesh; ib) (B73B70), release(ib).
// matA = Material_CreateForEffectName(&S D634A4, 0Ah) (535320), matB = (&S D63498, 0Bh).
// Records by type [rec]: 0 -> c0++, 1 -> c1++ (the first one of either type while c0 == c1 == 0 sets
// Material_SetTextureSlot(matA; 0, [[rec+58]+8]) (B189F0), no null check as the exe); 2 -> the first one (c2 == 0) sets
// matB slots j = 0, 1 to [rec+58+4j] ? [[rec+58+4j]+8] : 0; c2++; other types ignored.
// Draw sections (only when c != 0, in order c0 / c1 / c2): ds = DrawSectionPool_AllocateStaticSlot (B85EE0, ecx 60h unused)
// -> != 0 ? DrawSection_Construct (B857F0) : 0; ds+8 = 4, +C = base vertex, +10 = 4c, +14 = base index, +18 = 2c;
// SetMaterial (B864C0; matA, matA, matB), AppendVertexStream(Geometry_GetVertexStream(mesh; 0)) (B85B80 / B73260),
// SetVertexLayout(this+1CC) (B86650), Geometry_AppendDrawSection(mesh; ds) (B73C60), release(ds). base vertex / index
// advance by 4c / 6c. release(matA), release(matB), GeneratedModel_SetGeometry(this; 0, mesh, -1.0f, -1.0f) (B75170),
// release(mesh), return Flare_InitializeOcclusionResources(this) (B8DAC0) eax.
// release(p) = InterlockedDecrement(p+4) (IAT CE2220) == 0 -> p->vt0().
template <class E>
u32 flare_build_geometry_b8dd60(E& e, u32 s, u32 a0) {
    call_v(e, ::game::exe::fn::scene::PointerVector_Assign, s + 0x18C, {a0});                             // PointerVector_Assign
    u32 mesh = call_i(e, ::game::exe::fn::menu::allocateMesh, 0xBC, {});                        // MeshObject_AllocationContextEntry
    mesh = mesh ? call_i(e, ::game::exe::fn::menu::constructMesh, mesh, {}) : 0;                  // MeshObject_Construct
    const u32 mark = e.local_mark();
    const u32 S0 = e.local(8), EL = e.local(0x14), SL = e.local(8), SA = e.local(8), SB = e.local(8);
    nstr_make(e, S0, 0x11, ::game::exe::var::text::simplecolor2_mvfm);
    u32 dev = e.r32(::game::exe::var::mission::renderer);
    const u32 decl = call_i(e, vfn(e, dev, 0x38), dev, {S0});
    nstr_free(e, S0);
    u32 n = e.r32(s + 0x190);
    dev = e.r32(::game::exe::var::mission::renderer);
    const u32 vb = call_i(e, vfn(e, dev, 0x5C), dev, {n * 4, 1, decl});
    release_rc(e, decl);
    e.w32(EL, decl);
    e.w32(EL + 0x10, 1);
    dev = e.r32(::game::exe::var::mission::renderer);
    e.w32(s + 0x1CC, call_i(e, vfn(e, dev, 0x40), dev, {EL}));
    call_v(e, ::game::exe::fn::menu::setCorners, mesh, {0, vb});                               // Geometry_SetVertexStream
    release_rc(e, vb);
    n = e.r32(s + 0x190);
    dev = e.r32(::game::exe::var::mission::renderer);
    const u32 ib = call_i(e, vfn(e, dev, 0x60), dev, {n * 6, 1, 0x65});
    u32 p = call_i(e, vfn(e, ib, 0xC), ib, {0, 0, 0});                // Lock
    for (u32 i = 0; i < e.r32(s + 0x190); ++i, p += 12) {
        const u16 a = (u16)(i * 4);
        e.w16(p, a);
        e.w16(p + 2, (u16)(a + 1));
        e.w16(p + 4, (u16)(a + 2));
        e.w16(p + 6, (u16)(a + 2));
        e.w16(p + 8, (u16)(a + 3));
        e.w16(p + 10, a);
        for (u32 k = 0; k < 2; ++k) {
            const u32 so = 0x48 + 8 * k, oo = 0x58 + 4 * k;
            const u32 sp = nstr_make(e, SL, 0, ::game::exe::var::strings::empty);
            const u32 sl = e.r32(SL);
            const u32 rs = e.r32(e.r32(s + 0x18C) + 4 * i) + so;
            bool ne;
            if (e.r32(rs) == 0) ne = sl != 0;
            else if (sl == 0) ne = true;
            else ne = call_i(e, ::game::exe::fn::other::stricmp, 0, {e.r32(rs + 4), sp}) != 0;   // _stricmp
            if (sp) pool_return_block(e, sp, e.r32(SL) + 1);
            const u32 slot = e.r32(s + 0x18C) + 4 * i;
            if (ne) {
                u32 name = e.r32(e.r32(slot) + so + 4);
                if (!name) name = ::game::exe::var::data::data_10902A4;
                const u32 it = call_i(e, ::game::exe::fn::effects::findPicture, e.r32(::game::exe::var::effects::atlas), {name});   // TextureAtlas_FindItem
                e.w32(e.r32(slot) + oo, it);
            } else {
                e.w32(e.r32(slot) + oo, 0);
            }
        }
        const u32 rec = e.r32(e.r32(s + 0x18C) + 4 * i);
        e.w32(rec + 0x34, x87copy(e.r32(rec + 8)));
        e.w32(rec + 0x38, x87copy(e.r32(rec + 0xC)));
    }
    call_v(e, vfn(e, ib, 0x10), ib, {});                              // Unlock
    call_v(e, ::game::exe::fn::menu::setNumbers, mesh, {ib});                                  // Geometry_SetIndexStream
    release_rc(e, ib);
    nstr_make(e, SA, 0xA, ::game::exe::var::text::flare_mshd);
    const u32 matA = call_i(e, ::game::exe::fn::menu::createMaterial, SA, {});                     // Material_CreateForEffectName
    nstr_free(e, SA);
    nstr_make(e, SB, 0xB, ::game::exe::var::text::flare2_mshd);
    const u32 matB = call_i(e, ::game::exe::fn::menu::createMaterial, SB, {});
    nstr_free(e, SB);
    u32 c0 = 0, c1 = 0, c2 = 0;
    for (u32 i = 0; i < e.r32(s + 0x190); ++i) {
        const u32 rec = e.r32(e.r32(s + 0x18C) + 4 * i);
        const u32 t = e.r32(rec);
        if (t == 0 || t == 1) {
            if (c1 == 0 && c0 == 0) call_v(e, ::game::exe::fn::material::setTextureSlot, matA, {0, e.r32(e.r32(rec + 0x58) + 8)});
            if (t == 0) ++c0; else ++c1;
        } else if (t == 2) {
            if (c2 == 0) {
                for (u32 j = 0; j < 2; ++j) {
                    const u32 r2 = e.r32(e.r32(s + 0x18C) + 4 * i);
                    const u32 tx = e.r32(r2 + 0x58 + 4 * j);
                    call_v(e, ::game::exe::fn::material::setTextureSlot, matB, {j, tx ? e.r32(tx + 8) : 0});
                }
            }
            ++c2;
        }
    }
    u32 bv = 0, bi = 0;     // exe ebx / ebp
    auto section = [&](u32 c, u32 mat) {
        const u32 a = call_i(e, ::game::exe::fn::section::take, 0x60, {});                  // DrawSectionPool_AllocateStaticSlot
        const u32 ds = a ? call_i(e, ::game::exe::fn::render::startSection, a, {}) : 0;            // DrawSection_Construct
        const u32 nv = c * 4;
        e.w32(ds + 8, 4);
        e.w32(ds + 0xC, bv);
        e.w32(ds + 0x10, nv);
        e.w32(ds + 0x14, bi);
        e.w32(ds + 0x18, nv >> 1);
        call_v(e, ::game::exe::fn::section::setMaterial, ds, {mat});                               // DrawSection_SetMaterial
        const u32 vs = call_i(e, ::game::exe::fn::effects::vertexStream, mesh, {0});                // Geometry_GetVertexStream(0)
        call_v(e, ::game::exe::fn::render::addStream, ds, {vs});                                // DrawSection_AppendVertexStream
        call_v(e, ::game::exe::fn::render::setLayout, ds, {e.r32(s + 0x1CC)});                  // DrawSection_SetVertexLayout
        call_v(e, ::game::exe::fn::menu::appendSection, mesh, {ds});                              // Geometry_AppendDrawSection
        release_rc(e, ds);
        bv += nv;
        bi += c * 6;
    };
    if (c0) section(c0, matA);
    if (c1) section(c1, matA);
    if (c2) section(c2, matB);
    release_rc(e, matA);
    release_rc(e, matB);
    call_v(e, ::game::exe::fn::menu::setMesh, s, {0, mesh, ::game::exe::floatBits(-1.0f), ::game::exe::floatBits(-1.0f)});      // GeneratedModel_SetGeometry(0, mesh, -1, -1)
    release_rc(e, mesh);
    const u32 r = call_i(e, ::game::exe::fn::effects::Flare_InitializeOcclusionResources, s, {});                         // Flare_InitializeOcclusionResources
    e.local_release(mark);
    return r;
}

// ------------------------------------------------------------------ 00B91D70 BSP_QuadTreeNode_Build (thiscall, ret 0)
// Node: +34 first child, child +3C next, child +48 bit 30 = active, +38 item count, +A4 root, +174 leaf flag (byte),
// +178 depth, +17C..+190 bounds (min xyz = 1e10, max xyz = -1e10).
// depth == 0 (root): reset own bounds, IncludeChildBounds(this; c, this+17C) (B91B20) for every active child (n++);
//   +174 = 0; n < 10 -> return. depth != 0: +38 < 5 or depth > 6 (unsigned) -> +174 = 1, return.
// +174 = 0. Two new nodes k = 0, 1: Mit_PoolAllocator_404_32_Allocate (B90800, ecx 10903F0) != 0 -> local S = Resize(0Ch, 1)
//   + memcpy(D636C0), Node_Construct(&S) (B6F5A0), [n] = D63650, n+178 = 0; free S; Node_PropagateRootRegistration(this+A4)
//   (B6D890, also for n == 0 as the exe); n+178 = this+178 + 1.
// Centre: every active child (RefreshWorldMatrix B6DB70 when !(+5C & 2)): sx += x (+120), sz += z (+128) (FLD/FSTP copy then
//   one rounded FADD), m = s / (float)(u32)count (FILD + 2^32 when negative). A = (+188 - +17C), B = (+190 - +184) kept in
//   the x87 register: A >= B (fcomi, NaN -> z) ? split x at mx : split z at mz.
// Both new nodes get the reset bounds. Local pointer array {data, size, cap} = 0, PointerArray_Reserve(this+38) (59E5E0),
//   push every active child (size == cap -> Reserve(max(2 cap, 1)) signed; data + 4 size != 0 -> store; size++).
// For each pushed child: s = st((x*nx + y*0.0) + z*nz) - d (FSTP, then one rounded FSUB + FSTP); s >= 0 -> new0 else new1
//   (NaN -> new1); IncludeChildBounds(this; c, new+17C), Node_SetParent(c; new) (B6E680).
// New nodes: [n+38] != 0 (getter B6D980 inlined) -> Node_SetParent(n; this), Build(n) recursion (C++); else n != 0 ->
//   Node_UnlinkAndRelease (B6DFA0). Array teardown as the exe: cap < 0 -> new(4) + copy size words + free(old) (dead code:
//   cap never negative), size < 0 -> zero words data[size..-1] (dead code), free(data) (_free BF6989, also data == 0).
template <class E>
void quadtree_node_build_b91d70(E& e, u32 s) {
    constexpr u32 kBig = 0x501502F9u, kNBig = 0xD01502F9u;            // [CE4970] 1e10, [CE4ADC] -1e10
    auto reset = [&](u32 n) {
        e.w32(n + 0x17C, kBig);
        e.w32(n + 0x180, kBig);
        e.w32(n + 0x184, kBig);
        e.w32(n + 0x188, kNBig);
        e.w32(n + 0x18C, kNBig);
        e.w32(n + 0x190, kNBig);
    };
    auto active = [&](u32 c) { return ((e.r32(c + 0x48) >> 30) & 1) != 0; };
    const u32 depth = e.r32(s + 0x178);
    if (depth == 0) {
        reset(s);
        u32 n = 0;
        for (u32 c = e.r32(s + 0x34); c; c = e.r32(c + 0x3C)) {
            if (active(c)) {
                call_v(e, ::game::exe::fn::other::BSP_QuadTreeNode_IncludeChildBounds, s, {c, s + 0x17C});               // IncludeChildBounds
                ++n;
            }
        }
        e.w8(s + 0x174, 0);
        if (n < 10) return;
    } else if (e.r32(s + 0x38) < 5 || depth > 6) {
        e.w8(s + 0x174, 1);
        return;
    }
    e.w8(s + 0x174, 0);
    const u32 mark = e.local_mark();
    const u32 STR = e.local(8), VEC = e.local(12);
    u32 ch[2];
    u32 flags = 0;
    for (int k = 0; k < 2; ++k) {
        u32 n = call_i(e, ::game::exe::fn::mit::poolAllocator40432Allocate, ::game::exe::var::scene::backValue4, {});                   // Mit_PoolAllocator_404_32_Allocate
        if (n) {
            nstr_make(e, STR, 0xC, ::game::exe::var::text::QuadTreeNode);
            flags |= 1;
            call_v(e, ::game::exe::fn::node::construct, n, {STR});                            // Node_Construct
            e.w32(n, ::game::exe::var::scene::tableQuadTree);
            e.w32(n + 0x178, 0);
        }
        ch[k] = n;
        if (flags & 1) {
            flags &= ~1u;
            nstr_free(e, STR);
        }
        call_v(e, ::game::exe::fn::ship::initModel, n, {e.r32(s + 0xA4)});                    // Node_PropagateRootRegistration
        e.w32(n + 0x178, e.r32(s + 0x178) + 1);
    }
    float sx = 0.0f, sz = 0.0f;
    u32 cnt = 0;
    for (u32 c = e.r32(s + 0x34); c; c = e.r32(c + 0x3C)) {
        if (!active(c)) continue;
        if (!(e.r8(c + 0x5C) & 2)) call_v(e, ::game::exe::fn::node::refreshWorld, c, {});        // RefreshWorldMatrix
        ++cnt;
        const float x = x87copy_f(e.r32(c + 0x120)), z = x87copy_f(e.r32(c + 0x128));
        sx = st(rnd3((double)x + sx));
        sz = st(rnd3((double)z + sz));
    }
    const float cf = u32_to_f(cnt);
    const float mx = st(rnd3((double)sx / cf));
    const float mz = st(rnd3((double)sz / cf));
    const double A = rnd3((double)e.rf(s + 0x188) - e.rf(s + 0x17C));
    const double B = rnd3((double)e.rf(s + 0x190) - e.rf(s + 0x184));
    float nx, nz, d;
    if (A >= B) {
        nx = 1.0f, nz = 0.0f, d = mx;
    } else {
        nx = 0.0f, nz = 1.0f, d = mz;
    }
    reset(ch[0]);
    reset(ch[1]);
    e.w32(VEC, 0);
    e.w32(VEC + 4, 0);
    e.w32(VEC + 8, 0);
    call_v(e, ::game::exe::fn::other::BSP_PointerArray_Reserve, VEC, {e.r32(s + 0x38)});                      // PointerArray_Reserve
    for (u32 c = e.r32(s + 0x34); c; c = e.r32(c + 0x3C)) {
        if (!active(c)) continue;
        const u32 cap = e.r32(VEC + 8);
        if (e.r32(VEC + 4) == cap) {
            i32 m = (i32)(cap + cap);
            if (!(m > 1)) m = 1;
            call_v(e, ::game::exe::fn::other::BSP_PointerArray_Reserve, VEC, {(u32)m});
        }
        const u32 q = e.r32(VEC) + e.r32(VEC + 4) * 4;
        if (q) e.w32(q, c);
        e.w32(VEC + 4, e.r32(VEC + 4) + 1);
    }
    const u32 beg = e.r32(VEC), end = beg + e.r32(VEC + 4) * 4;
    for (u32 q = beg; q != end; q += 4) {
        const u32 c = e.r32(q);
        if (!active(c)) continue;
        if (!(e.r8(c + 0x5C) & 2)) call_v(e, ::game::exe::fn::node::refreshWorld, c, {});
        const float x = x87copy_f(e.r32(c + 0x120)), y = x87copy_f(e.r32(c + 0x124)), z = x87copy_f(e.r32(c + 0x128));
        const float dot = st(rnd3(rnd3(rnd3((double)x * nx) + rnd3((double)y * 0.0)) + rnd3((double)z * nz)));
        const float sd = st(rnd3((double)dot - d));
        const u32 tgt = (sd >= 0.0f) ? ch[0] : ch[1];
        call_v(e, ::game::exe::fn::other::BSP_QuadTreeNode_IncludeChildBounds, s, {e.r32(q), tgt + 0x17C});
        call_v(e, ::game::exe::fn::node::putBelow, e.r32(q), {tgt});                         // Node_SetParent
    }
    for (int k = 0; k < 2; ++k) {
        const u32 n = ch[k];
        if (e.r32(n + 0x38) != 0) {
            call_v(e, ::game::exe::fn::node::putBelow, n, {s});
            quadtree_node_build_b91d70(e, n);
        } else if (n != 0) {
            call_v(e, ::game::exe::fn::effects::endNode, n, {});                               // Node_UnlinkAndRelease
            ch[k] = 0;
        }
    }
    const i32 cap = (i32)e.r32(VEC + 8);
    u32 size, data;
    if (cap < 0 && cap < 1) {
        const u32 np = call_i(e, kOpNew, 0, {4});
        size = e.r32(VEC + 4);
        if ((i32)size > 0) {
            const u32 delta = e.r32(VEC) - np;
            u32 a = np;
            for (u32 c = size; c; --c, a += 4)
                if (a) e.w32(a, e.r32(delta + a));
        }
        call_v(e, kFree2, 0, {e.r32(VEC)});
        data = np;
    } else {
        size = e.r32(VEC + 4);
        data = e.r32(VEC);
    }
    if ((i32)size < 0) {
        u32 a = data + size * 4;
        for (u32 c = 0u - size; c; --c, a += 4)
            if (a) e.w32(a, 0);
    }
    call_v(e, kFree2, 0, {data});
    e.local_release(mark);
}

}  // namespace wgeo
