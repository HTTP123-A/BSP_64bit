// ue_aim.h - 00957740 BSP_Aim_ResolveRayToWorldPoint + 00878D60 DamageableSection_CopyBackward of the unit_entity port
// (port_unit_entity_1211 luot 2, 11/12/2026). CHUA THU trong game. Translated from bsp_vanilla.exe (asm/lin/<VA>.asm).
#pragma once
#include "ue_more.h"
#include "own/menu/hud_aim.h"   // ours [scale_fire] high_arc: noteLead

namespace ue {

// ---------------------------------------------------------------- leaves inlined (exe side runs the real code)
// 00427EB0 BSP_EntityPose_GetWorldPositionRefreshed: refresh when [o+C8h] == 0, eax = o + FCh.
template <class E> inline u32 world_pos_427eb0(E& e, u32 o) {
    if (e.r8(o + 0xC8) == 0) call_v(e, kEntityPoseRefreshWorld, o, {});
    return o + 0xFC;
}

constexpr u32 kHitRecordReset = ::game::exe::fn::hit::reset;          // thiscall(hr)
constexpr u32 kHitRecordDestroy = ::game::exe::fn::hit::letGo;        // thiscall(hr)
constexpr u32 kSpatialIndexGet = ::game::exe::fn::hit::space;         // -> eax
constexpr u32 kSpatialQuerySegment = ::game::exe::fn::hit::lineThroughTree;     // thiscall(idx)(from*, to*, filter, hr*, 0) ret 14h -> al
constexpr u32 kEntityAncestor = ::game::exe::fn::entity::ancestor;          // thiscall(ent)(1) ret 4 -> eax
constexpr u32 kTurningShipLead = ::game::exe::fn::planes::GunBot_TurningShipLead_Provisional;         // ECX = pos*, EDX = target, (f, vec*, aim*, m4*, f*) ret 14h
constexpr u32 kInterceptSolution = ::game::exe::fn::crew::leadTarget;       // ECX = pos*, EDX = target, (f, vec*, aim*, f*) ret 10h
constexpr u32 kNormalizeWithFloor = ::game::exe::fn::math::normalize;      // thiscall(vec3*)
// exe constants (.rdata, read-only): [D1A648] = -99999.0f, [D119AC] = 99999.0f, [CE3CB8] = 20000.0 (double),
// [D7A218] = 0.0f -> literals here (the harness C++ side has no image mapping).
constexpr float kAimClampLo = -99999.0f, kAimClampHi = 99999.0f, kAimZero = 0.0f;
constexpr double kAimFarDist = 20000.0;

// ---------------------------------------------------------------- 00957740 BSP_Aim_ResolveRayToWorldPoint
// thiscall(self) + EDX = origin vec3*, stack (dir vec3*, out vec3*, aimer) ret 0Ch.
// Underwater origin (y < 0): out = origin. Else the segment origin + dir*min(range, -oy/dy) is queried in the spatial
// index; hit above water -> out = hit point, and when the aimer has no lock ([+3FCh] == 0) the lead of the hit unit
// (ship kind 6: TurningShipLead + affine transform, else InterceptSolution) is added. Miss -> far point (dy >= 0:
// 20000 m along the XZ direction) or the water intersection (dy < 0). out clamped to +-99999.
template <class R, class E>
void aim_resolve_ray_957740(E& e, u32 self, u32 org, u32 dir, u32 out, u32 aimer) {
    const u32 mark = e.local_mark();
    const u32 hr = e.local(0x58);       // HitRecord [esp+40h]
    const u32 aim = e.local(12);        // [esp+20h] (frame after push ebp)
    const u32 v2c = e.local(12);        // [esp+2Ch]
    const u32 v38 = e.local(12);        // [esp+38h]
    const u32 m98 = e.local(0x40);      // [esp+98h]
    const u32 f14 = e.local(4);         // [esp+14h]
    bool leads = false;                 // ours: the point is the lead of a ship or of something that moves
    call_v(e, kHitRecordReset, hr, {});                                 // 95776A
    const float oy = e.rf(org + 4);
    if (0.0f > oy) {                                                    // 957777 comiss; jbe
        for (u32 i = 0; i < 3; ++i) e.w32(out + 4 * i, x87copy(e.r32(org + 4 * i)));   // 95778D fld/fstp
    } else {
        const u32 cls = e.r32(e.r32(aimer + 0x3F8) + 0x34);
        float s = e.rf(cls + 0x60);                                     // 9577C5 range
        const float dy = e.rf(dir + 4);
        if (0.0f > dy) {                                                // 9577D5
            const float t = st<R>(-(R)oy / (R)dy);                      // 9577E4 fchs; fdiv; fstp
            if (!(t > s)) s = t;                                        // 9577F6 fcompi; ja (unordered -> t)
        }
        const float a = st<R>((R)e.rf(dir) * (R)s);                     // 95780C
        const float b = st<R>((R)s * (R)dy);                            // 957814
        const float c = st<R>((R)s * (R)e.rf(dir + 8));                 // 95781E
        e.wf(aim, st<R>((R)e.rf(org) + (R)a));                          // 957825.. (fstp; fld/fstp copies)
        e.wf(aim + 4, st<R>((R)oy + (R)b));
        e.wf(aim + 8, st<R>((R)e.rf(org + 8) + (R)c));
        const u32 idx = call_i(e, kSpatialIndexGet, 0, {});             // 95785A
        const u32 filt = call_i(e, vfn(e, self, 0x20), self, {});       // 957871
        bool hit = (call_i(e, kSpatialQuerySegment, idx, {org, aim, filt, hr, 0}) & 0xFF) != 0;   // 95787E
        if (hit && !(e.rf(hr + 0xC) > kAimZero)) hit = false;     // 957891 comiss [0]; jbe
        if (hit) {
            e.w32(out + 4, e.r32(hr + 0xC));                            // 9578AF movss copies
            e.w32(out, e.r32(hr + 8));
            e.w32(out + 8, e.r32(hr + 0x10));
            u32 tgt = e.r32(hr);
            if (e.r32(aimer + 0x3FC) == 0 && tgt) {                     // 9578C3 / 9578D2
                if (call_i(e, vfn(e, tgt, 0x5C), tgt, {0x1E}) & 0xFF)   // 9578E1
                    tgt = call_i(e, kEntityAncestor, tgt, {1});         // 9578EB
                const u32 gcls = e.r32(e.r32(aimer + 0x3F8) + 0x34);
                const bool ship = (call_i(e, vfn(e, tgt, 0x5C), tgt, {6}) & 0xFF) != 0;   // 957904
                const bool lead = e.r8(e.r32(aimer + 0x3F4) + 0x95) != 0;   // 957914 / 9579B8
                u32 vec = ::game::exe::var::nowhere;                                     // zero vec3
                if (lead) vec = call_i(e, vfn(e, self, 0x34), self, {ship ? v38 : v2c});   // 95792B / 9579CF
                const u32 P = bitsf(st<R>((R)e.rf(gcls + 0x5C) * (R)e.rf(gcls + 0x50)));   // 957934 fmul; fstp
                const u32 pos = world_pos_427eb0(e, aimer);             // 95795B / 9579F7
                leads = ship;
                if (ship) {
                    const u32 args[5] = {P, vec, aim, m98, f14};
                    e.call(kTurningShipLead, pos, args, 5, RET_VOID, tgt);   // 957964
                    const u32 tp = world_pos_427eb0(e, tgt);            // 957978
                    for (u32 i = 0; i < 3; ++i)                         // 957985 Vector3f_SubtractTo (inline)
                        e.wf(v2c + 4 * i, st<R>((R)e.rf(out + 4 * i) - (R)e.rf(tp + 4 * i)));
                    const u32 r = call_i(e, kVector3fTransformAffinePoint, v2c, {v38, m98});   // 95798C
                    const float x = st<R>((R)e.rf(aim) + (R)e.rf(r));   // 957991
                    const float y = st<R>((R)e.rf(r + 4) + (R)e.rf(aim + 4));
                    const float z = st<R>((R)e.rf(r + 8) + (R)e.rf(aim + 8));
                    e.wf(out, x); e.wf(out + 4, y); e.wf(out + 8, z);   // 957B24..
                } else {
                    const u32 args[4] = {P, vec, aim, f14};
                    e.call(kInterceptSolution, pos, args, 4, RET_VOID, tgt);   // 957A00
                    const u32 tp = world_pos_427eb0(e, tgt);            // 957A07
                    const float x = st<R>((R)e.rf(aim) - (R)e.rf(tp));  // 957A0C
                    const float y = st<R>((R)e.rf(aim + 4) - (R)e.rf(tp + 4));
                    const float z = st<R>((R)e.rf(aim + 8) - (R)e.rf(tp + 8));
                    e.wf(aim, x); e.wf(aim + 4, y); e.wf(aim + 8, z);   // 957A33.. copies
                    leads = x != 0.0f || y != 0.0f || z != 0.0f;
                    for (u32 i = 0; i < 3; ++i)                         // 957A4B Vector3f_AddInPlace (inline)
                        e.wf(out + 4 * i, st<R>((R)e.rf(aim + 4 * i) + (R)e.rf(out + 4 * i)));
                }
            }
        } else {
            const float dy2 = e.rf(dir + 4);                            // 957A55
            float x, y, z;
            if (!(dy2 < kAimZero || dy2 != dy2)) {                // 957A5A comiss; jb (unordered -> jb)
                const u32 v = aim;                                      // [esp+20h] reused
                e.w32(v, x87copy(e.r32(dir)));                          // 957A63
                e.w32(v + 8, x87copy(e.r32(dir + 8)));
                e.w32(v + 4, 0);                                        // fldz
                call_v(e, kNormalizeWithFloor, v, {});                  // 957A7A
                const R far = (R)kAimFarDist;                           // 957A83 fld qword (exact)
                const float a = st<R>((R)e.rf(v) * far);                // 957A89
                const float b = st<R>((R)e.rf(v + 4) * far);
                const float c = st<R>(far * (R)e.rf(v + 8));
                x = st<R>((R)e.rf(org) + (R)a);
                y = st<R>((R)b + (R)e.rf(org + 4));
                z = st<R>((R)e.rf(org + 8) + (R)c);
            } else {
                const float oy2 = e.rf(org + 4);                        // 957AC1
                const float q = st<R>((R)oy2 / (R)dy2);                 // 957ADB fdivp
                const float a = st<R>((R)e.rf(dir) * (R)q);
                const float b = st<R>((R)q * (R)dy2);
                const float c = st<R>((R)q * (R)e.rf(dir + 8));
                x = st<R>((R)e.rf(org) - (R)a);
                y = st<R>((R)oy2 - (R)b);
                z = st<R>((R)e.rf(org + 8) - (R)c);
            }
            e.wf(out, x); e.wf(out + 4, y); e.wf(out + 8, z);           // 957B24..
        }
    }
    const float lo = kAimClampLo, hi = kAimClampHi;         // 957B3D clamp (movss / comiss)
    for (u32 i = 0; i < 3; ++i) {
        const u32 xb = e.r32(out + 4 * i);
        const float x = fbits(xb);
        e.w32(out + 4 * i, lo > x ? bitsf(lo) : (x > hi ? bitsf(hi) : xb));
    }
    hud_aim::noteLead(leads, e.rf(out), e.rf(out + 4), e.rf(out + 8));  // ours
    call_v(e, kHitRecordDestroy, hr, {});                               // 957BAE
    e.local_release(mark);
}

// ---------------------------------------------------------------- 00878D60 BSP_DamageableSection_CopyBackward
// cdecl(first, last, dest_end) -> eax = dest_end - (last - first); elements of 30h, Assign = 0x878790 thiscall(dst)(src).
constexpr u32 kDamageableSectionAssign = ::game::exe::fn::other::BSP_DamageableSection_Assign;
template <class E> u32 section_copy_backward_878d60(E& e, u32 first, u32 last, u32 dend) {
    const i32 n = (i32)(last - first) / 48;                             // 878D74 imul 2AAAAAABh; sar 3 (trunc)
    const u32 r = dend - (u32)n * 48u;
    const u32 delta = dend - last;
    for (u32 s = last; s != first;) {                                   // 878D95
        s -= 0x30;
        call_v(e, kDamageableSectionAssign, s + delta, {s});
    }
    return r;
}

}  // namespace ue
