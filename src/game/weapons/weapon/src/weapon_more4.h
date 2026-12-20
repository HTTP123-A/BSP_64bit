// weapon_more4.h - luot 4 (11/12): ham weapon dich tu ma may exe (capstone, asm\<addr>_*.asm), fn 147..
// Quy uoc nhu weapon_more3.h: template<class E> tren Env guns (dia chi 32-bit), ham con chua port qua e.call.
// Chuoi x87 nhieu buoc trong thanh ghi -> template R (float = PC24, double = PC53), chon theo pc_mode().
// CHUA THU TRONG GAME.
#pragma once
#include "weapon_more3.h"

namespace weapon_groups { bool isMissileLauncher(unsigned gun); }   // own/weapons/parts/weapon_groups.cpp, used by hud_layout_sights_t (0x547A20)

namespace weapon {

// ------------------------------------------------------------------ la nho (luot 4)
// 0x438AA0 BSP_Math_AddWrappedAngle (stdcall a, b; ret 8): wrap(a + b), lap +-2pi, luu float moi vong (= guns_aa).
inline float add_wrapped_438aa0_w(float a, float b) {
    float v = a + b;
    if (kNegPi >= v) {
        do { v = v + kTwoPi; } while (kNegPi >= v);
    } else {
        while (v > kPi) v = v - kTwoPi;
    }
    return v;
}
// 0x7BA2E0 BSP_Math_HeadingToDirectionXZ (ecx = out, float h; ret 4) -> eax = out:
// a = (float)(pi/2 - h); 0 > a -> a = (float)(a + 2pi); out = {cos a, 0, sin a} (FSTP dword).
inline V3 heading_to_dir_xz_7ba2e0(float h) {
    float a = (float)(1.5707963705062866 - (double)h);
    if (0.0f > a) a = (float)((double)a + kTwoPiD);
    return V3{(float)std::cos((double)a), 0.0f, (float)std::sin((double)a)};
}
// 0x7B4E90 BSP_Vector3_CompassHeading (ecx = v) -> st0: h = (float)(pi/2 - (float)atan2(z, x)) (kiem trong Unicorn); 0 > h -> h += 2pi.
inline float compass_heading_7b4e90(const V3& v) {
    const float t = (float)std::atan2((double)v.z, (double)v.x);
    float h = (float)(1.5707963705062866 - (double)t);
    if (0.0f > h) h = (float)((double)h + kTwoPiD);
    return h;
}

// ------------------------------------------------------------------ 0x72BF10 BSP_Gun_CreateProjectile (fn 147)
// thiscall(gun, a1, a2, a3; ret 0Ch) -> eax = ket qua 0x9555A0 (Owner_RegisterProjectile).
// Co "gan nguoi choi": [gun+3FCh] == 0, doi tuong nguoi choi [E188D8h] co vt[5Ch](6), khoang cach^2 tu vi tri ban
// [gun+408h..410h] toi nguoi choi < 22500 (150 m) va chu gun khac nguoi choi -> co = 1.
// Lop dan [[gun+3F8h]+34h]->vt[20h](0, [owner+54h], a1, a2, a3, co, [gun+41Ch]) -> proj; gan ID, vt[1E4h](proj) tren gun,
// [gun+474h] = [F876A4h]; lop [gun+3F4h]+95h != 0 -> cong van toc chu (owner->vt[34h]) vao proj; [43Ch] != 1 ->
// proj->vt[20h]((float)n); proj->vt[34h](&{1,1,1}, &{0,0,0}); [proj+1Ch] = phe (tau me cua may bay neu co).
enum : u32 {
    G_PLAYER_ENTITY = ::game::exe::var::playerObject,
    G_F876A4 = ::game::exe::var::gameTime,
    X_OWNER_REGISTER_PROJECTILE = ::game::exe::fn::shot::addShot,   // thiscall(owner, proj), ret 4
};
template <class E> inline u32 gun_create_projectile_72bf10(E& e, u32 gun, u32 a1, u32 a2, u32 a3) {
    u32 near_player = 0;
    if (e.r32(gun + 0x3FC) == 0) {
        const u32 p = e.r32(G_PLAYER_ENTITY);
        if (p != 0 && (call_i(e, vfn(e, p, 0x5C), p, {6u}) & 0xFF) != 0) {
            const u32 pl = e.r32(G_PLAYER_ENTITY);
            pose_refresh(e, pl);
            const u32 pl2 = e.r32(G_PLAYER_ENTITY);
            const V3 d{e.rf(gun + 0x408) - e.rf(pl + 0xFC), e.rf(gun + 0x40C) - e.rf(pl + 0x100),
                       e.rf(gun + 0x410) - e.rf(pl + 0x104)};
            if (22500.0f > length_sq_4193e0(d) && e.r32(gun + 0x3F0) != pl2) near_player = 1;
        }
    }
    const u32 cls = e.r32(e.r32(gun + 0x3F8) + 0x34);
    const u32 owner = e.r32(gun + 0x3F0);
    const u32 proj = call_i(e, vfn(e, cls, 0x20), cls,
                            {0u, e.r32(owner + 0x54), a1, a2, a3, near_player, e.r32(gun + 0x41C)});
    e.w32(e.r32(proj + 0xCC) + 0x58, e.r32(gun + 0x58));
    e.w32(e.r32(proj + 0xCC) + 0x54, e.r32(e.r32(gun + 0x3F0) + 0x54));
    call_v(e, vfn(e, gun, 0x1E4), gun, {proj});
    e.w32(gun + 0x474, e.r32(G_F876A4));
    const u32 mk = e.local_mark();
    if (e.r8(e.r32(gun + 0x3F4) + 0x95) != 0) {
        const u32 o = e.r32(gun + 0x3F0);
        const u32 tmp = e.local(16);
        const u32 v = call_i(e, vfn(e, o, 0x34), o, {tmp});
        e.wf(proj + 0x48, e.rf(v));
        e.wf(proj + 0x4C, e.rf(v + 4));
        e.wf(proj + 0x50, e.rf(v + 8));
        e.wf(proj + 8, e.rf(proj + 0x48) + e.rf(proj + 8));
        e.wf(proj + 0xC, e.rf(proj + 0x4C) + e.rf(proj + 0xC));
        e.wf(proj + 0x10, e.rf(proj + 0x50) + e.rf(proj + 0x10));
    }
    const i32 n = (i32)e.r32(gun + 0x43C);
    if (n != 1) call_v(e, vfn(e, proj, 0x20), proj, {bitsf((float)n)});
    const u32 ones = e.local(16), zeros = e.local(16);
    v3_store(e, ones, V3{1.0f, 1.0f, 1.0f});
    v3_store(e, zeros, V3{0.0f, 0.0f, 0.0f});
    call_v(e, vfn(e, proj, 0x34), proj, {ones, zeros});
    e.local_release(mk);
    const u32 side = e.r32(gun + 0x1AC);
    e.w32(proj + 0x1C, side);
    if (side == 8 && (call_i(e, vfn(e, gun, 0x5C), gun, {0x21u}) & 0xFF) != 0) {
        u32 b = e.r32(gun + 0x3F0);
        if (b != 0 && (call_i(e, vfn(e, b, 0x5C), b, {0xFu}) & 0xFF) != 0 && e.rf(b + 0x914) > 0.0f)
            b = e.r32(e.r32(b + 0x9D4) + 0x3D0);
        e.w32(proj + 0x1C, e.r32(b + 0x1B0));
    }
    return call_i(e, X_OWNER_REGISTER_PROJECTILE, e.r32(gun + 0x3F0), {proj});
}

// ------------------------------------------------------------------ *Class_CreateProjectile (fn 148..150)
// thiscall(cls, a1 (ctor), a2 (-> proj+54h), V3* a3 (vi tri), V3* a4 (van toc), a5..a7 khong dung; ret 1Ch)
// -> eax = proj + 310h. Chung than cho Rocket (0x80ADE0, 498h, 0x80AB40), Bomb (0x6E2C00, 468h, 0x6E2670),
// DummyTarget (0x700BE0, 4A0h, 0x700A20). new + memset 0 + ctor(a1); [54h] = a2, [314h] = cls;
// vt[98h](0, [[E188A8h]+19CCh], &I4x4); [318h..] = a4 * [[314h]+50h]; [94h..9Ch] = a4; 0x85DC80(proj+74h);
// [A4h..ACh] = [370h..] = [37Ch..] = a3; byte [C8h] = [10Ch] = 0; 0x42ED50 tren chuoi con ([48h], next +44h).
enum : u32 {
    X_SCENE_INVALIDATE_SUBTREE_POSE = ::game::exe::fn::entity::forgetWorld,   // thiscall(node)
};
template <class E>
inline u32 class_create_projectile_t(E& e, u32 cls, u32 size, u32 ctor, u32 a1, u32 a2, u32 a3, u32 a4) {
    u32 p = call_i(e, X_OPERATOR_NEW2, 0, {size});
    for (u32 i = 0; i < size; i += 4) e.w32(p + i, 0);   // _memset(p, 0, size) (exe goi CRT 0xBF79F0)
    if (p != 0) p = call_i(e, ctor, p, {a1});
    e.w32(p + 0x54, a2);
    e.w32(p + 0x314, cls);
    const u32 mk = e.local_mark();
    const u32 I = e.local(64);
    for (int i = 0; i < 16; ++i) e.wf(I + 4 * i, (i % 5 == 0) ? 1.0f : 0.0f);
    call_v(e, vfn(e, p, 0x98), p, {0u, e.r32(e.r32(G_GAME) + 0x19CC), I});
    e.local_release(mk);
    const float s = e.rf(e.r32(p + 0x314) + 0x50);
    const float vx = e.rf(a4) * s, vy = e.rf(a4 + 4) * s, vz = s * e.rf(a4 + 8);
    e.wf(p + 0x318, vx);
    e.wf(p + 0x31C, vy);
    e.wf(p + 0x320, vz);
    for (u32 k = 0; k < 3; ++k) e.w32(p + 0x94 + 4 * k, e.r32(a4 + 4 * k));
    orthonormalize_rows_85dc80(e, p + 0x74);
    for (u32 k = 0; k < 3; ++k) {
        const u32 v = e.r32(a3 + 4 * k);
        e.w32(p + 0xA4 + 4 * k, v);
        e.w32(p + 0x370 + 4 * k, v);
        e.w32(p + 0x37C + 4 * k, v);
    }
    e.w8(p + 0xC8, 0);
    e.w8(p + 0x10C, 0);
    for (u32 n = e.r32(p + 0x48); n != 0; n = e.r32(n + 0x44)) call_v(e, X_SCENE_INVALIDATE_SUBTREE_POSE, n, {});
    return p + 0x310;
}
template <class E> inline u32 rocket_class_create_projectile_80ade0(E& e, u32 c, u32 a1, u32 a2, u32 a3, u32 a4) {
    return class_create_projectile_t(e, c, 0x498, ::game::exe::fn::weapons::BSP_RocketProjectile_Construct, a1, a2, a3, a4);
}
template <class E> inline u32 bomb_class_create_projectile_6e2c00(E& e, u32 c, u32 a1, u32 a2, u32 a3, u32 a4) {
    return class_create_projectile_t(e, c, 0x468, ::game::exe::fn::weapons::BSP_BombProjectile_Construct, a1, a2, a3, a4);
}
template <class E> inline u32 dummy_class_create_projectile_700be0(E& e, u32 c, u32 a1, u32 a2, u32 a3, u32 a4) {
    return class_create_projectile_t(e, c, 0x4A0, ::game::exe::fn::ai::BSP_DummyTarget_Construct, a1, a2, a3, a4);
}

// ------------------------------------------------------------------ 0x8360C0 BSP_WeaponDirector_VisitProperties (fn 151)
// thiscall(wd, visitor; ret 4): v->vt[4]({0, "_gameUnit"}); 0x71BDD0(wd, v); v->vt[8](); roi vt[0Ch](key, kieu, gia tri):
// 4 bool [220h..223h], int [238h] "fireTargetID", bool [23Ch]. Bool: exe day ca dword (3 byte tren rac), C++ day byte.
enum : u32 { X_WD_VISIT_GAMEUNIT = ::game::exe::fn::save::fn_71BDD0 };   // thiscall(wd, v), ret 4
template <class E> inline void wd_visit_properties_8360c0(E& e, u32 wd, u32 v) {
    call_v(e, vfn(e, v, 4), v, {0u, ::game::exe::var::text::gameUnit_D09E20});
    call_v(e, X_WD_VISIT_GAMEUNIT, wd, {v});
    call_v(e, vfn(e, v, 8), v, {});
    call_v(e, vfn(e, v, 0xC), v, {0u, ::game::exe::var::text::artilleryEnabled, 3u, (u32)e.r8(wd + 0x220)});
    call_v(e, vfn(e, v, 0xC), v, {0u, ::game::exe::var::text::aaEnabled, 3u, (u32)e.r8(wd + 0x221)});
    call_v(e, vfn(e, v, 0xC), v, {0u, ::game::exe::var::text::torpedoEnabled, 3u, (u32)e.r8(wd + 0x222)});
    call_v(e, vfn(e, v, 0xC), v, {0u, ::game::exe::var::text::depthChargeEnabled, 3u, (u32)e.r8(wd + 0x223)});
    call_v(e, vfn(e, v, 0xC), v, {0u, ::game::exe::var::text::fireTargetID, 4u, e.r32(wd + 0x238)});
    call_v(e, vfn(e, v, 0xC), v, {0u, ::game::exe::var::text::fireTargetIsPrimary, 3u, (u32)e.r8(wd + 0x23C)});
}

// ------------------------------------------------------------------ 0x9B75E0 BSP_BotApproachLevelBomb_Construct (fn 152)
// thiscall(o, pilot, a2; ret 8) -> eax = o. Dung cac state con (MoveTo, Follow x2, AttackRun) + bang ten.
enum : u32 {
    X_LB_APPROACH_CTOR_BASE = ::game::exe::fn::weapons::BSP_BotApproachLevelBomb_ConstructBase,     // thiscall(o, [pilot+50h], a2), ret 8
    X_BOT_STATE_REGISTRY_CTOR = ::game::exe::fn::other::BSP_BotStateRegistry_Construct,   // thiscall(reg)
    X_LB_MOVETO_CTOR = ::game::exe::fn::weapons::BSP_BotStateLevelBombMoveTo_Construct,            // thiscall(st, o, a2, f, f, f), ret 14h
    X_BOT_STATE_FOLLOW_CTOR = ::game::exe::fn::other::BSP_BotStateFollow_Construct,     // thiscall(st, o, float), ret 8
    X_LB_ATTACKRUN_CTOR = ::game::exe::fn::weapons::BSP_BotStateLevelBombAttackRun_Construct,         // thiscall(st, o), ret 4
    X_LB_REGISTER_STATE_NAMES = ::game::exe::fn::weapons::BSP_BotTaskLevelBomb_RegisterStateNames,   // thiscall(o)
};
template <class E> inline u32 levelbomb_approach_ctor_9b75e0(E& e, u32 o, u32 pilot, u32 a2) {
    call_v(e, X_LB_APPROACH_CTOR_BASE, o, {e.r32(pilot + 0x50), a2});
    call_v(e, X_BOT_STATE_REGISTRY_CTOR, o + 0xDC, {});
    const float b4 = e.rf(o + 0xB4), b0 = e.rf(o + 0xB0);
    const float b0m = (float)((double)b0 - 100.0);
    e.w32(o, ::game::exe::var::rdata::rdata_D20204);
    e.w32(o + 0xDC, ::game::exe::var::rdata::rdata_D20200);
    call_v(e, X_LB_MOVETO_CTOR, o + 0xF0, {o, a2, bitsf(b0m), bitsf(b0), bitsf(b4)});
    call_v(e, X_BOT_STATE_FOLLOW_CTOR, o + 0x13C, {o, bitsf(100.0f)});
    call_v(e, X_LB_ATTACKRUN_CTOR, o + 0x1D4, {o});
    e.w32(o + 0x200, o);
    for (u32 off : {0x208u, 0x20Cu, 0x210u, 0x204u}) e.w32(o + off, 0);
    e.w32(o + 0x1FC, ::game::exe::var::rdata::rdata_D2015C);
    e.w8(o + 0x215, 0);
    e.w8(o + 0x214, 0);
    const u32 f = o + 0x218;
    call_v(e, X_BOT_STATE_FOLLOW_CTOR, f, {o, bitsf(100.0f)});
    e.w32(f, ::game::exe::var::rdata::rdata_D201A0);
    e.w8(f + 0xA0, 0);
    e.wf(f + 0x98, -1.0f);
    e.w32(o + 0x2C0, o);
    for (u32 off : {0x2C8u, 0x2CCu, 0x2D0u, 0x2C4u}) e.w32(o + off, 0);
    e.w32(o + 0x2BC, ::game::exe::var::rdata::rdata_D20140);
    e.w32(o + 0x2E4, o);
    for (u32 off : {0x2ECu, 0x2F0u, 0x2F4u, 0x2E8u}) e.w32(o + off, 0);
    e.w32(o + 0x2E0, ::game::exe::var::rdata::rdata_D2011C);
    const float r = e.rf(e.r32(e.r32(o + 0x2E4) + 8) + 0x268);
    e.wf(o + 0x2F8, r + r);
    call_v(e, X_LB_REGISTER_STATE_NAMES, o, {});
    return o;
}

// ------------------------------------------------------------------ 0x8173E0 BSP_Ship_TorpedoThreatens (fn 153)
// thiscall(ship, torp; ret 4) -> al. Ngu loi song ([5Dh] == 0, [488h] > 0); tau ngam (vt5C(8)): |dy| > 6 -> 0;
// tau mat: -(int)[[538h]+570h] >= torp.y -> 0. Phan con lai (dy = 0): L = |d|, s = L / toc do ([[314h]+E4h]),
// tol = interp(2 -> 80 do, 6 -> 45 do; s); lech = SubWrapped(wrap([torp+46Ch]), wrap(CompassHeading(d)));
// tol > lech -> 1; nguoc lai de doa khi L < 0.5 * [[538h]+A0h].
enum : u32 { X_WRAP_ANGLE = ::game::exe::fn::other::BSP_Math_WrapAngleInPlace_Provisional };
template <class E> inline u8 ship_torpedo_threatens_8173e0(E& e, u32 ship, u32 t) {
    if (t == 0 || e.r8(t + 0x5D) != 0) return 0;
    if (0.0f >= e.rf(t + 0x488)) return 0;
    pose_refresh(e, t);
    pose_refresh(e, ship);
    V3 d{e.rf(ship + 0xFC) - e.rf(t + 0xFC), e.rf(ship + 0x100) - e.rf(t + 0x100), e.rf(ship + 0x104) - e.rf(t + 0x104)};
    if ((call_i(e, vfn(e, ship, 0x5C), ship, {8u}) & 0xFF) != 0) {
        if (fabs_bits(d.y) > 6.0f) return 0;
    } else {
        pose_refresh(e, t);
        const i32 k = -(i32)e.r32(e.r32(ship + 0x538) + 0x570);
        if ((double)k >= (double)e.rf(t + 0x100)) return 0;
    }
    d.y = 0.0f;
    const float L = length_threshold_42b2f0(d);
    const float s = L / e.rf(e.r32(t + 0x314) + 0xE4);
    const float tol = interp_clamped_419010(2.0f, 1.39626348f, 6.0f, 0.785398185f, s);
    const u32 mk = e.local_mark();
    const u32 a = e.local(16), b = a + 4;
    e.wf(a, e.rf(t + 0x46C));
    e.wf(b, compass_heading_7b4e90(d));
    wrap_angle_605070(e, a);
    wrap_angle_605070(e, b);
    const float diff = sub_wrapped_438b10(e.rf(a), e.rf(b));
    e.local_release(mk);
    if (tol > diff) return 1;   // eax = (tol > lech); |(float)eax| != 0 -> lahf/test 44h/jp -> 1
    return (0.5 * (double)e.rf(e.r32(ship + 0x538) + 0xA0) > (double)L) ? 1 : 0;
}

// ------------------------------------------------------------------ 0x838530 BSP_WeaponHitAccuracyProfile_Evaluate (fn 154)
// thiscall(p, float x, float y; ret 8) -> st0. p: [0] x0, [4] x1, [8..2Ch] bang A (10), [30h..54h] bang B (10).
// w = x < 0 ? 0.5 : interp(x0 -> 1, x1 -> 0; x). a = buoc theo bang A cua y, b = theo bang B (0.1 .. 1).
// tra b * (1 - w) + a * w.
template <class R> inline float hit_profile_table_838530(const float* t, float y) {
    int i = 0;
    while (i < 10 && !(y > t[i])) ++i;
    if (i == 0) return 0.100000001f;
    if (i == 10) return 1.0f;
    const R d = (R)0.10000000149011612;
    return interp_clamped_419010(t[i], (float)((R)(i + 1) * d), t[i - 1], (float)((R)i * d), y);
}
template <class R, class E> inline float hit_profile_eval_t(E& e, u32 p, float x, float y) {
    const float w = (0.0f > x) ? 0.5f : interp_clamped_419010(e.rf(p), 1.0f, e.rf(p + 4), 0.0f, x);
    const float wi = (float)((R)1.0 - (R)w);
    float ta[10], tb[10];
    for (int i = 0; i < 10; ++i) {
        ta[i] = e.rf(p + 8 + 4 * i);
        tb[i] = e.rf(p + 0x30 + 4 * i);
    }
    const float a = hit_profile_table_838530<R>(ta, y);
    const float b = hit_profile_table_838530<R>(tb, y);
    return (float)((R)b * (R)wi + (R)a * (R)w);
}
template <class E> inline float hit_profile_eval_838530(E& e, u32 p, float x, float y) {
    return pc_mode() == PC53 ? hit_profile_eval_t<double>(e, p, x, y) : hit_profile_eval_t<float>(e, p, x, y);
}

// ------------------------------------------------------------------ 0x85B7D0 BSP_Gun_CanBearAtRange (fn 155)
// thiscall(gun, rec, float heading, float range; ret 0Ch) -> al. Lop [80h]: 8 -> 1; range > [rec+60h] -> 0;
// 7 (ong phong) -> FilterHeading(heading, [E0B588h] * 0.5) != FLT_MAX; 9 / phao xa (0x5459B0): giai cung dan dao
// 0x955630(pose 0, tgt = huong * range, org F87574h, toc do [rec+50h]) -> yaw = -yaw. Cuoi: CanReachAngles
// (yaw +- 3 do, pitch) ca hai.
enum : u32 {
    X_TG_CAN_REACH_ANGLES = ::game::exe::fn::weapons::BSP_TurningGun_CanReachAngles,     // da port (fn 42) - goi qua exe
    G_E0B588 = ::game::exe::var::torpedoYawSearch,
    G_ORIGIN_F87574 = ::game::exe::var::nowhere,
};
template <class E> inline u8 gun_can_bear_at_range_85b7d0(E& e, u32 gun, u32 rec, float heading, float range) {
    const u32 cls = e.r32(gun + 0x3F4);
    const u32 kind = e.r32(cls + 0x80);
    if (kind == 8) return 1;
    if (range > e.rf(rec + 0x60)) return 0;
    if (kind == 7) {
        const float h = (float)((double)e.rf(G_E0B588) * 0.5);
        const double r = call_d(e, X_TG_FILTER_HEADING, gun, {bitsf(heading), bitsf(h)});
        return (r == 3.4028234663852886e+38) ? 0 : 1;
    }
    const u32 mk = e.local_mark();
    const u32 L = e.local(32);
    const u32 pitch = L, yaw = L + 4, tgt = L + 16;
    e.wf(pitch, 0.0f);
    e.wf(yaw, heading);
    if (e.r32(cls + 0x80) == 9 || (call_i(e, X_GUN_IS_ARTILLERY_KIND, gun, {}) & 0xFF) != 0) {
        const V3 d = heading_to_dir_xz_7ba2e0(heading);
        v3_store(e, tgt, V3{range * d.x, d.y * range, d.z * range});
        const u32 ok = call_fc(e, X_GUN_SOLVE_GRAVITY_ARC, 0, tgt, {G_ORIGIN_F87574, e.r32(rec + 0x50), pitch, yaw});
        if ((ok & 0xFF) == 0) {
            e.local_release(mk);
            return 0;
        }
        e.wf(yaw, -0.0f - e.rf(yaw));
    }
    const float y = e.rf(yaw), p = e.rf(pitch);
    e.local_release(mk);
    const float k3 = 0.052359879f;
    if ((call_i(e, X_TG_CAN_REACH_ANGLES, gun, {bitsf(add_wrapped_438aa0_w(y, k3)), bitsf(p)}) & 0xFF) == 0) return 0;
    if ((call_i(e, X_TG_CAN_REACH_ANGLES, gun, {bitsf(sub_wrapped_438b10(y, k3)), bitsf(p)}) & 0xFF) == 0) return 0;
    return 1;
}

// ------------------------------------------------------------------ 0x9C70A0 BSP_BotTaskDiveBomb_DestructApproachBlock (fn 156)
enum : u32 {
    X_LAND_SHARED_STATE_DESTROY = ::game::exe::fn::other::BSP_LandSharedState_Destroy,
    X_FOLLOW_OBSERVER_MEMBER_DESTROY = ::game::exe::fn::followObserverMember::destroy,
    X_LAND_MOVETO_STATE_DESTROY = ::game::exe::fn::other::BSP_LandMoveToState_Destroy,
    X_BOT_STATE_REGISTRY_DESTROY = ::game::exe::fn::other::BSP_BotStateRegistry_Destroy,
    X_CALLBACK_OWNER_DESTROY = ::game::exe::fn::observer::end,
};
template <class E> inline void divebomb_destruct_approach_9c70a0(E& e, u32 o) {
    for (u32 off : {0x3C4u, 0x3A4u, 0x380u, 0x35Cu, 0x33Cu, 0x30Cu}) call_v(e, X_LAND_SHARED_STATE_DESTROY, o + off, {});
    for (u32 off : {0x26Cu, 0x1CCu, 0x134u}) {
        call_v(e, X_FOLLOW_OBSERVER_MEMBER_DESTROY, o + off + 0x18, {});
        call_v(e, X_LAND_SHARED_STATE_DESTROY, o + off, {});
    }
    call_v(e, X_LAND_MOVETO_STATE_DESTROY, o + 0xF8, {});
    call_v(e, X_BOT_STATE_REGISTRY_DESTROY, o != 0 ? o + 0xE4 : 0u, {});
    call_v(e, X_CALLBACK_OWNER_DESTROY, o + 0x30, {});
}

// ------------------------------------------------------------------ 0x547480 BSP_HudWeaponGroup_GunSightStatus (fn 157)
// thiscall(scr, unit, gun, mode, p4, float pitch, float yaw; ret 18h) -> eax: 0 gun chet, 1 hong, 2 khong ngam duoc /
// bi che / ngoai tam, 3 lech goc, 4 san sang, 5 ong phong chua nap. Byte [gun+490h] = 1 khi muc tieu bi che/ngoai tam.
// Ong phong (lop 7): lech = -SubWrapped(yaw, unit->vt50()) (gioi han 1 vong) -> FilterHeading(lech, [E0B588h]);
// = FLT_MAX -> 2; |SubWrapped(r, [gun+480h])| > [E0B588h] -> 3 : 4.
// Phao: mode 5 -> huong z cua [scr+40h] (0x957BD0 + 0x955830); khac -> tia (pitch, yaw) 0x957740 + cung dan 0x955630.
// Don vi [[scr+20h]+14h] vt5C(1Ch): ngoai tam ([+7D0h], doi ban 0x5457C0) / tia 0x98ADD0 trung chinh no -> 2.
// Cuoi: cua so ban 0x7F60A0 tren slot [[unit+538h]+94h][gun+38Ch]; lech pitch/yaw > 3 do (mode 5) / 5 do -> 3 : 4.
enum : u32 {
    X_GUN_IS_OPERATIONAL_X = ::game::exe::fn::gun::isOperational,          // da port (fn 12) - goi qua exe
    X_GUN_ANY_BARREL_TIMER_BELOW = ::game::exe::fn::weapons::BSP_Gun_AnyBarrelTimerBelowThreshold,    // thiscall(gun) -> al
    X_POSE_WORLD_POS_REFRESHED = ::game::exe::fn::entity::worldPosition,      // thiscall(ent) -> eax = ent+FCh (refresh neu can)
    X_SPATIAL_INDEX_GET = ::game::exe::fn::hit::space,             // cdecl() -> eax
    X_SPATIAL_QUERY_SEGMENT = ::game::exe::fn::hit::lineThroughTree,         // thiscall(idx, V3* a, V3* b, x, HitRecord*, 0), ret 14h -> al
};
template <class R, class E>
inline u32 hud_gun_sight_status_t(E& e, u32 scr, u32 unit, u32 gun, u32 mode, u32 p4, float pitch, float yaw) {
    e.w8(gun + 0x490, 0);
    if (e.r8(gun + 0x5D) != 0) return 0;
    if ((call_i(e, X_GUN_IS_OPERATIONAL_X, gun, {}) & 0xFF) == 0) return 1;
    if (e.r32(scr + 0x40) == 0) return 2;
    const float kTol = e.rf(G_E0B588);
    if (e.r32(e.r32(gun + 0x3F4) + 0x80) == 7) {
        if ((call_i(e, X_GUN_ANY_BARREL_TIMER_BELOW, gun, {}) & 0xFF) == 0) return 5;
        const float h = call_f(e, vfn(e, unit, 0x50), unit, {});
        float v = -sub_wrapped_438b10(yaw, h);
        if ((double)v > 3.1415927410125732) v = (float)((double)v - kTwoPiD);
        if (-3.1415927410125732 >= (double)v) v = (float)((double)v + kTwoPiD);
        const float r = call_f(e, X_TG_FILTER_HEADING, gun, {bitsf(v), bitsf(e.rf(G_E0B588))});
        if (r == 3.40282347e+38f) return 2;
        const float d = fabs_bits(sub_wrapped_438b10(r, e.rf(gun + 0x480)));
        return d > e.rf(G_E0B588) ? 3u : 4u;
    }
    (void)kTol;
    const u32 mk = e.local_mark();
    const u32 L = e.local(64);
    const u32 aim = L, apitch = L + 0x10, ayaw = L + 0x14, tmp = L + 0x20, end = L + 0x30;
    if (mode == 5) {
        const u32 ref = e.r32(scr + 0x40);
        const u32 M = call_i(e, X_POSE_GET_WORLD_MATRIX, ref, {});
        const u32 p_ = tmp, y_ = tmp + 4;
        to_pitch_yaw_521370(e, v3_load(e, M + 0x20), p_, y_);
        const u32 pos = call_i(e, X_POSE_WORLD_POS_REFRESHED, e.r32(scr + 0x40), {});
        call_fc(e, X_UNIT_AIM_DIR_FROM_MSG, unit, gun,
                {e.r32(pos), e.r32(pos + 4), e.r32(pos + 8), e.r32(y_), e.r32(p_), e.r32(scr + 0x54), aim});
        call_fc(e, X_DEVICE_AIM_TO_LOCAL, gun, aim, {apitch, ayaw});
    } else {
        v3_store(e, tmp, dir_from_angles_4b4d80(pitch, yaw));
        call_fc(e, X_AIM_RESOLVE_RAY, unit, p4, {tmp, aim, gun});
        const u32 sp = e.r32(e.r32(e.r32(gun + 0x3F8) + 0x34) + 0x50);
        const u32 pos = call_i(e, X_POSE_WORLD_POS_REFRESHED, gun, {});
        if ((call_fc(e, X_GUN_SOLVE_GRAVITY_ARC, unit, aim, {pos, sp, apitch, ayaw}) & 0xFF) == 0) {
            e.local_release(mk);
            return 2;
        }
    }
    auto done = [&](u32 r) { e.local_release(mk); return r; };
    const u32 o = e.r32(scr + 0x20);
    const u32 u = e.r32(o + 0x14);
    if ((call_i(e, vfn(e, u, 0x5C), u, {0x1Cu}) & 0xFF) != 0) {
        const u32 g20 = e.r32(scr + 0x20);
        const float range = (float)(i32)e.r32(e.r32(g20 + 0x14) + 0x7D0);
        const u32 tg = e.r32(scr + 0x54);
        bool los = tg != 0 && (call_i(e, X_ENTITY_HOSTILE_TO_PARTY, e.r32(g20 + 0x14), {e.r32(tg + 0x54)}) & 0xFF) != 0;
        if (!los) {
            const u32 pos = call_i(e, X_POSE_WORLD_POS_REFRESHED, e.r32(g20 + 0x14), {});
            const V3 d{e.rf(aim) - e.rf(pos), e.rf(aim + 4) - e.rf(pos + 4), e.rf(aim + 8) - e.rf(pos + 8)};
            const float l2 = len_sq_427e30<R>(d);
            const float r2 = (float)((R)range * (R)range);
            if (r2 > l2) {
                e.w8(gun + 0x490, 1);
                return done(2);
            }
        }
        const u32 hr = e.local(0x60);
        call_v(e, X_HITRECORD_RESET, hr, {});
        const u32 gp = call_i(e, X_POSE_WORLD_POS_REFRESHED, gun, {});
        const V3 d{e.rf(aim) - e.rf(gp), e.rf(aim + 4) - e.rf(gp + 4), e.rf(aim + 8) - e.rf(gp + 8)};
        const V3 s = scale_to_414260(normalize_419510(d), range);
        v3_store(e, end, V3{s.x + e.rf(gp), s.y + e.rf(gp + 4), s.z + e.rf(gp + 8)});
        const u32 idx = call_i(e, X_SPATIAL_INDEX_GET, 0, {});
        const u32 ow = e.r32(gun + 0x3F0);
        const u32 x = call_i(e, vfn(e, ow, 0x20), ow, {});
        bool hit = false;
        if ((call_i(e, X_SPATIAL_QUERY_SEGMENT, idx, {gp, end, x, hr, 0u}) & 0xFF) != 0) {
            const u32 ent = e.r32(hr);
            if (ent != 0 && (call_i(e, vfn(e, ent, 0x5C), ent, {5u}) & 0xFF) != 0) {
                const u32 uu = e.r32(e.r32(scr + 0x20) + 0x14);
                hit = (ent == uu) || e.r32(ent + 0x71C) == uu;
            }
        }
        if (hit) e.w8(gun + 0x490, 1);
        call_v(e, X_HITRECORD_DESTROY, hr, {});
        if (hit) return done(2);
    }
    const u32 slot = call_i(e, X_REFPTR_ARRAY_AT_GROW, e.r32(unit + 0x538) + 0x94, {e.r32(gun + 0x38C)});
    if ((call_i(e, X_GUN_FIRE_WINDOW, e.r32(slot), {e.r32(ayaw), e.r32(apitch)}) & 0xFF) == 0) return done(2);
    const float dp = fabs_bits(sub_wrapped_438b10(e.rf(gun + 0x484), e.rf(apitch)));
    const float lim = (mode == 5) ? 0.052359879f : 0.0872664675f;
    if (dp > lim) return done(3);
    const float dy = fabs_bits(sub_wrapped_438b10(e.rf(gun + 0x480), e.rf(ayaw)));
    return done(dy > lim ? 3u : 4u);
}
template <class E>
inline u32 hud_gun_sight_status_547480(E& e, u32 scr, u32 unit, u32 gun, u32 mode, u32 p4, float pitch, float yaw) {
    return pc_mode() == PC53 ? hud_gun_sight_status_t<double>(e, scr, unit, gun, mode, p4, pitch, yaw)
                             : hud_gun_sight_status_t<float>(e, scr, unit, gun, mode, p4, pitch, yaw);
}

// ------------------------------------------------------------------ 0x547A20 BSP_HudWeaponGroup_LayoutSightsForKind (fn 158)
// thiscall(scr, kind; ret 4). Duyet moi don vi [scr+20h] (18h byte/muc, so [24h]) -> chuoi gun [u+48h] (next +44h):
// gun hop loai (kind 2..4 phao xa, 5 ngu loi, 7 lop 7, 9 lop 9 -> byte [D5h] = 1) -> 1 cap widget (o ebx; thieu thi
// clone [FCh]/[D8h] vao mang [E4h]/[F0h]); trang thai: nap dan (6) + thanh tien do, hoac GunSightStatus; vt88(trang
// thai, 0, 1.0). Chi so o duoc day vao vector tam A (slot [p+0Eh] != 0) / B. Thua -> vt34(0). Xep A, B thanh cung tron
// (0.2094 rad/o) quanh ([48h], [4Ch]). Vector tam dung dung push_back exe 0x442190 + free (local cua ham).
enum : u32 {
    X_GUI_WIDGET_CLONE_SUBTREE = ::game::exe::fn::widget::clone,   // thiscall(w, 0), ret 4 -> eax
    X_PTRARRAY_RESERVE_E4 = ::game::exe::fn::other::TMPL_PtrArray_Reserve_00545cb0,        // thiscall(arr, n), ret 4
    X_PTRARRAY_RESERVE_F0 = ::game::exe::fn::other::TMPL_PtrArray_Reserve_00545d10,        // thiscall(arr, n), ret 4
    X_GUN_ANY_BARREL_READY_X = ::game::exe::fn::gun::anyBarrelReadyWithin,     // da port (fn 16) - goi qua exe
    X_GUN_INDEX_READIEST_BARREL = ::game::exe::fn::weapons::BSP_Gun_IndexOfReadiestBarrel,  // thiscall(gun) -> eax
    X_GUI_WIDGET_SET_QUAD_FLOATS = ::game::exe::fn::hud::BSP_GuiWidget_SetQuadFloats, // thiscall(w, f, f, f, f), ret 10h
    X_HUD_GUN_SIGHT_STATUS = ::game::exe::fn::weapons::BSP_HudWeaponGroup_GunSightStatus,       // da port (fn 157) - goi qua exe
    X_VECU32_PUSH_BACK = ::game::exe::fn::other::fn_442190,           // thiscall(vec, u32*), ret 4
    X_GUI_WIDGET_SET_LOCAL_POS_BOUNDS = ::game::exe::fn::widget::setLocalPlace,  // thiscall(w, V3*), ret 4
};
template <class E> inline void hud_ptrarray_push(E& e, u32 arr, u32 reserve_fn, u32 w) {
    const u32 cap = e.r32(arr + 8);
    if (e.r32(arr + 4) == cap) {
        u32 n = cap + cap;
        if ((i32)n <= 1) n = 1;
        call_v(e, reserve_fn, arr, {n});
    }
    const u32 at = e.r32(arr) + e.r32(arr + 4) * 4;
    if (at != 0) e.w32(at, w);
    e.w32(arr + 4, e.r32(arr + 4) + 1);
}
template <class R> inline float hud_arc_mul_add(float a, double k, float b) {
    if (sizeof(R) == sizeof(float)) return (float)((float)((double)a * k) + b);   // x87 PC24: lam tron tich roi tong
    return (float)((double)a * k + (double)b);
}
template <class R> inline float hud_arc_sub_mul(float b, float a, double k) {
    if (sizeof(R) == sizeof(float)) return (float)(b - (float)((double)a * k));
    return (float)((double)b - (double)a * k);
}
// MOD (HUD-DOTS 20/12): one icon per gun of the group, but a missile launcher of the mod is no gun of a stock group. Its device Function puts it in one
// (Harpoon = TORPEDO, Tomahawk = LIGHTARTILLERY, SM-2 = FLAK) so that the missile code and the AI find it, yet the player fires it from the missile groups 6 / 7
// (weapon_groups.h: Unit_HasWeaponGroup, the gun-aim filter and the missile keys ask the same missileGroupOf). The exe counted it: the Burke showed 2 gun and
// 3 torpedo icons for 1 gun and 2 tubes (owner 20/12). The rule lives once, in own/weapons/parts/weapon_groups.cpp (the twin row in own/lanec_scene calls it too).
template <class R, class E> inline void hud_layout_sights_t(E& e, u32 scr, u32 kind) {
    if (e.r32(scr + 0x24) == 0 || e.r32(e.r32(scr + 0x20) + 0x14) == 0) return;
    if (e.r32(scr + 0x40) == 0) return;
    e.w8(scr + 0xD5, 0);
    const u32 mk = e.local_mark();
    const u32 L = e.local(0x60);
    const u32 pos = L, pitch = L + 0x10, yaw = L + 0x14, idx = L + 0x18, vA = L + 0x20, vB = L + 0x30, rect = L + 0x40;
    {
        const u32 r = e.r32(scr + 0x40);
        pose_refresh(e, r);
        e.w32(pos, e.r32(r + 0xFC));
        e.w32(pos + 4, e.r32(r + 0x100));
        e.w32(pos + 8, e.r32(r + 0x104));
        pose_refresh(e, e.r32(scr + 0x40));
        const u32 r2 = e.r32(scr + 0x40);
        pose_refresh(e, r2);
        to_pitch_yaw_521370(e, v3_load(e, r2 + 0xEC), pitch, yaw);
        // 0x412E20 tan(fov/2) cua camera: ket qua bi bo (fstp st0), khong co tac dung phu -> bo qua.
    }
    e.w8(scr + 0xE0, 0);
    for (u32 k = 0; k < 16; ++k) e.w8(vA + k, 0), e.w8(vB + k, 0);
    for (u32 off = 4; off < 16; off += 4) e.w32(vA + off, 0), e.w32(vB + off, 0);
    u32 used = 0;
    e.w32(idx, 0);
    const u32 E4 = scr + 0xE4, F0 = scr + 0xF0;
    auto wE4 = [&](u32 i) { return e.r32(e.r32(E4) + i * 4); };
    auto wF0 = [&](u32 i) { return e.r32(e.r32(F0) + i * 4); };
    for (i32 gi = 0; gi < (i32)e.r32(scr + 0x24); ++gi) {
        const u32 ent = e.r32(scr + 0x20) + (u32)gi * 0x18;
        const u32 u = e.r32(ent + 0x14);
        if (u == 0) continue;
        const u32 slots = e.r32(u + 0x538) + 0x94;
        for (u32 gun = e.r32(u + 0x48); gun != 0; gun = e.r32(gun + 0x44)) {
            bool match = false;
            auto v24 = [&]() { return (call_i(e, vfn(e, gun, 0x5C), gun, {0x24u}) & 0xFF) != 0; };
            switch (kind) {
            case 2: case 3: case 4:
                match = v24() && (call_i(e, X_GUN_IS_ARTILLERY_KIND, gun, {}) & 0xFF) != 0; break;
            case 5: match = v24() && (call_i(e, X_GUN_IS_TORPEDO_LAUNCHER, gun, {}) & 0xFF) != 0; break;
            case 7: match = v24() && e.r32(e.r32(gun + 0x3F4) + 0x80) == 7; break;
            case 9:
                match = v24() && e.r32(e.r32(gun + 0x3F4) + 0x80) == 9;
                if (match) e.w8(scr + 0xD5, 1);
                break;
            default: break;
            }
            if (!match || ::weapon_groups::isMissileLauncher(gun)) continue;   // MOD: a missile launcher has no icon in a stock group
            if (e.r32(scr + 0xE8) == used) {
                hud_ptrarray_push(e, E4, X_PTRARRAY_RESERVE_E4, call_i(e, X_GUI_WIDGET_CLONE_SUBTREE, e.r32(scr + 0xFC), {0u}));
                hud_ptrarray_push(e, F0, X_PTRARRAY_RESERVE_F0, call_i(e, X_GUI_WIDGET_CLONE_SUBTREE, e.r32(scr + 0xD8), {0u}));
            }
            u32 st = 0;
            if ((call_i(e, X_GUN_ANY_BARREL_READY_X, gun, {bitsf(0.0f)}) & 0xFF) == 0 &&
                (call_i(e, X_GUN_ANY_BARREL_TIMER_BELOW, gun, {}) & 0xFF) != 0 &&
                (call_i(e, X_GUN_IS_OPERATIONAL_X, gun, {}) & 0xFF) != 0) {
                if (e.r8(scr + 0x1C) == 0) {
                    const u32 w = wE4(used);
                    call_v(e, vfn(e, w, 0x34), w, {1u});
                    if (e.r8(scr + 0x1C) == 0) {
                        const u32 w2 = wF0(used);
                        call_v(e, vfn(e, w2, 0x34), w2, {1u});
                    }
                }
                const u32 k = call_i(e, X_GUN_INDEX_READIEST_BARREL, gun, {});
                const float tot = e.rf(e.r32(gun + 0x418) + k * 4);
                if (!(tot == 0.0f)) {
                    float t = e.rf(e.r32(gun + 0x414) + k * 4) / tot;
                    const float m = (t > 1.0f) ? 1.0f : t;
                    const u32 w = wF0(used);
                    call_v(e, X_GUI_WIDGET_SET_QUAD_FLOATS, w, {bitsf(1.0f - m), bitsf(0.0f), bitsf(0.0f), bitsf(1.0f)});
                }
                st = 6;
            } else if (e.r8(scr + 0x1C) == 0) {
                const u32 su = e.r32(e.r32(scr + 0x20) + (u32)gi * 0x18 + 0x14);
                st = call_i(e, X_HUD_GUN_SIGHT_STATUS, scr, {su, gun, kind, pos, e.r32(pitch), e.r32(yaw)});
                if (e.r8(scr + 0xE0) == 0 && st == 4) e.w8(scr + 0xE0, 1);
                const u32 w = wE4(used);
                call_v(e, vfn(e, w, 0x34), w, {1u});
                const R el = (R)e.rf(G_F876A4) - (R)e.rf(gun + 0x474);   // x87: so ngay, khong FSTP
                if ((R)e.rf(gun + 0x450) > el) {
                    const u32 w2 = wF0(used);
                    call_v(e, vfn(e, w2, 0x34), w2, {1u});
                    const float d = e.rf(gun + 0x450);
                    if (d >= 0.5f) {
                        const float q = (float)(((R)e.rf(G_F876A4) - (R)e.rf(gun + 0x474)) / (R)d);
                        call_v(e, X_GUI_WIDGET_SET_QUAD_FLOATS, w2, {bitsf(q), bitsf(0.0f), bitsf(0.0f), bitsf(1.0f)});
                        st = 6;   // exe: jmp 0x547DD1 dung chung voi nhanh nap dan -> roi xuong "mov ebp, 6"
                    } else {
                        call_v(e, X_GUI_WIDGET_SET_QUAD_FLOATS, w2, {bitsf(1.0f), bitsf(0.0f), bitsf(0.0f), bitsf(1.0f)});
                    }
                } else {
                    const u32 w2 = wF0(used);
                    call_v(e, vfn(e, w2, 0x34), w2, {0u});
                }
            }
            {
                const u32 w = wE4(used);
                call_v(e, vfn(e, w, 0x88), w, {st, 0u, bitsf(1.0f)});
            }
            const u32 si = e.r32(gun + 0x38C);
            if ((i32)si >= (i32)e.r32(slots + 4)) call_v(e, X_PTR_ARRAY_RESIZE, slots, {si + 1});
            const u32 p = e.r32(e.r32(slots) + si * 4);
            call_v(e, X_VECU32_PUSH_BACK, e.r8(p + 0xE) != 0 ? vA : vB, {idx});
            ++used;
            e.w32(idx, used);
        }
    }
    for (; (i32)used < (i32)e.r32(scr + 0xE8); ++used) {
        const u32 w = wE4(used);
        call_v(e, vfn(e, w, 0x34), w, {0u});
        const u32 w2 = wF0(used);
        call_v(e, vfn(e, w2, 0x34), w2, {0u});
    }
    for (int pass = 0; pass < 2; ++pass) {
        const u32 v = pass == 0 ? vA : vB;
        const u32 first = e.r32(v + 4);
        const i32 n = first == 0 ? 0 : (i32)((e.r32(v + 8) - first) >> 2);
        const double half = (double)(n - 1) * 0.5;
        for (i32 i = 0; i < n; ++i) {
            const float t0 = (float)((double)i - half);
            const float a = (float)((double)t0 * 0.20943951606750488);   // FMUL qword -> FSTP dword
            const float sn = (float)std::sin((double)a), cs = (float)std::cos((double)a);
            const float x = hud_arc_mul_add<R>(sn, 0.06299999356269836, e.rf(scr + 0x48));
            const float y = pass == 0 ? hud_arc_sub_mul<R>(e.rf(scr + 0x4C), cs, 0.08399999141693115)
                                      : hud_arc_mul_add<R>(cs, 0.08399999141693115, e.rf(scr + 0x4C));
            const u32 slot = e.r32(e.r32(v + 4) + (u32)i * 4);
            v3_store(e, rect, V3{x, y, 0.0f});
            v3_store(e, rect + 0x10, V3{x, y, -0.100000001f});
            const u32 w1 = e.r32(e.r32(E4) + slot * 4);
            call_v(e, X_GUI_WIDGET_SET_LOCAL_POS_BOUNDS, w1, {rect});
            const u32 slot2 = e.r32(e.r32(v + 4) + (u32)i * 4);
            const u32 w2 = e.r32(e.r32(F0) + slot2 * 4);
            call_v(e, X_GUI_WIDGET_SET_LOCAL_POS_BOUNDS, w2, {rect + 0x10});
        }
    }
    if (e.r32(vB + 4) != 0) call_v(e, X_CRT_FREE, 0, {e.r32(vB + 4)});
    if (e.r32(vA + 4) != 0) call_v(e, X_CRT_FREE, 0, {e.r32(vA + 4)});
    e.local_release(mk);
}
template <class E> inline void hud_layout_sights_for_kind_547a20(E& e, u32 scr, u32 kind) {
    if (pc_mode() == PC53) hud_layout_sights_t<double>(e, scr, kind);
    else hud_layout_sights_t<float>(e, scr, kind);
}

// ------------------------------------------------------------------ 0x731C10 BSP_GunLoopedEffectTree_LowerBound (fn 159)
// thiscall(tree, out*, u32* key; ret 8) -> eax = out: std::map find (cay do-den MSVC: head [tree+4], node: +0 trai,
// +8 phai, +0Ch khoa, +11h co nil). out = {tree, node} hoac {tree, head} khi khong co.
template <class E> inline u32 looped_fx_tree_find(E& e, u32 tree, u32 key) {
    const u32 head = e.r32(tree + 4);
    u32 best = head, n = e.r32(head + 4);
    while (e.r8(n + 0x11) == 0) {
        if (e.r32(n + 0xC) < key) n = e.r32(n + 8);
        else { best = n; n = e.r32(n); }
    }
    if (best != head && !(key < e.r32(best + 0xC))) return best;
    return head;
}
template <class E> inline u32 looped_fx_tree_lower_bound_731c10(E& e, u32 tree, u32 out, u32 pkey) {
    const u32 node = looped_fx_tree_find(e, tree, e.r32(pkey));
    e.w32(out, tree);
    e.w32(out + 4, node);
    return out;
}

// ------------------------------------------------------------------ 0x731EF0 BSP_Gun_StopLoopedEffect (fn 160)
// thiscall(eff, gun; ret 4): xoa gun khoi map [eff+3Ch] (0x4414B0 erase); map rong ([eff+44h] == 0) -> dung effect
// lap [eff+38h] (StopChildren, byte +9 = 1, AdoptWithoutRetain(0)).
enum : u32 {
    X_LOOPED_FX_TREE_ERASE = ::game::exe::fn::other::fn_4414B0,       // thiscall(tree, out*, tree, node), ret 0Ch
    X_POINTFX_STOP_CHILDREN = ::game::exe::fn::pointEffect::stopAllParts,      // thiscall(fx)
    X_EFFECT_REF_ADOPT_NO_RETAIN = ::game::exe::fn::other::BSP_EffectReference_AdoptWithoutRetain, // thiscall(slot, p), ret 4
};
template <class E> inline void gun_stop_looped_effect_731ef0(E& e, u32 eff, u32 gun) {
    const u32 tree = eff + 0x3C;
    const u32 node = looped_fx_tree_find(e, tree, gun);
    // exe: it.tree == 0 || it.tree != tree -> _invalid_parameter (khong xay ra: find luon tra tree).
    if (node == e.r32(tree + 4)) return;
    const u32 mk = e.local_mark();
    const u32 out = e.local(8);
    call_v(e, X_LOOPED_FX_TREE_ERASE, tree, {out, tree, node});
    e.local_release(mk);
    if (e.r32(eff + 0x44) != 0) return;
    const u32 fx = e.r32(eff + 0x38);
    call_v(e, X_POINTFX_STOP_CHILDREN, fx, {});
    e.w8(fx + 9, 1);
    call_v(e, X_EFFECT_REF_ADOPT_NO_RETAIN, eff + 0x38, {0u});
}

// ------------------------------------------------------------------ 0xBDCFC0 BSP_NativeVfsMountRecord_ConstructFromPayload (fn 161)
// thiscall(r, u32* a, NativeString* s; ret 8) -> eax = r. [r] = *a; chuoi r+4 = copy s (Resize 0x41DD40 + memcpy),
// [r+0Ch] = [s+8], byte [r+10h] = [s+0Ch].
// X_NATIVE_STRING_RESIZE = 0x41DD40 (da khai bao): thiscall(str, len, 1), ret 8
template <class E> inline u32 vfs_mount_record_ctor_bdcfc0(E& e, u32 r, u32 a, u32 src) {
    const u32 s = r + 4;
    e.w32(r, e.r32(a));
    e.w32(s, 0);
    e.w32(s + 4, 0);
    if (s != src) {
        call_v(e, X_NATIVE_STRING_RESIZE, s, {e.r32(src), 1u});
        if (e.r32(src) != 0) {
            const u32 n = e.r32(s), d = e.r32(s + 4), from = e.r32(src + 4);
            for (u32 i = 0; i < n; ++i) e.w8(d + i, e.r8(from + i));   // _memcpy (0xBF7680)
        }
    }
    e.w32(s + 8, e.r32(src + 8));
    e.w8(s + 0xC, e.r8(src + 0xC));
    return r;
}

// ------------------------------------------------------------------ 0x4C7DD0 BSP_GamePayloadLists_ClearActualStorage (fn 162)
// thiscall(g): 4 std::list tai g+7134h + 0Ch*k (head +4, size +8): free([node+8]) moi node, roi xoa het node (free).
template <class E> inline void game_payload_lists_clear_4c7dd0(E& e, u32 g) {
    for (u32 k = 0; k < 4; ++k) {
        const u32 hp = g + 0x7138 + 0xC * k;
        const u32 head = e.r32(hp);
        for (u32 n = e.r32(head); n != e.r32(hp); n = e.r32(n)) call_v(e, X_CRT_FREE, 0, {e.r32(n + 8)});
        const u32 h = e.r32(hp);
        u32 n = e.r32(h);
        e.w32(h, h);
        e.w32(e.r32(hp) + 4, e.r32(hp));
        e.w32(hp + 4, 0);
        while (n != e.r32(hp)) {
            const u32 nx = e.r32(n);
            call_v(e, X_CRT_FREE, 0, {n});
            n = nx;
        }
    }
}

// ------------------------------------------------------------------ 0x6E6940 BSP_Bullet_StopTrailEffect (fn 163)
// thiscall(b) -> eax (tail jmp 0x923060(b)): dung + nha effect diem [194h], effect vet [198h] (dat diem cuoi tai entity
// [23Ch]+FCh, UpdateChildren(0, [[E188A8h]+19FCh])), am thanh [280h]->vt4(1).
template <class E> inline void fx_stop_release(E& e, u32 slot) {
    call_v(e, X_POINTFX_STOP_CHILDREN, e.r32(slot), {});
    e.w8(e.r32(slot) + 9, 1);
    const u32 p = e.r32(slot);
    if (p != 0) {
        if (call_i(e, e.r32(IAT_INTERLOCKED_DEC), 0, {p + 4}) == 0) call_v(e, vfn(e, p, 0), p, {});
        e.w32(slot, 0);
    }
    e.w32(slot, 0);
}
template <class E> inline u32 bullet_stop_trail_effect_6e6940(E& e, u32 b) {
    if (e.r32(b + 0x194) != 0) fx_stop_release(e, b + 0x194);
    if (e.r32(b + 0x198) != 0) {
        const u32 ent = e.r32(b + 0x23C);
        pose_refresh(e, ent);
        call_v(e, X_POINTFX_SET_WORLD_POINT, e.r32(b + 0x198), {ent + 0xFC});
        const u32 g = e.r32(G_GAME);
        call_v(e, X_EFFECT_UPDATE_CHILDREN, e.r32(b + 0x198), {bitsf(0.0f), e.r32(g + 0x19FC)});
        fx_stop_release(e, b + 0x198);
    }
    const u32 snd = e.r32(b + 0x280);
    if (snd != 0) {
        call_v(e, vfn(e, snd, 4), snd, {1u});
        e.w32(b + 0x280, 0);
    }
    return b;   // the exe ends with jmp 923060, a lone `ret` (no caller reads eax)
}

// ------------------------------------------------------------------ 0x956EE0 BSP_Plane_SetGunFireEffect (fn 164)
// thiscall(p, bool on; ret 4). Bat: lop [[p+538h]+ECh] co, slot [p+670h] trong -> tao effect diem (I4x4) duoi node
// [p+4A4h] (0x8687C0), gan vao slot, nha RefPtr tam. Tat: slot co -> StopChildren, +9 = 1, AdoptWithoutRetain(0).
template <class E> inline void plane_set_gunfire_effect_956ee0(E& e, u32 p, u32 on) {
    const u32 slot = p + 0x670;
    if ((on & 0xFF) != 0) {
        const u32 cls = e.r32(e.r32(p + 0x538) + 0xEC);
        if (cls == 0 || e.r32(slot) != 0) return;
        const u32 mk = e.local_mark();
        const u32 M = e.local(64), out = e.local(16);
        for (int i = 0; i < 16; ++i) e.wf(M + 4 * i, (i % 5 == 0) ? 1.0f : 0.0f);
        const u32 ref = refptr_copy_arg(e, cls);
        const u32 r = call_fc(e, X_POINTFX_CREATE_WITH_PARENT, out, e.r32(p + 0x4A4), {ref, M, 1u, 0u, 0u});
        call_v(e, X_REFPTR_ASSIGN_G, slot, {r});
        refptr_release_tmp(e, e.r32(out));
        e.local_release(mk);
        return;
    }
    const u32 fx = e.r32(slot);
    if (fx == 0) return;
    call_v(e, X_POINTFX_STOP_CHILDREN, fx, {});
    e.w8(fx + 9, 1);
    call_v(e, X_EFFECT_REF_ADOPT_NO_RETAIN, slot, {0u});
}

// ------------------------------------------------------------------ 0x7CA5F0 BSP_Plane_SetGunFireEffects (fn 165)
// thiscall(p, bool on; ret 4): 0x956EE0(on); bat + danh sach [A30h] (so [A34h]) rong -> moi nong (lop [538h]: so
// [23Ch], ma tran [238h] + 40h*i, effect [234h]) tao effect diem duoi node [4A4h], them vao danh sach (0x74D780);
// tat -> tu cuoi: StopChildren, +9 = 1, nha RefPtr, [A34h]--.
enum : u32 { X_LIVE_FX_REFS_APPEND = ::game::exe::fn::planes::appendEffect };   // thiscall(list, src*), ret 4
template <class E> inline void plane_set_gunfire_effects_7ca5f0(E& e, u32 p, u32 on) {
    call_v(e, ::game::exe::fn::weapons::BSP_Plane_SetGunFireEffect, p, {on});
    if ((on & 0xFF) != 0) {
        if (e.r32(p + 0xA34) != 0) return;
        u32 m = e.r32(p + 0x538);
        for (i32 i = 0; i < (i32)e.r32(m + 0x23C); ++i) {
            const u32 M = e.r32(m + 0x238) + (u32)i * 0x40;
            const u32 parent = e.r32(p + 0x4A4);
            const u32 mk = e.local_mark();
            const u32 out = e.local(16);
            const u32 ref = refptr_copy_arg(e, e.r32(m + 0x234));
            const u32 r = call_fc(e, X_POINTFX_CREATE_WITH_PARENT, out, parent, {ref, M, 1u, 0u, 0u});
            call_v(e, X_LIVE_FX_REFS_APPEND, p + 0xA30, {r});
            refptr_release_tmp(e, e.r32(out));
            e.local_release(mk);
            m = e.r32(p + 0x538);
        }
        return;
    }
    while (e.r32(p + 0xA34) != 0) {
        const u32 fx = e.r32(e.r32(p + 0xA30) + e.r32(p + 0xA34) * 4 - 4);
        call_v(e, X_POINTFX_STOP_CHILDREN, fx, {});
        e.w8(fx + 9, 1);
        const u32 n = e.r32(p + 0xA34);
        if (n == 0) continue;
        const u32 slot = e.r32(p + 0xA30) + n * 4 - 4;
        const u32 q = e.r32(slot);
        if (q != 0) {
            if (call_i(e, e.r32(IAT_INTERLOCKED_DEC), 0, {q + 4}) == 0) call_v(e, vfn(e, q, 0), q, {});
            e.w32(slot, 0);
        }
        e.w32(p + 0xA34, e.r32(p + 0xA34) - 1);
    }
}

// ------------------------------------------------------------------ 0x864680 BSP_UnitGunneryVisibility_TraceLineOfSight (fn 166)
// thiscall(rec, float x, y, z; ret 0Ch) -> al. rec: [0] don vi, [10h] dong ho, [14h..1Ch] diem mat, byte [20h] trong
// xuong. Dong ho <= 0: cap nhat diem mat = vi tri don vi + do cao mat (GlobalConfig +94h, cong cot buom [m+50h] /
// [m+A8h]), dong ho = 0.5. Trong xuong -> 0. Tia 0x904400(mask 44h) tu diem mat toi (x,y,z): trung xa hon 25 m -> 0.
enum : u32 {
    X_SHIP_IN_SHIPYARD_HANGAR = ::game::exe::fn::ai::ship_in_shipyard_hangar,   // thiscall(u) -> al
    X_VECTOR48_IS_NON_EMPTY = ::game::exe::fn::sight::hasPoints,     // thiscall(v) -> al
    X_WORLD_RAYCAST_904400 = ::game::exe::fn::hit::firstInWorld,      // thiscall(world, mask, V3* a, V3* b, HitRecord*, 0), ret 14h -> al
};
template <class R, class E> inline u8 gunnery_trace_los_t(E& e, u32 rec, float x, float y, float z) {
    const u32 u = e.r32(rec);
    if (u == 0) return 0;
    if (0.0f >= e.rf(rec + 0x10)) {
        e.w8(rec + 0x20, 0);
        if ((call_i(e, vfn(e, u, 0x5C), u, {6u}) & 0xFF) != 0)
            e.w8(rec + 0x20, (u8)call_i(e, X_SHIP_IN_SHIPYARD_HANGAR, e.r32(rec), {}));
        const u32 v = e.r32(rec);
        pose_refresh(e, v);
        e.w32(rec + 0x14, e.r32(v + 0xFC));
        e.w32(rec + 0x18, e.r32(v + 0x100));
        e.w32(rec + 0x1C, e.r32(v + 0x104));
        float h = e.rf(call_i(e, X_GLOBAL_CONFIG, 0, {}) + 0x94);
        const u32 u2 = e.r32(rec);
        if ((call_i(e, vfn(e, u2, 0x5C), u2, {5u}) & 0xFF) != 0) {
            const u32 m = e.r32(e.r32(rec) + 0x538);
            if (m != 0) {
                const u32 mast = e.r32(m + 0x50);
                if (mast != 0 && (call_i(e, X_VECTOR48_IS_NON_EMPTY, mast, {}) & 0xFF) != 0) {
                    const u32 e50 = e.r32(m + 0x50);
                    h = e.rf(e50 + 0x38);
                    float t = h - e.rf(e50 + 0x2C);
                    t = e.rf(call_i(e, X_GLOBAL_CONFIG, 0, {}) + 0x9C) * t;
                    const float mx = max_by_ref_415550(e.rf(call_i(e, X_GLOBAL_CONFIG, 0, {}) + 0x94), t);
                    h = mx + h;
                } else {
                    h = e.rf(m + 0xA8) + h;
                }
            }
        }
        e.wf(rec + 0x10, 0.5f);
        e.wf(rec + 0x18, e.rf(rec + 0x18) + h);
    }
    if (e.r8(rec + 0x20) != 0) return 0;
    const u32 mk = e.local_mark();
    const u32 hr = e.local(0x60), tgt = e.local(16);
    v3_store(e, tgt, V3{x, y, z});
    call_v(e, X_HITRECORD_RESET, hr, {});
    u8 vis = 1;
    if ((call_i(e, X_WORLD_RAYCAST_904400, e.r32(e.r32(rec) + 0x30), {0x44u, rec + 0x14, tgt, hr, 0u}) & 0xFF) != 0) {
        const float dx = x - e.rf(hr + 8), dy = y - e.rf(hr + 0xC), dz = z - e.rf(hr + 0x10);
        const float d2 = (float)(((R)dy * (R)dy + (R)dx * (R)dx) + (R)dz * (R)dz);
        if (d2 > 625.0f) vis = 0;
    }
    call_v(e, X_HITRECORD_DESTROY, hr, {});
    e.local_release(mk);
    return vis;
}
template <class E> inline u8 gunnery_trace_los_864680(E& e, u32 rec, float x, float y, float z) {
    return pc_mode() == PC53 ? gunnery_trace_los_t<double>(e, rec, x, y, z) : gunnery_trace_los_t<float>(e, rec, x, y, z);
}

// ------------------------------------------------------------------ 0x857F40 BSP_TorpedoBoatClass_ReadLuaFields (fn 167)
// thiscall(cls, lua; ret 4): ShipClass_ReadLuaFields; Turbo{Time 10, Strength 3, RechargingTime 10} -> [808h..810h];
// [560h..56Ch] = tuning[14h], [570h] = tuning[10h] (GameSettings -> ShipTuningBlock).
enum : u32 {
    X_SHIPCLASS_READ_LUA_FIELDS = ::game::exe::fn::ships::BSP_ShipClass_ReadLuaFields,   // thiscall(cls, lua), ret 4
    X_LUA_OBJECT_GET_BY_NAME = ::game::exe::fn::lua::byName,      // thiscall(lua, out*, name), ret 8 -> eax
    X_LUA_REF_GET_FLOAT_OR_DEFAULT = ::game::exe::fn::luaReference::getFloatOrDefault,// thiscall(ref, float), ret 4 -> st0
    X_LUA_OBJECT_DESTRUCT = ::game::exe::fn::lua::end,         // thiscall(obj)
    X_GAME_SETTINGS_GET = ::game::exe::fn::settings::get,           // () -> eax
    X_SHIP_TUNING_BLOCK = ::game::exe::fn::ships::BSP_GameplaySettings_GetShipTuningBlock,           // thiscall(settings) -> eax
};
template <class E> inline float lua_read_float_named(E& e, u32 lua, u32 name, float def) {
    const u32 mk = e.local_mark();
    const u32 tmp = e.local(0x20);
    const u32 r = call_i(e, X_LUA_OBJECT_GET_BY_NAME, lua, {tmp, name});
    const float v = call_f(e, X_LUA_REF_GET_FLOAT_OR_DEFAULT, r, {bitsf(def)});
    call_v(e, X_LUA_OBJECT_DESTRUCT, tmp, {});
    e.local_release(mk);
    return v;
}
template <class E> inline void torpedo_boat_class_read_lua_857f40(E& e, u32 cls, u32 lua) {
    call_v(e, X_SHIPCLASS_READ_LUA_FIELDS, cls, {lua});
    e.wf(cls + 0x808, lua_read_float_named(e, lua, ::game::exe::var::text::TurboTime, 10.0f));   // "TurboTime"
    e.wf(cls + 0x80C, lua_read_float_named(e, lua, ::game::exe::var::text::TurboStrength, 3.0f));    // "TurboStrength"
    e.wf(cls + 0x810, lua_read_float_named(e, lua, ::game::exe::var::text::TurboRechargingTime, 10.0f));   // "TurboRechargingTime"
    const u32 b = call_i(e, X_SHIP_TUNING_BLOCK, call_i(e, X_GAME_SETTINGS_GET, 0, {}), {});
    const u32 v = e.r32(b + 0x14);
    for (u32 off : {0x56Cu, 0x568u, 0x564u, 0x560u}) e.w32(cls + off, v);
    const u32 b2 = call_i(e, X_SHIP_TUNING_BLOCK, call_i(e, X_GAME_SETTINGS_GET, 0, {}), {});
    e.w32(cls + 0x570, e.r32(b2 + 0x10));
}

// ------------------------------------------------------------------ 0x4D41A0 STL_GameStringPayloadTree_EraseRange_N28 (fn 168)
// thiscall(tree, out*, it_first{tree, node}, it_last{tree, node}; ret 14h) -> eax = out. begin..end -> xoa ca cay
// (0x4D16C0 + reset head); nguoc lai xoa tung node (0x4D11D0) sau khi tang iterator (successor, nil = byte +25h).
enum : u32 {
    X_TREE28_DESTROY_SUBTREE = ::game::exe::fn::weapons::STL_GameStringPayloadTree_DestroySubtree_N28,   // thiscall(tree, node), ret 4
    X_TREE28_ERASE_ITER = ::game::exe::fn::other::STL_Tree_EraseIter_IntKey_N28_004d11d0,        // thiscall(tree, out*, it.tree, it.node), ret 0Ch
};
template <class E> inline u32 tree28_successor(E& e, u32 n) {
    // 0x4BF830 (node nil -> _invalid_parameter: khong xay ra trong vong xoa).
    u32 r = e.r32(n + 8);
    if (e.r8(r + 0x25) == 0) {
        for (u32 l = e.r32(r); e.r8(l + 0x25) == 0; l = e.r32(r)) r = l;
        return r;
    }
    u32 p = e.r32(n + 4), cur = n;
    while (e.r8(p + 0x25) == 0 && cur == e.r32(p + 8)) {
        cur = p;
        p = e.r32(p + 4);
    }
    return p;
}
template <class E> inline u32 tree28_erase_range_4d41a0(E& e, u32 tree, u32 out, u32 ft, u32 fn, u32 lt, u32 ln) {
    const u32 begin = e.r32(e.r32(tree + 4));
    if (fn == begin && ln == e.r32(tree + 4)) {
        (void)lt;
        call_v(e, X_TREE28_DESTROY_SUBTREE, tree, {e.r32(e.r32(tree + 4) + 4)});
        const u32 h = e.r32(tree + 4);
        e.w32(h + 4, h);
        e.w32(tree + 8, 0);
        e.w32(e.r32(tree + 4), e.r32(tree + 4));
        e.w32(e.r32(tree + 4) + 8, e.r32(tree + 4));
        e.w32(out, tree);
        e.w32(out + 4, e.r32(e.r32(tree + 4)));
        return out;
    }
    u32 t = ft, n = fn;
    const u32 mk = e.local_mark();
    const u32 tmp = e.local(8);
    while (n != ln) {
        const u32 old = n;
        n = tree28_successor(e, n);
        call_v(e, X_TREE28_ERASE_ITER, tree, {tmp, t, old});
    }
    e.local_release(mk);
    e.w32(out, t);
    e.w32(out + 4, n);
    return out;
}

// ------------------------------------------------------------------ 0x9C3EA0 BSP_DiveBombApproach_Construct (fn 169)
// thiscall(o, pilot, a2; ret 8) -> eax = o. Bao gom manh 0x9C3F5D (dive_bomb_approach_ctor_class_desc_load, khong phai
// dau ham - khong co site rieng). Tham so cao do/toc do lay tu GameTuning (0x42E740) + RNG (0xBD2F10 kenh 1).
enum : u32 {
    X_GAME_TUNING_GET = ::game::exe::fn::settings::tuning,           // () -> eax
    X_BOT_APPROACH_SPEEDREF_CTOR = ::game::exe::fn::other::BSP_BotApproach_ConstructSpeedReference, // thiscall(o, pilot, float), ret 8
    X_BOT_APPROACH_TARGETREF_CTOR = ::game::exe::fn::ai::BSP_BotApproachTargetRef_Construct,// thiscall(ref, a2), ret 4
    X_DIVEBOMB_REDRAW_AIM_ERROR = ::game::exe::fn::render::BSP_BotTaskDiveBombApproach_RedrawAimError,  // thiscall(o)
};
template <class R, class E> inline u32 divebomb_approach_ctor_t(E& e, u32 o, u32 pilot, u32 a2) {
    call_v(e, X_BOT_APPROACH_SPEEDREF_CTOR, o, {pilot, e.r32(call_i(e, X_GAME_TUNING_GET, 0, {}) + 0x4D8)});
    e.w32(o, ::game::exe::var::rdata::rdata_D20C48);
    e.w32(o + 0x2C, 0);
    call_v(e, X_BOT_APPROACH_TARGETREF_CTOR, o + 0x30, {a2});
    e.wf(o + 0xA4, (float)((double)e.rf(e.r32(o + 8) + 0x188) * 0.949999988079071));
    const u32 q = e.r32(o + 0x14);
    e.wf(o + 0xA8, (float)call_d(e, X_RANDOM_UNIFORM, 1u, {e.r32(q + 0x38), e.r32(q + 0x3C)}));
    e.w32(o + 0xAC, e.r32(call_i(e, X_GAME_TUNING_GET, 0, {}) + 0x4CC));
    const u32 t1 = call_i(e, X_GAME_TUNING_GET, 0, {});
    const u32 t2 = call_i(e, X_GAME_TUNING_GET, 0, {});
    e.wf(o + 0xB0, (float)((R)e.rf(t1 + 0x4D0) - (R)e.rf(t2 + 0x4CC)));
    const u32 p1 = e.r32(o + 8);
    const double r1 = call_d(e, X_RANDOM_UNIFORM, 1u, {bitsf(0.600000024f), bitsf(0.800000012f)});
    e.wf(o + 0xB4, (float)((R)r1 * (R)e.rf(p1 + 0x268)));
    const u32 p2 = e.r32(o + 8);
    const double r2 = call_d(e, X_RANDOM_UNIFORM, 1u, {bitsf(1.60000002f), bitsf(1.79999995f)});
    const float v = (float)((R)r2 * (R)e.rf(p2 + 0x268));
    e.wf(o + 0xC0, 0.0f);
    e.wf(o + 0xC4, 3600.0f);
    e.w32(o + 0xCC, 0xFF);
    e.wf(o + 0xB8, v);
    e.w8(o + 0xD0, 0);
    e.wf(o + 0xBC, v);
    const float a8 = e.rf(o + 0xA8), ac = e.rf(o + 0xAC);
    const float h = (float)(((R)ac + (R)a8) * (R)0.5);
    const float k = (float)((R)a8 + (R)250.0);
    e.wf(o + 0xD4, k > h ? k : h);
    pose_refresh(e, pilot);
    e.w32(o + 0xD8, e.r32(pilot + 0xFC));
    e.w32(o + 0xDC, e.r32(pilot + 0x100));
    e.w32(o + 0xE0, e.r32(pilot + 0x104));
    call_v(e, X_DIVEBOMB_REDRAW_AIM_ERROR, o, {});
    return o;
}
template <class E> inline u32 divebomb_approach_ctor_9c3ea0(E& e, u32 o, u32 pilot, u32 a2) {
    return pc_mode() == PC53 ? divebomb_approach_ctor_t<double>(e, o, pilot, a2) : divebomb_approach_ctor_t<float>(e, o, pilot, a2);
}

// ------------------------------------------------------------------ 0x5A1220 BSP_HudMapScreen_FindIconCarryingUnit (fn 170)
// thiscall(scr, unit; ret 4) -> eax: duyet map icon [scr+4F4h] (head [4F8h], nil byte +15h, gia tri +10h): don vi
// [val+4] la xuong (vt5C(46h) -> 0x845750) / san bay (vt5C(45h) -> 0x6D2730) chua unit -> val; khong -> 0.
enum : u32 {
    X_SHIPYARD_FIRST_LIVE_HANGAR_OBJ = ::game::exe::fn::shipyard::firstLiveHangarObject,   // thiscall(u) -> eax
    X_AIRFIELD_FIND_USABLE_HANGAR_OBJ = ::game::exe::fn::planes::BSP_AirField_FindUsableHangarObject,  // thiscall(u) -> eax
};
template <class E> inline u32 tree_successor_nil(E& e, u32 n, u32 nil) {
    u32 r = e.r32(n + 8);
    if (e.r8(r + nil) == 0) {
        for (u32 l = e.r32(r); e.r8(l + nil) == 0; l = e.r32(r)) r = l;
        return r;
    }
    u32 p = e.r32(n + 4), cur = n;
    while (e.r8(p + nil) == 0 && cur == e.r32(p + 8)) {
        cur = p;
        p = e.r32(p + 4);
    }
    return p;
}
template <class E> inline u32 hud_map_find_icon_carrying_5a1220(E& e, u32 scr, u32 unit) {
    const u32 head = e.r32(scr + 0x4F8);
    for (u32 n = e.r32(head); n != e.r32(scr + 0x4F8); n = tree_successor_nil(e, n, 0x15)) {
        const u32 u = e.r32(e.r32(n + 0x10) + 4);
        u32 r;
        if ((call_i(e, vfn(e, u, 0x5C), u, {0x46u}) & 0xFF) != 0) {
            r = call_i(e, X_SHIPYARD_FIRST_LIVE_HANGAR_OBJ, e.r32(e.r32(n + 0x10) + 4), {});
        } else {
            const u32 u2 = e.r32(e.r32(n + 0x10) + 4);
            if ((call_i(e, vfn(e, u2, 0x5C), u2, {0x45u}) & 0xFF) == 0) continue;
            r = call_i(e, X_AIRFIELD_FIND_USABLE_HANGAR_OBJ, e.r32(e.r32(n + 0x10) + 4), {});
        }
        if (r == unit) return e.r32(n + 0x10);
    }
    return 0;
}

// ------------------------------------------------------------------ 0x8FD370 read_ArtilleryGunnerBot_parameters (fn 171)
// thiscall(o, lua, idx; ret 8): ban ghi o + 1Ch*idx, [+0Ch..+24h] = 7 so Lua (0xB66270 GetNumber).
enum : u32 { X_LUA_OBJECT_GET_NUMBER = ::game::exe::fn::scriptArgs::toNumber };   // thiscall(obj) -> st0
template <class E> inline void artillery_bot_read_params_8fd370(E& e, u32 o, u32 lua, u32 idx) {
    static constexpr u32 names[7] = {::game::exe::var::text::MaxAngleError, ::game::exe::var::text::Power, ::game::exe::var::text::TargetPointRefreshTime, ::game::exe::var::text::SectionTargetChance, ::game::exe::var::text::EngineRoomWeight, ::game::exe::var::text::MagazineWeight, ::game::exe::var::text::FueltankWeight};
    const u32 rec = o + idx * 0x1C;
    for (u32 i = 0; i < 7; ++i) {
        const u32 mk = e.local_mark();
        const u32 tmp = e.local(0x20);
        const u32 r = call_i(e, X_LUA_OBJECT_GET_BY_NAME, lua, {tmp, names[i]});
        e.wf(rec + 0xC + 4 * i, call_f(e, X_LUA_OBJECT_GET_NUMBER, r, {}));
        call_v(e, X_LUA_OBJECT_DESTRUCT, tmp, {});
        e.local_release(mk);
    }
}

// ------------------------------------------------------------------ 0x9C47D0 BSP_BotStateDiveBombGoAway_UpdateTurnHeading (fn 172)
// thiscall(st): huong bay ve diem (0x9FD570) roi bu tranh va cham gan (0x7F0280): lech = clamp(SubWrapped(huong,
// heading hien tai), +-30 do); tranh k = -o1.x * o2.y * o2.z nguoc dau lech -> lech += k * 40 do; [st+1Ch] =
// AddWrapped(heading, lech).
enum : u32 {
    X_BOT_FLY_TO_POINT_HEADING = ::game::exe::fn::ai::BSP_Bot_FlyToPointHeading,   // thiscall(st, V3*, pilot, float, p, float, float), ret 18h -> st0
    X_BOT_NEARFIELD_AVOID_PROBE = ::game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe,  // thiscall(x, pilot, V3* r, V3* o1, V3* o2, V3* v, 1), ret 18h
};
template <class R, class E> inline void divebomb_goaway_turn_heading_t(E& e, u32 st) {
    const u32 task = e.r32(st + 4);
    const u32 mk = e.local_mark();
    const u32 L = e.local(0x40);
    const u32 pos = L, rr = L + 0x10, o1 = L + 0x20, o2 = L + 0x30;
    const u32 pv = call_i(e, vfn(e, task, 0), task, {pos});
    const float H = call_f(e, X_BOT_FLY_TO_POINT_HEADING, st,
                           {pv, e.r32(task + 4), e.r32(st + 0x20), st + 0x18, e.r32(task + 0xBC), bitsf(1.0f)});
    const u32 t2 = e.r32(st + 4);
    v3_store(e, rr, V3{80.0f, 50.0f, 100.0f});
    v3_store(e, pos, V3{0.0f, 0.0f, 0.0f});
    call_v(e, X_BOT_NEARFIELD_AVOID_PROBE, e.r32(t2 + 0xC), {e.r32(t2 + 4), rr, o1, o2, pos, 1u});
    const float k = (float)((R)(-e.rf(o1)) * (R)e.rf(o2 + 4) * (R)e.rf(o2 + 8));
    const u32 pl = e.r32(e.r32(st + 4) + 4);
    const float h2 = call_f(e, vfn(e, pl, 0x50), pl, {});
    const float d = sub_wrapped_438b10(H, h2);
    float c;
    if (-0.52359879f > d) c = -0.52359879f;
    else c = (d > 0.52359879f) ? 0.52359879f : d;
    float res = c;
    if ((c > 0.0f && 0.0f > k) || (0.0f > c && k > 0.0f))
        res = (float)((R)((double)k * 0.6981317400932312) + (R)c);   // FMUL qword (lam tron theo PC) + FADD
    const u32 pl2 = e.r32(e.r32(st + 4) + 4);
    const float h3 = call_f(e, vfn(e, pl2, 0x50), pl2, {});
    e.wf(st + 0x1C, add_wrapped_438aa0_w(h3, res));
    e.local_release(mk);
}
template <class E> inline void divebomb_goaway_turn_heading_9c47d0(E& e, u32 st) {
    if (pc_mode() == PC53) divebomb_goaway_turn_heading_t<double>(e, st);
    else divebomb_goaway_turn_heading_t<float>(e, st);
}

// ------------------------------------------------------------------ 0x7F6E50 BSP_GunPlatform_ActivateDeviceClassesAndPruneArcs (fn 173)
// thiscall(gp): moi node list [gp+1Ch] (head [20h]) -> 0x443490(ecx=[[node+8]+6Ch], dl=0); roi xoa khoi mang cung
// ([3Ch] begin, [40h] so, phan tu 14h) cac cung co byte[0]==0 va (hi - lo) < 0.5 do (so sanh voi hang double).
// Vong cuoi cua exe chi doc byte co (khong ghi) -> bo.
enum : u32 { X_DEVICE_CLASS_RESOLVE_ACTIVATE = ::game::exe::fn::gun::loadedClass };   // fastcall(ecx=cls, dl=flag)
template <class R, class E> inline void gunplat_activate_prune_t(E& e, u32 gp) {
    const u32 head = e.r32(gp + 0x20);
    for (u32 n = e.r32(head); n != head; n = e.r32(n))
        call_fc(e, X_DEVICE_CLASS_RESOLVE_ACTIVATE, e.r32(e.r32(n + 8) + 0x6C), 0u, {});
    u32 p = e.r32(gp + 0x3C);
    while (p != e.r32(gp + 0x3C) + e.r32(gp + 0x40) * 0x14) {
        const R diff = (R)e.rf(p + 8) - (R)e.rf(p + 4);
        if (e.r8(p) == 0 && 0.008726646192371845 > (double)diff) {
            for (u32 q = p; q != e.r32(gp + 0x3C) + e.r32(gp + 0x40) * 0x14 - 0x14; q += 0x14)
                for (u32 k = 0; k < 0x14; k += 4) e.w32(q + k, e.r32(q + 0x14 + k));
            e.w32(gp + 0x40, e.r32(gp + 0x40) - 1);
        } else {
            p += 0x14;
        }
    }
}
template <class E> inline void gunplat_activate_prune_7f6e50(E& e, u32 gp) {
    if (pc_mode() == PC53) gunplat_activate_prune_t<double>(e, gp);
    else gunplat_activate_prune_t<float>(e, gp);
}

//@@FUNCS4

// ------------------------------------------------------------------ dieu phoi harness (fn 147..)
template <class E>
inline int weapon_call_more4(int fn, E& e, u32 self, const u32* a, int n, u32* eax, float* st0) {
    (void)st0;
    (void)eax;
    auto U = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(U(i)); };
    (void)F;
    switch (fn) {
    case 147: *eax = gun_create_projectile_72bf10(e, self, U(0), U(1), U(2)); return 0;
    case 148: *eax = rocket_class_create_projectile_80ade0(e, self, U(0), U(1), U(2), U(3)); return 0;
    case 149: *eax = bomb_class_create_projectile_6e2c00(e, self, U(0), U(1), U(2), U(3)); return 0;
    case 150: *eax = dummy_class_create_projectile_700be0(e, self, U(0), U(1), U(2), U(3)); return 0;
    case 151: wd_visit_properties_8360c0(e, self, U(0)); return 0;
    case 152: *eax = levelbomb_approach_ctor_9b75e0(e, self, U(0), U(1)); return 0;
    case 153: *eax = ship_torpedo_threatens_8173e0(e, self, U(0)); return 0;
    case 154: *st0 = hit_profile_eval_838530(e, self, F(0), F(1)); return 0;
    case 155: *eax = gun_can_bear_at_range_85b7d0(e, self, U(0), F(1), F(2)); return 0;
    case 156: divebomb_destruct_approach_9c70a0(e, self); return 0;
    case 157: *eax = hud_gun_sight_status_547480(e, self, U(0), U(1), U(2), U(3), F(4), F(5)); return 0;
    case 158: hud_layout_sights_for_kind_547a20(e, self, U(0)); return 0;
    case 159: *eax = looped_fx_tree_lower_bound_731c10(e, self, U(0), U(1)); return 0;
    case 160: gun_stop_looped_effect_731ef0(e, self, U(0)); return 0;
    case 161: *eax = vfs_mount_record_ctor_bdcfc0(e, self, U(0), U(1)); return 0;
    case 162: game_payload_lists_clear_4c7dd0(e, self); return 0;
    case 163: *eax = bullet_stop_trail_effect_6e6940(e, self); return 0;
    case 164: plane_set_gunfire_effect_956ee0(e, self, U(0)); return 0;
    case 165: plane_set_gunfire_effects_7ca5f0(e, self, U(0)); return 0;
    case 166: *eax = gunnery_trace_los_864680(e, self, F(0), F(1), F(2)); return 0;
    case 167: torpedo_boat_class_read_lua_857f40(e, self, U(0)); return 0;
    case 168: *eax = tree28_erase_range_4d41a0(e, self, U(0), U(1), U(2), U(3), U(4)); return 0;
    case 169: *eax = divebomb_approach_ctor_9c3ea0(e, self, U(0), U(1)); return 0;
    case 170: *eax = hud_map_find_icon_carrying_5a1220(e, self, U(0)); return 0;
    case 171: artillery_bot_read_params_8fd370(e, self, U(0), U(1)); return 0;
    case 172: divebomb_goaway_turn_heading_9c47d0(e, self); return 0;
    case 173: gunplat_activate_prune_7f6e50(e, self); return 0;
    //@@DISPATCH4
    default: return 1;
    }
}

}  // namespace weapon
