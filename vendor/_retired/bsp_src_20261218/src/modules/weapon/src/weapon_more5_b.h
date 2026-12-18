// weapon_more5_b.h - luot 5 nhom b (11/12): LevelBomb approach/state + Ai accuracy + PilotBot avoid gunfire (fn 185..193).
// Dich tu ma may exe (capstone, asm\<addr>_*.asm). CHUA THU TRONG GAME.
// Ghi chu ESP: asm tu dong cua 0x9B6D20/0x9B4D00 (vt[114h] khong doi so) va 0x99EC40 (vt[34h] 1 doi so, 2 push truoc
// la doi so cua 0x42D0D0) bi lech ESP trong chu thich L<off>; offset duoi day da tinh lai bang tay.
#pragma once
#include "weapon_more4.h"

namespace weapon { namespace w5b {

enum : u32 {
    B5_GAME_TUNING_GET = ::game::exe::fn::settings::tuning,          // () -> eax
    B5_AI_ACTIVE_TUNING = ::game::exe::fn::ai::activeModeTuning,         // () -> eax (ecx khong dung)
    B5_BOT_FLY_TO_POINT = ::game::exe::fn::ai::BSP_Bot_FlyToPointHeading,         // thiscall(st, V3*, pl, f, p, f, f), ret 18h -> st0
    B5_NEARFIELD_PROBE = ::game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe,          // thiscall(x, pl, V3* r, o1, o2, V3* v, 1), ret 18h
    B5_PILOT_CMD_PITCH_FROM_ALT = ::game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, // thiscall(st+4, alt, k), ret 8
    B5_PILOT_CMD_CRUISE_ALT = ::game::exe::fn::planes::BSP_PilotBot_CommandCruiseAltitude,     // thiscall(st+4, alt, a, b, c), ret 10h
    B5_PILOT_CMD_GET_PITCH = ::game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive,      // thiscall(cmd) -> st0
    B5_BOT_SET_DIR = ::game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch,              // thiscall(x, heading, pitch), ret 8
    B5_LEVEL_FLIGHT_SPEED = ::game::exe::fn::planes::levelSpeed,       // thiscall(cls) -> st0
    B5_MOVETO_BASE_TICK = ::game::exe::fn::other::BSP_BotStateMoveTo_Tick,         // thiscall(st, dt), ret 4
    B5_SQUAD_ANY_CAN_DROP = ::game::exe::fn::planeSquadron::anyCanDropOrdnance,       // thiscall(u, 0), ret 4 -> al
    B5_ACTIVE_TARGET_DESC = ::game::exe::fn::planes::orderedTarget,       // thiscall(cmd) -> eax
    B5_TDESC_RESOLVE_POS = ::game::exe::fn::orderTarget::position,        // thiscall(desc, V3* out), ret 4
    B5_OPERATOR_NEW = ::game::exe::fn::memory::takeBytes,             // cdecl(size) -> eax
    B5_FREE = ::game::exe::fn::crt::free,                     // cdecl(p)
    B5_POSE_REFRESH = ::game::exe::fn::entity::refreshWorld,             // thiscall(ent)
    B5_TREF_UPDATE = ::game::exe::fn::ai::BSP_BotApproachTargetRef_Update,              // thiscall(o+30h, dt), ret 4
    B5_WC_HAS_GENERAL_BOMB = ::game::exe::fn::armedPlane::carriesBombs,      // thiscall(pl, 0), ret 4 -> al
    B5_WC_HAS_PARA = ::game::exe::fn::armedPlane::carriesMen,              // thiscall(pl, 0), ret 4 -> al
    B5_DROP_FALL_TIME = ::game::exe::fn::weapon::dropFallTime,           // thiscall(pl, h), ret 4 -> st0
    B5_RELEASE_POINT = ::game::exe::fn::planes::BSP_Plane_OrdnanceReleasePointWorld,            // thiscall(pl, V3* out), ret 4 -> eax
    B5_SPEEDREF_CTOR = ::game::exe::fn::other::BSP_BotApproach_ConstructSpeedReference,            // thiscall(o, a1, f), ret 8
    B5_ARCHIVE_READER_OPEN = ::game::exe::fn::files::BSP_ArchiveReaderRef_Open,      // thiscall(ar, out12*, 0, name), ret 0Ch
    B5_ARCHIVE_WRITER_OPEN = ::game::exe::fn::files::BSP_ArchiveWriterRef_Open,      // thiscall(w, out12*, 0, name), ret 0Ch
    B5_TREF_CTOR_STREAM = ::game::exe::fn::ai::BSP_BotApproachTargetRef_ConstructFromStream,         // thiscall(o+30h, ref 12 byte theo gia tri), ret 0Ch
    B5_TREF_SAVE = ::game::exe::fn::ai::BSP_BotApproachTargetRef_Save,                // thiscall(o+30h, ref 12 byte theo gia tri), ret 0Ch
    B5_AFFINE_INVERSE = ::game::exe::fn::math::invertAffine,           // fastcall(ecx = out M, edx = in M)
    B5_RANDOM_UNIFORM = ::game::exe::fn::random::between,           // ecx = 1, (lo, hi), ret 8 -> st0
    B5_UNIT_IS_SQUAD_LEADER = ::game::exe::fn::plane::isLeader,     // thiscall(u) -> al
    B5_AVOID_BANDS_INSERT = ::game::exe::fn::planes::BSP_PilotAvoidBands_Insert,       // thiscall(bands, lo, hi), ret 8
    B5_G_GAME = ::game::exe::var::theGame,
    B5_G_E17BF2 = ::game::exe::var::ai::squadronsStayValue,                 // byte
    B5_G_F874FD = ::game::exe::var::anyHoming,                 // byte
    B5_G_SHOTS = ::game::exe::var::firingPlaneList,                  // mang con tro (begin), [F8727Ch] = so phan tu
    B5_G_SHOTS_N = ::game::exe::var::data::data_F8727C,
};

// "abs" kieu comiss: x > 0 ? x : -0 - x (NaN -> -0 - NaN)
inline float absc(float x) { return (x > 0.0f) ? x : (-0.0f - x); }

template <class R> inline float interp_r(float x0, float y0, float x1, float y1, float x) {
    return interp_clamped_419010(x0, y0, x1, y1, x);
}

// 0x413920 nhan 4x4 theo PC cua luong (R = float: PC24 = mul_413920).
template <class R> inline M44 mul4_t(const M44& A, const M44& B) {
    M44 o;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) {
            R s = (R)A.m[4 * i + 0] * (R)B.m[j];
            s = s + (R)A.m[4 * i + 1] * (R)B.m[4 + j];
            s = s + (R)A.m[4 * i + 2] * (R)B.m[8 + j];
            s = s + (R)A.m[4 * i + 3] * (R)B.m[12 + j];
            o.m[4 * i + j] = (float)s;
        }
    return o;
}

// Ban inline cua 0x414DB0 trong exe: cha [u+3Ch] -> RefreshWorld (khong xet [C8h]); world(CCh) = local(74h) * cha.world
// (0x413920 + 0x4134F0) hoac chep local (fld/fstp); [C8h] = 1, [10Ch] = 0.
template <class R, class E> inline void pose_refresh_inline_t(E& e, u32 u) {
    const u32 par = e.r32(u + 0x3C);
    if (par != 0) call_v(e, B5_POSE_REFRESH, par, {});
    const u32 par2 = e.r32(u + 0x3C);
    if (par2 != 0) {
        M44 A, B;
        m44_load(e, u + 0x74, A);
        m44_load(e, par2 + 0xCC, B);
        const M44 o = mul4_t<R>(A, B);
        for (int k = 0; k < 16; ++k) e.w32(u + 0xCC + 4 * k, x87_fcopy(bitsf(o.m[k])));
    } else {
        for (u32 k = 0; k < 0x40; k += 4) fcopy(e, u + 0xCC + k, u + 0x74 + k);
    }
    e.w8(u + 0xC8, 1);
    e.w8(u + 0x10C, 0);
}

// 0x4F2F40 BSP_Geometry_NormalizeVector2DWithCutoff (ecx = v2): L = s > 1e-10 ? sqrt(s) : (float)1e-5; v /= L.
template <class R, class E> inline void normalize2_4f2f40_t(E& e, u32 v) {
    const float y = e.rf(v + 4), x = e.rf(v);
    const float s = (float)((R)x * (R)x + (R)y * (R)y);
    const float L = ((double)s > 1e-10) ? crt_sqrt(s) : (float)1e-05;
    e.wf(v, (float)((R)x / (R)L));
    e.wf(v + 4, (float)((R)y / (R)L));
}

// ------------------------------------------------------------------ 0x9B5C80 BSP_BotStateLevelBombAim_Tick (fn 185)
// thiscall(st, dt khong dung; ret 4). P = [st+4] (task), PL = [P+4] (may bay), cmd = [P+18h].
// Ngam: lech huong d = Sub(P.C0, PL.vt50), khoang cach/huong ngang toi diem tha (P.D0, P.D8) - P.vt0; ratio = dist / [cls+268h].
// Co [st+18h] (vong lai), [st+19h] (bo qua chinh huong): ratio < 1.4 va |d| > interp(...) -> dat co theo [P+CEh], [[P+Ch]+3AEh].
// Chinh huong (khi [19h] == 0) co tranh va cham gan 0x7F0280; cao do 0x9FBA50 (dist >= 240) / [cmd+2BCh] = 0; toc do [cmd+2B4h];
// [P+CCh] = dist < 650; [P+C8h] = 1 (vong lai) / 3 (dist >= 0.5 * [P+B4h]).
template <class R, class E> inline void lb_aim_tick_t(E& e, u32 st) {
    const u32 mk = e.local_mark();
    const u32 L = e.local(0x60);
    const u32 pos = L, o1 = L + 0x10, o2 = L + 0x20, va = L + 0x30, vb = L + 0x40;
    const u32 P = e.r32(st + 4);
    const float l58 = e.rf(P + 0xC0);
    const u32 PL = e.r32(P + 4);
    const float h = call_f(e, vfn(e, PL, 0x50), PL, {});
    const float d5c = sub_wrapped_438b10(l58, h);
    const u32 P1 = e.r32(st + 4);
    const float l48 = e.rf(P1 + 0xD0), l44 = e.rf(P1 + 0xD8);
    const u32 v = call_i(e, vfn(e, P1, 0), P1, {pos});
    const float dx = e.rf(v) - l48, dz = e.rf(v + 8) - l44;
    const float hdg = compass_heading_7b4e90(V3{dx, 0.0f, dz});
    const float dist = len2_cutoff_414c60<R>(dx, dz);
    const float brg = sub_wrapped_438b10(hdg, h);
    const u32 P2 = e.r32(st + 4);
    const float ratio = (float)((R)dist / (R)e.rf(e.r32(P2 + 8) + 0x268));
    float k48 = 0.0f, k50 = 0.0f;
    if (1.39999998f > ratio) {
        const float ab = fabs_bits(d5c);
        const float lim = interp_r<R>(0.100000001f, 0.52359879f, 2.0f, 2.61799407f, ratio);
        if (ab > lim && e.r8(P2 + 0xCE) != 0) {
            if (e.r8(e.r32(P2 + 0xC) + 0x3AE) != 0) {
                e.w8(st + 0x19, 0);
                if (absc(d5c) > 1.5f) e.w8(st + 0x18, 1);
            } else {
                e.w8(st + 0x19, 1);
            }
        }
    }
    if (e.r8(st + 0x19) == 0) {
        const float r = interp_r<R>(0.100000001f, 120.0f, 0.600000024f, 300.0f, ratio);
        v3_store(e, va, V3{r, 400.0f, 400.0f});
        v3_store(e, vb, V3{(float)((R)r * 0.5), 0.0f, 0.0f});
        call_v(e, B5_NEARFIELD_PROBE, e.r32(P2 + 0xC), {e.r32(P2 + 4), va, o1, o2, vb, 1u});
        float l5c = 0.0f;
        if ((double)fabs_bits(e.rf(o1)) > 0.05000000074505806) {
            l5c = (float)((R)(-e.rf(o1)) * (R)e.rf(o2 + 4) * (R)e.rf(o2 + 8));
            const float t = (float)((R)(-e.rf(o1 + 8)) * 3.0);
            k48 = (-1.0f > t) ? -1.0f : ((t > 1.0f) ? 1.0f : t);
            if (l5c > 0.5f) {
                const float a = (float)((R)l5c - 0.5);
                l5c = (float)((R)a + (R)a);
            } else if (-0.5f > l5c) {
                const float a = (float)((R)l5c + 0.5);
                l5c = (float)((R)a + (R)a);
            } else {
                l5c = 0.0f;
            }
            const float r2 = interp_r<R>(150.0f, 0.150000006f, 350.0f, 1.0f, dist);
            const float t40 = (float)((R)l5c * 0.2617993950843811);
            l5c = (float)((R)r2 * (R)t40);
        }
        const float t = (float)((R)e.rf(o1 + 4) * 600.0);
        k50 = (-80.0f > t) ? -80.0f : ((t > 80.0f) ? 80.0f : t);
        const float a58 = add_wrapped_438aa0_w(l58, l5c);
        const float s5c = sub_wrapped_438b10(a58, h);
        const float r3 = interp_r<R>(0.300000012f, 0.0872664675f, 1.5f, 1.39626348f, ratio);
        const float nr3 = -r3;
        float cl;
        if (nr3 > s5c) cl = nr3;
        else cl = (s5c > r3) ? r3 : s5c;
        const float hd = add_wrapped_438aa0_w(h, cl);
        const u32 cmd = e.r32(e.r32(st + 4) + 0x18);
        e.wf(cmd + 0x2C0, hd);
        e.w32(cmd + 0x2CC, 2);
        const float r4 = interp_r<R>(0.100000001f, 0.200000003f, 0.800000012f, 1.20000005f, ratio);
        e.wf(e.r32(e.r32(st + 4) + 0x18) + 0x2C8, r4);
    }
    // 0x9B61B4
    const u32 P3 = e.r32(st + 4);
    const u32 pl = e.r32(P3 + 4);
    pose_refresh(e, pl);
    const u32 P4 = e.r32(st + 4);
    const u32 v2 = call_i(e, vfn(e, P4, 0), P4, {pos});
    const float l40 = (float)((R)e.rf(v2 + 4) + (R)e.rf(P4 + 0xB0));
    const float py = e.rf(pl + 0x100);
    const float l4c = (float)((R)py - ((R)l40 + (R)k50));
    const float ad = absc(l4c);
    if (240.0 > (double)dist) {
        const u32 cmd = e.r32(e.r32(st + 4) + 0x18);
        e.wf(cmd + 0x2BC, 0.0f);
        e.w32(cmd + 0x2D0, 2);
    } else {
        const u32 P5 = e.r32(st + 4);
        const u32 v3 = call_i(e, vfn(e, P5, 0), P5, {pos});
        const float a4c = (float)((R)e.rf(v3 + 4) + (R)e.rf(P5 + 0xB0));
        const float q = (float)((R)ad / ((R)dist - 299.0));
        const float r5 = interp_r<R>(0.0500000007f, 0.100000001f, 0.349999994f, 1.0f, q);
        const float alt = (float)((R)a4c + (R)k50);
        call_v(e, B5_PILOT_CMD_CRUISE_ALT, st + 4, {bitsf(alt), bitsf(200.0f), bitsf(dist), bitsf(r5)});
    }
    // 0x9B62E8
    const u32 P6 = e.r32(st + 4);
    const float ac = e.rf(P6 + 0xAC);
    const R sp = (R)call_d(e, B5_LEVEL_FLIGHT_SPEED, e.r32(P6 + 8), {});
    const float l40b = (float)((R)ac - sp);
    const float r6 = interp_r<R>(0.0f, 0.400000006f, 0.300000012f, 1.0f, ratio);
    const float m = (float)((R)r6 * (R)l40b);
    const u32 P7 = e.r32(st + 4);
    const u32 cmd = e.r32(P7 + 0x18);
    const float spd = (float)((R)m * (R)k48 + (R)e.rf(P7 + 0xAC));
    e.w8(cmd + 0x2B0, 0);
    e.w32(cmd + 0x2D8, 1);
    e.wf(cmd + 0x2B4, spd);
    e.w8(e.r32(st + 4) + 0xCC, (650.0f > dist) ? 1 : 0);
    if (e.r8(st + 0x18) == 0 && !(300.0f > dist)) {
        e.w8(st + 0x18, 0);
        if (absc(brg) > 2.09439516f && 1.0f > ratio && e.r8(e.r32(e.r32(st + 4) + 0xC) + 0x3AE) == 0)
            e.w8(st + 0x19, 1);
    } else {
        if (absc(brg) > 1.48352981f) e.w8(st + 0x18, 1);
    }
    e.local_release(mk);
    const u32 P8 = e.r32(st + 4);
    if (e.r8(st + 0x18) == 0 && !((R)e.rf(P8 + 0xB4) * 0.5 > (R)dist)) {
        e.w32(P8 + 0xC8, 3);
        return;
    }
    e.w32(e.r32(st + 4) + 0xC8, 1);
}
template <class E> inline void lb_aim_tick_9b5c80(E& e, u32 st, float) {
    if (pc_mode() == PC53) lb_aim_tick_t<double>(e, st);
    else lb_aim_tick_t<float>(e, st);
}

// ------------------------------------------------------------------ 0x9B7C90 BSP_BotApproachLevelBomb_Update (fn 186)
// thiscall(o, dt; ret 4). 0x9FADA0(o+30h, dt); [CCh] = 0; [B0h] = [[Ch]+398h]; [CEh] = co bom/du (pl [C25h], [C20h] > 0,
// 0x7B9320, 0x7B9500). [48h] == 0 -> [CDh] = 0. Diem tha [D0h..D8h]: du -> 0x7BCCF0 + v*[A8h]; bom -> pl.pos + v*([A8h]+[A4h]),
// [A4h] = 0x7BCC80(-dy) + 0.15; [D4h] = y diem dich; [BCh] = dist ngang, [C0h] = huong; [CDh] = trong tam ([B8h], x1.1 tre);
// du: [74h] = clamp([A8h]+[A4h]+[C4h]-2, 0, 30); bom: [CDh] &= dist(leader [[Ch]+3D0h]) < [B8h].
template <class R, class E> inline void lb_approach_update_t(E& e, u32 o, float dt) {
    call_v(e, B5_TREF_UPDATE, o + 0x30, {bitsf(dt)});
    const u32 wc = e.r32(o + 4);
    e.w8(o + 0xCC, 0);
    fcopy(e, o + 0xB0, e.r32(o + 0xC) + 0x398);
    u8 has = 1;
    if (e.r8(wc + 0xC25) == 0 && (i32)e.r32(wc + 0xC20) <= 0 && (call_i(e, B5_WC_HAS_GENERAL_BOMB, wc, {0u}) & 0xFF) == 0 &&
        (call_i(e, B5_WC_HAS_PARA, e.r32(o + 4), {0u}) & 0xFF) == 0)
        has = 0;
    e.w8(o + 0xCE, has);
    if (e.r32(o + 0x48) == 0) {
        e.w8(o + 0xCD, 0);
        return;
    }
    const u32 mk = e.local_mark();
    const u32 L = e.local(0x30);
    const u32 b18 = L, b24 = L + 0x10, bc = L + 0x20;
    const u32 pl = e.r32(o + 4);
    pose_refresh(e, pl);
    const u32 v = call_i(e, vfn(e, o, 0), o, {b18});
    const float dx = e.rf(v) - e.rf(pl + 0xFC);
    const float dy = e.rf(v + 4) - e.rf(pl + 0x100);
    const float dz = e.rf(v + 8) - e.rf(pl + 0x104);
    const R ft = (R)call_d(e, B5_DROP_FALL_TIME, e.r32(o + 4), {bitsf(-dy)});
    e.wf(o + 0xA4, (float)(ft + (R)0.15000000596046448));
    if ((call_i(e, B5_WC_HAS_PARA, e.r32(o + 4), {0u}) & 0xFF) != 0) {
        const u32 rp = call_i(e, B5_RELEASE_POINT, e.r32(o + 4), {b18});
        fcopy(e, o + 0xD0, rp);
        fcopy(e, o + 0xD4, rp + 4);
        fcopy(e, o + 0xD8, rp + 8);
        const u32 p2 = e.r32(o + 4);
        const u32 vv = call_i(e, vfn(e, p2, 0x34), p2, {b24});
        const float a8 = fbits(x87_fcopy(e.r32(o + 0xA8)));
        const float sx = (float)((R)e.rf(vv) * (R)a8);
        const float sy = (float)((R)e.rf(vv + 4) * (R)a8);
        const float sz = (float)((R)a8 * (R)e.rf(vv + 8));
        e.wf(o + 0xD0, e.rf(o + 0xD0) + sx);
        e.wf(o + 0xD4, e.rf(o + 0xD4) + sy);
        e.wf(o + 0xD8, sz + e.rf(o + 0xD8));
        pose_refresh(e, e.r32(o + 4));
    } else {
        const u32 p2 = e.r32(o + 4);
        const u32 vv = call_i(e, vfn(e, p2, 0x34), p2, {b24});
        const float t = (float)((R)e.rf(o + 0xA8) + (R)e.rf(o + 0xA4));
        const float sx = (float)((R)e.rf(vv) * (R)t);
        const float sy = (float)((R)e.rf(vv + 4) * (R)t);
        const float sz = (float)((R)t * (R)e.rf(vv + 8));
        const u32 p3 = e.r32(o + 4);
        pose_refresh(e, p3);
        const float x = e.rf(p3 + 0xFC) + sx, y = e.rf(p3 + 0x100) + sy, z = e.rf(p3 + 0x104) + sz;
        e.wf(o + 0xD0, x);
        e.wf(o + 0xD4, y);
        e.wf(o + 0xD8, z);
    }
    const u32 v2 = call_i(e, vfn(e, o, 0), o, {b18});
    fcopy(e, o + 0xD4, v2 + 4);
    const float dist = len2_cutoff_414c60<R>(dx, dz);
    e.wf(o + 0xBC, dist);
    e.wf(o + 0xC0, compass_heading_7b4e90(V3{dx, 0.0f, dz}));
    u8 f;
    if (e.r8(o + 0xCD) != 0) {
        const u32 c = e.r32(o + 0xC);
        if (e.r8(c + 0x369) != 0 && e.r8(B5_G_E17BF2) != 0) f = 1;
        else f = ((R)e.rf(o + 0xB8) * (R)1.1000000238418579 > (R)dist) ? 1 : 0;
    } else {
        f = (e.rf(o + 0xB8) > dist) ? 1 : 0;
    }
    e.w8(o + 0xCD, f);
    if (e.r8(o + 0xCE) != 0) {
        const float x = (float)((((R)e.rf(o + 0xA8) + (R)e.rf(o + 0xA4)) + (R)e.rf(o + 0xC4)) - (R)2.0);
        const float c = (0.0f > x) ? 0.0f : x;
        if (0.0f > c) e.wf(o + 0x74, 0.0f);
        else e.wf(o + 0x74, ((double)c > 30.0) ? 30.0f : c);
        e.local_release(mk);
        return;
    }
    const u32 c = e.r32(o + 0xC);
    if (e.r8(c + 0x369) != 0 && e.r8(B5_G_E17BF2) != 0) {
        e.local_release(mk);
        return;
    }
    const u32 ld = e.r32(c + 0x3D0);
    if (ld == e.r32(o + 4)) {
        e.w8(o + 0xCD, e.r8(o + 0xCD) & 1);
        e.local_release(mk);
        return;
    }
    pose_refresh(e, ld);
    const float lx = e.rf(ld + 0xFC), lz = e.rf(ld + 0x104);
    const u32 v3 = call_i(e, vfn(e, o, 0), o, {bc});
    const float qx = e.rf(v3), qz = e.rf(v3 + 8);
    const float len = len2_cutoff_414c60<R>(qx - lx, qz - lz);
    const u8 al = (e.rf(o + 0xB8) > len) ? 1 : 0;
    e.w8(o + 0xCD, e.r8(o + 0xCD) & al);
    e.local_release(mk);
}
template <class E> inline void lb_approach_update_9b7c90(E& e, u32 o, float dt) {
    if (pc_mode() == PC53) lb_approach_update_t<double>(e, o, dt);
    else lb_approach_update_t<float>(e, o, dt);
}

// ------------------------------------------------------------------ doi hinh (chung cho 0x9B6D20 / 0x9B4D00)
// Vector tam {data = new(80h), n = 0, cap = 20h} (tang cap*2+2): cac phi doi cung phe ([+54h]) khac doi minh, con bom
// (0x7ED790), co lenh dich (vt[114h] -> 0x71EB60 co [0]|[1]) va dich (0x6F7DD0) cach P < 300 m ngang.
// [st+outoff] = 0. Co phan tu: myD = khoang cach P -> doi minh; voi moi phi doi (pose inline 0x414DB0): sau (B, di > myD+15
// hoac trong +-15 va word [174h] lon hon) -> B = max(10, di - myD) neu B < 0 hoac B > di - myD; truoc -> A tuong tu.
struct FormScan {
    u32 data, n;
    float A, B;
};
template <class R, class E> inline FormScan lb_formation_scan_t(E& e, u32 st, u32 outoff, u32 ppos, u32 tgt) {
    FormScan fs{0, 0, -1.0f, -1.0f};
    u32 cap = 0x20;
    fs.data = call_i(e, B5_OPERATOR_NEW, 0, {0x80u});
    const u32 P = e.r32(st + 4);
    call_i(e, vfn(e, P, 0), P, {ppos});
    for (u32 nd = e.r32(e.r32(e.r32(B5_G_GAME) + 0x19CC) + 0x13C); nd != 0; nd = e.r32(nd + 4)) {
        const u32 u = e.r32(nd + 8);
        if (u == e.r32(e.r32(st + 4) + 0xC)) continue;
        if (e.r32(u + 0x54) != e.r32(e.r32(e.r32(st + 4) + 0xC) + 0x54)) continue;
        if ((call_i(e, B5_SQUAD_ANY_CAN_DROP, u, {0u}) & 0xFF) == 0) continue;
        if (call_i(e, vfn(e, u, 0x114), u, {}) == 0) continue;
        const u32 c1 = call_i(e, vfn(e, u, 0x114), u, {});
        const u32 d1 = call_i(e, B5_ACTIVE_TARGET_DESC, c1, {});
        if (e.r8(d1 + 1) == 0 && e.r8(d1) == 0) continue;
        const u32 c2 = call_i(e, vfn(e, u, 0x114), u, {});
        const u32 d2 = call_i(e, B5_ACTIVE_TARGET_DESC, c2, {});
        call_v(e, B5_TDESC_RESOLVE_POS, d2, {tgt});
        const float tx = e.rf(tgt) - e.rf(ppos);
        const float tz = e.rf(tgt + 8) - e.rf(ppos + 8);
        const float s = (float)(((R)tx * (R)tx + (R)0.0) + (R)tz * (R)tz);
        if (!(90000.0f > s)) continue;
        if (fs.n == cap) {
            const u32 nc = cap + cap + 2;
            if (nc > cap) {
                cap = nc;
                const uint64_t bytes = (uint64_t)nc * 4u;
                const u32 nb = call_i(e, B5_OPERATOR_NEW, 0, {bytes > 0xFFFFFFFFull ? 0xFFFFFFFFu : (u32)bytes});
                if (fs.data != 0) {
                    for (u32 i = 0; i < fs.n; ++i) e.w32(nb + 4 * i, e.r32(fs.data + 4 * i));
                    call_v(e, B5_FREE, 0, {fs.data});
                }
                fs.data = nb;
            }
        }
        e.w32(fs.data + 4 * fs.n, u);
        fs.n += 1;
    }
    e.wf(st + outoff, 0.0f);
    if (fs.n == 0) return fs;
    const u32 S = e.r32(e.r32(st + 4) + 0xC);
    pose_refresh(e, S);
    const float myD = len2_cutoff_414c60<R>(e.rf(ppos) - e.rf(S + 0xFC), e.rf(ppos + 8) - e.rf(S + 0x104));
    const double up = (double)(R)((R)myD + (R)15.0);
    for (u32 i = 0; i < fs.n; ++i) {
        const u32 u = e.r32(fs.data + 4 * i);
        if (e.r8(u + 0xC8) == 0) pose_refresh_inline_t<R>(e, u);
        const float di = len2_cutoff_414c60<R>(e.rf(ppos) - e.rf(u + 0xFC), e.rf(ppos + 8) - e.rf(u + 0x104));
        bool behind;
        if ((double)di > up) behind = true;
        else if ((R)di > (R)myD - (R)15.0)
            behind = e.r16(u + 0x174) > e.r16(e.r32(e.r32(st + 4) + 0xC) + 0x174);
        else behind = false;
        if (behind) {
            const R diff = (R)di - (R)myD;
            if (0.0f > fs.B || (R)fs.B > diff) {
                const float v = (float)diff;
                fs.B = (10.0 > (double)v) ? 10.0f : v;
            }
        } else {
            const R diff = (R)myD - (R)di;
            if (0.0f > fs.A || (R)fs.A > diff) {
                const float v = (float)diff;
                fs.A = (10.0 > (double)v) ? 10.0f : v;
            }
        }
    }
    return fs;
}
// [out] = interp(180,1,400,0,A); B > 0 -> - interp(0.1,0.5,0.5,0,B/A); kep 0..1 (chi khi A > 0).
template <class R, class E> inline void lb_formation_spacing_t(E& e, u32 out, float A, float B) {
    const float r = interp_r<R>(180.0f, 1.0f, 400.0f, 0.0f, A);
    e.wf(out, r);
    if (B > 0.0f) {
        const float q = (float)((R)B / (R)A);
        const float r2 = interp_r<R>(0.100000001f, 0.5f, 0.5f, 0.0f, q);
        e.wf(out, (float)((R)r - (R)r2));
    }
    float x = e.rf(out);
    if (0.0f > x) x = 0.0f;
    else if (x > 1.0f) x = 1.0f;
    e.wf(out, x);
}
// toc do muc tieu [cmd+2B4h] = interp(0, [cls+188h]*1.05, 1.05, 0x7C47F0(cls), x).
template <class R, class E> inline void lb_set_speed_t(E& e, u32 st, float x) {
    const u32 cls = e.r32(e.r32(st + 4) + 8);
    const float s = call_f(e, B5_LEVEL_FLIGHT_SPEED, cls, {});
    const float c = (float)((R)e.rf(cls + 0x188) * (R)1.0499999523162842);
    const float sp = interp_r<R>(0.0f, c, 1.04999995f, s, x);
    const u32 cmd = e.r32(e.r32(st + 4) + 0x18);
    e.wf(cmd + 0x2B4, sp);
    e.w8(cmd + 0x2B0, 0);
    e.w32(cmd + 0x2D8, 1);
}

// ------------------------------------------------------------------ 0x9B6D20 BSP_BotStateLevelBombMoveTo_Tick (fn 187)
// thiscall(st, dt; ret 4). SEH: nTryBlocks = 0 (chi unwind vector). 0x9C18C0(st, dt); f = interp([cls+188h]*1.05, 0, speed,
// 1.05, PL.vt38). Dong ho [48h] (nap [44h]): het -> doi hinh -> [40h] (dung cach), [3Ch] (he so). |[3Ch] - f| > [40h] -> toc do.
template <class R, class E> inline void lb_moveto_tick_t(E& e, u32 st, float dt) {
    call_v(e, B5_MOVETO_BASE_TICK, st, {bitsf(dt)});
    const u32 PL = e.r32(e.r32(st + 4) + 4);
    const float v38 = call_f(e, vfn(e, PL, 0x38), PL, {});
    const u32 cls = e.r32(e.r32(st + 4) + 8);
    const float s = call_f(e, B5_LEVEL_FLIGHT_SPEED, cls, {});
    const float c = (float)((R)e.rf(cls + 0x188) * (R)1.0499999523162842);
    const float f94 = interp_r<R>(c, 0.0f, s, 1.04999995f, v38);
    const float t48 = e.rf(st + 0x48);
    if (dt < t48 || dt != dt || t48 != t48) {
        e.wf(st + 0x48, (float)((R)t48 - (R)dt));
    } else {
        e.wf(st + 0x48, (float)((R)t48 + ((R)e.rf(st + 0x44) - (R)dt)));
        const u32 mk = e.local_mark();
        const u32 ppos = e.local(16), tgt = e.local(16);
        const FormScan fs = lb_formation_scan_t<R>(e, st, 0x3C, ppos, tgt);
        if (fs.n != 0) {
            if (fs.A > 0.0f) e.wf(st + 0x40, interp_r<R>(250.0f, 0.0f, 500.0f, 1.20000005f, fs.A));
            if (fs.B > 0.0f) {
                const float r = interp_r<R>(250.0f, 0.0f, 500.0f, 1.20000005f, fs.B);
                const float t = e.rf(st + 0x40);
                e.wf(st + 0x40, (r > t) ? t : r);
            }
            if (fs.A > 0.0f) lb_formation_spacing_t<R>(e, st + 0x3C, fs.A, fs.B);
        }
        if (fs.data != 0) call_v(e, B5_FREE, 0, {fs.data});
        e.local_release(mk);
    }
    const float v3c = e.rf(st + 0x3C);
    const float w = fabs_bits((float)((R)v3c - (R)f94));
    if (w > e.rf(st + 0x40)) lb_set_speed_t<R>(e, st, v3c);
}
template <class E> inline void lb_moveto_tick_9b6d20(E& e, u32 st, float dt) {
    if (pc_mode() == PC53) lb_moveto_tick_t<double>(e, st, dt);
    else lb_moveto_tick_t<float>(e, st, dt);
}

// ------------------------------------------------------------------ 0x9B4D00 BSP_BotStateLevelBombAttackRun_Tick (fn 189)
// thiscall(st, dt; ret 4). SEH: nTryBlocks = 0. Dong ho [1Ch] (nap [18h]): het -> tranh va cham gan -> [20h] = k * 30 do,
// doi hinh -> [24h]. Huong = AddWrapped([P+C0h], [20h]); cao do 0x9FBA50(y + [P+B0h], [P+B4h], [P+BCh], interp(max(50,
// 1400 - PL.y) / min([P+BCh], 2000))); toc do theo [24h].
template <class R, class E> inline void lb_attackrun_tick_t(E& e, u32 st, float dt) {
    const float t1c = e.rf(st + 0x1C);
    const float c0 = e.rf(e.r32(st + 4) + 0xC0);
    if (dt < t1c || dt != dt || t1c != t1c) {
        e.wf(st + 0x1C, (float)((R)t1c - (R)dt));
    } else {
        e.wf(st + 0x1C, (float)((R)t1c + ((R)e.rf(st + 0x18) - (R)dt)));
        const u32 mk = e.local_mark();
        const u32 L = e.local(0x70);
        const u32 rr = L, o1 = L + 0x10, o2 = L + 0x20, zr = L + 0x30, ppos = L + 0x40, tgt = L + 0x50;
        const u32 P = e.r32(st + 4);
        v3_store(e, rr, V3{100.0f, 60.0f, 120.0f});
        v3_store(e, zr, V3{0.0f, 0.0f, 0.0f});
        call_v(e, B5_NEARFIELD_PROBE, e.r32(P + 0xC), {e.r32(P + 4), rr, o1, o2, zr, 1u});
        const float k = (float)((R)(-e.rf(o1)) * (R)e.rf(o2 + 4) * (R)e.rf(o2 + 8));
        e.wf(st + 0x20, (float)((R)k * (R)0.52359879016876221));
        const FormScan fs = lb_formation_scan_t<R>(e, st, 0x24, ppos, tgt);
        if (fs.n != 0 && fs.A > 0.0f) lb_formation_spacing_t<R>(e, st + 0x24, fs.A, fs.B);
        if (fs.data != 0) call_v(e, B5_FREE, 0, {fs.data});
        e.local_release(mk);
    }
    const float hd = add_wrapped_438aa0_w(c0, e.rf(st + 0x20));
    const u32 cmd = e.r32(e.r32(st + 4) + 0x18);
    e.wf(cmd + 0x2C0, hd);
    e.w32(cmd + 0x2CC, 2);
    const u32 P2 = e.r32(st + 4);
    const float bc = e.rf(P2 + 0xBC);
    const float mbc = (2000.0 > (double)bc) ? bc : 2000.0f;
    const u32 pl = e.r32(P2 + 4);
    if (e.r8(pl + 0xC8) == 0) pose_refresh_inline_t<R>(e, pl);
    float alt = (float)((R)1400.0 - (R)e.rf(pl + 0x100));
    if (50.0 > (double)alt) alt = 50.0f;
    const u32 mk2 = e.local_mark();
    const u32 buf = e.local(16);
    const u32 P3 = e.r32(st + 4);
    const float b4 = e.rf(P3 + 0xB4);
    const u32 v = call_i(e, vfn(e, P3, 0), P3, {buf});
    const float a = (float)((R)e.rf(v + 4) + (R)e.rf(P3 + 0xB0));
    const float q = (float)((R)alt / (R)mbc);
    const float r = interp_r<R>(0.100000001f, 0.400000006f, 0.349999994f, 1.0f, q);
    call_v(e, B5_PILOT_CMD_CRUISE_ALT, st + 4, {bitsf(a), bitsf(b4), bitsf(bc), bitsf(r)});
    e.local_release(mk2);
    lb_set_speed_t<R>(e, st, e.rf(st + 0x24));
}
template <class E> inline void lb_attackrun_tick_9b4d00(E& e, u32 st, float dt) {
    if (pc_mode() == PC53) lb_attackrun_tick_t<double>(e, st, dt);
    else lb_attackrun_tick_t<float>(e, st, dt);
}

// ------------------------------------------------------------------ 0x9B5760 BSP_BotStateLevelBombGoAway_Tick (fn 190)
// thiscall(st, dt khong dung; ret 4). Nhu 0x9C47D0 (fn 172): huong 0x9FD570 (toc goc 0.6), tranh {100,200,120}, lech kep
// +-10 do (0 khi [P+BCh] < 300), bu k * 8 do; [cmd+278h..2D8h] co dinh; 0x9FB800(st+4, y + [P+B0h], 1);
// [cmd+2C0h] = huong, [cmd+2CCh] = 2; [[P+1Ch]+40h] = tuning[674h]; 0x9FABE0([P+1Ch], huong, 0x99B630([P+18h])).
template <class R, class E> inline void lb_goaway_tick_t(E& e, u32 st) {
    const u32 mk = e.local_mark();
    const u32 L = e.local(0x60);
    const u32 pos = L, rr = L + 0x10, o1 = L + 0x20, o2 = L + 0x30, zr = L + 0x40, pos2 = L + 0x50;
    const u32 P = e.r32(st + 4);
    const u32 bcv = x87_fcopy(e.r32(P + 0xBC));
    const u32 PL = e.r32(P + 4);
    const u32 f18 = x87_fcopy(e.r32(st + 0x18));
    const u32 pv = call_i(e, vfn(e, P, 0), P, {pos});
    const float H = call_f(e, B5_BOT_FLY_TO_POINT, st, {pv, PL, f18, st + 0x1C, bcv, bitsf(0.600000024f)});
    const u32 P1 = e.r32(st + 4);
    v3_store(e, rr, V3{100.0f, 200.0f, 120.0f});
    v3_store(e, zr, V3{0.0f, 0.0f, 0.0f});
    call_v(e, B5_NEARFIELD_PROBE, e.r32(P1 + 0xC), {e.r32(P1 + 4), rr, o1, o2, zr, 1u});
    const float k = (float)((R)(-e.rf(o1)) * (R)e.rf(o2 + 4) * (R)e.rf(o2 + 8));
    const u32 pl = e.r32(e.r32(st + 4) + 4);
    const float h2 = call_f(e, vfn(e, pl, 0x50), pl, {});
    float d = sub_wrapped_438b10(H, h2);
    float x0;
    bool at8a1;
    if (300.0f > e.rf(e.r32(st + 4) + 0xBC)) {
        d = 0.0f;
        x0 = 0.0f;
        at8a1 = true;
    } else {
        if (-0.174532935f > d) x0 = -0.174532935f;
        else x0 = (d > 0.174532935f) ? 0.174532935f : d;
        d = x0;
        at8a1 = !(x0 < 0.0f || x0 != x0);
    }
    bool adj;
    if (at8a1 && 0.0f > k) adj = true;
    else if (0.0f < x0 || x0 != x0) adj = false;
    else adj = k > 0.0f;
    if (adj) d = (float)((R)k * (R)0.13962633907794952 + (R)d);
    const u32 pl2 = e.r32(e.r32(st + 4) + 4);
    const float h3 = call_f(e, vfn(e, pl2, 0x50), pl2, {});
    const float nh = add_wrapped_438aa0_w(h3, d);
    const u32 cmd = e.r32(e.r32(st + 4) + 0x18);
    e.wf(cmd + 0x278, 1.0f);
    e.w8(cmd + 0x27C, 1);
    e.wf(cmd + 0x2A8, 0.0f);
    e.w8(cmd + 0x2AC, 1);
    e.w32(cmd + 0x2D8, 0);
    const u32 P5 = e.r32(st + 4);
    const u32 v = call_i(e, vfn(e, P5, 0), P5, {pos2});
    const float alt = (float)((R)e.rf(v + 4) + (R)e.rf(P5 + 0xB0));
    call_v(e, B5_PILOT_CMD_PITCH_FROM_ALT, st + 4, {bitsf(alt), bitsf(1.0f)});
    const u32 cmd2 = e.r32(e.r32(st + 4) + 0x18);
    e.wf(cmd2 + 0x2C0, nh);
    e.w32(cmd2 + 0x2CC, 2);
    const u32 tun = call_i(e, B5_GAME_TUNING_GET, 0, {});
    fcopy(e, e.r32(e.r32(st + 4) + 0x1C) + 0x40, tun + 0x674);
    const u32 P6 = e.r32(st + 4);
    const u32 s18 = e.r32(P6 + 0x18), s1c = e.r32(P6 + 0x1C);
    const float pitch = call_f(e, B5_PILOT_CMD_GET_PITCH, s18, {});
    call_v(e, B5_BOT_SET_DIR, s1c, {bitsf(nh), bitsf(pitch)});
    e.local_release(mk);
}
template <class E> inline void lb_goaway_tick_9b5760(E& e, u32 st, float) {
    if (pc_mode() == PC53) lb_goaway_tick_t<double>(e, st);
    else lb_goaway_tick_t<float>(e, st);
}

// ------------------------------------------------------------------ 0x9B4690 BSP_BotApproachLevelBomb_ConstructFromStream (fn 188)
// thiscall(o, a1, ar; ret 8) -> eax = o. SEH: nTryBlocks = 0 (1 unwind). 0x9F9CE0(o, a1, tuning[458h]); vtable D200A8h;
// "targetLock" -> 0x9FB3E0(o+30h, ref); mac dinh [A4h] = 16, [ACh] = [[8]+188h], [B0h] = 1200; doc 10 truong qua ar->vt[10h].
struct LbField {
    u32 type, off, name;
};
static constexpr LbField kLbFields[10] = {
    {2, 0xA8, ::game::exe::var::text::releaseTime}, {2, 0xB4, ::game::exe::var::text::startDist}, {2, 0xC4, ::game::exe::var::text::releaseError}, {2, 0xB8, ::game::exe::var::text::attackDist}, {2, 0xBC, ::game::exe::var::text::targetDist},
    {3, 0xCC, ::game::exe::var::text::bayDoorState}, {3, 0xCD, ::game::exe::var::text::insideAttackRange}, {2, 0xC0, ::game::exe::var::text::targetHdg}, {1, 0xC8, ::game::exe::var::text::currentAvoidFlag}, {5, 0xD0, ::game::exe::var::text::calcHitPos},
};
template <class E> inline u32 lb_approach_ctor_stream_9b4690(E& e, u32 o, u32 a1, u32 ar) {
    const u32 tun = call_i(e, B5_GAME_TUNING_GET, 0, {});
    call_v(e, B5_SPEEDREF_CTOR, o, {a1, x87_fcopy(e.r32(tun + 0x458))});
    e.w32(o, ::game::exe::var::rdata::rdata_D200A8);
    e.w32(o + 0x2C, 0);
    const u32 mk = e.local_mark();
    const u32 ref = e.local(16);
    call_v(e, B5_ARCHIVE_READER_OPEN, ar, {ref, 0u, ::game::exe::var::text::targetLock_D1FB5C});
    call_v(e, B5_TREF_CTOR_STREAM, o + 0x30, {e.r32(ref), e.r32(ref + 4), e.r32(ref + 8)});
    e.local_release(mk);
    const u32 c8 = e.r32(o + 8);
    e.wf(o + 0xA4, 16.0f);
    fcopy(e, o + 0xAC, c8 + 0x188);
    e.wf(o + 0xB0, 1200.0f);
    for (const LbField& f : kLbFields) call_v(e, vfn(e, ar, 0x10), ar, {0u, f.name, f.type, o + f.off});
    return o;
}

// ------------------------------------------------------------------ 0x9B84E0 BSP_BotApproachLevelBomb_Save (fn 191)
// thiscall(o, w; ret 4). "targetLock" -> 0x9FACC0(o+30h, ref); ghi 10 truong qua w->vt[0Ch](0, ten, kieu, gia tri):
// kieu 2 = float (movss), 3 = byte (exe day dword, 3 byte tren la rac), 1 = dword, 5 = con tro o+D0h.
template <class E> inline void lb_approach_save_9b84e0(E& e, u32 o, u32 w) {
    const u32 mk = e.local_mark();
    const u32 ref = e.local(16);
    call_v(e, B5_ARCHIVE_WRITER_OPEN, w, {ref, 0u, ::game::exe::var::text::targetLock_D1FB5C});
    call_v(e, B5_TREF_SAVE, o + 0x30, {e.r32(ref), e.r32(ref + 4), e.r32(ref + 8)});
    e.local_release(mk);
    for (const LbField& f : kLbFields) {
        u32 v;
        if (f.type == 3) v = e.r8(o + f.off);
        else if (f.type == 5) v = o + f.off;
        else v = e.r32(o + f.off);
        call_v(e, vfn(e, w, 0xC), w, {0u, f.name, f.type, v});
    }
}

// ------------------------------------------------------------------ 0x9FE270 BSP_Ai_BulletTypeAccuracyForTarget (fn 192)
// fastcall(ecx = lop ban, edx = trang thai dich, a1 = lop dich; ret 4) -> st0. Loai dan [edx+8] -> bang trong
// 0xA371A0 (AiActiveModeTuning) +110h..18Ch theo lop dich: vt[18h](0Fh) / vt[18h](6) + 0x827F70 (tau ngu loi/do bo nho) / khac.
// Loai 18: lop ban vt[18h](0Fh) + [edx+E0h] <= 0 + co [edx+E4h] / [F874FDh] -> +160h hoac +170h. Ngoai bang -> 0.
template <class E> inline float ai_bullet_accuracy_9fe270(E& e, u32 shooter, u32 ts, u32 a1) {
    const u32 bt = e.r32(ts + 8);
    const u32 kind = call_i(e, vfn(e, a1, 0x1C), a1, {});
    auto is = [&](u32 o, u32 k) { return (call_i(e, vfn(e, o, 0x18), o, {k}) & 0xFF) != 0; };
    auto tune = [&](u32 off) { return e.rf(call_i(e, B5_AI_ACTIVE_TUNING, 0, {}) + off); };
    auto torp = [&]() {   // 0x827F70 BSP_VehicleClass_IsTorpedoBoatOrSmallLandingShip (inline)
        if (is(a1, 0xE)) return true;
        if (is(a1, 0xC)) return e.r8(a1 + 0x808) == 0;
        return false;
    };
    auto tri = [&](u32 base) {
        if (is(a1, 0xF)) return tune(base);
        if (is(a1, 6)) return torp() ? tune(base + 4) : tune(base + 8);
        return tune(base + 0xC);
    };
    switch (bt) {
    case 2: case 3: return tri(0x110);
    case 5: case 6: case 7: return tri(0x120);
    case 9: return tri(0x130);
    case 10:
        if (is(a1, 8)) return tune(0x144);
        if (is(a1, 6) && !torp()) return tune(0x140);
        return 0.0f;
    case 11: return kind == 8 ? tune(0x148) : 0.0f;
    case 13: case 17: return tri(0x150);
    case 15: return kind == 0x1C ? tune(0x14C) : 0.0f;
    case 16: return tri(0x180);
    case 18: {
        if (!is(shooter, 0xF)) return tri(0x120);
        if (!(0.0f >= e.rf(ts + 0xE0))) return tri(0x170);   // 0x6E3260 FieldE0NotPositive
        const bool e4set = e.r8(ts + 0xE4) != 0 || e.r8(B5_G_F874FD) != 0;   // 0x7B80A0
        if (!(e4set && is(a1, 0xF))) {
            const bool e4clr = e.r8(ts + 0xE4) == 0 || e.r8(B5_G_F874FD) != 0;   // 0x7B80C0
            if (!e4clr) return 0.0f;
            if (is(a1, 0xF)) return 0.0f;
        }
        return tri(0x160);
    }
    default: return 0.0f;
    }
}

// ------------------------------------------------------------------ 0x99EC40 BSP_PilotBot_AvoidGunfire (fn 193)
// thiscall(pb). Duyet dan [F87278h] (n = [F8727Ch]) khong cung phe ([+9D4h] != [pb+2FCh]): may bay [pb+2F4h] trong khung dan
// (nghich dao [+110h], 0xB63D50 khi [10Ch] == 0) 1 < z < 800 -> xy (+ v dan, tru +-15) / z; |.|^2 < 0.0144 -> [26Ch] |= 4,
// cong vi tri tuong doi trong khung may bay vao (ax, az). Co 4: lam moi [3E8h]/[3ECh] (RNG kenh 1, he so phi doi);
// cam ne (vt5C 10h/16h, truong phi doi > 1 chiec) -> [pl+840h] = tuning[614h]; khong thi chen 3 dai ne (0x99B790).
template <class R, class E> inline void pilot_avoid_gunfire_t(E& e, u32 pb) {
    const u32 mk = e.local_mark();
    const u32 L = e.local(0x30);
    const u32 vb = L, vb2 = L + 0x10, acc = L + 0x20;
    auto inv_refresh = [&](u32 b) {
        if (e.r8(b + 0x10C) == 0) {
            call_v(e, B5_POSE_REFRESH, b, {});
            e.w8(b + 0x10C, 1);
            call_fc(e, B5_AFFINE_INVERSE, b + 0x110, b + 0xCC, {}, RET_VOID);
        }
    };
    e.wf(acc, 0.0f);
    e.wf(acc + 4, 0.0f);
    u32 it = e.r32(B5_G_SHOTS);
    if (it != it + e.r32(B5_G_SHOTS_N) * 4) {
        for (;;) {
            const u32 b = e.r32(it);
            if (e.r32(b + 0x9D4) != e.r32(pb + 0x2FC)) {
                inv_refresh(b);
                const u32 pl = e.r32(pb + 0x2F4);
                pose_refresh(e, pl);
                const V3 lp = transform_point_4142e0(e, v3_load(e, pl + 0xFC), b + 0x110);
                if (lp.z > 1.0f && 800.0 > (double)lp.z) {
                    inv_refresh(b);
                    const u32 pl2 = e.r32(pb + 0x2F4);
                    const u32 vv = call_i(e, vfn(e, pl2, 0x34), pl2, {vb});
                    const V3 d = transform_dir_42d0d0(e, v3_load(e, vv), b + 0x110, false);
                    float x = d.x + lp.x, y = d.y + lp.y;
                    if (x > 15.0f) x = (float)((R)x - (R)15.0);
                    else if (-15.0 > (double)x) x = (float)((R)x + (R)15.0);
                    else x = x - x;
                    if (y > 15.0f) y = (float)((R)y - (R)15.0);
                    else if (-15.0 > (double)y) y = (float)((R)y + (R)15.0);
                    else y = y - y;
                    x = (float)((R)x / (R)lp.z);
                    y = (float)((R)y / (R)lp.z);
                    const R s2 = (R)x * (R)x + (R)y * (R)y;
                    if (0.014399999752640724 > (double)s2) {
                        e.w32(pb + 0x26C, e.r32(pb + 0x26C) | 4);
                        pose_refresh(e, b);
                        const V3 w = transform_point_4142e0(e, V3{0.0f, 0.0f, lp.z}, b + 0xCC);
                        const u32 pl3 = e.r32(pb + 0x2F4);
                        const u32 vv2 = call_i(e, vfn(e, pl3, 0x34), pl3, {vb2});
                        const V3 rel{w.x - e.rf(vv2), w.y - e.rf(vv2 + 4), w.z - e.rf(vv2 + 8)};
                        const u32 pl4 = e.r32(pb + 0x2F4);
                        inv_refresh(pl4);
                        const V3 lr = transform_point_4142e0(e, rel, pl4 + 0x110);
                        e.wf(acc, lr.x + e.rf(acc));
                        e.wf(acc + 4, lr.y + e.rf(acc + 4));
                    }
                }
            }
            it += 4;
            if (it == e.r32(B5_G_SHOTS) + e.r32(B5_G_SHOTS_N) * 4) break;
        }
    }
    if ((e.r32(pb + 0x26C) & 4) == 0) {
        e.local_release(mk);
        return;
    }
    if (0.0f > e.rf(pb + 0x3E8)) {
        const u32 t1 = call_i(e, B5_GAME_TUNING_GET, 0, {});
        const u32 t2 = call_i(e, B5_GAME_TUNING_GET, 0, {});
        e.wf(pb + 0x3E8, call_f(e, B5_RANDOM_UNIFORM, 1, {x87_fcopy(e.r32(t2 + 0x604)), x87_fcopy(e.r32(t1 + 0x608))}));
        const u32 t3 = call_i(e, B5_GAME_TUNING_GET, 0, {});
        const u32 t4 = call_i(e, B5_GAME_TUNING_GET, 0, {});
        const R r2 = (R)call_d(e, B5_RANDOM_UNIFORM, 1, {x87_fcopy(e.r32(t4 + 0x60C)), x87_fcopy(e.r32(t3 + 0x610))});
        e.wf(pb + 0x3EC, (float)(-r2));
        const u32 pl = e.r32(pb + 0x2F4);
        if ((call_i(e, vfn(e, pl, 0x5C), pl, {0x13u}) & 0xFF) != 0) {
            float m = 1.0f;
            const u32 pl2 = e.r32(pb + 0x2F4);
            if (pl2 != 0) {
                const u32 sq = e.r32(pl2 + 0xDF4);
                if (sq != 0) m = (float)((R)1.0 - (R)((double)(i32)e.r32(sq + 0x34) * 0.30000001192092896));
            }
            if (0.40000000596046448 > (double)m) m = 0.400000006f;
            e.wf(pb + 0x3E8, (float)((R)e.rf(pb + 0x3E8) * (R)m));
            e.wf(pb + 0x3EC, (float)((R)e.rf(pb + 0x3EC) / (R)m));
        }
    }
    const u32 pl = e.r32(pb + 0x2F4);
    bool stop = (call_i(e, vfn(e, pl, 0x5C), pl, {0x10u}) & 0xFF) != 0;
    if (!stop) stop = (call_i(e, vfn(e, pl, 0x5C), pl, {0x16u}) & 0xFF) != 0;
    if (!stop && (call_i(e, B5_UNIT_IS_SQUAD_LEADER, e.r32(pb + 0x2F4), {}) & 0xFF) != 0) {
        const u32 sq = e.r32(e.r32(pb + 0x2F4) + 0x9D4);
        if (sq != 0 && (i32)e.r32(sq + 0x3CC) > 1) stop = true;
    }
    if (stop) {
        const u32 tun = call_i(e, B5_GAME_TUNING_GET, 0, {});
        fcopy(e, e.r32(pb + 0x2F4) + 0x840, tun + 0x614);
        e.local_release(mk);
        return;
    }
    normalize2_4f2f40_t<R>(e, acc);
    const float nx = (float)((R)e.rf(acc) * (R)0.80000001192092896);
    const float nz = (float)((R)0.80000001192092896 * (R)e.rf(acc + 4));
    float t = -nx;
    if (nx > 0.0f) {
        call_v(e, B5_AVOID_BANDS_INSERT, pb + 4, {bitsf(t), bitsf(0.800000012f)});
        t = (float)((R)t * (R)0.80000001192092896);
        call_v(e, B5_AVOID_BANDS_INSERT, pb + 0x194, {bitsf(t), bitsf(0.709999979f)});
    } else {
        call_v(e, B5_AVOID_BANDS_INSERT, pb + 4, {bitsf(-0.800000012f), bitsf(t)});
        t = (float)((R)t * (R)0.80000001192092896);
        call_v(e, B5_AVOID_BANDS_INSERT, pb + 0x194, {bitsf(-0.709999979f), bitsf(t)});
    }
    const float nzz = -0.0f - nz;
    if (nz > 0.0f) call_v(e, B5_AVOID_BANDS_INSERT, pb + 0xCC, {bitsf(nzz), bitsf(0.699999988f)});
    else call_v(e, B5_AVOID_BANDS_INSERT, pb + 0xCC, {bitsf(-0.699999988f), bitsf(nzz)});
    e.local_release(mk);
}
template <class E> inline void pilot_avoid_gunfire_99ec40(E& e, u32 pb) {
    if (pc_mode() == PC53) pilot_avoid_gunfire_t<double>(e, pb);
    else pilot_avoid_gunfire_t<float>(e, pb);
}

// ------------------------------------------------------------------ dieu phoi harness (nhom b, fn 185..193)
template <class E>
inline int weapon_call_more5(int fn, E& e, u32 self, const u32* a, int n, u32* eax, float* st0) {
    auto U = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(U(i)); };
    (void)F;
    switch (fn) {
    case 185: lb_aim_tick_9b5c80(e, self, F(0)); return 0;
    case 186: lb_approach_update_9b7c90(e, self, F(0)); return 0;
    case 187: lb_moveto_tick_9b6d20(e, self, F(0)); return 0;
    case 188: *eax = lb_approach_ctor_stream_9b4690(e, self, U(0), U(1)); return 0;
    case 189: lb_attackrun_tick_9b4d00(e, self, F(0)); return 0;
    case 190: lb_goaway_tick_9b5760(e, self, F(0)); return 0;
    case 191: lb_approach_save_9b84e0(e, self, U(0)); return 0;
    case 192: *st0 = ai_bullet_accuracy_9fe270(e, self, U(0), U(1)); return 0;   // U(0) = edx
    case 193: pilot_avoid_gunfire_99ec40(e, self); return 0;
    default: return 1;
    }
}

}}  // namespace weapon::w5b
