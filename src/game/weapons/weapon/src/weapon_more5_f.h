// weapon_more5_f.h - luot 5 nhom f (11/12): fn 217..227, dich tu ma may exe (capstone, asm\<addr>_*.asm).
// Quy uoc nhu weapon_more4.h: template<class E> tren Env guns (dia chi 32-bit), ham con chua port qua e.call.
// Chuoi x87 nhieu buoc trong thanh ghi -> template R (float = PC24, double = PC53), chon theo pc_mode().
// fn >= 192 -> bo dem weapon32_calls_hi3 / mask replace_mask_hi3 (bit fn - 192).
// CHUA THU TRONG GAME.
#pragma once
#include "weapon_more4.h"

// ours (scale plan 21.12): config/game/bsp_ultra.ini [scale_fire] big_map=1 lifts the fixed limits that end at 50 km for maps above 80 km
// (MOD WORLD_PLAN.md "Nav grid v2"). A missing key = the game's numbers. Read once.
namespace ultra { int IniInt(const char*, const char*, int); }
extern "C" inline int scale_fire_no_int(const char*, const char*, int value) { return value; }   // builds without the settings reader: the default
#pragma comment(linker, "/alternatename:?IniInt@ultra@@YAHPEBD0H@Z=scale_fire_no_int")

namespace weapon { namespace w5f {
// a torpedo is started where it stands only inside +-50 km (exe 0x8577D4; the shared constant 0xD0C5F8 stays: camera and sea read it too)
inline float torpedo_world_bound() {
    static const float bound = [] { int (*volatile keep)(const char*, const char*, int) = &scale_fire_no_int; (void)keep;
        return ::ultra::IniInt("scale_fire", "big_map", 0) != 0 ? 250000.0f : 50000.0f; }();
    return bound;
}

enum : u32 {
    // Lua / chuoi / pool
    F_LUA_GET_BY_NAME = ::game::exe::fn::lua::byName,          // thiscall(obj, out*, name), ret 8 -> eax
    F_LUA_GET_BY_INDEX = ::game::exe::fn::lua::byIndex,         // thiscall(obj, out*, idx), ret 8 -> eax
    F_LUA_DESTRUCT = ::game::exe::fn::lua::end,             // thiscall(obj)
    F_LUA_STR_OR_DEFAULT = ::game::exe::fn::script::BSP_LuaObject_ConstructStringOrDefault,       // thiscall(obj, NativeString* out, const char* def), ret 8 -> eax
    F_LUA_INT_OR_DEFAULT = ::game::exe::fn::luaReference::getIntegerOrDefault,       // thiscall(obj, int def), ret 4 -> eax
    F_LUA_BOOL_OR_DEFAULT = ::game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault,      // thiscall(obj, bool def), ret 4 -> al
    F_LUA_FLOAT_OR_DEFAULT = ::game::exe::fn::luaReference::getFloatOrDefault,     // thiscall(obj, float def), ret 4 -> st0
    F_LUA_IS_NIL = ::game::exe::fn::planes::luaIsNil,               // thiscall(obj) -> al
    F_LUA_GET_NUMBER = ::game::exe::fn::scriptArgs::toNumber,           // thiscall(obj) -> st0
    F_LUA_GET_STRING = ::game::exe::fn::lua::text,           // thiscall(obj) -> eax (const char*)
    F_LUA_GLOBALS = ::game::exe::fn::lua::globals,              // thiscall(owner, out*), ret 4 -> eax
    F_LUA_SET_OBJECT = ::game::exe::fn::mission::setValueAtName,           // thiscall(obj, key*, val), ret 8
    F_MISSION_LUA_SELF = ::game::exe::fn::scriptArgs::thisTableOf,         // thiscall(ent, out*), ret 4 -> eax
    F_NSTR_RESIZE = ::game::exe::fn::other::BSP_NativeString_Resize,              // thiscall(str, n, 1), ret 8
    F_NSTR_ASSIGN = ::game::exe::fn::other::BSP_NativeString_Assign,              // thiscall(str, const char*), ret 4 (dung {0,0} roi copy)
    F_POOL_SINGLETON = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton,           // () -> eax
    F_POOL_RETURN = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock,              // thiscall(pool, p, n, 1), ret 0Ch
    F_EFFECT_ACQUIRE = ::game::exe::fn::units::effectByName,           // fastcall(ecx = &out, edx = id, 1), ret 4 -> eax = &handle
    F_REFPTR_ASSIGN = ::game::exe::fn::shared::fn_440580,            // thiscall(dst slot, src slot*), ret 4
    F_WARN_PRINTF = ::game::exe::fn::planes::complain,              // cdecl(fmt, s)
    F_GUI_GET = ::game::exe::fn::gui::managerOf,                  // () -> eax
    F_GUI_RESOLVE_TEX = ::game::exe::fn::gui::textureOf,          // thiscall(gui, str*, uv*, out*, float), ret 10h -> eax
    F_KEYARRAY_INDEX_OF = ::game::exe::fn::other::BSP_NamedKeyArray_IndexOf,        // thiscall(arr, str*), ret 4 -> eax
    G_DECAL_KEYS = ::game::exe::var::ship::initModel,
    // bullet class / cache
    F_BCACHE_GET = ::game::exe::fn::shotClass::cache,               // (ecx du) -> eax
    F_BCACHE_RESIZE = ::game::exe::fn::shotClass::resizeCache,            // thiscall(arr, n), ret 4
    F_MISSION_KILL = ::game::exe::fn::entity::remove,             // thiscall(ent, 0), ret 4
    F_REFCOUNTED_DESTROY_BASE = ::game::exe::fn::counted::end,  // thiscall(o)
    // save reader/writer
    F_SAVE_READ_UNIT_HANDLE = ::game::exe::fn::other::BSP_SaveReader_ReadUnitHandle,    // thiscall(h, rdr), ret 4
    F_SAVE_READ_OBSERVER_REF = ::game::exe::fn::other::BSP_SaveReader_ReadObserverRef_006e6a60,   // fastcall(ecx = rdr, edx = ref, key{2}), ret 8
    F_OBS9348_COPY_CTOR = ::game::exe::fn::other::BSP_ObserverMember9348_CopyConstruct,        // thiscall(o, src), ret 4 -> eax (dang ky cap quan sat tai dia chi o)
    F_OBS9348_DTOR = ::game::exe::fn::director::destructTargetWatcher,             // thiscall(o)
    // projectile / platform
    F_WATER_HEIGHT = ::game::exe::fn::sea::waveHeight,             // thiscall(world, x, y), ret 8 -> st0
    F_UNIT_OWNER_ACTIVATE = ::game::exe::fn::unitOwnerEntity::activateAndRegister,      // thiscall(ent)
    F_NODE_SET_PARENT = ::game::exe::fn::node::putBelow,          // thiscall(node, parent), ret 4
    F_NODE_PROPAGATE_ROOT = ::game::exe::fn::ship::initModel,      // thiscall(node, root), ret 4
    F_NODE_SET_VIS_FACTOR = ::game::exe::fn::node::setVisibility,      // thiscall(node, float, 0), ret 8
    F_SCENE_SET_NAME = ::game::exe::fn::other::BSP_SceneEntity_SetName,           // thiscall(ent, name), ret 4
    F_BULLETBASE_READ_STATE = ::game::exe::fn::weapons::BSP_BulletBase_ReadState,    // fn 219
    F_BOMB_ACTIVATE = ::game::exe::fn::bomb::activate,            // fn 221
    F_VEC3_ALL_ABS_LESS = ::game::exe::fn::other::BSP_Vector3_AllAbsLessThan,        // thiscall(v, float), ret 4 -> al
    F_CHARSTR_ASSIGN_COUNTED = ::game::exe::fn::other::BSP_CharacterString_AssignCounted,   // thiscall(str, const char*, n), ret 8
    F_RES_LOOKUP_POINT_GROUP = ::game::exe::fn::files::BSP_GameResource_LookupNamedPointGroup,   // thiscall(res, str*, 0), ret 8 -> eax
    F_CRT_FREE = ::game::exe::fn::ship::deleteSlot,                 // cdecl(p)
    F_CRT_FREE2 = ::game::exe::fn::crt::free,                // cdecl(p)
    F_CRT_NEW = ::game::exe::fn::memory::takeBytes,                  // cdecl(n) -> eax
    F_GUN_FIXED_STEP_TICK = ::game::exe::fn::gun::fixedStep,      // thiscall(gun, float), ret 4
    F_BOMB_SET_VISIBLE = ::game::exe::fn::shot::setVisible,         // thiscall(bomb, bool), ret 4
    F_REFPTR_ARRAY_AT_GROW = ::game::exe::fn::other::TMPL_RefPtrArray_AtGrow_005472d0,     // thiscall(arr, idx), ret 4 -> eax
    F_PLANE_DROP_ATT_GATE = ::game::exe::fn::planes::BSP_Plane_DropAttitudeGate,      // thiscall(plane, u8), ret 4 -> al
    F_GUNFIRE_MSG_CTOR = ::game::exe::fn::rack::gunFireMessage,         // thiscall(msg, 0), ret 4 -> eax
    F_SESSION_ROUTE = ::game::exe::fn::message::sendToHost,            // thiscall(ent, msg, 1, 0), ret 0Ch
    F_POINTFX_CREATE = ::game::exe::fn::effect::startOnNode,           // fastcall(ecx = &out, edx = parent, ref, M*, 1, 0, 0), ret 14h
    F_PARTY_AI_HELD = ::game::exe::fn::entity::isComputerPlayer,            // thiscall(plane, side), ret 4 -> al
    F_PILOT_THROW_MUL = ::game::exe::fn::planes::BSP_PilotBot_ThrowMul,          // thiscall(pilot, x), ret 4 -> st0
    F_RANDOM = ::game::exe::fn::random::between,                   // ecx = kenh, (lo, hi), ret 8 -> st0
    F_PARA_SET_LANDING = ::game::exe::fn::planes::BSP_MParatrooper_SetLandingPos,         // thiscall(para, V3*), ret 4
    F_OWNER_REGISTER_PROJ = ::game::exe::fn::shot::addShot,      // thiscall(owner, proj), ret 4
    F_ENTITY_ANCESTOR = ::game::exe::fn::entity::ancestor,          // thiscall(ent, 1), ret 4 -> eax
    F_WARNMGR_DISPATCH = ::game::exe::fn::weapons::BSP_WarningManager_DispatchAmmoTypeChannel,         // thiscall(mgr, x), ret 4
    G_WARNMGR = ::game::exe::var::missionEvents,
    F_SCORING_DROP_INTERVAL = ::game::exe::fn::script::BSP_MissionScoring_RecordDropInterval,    // thiscall(sc, a, ent, float), ret 0Ch
    G_PLAYER = ::game::exe::var::playerObject,
    G_NOW = ::game::exe::var::gameTime,
    F_FIND_ANCESTOR_KIND = ::game::exe::fn::other::BSP_Entity_FindAncestorOfKind,       // thiscall(ent, kind), ret 4 -> eax
    F_SCENE_INVALIDATE_POSE = ::game::exe::fn::entity::forgetWorld,    // thiscall(node)
    // convex / mst
    F_SNODE_CONTROL_WORD = ::game::exe::fn::other::BSP_StructuredNode_GetControlWord,       // thiscall(node) -> eax
    F_SNODE_SKIP_U32 = ::game::exe::fn::other::BSP_StructuredNodeHandle_SkipU32,           // thiscall(node) -> eax
    F_CONVEX_READ_A = ::game::exe::fn::weapons::Unknown_ConvexPayloadArrays_Read_006fa7f0,            // fastcall(ecx = node, edx = &arr, &n), ret 4
    F_CONVEX_READ_B = ::game::exe::fn::weapons::Unknown_ConvexPayloadArrays_Read_006fa910,            // fastcall(ecx = node, edx = &arr, &n), ret 4
    F_CONVEX_READ_REC14 = ::game::exe::fn::other::BSP_ConvexObject_ReadRecord14Array,        // fastcall(ecx = node, edx = &arr, &n), ret 4
    F_CONVEX_READ_VEC3 = ::game::exe::fn::other::BSP_ConvexObject_ReadVec3Array,         // fastcall(ecx = node, edx = &arr, &n), ret 4
    F_CONVEX_BOUNDS = ::game::exe::fn::other::BSP_ConvexObject_ComputeBounds,            // thiscall(o, V3*, n), ret 8
    F_CONVEX_HULL_REPLACE = ::game::exe::fn::ships::DYN_ConvexHull_Replace_00C5DEB0,      // thiscall(hull, n, V3*), ret 8
    F_MATRIX_LOOK_AT = ::game::exe::fn::cameraInput::lookAt,           // fastcall(ecx = &M, edx = &eye, dir*, up.x, up.y, up.z), ret 10h
};

// 0x412E20 BSP_Math_TangentX87Float (stdcall x; ret 4): fsincos; fdivp; FSTP dword.
inline float tan_x87_412e20(float x) { return (float)(std::sin((double)x) / std::cos((double)x)); }

// Nha refptr trong o: p = [slot]; p != 0 -> InterlockedDec(p+4) == 0 -> p->vt[0](); [slot] = 0.
template <class E> inline void release_slot(E& e, u32 slot) {
    const u32 p = e.r32(slot);
    if (p != 0) {
        refptr_release_tmp(e, p);
        e.w32(slot, 0);
    }
}
// Gan refptr inline (exe): old = [slot]; old != v -> [slot] = v; v -> Inc; old -> Dec (== 0 -> vt[0]).
template <class E> inline void refptr_set_inline(E& e, u32 slot, u32 v) {
    const u32 old = e.r32(slot);
    if (old == v) return;
    e.w32(slot, v);
    if (v != 0) call_i(e, e.r32(IAT_INTERLOCKED_INC), 0, {v + 4});
    if (old != 0) refptr_release_tmp(e, old);
}
// NativeString {len, data}: tra khoi ve pool neu data != 0 (khong xoa o).
template <class E> inline void nstr_free(E& e, u32 str) {
    const u32 d = e.r32(str + 4);
    if (d == 0) return;
    const u32 pool = call_i(e, F_POOL_SINGLETON, 0, {});
    call_v(e, F_POOL_RETURN, pool, {d, e.r32(str) + 1, 1u});
}
// _memcpy(dst, src, n) theo byte (CRT 0xBF7680; khong chong lan o day).
template <class E> inline void mem_copy(E& e, u32 dst, u32 src, u32 n) {
    for (u32 i = 0; i < n; ++i) e.w8(dst + i, e.r8(src + i));
}

// ------------------------------------------------------------------ 0x6E8770 BSP_BulletClass_ReadLuaFields (fn 217)
// thiscall(cls, lua; ret 4). Doc tu bang Lua cua lop dan: chuoi Name/Comment/Mesh, 11 effect handle (refptr),
// canh bao khi thieu effect no, bool/float, icon GUI, bang con Blast/Decals.
// Quirk exe: icon lon (BigPayloadIcon, [cls+7Ch]) kiem chuoi lon nhung goi Resolve bang chuoi NHO (L6c).
template <class E> inline void bc_read_string(E& e, u32 lua, u32 tobj, u32 tstr, u32 name, u32 dst) {
    const u32 o = call_i(e, F_LUA_GET_BY_NAME, lua, {tobj, name});
    const u32 s = call_i(e, F_LUA_STR_OR_DEFAULT, o, {tstr, ::game::exe::var::strings::empty});
    if (dst != s) {
        call_v(e, F_NSTR_RESIZE, dst, {e.r32(s), 1u});
        if (e.r32(s) != 0) {
            const u32 n = e.r32(dst);
            const u32 dd = e.r32(dst + 4);
            const u32 sd = e.r32(s + 4);
            mem_copy(e, dd, sd, n);
        }
    }
    if (e.r32(tstr + 4) != 0) {
        const u32 pool = call_i(e, F_POOL_SINGLETON, 0, {});
        call_v(e, F_POOL_RETURN, pool, {e.r32(tstr + 4), e.r32(tstr) + 1, 1u});
    }
    call_v(e, F_LUA_DESTRUCT, tobj, {});
}
template <class E> inline void bc_read_effect(E& e, u32 lua, u32 cls, u32 tobj, u32 thnd, u32 name, u32 off) {
    const u32 o = call_i(e, F_LUA_GET_BY_NAME, lua, {tobj, name});
    const u32 id = call_i(e, F_LUA_INT_OR_DEFAULT, o, {0u});
    const u32 h = call_fc(e, F_EFFECT_ACQUIRE, thnd, id, {1u});
    refptr_set_inline(e, cls + off, e.r32(h));
    release_slot(e, thnd);
    call_v(e, F_LUA_DESTRUCT, tobj, {});
}
template <class E> inline void bc_warn(E& e, u32 cls, u32 fmt) {
    u32 nm = e.r32(cls + 0x14);
    if (nm == 0) nm = ::game::exe::var::data::data_E199AC;
    call_v(e, F_WARN_PRINTF, 0, {fmt, nm});
}
template <class E> inline float bc_read_float(E& e, u32 lua, u32 tobj, u32 name, u32 defb) {
    const u32 o = call_i(e, F_LUA_GET_BY_NAME, lua, {tobj, name});
    const double v = call_d(e, F_LUA_FLOAT_OR_DEFAULT, o, {defb});
    call_v(e, F_LUA_DESTRUCT, tobj, {});
    return (float)v;
}
template <class E> inline void bullet_class_read_lua_6e8770(E& e, u32 c, u32 lua) {
    const u32 mk = e.local_mark();
    const u32 L9c = e.local(0x14), La4 = e.local(8), L88 = e.local(0x14), L6c = e.local(8), L64 = e.local(8),
              L74 = e.local(8), L34 = e.local(0x14), L5c = e.local(0x14), L48 = e.local(0x14), L20 = e.local(0x14);
    bc_read_string(e, lua, L9c, La4, ::game::exe::var::text::Name, c + 0x10);    // "Name"
    bc_read_string(e, lua, L9c, La4, ::game::exe::var::text::Comment, c + 0x18);    // "Comment"
    bc_read_string(e, lua, L9c, La4, ::game::exe::var::scene::textMesh, c + 0xA0);    // "Mesh"
    bc_read_effect(e, lua, c, L9c, La4, ::game::exe::var::text::ExplWaterEfx, 0x24);     // "ExplWaterEfx"
    if (e.r32(c + 0x24) == 0) bc_warn(e, c, ::game::exe::var::text::A_s_bulletclass_ban_nincs_beallitva_az_E);
    bc_read_effect(e, lua, c, L9c, La4, ::game::exe::var::text::ExplGroundEfx, 0x38);     // "ExplGroundEfx"
    if (e.r32(c + 0x38) == 0) bc_warn(e, c, ::game::exe::var::text::A_s_bulletclass_ban_nincs_beallitva_az_E_CFA38C);
    bc_read_effect(e, lua, c, L9c, La4, ::game::exe::var::text::ExplAirEfx, 0x2C);     // "ExplAirEfx"
    bc_read_effect(e, lua, c, L9c, La4, ::game::exe::var::text::ExplArmorEfx, 0x28);     // "ExplArmorEfx"
    bc_read_effect(e, lua, c, L9c, La4, ::game::exe::var::text::ExplLightArmorEfx, 0x3C);     // "ExplLightArmorEfx"
    {
        const bool a = e.r32(c + 0x28) != 0, l = e.r32(c + 0x3C) != 0;
        if (!a && l) {
            bc_warn(e, c, ::game::exe::var::text::A_s_bulletclass_ban_nincs_beallitva_az_E_CFA324);
            call_v(e, F_REFPTR_ASSIGN, c + 0x28, {c + 0x3C});
        } else if (a && !l) {
            bc_warn(e, c, ::game::exe::var::text::A_s_bulletclass_ban_nincs_beallitva_az_E_CFA2E4);
            call_v(e, F_REFPTR_ASSIGN, c + 0x3C, {c + 0x28});
        } else if (!a && !l) {
            bc_warn(e, c, ::game::exe::var::text::A_s_bulletclass_ban_nincs_beallitva_se_a);
        }
    }
    bc_read_effect(e, lua, c, L9c, La4, ::game::exe::var::text::TravelEfx, 0x40);     // "TravelEfx"
    bc_read_effect(e, lua, c, L9c, La4, ::game::exe::var::text::TravelEfx2, 0x44);     // "TravelEfx2"
    bc_read_effect(e, lua, c, L9c, La4, ::game::exe::var::text::WaterTravelEfx, 0x48);     // "WaterTravelEfx"
    bc_read_effect(e, lua, c, L9c, La4, ::game::exe::var::text::ExplUnderWaterArmorEfx, 0x30);     // "ExplUnderWaterArmorEfx"
    if (e.r32(c + 0x30) == 0) refptr_set_inline(e, c + 0x30, e.r32(c + 0x28));
    bc_read_effect(e, lua, c, L9c, La4, ::game::exe::var::text::ExplDeepUnderWaterArmorEfx, 0x34);     // "ExplDeepUnderWaterArmorEfx"
    if (e.r32(c + 0x34) == 0) refptr_set_inline(e, c + 0x34, e.r32(c + 0x30));
    {   // "ExplWaterHit" -> byte [74h], "NoGravity" -> byte [20h]
        u32 o = call_i(e, F_LUA_GET_BY_NAME, lua, {L9c, ::game::exe::var::text::ExplWaterHit});
        e.w8(c + 0x74, (u8)call_i(e, F_LUA_BOOL_OR_DEFAULT, o, {0u}));
        call_v(e, F_LUA_DESTRUCT, L9c, {});
        o = call_i(e, F_LUA_GET_BY_NAME, lua, {L9c, ::game::exe::var::text::NoGravity});
        e.w8(c + 0x20, (u8)call_i(e, F_LUA_BOOL_OR_DEFAULT, o, {0u}));
        call_v(e, F_LUA_DESTRUCT, L9c, {});
    }
    e.wf(c + 0x54, bc_read_float(e, lua, L9c, ::game::exe::var::text::FlyTime, 0x7F7FFFFFu));   // "FlyTime", FLT_MAX
    {
        u32 o = call_i(e, F_LUA_GET_BY_NAME, lua, {L9c, ::game::exe::var::text::SmallPayloadIcon});       // "SmallPayloadIcon"
        call_i(e, F_LUA_STR_OR_DEFAULT, o, {L6c, ::game::exe::var::strings::empty});
        call_v(e, F_LUA_DESTRUCT, L9c, {});
        o = call_i(e, F_LUA_GET_BY_NAME, lua, {L34, ::game::exe::var::text::BigPayloadIcon});           // "BigPayloadIcon"
        call_i(e, F_LUA_STR_OR_DEFAULT, o, {L64, ::game::exe::var::strings::empty});
        call_v(e, F_LUA_DESTRUCT, L34, {});
        if (e.r32(L6c) != 0) {
            const u32 g = call_i(e, F_GUI_GET, 0, {});
            e.w32(c + 0x78, call_i(e, F_GUI_RESOLVE_TEX, g, {L6c, c + 0x80, L74, bitsf(1.0f)}));
        } else {
            e.w32(c + 0x78, 0);
        }
        if (e.r32(L64) != 0) {
            const u32 g = call_i(e, F_GUI_GET, 0, {});
            e.w32(c + 0x7C, call_i(e, F_GUI_RESOLVE_TEX, g, {L6c, c + 0x90, L74, bitsf(1.0f)}));   // quirk: L6c
        } else {
            e.w32(c + 0x7C, 0);
        }
    }
    e.wf(c + 0xAC, bc_read_float(e, lua, L88, ::game::exe::var::text::DamageMin, 0u));                       // "DamageMin"
    e.wf(c + 0xB0, bc_read_float(e, lua, L88, ::game::exe::var::text::DamageMax, x87_fcopy(e.r32(c + 0xAC))));   // "DamageMax"
    e.wf(c + 0xBC, bc_read_float(e, lua, L88, ::game::exe::var::text::WaterDamage, 0u));                       // "WaterDamage"
    e.wf(c + 0xC0, bc_read_float(e, lua, L88, ::game::exe::var::text::FireDamage, 0u));                       // "FireDamage"
    {   // "FireChance" / 100
        const u32 o = call_i(e, F_LUA_GET_BY_NAME, lua, {L88, ::game::exe::var::text::FireChance});
        const double v = call_d(e, F_LUA_FLOAT_OR_DEFAULT, o, {0u});
        e.wf(c + 0xC4, (float)(v / 100.0));
        call_v(e, F_LUA_DESTRUCT, L88, {});
    }
    e.wf(c + 0x4C, bc_read_float(e, lua, L88, ::game::exe::var::text::Mass, 0u));   // "Mass"
    e.wf(c + 0x50, bc_read_float(e, lua, L88, ::game::exe::var::rdata::rdata_CFA1B0, 0u));
    e.wf(c + 0x68, bc_read_float(e, lua, L88, ::game::exe::var::text::Range, 0u));   // "Range"
    call_i(e, F_LUA_GET_BY_NAME, lua, {L5c, ::game::exe::var::text::Blast});        // "Blast"
    if ((call_i(e, F_LUA_IS_NIL, L5c, {}) & 0xFF) == 0) {
        e.w8(c + 0x6C, 1);
        u32 o = call_i(e, F_LUA_GET_BY_NAME, L5c, {L88, ::game::exe::var::text::BlastRange});   // "BlastRange"
        e.wf(c + 0x70, call_f(e, F_LUA_GET_NUMBER, o, {}));
        call_v(e, F_LUA_DESTRUCT, L88, {});
        o = call_i(e, F_LUA_GET_BY_NAME, L5c, {L88, ::game::exe::var::text::BlastDamageMin});       // "BlastDamageMin"
        e.wf(c + 0xB4, call_f(e, F_LUA_GET_NUMBER, o, {}));
        call_v(e, F_LUA_DESTRUCT, L88, {});
        o = call_i(e, F_LUA_GET_BY_NAME, L5c, {L88, ::game::exe::var::text::BlastDamageMax});       // "BlastDamageMax"
        e.wf(c + 0xB8, call_f(e, F_LUA_FLOAT_OR_DEFAULT, o, {x87_fcopy(e.r32(c + 0xB4))}));
        call_v(e, F_LUA_DESTRUCT, L88, {});
    }
    call_i(e, F_LUA_GET_BY_NAME, lua, {L48, ::game::exe::var::text::Decals});        // "Decals"
    if ((call_i(e, F_LUA_IS_NIL, L48, {}) & 0xFF) == 0) {
        u32 o = call_i(e, F_LUA_GET_BY_NAME, L48, {L88, ::game::exe::var::text::Landscape});   // "Landscape"
        u32 s = call_i(e, F_LUA_GET_STRING, o, {});
        call_v(e, F_NSTR_ASSIGN, La4, {s});
        e.w32(c + 0xCC, call_i(e, F_KEYARRAY_INDEX_OF, e.r32(G_DECAL_KEYS), {La4}));
        nstr_free(e, La4);
        call_v(e, F_LUA_DESTRUCT, L88, {});
        o = call_i(e, F_LUA_GET_BY_NAME, L48, {L20, ::game::exe::var::text::Other});       // "Other"
        s = call_i(e, F_LUA_GET_STRING, o, {});
        call_v(e, F_NSTR_ASSIGN, L74, {s});
        e.w32(c + 0xD0, call_i(e, F_KEYARRAY_INDEX_OF, e.r32(G_DECAL_KEYS), {L74}));
        nstr_free(e, L74);
        call_v(e, F_LUA_DESTRUCT, L20, {});
    } else {
        e.w32(c + 0xCC, 0xFFFFFFFFu);
        e.w32(c + 0xD0, 0xFFFFFFFFu);
    }
    call_v(e, F_LUA_DESTRUCT, L48, {});
    call_v(e, F_LUA_DESTRUCT, L5c, {});
    nstr_free(e, L64);
    nstr_free(e, L6c);
    e.local_release(mk);
}

// ------------------------------------------------------------------ 0x6E9E80 BSP_BulletClass_Destruct (fn 218)
// thiscall(cls). SEH: maxState 14, nTryBlocks 0 (chi unwind). vt = CFA138h; xoa o cache [idx = cls+0Ch]; giet moi
// entity dan/bom con thuoc lop nay; nha 13 refptr + 3 NativeString; RefCounted_DestroyBase.
template <class E> inline void bullet_class_destruct_6e9e80(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_CFA138);
    const u32 cache = call_i(e, F_BCACHE_GET, s, {});
    const u32 idx = e.r32(s + 0xC);
    if (!((i32)idx < (i32)e.r32(cache + 8))) call_v(e, F_BCACHE_RESIZE, cache + 4, {idx + 1});
    const u32 slot = e.r32(cache + 4) + idx * 4;
    release_slot(e, slot);
    e.w32(slot, 0);
    release_slot(e, s + 0xA8);
    const u32 g = e.r32(G_GAME);
    if (g != 0 && e.r32(g + 0x19CC) != 0) {
        u32 n = e.r32(e.r32(e.r32(g + 0x19CC) + 4));
        while (n != 0) {
            const u32 nx = e.r32(n + 0x38);
            bool kill = (call_i(e, vfn(e, n, 0x5C), n, {0x29u}) & 0xFF) != 0 && e.r32(n + 0x174) == s;
            if (!kill) kill = (call_i(e, vfn(e, n, 0x5C), n, {0x2Au}) & 0xFF) != 0 && e.r32(n + 0x314) == s;
            if (kill) call_v(e, F_MISSION_KILL, n, {0u});
            n = nx;
        }
    }
    release_slot(e, s + 0x78);
    release_slot(e, s + 0x7C);
    nstr_free(e, s + 0xA0);
    for (u32 off : {0x48u, 0x44u, 0x40u, 0x3Cu, 0x38u, 0x34u, 0x30u, 0x2Cu, 0x28u, 0x24u}) release_slot(e, s + off);
    nstr_free(e, s + 0x18);
    nstr_free(e, s + 0x10);
    call_v(e, F_REFCOUNTED_DESTROY_BASE, s, {});
}

// ------------------------------------------------------------------ 0x6E7850 BSP_BulletBase_ReadState (fn 219)
// thiscall(bb, rdr; ret 4). rdr->vt[10h](key{0, ten}, kieu, ptr): 5 = V3, 1 = int, 2 = float, 3 = bool (byte).
// "bbv" doc vao bien tam roi chep [8..10h]; "ownerType" doc vao o doi so (A1) roi chep [14h]; "tracers" -> byte tam,
// != 0 -> bb->vt[3Ch]().
template <class E> inline void bulletbase_read_state_6e7850(E& e, u32 b, u32 r) {
    const u32 mk = e.local_mark();
    const u32 v = e.local(16), tmp = e.local(4), tb = e.local(4);
    auto rd = [&](u32 key, u32 kind, u32 p) { call_v(e, vfn(e, r, 0x10), r, {0u, key, kind, p}); };
    rd(::game::exe::var::text::bbv, 5, v);   // "bbv"
    e.w32(b + 8, e.r32(v));
    e.w32(b + 0xC, e.r32(v + 4));
    e.w32(b + 0x10, e.r32(v + 8));
    rd(::game::exe::var::text::bberror, 5, b + 0x38);   // "bberror"
    call_v(e, vfn(e, r, 4), r, {0u, ::game::exe::var::text::owner});   // "owner"
    call_v(e, F_SAVE_READ_UNIT_HANDLE, b + 0x98, {r});
    call_v(e, vfn(e, r, 8), r, {});
    call_fc(e, F_SAVE_READ_OBSERVER_REF, r, b + 0xB4, {0u, ::game::exe::var::text::collOwner}, RET_VOID);   // "collOwner"
    rd(::game::exe::var::text::ownerTime, 2, b + 0x94);   // "ownerTime"
    e.w32(tmp, r);               // the exe reads into its argument slot: a missing key leaves the reader there
    rd(::game::exe::var::text::ownerType, 1, tmp);        // "ownerType"
    e.w32(b + 0x14, e.r32(tmp));
    rd(::game::exe::var::text::partyIndex, 1, b + 0x18);   // "partyIndex"
    rd(::game::exe::var::text::playerIndex, 1, b + 0x1C);   // "playerIndex"
    rd(::game::exe::var::text::hitAnything, 3, b + 0x20);   // "hitAnything"
    rd(::game::exe::var::text::underWater, 3, b + 0x44);   // "underWater"
    rd(::game::exe::var::text::flyTime, 2, b + 0x54);   // "flyTime"
    rd(::game::exe::var::text::penetration, 2, b + 0x58);   // "penetration"
    rd(::game::exe::var::text::hitDamageMul, 2, b + 0xD0);   // "hitDamageMul"
    rd(::game::exe::var::text::tracers, 3, tb);         // "tracers"
    if (e.r8(tb) != 0) call_v(e, vfn(e, b, 0x3C), b, {});
    e.local_release(mk);
}

// ------------------------------------------------------------------ 0x6E6E80 BSP_BulletBase_WriteState (fn 220)
// thiscall(bb, w; ret 4). w->vt[0Ch](key, kieu, gia tri) (bool: exe day dword, 3 byte tren rac; C++ day byte).
// "collOwner": exe dung ObserverMember9348 tam TRUYEN THEO GIA TRI vao 0x6E6810 (copy-ctor dang ky cap quan sat tai
// DIA CHI doi so, callee huy tai cho). Game32Env::call chep doi so -> khong the goi 0x6E6810 qua e.call (dia chi lech
// -> danh sach quan sat hong). C++ lam thay than 0x6E6810 tren mot bien tam co dinh: copy-ctor(tmp) ; [tmp] = CF938Ch;
// w->vt[0Ch](0, "collOwner", 4, [tmp+14h]) ; ObserverMember9348_Destruct(tmp). Chuoi loi goi con giong het exe.
template <class E> inline void bulletbase_write_state_6e6e80(E& e, u32 b, u32 w) {
    auto wr = [&](u32 key, u32 kind, u32 val) { call_v(e, vfn(e, w, 0xC), w, {0u, key, kind, val}); };
    wr(::game::exe::var::text::bbv, 5, b + 8);      // "bbv"
    wr(::game::exe::var::text::bberror, 5, b + 0x38);   // "bberror"
    call_v(e, vfn(e, w, 4), w, {0u, ::game::exe::var::text::owner});   // "owner"
    wr(::game::exe::var::text::id, 1, (u32)e.r16(b + 0xB0));        // "id"
    call_v(e, vfn(e, w, 8), w, {});
    {
        const u32 mk = e.local_mark();
        const u32 o = e.local(0x20);
        call_i(e, F_OBS9348_COPY_CTOR, o, {b + 0xB4});
        e.w32(o, ::game::exe::vtable::TargetWatcher);
        wr(::game::exe::var::text::collOwner, 4, e.r32(o + 0x14));   // "collOwner" (than 0x6E6810)
        call_v(e, F_OBS9348_DTOR, o, {});
        e.local_release(mk);
    }
    wr(::game::exe::var::text::ownerTime, 2, e.r32(b + 0x94));   // "ownerTime"
    wr(::game::exe::var::text::ownerType, 1, e.r32(b + 0x14));   // "ownerType"
    wr(::game::exe::var::text::partyIndex, 1, e.r32(b + 0x18));   // "partyIndex"
    wr(::game::exe::var::text::playerIndex, 1, e.r32(b + 0x1C));   // "playerIndex"
    wr(::game::exe::var::text::hitAnything, 3, (u32)e.r8(b + 0x20));   // "hitAnything"
    wr(::game::exe::var::text::underWater, 3, (u32)e.r8(b + 0x44));   // "underWater"
    wr(::game::exe::var::text::flyTime, 2, e.r32(b + 0x54));   // "flyTime"
    wr(::game::exe::var::text::penetration, 2, e.r32(b + 0x58));   // "penetration"
    wr(::game::exe::var::text::hitDamageMul, 2, e.r32(b + 0xD0));   // "hitDamageMul"
    wr(::game::exe::var::text::tracers, 3, (e.r32(b + 0x28) != 0 || e.r32(b + 0x24) != 0) ? 1u : 0u);   // "tracers"
}

// ------------------------------------------------------------------ 0x6E2E10 BSP_BombProjectile_Activate (fn 221)
// thiscall(bomb). SEH maxState 6, nTryBlocks 0. Quirk exe: mau do cao nuoc tai (x, y) = ([FCh], [100h]) (khong phai z).
template <class E> inline void bomb_projectile_activate_6e2e10(E& e, u32 s) {
    pose_refresh(e, s);
    const double h = call_d(e, F_WATER_HEIGHT, e.r32(e.r32(G_GAME) + 0x19F0),
                            {x87_fcopy(e.r32(s + 0xFC)), x87_fcopy(e.r32(s + 0x100))});
    e.w8(s + 0x354, ((double)e.rf(s + 0x100) > h) ? 0 : 1);
    call_v(e, F_UNIT_OWNER_ACTIVATE, s, {});
    const u32 c = e.r32(e.r32(s + 0x314) + 0xA8);
    if (c != 0) e.w32(s + 0x464, call_i(e, vfn(e, c, 8), c, {0u, bitsf(1.0f)}));
    else e.w32(s + 0x464, 0);
    const u32 par = e.r32(s + 0x3C);
    const u32 node = e.r32(e.r32(s + 0x464) + 0xC);
    if (par != 0) {
        const u32 p = call_i(e, vfn(e, par, 0x18), par, {});
        call_v(e, F_NODE_SET_PARENT, node, {p});
        const u32 n2 = e.r32(e.r32(s + 0x464) + 0xC);
        call_v(e, vfn(e, n2, 0x38), n2, {s + 0x74});
    } else {
        pose_refresh(e, s);
        call_v(e, vfn(e, node, 0x34), node, {s + 0xCC});
        call_v(e, F_NODE_PROPAGATE_ROOT, e.r32(e.r32(s + 0x464) + 0xC), {e.r32(e.r32(G_GAME) + 0x19EC)});
    }
    if (e.r32(s + 0x3C) != 0 && e.r8(s + 0x458) == 0 && (call_i(e, vfn(e, s, 0x5C), s, {0x31u}) & 0xFF) != 0)
        e.w8(s + 0x459, 0);
    const float f = e.r8(s + 0x459) != 0 ? 1.0f : 0.0f;
    call_v(e, F_NODE_SET_VIS_FACTOR, e.r32(e.r32(s + 0x464) + 0xC), {bitsf(f), 0u});
    if (call_i(e, vfn(e, s, 0x10), s, {}) == 0) {
        u32 nm = e.r32(e.r32(s + 0x314) + 0x14);
        if (nm == 0) nm = ::game::exe::var::data::data_E19982;
        call_v(e, F_SCENE_SET_NAME, s, {nm});
    }
    const u32 mk = e.local_mark();
    if (e.r8(s + 0x458) != 0 && e.r32(e.r32(G_GAME) + 0x1FE4) == 2) {
        const u32 ones = e.local(16), zeros = e.local(16);
        v3_store(e, zeros, V3{0.0f, 0.0f, 0.0f});
        v3_store(e, ones, V3{1.0f, 1.0f, 1.0f});
        const u32 o = s + 0x310;
        call_v(e, vfn(e, o, 0x34), o, {ones, zeros});
    }
    pose_refresh(e, s);
    for (u32 i = 0; i < 0x40; i += 4) fcopy(e, s + 0x418 + i, s + 0xCC + i);   // 0x4134F0
    call_v(e, vfn(e, s + 0x3E4, 0xC), s + 0x3E4, {});
    const u32 sv = e.r32(s + 0xC0);
    if (sv != 0 && e.r32(sv + 4) == 3) {
        const u32 rdr = e.local(0x20);
        lua_reader_open(e, s, rdr);
        call_v(e, X_LUA_READER_ENTER_KEY, rdr, {0u, ::game::exe::var::text::bomb});   // "_bomb"
        call_v(e, X_LUA_READER_ENTER_KEY, rdr, {0u, ::game::exe::var::text::bulletBase});   // "_bulletBase"
        call_v(e, F_BULLETBASE_READ_STATE, s + 0x310, {rdr});
        call_v(e, X_LUA_READER_LEAVE_KEY, rdr, {});
        call_v(e, X_LUA_READER_READ_FIELD, rdr, {0u, ::game::exe::var::text::flying, 3u, s + 0x458});   // "flying"
        call_v(e, X_LUA_READER_LEAVE_KEY, rdr, {});
        call_v(e, X_LUA_READER_DESTROY, rdr, {});
    }
    const u32 str = e.local(8);
    e.w32(str, 0);
    e.w32(str + 4, 0);
    call_v(e, F_NSTR_RESIZE, str, {5u, 1u});
    if (e.r32(str + 4) != 0) {   // _memcpy(data, "Class", len + 1)
        static const char kClass[6] = {'C', 'l', 'a', 's', 's', 0};
        const u32 d = e.r32(str + 4), n = e.r32(str) + 1;
        for (u32 i = 0; i < n; ++i) e.w8(d + i, i < 6 ? (u8)kClass[i] : e.r8(::game::exe::var::text::Class + i));
    }
    const u32 L20 = e.local(0x14), L34 = e.local(0x14), L48 = e.local(0x14), L5c = e.local(0x14);
    const u32 g = call_i(e, F_LUA_GLOBALS, e.r32(G_GAME) + 0x1A0C, {L20});
    const u32 o1 = call_i(e, F_LUA_GET_BY_NAME, g, {L34, ::game::exe::var::text::Bullets});   // "Bullets"
    const u32 o2 = call_i(e, F_LUA_GET_BY_INDEX, o1, {L48, e.r32(e.r32(s + 0x314) + 0xC)});
    const u32 me = call_i(e, F_MISSION_LUA_SELF, s, {L5c});
    call_v(e, F_LUA_SET_OBJECT, me, {str, o2});
    call_v(e, F_LUA_DESTRUCT, L5c, {});
    call_v(e, F_LUA_DESTRUCT, L48, {});
    call_v(e, F_LUA_DESTRUCT, L34, {});
    call_v(e, F_LUA_DESTRUCT, L20, {});
    nstr_free(e, str);
    e.local_release(mk);
}

// ------------------------------------------------------------------ 0x6E4D50 BSP_MBombPlatform_Drop (fn 222)
// thiscall(plat, bool a1, float a2, float a3; ret 0Ch). SEH maxState 1, nTryBlocks 0 (unwind = nha refptr effect tam).
// Effect tha bom -> tim bom con (vt5C(2Ah)) -> goc tha (a1: a2/a3, khong: RNG pi + tan(RNG(throw))) -> van toc/day ->
// HUD/scoring. Quirk exe: diem doi do roi ngau nhien cua du kich nhay du (vt5C 31h) dung RNG kenh 0.
template <class R, class E> inline void mbomb_drop_t(E& e, u32 s, u32 a1, u32 a2, u32 a3) {
    const u32 mk = e.local_mark();
    {
        const u32 cls = e.r32(s + 0x3F8);
        if (e.r32(cls + 0xC) != 0) {
            const u32 out = e.local(8), M = e.local(64);
            for (int i = 0; i < 16; ++i) e.wf(M + 4 * i, (i % 5 == 0) ? 1.0f : 0.0f);
            const u32 pl = e.r32(s + 0x3F0);
            const u32 parent = e.r32(pl + 0x4A4);
            const u32 ref = refptr_copy_arg(e, e.r32(cls + 0xC));
            call_fc(e, F_POINTFX_CREATE, out, parent, {ref, M, 1u, 0u, 0u});
            if (e.r32(out) != 0) e.w8(e.r32(out) + 9, 1);
            const u32 pl2 = e.r32(s + 0x3F0);
            call_v(e, vfn(e, pl2, 0x200), pl2, {0u, 0u});
            refptr_release_tmp(e, e.r32(out));
        }
    }
    u32 b = e.r32(s + 0x48);
    while (b != 0 && (call_i(e, vfn(e, b, 0x5C), b, {0x2Au}) & 0xFF) == 0) b = e.r32(b + 0x44);
    if (b != 0) {
        if ((a1 & 0xFF) != 0) {
            e.w32(s + 0x400, a2);
            e.w32(s + 0x404, a3);
        } else {
            const u32 cls = e.r32(s + 0x3F8);
            const u32 pl = e.r32(s + 0x3F0);
            float t = e.rf(cls + 4);
            u32 plane = 0, pilot = 0;
            if (pl != 0 && (call_i(e, vfn(e, pl, 0x5C), pl, {0xFu}) & 0xFF) != 0) {
                plane = pl;
                pilot = e.r32(pl + 0xDF4);
            }
            if (pilot != 0) {
                const u32 side = e.r32(plane + 0x1B0);
                if (side == 8 || (call_i(e, F_PARTY_AI_HELD, plane, {side}) & 0xFF) != 0)
                    t = (float)(call_d(e, F_PILOT_THROW_MUL, pilot, {e.r32(e.r32(s + 0x3F8) + 0x34)}) * (double)t);
            }
            e.wf(s + 0x400, call_f(e, F_RANDOM, 1u, {bitsf(0.0f), bitsf(3.14159274f)}));
            const float r = call_f(e, F_RANDOM, 1u, {bitsf(0.0f), x87_fcopy(bitsf(t))});
            e.wf(s + 0x404, tan_x87_412e20(r));
        }
        const float a = e.rf(s + 0x400);
        const float sa = (float)std::sin((double)a);
        const float ca = (float)std::cos((double)a);
        const float bb = e.rf(s + 0x404);
        const u32 D = e.local(16);
        e.wf(D, ca * bb);
        e.wf(D + 4, bb * -sa);
        e.wf(D + 8, 1.0f);
        const float u = e.rf(e.r32(s + 0x3F8) + 8);
        const u32 pl = e.r32(s + 0x3F0);
        const u32 tmp = e.local(16);
        const u32 vp = call_i(e, vfn(e, pl, 0x34), pl, {tmp});
        const float vx = fbits(x87_fcopy(e.r32(vp))), vy = fbits(x87_fcopy(e.r32(vp + 4))),
                    vz = fbits(x87_fcopy(e.r32(vp + 8)));
        const float yy = vy * vy;
        const float xx = vx * vx;
        const R s1 = (R)yy + (R)xx;
        const float zz = vz * vz;
        const float sum = (float)(s1 + (R)zz);
        const float len = (float)std::sqrt((double)sum);
        const float inv = len > 0.0f ? (float)((R)1.0 / (R)len) : 0.0f;
        const float nx = inv * vx, ny = vy * inv, nz = inv * vz;
        const u32 P = s + 0x4EC;
        e.wf(s + 0x4F0, 0.0f);
        e.wf(P, nz);
        e.wf(s + 0x4F4, -nx);
        const u32 ub = x87_fcopy(bitsf(u));
        const float r1 = call_f(e, F_RANDOM, 1u, {ub ^ 0x80000000u, ub});
        {
            const float p0 = e.rf(P) * r1, p1 = e.rf(P + 4) * r1, p2 = r1 * e.rf(P + 8);
            e.wf(P, p0);
            e.wf(P + 4, p1);
            e.wf(P + 8, p2);
        }
        const float hi = (float)((R)u * (R)0.30000001192092896);
        const float lo = (float)((R)(-u) * (R)0.5);
        const float r2 = call_f(e, F_RANDOM, 1u, {bitsf(lo), bitsf(hi)});
        {
            const float q0 = r2 * nx, q1 = ny * r2, q2 = r2 * nz;
            e.wf(P, q0 + e.rf(P));
            e.wf(P + 4, e.rf(P + 4) + q1);
            e.wf(P + 8, e.rf(P + 8) + q2);
        }
        pose_refresh(e, b);
        const u32 pr = call_i(e, vfn(e, b, 0x108), b, {});
        if ((call_i(e, vfn(e, b, 0x5C), b, {0x33u}) & 0xFF) != 0 && e.rf(e.r32(b + 0x314) + 0xE0) <= 0.0f) {
            e.wf(D + 8, 1.0f);
            e.wf(D + 4, 1.0f);
            e.wf(D, 1.0f);
            e.wf(s + 0x4F4, 0.0f);
            e.wf(s + 0x4F0, 0.0f);
            e.wf(P, 0.0f);
        }
        const R diff = (R)e.rf(G_NOW) - (R)e.rf(s + 0x480);
        if (diff > (R)0.30000001192092896) e.w32(s + 0x480, e.r32(G_NOW));
        else e.w8(pr + 0x45, 0);
        call_v(e, vfn(e, pr, 0x34), pr, {D, P});
        const u32 gc = e.r32(s + 0x3F4);
        pose_refresh(e, s);
        {
            const float k = e.rf(gc + 0xDC);
            const float q0 = k * e.rf(s + 0xDC), q1 = e.rf(s + 0xE0) * k, q2 = k * e.rf(s + 0xE4);
            e.wf(pr + 8, q0 + e.rf(pr + 8));
            e.wf(pr + 0xC, q1 + e.rf(pr + 0xC));
            e.wf(pr + 0x10, e.rf(pr + 0x10) + q2);
        }
        const u32 bomb = e.r32(pr + 0xCC);
        call_v(e, F_BOMB_SET_VISIBLE, bomb, {1u});
        e.w16(s + 0x49A, e.r16(bomb + 0x174));
        e.w32(s + 0x49C, e.r32(bomb + 0x460));
        pose_refresh(e, bomb);
        for (u32 i = 0; i < 0x40; i += 4) fcopy(e, s + 0x4A0 + i, bomb + 0xCC + i);
        for (u32 i = 0; i < 0xC; i += 4) fcopy(e, s + 0x4E0 + i, bomb + 0x318 + i);
        if (e.r8(s + 0x4F8) != 0 && (call_i(e, vfn(e, b, 0x5C), b, {0x31u}) & 0xFF) != 0) {
            const u32 Q = e.local(16);
            e.w32(Q, x87_fcopy(e.r32(s + 0x4FC)));
            e.w32(Q + 4, e.r32(s + 0x500));
            e.w32(Q + 8, x87_fcopy(e.r32(s + 0x504)));
            const double ra = call_d(e, F_RANDOM, 0u, {bitsf(-50.0f), bitsf(50.0f)});
            e.wf(Q, (float)((R)ra + (R)e.rf(Q)));
            const double rb = call_d(e, F_RANDOM, 0u, {bitsf(-50.0f), bitsf(50.0f)});
            e.wf(Q + 8, (float)((R)rb + (R)e.rf(Q + 8)));
            call_v(e, F_PARA_SET_LANDING, b, {Q});
            const float m = e.rf(s + 0x494);
            const float q0 = e.rf(s + 0x508) * m, q1 = e.rf(s + 0x50C) * m, q2 = m * e.rf(s + 0x510);
            e.wf(s + 0x4FC, q0 + e.rf(s + 0x4FC));
            e.wf(s + 0x500, e.rf(s + 0x500) + q1);
            e.wf(s + 0x504, q2 + e.rf(s + 0x504));
        }
        e.w32(pr + 0x1C, e.r32(e.r32(s + 0x3F0) + 0x1B0));
        const u32 g = e.r32(G_GAME);
        if (e.r32(g + 0x1FE4) == 0 && e.r32(G_PLAYER) != 0) {
            const u32 cam = e.r32(g + 0x1ED4);
            if (cam != 0 && (call_i(e, vfn(e, cam, 0x5C), cam, {0x4Eu}) & 0xFF) != 0) {
                const u32 p = e.r32(G_PLAYER);
                if ((call_i(e, vfn(e, p, 0x5C), p, {0x18u}) & 0xFF) != 0) {
                    const u32 p2 = e.r32(G_PLAYER);
                    const i32 n = (i32)e.r32(p2 + 0x3CC);
                    if (n > 0) {
                        const u32 want = e.r32(pr + 0xAC);
                        for (i32 i = 0; i < n; ++i) {
                            const u32 v = (u32)i <= 4 ? e.r32(p2 + 0x3D0 + 4 * (u32)i) : 0u;
                            if (want == v) {
                                e.w32(pr + 0x1C, 0);
                                break;
                            }
                        }
                    }
                } else if (e.r32(pr + 0xAC) == e.r32(G_PLAYER)) {
                    e.w32(pr + 0x1C, 0);
                }
            }
        }
        call_v(e, F_OWNER_REGISTER_PROJ, e.r32(s + 0x3F0), {pr});
        pose_refresh(e, b);
        if ((i32)e.r32(s + 0x484) > 0) call_v(e, vfn(e, s, 0x224), s, {});
        else e.w8(s + 0x4F8, 0);
    }
    u32 a = call_i(e, F_ENTITY_ANCESTOR, s, {1u});
    if ((call_i(e, vfn(e, a, 0x5C), a, {0xFu}) & 0xFF) != 0) {
        a = call_i(e, F_ENTITY_ANCESTOR, s, {1u});
        call_v(e, F_WARNMGR_DISPATCH, e.r32(G_WARNMGR), {e.r32(a + 0x9D4)});
    }
    a = call_i(e, F_ENTITY_ANCESTOR, s, {1u});
    if ((call_i(e, vfn(e, a, 0x5C), a, {0xFu}) & 0xFF) != 0) {
        a = call_i(e, F_ENTITY_ANCESTOR, s, {1u});
        const float old = fbits(x87_fcopy(e.r32(a + 0xE8C)));
        const u32 c = e.r32(a + 0x9D4);
        e.wf(a + 0xE8C, 0.0f);
        const float d = e.rf(G_NOW) - old;
        if (e.r32(c + 0x3D0) == a && e.r32(a + 0x1B0) > 7 && d > 0.0f && old > 0.0f)
            call_v(e, F_SCORING_DROP_INTERVAL, e.r32(e.r32(G_GAME) + 0x21A0), {e.r32(a + 0xE90), a, bitsf(d)});
    }
    fcopy(e, s + 0x490, s + 0x48C);
    e.local_release(mk);
}
template <class E> inline void mbomb_platform_drop_6e4d50(E& e, u32 s, u32 a1, u32 a2, u32 a3) {
    if (pc_mode() == PC53) mbomb_drop_t<double>(e, s, a1, a2, a3);
    else mbomb_drop_t<float>(e, s, a1, a2, a3);
}

// ------------------------------------------------------------------ 0x6E56F0 BSP_MBombPlatform_Tick (fn 223)
// thiscall(plat, float dt; ret 4). SEH maxState 1, nTryBlocks 0. dt giu nguyen bit (fld/fstp: SNaN -> QNaN).
template <class E> inline void mbomb_platform_tick_6e56f0(E& e, u32 s, u32 dtb) {
    const u32 dq = x87_fcopy(dtb);
    const float dt = fbits(dtb);
    call_v(e, F_GUN_FIXED_STEP_TICK, s, {dq});
    const u32 p = e.r32(s + 0xE0);
    if (p == 0 || e.r8(p + 0x5C) == 0 || e.r8(p + 0x5D) != 0 || e.r8(p + 0x60) != 0 || e.r8(p + 0x5E) != 0) return;
    for (u32 n = e.r32(s - 0x2C8); n != 0; n = e.r32(n + 0x44))
        if ((call_i(e, vfn(e, n, 0x5C), n, {0x31u}) & 0xFF) != 0) call_v(e, F_BOMB_SET_VISIBLE, n, {0u});
    const float x = e.rf(s + 0x184);
    if (x > -1.0f) e.wf(s + 0x184, x - dt);
    const u32 pl = e.r32(s + 0xE0);
    const u32 ent = s - 0x310;
    if ((call_i(e, vfn(e, pl, 0x1E4), pl, {}) & 0xFF) != 0) call_v(e, vfn(e, ent, 0x204), ent, {dq});
    if (e.r8(s + 0x188) == 0 || !(dt > 0.0f) || !(0.0f > e.rf(s + 0x184))) return;
    if ((call_i(e, vfn(e, ent, 0x1D0), ent, {1u}) & 0xFF) != 0) {
        u32 ok;
        const u32 c = e.r32(s + 0xE0);
        if (c != 0 && (call_i(e, vfn(e, c, 0x5C), c, {0xFu}) & 0xFF) != 0) {
            const u32 slot = call_i(e, F_REFPTR_ARRAY_AT_GROW, e.r32(e.r32(s + 0xE0) + 0x538) + 0x94, {e.r32(s + 0x7C)});
            ok = call_i(e, F_PLANE_DROP_ATT_GATE, e.r32(s + 0xE0), {(u32)e.r8(e.r32(slot) + 0xE)});
        } else {
            const u32 a = e.r32(e.r32(s + 0xE8) + 0x34);
            const u32 c2 = e.r32(s + 0xE0);
            ok = call_i(e, vfn(e, c2, 0x1E8), c2, {a});
            e.w8(s + 0x188, 0);
        }
        if ((ok & 0xFF) != 0) {
            const u32 mk = e.local_mark();
            const u32 m = e.local(0x30);
            const u32 msg = call_i(e, F_GUNFIRE_MSG_CTOR, m, {0u});
            call_v(e, F_SESSION_ROUTE, ent, {msg, 1u, 0u});
            fcopy(e, s + 0x184, e.r32(s + 0xE4) + 0xE0);
            e.local_release(mk);
        }
    } else if (e.r8(s + 0xA8) != 0 || (i32)e.r32(s + 0x174) <= 0) {
        e.w8(s + 0x188, 0);
    }
}

// ------------------------------------------------------------------ 0x6E1F00 BSP_BombRack_DropCone (fn 224)
// thiscall(t = entity + 310h, V3* scale, V3* a2; ret 8). Quirk exe: mau nuoc tai (x, y) nhu 0x6E2E10.
template <class R, class E> inline void bombrack_drop_cone_t(E& e, u32 t, u32 sc, u32 a2) {
    const u32 ent = t - 0x310;
    pose_refresh(e, ent);
    const u32 mk = e.local_mark();
    const u32 M = e.local(64);
    for (u32 i = 0; i < 0x40; i += 4) e.w32(M + i, e.r32(ent + 0xCC + i));
    const u32 anc = call_i(e, F_FIND_ANCESTOR_KIND, ent, {5u});
    if (anc != 0) {
        call_v(e, vfn(e, ent, 0x190), ent, {anc, M});
        fcopy(e, t + 0x38, a2);
        fcopy(e, t + 0x3C, a2 + 4);
        fcopy(e, t + 0x40, a2 + 8);
        e.wf(t + 0x3C, 0.0f);
    }
    for (u32 i = 0; i < 0x40; i += 4) fcopy(e, ent + 0x74 + i, M + i);   // 0x4134F0
    const u32 p = e.r32(t + 0x154);
    if (p != 0) call_v(e, F_NODE_SET_PARENT, e.r32(p + 0xC), {0u});
    call_v(e, vfn(e, ent, 0xAC), ent, {0u});
    e.w8(t + 0x148, 1);
    u32 n = e.r32(ent + 0x48);
    e.w8(ent + 0xC8, 0);
    e.w8(ent + 0x10C, 0);
    for (; n != 0; n = e.r32(n + 0x44)) call_v(e, F_SCENE_INVALIDATE_POSE, n, {});
    const float sx = e.rf(sc), sy = e.rf(sc + 4), sz = e.rf(sc + 8);
    if (!(sx == 1.0f && sy == 1.0f && sz == 1.0f)) {
        const R x = (R)e.rf(t + 8), y = (R)e.rf(t + 0xC), z = (R)e.rf(t + 0x10);
        const float sq = (float)((y * y + x * x) + z * z);
        const float len = (double)sq > 1e-10 ? (float)std::sqrt((double)sq) : 0.0f;
        const u32 m = ent + 0x74;
        const float z0 = e.rf(m + 0x20) * sz, z1 = e.rf(m + 0x24) * sz, z2 = sz * e.rf(m + 0x28);
        const float Z0 = z0 * len, Z1 = z1 * len, Z2 = z2 * len;
        const float y0 = sy * e.rf(m + 0x10), y1 = e.rf(m + 0x14) * sy, y2 = sy * e.rf(m + 0x18);
        const float Y0 = y0 * len, Y1 = y1 * len, Y2 = y2 * len;
        const float x0 = sx * e.rf(m), x1 = e.rf(m + 4) * sx, x2 = sx * e.rf(m + 8);
        const float X0 = x0 * len, X1 = x1 * len, X2 = len * x2;
        const float s0 = X0 + Y0, s1 = X1 + Y1, s2 = X2 + Y2;
        e.wf(t + 8, s0 + Z0);
        e.wf(t + 0xC, s1 + Z1);
        e.wf(t + 0x10, s2 + Z2);
    }
    call_v(e, vfn(e, t, 0x3C), t, {});
    pose_refresh(e, ent);
    const double h = call_d(e, F_WATER_HEIGHT, e.r32(e.r32(G_GAME) + 0x19F0),
                            {x87_fcopy(e.r32(ent + 0xFC)), x87_fcopy(e.r32(ent + 0x100))});
    if ((double)e.rf(ent + 0x100) > h) {
        const u32 f = vfn(e, t, 0x24);
        e.w8(t + 0x44, 1);
        call_v(e, f, t, {0u});
    } else {
        const u32 f = vfn(e, t, 0x28);
        e.w8(t + 0x44, 0);
        call_v(e, f, t, {0u});
    }
    call_v(e, vfn(e, t + 0xD4, 0xC), t + 0xD4, {});
    e.local_release(mk);
}
template <class E> inline void bombrack_drop_cone_6e1f00(E& e, u32 t, u32 sc, u32 a2) {
    if (pc_mode() == PC53) bombrack_drop_cone_t<double>(e, t, sc, a2);
    else bombrack_drop_cone_t<float>(e, t, sc, a2);
}

// ------------------------------------------------------------------ 0x857780 BSP_TorpedoProjectile_Activate (fn 225)
// thiscall(torp). SEH maxState 2, nTryBlocks 0. Goi 0x6E2E10 (fn 221) 1 hoac 2 lan; tham so chay mac dinh; doc trang
// thai Lua (kieu 3) hoac swimdepth tu save kieu 2; diem "bubor" cua tai nguyen -> [33Ch..344h].
template <class E> inline void torpedo_projectile_activate_857780(E& e, u32 s) {
    call_v(e, F_BOMB_ACTIVATE, s, {});
    pose_refresh(e, s);
    for (u32 i = 0; i < 0xC; i += 4) fcopy(e, s + 0x48C + i, s + 0xFC + i);
    const u32 ok = call_i(e, F_VEC3_ALL_ABS_LESS, s + 0x48C, {bitsf(torpedo_world_bound())}) & 0xFF;   // ours [scale_fire] big_map: 250 km
    const float ay = fbits(e.r32(s + 0x490) & 0x7FFFFFFFu);
    const u32 lt = (1700.0 > (double)ay) ? 1u : 0u;
    if ((ok & lt) == 0) call_v(e, F_BOMB_ACTIVATE, s, {});
    const u8 flag = e.r8(s + 0x354);
    const float t = e.rf(e.r32(s + 0x314) + 0xE4);
    e.w32(s + 0x474, ::game::exe::floatBits(0.5999994f));
    e.w32(s + 0x478, 0x40400003u);
    e.wf(s + 0x470, (float)((double)t * 0.5999994277954102));
    e.w32(s + 0x480, ::game::exe::floatBits(15.0f));
    e.w32(s + 0x484, ::game::exe::floatBits(15.0f));
    e.w32(s + 0x4A0, 0);
    if (flag == 0) {
        const u32 o = s + 0x310;
        call_v(e, vfn(e, o, 0x20), o, {bitsf(0.25f)});
    } else {
        e.w8(s + 0x49C, 1);
    }
    const u32 mk = e.local_mark();
    const u32 sv = e.r32(s + 0xC0);
    if (sv != 0) {
        const u32 k = e.r32(sv + 4);
        if (k == 2) {
            e.w32(s + 0x47C, e.r32(e.r32(sv + 8) + 0x124));
        } else if (k == 3) {
            const u32 rdr = e.local(0x20);
            lua_reader_open(e, s, rdr);
            call_v(e, X_LUA_READER_ENTER_KEY, rdr, {0u, ::game::exe::var::text::torpedo_D0C350});   // "_torpedo"
            static constexpr u32 kf[8][2] = {{::game::exe::var::text::heading, 0x46C}, {::game::exe::var::text::swimdepth, 0x47C}, {::game::exe::var::text::accel, 0x470}, {::game::exe::var::text::dragfront, 0x474},
                                         {::game::exe::var::text::dragside, 0x478}, {::game::exe::var::text::swimdepth, 0x47C}, {::game::exe::var::text::depthsmoothrate, 0x480}, {::game::exe::var::text::waverate, 0x484}};
            for (int i = 0; i < 8; ++i) call_v(e, X_LUA_READER_READ_FIELD, rdr, {0u, kf[i][0], 2u, s + kf[i][1]});
            call_v(e, X_LUA_READER_LEAVE_KEY, rdr, {});
            call_v(e, X_LUA_READER_DESTROY, rdr, {});
        }
    }
    const u32 str = e.local(0x20);   // std::string MSVC9: +4 buf/ptr, +14h size, +18h cap
    e.w32(str + 0x18, 15);
    e.w32(str + 0x14, 0);
    e.w8(str + 4, 0);
    call_v(e, F_CHARSTR_ASSIGN_COUNTED, str, {::game::exe::var::text::bubor, 5u});   // "bubor"
    const u32 grp = call_i(e, F_RES_LOOKUP_POINT_GROUP, e.r32(e.r32(s + 0x314) + 0xA8), {str, 0u});
    if (e.r32(str + 0x18) >= 0x10) call_v(e, F_CRT_FREE, 0, {e.r32(str + 4)});
    e.w32(str + 0x18, 15);
    e.w32(str + 0x14, 0);
    e.w8(str + 4, 0);
    if (grp != 0) {
        const u32 bg = e.r32(grp + 0x48);
        if (bg != 0 && vec_count(bg, e.r32(grp + 0x4C), 12) > 0) {
            // (exe kiem lai begin/size -> _invalid_parameter 0xBF6713: khong toi duoc)
            for (u32 i = 0; i < 0xC; i += 4) fcopy(e, s + 0x33C + i, bg + i);
        }
    }
    pose_refresh(e, s);
    for (u32 i = 0; i < 0xC; i += 4) fcopy(e, s + 0x48C + i, s + 0xFC + i);
    for (u32 i = 0; i < 0xC; i += 4) fcopy(e, s + 0x48C + i, s + 0x48C + i);
    e.local_release(mk);
}

// ------------------------------------------------------------------ 0x6FAD70 BSP_ConvexObject_ReadPayload (fn 226)
// thiscall(o, node; ret 4). Doc mang (32 byte/ban ghi) -> V3 tam (new[] n*12, tran -> -1), xoa cac mang tam
// (vector-delete: cookie [p-4] != 0 -> p->vt[0](3), khong -> free(p-4)), bounds, tru tam, ConvexHull_Replace.
template <class E> inline void vec_delete_cookie(E& e, u32 p) {
    if (p == 0) return;
    if (e.r32(p - 4) != 0) call_v(e, vfn(e, p, 0), p, {3u});
    else call_v(e, F_CRT_FREE2, 0, {p - 4});
}
template <class E> inline void convex_read_payload_6fad70(E& e, u32 o, u32 node) {
    if (call_i(e, F_SNODE_CONTROL_WORD, node, {}) >= 0xCu) e.w32(o + 8, call_i(e, F_SNODE_SKIP_U32, node, {}));
    const u32 mk = e.local_mark();
    const u32 cnt = e.local(4), L10 = e.local(4), L18 = e.local(4), Lc = e.local(4), L14 = e.local(4), L8 = e.local(4),
              L4 = e.local(4);
    call_fc(e, F_CONVEX_READ_A, node, L10, {cnt}, RET_VOID);
    call_fc(e, F_CONVEX_READ_B, node, L18, {Lc}, RET_VOID);
    call_fc(e, F_CONVEX_READ_REC14, node, L14, {L8}, RET_VOID);
    vec_delete_cookie(e, e.r32(L18));
    call_v(e, F_CRT_FREE2, 0, {e.r32(L14)});
    call_fc(e, F_CONVEX_READ_VEC3, node, L14, {L4}, RET_VOID);
    call_v(e, F_CRT_FREE2, 0, {e.r32(L14)});
    const u32 n = e.r32(cnt);
    const uint64_t bytes = (uint64_t)n * 12u;
    const u32 sz = (bytes >> 32) != 0 ? 0xFFFFFFFFu : (u32)bytes;
    const u32 buf = call_i(e, F_CRT_NEW, 0, {sz});
    const u32 src = e.r32(L10);
    for (i32 i = 0; i < (i32)n; ++i) {
        fcopy(e, buf + 12 * (u32)i, src + 32 * (u32)i + 4);
        fcopy(e, buf + 12 * (u32)i + 4, src + 32 * (u32)i + 8);
        fcopy(e, buf + 12 * (u32)i + 8, src + 32 * (u32)i + 0xC);
    }
    vec_delete_cookie(e, src);
    call_v(e, F_CONVEX_BOUNDS, o, {buf, n});
    for (i32 i = 0; i < (i32)n; ++i) {
        const u32 p = buf + 12 * (u32)i;
        e.wf(p, e.rf(p) - e.rf(o + 0x14));
        e.wf(p + 4, e.rf(p + 4) - e.rf(o + 0x18));
        e.wf(p + 8, e.rf(p + 8) - e.rf(o + 0x1C));
    }
    call_v(e, F_CONVEX_HULL_REPLACE, o + 0xC, {n, buf});
    call_v(e, F_CRT_FREE2, 0, {buf});
    e.local_release(mk);
}

// ------------------------------------------------------------------ 0x6FE160 BSP_MSTGun_RingMuzzleOrigin (fn 227)
// thiscall(gun, V3* out, V3* org; ret 8) -> eax = out. M = LookAt(0, org, up {0,1,0}); T = M^T;
// goc = [44Ch] * 2pi / so nong ([3F4h]+98h: vector 12 byte); r = [[3F4h]+D0h];
// out = (org + cos*r*T.row0) + sin*r*T.row1 (tung phep FSTP dword).
template <class R, class E> inline u32 mst_ring_muzzle_t(E& e, u32 g, u32 out, u32 org) {
    const u32 mk = e.local_mark();
    const u32 M = e.local(64), eye = e.local(16);
    e.wf(eye, 0.0f);
    e.wf(eye + 4, 0.0f);
    e.wf(eye + 8, 0.0f);
    call_fc(e, F_MATRIX_LOOK_AT, M, eye, {org, bitsf(0.0f), bitsf(1.0f), bitsf(0.0f)}, RET_VOID);
    auto T = [&](int r, int c) { return e.rf(M + 4 * (u32)(c * 4 + r)); };
    const u32 v = e.r32(g + 0x3F4) + 0x98;
    const u32 bg = e.r32(v + 4);
    const i32 n = bg == 0 ? 0 : vec_count(bg, e.r32(v + 8), 12);
    const R q = (R)(i32)e.r32(g + 0x44C) * (R)6.2831854820251465;
    const float a = (float)(q / (R)n);
    const float s = (float)std::sin((double)a);
    const float r = e.rf(e.r32(g + 0x3F4) + 0xD0);
    const float A0 = T(1, 0) * s, A1 = T(1, 1) * s, A2 = s * T(1, 2);
    const float U0 = A0 * r, U1 = A1 * r, U2 = r * A2;
    const float c = (float)std::cos((double)a);
    const float B0 = T(0, 0) * c, B1 = T(0, 1) * c, B2 = c * T(0, 2);
    const float r2 = e.rf(e.r32(g + 0x3F4) + 0xD0);
    const float V0 = B0 * r2, V1 = B1 * r2, V2 = r2 * B2;
    const float W0 = e.rf(org) + V0, W1 = e.rf(org + 4) + V1, W2 = e.rf(org + 8) + V2;
    e.wf(out, W0 + U0);
    e.wf(out + 4, W1 + U1);
    e.wf(out + 8, W2 + U2);
    e.local_release(mk);
    return out;
}
template <class E> inline u32 mst_ring_muzzle_origin_6fe160(E& e, u32 g, u32 out, u32 org) {
    return pc_mode() == PC53 ? mst_ring_muzzle_t<double>(e, g, out, org) : mst_ring_muzzle_t<float>(e, g, out, org);
}

// ------------------------------------------------------------------ dieu phoi harness (fn 217..227)
template <class E>
inline int weapon_call_more5(int fn, E& e, u32 self, const u32* a, int n, u32* eax, float* st0) {
    (void)st0;
    auto U = [&](int i) { return i < n ? a[i] : 0u; };
    switch (fn) {
    case 217: bullet_class_read_lua_6e8770(e, self, U(0)); return 0;
    case 218: bullet_class_destruct_6e9e80(e, self); return 0;
    case 219: bulletbase_read_state_6e7850(e, self, U(0)); return 0;
    case 220: bulletbase_write_state_6e6e80(e, self, U(0)); return 0;
    case 221: bomb_projectile_activate_6e2e10(e, self); return 0;
    case 222: mbomb_platform_drop_6e4d50(e, self, U(0), U(1), U(2)); return 0;
    case 223: mbomb_platform_tick_6e56f0(e, self, U(0)); return 0;
    case 224: bombrack_drop_cone_6e1f00(e, self, U(0), U(1)); return 0;
    case 225: torpedo_projectile_activate_857780(e, self); return 0;
    case 226: convex_read_payload_6fad70(e, self, U(0)); return 0;
    case 227: *eax = mst_ring_muzzle_origin_6fe160(e, self, U(0), U(1)); return 0;
    default: return 1;
    }
}

}}  // namespace weapon::w5f
