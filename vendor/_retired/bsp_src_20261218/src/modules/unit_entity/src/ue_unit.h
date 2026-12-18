// ue_unit.h - small Unit / UnitInstance / Catapult / Cargo functions of the unit_entity port (port_unit_entity_1211,
// 11/12/2026). CHUA THU trong game. Every body translated from bsp_vanilla.exe (capstone listing asm/lin/<VA>.asm);
// comments give the exe address of the instruction each line follows.
#pragma once
#include "ue_env.h"

namespace ue {

// R = float (PC24 caller) / double (PC53 caller): one x87 op = one R op, FSTP dword = st<R>().
template <class R, class E> inline R ld(E& e, u32 a) { return (R)e.rf(a); }

constexpr u32 kGame = ::game::exe::var::theGame;            // g_Game*
constexpr u32 kPlayerUnit = ::game::exe::var::playerObject;      // current player unit*
constexpr u32 kForceFullIntensity = ::game::exe::var::showsAll;   // byte
constexpr u32 kOperatorNew = ::game::exe::fn::memory::takeBytes;     // cdecl(size) -> eax
constexpr u32 kMemset = ::game::exe::fn::other::memset;          // cdecl(p, v, n)
constexpr u32 kIatInc = ::game::exe::var::imports::interlockedIncrement, kIatDec = ::game::exe::var::imports::interlockedDecrement;   // InterlockedIncrement / Decrement (stdcall via IAT)

// ---------------------------------------------------------------- leaves run inline (exe side runs the real code)
// 00C32000 BSP_Object_FieldAt8Accessor: eax = ecx + 8 (2 instructions, < 5 bytes: native only, not hooked).
template <class E> inline u32 field8_c32000(E&, u32 o) { return o + 8; }
// 00C31F40 body linear velocity copy: [[ecx+4]+0..8] -> out (integer moves, exact), eax = out.
template <class E> inline void body_vel_c31f40(E& e, u32 body, u32 v[3]) {
    const u32 p = e.r32(body + 4);
    v[0] = e.r32(p); v[1] = e.r32(p + 4); v[2] = e.r32(p + 8);
}

// ---------------------------------------------------------------- 0092D730 BSP_UnitController_GetBodyAxisSpeed (ctrl)
// Forward speed = body velocity . body axis (+18h..+20h of the body+8 frame): ((vy*a1C) + (vx*a18)) + (vz*a20).
template <class R, class E>
float ctrl_body_axis_speed_92d730(E& e, u32 ctrl) {
    const u32 body = e.r32(ctrl + 0x2C);                                // 92D737
    const u32 m = field8_c32000(e, body);                               // 92D73A
    u32 v[3];
    body_vel_c31f40(e, e.r32(ctrl + 0x2C), v);                          // 92D749
    R a = (R)fbits(v[1]) * ld<R>(e, m + 0x1C);                          // 92D74E
    R b = (R)fbits(v[0]) * ld<R>(e, m + 0x18);                          // 92D755
    a = a + b;                                                          // 92D75A
    R c = (R)fbits(v[2]) * ld<R>(e, m + 0x20);                          // 92D75C
    return st<R>(a + c);                                                // 92D763 / 92D765 fstp dword
}

// ---------------------------------------------------------------- 00812090 BSP_UnitInstance_GetVelocityVector (unit)(out)
// out = s * dir(+94h..+9Ch), s = 0x92D730([unit+1018h]); eax = out.
template <class R, class E>
u32 unit_velocity_vector_812090(E& e, u32 u, u32 out) {
    const R s = (R)ctrl_body_axis_speed_92d730<R>(e, e.r32(u + 0x1018));   // 81209A / 81209F fstp
    e.wf(out, st<R>(ld<R>(e, u + 0x94) * s));                           // 8120B3
    e.wf(out + 4, st<R>(ld<R>(e, u + 0x98) * s));                       // 8120BF
    e.wf(out + 8, st<R>(s * ld<R>(e, u + 0x9C)));                       // 8120C4
    return out;
}

// ---------------------------------------------------------------- 00965810 BSP_Unit_IsCurrentPlayerUnit (unit) -> al
// unit == 0 -> al 0 (eax high bytes = caller garbage: callers test al). vt5C(0Fh) ("is kind 0Fh") -> compare the
// owner [unit+9D4h] with the player unit, else the unit itself.
template <class E>
u32 unit_is_current_player_965810(E& e, u32 u) {
    if (!u) return 0;                                                   // 965817 xor al, al
    const u32 k = call_i(e, vfn(e, u, 0x5C), u, {0x0F}) & 0xFF;         // 965822
    if (k) return e.r32(u + 0x9D4) == e.r32(kPlayerUnit) ? 1u : 0u;     // 965828
    return u == e.r32(kPlayerUnit) ? 1u : 0u;                           // 96583D
}

// ---------------------------------------------------------------- 00645060 BSP_Unit_IsSelectableForControl
// thiscall(unit) + EDX = player slot, stack byte allowShared; ret 4; result in al (high bytes garbage on "no").
constexpr u32 kUnitHasOpenOrRoleWord = ::game::exe::fn::ship::leaveMission;   // thiscall(unit)(slot) -> al
template <class E>
u32 unit_is_selectable_645060(E& e, u32 u, u32 slot, u32 flag) {
    const u32 g = e.r32(kGame);                                         // 645060
    u8 bl = (u8)flag;                                                   // 64507E
    if (g && e.r8(g + 0x2194) == 0) bl = 0;                             // 645071 / 64507A
    const u32 pl = e.r32(g + slot * 4 + 0x18CC);                        // 645084
    if (!u) return 0;                                                   // 64508B
    if (e.r8(u + 0x5C) == 0 || e.r8(u + 0x5D) != 0 || e.r8(u + 0x60) != 0 || e.r8(u + 0x5E) != 0) return 0;
    if (e.r32(u + 0x54) != e.r32(pl + 0x28)) return 0;                  // 6450BC
    if ((call_i(e, vfn(e, u, 0x5C), u, {2}) & 0xFF) == 0) return 0;     // 6450CC
    if (call_i(e, vfn(e, u, 0x5C), u, {0x0F}) & 0xFF) return 0;         // 6450DB
    if (call_i(e, vfn(e, u, 0x5C), u, {0x2A}) & 0xFF) return 0;         // 6450EA
    if (call_i(e, vfn(e, u, 0x5C), u, {0x46}) & 0xFF) return 0;         // 6450F9
    if (call_i(e, vfn(e, u, 0x5C), u, {0x45}) & 0xFF) return 0;         // 645108
    if ((call_i(e, vfn(e, u, 0x124), u, {}) & 0xFF) == 0) return 0;     // 645118
    if (call_i(e, kUnitHasOpenOrRoleWord, u, {slot}) & 0xFF) return 1;  // 645121
    if (bl == 0) return 0;                                              // 64512A
    if (e.r8(pl + 0x19) == 0) return 0;                                 // 64512E (al = 0 here)
    if (e.r32(u + 0x188) != 8) return 1;                                // 645133
    return 0;
}

// ---------------------------------------------------------------- 00645180 BSP_Unit_IsLocalPlayerUnit stdcall(unit) ret 4
template <class E>
u32 unit_is_local_player_645180(E& e, u32 u) {
    const u32 g = e.r32(kGame);
    if (e.r32(g + 0x1FE4) != 0) {                                       // 645185
        const u32 pl = e.r32(g + e.r32(g + 0x18EC) * 4 + 0x18CC);       // 645194
        return e.r32(u + 0x54) == e.r32(pl + 0x28) ? 1u : 0u;           // 6451A4
    }
    return unit_is_selectable_645060(e, u, e.r32(g + 0x18EC), 1);       // 6451BB (call through the port, same code)
}

// ---------------------------------------------------------------- 00876260 BSP_UnitInstance_GetHealthFraction -> st0
template <class R, class E>
float unit_health_fraction_876260(E& e, u32 u) {
    return st<R>(ld<R>(e, u + 0x370) / ld<R>(e, u + 0x36C));            // 876267 fdiv / 87626D fstp
}

// ---------------------------------------------------------------- 00923BE0 BSP_UnitInstance_GetHealth -> st0
// Wrecked ([+5Dh]) -> 0. Else h = vt110() clamped to [0, 1] (NaN passes), cached at +164h.
template <class R, class E>
float unit_get_health_923be0(E& e, u32 u) {
    if (e.r8(u + 0x5D) != 0) return 0.0f;                               // 923BEA fldz
    const float h = (float)(R)call_d(e, vfn(e, u, 0x110), u, {});       // 923BF7 / 923BF9 fstp dword
    if (0.0f > h) {                                                     // 923C03 fcompi; jbe
        e.wf(u + 0x164, 0.0f);                                          // 923C16
        return 0.0f;
    }
    const float r = h > 1.0f ? 1.0f : h;                                // 923C2F comiss; jbe
    e.w32(u + 0x164, bitsf(r));
    return r;
}

// ---------------------------------------------------------------- 006FF270 BSP_UnitInstance_GetIntensityScale -> st0
template <class E>
u32 unit_intensity_scale_bits_6ff270(E& e, u32 u) {
    if (e.r8(kForceFullIntensity) != 0 || e.r8(u + 0x2F0) != 0) return 0x3F800000u;   // 6FF271 / 6FF27A
    return e.r32(u + 0x2F4);                                            // 6FF295 movss (bits kept)
}

// ---------------------------------------------------------------- 007BBB70 BSP_Unit_CopyVectorAC8 (unit)(out) -> eax=out
template <class E>
u32 unit_copy_vec_ac8_7bbb70(E& e, u32 u, u32 out) {
    e.w32(out, x87copy(e.r32(u + 0xAC8)));                              // 7BBB74 fld/fstp
    e.w32(out + 4, x87copy(e.r32(u + 0xACC)));
    e.w32(out + 8, x87copy(e.r32(u + 0xAD0)));
    return out;
}

// ---------------------------------------------------------------- 0043F120 BSP_Unit_DieIfHealthDepleted (unit)
template <class E>
void unit_die_if_depleted_43f120(E& e, u32 u) {
    const float h = e.rf(u + 0x370);
    if (0.0f < h || h != h) return;                                     // 43F123 comiss; jb (CF: below or unordered)
    call_v(e, vfn(e, u, 0x70), u, {1});                                 // 43F133
}

// ---------------------------------------------------------------- 0047B880 BSP_Unit_UsesSmallTurnRollLimit -> eax 0/1
template <class E>
u32 unit_small_turn_roll_47b880(E& e, u32 u) {
    if (call_i(e, vfn(e, u, 0x5C), u, {0x10}) & 0xFF) return 0;         // 47B88A -> 47B8AC (eax 1 -> al = 0)
    if (call_i(e, vfn(e, u, 0x5C), u, {0x16}) & 0xFF) return 0;         // 47B899
    return 1;                                                           // 47B89F
}

// ---------------------------------------------------------------- 006EC620 BSP_catapult_update_pose (cat)(float dt)
constexpr u32 kGunUpdateBarrelRecoil = ::game::exe::fn::gun::updateRecoil;   // thiscall(gun)(float dt) ret 4 (port: weapon module)
constexpr u32 kCatapultPoseLaunchingPlane = ::game::exe::fn::script::MCatapult_PoseLaunchingPlane;   // thiscall(cat)
template <class E>
void catapult_update_pose_6ec620(E& e, u32 c, u32 dt) {
    call_v(e, kGunUpdateBarrelRecoil, c, {x87copy(dt)});                // 6EC62B (fld/fstp copy of dt)
    call_v(e, kCatapultPoseLaunchingPlane, c, {});                      // 6EC632
}

// ---------------------------------------------------------------- 00479FE0 BSP_VehicleVisualClass_CreateEntity (cls) -> eax
constexpr u32 kClassEntity37ConstructBase = ::game::exe::fn::ship::createBuoy;   // thiscall(p)
constexpr u32 kClassEntitySetClass = ::game::exe::fn::classEntity::setClass;          // thiscall(ent)(cls)
template <class E>
u32 vehicle_visual_create_entity_479fe0(E& e, u32 cls) {
    u32 p = call_i(e, kOperatorNew, 0, {0x190});                        // 479FFF
    call_v(e, kMemset, 0, {p, 0, 0x190});                               // 47A00E
    if (p) {                                                            // 47A01A
        call_v(e, kClassEntity37ConstructBase, p, {});                  // 47A028
        e.w32(p, ::game::exe::var::rdata::rdata_CE6130);                                             // 47A02D vtables
        e.w32(p + 0x10, ::game::exe::var::rdata::rdata_CE6114);
        e.w32(p + 0x24, ::game::exe::var::rdata::rdata_CE610C);
        e.w32(p + 0xC4, 0x38);
    }
    call_v(e, kClassEntitySetClass, p, {cls});                          // 47A05A
    e.w32(p + 0x188, cls);                                              // 47A063
    return p;
}

// ---------------------------------------------------------------- 006EB320 BSP_Cargo_Update (cargo)(float dt)
// UnitInstance_Update first; then a live cargo ship with capture timer [+1188h] > 1 that is not docked asks for the
// nearest landing site of its side: found -> capture warning, timer 0; else timer += dt. Timer > 2 -> 0.
constexpr u32 kUnitInstanceUpdate = ::game::exe::fn::unit::update;
constexpr u32 kEntityPoseRefreshWorld = ::game::exe::fn::entity::refreshWorld;   // thiscall(ent)
constexpr u32 kFindNearestLandingSite = ::game::exe::fn::base::nearestLandingPlace;   // fastcall-ish: ecx = ent+FCh, edx = side, stack (2, &dist) ret 8
constexpr u32 kWarningMgr = ::game::exe::var::missionEvents;
constexpr u32 kReportCaptureShip = ::game::exe::fn::warningManager::reportCaptureShip;        // thiscall(mgr)(0, ship) ret 8
template <class E>
void cargo_update_6eb320(E& e, u32 s, u32 dt) {
    call_v(e, kUnitInstanceUpdate, s, {x87copy(dt)});                   // 6EB32C
    if (e.r8(s + 0x5C) == 0 || e.r8(s + 0x5D) != 0 || e.r8(s + 0x60) != 0 || e.r8(s + 0x5E) != 0) return;
    bool found = false;
    if (e.rf(s + 0x1188) > 1.0f) {                                      // 6EB361 comiss; jbe
        if (call_i(e, vfn(e, s, 0x174), s, {})) {                       // 6EB374
            const u32 d = call_i(e, vfn(e, s, 0x174), s, {});           // 6EB384
            if ((call_i(e, vfn(e, d, 8), d, {}) & 0xFF) == 0) {         // 6EB38D
                const u32 side = e.r32(s + 0x54);                       // 6EB39A
                if (e.r8(s + 0xC8) == 0) call_v(e, kEntityPoseRefreshWorld, s, {});   // 6EB3A1
                const u32 mark = e.local_mark();
                const u32 dist = e.local(4);                            // [esp+8] (the pushed ECX slot)
                const u32 a[2] = {2, dist};
                const u32 r = e.call(kFindNearestLandingSite, s + 0xFC, a, 2, RET_EAX, side).eax;   // 6EB3B5 (EDX = side)
                e.local_release(mark);
                if (r) {
                    call_v(e, kReportCaptureShip, e.r32(kWarningMgr), {0, s});   // 6EB3C8
                    e.wf(s + 0x1188, 0.0f);                             // 6EB3D0
                    found = true;
                }
            }
        }
    }
    if (!found) e.wf(s + 0x1188, e.rf(s + 0x1188) + fbits(dt));         // 6EB3DA fadd (float exact at PC24 and PC53)
    if (e.rf(s + 0x1188) > 2.0f) e.wf(s + 0x1188, 0.0f);                // 6EB3F2
}

}  // namespace ue
