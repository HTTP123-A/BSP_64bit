// weapon_more.h - luot 2 (11/12): ham weapon dich tu ma may exe (capstone, asm\<addr>_*.asm), fn 52..
// Quy uoc nhu weapon_gun.h: template<class E> tren Env guns (dia chi 32-bit), ham con chua port qua e.call.
// CHUA THU TRONG GAME.
#pragma once
#include "weapon_math.h"
#include "weapon_gun.h"
#include "weapon_proj.h"

namespace weapon {

enum : u32 {
    X_CRT_INVALID_PARAM = ::game::exe::fn::crt::invalidParameter,       // _invalid_parameter_noinfo (vector at() ngoai bien) - exe khong tro ve
    X_PARTICLE_LOCK_GET = ::game::exe::fn::effect::lockOwner,       // cdecl() -> eax = singleton; [eax+4] = CRITICAL_SECTION* (co the 0)
    X_NODE_PREPEND_CHILD = ::game::exe::fn::node::addChild,      // thiscall(node, child), ret 4
    X_VEC12_AT = ::game::exe::fn::weapons::fn_4181A0,                // thiscall(vec, idx), ret 4 -> eax = &begin[idx] (phan tu 12 byte)
    IAT_ENTER_CS = ::game::exe::var::imports::enterCriticalSection,              // [IAT] stdcall(cs)  (EnterCriticalSection)
    IAT_LEAVE_CS = ::game::exe::var::imports::leaveCriticalSection,              // [IAT] stdcall(cs)
    IAT_INTERLOCKED_INC = ::game::exe::var::imports::interlockedIncrement,       // [IAT] stdcall(long*) -> eax
    IAT_INTERLOCKED_DEC = ::game::exe::var::imports::interlockedDecrement,       // [IAT] stdcall(long*) -> eax
    G_MOD_ON = ::game::exe::var::modifiersOn,                  // byte: bat modifier
    G_MODS = ::game::exe::var::modifiers,                    // con tro bang modifier
    G_IDENTITY_M44 = ::game::exe::var::data::data_E1AE30,            // 16 float ma tran don vi
    G_PLAYER_UNIT = ::game::exe::var::playerObject,             // con tro don vi nguoi choi
};

// std::vector<T*>::operator[] co kiem bien (0x728110 va inline): begin = [v+4], end = [v+8].
template <class E>
inline u32 vec_at_728110(E& e, u32 v, u32 idx) {
    const u32 b = e.r32(v + 4);
    if (b == 0 || !(idx < (u32)((i32)(e.r32(v + 8) - b) >> 2))) call_v(e, X_CRT_INVALID_PARAM, 0, {});
    return e.r32(v + 4) + idx * 4;
}

// Nha RefPtr tam: neu p != 0 va InterlockedDecrement(p+4) == 0 -> p->vt[0]().
template <class E>
inline void refptr_release_tmp(E& e, u32 p) {
    if (p == 0) return;
    if (call_i(e, e.r32(IAT_INTERLOCKED_DEC), 0, {p + 4}) == 0) call_v(e, vfn(e, p, 0), p, {});
}
// Chep RefPtr vao o doi so: tra gia tri o (= p) sau khi InterlockedIncrement(p+4) neu p != 0.
template <class E>
inline u32 refptr_copy_arg(E& e, u32 p) {
    if (p != 0) call_i(e, e.r32(IAT_INTERLOCKED_INC), 0, {p + 4});
    return p;
}

// ------------------------------------------------------------------ 0x72CF00 BSP_Gun_SetBarrelReloadTimer
// thiscall(gun, idx, float t, bool both; ret 0Ch).
//  t < FLT_MAX -> t /= modifier(8) (neu bat). [414h][idx] = t (va [418h][idx] neu both).
//  Vector hieu ung nong [3E0h] (begin +4, end +8):
//    t > 0: xoa hieu ung o idx (vt[4](1)) -> 0.
//    t <= 0 / NaN: neu o trong -> khoa particle, tao hieu ung moi tu class [3F4h]+C8h (vt[8](0, 1.0)),
//                  gan diem neo [3F4h]+98h[idx], gan vao node [3CCh], InterlockedIncrement, mo khoa.
template <class E>
inline void gun_set_barrel_reload_timer_72cf00(E& e, u32 gun, u32 idx, float t, u32 both) {
    if (3.40282347e+38f > t) {
        float mul = 1.0f;
        const u32 mods = e.r32(G_MODS);
        if (e.r8(G_MOD_ON) != 0 && e.r32(mods + 0xE8) != 0)
            mul = call_f(e, X_MODIFIER_PRODUCT, mods, {8u, e.r32(gun + 0x3F0)});
        t = t / mul;
    }
    e.wf(e.r32(gun + 0x414) + idx * 4, t);
    if ((u8)both != 0) e.wf(e.r32(gun + 0x418) + idx * 4, t);
    const u32 v = gun + 0x3E0;
    const u32 b = e.r32(gun + 0x3E4);
    if (b == 0) return;
    if (((i32)(e.r32(v + 8) - b) >> 2) == 0) return;
    if (t > 0.0f) {
        if (!(idx < (u32)((i32)(e.r32(v + 8) - b) >> 2))) call_v(e, X_CRT_INVALID_PARAM, 0, {});
        if (e.r32(e.r32(v + 4) + idx * 4) == 0) return;
        const u32 p = vec_at_728110(e, v, idx);
        const u32 o = e.r32(p);
        if (o == 0) return;
        call_v(e, vfn(e, o, 4), o, {1u});
        e.w32(p, 0);
        return;
    }
    if (!(idx < (u32)((i32)(e.r32(v + 8) - b) >> 2))) call_v(e, X_CRT_INVALID_PARAM, 0, {});
    if (e.r32(e.r32(v + 4) + idx * 4) != 0) return;
    const u32 lk = e.r32(call_i(e, X_PARTICLE_LOCK_GET, 0, {}) + 4);
    if (lk != 0) {
        call_v(e, e.r32(IAT_ENTER_CS), 0, {lk});
        e.w32(lk + 0x18, e.r32(lk + 0x18) + 1);
    }
    const u32 fac = e.r32(e.r32(gun + 0x3F4) + 0xC8);
    const u32 p = vec_at_728110(e, v, idx);
    e.w32(p, call_i(e, vfn(e, fac, 8), fac, {0u, bitsf(1.0f)}));
    const u32 fx = e.r32(e.r32(vec_at_728110(e, v, idx)) + 0xC);
    const u32 slot = e.r32(fx) + 0x2C;
    const u32 anc = call_i(e, X_VEC12_AT, e.r32(gun + 0x3F4) + 0x98, {idx});
    call_v(e, e.r32(slot), fx, {anc});
    call_v(e, X_NODE_PREPEND_CHILD, e.r32(gun + 0x3CC), {e.r32(e.r32(vec_at_728110(e, v, idx)) + 0xC)});
    call_i(e, e.r32(IAT_INTERLOCKED_INC), 0, {e.r32(e.r32(vec_at_728110(e, v, idx)) + 0xC) + 4});
    if (lk != 0) {
        e.w32(lk + 0x18, e.r32(lk + 0x18) - 1);
        call_v(e, e.r32(IAT_LEAVE_CS), 0, {lk});
    }
}

// ------------------------------------------------------------------ 0x72F830 BSP_Gun_SpawnShotAndEffects
// thiscall(gun, a1, const float* pos, a3, bool flag; ret 10h). eff = [gun+3F8h] (bo hieu ung cua class).
//  - dang ban ([454h]): hieu ung nong sung [eff+10h] (tao/cap nhat ma tran [47Ch]) + vt[200h] cua don vi;
//    hieu ung lap [eff+18h] bat/tat theo "nguoi choi so huu".
//  - khoi dan [eff+0Ch] (tao moi, byte +9 = 1, SetMix), vt[200h](gun, fx).
//  - kind 2/3/4/6: [unit+6F8h] = rand(0.075, 0.225); kind 7: [unit+6FCh] = GunClass_ValueForTargetKind.
//  - nguoi choi so huu: hieu ung camera [eff+14h] tai vi tri camera; rung camera [eff+1Ch].
//  - vong dan [440h]/[444h] (bit 1 = co vet), tao dan qua vt[1E0h] (huong) + CreateProjectile 0x72BF10
//    (cls[CCh] > 1: chum CCh vien quanh huong, ban kinh cls[D0h]); vt[5Ch](24h) -> message S_T_GUN_FIRE.
enum : u32 {
    X_POINTFX_CREATE_WITH_PARENT = ::game::exe::fn::effect::startOnNode,  // fastcall(ecx = &out, edx = parent node, ref, M*, 1, 0, 0) ret 14h -> eax
    X_POINTFX_CREATE_FROM_M = ::game::exe::fn::effect::startAtMatrix,       // fastcall(ecx = &out, edx = mgr, ref, M*, 0, 0) ret 10h -> eax
    X_REFPTR_ASSIGN_G = ::game::exe::fn::effect::keepEffect,             // thiscall(slot, src*), ret 4
    X_GUNFX_SET_MIX = ::game::exe::fn::gunEffectSet::setMix,               // thiscall(fx, float), ret 4
    X_POINTFX_SET_REL_MATRIX = ::game::exe::fn::effect::moveEffect,      // thiscall(fx, M*), ret 4
    X_GUN_START_LOOPED_FX = ::game::exe::fn::gun::startFeel,         // thiscall(eff, gun), ret 4
    X_GUN_STOP_LOOPED_FX = ::game::exe::fn::gun::stopLoopedEffect,          // thiscall(eff, gun), ret 4
    X_GAME_SETTINGS = ::game::exe::fn::settings::get,               // () -> eax
    X_GUNCLASS_VALUE_FOR_KIND = ::game::exe::fn::gun::torpedoPauseFor,     // thiscall(settings, unit), ret 4 -> st0
    X_TARGET_ADD_SHAKE = ::game::exe::fn::effect::shakeCamera,            // thiscall(cam, float), ret 4
    X_MATRIX_LOOK_AT = ::game::exe::fn::cameraInput::lookAt,              // fastcall(ecx = &outM, edx = &eye, dir*, up.x, up.y, up.z) ret 10h
    X_MATRIX_TRANSPOSE = ::game::exe::fn::other::BSP_Matrix4x4_TransposeInPlace_006fdd00,            // thiscall(M)
    X_GUN_CREATE_PROJECTILE = ::game::exe::fn::gun::createShot,       // thiscall(gun, a1, shot*, flag), ret 0Ch
};

template <class E>
inline u32 ident_with_pos(E& e, u32 M, float x, float y, float z) {
    for (int i = 0; i < 16; ++i) e.w32(M + 4 * i, e.r32(G_IDENTITY_M44 + 4 * i));
    e.wf(M + 0x30, x);
    e.wf(M + 0x34, y);
    e.wf(M + 0x38, z);
    return M;
}

template <class E>
inline void gun_spawn_shot_and_effects_72f830(E& e, u32 gun, u32 a1, u32 pos, u32 a3, u32 flag) {
    const u32 mk = e.local_mark();
    u32 ws = e.r32(gun + 0x1AC);
    if (ws == 8 && (call_i(e, vfn(e, gun, 0x5C), gun, {0x21u}) & 0xFF) != 0) ws = e.r32(e.r32(gun + 0x3F0) + 0x1B0);
    const bool own = ws == e.r32(e.r32(G_GAME) + 0x18EC);
    const u32 M = e.local(0x40);
    const u32 out = e.local(0x10);
    if (e.r8(gun + 0x454) != 0) {
        u32 eff = e.r32(gun + 0x3F8);
        if (e.r32(eff + 0x10) != 0) {
            ident_with_pos(e, M, e.rf(pos), e.rf(pos + 4), e.rf(pos + 8));
            const u32 slot = gun + 0x47C;
            if (e.r32(slot) == 0) {
                const u32 parent = e.r32(gun + 0x3CC);
                const u32 ref = refptr_copy_arg(e, e.r32(eff + 0x10));
                const u32 r = call_fc(e, X_POINTFX_CREATE_WITH_PARENT, out, parent, {ref, M, 1u, 0u, 0u});
                call_v(e, X_REFPTR_ASSIGN_G, slot, {r});
                refptr_release_tmp(e, e.r32(out));
                const float mix = e.r8(e.r32(gun + 0x3F0) + 0x6B4) != 0 ? 0.0f : 1.0f;
                call_v(e, X_GUNFX_SET_MIX, e.r32(slot), {bitsf(mix)});
            } else {
                call_v(e, X_POINTFX_SET_REL_MATRIX, e.r32(slot), {M});
            }
            const u32 u = e.r32(gun + 0x3F0);
            call_v(e, vfn(e, u, 0x200), u, {gun, 0u});
        }
        eff = e.r32(gun + 0x3F8);
        if (e.r32(eff + 0x18) != 0) {
            if (own) {
                if (e.r8(gun + 0x470) == 0) {
                    call_v(e, X_GUN_START_LOOPED_FX, eff, {gun});
                    e.w8(gun + 0x470, 1);
                }
            } else if (e.r8(gun + 0x470) != 0) {
                call_v(e, X_GUN_STOP_LOOPED_FX, eff, {gun});
                e.w8(gun + 0x470, 0);
            }
        }
    }
    {
        const u32 eff = e.r32(gun + 0x3F8);
        if (e.r32(eff + 0xC) != 0) {
            ident_with_pos(e, M, e.rf(pos), e.rf(pos + 4), e.rf(pos + 8));
            const u32 parent = e.r32(gun + 0x3CC);
            const u32 ref = refptr_copy_arg(e, e.r32(eff + 0xC));
            const u32 r = call_fc(e, X_POINTFX_CREATE_WITH_PARENT, out, parent, {ref, M, 1u, 0u, 0u});
            const u32 fx = e.r32(r);
            const u32 tmp = e.r32(out);
            if (tmp != 0) {
                refptr_release_tmp(e, tmp);
                e.w32(out, 0);
            }
            if (fx != 0) {
                e.w8(fx + 9, 1);
                const float mix = e.r8(e.r32(gun + 0x3F0) + 0x6B4) != 0 ? 0.0f : 1.0f;
                call_v(e, X_GUNFX_SET_MIX, fx, {bitsf(mix)});
            }
            const u32 u = e.r32(gun + 0x3F0);
            call_v(e, vfn(e, u, 0x200), u, {gun, fx});
        }
    }
    const u32 k = e.r32(e.r32(gun + 0x3F4) + 0x80);
    if (k == 2 || k == 3 || k == 4 || k == 6) {
        const float r = call_f(e, X_RANDOM_UNIFORM, 1u, {bitsf(0.075000003f), bitsf(0.224999994f)});
        e.wf(e.r32(gun + 0x3F0) + 0x6F8, r);
    }
    if (e.r32(e.r32(gun + 0x3F4) + 0x80) == 7) {
        const u32 s = call_i(e, X_GAME_SETTINGS, 0, {});
        const float v = call_f(e, X_GUNCLASS_VALUE_FOR_KIND, s, {e.r32(gun + 0x3F0)});
        e.wf(e.r32(gun + 0x3F0) + 0x6FC, v);
    }
    if (own && e.r32(e.r32(G_GAME) + 0x1ED4) != 0 && e.r32(e.r32(gun + 0x3F8) + 0x14) != 0) {
        const u32 cam = e.r32(e.r32(G_GAME) + 0x1ED4);
        if (e.r8(cam + 0xC8) == 0) call_v(e, X_POSE_REFRESH_WORLD, cam, {});
        const float x = e.rf(cam + 0xFC), y = e.rf(cam + 0x100), z = e.rf(cam + 0x104);
        for (int i = 0; i < 16; ++i) e.wf(M + 4 * i, (i % 5 == 0) ? 1.0f : 0.0f);
        e.wf(M + 0x30, x);
        e.wf(M + 0x34, y);
        e.wf(M + 0x38, z);
        const u32 mgr = e.r32(e.r32(G_GAME) + 0x19EC);
        const u32 ref = refptr_copy_arg(e, e.r32(e.r32(gun + 0x3F8) + 0x14));
        const u32 r = call_fc(e, X_POINTFX_CREATE_FROM_M, out, mgr, {ref, M, 0u, 0u});
        const u32 fx = e.r32(r);
        refptr_release_tmp(e, e.r32(out));
        e.w8(fx + 9, 1);
    }
    {
        const u32 eff = e.r32(gun + 0x3F8);
        if (!(e.rf(eff + 0x1C) == 0.0f) && e.r32(e.r32(G_GAME) + 0x1ED4) != 0) {
            const u32 pl = e.r32(G_PLAYER_UNIT);
            if (pl != 0) {
                u32 a = (call_i(e, vfn(e, pl, 0x5C), pl, {0x18u}) & 0xFF) != 0 ? e.r32(e.r32(G_PLAYER_UNIT) + 0x3D0)
                                                                            : e.r32(G_PLAYER_UNIT);
                if (e.r32(gun + 0x3F0) == a)
                    call_v(e, X_TARGET_ADD_SHAKE, e.r32(e.r32(G_GAME) + 0x1ED4), {e.r32(e.r32(gun + 0x3F8) + 0x1C)});
            }
        }
    }
    u32 fl = (u8)flag;
    bool fire = true;
    if (e.r32(gun + 0x440) != 0xFFFFFFFFu) {
        const u32 v = e.r32(e.r32(e.r32(gun + 0x3B4) + 0x10) + e.r32(gun + 0x444) * 4);
        if (v == 0) fire = false;
        else fl = (v >> 1) & 1;
    }
    {
        const i32 n = (i32)(e.r32(e.r32(gun + 0x3B4) + 8) * e.r32(gun + 0x43C));
        const i32 a = (i32)(e.r32(gun + 0x444) + 1);
        e.w32(gun + 0x444, (u32)((n == 0 || (n == -1 && a == (i32)0x80000000)) ? 0 : a % n));   // exe: #DE khi n = 0
    }
    const u32 eff = e.r32(gun + 0x3F8);
    if (e.r32(eff + 0x34) == 0 || !fire) { e.local_release(mk); return; }
    if (e.r32(e.r32(G_GAME) + 0x1FE4) == 2) {
        const u32 kk = e.r32(e.r32(eff + 0x34) + 8);
        if ((kk >= 8 && kk <= 0xF) || kk == 0x12 || kk == 0x13) { e.local_release(mk); return; }
    }
    // khung: F = [-0ACh] eye/huong moi (12) | S [-0A0h] (huong tu vt[1E0h]) | Mat [-94h] (LookAt, 64 byte)
    const u32 F = e.local(0x60);
    const u32 S = F + 0xC, Mat = F + 0x18;
    call_v(e, vfn(e, gun, 0x1E0), gun, {S, a3});
    const u32 cls = e.r32(gun + 0x3F4);
    if ((i32)e.r32(cls + 0xCC) > 1) {
        e.wf(F, 0.0f);
        e.wf(F + 4, 0.0f);
        e.wf(F + 8, 0.0f);
        call_fc(e, X_MATRIX_LOOK_AT, Mat, F, {S, bitsf(0.0f), bitsf(1.0f), bitsf(0.0f)}, RET_VOID);
        call_v(e, X_MATRIX_TRANSPOSE, Mat, {});
        for (i32 i = 0; i < (i32)e.r32(e.r32(gun + 0x3F4) + 0xCC); ++i) {
            const i32 cnt = (i32)e.r32(e.r32(gun + 0x3F4) + 0xCC);
            float a;
            if (pc_mode() == PC53) a = (float)(((double)i * 6.2831854820251465) / (double)cnt);
            else a = ((float)i * 6.28318548f) / (float)cnt;
            const float s = x87_sin(a);
            const float u0 = e.rf(Mat + 0x10) * s, u1 = e.rf(Mat + 0x14) * s, u2 = e.rf(Mat + 0x18) * s;
            const float sp = e.rf(e.r32(gun + 0x3F4) + 0xD0);
            const float uu0 = u0 * sp, uu1 = u1 * sp, uu2 = u2 * sp;
            const float c = x87_cos(a);
            const float v0 = e.rf(Mat) * c, v1 = e.rf(Mat + 4) * c, v2 = e.rf(Mat + 8) * c;
            const float sp2 = e.rf(e.r32(gun + 0x3F4) + 0xD0);
            const float w0 = e.rf(S) + v0 * sp2, w1 = e.rf(S + 4) + v1 * sp2, w2 = e.rf(S + 8) + v2 * sp2;
            e.wf(F, w0 + uu0);
            e.wf(F + 4, w1 + uu1);
            e.wf(F + 8, w2 + uu2);
            call_v(e, X_GUN_CREATE_PROJECTILE, gun, {a1, F, fl});
        }
    } else {
        call_v(e, X_GUN_CREATE_PROJECTILE, gun, {a1, S, fl});
    }
    if ((call_i(e, vfn(e, gun, 0x5C), gun, {0x24u}) & 0xFF) != 0) {
        const u32 kind = e.r32(e.r32(gun + 0x3F4) + 0x80);
        const u32 x = e.r32(gun + 0x4D0);
        u32 b;
        float f;
        if (kind == 5) {
            f = e.rf(e.r32(gun + 0x41C) + 4);
            b = 1;
        } else if (kind == 6) {
            b = e.r32(gun + 0x3FC) == 1 ? 1u : 0u;
            f = b ? e.rf(e.r32(gun + 0x41C) + 4) : 0.0f;
        } else {
            b = 0;
            f = 0.0f;
        }
        const u32 msg = e.local(0x40);
        const u32 args[7] = {gun, x, 1u, e.r32(gun + 0x400), e.r32(gun + 0x404), b, bitsf(f)};
        const u32 m = st_gun_fire_msg_construct_7290d0(e, msg, args);
        call_v(e, X_SESSION_BROADCAST, gun, {m, 0u});
    }
    e.local_release(mk);
}

// ------------------------------------------------------------------ 0x95EB40 BSP_Unit_RateExpectedWeaponDamage
// thiscall(unit, Q* q; ret 4) -> st0. Q: [0] tam, [4] ?, [8] tran, [0Ch]/[10h] kich co muc tieu (thuong/kind 0Ah),
// [14h] yaw (wrap tai cho), [18h] thoi gian, [1Ch], [20h] chia, byte 3Ch..41h co loai vu khi.
// Ghi q[28h..34h] = min(tran*max(q[18h]/5, 1), tong theo nhom) va tra min(..., tong tat ca).
// 12 nhom sung (unit+394h + 12*i: dem / dau danh sach), tam toi da nhom unit+430h[i].
enum : u32 {
    X_GUN_COUNT_READY_BARRELS = ::game::exe::fn::weapons::BSP_Gun_CountReadyBarrels,   // thiscall(gun, float), ret 4 -> eax
    X_AMMO_RECORD_ASSIGN = ::game::exe::fn::weapons::ammo_record_assign_0095cf80,        // thiscall(rec, src*), ret 4
    X_WEAPON_HIT_PROB_RANGE = ::game::exe::fn::weapons::BSP_Weapon_HitProbabilityForRange,     // thiscall(bulletcls, float r, float x), ret 8 -> st0
    X_GUN_CAN_BEAR_AT_RANGE = ::game::exe::fn::weapons::BSP_Gun_CanBearAtRange,     // thiscall(gun, bulletcls, float yaw, float r), ret 0Ch -> al
};
// 0x415690 BSP_Math_ClampInPlace: fastcall(x*, lo*) (hi*)
template <class E>
inline void clamp_in_place_415690(E& e, u32 x, float lo, u32 hi) {
    const float v = e.rf(x);
    if (lo > v) { e.wf(x, lo); return; }
    const float h = e.rf(hi);
    e.wf(x, v > h ? h : v);
}
// 0x415510 BSP_Math_MinFloatByRef: (b > a) ? a : b
inline float min_by_ref_415510(float a, float b) { return b > a ? a : b; }

template <class R, class E>
inline float rate_expected_damage_t(E& e, u32 unit, u32 q) {
    e.wf(q + 0x28, 0.0f);
    e.wf(q + 0x2C, 0.0f);
    e.wf(q + 0x30, 0.0f);
    e.wf(q + 0x34, 0.0f);
    float s_all = 0.0f, s_a = 0.0f, s_b = 0.0f, s_c = 0.0f, s_d = 0.0f;   // L34, L38 (0Ah), L3C (0Bh), L40 (4..7), L44
    if (!(e.rf(q) < e.rf(unit + 0x494)) && !(e.rf(q) != e.rf(q) || e.rf(unit + 0x494) != e.rf(unit + 0x494))) return 0.0f;
    wrap_angle_605070(e, q + 0x14);
    for (u32 i = 0; i < 12; ++i) {
        const u32 base = unit + i * 12;
        if (e.r32(base + 0x394) == 0) continue;
        if (e.rf(q) > e.rf(unit + 0x430 + i * 4)) continue;
        bool ok;
        if (i == 1) ok = e.r8(q + 0x3C) != 0;
        else if (i == 2 || i == 3 || i == 4 || i == 6) ok = e.r8(q + 0x3D) != 0;
        else if (i == 8 || i == 9) ok = e.r8(q + 0x3F) != 0;
        else if (i == 7) ok = e.r8(q + 0x3E) != 0;
        else ok = false;
        if (!ok) continue;
        for (u32 node = e.r32(base + 0x398); node != 0; node = e.r32(node + 4)) {
            const u32 gun = e.r32(node + 8);
            if ((call_i(e, vfn(e, gun, 0x5C), gun, {0x22u}) & 0xFF) == 0) continue;
            if ((gun_is_operational_729f10(e, gun) & 0xFF) == 0) continue;
            u32 cnt;
            if (e.r8(q + 0x41) != 0) {
                const float x = i == 7 ? 0.0f : e.rf(q + 0x1C);
                cnt = call_i(e, X_GUN_COUNT_READY_BARRELS, gun, {bitsf(x)});
            } else {
                if (e.r8(gun + 0x3B8) != 0) continue;
                cnt = e.r32(gun + 0x448);
            }
            if (cnt == 0) continue;
            const u32 am = e.r32(e.r32(gun + 0x354) + 0x74);
            if (e.r32(e.r32(gun + 0x3F4) + 0x80) == 6 && e.r8(q + 0x3D) == 0 && e.r8(q + 0x3C) != 0)
                call_v(e, X_AMMO_RECORD_ASSIGN, am, {am + 0x48});
            const float r = e.rf(q);
            const u32 bc = e.r32(am + 0x34);
            if (r > e.rf(bc + 0x60)) continue;
            const float sz = e.r32(bc + 8) == 0xA ? e.rf(q + 0x10) : e.rf(q + 0xC);
            const float a0 = e.rf(bc + 0xB4), b0 = e.rf(bc + 0xAC);
            const float lo = b0 > a0 ? b0 : a0;
            const float c0 = e.rf(bc + 0xB8), d0 = e.rf(bc + 0xB0);
            const float hi = d0 > c0 ? d0 : c0;
            const float f = interp_clamped_419010(lo, 1.0f, hi, 0.0f, sz);
            if (0.0f >= f) continue;
            const float p = call_f(e, X_WEAPON_HIT_PROB_RANGE, bc, {bitsf(r), e.r32(q + 4)});
            if (0.0f >= p) continue;
            if (e.r8(q + 0x40) != 0 &&
                (call_i(e, X_GUN_CAN_BEAR_AT_RANGE, gun, {bc, e.r32(q + 0x14), e.r32(q)}) & 0xFF) == 0)
                continue;
            const float rate = e.rf(am + 0x2C);
            const float m = rate > 0.0f ? (float)((R)e.rf(q + 0x18) / (R)rate) : 1.0f;
            const float m2 = (float)((((R)m * (R)p) * (R)(i32)cnt) * (R)f);
            const u32 mk = e.local_mark();
            const u32 tq = e.local(4);
            if (lo > sz) e.wf(tq, (float)(((R)lo + (R)hi) * (R)0.5 - (R)sz));
            else e.wf(tq, (float)(((R)hi - (R)sz) * (R)0.5));
            clamp_in_place_415690(e, tq, 0.0f, q + 8);
            const float qv = e.rf(tq);
            e.local_release(mk);
            const float l10 = (float)((R)m2 * (R)e.rf(bc + 0xBC));
            const R mq = (R)m2 * (R)qv;
            const float l14 = (float)(((mq * (R)e.rf(bc + 0xC4)) * (R)e.rf(bc + 0xC0)) / (R)e.rf(q + 0x20));
            const u32 s1 = call_i(e, X_GAME_SETTINGS, 0, {});
            const R xa = (R)min_by_ref_415510(e.rf(q + 0x18), l10) * (R)e.rf(s1 + 0x3B0);
            const float l28 = (float)(xa + (R)(float)mq);
            const u32 s2 = call_i(e, X_GAME_SETTINGS, 0, {});
            const float v = (float)((R)min_by_ref_415510(e.rf(q + 0x18), l14) * (R)e.rf(s2 + 0x3AC) + (R)l28);
            const u32 k = e.r32(bc + 8);
            s_all = v + s_all;
            if (k == 0xA) s_a = v + s_a;
            else if (k == 0xB) s_b = v + s_b;
            else if (k >= 4 && k <= 7) s_c = v + s_c;
            else if (k == 1 || k == 2 || k == 3 || k == 0x10) s_d = v + s_d;
        }
    }
    float cap = (float)((R)e.rf(q + 0x18) / (R)5.0);
    if (1.0f > cap) cap = 1.0f;
    const float lim = e.rf(q + 8) * cap;
    e.wf(q + 0x2C, lim > s_d ? s_d : lim);
    e.wf(q + 0x28, lim > s_c ? s_c : lim);
    e.wf(q + 0x34, lim > s_b ? s_b : lim);
    e.wf(q + 0x30, lim > s_a ? s_a : lim);
    return lim > s_all ? s_all : lim;
}
template <class E>
inline float unit_rate_expected_damage_95eb40(E& e, u32 unit, u32 q) {
    return pc_mode() == PC53 ? rate_expected_damage_t<double>(e, unit, q) : rate_expected_damage_t<float>(e, unit, q);
}

// ------------------------------------------------------------------ 0x80A000 BSP_Rocket_AirStep
// thiscall(rocket, float dt; ret 4). r+310h = doi tuong dan (vt), r+314h = class, [318h..320h] van toc,
// [490h] thoi gian dong co, byte [494h], [47Ch] muc tieu dan duong, [480h] diem ngam local, [48Ch] he so lai.
//  A) dong co/trong luc; B) dong co dang day: tang toc doc truc toi cls[D8h] (gia toc cls[DCh]);
//  C) dan duong ti le: diem du doan (vt[34h] van toc muc tieu * thoi gian 0x809E10) doi sang khung ten lua,
//     kep do lech +-0.05*[48Ch], quay truc toi (0x42D5E0), van toc = (0,0,toc do) theo ma tran the gioi;
//  D) ngoi no cang: quet Recon (vt[5Ch](0Fh)), diem gan nhat trong dt (ban kinh cls[70h]) -> dat vi tri,
//     HitRecord + Projectile_OnImpact, hieu ung [338h], Kill(1).
enum : u32 {
    X_ROCKET_FLIGHT_TIME = ::game::exe::fn::render::BSP_Rocket_FlightTimeToRange,        // thiscall(r, float z), ret 4 -> st0
    X_MATRIX_SET_FORWARD = ::game::exe::fn::other::BSP_Matrix_SetForwardOrthonormalize,        // thiscall(M, V3*), ret 4
    X_SCENE_INVALIDATE_POSE = ::game::exe::fn::entity::forgetWorld,     // thiscall(ent)
    X_ENTITY_SET_WORLD_POS = ::game::exe::fn::other::BSP_Entity_SetWorldPositionDirect,      // thiscall(ent, V3*), ret 4
    X_HITRECORD_RESET = ::game::exe::fn::hit::reset,           // thiscall(hr)
    X_HITRECORD_SET_SHOT = ::game::exe::fn::hit::setShot,        // thiscall(hr, x), ret 4
    X_HITRECORD_DESTROY = ::game::exe::fn::hit::letGo,         // thiscall(hr)
    X_PROJECTILE_ON_IMPACT = ::game::exe::fn::hit::shotHits,      // fastcall(ecx = proj, dl = 1, 1, info*, 3, 0xF87574) ret 10h
    X_MISSION_ENTITY_KILL = ::game::exe::fn::entity::remove,       // thiscall(ent, int), ret 4
    G_FORCE_PROXIMITY = ::game::exe::var::anyHoming,           // byte
};
// 0x415550 BSP_Math_MaxFloatByRef: (a > b) ? a : b
inline float max_by_ref_415550(float a, float b) { return a > b ? a : b; }

template <class R, class E>
inline void rocket_air_step_t(E& e, u32 r, float dt) {
    const R g = (R)9.8100004196166992;
    float ldc, ld0, lc4, le0;
    if (e.r8(r + 0x494) != 0) {
        ldc = e.rf(r + 0x490);
        lc4 = 0.0f;
        ld0 = ldc > dt ? dt : ldc;
    } else {
        ldc = e.rf(e.r32(r + 0x314) + 0xE0) - e.rf(r + 0x490);
        lc4 = ldc > dt ? dt : ldc;
        ldc = dt - lc4;
        ld0 = e.rf(r + 0x490);
        ld0 = ld0 > ldc ? ldc : ld0;
        if (!(ld0 == 0.0f) || lc4 == 0.0f) {   // 80A0DF tests the pre-burn share of the step, not dt: motor delay 0 ignites in the first step
            e.w8(r + 0x494, 1);
            call_v(e, vfn(e, r + 0x310, 0x3C), r + 0x310, {});
        }
    }
    le0 = lc4 + e.rf(r + 0x490);
    e.wf(r + 0x490, le0 - ld0);
    e.wf(r + 0x31C, (float)((R)e.rf(r + 0x31C) - (R)lc4 * g));
    e.wf(r + 0x31C, (float)((R)e.rf(r + 0x31C) - g * -(R)ld0));
    if (e.r8(r + 0x494) == 0) goto prox;
    {
        pose_refresh(e, r);
        const u32 cls = e.r32(r + 0x314);
        const u32 M = r + 0xCC;
        lc4 = (float)(((R)e.rf(M + 0x24) * (R)e.rf(r + 0x31C) + (R)e.rf(M + 0x20) * (R)e.rf(r + 0x318)) +
                      (R)e.rf(M + 0x28) * (R)e.rf(r + 0x320));
        ldc = e.rf(cls + 0xD8);
        if (ldc > lc4) {
            ld0 = (float)((R)e.rf(cls + 0xDC) * (R)dt + (R)lc4);
            if (ld0 > ldc) ld0 = ldc;
            pose_refresh(e, r);
            const float dv = ld0 - lc4;
            lc4 = ld0;
            le0 = dv * e.rf(M + 0x20);
            const float ld8 = e.rf(M + 0x24) * dv, lcc = dv * e.rf(M + 0x28);
            e.wf(r + 0x318, le0 + e.rf(r + 0x318));
            e.wf(r + 0x31C, e.rf(r + 0x31C) + ld8);
            e.wf(r + 0x320, lcc + e.rf(r + 0x320));
        }
        const u32 tgt = e.r32(r + 0x47C);
        if (tgt == 0 || !(e.rf(r + 0x48C) > 0.0f)) goto prox;
        pose_refresh(e, tgt);
        const u32 mk = e.local_mark();
        const u32 La4 = e.local(16), Lb8 = e.local(16), L8c = e.local(16), tk = e.local(16);
        const V3 l98 = transform_point_4142e0(e, v3_load(e, r + 0x480), tgt + 0xCC);
        v3_store(e, La4, transform_point_4142e0(e, l98, r + 0x110));
        v3_store(e, L8c, v3_load(e, La4));
        if (!(e.rf(La4 + 8) > 50.0f)) { e.local_release(mk); goto prox; }
        const float t = call_f(e, X_ROCKET_FLIGHT_TIME, r, {e.r32(La4 + 8)});
        const u32 t2 = e.r32(r + 0x47C);
        const u32 vp = call_i(e, vfn(e, t2, 0x34), t2, {La4});
        le0 = e.rf(vp) * t;
        const float ld8 = e.rf(vp + 4) * t, lcc = t * e.rf(vp + 8);
        v3_store(e, Lb8, V3{le0 + l98.x, l98.y + ld8, l98.z + lcc});
        v3_store(e, La4, transform_point_4142e0(e, v3_load(e, Lb8), r + 0x110));
        v3_store(e, L8c, v3_load(e, La4));
        if (!(e.rf(L8c + 8) > 50.0f)) { e.local_release(mk); goto prox; }
        le0 = (float)((R)max_by_ref_415550(e.rf(L8c + 8), ldc) * (R)0.5);
        for (int i = 0; i < 3; ++i) e.wf(L8c + 4 * i, e.rf(L8c + 4 * i) / le0);
        ldc = 0.0500000007f * e.rf(r + 0x48C);
        const float nk = -0.0f - ldc;
        le0 = nk;
        e.wf(tk, ldc);
        clamp_in_place_415690(e, L8c, nk, tk);
        clamp_in_place_415690(e, L8c + 4, nk, tk);
        const float x = e.rf(L8c), y = e.rf(L8c + 4);
        V3 f = v3_load(e, r + 0x94);
        le0 = x * e.rf(r + 0x74);
        f = V3{le0 + f.x, f.y + e.rf(r + 0x78) * x, f.z + x * e.rf(r + 0x7C)};
        le0 = y * e.rf(r + 0x84);
        f = V3{le0 + f.x, f.y + e.rf(r + 0x88) * y, f.z + y * e.rf(r + 0x8C)};
        v3_store(e, Lb8, f);
        call_v(e, X_MATRIX_SET_FORWARD, r + 0x74, {Lb8});
        call_v(e, X_SCENE_INVALIDATE_POSE, r, {});
        pose_refresh(e, r);   // 0x42D7E0 GetWorldMatrix
        v3_store(e, r + 0x318, transform_dir_42d0d0(e, V3{0.0f, 0.0f, lc4}, r + 0xCC, false));
        e.local_release(mk);
    }
prox:
    {
        const u32 cls = e.r32(r + 0x314);
        if (e.r8(cls + 0xE4) == 0 && e.r8(G_FORCE_PROXIMITY) == 0) return;
        if (e.r32(r + 0x3BC) == 0) return;
        if (e.r32(e.r32(G_GAME) + 0x1FE4) == 2) return;
        pose_refresh(e, r);
        const u32 mk = e.local_mark();
        const u32 L98 = e.local(16);
        ld0 = 3.40282347e+38f;
        const u32 slot = call_i(e, X_RECON_ENSURE_SLOT, e.r32(e.r32(r + 0x3BC) + 0x54), {});
        const u32 rp = r + 0xFC;
        for (u32 node = e.r32(slot + 0xDE8); node != 0; node = e.r32(node + 4)) {
            const u32 c0 = e.r32(e.r32(node + 8) + 4);
            if ((call_i(e, vfn(e, c0, 0x5C), c0, {0xFu}) & 0xFF) == 0) continue;
            const u32 ent = e.r32(e.r32(node + 8) + 4);
            pose_refresh(e, ent);
            call_i(e, vfn(e, ent, 0x34), ent, {L98});
            const float rx = e.rf(rp), ex = e.rf(ent + 0xFC);
            const float dx = rx - ex;
            const float ry = e.rf(rp + 4), ey = e.rf(ent + 0x100);
            const float dy = ry - ey;
            const float rz = e.rf(rp + 8), ez = e.rf(ent + 0x104);
            const float dz = rz - ez;
            const float vx = e.rf(r + 0x318) - e.rf(L98), vy = e.rf(r + 0x31C) - e.rf(L98 + 4),
                        vz = e.rf(r + 0x320) - e.rf(L98 + 8);
            const float vv = (float)(((R)vy * vy + (R)vx * vx) + (R)vz * vz);
            float tc;
            if (vv == 0.0f) {
                tc = 0.0f;
            } else {
                const float dot = (float)(((R)vx * dx + (R)vy * dy) + (R)vz * dz);
                const float q = (float)(-(R)dot / (R)vv);
                tc = 0.0f > q ? 0.0f : q;
                if (tc > dt) tc = dt;
            }
            ldc = tc;
            const float tx = e.rf(L98) * tc, ty = e.rf(L98 + 4) * tc, tz = e.rf(L98 + 8) * tc;
            const float px = rx + e.rf(r + 0x318) * tc, py = ry + e.rf(r + 0x31C) * tc, pz = rz + tc * e.rf(r + 0x320);
            const float a = (px - ex) - tx, b = (py - ey) - ty, c = (pz - ez) - tz;
            const float d2 = (float)(((R)b * b + (R)a * a) + (R)c * c);
            if (ld0 > d2) {
                ld0 = d2;
                le0 = ldc;
            }
        }
        const float k = e.rf(cls + 0x70);
        const float k2 = k * k;
        if (!(k2 > ld0) || !(dt > le0)) { e.local_release(mk); return; }
        const u32 info = e.local(0x80);
        const u32 hr = info + 0x1C;
        if (!(le0 == 0.0f)) {
            const float tc = le0;
            const float ax = e.rf(r + 0x318) * tc, ay = e.rf(r + 0x31C) * tc, az = tc * e.rf(r + 0x320);
            v3_store(e, L98, V3{e.rf(rp) + ax, e.rf(rp + 4) + ay, e.rf(rp + 8) + az});
            call_v(e, X_ENTITY_SET_WORLD_POS, r, {L98});
        }
        call_v(e, X_HITRECORD_RESET, hr, {});
        for (u32 i = 0; i < 0x70; i += 4) e.w32(info + i, 0);
        e.w32(info + 8, e.r32(r + 0x314));
        e.w32(info, r + 0x310);
        call_v(e, X_HITRECORD_SET_SHOT, hr, {e.r32(r + 0x3DC)});
        pose_refresh(e, r);
        e.w32(info + 0x24, e.r32(rp));
        e.w32(info + 0x28, e.r32(rp + 4));
        e.w32(info + 0x2C, e.r32(rp + 8));
        call_fc(e, X_PROJECTILE_ON_IMPACT, r + 0x310, 1u, {1u, info, 3u, ::game::exe::var::nowhere}, RET_VOID);
        if (e.r32(r + 0x338) != 0) {
            pose_refresh(e, r);
            call_v(e, X_POINTFX_SET_WORLD_POINT, e.r32(r + 0x338), {rp});
        }
        call_v(e, X_MISSION_ENTITY_KILL, r, {1u});
        call_v(e, X_HITRECORD_DESTROY, hr, {});
        e.local_release(mk);
    }
}
template <class E>
inline void rocket_air_step_80a000(E& e, u32 r, float dt) {
    if (pc_mode() == PC53) rocket_air_step_t<double>(e, r, dt);
    else rocket_air_step_t<float>(e, r, dt);
}

// ------------------------------------------------------------------ 0x959C20 BSP_Unit_ApplyGunAimMessage
// thiscall(unit, msg79*; ret 4). msg: [1Ch] loai (1..5), [20h..28h] diem, [2Ch] yaw, [30h] pitch, byte [34h] ban,
// [35h] ban phu, [36h] co handle, u16 [38h] handle. Duyet danh sach sung [unit+48h] (next = gun+44h), loc vt[5Ch](20h)
// + 0x954210, roi theo loai: 1/2 ngam theo huong (0x957BD0 -> cap goc local), 3 ngam dan dao (0x957740 + SolveGravityArc),
// 4 ngu loi (huong), 5 nhu 3 nhung chi sung kind 9. vt[1E8h](ban) = bat/tat co lenh ban.
enum : u32 {
    X_HANDLE_RESOLVE = ::game::exe::fn::entity::ofHandle,           // fastcall(ecx = u16 handle) -> eax
    X_UNIT_AIM_ACCEPTS_DEVICE = ::game::exe::fn::unit::gunAimAcceptsDevice,  // thiscall(unit, type, gun), ret 8 -> al
    X_UNIT_AIM_DIR_FROM_MSG = ::game::exe::fn::other::fn_957BD0,    // fastcall(ecx = unit, edx = gun, x, y, z, yaw, pitch, ent, V3* out) ret 1Ch
    X_DEVICE_AIM_TO_LOCAL = ::game::exe::fn::other::BSP_Device_AimDirectionToLocalPair,      // fastcall(ecx = gun, edx = V3* dir, float* a, float* b) ret 8
    X_REFPTR_ARRAY_AT_GROW = ::game::exe::fn::other::TMPL_RefPtrArray_AtGrow_005472d0,     // thiscall(arr, idx), ret 4 -> eax (= &slot)
    X_UNIT_ROLE_AI_HELD = ::game::exe::fn::entity::computerHolds,        // thiscall(ent, idx), ret 4 -> al
    X_GUN_RELEASE_PLAYER = ::game::exe::fn::weapons::BSP_Gun_ReleasePlayerControl,       // thiscall(gun)
    X_GUN_AIM_IF_FN6 = ::game::exe::fn::weapons::BSP_Gun_ApplyAimMessageIfFunction6,           // thiscall(gun, x), ret 4
    X_UNIT_SET_GUN_AIM_RECORD = ::game::exe::fn::weapons::BSP_Unit_SetGunAimRecord,  // thiscall(gun, x, y, z, yaw, pitch), ret 14h
    X_OPERATOR_NEW = ::game::exe::fn::crt::newMemory,             // cdecl(size) -> eax
    X_GUNBOT_AIM_VALUE = ::game::exe::fn::weapons::fn_8FB520,         // thiscall(bot) -> st0
    X_GUN_SET_SHOT_COMMAND = ::game::exe::fn::gun::giveOrder,     // thiscall(gun, cmd*), ret 4
    X_PARTY_SLOT_AI_HELD = ::game::exe::fn::entity::isComputerPlayer,       // stdcall(slot), ret 4 -> al
    X_UNIT_IS_LOCAL_ROLE = ::game::exe::fn::unit::isLocalPlayersRole,       // thiscall(unit, x), ret 4 -> al
    X_AIM_RESOLVE_RAY = ::game::exe::fn::other::BSP_Aim_ResolveRayToWorldPoint,          // fastcall(ecx = unit, edx = V3* p, V3* dir, V3* out, gun) ret 0Ch
    X_GUN_SOLVE_GRAVITY_ARC = ::game::exe::fn::weapons::BSP_Gun_SolveGravityArc,    // da port (fn 20) - goi qua exe de giu do thi goi
    X_TURNING_GUN_SET_TARGET = ::game::exe::fn::turningGun::orderAngles,   // da port (fn 7)
    X_GUN_FIRE_WINDOW = ::game::exe::fn::gunPlatform::anglesInFireWindow,          // da port (fn 5)
    X_TG_FILTER_HEADING = ::game::exe::fn::weapons::BSP_TurningGun_FilterHeadingToTraverse,        // thiscall(gun, float, float), ret 8 -> st0
    X_GUN_TORPEDO_SWIM_DEPTH = ::game::exe::fn::gun::torpedoDepthFor,   // da port (fn 29)
    X_TORPEDO_SHOT_CMD_CTOR = ::game::exe::fn::shotOrder::torpedoOrder,    // thiscall(cmd, float, float, unit), ret 0Ch -> eax
    G_TORPEDO_FILTER_ARC = ::game::exe::var::torpedoYawSearch,       // float (0.785398185)
};
template <class E>
inline float abs_sub_wrapped(float a, float b) { return fabs_bits(sub_wrapped_438b10(a, b)); }

template <class E>
inline void unit_apply_gun_aim_msg_959c20(E& e, u32 u, u32 msg) {
    const u32 P = e.r32(msg + 0x20), Q = e.r32(msg + 0x24), R3 = e.r32(msg + 0x28);
    const u32 yawb = e.r32(msg + 0x2C), pitb = e.r32(msg + 0x30);
    const float l50 = fbits(yawb);
    const u32 type = e.r32(msg + 0x1C) - 1;
    u8 bl = 0;
    if (type > 4) return;
    const u32 mk = e.local_mark();
    const u32 L30 = e.local(16), L24 = e.local(16), L18 = e.local(16), A = e.local(16);
    const u32 L40 = A, L44 = A + 4, L48 = A + 8;
    e.w32(L30, P); e.w32(L30 + 4, Q); e.w32(L30 + 8, R3);
    auto gun_vt5c = [&](u32 g) { return (call_i(e, vfn(e, g, 0x5C), g, {0x20u}) & 0xFF) != 0; };
    auto accepts = [&](u32 g) { return (call_i(e, X_UNIT_AIM_ACCEPTS_DEVICE, u, {e.r32(msg + 0x1C), g}) & 0xFF) != 0; };
    auto ai_held = [&](u32 g) { return (call_i(e, X_UNIT_ROLE_AI_HELD, g, {0u}) & 0xFF) != 0; };
    auto set_fire = [&](u32 g, u32 v) { call_v(e, vfn(e, g, 0x1E8), g, {v}); };
    auto stopped = [&]() { return e.r32(e.r32(G_GAME) + 0x1FE4) == 2; };
    if (type <= 1) {
        u32 ent = 0;
        if (e.r8(msg + 0x36) != 0) ent = call_fc(e, X_HANDLE_RESOLVE, e.r16(msg + 0x38), 0, {});
        for (u32 g = e.r32(u + 0x48); g != 0; g = e.r32(g + 0x44)) {
            if (!gun_vt5c(g) || !accepts(g)) continue;
            call_fc(e, X_UNIT_AIM_DIR_FROM_MSG, u, g, {P, Q, R3, yawb, pitb, ent, L24}, RET_VOID);
            call_fc(e, X_DEVICE_AIM_TO_LOCAL, g, L24, {L44, L48}, RET_VOID);
            const u32 plat = e.r32(call_i(e, X_REFPTR_ARRAY_AT_GROW, e.r32(u + 0x538) + 0x94, {e.r32(g + 0x38C)}));
            if ((call_i(e, X_GUN_FIRE_WINDOW, plat, {e.r32(L48), e.r32(L44)}) & 0xFF) == 0) {
                if (!ai_held(g)) call_v(e, X_GUN_RELEASE_PLAYER, g, {});
                continue;
            }
            if (ai_held(g)) {
                call_v(e, vfn(e, g, 0x154), g, {0u, e.r32(u + 0x1B4)});
                if (e.r32(e.r32(g + 0x3F4) + 0x80) == 6) call_v(e, X_GUN_AIM_IF_FN6, g, {0u});
                if (e.r32(e.r32(g + 0x3F4) + 0x80) == 1) set_fire(g, 0);
            }
            call_i(e, X_TURNING_GUN_SET_TARGET, g, {e.r32(L48), e.r32(L44)});
            call_v(e, X_UNIT_SET_GUN_AIM_RECORD, g, {P, Q, R3, yawb, pitb});
            if (stopped()) continue;
            const bool k1 = e.r32(e.r32(g + 0x3F4) + 0x80) == 1;
            if (e.r8(msg + 0x34) == 0) { set_fire(g, 0); continue; }
            if (!k1) {
                const float d1 = abs_sub_wrapped<E>(e.rf(L48), e.rf(g + 0x480));
                const float d2 = abs_sub_wrapped<E>(e.rf(L44), e.rf(g + 0x484));
                const double c = 0.052359879;   // qword 0xD1A8A0 (= float 0.0523598790)
                if (!(c > (double)d1) || !(c > (double)d2)) { set_fire(g, 0); continue; }
            }
            if (e.r32(g + 0x394) != 0) {
                u32 p = call_i(e, X_OPERATOR_NEW, 0, {8u});
                if (p != 0) {
                    const float v = call_f(e, X_GUNBOT_AIM_VALUE, e.r32(g + 0x394), {});
                    e.w32(p, ::game::exe::vtable::FlakOrder);
                    e.wf(p + 4, v);
                }
                call_v(e, X_GUN_SET_SHOT_COMMAND, g, {p});
            }
            set_fire(g, 1);
        }
    } else if (type == 2 || type == 4) {
        bool f53 = false, f52 = false, f51 = false;
        if (type == 2) {
            f53 = e.r8(msg + 0x34) != 0 || e.r8(msg + 0x35) != 0;
            const u32 gm = e.r32(G_GAME);
            f52 = e.r32(gm + 0x1FE4) == 1 && e.r8(gm + 0x218C) == 0;
            const u32 ws = e.r32(u + 0x1AC);
            f51 = ws != 8 && (call_i(e, X_PARTY_SLOT_AI_HELD, 0, {ws}) & 0xFF) == 0 &&
                  (call_i(e, X_UNIT_IS_LOCAL_ROLE, u, {0u}) & 0xFF) == 0;   // exe: L51 = 1 khi IsLocalRole = 0
        }
        v3_store(e, L18, dir_from_angles_4b4d80(fbits(pitb), l50));
        for (u32 g = e.r32(u + 0x48); g != 0; g = e.r32(g + 0x44)) {
            if (!gun_vt5c(g) || !accepts(g)) continue;
            if (type == 2) {
                if (f53 && f52 && f51 && ai_held(g)) call_v(e, vfn(e, g, 0x154), g, {0u, e.r32(u + 0x1BC)});
                call_fc(e, X_AIM_RESOLVE_RAY, u, L30, {L18, L24, g}, RET_VOID);
                const u32 bc = e.r32(e.r32(g + 0x3F8) + 0x34);
                pose_refresh(e, g);
                const u32 sp = e.r32(bc + 0x50);
                bl = (u8)call_fc(e, X_GUN_SOLVE_GRAVITY_ARC, u, L24, {g + 0xFC, sp, L40, L44});
                e.w32(g + 0x408, e.r32(L24));
                e.w32(g + 0x40C, e.r32(L24 + 4));
                e.w32(g + 0x410, e.r32(L24 + 8));
                if ((call_i(e, X_TURNING_GUN_SET_TARGET, g, {e.r32(L44), e.r32(L40)}) & 0xFF) == 0) bl = 0;
                if (stopped()) continue;
                if (ai_held(g)) continue;
                if (bl != 0 && !(abs_sub_wrapped<E>(e.rf(g + 0x484), e.rf(L40)) > 0.0349065848f) &&
                    !(abs_sub_wrapped<E>(e.rf(g + 0x480), e.rf(L44)) > 0.0349065848f)) {
                    set_fire(g, e.r8(msg + 0x34));
                } else {
                    set_fire(g, 0);
                }
            } else {
                u32 di = 0;
                if (e.r32(e.r32(g + 0x3F4) + 0x80) == 9) {
                    di = g;
                    call_fc(e, X_AIM_RESOLVE_RAY, u, L30, {L18, L24, g}, RET_VOID);
                    const u32 sp = e.r32(e.r32(e.r32(g + 0x3F8) + 0x34) + 0x50);
                    pose_refresh(e, g);   // 0x427EB0 GetWorldPositionRefreshed
                    call_fc(e, X_GUN_SOLVE_GRAVITY_ARC, u, L24, {g + 0xFC, sp, L40, L44});
                    call_i(e, X_TURNING_GUN_SET_TARGET, g, {e.r32(L44), e.r32(L40)});
                }
                if (stopped()) continue;
                if (di != 0) {
                    const double c = 0.052359879;
                    if ((double)abs_sub_wrapped<E>(e.rf(di + 0x484), e.rf(L40)) > c ||
                        (double)abs_sub_wrapped<E>(e.rf(di + 0x480), e.rf(L44)) > c) {
                        set_fire(di, 0);
                        continue;
                    }
                }
                set_fire(g, e.r8(msg + 0x34));
            }
        }
    } else {   // type 4: ngu loi
        for (u32 g = e.r32(u + 0x48); g != 0; g = e.r32(g + 0x44)) {
            if (gun_vt5c(g) && accepts(g)) {
                const float h = call_f(e, vfn(e, u, 0x50), u, {});
                const float l34 = -sub_wrapped_438b10(l50, h);
                const float l44 = call_f(e, X_TG_FILTER_HEADING, g, {bitsf(l34), e.r32(G_TORPEDO_FILTER_ARC)});
                const bool nomax = !(l44 == 3.40282347e+38f);
                if ((call_i(e, vfn(e, u, 0x5C), u, {8u}) & 0xFF) == 0 && (call_i(e, vfn(e, u, 0x5C), u, {0xEu}) & 0xFF) == 0) {
                    if (nomax) call_i(e, X_TURNING_GUN_SET_TARGET, g, {bitsf(l44), bitsf(0.0f)});
                    if (!stopped()) {
                        if (nomax && e.r8(msg + 0x34) != 0) {
                            if (0.0872664675f > abs_sub_wrapped<E>(l44, e.rf(g + 0x480))) {
                                u32 p = call_i(e, X_OPERATOR_NEW, 0, {0x24u});
                                if (p != 0) {
                                    const float sd = call_f(e, X_GUN_TORPEDO_SWIM_DEPTH, g, {});
                                    p = call_i(e, X_TORPEDO_SHOT_CMD_CTOR, p, {yawb, bitsf(sd), u});
                                }
                                call_v(e, X_GUN_SET_SHOT_COMMAND, g, {p});
                                set_fire(g, 1);
                            }
                        } else {
                            set_fire(g, 0);
                        }
                    }
                } else if (!stopped() && nomax && e.r8(msg + 0x35) != 0 &&
                           (call_i(e, vfn(e, g, 0x1D0), g, {1u}) & 0xFF) != 0) {
                    u32 p = call_i(e, X_OPERATOR_NEW, 0, {0x24u});
                    if (p != 0) {
                        const float sd = call_f(e, X_GUN_TORPEDO_SWIM_DEPTH, g, {});
                        p = call_i(e, X_TORPEDO_SHOT_CMD_CTOR, p, {yawb, bitsf(sd), u});
                    }
                    call_v(e, X_GUN_SET_SHOT_COMMAND, g, {p});
                    call_v(e, vfn(e, g, 0x1F0), g, {});
                    bl = 1;
                }
            }
            if (bl != 0) break;
        }
    }
    e.local_release(mk);
}

// ------------------------------------------------------------------ 0x864FE0 BSP_UnitGunneryAi_Tick
// thiscall(ai, float dt; ret 4). ai: [50h] don vi, byte [58h] bat, [59h], [5Ch]/[60h] bo chon, [64h] cau noi,
// [68h] tam nhin, [6Ch] dong ho, map ban ghi muc tieu [B0h] (head +B4h), byte [70h + i], [80h + 4i], [7Ch], [7Dh].
// Moi chu ky cfg[88h]: cap nhat/xoa ban ghi, roi voi 12 nhom sung: gom ung vien (Recon, sap xep giam dan theo
// (uu tien bang 0xE19BF8, diem)), them danh sach tu muc tieu lenh / muc tieu chon (khoang cach), gan cho tung sung.
enum : u32 {
    X_GLOBAL_CONFIG = ::game::exe::fn::score::settings,             // () -> eax
    X_GUNNERY_VIS_AGE = ::game::exe::fn::weapons::BSP_UnitGunneryVisibility_Age,           // thiscall(vis, float), ret 4
    X_GUNNERY_BRIDGE_APPLY = ::game::exe::fn::weapons::BSP_UnitGunneryDirectorBridge_Apply,      // thiscall(b, x), ret 4
    X_GUNNERY_RECORD_UPDATE = ::game::exe::fn::weapons::BSP_GunneryTargetRecord_Update,     // thiscall(rec)
    X_TREE_ERASE = ::game::exe::fn::other::STL_Tree_Erase_00863bf0,                // thiscall(map, it* out, cont, node), ret 0Ch
    X_GUNNERY_SCORE = ::game::exe::fn::weapons::BSP_UnitGunneryAi_ScoreCandidate,             // thiscall(ai, grp, ent, float* out), ret 0Ch -> al
    X_ENT_AI_SUPPRESS_GUNNERY = ::game::exe::fn::weapons::BSP_Entity_UnitAiSuppressesGunnery,   // thiscall(ent) -> al
    X_GUNNERY_VIS_TEST = ::game::exe::fn::weapons::BSP_UnitGunneryVisibility_Test,          // thiscall(vis, ent), ret 4 -> al
    X_WD_NEWEST_TARGET = ::game::exe::fn::weapons::BSP_WeaponDirector_NewestCommandTarget,          // thiscall(wd) -> eax
    X_CMDTARGET_RESOLVE = ::game::exe::fn::crew::orderedTarget,         // thiscall(t) -> eax
    X_ENTLIST_CLEAR = ::game::exe::fn::AI::fn_63BCD0,             // thiscall(list)
    X_ENTLIST_BEGIN = ::game::exe::fn::AI::fn_42EE00,             // thiscall(list, it* out), ret 4
    X_ENTLIST_END = ::game::exe::fn::AI::fn_42EDD0,               // thiscall(list, it* out), ret 4
    X_GUN_IS_TORPEDO_LAUNCHER = ::game::exe::fn::weapons::BSP_Gun_IsTorpedoClassLauncher,   // thiscall(gun) -> al
    X_GUN_MIN_AIR_RANGE = ::game::exe::fn::weapons::BSP_Gun_MinimumAirEngagementRange,         // thiscall(gun) -> st0
    X_GUN_BOT_SLOT_ACCEPTS = ::game::exe::fn::weapons::BSP_Gun_BotSlotAcceptsTarget,      // thiscall(gun, ent), ret 4 -> al
    X_GUN_SET_BOT_FIRE_TARGET = ::game::exe::fn::weapons::BSP_Gun_SetBotFireTarget,   // thiscall(gun, ent, bool), ret 8
    X_GUNNERY_ADD_GUN_TO_RECORD = ::game::exe::fn::weapons::BSP_UnitGunneryAi_AddGunToTargetRecord, // thiscall(ai, ent, gun), ret 8
    X_GUN_CLEAR_BOT_FIRE_TARGET = ::game::exe::fn::gun::forgetTarget, // da port (fn 40)
    G_GUNNERY_PRIORITY = ::game::exe::var::targetRanks,          // int[12][0x61]
};
// 0x862110: ++iterator cay (MSVC _Tree: [0] trai, [4] cha, [8] phai, byte [15h] = nil). it = {cont, node}.
template <class E>
inline void tree_next_862110(E& e, u32 it) {
    if (e.r32(it) == 0) call_v(e, X_CRT_INVALID_PARAM, 0, {});
    u32 n = e.r32(it + 4);
    if (e.r8(n + 0x15) != 0) { call_v(e, X_CRT_INVALID_PARAM, 0, {}); return; }
    u32 r = e.r32(n + 8);
    if (e.r8(r + 0x15) == 0) {
        for (u32 l = e.r32(r); e.r8(l + 0x15) == 0; l = e.r32(r)) r = l;
        e.w32(it + 4, r);
        return;
    }
    u32 p = e.r32(n + 4);
    while (e.r8(p + 0x15) == 0 && e.r32(it + 4) == e.r32(p + 8)) {
        e.w32(it + 4, p);
        p = e.r32(p + 4);
    }
    e.w32(it + 4, p);
}

template <class E>
inline void unit_gunnery_ai_tick_864fe0(E& e, u32 ai, float dt) {
    if (e.r8(ai + 0x58) == 0) { e.w8(ai + 0x58, 0); return; }
    const u32 unit = e.r32(ai + 0x50);
    if (unit == 0 || e.r8(unit + 0x5D) != 0) { e.w8(ai + 0x58, 0); return; }
    e.wf(ai + 0x6C, dt + e.rf(ai + 0x6C));
    const u32 cfg = call_i(e, X_GLOBAL_CONFIG, 0, {});
    const float t = e.rf(ai + 0x6C);
    if (e.rf(cfg + 0x88) > t) return;
    if (e.r8(ai + 0x59) != 0 && (unit == 0 || e.r8(unit + 0x61) == 0)) e.w8(ai + 0x59, 0);
    call_v(e, X_GUNNERY_VIS_AGE, e.r32(ai + 0x68), {bitsf(t)});
    e.wf(ai + 0x6C, 0.0f);
    if (e.r32(ai + 0x64) != 0) call_v(e, X_GUNNERY_BRIDGE_APPLY, e.r32(ai + 0x64), {0u});
    const u32 mk = e.local_mark();
    const u32 it = e.local(8), it2 = e.local(8), out = e.local(8), sc = e.local(4), sc2 = e.local(4);
    const u32 itb = e.local(8), ite = e.local(8);
    const u32 cont = ai + 0xB0;
    {
        u32 c = cont, n = e.r32(e.r32(ai + 0xB4));
        for (;;) {
            e.w32(it, c);
            e.w32(it + 4, n);
            for (;;) {
                const u32 head = e.r32(cont + 4);
                if (c == 0 || c != cont) call_v(e, X_CRT_INVALID_PARAM, 0, {});
                if (n == head) goto map_done;
                if (c == 0) call_v(e, X_CRT_INVALID_PARAM, 0, {});
                if (n == e.r32(c + 4)) call_v(e, X_CRT_INVALID_PARAM, 0, {});
                const u32 rec = e.r32(n + 0x10);
                if (e.r32(rec + 0x1C) != 0 && e.r32(rec + 0x18) != 0) {
                    if (n == e.r32(c + 4)) call_v(e, X_CRT_INVALID_PARAM, 0, {});
                    call_v(e, X_GUNNERY_RECORD_UPDATE, e.r32(n + 0x10), {});
                    tree_next_862110(e, it);
                    n = e.r32(it + 4);
                    c = e.r32(it);
                    continue;
                }
                if (n == e.r32(c + 4)) call_v(e, X_CRT_INVALID_PARAM, 0, {});
                const u32 r2 = e.r32(n + 0x10);
                if (r2 != 0) call_v(e, vfn(e, r2, 0), r2, {1u});
                e.w32(it2, c);
                e.w32(it2 + 4, n);
                tree_next_862110(e, it2);
                call_v(e, X_TREE_ERASE, cont, {out, c, n});
                c = e.r32(it2);
                n = e.r32(it2 + 4);
                break;
            }
        }
    }
map_done:
    u32 ent_[80];
    float score_[80];
    i32 idx_[80];
    for (int k = 0; k < 80; ++k) { ent_[k] = 0; score_[k] = 0.0f; idx_[k] = 0; }
    for (u32 i = 0; i < 12; ++i) {
        i32 cnt = 0;
        u32 best = 0, cmd = 0;
        const u32 grp = unit + i * 12;
        if (e.r32(grp + 0x394) == 0) continue;
        bool bl = e.r8(ai + i + 0x70) != 0 && e.r32(ai + i * 4 + 0x80) != 0;
        if (bl && i == 7) bl = e.r8(ai + 0x7C) != 0;
        const u32 sel = e.r32(ai + 0x60);
        if ((call_i(e, vfn(e, sel, 4), sel, {i}) & 0xFF) != 0) {
            if (bl && e.r8(ai + 0x59) == 0 && i != 7) {
                for (u32 node = e.r32(call_i(e, X_RECON_ENSURE_SLOT, e.r32(unit + 0x54), {}) + 0xDE8); node != 0;
                     node = e.r32(node + 4)) {
                    const u32 cand = e.r32(e.r32(node + 8) + 4);
                    if ((call_i(e, X_GUNNERY_SCORE, ai, {i, cand, sc}) & 0xFF) == 0) continue;
                    if ((call_i(e, X_ENT_AI_SUPPRESS_GUNNERY, cand, {}) & 0xFF) != 0) continue;
                    if ((call_i(e, X_GUNNERY_VIS_TEST, e.r32(ai + 0x68), {cand}) & 0xFF) == 0) continue;
                    const float s = e.rf(sc);
                    const i32 pr = (i32)e.r32(G_GUNNERY_PRIORITY + (e.r32(cand + 0xC4) + i * 0x61) * 4);
                    i32 pos = 0;
                    for (; pos < cnt; ++pos) {
                        const i32 j = idx_[pos];
                        const i32 pj = (i32)e.r32(G_GUNNERY_PRIORITY + (e.r32(ent_[j] + 0xC4) + i * 0x61) * 4);
                        if (pr < pj) continue;
                        if (pr > pj) break;
                        if (s > score_[j]) break;
                    }
                    ent_[cnt] = cand;
                    score_[cnt] = s;
                    for (i32 a = cnt; a > pos; --a) idx_[a] = idx_[a - 1];
                    idx_[pos] = cnt;
                    ++cnt;
                    if (cnt >= 80) break;   // exe: khong kiem (tran mang stack); 80 = kich thuoc mang
                }
            }
            const u32 picker = e.r32(ai + 0x5C);
            best = call_i(e, vfn(e, picker, 4), picker, {});
            if (unit != 0 && call_i(e, vfn(e, unit, 0x140), unit, {}) != 0) {
                const u32 d = call_i(e, vfn(e, unit, 0x140), unit, {});
                if (call_i(e, vfn(e, d, 0x114), d, {}) != 0) {
                    const u32 d1 = call_i(e, vfn(e, unit, 0x140), unit, {});
                    const u32 wd = call_i(e, vfn(e, d1, 0x114), d1, {});
                    cmd = call_i(e, X_CMDTARGET_RESOLVE, call_i(e, X_WD_NEWEST_TARGET, wd, {}), {});
                }
            }
            auto add_list = [&](u32 src, float px, float py, float pz) {
                const u32 list = ai + 0xBC;
                call_v(e, X_ENTLIST_CLEAR, list, {});
                call_v(e, vfn(e, src, 0xFC), src, {list});
                call_v(e, X_ENTLIST_BEGIN, list, {itb});
                call_v(e, X_ENTLIST_END, list, {ite});
                u32 p = e.r32(itb + 4);
                for (;;) {
                    const u32 v = e.r32(itb);
                    if (v == 0 || v != e.r32(ite)) call_v(e, X_CRT_INVALID_PARAM, 0, {});
                    if (p == e.r32(ite + 4)) break;
                    if (v == 0) call_v(e, X_CRT_INVALID_PARAM, 0, {});
                    if (!(p < e.r32(v + 8))) call_v(e, X_CRT_INVALID_PARAM, 0, {});
                    const u32 en = e.r32(p);
                    if ((call_i(e, X_GUNNERY_VIS_TEST, e.r32(ai + 0x68), {en}) & 0xFF) != 0 && cnt < 80) {
                        ent_[cnt] = en;
                        pose_refresh(e, en);
                        score_[cnt] = length_threshold_42b2f0(
                            V3{px - e.rf(en + 0xFC), py - e.rf(en + 0x100), pz - e.rf(en + 0x104)});
                        idx_[cnt] = cnt;
                        ++cnt;
                    }
                    if (!(p < e.r32(e.r32(itb) + 8))) call_v(e, X_CRT_INVALID_PARAM, 0, {});
                    p += 4;
                }
            };
            if (cmd != best && cmd != 0 && (call_i(e, X_GUNNERY_SCORE, ai, {i, cmd, sc2}) & 0xFF) != 0) {
                pose_refresh(e, unit);   // 0x427EB0
                add_list(cmd, e.rf(unit + 0xFC), e.rf(unit + 0x100), e.rf(unit + 0x104));
            }
            if (best != 0 && (call_i(e, X_GUNNERY_SCORE, ai, {i, best, sc2}) & 0xFF) != 0) {
                pose_refresh(e, unit);
                add_list(best, e.rf(unit + 0xFC), e.rf(unit + 0x100), e.rf(unit + 0x104));
            }
        }
        for (u32 gn = e.r32(grp + 0x398); gn != 0; gn = e.r32(gn + 4)) {
            const u32 gun = e.r32(gn + 8);
            bool assigned = false;
            for (i32 k = cnt - 1; k >= 0; --k) {
                const u32 en = ent_[idx_[k]];
                const float s = score_[idx_[k]];
                if ((call_i(e, X_GUN_IS_TORPEDO_LAUNCHER, gun, {}) & 0xFF) != 0 &&
                    (call_i(e, vfn(e, en, 0x5C), en, {0xFu}) & 0xFF) != 0) {
                    const double mr = call_d(e, X_GUN_MIN_AIR_RANGE, gun, {});   // so ST0 nguyen voi diem (qword)
                    if (mr > (double)s) continue;
                }
                if ((call_i(e, X_GUN_BOT_SLOT_ACCEPTS, gun, {en}) & 0xFF) == 0) continue;
                const u8 same = en == best ? 1 : 0;
                if (i == 7 && same && e.r8(ai + 0x7D) == 0) continue;
                call_v(e, X_GUN_SET_BOT_FIRE_TARGET, gun, {en, (cont & 0xFFFFFF00u) | same});
                const u32 kk = e.r32(e.r32(gun + 0x3F4) + 0x80);
                if (kk == 2 || kk == 3 || kk == 4 || kk == 6) call_v(e, X_GUNNERY_ADD_GUN_TO_RECORD, ai, {en, gun});
                assigned = en != 0;
                break;
            }
            if (!assigned) call_v(e, X_GUN_CLEAR_BOT_FIRE_TARGET, gun, {});
        }
    }
    e.local_release(mk);
}

// ------------------------------------------------------------------ ham nho (fn 58..69)
enum : u32 {
    X_RECON_FILTER_UNDETECTED = ::game::exe::fn::other::BSP_Recon_FilterUndetectedUnit,   // fastcall(ecx = recon, edx = ent) -> eax
    X_DEVCLASS_REGISTRY_GET = ::game::exe::fn::weapons::BSP_DeviceClassRegistry_GetSingleton,     // () -> eax
    X_DEVCLASS_RESIZE_SLOTS = ::game::exe::fn::weapons::BSP_DeviceClassRegistry_ResizeSlots,     // thiscall(reg, n), ret 4
    G_PILOT_TABLE = ::game::exe::var::data::data_F8A30C,               // con tro bang (phan tu 248h)
    G_FIRING_GUN_REGISTRY = ::game::exe::var::data::data_F87294,
};
// 0x6E7C40 BSP_Bullet_BulletBlock (thiscall b) -> eax = b ? b + 170h : 0
inline u32 bullet_block_6e7c40(u32 b) { return b != 0 ? b + 0x170 : 0u; }
// 0x6E7C90 bullet_weapon_scale (thiscall b) -> st0 = [b+240h]
template <class E> inline float bullet_weapon_scale_6e7c90(E& e, u32 b) { return e.rf(b + 0x240); }
// 0x999610 BSP_PilotBot_GetAimBulletThrowMul (thiscall p) -> st0 = [[F8A30C] + [p+34h]*248h + 250h]
template <class E> inline float pilot_aim_throw_mul_999610(E& e, u32 p) {
    return e.rf(e.r32(p + 0x34) * 0x248 + e.r32(G_PILOT_TABLE) + 0x250);
}
// 0x9BB9F0 BSP_BotTaskFlikFlak_GetName -> eax = "flikflak" (0xD207B0)
inline u32 bot_task_flikflak_name_9bb9f0() { return ::game::exe::var::text::flikflak; }
// 0x72BCB0 BSP_GunBot_DefaultSlot24_One -> st0 = 1
inline float gunbot_default_slot24_72bcb0() { return 1.0f; }
// 0x71F150 BSP_WeaponDirector_FireTarget (thiscall wd) -> ResolveObject(NewestCommandTarget(wd))
template <class E> inline u32 weapon_director_fire_target_71f150(E& e, u32 wd) {
    return call_i(e, X_CMDTARGET_RESOLVE, call_i(e, X_WD_NEWEST_TARGET, wd, {}), {});
}
// 0x835840 BSP_WeaponDirector_DetectedTarget (thiscall wd) -> Recon_FilterUndetectedUnit([[wd+34h]+54h], [wd+238h])
template <class E> inline u32 weapon_director_detected_target_835840(E& e, u32 wd) {
    const u32 ent = e.r32(wd + 0x238);
    return call_fc(e, X_RECON_FILTER_UNDETECTED, e.r32(e.r32(wd + 0x34) + 0x54), ent, {});
}
// 0x442170 BSP_DeviceClassRegistry_Clear () -> ResizeSlots(registry + 4, 0)
template <class E> inline u32 device_class_registry_clear_442170(E& e) {
    const u32 r = call_i(e, X_DEVCLASS_REGISTRY_GET, 0, {});
    return call_i(e, X_DEVCLASS_RESIZE_SLOTS, r + 4, {0u});
}
// 0x518F30 BSP_HudWeaponGroupState_IsEngaged (thiscall s) -> eax = [30h] == 1 || byte [34h] || byte [35h]
template <class E> inline u32 hud_weapon_group_engaged_518f30(E& e, u32 s) {
    return (e.r32(s + 0x30) == 1 || e.r8(s + 0x34) != 0 || e.r8(s + 0x35) != 0) ? 1u : 0u;
}
// 0x6D1E50 BSP_WeaponKind_IsArtillery (ecx = kind) -> eax = kind in {2, 3, 4, 6}
inline u32 weapon_kind_is_artillery_6d1e50(u32 k) { return (k == 2 || k == 3 || k == 4 || k == 6) ? 1u : 0u; }
// 0x720E50 BSP_WeaponDirector_SetAvoidanceBytes (thiscall wd, u8, u8, u8; ret 0Ch) -> [240h..242h]
template <class E> inline void weapon_director_set_avoidance_720e50(E& e, u32 wd, u32 a, u32 b, u32 c) {
    e.w8(wd + 0x240, (u8)a);
    e.w8(wd + 0x241, (u8)b);
    e.w8(wd + 0x242, (u8)c);
}
// 0x7B98A0 BSP_FiringGunRegistry_DestructUnwind (thiscall r): [F87294] = 0, vtable r = 0xCE3818
template <class E> inline void firing_gun_registry_unwind_7b98a0(E& e, u32 r) {
    e.w32(G_FIRING_GUN_REGISTRY, 0);
    e.w32(r, ::game::exe::vtable::NoTable);
}

// ------------------------------------------------------------------ ham nho (fn 70..77)
enum : u32 {
    X_ENTCMD_ACTIVE_TARGET_DESC = ::game::exe::fn::planes::orderedTarget,  // thiscall(wd) -> eax
    X_WD_INTERNAL_CLEAR_PRIMARY = ::game::exe::fn::director::clearQueued,  // thiscall(wd, slot), ret 4
    X_GUNBOT_CONSTRUCT_BASE = ::game::exe::fn::weapons::BSP_GunBot_ConstructBase,      // thiscall(bot, x), ret 4
    G_GUNBOT_BALLISTIC_DEFAULT = ::game::exe::var::data::data_E1999C,
    X_INPUT_CONTEXTS_PUSH = ::game::exe::fn::camera::BSP_GameInputContexts_PushLevel_004d8a50,        // cdecl(game, 7 int) -> eax
    X_GUN_IS_ARTILLERY_KIND = ::game::exe::fn::gun::isArtillery,      // thiscall(gun) -> al
    X_GUNDEV_FUNCTION_IS_8_OR_9 = ::game::exe::fn::weapons::BSP_GunDevice_FunctionIs8Or9,  // thiscall(gun) -> al
};
// 0x71EDA0 BSP_WeaponDirector_ActiveTargetObject (thiscall wd) -> eax
template <class E> inline u32 weapon_director_active_target_71eda0(E& e, u32 wd) {
    if (e.r32(wd + 0x30) == 0) return 0;
    const u32 recon = e.r32(e.r32(wd + 0x34) + 0x54);
    const u32 t = call_i(e, X_CMDTARGET_RESOLVE, call_i(e, X_ENTCMD_ACTIVE_TARGET_DESC, wd, {}), {});
    return call_fc(e, X_RECON_FILTER_UNDETECTED, recon, t, {});
}
// 0x720CA0 BSP_WeaponDirector_ClearAllCommandSlots (thiscall wd): slot 9..0 (wd+54h+1Ch*i) khac 0 -> 0x720850(i)
template <class E> inline void weapon_director_clear_all_slots_720ca0(E& e, u32 wd) {
    for (i32 i = 9; i >= 0; --i)
        if (e.r32(wd + 0x54 + 0x1C * (u32)i) != 0) call_v(e, X_WD_INTERNAL_CLEAR_PRIMARY, wd, {(u32)i});
}
// 0x6DEE40 BSP_GunBot_AngleWithinTolerance (a, b, tol; ret 0Ch) -> eax = |wrap(a - b)| <= tol (NaN -> 0)
inline u32 gunbot_angle_within_tol_6dee40(float a, float b, float tol) {
    const float d = fabs_bits(sub_wrapped_438b10(a, b));
    return (tol < d || tol != tol || d != d) ? 0u : 1u;
}
// 0x8FEFD0 BSP_GunBot_ConstructBallisticClass (thiscall bot) -> eax = bot
template <class E> inline u32 gunbot_construct_ballistic_8fefd0(E& e, u32 bot) {
    call_v(e, X_GUNBOT_CONSTRUCT_BASE, bot, {e.r32(G_GUNBOT_BALLISTIC_DEFAULT)});
    e.w32(bot, ::game::exe::var::rdata::rdata_D18238);
    e.w32(bot + 0x1C, ::game::exe::var::rdata::rdata_D18220);
    e.wf(bot + 0x64, 0.0f);
    e.w32(bot + 0x68, 0);
    return bot;
}
// 0x689FE0 BSP_InGameInterface_SetTorpedoBoatInputContexts () -> PushLevel(game, 6, 4, 11h, 12h, 0Ch, 0Bh, 0)
template <class E> inline u32 set_torpedo_boat_input_contexts_689fe0(E& e) {
    return call_i(e, X_INPUT_CONTEXTS_PUSH, 0, {e.r32(G_GAME), 6u, 4u, 0x11u, 0x12u, 0xCu, 0xBu, 0u});
}
// 0x5190A0 BSP_HudBomberScreenObserver_OnReleased (thiscall o, x; ret 4)
template <class E> inline void hud_bomber_observer_released_5190a0(E& e, u32 o, u32 x) {
    if (x == e.r32(o + 0x14)) e.w32(o + 0x14, 0);
    else if (x == e.r32(o + 0x20)) e.w32(o + 0x20, 0);
}
// 0x954210 BSP_Unit_GunAimMessageAcceptsDevice (thiscall unit, type, gun; ret 8) -> al
template <class E> inline u8 unit_aim_msg_accepts_device_954210(E& e, u32 unit, u32 type, u32 gun) {
    (void)unit;
    if (gun == 0 || (gun_is_operational_729f10(e, gun) & 0xFF) == 0) return 0;
    if (type == 1 || type == 2) {
        const u32 k = e.r32(e.r32(gun + 0x3F4) + 0x80);
        if (k == 1 || k == 5 || k == 6) return 1;
        if (type == 2) return (call_i(e, X_GUN_IS_TORPEDO_LAUNCHER, gun, {}) & 0xFF) != 0 ? 1 : 0;
        return 0;
    }
    if (type == 3) return (call_i(e, X_GUN_IS_ARTILLERY_KIND, gun, {}) & 0xFF) != 0 ? 1 : 0;
    if (type == 4) return e.r32(e.r32(gun + 0x3F4) + 0x80) == 7 ? 1 : 0;
    if (type == 5) return (call_i(e, X_GUNDEV_FUNCTION_IS_8_OR_9, gun, {}) & 0xFF) != 0 ? 1 : 0;
    return 0;
}

// ------------------------------------------------------------------ bot bom/ngu loi/ten lua nho (fn 77..80)
enum : u32 {
    X_UNIT_REQUEST_ORDNANCE_RELEASE = ::game::exe::fn::planes::releaseOrdnance,  // thiscall(unit)
    X_BOTTASK_ROCKET_CONSTRUCT = ::game::exe::fn::weapons::BSP_BotTaskRocket_Construct,       // thiscall(task, a, b), ret 8 -> eax
    X_BOTTASK_TORPEDO_SET_STATE = ::game::exe::fn::network::BotTaskTorpedo_SetState,      // thiscall(task, state*), ret 4
    G_TORPEDO_ENTRY_FLAG = ::game::exe::var::ai::squadronsStayValue,             // byte
};
// 0x9C7FF0 BSP_BotTaskDiveBomb_DumpRemainingRounds (thiscall t): tha het [424h] qua 0x7BBBA0 neu [u+72Ch].vt[38h]();
// [424h] = 0; tail vt[8] cua trang thai [310h].
template <class E> inline u32 bot_dive_bomb_dump_rounds_9c7ff0(E& e, u32 t) {
    const u32 u = e.r32(t + 0x3FC);
    if (u != 0 && (call_i(e, vfn(e, u + 0x72C, 0x38), u + 0x72C, {}) & 0xFF) != 0 && (i32)e.r32(t + 0x424) > 0) {
        do {
            call_v(e, X_UNIT_REQUEST_ORDNANCE_RELEASE, e.r32(t + 0x3FC), {});
            e.w32(t + 0x424, e.r32(t + 0x424) - 1);
        } while ((i32)e.r32(t + 0x424) > 0);
    }
    const u32 c = e.r32(t + 0x310);
    e.w32(t + 0x424, 0);
    return c != 0 ? call_i(e, vfn(e, c, 8), c, {}) : 0u;
}
// 0x7B6C00 BSP_BotStateRocketGoTowards_Ready (thiscall s) -> eax = byte[20h] && 2*cls[188h] + a[38h] > [18h]
template <class E> inline u32 bot_rocket_go_towards_ready_7b6c00(E& e, u32 s) {
    if (e.r8(s + 0x20) == 0) return 0;
    const u32 a = e.r32(s + 4);
    const float v = e.rf(s + 0x18), c = e.rf(e.r32(a + 8) + 0x188), d = e.rf(a + 0x38);
    if (pc_mode() == PC53) return ((double)c + (double)c) + (double)d > (double)v ? 1u : 0u;
    return (c + c) + d > v ? 1u : 0u;
}
// 0x7B7FD0 BSP_BotTask_MakeRocket (fastcall a, b) -> eax = new(708h) -> BotTaskRocket_Construct(a, b) | 0
template <class E> inline u32 bot_task_make_rocket_7b7fd0(E& e, u32 a, u32 b) {
    const u32 p = call_i(e, X_OPERATOR_NEW, 0, {0x708u});
    return p != 0 ? call_i(e, X_BOTTASK_ROCKET_CONSTRUCT, p, {a, b}) : 0u;
}
template <class E> inline u32 bot_switch_state(E& e, u32 t, u32 st) {
    const u32 cur = e.r32(t + 0x310);
    if (st == cur) return cur;
    if (cur != 0) call_v(e, vfn(e, cur, 8), cur, {});
    e.w32(t + 0x310, st);
    return call_i(e, vfn(e, st, 4), st, {});
}
// 0x9D3F60 BSP_BotTaskTorpedo_ChooseEntryState (thiscall t)
template <class E> inline void bot_torpedo_choose_entry_9d3f60(E& e, u32 t) {
    const u32 c = e.r32(t + 0x404);
    if (e.r32(c + 0x370) == 0) { bot_switch_state(e, t, t + 0x740); return; }
    if (e.r8(t + 0x52A) == 0 && !(e.r8(c + 0x369) != 0 && e.r8(G_TORPEDO_ENTRY_FLAG) != 0)) {
        call_v(e, X_BOTTASK_TORPEDO_SET_STATE, t, {t + 0x618});
        return;
    }
    bot_switch_state(e, t, e.r8(t + 0x529) != 0 ? t + 0x710 : t + 0x6B4);
}

// ------------------------------------------------------------------ dieu phoi harness (fn 52..)
template <class E>
inline int weapon_call_more(int fn, E& e, u32 self, const u32* a, int n, u32* eax, float* st0) {
    (void)st0;
    (void)eax;
    auto U = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(U(i)); };
    switch (fn) {
    case 52: gun_set_barrel_reload_timer_72cf00(e, self, U(0), F(1), U(2)); return 0;
    case 53: gun_spawn_shot_and_effects_72f830(e, self, U(0), U(1), U(2), U(3)); return 0;
    case 54: *st0 = unit_rate_expected_damage_95eb40(e, self, U(0)); return 0;
    case 55: rocket_air_step_80a000(e, self, F(0)); return 0;
    case 56: unit_apply_gun_aim_msg_959c20(e, self, U(0)); return 0;
    case 57: unit_gunnery_ai_tick_864fe0(e, self, F(0)); return 0;
    case 58: *eax = bullet_block_6e7c40(self); return 0;
    case 59: *st0 = bullet_weapon_scale_6e7c90(e, self); return 0;
    case 60: *st0 = pilot_aim_throw_mul_999610(e, self); return 0;
    case 61: *eax = bot_task_flikflak_name_9bb9f0(); return 0;
    case 62: *st0 = gunbot_default_slot24_72bcb0(); return 0;
    case 63: *eax = weapon_director_fire_target_71f150(e, self); return 0;
    case 64: *eax = weapon_director_detected_target_835840(e, self); return 0;
    case 65: *eax = device_class_registry_clear_442170(e); return 0;
    case 66: *eax = hud_weapon_group_engaged_518f30(e, self); return 0;
    case 67: *eax = weapon_kind_is_artillery_6d1e50(self); return 0;
    case 68: weapon_director_set_avoidance_720e50(e, self, U(0), U(1), U(2)); return 0;
    case 69: firing_gun_registry_unwind_7b98a0(e, self); return 0;
    case 70: *eax = weapon_director_active_target_71eda0(e, self); return 0;
    case 71: weapon_director_clear_all_slots_720ca0(e, self); return 0;
    case 72: *eax = gunbot_angle_within_tol_6dee40(F(0), F(1), F(2)); return 0;
    case 73: *eax = gunbot_construct_ballistic_8fefd0(e, self); return 0;
    case 74: *eax = set_torpedo_boat_input_contexts_689fe0(e); return 0;
    case 75: hud_bomber_observer_released_5190a0(e, self, U(0)); return 0;
    case 76: *eax = unit_aim_msg_accepts_device_954210(e, self, U(0), U(1)); return 0;
    case 77: bot_dive_bomb_dump_rounds_9c7ff0(e, self); return 0;
    case 78: *eax = bot_rocket_go_towards_ready_7b6c00(e, self); return 0;
    case 79: *eax = bot_task_make_rocket_7b7fd0(e, self, U(0)); return 0;
    case 80: bot_torpedo_choose_entry_9d3f60(e, self); return 0;
    //@@DISPATCH
    default: return 1;
    }
}

}  // namespace weapon
