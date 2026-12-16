// wgeo_misc.h - group bounding spheres, flare pair test, hardware-layout map, terrain vsub iterator
// (port_world_geo_1211, 11/12/2026). CHUA THU trong game. Reverse: capstone (agents\claude3\port_world_geo_1211\asm).
#pragma once
#include "wgeo_env.h"

namespace wgeo {

constexpr u32 kGroupRefreshWorld = ::game::exe::fn::node::refreshWorld;   // BSP_Transform_RefreshWorldMatrix (thiscall, void)
constexpr u32 kSphereTransform = ::game::exe::fn::planes::sphereInView;     // BSP_Sphere_TransformAffine (thiscall(mat) (out, sphere) ret 8, eax = out)
constexpr u32 kSphereMerge = ::game::exe::fn::other::BSP_Sphere_MergeEnclosing;         // BSP_Sphere_MergeEnclosing (thiscall(sphere) (other) ret 4)
constexpr u32 kVsubGround = ::game::exe::fn::other::vsub_ground_00aebde0;          // vsub_ground (thiscall (float2*) ret 4, ST0)
constexpr u32 kVsubCross = ::game::exe::fn::other::vsub_cross_00aeb940;           // vsub_cross (thiscall, void)

template <class E>
inline void copy4_x87(E& e, u32 dst, u32 src) {
    for (u32 k = 0; k < 16; k += 4) e.w32(dst + k, x87copy(e.r32(src + k)));
}

// ---------------------------------------------------------------- 00B8EBE0 BSP_Group_AggregateWorldSphere
// thiscall(group) ret 0. sphere +13C = (0, 0, 0, 1e10); children vector +178 (count +17C): the first child with
// (+138 & 3) gives its sphere (vcall +48, FLD/FSTP copy); every LATER child (flag not tested any more) is merged
// with 00B8E9F0. +138 |= 0x30.
template <class E>
void group_aggregate_sphere_b8ebe0(E& e, u32 self) {
    const u32 s = self + 0x13C;
    e.w32(s, 0);
    e.w32(s + 4, 0);
    e.w32(s + 8, 0);
    e.w32(s + 0xC, 0x501502F9u);   // movss [0xCE4970] = 1e10f
    const u32 begin = e.r32(self + 0x178);
    const u32 end = begin + 4 * e.r32(self + 0x17C);
    bool have = false;
    for (u32 it = begin; it != end; it += 4) {
        const u32 c = e.r32(it);
        if (!have) {
            if (!(e.r8(c + 0x138) & 3)) continue;
            const u32 r = call_i(e, vfn(e, c, 0x48), c, {});
            copy4_x87(e, s, r);
            have = true;
        } else {
            const u32 r = call_i(e, vfn(e, c, 0x48), c, {});
            call_v(e, kSphereMerge, s, {r});
        }
    }
    e.w32(self + 0x138, e.r32(self + 0x138) | 0x30);
}

// ---------------------------------------------------------------- 00B8F100 BSP_Group_GetWorldSphere
// thiscall(group) ret 0, eax = group + 13C. Cached while +138 & 0x30. Aggregate groups (+175) merge the children,
// others transform the local sphere +F0 by the world matrix (+8), refreshing it first unless +5C & 2.
template <class E>
u32 group_get_world_sphere_b8f100(E& e, u32 self) {
    if (e.r8(self + 0x175)) {
        if (!(e.r8(self + 0x138) & 0x30)) {
            group_aggregate_sphere_b8ebe0(e, self);
            e.w32(self + 0x138, e.r32(self + 0x138) | 0x30);
        }
        return self + 0x13C;
    }
    if (e.r8(self + 0x138) & 0x30) return self + 0x13C;
    if (!(e.r8(self + 0x5C) & 2)) call_v(e, kGroupRefreshWorld, self, {});
    const u32 m = e.local_mark();
    const u32 out = e.local(16);
    const u32 r = call_i(e, kSphereTransform, self + 8, {out, self + 0xF0});
    copy4_x87(e, self + 0x13C, r);
    e.local_release(m);
    e.w32(self + 0x138, e.r32(self + 0x138) | 0x30);
    return self + 0x13C;
}

// ---------------------------------------------------------------- 00B8B670 BSP_Flare_PairTest
// thiscall(flare) ret 0, al: a = +1C0, b = +1C4: a == 0 (ucomiss, ordered) -> 0; else b >= a (fcompi; NaN -> 0).
template <class E>
u32 flare_pair_test_b8b670(E& e, u32 self) {
    const float a = e.rf(self + 0x1C0);
    if (a == 0.0f) return 0;
    const float b = e.rf(self + 0x1C4);
    return (b >= a) ? 1u : 0u;
}

// ---------------------------------------------------------------- hardware-layout key / std::map (MSVC _Tree)
// key: u32 words[], +10 i32 count. node: +0 left, +4 parent, +8 right, +0C key, +25 u8 isnil. tree: +4 head.
// 00B20BF0 BSP_HardwareLayoutKey_Less: thiscall(a) (b) ret 4, al. NOTE the count order is inverted on purpose in the
// exe: a.count < b.count -> 0, a.count > b.count -> 1; then words unsigned, first a < b -> 1, a > b -> 0; equal -> 0.
template <class E>
u32 hwkey_less_b20bf0(E& e, u32 a, u32 b) {
    const i32 na = (i32)e.r32(a + 0x10), nb = (i32)e.r32(b + 0x10);
    if (na < nb) return 0;
    if (na > nb) return 1;
    for (i32 i = 0; i < na; ++i) {
        const u32 x = e.r32(a + 4 * (u32)i), y = e.r32(b + 4 * (u32)i);
        if (x < y) return 1;
        if (x > y) return 0;
    }
    return 0;
}

// 00B23020 BSP_HardwareLayoutTree_LowerBound: thiscall(tree) (key) ret 4, eax = node (head when none).
template <class E>
u32 hwtree_lower_bound_b23020(E& e, u32 tree, u32 key) {
    const u32 head = e.r32(tree + 4);
    u32 res = head;
    u32 n = e.r32(head + 4);
    while (!e.r8(n + 0x25)) {
        if (hwkey_less_b20bf0(e, n + 0xC, key) & 0xFF) {
            n = e.r32(n + 8);
        } else {
            res = n;
            n = e.r32(n);
        }
    }
    return res;
}

// 00B28220 BSP_HardwareLayoutTree_Find: thiscall(tree) (iterator* out, key) ret 8, eax = out; out = {tree, node|head}.
template <class E>
u32 hwtree_find_b28220(E& e, u32 tree, u32 out, u32 key) {
    const u32 lb = hwtree_lower_bound_b23020(e, tree, key);
    if (tree == 0) invalid_param(e);
    const u32 head = e.r32(tree + 4);
    const bool end = lb == head || (hwkey_less_b20bf0(e, key, lb + 0xC) & 0xFF);
    e.w32(out, tree);
    e.w32(out + 4, end ? head : lb);
    return out;
}

// 00B20D30 BSP_HardwareLayoutTree_DecrementIterator: thiscall(iterator {cont, node}) ret 0 (checked --it).
// The two invalid_param exits are tail jumps in the exe (jmp 0xBF6713): same effect as call + return.
template <class E>
void hwtree_dec_iter_b20d30(E& e, u32 it) {
    if (e.r32(it) == 0) invalid_param(e);
    const u32 n = e.r32(it + 4);
    if (e.r8(n + 0x25)) {
        const u32 r = e.r32(n + 8);
        e.w32(it + 4, r);
        if (e.r8(r + 0x25)) invalid_param(e);
        return;
    }
    u32 c = e.r32(n);
    if (!e.r8(c + 0x25)) {
        u32 x = e.r32(c + 8);
        while (!e.r8(x + 0x25)) {
            c = x;
            x = e.r32(c + 8);
        }
        e.w32(it + 4, c);
        return;
    }
    u32 p = e.r32(n + 4);
    while (!e.r8(p + 0x25) && e.r32(it + 4) == e.r32(p)) {
        e.w32(it + 4, p);
        p = e.r32(p + 4);
    }
    if (e.r8(e.r32(it + 4) + 0x25)) {
        invalid_param(e);
        return;
    }
    e.w32(it + 4, p);
}

// ---------------------------------------------------------------- terrain vertical subdivision iterator
// 00AEAB30 vsub_iter_snap: thiscall(it) ret 0. +74 = 0; if +38 < 0.001: +48 = (float)ftol(+48 + 0.5), +40++, +74 += 1,
// +38 = +18 * +40 + +20; if +3C < 0.001: +4C = (float)ftol(0.5 + +4C), +44++, +74 += 2, +3C = +1C * +44 + +24.
// (compares: FLD qword 0.001 vs the float, fcomi; NaN -> no snap)
template <class R, class E>
void vsub_iter_snap_aeab30_t(E& e, u32 self) {
    e.w32(self + 0x74, 0);
    if ((double)e.rf(self + 0x38) < 0.001) {
        const i32 n = ftol2((double)((R)e.rf(self + 0x48) + (R)0.5));
        e.wf(self + 0x48, (float)n);   // cvtsi2ss
        const i32 k = (i32)e.r32(self + 0x40) + 1;
        e.w32(self + 0x40, (u32)k);
        e.w32(self + 0x74, e.r32(self + 0x74) + 1);
        e.wf(self + 0x38, st<R>(mul_fi<R>((R)e.rf(self + 0x18), k) + (R)e.rf(self + 0x20)));
    }
    if ((double)e.rf(self + 0x3C) < 0.001) {
        const i32 n = ftol2((double)((R)0.5 + (R)e.rf(self + 0x4C)));
        e.wf(self + 0x4C, (float)n);
        const i32 k = (i32)e.r32(self + 0x44) + 1;
        e.w32(self + 0x44, (u32)k);
        e.w32(self + 0x74, e.r32(self + 0x74) + 2);
        e.wf(self + 0x3C, st<R>(mul_fi<R>((R)e.rf(self + 0x1C), k) + (R)e.rf(self + 0x24)));
    }
}
template <class E>
void vsub_iter_snap_aeab30(E& e, u32 self) {
    if (pc_mode() == PC53) vsub_iter_snap_aeab30_t<double>(e, self);
    else vsub_iter_snap_aeab30_t<float>(e, self);
}

// 00AEBFF0 vsub_cell_whole: thiscall(it) (float2* a, float2* b, float h0, float h1) ret 0x10.
// +34 = h0, +38 = h1 (movss raw), +08/+0C = a (FLD/FSTP), +10/+14 = b, +2C = ground(a), +30 = ground(b), then vsub_cross.
// FIX luot 2: the exe returns vsub_cross's al (call 0xAEB940; pop; ret 0x10) and 00AEC120 vsub_cell_walk tests it;
// luot 1 returned void (garbage al in the hybrid). Now eax = vsub_cross result.
template <class E>
u32 vsub_cell_whole_aebff0(E& e, u32 self, u32 a, u32 b, u32 h0, u32 h1) {
    e.w32(self + 0x34, h0);
    e.w32(self + 0x08, x87copy(e.r32(a)));
    e.w32(self + 0x0C, x87copy(e.r32(a + 4)));
    e.w32(self + 0x38, h1);
    e.w32(self + 0x10, x87copy(e.r32(b)));
    e.w32(self + 0x14, x87copy(e.r32(b + 4)));
    e.wf(self + 0x2C, (float)call_d(e, kVsubGround, self, {a}));
    e.wf(self + 0x30, (float)call_d(e, kVsubGround, self, {b}));
    return call_i(e, kVsubCross, self, {});
}

}  // namespace wgeo
