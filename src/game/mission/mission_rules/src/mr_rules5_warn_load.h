// mr_rules5_warn_load.h - mission_rules turn 5 part "warn_load" (port_mission_rules_1211 luot 5, 11/12/2026). CHUA THU trong game.
// WarningManager load-time parsers, translated from the capstone listings asm/00979730_*.asm, asm/00979990_*.asm,
// asm/0097e360_*.asm, asm/0097f570_*.asm (bsp_vanilla.exe == bsp_hybrid.exe bytes). Same rules as mr_rules.h..4:
// template<class E>, children stay in the exe (e.call in exe order with exe arguments). No x87. Exe SEH frames are
// not rebuilt.
// Lua tables are walked with LuaPlus LuaObject locals (exe children): B65F50 ctor, B67080 IterateFirst(key, value),
// B67190 IterateNext(key, value), B66420 IsUnbound(key) -> al (end of iteration), B661B0 IsTable -> al,
// B662B0 GetString -> char*, B67700 dtor. NativeString = {len +0, ptr +4}; the msg_* helpers of mr_rules4_msg.h are
// reused (pool free with the exe's cached ptr / len, append).
// Recursion (979730, 97F570 call themselves): the port recurses into itself; in the game build each level gets a
// fresh Game32Env (wl_*_recurse) like each exe level gets its own frame (a 512-byte Env would overflow when shared).
#pragma once
#include "mr_rules.h"

namespace mr {

constexpr u32 WL_LUA_CTOR = ::game::exe::fn::luaObject::construct;      // LuaObject_Construct (ecx), ret 0
constexpr u32 WL_LUA_FIRST = ::game::exe::fn::mission::firstPair;     // LuaObject_IterateFirst(key, value), ret 8
constexpr u32 WL_LUA_NEXT = ::game::exe::fn::mission::nextPair;      // LuaObject_IterateNext(key, value), ret 8
constexpr u32 WL_LUA_UNBOUND = ::game::exe::fn::mission::pairsOver;   // LuaObject_IsUnbound(key) -> al, ret 4
constexpr u32 WL_LUA_ISTABLE = ::game::exe::fn::luaObject::isTable;   // LuaObject_IsTable() -> al
constexpr u32 WL_LUA_GETSTR = ::game::exe::fn::lua::text;    // LuaObject_GetString() -> const char*
constexpr u32 WL_LUA_DTOR = ::game::exe::fn::lua::end;      // LuaObject_Destruct
constexpr u32 WL_STRMAP_AT = ::game::exe::fn::other::BSP_TrafficPairMap_LookupOrInsert;     // map<NativeString, NativeString>::operator[](const NativeString*) -> value*, ret 4
constexpr u32 WL_POOL_ALLOC = ::game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock;    // SizedStoragePool::AllocateBlock(size, 1) -> ptr, ret 8
constexpr u32 WL_VEC_PUSH = ::game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540;      // vector<NativeString>::push_back(const NativeString*), ret 4 (ecx = {?, first, last, end})
constexpr u32 WL_NAMEMAP_AT = ::game::exe::fn::mission::variantsOf;    // PowerupRandomNameMap_LookupOrInsert(const NativeString*) -> vector*, ret 4
constexpr u32 WL_VEC_ASSIGN = ::game::exe::fn::other::BSP_StringVector_Assign;    // StringVector_Assign(const vector*), ret 4
constexpr u32 WL_RANGE_DESTROY = ::game::exe::fn::other::STL_NativeStringRange_Destroy_00432050; // NativeStringRange_Destroy (ecx = first, edx = last, 2 dead stack args), ret 8
constexpr u32 WL_STREQ_I = ::game::exe::fn::nativeString::equalsCStringInsensitive;       // NativeString_EqualsCStringInsensitive(const char*) -> al, ret 4

// inline strlen of the exe (byte loop, no null check)
template <class E>
inline u32 wl_strlen(E& e, u32 p) {
    u32 n = 0;
    while (e.r8(p + n) != 0) ++n;
    return n;
}
// NativeString local built from a C string: {0, 0}, Resize(strlen, 1), memcpy(ptr, s, len + 1) if ptr.
// len / ptr = the values the exe caches in registers right after Resize.
template <class E>
inline void wl_str_from(E& e, u32 str, u32 s, u32& len, u32& ptr) {
    e.w32(str, 0);
    e.w32(str + 4, 0);
    const u32 n = wl_strlen(e, s);
    call_v(e, G_STR_RESIZE, str, {n, 1});
    ptr = e.r32(str + 4);
    len = e.r32(str);
    if (ptr) call_v(e, G_MEMCPY, 0, {ptr, s, len + 1});
}
template <class E>
inline bool wl_al(E& e, u32 target, u32 ecx, std::initializer_list<u32> a) {
    return (e.call(target, ecx, a.begin(), (int)a.size(), RET_EAX).eax & 0xFF) != 0;
}

// 00979730 WarningManager_LoadEscapeTree(section, LuaObject* table, NativeString* prefix) ret 0Ch, ecx = WarningManager.
// For each (key, value) of the table: P = prefix + key; value a table -> recurse(section, value, &P); else
// section->+8 map[P] = value string (inline NativeString assign: same length -> copy only; 0 -> free; else new pool
// block of len + 1, old block freed, terminator written, then memcpy(len) of the value text).
template <class E>
void wl_escape_tree_979730(E& e, u32 s, u32 sec, u32 tbl, u32 prefix);
template <class E>
inline void wl_escape_tree_recurse(E& e, u32 s, u32 sec, u32 tbl, u32 prefix) { wl_escape_tree_979730(e, s, sec, tbl, prefix); }
#if defined(_M_IX86)
template <u32 K>
inline void wl_escape_tree_recurse(Game32EnvT<K>&, u32 s, u32 sec, u32 tbl, u32 prefix) {
    Game32EnvT<K> e2;
    wl_escape_tree_979730(e2, s, sec, tbl, prefix);
}
#endif
template <class E>
void wl_escape_tree_979730(E& e, u32 s, u32 sec, u32 tbl, u32 prefix) {
    const u32 mk = e.local_mark();
    const u32 K = e.local(0x14), V = e.local(0x14), N = e.local(8), P = e.local(8);   // E+3C, E+28, E+18, E+20
    call_v(e, WL_LUA_CTOR, K, {});
    call_v(e, WL_LUA_CTOR, V, {});
    call_v(e, WL_LUA_FIRST, tbl, {K, V});
    if (!wl_al(e, WL_LUA_UNBOUND, tbl, {K})) {
        do {
            const u32 ks = call_i(e, WL_LUA_GETSTR, K, {});
            u32 nl, np;
            wl_str_from(e, N, ks, nl, np);
            call_v(e, MSG_CONCAT, prefix, {P, N});   // P = prefix + key (result pointer unused)
            if (np) msg_free(e, np, nl);
            if (wl_al(e, WL_LUA_ISTABLE, V, {})) {
                wl_escape_tree_recurse(e, s, sec, V, P);
            } else {
                const u32 vs = call_i(e, WL_LUA_GETSTR, V, {});
                const u32 dst = call_i(e, WL_STRMAP_AT, sec + 8, {P});
                const u32 n = vs ? wl_strlen(e, vs) : 0u;
                if (n != e.r32(dst)) {
                    if (n == 0) {
                        const u32 ol = e.r32(dst), op = e.r32(dst + 4);
                        if (op) msg_free(e, op, ol);
                        e.w32(dst + 4, 0);
                        e.w32(dst, 0);
                    } else {
                        const u32 pool = call_i(e, G_POOL_GET, 0, {});
                        const u32 nb = call_i(e, WL_POOL_ALLOC, pool, {n + 1, 1});
                        const u32 ol = e.r32(dst), op = e.r32(dst + 4);
                        if (op) msg_free(e, op, ol);
                        e.w32(dst + 4, nb);
                        e.w32(dst, n);
                        e.w8(nb + n, 0);
                    }
                }
                const u32 dp = e.r32(dst + 4);
                if (dp) call_v(e, G_MEMCPY, 0, {dp, vs, e.r32(dst)});
            }
            const u32 pp = e.r32(P + 4);
            if (pp) msg_free(e, pp, e.r32(P));
            call_v(e, WL_LUA_NEXT, tbl, {K, V});
        } while (!wl_al(e, WL_LUA_UNBOUND, tbl, {K}));
    }
    call_v(e, WL_LUA_DTOR, V, {});
    call_v(e, WL_LUA_DTOR, K, {});
    e.local_release(mk);
}

// 00979990 WarningManager_LoadEscapeSection(section, LuaObject* table) ret 8, ecx = WarningManager.
// For each (key, value): N = key; non-empty -> appended to self+114 and to the section name (+0); then
// LoadEscapeTree(section, value, &N) through its exe address (fn 109 when hooked).
template <class E>
void wl_escape_section_979990(E& e, u32 s, u32 sec, u32 tbl) {
    const u32 mk = e.local_mark();
    const u32 K = e.local(0x14), V = e.local(0x14), N = e.local(8);   // E+18, E+2C, E+10
    call_v(e, WL_LUA_CTOR, K, {});
    call_v(e, WL_LUA_CTOR, V, {});
    call_v(e, WL_LUA_FIRST, tbl, {K, V});
    if (!wl_al(e, WL_LUA_UNBOUND, tbl, {K})) {
        do {
            const u32 ks = call_i(e, WL_LUA_GETSTR, K, {});
            u32 nl, np;
            wl_str_from(e, N, ks, nl, np);
            if (nl != 0) {
                msg_append(e, s + 0x114, np, nl);
                msg_append(e, sec, np, nl);
            }
            call_v(e, ::game::exe::fn::other::BSP_WarningManager_LoadEscapeTree, s, {sec, V, N});   // WarningManager_LoadEscapeTree
            if (np) msg_free(e, np, nl);
            call_v(e, WL_LUA_NEXT, tbl, {K, V});
        } while (!wl_al(e, WL_LUA_UNBOUND, tbl, {K}));
    }
    call_v(e, WL_LUA_DTOR, V, {});
    call_v(e, WL_LUA_DTOR, K, {});
    e.local_release(mk);
}

// 0097E360 WarningManager_ParseEventBlock: __fastcall(ecx = NativeString* event name, edx = arg of vt+4) -> eax =
// new subscription. "recon" is tested with _stricmp on the raw ptr (skipped when ptr == 0), the 22 others with 425850
// in this order. new(size) == 0 -> obj 0; no match -> obj 0 and a line in the log (the exe read address 0). obj->vt4(arg).
struct WlEventKind {
    u32 name, size, ctor;
};
constexpr WlEventKind WL_EVENTS[22] = {
    {::game::exe::var::text::kill, 0x3C, ::game::exe::fn::script::KillSubscription_Construct},  // "kill"          KillSubscription
    {::game::exe::var::text::hit, 0x80, ::game::exe::fn::script::HitSubscription_Construct},  // "hit"           HitSubscription
    {::game::exe::var::text::exitzone, 0x2C, ::game::exe::fn::script::ExitZoneSubscription_Construct},  // "exitzone"      ExitZoneSubscription
    {::game::exe::var::text::input, 0x1C, ::game::exe::fn::camera_and_input::InputSubscription_Construct},  // "input"         InputSubscription
    {::game::exe::var::text::surrender, 0x1C, ::game::exe::fn::render::SurrenderSubscription_Construct},  // "surrender"     SurrenderSubscription
    {::game::exe::var::text::failure, 0x38, ::game::exe::fn::script::FailureSubscription_Construct},  // "failure"       FailureSubscription
    {::game::exe::var::text::leak, 0x28, ::game::exe::fn::ships::LeakSubscription_Construct},  // "leak"          LeakSubscription
    {::game::exe::var::text::fire, 0x28, ::game::exe::fn::script::FireSubscription_Construct},  // "fire"          FireSubscription
    {::game::exe::var::text::repair, 0x2C, ::game::exe::fn::ships::RepairSubscription_Construct},  // "repair"        RepairSubscription
    {::game::exe::var::text::zone, 0x3C, ::game::exe::fn::script::BSP_ZoneSubscription_Construct},  // "zone"          ZoneSubscription
    {::game::exe::var::text::command, 0x4C, ::game::exe::fn::mission::CommandEventSubscription_Construct},  // "command"       CommandEventSubscription
    {::game::exe::var::text::target, 0x2C, ::game::exe::fn::ai::TargetSubscription_Construct},  // "target"        TargetSubscription
    {::game::exe::var::text::ammoType, 0x2C, ::game::exe::fn::scene::AmmoTypeSubscription_Construct},  // "ammoType"      AmmoTypeSubscription
    {::game::exe::var::text::stock, 0x3C, ::game::exe::fn::script::StockSubscription_Construct},  // "stock"         StockSubscription
    {::game::exe::var::text::gui_D1B880, 0x2C, ::game::exe::fn::menu::GuiSubscription_Construct},  // "gui"           GuiSubscription
    {::game::exe::var::text::generate, 0x2C, ::game::exe::fn::script::GenerateSubscription_Construct},  // "generate"      GenerateSubscription
    {::game::exe::var::text::player, 0x2C, ::game::exe::fn::script::PlayerSubscription_Construct},  // "player"        PlayerSubscription
    {::game::exe::var::text::musicOver, 0x1C, ::game::exe::fn::sound::MusicOverSubscription_Construct},  // "musicOver"     MusicOverSubscription
    {::game::exe::var::text::chat, 0x3C, ::game::exe::fn::script::BSP_ChatSubscription_Construct},  // "chat"          ChatSubscription
    {::game::exe::var::text::entityKilled, 0x2C, ::game::exe::fn::scene::EntityKilledSubscription_Construct},  // "entityKilled"  EntityKilledSubscription
    {::game::exe::var::text::shipLanded, 0x1C, ::game::exe::fn::ships::ShipLandedSubscription_Construct},  // "shipLanded"    ShipLandedSubscription
    {::game::exe::var::text::hpEvent, 0x30, ::game::exe::fn::script::BSP_HpEventSubscription_Construct},  // "hpEvent"       HpEventSubscription
};
template <class E>
inline u32 wl_new_ctor(E& e, u32 size, u32 ctor) {
    const u32 o = call_i(e, G_NEW, 0, {size});
    return o ? call_i(e, ctor, o, {}) : 0u;
}
template <class E>
u32 wl_parse_event_97e360(E& e, u32 name, u32 arg) {
    u32 obj = 0;
    const u32 p = e.r32(name + 4);
    if (p && call_i(e, MSG_STRICMP, 0, {p, ::game::exe::var::text::recon}) == 0) {   // "recon"
        obj = wl_new_ctor(e, 0x4C, ::game::exe::fn::ships::ReconSubscription_Construct);                      // ReconSubscription
    } else {
        for (const WlEventKind& k : WL_EVENTS) {
            if (wl_al(e, WL_STREQ_I, name, {k.name})) {
                obj = wl_new_ctor(e, k.size, k.ctor);
                break;
            }
        }
    }
    if (obj == 0) {
        x32::glog("AddListener: there is no event \"%s\"", p ? reinterpret_cast<const char*>(uintptr_t(p)) : "");
        return 0;
    }
    call_v(e, vfn(e, obj, 4), obj, {arg});
    return obj;
}

// 0097F570 WarningManager_LoadMessageTree(map, LuaObject* table, NativeString* prefix) ret 0Ch, ecx = WarningManager.
// Local vector<NativeString> R ({?, first, last, end}, first..end zeroed). For each (key, value): value a table ->
// recurse(map, value, Concat(prefix, key) result); else push_back(value string) into R. Then R non-empty
// ((last - first) sar 3 != 0) -> map->LookupOrInsert(prefix)->Assign(&R). R destroyed: 432050(first, last, &R, dead =
// table arg left in the stack slot) and free(first).
template <class E>
void wl_msg_tree_97f570(E& e, u32 s, u32 map, u32 tbl, u32 prefix);
template <class E>
inline void wl_msg_tree_recurse(E& e, u32 s, u32 map, u32 tbl, u32 prefix) { wl_msg_tree_97f570(e, s, map, tbl, prefix); }
#if defined(_M_IX86)
template <u32 K>
inline void wl_msg_tree_recurse(Game32EnvT<K>&, u32 s, u32 map, u32 tbl, u32 prefix) {
    Game32EnvT<K> e2;
    wl_msg_tree_97f570(e2, s, map, tbl, prefix);
}
#endif
template <class E>
void wl_msg_tree_97f570(E& e, u32 s, u32 map, u32 tbl, u32 prefix) {
    const u32 mk = e.local_mark();
    const u32 R = e.local(0x10), K = e.local(0x14), V = e.local(0x14), N = e.local(8), P = e.local(8),
              N2 = e.local(8);   // E+24, E+48, E+34, E+0C, E+1C, E+14
    e.w32(R + 4, 0);
    e.w32(R + 8, 0);
    e.w32(R + 0xC, 0);
    call_v(e, WL_LUA_CTOR, K, {});
    call_v(e, WL_LUA_CTOR, V, {});
    call_v(e, WL_LUA_FIRST, tbl, {K, V});
    if (!wl_al(e, WL_LUA_UNBOUND, tbl, {K})) {
        do {
            if (wl_al(e, WL_LUA_ISTABLE, V, {})) {
                const u32 ks = call_i(e, WL_LUA_GETSTR, K, {});
                u32 nl, np;
                wl_str_from(e, N, ks, nl, np);
                const u32 c = call_i(e, MSG_CONCAT, prefix, {P, N});   // the exe passes Concat's eax on
                wl_msg_tree_recurse(e, s, map, V, c);
                const u32 pp = e.r32(P + 4);
                if (pp) msg_free(e, pp, e.r32(P));
                if (np) msg_free(e, np, nl);
            } else {
                const u32 vs = call_i(e, WL_LUA_GETSTR, V, {});
                u32 nl, np;
                wl_str_from(e, N2, vs, nl, np);
                call_v(e, WL_VEC_PUSH, R, {N2});
                if (np) msg_free(e, np, nl);
            }
            call_v(e, WL_LUA_NEXT, tbl, {K, V});
        } while (!wl_al(e, WL_LUA_UNBOUND, tbl, {K}));
    }
    const u32 first = e.r32(R + 4);
    if (first != 0 && ((i32)(e.r32(R + 8) - first) >> 3) != 0) {
        const u32 vec = call_i(e, WL_NAMEMAP_AT, map, {prefix});
        call_v(e, WL_VEC_ASSIGN, vec, {R});
    }
    call_v(e, WL_LUA_DTOR, V, {});
    call_v(e, WL_LUA_DTOR, K, {});
    const u32 f = e.r32(R + 4);
    if (f != 0) {
        call_x(e, WL_RANGE_DESTROY, f, e.r32(R + 8), {R, tbl}, RET_VOID);
        call_v(e, G_FREE, 0, {e.r32(R + 4)});
    }
    e.local_release(mk);
}

}  // namespace mr
