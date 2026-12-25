// weapon_more3.h - luot 3 (11/12): ham weapon dich tu ma may exe (capstone, asm\<addr>_*.asm), fn 81..
// Quy uoc nhu weapon_more.h: template<class E> tren Env guns (dia chi 32-bit), ham con chua port qua e.call.
// Chuoi phep x87 nhieu buoc khong luu giua chung -> template R (float = PC24, double = PC53).
// CHUA THU TRONG GAME.
#pragma once
#include "weapon_more.h"
#include "../../../shared/ipc/lua_reader_inplace.h"

namespace weapon {

// ------------------------------------------------------------------ la toan nho (luot 3)
// 0x414260 BSP_Vector3f_ScaleTo (ecx = v, out*, float s; ret 8) -> eax = out: out = v * s.
inline V3 scale_to_414260(const V3& v, float s) { return V3{v.x * s, v.y * s, v.z * s}; }
// 0x427E30 BSP_Vector3f_LengthSquared_00427e30 (ecx = v) -> st0 (FSTP dword): (x*x + y*y) + z*z trong thanh ghi.
template <class R>
inline float len_sq_427e30(const V3& v) {
    const R xx = (R)v.x * (R)v.x, yy = (R)v.y * (R)v.y, zz = (R)v.z * (R)v.z;
    return (float)((xx + yy) + zz);
}
// 0x414C60 BSP_Vector2f_LengthWithCutoff (ecx = v2): s = x*x + y*y (FSTP dword); s > 1e-10 ? sqrt(s) : 0.
template <class R>
inline float len2_cutoff_414c60(float x, float y) {
    const float s = (float)((R)x * (R)x + (R)y * (R)y);
    return ((double)s > 1e-10) ? crt_sqrt(s) : 0.0f;
}

// ------------------------------------------------------------------ 0x8FFF20 BSP_GunBot_HeadingAimTick
// thiscall(bot, float dt; ret 4). Bot ngu loi (TorpedoGunBot): bot [34h] cap do sai so, [38h] muc tieu lenh,
// [50h] chuoi don vi (next +3Ch), [58h] ong phong, [5Ch] dong ho (chu ky 0.2 s), [60h] huong loc, [64h] tau ngam,
// [68h] tam ban them.
//  1. Bo muc tieu lenh neu khong con hop le (phe, sau bom chim) -> vt[38h](0). 0x8FBCE0 dong ho nghi.
//  2. Moi 0.2 s: diem chan (0x8FBB00) tu vi tri ong + van toc muc tieu (bo y) + lead [unit+6D4h] * truc z muc tieu.
//     Qua xa (> min(tam)) -> ngung ban. Huong local (0x414E10 nghich dao) -> yaw -> loc 0x85AB50 -> SetTargetAngles.
//  3. Lech < 1 do va vt[1D0h](1): sua yaw theo lech nong (node [3CCh]+110h * do * 2), duyet Recon [unit+54h]
//     (+DDCh): don vi kind 6 khac minh trong 2 km ma duong chay 1 km cat mui tau va toi do truoc -> ngung ban.
//  4. Yaw += +-RNG(bang [E1998Ch][bot+34h]) do; vung cam (0x417940) -> ngung; nguoc lai tao TorpedoShotCommand,
//     vt[1F0h] ban, 0x951FC0 dao do lech loat.
enum : u32 {
    X_PARTY_RELATIVE_TO = ::game::exe::fn::entity::areHostile,         // fastcall(ecx = phe a, edx = phe b) -> eax
    X_GUNBOT_IDLE_REST_TIMER = ::game::exe::fn::crew::rest,    // thiscall(bot, float dt, gun), ret 8
    X_ENTITY_IS_ABOVE_DC_DEPTH = ::game::exe::fn::entity::isAtTorpedoDepth,  // da port (fn 23) - goi qua exe
    X_ENTITY_AS_SHIP_OR_NULL = ::game::exe::fn::weapons::Entity_AsShipOrNull,    // thiscall(ent) -> eax (ket qua bo, chi giu loi goi vt[5Ch](6))
    X_SUB_SHALLOW_ENOUGH = ::game::exe::fn::submarine::tubesCanFire,        // thiscall(sub) -> al
    X_SOLVE_INTERCEPT_POINT = ::game::exe::fn::other::BSP_Math_SolveInterceptPoint,     // fastcall(ecx = &p0, edx = &p1, float v, V3* vel, V3* out) ret 0Ch -> al
    X_POSE_AFFINE_INVERSE = ::game::exe::fn::entity::inverseOf,       // thiscall(ent) -> eax = M44*
    X_SEGMENT_CROSSING_2D = ::game::exe::fn::other::BSP_Math_SegmentCrossing2D,       // fastcall(ecx = a0*, edx = a1*, b0*, b1*, out*) ret 0Ch -> al
    X_RANDOM_NEXT_U32 = ::game::exe::fn::random::bits,           // ecx = kenh (1) -> eax
    X_AVOID_ZONE_MGR = ::game::exe::fn::zones::all,            // () -> eax
    X_AVOID_ZONE_GROUP = ::game::exe::fn::zones::ofKind,          // thiscall(mgr, layer), ret 4 -> eax
    X_AVOID_ZONE_SEG_KEEPS_OUT = ::game::exe::fn::zones::lineIsFree,  // thiscall(grp, V2* a, V2* b), ret 8 -> al
    X_UNIT_FLIP_TORPEDO_SPREAD = ::game::exe::fn::crew::nextTorpedoSpread,  // da port (fn 19) - goi qua exe
    G_TORPEDO_AIM_ERR_TABLE = ::game::exe::var::skills::torpedo,     // con tro bang 20 byte/muc: [+0Ch] lo, [+10h] hi (do)
};

template <class R, class E>
inline void gunbot_heading_aim_tick_t(E& e, u32 bot, float dt) {
    const u32 cmd = bot + 0x38;
    auto vt5c = [&](u32 o, u32 k) { return (call_i(e, vfn(e, o, 0x5C), o, {k}) & 0xFF) != 0; };
    auto clear_target = [&]() { call_v(e, vfn(e, bot, 0x38), bot, {0u}); };
    auto bot_target = [&]() { return call_i(e, vfn(e, bot, 0x44), bot, {}); };
    auto fire_off = [&]() {
        const u32 g = e.r32(bot + 0x58);
        call_v(e, vfn(e, g, 0x1E8), g, {0u});
    };
    // 1. muc tieu lenh
    {
        const u32 obj = call_i(e, X_CMDTARGET_RESOLVE, cmd, {});
        bool keep = false;
        if (obj != 0) {
            const u32 me = e.r32(bot + 0x50);
            if (e.r8(obj + 0x5D) == 0 && me != 0) {
                const u32 up = e.r32(me + 0x3C);
                if (up != 0 && e.r8(up + 0x5D) == 0)
                    keep = call_fc(e, X_PARTY_RELATIVE_TO, e.r32(me + 0x54), e.r32(obj + 0x54), {}) != 0;
            }
        }
        if (!keep) clear_target();
    }
    call_v(e, X_GUNBOT_IDLE_REST_TIMER, bot, {bitsf(dt), e.r32(bot + 0x58)});
    if (call_i(e, X_CMDTARGET_RESOLVE, cmd, {}) != 0) {
        const u32 o = call_i(e, X_CMDTARGET_RESOLVE, cmd, {});
        if (vt5c(o, 8)) {
            u32 d = e.r32(bot + 0x50);
            while (d != 0 && !vt5c(d, 5)) d = e.r32(d + 0x3C);
            const u32 t = call_i(e, X_CMDTARGET_RESOLVE, cmd, {});
            if (t != 0 && vt5c(t, 8) && d != 0 && !vt5c(d, 8) &&
                (call_i(e, X_ENTITY_IS_ABOVE_DC_DEPTH, t, {}) & 0xFF) == 0)
                clear_target();
        }
    }
    {
        const u32 me = e.r32(bot + 0x50);
        const u32 slot = e.r32(me + 0x1AC);
        if (slot != 8 && (call_i(e, X_PARTY_SLOT_AI_HELD, me, {slot}) & 0xFF) == 0) return;
    }
    u32 d = e.r32(bot + 0x50);
    if (d == 0) return;
    while (!vt5c(d, 5)) {
        d = e.r32(d + 0x3C);
        if (d == 0) return;
    }
    if (e.r8(d + 0x184) != 0) return;
    if (e.r32(bot + 0x58) == 0) return;
    if (bot_target() == 0) return;
    if (bot_target() != 0) {
        const u32 t3 = bot_target();
        if (vt5c(t3, 6)) call_i(e, X_ENTITY_AS_SHIP_OR_NULL, bot_target(), {});
    }
    // 2. dong ho 0.2 s
    const float clk = e.rf(bot + 0x5C) - dt;
    e.wf(bot + 0x5C, clk);
    if (clk > 0.0f) return;
    e.wf(bot + 0x5C, 0.200000003f);
    const u32 sub = e.r32(bot + 0x64);
    if (sub != 0 && (call_i(e, X_SUB_SHALLOW_ENOUGH, sub, {}) & 0xFF) == 0) return;

    const u32 gun = e.r32(bot + 0x58);
    pose_refresh(e, gun);   // 0x427EB0
    const float gx = e.rf(gun + 0xFC), gy = e.rf(gun + 0x100), gz = e.rf(gun + 0x104);
    const u32 unit = e.r32(gun + 0x3C);
    const u32 tg = bot_target();
    pose_refresh(e, tg);    // 0x42D7E0 -> M = tg+CCh, hang 3 = vi tri
    const float tx = e.rf(tg + 0xFC), ty = e.rf(tg + 0x100), tz = e.rf(tg + 0x104);
    const float len0 = length_threshold_42b2f0(V3{gx - tx, gy - ty, gz - tz});
    const float lim0 = min_by_ref_415510(e.rf(bot + 0x68) + 100.0f, e.rf(unit + 0x44C) * 1.5f);
    if (len0 > lim0) { fire_off(); return; }

    const u32 mk = e.local_mark();
    const u32 P0 = e.local(16), P1 = e.local(16), VEL = e.local(16), OUT = e.local(16);
    const u32 tv = bot_target();
    const u32 vp = call_i(e, vfn(e, tv, 0x34), tv, {OUT});
    const float vx = e.rf(vp), vz = e.rf(vp + 8);
    const float speed = e.rf(e.r32(e.r32(gun + 0x3F8) + 0x34) + 0xE4);
    v3_store(e, P0, V3{gx, gy, gz});
    v3_store(e, P1, V3{tx, ty, tz});
    v3_store(e, VEL, V3{vx, 0.0f, vz});
    if ((call_fc(e, X_SOLVE_INTERCEPT_POINT, P0, P1, {bitsf(speed), VEL, OUT}) & 0xFF) == 0) {
        call_v(e, vfn(e, gun, 0x1E8), gun, {0u});
        e.local_release(mk);
        return;
    }
    const u32 tm = bot_target();
    pose_refresh(e, tm);
    const float lead = e.rf(unit + 0x6D4);
    const float ax = lead * e.rf(tm + 0xEC) + e.rf(OUT);       // L54
    const float az = e.rf(OUT + 8) + lead * e.rf(tm + 0xF4);   // L64
    V3 dir{ax - gx, 0.0f, az - gz};
    const float len1 = length_threshold_42b2f0(dir);
    const float lim1 = min_by_ref_415510(e.rf(unit + 0x44C), e.rf(bot + 0x68));
    if (len1 > lim1) { fire_off(); e.local_release(mk); return; }
    dir = normalize_floor_42b260(dir);
    const u32 minv = call_i(e, X_POSE_AFFINE_INVERSE, unit, {});
    const V3 loc = normalize_floor_42b260(transform_dir_42d0d0(e, dir, minv, false));
    float yaw = -crt_atan2(loc.x, loc.z);   // 0x521370 (pitch khong dung) + fchs
    const float h = call_f(e, X_TG_FILTER_HEADING, gun, {bitsf(yaw), e.r32(G_TORPEDO_FILTER_ARC)});
    e.wf(bot + 0x60, h);
    if (h == 3.40282347e+38f) { fire_off(); e.local_release(mk); return; }
    call_i(e, X_TURNING_GUN_SET_TARGET, gun, {bitsf(h), bitsf(0.0f)});
    const float d1 = fabs_bits(sub_wrapped_438b10(e.rf(bot + 0x60), e.rf(gun + 0x480)));
    if (!(0.0174532924f > d1)) { fire_off(); e.local_release(mk); return; }
    if ((call_i(e, vfn(e, gun, 0x1D0), gun, {1u}) & 0xFF) == 0) { fire_off(); e.local_release(mk); return; }
    // 3. sua theo lech nong + kiem duong chay
    const float d2 = fabs_bits(sub_wrapped_438b10(e.rf(bot + 0x60), yaw));
    const u32 node = e.r32(gun + 0x3CC);
    if ((e.r8(node + 0x5C) & 2) == 0) call_v(e, X_NODE_REFRESH_WORLD, node, {});
    const float deg = (float)((R)d2 / (R)3.1415927410125732 * (R)180.0);
    const V3 off = scale_to_414260(v3_load(e, node + 0x110), deg);
    const float ox = off.x * 2.0f, oz = 2.0f * off.z;
    const V3 aim = normalize_floor_42b260(V3{ax - (ox + gx), 0.0f, az - (gz + oz)});
    yaw = crt_atan2(aim.x, aim.z);
    const float fx = aim.x * 1000.0f + gx, fz = gz + 1000.0f * aim.z;
    const u32 slot = call_i(e, X_RECON_ENSURE_SLOT, e.r32(unit + 0x54), {});
    const u32 A0 = e.local(8), A1 = e.local(8), B0 = e.local(8), B1 = e.local(8), X = e.local(8), EV = e.local(16);
    e.wf(A0, gx); e.wf(A0 + 4, gz);
    e.wf(A1, fx); e.wf(A1 + 4, fz);
    for (u32 n = e.r32(slot + 0xDDC); n != 0; n = e.r32(n + 4)) {
        const u32 rec = e.r32(n + 8);
        const u32 c = e.r32(rec + 4);
        if (!vt5c(c, 6)) continue;
        const u32 ent = e.r32(rec + 4);
        if (ent == unit) continue;
        pose_refresh(e, ent);
        const V3 dv{gx - e.rf(ent + 0xFC), gy - e.rf(ent + 0x100), gz - e.rf(ent + 0x104)};
        if ((double)len_sq_427e30<R>(dv) > 4000000.0) continue;
        pose_refresh(e, ent);
        const float px = e.rf(ent + 0xFC), pz = e.rf(ent + 0x104);
        const float fa = e.rf(ent + 0x94) * 1000.0f, fb = 1000.0f * e.rf(ent + 0x9C);
        e.wf(B1, fa + px); e.wf(B1 + 4, fb + pz);
        e.wf(B0, px - fa); e.wf(B0 + 4, pz - fb);
        if ((call_fc(e, X_SEGMENT_CROSSING_2D, A0, A1, {B0, B1, X}) & 0xFF) == 0) continue;
        const float cx = e.rf(X), cz = e.rf(X + 4);
        const float dist = len2_cutoff_414c60<R>(cx - gx, cz - gz);
        const u32 v = call_i(e, vfn(e, ent, 0x34), ent, {EV});
        const float t = dist / speed;
        const float ex = (e.rf(v) * t + px) - cx;
        const float ez = (t * e.rf(v + 8) + pz) - cz;
        const float miss = len2_cutoff_414c60<R>(ex, ez);
        const float thr = (float)((R)dist * (R)300.0 / (R)1000.0 + (R)200.0);
        if (thr > miss) { fire_off(); e.local_release(mk); return; }
    }
    // 4. sai so ngau nhien + vung cam + ban
    {
        const u32 ent = e.r32(G_TORPEDO_AIM_ERR_TABLE) + e.r32(bot + 0x34) * 20u;
        const double r = call_d(e, X_RANDOM_UNIFORM, 1u, {e.r32(ent + 0xC), e.r32(ent + 0x10)});
        const u32 bits = call_i(e, X_RANDOM_NEXT_U32, 1u, {});
        const double sg = (bits & 1) ? 1.0 : -1.0;
        R a = (R)(sg * r);
        a = (R)(a * (R)3.1415927410125732);
        a = a / (R)180.0;
        a = a + (R)yaw;
        yaw = (float)a;
    }
    {
        const u32 g3f0 = e.r32(gun + 0x3F0);
        if (g3f0 != 0 && ((e.r32(g3f0 + 0x634) >> 2) & 1u) != 0) { fire_off(); e.local_release(mk); return; }
    }
    const u32 mgr = call_i(e, X_AVOID_ZONE_MGR, 0, {});
    const u32 grp = call_i(e, X_AVOID_ZONE_GROUP, mgr, {5u});
    if (grp != 0) {
        const u32 Pa = e.local(8), Pb = e.local(8);
        e.wf(Pa, gx); e.wf(Pa + 4, gz);
        e.wf(Pb, ax); e.wf(Pb + 4, az);
        if ((call_i(e, X_AVOID_ZONE_SEG_KEEPS_OUT, grp, {Pa, Pb}) & 0xFF) == 0) { fire_off(); e.local_release(mk); return; }
    }
    u32 p = call_i(e, X_OPERATOR_NEW, 0, {0x24u});
    if (p != 0) {
        const float sd = call_f(e, X_GUN_TORPEDO_SWIM_DEPTH, gun, {});
        p = call_i(e, X_TORPEDO_SHOT_CMD_CTOR, p, {bitsf(yaw), bitsf(sd), unit});
    }
    call_v(e, X_GUN_SET_SHOT_COMMAND, gun, {p});
    call_v(e, vfn(e, gun, 0x1F0), gun, {});
    call_v(e, X_UNIT_FLIP_TORPEDO_SPREAD, unit, {});
    e.local_release(mk);
}
template <class E>
inline void gunbot_heading_aim_tick_8fff20(E& e, u32 bot, float dt) {
    if (pc_mode() == PC53) gunbot_heading_aim_tick_t<double>(e, bot, dt);
    else gunbot_heading_aim_tick_t<float>(e, bot, dt);
}

// ================================================================== luot 3, lo 1: ham nho (constructor, HUD nhom vu khi,
// message, danh sach). Dich 1-1 tu asm\<addr>_*.asm.
enum : u32 {
    X_HUD_CLEAR_TIMED_ENTRIES = ::game::exe::fn::weaponGroups::leaveView,     // thiscall(scr) (tail jmp tu 0x548300)
    X_HUD_LAYOUT_SIGHTS_FOR_KIND = ::game::exe::fn::weaponGroups::layoutSights,  // thiscall(scr, kind), ret 4
    X_HUD_SET_UNIT_GROUP_ROLES = ::game::exe::fn::weaponGroups::setUnitGroupRoles,    // thiscall(scr, unit, role), ret 8
    X_UNIT_HAS_WEAPON_GROUP = ::game::exe::fn::unit::hasWeaponGroup,       // thiscall(unit, grp), ret 4 -> al
    G_GUNNERY_DC_CATEGORY_LIST = ::game::exe::var::categories::depthCharges,    // int[], ket thuc khi >= 12
    X_CRT_FREE = ::game::exe::fn::ship::deleteSlot,                    // cdecl(p)
    X_DEVCLASS_RESERVE_SLOTS = ::game::exe::fn::weapons::BSP_DeviceClassRegistry_ReserveSlots,      // thiscall(reg, n), ret 4
    X_SESSION_ROUTE_MESSAGE = ::game::exe::fn::message::sendToHost,       // thiscall(sess, msg*, 7, 0), ret 0Ch
    X_UNIT_TICK_ELEMENT_DESTRUCT = ::game::exe::fn::other::BSP_UnitTickElement_Destruct,  // thiscall(x)
    X_PROJECTILE_SHOT_DESTRUCT = ::game::exe::fn::other::BSP_ProjectileShot_Destruct,    // thiscall(x)
    X_ENTITY_DESTRUCT_BASE = ::game::exe::fn::ship::destructProp,        // thiscall(ent)
    X_BOTTASK_DESCRIBE_AVOID = ::game::exe::fn::ai::BSP_BotTask_DescribeAvoidFlags,      // thiscall(task, std::string* out), ret 4 -> eax
    X_BOTSTATE_NAME_OR_UNDEF = ::game::exe::fn::other::BSP_BotStateRegistry_NameOrUndefined,      // thiscall(reg, state), ret 4 -> eax
    X_BOTTASK_BUILD_DEBUG_STR = ::game::exe::fn::ai::BSP_BotTask_BuildDebugString,     // cdecl(out, a, b) -> eax
    X_GUNNERY_TARGET_CLASS_ALLOWED = ::game::exe::fn::weapons::BSP_UnitGunneryAi_TargetClassAllowed,// thiscall(ai, cat, tgt), ret 8 -> al
    X_UNIT_GET_PROP_RECON = ::game::exe::fn::entity::property,         // thiscall(unit, lua, prop), ret 8
    X_LUA_PUSH_INTEGER = ::game::exe::fn::planes::pushNumber,            // thiscall(lua, int), ret 4
    X_BULLETCLASS_GET_OR_CREATE = ::game::exe::fn::weapons::BSP_BulletClass_GetOrCreate,   // thiscall(x)
    X_BOMB_CREATE_MSG_CTOR = ::game::exe::fn::weapons::BSP_SessionMessage_BOMB_CREATE_Construct,        // thiscall(msg, type, cls, ent), ret 0Ch -> eax
    X_ENTITY_SEND_MSG_TO_PEER = ::game::exe::fn::network::BSP_Entity_SendMessageToPeer,     // thiscall(ent, peer, msg), ret 8
    X_NET_ENTITY_CREATE_MSG_DTOR = ::game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct,  // thiscall(msg)
    X_GAMEENTITY_REGISTER_PARENT = ::game::exe::fn::entity::enterWorld,  // thiscall(ent)
    X_UNITLIST_PUSH_BACK = ::game::exe::fn::list::append,          // thiscall(list, unit), ret 4
    X_TURNING_GUN_BASE_CTOR = ::game::exe::fn::weapons::BSP_TurningGunBase_Construct,       // thiscall(gun, a), ret 4
    X_SINGLE_TURNING_GUN_CTOR = ::game::exe::fn::weapons::BSP_SingleTurningGun_Construct,     // thiscall(gun, a), ret 4 (fn 106)
    X_MOVIE_ACTION_CTOR_BASE = ::game::exe::fn::movie::newAction,      // thiscall(act, float), ret 4
    X_CLASS_ENTITY37_CTOR_BASE = ::game::exe::fn::ship::createBuoy,    // thiscall(ent)
    X_BOTTASK_GUN_RESEED_WANDER = ::game::exe::fn::weapons::BSP_BotTaskGun_ReseedAimWander,   // thiscall(x)
    X_AUTOTARGET_SEARCH_INIT = ::game::exe::fn::ai::BSP_AutoTarget_SearchStateInit,      // thiscall(st, n), ret 4
    X_BOMB_PROJECTILE_CTOR = ::game::exe::fn::weapons::BSP_BombProjectile_Construct,        // thiscall(p, a), ret 4
    X_CAMERA_MOVER_CTOR_BASE = ::game::exe::fn::camera::BSP_CameraMover_ConstructBase,      // thiscall(cam)
    X_OPERATOR_NEW2 = ::game::exe::fn::memory::takeBytes,               // cdecl(size) -> eax
    X_MPLANE_BOMBER_CTOR = ::game::exe::fn::weapons::BSP_MPlaneBomber_Construct,          // thiscall(p, a), ret 4 -> eax
    X_UNIT_SET_VEHICLE_CLASS = ::game::exe::fn::unit::setVehicleClass,      // thiscall(unit, cls), ret 4
    X_PTRVEC_RESERVE_6E8150 = ::game::exe::fn::other::BSP_PointerVector_Reserve_006e8150,       // thiscall(vec, n), ret 4
    G_GAME_PTR = ::game::exe::var::theGame,
    G_ORIGIN_V3 = ::game::exe::var::nowhere,                   // 3 float (vector 0 toan cuc)
};

// _stricmp(s, k) == 0 (locale "C", nhu name_is_mesh_holder).
template <class E>
inline bool stricmp_eq(E& e, u32 s, const char* k) {
    for (u32 i = 0;; ++i) {
        u8 a = e.r8(s + i), b = (u8)k[i];
        if (a >= 'A' && a <= 'Z') a = (u8)(a + 32);
        if (b >= 'A' && b <= 'Z') b = (u8)(b + 32);
        if (a != b) return false;
        if (a == 0) return true;
    }
}

// 0x548300 BSP_HudWeaponGroupScreen_UpdateGroupSight (thiscall scr): [40h] != 0 -> theo [44h]:
//   0 -> 0x5464E0, 2 -> LayoutSights(5), 3 -> (2), 4 -> (7), 5 -> (9), 1/khac -> khong.
template <class E> inline void hud_group_update_sight_548300(E& e, u32 s) {
    if (e.r32(s + 0x40) == 0) return;
    switch (e.r32(s + 0x44)) {
    case 0: call_v(e, X_HUD_CLEAR_TIMED_ENTRIES, s, {}); return;
    case 2: call_v(e, X_HUD_LAYOUT_SIGHTS_FOR_KIND, s, {5u}); return;
    case 3: call_v(e, X_HUD_LAYOUT_SIGHTS_FOR_KIND, s, {2u}); return;
    case 4: call_v(e, X_HUD_LAYOUT_SIGHTS_FOR_KIND, s, {7u}); return;
    case 5: call_v(e, X_HUD_LAYOUT_SIGHTS_FOR_KIND, s, {9u}); return;
    default: return;
    }
}
// 0x5452F0 BSP_HudWeaponGroupScreen_HideSlotWidgets (thiscall scr): 25 o widget [5Ch..BFh] (!= 0) -> vt[34h](0);
// roi [C0h], [C4h], [C8h], [CCh] -> vt[34h](0) (khong kiem null).
template <class E> inline void hud_hide_slot_widgets_5452f0(E& e, u32 s) {
    for (u32 i = 0; i < 25; ++i) {
        const u32 w = e.r32(s + 0x5C + 4 * i);
        if (w != 0) call_v(e, vfn(e, w, 0x34), w, {0u});
    }
    for (u32 off = 0xC0; off <= 0xCC; off += 4) {
        const u32 w = e.r32(s + off);
        call_v(e, vfn(e, w, 0x34), w, {0u});
    }
}
// 0x545BD0 BSP_HudWeaponGroupScreen_SetAllGroupRoles (thiscall scr, role; ret 4): moi muc 18h byte cua [20h] (so [24h]):
//   unit [+14h] != 0 -> 0x545410(unit, role).
template <class E> inline void hud_set_all_group_roles_545bd0(E& e, u32 s, u32 role) {
    for (i32 i = 0; i < (i32)e.r32(s + 0x24); ++i) {
        const u32 u = e.r32(e.r32(s + 0x20) + (u32)i * 0x18 + 0x14);
        if (u != 0) call_v(e, X_HUD_SET_UNIT_GROUP_ROLES, s, {u, role});
    }
}
// 0x545B30 BSP_HudWeaponGroupScreen_AnyUnitHasGroup (thiscall scr, grp; ret 4) -> al.
template <class E> inline u8 hud_any_unit_has_group_545b30(E& e, u32 s, u32 grp) {
    for (i32 i = 0; i < (i32)e.r32(s + 0x24); ++i) {
        const u32 u = e.r32(e.r32(s + 0x20) + (u32)i * 0x18 + 0x14);
        if (u != 0 && (call_i(e, X_UNIT_HAS_WEAPON_GROUP, u, {grp}) & 0xFF) != 0) return 1;
    }
    return 0;
}
// 0x861DC0 BSP_UnitGunneryAi_SetDepthChargeGroupAllowed (thiscall ai, bool; ret 4).
template <class E> inline void gunnery_set_dc_group_allowed_861dc0(E& e, u32 ai, u32 on) {
    const u8 dl = (u8)on;
    for (u32 i = 0; (i32)e.r32(G_GUNNERY_DC_CATEGORY_LIST + 4 * i) < 12; ++i)
        e.w32(ai + 0x80 + 4 * e.r32(G_GUNNERY_DC_CATEGORY_LIST + 4 * i), dl ? 3u : 0u);
    e.w8(ai + 0x78, dl);
}
// 0x835AC0 BSP_WeaponDirector_LatchCruiseFields (thiscall wd, float a, b, c; ret 0Ch).
template <class E> inline void wd_latch_cruise_fields_835ac0(E& e, u32 wd, u32 a, u32 b, u32 c) {
    const float fa = fbits(a);
    const float ab = fa > 0.0f ? fa : -0.0f - fa;
    const u8 f = 0.00999999978f > ab ? 1 : 0;
    e.w8(wd + 0x243, f);
    e.w32(wd + 0x244, f ? b : a);
    e.w32(wd + 0x248, c);
}
// 0x955EB0 BSP_GunCategoryList_Clear (thiscall list {count, head, tail}): go nut dau den khi rong (free).
template <class E> inline void gun_category_list_clear_955eb0(E& e, u32 l) {
    while (e.r32(l) != 0) {
        const u32 n = e.r32(l + 4);
        const u32 p = e.r32(n);
        if (p != 0) e.w32(p + 4, e.r32(n + 4));
        else e.w32(l + 4, e.r32(n + 4));
        const u32 q = e.r32(n + 4);
        if (q != 0) e.w32(q, e.r32(n));
        else e.w32(l + 8, e.r32(n));
        e.w32(l, e.r32(l) - 1);
        call_v(e, X_CRT_FREE, 0, {n});
    }
}
// 0x440180 BSP_DeviceClassRegistry_ResizeSlots (thiscall vec {data, size, cap}, n; ret 4): o moi = 0.
template <class E> inline void devclass_resize_slots_440180(E& e, u32 v, u32 n) {
    if ((i32)n > (i32)e.r32(v + 8)) call_v(e, X_DEVCLASS_RESERVE_SLOTS, v, {n});
    for (i32 i = (i32)e.r32(v + 4); i < (i32)n; ++i) {
        const u32 p = e.r32(v) + (u32)i * 4;
        if (p != 0) e.w32(p, 0);
    }
    e.w32(v + 4, n);
}
// 0x71BE80 BSP_WeaponDirector_SetFireStance (thiscall wd, x; ret 4). Exe ghi al vao byte thap cua o doi so / o push
// ecx roi day ca dword (3 byte tren = byte cu) -> giu y nguyen.
template <class E> inline void wd_set_fire_stance_71be80(E& e, u32 wd, u32 x) {
    const u32 r1 = call_i(e, vfn(e, wd, 0x24), wd, {x});
    const u32 r2 = call_i(e, vfn(e, wd, 0x28), wd, {x});
    call_v(e, vfn(e, wd, 0x40), wd, {(x & 0xFFFFFF00u) | (r1 & 0xFFu)});
    call_v(e, vfn(e, wd, 0x44), wd, {(wd & 0xFFFFFF00u) | (r2 & 0xFFu)});
}
// 0x71DFD0 / 0x71E050: message 0x5A (vt 0xCFD9C4, [4] = 1, [18h..1Ch] = 0, [20h] = kind, [24h] = byte doi so)
// -> Session_RouteMessage([wd+34h], &msg, 7, 0).
template <class E> inline void wd_send_kind_msg(E& e, u32 wd, u32 arg, u32 kind) {
    const u32 mk = e.local_mark();
    const u32 m = e.local(0x30);
    call_v(e, X_MSG_BASE_CONSTRUCT, m, {0x5Au});
    e.w16(m + 0x18, 0);
    e.w8(m + 0x1A, 0);
    e.w32(m + 4, 1);
    e.w8(m + 0x1C, 0);
    e.w32(m, ::game::exe::vtable::DirectorSettingMessage);
    e.w32(m + 0x20, kind);
    e.w32(m + 0x24, arg & 0xFF);
    call_v(e, X_SESSION_ROUTE_MESSAGE, e.r32(wd + 0x34), {m, 7u, 0u});
    e.local_release(mk);
}
template <class E> inline void weapon_enable_send_artillery_71dfd0(E& e, u32 wd, u32 a) { wd_send_kind_msg(e, wd, a, 3); }
template <class E> inline void wd_send_subkind4_71e050(E& e, u32 wd, u32 a) { wd_send_kind_msg(e, wd, a, 4); }
// 0x730FB0 BSP_GunAimError_Write (thiscall err, writer; ret 4): writer->vt[0Ch](key, value) 2 lan, doi so theo gia tri
// {0, "type"} {0, "flak"} va {0, "distErr"} {2, float [err+4]}.
template <class E> inline void gun_aim_error_write_730fb0(E& e, u32 err, u32 w) {
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::strings::type, 0u, ::game::exe::var::text::flak});
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::text::distErr, 2u, e.r32(err + 4)});
}
// 0x6E7DE0 BSP_Bullet_Destruct (thiscall b).
template <class E> inline void bullet_destruct_6e7de0(E& e, u32 b) {
    call_v(e, X_UNIT_TICK_ELEMENT_DESTRUCT, b ? b + 0x244 : 0u, {});
    call_v(e, X_PROJECTILE_SHOT_DESTRUCT, b ? b + 0x170 : 0u, {});
    call_v(e, X_ENTITY_DESTRUCT_BASE, b, {});
}
// 0x72BBD0 BSP_GunBot_ConstructBase (thiscall bot, gun; ret 4) -> eax = bot.
template <class E> inline u32 gunbot_construct_base_72bbd0(E& e, u32 o, u32 gun) {
    for (u32 off : {4u, 8u, 0xCu, 0x14u, 0x20u, 0x24u, 0x28u}) e.w32(o + off, 0);
    e.w8(o + 0x10, 0);
    e.w32(o + 0x18, 2);
    e.w8(o + 0x11, 1);
    e.w8(o + 0x2C, 0);
    e.w32(o, ::game::exe::var::rdata::rdata_CFDFA0);
    e.w32(o + 0x1C, ::game::exe::var::rdata::rdata_CFDF88);
    e.w32(o + 0x34, 1);
    e.w32(o + 0x30, gun);
    e.w32(o + 0x40, e.r32(G_ORIGIN_V3));
    e.w32(o + 0x44, e.r32(G_ORIGIN_V3 + 4));
    e.w32(o + 0x48, e.r32(G_ORIGIN_V3 + 8));
    e.w32(o + 0x38, 0);
    e.w32(o + 0x4C, 0);
    e.w32(o + 0x3C, 0);
    e.w32(o + 0x50, 0);
    e.wf(o + 0x54, 999.0f);
    return o;
}
// 0x9B8F80 BSP_BotTaskLevelBomb_Describe (thiscall task, std::string* out; ret 4) -> eax = out.
template <class E> inline u32 bottask_levelbomb_describe_9b8f80(E& e, u32 t, u32 out) {
    const u32 mk = e.local_mark();
    const u32 s = e.local(0x20);
    const u32 a = call_i(e, X_BOTTASK_DESCRIBE_AVOID, t, {s});
    const u32 b = call_i(e, X_BOTSTATE_NAME_OR_UNDEF, t + 0x4D4, {e.r32(t + 0x310)});
    call_i(e, X_BOTTASK_BUILD_DEBUG_STR, 0, {out, a, b});
    if (e.r32(s + 0x18) >= 0x10) call_v(e, X_CRT_FREE, 0, {e.r32(s + 4)});
    e.local_release(mk);
    return out;
}
// 0x8633D0 BSP_UnitGunneryAi_CategoryAcceptsTarget (thiscall ai, cat, tgt; ret 8) -> al.
template <class E> inline u8 gunnery_category_accepts_8633d0(E& e, u32 ai, u32 cat, u32 tgt) {
    if ((call_i(e, X_GUNNERY_TARGET_CLASS_ALLOWED, ai, {cat, tgt}) & 0xFF) == 0) return 0;
    if ((e.r8(ai + cat * 4 + 0x80) & 1) == 0 && (call_i(e, vfn(e, tgt, 0x5C), tgt, {0xFu}) & 0xFF) != 0) return 0;
    if ((e.r8(ai + cat * 4 + 0x80) & 2) == 0 && (call_i(e, vfn(e, tgt, 0x5C), tgt, {0xFu}) & 0xFF) == 0) return 0;
    return 1;
}
// 0x815870 BSP_Ship_GetPropertyTorpedoStock (thiscall ship, lua, prop; ret 8).
template <class E> inline void ship_get_prop_torpedo_stock_815870(E& e, u32 s, u32 lua, u32 prop) {
    call_v(e, X_UNIT_GET_PROP_RECON, s, {lua, prop});
    const u32 nm = e.r32(prop + 4);
    if (nm == 0 || !stricmp_eq(e, nm, "TorpedoStock")) return;
    const i32 st = (i32)e.r32(s + 0x104C);
    if (st >= 0) {
        const u32 n = call_i(e, X_SHIP_COUNT_LOADED_TUBES, s, {});
        call_v(e, X_LUA_PUSH_INTEGER, lua, {n + (u32)st});
    } else {
        call_v(e, X_LUA_PUSH_INTEGER, lua, {(u32)st});
    }
}
// 0x7B91C0 BSP_WeaponController_HasOrdnanceOfKind (thiscall wc, a, kind; ret 8) -> al.
template <class E> inline u8 wc_has_ordnance_of_kind_7b91c0(E& e, u32 wc, u32 a, u32 kind) {
    for (i32 i = 0; i < (i32)e.r32(wc + 0x994); ++i) {
        const u32 o = e.r32(wc + 0x974 + 4 * (u32)i);
        const u32 p = call_i(e, vfn(e, o, 0x220), o, {kind});
        if (p != 0 && (call_i(e, vfn(e, p, 8), p, {a}) & 0xFF) != 0) return 1;
    }
    return 0;
}
// 0x6EAFE0 BSP_BulletClass_AcquireAndFinalise (thiscall slot) -> eax = slot.
// L 12/12 (audit A): the exe keeps edx (class index, e.g. 0x3F from 0x8222DF) and 0x6EA910 reads it ([ecx+edx*4])
template <class E> inline u32 bulletclass_acquire_finalise_6eafe0(E& e, u32 s, u32 edx) {
    call_vd(e, X_BULLETCLASS_GET_OR_CREATE, s, edx, {});
    const u32 c = e.r32(s);
    if (c != 0 && e.r8(c + 0xC8) == 0) {
        call_v(e, vfn(e, c, 0x14), c, {});
        const u32 c2 = e.r32(s);
        call_v(e, vfn(e, c2, 0x10), c2, {});
    }
    return s;
}
// 0x760FD0 BSP_SessionMessage_SHIP_TORPEDOGENERATE_HACK_Construct (thiscall msg) -> eax = msg.
template <class E> inline u32 msg_torpedogenerate_ctor_760fd0(E& e, u32 m) {
    e.w32(m + 8, 0);
    e.w32(m + 0xC, 0);
    e.w8(m + 0x10, 0x9D);
    const u32 g = e.r32(G_GAME_PTR);
    const i32 k = (i32)e.r32(g + 0x18EC);
    e.w32(m + 0x14, (k >= 0 && k <= 7) ? e.r32(g + (u32)k * 4 + 0x18CC) : 0u);
    e.w16(m + 0x18, 0);
    e.w8(m + 0x1A, 0);
    e.w32(m + 4, 1);
    e.w32(m, ::game::exe::var::rdata::rdata_D0339C);
    return m;
}
// 0x6E1640 BSP_BombProjectile_SendCreateMessage (thiscall bomb, peer; ret 4).
template <class E> inline void bomb_send_create_msg_6e1640(E& e, u32 b, u32 peer) {
    const u32 mk = e.local_mark();
    const u32 m = e.local(0x120);
    const u32 r = call_i(e, X_BOMB_CREATE_MSG_CTOR, m, {0xB6u, e.r32(e.r32(b + 0x314) + 0xC), b});
    call_v(e, X_ENTITY_SEND_MSG_TO_PEER, b, {peer, r});
    e.w32(m, ::game::exe::var::rdata::rdata_CF9324);
    call_v(e, X_NET_ENTITY_CREATE_MSG_DTOR, m, {});
    e.local_release(mk);
}
// 0x956450 BSP_PlaneTorpedoBomber_RegisterInWorldLists (thiscall p).
template <class E> inline void plane_torpedo_bomber_register_956450(E& e, u32 p) {
    call_v(e, X_GAMEENTITY_REGISTER_PARENT, p, {});
    for (u32 off : {0x30u, 0x48u, 0x54u, 0xCCu, 0xE4u}) call_v(e, X_UNITLIST_PUSH_BACK, e.r32(p + 0x30) + off, {p});
}
// Ghi bo vtable cua entity (+0, +10h, +24h, +170h, +1E4h, +310h) va id loai [C4h].
template <class E> inline void set_entity_vtables(E& e, u32 o, const u32* vt, u32 kind) {
    e.w32(o, vt[0]);
    e.w32(o + 0x10, vt[1]);
    e.w32(o + 0x24, vt[2]);
    e.w32(o + 0x170, vt[3]);
    e.w32(o + 0x1E4, vt[4]);
    e.w32(o + 0x310, vt[5]);
    (void)kind;
}
// 0x6FDED0 BSP_SingleTurningGun_Construct (thiscall gun, a; ret 4) -> eax.
template <class E> inline u32 single_turning_gun_ctor_6fded0(E& e, u32 g, u32 a) {
    call_v(e, X_TURNING_GUN_BASE_CTOR, g, {a});
    static constexpr u32 vt[6] = {::game::exe::vtable::SingleTurningGun, ::game::exe::vtable::SingleTurningGun_at10, ::game::exe::vtable::SingleTurningGun_at24, ::game::exe::vtable::SingleTurningGun_at170, ::game::exe::vtable::SingleTurningGun_at1E4, ::game::exe::vtable::SingleTurningGun_at310};
    set_entity_vtables(e, g, vt, 0);
    e.w32(g + 0xC4, 0x24);
    return g;
}
// 0x6FDFC0 BSP_DepthChargeLauncher_Construct (thiscall gun, a; ret 4) -> eax.
template <class E> inline u32 depth_charge_launcher_ctor_6fdfc0(E& e, u32 g, u32 a) {
    call_i(e, X_SINGLE_TURNING_GUN_CTOR, g, {a});
    static constexpr u32 vt[6] = {::game::exe::vtable::DepthChargeRack, ::game::exe::vtable::DepthChargeRack_at10, ::game::exe::vtable::DepthChargeRack_at24, ::game::exe::vtable::DepthChargeRack_at170, ::game::exe::vtable::DepthChargeRack_at1E4, ::game::exe::vtable::DepthChargeRack_at310};
    set_entity_vtables(e, g, vt, 0);
    e.w8(g + 0x4D8, 0);
    e.w32(g + 0xC4, 0x27);
    return g;
}
// 0x465FF0 BSP_MovieAction_ForceAAFlak_Construct (thiscall act, float; ret 4) -> eax.
template <class E> inline u32 movie_force_aaflak_ctor_465ff0(E& e, u32 o, u32 f) {
    // fld/fstp dword: SNaN -> QNaN (x87), con lai giu nguyen bit
    if ((f & 0x7F800000u) == 0x7F800000u && (f & 0x7FFFFFu) != 0) f |= 0x400000u;
    call_v(e, X_MOVIE_ACTION_CTOR_BASE, o, {f});
    e.w32(o, ::game::exe::var::text::pUF);
    e.w32(o + 0x10, 0x11);
    return o;
}
// 0x4724D0 BSP_BulletVisualEntity_Construct (thiscall ent) -> eax.
template <class E> inline u32 bullet_visual_entity_ctor_4724d0(E& e, u32 o) {
    call_v(e, X_CLASS_ENTITY37_CTOR_BASE, o, {});
    e.w32(o, ::game::exe::var::rdata::rdata_CE5B90);
    e.w32(o + 0x10, ::game::exe::var::text::P_G);
    e.w32(o + 0x24, ::game::exe::var::rdata::rdata_CE5B70);
    e.w32(o + 0xC4, 0x39);
    return o;
}
// 0x778820 BSP_EntityWeaponDirectorRef_Construct (thiscall ref, ent; ret 4) -> eax: [ref] = ent->vt[114h]().
template <class E> inline u32 entity_wd_ref_ctor_778820(E& e, u32 o, u32 ent) {
    e.w32(o, call_i(e, vfn(e, ent, 0x114), ent, {}));
    return o;
}
// 0x9FAAD0 BSP_BotTaskGun_Construct (thiscall t, owner; ret 4) -> eax.
template <class E> inline u32 bottask_gun_ctor_9faad0(E& e, u32 t, u32 owner) {
    e.w32(t, owner);
    e.wf(t + 4, 0.5f);
    e.wf(t + 8, 0.0199999996f);
    e.w32(t + 0xC, 0);
    call_v(e, X_BOTTASK_GUN_RESEED_WANDER, t + 4, {});
    e.wf(t + 0x28, -1.0f);
    e.w8(t + 0x48, 0);
    e.w8(t + 0x49, 0);
    e.w8(t + 0x4B, 0);
    e.w32(t + 0x74, 0);
    for (u32 off = 0x2C; off <= 0x40; off += 4) e.w32(t + off, 0);
    e.wf(t + 0x44, 999999.0f);
    e.w32(t + 0x4C, 0);
    e.w32(t + 0x50, 0);
    return t;
}
// 0x9F6A20 BSP_WeaponDirector_AutoTargetConstruct (thiscall at, wd; ret 4) -> eax.
template <class E> inline u32 wd_autotarget_ctor_9f6a20(E& e, u32 o, u32 wd) {
    e.w32(o + 4, wd);
    e.w32(o, ::game::exe::var::rdata::rdata_D21B48);
    e.w32(o + 8, e.r32(wd + 0x24C));
    call_v(e, X_AUTOTARGET_SEARCH_INIT, o + 0x10, {e.r32(wd + 0x24C)});
    e.wf(o + 0x34, 1.0f);
    const float r = call_f(e, X_RANDOM_UNIFORM, 1u, {bitsf(0.0f), bitsf(1.0f)});
    e.wf(o + 0x38, -r);
    e.w32(o + 0xC, wd);
    e.wf(o + 0x3C, 3.40282347e+38f);
    return o;
}
// 0x80AB40 BSP_RocketProjectile_Construct (thiscall p, a; ret 4) -> eax.
template <class E> inline u32 rocket_projectile_ctor_80ab40(E& e, u32 p, u32 a) {
    call_v(e, X_BOMB_PROJECTILE_CTOR, p, {a});
    static constexpr u32 vt[6] = {::game::exe::var::rdata::rdata_D090E8, ::game::exe::var::rdata::rdata_D090CC, ::game::exe::var::rdata::rdata_D090C4, ::game::exe::var::rdata::rdata_D090C0, ::game::exe::var::rdata::rdata_D090B8, ::game::exe::var::rdata::rdata_D09078};
    set_entity_vtables(e, p, vt, 0);
    e.w32(p + 0x3E4, ::game::exe::var::rdata::rdata_D09060);
    for (u32 off : {0x46Cu, 0x470u, 0x474u, 0x47Cu}) e.w32(p + off, 0);
    e.w8(p + 0x478, 1);
    e.w32(p + 0x468, ::game::exe::vtable::EntityWatcherB);
    e.w32(p + 0x480, e.r32(G_ORIGIN_V3));
    e.w32(p + 0x484, e.r32(G_ORIGIN_V3 + 4));
    e.w32(p + 0x488, e.r32(G_ORIGIN_V3 + 8));
    e.w32(p + 0x48C, 0);
    e.w8(p + 0x494, 0);
    e.w32(p + 0xC4, 0x33);
    e.w32(p + 0x490, 0);
    return p;
}
// 0x435120 BSP_TorpedoViewCamera_Construct (thiscall cam) -> eax. (Nhanh Observer_Unregister cua exe khong bao gio chay:
// ecx = 0 hang.)
template <class E> inline u32 torpedo_view_camera_ctor_435120(E& e, u32 c) {
    call_v(e, X_CAMERA_MOVER_CTOR_BASE, c, {});
    const u32 s = c + 0x384;
    e.w32(c, ::game::exe::var::text::RC);
    e.w32(c + 0x10, ::game::exe::var::rdata::rdata_CE3E48);
    e.w32(c + 0x24, ::game::exe::var::rdata::rdata_CE3E40);
    e.w32(c + 0x170, ::game::exe::var::rdata::rdata_CE3E28);
    e.w32(s + 4, 0);
    e.w32(s + 8, 0);
    e.w32(s + 0xC, 0);
    e.w32(s + 0x14, 0);
    e.w8(s + 0x10, 1);
    e.w32(s, ::game::exe::vtable::EntityWatcherC);
    return c;
}
// 0x7D7850 BSP_MPlaneBomberClass_Create (thiscall cls, a; ret 4) -> eax = unit moi.
template <class E> inline u32 plane_bomber_class_create_7d7850(E& e, u32 cls, u32 a) {
    u32 p = call_i(e, X_OPERATOR_NEW2, 0, {0xE94u});
    for (u32 i = 0; i < 0xE94; i += 4) e.w32(p + i, 0);   // _memset(p, 0, E94h)
    if (p != 0) p = call_i(e, X_MPLANE_BOMBER_CTOR, p, {a});
    call_v(e, X_UNIT_SET_VEHICLE_CLASS, p, {cls});
    e.w32(p + 0x354, cls);
    return p;
}
// 0x6E8320 BSP_BulletClass_Construct (thiscall c) -> eax.
template <class E> inline u32 bullet_class_ctor_6e8320(E& e, u32 c) {
    e.w32(c, ::game::exe::var::rdata::rdata_CFA138);
    e.w32(c + 4, 1);
    for (u32 off : {0x10u, 0x14u, 0x18u, 0x1Cu, 0x24u, 0x28u, 0x2Cu, 0x30u, 0x34u, 0x38u, 0x3Cu, 0x40u, 0x44u, 0x48u,
                    0xA0u, 0xA4u, 0xA8u, 0x78u, 0x7Cu})
        e.w32(c + off, 0);
    for (u32 off : {0x80u, 0x84u, 0x90u, 0x94u, 0x68u, 0x58u, 0x60u}) e.wf(c + off, 0.0f);
    for (u32 off : {0x88u, 0x8Cu, 0x98u, 0x9Cu, 0x5Cu}) e.wf(c + off, 1.0f);
    e.w8(c + 0xC8, 0);
    e.w8(c + 0x64, 0);
    e.w32(c + 8, 1);
    e.wf(c + 0x54, 3.40282347e+38f);
    return c;
}
// 0x6E86F0 BSP_BulletClassCache_Resize (thiscall vec {data, size, cap} cua RefPtr, n; ret 4): thu nho -> nha RefPtr.
template <class E> inline void bullet_class_cache_resize_6e86f0(E& e, u32 v, u32 n) {
    if ((i32)n > (i32)e.r32(v + 8)) call_v(e, X_PTRVEC_RESERVE_6E8150, v, {n});
    for (i32 i = (i32)e.r32(v + 4); i < (i32)n; ++i) {
        const u32 p = e.r32(v) + (u32)i * 4;
        if (p != 0) e.w32(p, 0);
    }
    while ((i32)n < (i32)e.r32(v + 4)) {
        const u32 k = e.r32(v + 4) - 1;
        e.w32(v + 4, k);
        const u32 slot = e.r32(v) + k * 4;
        const u32 p = e.r32(slot);
        if (p == 0) continue;
        if (call_i(e, e.r32(IAT_INTERLOCKED_DEC), 0, {p + 4}) == 0) call_v(e, vfn(e, p, 0), p, {});
        e.w32(slot, 0);
    }
    e.w32(v + 4, n);
}

// ================================================================== luot 3, lo 2 (fn 116..)
enum : u32 {
    X_TREE_HEAD_ALLOC_A = ::game::exe::fn::other::fn_96BA00,         // thiscall(tree) -> eax = nut dau (sentinel)
    X_TREE_HEAD_ALLOC_B = ::game::exe::fn::other::fn_96BA50,         // thiscall(tree) -> eax
    X_NAMED_CLASS_BASE_CTOR = ::game::exe::fn::other::NamedClassBase_Construct_00489E60,     // thiscall(o)
    X_NATIVE_STRING_RESIZE = ::game::exe::fn::other::BSP_NativeString_Resize,      // thiscall(str, n, 0), ret 8
    G_EMPTY_CSTR = ::game::exe::var::data::data_E18694,
    X_NATIVE_STRING_EQ_CI = ::game::exe::fn::nativeString::equalsCStringInsensitive,       // thiscall(str, const char*), ret 4 -> al
    X_NETENTITY_WRITE_REPL = ::game::exe::fn::other::BSP_NetEntity_WriteReplicationState,      // thiscall(ent, w), ret 4
    X_BULLETBASE_WRITE_STATE = ::game::exe::fn::saved::writeFlight,    // thiscall(bb, w), ret 4
    X_GUN_RECORD_ARRAY_RESIZE = ::game::exe::fn::weapons::BSP_GunRecordArray_Resize,   // thiscall(arr, n), ret 4
    X_CRT_FREE_BF6989 = ::game::exe::fn::crt::free,           // cdecl(p)
    X_DEVICE_CLASS_DESTRUCT = ::game::exe::fn::weapons::BSP_DeviceClass_Destruct,     // thiscall(dc)
    X_TREE_ERASE_RANGE_971910 = ::game::exe::fn::other::fn_971910,   // thiscall(tree, it* out, cont, first, cont, last), ret 14h
    X_TREE_ERASE_RANGE_971840 = ::game::exe::fn::other::fn_971840,   // nhu tren
    X_SIZED_POOL_SINGLETON = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton,      // () -> eax
    X_SIZED_POOL_RETURN = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock,         // thiscall(pool, p, n, 1), ret 0Ch
    X_BIT_WRITE_SDWORD = ::game::exe::fn::other::BSP_BitCursor_WriteSignedDwordBits,          // thiscall(cur, v, nbits), ret 8
    X_ENTITY_HOSTILE_TO_PARTY = ::game::exe::fn::entity::isHostileTo,   // thiscall(party, party2), ret 4 -> al
    X_BULLET_WRITE_STATE = ::game::exe::fn::weapons::BSP_Bullet_WriteState,        // thiscall(b, w), ret 4
    X_OBSERVER_UNREGISTER_PAIR = ::game::exe::fn::entity::watchEnds,  // fastcall(ecx = doi tuong, edx = cap)
    X_OBSERVER_REGISTER_PAIR = ::game::exe::fn::entity::watch,    // fastcall
    X_BOTAPPROACH_TORPEDO_UPDATE = ::game::exe::fn::weapons::BSP_BotApproachTorpedo_Update,// thiscall(ap, float dt), ret 4
    X_BOTSTATE_MOVETO_SET_RANGES = ::game::exe::fn::other::BSP_BotStateMoveTo_SetRanges,// thiscall(st, a, b, c), ret 0Ch
    X_BOTTASK_TORPEDO_TRANSITION = ::game::exe::fn::weapons::BSP_BotTaskTorpedo_TransitionRule,// thiscall(t, float dt), ret 4
    X_BIT_READ_UBYTE = ::game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte,            // thiscall(cur+4, u8*, nbits), ret 8
    X_BIT_READ_WORD = ::game::exe::fn::reader::bits,             // thiscall(cur+4, u16*, nbits), ret 8
    X_BIT_READ_FLOAT_ARRAY = ::game::exe::fn::other::BSP_BitCursor_ReadNumericFloatArray,      // thiscall(cur+4, float*, n, 0, 1, max, nbits), ret 18h
    X_BIT_READ_FLOAT = ::game::exe::fn::reader::float32,            // thiscall(cur+4, float*, 0, 1, max, nbits), ret 14h
    X_MSG_WRITE_EXT_HEADER = ::game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader,      // thiscall(msg, cur), ret 4
    X_TG_WRITE_SNAPSHOT = ::game::exe::fn::weapons::BSP_TurningGun_WriteSnapshotFields,         // thiscall(gun, rec, cur), ret 8 (fn 131)
    X_GUN_IS_AA_KIND = ::game::exe::fn::gun::isAntiAir,            // thiscall(gun) -> al
    X_SETTINGS_WEAPON_HIT_ACC = ::game::exe::fn::weapons::BSP_GameSettings_WeaponHitAccuracy,   // thiscall(set, kind, x, r), ret 0Ch -> st0
};
// x87 fld/fstp dword: SNaN -> QNaN, con lai giu bit.
inline u32 x87_fcopy(u32 f) { return ((f & 0x7F800000u) == 0x7F800000u && (f & 0x7FFFFFu) != 0) ? (f | 0x400000u) : f; }
template <class E> inline void fcopy(E& e, u32 dst, u32 src) { e.w32(dst, x87_fcopy(e.r32(src))); }

// sentinel cay MSVC: [n] = [n+4] = [n+8] = n, co nil (byte off) = 1.
template <class E> inline void tree_init_head(E& e, u32 tree, u32 fn, u32 niloff) {
    const u32 n = call_i(e, fn, tree, {});
    e.w32(tree + 4, n);
    e.w8(n + niloff, 1);
    e.w32(e.r32(tree + 4) + 4, e.r32(tree + 4));
    e.w32(e.r32(tree + 4), e.r32(tree + 4));
    e.w32(e.r32(tree + 4) + 8, e.r32(tree + 4));
    e.w32(tree + 8, 0);
}
// 0x97AEF0 BSP_AmmoTypeSubscription_Construct (thiscall s) -> eax.
template <class E> inline u32 ammo_subscription_ctor_97aef0(E& e, u32 s) {
    e.w32(s + 4, 0);
    e.w32(s + 8, 0);
    e.w32(s, ::game::exe::var::rdata::rdata_D1B70C);
    e.w32(s + 0xC, ::game::exe::var::rdata::rdata_D1B670);
    tree_init_head(e, s + 0x10, X_TREE_HEAD_ALLOC_A, 0xF);
    e.w32(s + 0x1C, ::game::exe::var::rdata::rdata_D1B674);
    tree_init_head(e, s + 0x20, X_TREE_HEAD_ALLOC_B, 0x11);
    return s;
}
// 0x472FF0 BSP_BulletVisualClass_ConstructFromBulletClass (thiscall o, bc; ret 4) -> eax.
template <class E> inline u32 bullet_visual_class_ctor_472ff0(E& e, u32 o, u32 bc) {
    call_v(e, X_NAMED_CLASS_BASE_CTOR, o, {});
    e.w32(o, ::game::exe::var::rdata::rdata_CE5CB4);
    e.w32(o + 0x28, bc);
    u32 s = e.r32(bc + 0x14);
    if (s == 0) s = G_EMPTY_CSTR;
    u32 n = 0;
    while (e.r8(s + n) != 0) ++n;
    const u32 str = o + 4;
    call_v(e, X_NATIVE_STRING_RESIZE, str, {n, 0u});
    const u32 d = e.r32(str + 4);
    if (d != 0) {
        const u32 cnt = e.r32(str);
        // _memcpy cua CRT MSVC xu ly chong lan nhu memmove (chep lui khi d > s)
        if (d > s && d < s + cnt) { for (u32 i = cnt; i-- > 0;) e.w8(d + i, e.r8(s + i)); }
        else { for (u32 i = 0; i < cnt; ++i) e.w8(d + i, e.r8(s + i)); }
    }
    return o;
}
// 0x465570 BSP_MovieAction_ForceAAFlak_Run (thiscall act, unit; ret 4).
template <class E> inline void movie_force_aaflak_run_465570(E& e, u32 act, u32 unit) {
    for (u32 g = e.r32(unit + 0x48); g != 0; g = e.r32(g + 0x44)) {
        if ((call_i(e, vfn(e, g, 0x5C), g, {0x1Eu}) & 0xFF) == 0) continue;
        if ((call_i(e, vfn(e, g, 0x5C), g, {0x20u}) & 0xFF) == 0) continue;
        const u32 k = e.r32(e.r32(g + 0x3F4) + 0x80);
        if (k != 5 && k != 1) continue;
        const float v = e.rf(act + 0x20);
        if ((double)(i32)e.r32(g + 0x38C) == (double)v || v == 0.0f)
            call_v(e, vfn(e, g, 0x1D8), g, {0u, bitsf(0.0f), bitsf(0.0f)});
    }
}
// 0x7B6FB0 BSP_BotTaskRocket_EnterEngagedState (thiscall t): [404h]+370h == 0 -> 5B8h, byte [444h] -> 650h, khac 6E4h.
template <class E> inline void bottask_rocket_enter_engaged_7b6fb0(E& e, u32 t) {
    const u32 st = e.r32(e.r32(t + 0x404) + 0x370) == 0 ? t + 0x5B8 : (e.r8(t + 0x444) != 0 ? t + 0x650 : t + 0x6E4);
    bot_switch_state(e, t, st);
}
// 0x465290 BSP_MovieAction_SetGunFireEnabled_Run (thiscall act, unit; ret 4): ten [act+2Ch] -> xoa bit [unit+634h].
template <class E> inline void movie_set_gunfire_enabled_run_465290(E& e, u32 act, u32 unit) {
    if (unit == 0 || (call_i(e, vfn(e, unit, 0x5C), unit, {5u}) & 0xFF) == 0) return;
    const u32 s = act + 0x2C;
    auto eq = [&](u32 k) { return (call_i(e, X_NATIVE_STRING_EQ_CI, s, {k}) & 0xFF) != 0; };
    if (eq(::game::exe::var::text::All)) { e.w8(unit + 0x634, 0); return; }
    static constexpr u32 names[4] = {::game::exe::var::text::AA_Flak, ::game::exe::var::text::Artillery, ::game::exe::var::text::Torpedo, ::game::exe::var::text::DC};
    static const u32 masks[4] = {uint32_t(-2), uint32_t(-3), uint32_t(-5), uint32_t(-9)};
    for (int i = 0; i < 4; ++i)
        if (eq(names[i])) { e.w32(unit + 0x634, e.r32(unit + 0x634) & masks[i]); return; }
}
// 0x6E0F40 BSP_BombProjectile_WriteState (thiscall b, w; ret 4). Doi so byte (type 3): exe chi ghi byte thap.
template <class E> inline void bomb_write_state_6e0f40(E& e, u32 b, u32 w) {
    call_v(e, X_NETENTITY_WRITE_REPL, b, {w});
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::text::bulletclass, 1u, e.r32(e.r32(b + 0x314) + 0xC)});
    call_v(e, vfn(e, w, 4), w, {0u, ::game::exe::var::text::bomb});
    call_v(e, vfn(e, w, 4), w, {0u, ::game::exe::var::text::bulletBase});
    call_v(e, X_BULLETBASE_WRITE_STATE, b + 0x310, {w});
    call_v(e, vfn(e, w, 8), w, {});
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::text::flying, 3u, (u32)e.r8(b + 0x458)});
    call_v(e, vfn(e, w, 8), w, {});
}
// 0x732F50 BSP_GunClassBase_Destruct (thiscall c).
template <class E> inline void gun_class_base_destruct_732f50(E& e, u32 c) {
    e.w32(c, ::game::exe::vtable::GunClass);
    const u32 p = e.r32(c + 0xC8);
    if (p != 0) {
        if (call_i(e, e.r32(IAT_INTERLOCKED_DEC), 0, {p + 4}) == 0) call_v(e, vfn(e, p, 0), p, {});
        e.w32(c + 0xC8, 0);
    }
    if (e.r32(c + 0xBC) != 0) call_v(e, X_CRT_FREE, 0, {e.r32(c + 0xBC)});
    e.w32(c + 0xBC, 0); e.w32(c + 0xC0, 0); e.w32(c + 0xC4, 0);
    if (e.r32(c + 0x9C) != 0) call_v(e, X_CRT_FREE, 0, {e.r32(c + 0x9C)});
    e.w32(c + 0x9C, 0); e.w32(c + 0xA0, 0); e.w32(c + 0xA4, 0);
    call_v(e, X_GUN_RECORD_ARRAY_RESIZE, c + 0x74, {0u});
    call_v(e, X_CRT_FREE_BF6989, 0, {e.r32(c + 0x74)});
    call_v(e, X_DEVICE_CLASS_DESTRUCT, c, {});
}
// 0x97AFA0 BSP_AmmoTypeSubscription_Destruct (thiscall s): xoa 2 cay (+20h, +10h), tra khoi [8] ([4]+1) ve pool.
template <class E> inline void ammo_subscription_destruct_97afa0(E& e, u32 s) {
    const u32 mk = e.local_mark();
    const u32 it = e.local(8);
    {
        const u32 t = s + 0x20, h = e.r32(s + 0x24);
        call_v(e, X_TREE_ERASE_RANGE_971910, t, {it, t, e.r32(h), t, h});
        call_v(e, X_CRT_FREE, 0, {e.r32(t + 4)});
        e.w32(t + 4, 0); e.w32(t + 8, 0);
    }
    {
        const u32 t = s + 0x10, h = e.r32(s + 0x14);
        call_v(e, X_TREE_ERASE_RANGE_971840, t, {it, t, e.r32(h), t, h});
        call_v(e, X_CRT_FREE, 0, {e.r32(t + 4)});
        e.w32(t + 4, 0); e.w32(t + 8, 0);
    }
    e.w32(s, ::game::exe::var::rdata::subscriptionVtable);
    const u32 blk = e.r32(s + 8);
    if (blk != 0) {
        const u32 pool = call_i(e, X_SIZED_POOL_SINGLETON, 0, {});
        call_v(e, X_SIZED_POOL_RETURN, pool, {blk, e.r32(s + 4) + 1, 1u});
    }
    e.local_release(mk);
}
// 0x954F90 (list {count, head, tail}, node; ret 4) -> eax = nut sau: go node, free.
template <class E> inline u32 list_erase_954f90(E& e, u32 l, u32 n) {
    const u32 p = e.r32(n);
    if (p != 0) e.w32(p + 4, e.r32(n + 4));
    else e.w32(l + 4, e.r32(n + 4));
    const u32 nx = e.r32(n + 4), pv = e.r32(n);
    if (nx != 0) e.w32(nx, pv);
    e.w32(l, e.r32(l) - 1);
    if (nx == 0) e.w32(l + 8, pv);
    call_v(e, X_CRT_FREE, 0, {n});
    return nx;
}
// 0x956BA0 unit_remove_gun (thiscall unit, gun; ret 4): go gun khoi list [424h] va list theo loai [394h + 12*kind].
template <class E> inline void unit_remove_gun_956ba0(E& e, u32 u, u32 gun) {
    if (gun == 0) return;
    for (u32 n = e.r32(u + 0x428); n != 0; n = e.r32(n + 4))
        if (e.r32(n + 8) == gun) { list_erase_954f90(e, u + 0x424, n); break; }
    const u32 k = e.r32(e.r32(gun + 0x3F4) + 0x80);
    const u32 l = u + k * 12 + 0x394;
    for (u32 n = e.r32(l + 4); n != 0; n = e.r32(n + 4))
        if (e.r32(n + 8) == gun) { list_erase_954f90(e, l, n); return; }
}
// 0x761060 BSP_SessionMessage_SHIP_TORPEDOGENERATE_HACK_Write (thiscall msg, cur; ret 4).
template <class E> inline void msg_torpedogenerate_write_761060(E& e, u32 m, u32 c) {
    call_v(e, X_BIT_WRITE_BYTE, c, {(u32)e.r8(m + 0x10), 8u});
    call_v(e, X_BIT_WRITE_WORD, c, {(u32)e.r16(m + 0x18), 0xCu});
    call_v(e, X_BIT_WRITE_BOOL, c, {(u32)e.r8(m + 0x1A)});
    for (u32 off : {0x24u, 0x28u, 0x2Cu, 0x20u})
        call_v(e, X_BIT_WRITE_FLOAT, c, {x87_fcopy(e.r32(m + off)), 0u, 1u, bitsf(3.40282347e+38f), 0x20u});
    call_v(e, X_BIT_WRITE_SDWORD, c, {e.r32(m + 0x1C), 2u});
}
// 0x835F60 BSP_WeaponDirector_ReleaseInvalidFireTarget (thiscall wd).
template <class E> inline void wd_release_invalid_fire_target_835f60(E& e, u32 wd) {
    u32 t = e.r32(wd + 0x238);
    if (t == 0) return;
    if ((call_i(e, vfn(e, t, 0x5C), t, {0x41u}) & 0xFF) != 0) return;
    t = e.r32(wd + 0x238);
    if (e.r8(t + 0x5C) != 0 && e.r8(t + 0x5D) == 0 && e.r8(t + 0x60) == 0 && e.r8(t + 0x5E) == 0 &&
        e.r32(t + 0x54) != e.r32(e.r32(wd + 0x34) + 0x54)) {
        if ((call_i(e, vfn(e, t, 0x5C), t, {0x1Cu}) & 0xFF) != 0) return;
        if ((call_i(e, X_ENTITY_HOSTILE_TO_PARTY, e.r32(wd + 0x34), {e.r32(e.r32(wd + 0x238) + 0x54)}) & 0xFF) != 0) return;
    }
    const u32 mk = e.local_mark();
    const u32 m = e.local(0x30);
    call_v(e, X_MSG_BASE_CONSTRUCT, m, {0x5Eu});
    e.w16(m + 0x18, 0); e.w8(m + 0x1A, 0);
    e.w32(m + 4, 1);
    e.w8(m + 0x1C, 0);
    e.w32(m, ::game::exe::vtable::FireTargetMessage);
    e.w16(m + 0x20, 0); e.w8(m + 0x22, 0); e.w8(m + 0x23, 1);
    call_v(e, X_SESSION_ROUTE_MESSAGE, e.r32(wd + 0x34), {m, 7u, 0u});
    e.local_release(mk);
}
// 0x70C0F0 BSP_FlakBullet_WriteState (thiscall b, w; ret 4).
template <class E> inline void flak_bullet_write_state_70c0f0(E& e, u32 b, u32 w) {
    call_v(e, X_BULLET_WRITE_STATE, b, {w});
    call_v(e, vfn(e, w, 4), w, {0u, ::game::exe::var::text::flakBullet});
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::text::minDist2, 2u, e.r32(b + 0x284)});
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::text::shouldBlast, 3u, (u32)e.r8(b + 0x288)});
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::text::blastDist, 2u, e.r32(b + 0x28C)});
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::text::distErr, 2u, e.r32(b + 0x290)});
    call_v(e, vfn(e, w, 8), w, {});
}
// 0x42FEE0 BSP_TorpedoViewCamera_SetTarget (thiscall cam, tgt; ret 4).
template <class E> inline void torpedo_cam_set_target_42fee0(E& e, u32 c, u32 tgt) {
    const u32 obs = c + 0x384;
    const u32 cur = e.r32(c + 0x398);
    if (cur != tgt) {
        if (cur != 0) call_fc(e, X_OBSERVER_UNREGISTER_PAIR, cur, obs, {}, RET_VOID);
        e.w32(obs + 0x14, tgt);
        if (tgt != 0) call_fc(e, X_OBSERVER_REGISTER_PAIR, tgt, obs, {}, RET_VOID);
    }
    const u32 n = e.r32(e.r32(G_GAME_PTR) + 0x19FC);
    if ((e.r8(n + 0x5C) & 2) == 0) call_v(e, X_NODE_REFRESH_WORLD, n, {});
    for (u32 i = 0; i < 0x40; i += 4) fcopy(e, c + 0x74 + i, n + 0xF0 + i);   // 0x4134F0
    static const u32 src[9] = {0xA4, 0xA8, 0xAC, 0x94, 0x98, 0x9C, 0x84, 0x88, 0x8C};
    for (u32 i = 0; i < 9; ++i) fcopy(e, c + 0x3A8 + 4 * i, c + src[i]);
    const u32 t = e.r32(c + 0x398);
    if (t != 0) {
        pose_refresh(e, t);
        fcopy(e, c + 0x39C, t + 0xFC); fcopy(e, c + 0x3A0, t + 0x100); fcopy(e, c + 0x3A4, t + 0x104);
    } else {
        fcopy(e, c + 0x39C, c + 0xA4); fcopy(e, c + 0x3A0, c + 0xA8); fcopy(e, c + 0x3A4, c + 0xAC);
    }
}
// 0x9D4850 BSP_BotTaskTorpedo_TickArm (thiscall t, float dt; ret 4).
template <class E> inline void bottask_torpedo_tick_arm_9d4850(E& e, u32 t, u32 dtb) {
    const u32 dq = x87_fcopy(dtb);
    const u32 ap = t + 0x3F8;
    e.w32(t + 0x49C, 0xFF);
    call_v(e, X_BOTAPPROACH_TORPEDO_UPDATE, ap, {dq});
    const u32 v = (15.0 > (double)e.rf(ap + 0x134)) ? e.r32(ap + 0x80) : e.r32(ap + 0x7C);
    const u32 sum = bitsf(e.rf(ap + 0x78) + e.rf(ap + 0x74));
    call_v(e, X_BOTSTATE_MOVETO_SET_RANGES, t + 0x544, {sum, sum, x87_fcopy(v)});
    call_v(e, X_BOTTASK_TORPEDO_TRANSITION, t, {dq});
    const u32 st = e.r32(t + 0x310);
    call_v(e, vfn(e, st, 0xC), st, {dq});
    e.w32(t + 0x2E4, e.r32(t + 0x49C));
    if ((i32)e.r32(t + 0x424) <= 0) return;
    const u32 u = e.r32(t + 0x3FC);
    if (u == 0) return;
    if ((call_i(e, vfn(e, u + 0x72C, 0x38), u + 0x72C, {}) & 0xFF) == 0) return;
    const u32 cur = e.r32(t + 0x310);
    if (cur == t + 0x710 || cur == t + 0x6B4 || cur == t + 0x740) return;
    call_v(e, X_UNIT_REQUEST_ORDNANCE_RELEASE, e.r32(t + 0x3FC), {});
    e.w32(t + 0x424, e.r32(t + 0x424) - 1);
}
// 0x7600D0 BSP_SessionMessage_VEHICLE_GUN_CONTROL_Read (thiscall msg, cur; ret 4).
template <class E> inline void vgc_read_7600d0(E& e, u32 m, u32 cur) {
    const u32 c = cur + 4;
    call_v(e, X_BIT_READ_UBYTE, c, {m + 0x10, 8u});
    call_v(e, X_BIT_READ_WORD, c, {m + 0x18, 0xCu});
    call_v(e, X_BIT_READ_BOOL, c, {m + 0x1A});
    call_v(e, X_BIT_READ_DWORD, c, {m + 0x1C, 3u});
    call_v(e, X_BIT_READ_FLOAT_ARRAY, c, {m + 0x20, 3u, 0u, 1u, bitsf(3.40282347e+38f), 0x20u});
    call_v(e, X_BIT_READ_FLOAT, c, {m + 0x2C, 0u, 1u, bitsf(6.30000019f), 0x12u});
    call_v(e, X_BIT_READ_FLOAT, c, {m + 0x30, 0u, 1u, bitsf(6.30000019f), 0x12u});
    call_v(e, X_BIT_READ_BOOL, c, {m + 0x34});
    call_v(e, X_BIT_READ_BOOL, c, {m + 0x35});
    call_v(e, X_BIT_READ_BOOL, c, {m + 0x36});
    if (e.r8(m + 0x36) != 0) call_v(e, X_BIT_READ_WORD, c, {m + 0x38, 0xCu});
}
// 0x814000 BSP_SessionMessage_SHIP_GUNS_SYNC_Write (thiscall msg, cur; ret 4).
template <class E> inline void ship_guns_sync_write_814000(E& e, u32 m, u32 cur) {
    call_v(e, X_MSG_WRITE_EXT_HEADER, m, {cur});
    e.w8(m + 0x22, 0);
    for (u32 g = e.r32(e.r32(m + 0x1C) + 0x48); g != 0; g = e.r32(g + 0x44))
        if ((call_i(e, vfn(e, g, 0x5C), g, {0x22u}) & 0xFF) != 0) e.w8(m + 0x22, (u8)(e.r8(m + 0x22) + 1));
    call_v(e, X_BIT_WRITE_BYTE, cur, {(u32)e.r8(m + 0x22), 8u});
    call_v(e, X_BIT_WRITE_BOOL, cur, {(u32)e.r8(m + 0x20)});
    call_v(e, X_BIT_WRITE_BOOL, cur, {(u32)e.r8(m + 0x21)});
    const u32 bits0 = e.r32(cur + 0xC) + (e.r32(cur + 8) - e.r32(cur)) * 8;
    e.w8(m + 0x40, e.r8(m + 0x20));
    e.w8(m + 0x41, e.r8(m + 0x21));
    for (u32 g = e.r32(e.r32(m + 0x1C) + 0x48); g != 0; g = e.r32(g + 0x44)) {
        if ((call_i(e, vfn(e, g, 0x5C), g, {0x22u}) & 0xFF) == 0) continue;
        call_v(e, X_TG_WRITE_SNAPSHOT, g, {m + 0x24, cur});
        if (e.r8(m + 0x20) == 0) continue;
        const i32 used = (i32)((e.r32(cur + 8) - e.r32(cur)) * 8 - bits0 + e.r32(cur + 0xC));
        if (used > 0xE10) return;
    }
}
// 0x859B10 BSP_TurningGun_WriteSnapshotFields (thiscall gun, rec, cur; ret 8).
template <class E> inline void tg_write_snapshot_859b10(E& e, u32 g, u32 rec, u32 cur) {
    const u32 b = e.r32(g + 0x348);
    const bool has = b != 0 && ((i32)(e.r32(g + 0x34C) - b) >> 2) != 0;
    const u32 l4 = e.r32(g + 0x370);
    e.w32(rec + 0x40, g + 0x4BC);
    e.w32(rec + 0x28, e.r32(g + 0x494));
    e.w32(rec + 0x2C, e.r32(g + 0x498));
    e.w32(rec + 0x20, e.r32(g + 0x488));
    e.w32(rec + 0x24, e.r32(g + 0x48C));
    e.w32(rec + 0x30, e.r32(g + 0x49C));
    wrap_angle_605070(e, rec + 0x20);
    wrap_angle_605070(e, rec + 0x24);
    wrap_angle_605070(e, rec + 0x28);
    wrap_angle_605070(e, rec + 0x2C);
    if (has) { e.w32(rec + 0x38, l4); e.w32(rec + 0x3C, 0); }
    else { e.wf(rec + 0x38, -1.0f); e.wf(rec + 0x3C, -1.0f); }   // xmm0 = -1 con giu khi ghi [3Ch]
    call_v(e, vfn(e, rec, 0x14), rec, {cur});
}
// 0x729A80 BSP_Gun_CanFire (thiscall gun, bool chk; ret 4) -> al.
template <class E> inline u8 gun_can_fire_729a80(E& e, u32 g, u32 chk) {
    if (e.r32(e.r32(g + 0x3F8) + 0x34) == 0) return 0;
    if (e.r8(g + 0x3B8) != 0) return 0;
    if ((i32)e.r32(g + 0x358) > 0) return 0;
    const u8 bl = (u8)chk;
    if (bl != 0 && (e.rf(g + 0x450) > 0.0f || e.rf(g + 0x478) > 0.0f)) return 0;
    const u32 k = e.r32(e.r32(g + 0x3F4) + 0x80);
    if (weapon_kind_is_artillery_6d1e50(k) != 0 && e.rf(e.r32(g + 0x3F0) + 0x6F8) > 0.0f) return 0;
    if (k == 7 && e.rf(e.r32(g + 0x3F0) + 0x6FC) > 0.0f) return 0;
    pose_refresh(e, g);
    if (1.0f > e.rf(g + 0x100)) {
        if ((call_i(e, X_GUN_IS_AA_KIND, g, {}) & 0xFF) != 0) return 0;
        if ((call_i(e, X_GUN_IS_ARTILLERY_KIND, g, {}) & 0xFF) != 0) return 0;
    }
    const i32 n = (i32)e.r32(g + 0x448);
    for (i32 i = 0; i < n; ++i) {
        if (bl == 0) return 1;
        if (0.0f >= e.rf(e.r32(g + 0x414) + 4 * (u32)i)) return 1;
    }
    return 0;
}
// 0x6EB060 BSP_Weapon_HitProbabilityForRange (thiscall w, float range, float x; ret 8) -> st0.
template <class E> inline float weapon_hit_prob_for_range_6eb060(E& e, u32 w, u32 rb, u32 xb) {
    const float m = e.rf(w + 0x60), range = fbits(rb);
    if (range >= m) return 0.0f;
    const float r = range / m;
    u32 kind;
    switch (e.r32(w + 8)) {
    case 4: case 5: case 6: case 7: kind = 3; break;
    case 0xA: kind = 7; break;
    case 0xB: case 0x13: kind = 8; break;
    case 1: case 2: case 3: case 0x10: kind = 1; break;
    default: return 1.0f;
    }
    const u32 gs = call_i(e, X_GAME_SETTINGS, 0, {});
    return call_f(e, X_SETTINGS_WEAPON_HIT_ACC, gs, {kind, x87_fcopy(xb), bitsf(r)});
}

// ================================================================== luot 3, lo 3 (fn 135..)
enum : u32 {
    G_BOMB_NET_GATE = ::game::exe::var::unitLife::deathsAreSent,             // byte
    X_PROJECTILE_BIND_OWNER = ::game::exe::fn::shot::setOwner,     // thiscall(proj, owner), ret 4
    X_BOMB_SET_VISIBLE = ::game::exe::fn::shot::setVisible,          // thiscall(bomb, bool), ret 4
    X_ENTITY_INHERIT_RACE_ACTIVATE = ::game::exe::fn::physics::wakeThing, // thiscall(ent)
    X_NODE_PROPAGATE_ROOT_REG = ::game::exe::fn::ship::initModel,   // thiscall(node, root), ret 4
    X_ENTITY_GET_SAVED_LUA = ::game::exe::fn::saved::data,      // thiscall(ent, out 14h), ret 4
    X_LUA_READER_CTOR = ::game::exe::fn::script::BSP_LuaReader_Construct,           // thiscall(rdr, 5 dword theo gia tri), ret 14h
    X_LUA_READER_ENTER_KEY = ::game::exe::fn::saved::enterKey,      // thiscall(rdr, key{2 dword}), ret 8
    X_BULLETBASE_READ_STATE = ::game::exe::fn::weapons::BSP_BulletBase_ReadState,     // thiscall(bb, rdr), ret 4
    X_LUA_READER_LEAVE_KEY = ::game::exe::fn::saved::leaveKey,      // thiscall(rdr)
    X_LUA_READER_DESTROY = ::game::exe::fn::saved::endReader,        // thiscall(rdr)
    X_LUA_READER_READ_FIELD = ::game::exe::fn::saved::readField,     // thiscall(rdr, key{2}, val{2}), ret 10h
    X_BULLET_ACTIVATE = ::game::exe::fn::weapons::BSP_Bullet_Activate,           // thiscall(b) (fn 136)
    X_BIT_READ_SDWORD = ::game::exe::fn::reader::word,           // thiscall(cur+4, i32*, nbits), ret 8
    G_LUA_GV_A = ::game::exe::var::data::data_108FF30,                 // vector<8 byte> {+4 begin, +8 end}
    G_LUA_GV_B = ::game::exe::var::data::data_108FF40,                 // vector<12 byte> {+4 begin, +8 end}
    X_STL_ERASE_RANGE_4954F0 = ::game::exe::fn::other::STL_CheckedNativeStringVector_EraseRange_004954f,    // thiscall(vec, it* out, cont, first, cont, last), ret 14h
    X_STL_REC12_COPY_FWD = ::game::exe::fn::other::STL_Record12_CopyForward_00B6C360,        // cdecl(dst, end, src, alloc x3) -> eax
    X_LANDSCAPE_FWD_HEIGHT = ::game::exe::fn::entity::groundHeight,      // thiscall(land, x, z), ret 8 -> st0
    G_GUNBOT_AIM_ERR_TABLE = ::game::exe::var::skills::artillery,      // con tro bang 28 byte/muc: [+0Ch] thang, [+10h] mu
    X_NODE_BOUNDS_98A710 = ::game::exe::fn::other::node_bounds_0098a710,        // thiscall(node, V3* a, V3* b), ret 8
    X_TORPEDO_BOT_ATTACK_RANGE = ::game::exe::fn::torpedo::botAttackRange,  // thiscall(bot, float size, bool), ret 8 -> st0
};
// memreview: no new round under a rack, or under a plane or ship, that is dead (+5Dh), removed (+5Eh) or about to be removed (+5Fh, +60h): it would go with
// its parent without ever leaving the lists (gw_world.h release_node). The game asked the rack only, and in 6E3E70 only for +5Dh.
template <class E> inline bool goes_away(E& e, u32 n) { return e.r8(n + 0x5D) != 0 || e.r8(n + 0x5E) != 0 || e.r8(n + 0x5F) != 0 || e.r8(n + 0x60) != 0; }
template <class E> inline bool rack_goes_away(E& e, u32 p) {
    if (goes_away(e, p)) return true;
    const u32 owner = e.r32(p + 0x3F0);
    return owner != 0 && goes_away(e, owner);
}
// 0x6E3E70 BSP_MBombPlatform_AttachNextRound (thiscall plat).
template <class E> inline void bomb_platform_attach_next_6e3e70(E& e, u32 p) {
    if (rack_goes_away(e, p)) return;
    if (!(e.r8(G_BOMB_NET_GATE) != 0 && e.r32(e.r32(G_GAME_PTR) + 0x1FE4) == 2)) {
        const u32 bc = e.r32(e.r32(p + 0x3F8) + 0x34);
        const u32 r = call_i(e, vfn(e, bc, 0x20), bc,
                             {0u, e.r32(e.r32(p + 0x3C) + 0x54), G_ORIGIN_V3, ::game::exe::var::data::data_F87598, 0u, 0u, 0u});
        if (r != 0) {
            const u32 b = e.r32(r + 0xCC);
            e.w32(b + 0x58, e.r32(e.r32(p + 0x3F0) + 0x58));
            e.w32(b + 0x54, e.r32(e.r32(p + 0x3F0) + 0x54));
            call_v(e, vfn(e, b, 0xAC), b, {p});
            call_v(e, X_PROJECTILE_BIND_OWNER, r, {e.r32(p + 0x3F0)});
            pose_refresh(e, p);
            for (u32 i = 0; i < 3; ++i) fcopy(e, r + 0x60 + 4 * i, p + 0xFC + 4 * i);
            for (u32 i = 0; i < 3; ++i) fcopy(e, r + 0x6C + 4 * i, p + 0xFC + 4 * i);
            if (e.r8(e.r32(p + 0x3F4) + 0xE4) != 0 || (call_i(e, vfn(e, b, 0x5C), b, {0x31u}) & 0xFF) != 0)
                if ((call_i(e, vfn(e, b, 0x5C), b, {0x2Au}) & 0xFF) != 0) call_v(e, X_BOMB_SET_VISIBLE, b, {0u});
        }
    }
    e.w32(p + 0x484, e.r32(p + 0x484) - 1);
}
// Doc trang thai Lua da luu cua entity: rdr = LuaReader(SavedLuaData(ent)); EnterKey(key0); ... (dung chung 6E7E80/70CEA0).
template <class E> inline void lua_reader_open(E& e, u32 ent, u32 rdr) {
    const u32 tmp = e.local(0x20);
    call_v(e, X_ENTITY_GET_SAVED_LUA, ent, {tmp});
    call_v(e, X_LUA_READER_CTOR, rdr, {e.r32(tmp), e.r32(tmp + 4), e.r32(tmp + 8), e.r32(tmp + 0xC), e.r32(tmp + 0x10)});
}
#if defined(_M_IX86)
inline void lua_reader_open(Game32Env&, u32 ent, u32 rdr) { saved_lua_reader_inplace(ent, rdr); }   // ax 13/12
#endif
// 0x6E7E80 BSP_Bullet_Activate (thiscall b).
template <class E> inline void bullet_activate_6e7e80(E& e, u32 b) {
    call_v(e, X_ENTITY_INHERIT_RACE_ACTIVATE, b, {});
    const u32 c = e.r32(e.r32(b + 0x174) + 0xA8);
    if (c != 0) {
        const u32 r = call_i(e, vfn(e, c, 8), c, {0u, bitsf(1.0f)});
        e.w32(b + 0x280, r);
        const u32 n = e.r32(r + 0xC);
        pose_refresh(e, b);
        call_v(e, vfn(e, n, 0x34), n, {b + 0xCC});
        call_v(e, X_NODE_PROPAGATE_ROOT_REG, e.r32(e.r32(b + 0x280) + 0xC), {e.r32(e.r32(G_GAME_PTR) + 0x19EC)});
    } else {
        e.w32(b + 0x280, 0);
    }
    const u32 s = e.r32(b + 0xC0);
    if (s == 0 || e.r32(s + 4) != 3) return;
    const u32 mk = e.local_mark();
    const u32 rdr = e.local(0x20);
    lua_reader_open(e, b, rdr);
    call_v(e, X_LUA_READER_ENTER_KEY, rdr, {0u, ::game::exe::var::text::bullet});
    call_v(e, X_LUA_READER_ENTER_KEY, rdr, {0u, ::game::exe::var::text::bulletBase});
    call_v(e, X_BULLETBASE_READ_STATE, b + 0x170, {rdr});
    call_v(e, X_LUA_READER_LEAVE_KEY, rdr, {});
    call_v(e, X_LUA_READER_LEAVE_KEY, rdr, {});
    call_v(e, X_LUA_READER_DESTROY, rdr, {});
    e.local_release(mk);
}
// 0x70CEA0 BSP_FlakBullet_Activate (thiscall b).
template <class E> inline void flak_bullet_activate_70cea0(E& e, u32 b) {
    call_v(e, X_BULLET_ACTIVATE, b, {});
    const u32 s = e.r32(b + 0xC0);
    if (s == 0 || e.r32(s + 4) != 3) return;
    const u32 mk = e.local_mark();
    const u32 rdr = e.local(0x20);
    lua_reader_open(e, b, rdr);
    call_v(e, X_LUA_READER_ENTER_KEY, rdr, {0u, ::game::exe::var::text::flakBullet});
    call_v(e, X_LUA_READER_READ_FIELD, rdr, {0u, ::game::exe::var::text::minDist2, 2u, b + 0x284});
    call_v(e, X_LUA_READER_READ_FIELD, rdr, {0u, ::game::exe::var::text::shouldBlast, 3u, b + 0x288});
    call_v(e, X_LUA_READER_READ_FIELD, rdr, {0u, ::game::exe::var::text::blastDist, 2u, b + 0x28C});
    call_v(e, X_LUA_READER_READ_FIELD, rdr, {0u, ::game::exe::var::text::distErr, 2u, b + 0x290});
    call_v(e, X_LUA_READER_LEAVE_KEY, rdr, {});
    call_v(e, X_LUA_READER_DESTROY, rdr, {});
    e.local_release(mk);
}
// 0x859FE0 BSP_SessionMessage_T_GUN_TURN_SYNC_ReadAngleDeltas (thiscall msg, cur; ret 4).
template <class E> inline void tgun_turn_sync_read_859fe0(E& e, u32 m, u32 cur) {
    if (e.r8(m + 0x1D) == 0) return;
    const u32 nb = (e.r8(m + 0x1C) == 0 ? 1u : 0u) * 4 + 8;
    const u32 c = cur + 4;
    static const u32 flag[4] = {0x36, 0x37, 0x34, 0x35}, dst[4] = {0x28, 0x2C, 0x20, 0x24};
    for (int i = 0; i < 4; ++i) {
        call_v(e, X_BIT_READ_BOOL, c, {m + flag[i]});
        if (e.r8(m + flag[i]) != 0)
            call_v(e, X_BIT_READ_FLOAT, c, {m + dst[i], 0u, 1u, bitsf(3.14159274f), nb});
    }
    call_v(e, X_BIT_READ_SDWORD, c, {m + 0x30, 2u});
}
// 0xB6CF90 BSP_LuaGlobalVectors_ClearOwnedPayloads (): xoa vector A (8 byte), free [rec] cua vector B (12 byte) roi xoa.
// Doi so cap phat (3 dword cuoi cua 0xB6C360) la rac stack co byte thap = 0 -> truyen 0.
template <class E> inline void lua_global_vectors_clear_b6cf90(E& e) {
    {
        u32 b = e.r32(G_LUA_GV_A + 4), en = e.r32(G_LUA_GV_A + 8);
        if (b == 0 || ((i32)(en - b) >> 3) == 0) return;
        const u32 ea = en;   // ebx giu en cu
        if (b > en) { call_v(e, X_CRT_INVALID_PARAM, 0, {}); en = e.r32(G_LUA_GV_A + 8); b = e.r32(G_LUA_GV_A + 4); }
        if (b > en) call_v(e, X_CRT_INVALID_PARAM, 0, {});
        const u32 mk = e.local_mark();
        const u32 it = e.local(8);
        call_v(e, X_STL_ERASE_RANGE_4954F0, G_LUA_GV_A, {it, G_LUA_GV_A, b, G_LUA_GV_A, ea});
        e.local_release(mk);
    }
    u32 s, en;
    for (u32 i = 0;; ++i) {
        s = e.r32(G_LUA_GV_B + 4);
        en = e.r32(G_LUA_GV_B + 8);
        if (s == 0 || !(i < (u32)((i32)(en - s) / 12))) break;
        call_v(e, X_CRT_FREE_BF6989, 0, {e.r32(s + i * 12)});
    }
    const u32 dst = en;
    if (s > en) {
        call_v(e, X_CRT_INVALID_PARAM, 0, {});
        en = e.r32(G_LUA_GV_B + 8); s = e.r32(G_LUA_GV_B + 4);
        if (s > en) { call_v(e, X_CRT_INVALID_PARAM, 0, {}); en = e.r32(G_LUA_GV_B + 8); }
    }
    if (s == dst) return;
    e.w32(G_LUA_GV_B + 8, call_i(e, X_STL_REC12_COPY_FWD, 0, {dst, en, s, 0u, 0u, 0u}));
}
// 0x72DD20 BSP_Gun_PlatformMountFrame (thiscall gun, M44* out; ret 4) -> eax = out.
template <class E> inline u32 gun_platform_mount_frame_72dd20(E& e, u32 g, u32 out) {
    const u32 vec = e.r32(e.r32(g + 0x3F0) + 0x538) + 0x94;
    const u32 idx = e.r32(g + 0x38C);
    if (!((i32)idx < (i32)e.r32(vec + 4))) call_v(e, X_PTR_ARRAY_RESIZE, vec, {idx + 1});
    const u32 plat = e.r32(e.r32(vec) + idx * 4);
    for (u32 i = 0; i < 0x40; i += 4) e.w32(out + i, e.r32(plat + 0x4C + i));
    const u32 p = e.r32(g + 0x3C);
    if (p == 0 || (call_i(e, vfn(e, p, 0x5C), p, {0x46u}) & 0xFF) == 0) return out;
    const u32 q = e.r32(e.r32(g + 0x3C) + 0x3C);
    if (q == 0 || (call_i(e, vfn(e, q, 0x5C), q, {0x44u}) & 0xFF) == 0) return out;
    const u32 s = e.r32(g + 0x3C);
    pose_refresh(e, s);
    M44 A, B, T;
    m44_load(e, out, A);
    m44_load(e, s + 0xCC, B);
    T = mul_413920(A, B);
    const float h = call_f(e, X_LANDSCAPE_FWD_HEIGHT, e.r32(e.r32(g + 0x3C) + 0x3C), {bitsf(T.m[12]), bitsf(T.m[14])});
    T.m[13] = 0.0f > h ? 0.0f : h;
    const u32 inv = call_i(e, X_POSE_AFFINE_INVERSE, e.r32(g + 0x3C), {});
    M44 I;
    m44_load(e, inv, I);
    const M44 R = mul_413920(T, I);
    for (int i = 0; i < 16; ++i) e.w32(out + 4 * i, x87_fcopy(bitsf(R.m[i])));
    return out;
}
// 0x6DEFF0 BSP_GunBot_RerollAimErrorEnvelope (thiscall bot): bien do = RNG(0, thang) * |RNG(0,1)|^mu (bang [E19990h]
// muc [34h], 28 byte), goc = RNG(0, 2pi); [5Ch..68h] <- tre 1 nhip, [6Ch] = sin * bien do, [70h] = cos * bien do.
template <class E> inline void gunbot_reroll_aim_error_6deff0(E& e, u32 bot) {
    const float u = call_f(e, X_RANDOM_UNIFORM, 1u, {bitsf(0.0f), bitsf(1.0f)});
    const u32 ent = e.r32(G_GUNBOT_AIM_ERR_TABLE) + e.r32(bot + 0x34) * 28u;
    const float ex = e.rf(ent + 0x10);
    float pw;
    if (u == 0.0f) {
        pw = 0.0f;
    } else {
        const float au = 0.0f > u ? -0.0f - u : u;
        pw = (float)std::exp2((double)ex * std::log2((double)au));   // fyl2x + f2xm1 + fscale
    }
    const u32 ent2 = e.r32(G_GUNBOT_AIM_ERR_TABLE) + e.r32(bot + 0x34) * 28u;
    const double r = call_d(e, X_RANDOM_UNIFORM, 1u, {bitsf(0.0f), e.r32(ent2 + 0xC)});
    const float amp = (float)(r * (double)pw);
    const float a = call_f(e, X_RANDOM_UNIFORM, 1u, {bitsf(0.0f), bitsf(6.28318548f)});
    fcopy(e, bot + 0x64, bot + 0x6C);
    fcopy(e, bot + 0x68, bot + 0x70);
    fcopy(e, bot + 0x5C, bot + 0x64);
    fcopy(e, bot + 0x60, bot + 0x68);
    e.wf(bot + 0x6C, x87_sin(a) * amp);
    e.wf(bot + 0x70, x87_cos(a) * amp);
}
// 0x903420 torpedo_bot_target_size (thiscall bot): kich thuoc muc tieu (tau: [538h]+A0h; khac: canh lon nhat hop bao
// node, mac dinh 100) -> [bot+68h] = 0x901BA0(size, byte [6Ch]).
template <class E> inline void torpedo_bot_target_size_903420(E& e, u32 bot) {
    float sz = 100.0f;
    const u32 cmd = bot + 0x38;
    if (call_i(e, X_CMDTARGET_RESOLVE, cmd, {}) != 0) {
        const u32 o = call_i(e, X_CMDTARGET_RESOLVE, cmd, {});
        if (o != 0 && (call_i(e, vfn(e, o, 0x5C), o, {5u}) & 0xFF) != 0) {
            sz = e.rf(e.r32(o + 0x538) + 0xA0);
        } else {
            const u32 o2 = call_i(e, X_CMDTARGET_RESOLVE, cmd, {});
            if (call_i(e, vfn(e, o2, 0xB0), o2, {}) != 0) {
                const u32 o3 = call_i(e, X_CMDTARGET_RESOLVE, cmd, {});
                const u32 mk = e.local_mark();
                const u32 A = e.local(16), B = e.local(16);
                const u32 n = call_i(e, vfn(e, o3, 0xB0), o3, {});
                call_v(e, X_NODE_BOUNDS_98A710, n, {A, B});
                const float dx = fabs_bits(e.rf(A) - e.rf(B));
                const float dy = fabs_bits(e.rf(A + 4) - e.rf(B + 4));
                const float dz = fabs_bits(e.rf(A + 8) - e.rf(B + 8));
                float m = dx > dz ? dx : dz;
                if (dy > m) m = dy;
                sz = m;
                e.local_release(mk);
            }
        }
    }
    e.wf(bot + 0x68, call_f(e, X_TORPEDO_BOT_ATTACK_RANGE, bot, {bitsf(sz), (u32)e.r8(bot + 0x6C)}));
}

// ================================================================== luot 3, lo 4 (fn 143..)
enum : u32 {
    X_GUN_SHOT_CMD_FLAK_VT = ::game::exe::vtable::FlakOrder,
    X_DEBUG_PRINTF_4254B0 = ::game::exe::fn::planes::complain,        // cdecl(fmt, ...)
    X_ENTITY_CHILD_LOCAL_FRAME = ::game::exe::fn::app::BSP_Entity_ChildLocalFrame_006e5a80,   // thiscall(e, idx), ret 4 -> eax = M44*
    X_MATRIX_MULTIPLY_INTO = ::game::exe::fn::other::BSP_Matrix_MultiplyInto,       // thiscall(M, B*), ret 4
    X_V3_TRANSFORM_AFFINE_SCRATCH = ::game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch,// fastcall(ecx = out, edx = v, M*), ret 4 -> eax
    X_OBJECT_SET_VEC3_PAIR60 = ::game::exe::fn::other::BSP_Object_SetVec3Pair60,     // thiscall(o, V3*), ret 4
    X_MBOMB_KILL_RACK_ROUND = ::game::exe::fn::weapons::BSP_MultipleBombPlatform_KillRackRound,      // thiscall(plat, idx), ret 4
    X_POSE_GET_WORLD_MATRIX = ::game::exe::fn::other::BSP_EntityPose_GetWorldMatrix,      // thiscall(ent) -> eax = M44*
};
// 0x731AE0 BSP_GunShotCommand_ReadAndCreate (thiscall rdr) -> eax = lenh moi ("flak" -> {CFE4F8, 0}; "torpedo" ->
// TorpedoShotCommand(0, -2.5, 0)), roi lenh->vt[4](rdr); tra khoi chuoi tam ve pool.
template <class E> inline u32 gun_shot_cmd_read_create_731ae0(E& e, u32 rdr) {
    const u32 mk = e.local_mark();
    const u32 str = e.local(8);   // {L14 = do dai, L10 = du lieu}
    e.w32(str, 0);
    e.w32(str + 4, 0);
    call_v(e, vfn(e, rdr, 0x10), rdr, {0u, ::game::exe::var::strings::type, 0u, str});
    u32 cmd = 0;
    const u32 p = e.r32(str + 4);
    if (p != 0 && stricmp_eq(e, p, "flak")) {
        cmd = call_i(e, X_OPERATOR_NEW, 0, {8u});
        if (cmd != 0) { e.w32(cmd, X_GUN_SHOT_CMD_FLAK_VT); e.wf(cmd + 4, 0.0f); }
    } else if ((call_i(e, X_NATIVE_STRING_EQ_CI, str, {::game::exe::var::text::torpedo}) & 0xFF) != 0) {
        cmd = call_i(e, X_OPERATOR_NEW, 0, {0x24u});
        if (cmd != 0) cmd = call_i(e, X_TORPEDO_SHOT_CMD_CTOR, cmd, {bitsf(0.0f), bitsf(-2.5f), 0u});
    }
    call_v(e, vfn(e, cmd, 4), cmd, {rdr});
    const u32 d = e.r32(str + 4);
    if (d != 0) {
        const u32 pool = call_i(e, X_SIZED_POOL_SINGLETON, 0, {});
        call_v(e, X_SIZED_POOL_RETURN, pool, {d, e.r32(str) + 1, 1u});
    }
    e.local_release(mk);
    return cmd;
}
// 0x7BCFA0 BSP_WeaponController_TorpedoRunValue (thiscall wc) -> st0: min [bc+E4h] cua cac ong (bc = [[o+3F8h]+34h],
// [bc+8] == 10), khoi dau FLT_MAX.
template <class E> inline float wc_torpedo_run_value_7bcfa0(E& e, u32 wc) {
    float m = 3.40282347e+38f;
    const i32 n = (i32)e.r32(wc + 0x994);
    for (i32 i = 0; i < n; ++i) {
        const u32 bc = e.r32(e.r32(e.r32(wc + 0x974 + 4 * (u32)i) + 0x3F8) + 0x34);
        if (e.r32(bc + 8) != 10) continue;
        const float v = e.rf(bc + 0xE4);
        if (!(v > m)) m = v;
    }
    return m;
}
// 0x6E5D70 BSP_MMultipleBombPlatform_GenerateRealAmmo (thiscall plat, idx; ret 4).
template <class E> inline void mbomb_generate_real_ammo_6e5d70(E& e, u32 p, u32 idx) {
    if (rack_goes_away(e, p)) return;
    const u32 st = e.r32(e.r32(G_GAME_PTR) + 0x1FE4);
    if (st == 0 || st == 1) {
        call_v(e, X_DEBUG_PRINTF_4254B0, 0, {::game::exe::var::text::MultiBomb_GenerateRealAmmo_d, idx});
        const u32 mk = e.local_mark();
        const u32 L8c = e.local(0x40), L40 = e.local(0x40), L4c = e.local(16);
        const u32 f1 = call_i(e, X_ENTITY_CHILD_LOCAL_FRAME, e.r32(e.r32(p + 0x3F0) + 0x538), {e.r32(p + 0x38C)});
        for (u32 i = 0; i < 0x40; i += 4) e.w32(L8c + i, e.r32(f1 + i));
        call_fc(e, X_MATRIX_AFFINE_INVERSE, L40, L8c, {}, RET_VOID);
        const u32 f2 = call_i(e, X_ENTITY_CHILD_LOCAL_FRAME, e.r32(e.r32(p + 0x3F0) + 0x538),
                              {e.r32(e.r32(p + 0x3F4) + idx * 4 + 0xE8)});
        for (u32 i = 0; i < 0x40; i += 4) fcopy(e, L8c + i, f2 + i);
        call_v(e, X_MATRIX_MULTIPLY_INTO, L8c, {L40});
        const u32 bc = e.r32(e.r32(p + 0x3F8) + 0x34);
        const u32 r = call_i(e, vfn(e, bc, 0x20), bc, {0u, e.r32(e.r32(p + 0x3C) + 0x54), L8c + 0x30, ::game::exe::var::data::data_F87598, 0u, 0u, 0u});
        if (r != 0) {
            const u32 b = e.r32(r + 0xCC);
            e.w32(b + 0x58, e.r32(e.r32(p + 0x3F0) + 0x58));
            e.w32(b + 0x54, e.r32(e.r32(p + 0x3F0) + 0x54));
            call_v(e, vfn(e, b, 0xAC), b, {p});
            call_v(e, X_PROJECTILE_BIND_OWNER, r, {e.r32(p + 0x3F0)});
            const u32 wm = call_i(e, X_POSE_GET_WORLD_MATRIX, p, {});
            const u32 v = call_fc(e, X_V3_TRANSFORM_AFFINE_SCRATCH, L4c, L8c + 0x30, {wm});
            call_v(e, X_OBJECT_SET_VEC3_PAIR60, r, {v});
            e.w32(r + 0x150, idx);
        }
        e.local_release(mk);
    }
    call_v(e, X_MBOMB_KILL_RACK_ROUND, p, {idx});
    e.wf(p + 0x680, 1.20000005f);
    e.w8(p + idx + 0x654, 1);
    e.wf(p + idx * 4 + 0x5B4, -99.0f);
}
// 0x729BC0 BSP_Gun_BotSlotAcceptsTarget (thiscall gun, tgt; ret 4) -> al.
template <class E> inline u8 gun_bot_slot_accepts_729bc0(E& e, u32 g, u32 t) {
    u32 slot = 0;
    if (e.r32(e.r32(g + 0x3F4) + 0x80) == 6 && (call_i(e, vfn(e, t, 0x5C), t, {0xFu}) & 0xFF) != 0) slot = 1;
    if (t == 0) return 0;
    if ((call_i(e, vfn(e, t, 0x5C), t, {5u}) & 0xFF) != 0 && e.r32(t + 0x54) == 2) return 0;
    pose_refresh(e, t);
    pose_refresh(e, g);
    const u32 cls = e.r32(g + 0x3F4);
    const float len = length_threshold_42b2f0(V3{e.rf(g + 0xFC) - e.rf(t + 0xFC), e.rf(g + 0x100) - e.rf(t + 0x100),
                                               e.rf(g + 0x104) - e.rf(t + 0x104)});
    const u32 rec = e.r32(e.r32(cls + 0x74) + slot * 72 + 0x34);
    if (len > e.rf(rec + 0x60)) return 0;
    u32 bot;
    const u32 k = e.r32(rec + 8);
    if (k >= 4 && k <= 7) bot = e.r32(g + 0x398);
    else if (k >= 1 && k <= 3) bot = e.r32(g + 0x390);
    else if (k == 0x10) bot = e.r32(g + 0x394);
    else if (k == 0xA) bot = e.r32(g + 0x39C);
    else if (k == 0xB) bot = e.r32(cls + 0x80) == 9 ? e.r32(g + 0x3A4) : e.r32(g + 0x3A0);
    else return 0;
    if (bot == 0) return 0;
    return (u8)call_i(e, vfn(e, bot, 0x1C), bot, {t});
}

//@@FUNCS3

// ------------------------------------------------------------------ dieu phoi harness (fn 81..)
template <class E>
inline int weapon_call_more3(int fn, E& e, u32 self, const u32* a, int n, u32* eax, float* st0) {
    (void)st0;
    (void)eax;
    auto U = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(U(i)); };
    (void)F;
    switch (fn) {
    case 81: gunbot_heading_aim_tick_8fff20(e, self, F(0)); return 0;
    case 82: hud_group_update_sight_548300(e, self); return 0;
    case 83: hud_hide_slot_widgets_5452f0(e, self); return 0;
    case 84: hud_set_all_group_roles_545bd0(e, self, U(0)); return 0;
    case 85: *eax = hud_any_unit_has_group_545b30(e, self, U(0)); return 0;
    case 86: gunnery_set_dc_group_allowed_861dc0(e, self, U(0)); return 0;
    case 87: wd_latch_cruise_fields_835ac0(e, self, U(0), U(1), U(2)); return 0;
    case 88: gun_category_list_clear_955eb0(e, self); return 0;
    case 89: devclass_resize_slots_440180(e, self, U(0)); return 0;
    case 90: wd_set_fire_stance_71be80(e, self, U(0)); return 0;
    case 91: weapon_enable_send_artillery_71dfd0(e, self, U(0)); return 0;
    case 92: wd_send_subkind4_71e050(e, self, U(0)); return 0;
    case 93: gun_aim_error_write_730fb0(e, self, U(0)); return 0;
    case 94: bullet_destruct_6e7de0(e, self); return 0;
    case 95: *eax = gunbot_construct_base_72bbd0(e, self, U(0)); return 0;
    case 96: *eax = bottask_levelbomb_describe_9b8f80(e, self, U(0)); return 0;
    case 97: *eax = gunnery_category_accepts_8633d0(e, self, U(0), U(1)); return 0;
    case 98: ship_get_prop_torpedo_stock_815870(e, self, U(0), U(1)); return 0;
    case 99: *eax = wc_has_ordnance_of_kind_7b91c0(e, self, U(0), U(1)); return 0;
    case 100: *eax = bulletclass_acquire_finalise_6eafe0(e, self, U(0)); return 0;   // L 12/12: arg 0 = the caller's edx (class index); harness must pass it
    case 101: *eax = msg_torpedogenerate_ctor_760fd0(e, self); return 0;
    case 102: bomb_send_create_msg_6e1640(e, self, U(0)); return 0;
    case 103: plane_torpedo_bomber_register_956450(e, self); return 0;
    case 104: *eax = depth_charge_launcher_ctor_6fdfc0(e, self, U(0)); return 0;
    case 105: *eax = movie_force_aaflak_ctor_465ff0(e, self, U(0)); return 0;
    case 106: *eax = single_turning_gun_ctor_6fded0(e, self, U(0)); return 0;
    case 107: *eax = bullet_visual_entity_ctor_4724d0(e, self); return 0;
    case 108: *eax = entity_wd_ref_ctor_778820(e, self, U(0)); return 0;
    case 109: *eax = bottask_gun_ctor_9faad0(e, self, U(0)); return 0;
    case 110: *eax = wd_autotarget_ctor_9f6a20(e, self, U(0)); return 0;
    case 111: *eax = rocket_projectile_ctor_80ab40(e, self, U(0)); return 0;
    case 112: *eax = torpedo_view_camera_ctor_435120(e, self); return 0;
    case 113: *eax = plane_bomber_class_create_7d7850(e, self, U(0)); return 0;
    case 114: *eax = bullet_class_ctor_6e8320(e, self); return 0;
    case 115: bullet_class_cache_resize_6e86f0(e, self, U(0)); return 0;
    case 116: *eax = ammo_subscription_ctor_97aef0(e, self); return 0;
    case 117: *eax = bullet_visual_class_ctor_472ff0(e, self, U(0)); return 0;
    case 118: movie_force_aaflak_run_465570(e, self, U(0)); return 0;
    case 119: bottask_rocket_enter_engaged_7b6fb0(e, self); return 0;
    case 120: movie_set_gunfire_enabled_run_465290(e, self, U(0)); return 0;
    case 121: bomb_write_state_6e0f40(e, self, U(0)); return 0;
    case 122: gun_class_base_destruct_732f50(e, self); return 0;
    case 123: ammo_subscription_destruct_97afa0(e, self); return 0;
    case 124: unit_remove_gun_956ba0(e, self, U(0)); return 0;
    case 125: msg_torpedogenerate_write_761060(e, self, U(0)); return 0;
    case 126: wd_release_invalid_fire_target_835f60(e, self); return 0;
    case 127: flak_bullet_write_state_70c0f0(e, self, U(0)); return 0;
    case 128: torpedo_cam_set_target_42fee0(e, self, U(0)); return 0;
    case 129: bottask_torpedo_tick_arm_9d4850(e, self, U(0)); return 0;
    case 130: vgc_read_7600d0(e, self, U(0)); return 0;
    case 131: tg_write_snapshot_859b10(e, self, U(0), U(1)); return 0;
    case 132: ship_guns_sync_write_814000(e, self, U(0)); return 0;
    case 133: *eax = gun_can_fire_729a80(e, self, U(0)); return 0;
    case 134: *st0 = weapon_hit_prob_for_range_6eb060(e, self, U(0), U(1)); return 0;
    case 135: bomb_platform_attach_next_6e3e70(e, self); return 0;
    case 136: bullet_activate_6e7e80(e, self); return 0;
    case 137: flak_bullet_activate_70cea0(e, self); return 0;
    case 138: tgun_turn_sync_read_859fe0(e, self, U(0)); return 0;
    case 139: lua_global_vectors_clear_b6cf90(e); return 0;
    case 140: *eax = gun_platform_mount_frame_72dd20(e, self, U(0)); return 0;
    case 141: gunbot_reroll_aim_error_6deff0(e, self); return 0;
    case 142: torpedo_bot_target_size_903420(e, self); return 0;
    case 143: *eax = gun_shot_cmd_read_create_731ae0(e, self); return 0;
    case 144: *st0 = wc_torpedo_run_value_7bcfa0(e, self); return 0;
    case 145: mbomb_generate_real_ammo_6e5d70(e, self, U(0)); return 0;
    case 146: *eax = gun_bot_slot_accepts_729bc0(e, self, U(0)); return 0;
    //@@DISPATCH3
    default: return 1;
    }
}

}  // namespace weapon
