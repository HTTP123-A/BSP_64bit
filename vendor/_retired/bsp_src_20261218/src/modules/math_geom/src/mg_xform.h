// mg_xform.h - scene Transform / EntityPose hierarchy of the math_geom cluster (port_math_geom_1211, 11/12/2026).
// CHUA THU GAME. Hot path (Sphere_TransformAffine / SetWorldMatrix / SetLocalMatrix / RefreshWorldMatrix).
// stage11_math_1412 (14/12/2026): the math and the cache-flag rules moved to mgf_xform.h (pure, x86 + x64); the
// functions below are thin Env adapters (same names + signatures) that walk the exe objects through named field
// offsets of mgf::TransformNode / mgf::EntityPose and call the pure functions.
//
// Transform node layout (capstone 00B6DA30..00B6E870): +30h parent, +34h first child, +3Ch next sibling,
// +5Ch flags (2 = world valid, 8 = inverse world valid), +60h inverse world (cache), +A0h group (vcall +3Ch = notify),
// +B0h local matrix, +F0h world matrix (+120h = world position), +138h flags2 (bits 4,5 = world-derived caches).
// vtable +34h = SetWorldMatrix-like (1 arg), +40h = world-changed hook (0 args).
// EntityPose layout (00414DB0): +3Ch parent, +74h local, +C8h byte valid, +CCh world, +FCh world position, +10Ch byte.
#pragma once
#include "mg_mat.h"
#include "mgf_xform.h"

namespace mg {

// named field offsets (from the typed views, so the static_asserts of mgf_xform.h cover them)
namespace tnode {
constexpr u32 parent = static_cast<u32>(offsetof(mgf::TransformNode, parent));
constexpr u32 first_child = static_cast<u32>(offsetof(mgf::TransformNode, first_child));
constexpr u32 next_sibling = static_cast<u32>(offsetof(mgf::TransformNode, next_sibling));
constexpr u32 flags = static_cast<u32>(offsetof(mgf::TransformNode, flags));
constexpr u32 inverse_world = static_cast<u32>(offsetof(mgf::TransformNode, inverse_world));
constexpr u32 group = static_cast<u32>(offsetof(mgf::TransformNode, group));
constexpr u32 local = static_cast<u32>(offsetof(mgf::TransformNode, local));
constexpr u32 world = static_cast<u32>(offsetof(mgf::TransformNode, world));
constexpr u32 world_position = world + mgf::kMatTranslation;
constexpr u32 derived_flags = static_cast<u32>(offsetof(mgf::TransformNode, derived_flags));
}  // namespace tnode
namespace epose {
constexpr u32 parent = static_cast<u32>(offsetof(mgf::EntityPose, parent));
constexpr u32 local = static_cast<u32>(offsetof(mgf::EntityPose, local));
constexpr u32 world_valid = static_cast<u32>(offsetof(mgf::EntityPose, world_valid));
constexpr u32 world = static_cast<u32>(offsetof(mgf::EntityPose, world));
constexpr u32 world_position = world + mgf::kMatTranslation;
constexpr u32 cleared_on_refresh = static_cast<u32>(offsetof(mgf::EntityPose, cleared_on_refresh));
}  // namespace epose

// Env <-> Mat44f / Vec3f, bit-exact (a signalling NaN is kept: the exe's raw copies must see it)
template <class E> inline mgf::Mat44f xf_load_mat(E& e, u32 a) {
    mgf::Mat44f m;
    for (u32 i = 0; i < 16; ++i) { const u32 b = e.r32(a + 4 * i); std::memcpy(&m.m[i], &b, 4); }
    return m;
}
template <class E> inline void xf_store_mat(E& e, u32 a, const mgf::Mat44f& m) {
    for (u32 i = 0; i < 16; ++i) { u32 b; std::memcpy(&b, &m.m[i], 4); e.w32(a + 4 * i, b); }
}
template <class E> inline mgf::Vec3f xf_load_vec3(E& e, u32 a) {
    mgf::Vec3f v;
    const u32 b[3] = {e.r32(a), e.r32(a + 4), e.r32(a + 8)};
    std::memcpy(&v, b, 12);
    return v;
}

// 00B6D4D0 BSP_Matrix_ComposeAffine (ecx = out, edx = L, [4] = P; ret 4): out = L * P (affine, column 3 = 0,0,0,1)
// out == L or out == P is reproduced (same object in the pure call); a partial overlap is not (no caller does it).
template <class R, class E> inline void compose_affine_b6d4d0(E& e, u32 out, u32 L, u32 P) {
    mgf::Mat44f o = xf_load_mat(e, out);
    if (out == L && out == P) {
        mgf::compose_affine<R>(o, o, o);
    } else if (out == L) {
        const mgf::Mat44f p = xf_load_mat(e, P);
        mgf::compose_affine<R>(o, o, p);
    } else if (out == P) {
        const mgf::Mat44f l = xf_load_mat(e, L);
        mgf::compose_affine<R>(o, l, o);
    } else {
        const mgf::Mat44f l = xf_load_mat(e, L), p = xf_load_mat(e, P);
        mgf::compose_affine<R>(o, l, p);
    }
    xf_store_mat(e, out, o);
}
// 00B63B30 BSP_Matrix_InvertOrthogonalScaledAffine (ecx = out, edx = M; ret 0; eax = out):
// out = M (raw copy); 3x3 = transpose(M) / |row|^2; translation = -(t * out3x3). out == M reproduced.
template <class R, class E> inline u32 invert_ortho_scaled_b63b30(E& e, u32 out, u32 M) {
    mgf::Mat44f o = xf_load_mat(e, M);
    if (out == M) {
        mgf::invert_ortho_scaled<R>(o, o);
    } else {
        const mgf::Mat44f m = o;
        mgf::invert_ortho_scaled<R>(o, m);
    }
    xf_store_mat(e, out, o);
    return out;
}
template <class E> inline u32 vt_fn(E& e, u32 obj, u32 off) { return e.r32(e.r32(obj) + off); }

// 00B6DA30 BSP_Transform_InvalidateValidDescendants (ecx = node; ret 0)
// ENV: walks the exe child list. Field order as the exe: read flags, write derived, read child, write flags.
template <class E> inline void invalidate_desc_b6da30(E& e, u32 node) {
    for (u32 c = e.r32(node + tnode::first_child); c; c = e.r32(c + tnode::next_sibling)) {
        const u32 f = e.r32(c + tnode::flags);
        if (!mgf::child_needs_invalidate(f)) continue;
        e.w32(c + tnode::derived_flags, mgf::derived_after_world_change(e.r32(c + tnode::derived_flags)));
        const u32 child = e.r32(c + tnode::first_child);
        e.w32(c + tnode::flags, mgf::flags_after_parent_world_change(f));
        if (child) invalidate_desc_b6da30(e, c);
    }
}
// 00B6DBC0 BSP_Transform_InvalidateBoundsAndNotifyGroup / 00B6DBE0 BSP_Transform_NotifyWorldChanged (ecx = node; ret 0)
// tail jmp to group->vt[3Ch]() (0 args). ENV: vcall.
template <class E> inline void notify_group(E& e, u32 node, u32 mask) {
    e.w32(node + tnode::derived_flags, e.r32(node + tnode::derived_flags) & mask);
    const u32 g = e.r32(node + tnode::group);
    if (g) cv(e, vt_fn(e, g, mgf::kGroupVtNotify), g, {});
}
template <class E> inline void invalidate_bounds_b6dbc0(E& e, u32 node) { notify_group(e, node, ~mgf::kBoundsCaches); }
template <class E> inline void notify_world_b6dbe0(E& e, u32 node) { notify_group(e, node, ~mgf::kWorldDerivedCaches); }
// 00B6DAE0 BSP_Transform_SetWorldPosition (ecx = node, [4] = pos; tail jmp vt[34h](node, node+F0h) -> pop 4 by the callee)
// ENV: tail vcall. Math part = mgf::set_translation_x87 (x, y, z through fld/fstp).
template <class E> inline void set_world_pos_b6dae0(E& e, u32 node, u32 pos) {
    mgf::Mat44f w{};   // only row 3 is used
    mgf::set_translation_x87(w, xf_load_vec3(e, pos));
    const mgf::Vec3f t = mgf::translation_of(w);
    const u32 f = vt_fn(e, node, mgf::kNodeVtSetWorld);
    e.w32(node + tnode::world_position, mgf::bits_of(t.x));
    e.w32(node + tnode::world_position + 4, mgf::bits_of(t.y));
    e.w32(node + tnode::world_position + 8, mgf::bits_of(t.z));
    cv(e, f, node, {node + tnode::world});
}
// 00B6DB10 BSP_Transform_SetLocalMatrix (ecx = node, [4] = M; ret 4). ENV: group vcall + child walk.
template <class E> inline void set_local_b6db10(E& e, u32 node, u32 M) {
    m4_copy_4134f0(e, node + tnode::local, M);   // 4134F0 in place: M may be the node's own local (00B6DAB0)
    if (!mgf::local_change_invalidates(e.r8(node + tnode::flags))) return;   // the exe tests the low byte
    const u32 g = e.r32(node + tnode::group);
    e.w32(node + tnode::derived_flags, mgf::derived_after_world_change(e.r32(node + tnode::derived_flags)));
    e.w32(node + tnode::flags, mgf::kFlagsAfterLocalChange);
    if (g) cv(e, vt_fn(e, g, mgf::kGroupVtNotify), g, {});
    if (e.r32(node + tnode::first_child)) invalidate_desc_b6da30(e, node);
}
// 00B6DB70 BSP_Transform_RefreshWorldMatrix (ecx = node; ret 0): world = local * parent.world (recursive refresh)
// ENV: parent chain. Math part = mgf::world_from_local / root_world_from_local.
template <class R, class E> inline void refresh_world_b6db70(E& e, u32 node) {
    const u32 p = e.r32(node + tnode::parent);
    if (p) {
        if (!mgf::world_valid(e.r8(p + tnode::flags))) refresh_world_b6db70<R>(e, p);
        xf_store_mat(e, node + tnode::world,
                     mgf::world_from_local<R>(xf_load_mat(e, node + tnode::local), xf_load_mat(e, p + tnode::world)));
    } else {
        xf_store_mat(e, node + tnode::world, mgf::root_world_from_local(xf_load_mat(e, node + tnode::local)));
    }
    e.w32(node + tnode::flags, mgf::flags_after_refresh(e.r32(node + tnode::flags)));
}
// 0042AFF0 BSP_Transform_GetWorldMatrix (ecx = node; ret 0) -> eax = node+F0h
template <class R, class E> inline u32 get_world_42aff0(E& e, u32 node) {
    if (!mgf::world_valid(e.r8(node + tnode::flags))) refresh_world_b6db70<R>(e, node);
    return node + tnode::world;
}
// 00B6E7E0 BSP_Transform_DeriveLocalFromWorld (ecx = node; ret 0): local = world * inverse(parent.world) (cached at +60h)
// ENV: parent refresh + cache flags in exe memory. Math part = mgf::inverse_world_for_cache / local_from_world.
template <class R, class E> inline void derive_local_b6e7e0(E& e, u32 node) {
    const u32 p = e.r32(node + tnode::parent);
    if (!p) {
        xf_store_mat(e, node + tnode::local, mgf::root_world_from_local(xf_load_mat(e, node + tnode::world)));
        return;
    }
    const u32 f = e.r32(p + tnode::flags);
    if (!mgf::inverse_world_valid(f)) {
        if (!mgf::world_valid(f)) refresh_world_b6db70<R>(e, p);
        xf_store_mat(e, p + tnode::inverse_world, mgf::inverse_world_for_cache<R>(xf_load_mat(e, p + tnode::world)));
        e.w32(p + tnode::flags, mgf::flags_after_inverse_cached(e.r32(p + tnode::flags)));
    }
    xf_store_mat(e, node + tnode::local,
                 mgf::local_from_world<R>(xf_load_mat(e, node + tnode::world), xf_load_mat(e, p + tnode::inverse_world)));
}
// 00B6E870 BSP_Transform_SetWorldMatrix (ecx = node, [4] = M; ret 4). ENV: group vcall, vt[40h], child walk.
template <class R, class E> inline void set_world_b6e870(E& e, u32 node, u32 M) {
    m4_copy_4134f0(e, node + tnode::world, M);
    const u32 g = e.r32(node + tnode::group);
    if (g) cv(e, vt_fn(e, g, mgf::kGroupVtNotify), g, {});
    derive_local_b6e7e0<R>(e, node);
    invalidate_desc_b6da30(e, node);
    cv(e, vt_fn(e, node, mgf::kNodeVtWorldChanged), node, {});
    e.w32(node + tnode::flags, mgf::kFlagsAfterSetWorld);
}

// 00414DB0 BSP_EntityPose_RefreshWorld (ecx = pose; ret 0): world(+CCh) = local(+74h) * parent.world
// ENV: parent chain. Math part = mgf::pose_world_from_local.
template <class R, class E> inline void pose_refresh_414db0(E& e, u32 s) {
    if (e.r8(s + epose::world_valid)) return;
    if (const u32 p = e.r32(s + epose::parent)) pose_refresh_414db0<R>(e, p);
    const u32 p = e.r32(s + epose::parent);
    if (p) {
        xf_store_mat(e, s + epose::world,
                     mgf::pose_world_from_local<R>(xf_load_mat(e, s + epose::local), xf_load_mat(e, p + epose::world)));
    } else {
        xf_store_mat(e, s + epose::world, mgf::root_world_from_local(xf_load_mat(e, s + epose::local)));
    }
    e.w8(s + epose::world_valid, mgf::kPoseWorldValidAfterRefresh);
    e.w8(s + epose::cleared_on_refresh, mgf::kPoseClearedAfterRefresh);
}
// 00427EB0 BSP_EntityPose_GetWorldPositionRefreshed -> eax = pose+FCh; 0042D7E0 BSP_EntityPose_GetWorldMatrix -> pose+CCh
template <class R, class E> inline u32 pose_world_pos_427eb0(E& e, u32 s) {
    if (!e.r8(s + epose::world_valid)) pose_refresh_414db0<R>(e, s);
    return s + epose::world_position;
}
template <class R, class E> inline u32 pose_world_42d7e0(E& e, u32 s) {
    if (!e.r8(s + epose::world_valid)) pose_refresh_414db0<R>(e, s);
    return s + epose::world;
}

}  // namespace mg
