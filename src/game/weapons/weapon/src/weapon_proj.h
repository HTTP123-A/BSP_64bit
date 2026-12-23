// weapon_proj.h - ngam/dan/ngu loi/bom/ten lua (fn 20..). Dich tu ma may exe (capstone, 11/12). Quy uoc nhu weapon_gun.h.
// CHUA THU TRONG GAME.
#pragma once
#include "weapon_math.h"
#include "weapon_gun.h"
#include "guns_core.h"     // wrap_angle_605070 (B5, khop bit)

namespace weapon {

enum : u32 {
    X_POSE_REFRESH_WORLD = ::game::exe::fn::entity::refreshWorld,      // thiscall(pose)
    X_MATRIX_AFFINE_INVERSE = ::game::exe::fn::math::invertAffine,   // fastcall(ecx = out M, edx = in M) - BuildOrthogonalScaledAffineInverse
    X_MSG_CONSTRUCT_BASE = ::game::exe::fn::message::construct,      // thiscall(msg, int type), ret 4
};

// 0x955630 BSP_Gun_SolveGravityArc: fastcall-ish (ecx = pose|0, edx = &dich, [esp+4] = &goc, speed, &pitch, &yaw; ret 10h)
// -> al = 1 neu co nghiem. Cung ban thap (nghiem nho) cua dan dao trong luc g = 9.81:
//   k = g*h^2 / (2 v^2), disc = h^2 - 4k(k + dy), pitch = atan((h - sqrt disc) / 2k); disc < 0 -> pitch = pi/4.
//   yaw = atan2(nx, nz) cua huong da chuan hoa. Neu co pose: doi huong sang khung local (ma tran nghich [pose+110h]).
//   Cuoi: yaw = -yaw, wrap ca 2 ve (-pi, pi].
template <class E>
inline bool solve_gravity_arc_955630(E& e, u32 pose, u32 tgt, u32 org, float speed, u32 pitch_out, u32 yaw_out) {
    // PC24 (luong device): moi phep lam tron float. PC53 (worker): gia tri trong thanh ghi x87 = double, chi FSTP dword
    // moi lam tron (harness --fpcw pc53: ban float lech 19/1000 mau o disc ~ triet tieu -> can ban double).
    const bool p53 = pc_mode() == PC53;
    const float dx = e.rf(tgt) - e.rf(org);
    const float dy = e.rf(tgt + 4) - e.rf(org + 4);
    const float dz = e.rf(tgt + 8) - e.rf(org + 8);
    const float h2 = p53 ? (float)((double)dz * dz + (double)dx * dx) : dz * dz + dx * dx;
    const float h = crt_sqrt(h2);
    V3 n;
    if (p53) {
        const float s2 = (float)(((double)dx * dx + (double)dy * dy) + (double)dz * dz);
        const float len = ((double)s2 > 1e-10) ? crt_sqrt(s2) : (float)1e-05;
        n = V3{dx / len, dy / len, dz / len};
    } else {
        n = normalize_floor_42b260(V3{dx, dy, dz});
    }
    e.wf(yaw_out, crt_atan2(n.x, n.z));
    float k, kp, disc;
    if (p53) {
        const double sp = speed;
        k = (float)(((double)h2 * 9.8100004196166992) / (sp * (sp + sp)));
        kp = (float)((double)k + dy);
        disc = (float)((double)h * h - ((double)k * 4.0) * kp);
    } else {
        const float num = (float)((double)h2 * 9.8100004196166992);   // qword 0xCF9058
        const float vv = speed + speed;
        k = num / (speed * vv);
        kp = k + dy;
        disc = h * h - (k * 4.0f) * kp;
    }
    bool ok;
    if (0.0f > disc) {
        e.wf(pitch_out, 0.785398185f);
        ok = false;
    } else {
        const float s = crt_sqrt(disc);
        const float r = p53 ? (float)(((double)h - s) / ((double)k + k)) : (h - s) / (k + k);
        e.wf(pitch_out, crt_atan(r));
        ok = true;
    }
    if (pose != 0) {
        const V3 d = dir_from_angles_4b4d80(e.rf(pitch_out), e.rf(yaw_out));
        if (e.r8(pose + 0x10C) == 0) {
            call_v(e, X_POSE_REFRESH_WORLD, pose, {});
            call_fc(e, X_MATRIX_AFFINE_INVERSE, pose + 0x110, pose + 0xCC, {}, RET_VOID);
            e.w8(pose + 0x10C, 1);
        }
        const V3 l = transform_dir_42d0d0(e, d, pose + 0x110, false);
        to_pitch_yaw_521370(e, l, pitch_out, yaw_out);
    }
    e.wf(yaw_out, -0.0f - e.rf(yaw_out));
    wrap_angle_605070(e, pitch_out);
    wrap_angle_605070(e, yaw_out);
    return ok;
}

// 0x954A10 BSP_GunAimMessage79_Construct (thiscall msg, 10 doi so; ret 28h) -> eax = msg.
// a: [0] u32 device id, [1..5] float (x,y,z, yaw, pitch), [6..8] byte, [9] u16 handle. pitch kep [-1.57, 1.57].
template <class E>
inline u32 gun_aim_msg79_construct_954a10(E& e, u32 msg, const u32* a) {
    call_v(e, X_MSG_CONSTRUCT_BASE, msg, {0x79u});
    e.w16(msg + 0x18, 0);
    e.w8(msg + 0x1A, 0);
    e.w32(msg + 4, 0);
    e.w32(msg + 0x1C, a[0]);
    e.w32(msg, ::game::exe::var::rdata::rdata_D032D0);
    e.w32(msg + 0x20, a[1]);
    e.w32(msg + 0x24, a[2]);
    e.w32(msg + 0x28, a[3]);
    e.w8(msg + 0x34, (u8)a[6]);
    e.w32(msg + 0x2C, a[4]);
    e.w32(msg + 0x30, a[5]);
    e.w8(msg + 0x35, (u8)a[7]);
    e.w8(msg + 0x36, (u8)a[8]);
    e.w16(msg + 0x38, (u16)a[9]);
    const float p = e.rf(msg + 0x30);
    if (-1.57000005f > p) e.wf(msg + 0x30, -1.57000005f);
    else if (p > 1.57000005f) e.wf(msg + 0x30, 1.57000005f);
    return msg;
}


// ------------------------------------------------------------------ ngu loi
enum : u32 {
    X_OBSERVER_UNREGISTER = ::game::exe::fn::entity::watchEnds,     // fastcall(ecx = doi tuong, edx = cap quan sat)
    X_OBSERVER_REGISTER = ::game::exe::fn::entity::watch,       // fastcall(ecx = doi tuong, edx = cap quan sat)
    X_RECON_ENSURE_SLOT = ::game::exe::fn::entity::knowledgeOf,       // thiscall(x) -> eax
    X_WATER_SAMPLE_HEIGHT = ::game::exe::fn::sea::waveHeight,     // thiscall(world, x, z; ret 8) -> st0
    X_MODIFIER_PRODUCT = ::game::exe::fn::sea::modifierProduct,        // thiscall(mods, int kind, unit; ret 8) -> st0
    G_GAME = ::game::exe::var::theGame,                    // con tro game; +19F0h = the gioi nuoc
    G_MODIFIERS_ON = ::game::exe::var::modifiersOn,            // byte
    G_MODIFIERS = ::game::exe::var::modifiers,               // con tro; +13Ch != 0 -> co modifier
};

template <class E>
inline void pose_refresh(E& e, u32 ent) {
    if (e.r8(ent + 0xC8) == 0) call_v(e, X_POSE_REFRESH_WORLD, ent, {});
}

// 0x852820 BSP_Entity_IsAboveDepthChargeDepth (thiscall ent) -> eax 0/1: y > ([1204h] + [1200h]) / 3.
template <class E>
inline bool above_depth_charge_depth_852820(E& e, u32 ent) {
    pose_refresh(e, ent);
    const float y = e.rf(ent + 0x100);
    const float avg = (float)((double)(e.rf(ent + 0x1204) + e.rf(ent + 0x1200)) / 3.0);
    return y > avg;
}

template <class E>
inline float clamp_sym(float d, float lim) {
    if (d > lim) d = lim;
    const float nl = -lim;
    if (nl > d) d = nl;
    return d;
}

// 0x856BB0 BSP_TorpedoProjectile_Steer (thiscall torp, float dt; ret 4). cls = [torp+314h].
//  1) cls[F0h] > 0: dong ho quet [518h] (chu ky [514h]); het chu ky va co [3BCh] -> quet danh sach muc tieu
//     (Recon slot +DE8h), chon muc tieu song (vt[5Ch](8)) gan nhat -> [510h] (dang ky Observer o +4FCh).
//  2) co muc tieu [510h]: huong toi muc tieu -> [46Ch] = yaw dich; neu cls[F4h] > 0, muc tieu song va duoi do sau
//     bom chim: xoay pitch (truc hang 0 cua [74h]) va yaw (truc [84h]) toi dich, gioi han cls[F4h]*dt / cls[F0h]*dt,
//     roi THOAT. Nguoc lai: xoay bang pitch hien tai (lam phang) roi sang 3).
//  3) giu do sau: [31Ch] += -(e*[480h] - [484h]*h)*dt (e = y - [47Ch], h = do cao nuoc), kep [-5, 5];
//     yaw toi [46Ch] gioi han cls[E8h] do/s (* modifier 0xF), xoay quanh [84h].
template <class E>
inline void torpedo_steer_856bb0(E& e, u32 t, float dt) {
    const u32 cls0 = e.r32(t + 0x314);
    const u32 m = e.local(0x40);
    const u32 pitch0 = m, yaw0 = m + 4, tpitch = m + 8, tyaw = m + 12;
    if (e.rf(cls0 + 0xF0) > 0.0f) {
        const float T = e.rf(t + 0x518);
        if (!(dt >= T)) {     // fcomi: NaN -> jb
            e.wf(t + 0x518, T - dt);
        } else {
            e.wf(t + 0x518, T + (e.rf(t + 0x514) - dt));
            if (e.r32(t + 0x3BC) != 0) {
                const u32 pair = t + 0x4FC;
                if (e.r32(t + 0x510) != 0) {
                    call_fc(e, X_OBSERVER_UNREGISTER, e.r32(t + 0x510), pair, {}, RET_VOID);
                    e.w32(pair + 0x14, 0);
                }
                const u32 slot = call_i(e, X_RECON_ENSURE_SLOT, e.r32(e.r32(t + 0x3BC) + 0x54), {});
                for (u32 node = e.r32(slot + 0xDE8); node != 0; node = e.r32(node + 4)) {
                    const u32 c = e.r32(e.r32(node + 8) + 4);
                    if ((call_i(e, vfn(e, c, 0x5C), c, {8u}) & 0xFF) == 0) continue;
                    bool take = true;
                    if (e.r32(t + 0x510) != 0) {
                        pose_refresh(e, t);
                        const u32 cur = e.r32(t + 0x510);
                        pose_refresh(e, cur);
                        const bool tdirty = e.r8(t + 0xC8) == 0;
                        const V3 a{e.rf(cur + 0xFC) - e.rf(t + 0xFC), e.rf(cur + 0x100) - e.rf(t + 0x100),
                                   e.rf(cur + 0x104) - e.rf(t + 0x104)};
                        if (tdirty) call_v(e, X_POSE_REFRESH_WORLD, t, {});
                        pose_refresh(e, c);
                        const V3 b{e.rf(c + 0xFC) - e.rf(t + 0xFC), e.rf(c + 0x100) - e.rf(t + 0x100),
                                   e.rf(c + 0x104) - e.rf(t + 0x104)};
                        take = length_sq_4193e0(a) > length_sq_4193e0(b);
                    }
                    if (!take) continue;
                    const u32 old = e.r32(pair + 0x14);
                    if (old == c) continue;
                    if (old != 0) call_fc(e, X_OBSERVER_UNREGISTER, old, pair, {}, RET_VOID);
                    e.w32(pair + 0x14, c);
                    call_fc(e, X_OBSERVER_REGISTER, c, pair, {}, RET_VOID);
                }
            }
        }
        if (e.r32(t + 0x510) != 0) {
            pose_refresh(e, t);
            to_pitch_yaw_521370(e, v3_load(e, t + 0xEC), pitch0, yaw0);
            pose_refresh(e, t);
            const u32 tg = e.r32(t + 0x510);
            pose_refresh(e, tg);
            const V3 d{e.rf(tg + 0xFC) - e.rf(t + 0xFC), e.rf(tg + 0x100) - e.rf(t + 0x100),
                       e.rf(tg + 0x104) - e.rf(t + 0x104)};
            to_pitch_yaw_521370(e, normalize_419510(d), tpitch, tyaw);
            e.wf(t + 0x46C, e.rf(tyaw));
            const u32 cls = e.r32(t + 0x314);
            bool home = e.rf(cls + 0xF4) > 0.0f;
            if (home) home = (call_i(e, vfn(e, e.r32(t + 0x510), 0x5C), e.r32(t + 0x510), {8u}) & 0xFF) != 0;
            if (home) home = !above_depth_charge_depth_852820(e, e.r32(t + 0x510));
            if (home) {
                float dp = sub_wrapped_438b10(e.rf(pitch0), e.rf(tpitch));
                dp = clamp_sym<E>(dp, e.rf(e.r32(t + 0x314) + 0xF4) * dt);
                rotate_basis_85e880(e, t + 0x74, t + 0x74, t + 0x74, dp);
                float dy = -sub_wrapped_438b10(e.rf(yaw0), e.rf(tyaw));
                dy = clamp_sym<E>(dy, e.rf(e.r32(t + 0x314) + 0xF0) * dt);
                rotate_basis_85e880(e, t + 0x74, t + 0x74, t + 0x84, dy);
                return;
            }
            rotate_basis_85e880(e, t + 0x74, t + 0x74, t + 0x74, e.rf(pitch0));
        }
    }
    // 3) do sau + yaw
    pose_refresh(e, t);
    pose_refresh(e, t);
    const u32 w = t + 0xCC;
    const u32 world = e.r32(e.r32(G_GAME) + 0x19F0);
    const float h = call_f(e, X_WATER_SAMPLE_HEIGHT, world, {e.r32(w + 0x30), e.r32(w + 0x38)});
    pose_refresh(e, t);
    const float err = e.rf(w + 0x34) - e.rf(t + 0x47C);
    const float v = -(err * e.rf(t + 0x480) - e.rf(t + 0x484) * h);
    float z = v * dt + e.rf(t + 0x31C);
    e.wf(t + 0x31C, z);
    z = e.rf(t + 0x31C);
    if (z >= 0.0f) { if (z > 5.0f) e.wf(t + 0x31C, 5.0f); }
    else if (-5.0f > z) e.wf(t + 0x31C, -5.0f);
    pose_refresh(e, t);
    const float fx = e.rf(w + 0x20), fz = e.rf(w + 0x28);
    const float tyw = e.rf(t + 0x46C);
    const float now = crt_atan2(fx, fz);
    float d = -sub_wrapped_438b10(now, tyw);
    float mod = 1.0f;
    if (e.r8(G_MODIFIERS_ON) != 0) {
        const u32 mods = e.r32(G_MODIFIERS);
        if (e.r32(mods + 0x13C) != 0) mod = call_f(e, X_MODIFIER_PRODUCT, mods, {0xFu, t});
    }
    const u32 cls = e.r32(t + 0x314);
    const float lim = (float)((float)((double)e.rf(cls + 0xE8) * 3.1415927410125732) / 180.0f) * mod;
    d = clamp_sym<E>(d, lim);
    rotate_basis_85e880(e, t + 0x74, t + 0x74, t + 0x84, d * dt);
}

// ------------------------------------------------------------------ bom / ngu loi / dan (batch 3, 11/12)
enum : u32 {
    X_DEVICE_ON_KILLED_LUA = ::game::exe::fn::device::isActive,     // thiscall(dev)
    X_UNIT_REMOVE_GUN = ::game::exe::fn::unit::removeGun,          // thiscall(unit, gun), ret 4
    X_ENTITY_AS_KIND08 = ::game::exe::fn::entity::asSubmarine,         // thiscall(ent) -> eax
    X_ENTITY_AS_KIND06 = ::game::exe::fn::entity::asShip,         // thiscall(ent) -> eax
    X_UNIT_CAST_SUBMARINE = ::game::exe::fn::entity::castSubmarine,      // thiscall(ent) -> eax
    X_SUB_PREDICT_DEPTH = ::game::exe::fn::entity::depthInFuture,        // thiscall(sub, float t), ret 4 -> st0
};
// 0x6E3FE0 BSP_MBombPlatform_HasRoundOfKind (thiscall plat, kind, bool loaded; ret 8) -> al.
template <class E>
inline bool bomb_platform_has_round_6e3fe0(E& e, u32 plat, u32 kind, u32 loaded) {
    for (u32 c = e.r32(plat + 0x48); c != 0; c = e.r32(c + 0x44))
        if ((call_i(e, vfn(e, c, 0x5C), c, {kind}) & 0xFF) != 0) return true;
    if ((loaded & 0xFF) == 0) return false;
    const u32 u = e.r32(plat + 0x3F0);
    if ((call_i(e, vfn(e, u, 0x1E4), u, {}) & 0xFF) == 0) return false;
    const u32 p = e.r32(plat + 0x3F8);
    if (p == 0 || e.r32(p + 0x34) == 0) return false;
    const u32 q = e.r32(p + 0x34);
    return (call_i(e, vfn(e, q, 8), q, {kind}) & 0xFF) != 0;
}
// 0x6E4060 BSP_MBombPlatform_LoadedOrdnance (thiscall plat, bool loaded; ret 4) -> eax = lop dan (con kind 2Ah -> [c+314h];
// loaded va slot [3F8h]+34h la kind 2Ah -> doi tuong do), khong co -> 0.
template <class E>
inline u32 bomb_platform_loaded_ordnance_6e4060(E& e, u32 plat, u32 loaded) {
    for (u32 c = e.r32(plat + 0x48); c != 0; c = e.r32(c + 0x44))
        if ((call_i(e, vfn(e, c, 0x5C), c, {0x2Au}) & 0xFF) != 0) return e.r32(c + 0x314);
    if ((loaded & 0xFF) == 0) return 0;
    const u32 u = e.r32(plat + 0x3F0);
    if ((call_i(e, vfn(e, u, 0x1E4), u, {}) & 0xFF) == 0) return 0;
    const u32 p = e.r32(plat + 0x3F8);
    if (p == 0 || e.r32(p + 0x34) == 0) return 0;
    const u32 q = e.r32(p + 0x34);
    if ((call_i(e, vfn(e, q, 8), q, {0x2Au}) & 0xFF) == 0) return 0;
    return e.r32(e.r32(plat + 0x3F8) + 0x34);
}
// 0x852350 BSP_Unit_CountBombPlatformChildren (thiscall unit) -> eax: so con vt[5Ch](25h).
template <class E>
inline u32 unit_count_bomb_platforms_852350(E& e, u32 unit) {
    u32 n = 0;
    for (u32 c = e.r32(unit + 0x48); c != 0; c = e.r32(c + 0x44))
        if ((call_i(e, vfn(e, c, 0x5C), c, {0x25u}) & 0xFF) != 0) ++n;
    return n;
}
// 0x729FA0 BSP_Gun_OnActivated (thiscall gun).
template <class E>
inline void gun_on_activated_729fa0(E& e, u32 gun) {
    call_v(e, X_DEVICE_ON_KILLED_LUA, gun, {});
    const u32 u = e.r32(gun + 0x3F0);
    if (u == 0) return;
    if (e.r8(u + 0x5D) == 0 && e.r8(u + 0x60) == 0) call_v(e, X_UNIT_REBUILD_WEAPON_INDEX, u, {});
    else call_v(e, X_UNIT_REMOVE_GUN, u, {gun});
}
// 0x810E90 BSP_Ship_CountLoadedTorpedoTubes (thiscall ship) -> eax: so nong (moi gun trong list [3ECh]) co
// thoi gian nap < FLT_MAX.
template <class E>
inline u32 ship_count_loaded_tubes_810e90(E& e, u32 ship) {
    u32 n = 0;
    for (u32 node = e.r32(ship + 0x3EC); node != 0; node = e.r32(node + 4)) {
        const u32 g = e.r32(node + 8);
        const i32 k = (i32)e.r32(g + 0x448);
        const u32 a = e.r32(g + 0x414);
        for (i32 i = 0; i < k; ++i)
            if (3.4028234663852886e+38 > (double)e.rf(a + 4u * (u32)i)) ++n;
    }
    return n;
}
// 0x42B2F0 BSP_Vector3_LengthFloatThreshold: |v|^2 > 1e-10 ? sqrt : 0.
inline float length_threshold_42b2f0(const V3& v) {
    const float s = (v.x * v.x + v.y * v.y) + v.z * v.z;
    return ((double)s > 1e-10) ? crt_sqrt(s) : 0.0f;
}
// 0x72C970 BSP_Gun_TorpedoSwimDepth (thiscall gun) -> st0. Ong phong tren tau ngam (gun cls[80h] == 7): do sau du doan
// cua tau ngam sau thoi gian ngu loi chay het khoang cach; khong ap dung -> -2.5.
template <class E>
inline float gun_torpedo_swim_depth_72c970(E& e, u32 gun) {
    const float kNo = -2.5f;
    const u32 u = e.r32(gun + 0x3F0);
    if (u == 0) return kNo;
    if ((call_i(e, vfn(e, u, 0x5C), u, {8u}) & 0xFF) == 0) return kNo;
    if (e.r32(gun + 0x39C) == 0) return kNo;
    if (e.r32(e.r32(gun + 0x3F4) + 0x80) != 7) return kNo;
    const u32 t = e.r32(gun + 0x39C);
    u32 sub = call_i(e, X_ENTITY_AS_KIND08, call_i(e, vfn(e, t, 0x44), t, {}), {});
    if (sub == 0) {
        const u32 k = call_i(e, X_ENTITY_AS_KIND06, e.r32(gun + 0x3F0), {});
        if (k == 0) return kNo;
        const u32 q = e.r32(k + 0x738);
        sub = call_i(e, X_UNIT_CAST_SUBMARINE, call_i(e, vfn(e, q, 0x2C), q, {}), {});
        if (sub == 0) return kNo;
    }
    const u32 cls = e.r32(e.r32(e.r32(gun + 0x3F4) + 0x74) + 0x34);
    if (cls == 0 || e.r32(cls + 8) != 0xA) return kNo;
    pose_refresh(e, gun);
    const V3 a = v3_load(e, gun + 0xFC);
    pose_refresh(e, sub);
    const V3 b = v3_load(e, sub + 0xFC);
    const float d = length_threshold_42b2f0(V3{b.x - a.x, b.y - a.y, b.z - a.z});
    const float tt = d / e.rf(cls + 0xE4);
    return call_f(e, X_SUB_PREDICT_DEPTH, sub, {bitsf(tt)});
}
// 0x7C0F40 BSP_Plane_BombLoadFactor (thiscall plane) -> st0. Bom dau tien (plat->vt[210h](2Ah, 0)):
// f = Interp(0 -> 1, 0.8 -> cls[15Ch], plat->vt[214h]()); [BC8h] -> f *= cls[608h].
template <class E>
inline float plane_bomb_load_factor_7c0f40(E& e, u32 pl) {
    float f = 1.0f;
    for (i32 i = 0; i < (i32)e.r32(pl + 0x994); ++i) {
        const u32 p = e.r32(pl + 0x974 + 4u * (u32)i);
        if ((call_i(e, vfn(e, p, 0x210), p, {0x2Au, 0u}) & 0xFF) == 0) continue;
        const u32 q = e.r32(pl + 0x974 + 4u * (u32)i);
        const u32 cls = e.r32(pl + 0x538);
        const float x = call_f(e, vfn(e, q, 0x214), q, {});
        f = interp_clamped_419010(0.0f, 1.0f, 0.800000012f, e.rf(cls + 0x15C), x);
        break;
    }
    if (e.r8(pl + 0xBC8) != 0) f = e.rf(e.r32(pl + 0x538) + 0x608) * f;
    return f;
}

// 0x814390 BSP_UnitInstance_CountOwnTorpedoesThreatening (thiscall unit, filter|0; ret 4) -> eax: ngu loi trong danh sach
// the gioi ([[E188A8h]+19CCh]: so [21Ch], dau [220h]) dang chay ((e+310h)->vt[38h]()), cua unit ([e+4F8h]) va
// filter->vt[1D0h](e) neu co filter.
template <class E>
inline u32 unit_count_own_torpedoes_814390(E& e, u32 unit, u32 filter) {
    const u32 lst = e.r32(e.r32(G_GAME) + 0x19CC);
    u32 node = e.r32(lst + 0x220);
    i32 n = (i32)e.r32(lst + 0x21C);
    u32 cnt = 0;
    if (n <= 0) return 0;
    do {
        const u32 t = e.r32(node + 8);
        const u32 sub = t + 0x310;
        if ((call_i(e, vfn(e, sub, 0x38), sub, {}) & 0xFF) != 0 && e.r32(t + 0x4F8) == unit) {
            if (filter == 0 || (call_i(e, vfn(e, filter, 0x1D0), filter, {t}) & 0xFF) != 0) ++cnt;
        }
        node = e.r32(node + 4);
    } while (--n != 0);
    return cnt;
}

// ------------------------------------------------------------------ dan: effect bay (0x6E7250)
enum : u32 {
    X_POINTFX_SET_WORLD_POINT = ::game::exe::fn::shot::touchWater,     // thiscall(fx, V3*), ret 4
    X_POINTFX_SET_WORLD_MATRIX = ::game::exe::fn::shot::splash,    // thiscall(fx, M44*), ret 4
    X_REFPTR_COPY = ::game::exe::fn::shared::fn_440490,                 // thiscall(slot, RefPtr*), ret 4 (copy-construct)
    X_POINTFX_CREATE_FROM_MATRIX = ::game::exe::fn::effect::startAtMatrix,  // ecx = &out, edx = mgr, (RefPtr theo gia tri, M*, u8, 0), ret 10h -> eax
    X_REFPTR_ASSIGN = ::game::exe::fn::effect::keepEffect,               // thiscall(dst, src*), ret 4
    X_REFPTR_RELEASE = ::game::exe::fn::planes::releaseEffect,              // thiscall(slot)
    X_EFFECT_UPDATE_CHILDREN = ::game::exe::fn::other::BSP_Effect_UpdateChildren,      // thiscall(fx, float, x), ret 8
};
// MOD [shell_trails] (own/weapons/shell_trails.h): the trail by kind and calibre of the round; builds without own/ code take the class's trail.
extern "C" unsigned shell_trail_kind(unsigned flight);
extern "C" inline unsigned shell_trail_none(unsigned) { return 0; }
#if defined(_M_X64)
#pragma comment(linker, "/alternatename:shell_trail_kind=shell_trail_none")
#else
#pragma comment(linker, "/alternatename:_shell_trail_kind=_shell_trail_none")
#endif
// 0x6E7250 BSP_bullet_update_effects (thiscall b, x; ret 4).
//  - (b+170h)->vt[2Ch]() != 0 (dan da trung?): effect diem [194h] dat tai diem local [19Ch] qua ma tran the gioi cua
//    entity [23Ch], [fx+54h] = ent->vt[38h](), [fx+68h..70h] = huong ent (+ECh), [fx+2Ch] = 0.
//  - nguoc lai co effect vet [198h]: |(vx, vz)|^2 > 0.0005 -> ma tran = ma tran ent voi hang 2 = van toc [178h] (truc giao
//    lai), vi tri = ent pos + v*[27Ch]; khong thi chi dat diem.
//  - chua co effect va [278h]: tao tu class [174h]+40h (hoac +44h neu [1CCh]) theo ma tran ent+74h.
template <class E>
inline void bullet_update_effects_6e7250(E& e, u32 b, u32 x) {
    (void)x;
    const u32 st = b + 0x170;
    if (call_i(e, vfn(e, st, 0x2C), st, {}) != 0) {
        if (e.r32(b + 0x194) == 0) return;
        const u32 s = e.r32(b + 0x23C);
        pose_refresh(e, s);
        const u32 mk = e.local_mark();
        const u32 pt = e.local(16);
        v3_store(e, pt, transform_point_4142e0(e, v3_load(e, b + 0x19C), s + 0xCC));
        call_v(e, X_POINTFX_SET_WORLD_POINT, e.r32(b + 0x194), {pt});
        e.local_release(mk);
        const u32 fx = e.r32(b + 0x194);
        e.wf(fx + 0x54, call_f(e, vfn(e, s, 0x38), s, {}));
        pose_refresh(e, s);
        const u32 fx2 = e.r32(b + 0x194);
        e.w32(fx2 + 0x68, e.r32(s + 0xEC));
        e.w32(fx2 + 0x6C, e.r32(s + 0xF0));
        e.w32(fx2 + 0x70, e.r32(s + 0xF4));
        e.w32(fx2 + 0x2C, 0);
        return;
    }
    const u32 slot = b + 0x198;
    if (e.r32(slot) != 0) {
        const float vx = e.rf(b + 0x178), vy = e.rf(b + 0x17C), vz = e.rf(b + 0x180);
        const float h = vz * vz + vx * vx;
        const u32 mk = e.local_mark();
        if ((double)h > 0.00050000002374872565) {
            const u32 s = e.r32(b + 0x23C);
            pose_refresh(e, s);
            const u32 M = e.local(64);
            for (u32 i = 0; i < 16; ++i) e.w32(M + 4 * i, e.r32(s + 0xCC + 4 * i));
            v3_store(e, M + 0x20, V3{vx, vy, vz});
            orthonormalize_rows_85dc80(e, M);
            const float k = e.rf(b + 0x27C);
            const V3 o{k * e.rf(b + 0x178), e.rf(b + 0x17C) * k, k * e.rf(b + 0x180)};
            const u32 s2 = e.r32(b + 0x23C);
            pose_refresh(e, s2);
            v3_store(e, M + 0x30, V3{e.rf(s2 + 0xFC) + o.x, e.rf(s2 + 0x100) + o.y, e.rf(s2 + 0x104) + o.z});
            call_v(e, X_POINTFX_SET_WORLD_MATRIX, e.r32(slot), {M});
        } else {
            const float k = e.rf(b + 0x27C);
            const V3 o{e.rf(b + 0x178) * k, e.rf(b + 0x17C) * k, k * e.rf(b + 0x180)};
            const u32 s2 = e.r32(b + 0x23C);
            pose_refresh(e, s2);
            const u32 pt = e.local(16);
            v3_store(e, pt, V3{e.rf(s2 + 0xFC) + o.x, e.rf(s2 + 0x100) + o.y, e.rf(s2 + 0x104) + o.z});
            call_v(e, X_POINTFX_SET_WORLD_POINT, e.r32(slot), {pt});
        }
        e.local_release(mk);
        return;
    }
    if (e.r8(b + 0x278) == 0) return;
    const u8 alt = e.r8(b + 0x1CC);
    const u32 cls = e.r32(b + 0x174);
    if (alt == 0) {
        if (e.r32(cls + 0x40) == 0) return;
    } else if (e.r32(cls + 0x44) == 0) {
        return;
    }
    { unsigned (*volatile keep)(unsigned) = &shell_trail_none; (void)keep; }   // the fallback must exist for the linker
    const u32 own = shell_trail_kind(st);                     // MOD: 0 the class's trail, 1 none (flag cleared), else a counted description
    if (own == 1) { e.w8(b + 0x278, 0); return; }
    const u32 mgr = e.r32(e.r32(G_GAME) + 0x19EC);
    const u32 by = e.r8(b + 0x1B4);
    const u32 mat = e.r32(b + 0x23C) + 0x74;
    const u32 mk = e.local_mark();
    const u32 arg = e.local(4), tmp = e.local(16);
    if (own) e.w32(arg, own);                                  // MOD: its user is the one the copy would have taken
    else call_v(e, X_REFPTR_COPY, arg, {cls + (alt ? 0x44u : 0x40u)});
    const u32 r = call_fc(e, X_POINTFX_CREATE_FROM_MATRIX, tmp, mgr, {e.r32(arg), mat, by, 0u}, RET_EAX);
    call_v(e, X_REFPTR_ASSIGN, slot, {r});
    call_v(e, X_REFPTR_RELEASE, tmp, {});
    e.local_release(mk);
    const u32 fx = e.r32(slot);
    if (fx != 0) call_v(e, X_EFFECT_UPDATE_CHILDREN, fx, {0u, e.r32(e.r32(G_GAME) + 0x19FC)});
}

template <class E>
inline int weapon_call_proj(int fn, E& e, u32 self, const u32* a, int n, u32* eax, float* st0) {
    (void)st0;
    auto U = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(U(i)); };
    switch (fn) {
    case 20: *eax = solve_gravity_arc_955630(e, self, U(0), U(1), F(2), U(3), U(4)) ? 1u : 0u; return 0;
    case 21: { u32 b[10]; for (int i = 0; i < 10; ++i) b[i] = U(i); *eax = gun_aim_msg79_construct_954a10(e, self, b); return 0; }
    case 22: torpedo_steer_856bb0(e, self, F(0)); return 0;
    case 23: *eax = above_depth_charge_depth_852820(e, self) ? 1u : 0u; return 0;
    case 24: *eax = bomb_platform_has_round_6e3fe0(e, self, U(0), U(1)) ? 1u : 0u; return 0;
    case 25: *eax = bomb_platform_loaded_ordnance_6e4060(e, self, U(0)); return 0;
    case 26: *eax = unit_count_bomb_platforms_852350(e, self); return 0;
    case 27: gun_on_activated_729fa0(e, self); return 0;
    case 28: *eax = ship_count_loaded_tubes_810e90(e, self); return 0;
    case 29: *st0 = gun_torpedo_swim_depth_72c970(e, self); return 0;
    case 30: *st0 = plane_bomb_load_factor_7c0f40(e, self); return 0;
    case 31: *eax = unit_count_own_torpedoes_814390(e, self, U(0)); return 0;
    case 32: bullet_update_effects_6e7250(e, self, U(0)); return 0;
    default: return 1;
    }
}

}  // namespace weapon
