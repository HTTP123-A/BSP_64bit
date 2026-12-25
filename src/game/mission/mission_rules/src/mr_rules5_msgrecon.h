// mr_rules5_msgrecon.h - mission_rules turn 5 part "msgrecon" (port_mission_rules_1211 luot 5, 11/12/2026). CHUA THU trong game.
// MessageManager load/unload, NarrativeEntry dtor and Recon helpers, translated from the capstone listings
// asm/00706160_*, 00706fc0_*, 00733dc0_*, 008037d0_*, 00805240_*, 00805680_*, 00805d90_*, 00805f60_*, 0085bd50_*
// (bsp_vanilla.exe == bsp_hybrid.exe bytes). Same rules as mr_rules.h..4: template<class E>, children stay in the exe
// (e.call in exe order with exe arguments), x87 -> template R from pc_mode(). Exe SEH frames are not rebuilt.
// Helpers of this part: prefix mrc_ / MRC_.
#pragma once
#include "mr_rules.h"
#include "own/shared/named_keys.h"

namespace mr {

// ------------------------------------------------------------------ exe addresses (capstone / PE)
constexpr u32 MRC_LSO_CTOR = ::game::exe::fn::mission::constructScripts;     // LuaStateOwner_Construct (thiscall, ret 0)
constexpr u32 MRC_LSO_OPEN = ::game::exe::fn::mission::openScripts;     // LuaStateOwner_Open(1), ret 4
constexpr u32 MRC_LSO_RUN = ::game::exe::fn::mission::runFile;      // LuaStateOwner_RunScriptWithOverrides(path, 0), ret 8
constexpr u32 MRC_LSO_GLOBALS = ::game::exe::fn::lua::globals;  // LuaStateOwner_GetGlobals(out LuaObject 14h), ret 4
constexpr u32 MRC_LSO_CLOSE = ::game::exe::fn::mission::endScripts;    // LuaStateOwner_Close, ret 0
constexpr u32 MRC_RD_CTOR = ::game::exe::fn::script::BSP_LuaReader_Construct;      // LuaReader_Construct(LuaObject by value 14h), ret 14h, eax = this
constexpr u32 MRC_VEC_COPY = ::game::exe::fn::other::STL_inst_0044da70;     // vector<LuaObject> copy ctor (ecx = dst, src), ret 4
constexpr u32 MRC_VEC_TIDY = ::game::exe::fn::script::BSP_LuaObjectVector_Tidy;     // vector<LuaObject>::_Tidy, ret 0
constexpr u32 MRC_RD_HAS = ::game::exe::fn::script::BSP_LuaReader_HasKey;       // LuaReader_HasKey({kind, value}) -> al, ret 8
constexpr u32 MRC_RD_ENTER = ::game::exe::fn::saved::enterKey;     // LuaReader_EnterKey({kind, value}), ret 8
constexpr u32 MRC_RD_ENUM = ::game::exe::fn::script::BSP_LuaReader_EnumerateKeys;      // LuaReader_EnumerateKeys(KeyList: {kind, value}[250], count +7D0), ret 4
constexpr u32 MRC_RD_FIELD = ::game::exe::fn::saved::readField;     // LuaReader_ReadField(key {kind, value}, dst {kind, value}), ret 10h
constexpr u32 MRC_RD_LEAVE = ::game::exe::fn::saved::leaveKey;     // LuaReader_LeaveKeyThunk (jmp BD7130, ret 0)
constexpr u32 MRC_LUAOBJ_DTOR = ::game::exe::fn::lua::end;  // LuaObject_Destruct, ret 0
constexpr u32 MRC_PROGRESS = ::game::exe::fn::other::BSP_LoadingProgress_ReportPhase;     // LoadingProgress_ReportPhase(ecx = 4, float), ret 4
constexpr u32 MRC_MAP_INS = ::game::exe::fn::scene::MessageRecordMap_LookupOrInsert;      // MessageRecordMap_LookupOrInsert(NativeString*) -> record, ret 4
constexpr u32 MRC_MAP_LB = ::game::exe::fn::other::BSP_MessageRecordMap_LowerBound;       // MessageRecordMap_LowerBound(NativeString*) -> node, ret 4
constexpr u32 MRC_READ_REC = ::game::exe::fn::other::BSP_MessageManager_ReadMessageRecord;     // MessageManager_ReadMessageRecord (fn 76, called through the exe)
constexpr u32 MRC_UNLOADED = ::game::exe::fn::mission::MessageRecord_AppendUnloadedTag;     // MessageRecord_AppendUnloadedTag, ret 0
constexpr u32 MRC_LOAD = ::game::exe::fn::other::BSP_MessageManager_LoadActorsAndMessages;         // MessageManager_LoadActorsAndMessages (fn 117, called through the exe)
constexpr u32 MRC_S_ACTORS = ::game::exe::var::text::Actors;     // "Actors"
constexpr u32 MRC_S_MESSAGES = ::game::exe::var::text::Messages;   // "Messages"
constexpr u32 MRC_S_EMPTY = ::game::exe::var::data::data_E19AC3;      // key text of a null string
constexpr u32 MRC_S_HASH = ::game::exe::var::rdata::rdata_CF828C;       // "#" (separator of UnloadMessageMap)
constexpr u32 MRC_VOICE_ALL = ::game::exe::var::rdata::rdata_CFD2A0;    // const bool[4] voice dirs of the reload
constexpr u32 MRC_STRICMP = ::game::exe::fn::other::stricmp;      // _stricmp (cdecl)
constexpr u32 MRC_CONCAT = ::game::exe::fn::other::BSP_NativeString_Concat;       // NativeString_Concat(out, rhs) -> out, ret 8
constexpr u32 MRC_CONCAT_INT = ::game::exe::fn::other::BSP_NativeString_ConcatInt;   // NativeString_ConcatInt(out, int) -> out, ret 8
constexpr u32 MRC_SET_FIND = ::game::exe::fn::other::BSP_NativeStringSet_Find;     // NativeStringSet_Find(out iterator, key*), ret 8
constexpr u32 MRC_SET_ERASE = ::game::exe::fn::other::BSP_RawStringTree_EraseIterator_004cf8a0;    // RawStringTree_EraseIterator(out iterator, cont, node), ret 0Ch
constexpr u32 MRC_BUILD_PATH = ::game::exe::fn::other::BSP_MessageMap_BuildPath;   // MessageMap_BuildPath(out, name) -> out, ret 8
constexpr u32 MRC_EH_VEC_DTOR = ::game::exe::fn::other::fn_BF7C6E;  // `eh vector destructor iterator'(p, size, n, dtor), stdcall ret 10h
constexpr u32 MRC_EH_VEC_CTOR = ::game::exe::fn::other::fn_BF7CD1;  // `eh vector constructor iterator'(p, size, n, ctor, dtor), stdcall ret 14h
constexpr u32 MRC_RLIST_CLEAR = ::game::exe::fn::other::BSP_ReconList_Clear;  // ReconList_Clear, ret 0
constexpr u32 MRC_RLIST_DESTROY = ::game::exe::fn::reconList::destroyPayloads;  // ReconList_DestroyPayloads, ret 0
constexpr u32 MRC_RLIST_DTOR = ::game::exe::fn::scene::thunk_BSP_ReconList_Clear;   // ReconList dtor (eh vector element)
constexpr u32 MRC_RLIST_CTOR = ::game::exe::fn::scene::ZeroTriple;   // ReconList ctor (eh vector element)
constexpr u32 MRC_RLIST_SPLICE = ::game::exe::fn::other::BSP_ReconList_SpliceNode; // ReconList_SpliceNode(src list, node), ret 8
constexpr u32 MRC_RLIST_PUSH = ::game::exe::fn::reconList::pushBack;   // ReconList_PushBack(payload), ret 4
constexpr u32 MRC_INTARR_RESERVE = ::game::exe::fn::other::TMPL_IntArray_Reserve_00804030;  // IntArray_Reserve(n), ret 4
constexpr u32 MRC_INTARR_ASSIGN = ::game::exe::fn::camera_and_input::TMPL_IntArray_Assign;   // IntArray_Assign(const IntArray*), ret 4
constexpr u32 MRC_STR_IEQ = ::game::exe::fn::nativeString::equalsCStringInsensitive;      // NativeString_EqualsCStringInsensitive(const char*) -> al, ret 4

// ================================================================== MessageManager
// GetGlobals(ecx = LuaStateOwner, out) builds a LuaObject (it links itself into the state's object list) straight in
// the argument slots of LuaReader_Construct (ecx = reader, LuaObject by value 14h, callee pops), like the exe:
// sub esp, 14h / push esp / call B67980 / call 4425C0. Returns 4425C0's eax.
template <class E>
inline u32 mrc_globals_reader(E& e, u32 lso, u32 rdr) {
    const u32 blk = e.local(0x14);
    call_v(e, MRC_LSO_GLOBALS, lso, {blk});
    u32 a[5];
    for (int i = 0; i < 5; ++i) a[i] = e.r32(blk + 4u * (u32)i);
    return e.call(MRC_RD_CTOR, rdr, a, 5, RET_EAX).eax;
}
#if defined(_M_IX86)
template <u32 K>
inline u32 mrc_globals_reader(Game32EnvT<K>&, u32 lso, u32 rdr) {
    u32 eax_ = 0;
    __asm {
        push esi
        push edi
        sub esp, 128
        movups xmmword ptr [esp], xmm0
        movups xmmword ptr [esp + 16], xmm1
        movups xmmword ptr [esp + 32], xmm2
        movups xmmword ptr [esp + 48], xmm3
        movups xmmword ptr [esp + 64], xmm4
        movups xmmword ptr [esp + 80], xmm5
        movups xmmword ptr [esp + 96], xmm6
        movups xmmword ptr [esp + 112], xmm7
        mov esi, esp
        sub esp, 0x14
        mov edi, esp
        push edi
        mov ecx, lso
        mov eax, 0xB67980
        call eax
        mov esp, edi
        mov ecx, rdr
        mov eax, 0x4425C0
        call eax
        mov esp, esi
        mov eax_, eax
        movups xmm0, xmmword ptr [esp]
        movups xmm1, xmmword ptr [esp + 16]
        movups xmm2, xmmword ptr [esp + 32]
        movups xmm3, xmmword ptr [esp + 48]
        movups xmm4, xmmword ptr [esp + 64]
        movups xmm5, xmmword ptr [esp + 80]
        movups xmm6, xmmword ptr [esp + 96]
        movups xmm7, xmmword ptr [esp + 112]
        add esp, 128
        pop edi
        pop esi
    }
    return eax_;
}
#endif

// kinds of a KeyList {kind, value}[250] = -1 (values untouched, like the exe), count (+7D0) = 0
template <class E>
inline void mrc_keylist_reset(E& e, u32 kl) {
    for (u32 j = 0; j < 0xFA; ++j) e.w32(kl + 8u * j, 0xFFFFFFFFu);
    e.w32(kl + 0x7D0, 0);
}

// 00706160 MessageManager_LoadActorsAndMessages(bool full, const char* script, const bool* voice_dirs, int index)
// ret 10h, ecx = MessageManager (+4 = record map). Runs the script in a local LuaStateOwner, reads the "Actors" keys
// (each one into a temporary string that is dropped), then "Messages"[index]: for key i of n the loading progress
// i / n (x87 fdiv, template R); full -> LookupOrInsert(name) then ReadMessageRecord(reader, voice_dirs); else if the
// name is already in the map -> AppendUnloadedTag. Exe frame E (esp after push edi): +14 string S, +20 LuaReader (vt,
// vector: +8 first, +C last), +4C temporary reader, +60 LuaStateOwner (4C8h), +528 / +CFC KeyLists (count +7D0).
template <class R, class E>
void msg_load_actors_706160_t(E& e, u32 s, u32 full, u32 script, u32 vdirs, u32 index) {
    const u32 mk = e.local_mark();
    const u32 S = e.local(8), RD = e.local(0x14), TMP = e.local(0x14), LSO = e.local(0x4C8), K1 = e.local(0x7D4),
              K2 = e.local(0x7D4);
    call_v(e, MRC_LSO_CTOR, LSO, {});
    call_v(e, MRC_LSO_OPEN, LSO, {1});
    call_v(e, MRC_LSO_RUN, LSO, {script, 0});
    const u32 r = mrc_globals_reader(e, LSO, TMP);
    e.w32(RD, ::game::exe::vtable::LuaReader);
    call_v(e, MRC_VEC_COPY, RD + 4, {r + 4});
    e.w32(TMP, ::game::exe::vtable::LuaReader);                       // temporary reader dtor (inline)
    call_v(e, MRC_VEC_TIDY, TMP + 4, {});
    e.w32(TMP, ::game::exe::vtable::ReadArchive);
    if ((call_i(e, MRC_RD_HAS, RD, {0, MRC_S_ACTORS}) & 0xFF) != 0) {
        call_v(e, MRC_RD_ENTER, RD, {0, MRC_S_ACTORS});
        mrc_keylist_reset(e, K1);
        call_v(e, MRC_RD_ENUM, RD, {K1});
        for (u32 i = 0; (i32)i < (i32)e.r32(K1 + 0x7D0); ++i) {
            e.w32(S, 0);
            e.w32(S + 4, 0);
            call_v(e, MRC_RD_FIELD, RD, {e.r32(K1 + 8 * i), e.r32(K1 + 8 * i + 4), 0, S});
            const u32 p = e.r32(S + 4);
            if (p) msg_free(e, p, e.r32(S));
        }
        call_v(e, MRC_RD_LEAVE, RD, {});
    }
    call_v(e, MRC_RD_ENTER, RD, {0, MRC_S_MESSAGES});
    if (index != 0xFFFFFFFFu) call_v(e, MRC_RD_ENTER, RD, {1, index});
    mrc_keylist_reset(e, K2);
    call_v(e, MRC_RD_ENUM, RD, {K2});
    ::game::dropUnnamedKeys(K2, "messages");                          // memreview: the exe took the number of such an entry for the address of its name
    const i32 cnt = (i32)e.r32(K2 + 0x7D0);   // cached by the exe (E+10)
    if (cnt > 0) {
        const u32 map = s + 4;
        const float nf = (float)cnt;              // cvtsi2ss
        for (i32 i = 0; i < cnt; ++i) {
            const float prog = st<R>((R)i / (R)nf);   // fild i / fdiv dword nf / fstp
            const u32 pa[1] = {bitsf(prog)};
            e.call(MRC_PROGRESS, 4, pa, 1, RET_VOID);
            const u32 str = e.r32(K2 + 8u * (u32)i + 4);
            e.w32(S, 0);
            e.w32(S + 4, 0);
            u32 len = 0;
            while (e.r8(str + len) != 0) ++len;
            call_v(e, G_STR_RESIZE, S, {len, 1});
            const u32 p = e.r32(S + 4);           // ebp
            if (p) call_v(e, G_MEMCPY, 0, {p, str, e.r32(S) + 1});
            if ((full & 0xFF) != 0) {
                call_v(e, MRC_RD_ENTER, RD, {0, p ? p : MRC_S_EMPTY});
                const u32 rec = call_i(e, MRC_MAP_INS, map, {S});
                call_v(e, MRC_READ_REC, rec, {RD, vdirs});
                call_v(e, MRC_RD_LEAVE, RD, {});
            } else {
                const u32 node = call_i(e, MRC_MAP_LB, map, {S});
                if (map == 0) invalid_param(e);
                u32 itn;
                if (node == e.r32(map + 4)) {
                    itn = e.r32(map + 4);
                } else {
                    i32 c;
                    if (e.r32(S) == 0) c = e.r32(node + 0xC) != 0 ? -1 : 0;
                    else if (e.r32(node + 0xC) == 0) c = 0;
                    else c = (i32)call_i(e, MRC_STRICMP, 0, {p, e.r32(node + 0x10)});
                    itn = c < 0 ? e.r32(map + 4) : node;
                }
                const u32 end = e.r32(map + 4);
                if (map == 0) invalid_param(e);   // iterator container check (cont == map in both branches)
                if (itn != end) {
                    const u32 rec = call_i(e, MRC_MAP_INS, map, {S});
                    call_v(e, MRC_UNLOADED, rec, {});
                }
            }
            if (p) msg_free(e, p, e.r32(S));
        }
    }
    if (index != 0xFFFFFFFFu) call_v(e, MRC_RD_LEAVE, RD, {});
    call_v(e, MRC_RD_LEAVE, RD, {});
    // LuaReader dtor (inline): destroy the LuaObjects of the vector, free its buffer
    e.w32(RD, ::game::exe::vtable::LuaReader);
    u32 f = e.r32(RD + 8);
    if (f) {
        const u32 l = e.r32(RD + 0xC);
        if (f != l) {
            for (u32 q = f; q != l; q += 0x14) call_v(e, MRC_LUAOBJ_DTOR, q, {});
            f = e.r32(RD + 8);
        }
        call_v(e, G_FREE, 0, {f});
    }
    e.w32(RD + 8, 0);
    e.w32(RD + 0xC, 0);
    e.w32(RD + 0x10, 0);
    e.w32(RD, ::game::exe::vtable::ReadArchive);
    call_v(e, MRC_LSO_CLOSE, LSO, {});
    e.local_release(mk);
}
template <class E>
void msg_load_actors_706160(E& e, u32 s, u32 full, u32 script, u32 vdirs, u32 index) {
    if (pc_mode() == PC53) msg_load_actors_706160_t<double>(e, s, full, script, vdirs, index);
    else msg_load_actors_706160_t<float>(e, s, full, script, vdirs, index);
}

// 00706FC0 MessageManager_UnloadMessageMap(NativeString* name, int index) ret 8: key K = name + "#" + index; found in
// the loaded-map set (+64) -> erase it, BuildPath(name) and reload the messages with full = 0 (706160, voice dirs
// CFD2A0). Exe frame E: +10 "#" string, then the Find iterator; +18 K; +20 name + "#"; +28 Erase iterator, then path.
template <class E>
void msg_unload_map_706fc0(E& e, u32 s, u32 name, u32 index) {
    const u32 mk = e.local_mark();
    const u32 S = e.local(8), K = e.local(8), T = e.local(8), P = e.local(8);
    e.w32(S, 0);
    e.w32(S + 4, 0);
    call_v(e, G_STR_RESIZE, S, {1, 1});
    const u32 sp = e.r32(S + 4), sl = e.r32(S);   // esi / ebp
    if (sp) call_v(e, G_MEMCPY, 0, {sp, MRC_S_HASH, sl + 1});
    const u32 t = call_i(e, MRC_CONCAT, name, {T, S});
    call_i(e, MRC_CONCAT_INT, t, {K, index});
    if (e.r32(T + 4)) msg_free(e, e.r32(T + 4), e.r32(T));
    if (sp) msg_free(e, sp, sl);
    const u32 set = s + 0x64;
    call_v(e, MRC_SET_FIND, set, {S, K});        // out iterator {cont, node} in S's slot
    const u32 cont = e.r32(S);
    const u32 end = e.r32(set + 4);
    if (cont == 0 || cont != set) invalid_param(e);
    const u32 node = e.r32(S + 4);
    if (node != end) {
        call_v(e, MRC_SET_ERASE, set, {P, cont, node});
        const u32 path = call_i(e, MRC_BUILD_PATH, s, {P, name});
        call_v(e, MRC_LOAD, s, {0, path, MRC_VOICE_ALL, index});
        if (e.r32(P + 4)) msg_free(e, e.r32(P + 4), e.r32(P));
    }
    if (e.r32(K + 4)) msg_free(e, e.r32(K + 4), e.r32(K));
    e.local_release(mk);
}

// 00733DC0 NarrativeEntry_Destruct (ret 0): vt CFE960; +14 LuaVariantVector* (Resize(0), free buffer, free object);
// NativeStrings +C and +4 back to the pool.
template <class E>
void narrative_entry_dtor_733dc0(E& e, u32 s) {
    e.w32(s, ::game::exe::vtable::MissionText);
    const u32 v = e.r32(s + 0x14);
    if (v) {
        call_v(e, ::game::exe::fn::script::BSP_LuaVariantVector_Resize, v, {0});             // LuaVariantVector_Resize(0)
        call_v(e, ::game::exe::fn::crt::free, 0, {e.r32(v)});      // free (jmp thunk)
        call_v(e, G_FREE, 0, {v});
        e.w32(s + 0x14, 0);
    }
    if (e.r32(s + 0x10)) msg_free(e, e.r32(s + 0x10), e.r32(s + 0xC));
    if (e.r32(s + 8)) msg_free(e, e.r32(s + 8), e.r32(s + 4));
}

// ================================================================== Recon
// 008037D0 ReconTableScope_ConstructNamed(LuaInstance* lm, const char* name) ret 8 -> eax = this. Pushes lm.name,
// creates it as an empty table when nil (Lua API fastcall: ecx = lua_State, edx = arg).
template <class E>
u32 recon_scope_named_8037d0(E& e, u32 s, u32 lm, u32 name) {
    e.w32(s, ::game::exe::var::rdata::rdata_D08E5C);
    e.w32(s + 4, lm);
    const u32 L = e.r32(lm + 4);
    call_x(e, ::game::exe::fn::other::lua_checkstack, L, 2, {}, RET_VOID);              // lua_checkstack
    call_x(e, ::game::exe::fn::other::fn_A67A50, L, name, {}, RET_VOID);           // lua_pushstring
    call_x(e, 0xA67CA0, L, uint32_t(-2), {}, RET_VOID);    // lua_gettable(-2)
    if (call_x(e, ::game::exe::fn::other::fn_A675A0, L, 0xFFFFFFFFu, {}) == 0) {   // lua_type(-1) == nil
        call_x(e, ::game::exe::fn::other::fn_A673E0, L, uint32_t(-2), {}, RET_VOID);   // lua_settop(-2)
        call_x(e, ::game::exe::fn::other::fn_A67A50, L, name, {}, RET_VOID);
        call_x(e, ::game::exe::fn::other::fn_A67D10, L, 0, {0}, RET_VOID);            // lua_createtable(0, 0)
        call_x(e, ::game::exe::fn::other::lua_rawset, L, uint32_t(-3), {}, RET_VOID);   // lua_rawset(-3)
        call_x(e, ::game::exe::fn::other::fn_A67A50, L, name, {}, RET_VOID);
        call_x(e, 0xA67CA0, L, uint32_t(-2), {}, RET_VOID);
    }
    return s;
}

// 00805240 Recon_DestroySlot (ret 0): clears the global slot [F874BC + 4 * side], the 5 slot lists, 97 x 3 category
// lists (+34 / +4C0 / +94C, step C), then the eh vector dtors and the bases.
template <class E>
void recon_destroy_slot_805240(E& e, u32 s) {
    e.w32(s, ::game::exe::vtable::UnitReportB);
    e.w32(s + 0x14, ::game::exe::vtable::UnitReportB_observer);
    e.w32(G_RECON_SLOTS + 4u * e.r32(s + 0x28), 0);
    static const u32 lists[5] = {0xDD8, 0xDE4, 0xDF0, 0xDFC, 0xE08};
    for (int i = 0; i < 5; ++i) call_v(e, MRC_RLIST_CLEAR, s + lists[i], {});
    for (u32 i = 0; i < 0x61; ++i) {
        const u32 d = s + 0x4C0 + 0xC * i;
        call_v(e, MRC_RLIST_DESTROY, d - 0x48C, {});
        call_v(e, MRC_RLIST_DESTROY, d, {});
        call_v(e, MRC_RLIST_DESTROY, d + 0x48C, {});
    }
    call_v(e, MRC_EH_VEC_DTOR, 0, {s + 0xE14, 0xC, 0x61, MRC_RLIST_DTOR});
    for (int i = 4; i >= 0; --i) call_v(e, MRC_RLIST_CLEAR, s + lists[i], {});
    call_v(e, MRC_EH_VEC_DTOR, 0, {s + 0x94C, 0xC, 0x61, MRC_RLIST_DTOR});
    call_v(e, MRC_EH_VEC_DTOR, 0, {s + 0x4C0, 0xC, 0x61, MRC_RLIST_DTOR});
    call_v(e, MRC_EH_VEC_DTOR, 0, {s + 0x34, 0xC, 0x61, MRC_RLIST_DTOR});
    call_v(e, ::game::exe::fn::observerEndpoint::destruct, s + 0x14, {});   // ObserverEndpoint_Destruct
    call_v(e, ::game::exe::fn::observer::end, s, {});          // CallbackOwner_Destroy
}

// list {count +0, first +4, last +8}, node {prev +0, next +4, payload +8}: new node at the back (exe inline code;
// a failed new leaves node = 0 and the exe writes through it)
template <class E>
inline void mrc_list_push(E& e, u32 lst, u32 payload) {
    const u32 nd = call_i(e, G_NEW, 0, {0xC});
    if (nd) {
        e.w32(nd, 0);
        e.w32(nd + 4, 0);
        e.w32(nd + 8, 0);
    }
    e.w32(nd + 8, payload);
    e.w32(nd, e.r32(lst + 8));
    if (e.r32(lst) != 0) e.w32(e.r32(lst + 8) + 4, nd);
    else e.w32(lst + 4, nd);
    e.w32(lst + 8, nd);
    e.w32(nd + 4, 0);
    e.w32(lst, e.r32(lst) + 1);
}

// 00805680 Recon_GroupMembersUnderConvoy(ReconList* src, ReconList* groups) ret 8, ecx = Recon slot. For each detected
// (+C >= 1) entry whose unit has a convoy leader (+738): the leader's group record is taken from the slot's free list
// (+F4C, moved to `groups` by 8040E0, members cleared) or found in `groups`, else created (vt D08E78, +4 leader,
// +8 leader vt(+1E4)+4, +C level, members list +10) and the observer pair registered; the entry is appended to its
// members, level = max(level, entry level) (signed).
template <class E>
void recon_group_convoy_805680(E& e, u32 s, u32 src, u32 dst) {
    for (u32 node = e.r32(src + 4); node; node = e.r32(node + 4)) {
        const u32 pl = e.r32(node + 8);
        const u32 unit = e.r32(pl + 4);
        if ((i32)e.r32(pl + 0xC) < 1) continue;
        const u32 lead = e.r32(unit + 0x738);
        if (lead == 0) continue;
        u32 g = 0;
        bool have = false;
        for (u32 n = e.r32(s + 0xF50); n; n = e.r32(n + 4)) {
            const u32 c = e.r32(n + 8);
            if (e.r32(c + 4) == lead) {
                e.w32(c + 0xC, 0);
                g = e.r32(n + 8);
                call_v(e, MRC_RLIST_SPLICE, dst, {s + 0xF4C, n});
                call_v(e, MRC_RLIST_CLEAR, g + 0x10, {});
                have = g != 0;
                break;
            }
        }
        if (!have) {
            for (u32 n = e.r32(dst + 4); n; n = e.r32(n + 4)) {
                const u32 c = e.r32(n + 8);
                if (e.r32(c + 4) == lead) {
                    g = c;
                    have = g != 0;
                    break;
                }
            }
        }
        if (!have) {
            g = call_i(e, G_NEW, 0, {0x1C});
            if (g) {
                e.w32(g, ::game::exe::vtable::UnitReportA);
                e.w32(g + 0x10, 0);
                e.w32(g + 0x14, 0);
                e.w32(g + 0x18, 0);
                e.w32(g + 4, lead);
                e.w32(g + 0xC, 0);
                const u32 o = lead + 0x1E4;
                e.w32(g + 8, call_i(e, vfn(e, o, 4), o, {}));
            }
            mrc_list_push(e, dst, g);
            call_x(e, ::game::exe::fn::entity::watch, lead, s, {}, RET_VOID);   // Observer_RegisterPair (ecx = leader, edx = slot)
        }
        mrc_list_push(e, g + 0x10, e.r32(node + 8));
        const u32 a = e.r32(e.r32(node + 8) + 0xC);
        const u32 c = e.r32(g + 0xC);
        e.w32(g + 0xC, (i32)c > (i32)a ? c : a);
    }
}

// 00805D90 Recon_PublishRelationCategories(LuaInstance* lm, UnitList* units, unused) ret 0Ch (ecx unused): sorts the
// units into 19 local ReconLists by vt(+170)+0 category (class kinds F..17 and 19 skipped, category 13h dropped),
// then for each category name E0B590[k] opens lm.name (8037D0) and sets [itoa(unit id +174)] = unit.
template <class E>
void recon_publish_rel_805d90(E& e, u32 lm, u32 units) {
    const u32 mk = e.local_mark();
    const u32 scope = e.local(8), buf = e.local(0x24), arr = e.local(0xC * 0x13);
    call_v(e, MRC_EH_VEC_CTOR, 0, {arr, 0xC, 0x13, MRC_RLIST_CTOR, MRC_RLIST_DTOR});
    for (u32 n = e.r32(units + 4); n; n = e.r32(n + 4)) {
        const u32 pl = e.r32(n + 8);
        const u32 k = e.r32(e.r32(pl + 4) + 0xC4);
        if ((k >= 0xF && k <= 0x17) || k == 0x19) continue;
        const u32 o = e.r32(pl + 4) + 0x170;
        const u32 cat = call_i(e, vfn(e, o, 0), o, {});
        if (cat != 0x13) call_v(e, MRC_RLIST_PUSH, arr + 0xC * cat, {e.r32(n + 8)});
    }
    for (u32 k = 0; k < 0x13; ++k) {
        call_v(e, ::game::exe::fn::other::BSP_ReconTableScope_ConstructNamed, scope, {lm, e.r32(::game::exe::var::ship::categoryNamed + 4 * k)});   // ReconTableScope_ConstructNamed
        const u32 lst = arr + 0xC * k;
        if (e.r32(lst) != 0) {
            for (u32 n = e.r32(lst + 4); n; n = e.r32(n + 4)) {
                const u32 id = e.r16(e.r32(e.r32(n + 8) + 4) + 0x174);
                const u32 str = call_i(e, ::game::exe::fn::other::fn_BF9010, 0, {id, buf, 10});   // _itoa
                call_v(e, ::game::exe::fn::script::BSP_LuaMachine_PushString, lm, {str});                          // LuaMachine_PushString
                call_v(e, ::game::exe::fn::script::Unit_PushLuaSelfSlot, e.r32(e.r32(n + 8) + 4), {lm});      // Unit_PushLuaSelfSlot
                call_v(e, ::game::exe::fn::script::LuaInstance_SetTable, lm, {uint32_t(-3)});                  // LuaInstance_SetTable(-3)
            }
        }
        const u32 L = e.r32(e.r32(scope + 4) + 4);
        e.w32(scope, ::game::exe::var::rdata::rdata_D08E5C);
        call_x(e, ::game::exe::fn::other::fn_A673E0, L, uint32_t(-2), {}, RET_VOID);              // lua_settop(-2)
    }
    call_v(e, MRC_EH_VEC_DTOR, 0, {arr, 0xC, 0x13, MRC_RLIST_DTOR});
    e.local_release(mk);
}

// IntArray {data +0, count +4, capacity +8} push_back (exe inline): full -> Reserve(2 * cap, at least 1, signed);
// the slot is written only when data + 4 * count != 0
template <class E>
inline void mrc_int_push(E& e, u32 a, u32 v) {
    const u32 cap = e.r32(a + 8);
    if (e.r32(a + 4) == cap) {
        u32 n = cap + cap;
        if ((i32)n <= 1) n = 1;
        call_v(e, MRC_INTARR_RESERVE, a, {n});
    }
    const u32 p = e.r32(a) + e.r32(a + 4) * 4;
    if (p != 0) e.w32(p, v);
    e.w32(a + 4, e.r32(a + 4) + 1);
}

// 00805F60 Recon_ConstructScanClassIds (ret 0) -> eax = this: vt D08EAC, IntArray +4 = 22 class ids, IntArray +10 =
// copy of +4 then 18h, 1Ah.
template <class E>
u32 recon_scan_ids_ctor_805f60(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_D08EAC);
    const u32 a = s + 4, b = s + 0x10;
    for (u32 i = 0; i < 3; ++i) e.w32(a + 4 * i, 0);
    for (u32 i = 0; i < 3; ++i) e.w32(b + 4 * i, 0);
    static const u32 ids[22] = {0x35, 7, 0xA, 0xB, 0xC, 0xD, 8, 9, 0xE, 0x13, 0x10,
                                0x12, 0x11, 0x15, 0x16, 0x17, 0x19, 0x1B, 0x45, 0x46, 0x2B, 0x34};
    for (int i = 0; i < 22; ++i) mrc_int_push(e, a, ids[i]);
    call_v(e, MRC_INTARR_ASSIGN, b, {a});
    mrc_int_push(e, b, 0x18);
    mrc_int_push(e, b, 0x1A);
    return s;
}

// 0085BD50 ReconCategory_FromClassTypeName (ecx = NativeString* class type name) -> eax category. No call / jmp /
// pointer reference in the exe (tools/xref.py: 0 refs): dead code, ported for completeness.
template <class E>
u32 recon_cat_from_name_85bd50(E& e, u32 s) {
    const u32 p = e.r32(s + 4);
    if (p && call_i(e, MRC_STRICMP, 0, {p, ::game::exe::var::text::Destroyer}) == 0) return 1;
    static constexpr u32 tab[18][2] = {{::game::exe::var::text::Cruiser, 4}, {::game::exe::var::text::LandingShip, 6}, {::game::exe::var::text::Cargo, 5}, {::game::exe::var::text::BattleShip, 3}, {::game::exe::var::text::Submarine, 0xD},
                                   {::game::exe::var::text::TorpedoBoat, 2}, {::game::exe::var::text::MotherShip, 0}, {::game::exe::var::text::ReconPlane, 0xB}, {::game::exe::var::text::SmallReconPlane, 0xB}, {::game::exe::var::text::LargeReconPlane, 0xB},
                                   {::game::exe::var::text::Fighter, 0xA}, {::game::exe::var::text::DiveBomber, 8}, {::game::exe::var::text::TorpedoBomber, 9}, {::game::exe::var::text::Kamikaze, 0xC}, {::game::exe::var::text::LevelBomber, 7},
                                   {::game::exe::var::text::AirField, 0x10}, {::game::exe::var::text::Shipyard, 0x11}, {::game::exe::var::text::LandVehicle, 0xE}};
    for (int i = 0; i < 18; ++i)
        if ((call_i(e, MRC_STR_IEQ, s, {tab[i][0]}) & 0xFF) != 0) return tab[i][1];
    return (call_i(e, MRC_STR_IEQ, s, {::game::exe::var::text::LandFort}) & 0xFF) != 0 ? 0xFu : 0x13u;
}

}  // namespace mr
