// weapon_more5_h.h - luot 5 nhom h (11/12): fn 236..244, dich tu ma may exe (capstone, asm\<addr>_*.asm).
// Quy uoc nhu weapon_more4.h: template<class E> tren Env guns (dia chi 32-bit), ham con chua port qua e.call.
// Chuoi x87 nhieu buoc trong thanh ghi -> template R (float = PC24, double = PC53), chon theo pc_mode().
// fn >= 192 -> mask replace_mask_hi3 (bit fn - 192), dem weapon32_calls_hi3.
// CHUA THU TRONG GAME.
#pragma once
#include "weapon_more4.h"

namespace weapon { namespace w5h {

enum : u32 {
    X5H_CMDTARGET_RESOLVE = ::game::exe::fn::crew::orderedTarget,       // thiscall(t) -> eax
    X5H_OBS_UNREGISTER = ::game::exe::fn::entity::watchEnds,          // fastcall(ecx = doi tuong, edx = cap)
    X5H_OBS_REGISTER = ::game::exe::fn::entity::watch,            // fastcall(ecx = doi tuong, edx = cap)
    X5H_POSE_REFRESH = ::game::exe::fn::entity::refreshWorld,            // thiscall(ent)
    X5H_WD_CLEAR_OVERRIDE = ::game::exe::fn::weapons::BSP_WeaponDirector_ClearOverrideCommand,       // thiscall(wd)
    X5H_WD_CLEAR_ALL_SLOTS = ::game::exe::fn::weapons::BSP_WeaponDirector_ClearAllCommandSlots,      // thiscall(wd) (fn 71)
    X5H_WD_INTERNAL_CLEAR = ::game::exe::fn::director::clearQueued,       // thiscall(wd, idx), ret 4 (fn 237)
    X5H_WD_SET_OVERRIDE_CMD = ::game::exe::fn::weapons::BSP_WeaponDirector_SetOverrideCommand,     // thiscall(wd, cmd, desc), ret 8
    X5H_WD_SET_PATH_FOLLOW = ::game::exe::fn::weapons::BSP_WeaponDirector_SetPathFollowMode,      // thiscall(wd, p), ret 4
    X5H_WD_STORE_FIRE_TARGET = ::game::exe::fn::weapons::BSP_WeaponDirector_StoreFireTarget,    // thiscall(wd, ent, byte), ret 8
    X5H_WD_71C0B0 = ::game::exe::fn::other::fn_71C0B0,               // thiscall(wd, x), ret 4
    X5H_WD_ADD_USER_PATH_POINT = ::game::exe::fn::weapons::BSP_WeaponDirector_ApplyAddUserPathPoint,  // thiscall(wd, p), ret 4
    X5H_WD_CLEAR_USER_PATH_POINTS = ::game::exe::fn::weapons::BSP_WeaponDirector_ClearUserPathPoints,  // thiscall(wd)
    X5H_GUM_RESOLVE_ENTITY_F20 = ::game::exe::fn::other::BSP_GameUnitMessage_ResolveEntityAtField20,  // thiscall(msg) -> eax
    X5H_GUM_READ_TARGET_DESC = ::game::exe::fn::ai::BSP_GameUnitMessage_ReadTargetDescriptor,    // thiscall(msg, out*), ret 4 -> eax
    X5H_GUM_CMD_FROM_ORDINAL = ::game::exe::fn::other::BSP_GameUnitMessage_CommandFromOrdinal,    // thiscall(msg) -> eax
    X5H_MSG_RESOLVE_TARGET_ENTITY = ::game::exe::fn::ai::BSP_SessionMessage_ResolveTargetEntity,  // thiscall(msg) -> eax
    X5H_CMDTARGET_FROM_ENTITY = ::game::exe::fn::planes::targetOfUnit,   // thiscall(out, ent, float), ret 8 -> eax
    X5H_DEBUG_PRINTF = ::game::exe::fn::planes::complain,            // cdecl(fmt, ...)
    X5H_OPERATOR_NEW = ::game::exe::fn::crt::newMemory,            // cdecl(size) -> eax
    X5H_DIRECTOR_PATH_CTOR = ::game::exe::fn::other::BSP_DirectorPathObject_Construct,      // thiscall(p, wd), ret 4 -> eax
    X5H_RANDOM_UNIFORM = ::game::exe::fn::random::between,          // ecx = 1, (lo, hi), ret 8 -> st0
    X5H_MATRIX_INVERT = ::game::exe::fn::cameraInput::inverse,           // fastcall(ecx = out, edx = src) -> eax
    X5H_BIT_WRITE_BOOL = ::game::exe::fn::other::BSP_BitCursor_WriteBoolean,          // thiscall(cur, v), ret 4
    X5H_BIT_WRITE_FLOAT = ::game::exe::fn::other::BSP_BitCursor_WriteNumericFloat,         // thiscall(cur, v, 0, 1, max, nbits), ret 14h
    X5H_BIT_WRITE_SDWORD = ::game::exe::fn::other::BSP_BitCursor_WriteSignedDwordBits,        // thiscall(cur, v, nbits), ret 8
    X5H_LUA_GET_BY_NAME = ::game::exe::fn::lua::byName,         // thiscall(lua, out*, name), ret 8 -> eax
    X5H_LUA_GET_BY_INDEX = ::game::exe::fn::lua::byIndex,        // thiscall(obj, out*, idx), ret 8 -> eax
    X5H_LUA_GET_NUMBER = ::game::exe::fn::scriptArgs::toNumber,          // thiscall(obj) -> st0
    X5H_LUA_DESTRUCT = ::game::exe::fn::lua::end,            // thiscall(obj)
    X5H_IAT_INC = ::game::exe::var::imports::interlockedIncrement,                 // [IAT] stdcall(long*) -> eax
    X5H_IAT_DEC = ::game::exe::var::imports::interlockedDecrement,                 // [IAT] stdcall(long*) -> eax
    X5H_TREE_ERASE_RANGE = ::game::exe::fn::other::fn_441E50,        // thiscall(c, it*, c, first, c, head), ret 14h -> eax
    X5H_TREE_INSERT_RANGE = ::game::exe::fn::other::fn_440D90,       // thiscall(c, src), ret 4
    X5H_UNIT_ROLE_OPEN = ::game::exe::fn::unit::roleOpenToSlot,          // thiscall(u, 2, slot), ret 8 -> al
    X5H_GUN_IS_AA = ::game::exe::fn::gun::isAntiAir,               // thiscall(gun) -> al
    X5H_GUN_IS_ARTILLERY = ::game::exe::fn::gun::isArtillery,        // thiscall(gun) -> al
    X5H_SUB_SHALLOW = ::game::exe::fn::submarine::tubesCanFire,             // thiscall(sub) -> al
    G5H_GAME = ::game::exe::var::theGame,
    G5H_NOW = ::game::exe::var::gameTime,                     // float thoi gian game
    G5H_F876B0 = ::game::exe::var::stepNumber,
    G5H_ZERO_V3 = ::game::exe::var::nowhere,                 // 3 float (vector 0 dung chung)
    G5H_GUNNERY_TBL = ::game::exe::var::skills::aimErrors,             // con tro bang 28h byte / lop
};

template <class E> inline void refresh5(E& e, u32 ent) {
    if (e.r8(ent + 0xC8) == 0) call_v(e, X5H_POSE_REFRESH, ent, {});
}
// CommandTarget 18h byte: byte 0 (co), byte 1, word 2, dword 4 (doi tuong), 3 float vi tri +8, float +14h.
template <class E> inline void cmd_target_set_object(E& e, u32 t, u32 obj) {
    e.w32(t + 8, e.r32(G5H_ZERO_V3));
    e.w32(t + 0xC, e.r32(G5H_ZERO_V3 + 4));
    e.w32(t + 0x10, e.r32(G5H_ZERO_V3 + 8));
    e.w16(t, 0);
    e.w32(t + 4, obj);
    e.w8(t, 1);
    e.w16(t + 2, e.r16(obj + 0x174));
    e.wf(t + 0x14, 0.0f);
}
template <class E> inline void cmd_target_set_point_of(E& e, u32 t, u32 obj) {
    refresh5(e, obj);
    e.w16(t, 0);
    e.w8(t + 1, 1);
    e.wf(t + 8, e.rf(obj + 0xFC));
    e.wf(t + 0xC, e.rf(obj + 0x100));
    e.wf(t + 0x10, e.rf(obj + 0x104));
    e.w32(t + 4, 0);
    e.w8(t, 0);
    e.w16(t + 2, 0);
    e.wf(t + 0x14, 0.0f);
}
template <class E> inline void cmd_target_clear_zero(E& e, u32 t) {
    e.w32(t + 8, e.r32(G5H_ZERO_V3));
    e.w32(t + 0xC, e.r32(G5H_ZERO_V3 + 4));
    e.w32(t + 0x10, e.r32(G5H_ZERO_V3 + 8));
    e.w16(t, 0);
    e.w32(t + 4, 0);
    e.w8(t, 0);
    e.w16(t + 2, 0);
    e.wf(t + 0x14, 0.0f);
}

// ------------------------------------------------------------------ 0x71EDD0 BSP_WeaponDirector_TargetStillValid (fn 236)
// thiscall(wd, CommandTarget* t, a2 khong dung; ret 8) -> al. byte [t] == 0 -> 1. obj = Resolve(t); obj la tau co nhom
// (vt5C(0Fh), [obj+9D4h] = nhom, [nhom+3CCh] = so, [nhom+3D0h + 4i] = thanh vien, i <= 4): chon thanh vien CUOI cung song
// (byte +5Dh == 0) co d^2 toi unit [wd+34h] < FLT_MAX (quirk: nguong khong doi, khong lay gan nhat). Luon bo dang ky
// observer obj; co thanh vien -> dang ky, t = {1, obj = m, id [m+174h]}, al = 0; khong -> t = diem vi tri obj, al = 1.
// Ngoai fuzz: Resolve tra NULL (exe doc [0+C8h] -> vo), so thanh vien > 5 (exe doc [0+5Dh]).
template <class R, class E> inline u32 wd_target_still_valid_t(E& e, u32 wd, u32 t) {
    if (e.r8(t) == 0) return 1;
    const u32 obj = call_i(e, X5H_CMDTARGET_RESOLVE, t, {});
    u32 pick = 0;
    if (obj != 0 && (call_i(e, vfn(e, obj, 0x5C), obj, {0xFu}) & 0xFF) != 0) {
        const u32 s = (call_i(e, vfn(e, obj, 0x5C), obj, {0xFu}) & 0xFF) != 0 ? obj : 0u;
        const u32 grp = e.r32(s + 0x9D4);
        if (grp != 0) {
            for (i32 i = 0; i < (i32)e.r32(grp + 0x3CC); ++i) {
                const u32 m = ((u32)i > 4) ? 0u : e.r32(grp + 0x3D0 + 4 * (u32)i);
                if (e.r8(m + 0x5D) != 0) continue;
                const u32 u = e.r32(wd + 0x34);
                refresh5(e, u);
                refresh5(e, m);
                const float dx = e.rf(m + 0xFC) - e.rf(u + 0xFC);
                const float dy = e.rf(m + 0x100) - e.rf(u + 0x100);
                const float dz = e.rf(m + 0x104) - e.rf(u + 0x104);
                const float d = (float)(((R)dy * (R)dy + (R)dx * (R)dx) + (R)dz * (R)dz);
                if (3.4028234663852886e+38 > (double)d) pick = m;
            }
        }
    }
    const u32 pair = wd != 0 ? wd + 0x1C : 0u;
    call_fc(e, X5H_OBS_UNREGISTER, obj, pair, {}, RET_VOID);
    if (pick != 0) {
        call_fc(e, X5H_OBS_REGISTER, pick, pair, {}, RET_VOID);
        cmd_target_set_object(e, t, pick);
        return 0;
    }
    cmd_target_set_point_of(e, t, obj);
    return 1;
}
template <class E> inline u32 wd_target_still_valid_71edd0(E& e, u32 wd, u32 t) {
    return pc_mode() == PC53 ? wd_target_still_valid_t<double>(e, wd, t) : wd_target_still_valid_t<float>(e, wd, t);
}

// ------------------------------------------------------------------ 0x720850 BSP_WeaponDirector_InternalClearPrimaryCommand (fn 237)
// thiscall(wd, idx; ret 4). Lenh slot i: wd+54h+1Ch*i (dword lenh, CommandTarget 18h o +4), 10 slot; duong di [wd+1A4h+4i].
// Log debug 0x4254B0(fmt, ten, idx, mode, unit->vt10(x), x) (vt10 pop 0, add esp 18h). Mode [30h] == 0: [188h] != 0 -> 2, [54h] == 0 -> thoat, khac -> 1. idx == 0: mode 2 -> ClearOverride;
// mode = 1; n = so slot lien tiep khac 0; bo observer muc tieu slot 0; luu slot 0 vao +16Ch; n <= 1 -> slot 0 = diem vi tri,
// lenh = 0, mode = 0; n > 1 -> don slot (1..n-1 -> 0..n-2), xoa slot n-1; n > 0 -> huy duong 0, don duong, new duong cuoi;
// vt[6Ch](1). idx != 0: huy duong idx, idx < 9 -> don slot+duong idx+1..9, xoa slot 9; new duong cuoi (khong vt6C).
// SEH: FuncInfo nTryBlocks = 0 (unwind = delete doi tuong vua new khi ctor nem).
template <class E> inline void copy_cmd_slot5(E& e, u32 dst, u32 src) {
    e.w32(dst, e.r32(src));
    e.w8(dst + 4, e.r8(src + 4));
    e.w8(dst + 5, e.r8(src + 5));
    e.w16(dst + 6, e.r16(src + 6));
    e.w32(dst + 8, e.r32(src + 8));
    for (u32 k = 0xC; k <= 0x18; k += 4) e.wf(dst + k, e.rf(src + k));
}
template <class E> inline void wd_new_last_path(E& e, u32 wd) {
    u32 p = call_i(e, X5H_OPERATOR_NEW, 0, {0x50u});
    p = p != 0 ? call_i(e, X5H_DIRECTOR_PATH_CTOR, p, {wd}) : 0u;
    e.w32(wd + 0x1C8, p);
}
template <class E> inline void wd_internal_clear_primary_720850(E& e, u32 wd, u32 idx) {
    const u32 slot = e.r32(wd + (idx + 3) * 0x1C);
    const u32 name = slot != 0 ? call_i(e, vfn(e, slot, 4), slot, {}) : ::game::exe::var::text::EmptyCommand;   // "EmptyCommand"
    const u32 u = e.r32(wd + 0x34);
    const u32 f6b0 = e.r32(G5H_F876B0);
    const u32 m = call_i(e, vfn(e, u, 0x10), u, {f6b0});   // vt10 khong don stack: f6b0 o lai lam doi so thu 6 cua printf
    call_v(e, X5H_DEBUG_PRINTF, 0, {::game::exe::var::text::InternalClearPrimaryCommand_s_d_mode_d_s, name, idx, e.r32(wd + 0x30), m, f6b0});
    if (e.r32(wd + 0x30) == 0) {
        if (e.r32(wd + 0x188) != 0) e.w32(wd + 0x30, 2);
        else if (e.r32(wd + 0x54) == 0) return;
        else e.w32(wd + 0x30, 1);
    }
    if (idx == 0) {
        if (e.r32(wd + 0x30) == 2) call_v(e, X5H_WD_CLEAR_OVERRIDE, wd, {});
        e.w32(wd + 0x30, 1);
        i32 n = 0;
        while (n < 10 && e.r32(wd + 0x54 + 0x1C * (u32)n) != 0) ++n;
        const u32 tgt = wd + 0x58;
        const u32 obj = call_i(e, X5H_CMDTARGET_RESOLVE, tgt, {});
        if (obj != 0) call_fc(e, X5H_OBS_UNREGISTER, obj, wd + 0x1C, {}, RET_VOID);
        copy_cmd_slot5(e, wd + 0x16C, wd + 0x54);
        if (n <= 1) {
            if (obj != 0) cmd_target_set_point_of(e, tgt, obj);
            e.w32(wd + 0x54, 0);
            e.w32(wd + 0x30, 0);
        } else {
            for (i32 k = 0; k < n - 1; ++k) copy_cmd_slot5(e, wd + 0x54 + 0x1C * (u32)k, wd + 0x54 + 0x1C * (u32)(k + 1));
            const u32 last = wd + 0x54 + 0x1C * (u32)(n - 1);
            e.w32(last, 0);
            cmd_target_clear_zero(e, last + 4);
        }
        if (n > 0) {
            const u32 p0 = e.r32(wd + 0x1A4);
            if (p0 != 0) {
                call_v(e, vfn(e, p0, 0), p0, {1u});
                e.w32(wd + 0x1A4, 0);
            }
            for (u32 o = 0x1A4; o < 0x1C8; o += 4) e.w32(wd + o, e.r32(wd + o + 4));
            wd_new_last_path(e, wd);
        }
        call_v(e, vfn(e, wd, 0x6C), wd, {1u});
        return;
    }
    const u32 pp = wd + idx * 4 + 0x1A4;
    const u32 c = e.r32(pp);
    if (c != 0) {
        call_v(e, vfn(e, c, 0), c, {1u});
        e.w32(pp, 0);
    }
    if ((i32)idx < 9) {
        for (i32 k = (i32)idx; k < 9; ++k) {
            copy_cmd_slot5(e, wd + 0x54 + 0x1C * (u32)k, wd + 0x54 + 0x1C * (u32)(k + 1));
            e.w32(wd + 0x1A4 + 4 * (u32)k, e.r32(wd + 0x1A4 + 4 * (u32)(k + 1)));
        }
        e.w32(wd + 0x150, 0);
        cmd_target_clear_zero(e, wd + 0x154);
    }
    wd_new_last_path(e, wd);
}

// ------------------------------------------------------------------ 0x721A40 BSP_WeaponDirector_ApplyGameUnitMessage (fn 238)
// thiscall(h, msg; ret 4), [h] = wd. Bo qua khi wd/unit NULL, [unit vt13Ch]() NULL hoac byte +5Eh != 0. msg->vt0C(kieu):
// 5Ah -> wd->vt38(msg); 5Bh -> CommandTarget tu entity (0x720FA0) -> wd->vt60(E08F80h, ct), SetPathFollowMode(msg+24h);
// 5Ch -> (che do [[E188A8h]+1FE4h] == 2: desc co co va Resolve NULL -> bo) byte +20h ? wd->vt60(cmd, desc) : SetOverride;
// 5Dh -> byte +20h ? ([+24h] < 0 ? ClearAll : InternalClear([+24h])) : ClearOverride; 5Eh -> StoreFireTarget(ent, byte +23h);
// 60h -> 0x71C0B0([+20h]); 5Fh -> byte +2Ch ? AddUserPathPoint(msg+20h) : ClearUserPathPoints.
template <class E> inline void wd_apply_game_unit_msg_721a40(E& e, u32 h, u32 msg) {
    const u32 wd = e.r32(h);
    if (wd == 0) return;
    const u32 u = e.r32(wd + 0x34);
    if (u == 0) return;
    const u32 r = call_i(e, vfn(e, u, 0x13C), u, {});
    if (r == 0 || e.r8(r + 0x5E) != 0) return;
    auto is = [&](u32 k) { return (call_i(e, vfn(e, msg, 0xC), msg, {k}) & 0xFF) != 0; };
    if (is(0x5A)) {
        const u32 w = e.r32(h);
        call_v(e, vfn(e, w, 0x38), w, {msg});
        return;
    }
    const u32 mk = e.local_mark();
    const u32 L = e.local(0x18);
    if (is(0x5B)) {
        const u32 vt = e.r32(e.r32(h));
        const u32 ent = call_i(e, X5H_GUM_RESOLVE_ENTITY_F20, msg, {});
        const u32 ct = call_i(e, X5H_CMDTARGET_FROM_ENTITY, L, {ent, bitsf(0.0f)});
        call_v(e, e.r32(vt + 0x60), e.r32(h), {::game::exe::var::ai::followPath, ct});
        call_v(e, X5H_WD_SET_PATH_FOLLOW, e.r32(h), {msg + 0x24});
    } else if (is(0x5C)) {
        bool go = true;
        if (e.r32(e.r32(G5H_GAME) + 0x1FE4) == 2) {
            const u32 d = call_i(e, X5H_GUM_READ_TARGET_DESC, msg, {L});
            if (e.r8(d) != 0) {
                const u32 d2 = call_i(e, X5H_GUM_READ_TARGET_DESC, msg, {L});
                if (call_i(e, X5H_CMDTARGET_RESOLVE, d2, {}) == 0) go = false;
            }
        }
        if (go) {
            if (e.r8(msg + 0x20) != 0) {
                const u32 vt = e.r32(e.r32(h));
                const u32 d = call_i(e, X5H_GUM_READ_TARGET_DESC, msg, {L});
                const u32 c = call_i(e, X5H_GUM_CMD_FROM_ORDINAL, msg, {});
                call_v(e, e.r32(vt + 0x60), e.r32(h), {c, d});
            } else {
                const u32 d = call_i(e, X5H_GUM_READ_TARGET_DESC, msg, {L});
                const u32 c = call_i(e, X5H_GUM_CMD_FROM_ORDINAL, msg, {});
                call_v(e, X5H_WD_SET_OVERRIDE_CMD, e.r32(h), {c, d});
            }
        }
    } else if (is(0x5D)) {
        const u32 w = e.r32(h);
        if (e.r8(msg + 0x20) != 0) {
            const u32 v = e.r32(msg + 0x24);
            if ((i32)v < 0) call_v(e, X5H_WD_CLEAR_ALL_SLOTS, w, {});
            else call_v(e, X5H_WD_INTERNAL_CLEAR, w, {v});
        } else {
            call_v(e, X5H_WD_CLEAR_OVERRIDE, w, {});
        }
    } else if (is(0x5E)) {
        const u32 b = e.r8(msg + 0x23);
        const u32 ent = call_i(e, X5H_MSG_RESOLVE_TARGET_ENTITY, msg, {});
        call_v(e, X5H_WD_STORE_FIRE_TARGET, e.r32(h), {ent, b});
    } else if (is(0x60)) {
        call_v(e, X5H_WD_71C0B0, e.r32(h), {e.r32(msg + 0x20)});
    } else if (is(0x5F)) {
        const u32 w = e.r32(h);
        if (e.r8(msg + 0x2C) != 0) call_v(e, X5H_WD_ADD_USER_PATH_POINT, w, {msg + 0x20});
        else call_v(e, X5H_WD_CLEAR_USER_PATH_POINTS, w, {});
    }
    e.local_release(mk);
}

// ------------------------------------------------------------------ 0x862CD0 BSP_GunneryTargetRecord_Update (fn 239)
// thiscall(rec). rec: +14h lop muc tieu ([tgt+390h]), +18h tgt, +1Ch ban (shooter), +20h M44 khung luu, +50h..58h diem
// goc (khung cu), +60h..68h diem ngam the gioi, +6Ch goc, +70h sai so, +74h..7Ch vector lech, +80h/+84h moc thoi gian,
// byte +88h lan dau. Bang [E19994h] + lop*28h: +0Ch tran, +10h he so khoang cach, +18h/+1Ch/+20h (lan dau), +24h bien do
// RNG, +28h chu ky, +2Ch mau chu ky. t = clamp(|tgt - ban| / [tgt+490h], 0, 1).
// Lan dau: sai so = |diem ngam - ban| * t^2*e20 + [70h]*(e18 + t*(e1C - e18)); lan sau: chi khi now - [84h] > e28:
// sai so = (now - [80h]) / e2C * (e0C * t) + [70h]. Co cap nhat -> kep min(min(e0C, e10*d), sai so), RNG(-e24, e24)
// (ket qua + AddWrappedAngle bi bo: exe fstp st0, AddWrappedAngle khong tac dung phu -> C++ khong goi), [74h..] =
// Rotate({0,0,sai so}, {0,1,0}, [6Ch]). Sau do diem ngam = ban + R_ban * (Inv([20h]) * {ban.x - [50h], 0, ban.z - [58h]})
// (giu x, z sau lan 1), [20h] = M44 ban (+CCh), [80h] = now.
template <class R> inline float len_thr5(float x, float y, float z) {
    const float s = (float)(((R)y * (R)y + (R)x * (R)x) + (R)z * (R)z);
    return ((double)s > 1e-10) ? (float)std::sqrt((double)s) : 0.0f;
}
template <class R, class E> inline void gunnery_record_update_t(E& e, u32 rec) {
    const u32 sh = e.r32(rec + 0x1C);
    if (sh == 0) return;
    const u32 tg0 = e.r32(rec + 0x18);
    if (tg0 == 0) return;
    const u32 now = e.r32(G5H_NOW);
    const float nowf = fbits(now);
    e.w32(rec + 0x14, e.r32(tg0 + 0x390));
    refresh5(e, sh);
    const u32 tg = e.r32(rec + 0x18);
    refresh5(e, tg);
    const float dist = len_thr5<R>(e.rf(tg + 0xFC) - e.rf(sh + 0xFC), e.rf(tg + 0x100) - e.rf(sh + 0x100),
                                   e.rf(tg + 0x104) - e.rf(sh + 0x104));
    float t = dist / e.rf(e.r32(rec + 0x18) + 0x490);
    if (0.0f > t) t = 0.0f;
    else if (t > 1.0f) t = 1.0f;
    const u32 cls = e.r32(rec + 0x14);
    bool upd = true;
    R acc = 0;
    if (e.r8(rec + 0x88) != 0) {
        e.w32(rec + 0x84, now);
        const u32 ent = e.r32(G5H_GUNNERY_TBL) + cls * 0x28;
        const float e18 = e.rf(ent + 0x18);
        const u32 sh2 = e.r32(rec + 0x1C);
        const R D = (R)e.rf(ent + 0x1C) - (R)e18;
        const float a = (float)((R)e18 + ((R)t * D) / (R)1.0);
        const float b = (float)(((R)t * (R)t) * (R)e.rf(ent + 0x20));
        refresh5(e, sh2);
        const float L = len_thr5<R>(e.rf(rec + 0x60) - e.rf(sh2 + 0xFC), e.rf(rec + 0x64) - e.rf(sh2 + 0x100),
                                    e.rf(rec + 0x68) - e.rf(sh2 + 0x104));
        e.w8(rec + 0x88, 0);
        acc = (R)L * (R)b + (R)e.rf(rec + 0x70) * (R)a;
    } else {
        const u32 ent = e.r32(G5H_GUNNERY_TBL) + cls * 0x28;
        const R T = (R)nowf;
        if ((T - (R)e.rf(rec + 0x84)) > (R)e.rf(ent + 0x28)) {
            const R q = (T - (R)e.rf(rec + 0x80)) / (R)e.rf(ent + 0x2C);
            acc = q * ((R)e.rf(ent + 0xC) * (R)t) + (R)e.rf(rec + 0x70);
        } else {
            upd = false;
        }
    }
    if (upd) {
        e.wf(rec + 0x70, (float)acc);
        const u32 ent = e.r32(G5H_GUNNERY_TBL) + e.r32(rec + 0x14) * 0x28;
        const float ca = e.rf(ent + 0xC);
        const float cb = (float)((R)e.rf(ent + 0x10) * (R)dist);
        float m = (ca > cb) ? cb : ca;
        const float r70 = e.rf(rec + 0x70);
        if (m > r70) m = r70;
        e.wf(rec + 0x70, m);
        const float amp = e.rf(e.r32(G5H_GUNNERY_TBL) + e.r32(rec + 0x14) * 0x28 + 0x24);
        (void)call_d(e, X5H_RANDOM_UNIFORM, 1, {bitsf(-0.0f - amp), bitsf(amp)});   // RET_ST0: giu can bang x87
        const u32 v = rec + 0x74;
        e.wf(v + 8, e.rf(rec + 0x70));
        e.wf(v, 0.0f);
        e.wf(v + 4, 0.0f);
        v3_store(e, v, rotate_about_axis_85c3f0(v3_load(e, v), V3{0.0f, 1.0f, 0.0f}, e.rf(rec + 0x6C)));
    }
    const u32 s3 = e.r32(rec + 0x1C);
    refresh5(e, s3);
    V3 d{e.rf(s3 + 0xFC) - e.rf(rec + 0x50), 0.0f, e.rf(s3 + 0x104) - e.rf(rec + 0x58)};
    const u32 mk = e.local_mark();
    const u32 inv = e.local(64), M = e.local(64);
    const u32 src = call_fc(e, X5H_MATRIX_INVERT, inv, rec + 0x20, {});
    for (u32 i = 0; i < 64; i += 4) e.wf(M + i, e.rf(src + i));   // 0x4134F0
    V3 o = transform_dir_42d0d0(e, d, M, false);
    e.local_release(mk);
    d = V3{o.x, 0.0f, o.z};
    const u32 s4 = e.r32(rec + 0x1C);
    refresh5(e, s4);
    o = transform_dir_42d0d0(e, d, s4 + 0xCC, false);
    const u32 s5 = e.r32(rec + 0x1C);
    refresh5(e, s5);
    e.wf(rec + 0x60, e.rf(s5 + 0xFC) + o.x);
    e.wf(rec + 0x64, e.rf(s5 + 0x100) + o.y);
    e.wf(rec + 0x68, e.rf(s5 + 0x104) + o.z);
    const u32 s6 = e.r32(rec + 0x1C);
    refresh5(e, s6);
    for (u32 i = 0; i < 64; i += 4) e.wf(rec + 0x20 + i, e.rf(s6 + 0xCC + i));   // 0x4134F0
    e.w32(rec + 0x80, now);
}
template <class E> inline void gunnery_record_update_862cd0(E& e, u32 rec) {
    if (pc_mode() == PC53) gunnery_record_update_t<double>(e, rec);
    else gunnery_record_update_t<float>(e, rec);
}

// ------------------------------------------------------------------ 0x859CC0 SessionMessage_T_GUN_TURN_SYNC_WriteAngleDeltas (fn 240)
// thiscall(msg, cur; ret 4). Doi xung voi 0x859FE0 (fn 138): kenh (msg +28h/+2Ch/+20h/+24h) <-> ban ghi [msg+40h]
// (+8/+0Ch/+0/+4). |wrap(moi - cu)| < 0.01 -> bool 0, cu = AddWrapped(cu, 0.001); nguoc lai bool 1, float(moi, 0, 1, pi,
// nb = byte [1Ch] == 0 ? 12 : 8), cu = moi. Cuoi: SDword([msg+30h], 2). Cung chuoi loi goi BitCursor -> goi tin giu nguyen.
template <class E> inline void tgun_turn_sync_write_859cc0(E& e, u32 m, u32 cur) {
    if (e.r8(m + 0x1D) == 0) return;
    const u32 nb = e.r8(m + 0x1C) == 0 ? 12u : 8u;
    static const u32 src[4] = {0x28, 0x2C, 0x20, 0x24}, dst[4] = {8, 0xC, 0, 4};
    for (int i = 0; i < 4; ++i) {
        const float d = sub_wrapped_438b10(e.rf(m + src[i]), e.rf(e.r32(m + 0x40) + dst[i]));
        const float ad = (d > 0.0f) ? d : (-0.0f - d);
        if (0.01f > ad) {
            call_v(e, X5H_BIT_WRITE_BOOL, cur, {0u});
            const float o = add_wrapped_438aa0_w(e.rf(e.r32(m + 0x40) + dst[i]), 0.001f);
            e.wf(e.r32(m + 0x40) + dst[i], o);
        } else {
            call_v(e, X5H_BIT_WRITE_BOOL, cur, {1u});
            call_v(e, X5H_BIT_WRITE_FLOAT, cur, {e.r32(m + src[i]), 0u, 1u, bitsf(3.14159274f), nb});
            e.wf(e.r32(m + 0x40) + dst[i], e.rf(m + src[i]));
        }
    }
    call_v(e, X5H_BIT_WRITE_SDWORD, cur, {e.r32(m + 0x30), 2u});
}

// ------------------------------------------------------------------ 0x7F6530 BSP_GunPlatform_ArcRoutedStepDeltas (fn 241)
// thiscall(plat, y0, p0, y1, p1, float* dy, float* dp; ret 18h). *dy = wrap(y1 - y0), *dp = wrap(p1 - p0). Cung [3Ch]
// (n = [40h], 14h byte: byte co (bit 0 = di qua duoc), +4/+8 yaw lo/hi, +0Ch/+10h pitch lo/hi), sai so k = 0.5 do (qword).
// Cung xuat phat = cung dau di qua duoc chua clamp(y0, +-pi); khong co -> thoi. Di theo dau *dy (NaN -> am) tim cung chua
// clamp(y1); gap cung chan -> *dy = -*dy, doi chieu; quay lai cung xuat phat -> thoi. Tren duong (tru cung dich) pitch
// q = (float)(*dp + p0) phai nam trong [lo - k, hi + k] cua moi cung; cung dau vi pham -> *dp = wrap(lo - p0) neu
// lo > *dp + p0 (thanh ghi), nguoc lai wrap(hi - p0).
constexpr double kArcEps5 = 0.008726646192371845;   // qword [0xD08B88]
constexpr float kArcPi5 = 3.1415927410125732f;       // qword [0xCE3D28] / dword [0xD7A264]
inline float arc_clamp5(float v) {
    if (v > kArcPi5) return kArcPi5;
    if (-kArcPi5 > v) return -kArcPi5;
    return v;
}
template <class R, class E> inline bool arc_contains5(E& e, u32 a, float c) {
    const R ck = (R)((double)c + kArcEps5);
    if (!(ck >= (R)e.rf(a + 4))) return false;
    const R cm = (R)((double)c - kArcEps5);
    return (R)e.rf(a + 8) >= cm;
}
template <class R, class E>
inline void arc_routed_step_t(E& e, u32 p, float y0, float p0, float y1, float p1, u32 oy, u32 op) {
    e.wf(oy, sub_wrapped_438b10(y1, y0));
    e.wf(op, sub_wrapped_438b10(p1, p0));
    const u32 beg = e.r32(p + 0x3C);
    auto endp = [&]() { return beg + e.r32(p + 0x40) * 0x14; };
    const float cy = arc_clamp5(y0);
    u32 a = beg;
    const u32 en = endp();
    for (; a != en; a += 0x14)
        if (arc_contains5<R>(e, a, cy) && (e.r8(a) & 1) != 0) break;
    if (a == endp()) return;
    const u32 st = a;
    const float dy = e.rf(oy);
    i32 dir = (dy >= 0.0f) ? 1 : -1;
    const float c1 = arc_clamp5(y1);
    u32 c = st;
    for (;;) {
        if (arc_contains5<R>(e, c, c1)) break;
        if ((e.r8(c) & 1) == 0) break;
        if (dir == -1) {
            c = (c == beg ? endp() : c) - 0x14;
        } else {
            c += 0x14;
            if (c == endp()) c = beg;
        }
        if (st == c) return;
    }
    if ((e.r8(c) & 1) == 0) {
        e.wf(oy, -0.0f - dy);
        dir = -dir;
    }
    if (st == c) return;
    const R s = (R)e.rf(op) + (R)p0;
    const float q = (float)s;
    const R qk = (R)((double)q + kArcEps5);
    const R qm = (R)((double)q - kArcEps5);
    u32 d = st;
    for (;;) {
        if (!(qk >= (R)e.rf(d + 0xC)) || !((R)e.rf(d + 0x10) >= qm)) {
            const float lo = e.rf(d + 0xC);
            if ((R)lo > s) e.wf(op, sub_wrapped_438b10(lo, p0));
            else e.wf(op, sub_wrapped_438b10(e.rf(d + 0x10), p0));
            return;
        }
        if (dir != -1) {
            d += 0x14;
            if (d == endp()) d = beg;
        } else {
            if (d == beg) d = endp();
            d -= 0x14;
        }
        if (d == c) return;
    }
}
template <class E>
inline void gun_platform_arc_routed_step_7f6530(E& e, u32 p, float y0, float p0, float y1, float p1, u32 oy, u32 op) {
    if (pc_mode() == PC53) arc_routed_step_t<double>(e, p, y0, p0, y1, p1, oy, op);
    else arc_routed_step_t<float>(e, p, y0, p0, y1, p1, oy, op);
}

// ------------------------------------------------------------------ 0x836F80 BSP_WeaponHitAccuracy_LoadFromLuaTable (fn 242)
// thiscall(prof, lua; ret 4). [0]/[4] = TargetReferenceSizes[1]/[2]; Accuracy_{10..100}percent_Range[1] -> +8 + 4k,
// [2] -> +30h + 4k (bang doc boi 0x838530 fn 154). Moi so: GetByName -> GetByIndex -> GetNumber (fstp float), huy
// doi tuong index roi doi tuong ten. SEH: nTryBlocks = 0 (44 unwind = Destruct doi tuong tam).
template <class E> inline void hit_accuracy_load_lua_836f80(E& e, u32 o, u32 lua) {
    static constexpr u32 names[10] = {::game::exe::var::text::Accuracy_10percent_Range, ::game::exe::var::text::Accuracy_20percent_Range, ::game::exe::var::text::Accuracy_30percent_Range, ::game::exe::var::text::Accuracy_40percent_Range, ::game::exe::var::text::Accuracy_50percent_Range,
                                  ::game::exe::var::text::Accuracy_60percent_Range, ::game::exe::var::text::Accuracy_70percent_Range, ::game::exe::var::text::Accuracy_80percent_Range, ::game::exe::var::text::Accuracy_90percent_Range, ::game::exe::var::text::Accuracy_100percent_Range};
    auto rd = [&](u32 name, u32 idx, u32 off) {
        const u32 mk = e.local_mark();
        const u32 a = e.local(0x14), b = e.local(0x14);
        const u32 r = call_i(e, X5H_LUA_GET_BY_NAME, lua, {a, name});
        const u32 r2 = call_i(e, X5H_LUA_GET_BY_INDEX, r, {b, idx});
        e.wf(o + off, call_f(e, X5H_LUA_GET_NUMBER, r2, {}));
        call_v(e, X5H_LUA_DESTRUCT, b, {});
        call_v(e, X5H_LUA_DESTRUCT, a, {});
        e.local_release(mk);
    };
    rd(::game::exe::var::text::TargetReferenceSizes, 1, 0);   // "TargetReferenceSizes"
    rd(::game::exe::var::text::TargetReferenceSizes, 2, 4);
    for (u32 k = 0; k < 10; ++k) {
        rd(names[k], 1, 8 + 4 * k);
        rd(names[k], 2, 0x30 + 4 * k);
    }
}

// ------------------------------------------------------------------ 0x95CF80 ammo_record_assign (fn 243)
// thiscall(dst, src; ret 4) -> eax = dst. operator= : float +4/+8/+1Ch/+28h..30h, dword +20h/+24h, con tro dem tham chieu
// +0Ch/+10h/+14h/+18h/+34h/+38h (moi: InterlockedIncrement(p+4); cu: InterlockedDecrement(p+4) == 0 -> vt[0]()),
// cay +3Ch: dst != src -> EraseRange(begin, end) (0x441E50) roi chen tu src (0x440D90).
template <class E> inline u32 ammo_record_assign_95cf80(E& e, u32 d, u32 s) {
    const u32 inc = e.r32(X5H_IAT_INC);
    e.wf(d + 4, e.rf(s + 4));
    e.wf(d + 8, e.rf(s + 8));
    auto ref = [&](u32 off) {
        const u32 a = e.r32(s + off), b = e.r32(d + off);
        if (b == a) return;
        e.w32(d + off, a);
        if (a != 0) call_i(e, inc, 0, {a + 4});
        if (b != 0 && call_i(e, e.r32(X5H_IAT_DEC), 0, {b + 4}) == 0) call_v(e, vfn(e, b, 0), b, {});
    };
    ref(0xC);
    ref(0x10);
    ref(0x14);
    ref(0x18);
    e.wf(d + 0x1C, e.rf(s + 0x1C));
    e.w32(d + 0x20, e.r32(s + 0x20));
    e.w32(d + 0x24, e.r32(s + 0x24));
    e.wf(d + 0x28, e.rf(s + 0x28));
    e.wf(d + 0x2C, e.rf(s + 0x2C));
    e.wf(d + 0x30, e.rf(s + 0x30));
    ref(0x34);
    ref(0x38);
    const u32 c = d + 0x3C, sc = s + 0x3C;
    if (c != sc) {
        const u32 head = e.r32(c + 4);
        const u32 first = e.r32(head);
        const u32 mk = e.local_mark();
        const u32 it = e.local(8);
        call_i(e, X5H_TREE_ERASE_RANGE, c, {it, c, first, c, head});
        e.local_release(mk);
        call_v(e, X5H_TREE_INSERT_RANGE, c, {sc});
    }
    return d;
}

// ------------------------------------------------------------------ 0x9542B0 BSP_Unit_HasWeaponGroup (fn 244)
// thiscall(unit, kind; ret 4) -> al. Bang nhay 0x95449C: 0 -> 1, 1 / > 5 -> 0; 2 = phong khong ([194h], vai tro mo
// 0x59BBD0(2, slot)), 3 = phao xa ([198h]), 4 = ngu loi ([19Ch], tau ngam du nong 0x8527E0), 5 = lop 8/9 ([1A4h]).
// Cong: gia tri != 9 va != slot nguoi choi [[E188A8h]+18ECh] -> 0. Tau ngam (vt5C(8)) sau hon -3 -> 0 (kind 2, 3).
// Duyet sung [48h] (next +44h): vt5C(20h) va loai khop -> 1.
template <class E> inline u32 unit_has_weapon_group_9542b0(E& e, u32 u, u32 kind) {
    auto vt5c = [&](u32 o, u32 k) { return (call_i(e, vfn(e, o, 0x5C), o, {k}) & 0xFF) != 0; };
    auto gate = [&](u32 off) {
        const u32 c = e.r32(u + off);
        return c == 9 || c == e.r32(e.r32(G5H_GAME) + 0x18EC);
    };
    auto deep = [&]() {   // 0x427EB0 -> y
        refresh5(e, u);
        return -3.0f > e.rf(u + 0x100);
    };
    if (kind > 5) return 0;
    switch (kind) {
    case 0: return 1;
    case 1: return 0;
    case 2: {
        const u32 c = e.r32(u + 0x194);
        if (c != 9) {
            const u32 slot = e.r32(e.r32(G5H_GAME) + 0x18EC);
            if (c != slot && (call_i(e, X5H_UNIT_ROLE_OPEN, u, {2u, slot}) & 0xFF) == 0) return 0;
        }
        if (vt5c(u, 8) && deep()) return 0;
        for (u32 g = e.r32(u + 0x48); g != 0; g = e.r32(g + 0x44))
            if (vt5c(g, 0x20) && (call_i(e, X5H_GUN_IS_AA, g, {}) & 0xFF) != 0) return 1;
        return 0;
    }
    case 3: {
        if (!gate(0x198)) return 0;
        if (vt5c(u, 8) && deep()) return 0;
        for (u32 g = e.r32(u + 0x48); g != 0; g = e.r32(g + 0x44))
            if (vt5c(g, 0x20) && (call_i(e, X5H_GUN_IS_ARTILLERY, g, {}) & 0xFF) != 0) return 1;
        return 0;
    }
    case 4: {
        if (!gate(0x19C)) return 0;
        if (vt5c(u, 8) && (call_i(e, X5H_SUB_SHALLOW, u, {}) & 0xFF) == 0) return 0;
        for (u32 g = e.r32(u + 0x48); g != 0; g = e.r32(g + 0x44))
            if (vt5c(g, 0x20) && e.r32(e.r32(g + 0x3F4) + 0x80) == 7) return 1;
        return 0;
    }
    default: {
        if (!gate(0x1A4)) return 0;
        for (u32 g = e.r32(u + 0x48); g != 0; g = e.r32(g + 0x44)) {
            if (!vt5c(g, 0x20)) continue;
            const u32 k = e.r32(e.r32(g + 0x3F4) + 0x80);
            if (k == 8 || k == 9) return 1;
        }
        return 0;
    }
    }
}

// ------------------------------------------------------------------ dispatch
template <class E>
inline int weapon_call_more5(int fn, E& e, u32 self, const u32* a, int n, u32* eax, float* st0) {
    auto U = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(U(i)); };
    (void)F;
    (void)st0;
    switch (fn) {
    case 236: *eax = wd_target_still_valid_71edd0(e, self, U(0)); return 0;
    case 237: wd_internal_clear_primary_720850(e, self, U(0)); return 0;
    case 238: wd_apply_game_unit_msg_721a40(e, self, U(0)); return 0;
    case 239: gunnery_record_update_862cd0(e, self); return 0;
    case 240: tgun_turn_sync_write_859cc0(e, self, U(0)); return 0;
    case 241: gun_platform_arc_routed_step_7f6530(e, self, F(0), F(1), F(2), F(3), U(4), U(5)); return 0;
    case 242: hit_accuracy_load_lua_836f80(e, self, U(0)); return 0;
    case 243: *eax = ammo_record_assign_95cf80(e, self, U(0)); return 0;
    case 244: *eax = unit_has_weapon_group_9542b0(e, self, U(0)); return 0;
    default: return 1;
    }
}

}}  // namespace weapon::w5h
