// vfsa_misc.h - geometry index streams, resource containers, small forwards (port_vfs_asset_1211, 11/12/2026).
// CHUA THU game.
#pragma once
#include "vfsa_common.h"

namespace vfsa {

// ---------------------------------------------------------------- scalar deleting destructors
// 00BB8F90 MemoryStream (00BEF9C0) / 00B89FC0 ResourceInstance (00B89DB0) / 00A85AE0 SoundResourceOwner (00A85A50) /
// 00A796F0 DialogStreamTable (00A791D0): destroy(this); if (flags & 1) free(this); return this. ret 4.
template <class E>
u32 scalar_delete(E& e, u32 s, u32 flags, u32 dtor) {
    call_v(e, dtor, s, {});
    if (flags & 1) call_v(e, kFree, s, {s});
    return s;
}
// 00BE5790 FileStoreFactory (global 0109DB68, vt CFE9F4) / 00716560 GameResourceFactory (00E19B90, vt CFD7DC):
// singleton = 0; [this+4] = CE3818 (sub-object base vt); [this] = vt; if (flags & 1) free. ret 4 -> this.
template <class E>
u32 factory_delete(E& e, u32 s, u32 flags, u32 global, u32 vt) {
    const u32 sub = s ? s + 4 : 0;
    e.w32(global, 0);
    e.w32(sub, ::game::exe::vtable::NoTable);
    e.w32(s, vt);
    if (flags & 1) call_v(e, kFree, s, {s});
    return s;
}
// 007150B0 GameResourceFactory base: [00E19B90] = 0; [this] = CE3818; if (flags & 1) free. ret 4 -> this.
template <class E>
u32 factory_base_delete_7150b0(E& e, u32 s, u32 flags) {
    e.w32(::game::exe::var::data::data_E19B90, 0);
    e.w32(s, ::game::exe::vtable::NoTable);
    if (flags & 1) call_v(e, kFree, s, {s});
    return s;
}
// std::map/set empty-tree init: head = alloc(); head.isnil = 1; head.parent = head.left = head.right = head; size = 0.
// 00BDAFE0 (alloc 00BDABF0, isnil +21h, plain ret, EAX = head), 00BE5B30 (00BE5690, +19h, ret 8, EAX = this),
// 00B81000 (00B7E050, +19h, plain ret, EAX = this).
template <class E>
u32 tree_init(E& e, u32 s, u32 alloc, u32 nil_off) {
    e.w32(s + 4, call_i(e, alloc, s, {}));
    e.w8(e.r32(s + 4) + nil_off, 1);
    u32 h = e.r32(s + 4);
    e.w32(h + 4, h);
    h = e.r32(s + 4);
    e.w32(h, h);
    h = e.r32(s + 4);
    e.w32(h + 8, h);
    e.w32(s + 8, 0);
    return h;
}
// 00B19530 BSP_ResourceRegistry_IteratorCompareBits(other) ret 4 -> AL (EAX upper = [this+4] upper bytes).
template <class E>
u32 registry_iter_equal_b19530(E& e, u32 s, u32 o) {
    const u32 c = e.r32(s);
    if (c == 0 || c != e.r32(o)) invalid_param(e);
    const u32 a = e.r32(s + 4);
    return (a & 0xFFFFFF00u) | (a == e.r32(o + 4) ? 1u : 0u);
}

// ---------------------------------------------------------------- small forwards
// 004106D0 BSP_ArchiveReaderRef_ForwardSlot10(a, b, c, d) ret 10h -> [this+8] vt+10h(a, b, c, d).
template <class E>
u32 archive_ref_fwd10_4106d0(E& e, u32 s, u32 a, u32 b, u32 c, u32 d) {
    const u32 r = e.r32(s + 8);
    return call_i(e, vfn(e, r, 0x10), r, {a, b, c, d});
}
// 00718760 AuxResourceParser / 006FB000 ConvexObjectResourceParser _GetName(out) ret 4: out.Assign(const) -> out.
template <class E>
u32 parser_get_name(E& e, u32 out, u32 cstr) {
    call_v(e, kStrAssign, out, {cstr});
    return out;
}
// 00B86820 BSP_FallbackResource_DispatchToVisitor(v, x, y, z) ret 10h -> v vt+8(this, y).
template <class E>
u32 fallback_dispatch_b86820(E& e, u32 s, u32 v, u32 y) {
    return call_i(e, vfn(e, v, 8), v, {s, y});
}
// 007137F0 BSP_GameResource_BuildNodeInstanceGraph(a, float f) ret 8 -> 00B891A0(this, a, f) (fld/fstp copy of f).
template <class E>
u32 game_resource_build_graph_7137f0(E& e, u32 s, u32 a, u32 fbits_) {
    return call_i(e, ::game::exe::fn::files::BSP_Resource_BuildNodeInstanceGraph, s, {a, x87copy(fbits_)});
}

// ---------------------------------------------------------------- sound
// 00A85C40 BSP_SoundStream_SetPaused(bool) ret 4: if (b != [this+8]) and state [this+20h] in {1, 2}: [this+8] = b.
template <class E>
void sound_set_paused_a85c40(E& e, u32 s, u32 b) {
    const u8 dl = (u8)b;
    if (dl == e.r8(s + 8)) return;
    if (e.r32(s + 0x20) - 1u <= 1u) e.w8(s + 8, dl);
}

// ---------------------------------------------------------------- geometry index streams
// 00B73B70 BSP_Geometry_SetIndexStream(stream) ret 4: refcounted pointer assignment at [this+60h] (InterlockedInc /
// InterlockedDec at stream+4, release = vt+0 when the count reaches 0).
template <class E>
void geometry_set_index_stream_b73b70(E& e, u32 s, u32 ns) {
    const u32 old = e.r32(s + 0x60);
    if (old == ns) return;
    e.w32(s + 0x60, ns);
    if (ns) iat_call(e, kIatInterlockedInc, {ns + 4}, s);
    if (old && iat_call(e, kIatInterlockedDec, {old + 4}, s) == 0) call_v(e, vfn(e, old, 0), old, {});
}
// 00B495E0 BSP_LogicalIndexStreamPool_ReturnSlot(item) ret 4. Pool: +0C critical section, +28 block table, +34 lowest
// block with a free slot. Block: 32 items of 28h bytes, free list u16[32] at +500h, count u16 at +540h.
// NOTE: no bound check on the count (as exe): a 33rd return into one block (double return) writes the slot index over
// the count word itself (+540h). Kept identical; see REPORT.md (crash 02:57).
// Diag (vfsa_diag = 1, L 11/12): before the write, count >= 32 (free list full -> the write lands on/after +540h) or
// slot already in the free list (double return; scans min(count, 32) entries) -> ONE diag_log line
// (blk, slot, count, caller return address), then the exe behaviour unchanged. vfsa_diag = 0: no extra read at all.
template <class E>
void index_pool_return_b495e0(E& e, u32 pool, u32 item, u32 caller = 0) {
    const u32 cs = pool + 0xC;
    cs_enter(e, cs);
    const u32 bi = e.r32(item + 0x24);
    const u32 blk = e.r32(e.r32(pool + 0x28) + bi * 4);
    const i32 diff = (i32)(item - blk);
    const u16 idx = (u16)(diff / 40);
    const u16 n = e.r16(blk + 0x540);
    if (vfsa_diag) {
        u32 why = n >= 32 ? (u32)DIAG_COUNT_FULL : 0u;
        const u32 m = n < 32 ? n : 32u;
        for (u32 i = 0; i < m; ++i)
            if (e.r16(blk + 0x500 + 2 * i) == idx) { why |= DIAG_DOUBLE_RETURN; break; }
        if (why) diag_log(e, ::game::exe::fn::render::indexStream, blk, idx, n, caller, why);
    }
    e.w16(blk + (u32)n * 2 + 0x500, idx);
    e.w16(blk + 0x540, (u16)(e.r16(blk + 0x540) + 1));
    if (bi < e.r32(pool + 0x34)) e.w32(pool + 0x34, bi);
    cs_leave(e, cs);
}
// 00B4C1F0 BSP_LogicalIndexStream_DeletePooled(flags) ret 4: Destruct (00B4B6F0); flags&1 -> pool 0108FE50 ReturnSlot.
template <class E>
u32 index_stream_delete_b4c1f0(E& e, u32 s, u32 flags) {
    call_v(e, ::game::exe::fn::files::BSP_LogicalIndexStream_Destruct, s, {});
    if (flags & 1) call_v(e, ::game::exe::fn::render::indexStream, ::game::exe::var::render::indexStreams, {s});
    return s;
}
// 00B4B1E0 BSP_PhysicalBuffer_RegisterLogicalStream(stream) ret 4: add to the pointer array [this+8] {data, n, cap}
// unless already present (reserve 00B496A0 to max(2*cap, 1)). Renderer guard around it.
template <class E>
void physbuf_register_b4b1e0(E& e, u32 s, u32 item) {
    const Guard g = guard_enter(e);
    const u32 arr = s + 8;
    const u32 b = e.r32(s + 8);
    const u32 end = b + e.r32(s + 0xC) * 4;
    bool found = false;
    for (u32 p = b; p < end; p += 4)
        if (e.r32(p) == item) { found = (i32)(p - b) >> 2 != -1; break; }
    if (!found) {
        const u32 cap = e.r32(arr + 8);
        if (e.r32(arr + 4) == cap) {
            i32 m = (i32)(cap + cap);
            if (m <= 1) m = 1;
            call_v(e, ::game::exe::fn::other::BSP_NativePhysicalBufferPointerArray_Reserve, arr, {(u32)m});
        }
        const u32 slot = e.r32(arr) + e.r32(arr + 4) * 4;
        if (slot) e.w32(slot, item);
        e.w32(arr + 4, e.r32(arr + 4) + 1);
    }
    guard_leave(e, g);
}
inline u32 index_elem_size(u32 t) { return t == 0x65 ? 2u : t == 0x66 ? 4u : 0u; }
// 00B49B60 BSP_LogicalIndexStream_Lock(count, first, flags) ret 0Ch -> EAX pointer. Element size by format [+18h]
// (65h = 16 bit, 66h = 32 bit); bytes = count*size or [+14h]*size when 0; buffer [+8] vt+8(bytes, (base [+20h] + first)
// * size, 1, this+0Ch, flags).
template <class E>
u32 index_stream_lock_b49b60(E& e, u32 s, u32 count, u32 first, u32 flags) {
    const Guard g = guard_enter(e);
    u32 r = 0;
    const u32 buf = e.r32(s + 8);
    if (buf) {
        const u32 t = e.r32(s + 0x18);
        const u32 sz = index_elem_size(t);
        u32 bytes = sz * count;
        if (bytes == 0) bytes = e.r32(s + 0x14) * sz;
        const u32 off = (e.r32(s + 0x20) + first) * sz;
        r = call_i(e, vfn(e, buf, 8), buf, {bytes, off, 1, s + 0xC, flags});
    }
    guard_leave(e, g);
    return r;
}
// 00B49C70 BSP_LogicalIndexStream_Unlock: buffer [+8] vt+0Ch(). Renderer guard around it.
template <class E>
void index_stream_unlock_b49c70(E& e, u32 s) {
    const Guard g = guard_enter(e);
    const u32 buf = e.r32(s + 8);
    if (buf) call_v(e, vfn(e, buf, 0xC), buf, {});
    guard_leave(e, g);
}
// 00B4B6F0 BSP_LogicalIndexStream_Destruct: vt = D61DE0; dynamic (flags [+10h] & F000h == 1000h) -> buffer
// UnregisterLogicalStream (00B4B390); renderer 00B26900(this); release buffer ref; guard; base dtor 00BD30F0.
template <class E>
void index_stream_destruct_b4b6f0(E& e, u32 s) {
    e.w32(s, ::game::exe::vtable::RenderIndex);
    const Guard g = guard_enter(e);
    const u32 buf = e.r32(s + 8);
    if ((e.r32(s + 0x10) & 0xF000u) == 0x1000u) call_v(e, ::game::exe::fn::scene::PhysicalIndexBuffer_UnregisterLogicalStream, buf, {s});
    call_v(e, ::game::exe::fn::render::BSP_Renderer_UnregisterLogicalIndexStream, e.r32(kRenderer), {s});
    const u32 b = e.r32(s + 8);
    if (iat_call(e, kIatInterlockedDec, {b + 4}, s) == 0) call_v(e, vfn(e, b, 0), b, {});
    guard_leave(e, g);
    call_v(e, ::game::exe::fn::counted::end, s, {});
}
// 00B73770 BSP_StreamParameters_ComputeThresholdFade(dist, fadeK) ret 8 -> ST0 in [0, 1].
// a = level [this+50h] ? [this + 10h*level + 4] : 0.995; b = float(a*k); r = float(1 - (d - (a - b)) * (1/b)).
template <class R, class E>
float stream_threshold_fade_b73770(E& e, u32 s, u32 d_bits, u32 k_bits) {
    const u32 lvl = e.r32(s + 0x50);
    const u32 ab = lvl ? e.r32((lvl << 4) + s + 4) : ::game::exe::floatBits(0.995f);   // 0.995f at 00CE77DC
    const R a = (R)fbits(x87copy(ab));
    const float b = st<R>(a * (R)fbits(x87copy(k_bits)));
    const R x = (R)fbits(x87copy(d_bits));
    const R amb = (R)(a - (R)b);
    const R c = (R)(x - amb);
    const R inv = (R)((R)1 / (R)b);
    const R q = (R)(c * inv);
    const float r = st<R>((R)1 - q);
    if (0.0f > r) return 0.0f;
    if (r > 1.0f) return 1.0f;
    return r;
}

}  // namespace vfsa
