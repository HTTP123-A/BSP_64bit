// appc_init.h - app_core: container helpers + static/type initialisers (run at load or rarely).
// port_app_core_1211 (claude3, 11/12/2026). CHUA THU trong game. Translated from bsp_vanilla.exe (capstone, asm\*.asm).
#pragma once
#include "appc_env.h"

namespace appc {

// 0068E450 BSP_AwardTracker_FindHintDefinition (thiscall map, (out pair*, key), ret 8) -> out
// lower_bound (0x5FD0C0) then !(key < node.key) (NativeString_LessCaseInsensitive 0x443D00) else end (head = +4).
template <class E>
u32 award_find_hint_68e450(E& e, u32 s, u32 out, u32 key) {
    const u32 it = call_i(e, ::game::exe::fn::other::fn_5FD0C0, s, {key});
    if (!s) invalid_param(e);
    u32 node;
    if (it != e.r32(s + 4) && (call_i(e, ::game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, s, {key, it + 0xC}) & 0xFF) == 0) node = it;
    else node = e.r32(s + 4);
    e.w32(out, s);
    e.w32(out + 4, node);
    return out;
}

// 008E7930 BSP_PowerupItem_InitFromMessage67 (thiscall, (msg), ret 4)
template <class E>
void powerup_init_from_msg_8e7930(E& e, u32 s, u32 msg) {
    e.w32(s + 4, call_i(e, ::game::exe::fn::other::BSP_PowerUpManager_FindClassByName, e.r32(::game::exe::var::modifiers), {msg + 0x1C}));
    e.w32(s + 0xC, e.r32(msg + 0x24));
    const i32 id = (i32)e.r16(msg + 0x2E);
    u32 ent;
    if (id < (i32)e.r32(::game::exe::var::data::endOfFirstUnits))
        ent = e.r32((((u32)id - e.r32(::game::exe::var::planes::lowNumbers)) << 4) + e.r32(::game::exe::var::data::firstUnitTable) + 0xC);
    else
        ent = e.r32((((u32)id - e.r32(::game::exe::var::planes::highNumbers)) << 4) + e.r32(::game::exe::var::data::secondUnitTable) + 0xC);
    if (ent && (call_i(e, vfn(e, ent, 0x5C), ent, {0x1C}) & 0xFF)) {
        e.w32(s + 8, call_i(e, vfn(e, ent, 0x64), ent, {}));
        if (e.r32(e.r32(::game::exe::var::theGame) + 0x1FE4) == 2) e.w32(ent + 0x760, e.r32(s + 4));
        return;
    }
    e.w32(s + 8, 0);
}

// 007C3320 STL_UninitCopy (copy_backward, cdecl (first, last, dest_end), ret 0) of {RefPtr, float3} (16 bytes)
// -> new dest begin. RefPtr assign: InterlockedIncrement new / InterlockedDecrement old (0 -> vcall 0); floats FLD/FSTP.
template <class E>
u32 copy_backward_ref16_7c3320(E& e, u32 first, u32 last, u32 dend) {
    u32 s = last, d = dend;
    if (first == last) return dend;
    do {
        const u32 nv = e.r32(s - 0x10), ov = e.r32(d - 0x10);
        d -= 0x10;
        s -= 0x10;
        if (ov != nv) {
            e.w32(d, nv);
            if (nv) e.xinc(nv + 4);
            if (ov && e.xdec(ov + 4) == 0) call_v(e, vfn(e, ov, 0), ov, {});
        }
        e.w32(d + 4, x87copy(e.r32(s + 4)));
        e.w32(d + 8, x87copy(e.r32(s + 8)));
        e.w32(d + 0xC, x87copy(e.r32(s + 0xC)));
    } while (s != first);
    return d;
}

// 00697FD0 STL_UninitializedCopyVector16 (cdecl (first, last, dest), ret 0): Vector_Assign (0x697BD0, thiscall
// (dst elem, (src elem)), ret 4) per 16-byte element -> dest + ((last - first) >> 4 (sar)) * 16
template <class E>
u32 uninit_copy_vec16_697fd0(E& e, u32 first, u32 last, u32 dest) {
    const u32 r = (u32)(((i32)(last - first)) >> 4) * 16u + dest;
    for (u32 p = first; p != last; p += 0x10) call_v(e, ::game::exe::fn::other::STL_Vector_Assign_00697bd0, p + (dest - first), {p});
    return r;
}

// 0044DB60 STL_NativeStringRange_UninitializedFillN (stdcall (dest, n, value*), ret 0Ch) -> dest + n*8.
// Calls NativeString_UninitializedFill 0x44CE20 (ecx = dest, edx = n, [value*, alloc, value*, tag]); the exe passes
// its own ECX and a stack byte as the unused allocator / tag dwords: the port passes 0 (44CE20 reads only [ebp+8]).
template <class E>
u32 uninit_fill_strings_44db60(E& e, u32 dest, u32 n, u32 val) {
    const u32 a[4] = {val, 0, val, 0};
    e.call(::game::exe::fn::ships::STL_NativeString_UninitializedFill, dest, a, 4, RET_VOID, n);
    return dest + n * 8u;
}

// tree head init: head = AllocateBlankNode(this) (thiscall, ret 0); head->isnil = 1; head->left = parent = right = head
template <class E>
u32 tree_init_head(E& e, u32 s, u32 alloc, u32 isnil) {
    const u32 h = call_i(e, alloc, s, {});
    e.w32(s + 4, h);
    e.w8(h + isnil, 1);
    u32 x = e.r32(s + 4);
    e.w32(x + 4, x);
    x = e.r32(s + 4);
    e.w32(x, x);
    x = e.r32(s + 4);
    e.w32(x + 8, x);
    e.w32(s + 8, 0);
    return x;
}
// 007F8800 (ret 0, eax = head) / 0084F990 (ret 8, eax = this) / 008EBBB0 (ret 0, eax = this)
template <class E> u32 tree_init_7f8800(E& e, u32 s) { return tree_init_head(e, s, ::game::exe::fn::other::STL_ProfileTransientTree44_AllocateBlankNode, 0x29); }
template <class E> u32 tree_init_84f990(E& e, u32 s) { tree_init_head(e, s, ::game::exe::fn::other::fn_84F350, 0x19); return s; }
template <class E> u32 tree_init_8ebbb0(E& e, u32 s) { tree_init_head(e, s, ::game::exe::fn::other::STL_PowerupClassMap_AllocateBlankNode, 0xF9); return s; }

// type descriptor static init (guard byte; obj+0C = vtable; init(src); obj+4/+8 = src[0..1]; obj+0 = TypeId counter++)
template <class E>
void typeinfo_init(E& e, u32 obj, u32 guard, u32 vt, u32 init, u32 src) {
    if (e.r8(guard)) return;
    e.w8(guard, 1);
    e.w32(obj + 0xC, vt);
    call_v(e, init, src, {});
    e.w32(obj + 4, e.r32(src));
    e.w32(obj + 8, e.r32(src + 4));
    const u32 c = call_i(e, ::game::exe::fn::scene::typeCounter, 0, {});
    const u32 v = e.r32(c + 4);
    e.w32(c + 4, v + 1);
    e.w32(obj, v);
}
template <class E> void typeinfo_3dobject_b74f90(E& e, u32 s) { typeinfo_init(e, s, ::game::exe::var::describeType::made2, ::game::exe::var::scene::textC3dObject, ::game::exe::fn::typeInfo::initialize3dNode, ::game::exe::var::describeType::base); }
template <class E> void typeinfo_convex_ccec00(E& e) { typeinfo_init(e, ::game::exe::var::physics::kinds, ::game::exe::var::data::data_E19A94, ::game::exe::var::text::MConvexObject, ::game::exe::fn::files::BSP_InitializeSceneResource_00b869c0, ::game::exe::var::data::sceneResourceType); }
template <class E> void typeinfo_memfile_cd8fc0(E& e) { typeinfo_init(e, ::game::exe::var::data::data_109DBA0, ::game::exe::var::data::data_109DB94, ::game::exe::var::text::cMemoryFile, ::game::exe::fn::script::BSP_FileType_InitializeDescriptor, ::game::exe::var::data::data_109DB58); }

// static construct + atexit(dtor) (0xBF6FF5, cdecl) -> eax of atexit
constexpr u32 kAtexit = ::game::exe::fn::scene::atEnd;
template <class E> u32 weakhandle_pool_init_cd8a60(E& e) { call_v(e, ::game::exe::fn::other::BSP_Pool128x16_Construct, ::game::exe::var::data::data_109CE94, {}); return call_i(e, kAtexit, 0, {::game::exe::fn::shared::WeakHandlePool_DestroyStatic}); }
template <class E> u32 localenode_pool_init_cc8d30(E& e) { call_v(e, ::game::exe::fn::app::BSP_LocaleNodePool_Initialize, ::game::exe::var::data::data_E1768C, {}); return call_i(e, kAtexit, 0, {::game::exe::fn::menu::LocaleNodePool_DestroyAtExit}); }
template <class E> u32 langcatalog_reg_shutdown_cd2da0(E& e) { return call_i(e, kAtexit, 0, {::game::exe::fn::mixed::LanguageCatalog_Shutdown}); }

}  // namespace appc
