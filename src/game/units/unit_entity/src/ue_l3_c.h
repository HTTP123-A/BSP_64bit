// ue_l3_c.h - luot 3 worker c: Unit/UnitInstance/VehicleClass (fn 150-169). CHUA THU trong game.
// Helpers: prefix l3c_ (no clash with other headers). Template<class E> (and R for x87 math), namespace ue.
// Translated from bsp_vanilla.exe (asm/lin/<VA>.asm, capstone); comments give the exe address each line follows.
#pragma once
#include "ue_env.h"

namespace ue {

constexpr u32 l3c_kGame = ::game::exe::var::theGame;
constexpr u32 l3c_kFree = ::game::exe::fn::ship::deleteSlot;            // cdecl free
constexpr u32 l3c_kInvalidParam = ::game::exe::fn::crt::invalidParameter;    // _invalid_parameter_noinfo
constexpr u32 l3c_kIatInc = ::game::exe::var::imports::interlockedIncrement, l3c_kIatDec = ::game::exe::var::imports::interlockedDecrement;

template <class E> inline u32 l3c_vfn(E& e, u32 o, u32 off) { return e.r32(e.r32(o) + off); }
template <class E> inline u32 l3c_ci(E& e, u32 t, u32 ecx, std::initializer_list<u32> a, u32 edx = 0) {
    return e.call(t, ecx, a.begin(), (int)a.size(), RET_EAX, edx).eax;
}
template <class E> inline void l3c_cv(E& e, u32 t, u32 ecx, std::initializer_list<u32> a, u32 edx = 0) {
    e.call(t, ecx, a.begin(), (int)a.size(), RET_VOID, edx);
}
// smart pointer release: InterlockedDecrement(p+4) == 0 -> vt0(p)
template <class E> inline void l3c_release(E& e, u32 p) {
    if (!l3c_ci(e, e.r32(l3c_kIatDec), 0, {p + 4})) l3c_cv(e, l3c_vfn(e, p, 0), p, {});
}
template <class E> inline void l3c_addref(E& e, u32 p) { l3c_ci(e, e.r32(l3c_kIatInc), 0, {p + 4}); }

// x87 fsin / fcos as the emulator (QEMU helper_fsin: host sin() of the double value, operand unchanged when
// |x| > 2^63) and the CPU (|x| >= 2^63 out of range -> unchanged) do it; result rounded once to float by FSTP.
inline float l3c_fsin(float t) {
    const double x = t;
    if (x > 9223372036854775808.0 || x < -9223372036854775808.0) return t;
    return (float)std::sin(x);
}
inline float l3c_fcos(float t) {
    const double x = t;
    if (x > 9223372036854775808.0 || x < -9223372036854775808.0) return t;
    return (float)std::cos(x);
}

// ---------------------------------------------------------------- 00811F50 BSP_Unit_CommandBlocksAutoAction (u)(byte) ret 4 -> al
template <class E> u32 l3c_cmd_blocks_auto_811f50(E& e, u32 s, u32 flag) {
    constexpr u32 kIsLocalRole = ::game::exe::fn::unit::isLocalPlayersRole, kLeader = ::game::exe::fn::entity::leaderOf;
    if ((u8)flag) {                                                     // 811F53
        if (l3c_ci(e, kIsLocalRole, s, {0}) & 0xFF) return 1;           // 811F60
        if (e.r8(s + 0x184)) return 1;                                  // 811F6D
        if (l3c_ci(e, kLeader, s, {})) {                                // 811F7B
            const u32 l = l3c_ci(e, kLeader, s, {});                    // 811F86
            if (l3c_ci(e, kIsLocalRole, l, {0}) & 0xFF) return 1;       // 811F91
            if (e.r8(l + 0x184)) return 1;                              // 811F9E
        }
    }
    const u32 k = l3c_ci(e, l3c_vfn(e, s, 0x174), s, {});               // 811FB4
    if (k == ::game::exe::var::ai::patrol) return 0;                                        // 811FB8
    if (k == ::game::exe::var::ai::returnToMap || k == ::game::exe::var::script::setTurnsValue2) return 1;                       // 811FCA / 811FD6
    const u32 mark = e.local_mark();
    const u32 l8 = e.local(0x10), l20 = e.local(0x10);                  // [esp+8] / [esp+20h]
    u32 res = 0;
    for (;;) {
        if (k == ::game::exe::var::attackMoveOrder || k == ::game::exe::var::ai::moveOrder) {                           // 811FE2 / 811FEA
            const u32 r = l3c_ci(e, l3c_vfn(e, s, 0x178), s, {l8});     // 812001
            if (e.r8(r + 1)) {                                          // 812003
                const u32 r2 = l3c_ci(e, l3c_vfn(e, s, 0x178), s, {l20});   // 81201D
                const u32 v = l3c_ci(e, ::game::exe::fn::other::BSP_OptionalVector3_GetOrDefault, r2, {l8});            // 812021 OptionalVector3_GetOrDefault
                if (l3c_ci(e, ::game::exe::fn::planes::isOutsideMap, e.r32(l3c_kGame), {v}) & 0xFF) { res = 1; break; }   // 81202D
            }
        }
        if (k != ::game::exe::var::ai::followPath) break;                                       // 812036
        const u32 c = l3c_ci(e, ::game::exe::fn::planes::pathOfOrder, e.r32(s + 0x738), {0});       // 81204B WeaponDirector_CommandPathCursor
        l3c_cv(e, ::game::exe::fn::path::lastPoint, c, {l8});                                   // 812052 PathCursor_FollowModeLastPoint
        if (!e.r8(l8 + 0xC)) break;                                     // 812057
        res = (l3c_ci(e, ::game::exe::fn::planes::isOutsideMap, e.r32(l3c_kGame), {l8}) & 0xFF) ? 1u : 0u;   // 812076
        break;
    }
    e.local_release(mark);
    return res;
}

// ---------------------------------------------------------------- 00810020 BSP_UnitPoseHistoryRing_Fill (ring)(pos*, angle) ret 8
// 40 entries of 24 bytes at ring+8 (index from 27h down, wrapping): {pos xyz, angle, dist}; pos walks back along
// the heading by 50 m per entry: t = pi/2 - angle (+2pi if < 0), step = (50 cos t, 0, 50 sin t).
template <class R, class E> void l3c_pose_ring_fill_810020(E& e, u32 s, u32 pos, u32 ang) {
    e.w8(s + 0x3CC, 0);                                                 // 810027
    e.w32(s + 0x3C8, 0x27);                                             // 810034
    float t = st<R>((R)1.5707963705062866 - (R)fbits(ang));             // 81002E fsubr m64; fstp
    if (0.0f > t) t = st<R>((R)t + (R)6.2831854820251465);              // 810046 fcompi; 81004A fadd m64
    const float c = l3c_fcos(t);                                        // 81005C
    const float sn = l3c_fsin(t);                                       // 81006E
    const float x = st<R>((R)c * (R)50.0);                              // 81008C fmul st(1), st(0)
    const R zero = (R)0.0 * (R)50.0;                                    // 8100AA fldz; fmul st(1)
    const float z = st<R>((R)50.0 * (R)sn);                             // 8100C3
    u32 p0 = e.r32(pos), p1 = e.r32(pos + 4), p2 = e.r32(pos + 8);      // 810082 movss copies
    u32 idx = e.r32(s + 0x3C8);                                         // 810086
    for (u32 i = 0; i < 0x28; ++i) {
        const u32 ent = s + idx * 24;                                   // 8100D9
        e.w32(ent + 0x14, ang);                                         // 8100DF
        e.w32(ent + 0x18, i == 0 ? 0u : ::game::exe::floatBits(5e+01f));                   // 8100FB 0 / 50.0
        e.w32(ent + 8, p0);
        e.w32(ent + 0xC, p1);
        e.w32(ent + 0x10, p2);
        p0 = bitsf(st<R>((R)fbits(p0) - (R)x));                         // 8100F9
        p1 = bitsf(st<R>((R)fbits(p1) - zero));                         // 810124
        p2 = bitsf(st<R>((R)fbits(p2) - (R)z));                         // 810133
        idx = idx == 0 ? 0x27u : idx - 1;                               // 810139
    }
}

// ---------------------------------------------------------------- 00807D80 BSP_SensorEntryList_Resize (list)(n) ret 4
// list {entries (1Ch bytes), count, capacity}; new entries: +4 = FLT_MAX, +18h = 0. Shrink = count walks down to n.
template <class E> void l3c_sensor_list_resize_807d80(E& e, u32 s, u32 n) {
    if ((i32)n > (i32)e.r32(s + 8)) l3c_cv(e, ::game::exe::fn::other::BSP_SensorEntryList_Reserve, s, {n});        // 807D88 / 807D8E Reserve
    for (i32 i = (i32)e.r32(s + 4); i < (i32)n; ++i) {                 // 807DA2 (unrolled x4) / 807E17
        const u32 p = e.r32(s) + (u32)i * 0x1C;
        if (p) {
            e.w32(p + 4, 0x7F7FFFFFu);
            e.w8(p + 0x18, 0);
        }
    }
    e.w32(s + 4, n);                                                    // 807E47..807E58
}

// ---------------------------------------------------------------- 008196B0 BSP_UnitInstance_BroadcastRelocate (u)(heading) ret 4
// SEH frame of the exe not rebuilt (message destructor is an inline vtable store).
template <class E> void l3c_broadcast_relocate_8196b0(E& e, u32 s, u32 heading) {
    const u32 g = e.r32(l3c_kGame);
    if (e.r32(g + 0x1FE4) == 1 && e.r8(g + 0x218C) == 0                 // 8196D5 / 8196E4
        && !(l3c_ci(e, ::game::exe::fn::unit::isFormationFollower, s, {}) & 0xFF)) {                      // 8196F1 Unit_IsFormationFollower
        const u32 grp = e.r32(s + 0x284);
        const u32 lead = grp ? e.r32(grp + 0x500) : 0;                  // 819706
        const u32 mark = e.local_mark();
        const u32 m = e.local(0x30);                                    // [esp+10h], 2Ch bytes
        l3c_cv(e, ::game::exe::fn::message::construct, m, {0x97});                                 // 819719 SessionMessage_ConstructBase
        e.w16(m + 0x18, 0);
        e.w8(m + 0x1A, 0);
        e.w32(m + 4, 1);
        e.w8(m + 0x1C, 0);
        e.w32(m, ::game::exe::var::planes::turnMessage);
        e.w8(m + 0x20, 1);
        e.w8(m + 0x21, 0);
        e.w32(m + 0x24, heading);                                       // 819748 movss
        e.w32(m + 0x28, lead);
        l3c_cv(e, ::game::exe::fn::unit::sendToOthers, s, {m, 0});                                 // 81975E SessionOwner_BroadcastMessage
        e.w32(m, ::game::exe::vtable::Message);                                             // 81976B
        e.local_release(mark);
    }
    e.w32(s + 0xBCC, ::game::exe::floatBits(1.25f));                                      // 819785 1.25
    l3c_cv(e, ::game::exe::fn::other::BSP_UnitInstance_SetHeading, s, {x87copy(heading)});                         // 81978D UnitInstance_SetHeading
    if (e.r8(s + 0xC8) == 0) l3c_cv(e, ::game::exe::fn::entity::refreshWorld, s, {});                // 81979D EntityPose_RefreshWorld
    l3c_cv(e, ::game::exe::fn::hullBody::movePart, e.r32(s + 0x1018), {s + 0xCC});                 // 8197AF MotionProxySyncTransform
    l3c_cv(e, ::game::exe::fn::ship::resetAfterMove, s, {});                                         // 8197B6 ResetPoseDependentState
    if ((l3c_ci(e, ::game::exe::fn::entity::isOccupantOwner, s, {}) & 0xFF) && e.r32(e.r32(l3c_kGame) + 0x1FE4) != 2) {   // 8197BD / 8197CC
        const i32 n = (i32)e.r32(e.r32(s + 0x284) + 0x4F8);             // 8197DB
        for (i32 i = 0; i < n; ++i) {
            const u32 m = l3c_ci(e, ::game::exe::fn::unitGroup::memberAt, e.r32(s + 0x284), {(u32)i});   // 8197F7 UnitGroup_MemberAt
            if (m == s) continue;
            l3c_cv(e, l3c_vfn(e, m, 0x118), m, {::game::exe::var::nowhere});             // 819811
            l3c_cv(e, l3c_vfn(e, m, 0xD8), m, {});                      // 81981D
        }
    }
}

// ---------------------------------------------------------------- 0081EC00 BSP_UnitSubObject10A0_Destruct (o)
// SEH frame not rebuilt. Two vectors: +8 {begin +0Ch, end +10h, cap +14h} of 8-byte {fx*, ref} and +18h of ref ptrs.
template <class E> void l3c_subobj10a0_destruct_81ec00(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_D09624);                                                 // 81EC20
    for (u32 i = 0;; ++i) {
        u32 b = e.r32(s + 0xC);                                         // 81EC35
        if (!b) break;
        if (i >= (u32)((i32)(e.r32(s + 0x10) - b) >> 3)) break;         // 81EC46 jae
        if (!b || i >= (u32)((i32)(e.r32(s + 0x10) - b) >> 3)) l3c_cv(e, l3c_kInvalidParam, 0, {});   // 81EC48
        b = e.r32(s + 0xC);                                             // 81EC5D
        if (e.r32(b + i * 8)) {                                         // 81EC60
            if (!b || i >= (u32)((i32)(e.r32(s + 0x10) - b) >> 3)) l3c_cv(e, l3c_kInvalidParam, 0, {});   // 81EC71
            const u32 fx = e.r32(e.r32(s + 0xC) + i * 8);               // 81EC86
            l3c_cv(e, ::game::exe::fn::pointEffect::stopAllParts, fx, {});                                // 81EC8E PointEffect_StopChildren
            e.w8(fx + 9, 1);
        }
    }
    if (const u32 c = e.r32(s + 0x1C)) {                                // 81EC9E
        l3c_cv(e, ::game::exe::fn::other::BSP_ReferencePointerRange_Release, c, {s + 0x18, s}, e.r32(s + 0x20));         // 81ECB6 ReferencePointerRange_Release
        l3c_cv(e, l3c_kFree, 0, {e.r32(s + 0x1C)});                     // 81ECBF
    }
    e.w32(s + 0x1C, 0); e.w32(s + 0x20, 0); e.w32(s + 0x24, 0);
    if (const u32 c = e.r32(s + 0xC)) {                                 // 81ECD0
        l3c_cv(e, ::game::exe::fn::other::STL_DestroyRangeRefPtrPair_0081C980, c, {s + 8, s}, e.r32(s + 0x10));            // 81ECE8 STL_DestroyRangeRefPtrPair
        l3c_cv(e, l3c_kFree, 0, {e.r32(s + 0xC)});                      // 81ECF1
    }
    e.w32(s + 0xC, 0); e.w32(s + 0x10, 0); e.w32(s + 0x14, 0);
}

// identity 4x4 (movss 1.0 / 0.0 stores)
template <class E> inline void l3c_ident16(E& e, u32 m) {
    for (u32 i = 0; i < 16; ++i) e.w32(m + 4 * i, (i % 5) == 0 ? 0x3F800000u : 0u);
}

// ---------------------------------------------------------------- 0081C550 BSP_UnitInstance_ToggleDeckVisuals (u)
// SEH frame not rebuilt. Flip [+749h]; deck nodes (+660h vector, 44h-byte items) get visibility 1/0; hidden ->
// stop + release the live deck effects (+A14h), shown -> one effect per class point ([cls+678h], 10h each) from the
// template [cls+674h] at an identity matrix translated to the point; then ToggleKotelRopeNodes.
template <class E> void l3c_toggle_deck_visuals_81c550(E& e, u32 s) {
    e.w8(s + 0x749, e.r8(s + 0x749) == 0 ? 1 : 0);                     // 81C574
    const u32 v = s + 0x660;
    u32 it = e.r32(v + 4);
    if (it > e.r32(v + 8)) l3c_cv(e, l3c_kInvalidParam, 0, {});         // 81C587
    for (;;) {
        const u32 last = e.r32(v + 8);                                  // 81C595
        if (e.r32(v + 4) > last) l3c_cv(e, l3c_kInvalidParam, 0, {});   // 81C598
        if (it == last) break;                                          // 81C5B7
        if (!(it < e.r32(v + 8))) l3c_cv(e, l3c_kInvalidParam, 0, {});  // 81C5C4
        if (e.r32(it)) {                                                // 81C5CE
            const bool on = e.r8(s + 0x749) != 0;
            if (!(it < e.r32(v + 8))) l3c_cv(e, l3c_kInvalidParam, 0, {});   // 81C5DC / 81C5EA
            l3c_cv(e, ::game::exe::fn::node::setVisibility, e.r32(it), {on ? 0x3F800000u : 0u, 0}); // 81C5FE SceneNode_SetVisibilityFactor
        }
        if (!(it < e.r32(v + 8))) l3c_cv(e, l3c_kInvalidParam, 0, {});  // 81C603
        it += 0x44;
    }
    if (e.r8(s + 0x749) == 0) {                                         // 81C612
        u32 p = e.r32(s + 0xA14);
        const u32 end = p + e.r32(s + 0xA18) * 4;                       // 81C633
        for (; p != end; p += 4) {
            u32 q = e.r32(p);
            if (!q) continue;                                           // 81C644
            l3c_cv(e, ::game::exe::fn::pointEffect::stopAllParts, q, {});                                 // 81C652 PointEffect_StopChildren
            e.w8(q + 9, 1);
            q = e.r32(p);                                               // 81C65B
            if (q) {
                l3c_release(e, q);                                      // 81C665
                e.w32(p, 0);
            }
            e.w32(p, 0);                                                // 81C681
        }
        l3c_cv(e, ::game::exe::fn::other::BSP_LiveEffectReferences_Resize, s + 0xA14, {0});                            // 81C692 LiveEffectReferences_Resize
    } else {
        const u32 cls = e.r32(s + 0x538);
        if (e.r32(cls + 0x674)) {                                       // 81C6A2
            u32 p = e.r32(cls + 0x678);
            const u32 end = p + (e.r32(cls + 0x67C) << 4);              // 81C6C4
            const u32 mark = e.local_mark();
            const u32 hold = e.local(4), m = e.local(0x40);             // [esp+10h] / [esp+1Ch]
            for (; p != end; p += 0x10) {
                const u32 c2 = e.r32(s + 0x538);                        // 81C6E0
                const u32 par = e.r32(s + 0x4A4);
                l3c_ident16(e, m);
                e.w32(m + 0x30, e.r32(p));                              // 81C726 movss copies
                e.w32(m + 0x34, e.r32(p + 4));
                e.w32(m + 0x38, e.r32(p + 8));
                const u32 tmpl = e.r32(c2 + 0x674);                     // 81C76E
                if (tmpl) l3c_addref(e, tmpl);                          // 81C782
                l3c_cv(e, ::game::exe::fn::effect::startOnNode, hold, {tmpl, m, 1, 0, 0}, par);     // 81C78E PointEffect_CreateWithParentMatrix
                u32 fx = e.r32(hold);
                if (fx) {                                               // 81C79F
                    l3c_cv(e, ::game::exe::fn::planes::appendEffect, s + 0xA14, {hold});             // 81C7B6 LiveEffectReferences_Append
                    fx = e.r32(hold);
                }
                if (fx) {                                               // 81C7BF
                    l3c_release(e, fx);
                    e.w32(hold, 0);
                }
            }
            e.local_release(mark);
        }
    }
    l3c_cv(e, ::game::exe::fn::other::BSP_SceneNode_ToggleKotelRopeNodes, s, {e.r32(s + 0x4A4), e.r8(s + 0x749) != 0 ? 1u : 0u});   // 81C809 SceneNode_ToggleKotelRopeNodes
}

// ---------------------------------------------------------------- 00818EA0 BSP_UnitInstance_ResetPoseDependentState (u)
// SEH frame not rebuilt. Heading [+1050h] = atan2(m[8], m[10]) of the pose (+CCh); re-create the wake effect
// (+9ECh, tmpl [cls+634h]), 4 effects (+A00h.., tmpl [cls+65Ch]) and +9E8h (tmpl [cls+630h]) at identity when
// present; +9F8h/+9FCh = 1; refresh the world pose when dirty; refill the pose history ring (+BD0h).
template <class E> inline void l3c_recreate_fx_818ea0(E& e, u32 s, u32 slot, u32 toff) {
    const u32 old = e.r32(slot);
    if (!old) return;
    l3c_cv(e, ::game::exe::fn::pointEffect::stopAllParts, old, {});                                       // PointEffect_StopChildren
    e.w8(old + 9, 1);
    const u32 mark = e.local_mark();
    const u32 hold = e.local(4), m = e.local(0x40);
    l3c_ident16(e, m);
    const u32 par = e.r32(e.r32(l3c_kGame) + 0x19EC);
    const u32 tmpl = e.r32(e.r32(s + 0x538) + toff);
    if (tmpl) l3c_addref(e, tmpl);
    const u32 r = l3c_ci(e, ::game::exe::fn::effect::startAtMatrix, hold, {tmpl, m, 0, 0}, par);      // PointEffect_CreateFromMatrix ret 10h
    const u32 nw = e.r32(r);
    const u32 cur = e.r32(slot);
    if (cur != nw) {
        e.w32(slot, nw);
        if (nw) l3c_addref(e, nw);
        if (cur) l3c_release(e, cur);
    }
    const u32 h = e.r32(hold);
    if (h) l3c_release(e, h);
    e.local_release(mark);
}
template <class E> void l3c_reset_pose_state_818ea0(E& e, u32 s) {
    if (e.r8(s + 0xC8) == 0) l3c_cv(e, ::game::exe::fn::entity::refreshWorld, s, {});                // 818ECA EntityPose_RefreshWorld
    if (e.r8(s + 0xC8) == 0) l3c_cv(e, ::game::exe::fn::entity::refreshWorld, s, {});                // 818EE0
    const double y = (double)e.rf(s + 0xEC), x = (double)e.rf(s + 0xF4);   // 818EE5..818EFD
    e.wf(s + 0x1050, (float)std::atan2(y, x));                          // 818F01 _CIatan2; fstp
    l3c_recreate_fx_818ea0(e, s, s + 0x9EC, 0x634);                     // 818F0A..819060
    for (u32 i = 0; i < 4; ++i) l3c_recreate_fx_818ea0(e, s, s + 0xA00 + 4 * i, 0x65C);   // 819062..8191BB
    l3c_recreate_fx_818ea0(e, s, s + 0x9E8, 0x630);                     // 8191C1..8192FF
    const bool dirty = e.r8(s + 0xC8) == 0;                             // 819301
    e.w32(s + 0x9F8, 0x3F800000u);
    e.w32(s + 0x9FC, 0x3F800000u);
    if (dirty) {
        if (e.r32(s + 0x3C)) l3c_cv(e, ::game::exe::fn::entity::refreshWorld, e.r32(s + 0x3C), {});  // 819329
        const u32 par = e.r32(s + 0x3C);
        u32 src = s + 0x74;
        const u32 mark = e.local_mark();
        if (par) src = l3c_ci(e, ::game::exe::fn::ship::multiplied, s + 0x74, {e.local(0x40), par + 0xCC});   // 819343 Matrix_Multiply4x4
        l3c_cv(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, s + 0xCC, {src});                           // 819354 Matrix_Copy4x4X87
        e.local_release(mark);
        e.w8(s + 0xC8, 1);
        e.w8(s + 0x10C, 0);
    }
    const float h = (float)e.call(e.r32(e.r32(s) + 0x50), s, nullptr, 0, RET_ST0).st0;   // 81936E vt50; fstp
    l3c_cv(e, ::game::exe::fn::other::BSP_UnitPoseHistoryRing_Fill, s + 0xBD0, {s + 0xFC, bitsf(h)});               // 819381 UnitPoseHistoryRing_Fill
}

// ---------------------------------------------------------------- 00851850 BSP_Stationary_OnWrecked (st)
// SEH frame not rebuilt. 0x923040 (empty function, a lone ret) is not called. Re-registers the part list into the
// part scene (+19Ch: +F8h count, +D0h table), session message 41h, explosion effect at the transformed wreck point
// [+188h..] (perspective divide), announcement [+194h].
template <class R, class E> void l3c_stationary_on_wrecked_851850(E& e, u32 s) {
    const u32 mark = e.local_mark();
    {
        const u32 pr = e.local(8);                                      // [esp+1Ch]
        e.w32(pr, e.r32(s + 0x19C));
        e.w32(pr + 4, e.r32(s + 0x198));
        l3c_cv(e, 0x851230, e.r32(e.r32(l3c_kGame) + 0x30), {pr});      // 851894
    }
    e.w32(e.r32(s + 0x19C) + 0xF8, 0);                                  // 85189F
    {
        const u32 o = e.r32(s + 0x19C);
        const u32 lst = o + 0x194;                                      // 8518B7
        u32 it = e.r32(e.r32(o + 0x198));
        for (;;) {
            const u32 o2 = e.r32(s + 0x19C);                            // 8518C0
            const u32 head = e.r32(o2 + 0x198);
            if (!(lst != 0 && lst == o2 + 0x194)) l3c_cv(e, l3c_kInvalidParam, 0, {});   // 8518D1
            if (it == head) break;                                      // 8518DE
            if (!lst) l3c_cv(e, l3c_kInvalidParam, 0, {});
            if (it == e.r32(lst + 4)) l3c_cv(e, l3c_kInvalidParam, 0, {});   // 8518EB
            const u32 o3 = e.r32(s + 0x19C);                            // 8518F5
            const u32 n = e.r32(o3 + 0xF8);
            if (n >= 10) {                                              // memreview: own/ships/loose_parts.h
                x32::glog("model: more than 10 collision parts outside of its damage groups, the rest is left out");
                break;
            }
            e.w32(o3 + n * 4 + 0xD0, it + 8);                           // 851904
            e.w32(o3 + 0xF8, e.r32(o3 + 0xF8) + 1);
            if (it == e.r32(lst + 4)) l3c_cv(e, l3c_kInvalidParam, 0, {});   // 851912
            it = e.r32(it);                                             // 85191C
        }
    }
    const u32 g = e.r32(l3c_kGame);                                     // 851928
    if (e.r32(g + 0x1FE4) == 1 && e.r8(::game::exe::var::unitLife::deathsAreSent) != 0) {                // 851932 / 85193A
        const u8 bl = e.r8(s + 0x1A4);
        const u32 di = e.r32(s + 0x174);
        const u32 m = e.local(0x20);                                    // [esp+48h]
        l3c_cv(e, ::game::exe::fn::message::construct, m, {0x41});                                 // 851955 SessionMessage_ConstructBase
        e.w32(m + 4, 1);
        e.w32(m, ::game::exe::var::rdata::rdata_D02EAC);
        e.w32(m + 0x18, di);
        e.w8(m + 0x1C, bl);
        l3c_cv(e, ::game::exe::fn::mission::sendToAll, e.r32(l3c_kGame) + 0x1EF0, {m, 0});         // 851989
    }
    if (e.r8(s + 0x1A4) != 0) {                                         // 851996
        if (e.r8(s + 0xC8) == 0) l3c_cv(e, ::game::exe::fn::entity::refreshWorld, s, {});            // 8519AE EntityPose_RefreshWorld
        const u32 v = e.local(0x10), out = e.local(0x10), pos = e.local(0x10), zero = e.local(0x10);
        const u32 hold = e.local(4);
        e.w32(v, e.r32(s + 0x188));                                     // 8519B3 movss copies
        e.w32(v + 4, e.r32(s + 0x18C));
        e.w32(v + 8, e.r32(s + 0x190));
        e.w32(v + 0xC, 0x3F800000u);
        const u32 t = l3c_ci(e, ::game::exe::fn::other::BSP_Vector4f_Transform, v, {out, s + 0xCC});          // 8519FB Vector4f_Transform
        const float a = e.rf(t), b = e.rf(t + 4), c = e.rf(t + 8), w = e.rf(t + 0xC);
        const float inv = st<R>((R)1.0 / (R)w);                         // 851A2F fld1; fdivrp
        e.wf(pos, st<R>((R)a * (R)inv));                                // 851A41
        e.wf(pos + 4, st<R>((R)b * (R)inv));                            // 851A4D
        e.wf(pos + 8, st<R>((R)inv * (R)c));                            // 851A53
        const u32 par = e.r32(e.r32(l3c_kGame) + 0x19EC);               // 851A77
        const u32 tmpl = e.r32(s + 0x184);
        e.w32(hold, 0);
        if (tmpl) {                                                     // the exe has no test here: 86A650 would read address 8 (see SceneUnit_CreateLandFort)
            l3c_addref(e, tmpl);                                        // 851A95
            l3c_cv(e, ::game::exe::fn::effect::startAtPlace, hold, {tmpl, pos, 0, 0}, par);          // 851AA1 PointEffect_CreateFromPosition
        }
        u32 fx = e.r32(hold);
        if (fx) {
            e.w8(fx + 9, 1);                                            // 851ABC
            fx = e.r32(hold);
        }
        const u32 ann = e.r32(s + 0x194);                               // 851AC4
        if ((i32)ann >= 0) {
            e.w32(zero, 0); e.w32(zero + 4, 0); e.w32(zero + 8, 0);
            l3c_cv(e, ::game::exe::fn::other::BSP_PointAnnouncement_Create_Provisional, e.r32(e.r32(l3c_kGame) + 0x21D0), {pos, zero, ann});   // 851AFA
            fx = e.r32(hold);
        }
        if (fx) l3c_release(e, fx);                                     // 851B03
    }
    e.local_release(mark);
}

// ---------------------------------------------------------------- 00965480 BSP_VehicleClassRegistry_FindByName (name) -> eax
// SEH frame not rebuilt. name = native string {+0 length, +4 chars}. Registry first (case-insensitive name [+54h]),
// else scan the Lua table (key integer, value table with string field) and VehicleClass_GetOrCreate(key, 1).
template <class E> inline bool l3c_name_match_965480(E& e, u32 nm, u32 str) {
    const u32 p = e.r32(nm + 4);
    if (!p) {                                                           // 9654BD
        if (!str) return true;
        return e.r8(str) == 0;                                          // 9654C8 inline strlen == 0
    }
    if (!str) return e.r32(nm) == 0;                                    // 9654F2
    return l3c_ci(e, ::game::exe::fn::other::stricmp, 0, {p, str}) == 0;                       // 9654FE __stricmp
}
template <class E> u32 l3c_vclass_find_by_name_965480(E& e, u32 nm) {
    const u32 reg = l3c_ci(e, ::game::exe::fn::mission::unitClasses, 0, {}) + 4;                     // 96549E VehicleClassRegistry_GetSingleton
    for (i32 i = 0; i < (i32)e.r32(reg + 4); ++i) {                     // 9654AD / 965512
        const u32 c = e.r32(e.r32(reg) + (u32)i * 4);
        if (c && l3c_name_match_965480(e, nm, e.r32(c + 0x54))) return c;
    }
    const u32 mark = e.local_mark();
    const u32 l64 = e.local(0x14), t = e.local(0x14), k = e.local(0x14), v = e.local(0x14), f = e.local(0x14);
    const u32 gl = l3c_ci(e, ::game::exe::fn::lua::globals, e.r32(l3c_kGame) + 0x1A0C, {l64});   // 965528 LuaStateOwner_GetGlobals
    l3c_cv(e, ::game::exe::fn::lua::byName, gl, {t, ::game::exe::var::text::VehicleClass});                             // 965544 LuaObject_GetByName
    l3c_cv(e, ::game::exe::fn::lua::end, l64, {});                                       // LuaObject_Destruct
    l3c_cv(e, ::game::exe::fn::luaObject::construct, k, {});                                         // LuaObject_Construct
    l3c_cv(e, ::game::exe::fn::luaObject::construct, v, {});
    l3c_cv(e, ::game::exe::fn::mission::firstPair, t, {k, v});                                     // 96558A IterateFirst
    u32 res = 0;
    bool found = false;
    while (!(l3c_ci(e, ::game::exe::fn::mission::pairsOver, t, {k}) & 0xFF)) {                     // 965598 IsUnbound
        if ((l3c_ci(e, ::game::exe::fn::mission::isWhole, k, {}) & 0xFF) && (l3c_ci(e, ::game::exe::fn::luaObject::isTable, v, {}) & 0xFF)) {   // IsInteger / IsTable
            l3c_cv(e, ::game::exe::fn::lua::byName, v, {f, ::game::exe::var::text::Name});                      // 9655D5 GetByName
            if ((l3c_ci(e, ::game::exe::fn::script::BSP_LuaObject_IsString, f, {}) & 0xFF)                     // IsString
                && l3c_name_match_965480(e, nm, l3c_ci(e, ::game::exe::fn::lua::text, f, {}))) {   // GetString
                const u32 key = l3c_ci(e, ::game::exe::fn::scriptArgs::toInteger, k, {});             // 965625 GetInteger
                res = l3c_ci(e, ::game::exe::fn::unitClass::byNumber, key, {}, 1);                  // 96562E VehicleClass_GetOrCreate (ecx, dl = 1)
                l3c_cv(e, ::game::exe::fn::lua::end, f, {});
                found = true;
                break;
            }
            l3c_cv(e, ::game::exe::fn::lua::end, f, {});                                 // 9656BE
        }
        l3c_cv(e, ::game::exe::fn::mission::nextPair, t, {k, v});                                 // 9656D1 IterateNext
    }
    l3c_cv(e, ::game::exe::fn::lua::end, v, {});
    l3c_cv(e, ::game::exe::fn::lua::end, k, {});
    l3c_cv(e, ::game::exe::fn::lua::end, t, {});
    e.local_release(mark);
    return found ? res : 0;
}

// ---------------------------------------------------------------- 00816E30 BSP_UnitInstance_ApplyEntityCommand (u)(msg) ret 4
// SEH frame not rebuilt (NavPoint allocation guard only). T = copy of the message target (msg+24h, 18h bytes).
template <class E> void l3c_apply_entity_command_816e30_body(E& e, u32 s, u32 msg, u32 t, u32 dflt, u32 m) {
    constexpr u32 kResolve = ::game::exe::fn::crew::orderedTarget, kSetFire = ::game::exe::fn::weaponDirector::setFireTarget, kClear = ::game::exe::fn::planes::clearOrders;
    e.w16(t, e.r16(msg + 0x24));                                        // 816E8D
    e.w16(t + 2, e.r16(msg + 0x26));
    e.w32(t + 4, e.r32(msg + 0x28));
    e.w32(t + 8, e.r32(msg + 0x2C));
    e.w32(t + 0xC, e.r32(msg + 0x30));
    e.w32(t + 0x10, e.r32(msg + 0x34));
    e.w32(t + 0x14, e.r32(msg + 0x38));
    u32 cmd = l3c_ci(e, ::game::exe::fn::planes::orderOfMessage, msg, {});                             // 816E9C EntityOrderMessage_CommandFromOrdinal
    const u8 bl = e.r8(msg + 0x21);                                     // 816EA1
    auto resolve_kind2 = [&]() -> u32 {                                 // 816EB6..816ED0
        u32 o = l3c_ci(e, kResolve, t, {});
        if (o && !(l3c_ci(e, l3c_vfn(e, o, 0x5C), o, {2}) & 0xFF)) o = 0;
        return o;
    };
    if (cmd == ::game::exe::var::data::data_E08F60) {
        const u32 o = resolve_kind2();
        l3c_cv(e, ::game::exe::fn::entity::requestJoinFormation, s, {o});                                    // 816ED5 Entity_RequestJoinFormation
        l3c_cv(e, ::game::exe::fn::script::HudShipScreen45_TriggerUnitPing, e.r32(e.r32(::game::exe::var::view) + 0x78), {});         // 816EE2 HudShipScreen45_TriggerUnitPing
        return;
    }
    if (cmd == ::game::exe::var::data::data_E08FB0) {
        const u32 o = resolve_kind2();
        l3c_cv(e, ::game::exe::fn::unitLife::leaveGroup, s, {o});                                    // 816F27 UnitGroup_ReleaseMember
        return;
    }
    if (cmd == ::game::exe::var::data::data_E08FB8) { l3c_cv(e, ::game::exe::fn::unitGroup::snapshotMembers, s, {}); return; }        // 816F4B UnitGroup_SnapshotMembers
    bool issue = true;                                                  // true: 817330 path (cmd != 0 test)
    if (cmd == ::game::exe::var::script::setTurnsValue2 || cmd == ::game::exe::var::ai::patrol || cmd == ::game::exe::var::ai::followPath) {
    } else if (cmd == ::game::exe::var::ai::moveOrder) {
        if (e.r8(t) != 0) {                                             // 816F91
            const u32 r = l3c_ci(e, kResolve, t, {});
            if (l3c_ci(e, ::game::exe::fn::entity::pathOf, r, {})) cmd = ::game::exe::var::ai::followPath;             // 816FA7 Entity_PathInterfaceForKind
        }
    } else if (cmd == ::game::exe::var::ship::moveCommand) {
        if (!(l3c_ci(e, l3c_vfn(e, s, 0x5C), s, {0xC}) & 0xFF)) cmd = ::game::exe::var::attackMoveOrder;   // 816FCF
    } else if (cmd == ::game::exe::var::orders) {
        const u32 o = l3c_ci(e, kResolve, t, {});                       // 816FF1
        l3c_cv(e, kSetFire, e.r32(s + 0x738), {o, 1});                  // 816FFD WeaponDirector_SetFireTarget
        return;
    } else if (cmd == ::game::exe::var::planes::orderCancel) {
        e.w32(e.r32(s + 0x738) + 0x40, ::game::exe::floatBits(3.0f));                    // 817031 3.0
        const u32 tg = l3c_ci(e, l3c_vfn(e, e.r32(s + 0x738), 0x2C), e.r32(s + 0x738), {});   // 817041
        if (!tg && !bl) return;                                         // 817049
        const u32 tg2 = l3c_ci(e, l3c_vfn(e, e.r32(s + 0x738), 0x2C), e.r32(s + 0x738), {});  // 81705C
        bool flag = tg2 != 0;                                           // 81706A setne [arg slot]
        l3c_cv(e, kSetFire, e.r32(s + 0x738), {0, 1});                  // 817072
        if (tg) {
            if (l3c_ci(e, kResolve, e.r32(s + 0x738) + 0x18C, {}) == tg) {   // 817087
                l3c_cv(e, ::game::exe::fn::planes::raiseStage, e.r32(s + 0x738), {2});             // 817098 WeaponDirector_RaiseOverrideStage
                flag = true;
            }
        }
        const i32 n = (i32)l3c_ci(e, ::game::exe::fn::planes::countOrders, e.r32(s + 0x738), {});   // 8170AB WeaponDirector_FilledSlotCount
        if (n <= 0) return;
        const u32 i = (u32)(n - 1);
        const u32 kind = e.r32(e.r32(s + 0x738) + (i + 3) * 28);        // 8170CF
        if (kind && (l3c_ci(e, ::game::exe::fn::planes::isAttackOrder, kind, {}) & 0xFF)) {           // 8170D8 Entity_VKindIs1Or2
            const u32 r = l3c_ci(e, kResolve, e.r32(s + 0x738) + i * 28 + 0x58, {});   // 8170F4
            if (r == tg || (tg == 0 && bl != 0)) {                      // 8170F9 / 8170FD / 817101
                const u32 wd = e.r32(s + 0x738);
                if (i == 0) l3c_cv(e, kClear, wd, {});                  // 8171A3 WeaponDirector_SendClearCommands
                else l3c_cv(e, ::game::exe::fn::planes::clearOrder, wd, {i});                      // 817117 WeaponDirector_SendClearCommandSlot
                return;
            }
        }
        if (flag) return;                                               // 817131
        if (kind != ::game::exe::var::ai::followPath) return;                                   // 81713F
        const u32 po = l3c_ci(e, ::game::exe::fn::planes::pathOfSlot, e.r32(s + 0x738), {i});      // 817152 WeaponDirector_SlotPathObject
        if (po) {
            const u32 a = l3c_ci(e, l3c_vfn(e, po, 8), po, {});         // 817164
            const u32 b = l3c_ci(e, ::game::exe::fn::planes::countPoints, a, {});                   // 817168
            const u32 c = l3c_ci(e, l3c_vfn(e, po, 0x14), po, {});      // 817176
            if ((i32)(b - c) > 1) {                                     // 81717A
                l3c_cv(e, l3c_vfn(e, po, 0x1C), po, {});                // 817186
                return;
            }
        }
        l3c_cv(e, kClear, e.r32(s + 0x738), {});                        // 8171A3
        return;
    } else if (cmd == ::game::exe::var::ai::stopOrder) {
        l3c_cv(e, kSetFire, e.r32(s + 0x738), {0, 1});                  // 8171CF
        if (l3c_ci(e, ::game::exe::fn::unit::isFormationFollower, s, {}) & 0xFF) return;                  // 8171D6 Unit_IsFormationFollower
        l3c_cv(e, kClear, e.r32(s + 0x738), {});                        // 8171E9
        const u32 wd = e.r32(s + 0x738);
        if (l3c_ci(e, ::game::exe::fn::weaponDirector::allowsFireAndMove, wd, {}) & 0xFF) l3c_cv(e, ::game::exe::fn::weaponDirector::freeFire, wd, {});   // 8171F6 AllowsFireAndMove / FreeFire
        return;
    } else if (cmd == ::game::exe::var::attackMoveOrder || cmd == ::game::exe::var::data::orderRecords) {
        cmd = ::game::exe::var::attackMoveOrder;                                                 // 817238
        issue = false;
        if (e.r8(t) == 0) {                                             // 817233
            const u32 a = l3c_ci(e, ::game::exe::fn::other::BSP_Memory_AllocZeroed, 0x1E4, {});               // 817248 Memory_AllocZeroed (ecx = size)
            u32 np = 0;
            if (a) np = l3c_ci(e, ::game::exe::fn::navPoint::construct, a, {0});                    // 817264 NavPoint_Construct
            l3c_ident16(e, m);                                          // 81726B
            const u32 g = e.r32(l3c_kGame);
            l3c_cv(e, l3c_vfn(e, np, 0x98), np, {0, e.r32(g + 0x19CC), m});   // 8172FF
            const u32 v = l3c_ci(e, ::game::exe::fn::other::BSP_OptionalVector3_GetOrDefault, t, {dflt});               // 81730A OptionalVector3_GetOrDefault
            l3c_cv(e, ::game::exe::fn::other::BSP_Entity_SetWorldPositionDirect, np, {v});                               // 817312 Entity_SetWorldPositionDirect
            e.w32(np + 0x54, 2);                                        // 817322
            l3c_cv(e, ::game::exe::fn::scene::CommandTarget_FromEntityVoid, t, {np, 0});                            // 817329 CommandTarget_FromEntityVoid (np, 0.0f)
        }
    }
    if (issue && !cmd) return;                                          // 817330
    const u32 wd = e.r32(s + 0x738);                                    // 817336
    if (bl) l3c_cv(e, kClear, wd, {});                                  // 81733E
    else if (!(l3c_ci(e, l3c_vfn(e, wd, 0x34), wd, {cmd}) & 0xFF)) return;   // 81734B
    l3c_cv(e, ::game::exe::fn::planes::issueOrder, e.r32(s + 0x738), {cmd, t});                    // 81735D WeaponDirector_IssueCommand
}
template <class E> void l3c_apply_entity_command_816e30(E& e, u32 s, u32 msg) {
    const u32 mark = e.local_mark();
    const u32 t = e.local(0x18), dflt = e.local(0x10), m = e.local(0x40);
    l3c_apply_entity_command_816e30_body(e, s, msg, t, dflt, m);
    e.local_release(mark);
}

// ---------------------------------------------------------------- 0081ED40 BSP_UnitVehicleBase_Construct (u)(arg) ret 4 -> eax = u
// SEH frame not rebuilt (unwind only destroys the sub-objects already built when a child throws: the exe never throws
// here except std::bad_alloc). eh vector constructor iterator 0xBF7CD1 / vector_constructor_iterator 0x403560 stay
// in the exe.
template <class E> u32 l3c_vehicle_base_construct_81ed40(E& e, u32 s, u32 arg) {
    constexpr u32 kEhVecCtor = ::game::exe::fn::other::fn_BF7CD1, kCtor = ::game::exe::fn::weapons::function_43F620, kDtor = ::game::exe::fn::planes::releaseEffect;
    constexpr u32 kM1 = ::game::exe::floatBits(-1.0f), kOne = 0x3F800000u;
    auto z = [&](u32 off) { e.w32(s + off, 0); };
    auto b0 = [&](u32 off) { e.w8(s + off, 0); };
    auto f = [&](u32 off, u32 bits) { e.w32(s + off, bits); };
    l3c_cv(e, ::game::exe::fn::unitLife::constructBuilding, s, {arg, 0});                                   // 81ED6A UnitGameObject_Construct
    l3c_cv(e, ::game::exe::fn::ship::constructFort, s + 0x72C, {});                                 // 81ED7B UnitOwnedRefSlot_Construct
    f(0, ::game::exe::var::rdata::rdata_D09678); f(0x10, ::game::exe::var::rdata::rdata_D0965C); f(0x24, ::game::exe::var::rdata::rdata_D09654); f(0x170, ::game::exe::var::rdata::rdata_D09650); f(0x1E4, ::game::exe::var::rdata::rdata_D09648);
    f(0x310, ::game::exe::var::rdata::rdata_D09630); f(0x38C, ::game::exe::var::rdata::rdata_D0962C); f(0x72C, ::game::exe::var::rdata::rdata_D09628);
    b0(0x748);
    for (u32 o = 0x74C; o <= 0x764; o += 4) z(o);
    b0(0x768);
    f(0x76C, 0);
    for (u32 o = 0x77C; o <= 0x80C; o += 0x18) { z(o); b0(o + 4); f(o + 8, 0); }   // 81EE09..81EE8D
    l3c_cv(e, ::game::exe::fn::other::BSP_UnitOrderRing_Construct, s + 0x838, {});                                 // 81EE95 UnitOrderRing_Construct
    z(0x9A0); z(0x9A4); z(0x9A8); z(0x9BC);
    f(0x9B4, 0x40000000u); f(0x9AC, 0x40000000u);                       // 2.0
    f(0x9B8, 0xC0000000u); f(0x9B0, 0xC0000000u);                       // -2.0
    f(0x9D0, ::game::exe::floatBits(1e+01f));                                              // 10.0
    z(0x9E8); z(0x9EC); z(0x9F0); z(0x9F4);
    l3c_cv(e, kEhVecCtor, 0, {s + 0xA00, 4, 4, kCtor, kDtor});          // 81EF24
    z(0xA14); z(0xA18); z(0xA1C);
    l3c_cv(e, ::game::exe::fn::other::BSP_UnitSubObjectA20_Construct, s + 0xA20, {s});                                // 81EF47 UnitSubObjectA20_Construct
    b0(0xA74); b0(0xA84); b0(0xA94);
    for (u32 k = 0; k < 2; ++k) {                                       // 81EF70 (ebp 1, 0)
        const u32 d = s + 0xA98 + k * 0x54;
        l3c_cv(e, ::game::exe::fn::shared::vector_constructor_iterator, 0, {d + 8, 0x1C, 2, ::game::exe::fn::mixed::construct_unit_record_inner_element});             // 81EF7D vector_constructor_iterator
        e.w32(d, 0); e.w32(d + 4, kM1);
        e.w32(d + 0x50, 0); e.w32(d + 0x48, 0); e.w32(d + 0x44, 0); e.w32(d + 0x40, 0);
        e.w8(d + 0x4C, 0);
    }
    z(0xB40);
    l3c_cv(e, kEhVecCtor, 0, {s + 0xB44, 4, 4, kCtor, kDtor});          // 81EFCE
    l3c_cv(e, kEhVecCtor, 0, {s + 0xB54, 4, 5, kCtor, kDtor});          // 81EFED
    for (u32 o = 0xBA4; o <= 0xBC0; o += 4) z(o);
    f(0xBCC, kM1);
    l3c_cv(e, ::game::exe::fn::ships::UnitPoseHistoryRing_Construct, s + 0xBD0, {});                                 // 81F03D UnitPoseHistoryRing_Construct
    f(0xFD0, 0); f(0xFC4, 0); f(0xFE8, 0); f(0xFDC, 0);
    f(0xFF4, kM1);
    e.w32(s + 0xFF8, s);
    e.w8(s + 0xFBC, 1);
    f(0xFC8, ::game::exe::floatBits(-0.5f));                                              // -0.5
    f(0xFCC, kOne); f(0xFD4, kOne);
    f(0xFD8, 0x40000000u);                                              // 2.0
    f(0xFE0, kM1);
    f(0xFE4, kOne);
    f(0xFEC, 0x3FC00000u);                                              // 1.5
    f(0xFF0, ::game::exe::floatBits(3.0f));                                              // 3.0
    z(0xFFC); z(0x1000); z(0x1004);
    b0(0x100A);
    f(0x10A0, ::game::exe::var::rdata::rdata_D09624);
    f(0x10A4, kOne);
    z(0x10AC); z(0x10B0); z(0x10B4);
    z(0x10BC); z(0x10C0); z(0x10C4); z(0x10C8); z(0x10CC);
    f(0x10D0, ::game::exe::floatBits(6e+01f));                                             // 60.0
    l3c_cv(e, ::game::exe::fn::other::BSP_UnitLeakManager_Construct, s + 0x10D4, {});                                // 81F15F UnitLeakManager_Construct
    z(0x1118); z(0x111C); z(0x1120);
    f(0x1128, kM1);
    z(0x117C); z(0x1180); z(0x1184);
    e.w32(s + 0x324, 1);
    e.w8(s + 0x109C, e.r8(::game::exe::var::data::data_F87151));                                   // 81F1A2 round-robin byte
    const u8 nx = (u8)(e.r8(::game::exe::var::data::data_F87151) + 1);
    e.w8(::game::exe::var::data::data_F87151, nx);
    if (!((int8_t)nx < 12)) e.w8(::game::exe::var::data::data_F87151, 0);                          // 81F1B5 cmp al, 0Ch; jl
    f(0x830, kOne); f(0x834, kOne);
    e.w32(s + 0xAE8, s);
    e.w32(s + 0xB3C, s);
    f(0xA10, 0);
    z(0x1170);
    u32 p = l3c_ci(e, ::game::exe::fn::crt::newMemory, 0, {0x2C});                             // 81F200 operator new(2Ch)
    if (p) {
        e.w32(p, ::game::exe::floatBits(1e+01f));                                          // 10
        e.w32(p + 4, ::game::exe::floatBits(4.0f));                                      // 4
        e.w32(p + 8, ::game::exe::floatBits(3.0f));                                      // 3
        e.w32(p + 0x14, ::game::exe::floatBits(0.25f));                                   // 0.25
        e.w32(p + 0x18, 0x3F860A92u);                                   // 1.04719758 (pi/3)
        e.w32(p + 0xC, ::game::exe::floatBits(1e+03f));                                    // 1000
        e.w32(p + 0x10, kOne);
        e.w32(p + 0x1C, kM1); e.w32(p + 0x24, kM1); e.w32(p + 0x28, kM1);
        e.w8(p + 0x21, 1);
    }
    e.w32(s + 0x73C, p);
    z(0x112C);
    b0(0x1008); b0(0x1009); b0(0x824);
    e.w32(s + 0xC4, 6);
    f(0x1124, 0); f(0xBC8, 0);
    f(0x1150, kOne); f(0x1154, 0); f(0x100C, 0);
    f(0x9F8, kOne); f(0x9FC, kOne);
    f(0x1030, 0); f(0x102C, 0); f(0x1034, 0); f(0x1038, 0);
    for (u32 o = 0x764; o <= 0x80C; o += 0x18) e.w32(s + o, s);         // 81F30C..81F336
    b0(0x1174);
    return s;
}

// ---------------------------------------------------------------- 0081F3A0 BSP_UnitVehicleBase_Destruct (u)
// SEH frame not rebuilt. Members destroyed in reverse order; children (sub-object destructors, eh vector destructor
// iterator 0xBF7C6E, free, critical sections) stay in the exe.
template <class E> void l3c_vehicle_base_destruct_81f3a0(E& e, u32 s) {
    constexpr u32 kFree2 = ::game::exe::fn::crt::free, kEhVecDtor = ::game::exe::fn::other::fn_BF7C6E, kDtor = ::game::exe::fn::planes::releaseEffect;
    e.w32(s, ::game::exe::var::rdata::rdata_D09678); e.w32(s + 0x10, ::game::exe::var::rdata::rdata_D0965C); e.w32(s + 0x24, ::game::exe::var::rdata::rdata_D09654); e.w32(s + 0x170, ::game::exe::var::rdata::rdata_D09650);
    e.w32(s + 0x1E4, ::game::exe::var::rdata::rdata_D09648); e.w32(s + 0x310, ::game::exe::var::rdata::rdata_D09630); e.w32(s + 0x38C, ::game::exe::var::rdata::rdata_D0962C); e.w32(s + 0x72C, ::game::exe::var::rdata::rdata_D09628);
    for (u32 i = 0; i < e.r32(s + 0x75C); ++i) {                        // 81F412 / 81F47A
        const u32 a = e.r32(s + 0x758);
        if (!e.r32(a + i * 4)) continue;
        const u32 fx = e.r32(a + i * 4);
        l3c_cv(e, ::game::exe::fn::pointEffect::stopAllParts, fx, {});                                    // 81F43A PointEffect_StopChildren
        e.w8(fx + 9, 1);
        const u32 a2 = e.r32(s + 0x758);
        const u32 q = e.r32(a2 + i * 4);
        if (q) {
            l3c_release(e, q);                                          // 81F454
            e.w32(a2 + i * 4, 0);
        }
        e.w32(a2 + i * 4, 0);
    }
    l3c_cv(e, ::game::exe::fn::other::BSP_MotionProxyReleaseBody, e.r32(s + 0x1018), {});                         // 81F488 MotionProxyReleaseBody
    if (const u32 c = e.r32(s + 0x1018)) {
        l3c_cv(e, ::game::exe::fn::ships::UnitController_Destruct, c, {});                                     // 81F499 UnitController_Destruct
        l3c_cv(e, l3c_kFree, 0, {c});
    }
    if (const u32 p = e.r32(s + 0x73C)) { l3c_cv(e, l3c_kFree, 0, {p}); e.w32(s + 0x73C, 0); }   // 81F4A7
    if (const u32 o = e.r32(s + 0x740)) { l3c_cv(e, l3c_vfn(e, o, 0x10), o, {}); e.w32(s + 0x740, 0); }   // 81F4C0
    if (const u32 p = e.r32(s + 0x117C)) l3c_cv(e, l3c_kFree, 0, {p});  // 81F4D7
    e.w32(s + 0x117C, 0); e.w32(s + 0x1180, 0); e.w32(s + 0x1184, 0);
    if (const u32 c = e.r32(s + 0x1118)) {                              // 81F502
        l3c_cv(e, ::game::exe::fn::other::BSP_RefPtrRange_Release, c, {s + 0x1114, s}, e.r32(s + 0x111C));     // 81F517 RefPtrRange_Release
        l3c_cv(e, l3c_kFree, 0, {e.r32(s + 0x1118)});
    }
    e.w32(s + 0x1118, 0); e.w32(s + 0x111C, 0); e.w32(s + 0x1120, 0);
    l3c_cv(e, ::game::exe::fn::other::BSP_UnitSubObject10D4_Destruct, s + 0x10D4, {});                                // 81F53C UnitSubObject10D4_Destruct
    l3c_cv(e, ::game::exe::fn::other::BSP_UnitSubObject10A0_Destruct, s + 0x10A0, {});                                // 81F54C UnitSubObject10A0_Destruct
    l3c_cv(e, ::game::exe::fn::other::BSP_LiveEffectReferences_Resize, s + 0xFFC, {0});                                // 81F55F LiveEffectReferences_Resize
    l3c_cv(e, kFree2, 0, {e.r32(s + 0xFFC)});
    e.w32(s + 0xBD0, ::game::exe::var::rdata::rdata_D09480);                                         // 81F56C
    if (const u32 cs = e.r32(s + 0xBD4)) {
        if ((i32)e.r32(cs + 0x18) > 0) {                                // 81F583
            const u32 leave = e.r32(::game::exe::var::imports::leaveCriticalSection);
            do {
                e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
                l3c_cv(e, leave, 0, {cs});                              // 81F595 LeaveCriticalSection
            } while ((i32)e.r32(cs + 0x18) > 0);
        }
        l3c_cv(e, e.r32(::game::exe::var::imports::deleteCriticalSection), 0, {cs});                            // 81F59D DeleteCriticalSection
        l3c_cv(e, l3c_kFree, 0, {cs});
        e.w32(s + 0xBD4, 0);
    }
    const u32 dec = e.r32(l3c_kIatDec);                                 // 81F5BA (cached in ebx)
    auto rel = [&](u32 off) {
        const u32 p = e.r32(s + off);
        if (!p) return;
        if (!l3c_ci(e, dec, 0, {p + 4})) l3c_cv(e, l3c_vfn(e, p, 0), p, {});
        e.w32(s + off, 0);
    };
    for (u32 off = 0xBC0; off >= 0xBA4; off -= 4) rel(off);             // 81F5B2..81F6F0
    l3c_cv(e, kEhVecDtor, 0, {s + 0xB54, 4, 5, kDtor});                 // 81F705
    l3c_cv(e, kEhVecDtor, 0, {s + 0xB44, 4, 4, kDtor});                 // 81F71F
    l3c_cv(e, ::game::exe::fn::ai::BSP_RepairTask_Destruct, s + 0xA20, {});                                 // 81F72F RepairTask_Destruct
    l3c_cv(e, ::game::exe::fn::other::BSP_LiveEffectReferences_Resize, s + 0xA14, {0});                                // 81F742
    l3c_cv(e, kFree2, 0, {e.r32(s + 0xA14)});
    l3c_cv(e, kEhVecDtor, 0, {s + 0xA00, 4, 4, kDtor});                 // 81F767
    rel(0x9F4); rel(0x9F0); rel(0x9EC); rel(0x9E8);                     // 81F76C..81F802
    if (e.r32(s + 0x758)) {                                             // 81F808
        for (u32 i = 0; i < e.r32(s + 0x75C); ++i) {
            const u32 slot = e.r32(s + 0x758) + i * 4;
            const u32 q = e.r32(slot);
            if (!q) continue;
            l3c_release(e, q);                                          // 81F834 (IAT read each time)
            e.w32(slot, 0);
        }
        l3c_cv(e, kFree2, 0, {e.r32(s + 0x758)});                       // 81F85F
    }
    if (const u32 p = e.r32(s + 0x74C)) l3c_cv(e, kFree2, 0, {p});      // 81F869
    l3c_cv(e, ::game::exe::fn::ship::destructFort, s + 0x72C, {});                                 // 81F887 UnitOwnedRefSlot_Reset
    l3c_cv(e, ::game::exe::fn::unitGameObject::destruct, s, {});                                         // 81F896 UnitGameObject_Destruct
}

// ---------------------------------------------------------------- 00824B60 BSP_UnitInstance_OnWrecked (u)
// SEH frame not rebuilt. Fire effects (1..2, [cls+55Ch]) at random points along the hull (+74Ch Vec3 list, +758h
// effect refs, grown cap*2+2 like the exe), stop the wake effects in replay mode 4, wreck physics (inertia x2,
// damping 2.5 / 0.5), sink timer, 5 random debris offsets (+B68h..), breakup entries, Unit_OnDestroyed.
template <class R> inline R l3c_mul_m64(float x, double c) { return (R)((double)x * c); }   // fmul qword (exact in double)
template <class R, class E> void l3c_unit_on_wrecked_824b60(E& e, u32 s) {
    constexpr u32 kRandom = ::game::exe::fn::random::between, kNew = ::game::exe::fn::memory::takeBytes, kFree2 = ::game::exe::fn::crt::free;
    const u32 cls = e.r32(s + 0x538);
    if (e.r32(cls + 0x55C) && e.r32(e.r32(l3c_kGame) + 0x19FC)) {       // 824B86 / 824BA6
        const float a = st<R>(l3c_mul_m64<R>(e.rf(cls + 0xA0), 0.20000000000000001));   // 824BB9
        const float b = st<R>(l3c_mul_m64<R>(e.rf(cls + 0xA8), 0.59999999999999998));   // 824BC9
        float c = st<R>((R)a / (R)10.0);                                // 824BD7
        if (1.0f > c) c = 1.0f;                                         // 824BE7 fcompi; jbe
        else if (c > 2.0f) c = 2.0f;                                    // 82529D comiss; jbe
        u32 n = 0;                                                      // 824C19 fistp qword (chop), low dword
        if (c == c) n = (u32)(int64_t)c;
        const u32 ab = bitsf(a);
        const u32 nega = is_nan_bits(ab) ? (ab | 0x00400000u) : (ab ^ 0x80000000u);   // 824C35 subss -0.0 - a
        const u32 mark = e.local_mark();
        const u32 hold = e.local(4), m = e.local(0x40);
        for (; n; --n) {                                                // 824C45 .. 824F33
            const float r = (float)call_d(e, kRandom, 1, {nega, x87copy(ab)});   // 824C5C; fstp [esp+30h]
            if (e.r32(s + 0x750) == e.r32(s + 0x754)) {                 // 824C6B grow the point list
                const u32 cap = e.r32(s + 0x754) * 2 + 2;
                e.w32(s + 0x754, cap);
                const u32 p = l3c_ci(e, kNew, 0, {cap * 12});           // 824C85
                for (u32 i = 0; i < e.r32(s + 0x750); ++i) {
                    if (p + i * 12 == 0) continue;
                    const u32 src = e.r32(s + 0x74C) + i * 12;
                    e.w32(p + i * 12, x87copy(e.r32(src)));             // 824CA7 fld / fstp
                    e.w32(p + i * 12 + 4, x87copy(e.r32(src + 4)));
                    e.w32(p + i * 12 + 8, x87copy(e.r32(src + 8)));
                }
                if (const u32 old = e.r32(s + 0x74C)) l3c_cv(e, kFree2, 0, {old});
                e.w32(s + 0x74C, p);
            }
            const u32 pt = e.r32(s + 0x74C) + e.r32(s + 0x750) * 12;    // 824CFC
            if (pt) {
                e.w32(pt, 0);
                e.w32(pt + 4, bitsf(b));
                e.w32(pt + 8, bitsf(r));
            }
            e.w32(s + 0x750, e.r32(s + 0x750) + 1);                     // 824D17
            const u32 par = e.r32(s + 0x4A4);
            l3c_ident16(e, m);                                          // 824D38..824DB5
            e.w32(m + 0x34, bitsf(b));
            e.w32(m + 0x38, bitsf(r));
            const u32 tmpl = e.r32(cls + 0x55C);
            if (tmpl) l3c_addref(e, tmpl);                              // 824DD8
            const u32 hp = l3c_ci(e, ::game::exe::fn::effect::startOnNode, hold, {tmpl, m, 1, 0, 0}, par);   // 824DE4 CreateWithParentMatrix
            if (e.r32(s + 0x75C) == e.r32(s + 0x760)) {                 // 824DF3 grow the effect list
                const u32 cap = e.r32(s + 0x760) * 2 + 2;
                e.w32(s + 0x760, cap);
                const u32 p = l3c_ci(e, kNew, 0, {cap * 4});            // 824E19
                for (u32 i = 0; i < e.r32(s + 0x75C); ++i) {
                    const u32 d = p + i * 4;
                    if (d) {
                        e.w32(d, 0);
                        const u32 v = e.r32(e.r32(s + 0x758) + i * 4);
                        if (v) { e.w32(d, v); l3c_addref(e, v); }       // 824E50
                    }
                    const u32 sp = e.r32(s + 0x758) + i * 4;            // 824E56
                    const u32 o = e.r32(sp);
                    if (o) { l3c_release(e, o); e.w32(sp, 0); }         // 824E76
                }
                if (const u32 old = e.r32(s + 0x758)) l3c_cv(e, kFree2, 0, {old});
                e.w32(s + 0x758, p);
            }
            const u32 sp = e.r32(s + 0x758) + e.r32(s + 0x75C) * 4;     // 824ECE
            if (sp) {
                e.w32(sp, 0);
                const u32 v = e.r32(hp);
                if (v) { e.w32(sp, v); l3c_addref(e, v); }              // 824EEB
            }
            e.w32(s + 0x75C, e.r32(s + 0x75C) + 1);                     // 824EFA
            if (const u32 h = e.r32(hold)) { l3c_release(e, h); e.w32(hold, 0); }   // 824F00
        }
        e.local_release(mark);
    }
    const u32 g = e.r32(l3c_kGame);                                     // 824F39
    if (e.r32(g + 0x38) && e.r32(e.r32(g + 0x38) + 0x60) == 4) {
        for (u32 off : {0x9ECu, 0x9F0u, 0x9F4u}) {
            const u32 fx = e.r32(s + off);
            if (!fx) continue;
            const u32 mgr = l3c_ci(e, ::game::exe::fn::effects::allEffects, 0, {});                 // EffectManager_GetSingleton
            l3c_cv(e, ::game::exe::fn::other::BSP_LiveEffectManager_StopMatchingEffects, mgr, {fx});                             // LiveEffectManager_StopMatchingEffects
            l3c_cv(e, ::game::exe::fn::other::BSP_EffectReference_AdoptWithoutRetain, s + off, {0});                          // EffectReference_AdoptWithoutRetain
        }
    }
    l3c_cv(e, ::game::exe::fn::effects::LeakManager_ResetForWreck, s + 0x10D4, {});                                // 824FEB LeakManager_ResetForWreck
    {
        const u32 mark = e.local_mark();
        const u32 tmp = e.local(0x10), in = e.local(0x10);
        const u32 v = l3c_ci(e, ::game::exe::fn::effects::function_C37F10, e.r32(e.r32(s + 0x1018) + 0x2C), {tmp});   // 825001 inverse inertia
        const float y2 = st<R>(ld<R>(e, v + 4) * (R)2.0);               // 825015
        const float z2 = st<R>(ld<R>(e, v + 8) * (R)2.0);               // 825025
        const float x2 = st<R>((R)2.0 * ld<R>(e, v));                   // 82502B
        e.wf(in, x2); e.wf(in + 4, y2); e.wf(in + 8, z2);
        l3c_cv(e, ::game::exe::fn::other::Dyn_Body_SetInertia, e.r32(e.r32(s + 0x1018) + 0x2C), {in});     // 825044 Dyn_Body_SetInertia
        e.local_release(mark);
    }
    l3c_cv(e, ::game::exe::fn::other::Dyn_Body_SetAngularDamping, e.r32(e.r32(s + 0x1018) + 0x2C), {::game::exe::floatBits(2.5f)});   // 82505C SetAngularDamping 2.5
    l3c_cv(e, ::game::exe::fn::other::Dyn_Body_SetLinearDamping, e.r32(e.r32(s + 0x1018) + 0x2C), {0x3F000000u});   // 825074 SetLinearDamping 0.5
    e.w32(s + 0x828, 0);
    e.w32(s + 0x82C, 0);
    l3c_cv(e, ::game::exe::fn::ships::BSP_ShipUnit_StopWreckEffects, s, {});                                         // 82508E ShipUnit_StopWreckEffects
    if (e.r32(s + 0x70) == 1) {                                         // 825093
        const u32 gs = l3c_ci(e, ::game::exe::fn::settings::get, 0, {});                      // GameSettings_GetSingleton
        const double t = call_d(e, kRandom, 1, {x87copy(e.r32(gs + 0x64C)), x87copy(e.r32(gs + 0x650))});
        e.wf(s + 0xBC8, (float)t);                                      // 8250C8
        if (e.r32(e.r32(s + 0x538) + 0x6A8)) {                          // 8250CE
            for (u32 k = 0; k < 5; ++k) {
                const u32 d = s + 0xB70 + k * 12;
                e.w32(d - 8, 0); e.w32(d - 4, 0); e.w32(d, 0);
                u32 c2 = e.r32(s + 0x538);
                float hi = st<R>(ld<R>(e, c2 + 0xA0) / (R)2.5);         // 825116
                float lo = st<R>(-ld<R>(e, c2 + 0xA0) / (R)2.5);        // 825131 fchs; fdivrp
                R r = (R)call_d(e, kRandom, 1, {bitsf(lo), bitsf(hi)});
                e.wf(d, st<R>(r + ld<R>(e, d)));                        // 825143
                c2 = e.r32(s + 0x538);
                hi = st<R>(ld<R>(e, c2 + 0xA4) / (R)2.5);               // 825161
                lo = st<R>(-ld<R>(e, c2 + 0xA4) / (R)2.5);              // 825179
                r = (R)call_d(e, kRandom, 1, {bitsf(lo), bitsf(hi)});
                e.wf(d - 8, st<R>(r + ld<R>(e, d - 8)));                // 82518B
                c2 = e.r32(s + 0x538);
                hi = st<R>(ld<R>(e, c2 + 0xA8) / (R)3.0);               // 8251A5
                r = (R)call_d(e, kRandom, 1, {0u, bitsf(hi)});          // 8251B7 fldz
                e.wf(d - 4, st<R>(r + ld<R>(e, d - 4)));                // 8251C1
            }
        }
    }
    {
        const u32 c3 = e.r32(s + 0x538);                                // 8251D3
        bool breakup = false;
        const u32 a = e.r32(c3 + 0x6E0);
        if (a && (i32)(e.r32(c3 + 0x6E4) - a) / 80 != 0) breakup = true;   // 8251EB
        if (!breakup) {
            const u32 b = e.r32(c3 + 0x700);
            if (b && (i32)(e.r32(c3 + 0x704) - b) / 28 != 0) breakup = true;   // 825210
        }
        if (breakup) {
            const u32 g2 = e.r32(l3c_kGame);
            if (e.r32(g2 + 0x21D0)) l3c_cv(e, ::game::exe::fn::hullBody::forgetPieces, e.r32(g2 + 0x21D0), {s});   // 82523A
        }
    }
    e.w32(s + (e.r32(s + 0x97C) << 5) + 0x838, 0);                      // 82524B
    if (const u32 o = e.r32(s + 0x740)) {                               // 825254
        l3c_cv(e, l3c_vfn(e, o, 0x10), o, {});
        e.w32(s + 0x740, 0);
    }
    l3c_cv(e, ::game::exe::fn::planes::unitLost, s, {});                                         // 825271 Unit_OnDestroyed
}

// ---------------------------------------------------------------- 00964790 BSP_VehicleClass_GetOrCreate (__fastcall idx, dl create flag) -> eax
// SEH frame not rebuilt. Cache Registry+4 [slot = Registry[idx+4]]; else read VehicleClasses[slot] from Lua, build the
// class for its "type" (22 kinds, string compare / alloc / constructors in the exe), name, party, file block, Load
// (vt8), register, post-load. Strings / Lua / allocation stay in the exe (only their calls are ported).
struct l3c_VClassKind { u32 name; u32 size; u32 ctor; };
template <class E> u32 l3c_sized_return(E& e, u32 str) {               // SizedStoragePool ReturnBlock of a NativeString
    const u32 ptr = e.r32(str + 4);
    if (ptr) {
        const u32 pool = l3c_ci(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {});
        l3c_cv(e, ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {ptr, e.r32(str) + 1, 1});
    }
    return ptr;
}
template <class E> u32 l3c_vclass_get_or_create_964790(E& e, u32 idx, u32 edx) {
    constexpr u32 kReg = ::game::exe::fn::mission::unitClasses, kResize = ::game::exe::fn::vehicleClassRegistry::resizeCache, kAssign = ::game::exe::fn::other::BSP_NativeString_Assign, kGetByName = ::game::exe::fn::lua::byName, kDtor = ::game::exe::fn::lua::end;
    constexpr u32 kIntOr = ::game::exe::fn::luaReference::getIntegerOrDefault, kEq = ::game::exe::fn::nativeString::equalsCStringInsensitive, kAlloc = ::game::exe::fn::other::BSP_Memory_AllocZeroed, kSelf = ::game::exe::fn::unitClass::byNumber;
    const u8 dl = (u8)edx;
    if (idx >= 0x800) {                                                     // memreview: the list has 2048 places; the number comes from scripts and class rows
        x32::glog("unit class %d: there is no such number", (i32)idx);
        return 0;
    }
    const u32 slot2c = e.r32(l3c_ci(e, kReg, 0, {}) + idx * 4 + 0x10);  // 9647C0
    const u32 slot = e.r32(l3c_ci(e, kReg, 0, {}) + idx * 4 + 0x10);    // 9647CD
    {
        const u32 r = l3c_ci(e, kReg, 0, {});                           // 9647D5
        if ((i32)slot >= (i32)e.r32(r + 8)) l3c_cv(e, kResize, r + 4, {slot + 1});
        if (e.r32(e.r32(r + 4) + slot * 4)) goto cached;                // 9647F6
    }
    {
        const u32 mark = e.local_mark();
        const u32 sA = e.local(8), sT = e.local(8), sP = e.local(8), sB = e.local(8);
        const u32 l38 = e.local(0x14), l54 = e.local(0x14), l68 = e.local(0x14), l7c = e.local(0x14);
        const u32 l90 = e.local(0x14), la4 = e.local(0x14);
        const u32 gl = l3c_ci(e, ::game::exe::fn::lua::globals, e.r32(l3c_kGame) + 0x1A0C, {l90});   // 96481C LuaStateOwner_GetGlobals
        l3c_cv(e, kGetByName, gl, {l54, ::game::exe::var::text::VehicleClass});                     // 964836
        l3c_cv(e, kDtor, l90, {});
        l3c_cv(e, ::game::exe::fn::lua::byIndex, l54, {l38, slot});                          // 964859 LuaObject_GetByIndex
        {
            const u32 o = l3c_ci(e, kGetByName, l38, {la4, ::game::exe::var::planes::nameType});  // 964877
            const u32 str = l3c_ci(e, ::game::exe::fn::lua::text, o, {});                 // GetString
            l3c_cv(e, kAssign, sT, {str});                              // 964890
            l3c_cv(e, kDtor, la4, {});
        }
        {
            const u32 o = l3c_ci(e, kGetByName, l38, {l68, ::game::exe::var::text::LandingShip});  // 9648B7
            const u32 base = l3c_ci(e, kIntOr, o, {0});                 // 9648C7 GetIntegerOrDefault
            l3c_cv(e, kDtor, l68, {});
            if (base) l3c_ci(e, kSelf, base, {}, 1);                    // 9648E7 GetOrCreate(base, dl 1)
        }
        l3c_cv(e, kAssign, sA, {::game::exe::var::text::ID});                             // 9648F5
        l3c_cv(e, ::game::exe::fn::scriptArgs::setField, l38, {sA, slot});                           // 96490C SetNativeStringInteger
        l3c_sized_return(e, sA);                                        // 964911
        l3c_cv(e, kAssign, sA, {::game::exe::var::text::Got});                             // 964941
        l3c_cv(e, ::game::exe::fn::lua::setBool, l38, {sA, 1});                              // 964959 SetBoolean
        l3c_sized_return(e, sA);                                        // 96495E
        static constexpr l3c_VClassKind kinds[] = {
            {::game::exe::var::text::LandingShip, 0x81C, ::game::exe::fn::ships::VehicleClass_ConstructLandingShip}, {::game::exe::var::text::Cargo, 0x80C, ::game::exe::fn::ships::VehicleClass_ConstructCargo}, {::game::exe::var::text::BattleShip, 0x80C, ::game::exe::fn::ships::VehicleClass_ConstructBattleShip},
            {::game::exe::var::text::Submarine, 0x840, ::game::exe::fn::ships::BSP_VehicleClass_ConstructSubmarine}, {::game::exe::var::text::TorpedoBoat, 0x814, ::game::exe::fn::weapons::BSP_VehicleClass_ConstructTorpedoBoat}, {::game::exe::var::text::MotherShip, 0x870, ::game::exe::fn::ships::BSP_VehicleClass_ConstructMotherShip},
            {::game::exe::var::text::ReconPlane, 0x60C, ::game::exe::fn::planes::BSP_VehicleClass_ConstructReconPlane}, {::game::exe::var::text::SmallReconPlane, 0x60C, ::game::exe::fn::planes::VehicleClass_ConstructSmallReconPlane}, {::game::exe::var::text::LargeReconPlane, 0x60C, ::game::exe::fn::planes::VehicleClass_ConstructLargeReconPlane},
            {::game::exe::var::text::Fighter, 0x60C, ::game::exe::fn::other::BSP_VehicleClass_ConstructFighter}, {::game::exe::var::text::DiveBomber, 0x60C, ::game::exe::fn::weapons::BSP_VehicleClass_ConstructDiveBomber}, {::game::exe::var::text::TorpedoBomber, 0x60C, ::game::exe::fn::weapons::BSP_VehicleClass_ConstructTorpedoBomber},
            {::game::exe::var::text::Kamikaze, 0x60C, ::game::exe::fn::other::BSP_VehicleClass_ConstructKamikaze}, {::game::exe::var::text::LevelBomber, 0x60C, ::game::exe::fn::weapons::BSP_VehicleClass_ConstructLevelBomber}, {::game::exe::var::text::AirField, 0x140, ::game::exe::fn::planes::BSP_VehicleClass_ConstructAirField},
            {::game::exe::var::text::Shipyard, 0x138, ::game::exe::fn::ships::BSP_VehicleClass_ConstructShipyard}, {::game::exe::var::text::LandVehicle, 0x150, ::game::exe::fn::other::BSP_VehicleClass_ConstructLandVehicle}, {::game::exe::var::text::LandFort, 0x180, ::game::exe::fn::other::BSP_VehicleClass_ConstructLandFort},
            {::game::exe::var::text::CommandBuilding, 0x1AC, ::game::exe::fn::other::BSP_VehicleClass_ConstructCommandBuilding}, {::game::exe::var::text::DummyTargetVehicle, 0x144, ::game::exe::fn::ai::BSP_VehicleClass_ConstructDummyTarget}};
        u32 cls = 0;
        bool found = false;
        if (l3c_ci(e, kEq, sT, {::game::exe::var::text::Destroyer}) & 0xFF) {                    // 96498E ship class kind 1
            const u32 p = l3c_ci(e, ::game::exe::fn::memory::takeBytes, 0, {0x808});
            l3c_cv(e, ::game::exe::fn::other::memset, 0, {p, 0, 0x808});                      // memset
            e.w32(sA, p);                                               // [esp+14h]
            if (p) {
                l3c_cv(e, ::game::exe::fn::shipClass::construct, p, {});                             // ShipClass_ConstructBase
                e.w32(p, ::game::exe::var::rdata::rdata_D1ACF8);
                e.w32(p + 0x6C, ::game::exe::var::rdata::rdata_D1ACF4);
            }
            cls = p;
            found = true;
        } else if (l3c_ci(e, kEq, sT, {::game::exe::var::text::Cruiser}) & 0xFF) {             // 9649EB ship class kind 2
            const u32 p = l3c_ci(e, ::game::exe::fn::memory::takeBytes, 0, {0x80C});
            l3c_cv(e, ::game::exe::fn::other::memset, 0, {p, 0, 0x80C});
            e.w32(sA, p);
            if (p) {
                l3c_cv(e, ::game::exe::fn::shipClass::construct, p, {});
                e.w32(p, ::game::exe::var::rdata::rdata_D1AD38);
                e.w32(p + 0x6C, ::game::exe::var::rdata::rdata_D1AD34);
            }
            cls = p;
            found = true;
        } else {
            for (u32 k = 0; k < sizeof(kinds) / sizeof(kinds[0]); ++k) {
                if (!(l3c_ci(e, kEq, sT, {kinds[k].name}) & 0xFF)) continue;
                u32 p;
                if (k == 0) {                                           // 964A4F LandingShip: new + memset
                    p = l3c_ci(e, ::game::exe::fn::memory::takeBytes, 0, {kinds[k].size});
                    l3c_cv(e, ::game::exe::fn::other::memset, 0, {p, 0, kinds[k].size});
                } else {
                    p = l3c_ci(e, kAlloc, kinds[k].size, {});           // Memory_AllocZeroed (ecx = size)
                }
                e.w32(sA, p);
                cls = p ? l3c_ci(e, kinds[k].ctor, p, {}) : 0;          // esi = ctor result
                found = true;
                break;
            }
        }
        if (!found) {                                                   // 96525B
            const char* const type = reinterpret_cast<const char*>(uintptr_t(e.r32(sT + 4)));
            x32::glog("unit class %u: VehicleClass has no such row or its Type \"%s\" is no kind of unit; nothing of it can be made", slot, e.r32(sT) ? type : "");
            l3c_cv(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, sT, {});                                // NativeString_DestroyStorage
            l3c_cv(e, kDtor, l38, {});
            l3c_cv(e, kDtor, l54, {});
            e.local_release(mark);
            return 0;
        }
        if (dl) {                                                       // 964EEC
            const u32 o = l3c_ci(e, kGetByName, l38, {l68, ::game::exe::var::planes::nameRace});
            const u32 v = l3c_ci(e, kIntOr, o, {0});
            l3c_cv(e, kDtor, l68, {});
            l3c_cv(e, ::game::exe::fn::mission::needUnitClass, slot, {}, (v == 1 || v == 4) ? 1u : 0u); // VehicleClass_MarkPartyRequired
        }
        {
            const u32 len = e.r32(sT);                                  // 964F4F
            const u32 nm = cls + 0x74;
            e.w32(cls + 0x70, slot);
            if (nm != sT) {
                l3c_cv(e, ::game::exe::fn::other::BSP_NativeString_Resize, nm, {len, 1});                      // NativeString_Resize
                if (len) l3c_cv(e, ::game::exe::fn::other::memcpy, 0, {e.r32(nm + 4), e.r32(sT + 4), e.r32(nm)});   // memcpy
            }
        }
        l3c_cv(e, kGetByName, l38, {l7c, ::game::exe::var::text::NumEngines});                    // 964F94
        if (l3c_ci(e, ::game::exe::fn::planes::luaIsNil, l7c, {}) & 0xFF) e.w32(cls + 0x7C, 0);  // IsNil
        else e.w32(cls + 0x7C, l3c_ci(e, ::game::exe::fn::scriptArgs::toInteger, l7c, {}));           // GetInteger
        e.w32(sA, 0);                                                   // 964FC8 file block = 0
        l3c_cv(e, kAssign, sP, {::game::exe::var::text::Class_D1A95C});
        if (l3c_ci(e, l3c_vfn(e, cls, 0x18), cls, {0xF}) & 0xFF) {      // 964FE2
            const u32 en = l3c_ci(e, ::game::exe::fn::other::BSP_VehicleClass_IsEnemyOfLocalParty, e.r32(cls + 0x70), {}) & 0xFF;   // IsEnemyOfLocalParty
            l3c_cv(e, kAssign, sB, {en ? ::game::exe::var::text::enemy_D1A954 : ::game::exe::var::text::own});
            const u32 n = e.r32(sB), src = e.r32(sB + 4);
            if (n) {
                const u32 old = e.r32(sP);
                l3c_cv(e, ::game::exe::fn::other::BSP_NativeString_Resize, sP, {old + n, 1});                  // 96502B
                l3c_cv(e, ::game::exe::fn::other::memcpy, 0, {e.r32(sP + 4) + old, src, n});  // 965039 memcpy
            }
            if (src) {
                const u32 pool = l3c_ci(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {});
                l3c_cv(e, ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {src, n + 1, 1});             // 96505B
            }
        }
        l3c_cv(e, ::game::exe::fn::other::BSP_NativeString_AppendInt, sP, {slot2c});                              // 965069 NativeString_AppendInt
        if (e.r32(::game::exe::var::data::data_F8A098) == 0                                        // 96506E
            && !(l3c_ci(e, l3c_vfn(e, cls, 0x18), cls, {0x19}) & 0xFF)
            && !(l3c_ci(e, l3c_vfn(e, cls, 0x18), cls, {0x1B}) & 0xFF)) {
            const u32 p = l3c_ci(e, ::game::exe::fn::crt::newMemory, 0, {0x1C});               // 965097 operator new
            u32 fb = 0;
            if (p) fb = l3c_ci(e, ::game::exe::fn::other::BSP_FileBlock_Construct, p, {sP, e.r8(::game::exe::var::data::data_E0CFC0)});   // 9650BE FileBlock_Construct
            e.w32(sA, fb);
        }
        e.w32(::game::exe::var::data::data_F8A098, e.r32(::game::exe::var::data::data_F8A098) + 1);                           // 9650D3
        l3c_cv(e, l3c_vfn(e, cls, 8), cls, {l38});                      // 9650E6 vt8 (load)
        {
            const u32 r = l3c_ci(e, kReg, 0, {}) + 4;                   // 9650E8
            if ((i32)slot >= (i32)e.r32(r + 4)) l3c_cv(e, kResize, r, {slot + 1});
            const u32 sp = e.r32(r) + slot * 4;                         // 96510E
            const u32 old = e.r32(sp);
            if (old) {
                l3c_release(e, old);
                e.w32(sp, 0);
            }
            e.w32(sp, cls);                                             // 965138
        }
        l3c_cv(e, l3c_vfn(e, cls, 0x10), cls, {0});                     // 965143
        if (const u32 fb = e.r32(sA)) l3c_cv(e, l3c_vfn(e, fb, 4), fb, {1});   // 965154 delete file block
        l3c_cv(e, l3c_vfn(e, cls, 0x14), cls, {});                      // 96515D
        e.w32(::game::exe::var::data::data_F8A098, e.r32(::game::exe::var::data::data_F8A098) - 1);                           // 96515F
        if (l3c_ci(e, l3c_vfn(e, cls, 0x18), cls, {6}) & 0xFF) {        // 96516F
            const u8 bl = e.r8(::game::exe::var::data::data_E0CFC0);
            e.w8(::game::exe::var::data::data_E0CFC0, 0);
            const u32 c = e.r32(cls + 0xC0);
            if (c != 0xFFFFFFFFu) l3c_ci(e, kSelf, c, {}, 1);           // 96518F
            e.w8(::game::exe::var::data::data_E0CFC0, bl);
        }
        l3c_sized_return(e, sP);                                        // 96519E
        l3c_cv(e, kDtor, l7c, {});
        l3c_sized_return(e, sT);                                        // 9651D6
        l3c_cv(e, kDtor, l38, {});
        l3c_cv(e, kDtor, l54, {});
        e.local_release(mark);
    }
cached:
    {
        const u32 r = l3c_ci(e, kReg, 0, {}) + 4;                       // 965226
        if ((i32)slot >= (i32)e.r32(r + 4)) l3c_cv(e, kResize, r, {slot + 1});
        return e.r32(e.r32(r) + slot * 4);                              // 965242
    }
}

// ---------------------------------------------------------------- 0095DE00 BSP_Unit_AttachFlagNode (u)
// SEH frame not rebuilt. Locals live in one block B with the exe's [esp+X] offsets (B+X). For each named point
// group "Flag<n>" (n = 1, 2, ..) with >= 3 points: flag params from the class rows (+114h, 14h each), basis
// (P1-P0, (P2-P0) x (P1-P0)) orthonormalized, scaled by min(h / desc+48h, w / desc+44h) of the flag model desc chosen
// by the up component, flag model from the pool, parent = part node (kind 6, by group index) or the unit scene node.
template <class R, class E> void l3c_attach_flag_node_95de00(E& e, u32 s) {
    constexpr u32 kReturnBlockPool = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, kReturnBlock = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, kInv = l3c_kInvalidParam;
    const u32 mark = e.local_mark();
    const u32 B = e.local(0x180);
    auto sized_return = [&](u32 str) {
        const u32 ptr = e.r32(str + 4);
        if (ptr) {
            const u32 pool = l3c_ci(e, kReturnBlockPool, 0, {});
            l3c_cv(e, kReturnBlock, pool, {ptr, e.r32(str) + 1, 1});
        }
    };
    auto npts = [&](u32 grp) -> i32 { return (i32)(e.r32(grp + 0x4C) - e.r32(grp + 0x48)) / 12; };
    u32 flags24 = 0;
    l3c_cv(e, ::game::exe::fn::scene::FlagParams_InitDefaults, B + 0xB8, {});                                  // 95DE38 FlagParams_InitDefaults
    e.w32(B + 0xB8, ::game::exe::floatBits(2.5f));                                       // 2.5
    e.w32(B + 0xBC, 0x3FC00000u);                                       // 1.5
    l3c_cv(e, ::game::exe::fn::render::Flag_SelectNationTexture, s, {B + 0xB8});                                 // 95DE70 Flag_SelectNationTexture
    if (e.r8(l3c_ci(e, ::game::exe::fn::settings::get, 0, {}) + 0x688) != 0) {                // 95DE75 GameSettings
        u32 n = 0, row = 0, rowoff = 0;
        for (;;) {
            ++n;                                                        // 95DE98
            const u32 str = B + 0x54;
            e.w32(B + 0x6C, 0xF);
            e.w32(B + 0x68, 0);
            e.w8(B + 0x58, 0);
            l3c_cv(e, ::game::exe::fn::other::BSP_CharacterString_AssignCounted, str, {::game::exe::var::text::zaszlo, 6});                    // 95DEBA CharacterString_AssignCounted
            const u32 grp = l3c_ci(e, ::game::exe::fn::files::BSP_GameResource_LookupNamedPointGroup, e.r32(e.r32(s + 0x538) + 0x50), {str, n});   // 95DED8
            if (e.r32(B + 0x6C) >= 0x10) l3c_cv(e, l3c_kFree, 0, {e.r32(B + 0x58)});         // 95DEDD
            e.w32(B + 0x6C, 0xF);
            e.w32(B + 0x68, 0);
            e.w8(B + 0x58, 0);
            if (!grp || !e.r32(grp + 0x48) || npts(grp) <= 2) break;    // 95DEFB..95DF33
            l3c_cv(e, ::game::exe::fn::weapons::function_9589D0, B + 0x38, {B + 0xB8});                  // 95DF45 (params copy)
            {
                const u32 c = e.r32(s + 0x538);                         // 95DF4A
                const u32 a = e.r32(c + 0x114);
                if (a && row < (u32)((i32)(e.r32(c + 0x118) - a) / 20)) {   // 95DF6E jae
                    const u32 a2 = e.r32(c + 0x114);
                    if (!a2 || !(row < (u32)((i32)(e.r32(c + 0x118) - a2) / 20))) l3c_cv(e, kInv, 0, {});
                    const u32 p = e.r32(c + 0x114) + rowoff;            // 95DFB3
                    e.w32(B + 0x38, e.r32(p));
                    e.w32(B + 0x3C, e.r32(p + 4));
                    if (e.r32(p + 8)) l3c_cv(e, ::game::exe::fn::other::BSP_NativeString_AssignHeader, B + 0x40, {p + 8});   // 95DFDE NativeString_AssignHeader
                    ++row;
                    rowoff += 0x14;
                }
            }
            e.w32(B + 0x70, 0);                                         // 95DFF2
            // points (checked iterator re-tests of the exe kept)
            if (!e.r32(grp + 0x48) || npts(grp) == 0) l3c_cv(e, kInv, 0, {});   // 95DFED
            const u32 p0 = e.r32(grp + 0x48);
            if (!p0 || !((u32)npts(grp) > 2)) l3c_cv(e, kInv, 0, {});   // 95E032
            {
                const u32 pp = e.r32(grp + 0x48);                       // 95E03C
                const float x = st<R>(ld<R>(e, pp + 0x18) - ld<R>(e, p0));
                const float y = st<R>(ld<R>(e, pp + 0x1C) - ld<R>(e, p0 + 4));
                const float z = st<R>(ld<R>(e, pp + 0x20) - ld<R>(e, p0 + 8));
                e.wf(B + 0x94, x); e.wf(B + 0x98, y); e.wf(B + 0x9C, z);   // 95E062 fld / fstp copies
            }
            if (!e.r32(grp + 0x48) || npts(grp) == 0) l3c_cv(e, kInv, 0, {});   // 95E07F
            const u32 q0 = e.r32(grp + 0x48);
            if (!q0 || !((u32)npts(grp) > 1)) l3c_cv(e, kInv, 0, {});   // 95E0BB
            {
                const u32 pp = e.r32(grp + 0x48);                       // 95E0C5
                const float x = st<R>(ld<R>(e, pp + 0xC) - ld<R>(e, q0));
                const float y = st<R>(ld<R>(e, pp + 0x10) - ld<R>(e, q0 + 4));
                const float z = st<R>(ld<R>(e, pp + 0x14) - ld<R>(e, q0 + 8));
                e.wf(B + 0xCC, x); e.wf(B + 0xD0, y); e.wf(B + 0xD4, z);
            }
            if (!e.r32(grp + 0x48) || npts(grp) == 0) l3c_cv(e, kInv, 0, {});   // 95E108
            const u32 r0 = e.r32(grp + 0x48);
            if (!r0 || !((u32)npts(grp) > 2)) l3c_cv(e, kInv, 0, {});   // 95E142
            {
                const u32 pp = e.r32(grp + 0x48) + 0x18;                // 95E14C
                const float x = st<R>(ld<R>(e, pp) - ld<R>(e, r0));
                const float y = st<R>(ld<R>(e, pp + 4) - ld<R>(e, r0 + 4));
                const float z = st<R>(ld<R>(e, pp + 8) - ld<R>(e, r0 + 8));
                e.wf(B + 0xD8, x); e.wf(B + 0xDC, y); e.wf(B + 0xE0, z);
            }
            {
                const u32 cr = l3c_ci(e, ::game::exe::fn::other::BSP_Vector3f_Cross, B + 0x124, {B + 0xCC}, B + 0xD8);   // 95E1A6 Vector3f_Cross
                e.w32(B + 0x84, e.r32(cr)); e.w32(B + 0x88, e.r32(cr + 4)); e.w32(B + 0x8C, e.r32(cr + 8));
            }
            l3c_cv(e, ::game::exe::fn::math::makeSquare, B + 0x74, {});                          // 95E1D8 Matrix_OrthonormalizeBasisRows
            const float up = e.rf(B + 0x98);                            // 95E1E0
            e.w32(B + 0xA0, 0); e.w32(B + 0x90, 0); e.w32(B + 0x80, 0);
            e.w32(B + 0xB0, 0x3F800000u);
            u32 desc;
            if (up > 0.5f) desc = e.r32(::game::exe::var::data::data_E19B08);                      // 95E1E9 comiss; jbe
            else if (-0.5f > up) desc = e.r32(::game::exe::var::data::data_E19B04);                // 95E22D comiss; ja
            else desc = e.r32(::game::exe::var::data::data_E19B0C);
            e.w32(B + 0x48, desc);
            const float q1 = st<R>(ld<R>(e, B + 0x3C) / ld<R>(e, desc + 0x48));   // 95E244
            const float q2 = st<R>(ld<R>(e, B + 0x38) / ld<R>(e, desc + 0x44));   // 95E24F
            const float sc = (q1 > q2) ? q2 : q1;                       // 95E25E fcompi; jbe
            for (u32 i = 0; i < 16; ++i)                                // 95E281.. diag(sc, sc, sc, 1)
                e.w32(B + 0xE4 + 4 * i, i == 15 ? 0x3F800000u : ((i % 5) == 0 ? bitsf(sc) : 0u));
            l3c_cv(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, B + 0x130, {B + 0xE4});                 // 95E311 Matrix_Copy4x4X87
            const u32 mr = l3c_ci(e, ::game::exe::fn::ship::multiplied, B + 0x74, {B + 0xE4, B + 0x130});   // 95E32A Matrix_Multiply4x4
            l3c_cv(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, B + 0x74, {mr});                        // 95E334
            if (!e.r32(grp + 0x48) || npts(grp) == 0) l3c_cv(e, kInv, 0, {});   // 95E339
            {
                const u32 pp = e.r32(grp + 0x48);                       // 95E35C movss copies
                e.w32(B + 0xA4, e.r32(pp)); e.w32(B + 0xA8, e.r32(pp + 4)); e.w32(B + 0xAC, e.r32(pp + 8));
            }
            const u32 fm = l3c_ci(e, 0x70B210, 0x19C, {});              // 95E38D (FlagPool_Allocate)
            u32 model = 0;
            if (fm) {
                l3c_cv(e, ::game::exe::fn::other::BSP_NativeString_Assign, B + 0x4C, {::game::exe::var::text::MFlag});              // 95E3AD NativeString_Assign
                flags24 |= 1;
                model = l3c_ci(e, ::game::exe::fn::models::BSP_FlagModel_Construct, fm, {B + 0x4C, B + 0x38});  // 95E3CB FlagModel_Construct
            }
            e.w32(B + 0x70, model);
            if (flags24 & 1) {                                          // 95E3D4
                flags24 &= ~1u;
                sized_return(B + 0x4C);
            }
            u32 par;
            if (l3c_ci(e, l3c_vfn(e, s, 0x5C), s, {6}) & 0xFF) {        // 95E417
                const u32 parts = l3c_ci(e, ::game::exe::fn::unitInstance::getPartsObject, s, {});           // 95E429 UnitInstance_GetPartsObject
                u32 node = parts + 0x8C;
                u32 rows = e.r32(s + 0x538) + 0x138;
                bool done = false;
                for (u32 k = 0; k < 20 && !done; ++k, node += 0x20, rows += 0x30) {   // 95E446
                    for (u32 j = 0;; ++j) {
                        const u32 c = e.r32(rows + 4);
                        if (!c) break;
                        if (j >= (u32)((i32)(e.r32(rows + 8) - c) >> 2)) break;
                        if (e.r32(c + j * 4) == n) {                    // 95E469
                            l3c_cv(e, 0x95D210, node, {B + 0x70});      // 95E47C
                            done = true;
                            break;
                        }
                    }
                }
                par = e.r32(s + 0x4A4);
                if (l3c_ci(e, ::game::exe::fn::unitLife::hasBreakPointsA, parts, {}) && l3c_ci(e, ::game::exe::fn::unitLife::hasBreakPointsB, parts, {})) {   // 95E49E / 95E4AD
                    if (!e.r32(grp + 0x48) || npts(grp) == 0) l3c_cv(e, kInv, 0, {});     // 95E4B6
                    const u32 c4 = e.r32(s + 0x538);
                    const u32 pz = e.r32(e.r32(grp + 0x48) + 8);
                    const u32 nd = (fbits(pz) > e.rf(c4 + 0x580)) ? l3c_ci(e, ::game::exe::fn::unitLife::hasBreakPointsA, parts, {})   // 95E4ED fcompi
                                                                 : l3c_ci(e, ::game::exe::fn::unitLife::hasBreakPointsB, parts, {});
                    if (nd) par = nd;                                   // 95E4FF
                }
            } else {
                par = e.r32(s + 0x4A4);                                 // 95E505
            }
            l3c_cv(e, ::game::exe::fn::node::putBelow, e.r32(B + 0x70), {par});                // 95E514 Node_SetParent
            {
                const u32 m = e.r32(B + 0x70);
                l3c_cv(e, l3c_vfn(e, m, 0x38), m, {B + 0x74});          // 95E527 vt38 (local matrix)
            }
            l3c_cv(e, 0x95D160, s + 0x660, {B + 0x70});                 // 95E534
            sized_return(B + 0x40);                                     // 95E539
        }
    }
    sized_return(B + 0xC0);                                             // 95E569
    e.local_release(mark);
}

// ---------------------------------------------------------------- 00808F90 BSP_SensorClassTable_Resolve (__fastcall out, idx) -> eax = out
// SEH frame not rebuilt. out = ref ptr to the cached table [registry+4][idx]; when empty, build it from Lua
// SensorClasses[idx] (new 2A8h, SensorClassTable_Construct, LoadFromLua) and store it back in the cache.
template <class E> u32 l3c_sensor_class_resolve_808f90(E& e, u32 out, u32 idx) {
    constexpr u32 kReg = ::game::exe::fn::ships::SensorClassRegistry_GetSingleton, kResize = ::game::exe::fn::other::TMPL_RefPtrArray_Resize_00808C20, kDtor = ::game::exe::fn::lua::end;
    {
        const u32 r = l3c_ci(e, kReg, 0, {});                           // 808FBE
        if ((i32)idx >= (i32)e.r32(r + 8)) l3c_cv(e, kResize, r + 4, {idx + 1});
        const u32 v = e.r32(e.r32(r + 4) + idx * 4);                    // 808FE4
        e.w32(out, 0);
        if (v) { e.w32(out, v); l3c_addref(e, v); }
    }
    if (e.r32(out)) return out;                                         // 808FFB
    const u32 mark = e.local_mark();
    const u32 str = e.local(8), l24 = e.local(0x14), l38 = e.local(0x14), l4c = e.local(0x14);
    auto sized_return = [&]() {
        const u32 ptr = e.r32(str + 4);
        if (ptr) {
            const u32 pool = l3c_ci(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {});
            l3c_cv(e, ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {ptr, e.r32(str) + 1, 1});
        }
    };
    const u32 gl = l3c_ci(e, ::game::exe::fn::lua::globals, e.r32(l3c_kGame) + 0x1A0C, {l4c});   // 80902C LuaStateOwner_GetGlobals
    l3c_cv(e, ::game::exe::fn::lua::byName, gl, {l38, ::game::exe::var::text::ReconClass});                           // 809041 LuaObject_GetByName
    l3c_cv(e, kDtor, l4c, {});
    l3c_cv(e, ::game::exe::fn::lua::byIndex, l38, {l24, idx});                               // 80905E LuaObject_GetByIndex
    l3c_cv(e, ::game::exe::fn::other::BSP_NativeString_Assign, str, {::game::exe::var::text::ID});                               // 809071 NativeString_Assign
    l3c_cv(e, ::game::exe::fn::scriptArgs::setField, l24, {str, idx});                               // 809085 SetNativeStringInteger
    sized_return();                                                     // 80908A
    l3c_cv(e, ::game::exe::fn::other::BSP_NativeString_Assign, str, {::game::exe::var::text::Got});                               // 8090B5
    l3c_cv(e, ::game::exe::fn::lua::setBool, l24, {str, 1});                                 // 8090C9 SetBoolean
    sized_return();                                                     // 8090CE
    const u32 p = l3c_ci(e, ::game::exe::fn::crt::newMemory, 0, {0x2A8});                      // 8090F6 operator new
    const u32 t = p ? l3c_ci(e, ::game::exe::fn::ships::SensorClassTable_Construct, p, {}) : 0;                   // 80910D SensorClassTable_Construct
    if (const u32 old = e.r32(out)) {                                   // 809114
        l3c_release(e, old);
        e.w32(out, 0);
    }
    e.w32(out, t);                                                      // 809144
    l3c_cv(e, ::game::exe::fn::script::SensorClassTable_LoadFromLua, t, {l24});                                      // 809147 SensorClassTable_LoadFromLua
    {
        const u32 r = l3c_ci(e, kReg, 0, {});                           // 80914C
        if ((i32)idx >= (i32)e.r32(r + 8)) l3c_cv(e, kResize, r + 4, {idx + 1});
        const u32 slot = e.r32(r + 4) + idx * 4;                        // 809166
        const u32 c = e.r32(out), o = e.r32(slot);
        if (o != c) {
            e.w32(slot, c);
            if (c) l3c_addref(e, c);
            if (o) l3c_release(e, o);
        }
    }
    l3c_cv(e, kDtor, l24, {});                                          // 8091A6
    l3c_cv(e, kDtor, l38, {});
    e.local_release(mark);
    return out;
}

}  // namespace ue
