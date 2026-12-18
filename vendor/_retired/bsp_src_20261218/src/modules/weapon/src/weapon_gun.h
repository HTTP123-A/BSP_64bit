// weapon_gun.h - ham phao/thap phao (he "weapon" REMAINING_32BIT) dich tu ma may exe (capstone, 11/12).
// Moi ham: template<class E> tren Env cua guns (dia chi 32-bit), ham con chua port qua e.call.
// Dia chi va asm goc: hybrid\modules\weapon\asm\<addr>_*.asm. CHUA THU TRONG GAME.
#pragma once
#include "weapon_math.h"
#include "guns_core.h"     // wrap_angle_605070 (B5)

namespace weapon {

// ------------------------------------------------------------------ ham con exe (chua port, goi qua Env)
enum : u32 {
    X_NODE_GET_LOCAL_MATRIX = ::game::exe::fn::ship::movePeriscope,   // thiscall(node) -> eax = &M44 local
    X_NODE_REFRESH_WORLD = ::game::exe::fn::node::refreshWorld,      // thiscall(node)
    X_NODE_GET_NAME_HEADER = ::game::exe::fn::node::nameOf,    // thiscall(node) -> eax; [eax+4] = char* ten
    X_NODE_SET_VISIBILITY = ::game::exe::fn::node::setVisibility,     // thiscall(node, float f, int 0), ret 8
    X_GUN_SYNC_ANIM_CLOCK = ::game::exe::fn::gun::syncAnimation,     // thiscall(gun, float dt), ret 4
    X_GUN_APPLY_WRECK_VIS = ::game::exe::fn::gun::showState,     // thiscall(gun) - da port: wreck_vis_7297b0
    X_GUN_SHOW_MESH_HOLDER = ::game::exe::fn::gun::showWreck,    // thiscall(gun) - da port: show_mesh_holder_729870
};

// _stricmp(ten, "MeshHolder") == 0, locale "C" (exe goi 0xBF7FBF __stricmp).
template <class E>
inline bool name_is_mesh_holder(E& e, u32 s) {
    static const char k[] = "MeshHolder";
    for (u32 i = 0;; ++i) {
        u8 a = e.r8(s + i), b = (u8)k[i];
        if (a >= 'A' && a <= 'Z') a = (u8)(a + 32);
        if (b >= 'A' && b <= 'Z') b = (u8)(b + 32);
        if (a != b) return false;
        if (a == 0) return true;
    }
}

// Duyet con cua [gun+3C0h]->[+30h]->[+34h] (ke tiep [+3Ch]); con ten "MeshHolder" -> vis_child, goc -> vis_root.
template <class E>
inline void set_root_and_mesh_holder_vis(E& e, u32 gun, float vis_root, float vis_child) {
    const u32 root = e.r32(gun + 0x3C0);
    u32 n = e.r32(root + 0x30);
    call_v(e, X_NODE_SET_VISIBILITY, root, {bitsf(vis_root), 0u});
    for (n = e.r32(n + 0x34); n != 0; n = e.r32(n + 0x3C)) {
        const u32 h = call_i(e, X_NODE_GET_NAME_HEADER, n, {});
        const u32 name = e.r32(h + 4);
        if (name != 0 && name_is_mesh_holder(e, name)) call_v(e, X_NODE_SET_VISIBILITY, n, {bitsf(vis_child), 0u});
    }
}

// 0x7297B0 BSP_Gun_ApplyWreckVisibility (thiscall gun). [gun+358h] != 0 -> goc 0, MeshHolder 1; nguoc lai goc 1,
// MeshHolder 0. (Doc [root+30h] TRUOC loi goi SetVisibility goc, nhu exe.)
template <class E>
inline void wreck_vis_7297b0(E& e, u32 gun) {
    if (e.r32(gun + 0x358) != 0) set_root_and_mesh_holder_vis(e, gun, 0.0f, 1.0f);
    else set_root_and_mesh_holder_vis(e, gun, 1.0f, 0.0f);
}
// 0x729870 BSP_Gun_ShowOnlyMeshHolder (thiscall gun): goc 0, MeshHolder 1.
template <class E>
inline void show_mesh_holder_729870(E& e, u32 gun) { set_root_and_mesh_holder_vis(e, gun, 0.0f, 1.0f); }

// 0x859550 BSP_TurningGun_ApplyAnglesToNodes (thiscall tg). yaw = [tg+480h], pitch = [tg+484h].
//  - co ca node yaw [3BCh] va node pitch [3C8h]: dat ma tran quay Y(-yaw) cho node yaw, X(-pitch) cho node pitch,
//    giu nguyen hang tinh tien (ca w) cua ma tran local hien tai; vcall node->vt[38h](&M).
//  - chi co node yaw: M = RotX(-pitch) * RotY(-yaw), hang tinh tien xyz = local (w = 1 tu tich).
template <class E>
inline void apply_angles_859550(E& e, u32 tg) {
    const u32 ny = e.r32(tg + 0x3BC);
    if (ny == 0) return;
    const u32 np = e.r32(tg + 0x3C8);
    const u32 m = e.local(64);
    if (np != 0) {
        const float a = -0.0f - e.rf(tg + 0x480);
        const float s = x87_sin(a), c = x87_cos(a);
        u32 loc = call_i(e, X_NODE_GET_LOCAL_MATRIX, ny, {});
        const float t0 = e.rf(loc + 0x30), t1 = e.rf(loc + 0x34), t2 = e.rf(loc + 0x38), t3 = e.rf(loc + 0x3C);
        M44 M{{c, 0.f, -0.0f - s, 0.f, 0.f, 1.f, 0.f, 0.f, s, 0.f, c, 0.f, t0, t1, t2, t3}};
        m44_store(e, m, M);
        call_v(e, vfn(e, ny, 0x38), ny, {m});
        const float b = -0.0f - e.rf(tg + 0x484);
        const float s2 = x87_sin(b), c2 = x87_cos(b);
        loc = call_i(e, X_NODE_GET_LOCAL_MATRIX, np, {});
        const float u0 = e.rf(loc + 0x30), u1 = e.rf(loc + 0x34), u2 = e.rf(loc + 0x38), u3 = e.rf(loc + 0x3C);
        M44 P{{1.f, 0.f, 0.f, 0.f, 0.f, c2, s2, 0.f, 0.f, -0.0f - s2, c2, 0.f, u0, u1, u2, u3}};
        m44_store(e, m, P);
        call_v(e, vfn(e, np, 0x38), np, {m});
        return;
    }
    const M44 RY = rot_y_b646e0(-0.0f - e.rf(tg + 0x480));
    const M44 RX = rot_x_b64640(-0.0f - e.rf(tg + 0x484));
    M44 M = mul_413920(RX, RY);
    const u32 loc = call_i(e, X_NODE_GET_LOCAL_MATRIX, ny, {});
    M.m[12] = e.rf(loc + 0x30);
    M.m[13] = e.rf(loc + 0x34);
    M.m[14] = e.rf(loc + 0x38);
    m44_store(e, m, M);
    call_v(e, vfn(e, ny, 0x38), ny, {m});
}

// 0x72B2D0 BSP_Gun_UpdateBarrelRecoil (thiscall gun, float dt; ret 4).
// Phan 1: neu co [3C0h] va (unit [3F0h]+5Dh != 0 hoac unit->vt[5Ch](8)) va [[3C0h]+30h] != 0: lam moi world matrix
//   node [3BCh] (neu bit 2 cua +5Ch chua bat), roi [node+124h] < 0 -> ApplyWreckVisibility, nguoc lai ShowOnlyMeshHolder.
// Phan 2: SyncAnimationToClock(dt). Phan 3: moi nong (ban ghi 14h trong vector [3D4h..3D8h]):
//   +4 pos, +8 vel, +0Ch thoi gian don, +10h byte dang chay. vel == 0 -> tat. Nguoc lai tich thoi gian + dt va
//   buoc co dinh 1/120 s: vel < 0 (dang lui): pos += vel, vel *= cfg[ACh], pos <= cfg[B0h] -> vel = cfg[B4h];
//   vel >= 0 (dang ve): pos += vel, pos >= 0 -> pos = vel = t = 0.
template <class E>
inline void barrel_recoil_72b2d0(E& e, u32 gun, float dt) {
    if (e.r32(gun + 0x3C0) != 0) {
        const u32 unit = e.r32(gun + 0x3F0);
        bool go = e.r8(unit + 0x5D) != 0;
        if (!go) go = (call_i(e, vfn(e, unit, 0x5C), unit, {8u}) & 0xFF) != 0;
        if (go && e.r32(e.r32(gun + 0x3C0) + 0x30) != 0) {
            const u32 node = e.r32(gun + 0x3BC);
            if ((e.r8(node + 0x5C) & 2) == 0) call_v(e, X_NODE_REFRESH_WORLD, node, {});
            if (0.0f > e.rf(node + 0x124)) wreck_vis_7297b0(e, gun);
            else show_mesh_holder_729870(e, gun);
        }
    }
    call_v(e, X_GUN_SYNC_ANIM_CLOCK, gun, {bitsf(dt)});
    const float kStep = 0.00833333377f;   // 0xCEF0B8 (= qword 0xCFDF80)
    for (u32 i = 0;; ++i) {
        const u32 b = e.r32(gun + 0x3D4);
        if (b == 0) break;
        if (i >= (u32)vec_count(b, e.r32(gun + 0x3D8), 0x14)) break;
        const u32 r = b + 0x14 * i;
        const float v0 = e.rf(r + 8);
        if (v0 == 0.0f) {          // ucomiss == (khong NaN)
            e.w8(r + 0x10, 0);
            continue;
        }
        e.w8(r + 0x10, 1);
        float t = e.rf(r + 0xC) + dt;
        e.wf(r + 0xC, t);
        if (!(t >= kStep)) continue;      // fcompi: NaN -> CF -> bo qua
        do {
            t = e.rf(r + 0xC) - kStep;
            const float v = e.rf(r + 8);
            e.wf(r + 0xC, t);
            if (0.0f > v) {
                const float p = v + e.rf(r + 4);
                e.wf(r + 4, p);
                const u32 cfg = e.r32(gun + 0x3F4);
                e.wf(r + 8, v * e.rf(cfg + 0xAC));
                const u32 cfg2 = e.r32(gun + 0x3F4);
                if (e.rf(cfg2 + 0xB0) >= e.rf(r + 4)) e.wf(r + 8, e.rf(cfg2 + 0xB4));
            } else {
                const float p = v + e.rf(r + 4);
                e.wf(r + 4, p);
                if (p >= 0.0f) {
                    e.wf(r + 4, 0.0f);
                    e.wf(r + 8, 0.0f);
                    e.wf(r + 0xC, 0.0f);
                }
            }
        } while (e.rf(r + 0xC) >= kStep);
    }
}

// 0x7F60A0 BSP_GunPlatform_AnglesInFireWindow / 0x7F5FC0 ..._AnglesInTraverseWindow (thiscall plat, yaw, pitch; ret 8).
// Ban ghi 14h o [plat+3Ch], so luong [plat+40h]: byte co (+0), yaw min/max (+4/+8), pitch min/max (+0Ch/+10h).
// yaw kep [-PI, PI]; nua do 0.0087266 dung lam dung sai. Fire = bit 1 cua co, Traverse = bit 0.
template <class E>
inline bool angles_in_window(E& e, u32 plat, float yaw, float pitch, u8 bit) {
    u32 r = e.r32(plat + 0x3C);
    const u32 end = r + 0x14 * e.r32(plat + 0x40);
    const double kEps = 0.0087266461923718452;   // qword 0xD08B88
    const float kPi = 3.14159274f;
    float y = yaw;
    if (yaw > kPi) y = kPi;
    else if (-kPi > yaw) y = -kPi;
    const float y_hi = (float)((double)y + kEps), y_lo = (float)((double)y - kEps);
    const float p_hi = (float)((double)pitch + kEps), p_lo = (float)((double)pitch - kEps);
    for (; r != end; r += 0x14) {
        if (!(y_hi >= e.rf(r + 4))) continue;
        if (!(e.rf(r + 8) >= y_lo)) continue;
        if (!(p_hi >= e.rf(r + 0xC))) continue;
        if (!(e.rf(r + 0x10) >= p_lo)) continue;
        if (e.r8(r) & bit) return true;
    }
    return false;
}
template <class E> inline bool angles_in_fire_window_7f60a0(E& e, u32 p, float y, float x) { return angles_in_window(e, p, y, x, 2); }
template <class E> inline bool angles_in_traverse_window_7f5fc0(E& e, u32 p, float y, float x) { return angles_in_window(e, p, y, x, 1); }

// Gia tri wrap: fmod(x, 2pi) -> float; -pi >= r -> +2pi; r > pi -> -2pi (giong 0x605070, tren gia tri).
inline float wrap_value(float x) {
    const double k2Pi = 6.2831854820251465;
    float r = (float)std::fmod((double)x, k2Pi);
    if (-3.1415927410125732f >= r) r = (float)((double)r + k2Pi);
    else if (r > 3.1415927410125732f) r = (float)((double)r - k2Pi);
    return r;
}

enum : u32 { X_PTR_ARRAY_RESIZE = ::game::exe::fn::mountArray::resize };   // thiscall(vec, n), ret 4

// 0x85ABA0 BSP_TurningGun_SetTargetAngles (thiscall tg, yaw, pitch; ret 8) -> al.
// [4A0h] = -1; wrap 2 goc; platform = unit[538h]+94h [ [38Ch] ] (mo rong mang neu thieu);
// trong cua so traverse va toc do quay cls[8Ch], cls[88h] != 0 -> [494h] = yaw, [498h] = pitch, tra 1.
template <class E>
inline bool turning_gun_set_target_85aba0(E& e, u32 tg, float yaw, float pitch) {
    e.wf(tg + 0x4A0, -1.0f);
    const float y = wrap_value(yaw);
    const float p = wrap_value(pitch);
    const u32 vec = e.r32(e.r32(tg + 0x3F0) + 0x538) + 0x94;
    const i32 idx = (i32)e.r32(tg + 0x38C);
    if (!(idx < (i32)e.r32(vec + 4))) call_v(e, X_PTR_ARRAY_RESIZE, vec, {(u32)(idx + 1)});
    const u32 plat = e.r32(e.r32(vec) + (u32)idx * 4);
    if (!angles_in_traverse_window_7f5fc0(e, plat, y, p)) return false;
    const u32 cls = e.r32(tg + 0x3F4);
    if (e.rf(cls + 0x8C) == 0.0f) return false;
    if (e.rf(cls + 0x88) == 0.0f) return false;
    e.wf(tg + 0x494, y);
    e.wf(tg + 0x498, p);
    return true;
}

enum : u32 { X_GUN_TARGET_IN_FIRE_WINDOW = ::game::exe::fn::weapons::BSP_Gun_TargetInFireWindow };   // thiscall(gun, tgt, &a, &b, &c), ret 10h -> al

// 0x8FBFC0 BSP_AAFlakBot_AcceptsTarget (thiscall bot, tgt; ret 4) -> al.
// tgt != 0 va gun [bot+68h] TargetInFireWindow(tgt, ...) -> al = gun->vt[1D4h](tgt) (al nguyen, khong chuan hoa).
template <class E>
inline u8 aaflak_accepts_target_8fbfc0(E& e, u32 bot, u32 tgt) {
    if (tgt == 0) return 0;
    const u32 mk = e.local_mark();
    const u32 l = e.local(16);
    const u32 gun = e.r32(bot + 0x68);
    const bool in = (call_i(e, X_GUN_TARGET_IN_FIRE_WINDOW, gun, {tgt, l, l + 4, l + 8}) & 0xFF) != 0;
    e.local_release(mk);
    if (!in) return 0;
    const u32 g2 = e.r32(bot + 0x68);
    return (u8)call_i(e, vfn(e, g2, 0x1D4), g2, {tgt});
}

// 0x71BFF0 BSP_WeaponDirector_CommandPathCursor (thiscall d, idx; ret 4) -> eax = slot[idx] (0..9, rong -> slot 0) + 10h.
template <class E>
inline u32 weapon_director_path_cursor_71bff0(E& e, u32 d, u32 idx) {
    u32 p = 0;
    if (idx <= 9) p = e.r32(d + idx * 4 + 0x1A4);
    if (p == 0) p = e.r32(d + 0x1A4);
    return p + 0x10;
}

enum : u32 {
    X_BIT_WRITE_BYTE = ::game::exe::fn::other::BSP_BitCursor_WriteByteBits,      // thiscall(cur, v, nbits), ret 8
    X_BIT_WRITE_WORD = ::game::exe::fn::other::BSP_BitCursor_WriteWordBits,      // thiscall(cur, v, nbits), ret 8
    X_BIT_WRITE_BOOL = ::game::exe::fn::other::BSP_BitCursor_WriteBoolean,      // thiscall(cur, v), ret 4
    X_BIT_WRITE_DWORD = ::game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits,     // thiscall(cur, v, nbits), ret 8
    X_BIT_WRITE_FLOATS = ::game::exe::fn::other::BSP_BitCursor_WriteNumericFloatArray,    // thiscall(cur, float*, n, 0, 1, max, nbits), ret 18h
    X_BIT_WRITE_FLOAT = ::game::exe::fn::other::BSP_BitCursor_WriteNumericFloat,     // thiscall(cur, v, 0, 1, max, nbits), ret 14h
};
// 0x75FFF0 BSP_SessionMessage_VEHICLE_GUN_CONTROL_Write (thiscall msg, bitcursor; ret 4). Dinh dang goi tin (giu nguyen
// thu tu/so bit): u8[10h]:8, u16[18h]:12, bool[1Ah], u32[1Ch]:3, float3[20h] (max FLT_MAX, 32 bit),
// float[2Ch], float[30h] (max 6.3, 18 bit), bool[34h], bool[35h], bool[36h], [36h] ? u16[38h]:12.
template <class E>
inline void vehicle_gun_control_write_75fff0(E& e, u32 msg, u32 cur) {
    call_v(e, X_BIT_WRITE_BYTE, cur, {(u32)e.r8(msg + 0x10), 8u});
    call_v(e, X_BIT_WRITE_WORD, cur, {(u32)e.r16(msg + 0x18), 0xCu});
    call_v(e, X_BIT_WRITE_BOOL, cur, {(u32)e.r8(msg + 0x1A)});
    call_v(e, X_BIT_WRITE_DWORD, cur, {e.r32(msg + 0x1C), 3u});
    call_v(e, X_BIT_WRITE_FLOATS, cur, {msg + 0x20, 3u, 0u, 1u, 0x7F7FFFFFu, 0x20u});
    call_v(e, X_BIT_WRITE_FLOAT, cur, {e.r32(msg + 0x2C), 0u, 1u, bitsf(6.30000019f), 0x12u});
    call_v(e, X_BIT_WRITE_FLOAT, cur, {e.r32(msg + 0x30), 0u, 1u, bitsf(6.30000019f), 0x12u});
    call_v(e, X_BIT_WRITE_BOOL, cur, {(u32)e.r8(msg + 0x34)});
    call_v(e, X_BIT_WRITE_BOOL, cur, {(u32)e.r8(msg + 0x35)});
    call_v(e, X_BIT_WRITE_BOOL, cur, {(u32)e.r8(msg + 0x36)});
    if (e.r8(msg + 0x36) != 0) call_v(e, X_BIT_WRITE_WORD, cur, {(u32)e.r16(msg + 0x38), 0xCu});
}

// ------------------------------------------------------------------ ham nho (batch 11/12)
enum : u32 {
    X_DEVICE_APPLY_SCALED_DAMAGE = ::game::exe::fn::gun::damageDevice,   // thiscall(dev, float), ret 4
    X_SHIP_COUNT_LOADED_TUBES = ::game::exe::fn::unit::loadedTubes,      // thiscall(unit) -> eax
    X_PROJ_IGNITE_MOTOR = ::game::exe::fn::other::BSP_ProjectileShot_IgniteMotor,            // thiscall(proj)
    X_EFFECT_REQUEST_STOP = ::game::exe::fn::effect::stop,          // thiscall(effect) (tail-jmp)
    X_UNIT_SET_NODES_VISIBLE = ::game::exe::fn::gun::showParts,       // thiscall(ent, bool), ret 4
    X_MISSION_CANCEL_DESTROY = ::game::exe::fn::gun::cancelRemoval,       // thiscall(ent)
    X_UNIT_REBUILD_WEAPON_INDEX = ::game::exe::fn::gun::listWeaponsAgain,    // thiscall(unit)
    X_VEHCLASS_TORPEDO_PROOF = ::game::exe::fn::vehicleClass::isTorpedoProofSmallCraft,       // thiscall(cls) -> al
};
// 0x728080 BSP_gun_apply_damage_if_enabled (thiscall gun, float dmg; ret 4): [3B8h] == 0 -> Device_ApplyScaledDamage.
template <class E>
inline void gun_apply_damage_if_enabled_728080(E& e, u32 gun, float dmg) {
    if (e.r8(gun + 0x3B8) == 0) call_v(e, X_DEVICE_APPLY_SCALED_DAMAGE, gun, {bitsf(dmg)});
}
// 0x729F10 BSP_Gun_IsOperational (thiscall gun) -> eax: unit[720h] == 0 && [3B8h] == 0 && [5Dh] == 0.
template <class E>
inline u32 gun_is_operational_729f10(E& e, u32 gun) {
    return (e.r8(e.r32(gun + 0x3F0) + 0x720) == 0 && e.r8(gun + 0x3B8) == 0 && e.r8(gun + 0x5D) == 0) ? 1u : 0u;
}
// 0x815850 BSP_Unit_TorpedoStockTotal (thiscall unit) -> eax: kho [104Ch] (< 0 = vo han) + ong da nap.
template <class E>
inline u32 unit_torpedo_stock_total_815850(E& e, u32 unit) {
    const i32 s = (i32)e.r32(unit + 0x104C);
    if (s < 0) return (u32)s;
    return call_i(e, X_SHIP_COUNT_LOADED_TUBES, unit, {}) + (u32)s;
}
// 0x859920 BSP_TurningGun_CommitStepAngles (thiscall x): [178h] = [170h], [17Ch] = [174h], wrap ca 2.
template <class E>
inline void turning_gun_commit_step_859920(E& e, u32 x) {
    e.w32(x + 0x178, e.r32(x + 0x170));
    e.w32(x + 0x17C, e.r32(x + 0x174));
    wrap_angle_605070(e, x + 0x178);
    wrap_angle_605070(e, x + 0x17C);
}
// 0x809F20 BSP_RocketProjectile_OnMotorIgnition (thiscall p): [184h] -> IgniteMotor; effect [28h] -> RequestStop.
template <class E>
inline void rocket_on_motor_ignition_809f20(E& e, u32 p) {
    if (e.r8(p + 0x184) == 0) return;
    call_v(e, X_PROJ_IGNITE_MOTOR, p, {});
    const u32 fx = e.r32(p + 0x28);
    if (fx != 0) call_v(e, X_EFFECT_REQUEST_STOP, fx, {});
}
// 0x727D30 BSP_Gun_AnyBarrelReadyWithin (thiscall gun, float t; ret 4) -> al: co nong i < [448h] voi t >= [414h][i].
template <class E>
inline bool gun_any_barrel_ready_within_727d30(E& e, u32 gun, float t) {
    const i32 n = (i32)e.r32(gun + 0x448);
    const u32 a = e.r32(gun + 0x414);
    for (i32 i = 0; i < n; ++i)
        if (t >= e.rf(a + 4u * (u32)i)) return true;
    return false;
}
// 0x7280A0 BSP_Gun_ApplyClearDestroyedFailure (thiscall gun, obj; ret 4).
template <class E>
inline void gun_apply_clear_destroyed_7280a0(E& e, u32 gun, u32 obj) {
    if ((call_i(e, vfn(e, obj, 0xC), obj, {0x69u}) & 0xFF) != 0) {
        const u32 f = vfn(e, gun, 0x1B4);
        e.w8(gun + 0x3B8, 0);
        call_v(e, f, gun, {0u});
        call_v(e, X_UNIT_SET_NODES_VISIBLE, gun, {1u});
        call_v(e, X_MISSION_CANCEL_DESTROY, gun, {});
    }
    call_v(e, X_UNIT_REBUILD_WEAPON_INDEX, e.r32(gun + 0x3F0), {});
}
// 0x8FC010 BSP_TorpedoBot_AcceptsTarget (thiscall bot, tgt; ret 4) -> al.
template <class E>
inline u8 torpedo_bot_accepts_target_8fc010(E& e, u32 bot, u32 tgt) {
    if (tgt == 0) return 0;
    if ((call_i(e, vfn(e, tgt, 0x5C), tgt, {6u}) & 0xFF) == 0) return 0;
    if ((call_i(e, X_VEHCLASS_TORPEDO_PROOF, e.r32(tgt + 0x538), {}) & 0xFF) != 0) return 0;
    if (e.r8(tgt + 0x5D) != 0) return 0;
    const u32 g = e.r32(bot + 0x58);
    return (u8)call_i(e, vfn(e, g, 0x1D4), g, {tgt});
}
// 0x951FC0 BSP_Unit_FlipTorpedoSpreadOffset (thiscall unit): v = [6D4h]; v >= 0 ? -v - 35 : -v; > 80 -> 0.
template <class E>
inline void unit_flip_torpedo_spread_951fc0(E& e, u32 u) {
    const float v = e.rf(u + 0x6D4);
    if (v >= 0.0f) e.wf(u + 0x6D4, (float)((double)(-v) - 35.0));
    else e.wf(u + 0x6D4, -0.0f - v);
    if (e.rf(u + 0x6D4) > 80.0f) e.wf(u + 0x6D4, 0.0f);
}
// 0x728000 BSP_Gun_ClearBotFireTarget (thiscall gun): vt[30h]() cho [398h], [394h], [390h], [39Ch], [3A0h] != 0.
template <class E>
inline void gun_clear_bot_fire_target_728000(E& e, u32 gun) {
    static const u32 offs[5] = {0x398, 0x394, 0x390, 0x39C, 0x3A0};
    for (u32 o : offs) {
        const u32 p = e.r32(gun + o);
        if (p != 0) call_v(e, vfn(e, p, 0x30), p, {});
    }
}

// ------------------------------------------------------------------ batch 2 (11/12)
enum : u32 {
    X_GUN_CAN_FIRE = ::game::exe::fn::gun::baseCanFire,          // thiscall(gun, x), ret 4 -> al
    X_BOMBPLAT_ROUND_COUNT = ::game::exe::fn::planes::roundsIn,  // thiscall(plat) -> eax
    X_BOMBPLAT_COUNT_B = ::game::exe::fn::planes::fn_6E3520,      // thiscall(plat) -> eax (so ong/slot)
    X_RANDOM_UNIFORM = ::game::exe::fn::random::between,        // ecx = kenh (1), (lo, hi), ret 8 -> st0
    X_GUN_SET_BARREL_RELOAD = ::game::exe::fn::gun::setReload, // thiscall(gun, barrel, float t, bool), ret 0Ch
};
// Platform cua thap phao: unit[538h]+94h la mang con tro; mo rong neu [38Ch] >= so phan tu (nhu exe).
template <class E>
inline u32 turning_gun_platform(E& e, u32 tg) {
    const i32 idx = (i32)e.r32(tg + 0x38C);
    const u32 vec = e.r32(e.r32(tg + 0x3F0) + 0x538) + 0x94;
    if (!(idx < (i32)e.r32(vec + 4))) call_v(e, X_PTR_ARRAY_RESIZE, vec, {(u32)(idx + 1)});
    return e.r32(e.r32(vec) + (u32)idx * 4);
}
// 0x85A830 BSP_TurningGun_CanFire (thiscall tg, x; ret 4) -> al.
template <class E>
inline u8 turning_gun_can_fire_85a830(E& e, u32 tg, u32 x) {
    if (e.r8(tg + 0x490) != 0) return 0;
    const u32 plat = turning_gun_platform(e, tg);
    if (!angles_in_fire_window_7f60a0(e, plat, e.rf(tg + 0x480), e.rf(tg + 0x484))) return 0;
    return (u8)call_i(e, X_GUN_CAN_FIRE, tg, {x});
}
// 0x85A8B0 BSP_TurningGun_CanReachAngles (thiscall tg, yaw, pitch; ret 8) -> al: goc (da wrap) trong cua so traverse.
template <class E>
inline bool turning_gun_can_reach_85a8b0(E& e, u32 tg, float yaw, float pitch) {
    const float y = wrap_value(yaw), p = wrap_value(pitch);
    const u32 plat = turning_gun_platform(e, tg);
    return angles_in_traverse_window_7f5fc0(e, plat, y, p);
}
// 0x7BC8C0 BSP_WeaponController_TotalBombRounds (thiscall wc) -> st0 = tong RoundCount / max(tong 0x6E3520, 1).
template <class E>
inline float weapon_controller_total_bomb_rounds_7bc8c0(E& e, u32 wc) {
    i32 a = 0, b = 0;
    const i32 n = (i32)e.r32(wc + 0x994);
    for (i32 i = 0; i < n; ++i) {
        const u32 p = wc + 0x974 + 4u * (u32)i;
        a += (i32)call_i(e, X_BOMBPLAT_ROUND_COUNT, e.r32(p), {});
        b += (i32)call_i(e, X_BOMBPLAT_COUNT_B, e.r32(p), {});
    }
    if (n <= 0 || !(b > 1)) b = 1;
    return (float)((double)a / (double)b);
}
// 0x7B9410 BSP_WeaponController_FindReadyRocket (thiscall wc, x; ret 4) -> al: co bom/ten lua r = plat->vt[220h](x),
// r->vt[8](33h) va r[E0h] <= 0.
template <class E>
inline bool weapon_controller_find_ready_rocket_7b9410(E& e, u32 wc, u32 x) {
    for (i32 i = 0; i < (i32)e.r32(wc + 0x994); ++i) {
        const u32 p = e.r32(wc + 0x974 + 4u * (u32)i);
        const u32 r = call_i(e, vfn(e, p, 0x220), p, {x});
        if (r == 0) continue;
        if ((call_i(e, vfn(e, r, 8), r, {0x33u}) & 0xFF) == 0) continue;
        if (0.0f >= e.rf(r + 0xE0)) return true;
    }
    return false;
}
// 0x72D520 BSP_Gun_RearmBarrel (thiscall gun, barrel, bool rand; ret 8).
template <class E>
inline void gun_rearm_barrel_72d520(E& e, u32 gun, u32 barrel, u32 rnd) {
    const u32 unit = e.r32(gun + 0x3F0);
    if ((call_i(e, vfn(e, unit, 0x1F4), unit, {e.r32(gun + 0x3F4)}) & 0xFF) != 0) {
        const u32 u2 = e.r32(gun + 0x3F0);
        call_v(e, vfn(e, u2, 0x1F8), u2, {e.r32(gun + 0x3F4)});
        if ((rnd & 0xFF) == 0) return;
        const u32 c = e.r32(gun + 0x3F8);
        const float t = call_f(e, X_RANDOM_UNIFORM, 1u, {e.r32(c + 0x28), e.r32(c + 0x2C)});
        call_v(e, X_GUN_SET_BARREL_RELOAD, gun, {barrel, bitsf(t), 1u});
        return;
    }
    call_v(e, X_GUN_SET_BARREL_RELOAD, gun, {barrel, 0x7F7FFFFFu, 0u});
}

// ------------------------------------------------------------------ batch 4: message mang / co (11/12)
enum : u32 {
    X_MSG_READ_EXT_HEADER = ::game::exe::fn::message::readHeader,      // thiscall(msg, cur), ret 4
    X_BIT_READ_BOOL = ::game::exe::fn::other::BSP_BitCursor_ReadBoolean,            // thiscall(cur+4, u8*), ret 4
    X_BIT_READ_DWORD = ::game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword,           // thiscall(cur+4, u32*, nbits), ret 8
    X_GUN_SELECT_FIRE_MODE = ::game::exe::fn::gun::selectMode,     // thiscall(gun, mode, 0), ret 8
    X_ENTITY_HANDLE_MSG_4B4C = ::game::exe::fn::scene::Entity_HandleMessages4B4C,   // thiscall(ent, msg), ret 4 -> al
    X_RTG_APPLY_AIM_FIRE = ::game::exe::fn::weapons::RapidTurningGun_ApplyAimAndFireMessage,       // thiscall(gun, msg), ret 4
    X_MSG_BASE_CONSTRUCT = ::game::exe::fn::message::construct,       // thiscall(msg, type), ret 4
    X_SESSION_BROADCAST = ::game::exe::fn::unit::sendToOthers,        // thiscall(owner, msg*, 0), ret 8
    X_GUN_STOP_FIRING_FX = ::game::exe::fn::gun::stopFiringEffects,       // thiscall(gun)
    X_RANDOM_UNIFORM_F = ::game::exe::fn::random::between,         // ecx = 1, (lo, hi), ret 8 -> st0
    X_OBSERVER_UNREGISTER_G = ::game::exe::fn::entity::watchEnds,    // fastcall(ecx, edx)
};
// 0x6E3980 BSP_SessionMessage_GUN_FIRE_IsType (stdcall type; ret 4) -> eax: type in {ADh, 49h, 46h}.
inline u32 gun_fire_is_type_6e3980(u32 t) { return (t == 0xAD || t == 0x49 || t == 0x46) ? 1u : 0u; }
// 0x728E10 BSP_SessionMessage_GUN_SET_FIRE_MODE_Read (thiscall msg, cur; ret 4): header, bool [1Ch], u32:2 [20h].
template <class E>
inline void gun_set_fire_mode_read_728e10(E& e, u32 msg, u32 cur) {
    call_v(e, X_MSG_READ_EXT_HEADER, msg, {cur});
    call_v(e, X_BIT_READ_BOOL, cur + 4, {msg + 0x1C});
    call_v(e, X_BIT_READ_DWORD, cur + 4, {msg + 0x20, 2u});
}
// 0x72D830 BSP_Gun_HandleNetworkMessage (thiscall gun, msg; ret 4) -> al. Loai [msg+10h]:
// 4Bh/4Ch -> 1; 68h -> vt[1C8h](msg); 69h -> vt[1CCh](msg); ACh -> SelectFireMode([msg+20h], 0); ADh -> vt[1DCh]();
// khac -> Entity_HandleMessages4B4C(msg) (tail).
template <class E>
inline u8 gun_handle_net_msg_72d830(E& e, u32 gun, u32 msg) {
    switch (e.r8(msg + 0x10)) {
    case 0x4B: case 0x4C: return 1;
    case 0x68: call_v(e, vfn(e, gun, 0x1C8), gun, {msg}); return 1;
    case 0x69: call_v(e, vfn(e, gun, 0x1CC), gun, {msg}); return 1;
    case 0xAC: call_v(e, X_GUN_SELECT_FIRE_MODE, gun, {e.r32(msg + 0x20), 0u}); return 1;
    case 0xAD: call_v(e, vfn(e, gun, 0x1DC), gun, {}); return 1;
    default: return (u8)call_i(e, X_ENTITY_HANDLE_MSG_4B4C, gun, {msg});
    }
}
// 0x84C7E0 BSP_RapidTurningGun_HandleNetworkMessage (thiscall gun, msg; ret 4): B0h -> ApplyAimAndFireMessage.
template <class E>
inline u8 rapid_turning_gun_handle_net_msg_84c7e0(E& e, u32 gun, u32 msg) {
    if (e.r8(msg + 0x10) == 0xB0) { call_v(e, X_RTG_APPLY_AIM_FIRE, gun, {msg}); return 1; }
    return gun_handle_net_msg_72d830(e, gun, msg);
}
// 0x7290D0 BSP_SessionMessage_S_T_GUN_FIRE_Construct (thiscall msg, gun, a2, u8 a3, f a4, f a5, u8 a6, f a7; ret 1Ch).
template <class E>
inline u32 st_gun_fire_msg_construct_7290d0(E& e, u32 msg, const u32* a) {
    const u32 gun = a[0];
    call_v(e, X_MSG_BASE_CONSTRUCT, msg, {0xB0u});
    e.w16(msg + 0x18, 0);
    e.w8(msg + 0x1A, 0);
    e.w8(msg + 0x1C, 0);
    e.w32(msg + 4, 1);
    e.w32(msg, ::game::exe::var::rdata::rdata_CFDE8C);
    e.wf(msg + 0x20, e.rf(gun + 0x488));
    e.w32(msg + 0x28, a[1]);
    e.wf(msg + 0x24, e.rf(gun + 0x48C));
    e.w32(msg + 0x30, a[3]);
    e.w32(msg + 0x34, a[4]);
    e.w8(msg + 0x2C, (u8)a[2]);
    e.w16(msg + 0x38, e.r16(e.r32(gun + 0x3B4) + 4));
    e.w8(msg + 0x3A, (u8)a[5]);
    e.w32(msg + 0x3C, a[6]);
    wrap_angle_605070(e, msg + 0x20);
    wrap_angle_605070(e, msg + 0x24);
    return msg;
}
// 0x72D2C0 BSP_Gun_SetTriggerHeld (thiscall gun, bool held; ret 4).
template <class E>
inline void gun_set_trigger_held_72d2c0(E& e, u32 gun, u32 held) {
    const u32 u = e.r32(gun + 0x3F0);
    u8 bl = 0;
    if (u != 0 && e.r8(u + 0x5D) == 0 && e.r8(gun + 0x5D) == 0) bl = (u8)held;
    if (bl == 0 && e.r32(gun + 0x46C) != 0) {
        call_fc(e, X_OBSERVER_UNREGISTER_G, e.r32(gun + 0x46C), gun + 0x458, {}, RET_VOID);
        e.w32(gun + 0x458 + 0x14, 0);
    }
    if (e.r8(gun + 0x454) == bl) return;
    if ((call_i(e, vfn(e, gun, 0x5C), gun, {0x23u}) & 0xFF) != 0) {
        const u32 mk = e.local_mark();
        const u32 m = e.local(0x30);
        call_v(e, X_MSG_BASE_CONSTRUCT, m, {0xAFu});
        e.w16(m + 0x18, 0);
        e.w8(m + 0x1A, 0);
        e.w32(m + 4, 1);
        e.w8(m + 0x1C, 0);
        e.w32(m, ::game::exe::vtable::TriggerMessage);
        e.w8(m + 0x20, bl);
        call_v(e, X_SESSION_BROADCAST, gun, {m, 0u});
        e.w32(m, ::game::exe::vtable::Message);
        e.local_release(mk);
    }
    e.w8(gun + 0x454, bl);
    if (bl != 0) e.wf(gun + 0x478, call_f(e, X_RANDOM_UNIFORM_F, 1u, {0u, bitsf(0.119999997f)}));
    else call_v(e, X_GUN_STOP_FIRING_FX, gun, {});
}

}  // namespace weapon
