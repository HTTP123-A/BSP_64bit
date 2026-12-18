// slod_misc.h - weapon / model-group / foliage-cell visibility part of the scene/LOD port (11/12/2026). CHUA THU.
#pragma once
#include "slod_env.h"
#include "slod_scene.h"

namespace slod {

constexpr u32 kNodeGetNameHeader = ::game::exe::fn::node::nameOf;   // BSP_Node_GetNameHeader thiscall -> eax (name at +4)
constexpr u32 kStricmp = ::game::exe::fn::other::stricmp;             // CRT __stricmp cdecl(a, b)
constexpr u32 kMeshHolderName = ::game::exe::var::text::MeshHolder;      // "MeshHolder"

// ---------------------------------------------------------------- 007297B0 BSP_Gun_ApplyWreckVisibility (gun)
// Wrecked ([gun+358h] != 0): gun node hidden, its "MeshHolder" children shown; else the opposite.
template <class E>
void gun_apply_wreck_7297b0(E& e, u32 gun) {
    const bool wreck = e.r32(gun + 0x358) != 0;                         // 7297B3
    const u32 node = e.r32(gun + 0x3C0);                                // 7297BA
    u32 c = e.r32(node + 0x30);                                         // 7297C0
    node_set_visibility_b6da70(e, node, wreck ? 0u : 0x3F800000u, 0);   // 7297CD / 729822
    const u32 fm = wreck ? 0x3F800000u : 0u;                            // 729855 fld1 / 729805 fldz
    for (c = e.r32(c + 0x34); c; c = e.r32(c + 0x3C)) {                 // 7297D2 / 729814
        const u32 hdr = call_i(e, kNodeGetNameHeader, c, {});           // 7297E2
        const u32 name = e.r32(hdr + 4);
        if (!name) continue;                                            // 7297EA
        if (call_i(e, kStricmp, 0, {name, kMeshHolderName}) != 0) continue;   // 7297F4 / 7297FC
        node_set_visibility_b6da70(e, c, fm, 0);                        // 72980F
    }
}

// ---------------------------------------------------------------- 00710BB0 BSP_ModelGroups_SelectVisibleGroup (obj)(idx)
// Groups = vector of 16-byte records at [obj+16Ch..170h) (node vector begin +4, end +8). Every node of the other groups
// with visibility == 1.0 is hidden and moved up 100000; every node of group idx with visibility == 0.0 is shown and
// moved back (vt2C = SetLocalPosition).
constexpr u32 kNodeCopyLocalPosition = ::game::exe::fn::planes::placeOfPart;   // thiscall(node)(vec3* out) -> eax
template <class R, class E>
void modelgroups_select_710bb0_t(E& e, u32 obj, u32 idx) {
    if (idx != 0) {                                                     // 710BBB
        if ((i32)idx <= 0) return;                                      // 710BC1 jle
        const u32 b = e.r32(obj + 0x16C);
        if (!b) return;
        if (idx >= (u32)((i32)(e.r32(obj + 0x170) - b) >> 4)) return;   // 710BE0 jae
    }
    {
        const u32 b = e.r32(obj + 0x16C);
        if (!b) return;                                                 // 710BEE
        if (((i32)(e.r32(obj + 0x170) - b) >> 4) == 0) return;          // 710C01
    }
    const u32 mark = e.local_mark();
    const u32 pos = e.local(16);                                        // [esp+2Ch]
    const u32 vec = e.local(16);                                        // [esp+20h]
    auto set_pos = [&](u32 node, bool hide) {
        const u32 p = call_i(e, kNodeCopyLocalPosition, node, {pos});   // 710CBC / 710DA2
        float x, y, z;
        if (hide) {
            y = st<R>((R)fbits(e.r32(p + 4)) + (R)100000.0);            // 710CC1 fadd qword
            z = st<R>((R)fbits(e.r32(p + 8)) + (R)0.0f);                // 710CDA fadd st1,st0 (0 + z: -0 -> +0)
            x = st<R>((R)0.0f + (R)fbits(e.r32(p)));                    // 710CE2 fadd [eax]
        } else {
            y = st<R>((R)fbits(e.r32(p + 4)) - (R)100000.0);            // 710DAA fsub qword
            z = st<R>((R)fbits(e.r32(p + 8)) - (R)0.0f);                // 710DC0 fsub st1,st0
            x = st<R>((R)fbits(e.r32(p)) - (R)0.0f);                    // 710DC8 fsubr [eax]
        }
        e.wf(vec, x);                                                   // the three are FLD/FSTP copies of
        e.w32(vec + 4, x87copy(bitsf(y)));                              // computed (quiet) values: x87copy no-op
        e.w32(vec + 8, x87copy(bitsf(z)));
        call_v(e, vfn(e, node, 0x2C), node, {vec});                     // 710CFD / 710DE3
    };
    u32 i = 0, off = 0;
    for (;;) {                                                          // 710C0D
        const u32 b = e.r32(obj + 0x16C);
        if (!b) { invalid_param(e); break; }                            // 710C13 -> 710D39 -> 710D3E
        if (i >= (u32)((i32)(e.r32(obj + 0x170) - b) >> 4)) {          // 710C2C -> 710D26
            if (idx >= (u32)((i32)(e.r32(obj + 0x170) - b) >> 4)) invalid_param(e);
            break;
        }
        if (i != idx) {                                                 // 710C32
            if (!b || i >= (u32)((i32)(e.r32(obj + 0x170) - b) >> 4)) invalid_param(e);   // 710C3A (ecx = b)
            const u32 g = e.r32(obj + 0x16C) + off;                     // 710C52
            u32 it = e.r32(g + 4);
            if (it > e.r32(g + 8)) invalid_param(e);                    // 710C5F
            for (;;) {
                const u32 end = e.r32(g + 8);                           // 710C70
                if (e.r32(g + 4) > end) invalid_param(e);
                if (it == end) break;                                   // 710C7D
                if (it >= e.r32(g + 8)) invalid_param(e);               // 710C85
                const u32 n = e.r32(it);
                if (fbits(e.r32(n + 0xAC)) == 1.0f) {                   // 710C99 ucomiss / jp
                    node_set_visibility_b6da70(e, n, 0u, 0);            // 710CB0
                    set_pos(n, true);
                }
                if (it >= e.r32(g + 8)) invalid_param(e);               // 710CFF
                it += 4;
            }
        }
        ++i;                                                            // 710D19
        off += 0x10;
    }
    const u32 g = (idx << 4) + e.r32(obj + 0x16C);                      // 710D3E
    u32 it = e.r32(g + 4);
    if (it > e.r32(g + 8)) invalid_param(e);                            // 710D4C
    for (;;) {
        const u32 end = e.r32(g + 8);                                   // 710D56
        if (e.r32(g + 4) > end) invalid_param(e);
        if (it == end) break;                                           // 710D63
        if (it >= e.r32(g + 8)) invalid_param(e);                       // 710D6B
        const u32 n = e.r32(it);
        if (fbits(e.r32(n + 0xAC)) == 0.0f) {                           // 710D7F ucomiss / jp
            node_set_visibility_b6da70(e, n, 0x3F800000u, 0);           // 710D96
            set_pos(n, false);
        }
        if (it >= e.r32(g + 8)) invalid_param(e);                       // 710DE5
        it += 4;
    }
    e.local_release(mark);
}
template <class E>
void modelgroups_select_710bb0(E& e, u32 obj, u32 idx) {
    if (pc_mode() == PC53) modelgroups_select_710bb0_t<double>(e, obj, idx);
    else modelgroups_select_710bb0_t<float>(e, obj, idx);
}

// ---------------------------------------------------------------- 00AE1A10 BSP_BushCell_CullAndEmitLod (cell)(ctx, base)
// Quad-tree cell: AABB (6 floats at +0) against the plane set (ecx = [ctx], edx = ctx+4); outside -> base; partly
// inside with children -> recurse (the exe adds `base` once more after the first child, kept as is); inside or leaf
// -> one draw section (near/far material by distance vs FoliageSystem scalar) and base + item count.
constexpr u32 kAabbClassify = ::game::exe::fn::planes::BSP_Aabb_ClassifyPlaneSet;        // BSP_Aabb_ClassifyPlaneSet(ecx = n planes, edx = planes)(min*, max*)
constexpr u32 kDrawSectionCreate = ::game::exe::fn::menu::createSection;   // -> eax (refcounted)
constexpr u32 kFoliageSystem = ::game::exe::var::hotScene::detailOptions;       // global
constexpr u32 kFoliageScalar0C = ::game::exe::fn::ocean::BSP_FoliageSystem_GetScalar0C;     // thiscall -> ST0
constexpr u32 kDrawSectionSetMaterial = ::game::exe::fn::section::setMaterial;
constexpr u32 kDrawSectionAppendVS = ::game::exe::fn::render::addStream;
constexpr u32 kDrawSectionSetLayout = ::game::exe::fn::render::setLayout;
constexpr u32 kGeometryAppendSection = ::game::exe::fn::menu::appendSection;
constexpr u32 kImpInterlockedDecrement = ::game::exe::var::imports::interlockedDecrement;   // IAT slot
constexpr u32 kFoliageDrawBox = ::game::exe::fn::scene::showBushCell;      // BSP_FoliageEntryNode_DrawBox thiscall(cell)(u32 color, float)
template <class R, class E>
u32 bushcell_cull_ae1a10_t(E& e, u32 cell, u32 ctx, u32 base) {
    const u32 mark = e.local_mark();
    const u32 box = e.local(0x18);                                      // [esp+0Ch].. (min 0..8, max 0Ch..14h)
    for (u32 k = 0; k < 6; ++k) e.w32(box + 4 * k, e.r32(cell + 4 * k));   // AE1A20..AE1A6D movss copies
    const u32 cls = e.call(kAabbClassify, e.r32(ctx), std::initializer_list<u32>{box, box + 0xC}.begin(), 2, RET_EAX,
                           ctx + 4).eax;                                // AE1A73
    if (cls == 2) { e.local_release(mark); return base; }               // AE1A7B
    if (cls != 1 && e.r32(cell + 0x34) != 0) {                          // AE1A89 / AE1A8E
        u32 acc = base;
        u32 c = e.r32(cell + 0x1C);
        if (c) acc = bushcell_cull_ae1a10_t<R>(e, c, ctx, base) + base; // AE1A9D
        c = e.r32(cell + 0x20);
        if (c) acc += bushcell_cull_ae1a10_t<R>(e, c, ctx, acc);        // AE1AAF
        c = e.r32(cell + 0x24);
        if (c) acc += bushcell_cull_ae1a10_t<R>(e, c, ctx, acc);        // AE1ABF
        c = e.r32(cell + 0x28);
        if (c) acc += bushcell_cull_ae1a10_t<R>(e, c, ctx, acc);        // AE1AD1
        e.local_release(mark);
        return acc;
    }
    const u32 n = e.r32(cell + 0x30) - e.r32(cell + 0x2C) + 1;          // AE1AE4
    const u32 ds = call_i(e, kDrawSectionCreate, 0, {});                // AE1AED
    const u32 d = box + 0xC;                                            // [esp+1Ch]: overwrites max
    e.wf(d, st<R>((R)fbits(e.r32(box)) - (R)fbits(e.r32(ctx + 0x118))));        // AE1AF2
    e.wf(d + 4, st<R>((R)fbits(e.r32(box + 4)) - (R)fbits(e.r32(ctx + 0x11C))));// AE1B06
    e.wf(d + 8, st<R>((R)fbits(e.r32(box + 8)) - (R)fbits(e.r32(ctx + 0x120))));// AE1B14
    const float len = vec3_length_419440<R>(e, d);                      // AE1B22, AE1B2D fstp
    const double sc = call_d(e, kFoliageScalar0C, e.r32(kFoliageSystem), {});   // AE1B39
    const u32 mat = ((double)len > sc) ? e.r32(ctx + 0x10C) : e.r32(ctx + 0x110);   // AE1B44 fcompi / jbe
    call_v(e, kDrawSectionSetMaterial, ds, {mat});                      // AE1B5A
    e.w32(ds + 8, 4);                                                   // AE1B65
    e.w32(ds + 0xC, e.r32(cell + 0x2C));
    e.w32(ds + 0x14, e.r32(cell + 0x2C));
    e.w32(ds + 0x10, n);
    e.w32(ds + 0x18, (u32)(((uint64_t)n * 0xAAAAAAABull) >> 33));      // AE1B78 mul / shr edx,1 (= n / 3)
    e.wf(ds + 0x34, len);                                               // AE1B87
    call_v(e, kDrawSectionAppendVS, ds, {e.r32(ctx + 0x104)});          // AE1B95
    call_v(e, kDrawSectionSetLayout, ds, {e.r32(ctx + 0x124)});         // AE1BA3
    call_v(e, kGeometryAppendSection, e.r32(ctx + 0x108), {ds});        // AE1BAF
    if (call_i(e, e.r32(kImpInterlockedDecrement), 0, {ds + 4}) == 0)  // AE1BB8
        call_v(e, vfn(e, ds, 0), ds, {});                               // AE1BC8
    if (e.r8(ctx + 0x114)) call_v(e, kFoliageDrawBox, cell, {0xFFFFFFFFu, 0u});   // AE1BCA..AE1BF2
    e.local_release(mark);
    return base + n;                                                    // AE1BFD
}
template <class E>
u32 bushcell_cull_ae1a10(E& e, u32 cell, u32 ctx, u32 base) {
    return pc_mode() == PC53 ? bushcell_cull_ae1a10_t<double>(e, cell, ctx, base) : bushcell_cull_ae1a10_t<float>(e, cell, ctx, base);
}

// ---------------------------------------------------------------- 00864680 BSP_UnitGunneryVisibility_TraceLineOfSight
// thiscall(vis) (float tx, ty, tz) ret 0Ch -> al. Every 0.5 s ([vis+10h] <= 0) refreshes the eye point (unit position
// + height); then ray-casts eye -> target and is visible when nothing is hit or the hit is within 25 m (625 = 25^2).
constexpr u32 kShipInHangar = ::game::exe::fn::ai::ship_in_shipyard_hangar;        // thiscall(unit) -> al
constexpr u32 kEntityPoseRefresh = ::game::exe::fn::entity::refreshWorld;
constexpr u32 kGlobalConfig = ::game::exe::fn::score::settings;        // -> eax
constexpr u32 kVectorNonEmpty = ::game::exe::fn::sight::hasPoints;      // thiscall -> al
constexpr u32 kMaxFloatByRef = ::game::exe::fn::other::BSP_Math_MaxFloatByRef;       // fastcall(ecx = float*, edx = float*) -> ST0
constexpr u32 kHitRecordReset = ::game::exe::fn::hit::reset;
constexpr u32 kHitRecordDestroy = ::game::exe::fn::hit::letGo;
constexpr u32 kRayQuery = ::game::exe::fn::hit::firstInWorld;            // thiscall(world)(0x44, eye*, target*, hit*, 0) -> al
template <class R, class E>
u8 gunnery_trace_los_864680_t(E& e, u32 vis, u32 tx, u32 ty, u32 tz) {
    const u32 unit = e.r32(vis);
    if (!unit) return 0;                                                // 86469D
    const float t = fbits(e.r32(vis + 0x10));
    const u32 mark = e.local_mark();
    if (!(0.0f < t || std::isnan(t))) {                                // 8646B8 comiss / jb
        e.w8(vis + 0x20, 0);
        if (call_i(e, vfn(e, unit, 0x5C), unit, {6}) & 0xFF)            // 8646CD
            e.w8(vis + 0x20, (u8)call_i(e, kShipInHangar, e.r32(vis), {}));   // 8646D5
        const u32 u2 = e.r32(vis);
        if (!e.r8(u2 + 0xC8)) call_v(e, kEntityPoseRefresh, u2, {});    // 8646E0
        e.w32(vis + 0x14, x87copy(e.r32(u2 + 0xFC)));                   // 8646F0..864708
        e.w32(vis + 0x18, x87copy(e.r32(u2 + 0x100)));
        e.w32(vis + 0x1C, x87copy(e.r32(u2 + 0x104)));
        float H = fbits(e.r32(call_i(e, kGlobalConfig, 0, {}) + 0x94)); // 86470B / 864710
        const u32 u3 = e.r32(vis);
        if (call_i(e, vfn(e, u3, 0x5C), u3, {5}) & 0xFF) {             // 864727
            const u32 d = e.r32(e.r32(vis) + 0x538);
            if (d) {
                R m;
                const u32 v50 = e.r32(d + 0x50);
                if (v50 && (call_i(e, kVectorNonEmpty, v50, {}) & 0xFF)) {   // 864739 / 864742
                    const u32 p = e.r32(d + 0x50);
                    const u32 e38 = e.r32(p + 0x38);
                    const u32 tmp = e.local(16);
                    H = fbits(e38);                                     // 864760 movss [esp+8], xmm0 (= [p+38h])
                    e.wf(tmp, st<R>((R)fbits(e38) - (R)fbits(e.r32(p + 0x2C))));         // 864759..864766
                    const u32 c1 = call_i(e, kGlobalConfig, 0, {});
                    e.wf(tmp, st<R>((R)fbits(e.r32(c1 + 0x9C)) * (R)fbits(e.r32(tmp))));   // 86476F..864779
                    const u32 c2 = call_i(e, kGlobalConfig, 0, {});
                    m = (R)e.call(kMaxFloatByRef, c2 + 0x94, nullptr, 0, RET_ST0, tmp).st0;   // 86478C
                } else {
                    m = (R)fbits(e.r32(d + 0xA8));                      // 864793
                }
                H = st<R>(m + (R)H);                                    // 864799 fadd [esp+8], fstp
            }
        }
        const float y = fbits(e.r32(vis + 0x18));
        e.wf(vis + 0x10, 0.5f);                                         // 8647B0
        e.wf(vis + 0x18, st<R>((R)y + (R)H));                           // 8647A1..8647B6
    }
    if (e.r8(vis + 0x20)) { e.local_release(mark); return 0; }          // 8647B9
    const u32 hit = e.local(0x60);                                      // [esp+10h] hit record
    const u32 tgt = e.local(16);                                        // the three args (by value) at [esp+74h]
    e.w32(tgt, tx); e.w32(tgt + 4, ty); e.w32(tgt + 8, tz);
    call_v(e, kHitRecordReset, hit, {});                                // 8647C8
    const u32 world = e.r32(e.r32(vis) + 0x30);
    u8 bl = 1;
    if (call_i(e, kRayQuery, world, {0x44u, vis + 0x14, tgt, hit, 0u}) & 0xFF) {   // 8647F4
        const float dx = st<R>((R)fbits(e.r32(tgt)) - (R)fbits(e.r32(hit + 8)));       // 8647FD
        const float dy = st<R>((R)fbits(e.r32(tgt + 4)) - (R)fbits(e.r32(hit + 0xC)));
        const float dz = st<R>((R)fbits(e.r32(tgt + 8)) - (R)fbits(e.r32(hit + 0x10)));
        const R s = ((R)dx * (R)dx + (R)dy * (R)dy);                    // 864830..86483A (registers)
        const float d2 = st<R>(s + (R)dz * (R)dz);                      // 86483C..864840
        if (d2 > 625.0f) bl = 0;                                        // 86484E fcompi / jbe
    }
    call_v(e, kHitRecordDestroy, hit, {});                              // 864862
    e.local_release(mark);
    return bl;
}
template <class E>
u8 gunnery_trace_los_864680(E& e, u32 vis, u32 tx, u32 ty, u32 tz) {
    return pc_mode() == PC53 ? gunnery_trace_los_864680_t<double>(e, vis, tx, ty, tz)
                             : gunnery_trace_los_864680_t<float>(e, vis, tx, ty, tz);
}

}  // namespace slod
