// mr_rules5_misc_a.h - mission_rules turn 5 part "misc_a" (port_mission_rules_1211 luot 5, 11/12/2026). CHUA THU trong game.
// Translated from the capstone listings asm/00884fc0_*, 00885a70_*, 00886840_*, 00888f30_*, 007ffb50_*, 00800160_*,
// 0083b120_*, 008d78d0_*, 00cdeec0_*, 00a77f80_* (bsp_vanilla.exe == bsp_hybrid.exe bytes).
// Same rules as mr_rules.h..4: template<class E>, children stay in the exe (e.call in exe order with exe arguments).
// No x87 arithmetic here: only FLD/FSTP dword copies (x87copy: sNaN -> quiet) and SSE cvtsi2ss. Exe SEH frames are
// not rebuilt.
//
// MissionLuaVariant (vtable D0E6F4): +4 type (0 number, 1 string, 5 map), +8 value (float / NativeString* / map*),
// +C, +10 zeroed by the ctors. Map = std::map {+4 head}; node +C key, +1C value variant.
// Key object (arg 0 of 885A70): +0 kind (0 = integer index at +C, 1 = name through 781540 CopyName).
#pragma once
#include "mr_rules.h"

namespace mr {

// ------------------------------------------------------------------ exe addresses (capstone / PE)
constexpr u32 MA_VARIANT_VT = ::game::exe::var::rdata::rdata_D0E6F4;     // MissionLuaVariant vtable
constexpr u32 MA_S_EMPTY = ::game::exe::var::data::data_F87904;        // "" used when a NativeString ptr is null
constexpr u32 MA_S_EMPTY2 = ::game::exe::var::strings::empty;       // "" (DialogChannelRecord ctor)
constexpr u32 MA_ALLOC_LINK = ::game::exe::fn::script::BSP_MissionLuaVariant_AllocateLinkRecord;     // MissionLuaVariant_AllocateLinkRecord (map head), ret 0 -> eax
constexpr u32 MA_TREE_ERASE = ::game::exe::fn::other::fn_6EE960;     // std::_Tree erase(out, first{c,n}, last{c,n}), ret 14h
constexpr u32 MA_TREE_COPY = ::game::exe::fn::other::fn_781890;      // map copy from src, ret 4
constexpr u32 MA_SCOPE_IDX = ::game::exe::fn::other::BSP_ReconTableScope_ConstructIndexed;      // ReconTableScope_ConstructIndexed(table, index), ret 8
constexpr u32 MA_SCOPE_NAME = ::game::exe::fn::other::BSP_ReconTableScope_ConstructNamed;     // ReconTableScope_ConstructNamed(table, name), ret 8
constexpr u32 MA_ADVANCE = ::game::exe::fn::script::BSP_MissionLuaVariant_AdvancePair;        // MissionLuaVariant_AdvancePair (map iterator ++), ecx = &it, ret 0
constexpr u32 MA_SETTOP = ::game::exe::fn::other::fn_A673E0;         // lua_settop fastcall (ecx = L, edx = -2), ret 0
constexpr u32 MA_COPYNAME = ::game::exe::fn::other::BSP_NetTableSyncEntity_CopyName;       // key CopyName(NativeString* out) -> out, ret 4
constexpr u32 MA_SET_NS = ::game::exe::fn::script::LuaTable_SetNumberString;         // LuaTable_SetNumberString(float key, char* v), ret 8
constexpr u32 MA_SET_SS = ::game::exe::fn::script::LuaTable_SetStringString;         // LuaTable_SetStringString(char* key, char* v), ret 8
constexpr u32 MA_SET_NN = ::game::exe::fn::script::LuaTable_SetNumberNumber;         // LuaTable_SetNumberNumber(float key, float v), ret 8
constexpr u32 MA_SET_SN = ::game::exe::fn::script::LuaTable_SetStringNumber;         // LuaTable_SetStringNumber(char* key, float v), ret 8
constexpr u32 MA_MSG_BASE = ::game::exe::fn::message::construct;       // SessionMessage_ConstructBase(type), ret 4
constexpr u32 MA_POSMSG_VT = ::game::exe::var::planes::turnMessage;      // position message vtable
constexpr u32 MA_RACE_FIRST = ::game::exe::var::data::data_F87464;     // vector<RaceRecord*> {F87460 obj: +4 first, +8 last}
constexpr u32 MA_RACE_LAST = ::game::exe::var::data::data_F87468;
constexpr u32 MA_RACE_VEC = ::game::exe::var::data::data_F87460;
constexpr u32 MA_RACE_RESIZE = ::game::exe::fn::other::BSP_RacePointerTable_Resize;    // RacePointerTable_Resize(n, fill), ret 8
constexpr u32 MA_RACE_VT = ::game::exe::var::rdata::rdata_D08D20;        // RaceRecord vtable (+4 Load(LuaObject*))
constexpr u32 MA_S_RACE_FILE = ::game::exe::var::text::Scripts_datatables_Races_lua;    // script name (0x1C chars + NUL)
constexpr u32 MA_S_RACE_TABLE = ::game::exe::var::text::Races;   // global table name
constexpr u32 MA_STRICMP = ::game::exe::fn::other::stricmp;        // _stricmp (cdecl)
constexpr u32 MA_LSO_CTOR = ::game::exe::fn::mission::constructScripts;       // LuaStateOwner_Construct, ret 0
constexpr u32 MA_LSO_OPEN = ::game::exe::fn::mission::openScripts;       // LuaStateOwner_Open(1), ret 4
constexpr u32 MA_LSO_RUN = ::game::exe::fn::mission::runFile;        // LuaStateOwner_RunScriptWithOverrides(NativeString*, 0), ret 8
constexpr u32 MA_LSO_GLOBALS = ::game::exe::fn::lua::globals;    // LuaStateOwner_GetGlobals(out), ret 4
constexpr u32 MA_LSO_CLOSE = ::game::exe::fn::mission::endScripts;      // LuaStateOwner dtor, ret 0
constexpr u32 MA_LO_BYNAME = ::game::exe::fn::lua::byName;      // LuaObject_GetByName(out, name), ret 8
constexpr u32 MA_LO_CTOR = ::game::exe::fn::luaObject::construct;        // LuaObject_Construct, ret 0
constexpr u32 MA_LO_FIRST = ::game::exe::fn::mission::firstPair;       // LuaObject_IterateFirst(key, value), ret 8
constexpr u32 MA_LO_NEXT = ::game::exe::fn::mission::nextPair;        // LuaObject_IterateNext(key, value), ret 8
constexpr u32 MA_LO_UNBOUND = ::game::exe::fn::mission::pairsOver;     // LuaObject_IsUnbound(key) -> al, ret 4
constexpr u32 MA_LO_GETINT = ::game::exe::fn::scriptArgs::toInteger;      // LuaObject_GetInteger -> eax, ret 0
constexpr u32 MA_LO_DTOR = ::game::exe::fn::lua::end;        // LuaObject_Destruct, ret 0
constexpr u32 MA_IAT_DEC = ::game::exe::var::imports::interlockedDecrement;        // [IAT] InterlockedDecrement (stdcall)
constexpr u32 MA_CREC_DTOR = ::game::exe::fn::other::BSP_CountedRecord_Destruct;      // CountedRecord_Destruct (element 30h), ret 0
constexpr u32 MA_EH_VEC_DTOR = ::game::exe::fn::other::fn_BF7C6E;    // `eh vector destructor iterator'(p, size, count, dtor), ret 10h
constexpr u32 MA_PTRARR_RESIZE = ::game::exe::fn::other::BSP_CountedPtrArray_Resize;  // CountedPtrArray_Resize(n), ret 4
constexpr u32 MA_FREE2 = ::game::exe::fn::crt::free;          // free thunk (jmp BF65AC), cdecl - called through its own address
constexpr u32 MA_DESTROY_RANGE = ::game::exe::fn::mission::fn_421470;  // ecx = first, edx = last, (vec*, owner), ret 8
constexpr u32 MA_GS_RELEASE_INPUT = ::game::exe::fn::camera_and_input::GameSettings_ReleaseInputSettings;   // GameSettings_ReleaseInputSettings, ret 0
constexpr u32 MA_STRVEC_RESIZE = ::game::exe::fn::stringArray::resize;  // NativeStringVector_Resize(n), ret 4
constexpr u32 MA_GAMESETTINGS = ::game::exe::var::settingsObject;   // static GameSettings (ecx of CDEEC0)

// NativeString block release: pool = GetSingleton(); pool->ReturnBlock(ptr, len + 1, 1)
template <class E>
inline void ma_pool_free(E& e, u32 p, u32 len) {
    const u32 pool = call_i(e, G_POOL_GET, 0, {});
    call_v(e, G_POOL_RET, pool, {p, len + 1, 1});
}
// local NativeString filled by CopyName(ecx = key, &out) -> returned ptr; name = [ret+4] or "" (F87904)
template <class E>
inline u32 ma_copy_name(E& e, u32 key, u32 out) {
    const u32 r = call_i(e, MA_COPYNAME, key, {out});
    const u32 p = e.r32(r + 4);
    return p ? p : MA_S_EMPTY;
}
// local NativeString {len, ptr} dtor (the exe reads the local, not CopyName's return)
template <class E>
inline void ma_free_local_str(E& e, u32 s) {
    if (e.r32(s + 4)) ma_pool_free(e, e.r32(s + 4), e.r32(s));
}

// 00884FC0 MissionLuaVariant ctor(const NativeString* src) ret 4 -> eax = self. type 1, value = new NativeString copy.
template <class E>
u32 ma_variant_ctor_string_884fc0(E& e, u32 s, u32 src) {
    e.w32(s, MA_VARIANT_VT);
    e.w32(s + 4, 1);
    e.w32(s + 0xC, 0);
    e.w32(s + 0x10, 0);
    const u32 p = call_i(e, G_NEW, 0, {8});
    if (p == 0) {
        e.w32(s + 8, 0);
        return s;
    }
    e.w32(p, 0);
    e.w32(p + 4, 0);
    if (p != src) {
        call_v(e, G_STR_RESIZE, p, {e.r32(src), 1});
        if (e.r32(src) != 0) call_v(e, G_MEMCPY, 0, {e.r32(p + 4), e.r32(src + 4), e.r32(p)});
    }
    e.w32(s + 8, p);
    return s;
}

// 00886840 MissionLuaVariant ctor(const map* src) ret 4 -> eax = self. type 5, value = new map {+4 head, +8 size}
// (head from 6EDEA0: +31 = 1 (nil), left / parent / right = head); src != map -> erase(all) then copy from src.
template <class E>
u32 ma_variant_ctor_map_886840(E& e, u32 s, u32 src) {
    e.w32(s, MA_VARIANT_VT);
    e.w32(s + 4, 5);
    e.w32(s + 0xC, 0);
    e.w32(s + 0x10, 0);
    u32 m = call_i(e, G_NEW, 0, {0xC});
    if (m != 0) {
        const u32 h = call_i(e, MA_ALLOC_LINK, m, {});
        e.w32(m + 4, h);
        e.w8(h + 0x31, 1);
        e.w32(e.r32(m + 4) + 4, e.r32(m + 4));
        e.w32(e.r32(m + 4), e.r32(m + 4));
        e.w32(e.r32(m + 4) + 8, e.r32(m + 4));
        e.w32(m + 8, 0);
    }
    e.w32(s + 8, m);
    if (m != src) {
        const u32 mk = e.local_mark();
        const u32 out = e.local(8);
        const u32 h = e.r32(m + 4);
        call_v(e, MA_TREE_ERASE, m, {out, m, e.r32(h), m, h});
        call_v(e, MA_TREE_COPY, m, {src});
        e.local_release(mk);
    }
    return s;
}

// 00885A70 MissionLuaVariant_StoreInTable(key*, LuaTable* table) ret 8 (ecx = variant). Map values recurse into the
// same function (exe: call 885A70; port: direct call) with the SAME table argument after a ReconTableScope was built
// (scope +4 -> +4 = lua_State, settop(-2) at the end; the scope has no dtor).
template <class E>
void ma_variant_store_885a70(E& e, u32 s, u32 key, u32 table) {
    const u32 type = e.r32(s + 4);
    const u32 kind = e.r32(key);
    const u32 mk = e.local_mark();
    if (type == 0) {
        if (kind == 0) {
            const u32 kf = bitsf((float)(i32)e.r32(key + 0xC));        // cvtsi2ss
            call_v(e, MA_SET_NN, table, {kf, x87copy(e.r32(s + 8))});    // fld/fstp value
        } else if (kind == 1) {
            const u32 str = e.local(8);
            const u32 name = ma_copy_name(e, key, str);
            call_v(e, MA_SET_SN, table, {name, x87copy(e.r32(s + 8))});
            ma_free_local_str(e, str);
        }
    } else if (type == 1) {
        if (kind == 0) {
            u32 v = e.r32(e.r32(s + 8) + 4);
            if (!v) v = MA_S_EMPTY;
            const u32 kf = bitsf((float)(i32)e.r32(key + 0xC));
            call_v(e, MA_SET_NS, table, {kf, v});
        } else if (kind == 1) {
            const u32 str = e.local(8);
            const u32 r = call_i(e, MA_COPYNAME, key, {str});
            u32 v = e.r32(e.r32(s + 8) + 4);
            if (!v) v = MA_S_EMPTY;
            u32 name = e.r32(r + 4);
            if (!name) name = MA_S_EMPTY;
            call_v(e, MA_SET_SS, table, {name, v});
            ma_free_local_str(e, str);
        }
    } else if (type == 5 && (kind == 0 || kind == 1)) {
        const u32 scope = e.local(0x10);
        const u32 it = e.local(8);
        if (kind == 0) {
            call_v(e, MA_SCOPE_IDX, scope, {table, e.r32(key + 0xC)});
        } else {
            const u32 str = e.local(8);
            const u32 name = ma_copy_name(e, key, str);
            call_v(e, MA_SCOPE_NAME, scope, {table, name});
            ma_free_local_str(e, str);
        }
        u32 c = e.r32(s + 8);
        u32 n = e.r32(e.r32(c + 4));
        e.w32(it, c);
        e.w32(it + 4, n);
        for (;;) {
            const u32 m = e.r32(s + 8);
            const u32 end = e.r32(m + 4);
            if (c == 0 || c != m) invalid_param(e);
            if (n == end) break;
            if (c == 0) invalid_param(e);
            if (n == e.r32(c + 4)) invalid_param(e);
            if (n == e.r32(c + 4)) invalid_param(e);
            ma_variant_store_885a70(e, n + 0x1C, n + 0xC, table);
            call_v(e, MA_ADVANCE, it, {});
            n = e.r32(it + 4);
            c = e.r32(it);
        }
        const u32 L = e.r32(e.r32(scope + 4) + 4);
        e.call(MA_SETTOP, L, nullptr, 0, RET_VOID, uint32_t(-2));
    }
    e.local_release(mk);
}

// 00888F30 PositionMessage ctor(const float pos[3], float f, u32 d) ret 0Ch -> eax = self (SessionMessage type 97h).
template <class E>
u32 ma_position_msg_ctor_888f30(E& e, u32 s, u32 pos, u32 f, u32 d) {
    call_v(e, MA_MSG_BASE, s, {0x97});
    e.w32(s + 4, 1);
    e.w8(s + 0x20, 1);
    e.w8(s + 0x21, 1);
    e.w32(s + 0x28, d);
    e.w32(s, MA_POSMSG_VT);
    e.w32(s + 0x24, f);          // movss: bit copy
    e.w16(s + 0x18, 0);
    e.w8(s + 0x1A, 0);
    e.w8(s + 0x1C, 0);
    e.w32(s + 0x2C, x87copy(e.r32(pos)));
    e.w32(s + 0x30, x87copy(e.r32(pos + 4)));
    e.w32(s + 0x34, x87copy(e.r32(pos + 8)));
    return s;
}

// 007FFB50 RaceRecords_FindByName (ecx = const NativeString* name) ret 0 -> record* or 0. Global vector F87464..68 of
// RaceRecord* (+8 NativeString name); equal length then _stricmp(rec name, name) == 0 (length 0 = match).
// Checked-iterator traps kept as in the exe (end re-read every iteration).
template <class E>
u32 ma_race_find_7ffb50(E& e, u32 name) {
    u32 it = e.r32(MA_RACE_FIRST);
    if (it > e.r32(MA_RACE_LAST)) invalid_param(e);
    for (;;) {
        const u32 last = e.r32(MA_RACE_LAST);
        if (e.r32(MA_RACE_FIRST) > last) invalid_param(e);
        if (it == last) return 0;
        if (it >= e.r32(MA_RACE_LAST)) invalid_param(e);
        const u32 rn = e.r32(it) + 8;
        const u32 rl = e.r32(rn);
        const u32 nl = e.r32(name);
        bool match = false;
        if (rl == nl) {
            u32 r;
            if (rl == 0) r = nl != 0 ? 0xFFFFFFFFu : 0u;     // neg / sbb (always 0 here)
            else if (nl == 0) r = 1;                          // dead in the exe too (nl == rl != 0)
            else r = call_i(e, MA_STRICMP, 0, {e.r32(rn + 4), e.r32(name + 4)});
            match = r == 0;
        }
        if (it >= e.r32(MA_RACE_LAST)) invalid_param(e);
        if (match) return e.r32(it);
        it += 4;
    }
}

// 00800160 RaceConfig_Load () ret 0 (ecx unused). Runs the race script in a private LuaStateOwner, iterates the global
// table: key integer i -> vector resized to i + 1 when needed, new RaceRecord (vtable D08D20) stored at [i], vt+4
// Load(&value). Exe frame (E = esp after push ebx): +4 script name, +C key, +20 table, +34 value, +48 globals,
// +5C LuaStateOwner (4C8h) -> Game32EnvT<0x600>.
template <class E>
void ma_race_config_load_800160(E& e) {
    const u32 mk = e.local_mark();
    const u32 lso = e.local(0x4D0), str = e.local(8), key = e.local(0x14), tbl = e.local(0x14), val = e.local(0x14),
              glob = e.local(0x14);
    call_v(e, MA_LSO_CTOR, lso, {});
    call_v(e, MA_LSO_OPEN, lso, {1});
    e.w32(str, 0);
    e.w32(str + 4, 0);
    call_v(e, G_STR_RESIZE, str, {0x1C, 1});
    if (e.r32(str + 4)) call_v(e, G_MEMCPY, 0, {e.r32(str + 4), MA_S_RACE_FILE, e.r32(str) + 1});
    call_v(e, MA_LSO_RUN, lso, {str, 0});
    if (e.r32(str + 4)) ma_pool_free(e, e.r32(str + 4), e.r32(str));
    call_v(e, MA_LSO_GLOBALS, lso, {glob});
    call_v(e, MA_LO_BYNAME, glob, {tbl, MA_S_RACE_TABLE});
    call_v(e, MA_LO_CTOR, key, {});
    call_v(e, MA_LO_CTOR, val, {});
    call_v(e, MA_LO_FIRST, tbl, {key, val});
    if ((call_i(e, MA_LO_UNBOUND, tbl, {key}) & 0xFF) == 0) {
        do {
            const u32 idx = call_i(e, MA_LO_GETINT, key, {});
            u32 first = e.r32(MA_RACE_FIRST);
            if (first == 0 || (u32)((i32)(e.r32(MA_RACE_LAST) - first) >> 2) <= idx)
                call_v(e, MA_RACE_RESIZE, MA_RACE_VEC, {idx + 1, 0});
            const u32 rec = call_i(e, G_NEW, 0, {0x20});
            if (rec != 0) {
                e.w32(rec, MA_RACE_VT);
                e.w32(rec + 8, 0);
                e.w32(rec + 0xC, 0);
            }
            e.w32(rec + 4, idx);
            first = e.r32(MA_RACE_FIRST);
            if (first == 0 || idx >= (u32)((i32)(e.r32(MA_RACE_LAST) - first) >> 2)) {
                invalid_param(e);
                first = e.r32(MA_RACE_FIRST);
            }
            e.w32(first + idx * 4, rec);
            call_v(e, vfn(e, rec, 4), rec, {val});
            call_v(e, MA_LO_NEXT, tbl, {key, val});
        } while ((call_i(e, MA_LO_UNBOUND, tbl, {key}) & 0xFF) == 0);
    }
    call_v(e, MA_LO_DTOR, val, {});
    call_v(e, MA_LO_DTOR, key, {});
    call_v(e, MA_LO_DTOR, tbl, {});
    call_v(e, MA_LO_DTOR, glob, {});
    call_v(e, MA_LSO_CLOSE, lso, {});
    e.local_release(mk);
}

// refcounted object release: InterlockedDecrement(o + 4) == 0 -> o->vt0() (no args)
template <class E>
inline void ma_ref_release(E& e, u32 o) {
    if (call_i(e, e.r32(MA_IAT_DEC), 0, {o + 4}) == 0) call_v(e, vfn(e, o, 0), o, {});
}
// vector {first, last, end} at v: free(first) if non-null, then zeroed
template <class E>
inline void ma_vec_free(E& e, u32 v) {
    if (e.r32(v)) call_v(e, G_FREE, 0, {e.r32(v)});
    e.w32(v, 0);
    e.w32(v + 4, 0);
    e.w32(v + 8, 0);
}

// 0083B120 GameSettings_Destruct (dtor body, vtable CE3994 -> base CE3818) ret 0.
template <class E>
void ma_settings_dtor_83b120(E& e, u32 s) {
    e.w32(s, ::game::exe::var::text::LB);
    for (u32 i = 0;; ++i) {
        const u32 first = e.r32(s + 0x664);
        if (first == 0 || i >= (u32)((i32)(e.r32(s + 0x668) - first) >> 2)) break;
        if (first == 0 || i >= (u32)((i32)(e.r32(s + 0x668) - first) >> 2)) invalid_param(e);
        const u32 slot = e.r32(s + 0x664) + i * 4;
        const u32 o = e.r32(slot);
        if (o) {
            ma_ref_release(e, o);
            e.w32(slot, 0);
        }
    }
    u32 p = e.r32(s + 0x740);
    if (p) {
        const u32 last = e.r32(s + 0x744);
        for (; p != last; p += 0x30) call_v(e, MA_CREC_DTOR, p, {});
        call_v(e, G_FREE, 0, {e.r32(s + 0x740)});
    }
    e.w32(s + 0x740, 0);
    e.w32(s + 0x744, 0);
    e.w32(s + 0x748, 0);
    call_v(e, MA_EH_VEC_DTOR, s + 0x72C, {s + 0x72C, 4, 2, ::game::exe::fn::other::BSP_RefCountedHandle_Release});
    call_v(e, MA_PTRARR_RESIZE, s + 0x6B8, {0});
    call_v(e, MA_FREE2, 0, {e.r32(s + 0x6B8)});
    ma_vec_free(e, s + 0x674);
    ma_vec_free(e, s + 0x664);
    const u32 v = s + 0x3E4;
    if (e.r32(v + 4)) {
        const u32 a[2] = {v, s};
        e.call(MA_DESTROY_RANGE, e.r32(v + 4), a, 2, RET_VOID, e.r32(v + 8));
        call_v(e, G_FREE, 0, {e.r32(v + 4)});
    }
    e.w32(v + 4, 0);
    e.w32(v + 8, 0);
    e.w32(v + 0xC, 0);
    u32 o = e.r32(s + 0x3A8);
    if (o) {
        ma_ref_release(e, o);
        e.w32(s + 0x3A8, 0);
    }
    o = e.r32(s + 0x3A4);
    if (o) {
        ma_ref_release(e, o);
        e.w32(s + 0x3A4, 0);
    }
    ma_vec_free(e, s + 0x1E0);
    e.w32(::game::exe::var::data::shipGlobals, 0);
    e.w32(s, ::game::exe::vtable::NoTable);
}

// 008D78D0 GameSettings_Destroy (dtor, vtable D15D58) ret 0.
template <class E>
void ma_settings_destroy_8d78d0(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_D15D58);
    call_v(e, MA_GS_RELEASE_INPUT, s, {});
    if (e.r32(s + 0xB8)) ma_pool_free(e, e.r32(s + 0xB8), e.r32(s + 0xB4));
    call_v(e, MA_STRVEC_RESIZE, s + 0xA4, {0});
    call_v(e, MA_FREE2, 0, {e.r32(s + 0xA4)});
    call_v(e, MA_STRVEC_RESIZE, s + 0x98, {0});
    call_v(e, MA_FREE2, 0, {e.r32(s + 0x98)});
}

// 00CDEEC0 GameSettings_DestroyStatic (atexit, 10 bytes): mov ecx, F88980 / jmp 8D78D0 -> port of 8D78D0 directly.
template <class E>
void ma_settings_destroy_static_cdeec0(E& e) { ma_settings_destroy_8d78d0(e, MA_GAMESETTINGS); }

// 00A77F80 DialogChannelRecord_Construct ret 0 -> eax = self: NativeString {0,0} Resize(0, 0) + copy of "" (CE3A0C,
// n = len), +8 = 0, +10 = 0.
template <class E>
u32 ma_dialog_record_ctor_a77f80(E& e, u32 s) {
    e.w32(s, 0);
    e.w32(s + 4, 0);
    e.w32(s + 0x10, 0);
    call_v(e, G_STR_RESIZE, s, {0, 0});
    if (e.r32(s + 4)) call_v(e, G_MEMCPY, 0, {e.r32(s + 4), MA_S_EMPTY2, e.r32(s)});
    e.w32(s + 8, 0);
    return s;
}

}  // namespace mr
