// weapon_more5_g.h - luot 5 nhom g (11/12): Gun/GunClass (dump, setup, destruct, load state, aim, Lua class fields).
// Dich tu ma may exe (capstone, asm\<addr>_*.asm). Quy uoc nhu weapon_more4.h: template<class E> tren Env guns,
// ham con chua port qua e.call. Chuoi x87 nhieu buoc trong thanh ghi -> template R (float = PC24, double = PC53).
// fn 228..235 (>= 192 -> replace_mask_hi3, weapon32_calls_hi3). CHUA THU TRONG GAME.
#pragma once
#include "weapon_more4.h"

namespace weapon { namespace w5g {

enum : u32 {
    G5_DEVENT_SAVE_ARCHIVE = ::game::exe::fn::files::BSP_DeviceEntity_SaveArchive,       // thiscall(dev, w), ret 4
    G5_OBSERVER_LINK_DESTROY = ::game::exe::fn::mission::endLink,     // thiscall(link)
    G5_SHOT_DECISION_DESTRUCT = ::game::exe::fn::weapons::BSP_GunShotDecision_Destruct,    // thiscall(sd)
    G5_NATIVE_VEC14_RESIZE = ::game::exe::fn::gun::resizeModes,       // thiscall(vec, n), ret 4
    G5_UNIT_TICKABLE_DESTRUCT = ::game::exe::fn::other::BSP_UnitTickableEntity_Destruct,    // thiscall(ent)
    G5_DEVENT_SET_LUA_CLASS = ::game::exe::fn::script::BSP_DeviceEntity_SetLuaClass,      // thiscall(dev)
    G5_LUA_READER_HAS_KEY = ::game::exe::fn::script::BSP_LuaReader_HasKey,        // thiscall(rdr, key{2}), ret 8 -> al
    G5_GUNSHOT_CMD_READ_CREATE = ::game::exe::fn::weapons::BSP_GunShotCommand_ReadAndCreate,   // thiscall(rdr) -> eax (fn 143, goi ban exe)
    G5_LUA_GET_STRING = ::game::exe::fn::lua::text,            // thiscall(obj) -> eax (char*)
    G5_LUA_REF_GET_BOOL_OR_DEFAULT = ::game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault,  // thiscall(ref, bool), ret 4 -> al
    G5_LUA_REF_GET_INT_OR_DEFAULT = ::game::exe::fn::luaReference::getIntegerOrDefault,   // thiscall(ref, int), ret 4 -> eax
    G5_LUA_GET_INTEGER = ::game::exe::fn::scriptArgs::toInteger,           // thiscall(obj) -> eax
    G5_LUA_IS_NUMBER = ::game::exe::fn::script::BSP_LuaObject_IsNumber,             // thiscall(obj) -> al
    G5_LUA_GET_BY_INDEX = ::game::exe::fn::lua::byIndex,          // thiscall(obj, out, idx), ret 8 -> eax
    G5_LUA_IS_INTEGER = ::game::exe::fn::mission::isWhole,            // thiscall(obj) -> al
    G5_LUA_IS_STRING = ::game::exe::fn::script::BSP_LuaObject_IsString,             // thiscall(obj) -> al
    G5_LUA_CONSTRUCT = ::game::exe::fn::luaObject::construct,             // thiscall(obj)
    G5_LUA_IS_NIL = ::game::exe::fn::planes::luaIsNil,                // thiscall(obj) -> al
    G5_LUA_ITER_FIRST = ::game::exe::fn::mission::firstPair,            // thiscall(tbl, key*, val*), ret 8
    G5_LUA_ITER_NEXT = ::game::exe::fn::mission::nextPair,             // thiscall(tbl, key*, val*), ret 8
    G5_LUA_IS_UNBOUND = ::game::exe::fn::mission::pairsOver,            // thiscall(tbl, key*), ret 4 -> al
    G5_EFFECT_HANDLE_ACQUIRE = ::game::exe::fn::units::effectByName,     // fastcall(ecx = out, edx = id), [esp] = 1, ret 4 -> eax = &handle
    G5_GUNCLASS_READ_EXPL_EFX = ::game::exe::fn::weapons::BSP_GunClass_ReadLuaExplosionEfx,    // thiscall(cls, lua), ret 4
    G5_GUNCLASS_READ_BULLET = ::game::exe::fn::weapons::BSP_GunClass_ReadBulletLuaFields,      // thiscall(rec, lua), ret 4 (fn 235, goi qua exe)
    G5_RESOURCE_LOAD_FACTORY = ::game::exe::fn::effect::load,     // thiscall(str) -> eax
    G5_NATIVE_STRING_ASSIGN = ::game::exe::fn::other::BSP_NativeString_Assign,      // thiscall(str, cstr), ret 4
    G5_CRT_STRICMP = ::game::exe::fn::other::stricmp,               // __stricmp (viet lai C++)
    G5_CRT_FTOL2 = ::game::exe::fn::other::LIBCRT_unmatched_00bf7420,                 // _ftol2 (viet lai C++)
    G5_CRT_SSE2_FLAG = ::game::exe::var::data::data_109EEA4,            // _ftol2: != 0 -> cvttsd2si, 0 -> x87 (int64 cat, lay 32 bit thap)
    G5_DAMAGEABLE_BIND_POINTS = ::game::exe::fn::models::BSP_DamageableClass_BindModelPoints_00879ad0,    // thiscall(cls)
    G5_STRING_ASSIGN_COUNTED = ::game::exe::fn::other::BSP_CharacterString_AssignCounted,     // thiscall(std::string, cstr, n), ret 8
    G5_RES_LOOKUP_POINT_GROUP = ::game::exe::fn::files::BSP_GameResource_LookupNamedPointGroup,    // thiscall(res, std::string*, idx), ret 8 -> eax
    G5_VEC12_PUSH_BACK = ::game::exe::fn::effect::appendMuzzle,           // thiscall(vec, p), ret 4
    G5_GUNCLASS_COPY_MUZZLES = ::game::exe::fn::weapons::BSP_GunClass_CopyMuzzleOffsets,     // cdecl(it* out, cont, first, cont, last, 0, dst)
    G5_DEVENT_INIT_HEALTH = ::game::exe::fn::device::setUp,        // thiscall(dev)
    G5_SHOT_DECISION_INSTALL_LOF = ::game::exe::fn::weapons::BSP_GunShotDecision_InstallLineOfFirePredicate, // thiscall(sd)
    G5_GUNCLASS_MUZZLE_COUNT = ::game::exe::fn::weapons::BSP_GunClass_MuzzleCount,     // thiscall(cls) -> eax
    G5_GUN_CREATE_AI_BOTS = ::game::exe::fn::gun::createBots,        // thiscall(gun)
    G5_PTRVEC_RESIZE_FILL = ::game::exe::fn::other::fn_72E370,        // thiscall(vec, n, val), ret 8
    G5_GUN_PLATFORM_MOUNT_FRAME = ::game::exe::fn::gun::mountFrame,  // thiscall(gun, out), ret 4 -> eax (fn 140, goi ban exe)
    G5_NODE_SET_PARENT = ::game::exe::fn::node::putBelow,           // thiscall(node, parent), ret 4
    G5_MODEL_FIND_NOTE_NODE = ::game::exe::fn::node::find,      // thiscall(model, name), ret 4 -> eax
    G5_VEC12_RESIZE = ::game::exe::fn::other::STL_CheckedVector12_Resize_004D1510,              // thiscall(vec, n, V3 theo gia tri), ret 10h
    G5_VEC20_RESIZE = ::game::exe::fn::weapons::fn_72E430,              // thiscall(vec, n, 5 dword theo gia tri), ret 18h
    G5_NODE_ALLOC_RAW = ::game::exe::fn::node::memory,            // fastcall(ecx = size) -> eax
    G5_CRT_MEMCPY = ::game::exe::fn::other::memcpy,                // _memcpy (viet lai C++)
    G5_NODE_CONSTRUCT = ::game::exe::fn::node::construct,            // thiscall(node, NativeString*), ret 4 -> eax
    G5_NODE_COLLECT_MATCHING = ::game::exe::fn::other::BSP_Node_CollectDescendantsMatching,     // thiscall(node, vector* out, NativeString*), ret 8
    G5_GUN_APPLY_DESC_NODE_FLAG = ::game::exe::fn::gun::applyNodeFlags,  // thiscall(gun)
    G5_MODEL_DIFFUSE_BY_EFFECT = ::game::exe::fn::models::BSP_Model_GetDiffuseColorByEffect_Provisional,   // fastcall(ecx = node, edx = NativeString*, color*), ret 4
    G5_GLOBAL_GAME = ::game::exe::var::theGame,
    G5_LUA_READER_VT = ::game::exe::vtable::LuaReader,             // vtable LuaReader luc huy
};

// ------------------------------------------------------------------ la nho dung chung
// _ftol2 (0xBF7420): ST0 -> eax. Co SSE2 ([109EEA4h] != 0): cvttsd2si (ngoai tam/NaN -> 80000000h).
// Khong: fistp qword + sua ve 0 = cat ve 0 thanh int64, tra 32 bit thap (NaN/qua lon -> int64 bat dinh -> eax 0).
template <class E> inline u32 crt_ftol2_bf7420(E& e, double v) {
    if (e.r32(G5_CRT_SSE2_FLAG) != 0) {
        if (!(v > -2147483649.0 && v < 2147483648.0)) return 0x80000000u;
        return (u32)(i32)v;
    }
    if (!(v > -9223372036854775808.0 && v < 9223372036854775808.0)) return 0u;
    return (u32)(uint64_t)(int64_t)v;
}
// cvttss2si: ngoai tam/NaN -> 80000000h.
inline i32 cvttss2si_w(float f) {
    if (!(f > -2147483649.0f && f < 2147483648.0f)) return (i32)0x80000000u;
    return (i32)f;
}
template <class E> inline u32 strlen_w(E& e, u32 s) { u32 n = 0; while (e.r8(s + n) != 0) ++n; return n; }
// _itoa(v, buf, 10) cho v >= 0 (cac noi goi o day chi dung so duong).
template <class E> inline void itoa10_w(E& e, u32 v, u32 buf) {
    char t[12]; int n = 0;
    do { t[n++] = (char)('0' + v % 10); v /= 10; } while (v != 0);
    for (int i = 0; i < n; ++i) e.w8(buf + (u32)i, (u8)t[n - 1 - i]);
    e.w8(buf + (u32)n, 0);
}
// Nha NativeString {len, data} ve pool (0x419CC0 + 0xBD1510) neu data != 0.
template <class E> inline void native_string_release(E& e, u32 str) {
    const u32 d = e.r32(str + 4);
    if (d == 0) return;
    const u32 pool = call_i(e, X_SIZED_POOL_SINGLETON, 0, {});
    call_v(e, X_SIZED_POOL_RETURN, pool, {d, e.r32(str) + 1, 1u});
}
// NativeString tam = chuoi hang cua exe (Resize + memcpy len+1). Noi dung hang chep san (= byte trong .rdata exe).
template <class E> inline void native_string_set_lit(E& e, u32 str, const char* lit) {
    u32 len = 0;
    while (lit[len] != 0) ++len;
    e.w32(str, 0);
    e.w32(str + 4, 0);
    call_v(e, X_NATIVE_STRING_RESIZE, str, {len, 1u});
    const u32 d = e.r32(str + 4);
    if (d != 0) {
        const u32 n = e.r32(str) + 1;
        for (u32 i = 0; i < n; ++i) e.w8(d + i, i <= len ? (u8)lit[i] : 0);   // _memcpy (0xBF7680)
    }
}
// NativeString tam = chuoi C trong bo nho game (Resize(strlen) + memcpy len+1).
template <class E> inline void native_string_set_mem(E& e, u32 str, u32 cstr) {
    e.w32(str, 0);
    e.w32(str + 4, 0);
    call_v(e, X_NATIVE_STRING_RESIZE, str, {strlen_w(e, cstr), 1u});
    const u32 d = e.r32(str + 4);
    if (d != 0) {
        const u32 n = e.r32(str) + 1;
        for (u32 i = 0; i < n; ++i) e.w8(d + i, e.r8(cstr + i));   // _memcpy (0xBF7680)
    }
}
// RefPtr: o = h (h != 0 -> Inc), cu != 0 -> Dec (0 -> vt[0]); bo qua neu cu == h.
template <class E> inline void refptr_assign(E& e, u32 slot, u32 h) {
    const u32 old = e.r32(slot);
    if (old == h) return;
    e.w32(slot, h);
    if (h != 0) call_i(e, e.r32(IAT_INTERLOCKED_INC), 0, {h + 4});
    if (old != 0 && call_i(e, e.r32(IAT_INTERLOCKED_DEC), 0, {old + 4}) == 0) call_v(e, vfn(e, old, 0), old, {});
}
template <class E> inline void refptr_dec(E& e, u32 p) {
    if (p != 0 && call_i(e, e.r32(IAT_INTERLOCKED_DEC), 0, {p + 4}) == 0) call_v(e, vfn(e, p, 0), p, {});
}

// ------------------------------------------------------------------ 0x72ADC0 BSP_Gun_DebugDumpFields (fn 228)
// thiscall(gun, w; ret 4): SaveArchive(dev, w); w->vt4/vt8/vtC (key{type, val}, val{type, val}). Bool (type 3) exe day
// dword co 3 byte rac -> C++ day byte (harness che & 0xFF).
template <class E> inline void gun_debug_dump_72adc0(E& e, u32 g, u32 w) {
    call_v(e, G5_DEVENT_SAVE_ARCHIVE, g, {w});
    call_v(e, vfn(e, w, 4), w, {0u, ::game::exe::var::text::gun_CFDF78});     // "_gun"
    call_v(e, vfn(e, w, 4), w, {0u, ::game::exe::var::text::fireModeAmmo});     // "fireModeAmmo"
    for (i32 i = 0; i < (i32)e.r32(g + 0x3AC); ++i) {
        const u32 wv = e.r16(e.r32(g + 0x3A8) + (u32)i * 0x14 + 4);
        call_v(e, vfn(e, w, 0xC), w, {1u, (u32)i, 1u, wv});
    }
    call_v(e, vfn(e, w, 8), w, {});
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::text::fireMode, 1u, e.r32(g + 0x3FC)});   // "fireMode"
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::text::destroyed, 3u, (u32)e.r8(g + 0x3B8)});   // "destroyed"
    call_v(e, vfn(e, w, 4), w, {0u, ::game::exe::var::text::barrelRecoilVec});     // "barrelRecoilVec"
    for (u32 i = 0;; ++i) {
        const u32 b = e.r32(g + 0x3D4);
        if (b == 0 || !(i < (u32)vec_count(b, e.r32(g + 0x3D8), 0x14))) break;
        call_v(e, vfn(e, w, 4), w, {1u, i});
        static constexpr u32 keys[3] = {::game::exe::var::text::dist, ::game::exe::var::text::speed, ::game::exe::var::text::DT};   // "dist", "speed", (0xCFDF48)
        for (u32 k = 0; k < 3; ++k) {
            const u32 bb = e.r32(g + 0x3D4);
            if (bb == 0 || !(i < (u32)vec_count(bb, e.r32(g + 0x3D8), 0x14))) call_v(e, X_CRT_INVALID_PARAM, 0, {});
            const u32 v = e.r32(e.r32(g + 0x3D4) + i * 0x14 + 4 + 4 * k);
            call_v(e, vfn(e, w, 0xC), w, {0u, keys[k], 2u, v});
        }
        call_v(e, vfn(e, w, 8), w, {});
    }
    call_v(e, vfn(e, w, 8), w, {});
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::text::throwA, 2u, e.r32(g + 0x400)});   // "throwA"
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::text::throwB, 2u, e.r32(g + 0x404)});   // "throwB"
    call_v(e, vfn(e, w, 4), w, {0u, ::game::exe::var::text::loadTime});     // "loadTime"
    for (i32 i = 0; i < (i32)e.r32(g + 0x448); ++i)
        call_v(e, vfn(e, w, 0xC), w, {1u, (u32)i, 2u, e.r32(e.r32(g + 0x414) + (u32)i * 4)});
    call_v(e, vfn(e, w, 8), w, {});
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::text::barrelDelayTime, 2u, e.r32(g + 0x450)});   // "barrelDelayTime"
    const u32 gp = e.r32(g + 0x41C);
    if (gp != 0) {
        call_v(e, vfn(e, w, 4), w, {0u, ::game::exe::var::text::genParam});  // "genParam"
        call_v(e, vfn(e, gp, 8), gp, {w});
        call_v(e, vfn(e, w, 8), w, {});
    }
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::text::delayGroupSize, 1u, e.r32(g + 0x43C)});   // "delayGroupSize"
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::text::delayGroupIndex, 1u, e.r32(g + 0x440)});   // "delayGroupIndex"
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::text::delayGroupCnt, 1u, e.r32(g + 0x444)});   // "delayGroupCnt"
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::text::contFiring, 3u, (u32)e.r8(g + 0x454)});   // "contFiring"
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::text::nextFireBarrel, 1u, e.r32(g + 0x44C)});   // "nextFireBarrel"
    call_v(e, vfn(e, w, 0xC), w, {0u, ::game::exe::var::text::barrelNum, 1u, e.r32(g + 0x448)});   // "barrelNum"
    call_v(e, vfn(e, w, 8), w, {});
}

// ------------------------------------------------------------------ 0x72D950 BSP_Gun_Destruct (fn 230)
// thiscall(gun): dat 6 vtable; dung effect [47Ch]; xoa nguoc vector hieu ung nong [3E0h] (vt[4](1) + nha RefPtr
// [elem+0Ch]); xoa [41Ch], free [414h]/[418h], nha [47Ch]; huy ObserverLink/ShotDecision/vector; UnitTickable dtor.
template <class E> inline u32 gun_destruct_back_ptr(E& e, u32 v) {
    if (e.r32(v + 4) > e.r32(v + 8)) call_v(e, X_CRT_INVALID_PARAM, 0, {});
    const u32 en = e.r32(v + 8);
    const u32 p = en - 4;
    if (p > e.r32(v + 8) || p < e.r32(v + 4)) call_v(e, X_CRT_INVALID_PARAM, 0, {});
    if (!(p < e.r32(v + 8))) call_v(e, X_CRT_INVALID_PARAM, 0, {});
    return p;
}
template <class E> inline void gun_destruct_72d950(E& e, u32 g) {
    e.w32(g, ::game::exe::vtable::Gun);
    e.w32(g + 0x10, ::game::exe::vtable::Gun_at10);
    e.w32(g + 0x24, ::game::exe::vtable::Gun_at24);
    e.w32(g + 0x170, ::game::exe::vtable::Gun_at170);
    e.w32(g + 0x1E4, ::game::exe::vtable::Gun_at1E4);
    e.w32(g + 0x310, ::game::exe::vtable::Gun_at310);
    const u32 fx = e.r32(g + 0x47C);
    if (fx != 0) {
        call_v(e, X_POINTFX_STOP_CHILDREN, fx, {});
        e.w8(fx + 9, 1);
    }
    const u32 v = g + 0x3E0;
    for (;;) {
        const u32 b = e.r32(v + 4);
        if (b == 0 || ((i32)(e.r32(v + 8) - b) >> 2) == 0) break;
        const u32 p1 = gun_destruct_back_ptr(e, v);
        if (e.r32(p1) != 0) {
            const u32 p2 = gun_destruct_back_ptr(e, v);
            const u32 ref = e.r32(e.r32(p2) + 0xC);
            const u32 p3 = gun_destruct_back_ptr(e, v);
            const u32 o = e.r32(p3);
            if (o != 0) {
                call_v(e, vfn(e, o, 4), o, {1u});
                e.w32(p3, 0);
            }
            if (call_i(e, e.r32(IAT_INTERLOCKED_DEC), 0, {ref + 4}) == 0) call_v(e, vfn(e, ref, 0), ref, {});
        }
        const u32 b2 = e.r32(v + 4);
        if (b2 != 0 && ((i32)(e.r32(v + 8) - b2) >> 2) != 0) e.w32(v + 8, e.r32(v + 8) - 4);
    }
    const u32 gp = e.r32(g + 0x41C);
    if (gp != 0) {
        call_v(e, vfn(e, gp, 0), gp, {1u});
        e.w32(g + 0x41C, 0);
    }
    for (u32 off : {0x414u, 0x418u}) {
        const u32 p = e.r32(g + off);
        if (p != 0) {
            call_v(e, X_CRT_FREE_BF6989, 0, {p});
            e.w32(g + off, 0);
        }
    }
    const u32 fx2 = e.r32(g + 0x47C);
    if (fx2 != 0) {
        refptr_dec(e, fx2);
        e.w32(g + 0x47C, 0);
    }
    call_v(e, G5_OBSERVER_LINK_DESTROY, g + 0x458, {});
    call_v(e, G5_SHOT_DECISION_DESTRUCT, g + 0x424, {});
    if (e.r32(v + 4) != 0) call_v(e, X_CRT_FREE, 0, {e.r32(v + 4)});
    e.w32(v + 4, 0); e.w32(v + 8, 0); e.w32(v + 0xC, 0);
    if (e.r32(g + 0x3D4) != 0) call_v(e, X_CRT_FREE, 0, {e.r32(g + 0x3D4)});
    e.w32(g + 0x3D4, 0); e.w32(g + 0x3D8, 0); e.w32(g + 0x3DC, 0);
    call_v(e, G5_NATIVE_VEC14_RESIZE, g + 0x3A8, {0u});
    call_v(e, X_CRT_FREE_BF6989, 0, {e.r32(g + 0x3A8)});
    call_v(e, G5_UNIT_TICKABLE_DESTRUCT, g, {});
}

// ------------------------------------------------------------------ 0x72F060 BSP_Gun_LoadSavedState (fn 231)
// thiscall(gun): SetLuaClass; [C0h] && [[C0h]+4] == 3 -> doc lai cac truong cua Gun_DebugDumpFields tu LuaReader
// (rdr->vt[10h] cho fireModeAmmo/fireMode, ReadField 0xBD6830 cho phan con lai; loadTime doc roi ghi 0.0);
// genParam: HasKey -> EnterKey -> GunShotCommand_ReadAndCreate -> thay [41Ch]. Huy reader inline. Cuoi: [54h] = [[3F0h]+54h].
template <class E> inline void gun_load_saved_state_72f060(E& e, u32 g) {
    call_v(e, G5_DEVENT_SET_LUA_CLASS, g, {});
    const u32 s = e.r32(g + 0xC0);
    if (s != 0 && e.r32(s + 4) == 3) {
        const u32 mk = e.local_mark();
        const u32 rdr = e.local(0x20);
        const u32 lv = e.local(16);
        lua_reader_open(e, g, rdr);
        call_v(e, X_LUA_READER_ENTER_KEY, rdr, {0u, ::game::exe::var::text::gun_CFDF78});   // "_gun"
        call_v(e, X_LUA_READER_ENTER_KEY, rdr, {0u, ::game::exe::var::text::fireModeAmmo});   // "fireModeAmmo"
        for (i32 i = 0; i < (i32)e.r32(g + 0x3AC); ++i) {
            const u32 rec = e.r32(g + 0x3A8) + (u32)i * 0x14;
            call_v(e, vfn(e, rdr, 0x10), rdr, {1u, (u32)i, 1u, lv});
            e.w16(rec + 4, e.r16(lv));
        }
        call_v(e, X_LUA_READER_LEAVE_KEY, rdr, {});
        call_v(e, vfn(e, rdr, 0x10), rdr, {0u, ::game::exe::var::text::fireMode, 1u, lv});  // "fireMode"
        call_v(e, X_GUN_SELECT_FIRE_MODE, g, {e.r32(lv), 1u});
        call_v(e, X_LUA_READER_READ_FIELD, rdr, {0u, ::game::exe::var::text::destroyed, 3u, g + 0x3B8});   // "destroyed"
        call_v(e, X_LUA_READER_ENTER_KEY, rdr, {0u, ::game::exe::var::text::barrelRecoilVec});   // "barrelRecoilVec"
        for (u32 i = 0;; ++i) {
            const u32 b = e.r32(g + 0x3D4);
            if (b == 0 || !(i < (u32)vec_count(b, e.r32(g + 0x3D8), 0x14))) break;
            call_v(e, X_LUA_READER_ENTER_KEY, rdr, {1u, i});
            static constexpr u32 keys[3] = {::game::exe::var::text::dist, ::game::exe::var::text::speed, ::game::exe::var::text::DT};   // "dist", "speed", (0xCFDF48)
            for (u32 k = 0; k < 3; ++k) {
                const u32 bb = e.r32(g + 0x3D4);
                if (bb == 0 || !(i < (u32)vec_count(bb, e.r32(g + 0x3D8), 0x14)))
                    call_v(e, X_CRT_INVALID_PARAM, 0, {});
                call_v(e, X_LUA_READER_READ_FIELD, rdr, {0u, keys[k], 2u, e.r32(g + 0x3D4) + i * 0x14 + 4 + 4 * k});
            }
            call_v(e, X_LUA_READER_LEAVE_KEY, rdr, {});
        }
        call_v(e, X_LUA_READER_LEAVE_KEY, rdr, {});
        call_v(e, X_LUA_READER_READ_FIELD, rdr, {0u, ::game::exe::var::text::throwA, 2u, g + 0x400});   // "throwA"
        call_v(e, X_LUA_READER_READ_FIELD, rdr, {0u, ::game::exe::var::text::throwB, 2u, g + 0x404});   // "throwB"
        call_v(e, X_LUA_READER_ENTER_KEY, rdr, {0u, ::game::exe::var::text::loadTime});   // "loadTime"
        for (i32 i = 0; i < (i32)e.r32(g + 0x448); ++i) {
            call_v(e, X_LUA_READER_READ_FIELD, rdr, {1u, (u32)i, 2u, e.r32(g + 0x414) + (u32)i * 4});
            e.wf(e.r32(g + 0x414) + (u32)i * 4, 0.0f);
        }
        call_v(e, X_LUA_READER_LEAVE_KEY, rdr, {});
        call_v(e, X_LUA_READER_READ_FIELD, rdr, {0u, ::game::exe::var::text::barrelDelayTime, 2u, g + 0x450});   // "barrelDelayTime"
        if ((call_i(e, G5_LUA_READER_HAS_KEY, rdr, {0u, ::game::exe::var::text::genParam}) & 0xFF) != 0) {   // "genParam"
            call_v(e, X_LUA_READER_ENTER_KEY, rdr, {0u, ::game::exe::var::text::genParam});
            const u32 c = call_i(e, G5_GUNSHOT_CMD_READ_CREATE, rdr, {});
            call_v(e, X_LUA_READER_LEAVE_KEY, rdr, {});
            if (c != 0) {
                const u32 o = e.r32(g + 0x41C);
                if (o != 0) {
                    call_v(e, vfn(e, o, 0), o, {1u});
                    e.w32(g + 0x41C, 0);
                }
                e.w32(g + 0x41C, c);
            }
        }
        call_v(e, X_LUA_READER_READ_FIELD, rdr, {0u, ::game::exe::var::text::delayGroupSize, 1u, g + 0x43C});   // "delayGroupSize"
        call_v(e, X_LUA_READER_READ_FIELD, rdr, {0u, ::game::exe::var::text::delayGroupIndex, 1u, g + 0x440});   // "delayGroupIndex"
        call_v(e, X_LUA_READER_READ_FIELD, rdr, {0u, ::game::exe::var::text::delayGroupCnt, 1u, g + 0x444});   // "delayGroupCnt"
        call_v(e, X_LUA_READER_READ_FIELD, rdr, {0u, ::game::exe::var::text::contFiring, 3u, g + 0x454});   // "contFiring"
        call_v(e, X_LUA_READER_READ_FIELD, rdr, {0u, ::game::exe::var::text::nextFireBarrel, 1u, g + 0x44C});   // "nextFireBarrel"
        call_v(e, X_LUA_READER_READ_FIELD, rdr, {0u, ::game::exe::var::text::barrelNum, 1u, g + 0x448});   // "barrelNum"
        call_v(e, X_LUA_READER_LEAVE_KEY, rdr, {});
        // ~LuaReader (inline): vtable, huy cac LuaObject 14h byte [8]..[0Ch], free.
        e.w32(rdr, G5_LUA_READER_VT);
        const u32 b = e.r32(rdr + 8);
        if (b != 0) {
            const u32 en = e.r32(rdr + 0xC);
            for (u32 p = b; p != en; p += 0x14) call_v(e, X_LUA_OBJECT_DESTRUCT, p, {});
            call_v(e, X_CRT_FREE, 0, {e.r32(rdr + 8)});
        }
        e.local_release(mk);
    }
    e.w32(g + 0x54, e.r32(e.r32(g + 0x3F0) + 0x54));
}

// ------------------------------------------------------------------ 0x72C170 BSP_Gun_ComputeAimForTarget (fn 232)
// fastcall(ecx = unit, edx = lop thiet bi, ent, V3* a, V3* b, float speed, a5; ret 14h).
// bc = [[ResolveAndActivate(edx, dl=0)+74h]+34h] (lop dan); 0 -> thoat. p0 = a*M(ent), p1 = b*M(ent).
// dt = 1/(bc[5Ch]*30); v = speed*normalize(p1-p0). p0.y > p1.y: mo phong roi tung buoc dt (g 9.81) toi khi y <= p1.y,
// noi suy phan le; t = (buoc - phan le)/30. Bu dich chuyen theo ent->vt[34h] hai lan, huong ban = normalize(dich - p0').
// proj = bc->vt[20h](0, [unit+54h], &p0', &dir, a5, 0, 0); != 0 -> van toc, BindOwner, ID, vt[34h](1,0).
enum : u32 { G5_PROJ_BIND_OWNER = ::game::exe::fn::shot::setOwner };
template <class R, class E>
inline void gun_compute_aim_t(E& e, u32 unit, u32 dcls, u32 ent, u32 pa, u32 pb, float spd, u32 a5) {
    const u32 dc = call_fc(e, X_DEVICE_CLASS_RESOLVE_ACTIVATE, dcls, dcls & 0xFFFFFF00u, {});
    const u32 bc = e.r32(e.r32(dc + 0x74) + 0x34);
    if (bc == 0) return;
    pose_refresh(e, ent);
    const V3 p0 = transform_point_4142e0(e, v3_load(e, pa), ent + 0xCC);
    pose_refresh(e, ent);
    const V3 p1 = transform_point_4142e0(e, v3_load(e, pb), ent + 0xCC);
    const float dt = (float)((R)1 / ((R)e.rf(bc + 0x5C) * (R)30.0));
    const V3 D{p1.x - p0.x, p1.y - p0.y, p1.z - p0.z};
    const V3 n = normalize_419510(D);
    const float vx = spd * n.x, vz = n.z * spd;
    float vy = n.y * spd;
    float cnt = 0.0f;
    float a3 = (float)((R)p0.y + (R)0.009999999776482582);
    float l48 = p0.x, l44 = p0.y, l40 = p0.z;
    if (p0.y > p1.y) {
        const float sx = vx * dt, sz = dt * vz;
        const R gdt = (R)dt * (R)9.8100004196167;
        const R g2 = (R)dt * gdt * (R)0.5;
        R y = (R)l44;
        for (;;) {
            a3 = l44;
            const float sy = (float)((R)vy * (R)dt);
            l48 = sx + l48;
            l44 = (float)(y + (R)sy);
            l40 = sz + l40;
            l44 = (float)((R)l44 - g2);
            vy = (float)((R)vy - gdt);
            cnt = (float)((R)cnt + (R)1.0);
            y = (R)l44;
            if (!(y > (R)p1.y)) break;
        }
    }
    const R num = (R)l44 - (R)p1.y;
    const R den = (R)l44 - (R)a3;
    const float frac = (float)(num / den);
    const float csx = vx * dt, csz = vz * dt;
    l48 = l48 - csx * frac;
    l40 = l40 - csz * frac;
    float t = cnt - frac;
    t = (float)((R)t * (R)0.03333333507180214);
    const u32 mk = e.local_mark();
    const u32 lc = e.local(16), lp0 = e.local(16), ldir = e.local(16), l48a = e.local(16), ones = e.local(16);
    e.wf(lc, csx); e.wf(lc + 4, D.y); e.wf(lc + 8, csz);
    const u32 u = call_i(e, vfn(e, ent, 0x34), ent, {lc});
    const V3 uv{e.rf(u) * t, e.rf(u + 4) * t, t * e.rf(u + 8)};
    const V3 q0{uv.x + p0.x, uv.y + p0.y, uv.z + p0.z};
    v3_store(e, lp0, q0);
    const V3 c{p1.x - l48, p1.y - p1.y, p1.z - l40};
    e.wf(l48a, l48); e.wf(l48a + 4, l44); e.wf(l48a + 8, l40);
    const u32 w = call_i(e, vfn(e, ent, 0x34), ent, {l48a});
    const V3 wv{t * e.rf(w), e.rf(w + 4) * t, t * e.rf(w + 8)};
    const V3 m{wv.x + c.x, wv.y + c.y, wv.z + c.z};
    v3_store(e, l48a, m);
    const V3 tg{m.x + p1.x, m.y + p1.y, m.z + p1.z};
    const V3 d{tg.x - q0.x, tg.y - q0.y, tg.z - q0.z};
    const float yy = d.y * d.y, xx = d.x * d.x, zz = d.z * d.z;
    const float sum = (float)((R)yy + (R)xx + (R)zz);
    const float len = crt_sqrt(sum);
    const float inv = (len > 0.0f) ? (float)((R)1 / (R)len) : 0.0f;
    const V3 dir{d.x * inv, d.y * inv, inv * d.z};
    v3_store(e, ldir, dir);
    const u32 proj = call_i(e, vfn(e, bc, 0x20), bc, {0u, e.r32(unit + 0x54), lp0, ldir, a5, 0u, 0u});
    if (proj != 0) {
        e.wf(proj + 8, dir.x * spd);
        e.wf(proj + 0xC, dir.y * spd);
        e.wf(proj + 0x10, spd * dir.z);
        u32 owner = 0, src = unit;
        if ((call_i(e, vfn(e, unit, 0x5C), unit, {0xFu}) & 0xFF) != 0) {
            owner = unit;
            if (e.rf(unit + 0x914) > 0.0f) src = e.r32(e.r32(unit + 0x9D4) + 0x3D0);
        }
        call_v(e, G5_PROJ_BIND_OWNER, proj, {owner});
        e.w32(proj + 0x14, call_i(e, vfn(e, src + 0x170, 0), src + 0x170, {}));
        e.w32(proj + 0x18, e.r32(src + 0x54));
        e.w32(proj + 0x1C, e.r32(src + 0x180));
        v3_store(e, lc, V3{0.0f, 0.0f, 0.0f});
        v3_store(e, ones, V3{1.0f, 1.0f, 1.0f});
        call_v(e, vfn(e, proj, 0x34), proj, {ones, lc});
    }
    e.local_release(mk);
}
template <class E>
inline void gun_compute_aim_72c170(E& e, u32 unit, u32 dcls, u32 ent, u32 pa, u32 pb, float spd, u32 a5) {
    if (pc_mode() == PC53) gun_compute_aim_t<double>(e, unit, dcls, ent, pa, pb, spd, a5);
    else gun_compute_aim_t<float>(e, unit, dcls, ent, pa, pb, spd, a5);
}

// ------------------------------------------------------------------ Lua: lay truong theo ten (GetByName -> f -> Destruct)
template <class E, class Fn> inline void lua_with_named(E& e, u32 lua, u32 name, Fn f) {
    const u32 mk = e.local_mark();
    const u32 tmp = e.local(0x20);
    const u32 r = call_i(e, X_LUA_OBJECT_GET_BY_NAME, lua, {tmp, name});
    f(r, tmp);
    call_v(e, X_LUA_OBJECT_DESTRUCT, tmp, {});
    e.local_release(mk);
}

// ------------------------------------------------------------------ 0x7313E0 BSP_GunClass_ReadBulletLuaFields (fn 235)
// thiscall(rec, lua; ret 4): ban ghi dan 48h byte: Wind (nil -> 0.1) [8], Throw [4], Ammo [20h], TracerRatio [24h]
// (GetInteger roi ghi lai bang _ftol2(GetNumber)), ReloadTime (so -> [28h] = [2Ch]; bang -> [1], [2]),
// BarrelDelayTime [30h], FireEfx [0Ch] / ContFireEfx [10h] (IsInteger), FireRumble [14h] / ContFireRumble [18h] (!IsNil)
// qua EffectHandle_Acquire (RefPtr), PlayerCameraShake [1Ch], Bullet [34h] = BulletClass_GetOrCreate(GetInteger).
template <class R, class E> inline void gunclass_read_bullet_t(E& e, u32 rec, u32 lua) {
    const u32 mk = e.local_mark();
    const u32 l20 = e.local(0x20), l34 = e.local(0x20), l48 = e.local(0x20), a1 = e.local(16);
    call_v(e, X_LUA_OBJECT_GET_BY_NAME, lua, {l20, ::game::exe::var::text::Wind});   // "Wind"
    float wind;
    if ((call_i(e, G5_LUA_IS_NIL, l20, {}) & 0xFF) != 0) wind = 0.100000001f;
    else wind = call_f(e, X_LUA_OBJECT_GET_NUMBER, l20, {});
    {
        e.wf(rec + 8, wind);
        const u32 r = call_i(e, X_LUA_OBJECT_GET_BY_NAME, lua, {l34, ::game::exe::var::text::Throw});   // "Throw"
        e.wf(rec + 4, call_f(e, X_LUA_OBJECT_GET_NUMBER, r, {}));
        call_v(e, X_LUA_OBJECT_DESTRUCT, l34, {});
    }
    {
        const u32 r = call_i(e, X_LUA_OBJECT_GET_BY_NAME, lua, {l34, ::game::exe::var::text::Ammo});   // "Ammo"
        e.w32(rec + 0x20, call_i(e, G5_LUA_GET_INTEGER, r, {}));
        call_v(e, X_LUA_OBJECT_DESTRUCT, l34, {});
    }
    {
        const u32 r = call_i(e, X_LUA_OBJECT_GET_BY_NAME, lua, {l34, ::game::exe::var::text::TracerRatio});   // "TracerRatio"
        e.w32(rec + 0x24, call_i(e, G5_LUA_GET_INTEGER, r, {}));
        call_v(e, X_LUA_OBJECT_DESTRUCT, l34, {});
    }
    {
        const u32 r = call_i(e, X_LUA_OBJECT_GET_BY_NAME, lua, {l34, ::game::exe::var::text::TracerRatio});
        const double v = call_d(e, X_LUA_OBJECT_GET_NUMBER, r, {});
        e.w32(rec + 0x24, crt_ftol2_bf7420(e, v));
        call_v(e, X_LUA_OBJECT_DESTRUCT, l34, {});
    }
    call_v(e, X_LUA_OBJECT_GET_BY_NAME, lua, {l48, ::game::exe::var::text::ReloadTime});   // "ReloadTime"
    if ((call_i(e, G5_LUA_IS_NUMBER, l48, {}) & 0xFF) != 0) {
        const float v = call_f(e, X_LUA_OBJECT_GET_NUMBER, l48, {});
        e.wf(rec + 0x2C, v);
        e.wf(rec + 0x28, v);
    } else {
        u32 r = call_i(e, G5_LUA_GET_BY_INDEX, l48, {l34, 1u});
        e.wf(rec + 0x28, call_f(e, X_LUA_OBJECT_GET_NUMBER, r, {}));
        call_v(e, X_LUA_OBJECT_DESTRUCT, l34, {});
        r = call_i(e, G5_LUA_GET_BY_INDEX, l48, {l34, 2u});
        e.wf(rec + 0x2C, call_f(e, X_LUA_OBJECT_GET_NUMBER, r, {}));
        call_v(e, X_LUA_OBJECT_DESTRUCT, l34, {});
    }
    {
        const u32 r = call_i(e, X_LUA_OBJECT_GET_BY_NAME, lua, {l34, ::game::exe::var::text::BarrelDelayTime});   // "BarrelDelayTime"
        e.wf(rec + 0x30, call_f(e, X_LUA_OBJECT_GET_NUMBER, r, {}));
        call_v(e, X_LUA_OBJECT_DESTRUCT, l34, {});
    }
    // 4 effect: (o, ten, kiem tra: true = IsInteger, false = !IsNil)
    struct Fx { u32 off, name; bool is_int; };
    static constexpr Fx fxs[4] = {{0xC, ::game::exe::var::text::FireEfx, true}, {0x10, ::game::exe::var::text::ContFireEfx, true},
                              {0x14, ::game::exe::var::text::FireRumble, false}, {0x18, ::game::exe::var::text::ContFireRumble, false}};
    for (const Fx& f : fxs) {
        const u32 old = e.r32(rec + f.off);
        if (old != 0) {
            refptr_dec(e, old);
            e.w32(rec + f.off, 0);
        }
        e.w32(rec + f.off, 0);
        call_v(e, X_LUA_OBJECT_GET_BY_NAME, lua, {l34, f.name});
        const bool ok = f.is_int ? (call_i(e, G5_LUA_IS_INTEGER, l34, {}) & 0xFF) != 0
                                 : (call_i(e, G5_LUA_IS_NIL, l34, {}) & 0xFF) == 0;
        if (ok) {
            const u32 id = call_i(e, G5_LUA_GET_INTEGER, l34, {});
            const u32 hp = call_fc(e, G5_EFFECT_HANDLE_ACQUIRE, a1, id, {1u});
            refptr_assign(e, rec + f.off, e.r32(hp));
            refptr_dec(e, e.r32(a1));
        }
        call_v(e, X_LUA_OBJECT_DESTRUCT, l34, {});
    }
    {
        const u32 r = call_i(e, X_LUA_OBJECT_GET_BY_NAME, lua, {l34, ::game::exe::var::text::PlayerCameraShake});   // "PlayerCameraShake"
        e.wf(rec + 0x1C, call_f(e, X_LUA_REF_GET_FLOAT_OR_DEFAULT, r, {bitsf(0.0f)}));
        call_v(e, X_LUA_OBJECT_DESTRUCT, l34, {});
    }
    {
        const u32 r = call_i(e, X_LUA_OBJECT_GET_BY_NAME, lua, {l34, ::game::exe::var::text::Bullet});   // "Bullet"
        const u32 id = call_i(e, G5_LUA_GET_INTEGER, r, {});
        const u32 hp = call_fc(e, X_BULLETCLASS_GET_OR_CREATE, a1, id, {});
        refptr_assign(e, rec + 0x34, e.r32(hp));
        const u32 t = e.r32(a1);
        if (t != 0) {
            refptr_dec(e, t);
            e.w32(a1, 0);
        }
        call_v(e, X_LUA_OBJECT_DESTRUCT, l34, {});
    }
    call_v(e, X_LUA_OBJECT_DESTRUCT, l48, {});
    call_v(e, X_LUA_OBJECT_DESTRUCT, l20, {});
    e.local_release(mk);
}
template <class E> inline void gunclass_read_bullet_7313e0(E& e, u32 rec, u32 lua) {
    if (pc_mode() == PC53) gunclass_read_bullet_t<double>(e, rec, lua);
    else gunclass_read_bullet_t<float>(e, rec, lua);
}

// ------------------------------------------------------------------ 0x7327B0 BSP_GunClass_ReadLuaFields (fn 233)
// thiscall(cls, lua; ret 4): ReadLuaExplosionEfx; Function (chuoi) -> [80h] = 0..11 (PLANEGUN qua __stricmp, con lai
// NativeString_EqualsCStringInsensitive); Reflection/ShadowCast/AimFeedback/AddsSpeed (bool), Horz/Vert/SlowRot,
// MultiBulletConeAngle (float), OneTimeBulletAmount (int), LoadedBulletMesh (chuoi -> tai resource), Bullet (bang ->
// moi phan tu: Resize mang ban ghi [74h] + ReadBulletLuaFields), BarrelRecoil (4 so, nil -> [B0h] = 0),
// OverHeat (nil -> [D4h] = [D8h] = 0; khac 1/HeatUpTime, 1/CoolDownTime).
template <class R, class E> inline void gunclass_read_lua_t(E& e, u32 cls, u32 lua) {
    call_v(e, G5_GUNCLASS_READ_EXPL_EFX, cls, {lua});
    const u32 mk = e.local_mark();
    const u32 s80 = e.local(16), s78 = e.local(16);
    const u32 l20 = e.local(0x20), l48 = e.local(0x20), l34 = e.local(0x20), l70 = e.local(0x20), l5c = e.local(0x20);
    {
        const u32 r = call_i(e, X_LUA_OBJECT_GET_BY_NAME, lua, {l20, ::game::exe::var::text::Function_CFE954});   // "Function"
        const u32 cs = call_i(e, G5_LUA_GET_STRING, r, {});
        call_v(e, G5_NATIVE_STRING_ASSIGN, s80, {cs});
        call_v(e, X_LUA_OBJECT_DESTRUCT, l20, {});
    }
    const u32 data = e.r32(s80 + 4);
    if (data != 0 && stricmp_eq(e, data, "PLANEGUN")) {   // 0xCFE948, __stricmp
        e.w32(cls + 0x80, 0);
    } else {
        static constexpr u32 names[11] = {::game::exe::var::text::AAMACHINEGUN, ::game::exe::var::text::LIGHTARTILLERY, ::game::exe::var::text::MEDIUMARTILLERY, ::game::exe::var::text::HEAVYARTILLERY, ::game::exe::var::text::FLAK, ::game::exe::var::text::LIGHTARTILLERYFLAK,
                                      ::game::exe::var::text::TORPEDO, ::game::exe::var::text::DEPTHCHARGE, ::game::exe::var::text::DEPTHCHARGELAUNCHER, ::game::exe::var::text::BOMBPLATFORM, ::game::exe::var::text::CATAPULT};
        for (u32 i = 0; i < 11; ++i)
            if ((call_i(e, X_NATIVE_STRING_EQ_CI, s80, {names[i]}) & 0xFF) != 0) {
                e.w32(cls + 0x80, i + 1);
                break;
            }
    }
    auto rd_bool = [&](u32 name, u32 def, u32 off) {
        const u32 r = call_i(e, X_LUA_OBJECT_GET_BY_NAME, lua, {l48, name});
        e.w8(cls + off, (u8)call_i(e, G5_LUA_REF_GET_BOOL_OR_DEFAULT, r, {def}));
        call_v(e, X_LUA_OBJECT_DESTRUCT, l48, {});
    };
    auto rd_float = [&](u32 name, u32 off) {
        const u32 r = call_i(e, X_LUA_OBJECT_GET_BY_NAME, lua, {l48, name});
        e.wf(cls + off, call_f(e, X_LUA_REF_GET_FLOAT_OR_DEFAULT, r, {bitsf(0.0f)}));
        call_v(e, X_LUA_OBJECT_DESTRUCT, l48, {});
    };
    rd_bool(::game::exe::var::text::ReflectionEnable, 0, 0x85);      // "ReflectionEnable"
    rd_bool(::game::exe::var::text::ShadowCastEnable, 1, 0x84);      // "ShadowCastEnable"
    rd_float(::game::exe::var::text::HorzRotSpeed, 0x88);        // "HorzRotSpeed"
    rd_float(::game::exe::var::text::VertRotSpeed, 0x8C);        // "VertRotSpeed"
    rd_float(::game::exe::var::text::SlowRotLimit, 0x90);        // "SlowRotLimit"
    {
        const u32 r = call_i(e, X_LUA_OBJECT_GET_BY_NAME, lua, {l48, ::game::exe::var::text::OneTimeBulletAmount});   // "OneTimeBulletAmount"
        e.w32(cls + 0xCC, call_i(e, G5_LUA_REF_GET_INT_OR_DEFAULT, r, {1u}));
        call_v(e, X_LUA_OBJECT_DESTRUCT, l48, {});
    }
    rd_float(::game::exe::var::text::MultiBulletConeAngle, 0xD0);        // "MultiBulletConeAngle"
    call_v(e, X_LUA_OBJECT_GET_BY_NAME, lua, {l34, ::game::exe::var::text::LoadedBulletMesh});   // "LoadedBulletMesh"
    if ((call_i(e, G5_LUA_IS_STRING, l34, {}) & 0xFF) != 0) {
        const u32 cs = call_i(e, G5_LUA_GET_STRING, l34, {});
        call_v(e, G5_NATIVE_STRING_ASSIGN, s78, {cs});
        e.w32(cls + 0xC8, call_i(e, G5_RESOURCE_LOAD_FACTORY, s78, {}));
        native_string_release(e, s78);
    } else {
        e.w32(cls + 0xC8, 0);
    }
    rd_bool(::game::exe::var::text::AimFeedback, 0, 0x94);      // "AimFeedback"
    rd_bool(::game::exe::var::text::AddsSpeed, 0, 0x95);      // "AddsSpeed"
    call_v(e, X_LUA_OBJECT_GET_BY_NAME, lua, {l70, ::game::exe::var::text::Bullet});   // "Bullet"
    call_v(e, G5_LUA_CONSTRUCT, l5c, {});
    call_v(e, G5_LUA_CONSTRUCT, l48, {});
    if ((call_i(e, G5_LUA_IS_NIL, l70, {}) & 0xFF) == 0) {
        call_v(e, G5_LUA_ITER_FIRST, l70, {l5c, l48});
        while ((call_i(e, G5_LUA_IS_UNBOUND, l70, {l5c}) & 0xFF) == 0) {
            const u32 k = e.r32(cls + 0x78);
            call_v(e, X_GUN_RECORD_ARRAY_RESIZE, cls + 0x74, {k + 1});
            call_v(e, G5_GUNCLASS_READ_BULLET, e.r32(cls + 0x74) + k * 0x48, {l48});
            call_v(e, G5_LUA_ITER_NEXT, l70, {l5c, l48});
        }
    }
    call_v(e, X_LUA_OBJECT_DESTRUCT, l48, {});
    call_v(e, X_LUA_OBJECT_DESTRUCT, l5c, {});
    call_v(e, X_LUA_OBJECT_DESTRUCT, l70, {});
    call_v(e, X_LUA_OBJECT_GET_BY_NAME, lua, {l70, ::game::exe::var::text::BarrelRecoil});   // "BarrelRecoil"
    if ((call_i(e, G5_LUA_IS_NIL, l70, {}) & 0xFF) == 0) {
        static constexpr u32 bn[4] = {::game::exe::var::text::BackSpeedStart, ::game::exe::var::text::BackSpeedFact, ::game::exe::var::text::DistMax, ::game::exe::var::text::FrontSpeedStart};   // BackSpeedStart/Fact, DistMax, FrontSpeedStart
        for (u32 i = 0; i < 4; ++i) {
            const u32 r = call_i(e, X_LUA_OBJECT_GET_BY_NAME, l70, {l48, bn[i]});
            e.wf(cls + 0xA8 + 4 * i, call_f(e, X_LUA_OBJECT_GET_NUMBER, r, {}));
            call_v(e, X_LUA_OBJECT_DESTRUCT, l48, {});
        }
    } else {
        e.wf(cls + 0xB0, 0.0f);
    }
    call_v(e, X_LUA_OBJECT_DESTRUCT, l70, {});
    call_v(e, X_LUA_OBJECT_GET_BY_NAME, lua, {l48, ::game::exe::var::text::OverHeat});   // "OverHeat"
    if ((call_i(e, G5_LUA_IS_NIL, l48, {}) & 0xFF) != 0) {
        e.wf(cls + 0xD4, 0.0f);
        e.wf(cls + 0xD8, 0.0f);
    } else {
        const u32 r1 = call_i(e, X_LUA_OBJECT_GET_BY_NAME, l48, {l5c, ::game::exe::var::text::HeatUpTime});   // "HeatUpTime"
        const R h = (R)call_d(e, X_LUA_OBJECT_GET_NUMBER, r1, {});
        e.wf(cls + 0xD4, (float)((R)1 / h));
        call_v(e, X_LUA_OBJECT_DESTRUCT, l5c, {});
        const u32 r2 = call_i(e, X_LUA_OBJECT_GET_BY_NAME, l48, {l5c, ::game::exe::var::text::CoolDownTime});   // "CoolDownTime"
        const R c = (R)call_d(e, X_LUA_OBJECT_GET_NUMBER, r2, {});
        e.wf(cls + 0xD8, (float)((R)1 / c));
        call_v(e, X_LUA_OBJECT_DESTRUCT, l5c, {});
    }
    call_v(e, X_LUA_OBJECT_DESTRUCT, l48, {});
    call_v(e, X_LUA_OBJECT_DESTRUCT, l34, {});
    native_string_release(e, s80);
    e.local_release(mk);
}
template <class E> inline void gunclass_read_lua_7327b0(E& e, u32 cls, u32 lua) {
    if (pc_mode() == PC53) gunclass_read_lua_t<double>(e, cls, lua);
    else gunclass_read_lua_t<float>(e, cls, lua);
}

// ------------------------------------------------------------------ 0x7325A0 BSP_GunClass_LoadFireNodeMuzzleOffsets (fn 234)
// thiscall(cls): BindModelPoints; nhom diem "fire" 0 co -> chep het diem (0x732560) vao vector [98h]; khong ->
// duyet "fire" 1, 2, ... push_back diem dau moi nhom. std::string tam: cap >= 10h -> free.
template <class E> inline u32 muzzle_lookup(E& e, u32 cls, u32 idx) {
    const u32 mk = e.local_mark();
    const u32 s = e.local(0x20);
    e.w32(s + 0x18, 0xF);
    e.w32(s + 0x14, 0);
    e.w8(s + 4, 0);
    call_v(e, G5_STRING_ASSIGN_COUNTED, s, {::game::exe::var::text::fire, 4u});   // "fire"
    const u32 r = call_i(e, G5_RES_LOOKUP_POINT_GROUP, e.r32(cls + 0x50), {s, idx});
    if (e.r32(s + 0x18) >= 0x10) call_v(e, X_CRT_FREE, 0, {e.r32(s + 4)});
    e.local_release(mk);
    return r;
}
template <class E> inline void gunclass_load_fire_muzzles_7325a0(E& e, u32 cls) {
    call_v(e, G5_DAMAGEABLE_BIND_POINTS, cls, {});
    const u32 g0 = muzzle_lookup(e, cls, 0);
    u32 g = muzzle_lookup(e, cls, 1);
    if (g0 != 0) {
        const u32 v = g0 + 0x44;
        const u32 en = e.r32(g0 + 0x4C);
        if (e.r32(g0 + 0x48) > en) call_v(e, X_CRT_INVALID_PARAM, 0, {});
        const u32 b = e.r32(v + 4);
        if (b > e.r32(v + 8)) call_v(e, X_CRT_INVALID_PARAM, 0, {});
        const u32 mk = e.local_mark();
        const u32 it = e.local(16);
        call_v(e, G5_GUNCLASS_COPY_MUZZLES, 0, {it, v, b, v, en, 0u, cls + 0x98});
        e.local_release(mk);
        return;
    }
    for (u32 k = 1; g != 0;) {
        const u32 b = e.r32(g + 0x48);
        if (b > e.r32(g + 0x4C)) call_v(e, X_CRT_INVALID_PARAM, 0, {});
        if (!(b < e.r32(g + 0x4C))) call_v(e, X_CRT_INVALID_PARAM, 0, {});
        call_v(e, G5_VEC12_PUSH_BACK, cls + 0x98, {b});
        ++k;
        g = muzzle_lookup(e, cls, k);
    }
}

// ------------------------------------------------------------------ 0x72E6D0 BSP_Gun_SetupFromDescriptor (fn 229)
// thiscall(gun): khoi tao mang thoi gian nap [414h]/[418h] theo so nong (MuzzleCount), moi che do ban [3A8h]:
// [+8] = so nong/nhom = floor(dan/[43Ch] + 0.49) (>= 1), [+0Ch] = bang chia; tao bot AI; nap trang thai che do ban
// (savegame kieu 2); vector hieu ung nong [3E0h]; neu don vi [30h]+4A4h: dung node gun (co mo hinh: node [[vc]+0Ch] +
// "base"/"barrel"/"barrelfront_N" -> vector giat [3D0h]; khong: node moi 174h ten [[3F4h]+54h]), gan vao khung
// PlatformMountFrame; chep khung vao [74h..B0h], invalidate pose, dan che do ban, "destroyed" -> vt[194h]. Cuoi:
// [3CCh], dat dong ho nap = 0, an "underwater", ApplyDescriptorNodeFlag, mau "gun" (0.294, 0.2255, 0.1215, 1).
template <class E> inline u32 new_array4(E& e, u32 n) {
    const uint64_t sz = (uint64_t)n * 4u;
    return call_i(e, X_OPERATOR_NEW2, 0, {sz > 0xFFFFFFFFull ? 0xFFFFFFFFu : (u32)sz});
}
template <class E> inline u32 visual_field160_476b90(E& e, u32 g) {
    const u32 v = e.r32(g + 0x360);
    return v != 0 ? e.r32(v + 0x160) : 0;
}
template <class E> inline void gun_attach_node_to_mount(E& e, u32 g, u32 frame_buf) {
    const u32 node = e.r32(g + 0x3BC);
    const u32 fn = e.r32(node) + 0x38;
    const u32 m = call_i(e, G5_GUN_PLATFORM_MOUNT_FRAME, g, {frame_buf});
    call_v(e, e.r32(fn), e.r32(g + 0x3BC), {m});
    const u32 o = e.r32(g + 0x3C);
    const u32 p = call_i(e, vfn(e, o, 0x18), o, {});
    call_v(e, G5_NODE_SET_PARENT, e.r32(g + 0x3BC), {p});
}
template <class E> inline void gun_setup_from_descriptor_72e6d0(E& e, u32 g) {
    call_v(e, G5_DEVENT_INIT_HEALTH, g, {});
    call_v(e, G5_SHOT_DECISION_INSTALL_LOF, g + 0x424, {});
    const u32 nm = call_i(e, G5_GUNCLASS_MUZZLE_COUNT, e.r32(g + 0x3F4), {});
    e.w32(g + 0x448, nm);
    e.w32(g + 0x44C, 0);
    e.w32(g + 0x414, new_array4(e, nm));
    e.w32(g + 0x418, new_array4(e, e.r32(g + 0x448)));
    for (i32 k = 0; k < (i32)e.r32(g + 0x3AC); ++k) {
        const u32 ro = (u32)k * 0x14;
        const i32 am = (i32)e.r32(e.r32(e.r32(g + 0x3F4) + 0x74) + (u32)k * 0x48 + 0x24);
        const i32 q = am / (i32)e.r32(g + 0x43C);
        const float t = (float)((double)q + 0.49000000953674316);
        const float fl = (float)std::floor((double)t);
        e.w32(e.r32(g + 0x3A8) + ro + 8, (u32)cvttss2si_w(fl));
        if (e.r32(e.r32(g + 0x3A8) + ro + 8) == 0) e.w32(e.r32(g + 0x3A8) + ro + 8, 1);
        const u32 tab = new_array4(e, e.r32(g + 0x448));
        e.w32(e.r32(g + 0x3A8) + ro + 0xC, tab);
        for (i32 i = 0; i < (i32)e.r32(g + 0x448); ++i) {
            const u32 rec = e.r32(g + 0x3A8) + ro;
            const i32 v = (i32)((u32)e.r32(rec + 8) * (u32)i) / (i32)e.r32(g + 0x448);
            e.w32(e.r32(rec + 0xC) + (u32)i * 4, (u32)v);
        }
    }
    const u32 mode = e.r32(e.r32(G5_GLOBAL_GAME) + 0x1FE4);
    if (mode == 0 || mode == 1) call_v(e, G5_GUN_CREATE_AI_BOTS, g, {});
    const u32 sv = e.r32(g + 0xC0);
    if (sv != 0 && e.r32(sv + 4) == 2) {
        const u32 d = e.r32(sv + 8);
        for (i32 i = 0; i < (i32)e.r32(g + 0x3AC); ++i)
            e.w16(e.r32(g + 0x3A8) + (u32)i * 0x14 + 4, e.r16(d + 0x112 + 2 * (u32)i));
        call_v(e, X_GUN_SELECT_FIRE_MODE, g, {(u32)e.r8(d + 0x110), 1u});
    }
    e.wf(g + 0x450, 0.0f);
    if (e.r32(e.r32(g + 0x3F4) + 0xC8) != 0) {
        const u32 v = g + 0x3E0;
        call_v(e, G5_PTRVEC_RESIZE_FILL, v, {e.r32(g + 0x448), 0u});
        for (u32 i = 0; (i32)i < (i32)e.r32(g + 0x448); ++i) {
            const u32 b = e.r32(v + 4);
            if (b == 0 || !(i < (u32)((i32)(e.r32(v + 8) - b) >> 2))) call_v(e, X_CRT_INVALID_PARAM, 0, {});
            e.w32(e.r32(v + 4) + i * 4, 0);
        }
    }
    const u32 mk = e.local_mark();
    const u32 l90 = e.local(0x40), l50 = e.local(16), strc8 = e.local(16), strb8 = e.local(16), vec = e.local(16),
              col = e.local(16), strd0 = e.local(16);
    if (e.r8(e.r32(g + 0x30) + 0x4A4) != 0) {
        e.w32(g + 0x3BC, 0);
        e.w32(g + 0x3C8, 0);
        e.w32(g + 0x3C4, 0);
        if (e.r32(e.r32(g + 0x3F4) + 0x38) != 0) {
            const u32 vc = visual_field160_476b90(e, g);
            e.w32(g + 0x3BC, e.r32(vc + 0xC));
            gun_attach_node_to_mount(e, g, l90);
            e.w32(g + 0x3C4, 0);
            e.w32(g + 0x3C8, 0);
            const u32 nb = call_i(e, G5_MODEL_FIND_NOTE_NODE, visual_field160_476b90(e, g), {::game::exe::var::text::base});   // "base"
            e.w32(g + 0x3C4, nb);
            if (nb != 0) {
                const u32 nr = call_i(e, G5_MODEL_FIND_NOTE_NODE, visual_field160_476b90(e, g), {::game::exe::var::text::barrel});   // "barrel"
                e.w32(g + 0x3C8, nr);
                const float rc = e.rf(e.r32(g + 0x3F4) + 0xB0);
                if (nr != 0 && !(rc == 0.0f)) {
                    static const char bf[13] = "barrelfront_";   // 0xCFE2A4 (13 byte)
                    for (u32 i = 0; i < 13; ++i) e.w8(l90 + i, (u8)bf[i]);
                    const u32 tail = l90 + strlen_w(e, l90);
                    u32 idx = 1;
                    itoa10_w(e, idx, tail);
                    u32 node = call_i(e, G5_MODEL_FIND_NOTE_NODE, visual_field160_476b90(e, g), {l90});
                    u32 off12 = 0, off20 = 0;
                    while (node != 0) {
                        const u32 vv = e.r32(g + 0x3F4) + 0xB8;
                        call_v(e, G5_VEC12_RESIZE, vv, {idx, 0u, 0u, 0u});   // V3 theo gia tri: exe day rac stack
                        const u32 v12 = e.r32(g + 0x3F4) + 0xB8;
                        const u32 b12 = e.r32(v12 + 4);
                        if (b12 == 0 || !(idx - 1 < (u32)vec_count(b12, e.r32(v12 + 8), 12)))
                            call_v(e, X_CRT_INVALID_PARAM, 0, {});
                        const u32 dst = e.r32(v12 + 4) + off12;
                        for (u32 c = 0; c < 3; ++c) e.w32(l50 + 4 * c, e.r32(node + 0xE0 + 4 * c));   // 0xB6E0A0
                        for (u32 c = 0; c < 3; ++c) fcopy(e, dst + 4 * c, l50 + 4 * c);
                        call_v(e, G5_VEC20_RESIZE, g + 0x3D0, {idx, 0u, 0u, 0u, 0u, 0u});
                        const u32 b20 = e.r32(g + 0x3D4);
                        if (b20 == 0 || !(idx - 1 < (u32)vec_count(b20, e.r32(g + 0x3D8), 0x14)))
                            call_v(e, X_CRT_INVALID_PARAM, 0, {});
                        const u32 r = e.r32(g + 0x3D4) + off20;
                        off12 += 0xC;
                        ++idx;
                        off20 += 0x14;
                        e.w32(r, node);
                        e.wf(r + 4, 0.0f);
                        e.wf(r + 8, 0.0f);
                        e.wf(r + 0xC, 0.0f);
                        itoa10_w(e, idx, tail);
                        node = call_i(e, G5_MODEL_FIND_NOTE_NODE, visual_field160_476b90(e, g), {l90});
                    }
                }
            }
        } else {
            const u32 p = call_fc(e, G5_NODE_ALLOC_RAW, 0x174u, 0u, {});
            u32 node = 0;
            bool made = false;
            if (p != 0) {
                native_string_set_mem(e, strd0, e.r32(e.r32(g + 0x3F4) + 0x54));
                made = true;
                node = call_i(e, G5_NODE_CONSTRUCT, p, {strd0});
            }
            e.w32(g + 0x3BC, node);
            if (made) native_string_release(e, strd0);
            gun_attach_node_to_mount(e, g, l90);
        }
        const u32 m = call_i(e, G5_GUN_PLATFORM_MOUNT_FRAME, g, {l90});
        for (u32 i = 0; i < 16; ++i) fcopy(e, g + 0x74 + 4 * i, m + 4 * i);
        e.w8(g + 0xC8, 0);
        e.w8(g + 0x10C, 0);
        for (u32 n = e.r32(g + 0x48); n != 0; n = e.r32(n + 0x44)) call_v(e, X_SCENE_INVALIDATE_POSE, n, {});
        for (i32 i = 0; i < (i32)e.r32(e.r32(g + 0x3F4) + 0x78); ++i)
            e.w16(e.r32(g + 0x3A8) + (u32)i * 0x14 + 4, e.r16(e.r32(e.r32(g + 0x3F4) + 0x74) + (u32)i * 0x48 + 0x20));
        if (e.r32(g + 0x358) != 0) {
            native_string_set_lit(e, strc8, "destroyed");   // 0xCE44D0
            call_v(e, vfn(e, g, 0x194), g, {strc8, 0u});
            native_string_release(e, strc8);
        }
    }
    e.w32(g + 0x3CC, 0);
    u32 nn = e.r32(g + 0x3C8);
    if (nn == 0) nn = e.r32(g + 0x3C4);
    if (nn == 0) nn = e.r32(g + 0x3BC);
    if (nn != 0) e.w32(g + 0x3CC, nn);
    for (i32 i = 0; i < (i32)e.r32(g + 0x448); ++i)
        call_v(e, X_GUN_SET_BARREL_RELOAD, g, {(u32)i, bitsf(0.0f), 0u});
    e.w32(vec, 0);
    e.w32(vec + 4, 0); e.w32(vec + 8, 0); e.w32(vec + 0xC, 0);
    native_string_set_lit(e, strc8, "underwater");   // 0xCE442C
    call_v(e, G5_NODE_COLLECT_MATCHING, e.r32(g + 0x3BC), {vec, strc8});
    native_string_release(e, strc8);
    const u32 vb = e.r32(vec + 4);
    if (vb != 0 && ((i32)(e.r32(vec + 8) - vb) >> 2) != 0) {
        const u32 n0 = e.r32(vb);
        e.w32(g + 0x3C0, n0);
        call_v(e, X_NODE_SET_VISIBILITY, n0, {bitsf(0.0f), 0u});
    }
    call_v(e, G5_GUN_APPLY_DESC_NODE_FLAG, g, {});
    native_string_set_lit(e, strb8, "gun");   // 0xCEB6BC
    e.wf(col, 0.294f);
    e.wf(col + 4, 0.225500003f);
    e.wf(col + 8, 0.1215f);
    e.wf(col + 0xC, 1.0f);
    call_fc(e, G5_MODEL_DIFFUSE_BY_EFFECT, e.r32(g + 0x3BC), strb8, {col}, RET_VOID);
    native_string_release(e, strb8);
    if (e.r32(vec + 4) != 0) call_v(e, X_CRT_FREE, 0, {e.r32(vec + 4)});
    e.local_release(mk);
}

template <class E>
inline int weapon_call_more5(int fn, E& e, u32 self, const u32* a, int n, u32* eax, float* st0) {
    auto U = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(U(i)); };
    (void)F; (void)eax; (void)st0;
    switch (fn) {
    case 228: gun_debug_dump_72adc0(e, self, U(0)); return 0;
    case 229: gun_setup_from_descriptor_72e6d0(e, self); return 0;
    case 230: gun_destruct_72d950(e, self); return 0;
    case 231: gun_load_saved_state_72f060(e, self); return 0;
    case 232: gun_compute_aim_72c170(e, self, U(0), U(1), U(2), U(3), F(4), U(5)); return 0;   // U(0) = edx
    case 233: gunclass_read_lua_7327b0(e, self, U(0)); return 0;
    case 234: gunclass_load_fire_muzzles_7325a0(e, self); return 0;
    case 235: gunclass_read_bullet_7313e0(e, self, U(0)); return 0;
    default: return 1;
    }
}

}}  // namespace weapon::w5g
