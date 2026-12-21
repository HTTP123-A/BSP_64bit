#ifdef X64_PORT
#include "own/camera_input/lens.h"
#endif
// phy_port2.h - luot 2 cua port_physics_1211 (11/12/2026): ham nong con lai (tau idle actors, may phong, lan dat
// may bay, gioi han dieu khien, HUD tau). Dich tu ma may bsp_vanilla.exe (capstone). Kiem theo NGUONG. CHUA THU trong game.
#pragma once
#include "phy_math.h"
#include "../../../entry_x64/common/motion_kernel.h"   // motk::R

namespace phy {

// vector<bool> 32-bit cua exe: +0 so bit, +8 first (u32 word*), +0xC last. 48F930 + 48F230 (operator[] co kiem).
template <class E> bool bitvec_at(E& e, u32 bv, u32 i) {
    if (e.r32(bv + 8) > e.r32(bv + 0xC)) invalid_param(e);
    if (i >= e.r32(bv)) invalid_param(e);
    u32 w = e.r32(bv + 8) + (i >> 5) * 4;
    return (e.r32(w) & (1u << (i & 31))) != 0;
}
// vector<T> 32-bit kieu {?, first(+4), last(+8)} hoac {first, last} tuy chu: kiem chi so nhu exe (_SCL_SECURE).
template <class E> u32 vec_elem(E& e, u32 first_addr, u32 i, u32 sz_shift) {
    u32 b = e.r32(first_addr);
    if (!b || i >= ((e.r32(first_addr + 4) - b) >> sz_shift)) invalid_param(e);
    return e.r32(first_addr) + (i << sz_shift);
}

// ------------------------------------------------------------------ tau: thuy thu dung tren boong (idle actors)
// 00491950 ShipIdleActor_Instantiate(i) thiscall ret 4. actors = vector<Actor*> +74h; co "ngoi" = vector<bool> +28h;
// nha may +44h (dung) / +54h (ngoi); hoat anh ngoi +64h (8 byte); vi tri = class(+538h).+6ECh vector 64 byte.
template <class E> void ship_idle_actor_instantiate(E& e, u32 s, u32 i) {
    u32 slot = vec_elem(e, s + 0x74, i, 2);
    bool sit = bitvec_at(e, s + 0x28, i);
    if (e.r32(slot) == 0) {
        u32 fac = e.r32(vec_elem(e, sit ? s + 0x54 : s + 0x44, i, 2));
        e.w32(slot, vc(e, fac, 8));
        u32 ship = e.r32(s + 0x20);
        u32 arr = e.r32(ship + 0x538) + 0x6EC;
        u32 pt = vec_elem(e, arr + 4, i, 6);
        vc(e, e.r32(slot), 0x98, {ship, e.r32(ship + 0x30), pt});
        vc(e, e.r32(slot), 0x114, {s});
        vc(e, e.r32(slot), 0xA0);
        if (sit) {
            u32 an = vec_elem(e, s + 0x64, i, 3);
            call_v(e, ::game::exe::fn::soldier::plays, e.r32(slot), {an, 1, 0});
        }
        vc(e, e.r32(slot), 0x11C);
    }
    vc(e, e.r32(slot), 0xD8);
}

// 00494F30 ShipIdleActors_Update (thiscall, ret). Moi thuy thu i (co "an" +80h = vector<bool> bo qua): diem i cua
// class bien doi theo ma tran tau (+74h, 4 thanh phan, chia w) so voi camera (game+1ED4h, vi tri +FCh). Gan hon
// 300/game.+19FCh.+1C4h -> Instantiate(i); xa -> huy (vcall +114h(0), Kill(2) 926D90, o = 0).
template <class E> void ship_idle_actors_update(E& e, u32 s) {
    u32 ship = e.r32(s + 0x20);
    e.w8(s + 0x94, 1);
    u32 g = e.r32(gGame);
    u32 arr = e.r32(ship + 0x538) + 0x6EC;
    u32 cam = e.r32(g + 0x1ED4);
    if (e.r8(cam + 0xC8) == 0) call_v(e, ::game::exe::fn::entity::refreshWorld, cam, {});
    for (u32 i = 0; (i32)i < (i32)e.r32(s + 0x24); ++i) {
        if (bitvec_at(e, s + 0x80, i)) continue;
        u32 m = e.r32(s + 0x20) + 0x74;
        u32 p = vec_elem(e, arr + 4, i, 6) + 0x30;
        const double vx = e.rf(p), vy = e.rf(p + 4), vz = e.rf(p + 8);
        float r[4];
        for (int j = 0; j < 4; ++j)
            r[j] = (float)(vy * e.rf(m + 0x10 + 4 * j) + vx * e.rf(m + 4 * j) + vz * e.rf(m + 0x20 + 4 * j) +
                           1.0 * e.rf(m + 0x30 + 4 * j));
        float inv = (float)(1.0 / r[3]);
        float wx = (float)((double)r[0] * inv), wy = (float)((double)r[1] * inv), wz = (float)((double)inv * r[2]);
        float dx = (float)((double)wx - e.rf(cam + 0xFC)), dy = (float)((double)wy - e.rf(cam + 0x100)),
              dz = (float)((double)wz - e.rf(cam + 0x104));
        u32 gg = e.r32(gGame);
#ifdef X64_PORT
        float t = (float)(300.0 / optics::atAddress(e.r32(gg + 0x19FC)).angle);
#else
        float t = (float)(300.0 / e.rf(e.r32(gg + 0x19FC) + 0x1C4));
#endif
        float d2 = (float)((double)dy * dy + (double)dx * dx + (double)dz * dz);
        float t2 = (float)((double)t * t);
        if (t2 > d2) {
            call_v(e, ::game::exe::fn::ships::BSP_ShipIdleActor_Instantiate, s, {i});   // qua exe (adapter co the hook rieng)
            continue;
        }
        u32 slot = vec_elem(e, s + 0x74, i, 2);
        u32 a = e.r32(slot);
        if (a) {
            vc(e, a, 0x114, {0});
            call_v(e, ::game::exe::fn::entity::remove, e.r32(slot), {2});
            e.w32(slot, 0);
        }
    }
}

// ------------------------------------------------------------------ HUD tau (screen 45)
// 0064A960 HudShipScreen45_UpdateFormationIcon (thiscall). Unit +184h; icon +F8h (vt +34h Show, +88h SetFrame).
template <class E> void hud_ship_formation_icon(E& e, u32 h) {
    u32 u = e.r32(h + 0x184);
    if (!u) return;
    if (vcb(e, u, 0x5C, {8}) || e.r32(e.r32(h + 0x184) + 0x284) == 0) {
        vc(e, e.r32(h + 0xF8), 0x34, {0});
        return;
    }
    vc(e, e.r32(h + 0xF8), 0x34, {1});
    u32 icon = e.r32(h + 0xF8), vt = e.r32(icon);
    u = e.r32(h + 0x184);
    // 7788D0 Unit_FormationLeader (khong doi so): exe day truoc (1.0f, 0) cho vcall +88h(flag, 0, 1.0f) phia sau
    u32 ld = call_i(e, ::game::exe::fn::entity::leaderOf, u, {});
    call_v(e, e.r32(vt + 0x88), e.r32(h + 0xF8), {ld != u ? 1u : 0u, 0, fu(1.0f)});
}

// 0064AAD0 HudShipScreen45_UpdateDirIcon -> st0 (gia tri banh lai da chuan hoa). Ban hybrid exe VA 9 byte o day
// (rudder_patch: icon banh lai) -> adapter KHONG hook ham nay; 64AE20 goi qua exe.
template <class E> float hud_ship_dir_icon(E& e, u32 h) {
    float a = -e.rf(e.r32(h + 0x184) + 0x984);
    float v;
    if (a > 0.05) {
        float t = (float)(((double)a - 0.05000000074505806) / 0.94999999925494194);
        v = t > 1.0f ? 1.0f : t;
    } else if (-0.05000000074505806 > a) {
        float t = (float)(((double)a + 0.05000000074505806) / 0.94999999925494194);
        v = -1.0f > t ? -1.0f : t;
    } else {
        v = 0.0f;
    }
    float out = 0.0f;
    if (v != 0.0f) {
        float w = v > 0.0f ? 10.0f : -10.0f;
        out = (float)((double)w * 3.1415927410125732 / 180.0 + (double)v * 0.2967059810956319);
    }
    float y = (float)(6.2831854820251465 - out);
    u32 ic = e.r32(h + 0x50);
    vc(e, ic, 0x44, {fu(y)});
    return v;
}

// 0064AE20 HudShipScreen45_ApplyUnit (thiscall). Doc bang Lua global (CE5880)[class.+70h].(CF5C88) (bool) -> hien
// icon +40h; muc +44h = kep01((unit.+980h + 0.5) / 1.5); cac nut ngu loi/bom/doi hinh.
template <class E> void hud_ship_apply_unit(E& e, u32 h) {
    u32 mk = e.local_mark();
    u32 lg = e.local(0x14), l1 = e.local(0x14), l2 = e.local(0x14), lt = e.local(0x14), lb = e.local(0x14);
    u32 g = e.r32(gGame);
    u32 glob = call_i(e, ::game::exe::fn::lua::globals, g + 0x1A0C, {lg});
    call_i(e, ::game::exe::fn::lua::byName, glob, {l1, ::game::exe::var::text::VehicleClass});
    call_v(e, ::game::exe::fn::lua::end, lg, {});
    call_v(e, ::game::exe::fn::luaObject::construct, l2, {});
    u32 idx = e.r32(e.r32(e.r32(h + 0x184) + 0x538) + 0x70);
    u32 t = call_i(e, ::game::exe::fn::lua::byIndex, l1, {lt, idx});
    call_v(e, ::game::exe::fn::mission::valueAssign, l2, {t});
    call_v(e, ::game::exe::fn::lua::end, lt, {});
    call_i(e, ::game::exe::fn::lua::byName, l2, {lb, ::game::exe::var::text::NoRepairGUI});
    u32 show = 1;
    if ((call_i(e, ::game::exe::fn::luaObject::isBoolean, lb, {}) & 0xFF) && (call_i(e, ::game::exe::fn::mission::yesNo, lb, {}) & 0xFF) == 1) show = 0;
    vc(e, e.r32(h + 0x40), 0x34, {show});
    float lv = (float)(((double)e.rf(e.r32(h + 0x184) + 0x980) + 0.5) / 1.5);
    float v = 0.0f > lv ? 0.0f : (lv > 1.0f ? 1.0f : lv);
    e.wf(h + 0x44, v);
    e.w8(e.r32(h + 0x78) + 0x18, 0);
    e.w8(e.r32(h + 0x7C) + 0x18, 0);
    e.w8(e.r32(h + 0x80) + 0x18, 0);
    e.wf(h + 0x128, (float)call_d(e, ::game::exe::fn::ships::BSP_HudShipScreen45_UpdateDirIcon, h, {}));     // qua exe: hybrid va rudder_patch o day
    e.wf(h + 0x12C, 0.0f);
    call_v(e, ::game::exe::fn::planes::BSP_HudShipScreen45_UpdateThrottleIndicator, h, {fu(0.0f)});
    u32 u = e.r32(h + 0x184);
    e.w8(h + 0x105, (i32)e.r32(e.r32(u + 0x538) + 0xC8) > 0 ? 1 : 0);
    e.w8(h + 0x107, call_i(e, ::game::exe::fn::weapons::BSP_Unit_TorpedoBarrelCount, u, {}) != 0 ? 1 : 0);
    u32 a = 0;
    if (e.r8(h + 0x105) == 0) a = e.call(::game::exe::fn::hud::iconOfUnit, e.r32(h + 0x184), nullptr, 0, RET_EAX, 0).eax == 0x16 ? 1u : 0u;
    e.w8(h + 0x106, (u8)a);
    vc(e, e.r32(h + 0x54), 0x34, {(e.r8(h + 0x105) || a) ? 1u : 0u});
    u32 r = vc(e, e.r32(h + 0x54), 0x88, {e.r8(h + 0x106) ? 1u : 0u, 0, fu(1.0f)});
    // "xor al, al" giu 3 byte cao cua eax (ket qua vcall truoc)
    u32 b = (e.r8(h + 0x105) || e.r8(h + 0x106)) ? 1u : (r & 0xFFFFFF00u);
    r = vc(e, e.r32(h + 0x68), 0x34, {b});
    b = (e.r8(h + 0x105) || e.r8(h + 0x106)) ? 1u : (r & 0xFFFFFF00u);
    vc(e, e.r32(h + 0x6C), 0x34, {b});
    if (!e.r8(h + 0x105) && !e.r8(h + 0x106) && vcb(e, e.r32(h + 0x184), 0x5C, {8})) {
        u32 n = call_i(e, ::game::exe::fn::weapons::BSP_Unit_CountBombPlatformChildren, e.r32(h + 0x184), {});
        u32 f = (n & 0xFFFFFF00u) | (n != 0 ? 1u : 0u);
        e.w8(h + 0x104, (u8)f);
        vc(e, e.r32(h + 0x54), 0x34, {f});
        vc(e, e.r32(h + 0x54), 0x88, {2, 0, fu(1.0f)});
        vc(e, e.r32(h + 0x68), 0x34, {e.r8(h + 0x104)});
        vc(e, e.r32(h + 0x6C), 0x34, {e.r8(h + 0x104)});
    }
    vc(e, e.r32(h + 0x58), 0x34, {e.r8(h + 0x107)});
    vc(e, e.r32(h + 0x70), 0x34, {e.r8(h + 0x107)});
    vc(e, e.r32(h + 0x74), 0x34, {e.r8(h + 0x107)});
    hud_ship_formation_icon(e, h);
    call_v(e, ::game::exe::fn::lua::end, lb, {});
    call_v(e, ::game::exe::fn::lua::end, l2, {});
    call_v(e, ::game::exe::fn::lua::end, l1, {});
    e.local_release(mk);
}

// ------------------------------------------------------------------ may phong (catapult)
// 006EC240 MCatapult_PoseLaunchingPlane (thiscall). Nut +3BCh (quay Y theo -+4B4h), +3C8h (quay X theo -+4B8h): giu
// vi tri cuc bo (B6DB60 +30h), dat ma tran quay (vt +38h) roi vi tri (vt +2Ch). Khong co +3C8h: nut +3BCh = RX*RY.
// May bay dang phong (+4A8h.+3D0h, trang thai +900h == 3): M = T(0, cls.+E8h, +4CCh)*RX*RY, + (+A4h..+ACh), vt +88h.
template <class E> void catapult_pose_plane(E& e, u32 s) {
    u32 mk = e.local_mark();
    u32 mb = e.local(64), pb = e.local(16);

    u32 n1 = e.r32(s + 0x3BC);
    if (n1) {
        u32 n2 = e.r32(s + 0x3C8);
        if (n2) {
            V3 pos = rv(e, call_i(e, ::game::exe::fn::ship::movePeriscope, n1, {}) + 0x30);
            wm(e, mb, rot_y(-e.rf(s + 0x4B4)));
            vc(e, e.r32(s + 0x3BC), 0x38, {mb});
            wv(e, pb, pos);
            vc(e, e.r32(s + 0x3BC), 0x2C, {pb});
            pos = rv(e, call_i(e, ::game::exe::fn::ship::movePeriscope, e.r32(s + 0x3C8), {}) + 0x30);
            wm(e, mb, rot_x(-e.rf(s + 0x4B8)));
            vc(e, e.r32(s + 0x3C8), 0x38, {mb});
            wv(e, pb, pos);
            vc(e, e.r32(s + 0x3C8), 0x2C, {pb});
        } else {
            V3 pos = rv(e, call_i(e, ::game::exe::fn::ship::movePeriscope, n1, {}) + 0x30);
            M4 ry = rot_y(-e.rf(s + 0x4B4)), rx = rot_x(-e.rf(s + 0x4B8));
            u32 node = e.r32(s + 0x3BC);
            u32 fn = vfn(e, node, 0x38);
            wm(e, mb, mul(rx, ry));
            call_v(e, fn, e.r32(s + 0x3BC), {mb});
            wv(e, pb, pos);
            vc(e, e.r32(s + 0x3BC), 0x2C, {pb});
        }
    }
    u32 pl = e.r32(s + 0x4A8);
    if (pl) {
        u32 ctl = e.r32(pl + 0x3D0);
        if (ctl && e.r32(ctl + 0x900) == 3) {
            M4 m = identity();
            m.m[12] = 0.0f;
            m.m[13] = e.rf(e.r32(s + 0x3F4) + 0xE8);
            m.m[14] = e.rf(s + 0x4CC);
            M4 ry = rot_y(-e.rf(s + 0x4B4)), rx = rot_x(-e.rf(s + 0x4B8));
            m = mul(mul(m, rx), ry);
            m.m[12] = (float)((double)e.rf(s + 0xA4) + m.m[12]);
            m.m[13] = (float)((double)e.rf(s + 0xA8) + m.m[13]);
            m.m[14] = (float)((double)e.rf(s + 0xAC) + m.m[14]);
            wm(e, mb, m);
            u32 c2 = e.r32(e.r32(s + 0x4A8) + 0x3D0);
            vc(e, c2, 0x88, {mb});
        }
    }
    e.local_release(mk);
}

// ------------------------------------------------------------------ may bay: lan dat / gioi han dieu khien
// NativeString {len(+0), ptr(+4)}; giai phong = pool 419CC0 / BD1510(ptr, len+1, 1) (ban inline cua exe).
template <class E> void native_string_free_inline(E& e, u32 str) {
    u32 p = e.r32(str + 4);
    if (!p) return;
    u32 pool = call_i(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, p, {});
    call_v(e, ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {p, e.r32(str) + 1, 1});
}
// [+DECh]: neu +45h != 1 -> +45h = +4Ch = 1; neu +4Ch -> +11h = 1 (bat banh xe).
template <class E> void plane_gear_flag(E& e, u32 p) {
    u32 a = e.r32(p + 0xDEC);
    if (e.r8(a + 0x45) != 1) { e.w8(a + 0x45, 1); e.w8(a + 0x4C, 1); }
    if (e.r8(a + 0x4C)) e.w8(a + 0x11, 1);
}

// 007CBFA0 Plane_GroundRollStep(dt) thiscall ret 4.
template <class E> void plane_ground_roll_step(E& e, u32 p, float dt) {
    call_v(e, ::game::exe::fn::planes::lookForSite, p, {fu(dt)});
    if (!e.r8(p + 0x904)) plane_gear_flag(e, p);
    if (e.r8(p + 0x5D)) {
        u8 c0c = e.r8(p + 0xC0C);
        e.wf(p + 0xC44, (float)((double)e.rf(p + 0xC44) - dt));
        if (!c0c) {
            float v = e.rf(p + 0xC44);
            e.wf(p + 0xC44, 5.0f > v ? v : 5.0f);
        }
        if (!(0.0f < e.rf(p + 0xC44))) {
            u32 g = e.r32(gGame);
            if (!g) return;
            u32 role = e.r32(g + 0x1FE4);
            if (role != 0 && role != 1) return;
            u32 mk = e.local_mark();
            u32 str = e.local(8);
            call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, str, {::game::exe::var::text::explosion});
            vc(e, p, 0x194, {str, 0});
            native_string_free_inline(e, str);
            e.local_release(mk);
            return;
        }
    }
    e.w8(p + 0xC0C, (!e.r8(p + 0x904) && e.r32(p + 0x900) != 5) ? 1 : 0);
    u32 x = e.r32(p + 0x9D4);
    if (!x || !e.r8(x + 0x360)) {
        float v = e.rf(p + 0xB1C);
        u32 t = call_i(e, ::game::exe::fn::settings::tuning, 0, {});
        u8 m = v > e.rf(t + 0x18C) ? 1 : 0;
        e.w8(p + 0xC0C, e.r8(p + 0xC0C) & m);
    }
    u32 r = vc(e, p, 0x1EC, {fu(dt)});
    call_v(e, ::game::exe::fn::render::BSP_PlaneFlight_GroundRollLaw, p + 0xAB0, {fu(dt), (r & 0xFFFFFF00u) | (e.r32(p + 0x900) == 2 ? 1u : 0u)});
    if (e.r8(p + 0x904)) {
        u32 a = e.r32(p + 0xBF4);
        if (a && (a = e.r32(a + 4)) != 0 && vcb(e, e.r32(a + 0x3C), 0x38, {p})) call_v(e, ::game::exe::fn::models::BSP_Plane_ActuatorCRetract, p, {});
    } else {
        plane_gear_flag(e, p);
    }
    if (e.r32(p + 0x900) == 5) return;
    float hgt = (float)((double)e.rf(p + 0xBFC) - e.rf(e.r32(p + 0x538) + 0x1FC));
    if (net_role(e) != 2 && hgt > 0.80000001192092896 && e.rf(p + 0xACC) > 0.10000000149011612) {
        u32 mk = e.local_mark();
        u32 msg = call_i(e, ::game::exe::fn::planes::BSP_SessionMessage_ConstructPlaneTakeoff, e.local(0x24), {});
        call_v(e, ::game::exe::fn::message::sendToHost, p, {msg, 1, 0});
        e.local_release(mk);
        return;
    }
    if (e.r8(p + 0xBF8)) return;
    u32 a = e.r32(p + 0xBF4);
    if (a && (a = e.r32(a + 4)) != 0 && vcb(e, e.r32(a + 0x7C), 0x5C, {9})) {
        u32 mk = e.local_mark();
        u32 msg = call_i(e, ::game::exe::fn::planes::BSP_SessionMessage_ConstructPlaneTakeoff, e.local(0x24), {});
        call_v(e, ::game::exe::fn::message::sendToHost, p, {msg, 1, 0});
        e.local_release(mk);
        return;
    }
    if (net_role(e) != 2 && !e.r8(p + 0xBF8)) e.w8(p + 0xC01, 2);
}

inline float clamp_ss(float v, float lo, float hi) {     // comiss lo > v ? lo : (v > hi ? hi : v) (NaN giu)
    return lo > v ? lo : (v > hi ? hi : v);
}

// 007CAF10 Plane_LimitAndResetControls(dt) thiscall ret 4. Dong ho chay may +C3Ch, chay/hong dong co (+C14h, +C10h),
// kep truc dieu khien +9E4h..+9F4h, do lech truc +BE8h..+BF0h, dat lai khi dang do (+C39h/+C36h).
template <class E> void plane_limit_reset_controls(E& e, u32 p, float dt) {
    if (e.r8(p + 0x5D) || e.r8(p + 0x5E)) e.wf(p + 0xC3C, (float)((double)dt + e.rf(p + 0xC3C)));
    if (net_role(e) != 2) {
        if (!(call_i(e, ::game::exe::fn::shared::fn_7D7A80, p + 0xAB0, {}) & 0xFF)) {
            float c14 = e.rf(p + 0xC14);
            if (c14 >= 0.0f) {
                if ((double)e.rf(p + 0xC3C) * 2.0 > c14) call_v(e, ::game::exe::fn::planes::BSP_PlaneEngineList_StopAll, p + 0xC98, {});
                if ((i32)e.r32(e.r32(p + 0x538) + 0x140) > 0) {
                    float a = e.rf(p + 0xC3C), b = e.rf(p + 0xC14);
                    bool fire;
                    if (a > b) fire = true;
                    else {
                        float c10 = e.rf(p + 0xC10);
                        fire = c10 > 0.0f && ((double)a - c10) > (-(double)b * 0.60000002384185791);
                    }
                    if (fire) {
                        e.wf(p + 0xC14, -1.0f);
                        if (!(call_i(e, ::game::exe::fn::planes::BSP_PlaneEngineList_AnyBurning, p + 0xC98, {}) & 0xFF)) {
                            u32 mk = e.local_mark();
                            u32 str = e.local(8);
                            call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, str, {::game::exe::var::text::enginefire});
                            vc(e, p, 0x194, {str, 0});
                            call_v(e, ::game::exe::fn::other::BSP_NativeString_DestroyStorage, str, {});
                            e.local_release(mk);
                        }
                        call_v(e, ::game::exe::fn::planes::BSP_PlaneEngineList_StopAll, p + 0xC98, {});
                    }
                }
            }
        }
        float c10 = e.rf(p + 0xC10);
        if (c10 > 0.0f && e.rf(p + 0xC3C) > c10 &&
            (double)e.rf(::game::exe::var::data::data_E1873C) >= (double)(i32)e.r32(::game::exe::var::data::data_E186E8)) {
            e.wf(p + 0xC10, -1.0f);
            u32 mk = e.local_mark();
            u32 str = e.local(8);
            call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, str, {::game::exe::var::text::explosion});
            vc(e, p, 0x194, {str, 0});
            native_string_free_inline(e, str);
            e.local_release(mk);
            return;
        }
    }
    for (u32 o : {0x9E4u, 0x9E8u, 0x9ECu}) e.wf(p + o, clamp_ss(e.rf(p + o), -1.0f, 1.0f));
    for (u32 o : {0x9F0u, 0x9F4u}) e.wf(p + o, clamp_ss(e.rf(p + o), 0.0f, 1.0f));
    call_v(e, ::game::exe::fn::planes::keepInput, p, {});
    auto absx = [](float x) { return x > 0.0f ? x : -0.0f - x; };
    float t = (float)((double)absx(e.rf(p + 0xBB8)) - e.rf(p + 0xBCC));
    e.wf(p + 0xBE8, clamp_ss(t, 0.0f, 1.0f));
    t = (float)((double)absx(e.rf(p + 0xBB4)) - e.rf(p + 0xBD0));
    e.wf(p + 0xBEC, clamp_ss(t, 0.0f, 1.0f));
    t = (float)((double)e.rf(p + 0xBBC) - e.rf(p + 0xBD4));
    e.wf(p + 0xBF0, clamp_ss(t, 0.0f, 1.0f));
    if (!e.r8(p + 0xC39) && !e.r8(p + 0xC36)) return;
    if (vcb(e, p + 0x72C, 0x38)) {
        if (e.r8(p + 0xC39)) { e.wf(p + 0x9F0, 0.0f); e.wf(p + 0xBBC, 0.0f); }
        e.wf(p + 0x9F4, 0.0f);
        e.wf(p + 0xBC0, 0.0f);
        return;
    }
    if (net_role(e) != 2) {
        u32 st = e.r32(p + 0x900);
        if ((st == 4 || st == 5) && (double)1.38888896f > call_d(e, vfn(e, p, 0x38), p, {})) e.w8(p + 0xC01, 2);
    }
    u8 c39 = e.r8(p + 0xC39);
    float v = c39 ? 0.2f : (e.r8(p + 0xC37) ? 0.8f : -0.8f);
    e.wf(p + 0x9E4, v); e.wf(p + 0xBB0, v);
    e.wf(p + 0x9E8, 0.0f); e.wf(p + 0xBB4, 0.0f);
    e.wf(p + 0x9EC, 0.0f); e.wf(p + 0xBB8, 0.0f);
    float w = c39 ? 0.00999999978f : 0.300000012f;
    e.wf(p + 0x9F0, w); e.wf(p + 0xBBC, w);
    e.wf(p + 0x9F4, 0.2f); e.wf(p + 0xBC0, 0.2f);
}

// ------------------------------------------------------------------ camera thuyen truong
// 0042B260 Geometry_NormalizeVectorWithFloor (ecx = v, tai cho): |v| <= sqrt(1e-10) -> chia 1e-5.
// What an x87 register holds after one operation: 24 bits on the game thread, 53 on the job threads. Without it the stored dword is off by one bit now and
// then: [camera64] mode=1 showed it in the sway of the captain (+3F8, +3FC).
struct Reg { const bool bits24 = pc_mode() == PC24; double operator()(double v) const { return bits24 ? motk::R(v) : v; } };
inline float dot_x87(V3 a, V3 b) { const Reg r; return (float)r(r(r((double)a.x * b.x) + r((double)a.y * b.y)) + r((double)a.z * b.z)); }
inline M4 mul_x87(const M4& a, const M4& b) {   // 413920
    const Reg r; M4 o;
    for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j) {
        const float* p = a.m + 4 * i;
        o.m[4 * i + j] = (float)r(r(r(r((double)p[1] * b.m[4 + j]) + r((double)p[0] * b.m[j])) + r((double)p[2] * b.m[8 + j])) + r((double)p[3] * b.m[12 + j]));
    }
    return o;
}
inline V3 norm_floor(V3 v) {
    float l2 = dot_x87(v, v);
    float l = l2 > 1e-10 ? (float)std::sqrt((double)l2) : (float)1.0000000000000001e-05;
    return {(float)((double)v.x / l), (float)((double)v.y / l), (float)((double)v.z / l)};
}
// 0042B2F0 Vector3_LengthFloatThreshold
inline float len_float_thr(V3 v) {
    float l2 = dot_x87(v, v);
    return l2 > 1e-10 ? (float)std::sqrt((double)l2) : 0.0f;
}
template <class E> void copy_mat_x87(E& e, u32 d, u32 s) { for (u32 i = 0; i < 16; ++i) e.w32(d + 4 * i, x87copy(e.r32(s + 4 * i))); }

// 00432ED0 ShipCaptainCamera_Update(dt) thiscall ret 4. Camera +2B8h (ma tran), tau +3ACh, goc quay +384h/+388h,
// do nghieng loc +3F8h/+3FCh, khoang cach +3A4h. Ham con (exe): 42DCD0 UpdateFocus, 42D2E0 goc truc, 438AA0 cong goc,
// 42D5A0 dat huong, 424C40 GameSettings, 42C610 zoom, 4329D0 rung + xuat pose.
template <class E> void ship_captain_cam_update(E& e, u32 s, float dt) {
    u32 eaxv = e.r32(s + 0x3E8);
    if (eaxv) { eaxv -= 1; e.w32(s + 0x3E8, eaxv); }
    u32 u = e.r32(s + 0x3AC);
    if (u) {
        float k = (float)((double)dt + dt);
        k = 1.0f > k ? k : 1.0f;
        float a = e.rf(s + 0x3FC);
        const Reg r;
        double T = r(r((double)e.rf(u + 0x984) * e.rf(u + 0x980)) * 3.0);
        float n = (float)r(r(r(T - a) * k) + a);
        e.wf(s + 0x3FC, n);
        float b = e.rf(s + 0x3F8);
        e.wf(s + 0x3F8, (float)r(r(r((double)n - b) * k) + b));
    }
    call_v(e, ::game::exe::fn::camera::BSP_CameraMover_UpdateFocus, s, {fu(dt), (eaxv & 0xFFFFFF00u) | (e.r32(s + 0x3F4) == 0 ? 1u : 0u)});
    u = e.r32(s + 0x3AC);
    if (u && !e.r8(s + 0x400)) {
        u32 cls = e.r32(u + 0x538);
        u32 mk = e.local_mark();
        u32 cam = s + 0x2B8;
        if (e.r32(s + 0x3F4) == 0 && e.r8(u + 0x5D)) {
            e.w32(s + 0x3F4, 1);
            if (!e.r8(u + 0xC8)) call_v(e, ::game::exe::fn::entity::refreshWorld, u, {});
            u32 o1 = e.local(16), o2 = e.local(16), o3 = e.local(16);
            const u32 a2[2] = {o2, o3};
            e.call(::game::exe::fn::matrix::extractNormalizedBasisAngles, u + 0xCC, a2, 2, RET_VOID, o1);
            float h = e.rf(o2);
            e.wf(s + 0x384, (float)call_d(e, ::game::exe::fn::math::addWrappedAngle, 0, {fu(e.rf(s + 0x384)), fu(-0.0f - h)}));
        }
        if (!e.r8(u + 0xC8)) call_v(e, ::game::exe::fn::entity::refreshWorld, u, {});
        float px = e.rf(u + 0xFC), pz = e.rf(u + 0x104), py = e.rf(cls + 0x548);
        if (e.r32(s + 0x3F4) == 0) {
            if (!e.r8(u + 0xC8)) call_v(e, ::game::exe::fn::entity::refreshWorld, u, {});
            u32 fwd = e.local(16);
            e.wf(fwd, e.rf(u + 0xEC)); e.wf(fwd + 4, 0.0f); e.wf(fwd + 8, e.rf(u + 0xF4));
            call_v(e, ::game::exe::fn::other::BSP_Matrix_SetForwardUpAndOrthonormalize, cam, {fwd, ::game::exe::var::data::data_F8758C});
            M4 m = mul_x87(rot_y(-0.0f - e.rf(s + 0x384)), rm(e, cam));
            wm(e, cam, m);
            float d = e.rf(s + 0x3F8);
            px = (float)((double)px - (float)((double)m.m[0] * d));
            py = (float)((double)py - (float)((double)m.m[1] * d));
            pz = (float)((double)pz - (float)((double)d * m.m[2]));
        } else {
            wm(e, cam, rot_y(-0.0f - e.rf(s + 0x384)));
        }
        float x388 = e.rf(s + 0x388);
        if (0.0f > x388) wm(e, cam, mul_x87(rot_x(-0.0f - x388), rm(e, cam)));
        V3 V = rv(e, cam + 0x20);
        u = e.r32(s + 0x3AC);
        if (!e.r8(u + 0xC8)) call_v(e, ::game::exe::fn::entity::refreshWorld, u, {});
        V3 W = norm_floor({e.rf(u + 0xEC), 0.0f, e.rf(u + 0xF4)});
        float dt1 = dot_x87(W, V);
        V3 Vp = {(float)((double)W.x * dt1), (float)((double)W.y * dt1), (float)((double)W.z * dt1)};
        V3 up = rv(e, ::game::exe::var::data::data_F8758C);
        float d2 = dot_x87(V, up);
        V3 Q = {(float)((double)up.x * d2), (float)((double)up.y * d2), (float)((double)d2 * up.z)};
        V3 R = {(float)((double)Q.x + Vp.x), (float)((double)Q.y + Vp.y), (float)((double)Q.z + Vp.z)};
        V3 Ev = {(float)((double)V.x - R.x), (float)((double)V.y - R.y), (float)((double)V.z - R.z)};
        float f = e.rf(call_i(e, ::game::exe::fn::settings::get, 0, {}) + 0x454);
        float a1 = (float)((double)e.rf(cls + 0x53C) * f);
        Vp = {(float)((double)Vp.x * a1), (float)((double)Vp.y * a1), (float)((double)a1 * Vp.z)};
        float a2 = (float)((double)e.rf(cls + 0x544) * f);
        Q = {(float)((double)Q.x * a2), (float)((double)Q.y * a2), (float)((double)a2 * Q.z)};
        float a3 = (float)((double)f * e.rf(cls + 0x540));
        Ev = {(float)((double)Ev.x * a3), (float)((double)Ev.y * a3), (float)((double)a3 * Ev.z)};
        R = {(float)((double)Ev.x + Q.x), (float)((double)Ev.y + Q.y), (float)((double)Ev.z + Q.z)};
        V3 O = {(float)((double)R.x + Vp.x), (float)((double)R.y + Vp.y), (float)((double)R.z + Vp.z)};
        float g = e.rf(call_i(e, ::game::exe::fn::settings::get, 0, {}) + 0x450);
        e.wf(s + 0x3A4, len_float_thr({(float)((double)O.x * g), 0.0f, (float)((double)g * O.z)}));
        px = (float)((double)px - O.x);
        py = (float)((double)py - O.y);
        pz = (float)((double)pz - O.z);
        x388 = e.rf(s + 0x388);
        if (x388 >= 0.0f) wm(e, cam, mul_x87(rot_x(-0.0f - x388), rm(e, cam)));
        e.wf(s + 0x2E8, px); e.wf(s + 0x2EC, py); e.wf(s + 0x2F0, pz);
        copy_mat_x87(e, s + 0x2F8, cam);
        call_v(e, ::game::exe::fn::camera::BSP_CameraMover_ApplyZoom, s, {});
        e.local_release(mk);
    }
    if (e.r8(s + 0x380)) {
        copy_mat_x87(e, s + 0x74, s + 0x2B8);
        call_v(e, ::game::exe::fn::camera::BSP_CameraMover_ApplyShakeAndPublishPose, s, {fu(dt)});
    }
    e.w8(s + 0x400, 0);
}

// ------------------------------------------------------------------ mat phang (plane = nx, ny, nz, d)
// 00419440 Vector3f_Length: binh phuong lam tron float tung so hang roi cong.
template <class E> float vec3_length_419440(E& e, u32 v) {
    float xx = (float)((double)e.rf(v) * e.rf(v)), yy = (float)((double)e.rf(v + 4) * e.rf(v + 4));
    float zz = (float)((double)e.rf(v + 8) * e.rf(v + 8));
    float l2 = (float)((double)xx + yy + zz);
    return (float)std::sqrt((double)l2);
}
// 00B650B0 Plane_Normalize (ecx = plane, tai cho) -> eax = plane. |n| <= 0 (hoac NaN) -> nhan 0.
template <class E> u32 plane_normalize(E& e, u32 p) {
    float l = vec3_length_419440(e, p);
    float inv = l > 0.0f ? (float)(1.0 / l) : 0.0f;
    for (u32 i = 0; i < 4; ++i) e.wf(p + 4 * i, (float)((double)e.rf(p + 4 * i) * inv));
    return p;
}
// 00B999F0 Plane_IntersectSegment(out, a, b) thiscall ret 0Ch -> eax = out. out = a + (b - a) * ea / (ea - eb),
// ea = n.a - d, eb = n.b - d.
template <class E> u32 plane_intersect_segment(E& e, u32 pl, u32 out, u32 a, u32 b) {
    // luot 5: lam tron tung phep x87 theo PC cua luong goi (PC24 -> float). Hoi quy PC24 n=1000 bat 1 ca ea ~ eb
    // (huy so) lech 6e-4 khi tich vo huong tinh ca bang double.
    auto X = [](double v) { return pc_mode() == PC24 ? (double)(float)v : v; };
    const double nx = e.rf(pl), ny = e.rf(pl + 4), nz = e.rf(pl + 8), d = e.rf(pl + 0xC);
    const double ax = e.rf(a), ay = e.rf(a + 4), az = e.rf(a + 8);
    const float da = (float)X(X(X(ax * nx) + X(ay * ny)) + X(az * nz));
    const float ea = (float)X((double)da - d);
    const double bx = e.rf(b), by = e.rf(b + 4), bz = e.rf(b + 8);
    const float dx = (float)X(bx - ax), dy = (float)X(by - ay), dz = (float)X(bz - az);
    const float db = (float)X(X(X(by * ny) + X(bx * nx)) + X(bz * nz));
    const float eb = (float)X((double)db - d);
    const float t = (float)X((double)ea / X((double)ea - eb));
    const float ox = (float)X((double)dx * t), oy = (float)X((double)dy * t), oz = (float)X((double)t * dz);
    e.wf(out, (float)X(ax + ox));
    e.wf(out + 4, (float)X(ay + oy));
    e.wf(out + 8, (float)X(az + oz));
    return out;
}
// 00B9A8A0 Plane_IntersectSegmentCrossingHeight(a, b, out) thiscall ret 0Ch -> al. Doan a-b cat do cao d (+0Ch)
// theo truc y va |a.y - b.y| > 1.1 -> out = giao diem (B999F0), 1; khong thi 0.
template <class E> u32 plane_intersect_crossing(E& e, u32 pl, u32 a, u32 b, u32 out) {
    float h = e.rf(pl + 0xC), ay = e.rf(a + 4), by = e.rf(b + 4);
    auto absq = [](float q) { return q > 0.0f ? q : -0.0f - q; };
    bool hit = false;
    if (ay > h && h > by && absq((float)((double)ay - by)) > 1.10000002f) hit = true;
    else if (h > ay && by > h && absq((float)((double)ay - by)) > 1.10000002f) hit = true;
    if (!hit) return 0;
    u32 mk = e.local_mark();
    u32 tmp = e.local(16);
    plane_intersect_segment(e, pl, tmp, a, b);
    for (u32 i = 0; i < 3; ++i) e.w32(out + 4 * i, x87copy(e.r32(tmp + 4 * i)));
    e.local_release(mk);
    return 1;
}
// 00B99C80 ProjectedGrid_IntersectClipRayWithWaterPlane(out, x, y, M) ret 10h -> eax = out. r1 = (x, y, -1, 1)*M,
// r2 = (x, y, 1, 1)*M; out = r1 + (r2 - r1) * (-r1.y / (r2.y - r1.y)) (4 thanh phan).
template <class E> u32 grid_clip_ray_water(E& e, u32 out, float x, float y, u32 m) {
    auto xf = [&](double vz, float r[4]) {
        for (int j = 0; j < 4; ++j)
            r[j] = (float)((double)y * e.rf(m + 0x10 + 4 * j) + (double)x * e.rf(m + 4 * j) + vz * e.rf(m + 0x20 + 4 * j) +
                           1.0 * e.rf(m + 0x30 + 4 * j));
    };
    float r1[4], r2[4], D[4];
    xf(-1.0, r1);
    xf(1.0, r2);
    for (int j = 0; j < 4; ++j) D[j] = (float)((double)r2[j] - r1[j]);
    float t = (float)(-(double)r1[1] / D[1]);
    float o[4] = {(float)((double)D[0] * t), (float)((double)D[1] * t), (float)((double)D[2] * t), (float)((double)t * D[3])};
    for (int j = 0; j < 4; ++j) e.wf(out + 4 * j, (float)((double)r1[j] + o[j]));
    return out;
}

// ------------------------------------------------------------------ HUD tau (screen 46 / nhom nhin)
constexpr u32 gHud = ::game::exe::var::view;   // HudManager*: +4Ch ong nhom, +50h man 2E
// 0064A400 HudShipView_UpdateViewInput(dt) thiscall ret 4.
template <class E> void hud_ship_view_input(E& e, u32 h, float dt) {
    call_v(e, ::game::exe::fn::binoculars::update, e.r32(e.r32(gHud) + 0x4C), {fu(dt)});
    if (!e.r32(h + 0x20)) return;
    u32 g = e.r32(gHud);
    u32 v = x87copy(e.r32(e.r32(g + 0x4C) + 0x38));
    call_v(e, ::game::exe::fn::weaponGroups::centre, e.r32(g + 0x50), {fu(0.5f), fu(0.5f), v});
}
// 0064D610 HudShipViewScreen46_Update(dt) thiscall ret 4. Phim 95h: tau dang chon (+1Ch) nhan lenh (E08F78 voi muc
// tieu 812960 neu IsKind(0Ch)) hoac gui message 148 qua session.
template <class E> void hud_ship_view46_update(E& e, u32 h, float dt) {
    if (!e.r8(h + 4) || !e.r32(h + 0x1C)) return;
    call_v(e, ::game::exe::fn::ships::BSP_HudShipView_UpdateViewInput, h, {fu(dt)});
    call_v(e, ::game::exe::fn::hud::BSP_HudUnitOrder_UpdateIntegratedControls, h, {fu(dt)});
    u32 g = e.r32(gHud);
    if (g && e.r32(g + 0x50)) call_v(e, ::game::exe::fn::weaponGroups::update, e.r32(g + 0x50), {});
    call_i(e, ::game::exe::fn::weapons::BSP_Unit_TorpedoStockTotal, e.r32(h + 0x1C), {});
    if (!(call_i(e, ::game::exe::fn::input::actionPressed, e.r32(gGame), {0x95}) & 0xFF)) return;
    if (!vcb(e, e.r32(h + 0x1C), 0x234, {0})) return;
    if (!(call_i(e, ::game::exe::fn::unit::isLocalPlayersRole, e.r32(h + 0x1C), {0}) & 0xFF)) return;
    u32 mk = e.local_mark();
    if (vcb(e, e.r32(h + 0x1C), 0x5C, {0xC})) {
        u32 tg = call_i(e, ::game::exe::fn::other::fn_812960, e.r32(h + 0x1C), {});
        if (tg) {
            // 465080 ret 8 (tg, 0.0f); so 1 day truoc do la doi so thu 3 cua 77D600
            u32 ct = call_i(e, ::game::exe::fn::planes::targetOfUnit, e.local(0x18), {tg, fu(0.0f)});
            call_v(e, ::game::exe::fn::unit::orderGiven, e.r32(h + 0x1C), {::game::exe::var::attackMoveOrder, ct, 1});
        }
    } else {
        u32 msg = call_i(e, ::game::exe::fn::sessionMessage148::construct, e.local(0x20), {});
        call_v(e, ::game::exe::fn::message::sendToHost, e.r32(h + 0x1C), {msg, 2, 0});
    }
    e.local_release(mk);
}

}  // namespace phy