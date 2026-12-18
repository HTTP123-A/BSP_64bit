// wgeo_l5_tree.h - world_geo luot 5, group TREE (port_world_geo_1211, 11/12/2026). CHUA THU trong game.
// fn 91 00AE5160 TreeGroupType_Construct, fn 92 00B1A4F0 NativeResourceCache_FindOrLoad (bsp_names: load_native_sampler_cache),
// fn 93 00AF3440 NativeTraceline_AttachGeometry. capstone listings: agents\claude3\port_world_geo_1211\asm (+ fdis for children).
// All three have an MSVC SEH frame (fs:[0]) in the exe: the port has none (luot 2 practice); exceptions from exe children
// pass through the C++ frames, nothing here catches. Only the EH cleanup of locals (NativeString storage) is lost on throw.
#pragma once
#include "wgeo_l4.h"

namespace wgeo {

constexpr u32 kTrStrResize = ::game::exe::fn::other::BSP_NativeString_Resize;   // BSP_NativeString_Resize thiscall(len, keep) ret 8; NativeString = {u32 len, char* data}
constexpr u32 kTrStrAssignC = ::game::exe::fn::other::BSP_NativeString_Assign;  // BSP_NativeString_Assign thiscall(const char*) ret 4
constexpr u32 kTrStricmp = ::game::exe::fn::other::stricmp;     // __stricmp (cdecl)
constexpr u32 kTrMatForEffect = ::game::exe::fn::menu::createMaterial;   // BSP_Material_CreateForEffectName thiscall(NativeString*) ret 0 -> material
constexpr u32 kTrSetTexSlot = ::game::exe::fn::material::setTextureSlot;     // BSP_Material_SetTextureSlot thiscall(slot, tex) ret 8
constexpr u32 kTrDevice = ::game::exe::var::mission::renderer;         // [device] (vt+5C CreateVertexStream, vt+64 LoadTexture)

// dst = src (NativeString copy, inlined in the exe): skipped when dst == src; Resize(src.len, 1) then memcpy(dst.data,
// src.data, dst.len) only if src.len != 0 (no NUL copied).
template <class E> inline void tr_nstr_assign(E& e, u32 dst, u32 src) {
    if (dst == src) return;
    call_v(e, kTrStrResize, dst, {e.r32(src), 1});
    if (e.r32(src) != 0) call_v(e, kMemcpy, 0, {e.r32(dst + 4), e.r32(src + 4), e.r32(dst)});
}
// NativeString destructor (inlined): storage back to the sized pool, size len + 1.
template <class E> inline void tr_nstr_free(E& e, u32 s) {
    const u32 p = e.r32(s + 4);
    if (p) pool_return_block(e, p, e.r32(s) + 1);
}

// ------------------------------------------------------------------ 00AE5160 BSP_TreeGroupType_Construct (thiscall, ret 4) -> this
// a0 = NativeString* name. +0/+4 = 0, +18 = -1e10, +1C = 1e10 (movss copies of [CE4ADC] / [CE4970]), strings +28/+30/+38
// = {0,0}; +38 = name. +0 = LoadDefaultFactory(ResourceManager, name) (4C1400 / B80D70), +4 = factory vt+8 (0, 1.0f),
// GeneratedModelFinder_Visit(this, [+4]+C) (AE2CB0 ret 4, sets +8 = model). geom = model+180 (B74640 GetGeometry(0)).
// geom+50 != 0 (B72B30) ? (+20, +24) = slot 0 (B732B0: geom+10) +8 / +C : (0, geom+58 - 1) (B72B40). Elements [geom+54][i]
// (B732C0). +30 = name of the texture of element[+20]+20 (word +34 > 0 signed ? [+10] : 0, B33E40 = tex+8),
// +28 = effect name ([+7C]+B8, B172D0). +C / +10 = sum over i in [+20, +24] (unsigned, +24 re-read) of element +10 / +18.
// B732D0 ComputeBounds(geom), +14 = (geom+A8) - (geom+9C) (B726A0 = geom+98; x87 FLD/FSTP copies, one FSUB, FSTP).
// +40 = Material_CreateForEffectName(+28); tex = device vt+64(&tmp, 0), tmp = copy of the C string [+34] (0 -> F8C260 "")
// incl. NUL; SetTextureSlot(+40, 0, tex); +44 = 0; tex released (InterlockedDecrement, vt0 at 0).
// Getters B74640/B72B30/B732B0/B72B40/B732C0/B33E40/B172D0/B726A0 (1-3 insns, pure loads / lea) are inlined.
template <class E>
u32 treegroup_construct_ae5160(E& e, u32 s, u32 name) {
    e.w32(s, 0);
    e.w32(s + 4, 0);
    e.w32(s + 0x18, 0xD01502F9u);                                   // -1e10
    e.w32(s + 0x1C, 0x501502F9u);                                   // 1e10
    e.w32(s + 0x28, 0);
    e.w32(s + 0x2C, 0);
    e.w32(s + 0x30, 0);
    e.w32(s + 0x34, 0);
    e.w32(s + 0x38, 0);
    e.w32(s + 0x3C, 0);
    tr_nstr_assign(e, s + 0x38, name);
    const u32 rm = call_i(e, ::game::exe::fn::effects::resources, 0, {});                      // ResourceManager_GetSingleton
    const u32 fac = call_i(e, ::game::exe::fn::effects::loadDefaultResource, rm, {name});                // LoadDefaultFactory
    e.w32(s, fac);
    const u32 r = call_i(e, vfn(e, fac, 8), fac, {0, 0x3F800000u}); // fld1 / fstp -> 1.0f
    e.w32(s + 4, r);
    call_v(e, ::game::exe::fn::models::BSP_GeneratedModelFinder_Visit, s, {e.r32(r + 0xC)});                       // GeneratedModelFinder_Visit
    auto geom = [&]() { return e.r32(e.r32(s + 8) + 0x180); };
    auto elem = [&](u32 i) { return e.r32(e.r32(geom() + 0x54) + 4 * i); };
    if (e.r32(geom() + 0x50) != 0) {
        e.w32(s + 0x20, e.r32(geom() + 0x10 + 8));
        e.w32(s + 0x24, e.r32(geom() + 0x10 + 0xC));
    } else {
        e.w32(s + 0x20, 0);
        e.w32(s + 0x24, e.r32(geom() + 0x58) - 1);
    }
    u32 t = e.r32(elem(e.r32(s + 0x20)) + 0x20);
    const u32 tex = ((int16_t)e.r16(t + 0x34) > 0) ? e.r32(t + 0x10) : 0;
    tr_nstr_assign(e, s + 0x30, tex + 8);
    t = e.r32(elem(e.r32(s + 0x20)) + 0x20);
    tr_nstr_assign(e, s + 0x28, e.r32(t + 0x7C) + 0xB8);
    e.w32(s + 0xC, 0);
    e.w32(s + 0x10, 0);
    for (u32 i = e.r32(s + 0x20); i <= e.r32(s + 0x24); ++i) {
        e.w32(s + 0xC, e.r32(s + 0xC) + e.r32(elem(i) + 0x10));
        e.w32(s + 0x10, e.r32(s + 0x10) + e.r32(elem(i) + 0x18));
    }
    call_v(e, ::game::exe::fn::other::BSP_TreeGroupType_ComputeBounds_Provisional, geom(), {});                                // ComputeBounds
    const u32 b = geom() + 0x98;
    const float lo = x87copy_f(e.r32(b + 4)), hi = x87copy_f(e.r32(b + 0x10));
    e.wf(s + 0x14, st(rnd3((double)hi - (double)lo)));
    e.w32(s + 0x40, call_i(e, kTrMatForEffect, s + 0x28, {}));
    u32 src = e.r32(s + 0x34);
    if (src == 0) src = ::game::exe::var::data::data_F8C260;
    const u32 m = e.local_mark();
    const u32 L = e.local(8);
    e.w32(L, 0);
    e.w32(L + 4, 0);
    u32 len = 0;
    while (e.r8(src + len)) ++len;
    call_v(e, kTrStrResize, L, {len, 1});
    if (e.r32(L + 4)) call_v(e, kMemcpy, 0, {e.r32(L + 4), src, e.r32(L) + 1});
    const u32 dev = e.r32(kTrDevice);
    const u32 tx = call_i(e, vfn(e, dev, 0x64), dev, {L, 0});
    tr_nstr_free(e, L);
    call_v(e, kTrSetTexSlot, e.r32(s + 0x40), {0, tx});
    e.w32(s + 0x44, 0);
    if (tx) release_rc(e, tx);
    e.local_release(m);
    return s;
}

// ------------------------------------------------------------------ 00B1A4F0 NativeResourceCache_FindOrLoad (thiscall, ret 0x10)
// (name NativeString*, arg, addref bool, create bool) -> resource. Records (0x2C, vector at this+4 / count this+8):
// {+0 NativeString name, +8 alias list (+C head sentinel, +10 count), +14..+24 file date, +28 resource}; list node:
// {+0 next, +4 prev, +8 NativeString}.
// N = normalized copy of name. 1) For each record: first alias node equal to N (len equal, then len 0 or _stricmp == 0);
//    if found, its resource != 0 -> done, else next record. 2) Not found: R = vt+4(&tmp, &N, arg) (resolved name),
//    normalized; R != N -> the FIRST record whose first alias (front(), invalid_param if the list is empty) equals R
//    gets N appended; its resource != 0 -> done, else 3). 3) create == 0 -> 0. Else res = vt+8(&R, arg), local
//    record {R, list [R (+ N if N != R)], date = VFS_GetFileDate([109CEEC], &R), res} appended (B1A3C0), destroyed
//    (4D45A0). Result: found -> vt+C(found) ; created -> addref && res ? vt+C(res) : res.
// String compare (inlined in the exe 4 times): a.len == 0 ? -(b.len != 0) : b.len == 0 ? 1 : _stricmp(a.data, b.data).
// The loop-1 checked-iterator compare `lea eax,[ebp-4]; cmp eax,eax` is always equal (no call); its other two
// invalid_param checks (node == [head ptr]) cannot fire but are kept. The exe keeps `found` and tmp.len in the same
// stack slot (both 0 when vt+4 runs; vt+4 constructs tmp).
template <class E> inline u32 tr_nstr_cmp(E& e, u32 a, u32 b) {
    if (e.r32(a) == 0) return (e.r32(b) != 0) ? 0xFFFFFFFFu : 0u;
    if (e.r32(b) == 0) return 1;
    return call_i(e, kTrStricmp, 0, {e.r32(a + 4), e.r32(b + 4)});
}
// alias list push_back (inlined): node = AllocateCopy(list, head, head->prev, str) (4CE6F0 ret C), GrowCount(list, 1)
// (4CE780 ret 4), head->prev = node, node->prev->next = node. list = record + 8 (head at list + 4).
template <class E> inline void tr_alias_push_back(E& e, u32 list, u32 str) {
    const u32 head = e.r32(list + 4);
    const u32 node = call_i(e, ::game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, list, {head, e.r32(head + 4), str});
    call_v(e, ::game::exe::fn::other::BSP_NativeAliasList_GrowCount, list, {1});
    e.w32(head + 4, node);
    e.w32(e.r32(node + 4), node);
}
// node / record name equal to str: lengths equal first, then the compare above (a = node name at +8).
template <class E> inline bool tr_nstr_node_eq(E& e, u32 nm, u32 str) {
    if (e.r32(nm) != e.r32(str)) return false;
    return tr_nstr_cmp(e, nm, str) == 0;
}
template <class E>
u32 rescache_find_or_load_b1a4f0(E& e, u32 s, u32 name, u32 arg, u32 addref, u32 create) {
    call_v(e, ::game::exe::fn::effects::pumpMessages, e.r32(::game::exe::var::application), {});                      // Win32Platform_PumpLoadMessages
    const u32 m = e.local_mark();
    const u32 N = e.local(8), R = e.local(8), T = e.local(8), rec = e.local(0x2C), D = e.local(0x14);
    e.w32(N, 0);
    e.w32(N + 4, 0);
    tr_nstr_assign(e, N, name);
    call_v(e, ::game::exe::fn::effects::normalizePath, N, {});                                     // Path_NormalizeResourceName
    u32 found = 0;
    {
        const u32 beg = e.r32(s + 4), end = e.r32(s + 8) * 0x2C + beg;
        for (u32 it = beg; it != end; it += 0x2C) {
            const u32 hp = it + 0xC, head = e.r32(hp);
            u32 n = e.r32(head);
            bool hit = false;
            while (n != head) {
                if (n == e.r32(hp)) invalid_param(e);
                if (tr_nstr_node_eq(e, n + 8, N)) { hit = true; break; }
                if (n == e.r32(hp)) invalid_param(e);
                n = e.r32(n);
            }
            if (hit) {
                found = e.r32(it + 0x28);
                if (found) break;
            }
        }
    }
    e.w32(R, 0);
    e.w32(R + 4, 0);
    u32 result = 0;
    bool done = false;
    if (found) {
        result = call_i(e, vfn(e, s, 0xC), s, {found});
        done = true;
    } else {
        e.w32(T, 0);
        const u32 ts = call_i(e, vfn(e, s, 4), s, {T, N, arg});
        tr_nstr_assign(e, R, ts);
        tr_nstr_free(e, T);
        call_v(e, ::game::exe::fn::effects::normalizePath, R, {});
        if (tr_nstr_cmp(e, R, N) != 0) {
            const u32 beg = e.r32(s + 4), end = e.r32(s + 8) * 0x2C + beg;
            for (u32 b = beg; b != end; b += 0x2C) {
                const u32 head = e.r32(b + 0xC);
                const u32 n = e.r32(head);
                if (n == head) invalid_param(e);
                if (!tr_nstr_node_eq(e, n + 8, R)) continue;
                tr_alias_push_back(e, b + 8, N);
                found = e.r32(b + 0x28);
                if (found) {
                    result = call_i(e, vfn(e, s, 0xC), s, {found});
                    done = true;
                }
                break;
            }
        }
        if (!done && !(create & 0xFF)) {
            result = 0;
            done = true;
        }
    }
    if (!done) {
        const u32 res = call_i(e, vfn(e, s, 8), s, {R, arg});
        e.w32(rec, 0);
        e.w32(rec + 4, 0);
        e.w32(rec + 0xC, call_i(e, ::game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, rec + 8, {}));         // PooledStringList_AllocateSentinel
        e.w32(rec + 0x10, 0);
        for (u32 k = 0x24; k >= 0x14; k -= 4) e.w32(rec + k, 0);
        call_v(e, kTrStrResize, rec, {e.r32(R), 1});
        if (e.r32(R) != 0) call_v(e, kMemcpy, 0, {e.r32(rec + 4), e.r32(R + 4), e.r32(rec)});
        tr_alias_push_back(e, rec + 8, R);
        const u32 dt = call_i(e, ::game::exe::fn::effects::fileDate, e.r32(::game::exe::var::mission::fileSystem), {D, R});   // VFS_GetFileDate(out, name) -> out
        for (u32 k = 0; k < 0x14; k += 4) e.w32(rec + 0x14 + k, e.r32(dt + k));
        if (tr_nstr_cmp(e, N, R) != 0) tr_alias_push_back(e, rec + 8, N);
        e.w32(rec + 0x28, res);
        call_v(e, ::game::exe::fn::scene::NativeResourceRecordVector_Append, s + 4, {rec});                           // NativeResourceRecordVector_Append
        result = ((addref & 0xFF) && res) ? call_i(e, vfn(e, s, 0xC), s, {res}) : res;
        call_v(e, ::game::exe::fn::other::BSP_StringAliasRecord_Destroy, rec, {});                                // StringAliasRecord_Destroy
    }
    tr_nstr_free(e, R);
    tr_nstr_free(e, N);
    e.local_release(m);
    return result;
}

// ------------------------------------------------------------------ 00AF3440 BSP_NativeTraceline_AttachGeometry (thiscall, ret 8)
// (src, a1). Guard on the global critical section [F8C284] (EnterCS + [cs+18]++ if != 0; the copy read at entry is left
// at the end). +184 = src; src+4 byte -> +1A0 = (float)(i32)src+8 (cvtsi2ss). +188 = new(n * 14h, overflow -> FFFFFFFF)
// (n = src+20), +190 = +18C = 0. mesh = MeshObjectPool slot (B73B60, tail jmp B73A10 with its own ECX) -> MeshObject_Construct
// (B73D70) or 0. GeneratedModel_SetGeometry(this; 0, mesh, -1.0f, -1.0f) (B75170 ret 10). vs = device vt+5C(2n+2, 1000h,
// src+40) (n re-read); Geometry_SetVertexStream(mesh; 0, vs), vs released. ds = DrawSection_Create (533FA0).
// mat: NativeString "traceline.mshd" (D5D934, 41E870) -> Material_CreateForEffectName; the exe has 3 copies of this for
// src+48 == 0 / == 1 / else, identical but for the stack slot -> one path here. Param string "AnimFrac" (D5D928, Resize 8 +
// memcpy 9) -> Material_RegisterFloatParameter(mat; &str, this+1AC) (B18B20 ret 8). SetTextureSlot(mat; 0,
// [[src+4C]]+8), DrawSection_SetMaterial(ds; mat), mat released. ds +8 = 5, +C/+14/+10/+18 = 0; AppendVertexStream(ds;
// [mesh+64]) (B73260 GetVertexStream(0) inlined), SetVertexLayout(ds; src+44), Geometry_AppendDrawSection(mesh; ds)
// (B73C60, tail jmp InterlockedIncrement), ds and mesh released, Node_PropagateRootRegistration(this; a1) (B6D890 ret 4).
// The exe's eax at return is whatever LeaveCriticalSection left (or 0): the hook entry is void.
template <class E>
void trace_attach_geometry_af3440(E& e, u32 s, u32 src, u32 a1) {
    const u32 cs = e.r32(::game::exe::var::data::data_F8C284);
    if (cs) {
        iat_call1(e, kIatEnterCS, cs);
        e.w32(cs + 0x18, e.r32(cs + 0x18) + 1);
    }
    e.w32(s + 0x184, src);
    if (e.r8(src + 4)) e.wf(s + 0x1A0, (float)(i32)e.r32(src + 8));
    const uint64_t sz = (uint64_t)e.r32(src + 0x20) * 0x14u;
    const u32 p = call_i(e, kOpNew, 0, {(sz >> 32) ? 0xFFFFFFFFu : (u32)sz});
    e.w32(s + 0x188, p);
    e.w32(s + 0x190, 0);
    e.w32(s + 0x18C, 0);
    const u32 ms = call_i(e, ::game::exe::fn::menu::allocateMesh, 0xBC, {});                   // MeshObject_AllocationContextEntry
    const u32 mesh = ms ? call_i(e, ::game::exe::fn::menu::constructMesh, ms, {}) : 0;          // MeshObject_Construct
    call_v(e, ::game::exe::fn::menu::setMesh, s, {0, mesh, ::game::exe::floatBits(-1.0f), ::game::exe::floatBits(-1.0f)});    // SetGeometry(0, mesh, -1, -1)
    const u32 dev = e.r32(kTrDevice);
    const u32 vs = call_i(e, vfn(e, dev, 0x5C), dev, {2 * e.r32(src + 0x20) + 2, 0x1000, e.r32(src + 0x40)});
    call_v(e, ::game::exe::fn::menu::setCorners, mesh, {0, vs});                              // Geometry_SetVertexStream
    release_rc(e, vs);
    const u32 ds = call_i(e, ::game::exe::fn::menu::createSection, 0, {});                      // DrawSection_Create
    const u32 m = e.local_mark();
    const u32 L = e.local(8), P = e.local(8);
    call_v(e, kTrStrAssignC, L, {::game::exe::var::text::traceline_mshd});                           // "traceline.mshd"
    const u32 mat = call_i(e, kTrMatForEffect, L, {});
    tr_nstr_free(e, L);
    e.w32(P, 0);
    e.w32(P + 4, 0);
    call_v(e, kTrStrResize, P, {8, 1});
    if (e.r32(P + 4)) call_v(e, kMemcpy, 0, {e.r32(P + 4), ::game::exe::var::text::AnimFrac, e.r32(P) + 1});   // "AnimFrac"
    call_v(e, ::game::exe::fn::effects::numberOfMaterial, mat, {P, s + 0x1AC});                        // Material_RegisterFloatParameter
    tr_nstr_free(e, P);
    call_v(e, kTrSetTexSlot, mat, {0, e.r32(e.r32(e.r32(src + 0x4C)) + 8)});
    call_v(e, ::game::exe::fn::section::setMaterial, ds, {mat});                                  // DrawSection_SetMaterial
    release_rc(e, mat);
    e.w32(ds + 8, 5);
    e.w32(ds + 0xC, 0);
    e.w32(ds + 0x14, 0);
    e.w32(ds + 0x10, 0);
    e.w32(ds + 0x18, 0);
    call_v(e, ::game::exe::fn::render::addStream, ds, {e.r32(mesh + 0x64)});                   // AppendVertexStream(GetVertexStream(0))
    call_v(e, ::game::exe::fn::render::setLayout, ds, {e.r32(src + 0x44)});                    // SetVertexLayout
    call_v(e, ::game::exe::fn::menu::appendSection, mesh, {ds});                                 // Geometry_AppendDrawSection
    release_rc(e, ds);
    release_rc(e, mesh);
    call_v(e, ::game::exe::fn::ship::initModel, s, {a1});                                    // Node_PropagateRootRegistration
    if (cs) {
        e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
        iat_call1(e, kIatLeaveCS, cs);
    }
    e.local_release(m);
}

}  // namespace wgeo
