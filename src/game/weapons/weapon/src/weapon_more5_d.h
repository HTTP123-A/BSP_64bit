// weapon_more5_d.h - luot 5 nhom d (11/12): BotTaskTorpedo / BotApproachTorpedo / cac trang thai ngu loi (fn 199..203).
// Dich tu ma may exe (capstone, asm\<addr>_*.asm). Ham con chua port qua e.call. Chuoi x87 nhieu buoc giu trong
// thanh ghi -> template R (float = PC24, double = PC53), chon theo pc_mode(). Moi hang qword trong cac ham nay deu
// la gia tri float (vd 1.2000000476837158) -> (R)k chinh xac.
// CHUA THU TRONG GAME.
#pragma once
#include "weapon_more4.h"

namespace weapon { namespace w5d {

enum : u32 {
    X_GOAWAY_UPDATE_GEOMETRY = ::game::exe::fn::weapons::BSP_BotStateTorpedoGoAway_UpdateGeometry,    // thiscall(state)
    X_PILOT_PITCH_FROM_ALT = ::game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude,      // thiscall(&state+4, float alt, float k; ret 8)
    X_GAME_TUNING = ::game::exe::fn::settings::tuning,               // () -> eax
    X_BOT_SET_DIR_HP = ::game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch,            // thiscall(dir, float heading, float pitch; ret 8)
    X_PILOT_PITCH_TARGET = ::game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive,        // thiscall(ctrl) -> st0
    X_BOTTASK_CMD_HEADING = ::game::exe::fn::ai::BSP_BotTask_CommandedHeading,       // thiscall(ctrl) -> st0
    X_NEARFIELD_PROBE = ::game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe,           // thiscall(x, unit, prm*, float* o, V3* o, V3* z, 0; ret 18h)
    X_PILOT_CRUISE_ALT = ::game::exe::fn::planes::BSP_PilotBot_CommandCruiseAltitude,          // thiscall(&state+4, f, f, f, f; ret 10h)
    X_APPROACH_TIME_TO_TARGET = ::game::exe::fn::weapons::BSP_BotApproachTorpedo_TimeToTarget,   // thiscall(appr) -> st0
    X_APPROACH_UPDATE_RUNTIME = ::game::exe::fn::weapons::BSP_BotApproachTorpedo_UpdateRunTime,   // thiscall(appr)
    X_WORLD_GROUND_HEIGHT = ::game::exe::fn::planes::groundHeight,       // thiscall(world, V3* pos, float* out; ret 8)
    X_RELEASE_TIMER_TICK = ::game::exe::fn::app::BSP_ReleaseTimer_Tick,        // thiscall(timer, float dt; ret 4)
    X_TARGETREF_UPDATE = ::game::exe::fn::ai::BSP_BotApproachTargetRef_Update,          // thiscall(ref, float dt; ret 4)
    X_WC_HAS_TORPEDO = ::game::exe::fn::armedPlane::carriesTorpedo,            // thiscall(unit, 0; ret 4) -> al
    X_ZONE_SAMPLE = ::game::exe::fn::planes::groundForPilots,               // thiscall(layer, float x, float z; ret 8) -> st0
    X_LOS_CLEAR = ::game::exe::fn::planes::BSP_PlaneNeighbours_LineOfSightClear,                 // thiscall(nb, tgt, V3*; ret 8) -> al
    X_SEG_BLOCKED = ::game::exe::fn::planes::groundBetween,               // thiscall(world, V3* a, V3* b; ret 8) -> al
    X_APPROACH_RESET = ::game::exe::fn::weapons::BSP_BotApproachTorpedo_Reset,            // thiscall(appr, a, b; ret 8)
    X_STATE_REGISTRY_CTOR = ::game::exe::fn::other::BSP_BotStateRegistry_Construct,       // thiscall(reg)
    X_STATE_REGISTRY_ADD = ::game::exe::fn::other::BSP_BotStateRegistry_Add,        // thiscall(reg, const char*, state; ret 8)
    X_MOVETO_CTOR = ::game::exe::fn::other::BSP_BotStateMoveTo_Construct,               // thiscall(st, owner, a, f, f, f; ret 14h)
    X_FOLLOW_CTOR = ::game::exe::fn::other::BSP_BotStateFollow_Construct,               // thiscall(st, owner, float; ret 8)
    X_ATTACKRUN_CTOR = ::game::exe::fn::weapons::BSP_BotStateTorpedoAttackRun_Construct,            // thiscall(st, owner; ret 4)
    G_E17BF2 = ::game::exe::var::ai::squadronsStayValue,                    // byte
};

template <class E> inline float fcp(E& e, u32 a) { return fbits(x87_fcopy(e.r32(a))); }   // fld/fstp dword

// ctrl [own+18h]: 278h = 1.0, 27Ch = 1, 2A8h = 0, 2ACh = 1, 2D8h = 0
template <class E> inline void ctrl_reset_flags(E& e, u32 c) {
    e.wf(c + 0x278, 1.0f);
    e.w8(c + 0x27C, 1);
    e.wf(c + 0x2A8, 0.0f);
    e.w8(c + 0x2AC, 1);
    e.w32(c + 0x2D8, 0);
}

// ------------------------------------------------------------------ 0x9D0F10 BotStateTorpedoGoAway_Tick (fn 199)
// thiscall(state, float dt; ret 4). [s+4] = approach (own), own+4 = entity, own+18h = ctrl, own+1Ch = huong.
template <class R, class E> inline void torpedo_goaway_tick_t(E& e, u32 s, u32 dtb) {
    const float dt = fbits(dtb);
    const u32 sp = s + 4;
    u32 ent = e.r32(e.r32(sp) + 4);
    pose_refresh(e, ent);
    const bool bl = e.rf(ent + 0x100) > e.rf(s + 0x20);
    call_v(e, X_GOAWAY_UPDATE_GEOMETRY, s, {});
    const u32 own = e.r32(sp);
    if ((R)e.rf(s + 0x24) - (R)100.0 > (R)e.rf(own + 0x90)) e.wf(s + 0x28, e.rf(s + 0x28) - dt);
    const float v = dt + e.rf(s + 0x30);
    e.wf(s + 0x30, v);
    if (1.0f > e.rf(own + 0x134) && (R)v > (R)e.rf(s + 0x34) + (R)6.0) e.wf(s + 0x28, -1.0f);
    if (0.0f > e.rf(s + 0x28) && bl) {
        e.wf(s + 0x34, call_f(e, X_RANDOM_UNIFORM, 1u, {bitsf(3.0f), bitsf(6.0f)}));
        const u32 rr = e.r32(e.r32(sp) + 0x14);
        const float a34 = e.rf(s + 0x34);
        const double r2 = call_d(e, X_RANDOM_UNIFORM, 1u, {x87_fcopy(e.r32(rr + 0x10)), x87_fcopy(e.r32(rr + 0x14))});
        e.wf(s + 0x28, (float)((R)r2 + (R)a34));
        e.wf(s + 0x30, -(a34 * 0.5f));
    }
    if (e.rf(s + 0x34) > e.rf(s + 0x30)) {
        ctrl_reset_flags(e, e.r32(e.r32(sp) + 0x18));
        ent = e.r32(e.r32(sp) + 4);
        pose_refresh(e, ent);
        if (e.rf(ent + 0x100) > 20.0f) {
            call_v(e, X_PILOT_PITCH_FROM_ALT, sp, {x87_fcopy(e.r32(s + 0x1C)), bitsf(1.0f)});
            const float p = e.rf(s + 0x2C) * e.rf(s + 0x30);
            const float v2 = p + p;
            float x = v2;
            if (-1.20000005f > v2) x = -1.20000005f;
            else if (v2 > 1.20000005f) x = 1.20000005f;
            const u32 c = e.r32(e.r32(sp) + 0x18);
            e.wf(c + 0x2C4, x);
            e.w32(c + 0x2CC, 1);
        } else {
            call_v(e, X_PILOT_PITCH_FROM_ALT, sp, {bitsf(1000.0f), bitsf(1.0f)});
            const u32 c = e.r32(e.r32(sp) + 0x18);
            e.w32(c + 0x2C0, x87_fcopy(e.r32(s + 0x18)));
            e.w32(c + 0x2CC, 2);
        }
        const u32 tun = call_i(e, X_GAME_TUNING, 0, {});
        e.w32(e.r32(e.r32(sp) + 0x1C) + 0x40, x87_fcopy(e.r32(tun + 0x674)));
        const u32 o = e.r32(sp);
        const u32 pit = x87_fcopy(e.r32(e.r32(o + 8) + 0x1EC));
        call_v(e, X_BOT_SET_DIR_HP, e.r32(o + 0x1C), {x87_fcopy(e.r32(s + 0x18)), pit});
        return;
    }
    ctrl_reset_flags(e, e.r32(e.r32(sp) + 0x18));
    call_v(e, X_PILOT_PITCH_FROM_ALT, sp, {x87_fcopy(e.r32(s + 0x1C)), bitsf(1.0f)});
    if (bl) {
        const u32 c = e.r32(e.r32(sp) + 0x18);
        e.w32(c + 0x2C0, x87_fcopy(e.r32(s + 0x18)));
        e.w32(c + 0x2CC, 2);
        const u32 tun = call_i(e, X_GAME_TUNING, 0, {});
        e.w32(e.r32(e.r32(sp) + 0x1C) + 0x40, x87_fcopy(e.r32(tun + 0x670)));
        const u32 o = e.r32(sp);
        const u32 c18 = e.r32(o + 0x18), c1c = e.r32(o + 0x1C);
        const float pitch = call_f(e, X_PILOT_PITCH_TARGET, c18, {});
        call_v(e, X_BOT_SET_DIR_HP, c1c, {x87_fcopy(e.r32(s + 0x18)), bitsf(pitch)});
    } else {
        const u32 c = e.r32(e.r32(sp) + 0x18);
        e.wf(c + 0x2C4, 0.0f);
        e.w32(c + 0x2CC, 1);
    }
}
template <class E> inline void torpedo_goaway_tick_9d0f10(E& e, u32 s, u32 dtb) {
    if (pc_mode() == PC53) torpedo_goaway_tick_t<double>(e, s, dtb);
    else torpedo_goaway_tick_t<float>(e, s, dtb);
}

// ------------------------------------------------------------------ 0x9D07B0 BotStateTorpedoAttackRun_Tick (fn 203)
// thiscall(state, float dt; ret 4). Dem [s+1Ch]; het -> do tranh va cham 0x7F0280 -> lech huong [s+20h];
// huong = own.94 + [s+20h]; do cao hanh trinh theo do cao entity, toc do theo khoang cach own.90.
template <class R, class E> inline void torpedo_attackrun_tick_t(E& e, u32 s, u32 dtb) {
    const float dt = fbits(dtb);
    const u32 sp = s + 4;
    u32 own = e.r32(sp);
    const float l34 = fcp(e, s + 0x1C);
    const float l3c = e.rf(own + 0x94);
    const float l38 = e.rf(own + 0x90);
    if (!(dt >= l34)) {                       // fcomi dt, l34; jb (ca NaN)
        e.wf(s + 0x1C, l34 - dt);
    } else {
        e.wf(s + 0x1C, (float)((R)l34 + ((R)e.rf(s + 0x18) - (R)dt)));
        const u32 mk = e.local_mark();
        const u32 prm = e.local(16), fo = e.local(16), vo = e.local(16), zr = e.local(16);
        e.wf(prm, 80.0f); e.wf(prm + 4, 60.0f); e.wf(prm + 8, 120.0f);
        e.wf(zr, 0.0f); e.wf(zr + 4, 0.0f); e.wf(zr + 8, 0.0f);
        own = e.r32(sp);
        call_v(e, X_NEARFIELD_PROBE, e.r32(own + 0xC), {e.r32(own + 4), prm, fo, vo, zr, 0u});
        const u32 b = e.r32(sp);
        const float v = (float)((-(R)e.rf(fo)) * (R)e.rf(vo + 4) * (R)e.rf(vo + 8));
        const float l34b = (float)((R)v * (R)0.5235987901687622);
        e.wf(s + 0x20, l34b);
        const float q = l38 / e.rf(b + 0x88);
        const float k = interp_clamped_419010(3.0f, 0.0f, 0.5f, 3.0f, q);
        float a1 = k * e.rf(b + 0x5C);
        if (-1.20000005f > a1) a1 = -1.20000005f;
        else if (a1 > 1.20000005f) a1 = 1.20000005f;
        e.wf(s + 0x20, add_wrapped_438aa0_w(l34b, a1));
        e.local_release(mk);
    }
    const float h = add_wrapped_438aa0_w(l3c, e.rf(s + 0x20));
    const u32 c = e.r32(e.r32(sp) + 0x18);
    e.wf(c + 0x2C0, h);
    e.w32(c + 0x2CC, 2);
    e.wf(e.r32(sp) + 0x60, h);
    const u32 ent = e.r32(e.r32(sp) + 4);
    pose_refresh(e, ent);
    const float a1 = (float)((R)1400.0 - (R)e.rf(ent + 0x100));
    float x;
    if (50.0f > a1) x = 50.0f;
    else if (a1 > 400.0f) x = 400.0f;
    else x = a1;
    const float l34n = (2000.0f > l38) ? l38 : 2000.0f;
    own = e.r32(sp);
    const u32 v2 = (15.0f > e.rf(own + 0x134)) ? e.r32(own + 0x80) : e.r32(own + 0x7C);
    const u32 o90 = e.r32(own + 0x90);
    const float k2 = interp_clamped_419010(0.100000001f, 0.349999994f, 0.400000006f, 0.800000012f, x / l34n);
    call_v(e, X_PILOT_CRUISE_ALT, sp,
           {bitsf(e.rf(own + 0x78) + e.rf(own + 0x74)), x87_fcopy(v2), x87_fcopy(o90), bitsf(k2)});
    ctrl_reset_flags(e, e.r32(e.r32(sp) + 0x18));
    const u32 tun = call_i(e, X_GAME_TUNING, 0, {});
    e.w32(e.r32(e.r32(sp) + 0x1C) + 0x40, x87_fcopy(e.r32(tun + 0x670)));
    const u32 o = e.r32(sp);
    const u32 c18 = e.r32(o + 0x18), c1c = e.r32(o + 0x1C);
    const float pitch = call_f(e, X_PILOT_PITCH_TARGET, c18, {});
    const float hd = call_f(e, X_BOTTASK_CMD_HEADING, c18, {});
    call_v(e, X_BOT_SET_DIR_HP, c1c, {bitsf(hd), bitsf(pitch)});
}
template <class E> inline void torpedo_attackrun_tick_9d07b0(E& e, u32 s, u32 dtb) {
    if (pc_mode() == PC53) torpedo_attackrun_tick_t<double>(e, s, dtb);
    else torpedo_attackrun_tick_t<float>(e, s, dtb);
}

// ------------------------------------------------------------------ 0x9D2DA0 BotTaskTorpedo_ConstructStates (fn 201)
// thiscall(appr, a1, a2; ret 8) -> eax = appr. Reset approach, dung registry trang thai (+138h) va 7 trang thai:
// moveto +14Ch, follow +188h, done +220h, attackrun +2BCh, goaway +2E0h (inline), aim +318h (inline), prepare +348h.
// Co khung SEH (FuncInfo 0xDE5494): maxState 9, nTryBlocks 0 -> chi unwind dtor khi ham con nem (= van nhu exe).
template <class E> inline u32 torpedo_construct_states_9d2da0(E& e, u32 t, u32 a1, u32 a2) {
    call_v(e, X_APPROACH_RESET, t, {e.r32(a1 + 0x50), a2});
    const u32 reg = t + 0x138;
    call_v(e, X_STATE_REGISTRY_CTOR, reg, {});
    const bool near15 = 15.0f > e.rf(t + 0x134);
    e.w32(t, ::game::exe::var::rdata::rdata_D213B8);
    e.w32(reg, ::game::exe::var::rdata::rdata_D213B4);
    const u32 v = near15 ? e.r32(t + 0x80) : e.r32(t + 0x7C);
    const u32 sum = bitsf(e.rf(t + 0x78) + e.rf(t + 0x74));
    call_v(e, X_MOVETO_CTOR, t + 0x14C, {t, a2, sum, sum, x87_fcopy(v)});
    call_v(e, X_FOLLOW_CTOR, t + 0x188, {t, bitsf(100.0f)});
    const u32 dn = t + 0x220;
    call_v(e, X_FOLLOW_CTOR, dn, {t, bitsf(100.0f)});
    e.w32(dn, ::game::exe::var::rdata::rdata_D21320);
    e.wf(dn + 0x98, -1.0f);
    call_v(e, X_ATTACKRUN_CTOR, t + 0x2BC, {t});
    const u32 ga = t + 0x2E0;
    e.w32(ga + 4, t);
    e.w32(ga + 0xC, 0);
    e.w32(ga + 0x10, 0);
    e.w32(ga + 0x14, 0);
    e.wf(ga + 0x28, 100.0f);
    e.w32(ga + 8, 0);
    e.w32(ga, ::game::exe::var::rdata::rdata_D212E0);
    e.wf(ga + 0x34, 0.0f);
    e.wf(ga + 0x30, 0.0f);
    e.wf(ga + 0x20, 120.0f);
    e.wf(ga + 0x1C, 120.0f);
    e.wf(ga + 0x18, 0.0f);
    const u32 am = t + 0x318;
    e.w32(am + 4, t);
    e.w32(am + 0xC, 0);
    e.w32(am + 0x10, 0);
    e.w32(am + 0x14, 0);
    e.w32(am + 8, 0);
    const u32 ow = e.r32(am + 4);
    e.w32(am, ::game::exe::var::rdata::rdata_D212FC);
    const u32 u = e.r32(ow + 4);
    e.wf(am + 0x1C, 0.5f);
    e.w32(am + 0x18, u);
    e.wf(am + 0x20, 1.0f);
    e.w8(am + 0x24, 0);
    e.w8(am + 0x25, 0);
    e.wf(am + 0x28, 0.0f);
    call_v(e, X_FOLLOW_CTOR, t + 0x348, {t, bitsf(100.0f)});
    e.w32(t + 0x348, ::game::exe::var::rdata::rdata_D21320);
    e.wf(t + 0x3E0, -1.0f);
    call_v(e, X_STATE_REGISTRY_ADD, reg, {::game::exe::var::text::moveto_torpedo, t + 0x14C});   // "moveto (torpedo)"
    call_v(e, X_STATE_REGISTRY_ADD, reg, {::game::exe::var::text::follow_torpedo, t + 0x188});   // "follow (torpedo)"
    call_v(e, X_STATE_REGISTRY_ADD, reg, {::game::exe::var::text::torpedo_done, t + 0x220});   // "torpedo/done"
    call_v(e, X_STATE_REGISTRY_ADD, reg, {::game::exe::var::text::torpedo_goaway, ga});          // "torpedo/goaway"
    call_v(e, X_STATE_REGISTRY_ADD, reg, {::game::exe::var::text::torpedo_aim, am});          // "torpedo/aim"
    call_v(e, X_STATE_REGISTRY_ADD, reg, {::game::exe::var::text::torpedo_attackrun, t + 0x2BC});   // "torpedo/attackrun"
    call_v(e, X_STATE_REGISTRY_ADD, reg, {::game::exe::var::text::torpedo_prepare, t + 0x348});   // "torpedo/prepare"
    return t;
}

// ------------------------------------------------------------------ 0x9D3420 BotApproachTorpedo_Update (fn 202)
// thiscall(appr s, float dt; ret 4). s+4 = unit minh, s+0Ch = bo dieu khien (c), s+0CCh = muc tieu, vt[0](s, out*)
// -> eax = V3* diem nham. Cap nhat khoang cach/huong toi diem nham ([90h]/[94h]), co [131h] (trong tam), quet 36 tia
// quanh muc tieu (byte [30h..53h], [54h] = ban sao [30h], dem [58h]) tranh vung cam ([c+34Ch], 0x41BC20) va dat
// (0x903BC0), chon goc lech gan nhat ([5Ch], [64h], [68h], [6Ch], [AAh]); toc do [F8h]; [134h] += dt.
template <class R, class E> inline void approach_torpedo_update_t(E& e, u32 s, u32 dtb) {
    const float dt = fbits(dtb);
    const u32 mk = e.local_mark();
    u32 c = e.r32(s + 0xC);
    if (e.r8(c + 0x3AD) == 0) e.wf(s + 0x78, 0.0f);
    {
        const float l8c = fcp(e, s + 0x80);
        if (l8c > e.rf(c + 0x39C)) {
            e.wf(s + 0x7C, e.rf(s + 0x7C) / l8c);
            const float c39c = e.rf(c + 0x39C);
            const float r = e.rf(s + 0x7C) * c39c;
            e.wf(s + 0x80, c39c);
            e.wf(s + 0x7C, r);
        }
    }
    const u32 l70 = x87_fcopy(e.r32(c + 0x398));
    if (100.0f > fbits(l70)) e.w32(s + 0x74, l70);
    call_v(e, X_TARGETREF_UPDATE, s + 0xB4, {x87_fcopy(dtb)});
    e.w8(s + 0x132, (u8)call_i(e, X_WC_HAS_TORPEDO, e.r32(s + 4), {0u}));
    const u32 o = e.r32(s + 4);
    pose_refresh(e, o);
    const float L54 = e.rf(o + 0xFC), L4c = e.rf(o + 0x104);
    do {
        if (e.r32(s + 0xCC) == 0) { e.w8(s + 0x131, 0); break; }
        const u32 ob = e.local(16);
        u32 p = call_i(e, vfn(e, s, 0), s, {ob});
        const float l6c = e.rf(p) - L54, l64 = e.rf(p + 8) - L4c;
        const float l7c = len2_cutoff_414c60<R>(l6c, l64);
        e.wf(s + 0x90, l7c);
        e.wf(s + 0x94, compass_heading_7b4e90(V3{l6c, 0.0f, l64}));
        c = e.r32(s + 0xC);
        const u32 zl = c != 0 ? e.r32(c + 0x34C) : 0u;
        u8 fl;
        if (e.r8(s + 0x131) != 0) {
            if (e.r8(c + 0x369) != 0 && e.r8(G_E17BF2) != 0) fl = 1;
            else fl = ((R)e.rf(s + 0x8C) * (R)1.100000023841858 > (R)l7c) ? 1 : 0;
        } else {
            fl = (e.rf(s + 0x8C) > l7c) ? 1 : 0;
        }
        e.w8(s + 0x131, fl);
        if (e.r8(s + 0x132) == 0) {
            if (e.r8(c + 0x369) != 0 && e.r8(G_E17BF2) != 0) break;
            const u32 t = e.r32(c + 0x3D0);
            if (t == e.r32(s + 4)) { e.w8(s + 0x131, e.r8(s + 0x131) & 1); break; }
            pose_refresh(e, t);
            const float l5c = fcp(e, t + 0xFC), l58 = fcp(e, t + 0x104);
            p = call_i(e, vfn(e, s, 0), s, {ob});
            const float l3c = fcp(e, p), l38 = fcp(e, p + 8);
            const float d = len2_cutoff_414c60<R>(l3c - l5c, l38 - l58);
            e.w8(s + 0x131, e.r8(s + 0x131) & ((e.rf(s + 0x8C) > d) ? 1 : 0));
            break;
        }
        // ---- co ngu loi: cap nhat [12Ch], thu vung cam / tam nhin, quet 36 tia
        const u32 tg = e.r32(s + 0xCC);
        pose_refresh(e, tg);
        const float l8c0 = fcp(e, s + 0x12C);
        const float L48 = e.rf(tg + 0xFC), L40 = e.rf(tg + 0x104);
        u8 L85;
        if (!(dt >= l8c0)) {
            e.wf(s + 0x12C, l8c0 - dt);
            L85 = 0;
        } else {
            e.wf(s + 0x12C, (float)((R)l8c0 + ((R)e.rf(s + 0x128) - (R)dt)));
            L85 = 1;
            if (e.r8(s + 0xA8) != 0) {
                if (zl != 0) {
                    const double r = call_d(e, X_ZONE_SAMPLE, zl, {x87_fcopy(bitsf(L54)), x87_fcopy(bitsf(L4c))});
                    if (r > 10.0) e.w8(s + 0xA9, 1);
                }
                const u32 o2 = e.r32(s + 4);
                if (o2 != 0 && e.r32(o2 + 0xC50) != 0) {
                    const u32 tg2 = e.r32(s + 0xCC);
                    const u32 p2 = call_i(e, vfn(e, s, 0), s, {ob});
                    e.w8(s + 0xA9, (u8)call_i(e, X_LOS_CLEAR, e.r32(o2 + 0xC50), {tg2, p2}));
                }
            }
        }
        float L7c = 420.0f, L70 = 0.0599999987f, L8c = 0.0250000004f;
        const u32 A = e.local(16), B = e.local(16);
        for (;;) {
            if (L85 == 0) break;
            if (zl == 0) break;
            const float d1 = L48 - e.rf(s + 0xAC);
            const float a1 = (d1 > 0.0f) ? d1 : (-0.0f - d1);
            if (!(a1 > 120.0f)) {
                const float d2 = L40 - e.rf(s + 0xB0);
                const float a2 = (d2 > 0.0f) ? d2 : (-0.0f - d2);
                if (!(a2 > 120.0f)) break;
            }
            e.w32(s + 0x58, 0);
            const float l78 = (float)((R)e.rf(s + 0x88) * (R)1.2000000476837158);
            e.wf(A, L48); e.wf(A + 4, 1.0f); e.wf(A + 8, L40);
            const float l84 = fcp(e, s + 0x8C);
            const float l2c = (l78 > l84) ? l84 : l78;
            const float zr = call_f(e, X_ZONE_SAMPLE, zl, {bitsf(L48), bitsf(L40)});
            const float l28 = (20.0f > zr) ? 20.0f : zr;
            const double l1c = (double)l2c;
            for (i32 i = 0; i < 36; ++i) {
                e.w8(s + 0x30 + (u32)i, 1);
                e.w32(s + 0x58, e.r32(s + 0x58) + 1);
                const float ang = (float)((R)i * (R)3.1415927410125732 / (R)18.0);
                float a = (float)((R)1.5707963705062866 - (R)ang);
                if (0.0f > a) a = (float)((R)a + (R)kTwoPiD);
                const float cs = x87_cos(a), sn = x87_sin(a);
                float L60 = L7c, L30 = L70, L74 = L8c;
                if (!(l1c > (double)L7c)) continue;
                for (;;) {
                    const float r = L60;
                    const float l5c = cs * r + L48;
                    const float l58 = sn * r + L40;
                    bool blocked;
                    if (450.0f > r) {
                        e.wf(B, l5c); e.wf(B + 4, 1.0f); e.wf(B + 8, l58);
                        blocked = (call_i(e, X_SEG_BLOCKED, e.r32(e.r32(G_GAME) + 0x19CC), {A, B}) & 0xFF) != 0;
                    } else {
                        const double f = call_d(e, X_ZONE_SAMPLE, zl, {bitsf(l5c), bitsf(l58)});
                        const R q = ((R)f - (R)l28) / ((R)r - (R)400.0);
                        blocked = q > (R)L30;
                    }
                    if (blocked) {
                        e.w8(s + 0x30 + (u32)i, 0);
                        e.w32(s + 0x58, e.r32(s + 0x58) - 1);
                        break;
                    }
                    L60 = (float)((R)L60 + (R)120.0);
                    const float t74 = L74;
                    L30 = t74 + L30;
                    L74 = (float)((R)t74 + (R)0.019999999552965164);
                    if (!(l1c > (double)L60)) break;
                }
            }
            e.w8(s + 0x54, e.r8(s + 0x30));
            if ((i32)e.r32(s + 0x58) > 0) {
                e.wf(s + 0xAC, L48);
                e.wf(s + 0xB0, L40);
                L85 = 0;
            } else {
                L7c = (float)((R)L7c - (R)80.0);
                L8c = 0.0149999997f;
                L70 = (float)((R)L70 + (R)0.019999999552965164);
            }
            if (!(L7c > 50.0f)) break;
        }
        if (L85 != 0) {
            const i32 n58 = (i32)e.r32(s + 0x58);
            if (n58 == 36 || n58 == 0) {
                e.wf(s + 0x5C, 0.0f);
                e.w8(s + 0xAA, 1);
                e.w32(s + 0x6C, 0);
                e.w32(s + 0x68, 0);
            } else {
                const u32 tb = e.r32(s + 0xCC);
                pose_refresh(e, tb);
                const u32 ob2 = e.r32(s + 4);
                pose_refresh(e, ob2);
                const float dx = e.rf(ob2 + 0xFC) - e.rf(tb + 0xFC);
                const float dz = e.rf(ob2 + 0x104) - e.rf(tb + 0x104);
                const float h = compass_heading_7b4e90(V3{dx, 0.0f, dz});
                float l8c = h;
                if (0.0f > h) l8c = (float)((R)h + (R)kTwoPiD);
                const R q = ((R)l8c * (R)36.0) / (R)kTwoPiD;
                i32 idx = (i32)q;   // _ftol2: cat ve 0
                e.w32(s + 0x64, (u32)idx);
                if (idx > 35) idx = 35;
                i32 nd = 0, nu = 0;
                i32 cc = (idx >= 35) ? 0 : idx + 1;
                if (e.r8(s + 0x30 + (u32)cc) == 0) {
                    do { ++cc; ++nd; if (cc > 35) cc = 0; } while (e.r8(s + (u32)cc + 0x30) == 0);
                }
                if (e.r8(s + 0x30 + (u32)idx) == 0) {
                    do { ++nu; --idx; if (idx < 0) idx = 35; } while (e.r8(s + (u32)idx + 0x30) == 0);
                }
                float v;
                if (nd < nu) v = (float)((R)nd * (R)3.1415927410125732 / (R)-18.0);
                else v = (float)((R)nu * (R)3.1415927410125732 / (R)18.0);
                e.wf(s + 0x5C, v);
                e.w32(s + 0x68, (u32)nd);
                e.w32(s + 0x6C, (u32)nu);
                e.w8(s + 0xAA, (nd == 0 && nu == 0) ? 1 : 0);
            }
        }
        // ---- 0x9D3C93: toc do [F8h]
        const float vb = (15.0f > e.rf(s + 0x134)) ? e.rf(s + 0x80) : e.rf(s + 0x7C);
        const float m0 = e.rf(s + 0x90) - vb;
        const float m = (0.0f > m0) ? 0.0f : m0;
        const float l74 = fcp(e, s + 0x70);
        const double two_m = (double)m + (double)m;
        const u32 ou = e.r32(s + 4);
        const double r = call_d(e, vfn(e, ou, 0x38), ou, {});
        const float q = (float)((R)two_m / ((R)r + (R)l74));
        const float sp = e.rf(s + 0x98) + q;
        if (0.0f > sp) e.wf(s + 0xF8, 0.0f);
        else if (sp > 30.0f) e.wf(s + 0xF8, 30.0f);
        else e.wf(s + 0xF8, sp);
    } while (0);
    e.local_release(mk);
    e.wf(s + 0x134, e.rf(s + 0x134) + dt);
}
template <class E> inline void approach_torpedo_update_9d3420(E& e, u32 s, u32 dtb) {
    if (pc_mode() == PC53) approach_torpedo_update_t<double>(e, s, dtb);
    else approach_torpedo_update_t<float>(e, s, dtb);
}

// ------------------------------------------------------------------ 0x9D15F0 BotStateTorpedoAim_Tick (fn 200)
// thiscall(state s, float dt; ret 4). [s+4] = approach a; a+4 = unit, a+8 = lop may bay (x), a+0Ch, a+18h ctrl,
// a+1Ch huong, a+0CCh muc tieu. Tinh goc ngam (lech huong [L5c], gioi han +-1.4), toc do / do cao, co tha
// ([a+130h], timer s+18h, [s+24h]/[s+28h]), [a+0A4h], va co [s+2Ch] (het luot ngam).
template <class R, class E> inline void torpedo_aim_tick_t(E& e, u32 s, u32 dtb) {
    const u32 mk = e.local_mark();
    u32 a = e.r32(s + 4);
    float L58 = e.rf(a + 0x90);
    float L60 = call_f(e, X_APPROACH_TIME_TO_TARGET, a, {});
    float L50 = e.rf(a + 0x94);
    float L54 = e.rf(a + 0x5C);
    const float l40a = e.r8(a + 0xA9) != 0 ? 30.0f : 5.0f;
    const float sum = e.rf(a + 0x78) + e.rf(a + 0x74);
    float L44 = (sum > l40a) ? sum : l40a;
    u32 ent = e.r32(a + 4);
    const float L4c = call_f(e, vfn(e, ent, 0x50), ent, {});
    float L5c = sub_wrapped_438b10(L50, L4c);
    ent = e.r32(e.r32(s + 4) + 4);
    float L40 = 0.0f;
    pose_refresh(e, ent);
    const u32 gh = e.local(16);
    call_v(e, X_WORLD_GROUND_HEIGHT, e.r32(e.r32(G_GAME) + 0x19CC), {ent + 0xFC, gh});
    const float L3c = (float)((R)e.rf(gh) + (R)5.0);
    if (L3c > L44) L44 = L3c;
    const u32 tg = e.r32(e.r32(s + 4) + 0xCC);
    if (tg != 0 && (call_i(e, vfn(e, tg, 0x5C), tg, {6u}) & 0xFF) != 0) {
        L40 = call_f(e, vfn(e, tg, 0x50), tg, {});
        L40 = fabs_bits(sub_wrapped_438b10(L40, L4c));
    }
    ent = e.r32(e.r32(s + 4) + 4);
    if ((call_i(e, vfn(e, ent, 0x5C), ent, {0x10u}) & 0xFF) != 0 ||
        (call_i(e, vfn(e, ent, 0x5C), ent, {0x16u}) & 0xFF) != 0) {
        L58 = (float)((R)L58 * (R)0.8999999761581421);
        L60 = (float)((R)L60 * (R)0.8999999761581421);
    }
    if (!(L54 == 0.0f)) {
        const float k = interp_clamped_419010(1.79999995f, 3.0f, 5.0f, 0.800000012f, L60);
        L54 = k * L54;
        if (-1.20000005f > L54) L50 = -1.20000005f;
        else if (L54 > 1.20000005f) L50 = 1.20000005f;
        else L50 = L54;
        const float k2 = interp_clamped_419010(1.35000002f, 0.0f, 1.60000002f, 1.0f, L60);
        L5c = add_wrapped_438aa0_w(L5c, k2 * L50);
        float y;
        if (-1.39999998f > L5c) y = -1.39999998f;
        else if (L5c > 1.39999998f) y = 1.39999998f;
        else y = L5c;
        L5c = y;
        L50 = add_wrapped_438aa0_w(L4c, y);
    }
    a = e.r32(s + 4);
    L54 = fabs_bits(L5c);
    const float L24 = (15.0f > e.rf(a + 0x134)) ? e.rf(a + 0x80) : e.rf(a + 0x7C);
    const float L2c = x87_sin((L54 > 1.20000005f) ? 1.20000005f : L54);
    {
        const u32 x = e.r32(a + 8);
        const float f26c = fcp(e, x + 0x26C), f268 = fcp(e, x + 0x268);
        const float L38 = (f26c > f268) ? f26c : f268;
        const float L24b = (float)((R)L38 * (R)L2c + ((R)L24 + (R)200.0));
        if (L24b > L58) {
            call_v(e, X_APPROACH_UPDATE_RUNTIME, a, {});
        } else {
            const float L2c2 = (float)((R)L60 * (R)72.0);
            if (e.r8(a + 0xAA) != 0) {
                const float k3 = interp_clamped_419010(1.5f, fbits(0x3F5F66F3u), 3.0f, fbits(0x3EB2B8C3u), L60);
                if (k3 > L54) {
                    const float t7 = (float)((R)L2c2 * (R)0.699999988079071);
                    const u32 prm = e.local(16), fo = e.local(16), vo = e.local(16), zr = e.local(16);
                    e.wf(prm, L2c2);
                    e.wf(prm + 4, (t7 > 150.0f) ? 150.0f : t7);
                    e.wf(prm + 8, (float)((R)L2c2 * (R)1.5));
                    e.wf(zr, 0.0f); e.wf(zr + 4, 0.0f); e.wf(zr + 8, 0.0f);
                    call_v(e, X_NEARFIELD_PROBE, e.r32(a + 0xC), {e.r32(a + 4), prm, fo, vo, zr, 0u});
                    const float l18 = e.rf(fo);
                    float L24c = 0.0f;
                    if (fabs_bits(l18) > 0.0500000007f) {
                        float l5c = (float)((-(R)l18) * (R)e.rf(vo + 4) * (R)e.rf(vo + 8));
                        if (l5c > 0.0299999993f) l5c = (float)(((R)l5c - (R)0.029999999329447746) / (R)0.9700000286102295);
                        else if (-0.0299999993f > l5c) l5c = (float)(((R)l5c + (R)0.029999999329447746) / (R)0.9700000286102295);
                        else l5c = 0.0f;
                        const float k4 = interp_clamped_419010(1.5f, 1.0f, 2.5f, 0.25f, L60);
                        L24c = k4 * (float)((R)l5c * (R)1.3962634801864624);
                    }
                    L50 = add_wrapped_438aa0_w(L50, L24c);
                    L5c = sub_wrapped_438b10(L50, L4c);
                    L54 = fabs_bits(L5c);
                }
            }
        }
    }
    // ---- 0x9D1BB8
    L50 = add_wrapped_438aa0_w(L4c, L5c);
    u32 a2 = e.r32(s + 4);
    ent = e.r32(a2 + 4);
    const float k5 = interp_clamped_419010(-1.0f, 2.20000005f, -0.200000003f, 1.0f, fcp(e, ent + 0xC64));
    const float k6 = interp_clamped_419010(1.5f, 0.100000001f, 2.0f, 1.0f, L60);
    const float t25c = (float)((R)e.rf(e.r32(a2 + 8) + 0x25C) * (R)1.2000000476837158);
    float L4cb = (k6 * t25c) * k5;
    pose_refresh(e, ent);
    a2 = e.r32(s + 4);
    const float xa4 = fcp(e, e.r32(a2 + 8) + 0xA4);
    const float k7 = interp_clamped_419010(xa4, 0.100000001f, (float)((R)xa4 * (R)3.0), 1.60000002f, fcp(e, ent + 0x100));
    L4cb = k7 * L4cb;
    const float xm1 = (L4cb > 1.20000005f) ? 1.20000005f : L4cb;
    e.wf(e.r32(a2 + 0x18) + 0x2E8, 1.39999998f);
    u32 cc = e.r32(e.r32(s + 4) + 0x18);
    e.wf(cc + 0x2C0, L50);
    e.w32(cc + 0x2CC, 2);
    e.wf(e.r32(e.r32(s + 4) + 0x18) + 0x2C8, xm1);
    e.wf(e.r32(s + 4) + 0x60, L50);
    ent = e.r32(e.r32(s + 4) + 4);
    pose_refresh(e, ent);
    const float L24e = e.rf(ent + 0x100) - L44;
    const float L2c4 = (float)((R)1.0 - (R)L54 * (R)1.600000023841858);
    const float L24f = (-0.5f > L24e) ? -0.5f : L24e;
    const float L2c5 = (0.100000001f > L2c4) ? 0.100000001f : L2c4;
    const float L38b = L24f * L2c5;
    a2 = e.r32(s + 4);
    ent = e.r32(a2 + 4);
    const float nc64 = -0.0f - e.rf(ent + 0xC64);
    float L24g = 3.0f;
    if (nc64 > 0.0f) {
        const bool sub = (call_i(e, vfn(e, ent, 0x5C), ent, {0x10u}) & 0xFF) != 0 ||
                         (call_i(e, vfn(e, ent, 0x5C), ent, {0x16u}) & 0xFF) != 0;
        const float f = sub ? 2.5f : 1.5f;
        a2 = e.r32(s + 4);
        L24g = (float)((R)nc64 / (R)e.rf(e.r32(a2 + 8) + 0x1AC) * (R)f + (R)3.0);
    }
    const float L2c6 = (float)((R)L58 - (R)1200.0);
    const float L24h = e.rf(e.r32(a2 + 8) + 0x188) * L24g;
    const float L24i = (L24h > L2c6) ? L24h : L2c6;
    const float L24j = (-L38b) / L24i;
    float pit;
    if (fbits(0xBFB2B8C3u) > L24j) pit = fbits(0xBFB2B8C3u);
    else if (L24j > fbits(0x3F5F66F3u)) pit = fbits(0x3F5F66F3u);
    else pit = L24j;
    cc = e.r32(a2 + 0x18);
    e.wf(cc + 0x2BC, pit);
    e.w32(cc + 0x2D0, 1);
    a2 = e.r32(s + 4);
    if (e.r8(a2 + 0x132) != 0 && 1.5f > L60)
        e.wf(e.r32(a2 + 0x18) + 0x264, interp_clamped_419010(1.0f, 1.0f, 1.5f, 0.0f, L60));
    ctrl_reset_flags(e, e.r32(e.r32(s + 4) + 0x18));
    a2 = e.r32(s + 4);
    float L4cc = (15.0f > e.rf(a2 + 0x134)) ? e.rf(a2 + 0x80) : e.rf(a2 + 0x7C);
    const float acos40 = fabs_bits(x87_cos(L40));
    a2 = e.r32(s + 4);
    const float k9 = interp_clamped_419010(0.5f, 1.0f, 1.0f, fcp(e, a2 + 0x84), acos40);
    L4cc = k9 * L4cc;
    e.w8(a2 + 0x130, ((R)L4cc + (R)200.0 > (R)L58) ? 1 : 0);
    call_v(e, X_RELEASE_TIMER_TICK, s + 0x18, {x87_fcopy(dtb)});
    const bool L61 = e.r8(s + 0x24) == 0;
    bool L64 = false;
    if (L4cc > L58) {
        a2 = e.r32(s + 4);
        L64 = (R)L58 + (R)80.0 > (R)e.rf(a2 + 0xA0);
    }
    ent = e.r32(e.r32(s + 4) + 4);
    pose_refresh(e, ent);
    const double yq = (double)e.rf(ent + 0x100);
    const float k10 = interp_clamped_419010(0.400000006f, 40.0f, 1.0f, 25.0f, L60);
    const bool L63 = (double)k10 > yq;
    a2 = e.r32(s + 4);
    const u32 ent2 = e.r32(a2 + 4);
    const float c68 = e.rf(ent2 + 0xC68);
    float L24m = (c68 > 0.0f) ? c68 : (-0.0f - c68);
    bool L62 = false;
    if (0.800000012f > L24m) {
        const float c64 = e.rf(ent2 + 0xC64);
        const float t = (float)((R)L58 * (R)0.006000000052154064 - (R)0.800000011920929);
        L24m = (t > -0.100000001f) ? -0.100000001f : t;      // 0x9D2138: t > -0.1 -> -0.1 (min)
        L62 = c64 > L24m;
    }
    float kk;
    if (0.800000012f > L60) kk = interp_clamped_419010(0.300000012f, 80.0f, 0.800000012f, 50.0f, L60);
    else kk = interp_clamped_419010(0.800000012f, 50.0f, 1.60000002f, 15.0f, L60);
    const bool bl = ((R)kk * (R)3.1415927410125732 / (R)180.0) > (R)L54;
    if (L61 && L64 && L63 && L62 && bl) {
        const u32 g = e.r32(G_GAME);
        if (g != 0 && e.r32(g + 0x19CC) != 0) {
            const u32 en = e.r32(a2 + 4);
            pose_refresh(e, en);                                  // 0x427EB0 GetWorldPositionRefreshed
            const u32 hb = e.local(16);
            e.wf(hb, L24m);
            call_v(e, X_WORLD_GROUND_HEIGHT, e.r32(e.r32(G_GAME) + 0x19CC), {en + 0xFC, hb});
            if (1.0f > e.rf(hb) && e.r8(s + 0x24) == 0) {
                e.wf(s + 0x28, 0.0f);
                e.w8(s + 0x24, 1);
            }
        }
    }
    if (bl && 3.0f > L60) {
        e.wf(e.r32(e.r32(s + 4) + 0x1C) + 0x40, 0.0f);
        e.w32(e.r32(s + 4) + 0xA4, (2.0f > L60) ? 3u : 0xFFu);
    }
    a2 = e.r32(s + 4);
    const float L24n = (15.0f > e.rf(a2 + 0x134)) ? e.rf(a2 + 0x80) : e.rf(a2 + 0x7C);
    const float k11 = interp_clamped_419010(0.0f, 0.0f, 1.0f, L24n * 0.5f, L60);
    const float L24o = L58 - k11;
    if (L38b > L24o || L54 > L60) e.w8(s + 0x2C, 1);
    e.local_release(mk);
}
template <class E> inline void torpedo_aim_tick_9d15f0(E& e, u32 s, u32 dtb) {
    if (pc_mode() == PC53) torpedo_aim_tick_t<double>(e, s, dtb);
    else torpedo_aim_tick_t<float>(e, s, dtb);
}

// ------------------------------------------------------------------ dieu phoi harness
template <class E>
inline int weapon_call_more5(int fn, E& e, u32 self, const u32* a, int n, u32* eax, float* st0) {
    (void)st0;
    auto U = [&](int i) { return i < n ? a[i] : 0u; };
    switch (fn) {
    case 199: torpedo_goaway_tick_9d0f10(e, self, U(0)); return 0;
    case 200: torpedo_aim_tick_9d15f0(e, self, U(0)); return 0;
    case 201: *eax = torpedo_construct_states_9d2da0(e, self, U(0), U(1)); return 0;
    case 202: approach_torpedo_update_9d3420(e, self, U(0)); return 0;
    case 203: torpedo_attackrun_tick_9d07b0(e, self, U(0)); return 0;
    default: return 1;
    }
}

}}  // namespace weapon::w5d
