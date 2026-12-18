// weapon_more5_e.h - luot 5 nhom e (11/12): fn 204..216, dich tu ma may exe (capstone, asm\<addr>_*.asm).
// Quy uoc nhu weapon_more4.h: template<class E> tren Env guns (dia chi 32-bit), ham con chua port qua e.call.
// Chuoi x87 nhieu buoc trong thanh ghi -> template R (float = PC24, double = PC53), chon theo pc_mode().
// CHUA THU TRONG GAME.
#pragma once
#include "weapon_more4.h"

namespace weapon { namespace w5e {

enum : u32 {
    X_GAME_TUNING = ::game::exe::fn::settings::tuning,              // () -> eax (ecx bo qua)
    X_UNIT_LARGEST_AA_RANGE = ::game::exe::fn::weapons::BSP_Unit_LargestAaGunRange,    // thiscall(unit) -> st0
    X_GOAWAY_REPLAN_BANK = ::game::exe::fn::weapons::BSP_BotStateRocketGoAway_ReplanBank,       // thiscall(state)
    X_GOAWAY_REPLAN_PITCH = ::game::exe::fn::weapons::BSP_BotStateRocketGoAway_ReplanPitch,      // thiscall(state)
    X_COND_POINT_DISTANCE_CTOR = ::game::exe::fn::other::BSP_BotCondition_PointDistance_Construct, // thiscall(cond, ent, V3*, float), ret 0Ch -> eax
    X_COND_BASE_CTOR = ::game::exe::fn::other::BSP_BotCondition_ConstructBase,           // thiscall(cond, ent), ret 4
    X_COND_POINT_OFF_NOSE_CTOR = ::game::exe::fn::other::BSP_BotCondition_PointOffNose_Construct, // thiscall(cond, ent, V3 theo gia tri), ret 10h -> eax
    X_BOTTASK_MAKE_FLIKFLAK = ::game::exe::fn::weapons::BSP_BotTask_MakeFlikFlak,    // fastcall(ecx = pilot, edx = cond) -> eax
    X_BOTTASK_MAKE_TIGHT_TURN = ::game::exe::fn::ai::BSP_BotTask_MakeTightTurn,  // fastcall(ecx = pilot, edx = cond, flag), ret 4 -> eax
    X_PILOT_PREPEND_TASK = ::game::exe::fn::planes::BSP_PilotBot_PrependActiveTask,       // thiscall(pilot, task), ret 4
    X_BOTTASK_COMMANDED_HEADING = ::game::exe::fn::ai::BSP_BotTask_CommandedHeading,// thiscall(cmd) -> st0
    X_BOT_SET_DIR_HEADING_PITCH = ::game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch,// thiscall(bot, heading, pitch), ret 8
    X_PILOTCMD_PITCH_TARGET = ::game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive,    // thiscall(cmd) -> st0
    X_BOT_NEARFIELD_PROBE = ::game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe,      // thiscall(x, ent, V3*, out*, out*, V3*, 0), ret 18h
    X_PILOT_CMD_CRUISE_ALT = ::game::exe::fn::planes::BSP_PilotBot_CommandCruiseAltitude,     // thiscall(state+4, f, f, f, f), ret 10h
    X_PILOT_CMD_PITCH_TO_POINT = ::game::exe::fn::planes::BSP_PilotBot_CommandPitchToPoint_Provisional, // thiscall(state+4, f, f), ret 8
    X_GUNBOT_INTERCEPT_SOLUTION = ::game::exe::fn::crew::leadTarget,// fastcall(ecx = P*, edx = tgt, f spd, V3* vel, V3* out, float* dist), ret 10h
    X_SHIPCLASS_RUDDER_DEN = ::game::exe::fn::ships::BSP_ShipClass_ComputeRudderCurveDenominator,     // (f), ret 4 -> st0 (ecx khong dung)
    X_GUNBOT_DIR_TO_ANGLES = ::game::exe::fn::weapons::BSP_GunBot_WorldDirectionToGunAngles,     // fastcall(ecx = W*, edx = N*, Minv, out*), ret 8
    X_GUNBOT_DEBOUNCED_TRIGGER = ::game::exe::fn::crew::holdTrigger, // thiscall(bot, flag, f dt), ret 8
    X_AAFLAK_ROLL_ERROR = ::game::exe::fn::crew::newError,        // thiscall(bot)
    X_GUNBOT_READ_BASE = ::game::exe::fn::weapons::BSP_GunBot_ReadBaseProperties,         // thiscall(bot, reader), ret 4
    X_GUNBOT_WRITE_BASE = ::game::exe::fn::weapons::BSP_GunBot_WriteBaseProperties,        // thiscall(bot, writer), ret 4
    X_UNIT_FIND_GUN_TARGET = ::game::exe::fn::weapons::BSP_Unit_FindGunTarget,     // thiscall(unit, 7 dword), ret 1Ch -> eax
    X_UNIT_ALIVE_VISIBLE = ::game::exe::fn::entity::isAliveAndVisible,       // thiscall(u) -> al
    X_UNIT_MIN_K21_SPEED = ::game::exe::fn::other::BSP_Unit_MinKind21ComponentSpeed,       // thiscall(unit) -> st0
    X_BOTTASKGUN_AIM_WANDER = ::game::exe::fn::weapons::BSP_BotTaskGun_AimWanderStep,    // thiscall(t+4, f dt), ret 4
    X_BOTTASKGUN_SET_STICKS = ::game::exe::fn::weapons::BSP_BotTaskGun_SetAimSticks,    // fn 214 - goi qua exe
    X_UNIT_GUN_FIRE_BLOCKED = ::game::exe::fn::weapons::BSP_Unit_GunFireBlocked,    // thiscall(unit) -> al
    X_UNIT_FRIENDLY_IN_LOF = ::game::exe::fn::other::BSP_Unit_FriendlyInLineOfFire,     // thiscall(unit) -> al
    X_PILOT_ROBOTS_ROW = ::game::exe::fn::planes::BSP_BotTask_PilotRobotsRow,         // thiscall(pilot) -> eax
    X_UNIT_IS_FORMATION_FOLLOWER = ::game::exe::fn::unit::isFormationFollower,// thiscall(u) -> al
    X_UNITGROUP_RELEASE_MEMBER = ::game::exe::fn::unitLife::leaveGroup, // thiscall(u, x), ret 4
    X_WD_AUTOTARGET_ENABLED = ::game::exe::fn::weapons::BSP_WeaponDirector_AutoTargetEnabled,    // thiscall(o) -> al
    X_WD_RAISE_OVERRIDE_STAGE = ::game::exe::fn::planes::raiseStage,  // thiscall(wd, n), ret 4 (exe: jmp duoi)
    X_CMDTARGET_FROM_ENTITY = ::game::exe::fn::planes::targetOfUnit,    // thiscall(ct, ent, float), ret 8 -> eax
    X_WD_CMD_ACCEPTS_TARGET = ::game::exe::fn::weapons::BSP_WeaponDirector_CommandAcceptsTarget,    // thiscall(wd, slot, ct), ret 8 -> al
    X_AUTOTARGET_SCAN_PARTY = ::game::exe::fn::ai::BSP_AutoTarget_ScanPartyList,    // thiscall(o+10h)
    X_AUTOTARGET_SWITCH_ALLOWED = ::game::exe::fn::ai::BSP_AutoTarget_SwitchAllowed,// (f, f), ret 8 -> al (ecx khong dung)
    X_WD_ACCEPTS_NEW_TARGET = ::game::exe::fn::weaponDirector::acceptsNewTarget,    // thiscall(wd) -> al
    X_WD_SEND_OVERRIDE_CMD = ::game::exe::fn::weaponDirector::sendOverrideCommand,     // thiscall(wd, slot, ct), ret 8
    X_WD_SET_FIRE_TARGET = ::game::exe::fn::weaponDirector::setFireTarget,       // thiscall(wd, tgt, 0), ret 8
    G_DC_TABLE = ::game::exe::var::skills::depthCharge,                 // bang 20 byte/muc (do sau bom chim)
    G_TURRET_ERR_TABLE = ::game::exe::var::skills::spot,         // bang 36 byte/muc
    G_FRAME_COUNTER = ::game::exe::var::stepNumber,
    G_F876B8 = ::game::exe::var::pictureParity,                   // word chi so
    G_E17BF2 = ::game::exe::var::ai::squadronsStayValue,                   // byte
    G_ZERO_V3 = ::game::exe::var::nowhere,
    G_WD_SLOT = ::game::exe::var::attackMoveOrder,
    G_WD_NO_GROUP = ::game::exe::var::data::data_E08F60,
};

constexpr double kPiD5 = 3.1415927410125732;   // [0xCE3D28]
constexpr u32 kFltMaxBits = 0x7F7FFFFFu;

template <class E> inline u32 fc32(E& e, u32 a) { return x87_fcopy(e.r32(a)); }
template <class E> inline bool vt5c(E& e, u32 o, u32 k) { return (call_i(e, vfn(e, o, 0x5C), o, {k}) & 0xFF) != 0; }
template <class E> inline double rnd(E& e, u32 lo, u32 hi) { return call_d(e, X_RANDOM_UNIFORM, 1u, {lo, hi}); }

// 0x42B2F0 BSP_Vector3_LengthFloatThreshold: s = (x*x + y*y) + z*z trong thanh ghi (FSTP dword); s > 1e-10 ? sqrt : 0.
template <class R> inline float len_thr_t(float x, float y, float z) {
    const float s = (float)(((R)x * (R)x + (R)y * (R)y) + (R)z * (R)z);
    return ((double)s > 1e-10) ? crt_sqrt(s) : 0.0f;
}
inline float neg0(float x) { return -0.0f - x; }

// Khoi dau chung cua cac GunBot tick (8FC080/8FFA20/9030C0): bo muc tieu lenh neu khong con hop le (= 8FFF20 buoc 1).
template <class E> inline void gunbot_validate_cmd_target(E& e, u32 bot) {
    const u32 obj = call_i(e, X_CMDTARGET_RESOLVE, bot + 0x38, {});
    bool keep = false;
    if (obj != 0) {
        const u32 me = e.r32(bot + 0x50);
        if (e.r8(obj + 0x5D) == 0 && me != 0) {
            const u32 up = e.r32(me + 0x3C);
            if (up != 0 && e.r8(up + 0x5D) == 0)
                keep = call_fc(e, X_PARTY_RELATIVE_TO, e.r32(me + 0x54), e.r32(obj + 0x54), {}) != 0;
        }
    }
    if (!keep) call_v(e, vfn(e, bot, 0x38), bot, {0u});
}
template <class E> inline bool gunbot_slot_ok(E& e, u32 bot) {
    const u32 me = e.r32(bot + 0x50);
    const u32 slot = e.r32(me + 0x1AC);
    return slot == 8 || (call_i(e, X_PARTY_SLOT_AI_HELD, me, {slot}) & 0xFF) != 0;
}

// ================================================================== fn 204 0x7B5F10 BotStateRocketGoAway_Enter (this, ret 0)
// SEH: FuncInfo 0xDBCF34 maxState 2, nTryBlocks 0 (chi unwind delete doi tuong vua new).
// [48h] = +-1 theo chan le [F876B0h]; [4Ch] = RNG(1, 1.1) * min/max(tuning[664h]*0.8, tam AA lon nhat cua muc tieu);
// replan bank/pitch; neu khong phai kind 10h/16h va RNG(10,16) > [task+44h]: tao task FlikFlak (dieu kien khoang cach
// toi diem) khi [18h] > RNG(0,1) va do cao [task+40h]-50 > y, nguoc lai TightTurn (huong rnd < 0.5).
template <class R, class E> inline void rocket_goaway_enter_t(E& e, u32 s) {
    const i32 c = (i32)e.r32(G_FRAME_COUNTER);
    e.wf(s + 0x48, (c % 2) != 0 ? -1.0f : 1.0f);
    u32 T = call_i(e, X_GAME_TUNING, s, {});
    float L30 = (float)((R)e.rf(T + 0x664) * (R)0.800000011920929);
    const u32 u = e.r32(e.r32(s + 4) + 0x70);
    if (u != 0 && vt5c(e, u, 5)) {
        const float r = call_f(e, X_UNIT_LARGEST_AA_RANGE, u, {});
        if (!(L30 > r)) L30 = r;
    }
    const double r0 = rnd(e, bitsf(1.0f), bitsf(1.10000002f));
    e.wf(s + 0x4C, (float)(r0 * (double)L30));
    T = call_i(e, X_GAME_TUNING, s, {});
    e.w32(e.r32(e.r32(s + 4) + 0x1C) + 0x40, e.r32(T + 0x674));
    call_v(e, X_GOAWAY_REPLAN_BANK, s, {});
    call_v(e, X_GOAWAY_REPLAN_PITCH, s, {});
    e.w8(s + 0x24, 0);
    const u32 ed = e.r32(e.r32(s + 4) + 4);
    if (vt5c(e, ed, 0x10)) return;
    if (vt5c(e, ed, 0x16)) return;
    const float v44 = e.rf(e.r32(s + 4) + 0x44);
    const double r1 = rnd(e, bitsf(10.0f), bitsf(16.0f));
    if (!(r1 > (double)v44)) return;
    const double r2 = rnd(e, bitsf(0.0f), bitsf(1.0f));
    u32 l2c = bitsf((float)r2);   // [esp+0Ch]: byte thap = co TightTurn, 3 byte tren = float cu
    const float L30b = e.rf(e.r32(s + 4) + 0x34);
    bool flik = false;
    if (e.rf(s + 0x18) > fbits(l2c)) {
        const u32 ent = e.r32(e.r32(s + 4) + 4);
        pose_refresh(e, ent);
        const float h = (float)((R)e.rf(e.r32(s + 4) + 0x40) - (R)50.0);
        l2c = bitsf(h);
        if (h > e.rf(ent + 0x100)) flik = true;
    }
    const u32 mk = e.local_mark();
    u32 tk;
    if (flik) {
        const double r3 = rnd(e, bitsf(0.5f), bitsf(0.699999988f));
        const float dist = (float)(r3 * (double)L30b);
        const u32 p = call_i(e, X_OPERATOR_NEW, 0, {0x2Cu});
        u32 cond = 0;
        if (p != 0) {
            const u32 task = e.r32(s + 4);
            const u32 out = e.local(16);
            call_i(e, vfn(e, task, 0), task, {out});
            cond = call_i(e, X_COND_POINT_DISTANCE_CTOR, p, {e.r32(e.r32(s + 4) + 4), out, bitsf(dist)});
        }
        tk = call_fc(e, X_BOTTASK_MAKE_FLIKFLAK, e.r32(e.r32(s + 4) + 0x10), cond, {});
    } else {
        const double r3 = rnd(e, bitsf(0.0f), bitsf(1.0f));
        l2c = (l2c & 0xFFFFFF00u) | ((0.5 > r3) ? 1u : 0u);
        const u32 p = call_i(e, X_OPERATOR_NEW, 0, {0x28u});
        u32 cond = 0;
        if (p != 0) {
            const u32 task = e.r32(s + 4);
            const u32 out = e.local(16);
            call_i(e, vfn(e, task, 0), task, {out});
            call_v(e, X_COND_BASE_CTOR, p, {e.r32(e.r32(s + 4) + 4)});
            e.w32(p, ::game::exe::var::rdata::rdata_D05870);
            e.w32(p + 0x1C, e.r32(out));
            e.w32(p + 0x20, e.r32(out + 4));
            e.w32(p + 0x24, e.r32(out + 8));
            cond = p;
        }
        tk = call_fc(e, X_BOTTASK_MAKE_TIGHT_TURN, e.r32(e.r32(s + 4) + 0x10), cond, {l2c});
    }
    e.local_release(mk);
    if (tk != 0) call_v(e, X_PILOT_PREPEND_TASK, e.r32(e.r32(s + 4) + 0x10), {tk});
}
template <class E> inline void rocket_goaway_enter_7b5f10(E& e, u32 s) {
    if (pc_mode() == PC53) rocket_goaway_enter_t<double>(e, s);
    else rocket_goaway_enter_t<float>(e, s);
}

// ================================================================== fn 205 0x7B4F60 BotStateRocketAttackRun_Tick (this, f dt; ret 4)
template <class R, class E> inline void rocket_attack_run_tick_t(E& e, u32 st, float dt) {
    const u32 task = e.r32(st + 4);
    const u32 ent = e.r32(task + 4);
    pose_refresh(e, ent);
    const u32 mk = e.local_mark();
    const u32 Lc = e.local(16);
    const u32 v = call_i(e, vfn(e, task, 0), task, {Lc});
    const float dz = e.rf(v + 8) - e.rf(ent + 0x104);
    const float dx = e.rf(v) - e.rf(ent + 0xFC);
    const float h = compass_heading_7b4e90(V3{dx, 0.0f, dz});
    const float c = e.rf(st + 0x1C);
    if (!(dt >= c)) {
        e.wf(st + 0x1C, (float)((R)c - (R)dt));
    } else {
        e.wf(st + 0x1C, (float)((R)c + ((R)e.rf(st + 0x18) - (R)dt)));
        const u32 V = e.local(16), Z = e.local(16), L18 = e.local(16);
        v3_store(e, V, V3{100.0f, 60.0f, 120.0f});
        v3_store(e, Z, V3{0.0f, 0.0f, 0.0f});
        const u32 t2 = e.r32(st + 4);
        call_v(e, X_BOT_NEARFIELD_PROBE, e.r32(t2 + 0xC), {e.r32(t2 + 4), V, Lc, L18, Z, 0u});
        const float A = (float)(((R)(-e.rf(Lc)) * (R)e.rf(L18 + 4)) * (R)e.rf(L18 + 8));
        e.wf(st + 0x20, (float)((R)A * (R)0.5235987901687622));
    }
    e.local_release(mk);
    const float hw = add_wrapped_438aa0_w(h, e.rf(st + 0x20));
    u32 a18 = e.r32(e.r32(st + 4) + 0x18);
    e.wf(a18 + 0x2C0, hw);
    e.w32(a18 + 0x2CC, 2);
    const float L38 = e.rf(e.r32(st + 4) + 0x54);
    const u32 T = call_i(e, X_GAME_TUNING, 0, {});
    const u32 ed = e.r32(e.r32(st + 4) + 4);
    pose_refresh(e, ed);
    const float A1 = (float)((R)e.rf(T + 0x210) * (R)0.8999999761581421 - (R)e.rf(ed + 0x100));
    float x;
    if (0.0f > A1) x = 0.0f;
    else if ((double)A1 > 400.0) x = 400.0f;
    else x = A1;
    const u32 T2 = call_i(e, X_GAME_TUNING, 0, {});
    const float g = e.rf(T2 + 0x664);
    const float den = (g > L38) ? L38 : g;
    const float ratio = (float)((R)x / (R)den);
    const u32 t3 = e.r32(st + 4);
    const float ic = interp_clamped_419010(0.100000001f, 0.300000012f, 0.5f, 1.0f, ratio);
    call_v(e, X_PILOT_CMD_CRUISE_ALT, st + 4, {fc32(e, t3 + 0x40), fc32(e, t3 + 0x38), bitsf(L38), bitsf(ic)});
    a18 = e.r32(e.r32(st + 4) + 0x18);
    e.wf(a18 + 0x278, 0.980000019f);
    e.w8(a18 + 0x27C, 1);
    e.wf(a18 + 0x2A8, 0.0f);
    e.w8(a18 + 0x2AC, 1);
    e.w32(a18 + 0x2D8, 0);
    const u32 T3 = call_i(e, X_GAME_TUNING, 0, {});
    e.w32(e.r32(e.r32(st + 4) + 0x1C) + 0x40, fc32(e, T3 + 0x670));
    const u32 tk = e.r32(st + 4);
    const u32 c18 = e.r32(tk + 0x18), c1c = e.r32(tk + 0x1C);
    const float p = call_f(e, X_PILOTCMD_PITCH_TARGET, c18, {});
    const float hd = call_f(e, X_BOTTASK_COMMANDED_HEADING, c18, {});
    call_v(e, X_BOT_SET_DIR_HEADING_PITCH, c1c, {bitsf(hd), bitsf(p)});
}
template <class E> inline void rocket_attack_run_tick_7b4f60(E& e, u32 st, float dt) {
    if (pc_mode() == PC53) rocket_attack_run_tick_t<double>(e, st, dt);
    else rocket_attack_run_tick_t<float>(e, st, dt);
}

// ================================================================== fn 206 0x7B4980 BotStateRocketGoTowards_Tick (this, f; ret 4)
// Doi so float khong dung. [18h] = |d|, [1Ch] = |d.xz|, huong la ban + lech tranh va cham (probe), wrap +-pi;
// byte [20h] = |lech huong| < 35 do; pitch theo do cao tuong doi.
template <class R, class E> inline void rocket_go_towards_tick_t(E& e, u32 st) {
    u32 task = e.r32(st + 4);
    const u32 a0 = e.r32(task + 0x18);
    e.w32(a0 + 0x2B4, fc32(e, task + 0x48));
    e.w8(a0 + 0x2B0, 0);
    e.w32(a0 + 0x2D8, 1);
    const u32 mk = e.local_mark();
    const u32 P = e.local(16);
    task = e.r32(st + 4);
    call_i(e, vfn(e, task, 0), task, {P});
    const u32 ent = e.r32(e.r32(st + 4) + 4);
    pose_refresh(e, ent);
    const float dx = e.rf(P) - e.rf(ent + 0xFC);
    const float dy = e.rf(P + 4) - e.rf(ent + 0x100);
    const float dz = e.rf(P + 8) - e.rf(ent + 0x104);
    const R dx2 = (R)dx * (R)dx, dz2 = (R)dz * (R)dz;
    const float s3 = (float)(((R)dy * (R)dy + dx2) + dz2);
    const float len3 = ((double)s3 > 1e-10) ? crt_sqrt(s3) : 0.0f;
    e.wf(st + 0x18, len3);
    const float s2 = (float)(dx2 + dz2);
    const float len2 = ((double)s2 > 1e-10) ? crt_sqrt(s2) : 0.0f;
    e.wf(st + 0x1C, len2);
    const float h = compass_heading_7b4e90(V3{dx, 0.0f, dz});
    const u32 V = e.local(16), O2 = e.local(16), O3 = e.local(16), Z = e.local(16);
    v3_store(e, V, V3{150.0f, 150.0f, 500.0f});
    v3_store(e, Z, V3{0.0f, 0.0f, 0.0f});
    task = e.r32(st + 4);
    call_v(e, X_BOT_NEARFIELD_PROBE, e.r32(task + 0xC), {e.r32(task + 4), V, O2, O3, Z, 0u});
    float off = 0.0f;
    const float a = e.rf(O2);
    if ((double)fabs_bits(a) > 0.05000000074505806) {
        const float v = (float)(((R)(-a) * (R)e.rf(O3 + 4)) * (R)e.rf(O3 + 8));
        const float av = (v > 0.0f) ? v : neg0(v);
        if ((double)av > 0.10000000149011612) off = (float)((R)v * (R)0.8726646304130554);
    }
    e.local_release(mk);
    const float x = (float)((R)h + (R)off);
    const float w = (float)std::fmod((double)x, kTwoPiD);
    float L54 = w;
    if (-kPiD5 >= (double)w) L54 = (float)((R)w + (R)kTwoPiD);
    else if ((double)w > kPiD5) L54 = (float)((R)w - (R)kTwoPiD);
    const u32 a18 = e.r32(e.r32(st + 4) + 0x18);
    e.wf(a18 + 0x2C0, L54);
    e.w32(a18 + 0x2CC, 2);
    const u32 en = e.r32(e.r32(st + 4) + 4);
    const float fl = call_f(e, vfn(e, en, 0x50), en, {});
    const float d = sub_wrapped_438b10(L54, fl);
    const float ad = (d > 0.0f) ? d : neg0(d);
    e.w8(st + 0x20, (0.6108652551968893 > (double)ad) ? 1 : 0);
    const float ndy = -dy;
    const float l2 = e.rf(st + 0x1C);
    const float lim = (float)((R)e.rf(e.r32(st + 4) + 0x30) * (R)l2);
    float y = ndy;
    if (lim >= ndy) {
        const float q = (float)(((R)lim - (R)ndy) * (R)0.5);
        const float m = (float)((R)1.5 * (R)ndy);
        y = (q > m) ? (float)((R)ndy - (R)m) : (float)((R)ndy - (R)q);
    }
    call_v(e, X_PILOT_CMD_PITCH_TO_POINT, st + 4, {bitsf(neg0(y)), bitsf(l2)});
    const u32 T = call_i(e, X_GAME_TUNING, 0, {});
    e.w32(e.r32(e.r32(st + 4) + 0x1C) + 0x40, fc32(e, T + 0x678));
    const u32 tk = e.r32(st + 4);
    const u32 c18 = e.r32(tk + 0x18), c1c = e.r32(tk + 0x1C);
    const float p = call_f(e, X_PILOTCMD_PITCH_TARGET, c18, {});
    call_v(e, X_BOT_SET_DIR_HEADING_PITCH, c1c, {bitsf(L54), bitsf(p)});
}
template <class E> inline void rocket_go_towards_tick_7b4980(E& e, u32 st, float) {
    if (pc_mode() == PC53) rocket_go_towards_tick_t<double>(e, st);
    else rocket_go_towards_tick_t<float>(e, st);
}

// ================================================================== fn 207 0x7B6240 BotStateRocketGoAway_Tick (this, f dt; ret 4)
// SEH: FuncInfo 0xDBCF68 maxState 2, nTryBlocks 0.
template <class R, class E> inline void rocket_goaway_tick_t(E& e, u32 s, float dt) {
    const float t30 = (float)((R)e.rf(s + 0x30) - (R)dt);
    e.wf(s + 0x30, t30);
    if (0.0f > t30) {
        const double r = rnd(e, fc32(e, s + 0x28), fc32(e, s + 0x2C));
        e.wf(s + 0x30, (float)(r + (double)e.rf(s + 0x30)));
        call_v(e, X_GOAWAY_REPLAN_BANK, s, {});
    }
    const float t3c = (float)((R)e.rf(s + 0x3C) - (R)dt);
    e.wf(s + 0x3C, t3c);
    if (0.0f > t3c) {
        const double r = rnd(e, fc32(e, s + 0x34), fc32(e, s + 0x38));
        e.wf(s + 0x3C, (float)(r + (double)e.rf(s + 0x3C)));
        call_v(e, X_GOAWAY_REPLAN_PITCH, s, {});
    }
    u32 a = e.r32(e.r32(s + 4) + 0x18);
    e.w32(a + 0x2C4, e.r32(s + 0x1C));
    e.w32(a + 0x2CC, 1);
    a = e.r32(e.r32(s + 4) + 0x18);
    e.w32(a + 0x2BC, e.r32(s + 0x20));
    e.w32(a + 0x2D0, 1);
    a = e.r32(e.r32(s + 4) + 0x18);
    e.wf(a + 0x278, 1.0f);
    e.w8(a + 0x27C, 1);
    e.wf(a + 0x2A8, 0.0f);
    e.w8(a + 0x2AC, 1);
    e.w32(a + 0x2D8, 0);
    const float c44 = e.rf(s + 0x44);
    if (!(dt >= c44)) {
        e.wf(s + 0x44, (float)((R)c44 - (R)dt));
    } else {
        e.wf(s + 0x44, (float)((R)c44 + ((R)e.rf(s + 0x40) - (R)dt)));
        e.w8(s + 0x24, 0);
        const u32 task = e.r32(s + 4);
        const u32 x = e.r32(task + 0xC);
        const u8 dl = e.r8(G_E17BF2);
        if (!(e.r8(x + 0x369) != 0 && dl != 0 && e.r32(task + 0xD4) == 0)) {
            float A = e.rf(task + 0x34);
            if (e.r8(x + 0x369) != 0 && dl != 0) A = (float)((R)A * (R)0.4000000059604645);
            e.w8(s + 0x24, (e.rf(task + 0x54) > A) ? 1 : 0);
        }
    }
    const u32 ed = e.r32(e.r32(s + 4) + 4);
    if (!vt5c(e, ed, 0x10) && !vt5c(e, ed, 0x16) && 1.0f > e.rf(e.r32(s + 4) + 0x44)) {
        const double r0 = rnd(e, bitsf(0.0f), bitsf(1.0f));
        const float r0f = (float)r0;
        u32 A1 = e.r32(e.r32(s + 4) + 0x34);
        const u32 mk = e.local_mark();
        u32 tk;
        if (e.rf(s + 0x18) > r0f) {
            const double r1 = rnd(e, bitsf(0.5f), bitsf(0.699999988f));
            const float dist = (float)(r1 * (double)fbits(A1));
            const u32 p = call_i(e, X_OPERATOR_NEW, 0, {0x2Cu});
            u32 cond = 0;
            if (p != 0) {
                const u32 task = e.r32(s + 4);
                const u32 out = e.local(16);
                call_i(e, vfn(e, task, 0), task, {out});
                cond = call_i(e, X_COND_POINT_DISTANCE_CTOR, p, {e.r32(e.r32(s + 4) + 4), out, bitsf(dist)});
            }
            tk = call_fc(e, X_BOTTASK_MAKE_FLIKFLAK, e.r32(e.r32(s + 4) + 0x10), cond, {});
        } else {
            const double r1 = rnd(e, bitsf(0.0f), bitsf(1.0f));
            A1 = (A1 & 0xFFFFFF00u) | ((0.5 > r1) ? 1u : 0u);
            const u32 p = call_i(e, X_OPERATOR_NEW, 0, {0x28u});
            u32 cond = 0;
            if (p != 0) {
                const u32 task = e.r32(s + 4);
                const u32 out = e.local(16);
                call_i(e, vfn(e, task, 0), task, {out});
                cond = call_i(e, X_COND_POINT_OFF_NOSE_CTOR, p,
                              {e.r32(e.r32(s + 4) + 4), e.r32(out), e.r32(out + 4), e.r32(out + 8)});
            }
            tk = call_fc(e, X_BOTTASK_MAKE_TIGHT_TURN, e.r32(e.r32(s + 4) + 0x10), cond, {A1});
        }
        e.local_release(mk);
        if (tk != 0) {
            e.wf(e.r32(s + 4) + 0x44, 25.0f);
            call_v(e, X_PILOT_PREPEND_TASK, e.r32(e.r32(s + 4) + 0x10), {tk});
        }
    }
    const u32 T = call_i(e, X_GAME_TUNING, 0, {});
    e.w32(e.r32(e.r32(s + 4) + 0x1C) + 0x40, fc32(e, T + 0x674));
    const u32 tk = e.r32(s + 4);
    const u32 c18 = e.r32(tk + 0x18), c1c = e.r32(tk + 0x1C);
    const u32 pitch = fc32(e, s + 0x20);
    const float hd = call_f(e, X_BOTTASK_COMMANDED_HEADING, c18, {});
    call_v(e, X_BOT_SET_DIR_HEADING_PITCH, c1c, {bitsf(hd), pitch});
}
template <class E> inline void rocket_goaway_tick_7b6240(E& e, u32 s, float dt) {
    if (pc_mode() == PC53) rocket_goaway_tick_t<double>(e, s, dt);
    else rocket_goaway_tick_t<float>(e, s, dt);
}

// ================================================================== fn 208 0x8FC080 GunBot_DepthChargeTick (this, f dt; ret 4)
// Cu 0.1 s: diem ngam = vi tri muc tieu + van toc * max(0, ((y_me - y_t) - 15) / toc do chim); ban (vt[1E8h](co)) khi
// max(10000, r^2 bang) > min(d^2 toi diem ngam, d^2 toi muc tieu) va dong ho [60h] <= 0 va khong bi cam ([3F0h]+634h bit 3).
// Muc tieu y > -2 -> vt[1E8h](0) (jmp duoi). Co day len la dword: byte thap = co, 3 byte tren = rac float (d^2 ngam).
template <class R, class E> inline u32 depth_charge_argument(E& e, u32 bot, u32& target) {
    e.wf(bot + 0x5C, 0.100000001f);
    const u32 gun = e.r32(bot + 0x58);
    const float sink = e.rf(e.r32(e.r32(gun + 0x3F8) + 0x34) + 0xDC);
    const u32 me = e.r32(bot + 0x50);
    pose_refresh(e, me);
    const float mx = e.rf(me + 0xFC), my = e.rf(me + 0x100), mz = e.rf(me + 0x104);
    const u32 tg = call_i(e, vfn(e, bot, 0x44), bot, {});
    pose_refresh(e, tg);
    const float tx = e.rf(tg + 0xFC), ty = e.rf(tg + 0x100), tz = e.rf(tg + 0x104);
    if (ty > -2.0f) return 0xffu; // Select the native zero-argument-value tail.
    const float k44 = (float)((((R)my - (R)ty) - (R)15.0) / (R)sink);
    const u32 tg2 = call_i(e, vfn(e, bot, 0x44), bot, {});
    target = tg2;
    const float tm = max_by_ref_415550(0.0f, k44);
    const u32 mk = e.local_mark();
    const u32 V = e.local(16);
    const u32 vp = call_i(e, vfn(e, tg2, 0x34), tg2, {V});
    const V3 sv = scale_to_414260(v3_load(e, vp), tm);
    e.local_release(mk);
    const u32 tg3 = call_i(e, vfn(e, bot, 0x44), bot, {});
    pose_refresh(e, tg3);
    const float ax = sv.x + e.rf(tg3 + 0xFC), az = sv.z + e.rf(tg3 + 0x104);
    const float dx = mx - ax, dz = mz - az;
    const float ex = mx - tx, ez = mz - tz;
    const float d2e = (float)((R)ex * (R)ex + (R)ez * (R)ez);
    const float d2a = (float)((R)dx * (R)dx + (R)dz * (R)dz);
    const u32 ent = e.r32(G_DC_TABLE) + e.r32(bot + 0x34) * 20u;
    const float r2 = (float)((R)e.rf(ent + 0xC) * (R)e.rf(ent + 0xC));
    const float m = min_by_ref_415510(d2a, d2e);
    const float mx2 = max_by_ref_415550(10000.0f, r2);
    u32 bl = 0;
    if (mx2 > m && !(e.rf(bot + 0x60) > 0.0f)) {
        const u32 o = e.r32(e.r32(bot + 0x58) + 0x3F0);
        if (o == 0 || ((e.r32(o + 0x634) >> 3) & 1u) == 0) bl = 1;
    }
    return (bitsf(d2a) & 0xFFFFFF00u) | bl;
}
template <class R, class E> inline void gunbot_depth_charge_tick_t(E& e, u32 bot, float dt) {
    gunbot_validate_cmd_target(e, bot);
    call_v(e, X_GUNBOT_IDLE_REST_TIMER, bot, {bitsf(dt), e.r32(bot + 0x58)});
    const float t60 = e.rf(bot + 0x60);
    bool k45 = false;
    if (t60 > 0.0f) {
        k45 = true;
        e.wf(bot + 0x60, (float)((R)t60 - (R)dt));
    }
    if (!gunbot_slot_ok(e, bot)) return;
    if (e.r32(bot + 0x58) == 0) return;
    if (call_i(e, vfn(e, bot, 0x44), bot, {}) == 0) return;
    const float c = (float)((R)e.rf(bot + 0x5C) - (R)dt);
    e.wf(bot + 0x5C, c);
    if (c > 0.0f) return;
    u32 target;
    const u32 argument = depth_charge_argument<R>(e, bot, target);
    const u32 g = e.r32(bot + 0x58);
    if (argument == 0xffu) {
        call_v(e, vfn(e, g, 0x1E8), g, {0u});
        return;
    }
    call_v(e, vfn(e, g, 0x1E8), g, {argument});
    if ((argument & 1u) == 0) return;
    if (!k45) e.wf(bot + 0x60, (float)((R)e.rf(bot + 0x60) - (R)dt));
    const u32 ent2 = e.r32(G_DC_TABLE) + e.r32(bot + 0x34) * 20u;
    if (e.rf(ent2 + 0x14) > e.rf(bot + 0x60))
        e.wf(bot + 0x60, (float)rnd(e, fc32(e, ent2 + 0x18), fc32(e, ent2 + 0x1C)));
}
template <class E> inline void gunbot_depth_charge_tick_8fc080(E& e, u32 bot, float dt) {
    if (pc_mode() == PC53) gunbot_depth_charge_tick_t<double>(e, bot, dt);
    else gunbot_depth_charge_tick_t<float>(e, bot, dt);
}

// ================================================================== fn 209 0x902290 GunBot_TurningShipLead (fastcall)
// ecx = P* (vi tri ban), edx = tau muc tieu, spd (bits), V3* sv (van toc ban), V3* out, M44* M, float* dist; ret 14h.
// Tau khong quay ([9DCh]*[984h] == 0): M = I, goi 0x901C20 (eax = ket qua). Nguoc lai: thoi gian gap t (tuyen tinh hoac
// nghiem duong nho nhat cua phuong trinh bac 2), xoay vi tri muc tieu quanh tam quay (ban kinh tu duong cong banh lai)
// goc -w*(t+0.05)/R; out = diem xoay - sv*(t+0.05); khong hop le -> out = vi tri muc tieu. *dist = |out - P|, eax = dist.
template <class R, class E>
inline u32 gunbot_turning_ship_lead_t(E& e, u32 P, u32 tgt, u32 spd_bits, u32 sv, u32 out, u32 M, u32 distp) {
    const float v = (float)((R)e.rf(tgt + 0x9DC) * (R)e.rf(tgt + 0x984));
    if (v == 0.0f) {
        for (u32 i = 0; i < 16; ++i) e.wf(M + 4 * i, (i % 5 == 0) ? 1.0f : 0.0f);
        return call_fc(e, X_GUNBOT_INTERCEPT_SOLUTION, P, tgt, {x87_fcopy(spd_bits), sv, out, distp});
    }
    const float spd = fbits(spd_bits);
    pose_refresh(e, tgt);
    const u32 txb = fc32(e, tgt + 0xFC), tyb = e.r32(tgt + 0x100), tzb = e.r32(tgt + 0x104);
    const float tx = fbits(txb), ty = fbits(tyb), tz = fbits(tzb);
    const u32 mk = e.local_mark();
    const u32 VEL = e.local(16);
    call_i(e, vfn(e, tgt, 0x34), tgt, {VEL});
    bool ok = false;
    float T = 0.0f;
    {
        const float rvx = e.rf(VEL) - e.rf(sv);
        const float rvz = e.rf(VEL + 8) - e.rf(sv + 8);
        const float dx = tx - e.rf(P), dy = ty - e.rf(P + 4), dz = tz - e.rf(P + 8);
        const float L = len_thr_t<R>(dx, dy, dz);
        if (L > 1.0f) {
            const float ux = (float)((R)dx / (R)L), uy = (float)((R)dy / (R)L), uz = (float)((R)dz / (R)L);
            const float dv = (float)(((R)rvx * (R)ux + (R)uy * (R)0.0) + (R)uz * (R)rvz);
            const float vv = (float)(((R)rvx * (R)rvx + (R)0.0 * (R)0.0) + (R)rvz * (R)rvz);
            const float p2 = (float)((R)vv - (R)dv * (R)dv);
            float t = 0.0f;
            bool cand = false;
            if (0.00999999978f > p2) {
                t = (float)((R)L / ((R)spd - (R)dv));
                cand = !(0.0f > t);
            } else {
                const float a = (float)((R)vv - (R)spd * (R)spd);
                const float b = (float)(((R)L + (R)L) * (R)dv);
                const float cc = (float)((R)L * (R)L);
                const float disc = (float)((R)b * (R)b - ((R)a * (R)4.0) * (R)cc);
                float t1 = 0.0f, t2 = 0.0f;
                if (disc >= 0.0f) {
                    const float sq = crt_sqrt(disc);
                    const float nb = -b;
                    const R twoa = (R)a + (R)a;
                    t1 = (float)(((R)nb + (R)sq) / twoa);
                    t2 = (float)(((R)nb - (R)sq) / twoa);
                }
                t = t1;
                if (0.0f > t1) t = t2;
                else if (t2 >= 0.0f && t1 > t2) t = t2;
                cand = !(0.0f > t);
            }
            if (cand && t > 0.0f) {
                ok = true;
                T = (float)((R)0.0500000007f + (R)t);
            }
        }
    }
    e.local_release(mk);
    if (ok) {
        const u32 rud = e.r32(tgt + 0x980) & 0x7FFFFFFFu;
        const float den = call_f(e, X_SHIPCLASS_RUDDER_DEN, 0, {x87_fcopy(rud)});
        const float Rr = (float)(((R)e.rf(e.r32(tgt + 0x538) + 0x520) / (R)v) * (R)den);
        pose_refresh(e, tgt);
        const float fx = e.rf(tgt + 0xCC + 0x20), fz = e.rf(tgt + 0xCC + 0x28);
        const float ox = (float)((R)(-fz) * (R)Rr);
        const float oz = (float)((R)Rr * (R)fx);
        const float cx = (float)((R)ox + (R)tx);
        const float cy = (float)((R)ty + (R)0.0);
        const float cz = (float)((R)oz + (R)tz);
        const double w = call_d(e, vfn(e, tgt, 0x38), tgt, {});
        const float ang = (float)(((R)w * (R)T) / (R)Rr);
        const M44 Ry = rot_y_b646e0(-ang);
        m44_store(e, M, Ry);
        M44 Tp{{1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, cx, cy, cz, 1.f}};
        M44 Tn{{1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, neg0(cx), neg0(cy), neg0(cz), 1.f}};
        pose_refresh(e, tgt);
        M44 pose, Mm;
        m44_load(e, tgt + 0xCC, pose);
        m44_load(e, M, Mm);
        const M44 m3 = mul_413920(mul_413920(mul_413920(pose, Tn), Mm), Tp);
        e.wf(out, m3.m[12]);
        e.wf(out + 4, m3.m[13]);
        e.wf(out + 8, m3.m[14]);
        const float sx = e.rf(sv);
        const float k0 = (float)((R)sx * (R)T);
        const float k1 = (float)((R)e.rf(sv + 4) * (R)T);
        const float k2 = (float)((R)T * (R)e.rf(sv + 8));
        e.wf(out, e.rf(out) - k0);
        e.wf(out + 4, e.rf(out + 4) - k1);
        e.wf(out + 8, e.rf(out + 8) - k2);
    } else {
        e.w32(out, txb);
        e.w32(out + 4, tyb);
        e.w32(out + 8, tzb);
    }
    const float d = len_thr_t<R>(e.rf(out) - e.rf(P), e.rf(out + 4) - e.rf(P + 4), e.rf(out + 8) - e.rf(P + 8));
    e.wf(distp, d);
    return distp;
}
template <class E>
inline u32 gunbot_turning_ship_lead_902290(E& e, u32 P, u32 tgt, u32 spd, u32 sv, u32 out, u32 M, u32 distp) {
    if (pc_mode() == PC53) return gunbot_turning_ship_lead_t<double>(e, P, tgt, spd, sv, out, M, distp);
    return gunbot_turning_ship_lead_t<float>(e, P, tgt, spd, sv, out, M, distp);
}

// ================================================================== fn 210 0x8FFA20 GunBot_TurretAimAndFireTick (this, f dt; ret 4)
// Diem ngam W = [78h] (local muc tieu) * pose muc tieu; dong ho [6Ch] het -> doi [78h] (tgt->vt[100h]), tinh lai goc
// [70h]/[74h] (0x8FDAF0) + nhieu RNG(0, [84h]) do, dong ho moi RNG([88h], [8Ch]). Dat goc thap; co ban theo tam [90h]
// (vao: d < tam-40 va tong lech < 6 do; ra: d > tam+20 hoac tong lech > 9 do) -> 0x8FEF40(co, dt).
template <class R, class E> inline void gunbot_turret_aim_fire_tick_t(E& e, u32 bot, float dt) {
    gunbot_validate_cmd_target(e, bot);
    call_v(e, X_GUNBOT_IDLE_REST_TIMER, bot, {bitsf(dt), e.r32(bot + 0x68)});
    if (!gunbot_slot_ok(e, bot)) return;
    if (call_i(e, X_CMDTARGET_RESOLVE, bot + 0x38, {}) != 0) {
        const u32 g = e.r32(bot + 0x68);
        if (g != 0 && e.r32(g + 0x3F0) != 0) {
            const u32 u = e.r32(g + 0x3F0);
            const u32 x = call_i(e, vfn(e, u, 0x114), u, {});
            if (x != 0 && e.r8(x + 0x221) == 0) call_v(e, vfn(e, bot, 0x38), bot, {0u});
        }
    }
    if (e.r32(bot + 0x68) == 0) return;
    if (call_i(e, vfn(e, bot, 0x44), bot, {}) == 0) return;
    const u32 tg = call_i(e, vfn(e, bot, 0x44), bot, {});
    pose_refresh(e, tg);
    V3 W = transform_point_4142e0(e, v3_load(e, bot + 0x78), tg + 0xCC);
    const float t = (float)((R)e.rf(bot + 0x6C) - (R)dt);
    e.wf(bot + 0x6C, t);
    u32 k38 = 0;   // [esp+0Ch]: byte thap = co ban, 3 byte tren = rac (chi biet khi nhanh doi diem chay)
    const u32 mk = e.local_mark();
    if (0.0f > t) {
        const u32 ent = e.r32(G_TURRET_ERR_TABLE) + e.r32(bot + 0x34) * 36u;
        const u32 e20 = fc32(e, ent + 0x20), e24 = fc32(e, ent + 0x24), e28 = fc32(e, ent + 0x28),
                  e2c = fc32(e, ent + 0x2C);
        k38 = e28;
        const u32 tgt = call_i(e, vfn(e, bot, 0x44), bot, {});
        const u32 OUT = e.local(16), SIX = e.local(16);
        v3_store(e, SIX, V3{0.600000024f, 0.600000024f, 0.600000024f});
        const u32 r = call_i(e, vfn(e, tgt, 0x100), tgt, {OUT, SIX, G_ZERO_V3, e20, e24, e28, e2c});
        e.w32(bot + 0x78, fc32(e, r));
        e.w32(bot + 0x7C, fc32(e, r + 4));
        e.w32(bot + 0x80, fc32(e, r + 8));
        const u32 tg2 = call_i(e, vfn(e, bot, 0x44), bot, {});
        pose_refresh(e, tg2);
        W = transform_point_4142e0(e, v3_load(e, bot + 0x78), tg2 + 0xCC);
        const u32 node = e.r32(e.r32(bot + 0x68) + 0x3CC);
        if ((e.r8(node + 0x5C) & 2) == 0) call_v(e, X_NODE_REFRESH_WORLD, node, {});
        const u32 Wl = e.local(16), Nl = e.local(16);
        v3_store(e, Nl, v3_load(e, node + 0x120));
        v3_store(e, Wl, W);
        const u32 u = e.r32(e.r32(bot + 0x68) + 0x3F0);
        const u32 minv = call_i(e, X_POSE_AFFINE_INVERSE, u, {});
        call_fc(e, X_GUNBOT_DIR_TO_ANGLES, Wl, Nl, {minv, bot + 0x70}, RET_VOID);
        const double r1 = rnd(e, bitsf(0.0f), fc32(e, bot + 0x84));
        e.wf(bot + 0x70, (float)((((R)r1 * (R)kPiD5) / (R)180.0) + (R)e.rf(bot + 0x70)));
        const double r2 = rnd(e, bitsf(0.0f), fc32(e, bot + 0x84));
        e.wf(bot + 0x74, (float)((((R)r2 * (R)kPiD5) / (R)180.0) + (R)e.rf(bot + 0x74)));
        e.wf(bot + 0x6C, (float)rnd(e, fc32(e, bot + 0x88), fc32(e, bot + 0x8C)));
    }
    e.local_release(mk);
    call_i(e, X_TURNING_GUN_SET_TARGET, e.r32(bot + 0x68), {fc32(e, bot + 0x70), fc32(e, bot + 0x74)});
    const u32 node = e.r32(e.r32(bot + 0x68) + 0x3CC);
    u32 flag = e.r8(bot + 0x58);
    if ((e.r8(node + 0x5C) & 2) == 0) call_v(e, X_NODE_REFRESH_WORLD, node, {});
    const float nx = fbits(fc32(e, node + 0x120)), ny = fbits(fc32(e, node + 0x124)), nz = fbits(fc32(e, node + 0x128));
    const float dist = len_thr_t<R>(W.x - nx, W.y - ny, W.z - nz);
    const float range = e.rf(bot + 0x90);
    const float rp20 = (float)((R)20.0 + (R)range);
    auto err_sum = [&]() {
        const u32 g1 = e.r32(bot + 0x68);
        const float a = fabs_bits(sub_wrapped_438b10(e.rf(g1 + 0x480), e.rf(bot + 0x70)));
        const u32 g2 = e.r32(bot + 0x68);
        const float b = fabs_bits(sub_wrapped_438b10(e.rf(g2 + 0x484), e.rf(bot + 0x74)));
        return (double)((R)b + (R)a);
    };
    if (e.r8(bot + 0x58) == 0) {
        const float r40 = (float)((R)range - (R)40.0);
        if (r40 > dist && 0.10471975803375244 > err_sum()) flag = 1;
    }
    if (e.r8(bot + 0x58) != 0) {
        if (dist > rp20) flag = 0;
        else if (err_sum() > 0.15707963705062866) flag = 0;
    }
    call_v(e, X_GUNBOT_DEBOUNCED_TRIGGER, bot, {(k38 & 0xFFFFFF00u) | flag, bitsf(dt)});
}
template <class E> inline void gunbot_turret_aim_fire_tick_8ffa20(E& e, u32 bot, float dt) {
    if (pc_mode() == PC53) gunbot_turret_aim_fire_tick_t<double>(e, bot, dt);
    else gunbot_turret_aim_fire_tick_t<float>(e, bot, dt);
}

// ================================================================== fn 211 0x8FEAC0 / fn 212 0x8FECF0 Read/WriteProperties
// thiscall(bot, visitor; ret 4). v->vt[4]({0,"_bot"}); base 0x8FE660/0x8FE6D0; v->vt[8](); 11 truong:
// doc vt[10h](key, kieu, &truong); ghi vt[0Ch](key, kieu, gia tri) (kieu 3 = byte: exe day dword voi 3 byte rac; 6 = con tro).
struct TurretProp { u32 key, type, off; };
constexpr TurretProp kTurretProps[11] = {
    {::game::exe::var::text::actFireState, 3, 0x58}, {::game::exe::var::text::nextFireState, 3, 0x59}, {::game::exe::var::text::fireDelay, 2, 0x5C}, {::game::exe::var::text::horzAngleError, 2, 0x60},
    {::game::exe::var::text::vertAngleError, 2, 0x64}, {::game::exe::var::text::aimTime, 2, 0x6C}, {::game::exe::var::text::tr, 6, 0x70}, {::game::exe::var::text::angleError, 2, 0x84},
    {::game::exe::var::text::aimPeriodMin, 2, 0x88}, {::game::exe::var::text::aimPeriodMax, 2, 0x8C}, {::game::exe::var::text::shootRange, 2, 0x90}};
template <class E> inline void gunbot_read_props_turret_8feac0(E& e, u32 bot, u32 v) {
    call_v(e, vfn(e, v, 4), v, {0u, ::game::exe::var::text::bot});
    call_v(e, X_GUNBOT_READ_BASE, bot, {v});
    call_v(e, vfn(e, v, 8), v, {});
    for (const TurretProp& p : kTurretProps) call_v(e, vfn(e, v, 0x10), v, {0u, p.key, p.type, bot + p.off});
    e.w32(bot + 0x68, e.r32(bot + 0x50));
}
template <class E> inline void gunbot_write_props_turret_8fecf0(E& e, u32 bot, u32 v) {
    call_v(e, vfn(e, v, 4), v, {0u, ::game::exe::var::text::bot});
    call_v(e, X_GUNBOT_WRITE_BASE, bot, {v});
    call_v(e, vfn(e, v, 8), v, {});
    for (const TurretProp& p : kTurretProps) {
        const u32 val = p.type == 3 ? (u32)e.r8(bot + p.off) : (p.type == 6 ? bot + p.off : e.r32(bot + p.off));
        call_v(e, vfn(e, v, 0xC), v, {0u, p.key, p.type, val});
    }
}

// ================================================================== fn 213 0x9030C0 GunBot_BallisticAimAndFireTick (this, f dt; ret 4)
// Diem ngam qua 0x901C20 (dist ghi vao o doi so dt cua exe); goc 0x8FDAF0 + bu [58h]/[5Ch]; pitch am -> 0 (muc tieu
// kind 0Fh) hoac giam nua phan duoi -0.02. Ban khi [cls+58h] < d < [cls+60h], lech < 1 do ca 2 truc, khong cam
// ([3F0h]+634h bit 0). Tail: gun->vt[1E8h](dword o doi so: byte thap = co, 3 byte tren = rac float).
template <class R, class E> inline u32 gunbot_ballistic_argument(E& e, u32 bot, float dt) {
    const u32 unit = e.r32(bot + 0x50);
    u32 c = 0;
    if (unit != 0 && vt5c(e, unit, 5)) c = unit;
    const u32 mk = e.local_mark();
    const u32 AIM = e.local(16), DIST = e.local(16), Nl = e.local(16), ANG = e.local(16);
    e.wf(DIST, dt);
    const u32 g = e.r32(bot + 0x68);
    if (e.r8(e.r32(g + 0x3F4) + 0x95) != 0 && c != 0) {
        const u32 cls = e.r32(e.r32(g + 0x3F8) + 0x34);
        const u32 V = e.local(16);
        const u32 vel = call_i(e, vfn(e, c, 0x34), c, {V});
        const u32 tgt = call_i(e, vfn(e, bot, 0x44), bot, {});
        const u32 spd = fc32(e, cls + 0x50);
        const u32 gg = e.r32(bot + 0x68);
        pose_refresh(e, gg);
        call_fc(e, X_GUNBOT_INTERCEPT_SOLUTION, gg + 0xFC, tgt, {spd, vel, AIM, DIST});
    } else {
        const u32 cls = e.r32(e.r32(g + 0x3F8) + 0x34);
        pose_refresh(e, g);
        const u32 tgt = call_i(e, vfn(e, bot, 0x44), bot, {});
        call_fc(e, X_GUNBOT_INTERCEPT_SOLUTION, g + 0xFC, tgt, {fc32(e, cls + 0x50), G_ZERO_V3, AIM, DIST});
    }
    const u32 node = e.r32(e.r32(bot + 0x68) + 0x3CC);
    if ((e.r8(node + 0x5C) & 2) == 0) call_v(e, X_NODE_REFRESH_WORLD, node, {});
    v3_store(e, Nl, v3_load(e, node + 0x120));
    const u32 u = e.r32(e.r32(bot + 0x68) + 0x3F0);
    const u32 minv = call_i(e, X_POSE_AFFINE_INVERSE, u, {});
    call_fc(e, X_GUNBOT_DIR_TO_ANGLES, AIM, Nl, {minv, ANG}, RET_VOID);
    const float yaw = e.rf(bot + 0x58) + e.rf(ANG);
    float pitch = e.rf(bot + 0x5C) + e.rf(ANG + 4);
    if (0.0f > pitch) {
        const u32 t = call_i(e, vfn(e, bot, 0x44), bot, {});
        if (vt5c(e, t, 0xF)) pitch = 0.0f;
        else if (-0.0199999996f > pitch)
            pitch = (float)((R)pitch - ((R)0.019999999552965164 + (R)pitch) * (R)0.5);
    }
    call_i(e, X_TURNING_GUN_SET_TARGET, e.r32(bot + 0x68), {x87_fcopy(bitsf(yaw)), x87_fcopy(bitsf(pitch))});
    const u32 g2 = e.r32(bot + 0x68);
    if (e.rf(g2 + 0x474) > e.rf(bot + 0x64)) call_v(e, X_AAFLAK_ROLL_ERROR, bot, {});
    const u32 g3 = e.r32(bot + 0x68);
    const u32 cls = e.r32(e.r32(g3 + 0x3F8) + 0x34);
    const float d = e.rf(DIST);
    u32 slot = e.r32(DIST);
    u32 flag = 0;
    if (d > e.rf(cls + 0x58) && e.rf(cls + 0x60) > d) {
        const float a = fabs_bits(sub_wrapped_438b10(e.rf(g3 + 0x480), yaw));
        slot = bitsf(a);
        if (0.0174532924f > a) {
            const u32 g4 = e.r32(bot + 0x68);
            const float b = fabs_bits(sub_wrapped_438b10(e.rf(g4 + 0x484), pitch));
            slot = bitsf(b);
            if (0.0174532924f > b) {
                const u32 o = e.r32(e.r32(bot + 0x68) + 0x3F0);
                flag = (o != 0 && (e.r8(o + 0x634) & 1) != 0) ? 0u : 1u;
            }
        }
    }
    e.local_release(mk);
    const u32 t = call_i(e, vfn(e, bot, 0x44), bot, {});
    if (t != 0) vt5c(e, t, 2);
    return (slot & 0xFFFFFF00u) | flag;
}
template <class R, class E> inline void gunbot_ballistic_aim_fire_tick_t(E& e, u32 bot, float dt) {
    gunbot_validate_cmd_target(e, bot);
    call_v(e, X_GUNBOT_IDLE_REST_TIMER, bot, {bitsf(dt), e.r32(bot + 0x68)});
    if (!gunbot_slot_ok(e, bot)) return;
    if (e.r32(bot + 0x68) == 0) return;
    if (call_i(e, vfn(e, bot, 0x44), bot, {}) == 0) return;
    const u32 argument = gunbot_ballistic_argument<R>(e, bot, dt);
    const u32 g5 = e.r32(bot + 0x68);
    call_v(e, vfn(e, g5, 0x1E8), g5, {argument});
}
template <class E> inline void gunbot_ballistic_aim_fire_tick_9030c0(E& e, u32 bot, float dt) {
    if (pc_mode() == PC53) gunbot_ballistic_aim_fire_tick_t<double>(e, bot, dt);
    else gunbot_ballistic_aim_fire_tick_t<float>(e, bot, dt);
}

// ================================================================== fn 214 0x9F9FC0 BotTaskGun_SetAimSticks (this, V2* st, f dt; ret 8)
// Can xoay ngang/doc = sign(s) * min(|8s| / (k*k/c), [gioi han theo toc do quay tu (stick - stick truoc)/dt], 1).
template <class R, class E> inline void bottask_gun_set_aim_sticks_t(E& e, u32 t, u32 st, float dt) {
    const u32 pil = e.r32(t);
    const u32 P = e.r32(e.r32(pil + 0x2F4) + 0x538);
    const float a = e.rf(P + 0x1AC);
    const float r1c = (float)((R)a / (R)e.rf(P + 0x1C0));
    const float b = e.rf(P + 0x1B0);
    const float r18 = (float)((R)b / (R)e.rf(P + 0x1C4));
    const float s0 = e.rf(st);
    float L24 = 1.0f, L20 = 1.0f;
    const float x = (float)((R)s0 * (R)8.0);
    const float ax = (x > 0.0f) ? x : neg0(x);
    const float y = (float)((R)ax / ((R)b * (R)r18));
    const float m1 = (y > 1.0f) ? 1.0f : y;
    const float s1 = e.rf(st + 4);
    const float x2 = (float)((R)s1 * (R)8.0);
    const float ax2 = (x2 > 0.0f) ? x2 : neg0(x2);
    const float y2 = (float)((R)ax2 / ((R)a * (R)r1c));
    const float m2 = (y2 > 1.0f) ? 1.0f : y2;
    if (e.r8(t + 0x4A) != 0) {
        const float d0 = e.rf(t + 0x54) - s0;
        const float s1b = e.rf(st + 4);
        const float d1 = e.rf(t + 0x58) - s1b;
        const float v0 = (float)((R)d0 / (R)dt);
        const float v1 = (float)((R)d1 / (R)dt);
        const float q1 = (float)((R)s1b / (R)v1);
        const float q0 = (float)((R)s0 / (R)v0);
        const R k = (R)0.3499999940395355;
        if (q1 > 0.0f) L24 = (float)(k * ((R)q1 / (R)r1c));
        if (q0 > 0.0f) L20 = (float)(k * ((R)q0 / (R)r18));
    }
    const float A2 = (m2 > L24) ? L24 : m2;
    const float s1c = e.rf(st + 4);
    const i32 sg1 = (0.0f > s1c) ? -1 : ((s1c > 0.0f) ? 1 : 0);
    const float v24 = (float)((R)sg1 * (R)A2);
    const float A3 = (m1 > L20) ? L20 : m1;
    const i32 sg0 = (0.0f > s0) ? -1 : ((s0 > 0.0f) ? 1 : 0);
    const float v0 = (float)((R)sg0 * (R)A3);
    e.w8(pil + 0x2A4, 1);
    e.wf(pil + 0x2A0, v24);
    e.w32(pil + 0x2D4, 0);
    const u32 q = e.r32(t) + 4;
    e.w8(q + 0x288, 1);
    e.wf(q + 0x284, v0);
    e.w32(q + 0x2D4, 0);
}
template <class E> inline void bottask_gun_set_aim_sticks_9f9fc0(E& e, u32 t, u32 st, float dt) {
    if (pc_mode() == PC53) bottask_gun_set_aim_sticks_t<double>(e, t, st, dt);
    else bottask_gun_set_aim_sticks_t<float>(e, t, st, dt);
}

// ================================================================== fn 215 0x9FC7C0 BotTaskGun_Tick (this, f dt; ret 4)
template <class R, class E> inline void bottask_gun_tick_t(E& e, u32 t, float dt) {
    const float a50 = e.rf(t + 0x50);
    const float c4c = e.rf(t + 0x4C);
    e.wf(t + 0x50, (float)((R)a50 - (R)dt));
    if (c4c >= 0.0f) e.wf(t + 0x4C, (float)((R)c4c - (R)dt));
    const u32 pil = e.r32(t);
    e.wf(t + 0x44, 999999.0f);
    e.w32(t + 0x74, 0);
    e.w8(t + 0x49, 0);
    e.w8(t + 0x48, 0);
    if (pil == 0) return;
    const u32 unit = e.r32(pil + 0x2F4);
    if (unit == 0) return;
    u8 L35 = 0;
    float L20 = 0.0f, L1c = 0.0f;
    const u32 mk = e.local_mark();
    const u32 STK = e.local(16);
    if (e.rf(t + 0x68) == 0.0f && e.rf(t + 0x6C) == 0.0f && e.rf(t + 0x70) == 0.0f) {
        pose_refresh(e, unit);
        e.w32(t + 0x68, fc32(e, unit + 0xCC + 0x20));
        e.w32(t + 0x6C, fc32(e, unit + 0xCC + 0x24));
        e.w32(t + 0x70, fc32(e, unit + 0xCC + 0x28));
    }
    const float t28 = e.rf(t + 0x28);
    if (1.0f > t28 && e.rf(t + 0x30) > 0.0f && e.rf(t + 0x2C) > 0.0f) {
        const float L30 = (float)((R)e.rf(t + 0x40) * (R)1.25);
        const float L28 = max_by_ref_415550(e.rf(t + 0x2C), L30);
        const float k = (float)((R)e.rf(t + 0x34) * (R)0.30000001192092896);
        const u32 tgt = call_i(e, X_UNIT_FIND_GUN_TARGET, unit,
                               {x87_fcopy(bitsf(L28)), fc32(e, t + 0x38), fc32(e, t + 0x30), x87_fcopy(bitsf(k)),
                                x87_fcopy(bitsf(t28)), 0u, 0u});
        e.w32(t + 0x74, tgt);
        if (tgt != 0 && (call_i(e, X_UNIT_ALIVE_VISIBLE, tgt, {}) & 0xFF) != 0) {
            const u32 Lc = e.local(16);
            for (int it = 0; it < 2; ++it) {
                V3 bpos;
                if (it == 0) {
                    pose_refresh(e, tgt);
                    bpos = v3_load(e, tgt + 0xFC);
                } else {
                    bpos = v3_load(e, t + 0x5C);
                }
                pose_refresh(e, unit);
                const V3 dv{e.rf(unit + 0xFC) - bpos.x, e.rf(unit + 0x100) - bpos.y, e.rf(unit + 0x104) - bpos.z};
                v3_store(e, Lc, dv);
                const float len = len_thr_t<R>(dv.x, dv.y, dv.z);
                const u32 tv = e.r32(t + 0x74);
                const u32 fn48 = vfn(e, tv, 0x48);
                const double sp = call_d(e, X_UNIT_MIN_K21_SPEED, unit, {});
                const float tt = (float)((double)len / sp);
                const u32 r = call_i(e, fn48, e.r32(t + 0x74), {Lc, x87_fcopy(bitsf(tt))});
                e.w32(t + 0x5C, fc32(e, r));
                e.w32(t + 0x60, fc32(e, r + 4));
                e.w32(t + 0x64, fc32(e, r + 8));
            }
        } else {
            e.w32(t + 0x74, 0);
        }
    }
    bool to_exit = false;
    if (e.r32(t + 0x74) != 0) {
        e.wf(t + 0x4C, -1.0f);
    } else if (!(e.rf(t + 0x28) > 0.0f) && !(e.rf(t + 0x4C) > 0.0f)) {
        to_exit = true;
    } else if (e.rf(t + 0x28) > 0.0f) {
        e.wf(t + 0x4C, -1.0f);
    } else {
        e.wf(t + 0x28, 0.100000001f);
        u32 src = unit;
        const u32 cr = e.r32(unit + 0x9D4);
        if (cr != 0) src = e.r32(cr + 0x3D0);
        const float d = e.rf(t + 0x34);
        const float ox = (float)((R)d * (R)e.rf(src + 0x94));
        const float oy = (float)((R)e.rf(src + 0x98) * (R)d);
        const float oz = (float)((R)d * (R)e.rf(src + 0x9C));
        pose_refresh(e, src);
        e.wf(t + 0x5C, e.rf(src + 0xFC) + ox);
        e.wf(t + 0x60, e.rf(src + 0x100) + oy);
        e.wf(t + 0x64, e.rf(src + 0x104) + oz);
    }
    while (!to_exit) {
        pose_refresh(e, unit);
        const float Lc = e.rf(t + 0x5C) - e.rf(unit + 0xFC);
        const float L8 = e.rf(t + 0x60) - e.rf(unit + 0x100);
        const float L4 = e.rf(t + 0x64) - e.rf(unit + 0x104);
        const float len = len_thr_t<R>(Lc, L8, L4);
        e.wf(t + 0x44, len);
        if (!(len > 1.0f)) break;
        const float L28b = (float)((R)e.rf(t + 0x34) + (R)200.0);
        const float mx = max_by_ref_415550(e.rf(t + 0x30), L28b);
        if (!(mx > len)) break;
        const float ux = (float)((R)Lc / (R)len), uy = (float)((R)L8 / (R)len), uz = (float)((R)L4 / (R)len);
        const float dot = (float)(((R)e.rf(t + 0x6C) * (R)uy + (R)e.rf(t + 0x68) * (R)ux) + (R)e.rf(t + 0x70) * (R)uz);
        const float omd = (float)((R)1.0 - (R)dot);
        const u32 minv = call_i(e, X_POSE_AFFINE_INVERSE, unit, {});
        const V3 loc = transform_point_4142e0(e, v3_load(e, t + 0x5C), minv);
        const float h = len2_cutoff_414c60<R>(loc.x, loc.y);
        float L30 = e.rf(t + 0x3C);
        if (e.r32(t + 0x74) != 0) L30 = (float)((R)L30 / (R)1.7999999523162842);
        const float c4c2 = e.rf(t + 0x4C);
        u32 bl;
        if (c4c2 > 0.0f) bl = 1;
        else if (!((R)e.rf(t + 0x38) * (R)len > (R)h)) bl = 0;
        else if (!(loc.z > 1.0f)) bl = 0;
        else if (!(e.rf(t + 0x34) > loc.z)) bl = 0;
        else if (h > L30) bl = 1;
        else {
            const float p = (float)((R)e.rf(t + 0xC) * (R)e.rf(t + 8));
            const R q = (R)p * (R)len;
            bl = ((R)h > q + q) ? 1u : 0u;
        }
        if (e.rf(t + 0x40) > omd && c4c2 <= 0.0f) {
            L20 = (float)((R)loc.x / (R)len);
            L1c = (float)((R)loc.y / (R)len);
            call_v(e, X_BOTTASKGUN_AIM_WANDER, t + 4, {bitsf(dt)});
            const u32 pp = e.r32(t);
            bool alt = (pp == 0);
            if (!alt) {
                const u32 uu = e.r32(pp + 0x2F4);
                alt = (uu == 0) || !vt5c(e, uu, 0x13);
            }
            float xv;
            if (alt) {
                L20 = (float)((R)L20 + (R)e.rf(t + 0x20));
                xv = e.rf(t + 0x24);
            } else {
                bool use64c = false;
                const u32 tv2 = e.r32(t + 0x74);
                if (tv2 != 0) {
                    const u32 arr = e.r32(tv2 + 0xDF4);
                    if (arr != 0 && 1.0f > e.rf(arr + (u32)e.r16(G_F876B8) * 28u + 0x9C)) use64c = true;
                }
                const u32 T = call_i(e, X_GAME_TUNING, 0, {});
                const float gg = e.rf(T + (use64c ? 0x64Cu : 0x648u));
                const float w20 = (float)((R)e.rf(t + 0x20) / (R)gg);
                const float w24 = (float)((R)e.rf(t + 0x24) / (R)gg);
                L20 = (float)((R)w20 + (R)L20);
                xv = w24;
            }
            L1c = (float)((R)xv + (R)L1c);
            e.wf(STK, L20);
            e.wf(STK + 4, L1c);
            call_v(e, X_BOTTASKGUN_SET_STICKS, t, {STK, bitsf(dt)});
            e.w8(t + 0x49, 1);
            L35 = 1;
        }
        if (bl == 0) break;
        if ((call_i(e, X_UNIT_GUN_FIRE_BLOCKED, unit, {}) & 0xFF) != 0) break;
        if ((call_i(e, X_UNIT_FRIENDLY_IN_LOF, unit, {}) & 0xFF) != 0) {
            if (e.r8(t + 0x49) == 0) break;
            L1c = (float)((R)L1c + (R)0.25);
            e.w8(t + 0x4A, 0);
            L35 = 0;
            e.wf(STK, L20);
            e.wf(STK + 4, L1c);
            call_v(e, X_BOTTASKGUN_SET_STICKS, t, {STK, bitsf(dt)});
            break;
        }
        if (e.r8(t + 0x4B) != 0 || 0.0f > e.rf(t + 0x50)) {
            e.w8(t + 0x48, 1);
            e.w8(e.r32(t) + 0x2E0, 1);
        }
        break;
    }
    e.local_release(mk);
    e.w8(t + 0x4A, L35);
    if (L35 != 0) {
        e.wf(t + 0x54, L20);
        e.wf(t + 0x58, L1c);
    }
    e.wf(t + 0x28, -1.0f);
    e.wf(t + 0x70, 0.0f);
    e.wf(t + 0x6C, 0.0f);
    e.wf(t + 0x68, 0.0f);
    e.wf(t + 0x40, 0.0f);
    u32 lo, hi;
    if (e.r8(t + 0x4B) != 0) {
        if (!(0.0f > e.rf(t + 0x50))) return;
        e.w8(t + 0x4B, 0);
        hi = fc32(e, call_i(e, X_PILOT_ROBOTS_ROW, e.r32(t), {}) + 0x240);
        lo = fc32(e, call_i(e, X_PILOT_ROBOTS_ROW, e.r32(t), {}) + 0x23C);
    } else {
        if (!(0.0f > e.rf(t + 0x50))) return;
        if (e.r8(t + 0x48) == 0) return;
        e.w8(t + 0x4B, 1);
        hi = fc32(e, call_i(e, X_PILOT_ROBOTS_ROW, e.r32(t), {}) + 0x238);
        lo = fc32(e, call_i(e, X_PILOT_ROBOTS_ROW, e.r32(t), {}) + 0x234);
    }
    e.wf(t + 0x50, (float)rnd(e, lo, hi));
}
template <class E> inline void bottask_gun_tick_9fc7c0(E& e, u32 t, float dt) {
    if (pc_mode() == PC53) bottask_gun_tick_t<double>(e, t, dt);
    else bottask_gun_tick_t<float>(e, t, dt);
}

// ================================================================== fn 216 0x9F5DA0 WeaponDirector_AutoTargetTick (this, f dt; ret 4)
template <class R, class E> inline void wd_autotarget_tick_t(E& e, u32 o, float dt) {
    const float L = e.rf(o + 0x38);
    if (!(dt >= L)) {
        e.wf(o + 0x38, (float)((R)L - (R)dt));
        return;
    }
    e.wf(o + 0x38, (float)((R)L + ((R)e.rf(o + 0x34) - (R)dt)));
    if ((call_i(e, X_UNIT_IS_FORMATION_FOLLOWER, e.r32(o + 8), {}) & 0xFF) != 0) {
        const u32 g = e.r32(e.r32(o + 0xC) + 0x54);
        if (g == 0 || g == G_WD_NO_GROUP) return;
        call_v(e, X_UNITGROUP_RELEASE_MEMBER, e.r32(o + 8), {0u});
        return;
    }
    if (e.r8(e.r32(o + 8) + 0x184) != 0) return;
    const bool en = (call_i(e, X_WD_AUTOTARGET_ENABLED, o, {}) & 0xFF) != 0;
    if (!en) {
        const u32 wd = e.r32(o + 0xC);
        if (e.r32(wd + 0x30) != 2) return;
        call_v(e, X_WD_RAISE_OVERRIDE_STAGE, wd, {2u});
        return;
    }
    const u32 mk = e.local_mark();
    const u32 tmp = e.local(0x18);   // command target: 465080 writes 18h bytes
    u32 wd = e.r32(o + 0xC);
    const u32 ebx = call_i(e, vfn(e, wd, 0x2C), wd, {});
    u32 edi = 0;
    bool have = false;
    if (ebx != 0 && e.r8(e.r32(o + 0xC) + 0x23C) != 0) {
        const u32 ct = call_i(e, X_CMDTARGET_FROM_ENTITY, tmp, {ebx, bitsf(0.0f)});
        if ((call_i(e, X_WD_CMD_ACCEPTS_TARGET, e.r32(o + 0xC), {G_WD_SLOT, ct}) & 0xFF) != 0) {
            edi = ebx;
            have = true;
        }
    }
    if (!have) {
        if (e.r32(e.r32(o + 0xC) + 0x30) != 2) e.w32(o + 0x3C, kFltMaxBits);
        call_v(e, X_AUTOTARGET_SCAN_PARTY, o + 0x10, {});
        edi = e.r32(o + 0x28);
        if (edi == 0) { e.local_release(mk); return; }
        const u32 a = fc32(e, o + 0x2C);
        const u32 b = fc32(e, o + 0x3C);
        if ((call_i(e, X_AUTOTARGET_SWITCH_ALLOWED, 0, {a, b}) & 0xFF) == 0) { e.local_release(mk); return; }
        e.w32(o + 0x3C, x87_fcopy(a));
    }
    if (edi == call_i(e, X_CMDTARGET_RESOLVE, e.r32(o + 0xC) + 0x18C, {})) { e.local_release(mk); return; }
    if ((call_i(e, X_WD_ACCEPTS_NEW_TARGET, e.r32(o + 0xC), {}) & 0xFF) == 0) { e.local_release(mk); return; }
    if (e.r8(o + 0x30) != 0) {
        const u32 ct = call_i(e, X_CMDTARGET_FROM_ENTITY, tmp, {edi, bitsf(0.0f)});
        call_v(e, X_WD_SEND_OVERRIDE_CMD, e.r32(o + 0xC), {G_WD_SLOT, ct});
    }
    e.local_release(mk);
    bool set = false;
    if (ebx != edi) {
        wd = e.r32(o + 0xC);
        if (call_i(e, vfn(e, wd, 0x2C), wd, {}) == 0) set = true;
    }
    if (!set && e.r8(e.r32(o + 0xC) + 0x23C) != 0) return;
    call_v(e, X_WD_SET_FIRE_TARGET, e.r32(o + 0xC), {edi, 0u});
}
template <class E> inline void wd_autotarget_tick_9f5da0(E& e, u32 o, float dt) {
    if (pc_mode() == PC53) wd_autotarget_tick_t<double>(e, o, dt);
    else wd_autotarget_tick_t<float>(e, o, dt);
}

// ------------------------------------------------------------------ dispatch harness
template <class E>
inline int weapon_call_more5(int fn, E& e, u32 self, const u32* a, int n, u32* eax, float* st0) {
    auto U = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(U(i)); };
    (void)st0;
    switch (fn) {
    case 204: rocket_goaway_enter_7b5f10(e, self); return 0;
    case 205: rocket_attack_run_tick_7b4f60(e, self, F(0)); return 0;
    case 206: rocket_go_towards_tick_7b4980(e, self, F(0)); return 0;
    case 207: rocket_goaway_tick_7b6240(e, self, F(0)); return 0;
    case 208: gunbot_depth_charge_tick_8fc080(e, self, F(0)); return 0;
    case 209: *eax = gunbot_turning_ship_lead_902290(e, self, U(0), U(1), U(2), U(3), U(4), U(5)); return 0;
    case 210: gunbot_turret_aim_fire_tick_8ffa20(e, self, F(0)); return 0;
    case 211: gunbot_read_props_turret_8feac0(e, self, U(0)); return 0;
    case 212: gunbot_write_props_turret_8fecf0(e, self, U(0)); return 0;
    case 213: gunbot_ballistic_aim_fire_tick_9030c0(e, self, F(0)); return 0;
    case 214: bottask_gun_set_aim_sticks_9f9fc0(e, self, U(0), F(1)); return 0;
    case 215: bottask_gun_tick_9fc7c0(e, self, F(0)); return 0;
    case 216: wd_autotarget_tick_9f5da0(e, self, F(0)); return 0;
    default: return 1;
    }
}

}}  // namespace weapon::w5e
