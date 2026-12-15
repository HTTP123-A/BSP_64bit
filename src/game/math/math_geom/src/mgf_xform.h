// mgf_xform.h - plain C++ core of the scene Transform / EntityPose hot path (math_geom, mg_xform.h).
// CHUA THU trong game. 14/12/2026, job stage11_math_1412 (agent xform).
//
// Two parts:
//   1. Typed views of the exe objects (TransformNode, EntityPose): plain structs with named fields and static_asserts on
//      every offset the exe uses. Pointers inside are GPtr<> (32-bit game addresses): on x86 the address is the pointer,
//      on x64 mgf::at() adds the Legacy32 base. These views carry no code here; the walks over them (child lists,
//      group vcalls) live in the adapters (mg_xform.h, include/math_geom_transform_types.h).
//   2. Pure math / flag rules over values: Mat44f, Vec3f, u32 flags. No Env, no addresses, no GPtr/at, no exe globals.
//      R = float <=> x87 PC24, R = double <=> PC53; every `fstp dword` = F(). Outputs that can come from an op with two
//      NaN operands run with FastOps, and once more with X87Ops only when the result is a NaN (mg_fast.h pattern).
//
// Matrices are row-major, row-vector convention (p' = p * M), row 3 = translation (as in mg_fast.h Mat44f).
#pragma once
#include "mg_fast.h"
#include "mgf_mat.h"   // copy_matrix_x87, multiply (merge 14/12)

namespace mgf {

// ====================================================================== 1. typed views of exe objects
// Transform node (capstone 00B6DA30..00B6E870). vtable +34h = SetWorldMatrix-like (1 arg), +38h = SetLocalMatrix
// (00B6DB10), +40h = world-changed hook (0 args). The group at +A0h is an object whose vtable +3Ch = notify (0 args).
struct TransformNode {
    u32 vtable;                          // +00
    uint8_t unk04[0x2C];
    GPtr<TransformNode> parent;          // +30
    GPtr<TransformNode> first_child;     // +34
    u32 unk38;
    GPtr<TransformNode> next_sibling;    // +3C
    uint8_t unk40[0x1C];
    u32 flags;                           // +5C  kWorldValid | kInverseWorldValid
    Mat44f inverse_world;                // +60  cache of inverse(world), valid when flags & kInverseWorldValid
    u32 group;                           // +A0  owner group object (0 = none), notified through its vtable +3Ch
    uint8_t unkA4[0x0C];
    Mat44f local;                        // +B0
    Mat44f world;                        // +F0  (world position = row 3 at +120h)
    uint8_t unk130[0x08];
    u32 derived_flags;                   // +138 world-derived caches (bits 2..5; 4,5 = world sphere)
};
static_assert(offsetof(TransformNode, parent) == 0x30, "TransformNode.parent");
static_assert(offsetof(TransformNode, first_child) == 0x34, "TransformNode.first_child");
static_assert(offsetof(TransformNode, next_sibling) == 0x3C, "TransformNode.next_sibling");
static_assert(offsetof(TransformNode, flags) == 0x5C, "TransformNode.flags");
static_assert(offsetof(TransformNode, inverse_world) == 0x60, "TransformNode.inverse_world");
static_assert(offsetof(TransformNode, group) == 0xA0, "TransformNode.group");
static_assert(offsetof(TransformNode, local) == 0xB0, "TransformNode.local");
static_assert(offsetof(TransformNode, world) == 0xF0, "TransformNode.world");
static_assert(offsetof(TransformNode, world) + 0x30 == 0x120, "TransformNode world position");
static_assert(offsetof(TransformNode, derived_flags) == 0x138, "TransformNode.derived_flags");
static_assert(sizeof(TransformNode) == 0x13C, "TransformNode: only the prefix the math uses");

// vtable slots (byte offsets)
constexpr u32 kNodeVtSetWorld = 0x34;       // node->vt[34h](world*) (00B6DAE0 tail-jumps here)
constexpr u32 kNodeVtSetLocal = 0x38;       // node->vt[38h](M*) = 00B6DB10 in every vtable of the exe
constexpr u32 kNodeVtWorldChanged = 0x40;   // node->vt[40h]() (00B6DBE0 in the base class)
constexpr u32 kGroupVtNotify = 0x3C;        // group->vt[3Ch]() (00B6DBC0 in the base class)

// EntityPose (00414DB0): local / world pair with a parent pose.
struct EntityPose {
    uint8_t unk00[0x3C];
    GPtr<EntityPose> parent;             // +3C
    uint8_t unk40[0x34];
    Mat44f local;                        // +74
    uint8_t unkB4[0x14];
    uint8_t world_valid;                 // +C8  byte, 0 = world must be recomputed
    uint8_t unkC9[3];
    Mat44f world;                        // +CC  (world position = row 3 at +FCh)
    uint8_t cleared_on_refresh;          // +10C byte, written 0 by the refresh (meaning not known)
    uint8_t unk10D[3];
};
static_assert(offsetof(EntityPose, parent) == 0x3C, "EntityPose.parent");
static_assert(offsetof(EntityPose, local) == 0x74, "EntityPose.local");
static_assert(offsetof(EntityPose, world_valid) == 0xC8, "EntityPose.world_valid");
static_assert(offsetof(EntityPose, world) == 0xCC, "EntityPose.world");
static_assert(offsetof(EntityPose, world) + 0x30 == 0xFC, "EntityPose world position");
static_assert(offsetof(EntityPose, cleared_on_refresh) == 0x10C, "EntityPose +10Ch");
static_assert(sizeof(EntityPose) == 0x110, "EntityPose: only the prefix the math uses");

constexpr u32 kMatTranslation = 0x30;       // byte offset of row 3 (translation) in a Mat44f

// ====================================================================== 2. pure rules: cache flags
// TransformNode.flags
constexpr u32 kWorldValid = 2u;
constexpr u32 kInverseWorldValid = 8u;
constexpr u32 kNodeCachesValid = kWorldValid | kInverseWorldValid;   // 0xA
// TransformNode.derived_flags
constexpr u32 kWorldDerivedCaches = 0x30u;   // cleared when the world matrix changes (00B6DBE0, 00B6DA30, 00B6DB10)
constexpr u32 kBoundsCaches = 0x3Cu;         // cleared when the bounds change (00B6DBC0)

inline bool world_valid(u32 flags) { return (flags & kWorldValid) != 0; }
inline bool inverse_world_valid(u32 flags) { return (flags & kInverseWorldValid) != 0; }
// 00B6DB10: a new local matrix only has to invalidate something when the world or its inverse was cached
inline bool local_change_invalidates(u32 flags) { return (flags & kNodeCachesValid) != 0; }
// 00B6DA30: a child is only visited when its world was valid (its subtree cannot be valid otherwise)
inline bool child_needs_invalidate(u32 flags) { return world_valid(flags); }
// 00B6DA30: the child's world and inverse are stale (other flag bits kept)
inline u32 flags_after_parent_world_change(u32 flags) { return flags & ~kNodeCachesValid; }    // & 0xFFFFFFF5
// 00B6DBE0 / 00B6DA30 / 00B6DB10: world-derived caches stale
inline u32 derived_after_world_change(u32 derived) { return derived & ~kWorldDerivedCaches; } // & 0xFFFFFFCF
// 00B6DBC0: bounds caches stale
inline u32 derived_after_bounds_change(u32 derived) { return derived & ~kBoundsCaches; }      // & 0xFFFFFFC3
// 00B6DB70: world recomputed
inline u32 flags_after_refresh(u32 flags) { return flags | kWorldValid; }
// 00B6DB10: every cache of the node itself dropped (the whole word is written 0)
constexpr u32 kFlagsAfterLocalChange = 0u;
// 00B6E870: world set directly: only kWorldValid (inverse dropped, other bits cleared)
constexpr u32 kFlagsAfterSetWorld = kWorldValid;
// 00B6E7E0: parent's inverse world cached
inline u32 flags_after_inverse_cached(u32 flags) { return flags | kInverseWorldValid; }

// Plain-struct form of the same rules (one node's two flag words), for callers that hold them in registers.
struct TransformCacheState {
    u32 flags;
    u32 derived_flags;
};
// 00B6DA30 per child: returns false (nothing changed) when the child's world was not valid
inline bool invalidate_for_parent_change(TransformCacheState& s) {
    if (!child_needs_invalidate(s.flags)) return false;
    s.derived_flags = derived_after_world_change(s.derived_flags);
    s.flags = flags_after_parent_world_change(s.flags);
    return true;
}
// 00B6DB10 after the copy: returns true when the group must be notified and the children invalidated
inline bool invalidate_for_local_change(TransformCacheState& s) {
    if (!local_change_invalidates(s.flags & 0xFFu)) return false;   // the exe tests the low byte
    s.derived_flags = derived_after_world_change(s.derived_flags);
    s.flags = kFlagsAfterLocalChange;
    return true;
}

// EntityPose.world_valid / cleared_on_refresh after 00414DB0
constexpr uint8_t kPoseWorldValidAfterRefresh = 1;
constexpr uint8_t kPoseClearedAfterRefresh = 0;

// ====================================================================== 2. pure math: matrices
// 004134F0 copy_matrix_x87: see mgf_mat.h
// row 3 of a world matrix = the world position (TransformNode +120h, EntityPose +FCh)
inline Vec3f translation_of(const Mat44f& m) {
    Vec3f t;
    std::memcpy(&t, &m.m[12], 12);
    return t;
}
// 00B6DAE0 BSP_Transform_SetWorldPosition (the math part): row 3 = p through fld/fstp, x then y then z
inline void set_translation_x87(Mat44f& m, const Vec3f& p) {
    const float* src = &p.x;
    for (int k = 0; k < 3; ++k) {
        u32 b;
        std::memcpy(&b, &src[k], 4);
        b = x87_copy_bits(b);
        std::memcpy(&m.m[12 + k], &b, 4);
    }
}

namespace xform_detail {
// ((a0*b0 + a1*b1) + a2*b2) as rounded by one x87 op each
template <class Rin, template <class> class Ops> inline Rin dot3(Rin a0, Rin b0, Rin a1, Rin b1, Rin a2, Rin b2) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    return O::add(O::add(O::mul(a0, b0), O::mul(a1, b1)), O::mul(a2, b2));
}
// 00413920 element: (((a0*b0 + a1*b1) + a2*b2) + a3*b3) for out[i][j] = row i of A . column j of B
template <class Rin, template <class> class Ops> inline float mul44_element(const Mat44f& A, const Mat44f& B, int i, int j) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    const R d3 = dot3<R, Ops>(A.m[4 * i], B.m[j], A.m[4 * i + 1], B.m[4 + j], A.m[4 * i + 2], B.m[8 + j]);
    return F(O::add(d3, O::mul(static_cast<R>(A.m[4 * i + 3]), static_cast<R>(B.m[12 + j]))));
}
// -0.0f - x in SSE (subss): -x, except a NaN comes back quiet with its sign kept (no compiler folding to a sign flip)
inline float zero_minus(float x) {
    if (x != x) return float_of(bits_of(x) | 0x00400000u);
    return -x;
}
}  // namespace xform_detail

// 00413920 BSP_Matrix_Multiply4x4 as used by the transform code (value form: every caller in this group multiplies into
// a temporary, so no aliasing): out = A * B. Same arithmetic as mg_mat.h m4_mul / m4_mul_413920.
template <class Rin> inline Mat44f transform_mul44(const Mat44f& A, const Mat44f& B) { using R = ::mgf::reg_t<Rin>; return multiply<R>(A, B); }   // = mgf_mat.h multiply

// 00B6D4D0 BSP_Matrix_ComposeAffine: out = L * P for affine matrices (column 3 forced to 0,0,0,1).
// out[i][j] = ((L[i][0]*P[0][j] + L[i][1]*P[1][j]) + L[i][2]*P[2][j]) (+ P[3][j] for row 3), each stored as float.
// Reference form in the exe write order (row by row; [i][3] = 0 before [i][2]; [3][3] = 1 before [3][2]): out may be L
// or P (each element reads its inputs before it is written, like the exe).
template <class Rin, template <class> class Ops> inline float compose_affine_element(const Mat44f& L, const Mat44f& P, int i, int j) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    const R d = xform_detail::dot3<R, Ops>(L.m[4 * i], P.m[j], L.m[4 * i + 1], P.m[4 + j], L.m[4 * i + 2], P.m[8 + j]);
    return F(i == 3 ? O::add(d, static_cast<R>(P.m[12 + j])) : d);
}
template <class Rin> inline float compose_affine_value(const Mat44f& L, const Mat44f& P, int i, int j) { using R = ::mgf::reg_t<Rin>;
    const float v = compose_affine_element<R, FastOps>(L, P, i, j);
    return v == v ? v : compose_affine_element<R, X87Ops>(L, P, i, j);
}
template <class Rin> inline void compose_affine(Mat44f& out, const Mat44f& L, const Mat44f& P) { using R = ::mgf::reg_t<Rin>;
    for (int i = 0; i < 3; ++i) {
        const float c0 = compose_affine_value<R>(L, P, i, 0);
        out.m[4 * i] = c0;
        const float c1 = compose_affine_value<R>(L, P, i, 1);
        out.m[4 * i + 1] = c1;
        const float c2 = compose_affine_value<R>(L, P, i, 2);
        out.m[4 * i + 3] = 0.0f;
        out.m[4 * i + 2] = c2;
    }
    for (int j = 0; j < 3; ++j) {
        const float v = compose_affine_value<R>(L, P, 3, j);
        if (j == 2) out.m[15] = 1.0f;
        out.m[12 + j] = v;
    }
}

// 00B63B30 BSP_Matrix_InvertOrthogonalScaledAffine: inverse of a matrix whose 3x3 rows are orthogonal (any scale).
// out = M (raw bit copy, rep movsd); out 3x3 = transpose(M 3x3) with row i of M divided by |row i|^2 (stored, 4193E0
// rounding); translation = -(t * out3x3) with t = M's translation. out may be M: the 3x3 is written in the exe order
// (row i of M -> column i of out, i = 0..2) and each element reads M right before its write, like the exe.
template <class Rin, template <class> class Ops> inline void invert_ortho_scaled_with(Mat44f& out, const Mat44f& M) { using R = ::mgf::reg_t<Rin>;
    using O = Ops<R>;
    if (&out != &M) std::memcpy(&out, &M, sizeof(Mat44f));                   // rep movsd: bits, sNaN kept
    float row_len2[3];
    for (int i = 0; i < 3; ++i) row_len2[i] = length_squared_stored_with<R, Ops>(M.m[4 * i], M.m[4 * i + 1], M.m[4 * i + 2]);
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) out.m[i + 4 * j] = F(O::div(static_cast<R>(M.m[4 * i + j]), static_cast<R>(row_len2[i])));
    const float o22 = out.m[10];
    // the exe spills t through fld/fstp first (a signalling NaN comes out quiet)
    const float ty = float_of(x87_copy_bits(bits_of(out.m[13])));
    const float tx = float_of(x87_copy_bits(bits_of(out.m[12])));
    const float tz = float_of(x87_copy_bits(bits_of(out.m[14])));
    const float X = F(O::add(O::add(O::mul(static_cast<R>(tx), static_cast<R>(out.m[0])), O::mul(static_cast<R>(ty), static_cast<R>(out.m[4]))),
                             O::mul(static_cast<R>(tz), static_cast<R>(out.m[8]))));
    const float Y = F(O::add(O::add(O::mul(static_cast<R>(tx), static_cast<R>(out.m[1])), O::mul(static_cast<R>(ty), static_cast<R>(out.m[5]))),
                             O::mul(static_cast<R>(tz), static_cast<R>(out.m[9]))));
    const R zx = O::mul(static_cast<R>(tx), static_cast<R>(out.m[2])), zy = O::mul(static_cast<R>(ty), static_cast<R>(out.m[6]));
    out.m[12] = xform_detail::zero_minus(X);
    out.m[13] = xform_detail::zero_minus(Y);
    const float Z = F(O::add(O::add(zx, zy), O::mul(static_cast<R>(tz), static_cast<R>(o22))));
    out.m[14] = xform_detail::zero_minus(Z);
}
template <class Rin> inline void invert_ortho_scaled(Mat44f& out, const Mat44f& M) { using R = ::mgf::reg_t<Rin>;
    const Mat44f saved = out;                 // restores M too when out is M
    invert_ortho_scaled_with<R, FastOps>(out, M);
    static const int kComputed[12] = {0, 1, 2, 4, 5, 6, 8, 9, 10, 12, 13, 14};
    for (int k : kComputed)
        if (out.m[k] != out.m[k]) {
            out = saved;
            invert_ortho_scaled_with<R, X87Ops>(out, M);
            return;
        }
}

// ====================================================================== 2. pure math: hierarchy steps
// 00B6DB70 BSP_Transform_RefreshWorldMatrix (math part): world of a node with a parent = ComposeAffine(local, parent world)
template <class Rin> inline Mat44f world_from_local(const Mat44f& local, const Mat44f& parent_world) { using R = ::mgf::reg_t<Rin>;
    Mat44f w;
    compose_affine<R>(w, local, parent_world);
    return w;
}
// 00B6DB70 root node: world = local (4134F0 copy)
inline Mat44f root_world_from_local(const Mat44f& local) {
    Mat44f w;
    copy_matrix_x87(w, local);
    return w;
}
// 00B6E7E0 (math part, parent inverse not cached): the value cached at parent +60h = copy(InvertOrthoScaled(parent world))
template <class Rin> inline Mat44f inverse_world_for_cache(const Mat44f& parent_world) { using R = ::mgf::reg_t<Rin>;
    Mat44f t;
    invert_ortho_scaled<R>(t, parent_world);
    Mat44f c;
    copy_matrix_x87(c, t);
    return c;
}
// 00B6E7E0 (math part): local = world * inverse(parent world) (4x4 multiply, then 4134F0 copy into +B0h)
template <class Rin> inline Mat44f local_from_world(const Mat44f& world, const Mat44f& parent_inverse_world) { using R = ::mgf::reg_t<Rin>;
    Mat44f l;
    copy_matrix_x87(l, transform_mul44<R>(world, parent_inverse_world));
    return l;
}
// 00414DB0 BSP_EntityPose_RefreshWorld (math part): world = local * parent world (4x4 multiply, then 4134F0 copy)
template <class Rin> inline Mat44f pose_world_from_local(const Mat44f& local, const Mat44f& parent_world) { using R = ::mgf::reg_t<Rin>;
    Mat44f w;
    copy_matrix_x87(w, transform_mul44<R>(local, parent_world));
    return w;
}

}  // namespace mgf
