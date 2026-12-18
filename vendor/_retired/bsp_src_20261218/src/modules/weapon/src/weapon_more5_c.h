// weapon_more5_c.h - luot 5 nhom c (11/12): bot nem bom bo nhao (DiveBomb), fn 194..198.
// Dich tu ma may exe (capstone, asm\<addr>_*.asm). Quy uoc nhu weapon_more4.h: template<class E> tren Env guns
// (dia chi 32-bit), ham con chua port qua e.call; chuoi x87 trong thanh ghi -> template R (float = PC24, double = PC53).
// CHUA THU TRONG GAME.
#pragma once
#include "weapon_more4.h"

namespace weapon { namespace w5c {

enum : u32 {
    C5_DIVE_AIM_HEADING = ::game::exe::fn::weapons::BSP_BotDiveBomb_AimHeading,             // da port (fn 195) - goi qua exe. thiscall(st) -> st0
    C5_TARGETREF_GET_VELOCITY = ::game::exe::fn::ai::BSP_BotApproachTargetRef_GetTargetVelocity,       // thiscall(ref = task+30h, V3* out), ret 4
    C5_TARGETREF_UPDATE = ::game::exe::fn::ai::BSP_BotApproachTargetRef_Update,             // thiscall(ref = task+30h, float dt), ret 4
    C5_WC_HAS_GENERAL_BOMB_ORDNANCE = ::game::exe::fn::armedPlane::carriesBombs, // thiscall(unit, 0), ret 4 -> al
    C5_BOTTASK_SET_OWNER25C = ::game::exe::fn::ai::BSP_BotTask_SetOwner25C,         // thiscall([task+18h], [task+48h]), ret 4
    C5_WEAPON_DROP_FALL_TIME = ::game::exe::fn::weapon::dropFallTime,        // thiscall(unit, float h), ret 4 -> st0
    C5_PILOT_CMD_PITCH_FROM_ALT = ::game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude,     // thiscall(st + 4, float alt, float k), ret 8
    C5_PLANECLASS_MIN_CONTROL_SPEED = ::game::exe::fn::planes::BSP_PlaneClass_MinControlSpeed, // thiscall(cls) -> st0
    C5_PILOT_CMD_GET_PITCH = ::game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive,          // thiscall([task+18h]) -> st0
    C5_BOT_SET_DIR_HEADING_PITCH = ::game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch,    // thiscall([task+1Ch], float heading, float pitch), ret 8
    C5_DIVEBOMB_APPROACH_CTOR = ::game::exe::fn::weapons::BSP_DiveBombApproach_Construct,       // da port (fn 169) - goi qua exe. thiscall(o, pilot, a2), ret 8
    C5_BOT_STATE_REGISTRY_ADD = ::game::exe::fn::other::BSP_BotStateRegistry_Add,       // thiscall(reg, const char* ten, state), ret 8
    C5_BOT_STATE_MOVETO_CTOR = ::game::exe::fn::other::BSP_BotStateMoveTo_Construct,        // thiscall(st, o, a2, f, f, f), ret 14h
    C5_DIVEBOMB_ATTACKRUN_CTOR = ::game::exe::fn::weapons::BSP_BotStateDiveBombAttackRun_Construct,      // thiscall(st, o), ret 4
};

// hang float cua exe (bit chinh xac)
inline float c5f(u32 b) { return fbits(b); }
#define C5_K_M40DEG c5f(0xBF32B8C3u)   // -0.69813174 (-40 do)
#define C5_K_M60DEG c5f(0xBF860A92u)   // -1.04719758
#define C5_K_P60DEG c5f(0x3F860A92u)   //  1.04719758
#define C5_K_M30DEG c5f(0xBF060A92u)   // -0.52359879
#define C5_K_P30DEG c5f(0x3F060A92u)   //  0.52359879
#define C5_K_10DEG c5f(0x3E32B8C3u)    //  0.17453294
#define C5_K_20DEG c5f(0x3EB2B8C3u)    //  0.34906587
#define C5_K_70DEG c5f(0x3F9C61ABu)    //  1.22173059
#define C5_K_100DEG c5f(0x3FDF66F3u)   //  1.74532926
#define C5_K_HALFPI c5f(0x3FC90FDBu)   //  1.57079637

// 0x4142E0 TransformAffinePoint voi chuoi x87 trong thanh ghi (PC53: tich/tong giu double, chi FSTP dword o cuoi).
template <class R, class E> inline V3 c5_transform_point_r(E& e, const V3& v, u32 M) {
    auto row = [&](u32 c) {
        return (float)((((R)v.y * (R)e.rf(M + 0x10 + c) + (R)v.x * (R)e.rf(M + c)) + (R)v.z * (R)e.rf(M + 0x20 + c)) +
                       (R)e.rf(M + 0x30 + c));
    };
    return V3{row(0), row(4), row(8)};
}
inline float c5_abs_or_neg(float x){ return (x > 0.0f) ? x : (-0.0f - x); }   // comiss x, 0; jbe -> -0 - x

// ------------------------------------------------------------------ 0x9C4F80 BSP_BotDiveBomb_AimHeading (fn 195)
// thiscall(st) -> st0. ent = [[st+4]+4]. Nghieng [C64h] > -40 do -> heading (vt50), lat 180 do khi |[C68h]| > 90 do.
// Nguoc lai: huong = CompassHeading(truc y node (0,100,0) * [ent+CCh]); [C64h] < -60 do -> tra huong nay; giua -60..-40:
// tron voi heading (lat neu |C68h| > 90 do): SubWrapped(huong, SubWrapped(huong, h2) * interp(-60 -> 0, -40 -> 1; C64h)).
template <class R, class E> inline float dive_aim_heading_t(E& e, u32 st) {
    const u32 ent = e.r32(e.r32(st + 4) + 4);
    const float a68 = c5_abs_or_neg(e.rf(ent + 0xC68));
    if (e.rf(ent + 0xC64) > C5_K_M40DEG) {
        float h = call_f(e, vfn(e, ent, 0x50), ent, {});
        if ((double)a68 > 1.5707963705062866) h = add_wrapped_438aa0_w(h, kPi);
        return h;
    }
    pose_refresh(e, ent);
    const V3 up = transform_dir_42d0d0(e, V3{0.0f, 100.0f, 0.0f}, ent + 0xCC, false);
    const float h = compass_heading_7b4e90(up);
    const u32 e2 = e.r32(e.r32(st + 4) + 4);
    if (C5_K_M60DEG > e.rf(e2 + 0xC64)) return h;
    float h2 = call_f(e, vfn(e, e2, 0x50), e2, {});
    if ((double)a68 > 1.5707963705062866) h2 = add_wrapped_438aa0_w(h2, kPi);
    const float d = sub_wrapped_438b10(h, h2);
    const float c64 = e.rf(e.r32(e.r32(st + 4) + 4) + 0xC64);
    const float w = interp_clamped_419010(C5_K_M60DEG, 0.0f, C5_K_M40DEG, 1.0f, c64);
    const float k = (float)((R)w * (R)d);
    return sub_wrapped_438b10(h, k);
}
template <class E> inline float dive_aim_heading_9c4f80(E& e, u32 st) {
    return pc_mode() == PC53 ? dive_aim_heading_t<double>(e, st) : dive_aim_heading_t<float>(e, st);
}

// ------------------------------------------------------------------ 0x9C58D0 BSP_BotStateDiveBombAimDive_Tick (fn 196)
// thiscall(st, float dt; ret 4). task = [st+4], ent = [task+4], ctl = [task+18h], p = [task+14h].
// [task+CCh] = 0; byte [st+19h] = 1; [st+1Ch] (dong ho tha bom) -= dt khi >= 0. Kenh lai: pitch [ctl+29Ch] (tu sai
// lech duong bay vs diem nham [task+D8h..]), roll [ctl+290h] (interp lech heading), [ctl+284h] = 8 * x/|z| (diem dich
// trong khung may bay), ga [ctl+278h]/[ctl+2A8h]. Duoi do cao [task+A8h], dong ho <= 0, |lech| < 25 -> tha bom
// (0x7BBBA0), [task+2Ch]--, dong ho = RNG(0.5, 1). Duoi nua do cao -> byte [st+18h] = 1.
// Exe tinh AddWrapped(L48, pi) + fsin roi bo ket qua (khoi 0x9C5B54..0x9C5BBC, ham thuan) -> C++ bo.
template <class R, class E> inline void dive_aimdive_tick_t(E& e, u32 st, float dt) {
    e.w32(e.r32(st + 4) + 0xCC, 0);
    const float x1c = e.rf(st + 0x1C);
    e.w8(st + 0x19, 1);
    if (x1c >= 0.0f) e.wf(st + 0x1C, (float)((R)x1c - (R)dt));
    const float L38a = c5_abs_or_neg(e.rf(e.r32(e.r32(st + 4) + 4) + 0xC68));
    const float L48 = call_f(e, C5_DIVE_AIM_HEADING, st, {});
    const u32 mk = e.local_mark();
    const u32 B24 = e.local(16), B30 = e.local(16), Bc = e.local(16), B18 = e.local(16);
    const u32 t1 = e.r32(st + 4);
    const u32 pv1 = call_i(e, vfn(e, t1, 0), t1, {B24});
    const float L18 = e.rf(pv1) - e.rf(t1 + 0xD8);
    const float L10 = e.rf(pv1 + 8) - e.rf(t1 + 0xE0);
    const u32 t2 = e.r32(st + 4);
    const u32 en2 = e.r32(t2 + 4);
    pose_refresh(e, en2);
    const u32 pv2 = call_i(e, vfn(e, t2, 0), t2, {B30});
    const float L24 = e.rf(pv2) - e.rf(en2 + 0xFC);
    const float L1c = e.rf(pv2 + 8) - e.rf(en2 + 0x104);
    const u32 t3 = e.r32(st + 4);
    const u32 en3 = e.r32(t3 + 4);
    pose_refresh(e, en3);
    const float ey = e.rf(en3 + 0x100);
    const u32 pv3 = call_i(e, vfn(e, t3, 0), t3, {Bc});
    const float L44 = (float)((R)ey - (R)e.rf(pv3 + 4));
    const float sA = (float)((R)L24 * (R)L24 + (R)L1c * (R)L1c);
    const float L3c = ((double)sA > 1e-10) ? crt_sqrt(sA) : 0.0f;
    const float sB = (float)((R)L18 * (R)L18 + (R)L10 * (R)L10);
    float A1 = ((double)sB > 1e-10) ? crt_sqrt(sB) : 0.0f;
    const float L34 = sub_wrapped_438b10(L48, compass_heading_7b4e90(V3{L24, 0.0f, L1c}));
    const float L40 = sub_wrapped_438b10(L48, compass_heading_7b4e90(V3{L18, 0.0f, L10}));
    const u32 t4 = e.r32(st + 4);
    const float L30 = e.rf(t4 + 0xD4) + e.rf(t4 + 0x50);
    if (L30 > L44 && e.rf(e.r32(t4 + 4) + 0xC64) > C5_K_M60DEG &&
        (R)L44 * (R)0.30000001192092896 + (R)150.0 > (R)L3c) {
        e.w8(st + 0x19, 0);
        e.w8(st + 0x18, 0);
        e.local_release(mk);
        return;
    }
    float pc;   // xmm0 -> [ctl+29Ch]
    const u32 t5 = e.r32(st + 4);
    if (e.rf(e.r32(t5 + 4) + 0xC64) > C5_K_M30DEG) {
        pc = -1.0f;
    } else {
        const float cs = x87_cos(L40);
        const u32 tk = e.r32(st + 4);
        const u32 p = e.r32(tk + 0x14);
        const float x0 = (float)((R)e.rf(tk + 0xA8) + (R)100.0);
        A1 = (float)((R)cs * (R)A1);
        float l30 = A1;
        const float xa = e.rf(tk + 0xAC) + e.rf(tk + 0x50);
        const float r1 = interp_clamped_419010(x0, 0.0f, xa, e.rf(p + 0x5C), L44);
        A1 = (float)((R)l30 - (R)r1);
        l30 = A1;
        const float xb = e.rf(tk + 0xAC) + e.rf(tk + 0x50);
        const float r2 = interp_clamped_419010(x0, 1.0f, xb, e.rf(p + 0x60), L44);
        A1 = (float)((R)r2 * (R)l30);
        if (A1 > 0.0f) {
            const float q = (float)((R)A1 * (R)e.rf(p + 0x64));
            pc = (1.0f > q) ? q : 1.0f;
        } else {
            const float q = (float)((R)A1 * (R)e.rf(p + 0x68));
            pc = (q > -1.0f) ? q : -1.0f;
        }
    }
    const u32 ctl1 = e.r32(e.r32(st + 4) + 0x18);
    e.wf(ctl1 + 0x29C, pc);
    e.w8(ctl1 + 0x2A0, 1);
    e.w32(ctl1 + 0x2D0, 0);
    float roll;
    if (A1 > 0.0f && C5_K_P60DEG > L38a)
        roll = interp_clamped_419010(-0.5f, 1.0f, 0.5f, -1.0f, L40);
    else
        roll = interp_clamped_419010(c5f(::game::exe::floatBits(-0.4f)), 1.0f, c5f(::game::exe::floatBits(0.4f)), -1.0f, L34);
    const u32 ctl2 = e.r32(e.r32(st + 4) + 0x18);
    e.wf(ctl2 + 0x290, roll);
    e.w8(ctl2 + 0x294, 1);
    e.w32(ctl2 + 0x2CC, 0);
    const u32 t6 = e.r32(st + 4);
    const u32 en6 = e.r32(t6 + 4);
    if (e.r8(en6 + 0x10C) == 0) {
        call_v(e, X_POSE_REFRESH_WORLD, en6, {});
        e.w8(en6 + 0x10C, 1);
        call_fc(e, X_MATRIX_AFFINE_INVERSE, en6 + 0x110, en6 + 0xCC, {}, RET_VOID);
    }
    const u32 pv4 = call_i(e, vfn(e, t6, 0), t6, {Bc});
    const V3 lp = c5_transform_point_r<R>(e, v3_load(e, pv4), en6 + 0x110);
    v3_store(e, B18, lp);
    const float az = c5_abs_or_neg(lp.z);
    const float q30 = (float)((R)lp.x / (R)az);
    const u32 ctl3 = e.r32(e.r32(st + 4) + 0x18);
    e.w8(ctl3 + 0x288, 1);
    e.wf(ctl3 + 0x284, (float)((R)q30 * (R)8.0));
    e.w32(ctl3 + 0x2D4, 0);
    float L38 = 0.0f;
    const u32 en7 = e.r32(e.r32(st + 4) + 4);
    float L40b = -0.0f - e.rf(en7 + 0xC64);
    if (L40b > 0.0f) {
        if ((double)c5_abs_or_neg(e.rf(en7 + 0xC68)) > 1.5707963705062866)
            L40b = (float)((R)3.1415927410125732 - (R)L40b);
        const float cs = x87_cos(L40b);
        const u32 tk = e.r32(st + 4);
        const u32 e2 = e.r32(tk + 4);
        const u32 e8 = e.r32(tk + 8);
        const double v38 = call_d(e, vfn(e, e2, 0x38), e2, {});
        const R qd = (R)L40b / (R)e.rf(e8 + 0x1AC);
        const R prod = (R)(v38 * (double)qd);
        const float omc = (float)((R)1.0 - (R)cs);
        const float t30 = (float)(prod * (R)omc);
        L38 = (float)((R)t30 + (R)50.0);
    }
    const u32 t7 = e.r32(st + 4);
    u32 ctl4 = e.r32(t7 + 0x18);
    float x1v;
    if (e.rf(t7 + 0xA8) > L44) {
        e.wf(ctl4 + 0x278, c5f(::game::exe::floatBits(0.05f)));
        x1v = 1.0f;
    } else {
        const float apc = c5_abs_or_neg(pc);
        const u32 p = e.r32(t7 + 0x14);
        const float xx = (float)((R)e.rf(p + 0x54) * (R)apc);
        const float L3c2 = interp_clamped_419010(0.0f, e.rf(p + 0x44), 1.0f, e.rf(p + 0x48), xx);
        const float L48b = interp_clamped_419010(0.0f, e.rf(p + 0x50), 1.0f, e.rf(p + 0x4C), xx);
        const float L34c = (float)(((R)L44 - (R)L38) / (R)120.0);
        float c = (c5f(::game::exe::floatBits(0.01f)) > L34c) ? c5f(::game::exe::floatBits(0.01f)) : L34c;
        if (c > 1.0f) c = 1.0f;
        const float x0v = (c > L3c2) ? L3c2 : c;
        const float omc = (float)((R)1.0 - (R)c);
        x1v = (L48b > omc) ? L48b : omc;
        ctl4 = e.r32(t7 + 0x18);
        e.wf(ctl4 + 0x278, x0v);
    }
    e.w8(ctl4 + 0x27C, 1);
    e.wf(ctl4 + 0x2A8, x1v);
    e.w8(ctl4 + 0x2AC, 1);
    e.w32(ctl4 + 0x2D8, 0);
    const u32 en8 = e.r32(e.r32(st + 4) + 4);
    pose_refresh(e, en8);
    const u32 t8 = e.r32(st + 4);
    if (e.rf(t8 + 0xA8) > e.rf(en8 + 0x100) && 0.0f >= e.rf(st + 0x1C) && 25.0f > c5_abs_or_neg(A1)) {
        call_v(e, X_UNIT_REQUEST_ORDNANCE_RELEASE, e.r32(t8 + 4), {});
        const u32 t9 = e.r32(st + 4);
        e.w32(t9 + 0x2C, e.r32(t9 + 0x2C) - 1);
        e.wf(st + 0x1C, (float)call_d(e, X_RANDOM_UNIFORM, 1u, {bitsf(0.5f), bitsf(1.0f)}));
    }
    const u32 en9 = e.r32(e.r32(st + 4) + 4);
    pose_refresh(e, en9);
    const float y9 = e.rf(en9 + 0x100);
    const float half = (float)((R)e.rf(e.r32(st + 4) + 0xA8) * (R)0.5);
    if (half > y9) e.w8(st + 0x18, 1);
    e.local_release(mk);
}
template <class E> inline void dive_aimdive_tick_9c58d0(E& e, u32 st, float dt) {
    if (pc_mode() == PC53) dive_aimdive_tick_t<double>(e, st, dt);
    else dive_aimdive_tick_t<float>(e, st, dt);
}

// ------------------------------------------------------------------ 0x9C62B0 BSP_BotStateDiveBombFlyAbove_Tick (fn 194)
// thiscall(st, float dt (khong dung); ret 4). Bay toi diem nham = muc tieu - 3 * (v minh - v muc tieu) (0x9FA2E0), lech
// heading L7c, khoang cach ngang L70, cao hon muc tieu L60. Co: [st+18h] da du cao, [19h] san sang bo nhao, [1Ah] dang
// quay, [1Bh] da chot, [1Ch] che do bay vong, [20h] huong vong (+-1). Bu tranh va cham gan 0x7F0280 (nhu 0x9C47D0),
// lenh pitch theo do cao 0x9FB800, toc do [ctl+2B4h], dat huong 0x9FABE0 khi xa (> 200/700).
template <class R, class E> inline void dive_flyabove_tick_t(E& e, u32 st) {
    const u32 mk = e.local_mark();
    const u32 B48 = e.local(16), Bc = e.local(16), B3c = e.local(16), B30 = e.local(16), B24 = e.local(16),
              B18 = e.local(16);
    const u32 en0 = e.r32(e.r32(st + 4) + 4);
    const u32 vp = call_i(e, vfn(e, en0, 0x34), en0, {B48});
    float L88 = e.rf(vp), L80 = e.rf(vp + 8);
    call_v(e, C5_TARGETREF_GET_VELOCITY, e.r32(st + 4) + 0x30, {B48});
    L88 = L88 - e.rf(B48);
    L80 = L80 - e.rf(B48 + 8);
    const u32 tk1 = e.r32(st + 4);
    const u32 en1 = e.r32(tk1 + 4);
    pose_refresh(e, en1);
    const float aX = (float)((R)L88 * (R)3.0);
    const float aZ = (float)((R)3.0 * (R)L80);
    const u32 pv1 = call_i(e, vfn(e, tk1, 0), tk1, {Bc});
    const float gx = e.rf(pv1) - aX;
    const float gz = e.rf(pv1 + 8) - aZ;
    const float dX = gx - e.rf(en1 + 0xFC);
    const float dZ = gz - e.rf(en1 + 0x104);
    const float s = (float)((R)dX * (R)dX + (R)dZ * (R)dZ);
    const float L70 = ((double)s > 1e-10) ? crt_sqrt(s) : 0.0f;
    const float hA = compass_heading_7b4e90(V3{dX, 0.0f, dZ});
    float L54 = hA;
    const u32 en2 = e.r32(e.r32(st + 4) + 4);
    const float L4c = call_f(e, vfn(e, en2, 0x50), en2, {});
    float L7c = sub_wrapped_438b10(hA, L4c);
    float L6c = (L7c > 0.0f) ? L7c : (-0.0f - L7c);
    const u32 tk2 = e.r32(st + 4);
    const u32 en3 = e.r32(tk2 + 4);
    pose_refresh(e, en3);
    const float ey = e.rf(en3 + 0x100);
    const u32 pv3 = call_i(e, vfn(e, tk2, 0), tk2, {Bc});
    const float L60 = (float)((R)ey - (R)e.rf(pv3 + 4));
    const u32 tk3 = e.r32(st + 4);
    float L64 = C5_K_10DEG;
    float L78 = 0.0f;
    const u32 tgt = e.r32(tk3 + 0xC);
    float L5c = (tgt != 0) ? e.rf(tgt + 0x398) : (e.rf(tk3 + 0xAC) + e.rf(tk3 + 0x50));
    const u8 L71 = (tgt != 0) ? e.r8(tgt + 0x3A8) : (u8)0;
    const u32 en4 = e.r32(tk3 + 4);
    const u8 al = (u8)call_i(e, vfn(e, en4, 0x5C), en4, {0x14u});
    bool bl = false;
    if (al == 0) {
        const u32 tk4 = e.r32(st + 4);
        const float d4 = e.rf(tk4 + 0xD4);
        if (!(d4 > L5c)) bl = !(e.rf(tk4 + 0xB4) > L70) || (L60 >= d4);
    }
    const u8 L4d = e.r8(st + 0x1A), L55 = e.r8(st + 0x19);
    float L68 = 0.0f;
    if (e.r8(st + 0x1B) != 0) goto p67bf;
    if (L71 != 0 && bl) goto p67d1;
    {
        const u32 tk5 = e.r32(st + 4);
        const u32 p = e.r32(tk5 + 0x14);
        const R m11 = (R)(float)((R)e.rf(p + 0x40) * (R)e.rf(tk5 + 0xA8)) * (R)1.100000023841858;
        if ((R)L5c > m11) L5c = (float)((R)e.rf(p + 0x40) * (R)e.rf(tk5 + 0xA8));
        e.w8(st + 0x18, 0);
        L64 = C5_K_HALFPI;
        const float hc = (100.0f > L60) ? 100.0f : L60;
        const float r = (float)((R)hc * (R)0.699999988079071 + (R)200.0);
        const float ex = (float)((R)L70 - (R)r);
        L68 = (0.0f > ex) ? 0.0f : ex;
        const float x1 = (float)((R)e.rf(tk5 + 0xB4) * (R)0.800000011920929 - (R)r);
        const float i1 = interp_clamped_419010(0.0f, C5_K_20DEG, x1, kPi, L68);
        L78 = interp_clamped_419010(0.0f, C5_K_P30DEG, 200.0f, 0.0f, L68);
        if ((R)e.rf(tk5 + 0x24) * (R)700.0 > (R)L70) {
            e.w32(tk5 + 0xCC, 3);
            const float i3 = interp_clamped_419010(400.0f, c5f(::game::exe::floatBits(0.2f)), 600.0f, c5f(::game::exe::floatBits(1.2f)), L70);
            e.wf(e.r32(e.r32(st + 4) + 0x18) + 0x2C8, i3);
        }
        if (L6c > i1) {
            e.w8(st + 0x1A, 1);
            e.w8(st + 0x19, 0);
        } else {
            const u32 tk6 = e.r32(st + 4);
            e.w8(st + 0x1A, 0);
            const u32 pv4 = call_i(e, vfn(e, tk6, 0), tk6, {Bc});
            const float qx = e.rf(pv4) - e.rf(tk6 + 0xD8);
            const float qz = e.rf(pv4 + 8) - e.rf(tk6 + 0xE0);
            const float dq = sub_wrapped_438b10(L4c, compass_heading_7b4e90(V3{qx, 0.0f, qz}));
            if ((double)c5_abs_or_neg(dq) > 1.600000023841858 || 0.0f >= L68) e.w8(st + 0x19, 1);
        }
    }
p67bf:
    if (!bl) goto p6a3d;
p67d1:
    if (L71 == 0 && (e.r8(st + 0x1A) == 0 || L4d != 0)) goto p6a3d;
    {
        const u32 tk7 = e.r32(st + 4);
        const u8 a = (L60 > e.rf(tk7 + 0xD4)) ? 1 : 0;
        const bool f1a = e.r8(st + 0x1A) != 0;
        e.w8(st + 0x18, a);
        if (f1a) e.w8(st + 0x1B, L71);
        e.w8(st + 0x1A, 0);
        e.w8(st + 0x19, L55);
        L64 = C5_K_HALFPI;
        e.wf(e.r32(tk7 + 0x18) + 0x2E8, c5f(::game::exe::floatBits(1.4f)));
        L68 = (float)((R)e.rf(e.r32(e.r32(st + 4) + 8) + 0x268) * (R)1.399999976158142);
        if (e.r8(st + 0x1C) == 0) {
            const float sn = x87_sin(L6c);
            const float v = (float)(((R)sn * (R)0.5 + (R)0.5) * (R)L70);
            if (v > L68) {
                e.w8(st + 0x19, 0);
                L78 = 0.0f;
            } else {
                e.w32(e.r32(st + 4) + 0xCC, 3);
                const float cs = x87_cos(L6c);
                const float x = (float)((R)cs * (R)L70 - (R)120.0);
                if (x > 0.0f) {
                    e.w8(st + 0x19, 0);
                    const float hi = e.rf(e.r32(e.r32(st + 4) + 8) + 0x268);
                    L78 = interp_clamped_419010(0.0f, C5_K_100DEG, hi, C5_K_10DEG, L70);
                } else {
                    e.w8(st + 0x1C, 1);
                }
            }
            if (e.r8(st + 0x1C) == 0) goto p6a3d;
        }
        e.w32(e.r32(st + 4) + 0xCC, 0);
        const float i4 = interp_clamped_419010(40.0f, 0.0f, 120.0f, 1.0f, L70);
        const float i5 = interp_clamped_419010(C5_K_P30DEG, 0.0f, C5_K_70DEG, 1.0f, L6c);
        L68 = (float)((R)i5 * (R)i4);
        const u32 ctl = e.r32(e.r32(st + 4) + 0x18);
        e.wf(ctl + 0x2C4, 0.0f);
        e.w32(ctl + 0x2CC, 1);
        const int sg = (0.0f > L7c) ? -1 : ((L7c > 0.0f) ? 1 : 0);
        const u32 ctl2 = e.r32(e.r32(st + 4) + 0x18);
        e.w8(ctl2 + 0x288, 1);
        e.wf(ctl2 + 0x284, (float)((R)sg * (R)L68));
        e.w32(ctl2 + 0x2D4, 0);
        if ((double)L6c > 1.5707963705062866) {
            const float c = x87_cos(L6c);
            const float v = (float)((R)c * (R)L70);
            if (-20.0f > v) e.w8(st + 0x19, e.r8(st + 0x18));
        }
    }
p6a3d:
    if (L78 > 0.0f) {
        if (L7c > 0.0f) {
            const float t = L7c - L78;
            L7c = (0.0f > t) ? 0.0f : t;
        } else {
            const float t = L78 + L7c;
            L7c = (t > 0.0f) ? 0.0f : t;
        }
        L54 = add_wrapped_438aa0_w(L4c, L7c);
    }
    {
        const bool b18 = e.r8(st + 0x18) != 0;
        v3_store(e, B3c, V3{b18 ? 60.0f : 80.0f, 70.0f, b18 ? 90.0f : 140.0f});
        L6c = 0.0f;
        v3_store(e, B18, V3{30.0f, 0.0f, 0.0f});
        const u32 tk8 = e.r32(st + 4);
        call_v(e, X_BOT_NEARFIELD_AVOID_PROBE, e.r32(tk8 + 0xC), {e.r32(tk8 + 4), B3c, B30, B24, B18, 1u});
        const float o1x = e.rf(B30), o1z = e.rf(B30 + 8);
        const float o2x = e.rf(B24), o2y = e.rf(B24 + 4), o2z = e.rf(B24 + 8);
        L78 = 0.0f;
        if ((double)fabs_bits(o1x) > 0.05000000074505806) {
            const bool b = e.r8(st + 0x18) != 0;
            const float no1x = -o1x;
            float k = (float)((R)no1x * (R)o2y * (R)o2z);
            L6c = (float)((R)(-o1z) * (R)o2x * (R)o2y * (R)1.2000000476837158);
            if (b) L6c = (float)((R)L6c - (R)0.20000000298023224);
            if (k > 0.5f) k = (float)(((R)k - (R)0.5) * (R)2.0);
            else if (-0.5f > k) k = (float)(((R)k + (R)0.5) * (R)2.0);
            else k = 0.0f;
            if (!b) k = (float)((R)k * (R)0.5);
            L7c = k;
            const float i6 = interp_clamped_419010(150.0f, c5f(::game::exe::floatBits(0.2f)), 350.0f, 1.0f, L70);
            L68 = (float)((R)L7c * (R)0.4363323152065277);
            L78 = (float)((R)L68 * (R)i6);
            R m = (R)i6;
            if (!b) m = (R)interp_clamped_419010(500.0f, 0.0f, 800.0f, 1.0f, L70);
            L78 = (float)(m * (R)L78);
            if (e.r8(st + 0x19) != 0 && b && e.r32(st + 0x20) == 0) {
                float t = (o1x > 0.0f) ? o1x : no1x;
                t = t - o2x;
                if (c5_abs_or_neg(t) > c5f(::game::exe::floatBits(0.01f))) e.w8(st + 0x19, 0);
                else e.w32(st + 0x20, (o1x >= 0.0f) ? 0xFFFFFFFFu : 1u);
            }
        }
    }
    L54 = add_wrapped_438aa0_w(L54, L78);
    L7c = sub_wrapped_438b10(L54, L4c);
    {
        const float nL64 = -L64;
        float c;
        if (nL64 > L7c) c = nL64;
        else c = (L7c > L64) ? L64 : L7c;
        L54 = add_wrapped_438aa0_w(L4c, c);
    }
    if (e.r8(st + 0x1C) == 0) {
        const u32 ctl = e.r32(e.r32(st + 4) + 0x18);
        e.wf(ctl + 0x2C0, L54);
        e.w32(ctl + 0x2CC, 2);
    }
    if (e.r8(st + 0x18) == 0) e.wf(e.r32(e.r32(st + 4) + 0x18) + 0x2E8, 1.5f);
    {
        const u32 tkA = e.r32(st + 4);
        const float ac = e.rf(tkA + 0xAC);
        const float m1 = (ac > L5c) ? L5c : ac;
        const float dh = L60 - m1;
        const float ac50 = e.rf(tkA + 0xAC) + e.rf(tkA + 0x50);
        const float m2 = (ac50 > L5c) ? L5c : ac50;
        const float L68b = (float)((R)L5c * (R)0.15000000596046448);
        const float b0 = e.rf(tkA + 0xB0);
        float L64b = (L68b > b0) ? b0 : L68b;
        float arg = 0.0f;
        bool cmd = true;
        if (0.0f > dh) {
            L64b = (1.0f > L70) ? 1.0f : L70;
            const float q = (float)((R)(-dh) * (R)3.0 / (R)L64b);
            arg = (q > 1.0f) ? 1.0f : q;
        } else if (dh > L64b) {
            const float den = (1.0f > L70) ? 1.0f : L70;
            const float q = (float)(((R)dh + (R)dh) / (R)den);
            arg = ((double)q > 0.800000011920929) ? c5f(::game::exe::floatBits(0.8f)) : q;
        } else {
            cmd = false;
        }
        if (cmd) {
            call_v(e, C5_PILOT_CMD_PITCH_FROM_ALT, st + 4, {bitsf(m2), bitsf(arg)});
        } else {
            const u32 ctl = e.r32(tkA + 0x18);
            e.wf(ctl + 0x2BC, 0.0f);
            e.w32(ctl + 0x2D0, 2);
        }
    }
    {
        const u32 tkB = e.r32(st + 4);
        const float a4 = e.rf(tkB + 0xA4);
        const double mcs = call_d(e, C5_PLANECLASS_MIN_CONTROL_SPEED, e.r32(tkB + 8), {});
        const float d88 = (float)((double)a4 - mcs);
        const R base = (L6c > 0.0f) ? (R)L6c * (R)40.0 : (R)d88 * (R)L6c;
        const u32 tkC = e.r32(st + 4);
        const float sp = (float)(base + (R)e.rf(tkC + 0xA4));
        const u32 ctl = e.r32(tkC + 0x18);
        e.w8(ctl + 0x2B0, 0);
        e.w32(ctl + 0x2D8, 1);
        e.wf(ctl + 0x2B4, sp);
        const float lim = (e.r8(st + 0x18) != 0) ? 200.0f : 700.0f;
        if (L70 > lim) {
            const u32 g = call_i(e, X_GAME_TUNING_GET, 0, {});
            e.wf(e.r32(e.r32(st + 4) + 0x1C) + 0x40, e.rf(g + 0x66C));
            const u32 tkD = e.r32(st + 4);
            const u32 s18 = e.r32(tkD + 0x18), s1c = e.r32(tkD + 0x1C);
            const float pt = call_f(e, C5_PILOT_CMD_GET_PITCH, s18, {});
            call_v(e, C5_BOT_SET_DIR_HEADING_PITCH, s1c, {bitsf(L54), bitsf(pt)});
        } else {
            e.wf(e.r32(e.r32(st + 4) + 0x1C) + 0x40, 0.0f);
        }
    }
    e.local_release(mk);
}
template <class E> inline void dive_flyabove_tick_9c62b0(E& e, u32 st) {
    if (pc_mode() == PC53) dive_flyabove_tick_t<double>(e, st);
    else dive_flyabove_tick_t<float>(e, st);
}

// ------------------------------------------------------------------ 0x9C7A80 BSP_BotTaskDiveBombApproach_Update (fn 197)
// thiscall(o, float dt, bool giu; ret 8). [C4h] += dt; 0x9FADA0(o+30h, dt); [ACh] = [tgt+398h]; [A8h] = min([A8h],
// [tgt+39Ch] - 0.05 [A8h]); [D1h] = 0x7B9320([o+4], 0). [48h] == 0 -> [D0h] = 0, xong. Khoang cach ngang toi diem
// [BCh], huong [C0h]; [D0h] = trong ban kinh [B8h] (+100 tre khi dang dat); khi khong con bom va khong ve tau me
// ([tgt+3D0h] != chinh no) con phai trong [B8h] tu tau me. !giu && ![D0h] -> diem [D8h..] = vi tri minh, [74h] = 0;
// nguoc lai 0x99B650, thoi gian roi bom T = 0x7BCC80(-dy) + 0.1 -> diem = vi tri + van toc (vt34) * T (y + 0),
// [74h] = clamp([C8h] + T, 0 .. 30).
template <class R, class E> inline void dive_approach_update_t(E& e, u32 o, float dt, u32 hold) {
    e.wf(o + 0xC4, (float)((R)dt + (R)e.rf(o + 0xC4)));
    call_v(e, C5_TARGETREF_UPDATE, o + 0x30, {bitsf(dt)});
    const u32 tg = e.r32(o + 0xC);
    e.wf(o + 0xAC, e.rf(tg + 0x398));
    const float a8 = e.rf(o + 0xA8);
    const float L28 = (float)((R)e.rf(tg + 0x39C) - (R)a8 * (R)0.05000000074505806);
    e.wf(o + 0xA8, (L28 > a8) ? a8 : L28);
    e.w8(o + 0xD1, (u8)call_i(e, C5_WC_HAS_GENERAL_BOMB_ORDNANCE, e.r32(o + 4), {0u}));
    if (e.r32(o + 0x48) == 0) {
        e.w8(o + 0xD0, 0);
        return;
    }
    const u32 mk = e.local_mark();
    const u32 B18 = e.local(16), Bc = e.local(16);
    const u32 ent = e.r32(o + 4);
    pose_refresh(e, ent);
    const u32 pv = call_i(e, vfn(e, o, 0), o, {B18});
    const float dx = e.rf(pv) - e.rf(ent + 0xFC);
    const float dy = e.rf(pv + 4) - e.rf(ent + 0x100);
    const float dz = e.rf(pv + 8) - e.rf(ent + 0x104);
    const float s = (float)((R)dx * (R)dx + (R)dz * (R)dz);
    const float dist = ((double)s > 1e-10) ? crt_sqrt(s) : 0.0f;
    e.wf(o + 0xBC, dist);
    e.wf(o + 0xC0, compass_heading_7b4e90(V3{dx, dy, dz}));
    u8 in;
    if (e.r8(o + 0xD0) != 0) {
        const u32 t2 = e.r32(o + 0xC);
        if (e.r8(t2 + 0x369) != 0 && e.r8(::game::exe::var::ai::squadronsStayValue) != 0) in = 1;
        else in = ((R)e.rf(o + 0xB8) + (R)100.0 > (R)dist) ? 1 : 0;
    } else {
        in = (e.rf(o + 0xB8) > dist) ? 1 : 0;
    }
    e.w8(o + 0xD0, in);
    if (e.r8(o + 0xD1) == 0) {
        const u32 t3 = e.r32(o + 0xC);
        if (!(e.r8(t3 + 0x369) != 0 && e.r8(::game::exe::var::ai::squadronsStayValue) != 0)) {
            const u32 p = e.r32(t3 + 0x3D0);
            if (p != e.r32(o + 4)) {
                pose_refresh(e, p);
                const float px = e.rf(p + 0xFC), pz = e.rf(p + 0x104);
                const u32 pv2 = call_i(e, vfn(e, o, 0), o, {B18});
                const float qx = e.rf(pv2), qz = e.rf(pv2 + 8);
                const float L = len2_cutoff_414c60<R>(qx - px, qz - pz);
                const u8 r2 = (e.rf(o + 0xB8) > L) ? 1 : 0;
                e.w8(o + 0xD0, e.r8(o + 0xD0) & r2);
            }
        }
    }
    if ((hold & 0xFF) == 0 && e.r8(o + 0xD0) == 0) {
        const u32 en2 = e.r32(o + 4);
        pose_refresh(e, en2);
        e.wf(o + 0xD8, e.rf(en2 + 0xFC));
        e.wf(o + 0xDC, e.rf(en2 + 0x100));
        e.wf(o + 0xE0, e.rf(en2 + 0x104));
        const u32 pv3 = call_i(e, vfn(e, o, 0), o, {Bc});
        e.wf(o + 0xDC, e.rf(pv3 + 4));
        e.wf(o + 0x74, 0.0f);
        e.local_release(mk);
        return;
    }
    call_v(e, C5_BOTTASK_SET_OWNER25C, e.r32(o + 0x18), {e.r32(o + 0x48)});
    const u32 en3 = e.r32(o + 4);
    const double ft = call_d(e, C5_WEAPON_DROP_FALL_TIME, en3, {bitsf(-0.0f - dy)});
    float A2 = (float)(ft + 0.10000000149011612);
    const u32 en4 = e.r32(o + 4);
    const u32 vp = call_i(e, vfn(e, en4, 0x34), en4, {Bc});
    const float L18 = (float)((R)e.rf(vp) * (R)A2);
    const float L10 = (float)((R)A2 * (R)e.rf(vp + 8));
    const u32 en5 = e.r32(o + 4);
    pose_refresh(e, en5);
    const float nx = e.rf(en5 + 0xFC) + L18;
    float ny = e.rf(en5 + 0x100);
    if (ny == 0.0f) ny = 0.0f;   // fadd qword 0: -0 + 0 = +0
    const float nz = e.rf(en5 + 0x104) + L10;
    v3_store(e, Bc, V3{nx, ny, nz});
    e.wf(o + 0xD8, nx);
    e.wf(o + 0xDC, ny);
    e.wf(o + 0xE0, nz);
    const u32 pv4 = call_i(e, vfn(e, o, 0), o, {Bc});
    e.wf(o + 0xDC, e.rf(pv4 + 4));
    A2 = (float)((R)e.rf(o + 0xC8) + (R)A2);
    if (0.0f > A2) e.wf(o + 0x74, 0.0f);
    else e.wf(o + 0x74, (A2 > 30.0f) ? 30.0f : A2);
    e.local_release(mk);
}
template <class E> inline void dive_approach_update_9c7a80(E& e, u32 o, float dt, u32 hold) {
    if (pc_mode() == PC53) dive_approach_update_t<double>(e, o, dt, hold);
    else dive_approach_update_t<float>(e, o, dt, hold);
}

// ------------------------------------------------------------------ 0x9C73A0 BSP_BotTaskDiveBomb_ConstructApproachBlock (fn 198)
// thiscall(o, a1, a2; ret 8) -> eax = o. SEH: FuncInfo 0xDE4CBC, maxState 12, nTryBlocks 0 (unwind = huy cac state con
// da dung) -> an toan nhu luot 4. Dung khoi approach (0x9C3EA0 voi pilot [a1+50h]) + registry + 10 state con, dang ky ten.
template <class E> inline u32 dive_construct_approach_block_9c73a0(E& e, u32 o, u32 a1, u32 a2) {
    call_v(e, C5_DIVEBOMB_APPROACH_CTOR, o, {e.r32(a1 + 0x50), a2});
    const u32 reg = o + 0xE4;
    call_v(e, X_BOT_STATE_REGISTRY_CTOR, reg, {});
    const float b4 = e.rf(o + 0xB4), a8 = e.rf(o + 0xA8);
    e.w32(o, ::game::exe::var::rdata::rdata_D20E08);
    e.w32(reg, ::game::exe::var::rdata::rdata_D20E04);
    const float a8m = (float)((double)a8 - 100.0);
    call_v(e, C5_BOT_STATE_MOVETO_CTOR, o + 0xF8, {o, a2, bitsf(a8m), bitsf(a8), bitsf(b4)});
    call_v(e, X_BOT_STATE_FOLLOW_CTOR, o + 0x134, {o, bitsf(100.0f)});
    for (u32 off : {0x1CCu, 0x26Cu}) {
        call_v(e, X_BOT_STATE_FOLLOW_CTOR, o + off, {o, bitsf(100.0f)});
        e.w32(o + off, ::game::exe::var::rdata::rdata_D20D28);
        e.w8(o + off + 0x9C, 0);
        e.wf(o + off + 0x98, -1.0f);
    }
    e.w32(o + 0x310, o);
    for (u32 off : {0x318u, 0x31Cu, 0x320u, 0x314u}) e.w32(o + off, 0);
    e.w32(o + 0x30C, ::game::exe::var::rdata::rdata_D20CA0);
    const float b4b = e.rf(e.r32(o + 0x310) + 0xB4);
    e.wf(o + 0x330, 100.0f);
    e.wf(o + 0x328, 0.0f);
    e.wf(o + 0x32C, b4b + b4b);
    e.w32(o + 0x340, o);
    for (u32 off : {0x348u, 0x34Cu, 0x350u, 0x344u}) e.w32(o + off, 0);
    e.w32(o + 0x33C, ::game::exe::var::rdata::rdata_D20CE8);
    e.w8(o + 0x354, 0);
    e.wf(o + 0x358, 0.0f);
    e.w8(o + 0x355, 1);
    e.w32(o + 0x360, o);
    for (u32 off : {0x368u, 0x36Cu, 0x370u}) e.w32(o + off, 0);
    e.wf(o + 0x378, 0.0f);
    e.w32(o + 0x364, 0);
    e.w32(o + 0x35C, ::game::exe::var::rdata::rdata_D20CC8);
    e.w8(o + 0x374, 0);
    e.wf(o + 0x37C, 5.0f);
    const u32 fa = o + 0x380;
    e.w32(fa + 4, o);
    for (u32 off : {0xCu, 0x10u, 0x14u, 0x8u}) e.w32(fa + off, 0);
    e.w32(fa, ::game::exe::var::rdata::rdata_D20D04);
    for (u32 off : {0x18u, 0x19u, 0x1Au, 0x1Bu}) e.w8(fa + off, 0);
    e.w32(fa + 0x20, 0);
    e.w32(o + 0x3A8, o);
    for (u32 off : {0x3B0u, 0x3B4u, 0x3B8u, 0x3ACu}) e.w32(o + off, 0);
    e.w32(o + 0x3A4, ::game::exe::var::rdata::rdata_D20C84);
    call_v(e, C5_DIVEBOMB_ATTACKRUN_CTOR, o + 0x3C4, {o});
    static constexpr u32 names[10][2] = {{::game::exe::var::text::moveto_DiveBomb, 0xF8},  {::game::exe::var::text::follow_DiveBomb, 0x134}, {::game::exe::var::text::DiveBomb_done, 0x26C}, {::game::exe::var::text::DiveBomb_goaway, 0x30C},
                                     {::game::exe::var::text::DiveBomb_aimdive, 0x33C}, {::game::exe::var::text::DiveBomb_aimglide, 0x35C}, {::game::exe::var::text::DiveBomb_flyabove, 0x380}, {::game::exe::var::text::DiveBomb_prepare, 0x1CC},
                                     {::game::exe::var::text::DiveBomb_turndown, 0x3A4}, {::game::exe::var::text::DiveBomb_attackrun, 0x3C4}};
    for (const auto& nm : names) call_v(e, C5_BOT_STATE_REGISTRY_ADD, reg, {nm[0], o + nm[1]});
    return o;
}

//@@FUNCS5C

template <class E>
inline int weapon_call_more5(int fn, E& e, u32 self, const u32* a, int n, u32* eax, float* st0) {
    auto U = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(U(i)); };
    (void)F;
    (void)eax;
    (void)st0;
    switch (fn) {
    case 194: dive_flyabove_tick_9c62b0(e, self); return 0;
    case 195: *st0 = dive_aim_heading_9c4f80(e, self); return 0;
    case 196: dive_aimdive_tick_9c58d0(e, self, F(0)); return 0;
    case 197: dive_approach_update_9c7a80(e, self, F(0), U(1)); return 0;
    case 198: *eax = dive_construct_approach_block_9c73a0(e, self, U(0), U(1)); return 0;
    default: return 1;
    }
}

}}  // namespace weapon::w5c
