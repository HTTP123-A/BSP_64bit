// ci_round4_iset.h - camera/input cluster, round 4 group "iset" (InputSettings archives / data tables).
// port_camera_input_1211 luot 4, claude3, 11/12/2026. CHUA THU trong game.
// Translated from the capstone listing (agents\claude3\port_camera_input_1211\tools\c.py), not guessed.
// Archive objects are called through their vtable (e.v), TaggedValue {tag, word} passed BY VALUE = 2 stack words each:
//   writer  +4 Begin(tv)  +8 End()  +C Write(key tv, value tv)            (4 words)
//   reader  +4 Begin(tv)  +8 End()  +C ReadDefault(key, out tv, def tv)    (6 words)  +10 Read(key, out tv) (4)  +14 Has(tv) -> al
// tag 0 = char*, 1 = int, 2 = float, 3 = bool (only the low byte of the word is defined; the exe leaves stack garbage above it,
// the port passes the byte zero-extended). SEH frames / checked-iterator asserts (00BF6713) are not mirrored (valid containers).
#pragma once
#include "ci_round3.h"

namespace ci {
enum : u32 {
    ISET4_EMPTY = ::game::exe::var::data::data_E198EC,          // "" used when a key string pointer is null
    ISET4_S_INPUTSETTINGS = ::game::exe::var::text::inputSettings, ISET4_S_DEVICETYPE = ::game::exe::var::text::deviceType, ISET4_S_DEVICEIDX = ::game::exe::var::text::deviceIdx, ISET4_S_KEY = ::game::exe::var::text::key,
    ISET4_S_SLIDER = ::game::exe::var::text::slider, ISET4_S_REVERSE = ::game::exe::var::text::reverse, ISET4_S_SENS = ::game::exe::var::text::sensitivitySettings, ISET4_S_PRESET = ::game::exe::var::text::Preset,
};
// map node key string: native string {len, char*} at node+0Ch -> char* (+10h) or ""
template <class E> inline u32 Iset4Name(E& e, u32 node) { const u32 s = e.r32(node + 0x10); return s ? s : u32(ISET4_EMPTY); }
// iterator increment children: thiscall(iter*) on a local {container, node}; returns the new node
template <class E> inline u32 Iset4Next(E& e, u32 fn, u32 it, u32 cont, u32 node) { e.w32(it, cont); e.w32(it + 4, node); e.call(fn, it); return e.r32(it + 4); }
// bit of the per-input bit vector (outer node +80h map, key = inner node key) at index k: 006A4CA0 + inline 0048D3B0
template <class E> inline u32 Iset4BitIter(E& e, u32 it, u32 outer, u32 inner, u32 k) {
    const u32 bv = e.call(::game::exe::fn::other::STL_BitVectorMap_Index_N2C_006A4CA0, outer + 0x80, {inner + 0xC});
    e.w32(it, bv); e.w32(it + 4, e.r32(bv + 8)); e.w32(it + 8, 0);
    BitIterAdvance_48D3B0(e, it, k);
    return e.r32(it + 4);   // word pointer; bit index at it+8
}

// Common body of 006A51C0 / 006A5640 (the exe inlines it twice). eqCheck: 006A51C0 compares bool tags with 00BD5680
// TaggedValue_Equals against {3,false}; 006A5640 just tests the byte.
template <class E> void Iset4WriteDevices(E& e, u32 st, u32 ar, bool eqCheck) {
    const u32 itO = e.local(8), itI = e.local(8), itS = e.local(8), bit = e.local(16);
    const u32 tv1 = e.local(8), df1 = e.local(8), tv2 = e.local(8), df2 = e.local(8);
    const u32 cont = st + 8;
    auto boolField = [&](u32 tv, u32 df, u32 key, u32 val) {
        if (eqCheck) {
            e.w32(df, 3); e.w32(tv, 3); e.w8(tv + 4, u8(val)); e.w8(df + 4, 0);
            if (u8(e.call(::game::exe::fn::taggedValue::equals, tv, {df})) == 0) e.v(ar, 0xC, {0, key, 3, u32(u8(val))});
        } else if (u8(val)) {
            e.v(ar, 0xC, {0, key, 3, u32(u8(val))});
        }
    };
    for (u32 n = e.r32(e.r32(cont + 4)); n != e.r32(cont + 4); n = Iset4Next(e, int(::game::exe::fn::camera::STL_InputDeviceIterator_Next_005540C0), itO, cont, n)) {
        e.v(ar, 4, {0, Iset4Name(e, n)});
        e.v(ar, 4, {0, ISET4_S_INPUTSETTINGS});
        for (u32 m = e.r32(e.r32(n + 0x24)); m != e.r32(n + 0x24); m = Iset4Next(e, int(::game::exe::fn::other::fn_552DB0), itI, n + 0x20, m)) {
            e.v(ar, 4, {0, Iset4Name(e, m)});
            for (u32 k = 0; k < 2; ++k) {
                const u32 ent = e.r32(m + 0x18) + 0x14 * k;
                if (e.r32(ent) == 0xFFFFFFFFu) continue;
                e.v(ar, 4, {1, k});
                e.v(ar, 0xC, {0, ISET4_S_DEVICETYPE, 1, e.r32(ent)});
                e.v(ar, 0xC, {0, ISET4_S_DEVICEIDX, 1, e.r32(ent + 4)});
                e.v(ar, 0xC, {0, ISET4_S_KEY, 1, e.r32(ent + 0xC)});
                boolField(tv1, df1, ISET4_S_SLIDER, e.r8(ent + 0x10));
                const u32 w = Iset4BitIter(e, bit, n, m, k);
                const u32 b = (e.r32(w) & (1u << (e.r32(bit + 8) & 31))) != 0;
                boolField(tv2, df2, ISET4_S_REVERSE, b);
                e.v(ar, 8);
            }
            e.v(ar, 8);
        }
        e.v(ar, 8);
        e.v(ar, 4, {0, ISET4_S_SENS});
        for (u32 s = e.r32(e.r32(n + 0x3C)); s != e.r32(n + 0x3C); s = Iset4Next(e, int(::game::exe::fn::other::BSP_increment_native_soldier_loop_iterator_00443), itS, n + 0x38, s))
            e.v(ar, 0xC, {0, Iset4Name(e, s), 2, e.r32(s + 0x14)});
        e.v(ar, 8);
        e.v(ar, 8);
    }
}

// 006A51C0 thiscall(settings, archive) ret 4: per device section {inputSettings {action {0,1: deviceType, deviceIdx, key,
// slider?, reverse?}}, sensitivitySettings {name: float}}; bools written only when != false (00BD5680).
template <class E> void InputSettingsWriteKeyboardArchive_6A51C0(E& e, u32 st, u32 ar) {
    const u32 mk = e.mark();
    Iset4WriteDevices(e, st, ar, true);
    e.release(mk);
}

// 006A5640 thiscall(settings, archive) ret 4: same tree inside a "Preset" section; bools written when the byte is set.
template <class E> void InputSettingsWriteControlPreset_6A5640(E& e, u32 st, u32 ar) {
    const u32 mk = e.mark();
    e.v(ar, 4, {0, ISET4_S_PRESET});
    Iset4WriteDevices(e, st, ar, false);
    e.v(ar, 8);
    e.release(mk);
}

// 006ABA50 thiscall(settings, archive) ret 4: inverse of 006A51C0. Sets settings+5, reads every section that Has(), resets a
// missing binding slot to {-1, 0, 0, -1, false}, sets/clears the reverse bit, then 006AA640 ApplyKeyboardBindings(settings).
// The exe reads "reverse" into its own argument slot (archive pointer): if the archive does not write it, the low byte of the
// archive pointer decides. The port mirrors that (rev initialised with the pointer).
template <class E> void InputSettingsReadKeyboardArchive_6ABA50(E& e, u32 st, u32 ar) {
    const u32 mk = e.mark();
    const u32 itO = e.local(8), itI = e.local(8), itS = e.local(8), bit = e.local(16);
    const u32 vT = e.local(4), vI = e.local(4), vK = e.local(4), rev = e.local(4);
    e.w8(st + 5, 1);
    e.w32(rev, ar);
    const u32 cont = st + 8;
    for (u32 n = e.r32(e.r32(cont + 4)); n != e.r32(cont + 4); n = Iset4Next(e, int(::game::exe::fn::camera::STL_InputDeviceIterator_Next_005540C0), itO, cont, n)) {
        if (!e.vb(ar, 0x14, {0, Iset4Name(e, n)})) continue;
        e.v(ar, 4, {0, Iset4Name(e, n)});
        e.v(ar, 4, {0, ISET4_S_INPUTSETTINGS});
        for (u32 m = e.r32(e.r32(n + 0x24)); m != e.r32(n + 0x24); m = Iset4Next(e, int(::game::exe::fn::other::fn_552DB0), itI, n + 0x20, m)) {
            if (!e.vb(ar, 0x14, {0, Iset4Name(e, m)})) continue;
            e.v(ar, 4, {0, Iset4Name(e, m)});
            for (u32 k = 0; k < 2; ++k) {
                if (!e.vb(ar, 0x14, {1, k})) {
                    const u32 ent = e.r32(m + 0x18) + 0x14 * k;
                    e.w32(ent, 0xFFFFFFFFu); e.w32(ent + 4, 0); e.w32(ent + 8, 0); e.w32(ent + 0xC, 0xFFFFFFFFu);
                    e.w32(ent + 0x10, 0);   // exe: byte 0 + 3 bytes of an uninitialised stack slot (padding after the bool)
                    continue;
                }
                e.v(ar, 4, {1, k});
                const u32 ent = e.r32(m + 0x18) + 0x14 * k;
                e.v(ar, 0x10, {0, ISET4_S_DEVICETYPE, 1, vT}); e.w32(ent, e.r32(vT));
                e.v(ar, 0x10, {0, ISET4_S_DEVICEIDX, 1, vI}); e.w32(ent + 4, e.r32(vI));
                e.v(ar, 0x10, {0, ISET4_S_KEY, 1, vK}); e.w32(ent + 0xC, e.r32(vK));
                e.v(ar, 0xC, {0, ISET4_S_SLIDER, 3, ent + 0x10, 3, 0});
                e.v(ar, 0xC, {0, ISET4_S_REVERSE, 3, rev, 3, 0});
                const u32 w = Iset4BitIter(e, bit, n, m, k);
                const u32 mask = 1u << (e.r32(bit + 8) & 31);
                if (e.r8(rev)) e.w32(w, e.r32(w) | mask); else e.w32(w, e.r32(w) & ~mask);
                e.v(ar, 8);
            }
            e.v(ar, 8);
        }
        e.v(ar, 8);
        e.v(ar, 4, {0, ISET4_S_SENS});
        for (u32 s = e.r32(e.r32(n + 0x3C)); s != e.r32(n + 0x3C); s = Iset4Next(e, int(::game::exe::fn::other::BSP_increment_native_soldier_loop_iterator_00443), itS, n + 0x38, s))
            if (e.vb(ar, 0x14, {0, Iset4Name(e, s)})) e.v(ar, 0x10, {0, Iset4Name(e, s), 2, s + 0x14});
        e.v(ar, 8);
        e.v(ar, 8);
    }
    e.call(::game::exe::fn::camera::BSP_InputSettings_ApplyKeyboardBindings, st);
    e.release(mk);
}

// ---------------------------------------------------------------- 006A7BE0 LoadDataTables
// Lua object API of the exe (thiscall on 14h-byte LuaObject locals; out objects returned in eax):
enum : u32 {
    L4_OPEN = ::game::exe::fn::mission::openScripts, L4_RUN = ::game::exe::fn::mission::runFile, L4_OWNER_CTOR = ::game::exe::fn::mission::constructScripts, L4_CLOSE = ::game::exe::fn::mission::endScripts, L4_GLOBALS = ::game::exe::fn::lua::globals,
    L4_BYNAME = ::game::exe::fn::lua::byName, L4_BYINDEX = ::game::exe::fn::lua::byIndex, L4_DTOR = ::game::exe::fn::lua::end, L4_CTOR = ::game::exe::fn::luaObject::construct, L4_ISNIL = ::game::exe::fn::planes::luaIsNil,
    L4_ISSTRING = ::game::exe::fn::script::BSP_LuaObject_IsString, L4_GETSTRING = ::game::exe::fn::lua::text, L4_GETINT = ::game::exe::fn::scriptArgs::toInteger, L4_GETNUM = ::game::exe::fn::scriptArgs::toNumber, L4_ASSIGN = ::game::exe::fn::mission::valueAssign,
    L4_ITERFIRST = ::game::exe::fn::mission::firstPair, L4_ITERNEXT = ::game::exe::fn::mission::nextPair, L4_ISUNBOUND = ::game::exe::fn::mission::pairsOver, L4_ISBOOL = ::game::exe::fn::luaObject::isBoolean, L4_GETBOOL = ::game::exe::fn::mission::yesNo,
    I4_STR_RESIZE = ::game::exe::fn::other::BSP_NativeString_Resize, I4_STR_ASSIGN = ::game::exe::fn::other::BSP_NativeString_Assign, I4_MEMMOVE = ::game::exe::fn::other::memcpy, I4_POOL = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, I4_POOL_RET = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock,
    I4_POOL_ALLOC = ::game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, I4_STRVEC_APPEND = ::game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, I4_DWVEC_APPEND = ::game::exe::fn::other::LIBSTL_CheckedDwordVector_Append_00697F40,
};
template <class E> inline u32 Iset4Strlen(E& e, u32 s) { u32 n = 0; while (e.r8(s + n)) ++n; return n; }
// return a native-string block to the sized pool: Pool_Get(); Pool_Return(p, len + 1, 1) (only when p != 0)
template <class E> inline void Iset4StrFree(E& e, u32 p, u32 len) {
    if (!p) return;
    const u32 pool = e.call(I4_POOL, 0); e.call(I4_POOL_RET, pool, {p, len + 1, 1});
}
// inlined "native string from char*": str = {0, 0}; Resize(strlen, 1); memmove(ptr, s, len + 1). Returns the ptr after resize.
template <class E> inline u32 Iset4StrFromC(E& e, u32 str, u32 s) {
    e.w32(str, 0); e.w32(str + 4, 0);
    const u32 n = Iset4Strlen(e, s);
    e.call(I4_STR_RESIZE, str, {n, 1});
    const u32 p = e.r32(str + 4);
    if (p) e.call(I4_MEMMOVE, 0, {p, s, e.r32(str) + 1});
    return p;
}
// inlined "native string = char*" on an existing string (s may be null): pool realloc when the length changes, then memmove len bytes
template <class E> inline void Iset4StrAssignC(E& e, u32 str, u32 s) {
    const u32 n = s ? Iset4Strlen(e, s) : 0, old = e.r32(str);
    if (n != old) {
        if (!n) {
            Iset4StrFree(e, e.r32(str + 4), old);
            e.w32(str + 4, 0); e.w32(str, 0);
        } else {
            const u32 pool = e.call(I4_POOL, 0);
            const u32 np = e.call(I4_POOL_ALLOC, pool, {n + 1, 1});
            Iset4StrFree(e, e.r32(str + 4), e.r32(str));
            e.w32(str + 4, np); e.w32(str, n); e.w8(np + n, 0);
        }
    }
    const u32 p = e.r32(str + 4);
    if (p) e.call(I4_MEMMOVE, 0, {p, s, e.r32(str)});
}
template <class E> inline u32 L4Idx(E& e, u32 obj, u32 out, u32 i) { return e.call(L4_BYINDEX, obj, {out, i}); }
template <class E> inline u32 L4Name(E& e, u32 obj, u32 out, u32 name) { return e.call(L4_BYNAME, obj, {out, name}); }
template <class E> inline void L4Dtor(E& e, u32 obj) { e.call(L4_DTOR, obj); }
// "GetByIndex(t, tmp, i); IsNil(result); Destruct(tmp)" -> true when t[i] is NOT nil (exe: sete bl after IsNil)
template <class E> inline bool L4Has(E& e, u32 t, u32 tmp, u32 i) {
    const u32 r = L4Idx(e, t, tmp, i); const bool nil = u8(e.call(L4_ISNIL, r)) != 0; L4Dtor(e, tmp); return !nil;
}

// 006A7BE0 thiscall(settings) ret 0: once (settings+4), runs ControlPresets.lua (owner settings+78h) and KeyboardSetup.lua (local
// owner), clears the device map (+8) and name vector (+14h), then parses KeyboardSetup[] (Name, Inputs, Sensitivities,
// BaseSensitivities, AxisPairs, Min1SensHacks), InputNames, Conflicts.Groups / .Pairs, DEVINPUTS (-> +50h) and, after running
// ControllerInputNames.lua, ControllerInputNames. Every container is an exe child (map index / vector resize / append).
// Exe stack layout mirrored by a 6A0h local frame F (F + exe offset), so object identities match. Vector resize children take
// the fill value by value: the exe leaves word 0 of the {proxy, 0, 0, 0} fill and the bool padding of {-1,0,0,0,false}
// uninitialised (garbage); the port passes 0 there.
template <class E> void InputSettingsLoadDataTables_6A7BE0(E& e, u32 st) {
    if (e.r8(st + 4)) return;
    const u32 mk = e.mark();
    const u32 F = e.local(0x6A0);
    auto L = [&](u32 o) { return F + o; };
    const u32 owner = L(0x1C0), l14 = L(0x14), l18 = L(0x18);
    e.w8(st + 4, 1);
    e.call(L4_OPEN, st + 0x78, {1});
    e.call(I4_STR_ASSIGN, L(0x20), {int(::game::exe::var::text::Scripts_datatables_ControlPresets_lua)});                 // "Scripts/datatables/ControlPresets.lua"
    e.call(L4_RUN, st + 0x78, {L(0x20), 0});
    Iset4StrFree(e, e.r32(L(0x24)), e.r32(L(0x20)));
    e.call(L4_OWNER_CTOR, owner);
    e.call(L4_OPEN, owner, {1});
    e.call(I4_STR_ASSIGN, L(0x20), {int(::game::exe::var::text::Scripts_datatables_KeyboardSetup_lua)});                 // "Scripts\datatables\KeyboardSetup.lua"
    e.call(L4_RUN, owner, {L(0x20), 0});
    Iset4StrFree(e, e.r32(L(0x24)), e.r32(L(0x20)));
    // device map (+8): destroy the tree, reset the head
    e.call(::game::exe::fn::camera::STL_InputDeviceTree_DestroySubtree_006A7540, st + 8, {e.r32(e.r32(st + 0xC) + 4)});
    {
        const u32 h = e.r32(st + 0xC);
        e.w32(h + 4, h); e.w32(st + 0x10, 0); e.w32(e.r32(st + 0xC), e.r32(st + 0xC)); const u32 h2 = e.r32(st + 0xC); e.w32(h2 + 8, h2);
    }
    // name vector (+14h): erase [first, last)
    e.call(::game::exe::fn::other::STL_CheckedNativeStringVector_EraseRange_004954f, st + 0x14, {L(0x98), st + 0x14, e.r32(st + 0x18), st + 0x14, e.r32(st + 0x1C)});
    const u32 G1 = e.call(L4_GLOBALS, owner, {L(0x1A0)});
    L4Name(e, G1, L(0x18C), int(::game::exe::var::text::KeyboardSetup));                           // "KeyboardSetup"
    L4Dtor(e, L(0x1A0));
    const u32 KS = L(0x18C);
    for (u32 i = 1; L4Has(e, KS, L(0x28), i); ++i) {
        const u32 dev = L(0x114), str40 = L(0x40);
        L4Idx(e, KS, dev, i);
        const u32 nm = e.call(L4_GETSTRING, L4Name(e, dev, L(0x128), int(::game::exe::var::text::Name)));   // "Name"
        Iset4StrFromC(e, str40, nm);
        L4Dtor(e, L(0x128));
        const u32 ent = e.call(::game::exe::fn::inputSettings::ofDevice, st + 8, {str40});
        e.call(I4_STRVEC_APPEND, st + 0x14, {str40});
        const u32 T = L(0x7C);
        L4Name(e, dev, T, int(::game::exe::var::text::Inputs));                              // "Inputs"
        for (u32 j = 1; L4Has(e, T, L(0x28), j); ++j) {
            const u32 o48 = L(0x48);
            L4Idx(e, T, o48, j);
            if (u8(e.call(L4_ISSTRING, o48))) {
                const u32 s = e.call(L4_GETSTRING, o48), sc8 = L(0xC8);
                const u32 p = Iset4StrFromC(e, sc8, s); const u32 n = e.r32(sc8);
                e.call(I4_STRVEC_APPEND, ent + 0x30, {sc8});
                Iset4StrFree(e, p, n);
                L4Dtor(e, o48);
                continue;
            }
            const u32 s = e.call(L4_GETSTRING, L4Idx(e, o48, L(0xA0), 1)), s60 = L(0x60);
            Iset4StrFromC(e, s60, s);
            L4Dtor(e, L(0xA0));
            const u32 wv = e.call(::game::exe::fn::other::STL_WordVectorMap_Index_N28_006A44B0, ent, {s60});
            e.call(I4_STRVEC_APPEND, ent + 0x30, {s60});
            const u32 dv = e.call(::game::exe::fn::script::STL_DescriptorVectorMap_Index_N28_006A45C0, ent + 0xC, {s60});
            e.call(::game::exe::fn::script::STL_CheckedInputDescriptorVector_Resize, dv, {2, 0xFFFFFFFFu, 0, 0, 0, 0});   // fill {-1, 0, 0, 0, false}
            const u32 bv = e.call(::game::exe::fn::other::STL_BitVectorMap_Index_N2C_006A4CA0, ent + 0x6C, {s60});
            e.call(::game::exe::fn::other::STL_CheckedBitVector_Resize_0049DF50, bv, {2, 0});
            const u32 o28 = L(0x28), ob4 = L(0xB4);
            L4Idx(e, o48, o28, 2);
            u32 k = 1;
            L4Idx(e, o28, ob4, k);
            while (!u8(e.call(L4_ISNIL, ob4))) {
                e.w32(l14, e.call(L4_GETINT, ob4));
                e.call(I4_DWVEC_APPEND, wv, {l14});
                L4Dtor(e, ob4);
                L4Idx(e, o28, ob4, ++k);
            }
            L4Dtor(e, ob4); L4Dtor(e, o28);
            Iset4StrFree(e, e.r32(L(0x64)), e.r32(L(0x60)));
            L4Dtor(e, o48);
        }
        // Sensitivities: {name, int, {int...}}
        e.call(L4_ASSIGN, T, {L4Name(e, dev, L(0xA0), int(::game::exe::var::text::Sensitivities))});
        L4Dtor(e, L(0xA0));
        for (u32 j = 1; L4Has(e, T, L(0x28), j); ++j) {
            const u32 ob4 = L(0xB4), s90 = L(0x90), o48 = L(0x48), o28 = L(0x28);
            L4Idx(e, T, ob4, j);
            const u32 s = e.call(L4_GETSTRING, L4Idx(e, ob4, L(0xA0), 1));
            const u32 p = Iset4StrFromC(e, s90, s);
            L4Dtor(e, L(0xA0));
            u32 sv = e.call(::game::exe::fn::other::STL_Tree_MapIndex_StringSensitivity_N2C_0055A9A0, ent + 0x18, {s90});
            e.call(I4_STRVEC_APPEND, ent + 0x40, {s90});
            e.w32(sv, e.call(L4_GETINT, L4Idx(e, ob4, o48, 2)));
            L4Dtor(e, o48);
            L4Idx(e, ob4, o28, 3);
            u32 k = 1;
            L4Idx(e, o28, o48, k);
            if (!u8(e.call(L4_ISNIL, o48))) {
                sv += 4;
                do {
                    e.w32(l14, e.call(L4_GETINT, o48));
                    e.call(I4_DWVEC_APPEND, sv, {l14});
                    L4Dtor(e, o48);
                    L4Idx(e, o28, o48, ++k);
                } while (!u8(e.call(L4_ISNIL, o48)));
            }
            L4Dtor(e, o48);
            e.wf(e.call(::game::exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, ent + 0x24, {s90}), 1.0f);
            L4Dtor(e, o28);
            Iset4StrFree(e, p, e.r32(s90));
            L4Dtor(e, ob4);
        }
        // BaseSensitivities: {int -> {int -> number}}, 0 becomes 1e-8
        e.call(L4_ASSIGN, T, {L4Name(e, dev, L(0xA0), int(::game::exe::var::text::BaseSensitivities))});
        L4Dtor(e, L(0xA0));
        const u32 k68 = L(0x68), v13c = L(0x13C);
        e.call(L4_CTOR, k68); e.call(L4_CTOR, v13c);
        e.call(L4_ITERFIRST, T, {k68, v13c});
        while (!u8(e.call(L4_ISUNBOUND, T, {k68}))) {
            e.w32(l14, e.call(L4_GETINT, k68));
            const u32 im = e.call(::game::exe::fn::other::STL_IntScalarTreeMap_Index_N20_006A5AA0, ent + 0x50, {l14});
            const u32 k48 = L(0x48), vb4 = L(0xB4);
            e.call(L4_CTOR, k48); e.call(L4_CTOR, vb4);
            e.call(L4_ITERFIRST, v13c, {k48, vb4});
            while (!u8(e.call(L4_ISUNBOUND, v13c, {k48}))) {
                e.w32(l14, e.call(L4_GETINT, k48));
                const u32 fp = e.call(::game::exe::fn::other::STL_Tree_MapIndex_IntKey_N18A_006a1560, im, {l14});
                const float f = e.callf(L4_GETNUM, vb4);          // fstp [esp+14h]: rounded to float
                e.wf(fp, f);
                if (f == 0.0f) e.w32(fp, e.r32(int(::game::exe::var::rdata::rdata_CF7FE8)));       // 1e-8
                e.call(L4_ITERNEXT, v13c, {k48, vb4});
            }
            L4Dtor(e, vb4); L4Dtor(e, k48);
            e.call(L4_ITERNEXT, T, {k68, v13c});
        }
        // AxisPairs: {{a, b}...} -> ent+5Ch vector<vector<string>>
        e.call(L4_ASSIGN, T, {L4Name(e, dev, L(0xA0), int(::game::exe::var::text::AxisPairs))});
        L4Dtor(e, L(0xA0));
        for (u32 j = 1; L4Has(e, T, L(0x28), j); ++j) {
            const u32 o28 = L(0x28), vv = ent + 0x5C;
            L4Idx(e, T, o28, j);
            e.call(::game::exe::fn::script::STL_CheckedStringVectorVector_Resize, vv, {j, 0, 0, 0, 0});
            const u32 last = e.r32(vv + 8) - 0x10;
            for (u32 q = 1; q <= 2; ++q) {
                const u32 so = q == 1 ? L(0xD0) : L(0x20);
                const u32 s = e.call(L4_GETSTRING, L4Idx(e, o28, L(0xA0), q));
                const u32 p = Iset4StrFromC(e, so, s); const u32 n = e.r32(so);
                e.call(I4_STRVEC_APPEND, last, {so});
                Iset4StrFree(e, p, n);
                L4Dtor(e, L(0xA0));
            }
            L4Dtor(e, o28);
        }
        // Min1SensHacks: {int...} -> ent+78h set
        e.call(L4_ASSIGN, T, {L4Name(e, dev, L(0xA0), int(::game::exe::var::text::Min1SensHacks))});
        L4Dtor(e, L(0xA0));
        if (!u8(e.call(L4_ISNIL, T)) && L4Has(e, T, L(0x28), 1)) {
            u32 k = 1;
            do {
                e.w32(l14, e.call(L4_GETINT, L4Idx(e, T, L(0xA0), k)));
                e.call(::game::exe::fn::stl::treeInsertUniqueIntKeyN14, ent + 0x78, {L(0x1B4), l14});
                L4Dtor(e, L(0xA0));
            } while (L4Has(e, T, L(0x28), ++k));
        }
        L4Dtor(e, v13c); L4Dtor(e, k68); L4Dtor(e, T);
        Iset4StrFree(e, e.r32(str40 + 4), e.r32(str40));
        L4Dtor(e, dev);
    }
    // InputNames: name -> {int, int} into the case-insensitive map +24h (+0 / +0Ch)
    const u32 kd8 = L(0xD8), vec = L(0xEC), IN = L(0x164);
    L4Name(e, e.call(L4_GLOBALS, owner, {L(0xA0)}), IN, int(::game::exe::var::text::InputNames));   // "InputNames"
    L4Dtor(e, L(0xA0));
    e.call(L4_CTOR, kd8); e.call(L4_CTOR, vec);
    e.call(L4_ITERFIRST, IN, {kd8, vec});
    if (!u8(e.call(L4_ISUNBOUND, IN, {kd8}))) {
        e.w32(l14, st + 0x24);
        do {
            const u32 s = e.call(L4_GETSTRING, kd8), s20 = L(0x20);
            const u32 p = Iset4StrFromC(e, s20, s); const u32 n = e.r32(s20);
            const u32 rec = e.call(::game::exe::fn::script::STL_Tree_MapIndex_StrKeyCI_N2C, e.r32(l14), {s20});
            Iset4StrFree(e, p, n);
            e.w32(rec, e.call(L4_GETINT, L4Idx(e, vec, L(0x128), 1))); L4Dtor(e, L(0x128));
            e.w32(rec + 0xC, e.call(L4_GETINT, L4Idx(e, vec, L(0x128), 2))); L4Dtor(e, L(0x128));
            e.call(L4_ITERNEXT, IN, {kd8, vec});
        } while (!u8(e.call(L4_ISUNBOUND, IN, {kd8})));
    }
    // Conflicts.Groups: {{{a, b}...}...} -> +30h vector<vector<vector<string(2)>>>
    const u32 CF = L(0x150), GR = L(0x100);
    L4Name(e, e.call(L4_GLOBALS, owner, {L(0x128)}), CF, int(::game::exe::var::text::Conflicts));   // "Conflicts"
    L4Dtor(e, L(0x128));
    L4Name(e, CF, GR, int(::game::exe::var::text::Groups));                                    // "Groups"
    for (u32 g = 1; L4Has(e, GR, L(0x28), g); ++g) {
        const u32 o68 = L(0x68), gv = st + 0x30;
        L4Idx(e, GR, o68, g);
        e.call(::game::exe::fn::scene::STL_CheckedStringVectorGroups_Resize, gv, {g, 0, 0, 0, 0});
        const u32 glast = e.r32(gv + 8) - 0x10;
        for (u32 q = 1; L4Has(e, o68, L(0x28), q); ++q) {
            const u32 o28 = L(0x28);
            L4Idx(e, o68, o28, q);
            e.call(::game::exe::fn::script::STL_CheckedStringVectorVector_Resize, glast, {q, 0, 0, 0, 0});
            const u32 pv = e.r32(glast + 8) - 0x10;
            e.call(::game::exe::fn::other::STL_CheckedNativeStringVector_Resize_0049E050, pv, {2, 0, 0});
            for (u32 z = 1; z <= 2; ++z) {
                const u32 r = L4Idx(e, o28, L(0x48), z);
                const u32 sp = e.r32(pv + 4) + 8 * (z - 1);
                Iset4StrAssignC(e, sp, e.call(L4_GETSTRING, r));
                L4Dtor(e, L(0x48));
            }
            L4Dtor(e, o28);
        }
        L4Dtor(e, o68);
    }
    // Conflicts.Pairs: {{i, j}...} -> +40h vector<vector<int(2)>>, Lua indices - 1
    e.call(L4_ASSIGN, GR, {L4Name(e, CF, L(0x68), int(::game::exe::var::text::Pairs))});   // "Pairs"
    L4Dtor(e, L(0x68));
    for (u32 g = 1; L4Has(e, GR, L(0x28), g); ++g) {
        const u32 o28 = L(0x28), pv = st + 0x40;
        L4Idx(e, GR, o28, g);
        e.call(::game::exe::fn::other::STL_CheckedDwordVectorVector_Resize_006A4710, pv, {g, 0, 0, 0, 0});
        const u32 iv = e.r32(pv + 8) - 0x10;
        e.call(::game::exe::fn::other::STL_CheckedDwordVector_Resize_00492210, iv, {2, 0});
        for (u32 z = 1; z <= 2; ++z) {
            const u32 r = L4Idx(e, o28, L(0x68), z);
            const u32 dst = e.r32(iv + 4) + 4 * (z - 1);
            e.w32(dst, e.call(L4_GETINT, r) - 1);
            L4Dtor(e, L(0x68));
        }
        L4Dtor(e, o28);
    }
    // DEVINPUTS -> +50h
    e.call(L4_ASSIGN, CF, {L4Name(e, e.call(L4_GLOBALS, owner, {L(0x68)}), L(0x28), int(::game::exe::var::text::DEVINPUTS_CF80E0))});
    L4Dtor(e, L(0x28)); L4Dtor(e, L(0x68));
    const u8 dvi = u8(e.call(L4_ISBOOL, CF)) ? u8(e.call(L4_GETBOOL, CF)) : u8(0);
    e.w8(st + 0x50, dvi);
    {
        const u32 s40 = L(0x40);
        e.w32(s40, 0); e.w32(s40 + 4, 0);
        e.call(I4_STR_RESIZE, s40, {0x2B, 1});
        if (const u32 p = e.r32(s40 + 4)) e.call(I4_MEMMOVE, 0, {p, int(::game::exe::var::text::Scripts_datatables_ControllerInputNames), e.r32(s40) + 1});   // ControllerInputNames.lua
        e.call(L4_RUN, owner, {s40, 0});
        Iset4StrFree(e, e.r32(s40 + 4), e.r32(s40));
    }
    // ControllerInputNames: name -> {int -> string} into +60h
    const u32 CN = L(0x178);
    L4Name(e, e.call(L4_GLOBALS, owner, {L(0x28)}), CN, int(::game::exe::var::text::ControllerInputNames));
    L4Dtor(e, L(0x28));
    e.call(L4_ITERFIRST, CN, {kd8, vec});
    if (!u8(e.call(L4_ISUNBOUND, CN, {kd8}))) {
        e.w32(l14, st + 0x60);
        do {
            const u32 s = e.call(L4_GETSTRING, kd8), s20 = L(0x20);
            const u32 p = Iset4StrFromC(e, s20, s); const u32 n = e.r32(s20);
            const u32 nm = e.call(::game::exe::fn::scene::STL_Tree_MapIndex_StringControllerNames_N24, e.r32(l14), {s20});
            e.w32(L(0x3C), nm);
            Iset4StrFree(e, p, n);
            const u32 k68 = L(0x68), v48 = L(0x48);
            e.call(L4_CTOR, k68); e.call(L4_CTOR, v48);
            e.call(L4_ITERFIRST, vec, {k68, v48});
            while (!u8(e.call(L4_ISUNBOUND, vec, {k68}))) {
                e.w32(l18, e.call(L4_GETINT, k68));
                const u32 txt = e.call(L4_GETSTRING, v48);
                const u32 sp = e.call(::game::exe::fn::script::STL_Tree_MapIndex_IntKey_N1C, e.r32(L(0x3C)), {l18});
                Iset4StrAssignC(e, sp, txt);
                e.call(L4_ITERNEXT, vec, {k68, v48});
            }
            L4Dtor(e, v48); L4Dtor(e, k68);
            e.call(L4_ITERNEXT, CN, {kd8, vec});
        } while (!u8(e.call(L4_ISUNBOUND, CN, {kd8})));
    }
    L4Dtor(e, CN); L4Dtor(e, GR); L4Dtor(e, CF); L4Dtor(e, vec); L4Dtor(e, kd8); L4Dtor(e, IN); L4Dtor(e, KS);
    e.call(L4_CLOSE, owner);
    e.release(mk);
}

// 006AB820 thiscall(settings) ret 0 (tail jmp 006AA640): unless DEVINPUTS (+50h), touches the default-binding map (+54h) keys
// 4Ah 4Bh 46h 47h 4Ch 4Dh 1, then for every action in it stores CountBindings and re-installs each binding i as slot i+4
// (descriptor + float read by 00A92790) and resets slot i to {-1, 0, 0, -1, false, 0.0}; finally ApplyKeyboardBindings.
// The by-value descriptor's bool word has 3 undefined bytes in the exe (port: whatever the local holds).
template <class E> void InputSettingsPreserveDefaultBindings_6AB820(E& e, u32 st) {
    if (e.r8(st + 0x50)) return;
    const u32 mk = e.mark();
    const u32 key = e.local(4), desc = e.local(0x14), it = e.local(8);
    const u32 mgr = e.call(::game::exe::fn::input::get, 0);
    const u32 mp = st + 0x54;
    for (u32 k : {0x4Au, 0x4Bu, 0x46u, 0x47u, 0x4Cu, 0x4Du, 1u}) { e.w32(key, k); e.call(::game::exe::fn::script::STL_Tree_MapIndex_IntKey_N18B, mp, {key}); }
    for (u32 n = e.r32(e.r32(mp + 4)); n != e.r32(st + 0x58); ) {
        e.w32(n + 0x10, e.call(::game::exe::fn::camera_and_input::InputManager_CountBindings, mgr, {e.r32(n + 0xC)}));
        for (u32 i = 0; i32(i) < i32(e.r32(n + 0x10)); ++i) {
            e.w32(desc, 0xFFFFFFFFu); e.w32(desc + 4, 0); e.w32(desc + 8, 0); e.w32(desc + 0xC, 0); e.w8(desc + 0x10, 0);
            e.call(::game::exe::fn::camera_and_input::InputManager_ReadBindingDescriptor, mgr, {e.r32(n + 0xC), i, desc, key});
            const u32 fv = k::FldCopy(e.r32(key));
            e.call(::game::exe::fn::planes::BSP_InputManager_InstallActionBinding, mgr, {e.r32(n + 0xC), i + 4, e.r32(desc), e.r32(desc + 4), e.r32(desc + 8), e.r32(desc + 0xC), e.r32(desc + 0x10), fv});
            e.call(::game::exe::fn::planes::BSP_InputManager_InstallActionBinding, mgr, {e.r32(n + 0xC), i, 0xFFFFFFFFu, 0, 0, 0xFFFFFFFFu, 0, 0});
        }
        e.w32(it, mp); e.w32(it + 4, n); e.call(::game::exe::fn::other::STL_Tree_Inc_IntKey_N18B_0069c370, it); n = e.r32(it + 4);
    }
    e.call(::game::exe::fn::camera::BSP_InputSettings_ApplyKeyboardBindings, st);
    e.release(mk);
}

// 00698730 thiscall(config) ret 0: unregisters actions 0..128h that are registered (fresh InputManager singleton per call),
// destroys every element of the vector<vector> at +4D0h (operator delete of each inner buffer, cdecl 00BF65AC), then erases
// the vectors at +500h, +510h, +4E0h, +4F0h (006977F0 EraseRange(out, vec, first, vec, last)).
template <class E> void InputConfigurationClear_698730(E& e, u32 cfg) {
    const u32 mk = e.mark();
    const u32 out = e.local(8);
    for (u32 a = 0; a <= 0x128; ++a)
        if (u8(e.call(::game::exe::fn::camera::BSP_InputManager_IsActionRegistered, e.call(::game::exe::fn::input::get, 0), {a}))) e.call(::game::exe::fn::camera::BSP_InputManager_UnregisterAction, e.call(::game::exe::fn::input::get, 0), {a});
    const u32 first = e.r32(cfg + 0x4D4), last = e.r32(cfg + 0x4D8);
    if (first != last) {
        const u32 end = e.r32(cfg + 0x4D8);
        for (u32 p = first; p != end; p += 0x10) {
            if (const u32 b = e.r32(p + 4)) e.call(::game::exe::fn::ship::deleteSlot, 0, {b});
            e.w32(p + 4, 0); e.w32(p + 8, 0); e.w32(p + 0xC, 0);
        }
        e.w32(cfg + 0x4D8, first);
    }
    for (u32 o : {0x500u, 0x510u, 0x4E0u, 0x4F0u}) {
        const u32 v = cfg + o;
        e.call(::game::exe::fn::other::STL_Vector_EraseRange_006977f0, v, {out, v, e.r32(v + 4), v, e.r32(v + 8)});
    }
    e.release(mk);
}

// 006A33F0 thiscall(settings, action, vecPos*, vecNeg*) ret 0Ch: for the 4 binding slots (idx = s + 2j, s, j in 0..1) reads
// the descriptor (00A92790, float scale), builds its display text (0069E9E0) and appends it to vecPos (scale >= 0 or NaN) or
// vecNeg (scale < 0). Axis inputs (type 1 code >= 8, type 2 code >= 3Ch) append text + "|.-"/"|.+" to BOTH vectors (both
// suffixes swapped for scale < 0); keyboard code 10 (type 1) uses "|. |^globals.up" / "|. |^globals.down" instead.
template <class E> void InputSettingsCollectActionBindingTexts_6A33F0(E& e, u32 st, u32 action, u32 vPos, u32 vNeg) {
    const u32 mk = e.mark();
    const u32 F = e.local(0x90);
    auto L = [&](u32 o) { return F + o; };
    const u32 sc = L(0x18), desc = L(0x6C), txt = L(0x24);
    // append txt + suffix (inline native string from char*, Concat 004261A0, free both)
    auto suffix = [&](u32 sfx, u32 so, u32 out, u32 vec) {
        const u32 p = Iset4StrFromC(e, so, sfx); const u32 n = e.r32(so);
        const u32 r = e.call(::game::exe::fn::other::BSP_NativeString_Concat, txt, {out, so});
        e.call(I4_STRVEC_APPEND, vec, {r});
        Iset4StrFree(e, e.r32(out + 4), e.r32(out));
        Iset4StrFree(e, p, n);
    };
    for (u32 s = 0; s < 2; ++s)
        for (u32 j = 0; j < 2; ++j) {
            const u32 idx = (j ? 2u : 0u) + s;
            e.w32(desc, 0xFFFFFFFFu); e.w32(desc + 4, 0); e.w32(desc + 8, 0); e.w32(desc + 0xC, 0); e.w8(desc + 0x10, 0);
            e.call(::game::exe::fn::camera_and_input::InputManager_ReadBindingDescriptor, e.call(::game::exe::fn::input::get, 0), {action, idx, desc, sc});
            if (e.r32(desc) == 0xFFFFFFFFu) continue;
            e.w32(txt, 0); e.w32(txt + 4, 0);
            e.call(::game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText, st, {txt, desc});
            const u32 ty = e.r32(desc), code = e.r32(desc + 0xC);
            int axis = 0;   // 0 plain, 1 axis "-/+", 2 keyboard up/down
            if (ty == 1 && code >= 8) axis = code == 10 ? 2 : 1;
            else if (ty == 2 && code >= 0x3C) axis = 1;
            const bool neg = 0.0f > e.rf(sc);
            if (!axis) {
                e.call(I4_STRVEC_APPEND, neg ? vNeg : vPos, {txt});
            } else {
                const u32 up = axis == 2 ? ::game::exe::var::text::globals_up : ::game::exe::var::rdata::rdata_CF8038, dn = axis == 2 ? ::game::exe::var::text::globals_down : ::game::exe::var::rdata::rdata_CF8020;
                if (neg) { suffix(up, L(0x2C), L(0x4C), vPos); suffix(dn, L(0x34), L(0x54), vNeg); }
                else { suffix(dn, L(0x3C), L(0x5C), vPos); suffix(up, L(0x44), L(0x64), vNeg); }
            }
            Iset4StrFree(e, e.r32(txt + 4), e.r32(txt));
        }
    e.release(mk);
}

// ---------------------------------------------------------------- 00698A10 InputConfiguration::Load
// NativeDwordVector / NativeInputModifierVector {ptr, size, cap}: push_back inlined by the exe (grow to max(2 cap, 1) via Reserve).
template <class E> inline void Iset4PodPush(E& e, u32 v, u32 reserveFn, u32 esz, const u32* words) {
    const u32 cap = e.r32(v + 8);
    if (e.r32(v + 4) == cap) { const i32 n2 = i32(cap + cap); e.call(reserveFn, v, {u32(n2 > 1 ? n2 : 1)}); }
    const u32 p = e.r32(v) + e.r32(v + 4) * esz;
    if (p) for (u32 i = 0; i < esz / 4; ++i) e.w32(p + 4 * i, words[i]);
    e.w32(v + 4, e.r32(v + 4) + 1);
}
// inlined NativeDwordVector destructor (shrink path when cap < 0 kept as in the exe: malloc(4) 00BF55BE, copy, free)
template <class E> inline void Iset4DwVecFree(E& e, u32 v) {
    if (i32(e.r32(v + 8)) < 0) {
        const u32 nb = e.call(::game::exe::fn::memory::takeBytes, 0, {4});
        for (i32 i = 0, c = nb; i < i32(e.r32(v + 4)); ++i, c += 4) if (c) e.w32(u32(c), e.r32(e.r32(v) + 4 * u32(i)));
        e.call(::game::exe::fn::crt::free, 0, {e.r32(v)});
        e.w32(v, nb); e.w32(v + 8, 1);
    }
    if (i32(e.r32(v + 4)) < 0)
        for (i32 o = i32(e.r32(v + 4)) * 4; o < 0; o += 4) { const u32 p = e.r32(v) + u32(o); if (p) e.w32(p, 0); }
    const u32 p = e.r32(v);
    e.w32(v + 4, 0);
    e.call(::game::exe::fn::crt::free, 0, {p});
}
// linear search of a dword vector {proxy, first, last, end} (exe inline find)
template <class E> inline bool Iset4DwFind(E& e, u32 vec, u32 x) {
    for (u32 p = e.r32(vec + 4), end = e.r32(vec + 8); p != end; p += 4) if (e.r32(p) == x) return true;
    return false;
}

// 00698A10 thiscall(config) ret 0: Clear (00698730), opens the Lua owner (config itself) once, runs "X360COMP=true|false"
// and Inputs.lua, reads InputModifiers (only when the stick-pair vector +4D0h is empty) into +4D0h/+500h/+510h/+4E0h/+4F0h,
// then for each Inputs[action]: groups -> InputAction_Configure(action, groups, helper), and each inputs[i] {press, and[],
// not[], mul} -> DecodeDescriptor + AppendDescriptorBinding (mul negated for InvertCameraY / InvertPlaneY actions when the
// config flags +4CAh / +4CBh are set); finally Configure(128h, {1Eh}, 0), RebindAllActions, InputManager_Update(0),
// PreserveDefaultBindings (not on X360, [00F88A30]) and +520h = 1. Ported children (Clear, Update, PreserveDefaultBindings)
// are called at their exe address here. The exe passes the helper / swap bools as dwords with 3 undefined bytes (port: 0).
template <class E> void InputConfigurationLoad_698A10(E& e, u32 cfg) {
    const u32 mk = e.mark();
    const u32 F = e.local(0x170);
    auto L = [&](u32 o) { return F + o; };
    e.call(::game::exe::fn::camera::BSP_InputConfiguration_Clear, cfg);
    if (!e.r8(cfg + 0x4C8)) e.call(L4_OPEN, cfg, {1});
    const u32 s28 = L(0x28);
    e.call(I4_STR_ASSIGN, s28, {e.r8(int(::game::exe::var::data::gamepadPresent)) ? ::game::exe::var::text::X360COMP_true : ::game::exe::var::text::X360COMP_false});   // "X360COMP=true" / "X360COMP=false"
    e.call(::game::exe::fn::script::BSP_LuaStateOwner_ExecuteString, cfg, {s28});
    Iset4StrFree(e, e.r32(s28 + 4), e.r32(s28));
    e.w32(s28, 0); e.w32(s28 + 4, 0);
    e.call(I4_STR_RESIZE, s28, {0x1D, 1});
    if (const u32 p = e.r32(s28 + 4)) e.call(I4_MEMMOVE, 0, {p, int(::game::exe::var::text::Scripts_datatables_Inputs_lua), e.r32(s28) + 1});   // Scripts\datatables\Inputs.lua
    e.call(L4_RUN, cfg, {s28, 0});
    Iset4StrFree(e, e.r32(s28 + 4), e.r32(s28));
    const u32 Gl = L(0x140), l10 = L(0x10);
    e.w8(cfg + 0x4C8, 1);
    e.call(L4_GLOBALS, cfg, {Gl});
    const u32 rows = cfg + 0x4D0;
    if (!e.r32(rows + 4) || !(i32(e.r32(rows + 8) - e.r32(rows + 4)) >> 4)) {
        const u32 IM = L(0x8C), T = L(0x30), K = L(0x14), V = L(0x44), tmp = L(0x74), v60 = L(0x60);
        L4Name(e, Gl, IM, int(::game::exe::var::text::InputModifiers));                      // "InputModifiers"
        L4Name(e, IM, T, int(::game::exe::var::text::SwapStickPairs));                       // "SwapStickPairs"
        e.call(L4_CTOR, K); e.call(L4_CTOR, V);
        e.call(L4_ITERFIRST, T, {K, V});
        while (!u8(e.call(L4_ISUNBOUND, T, {K}))) {
            e.w32(v60 + 4, 0); e.w32(v60 + 8, 0); e.w32(v60 + 0xC, 0);
            e.call(::game::exe::fn::other::LIBSTL_CheckedDwordVectorRows_Append_00698980, rows, {v60});
            if (const u32 b = e.r32(v60 + 4)) e.call(::game::exe::fn::ship::deleteSlot, 0, {b});
            e.w32(v60 + 4, 0); e.w32(v60 + 8, 0); e.w32(v60 + 0xC, 0);
            for (u32 z = 1; z <= 2; ++z) {
                e.w32(l10, e.call(L4_GETINT, L4Idx(e, V, tmp, z)));
                e.call(I4_DWVEC_APPEND, e.r32(rows + 8) - 0x10, {l10});
                L4Dtor(e, tmp);
            }
            e.call(L4_ITERNEXT, T, {K, V});
        }
        static constexpr u32 kLists[4][2] = {{int(::game::exe::var::text::SwapStickGeneral), 0x500}, {int(::game::exe::var::text::SwapStickMap), 0x510}, {int(::game::exe::var::text::InvertCameraY), 0x4E0}, {int(::game::exe::var::text::InvertPlaneY), 0x4F0}};
        for (const auto& li : kLists) {                     // SwapStickGeneral, SwapStickMap, InvertCameraY, InvertPlaneY
            e.call(L4_ASSIGN, T, {L4Name(e, IM, tmp, li[0])});
            L4Dtor(e, tmp);
            e.call(L4_ITERFIRST, T, {K, V});
            while (!u8(e.call(L4_ISUNBOUND, T, {K}))) {
                e.w32(l10, e.call(L4_GETINT, V));
                e.call(I4_DWVEC_APPEND, cfg + li[1], {l10});
                e.call(L4_ITERNEXT, T, {K, V});
            }
        }
        L4Dtor(e, V); L4Dtor(e, K); L4Dtor(e, T); L4Dtor(e, IM);
    }
    const u32 mgr = e.call(::game::exe::fn::input::get, 0);
    const u32 IN = L(0x118), K = L(0xF0), V = L(0x104), grp = L(0x14), act = L(0x58);
    L4Name(e, Gl, IN, int(::game::exe::var::text::Inputs));                          // "Inputs"
    e.call(L4_CTOR, K); e.call(L4_CTOR, V);
    e.call(L4_ITERFIRST, IN, {K, V});
    while (!u8(e.call(L4_ISUNBOUND, IN, {K}))) {
        e.w32(act, e.call(L4_GETINT, K));
        const u32 gk = L(0x12C), gv = L(0x74), sub = L(0xB4), tmp = L(0xA0);
        e.call(L4_CTOR, gk); e.call(L4_CTOR, gv);
        e.w32(grp, 0); e.w32(grp + 4, 0); e.w32(grp + 8, 0);
        L4Name(e, V, sub, int(::game::exe::var::text::groups));                      // "groups"
        e.call(L4_ITERFIRST, sub, {gk, gv});
        while (!u8(e.call(L4_ISUNBOUND, sub, {gk}))) {
            const u32 w = e.call(L4_GETINT, gv);
            Iset4PodPush(e, grp, int(::game::exe::fn::words::reserve), 4, &w);
            e.call(L4_ITERNEXT, sub, {gk, gv});
        }
        u8 helper = 0;
        e.call(L4_ASSIGN, sub, {L4Name(e, V, tmp, int(::game::exe::var::text::helper))});   // "helper"
        L4Dtor(e, tmp);
        if (!u8(e.call(L4_ISNIL, sub))) helper = u8(e.call(L4_GETBOOL, sub));
        e.call(::game::exe::fn::camera::BSP_InputAction_Configure, mgr, {e.r32(act), grp, helper});
        e.call(L4_ASSIGN, sub, {L4Name(e, V, tmp, int(::game::exe::var::text::inputs))});   // "inputs"
        L4Dtor(e, tmp);
        for (u32 i = 1; L4Has(e, sub, tmp, i); ++i) {
            const u32 ck = L(0xC8), cv = L(0x8C), q = L(0x44), dsc = L(0x154), vAnd = L(0x60), vNot = L(0x30), mul = L(0x5C);
            L4Idx(e, sub, tmp, i);
            e.call(L4_CTOR, ck); e.call(L4_CTOR, cv);
            L4Name(e, tmp, q, int(::game::exe::var::text::press));                  // "press"
            const u32 a = e.r32(act);
            u8 swap = 0;
            if (e.r8(int(::game::exe::var::menu::soundAnswerValue))) {
                const u32 f = e.r32(cfg + 0x504);
                for (u32 k = 0; f && k < u32(i32(e.r32(cfg + 0x508) - f) >> 2); ++k) if (e.r32(e.r32(cfg + 0x504) + 4 * k) == a) { swap = 1; break; }
            }
            if (!swap && e.r8(int(::game::exe::var::data::data_F889C4))) {
                const u32 f = e.r32(cfg + 0x514);
                for (u32 k = 0; f && k < u32(i32(e.r32(cfg + 0x518) - f) >> 2); ++k) if (e.r32(e.r32(cfg + 0x514) + 4 * k) == a) { swap = 1; break; }
            }
            e.call(::game::exe::fn::camera_and_input::InputConfiguration_DecodeDescriptor, cfg, {dsc, q, swap});
            e.w32(vAnd, 0); e.w32(vAnd + 4, 0); e.w32(vAnd + 8, 0); e.w32(vNot, 0); e.w32(vNot + 4, 0); e.w32(vNot + 8, 0);
            const u32 dtmp = L(0xDC);
            for (u32 pass = 0; pass < 2; ++pass) {          // "and" -> vAnd, "not" -> vNot
                const u32 vec = pass ? vNot : vAnd;
                e.call(L4_ASSIGN, q, {L4Name(e, tmp, dtmp, pass ? ::game::exe::var::text::not_ : ::game::exe::var::text::and_)});
                L4Dtor(e, dtmp);
                if (u8(e.call(L4_ISNIL, q))) continue;
                e.call(L4_ITERFIRST, q, {ck, cv});
                while (!u8(e.call(L4_ISUNBOUND, q, {ck}))) {
                    const u32 d = e.call(::game::exe::fn::camera_and_input::InputConfiguration_DecodeDescriptor, cfg, {dtmp, cv, swap});
                    u32 w[5];
                    const u32 cap = e.r32(vec + 8);
                    if (e.r32(vec + 4) == cap) { const i32 n2 = i32(cap + cap); e.call(::game::exe::fn::camera::BSP_NativeInputModifierVector_Reserve, vec, {u32(n2 > 1 ? n2 : 1)}); }
                    const u32 p = e.r32(vec) + e.r32(vec + 4) * 20;
                    if (p) { for (u32 k = 0; k < 5; ++k) w[k] = e.r32(d + 4 * k); for (u32 k = 0; k < 5; ++k) e.w32(p + 4 * k, w[k]); }
                    e.w32(vec + 4, e.r32(vec + 4) + 1);
                    e.call(L4_ITERNEXT, q, {ck, cv});
                }
            }
            e.wf(mul, 1.0f);
            e.call(L4_ASSIGN, q, {L4Name(e, tmp, dtmp, int(::game::exe::var::text::mul))});   // "mul"
            L4Dtor(e, dtmp);
            if (!u8(e.call(L4_ISNIL, q))) e.wf(mul, e.callf(L4_GETNUM, q));
            for (u32 inv = 0; inv < 2; ++inv) {             // InvertCameraY (+4CAh, +4E0h), InvertPlaneY (+4CBh, +4F0h)
                if (!e.r8(cfg + 0x4CA + inv) || !Iset4DwFind(e, cfg + (inv ? 0x4F0 : 0x4E0), a)) continue;
                const u32 b = k::FldCopy(e.r32(mul));        // fmul by -1.0: a NaN operand passes through unchanged
                e.w32(mul, ((b & 0x7F800000u) == 0x7F800000u && (b & 0x7FFFFFu)) ? b : (b ^ 0x80000000u));
            }
            e.call(::game::exe::fn::camera_and_input::InputManager_AppendDescriptorBinding, mgr, {a, dsc, vAnd, vNot, k::FldCopy(e.r32(mul))});
            e.call(::game::exe::fn::camera::BSP_NativeInputModifierVector_Resize, vNot, {0}); e.call(::game::exe::fn::crt::free, 0, {e.r32(vNot)});
            e.call(::game::exe::fn::camera::BSP_NativeInputModifierVector_Resize, vAnd, {0}); e.call(::game::exe::fn::crt::free, 0, {e.r32(vAnd)});
            L4Dtor(e, q); L4Dtor(e, cv); L4Dtor(e, ck); L4Dtor(e, tmp);
        }
        L4Dtor(e, sub);
        Iset4DwVecFree(e, grp);
        L4Dtor(e, gv); L4Dtor(e, gk);
        e.call(L4_ITERNEXT, IN, {K, V});
    }
    e.w32(grp, 0); e.w32(grp + 4, 0); e.w32(grp + 8, 0);
    e.call(::game::exe::fn::words::reserve, grp, {1});
    { const u32 p = e.r32(grp) + e.r32(grp + 4) * 4; if (p) e.w32(p, 0x1E); e.w32(grp + 4, e.r32(grp + 4) + 1); }
    e.call(::game::exe::fn::camera::BSP_InputAction_Configure, mgr, {0x128, grp, 0});
    Iset4DwVecFree(e, grp);
    e.call(::game::exe::fn::input::bindAgain, e.call(::game::exe::fn::input::get, 0));
    {
        const u32 zero = 0;
        const u32 m2 = e.call(::game::exe::fn::input::get, 0);
        e.call(::game::exe::fn::input::update, m2, {zero});
    }
    if (!e.r8(int(::game::exe::var::data::gamepadPresent))) e.call(::game::exe::fn::camera::BSP_InputSettings_PreserveDefaultBindings, e.call(::game::exe::fn::mission::inputSettings, 0));
    e.w8(cfg + 0x520, 1);
    L4Dtor(e, V); L4Dtor(e, K); L4Dtor(e, IN); L4Dtor(e, Gl);
    e.release(mk);
}

// 0055BF00 thiscall(map, out*, hint {cont, node} by value, value*) ret 10h -> eax out: VC8 map<NativeString(case-insensitive),
// device>::insert(hint, value). Hint at begin / end / in the middle checked with 00443D00 LessCaseInsensitive(map; a, b) and the
// neighbour iterators (00554020 --, 005540C0 ++, 00551E00 ==); a usable hint -> 0055BBE0 _Insert(out, addLeft, where, value),
// otherwise 0055BDE0 insert(value) and *out = its iterator. (+99h of a node = isnil.)
template <class E> u32 InputDeviceMapInsertHint_55BF00(E& e, u32 mp, u32 out, u32 hc, u32 hn, u32 val) {
    const u32 mk = e.mark();
    const u32 it = e.local(8), endIt = e.local(8), tmp = e.local(8);
    auto ins = [&](u32 left, u32 where) { e.call(::game::exe::fn::menu::fn_55BBE0, mp, {out, left, where, val}); e.release(mk); return out; };
    auto less = [&](u32 a, u32 b) { return u8(e.call(::game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, mp, {a, b})) != 0; };
    if (!e.r32(mp + 8)) return ins(1, e.r32(mp + 4));
    const u32 begin = e.r32(e.r32(mp + 4));
    bool tryAfter = false;
    if (hn == begin) {
        if (less(val, hn + 0xC)) return ins(1, hn);
    } else if (hn == e.r32(mp + 4)) {
        if (less(e.r32(e.r32(mp + 4) + 8) + 0xC, val)) return ins(0, e.r32(e.r32(mp + 4) + 8));
    } else {
        tryAfter = true;
        if (less(val, hn + 0xC)) {
            e.w32(it, hc); e.w32(it + 4, hn); e.call(::game::exe::fn::menu::fn_554020, it);
            const u32 prev = e.r32(it + 4);
            if (less(prev + 0xC, val)) return e.r8(e.r32(prev + 8) + 0x99) ? ins(0, prev) : ins(1, hn);
        }
    }
    if (tryAfter && less(hn + 0xC, val)) {
        e.w32(it, hc); e.w32(it + 4, hn); e.w32(endIt + 4, e.r32(mp + 4)); e.w32(endIt, mp);
        e.call(::game::exe::fn::camera::STL_InputDeviceIterator_Next_005540C0, it);
        const bool atEnd = u8(e.call(::game::exe::fn::other::fn_551E00, it, {endIt})) != 0;
        const u32 nx = e.r32(it + 4);
        if (atEnd || less(val, nx + 0xC)) return e.r8(e.r32(hn + 8) + 0x99) ? ins(0, hn) : ins(1, nx);
    }
    const u32 r = e.call(::game::exe::fn::menu::function_55BDE0, mp, {tmp, val});
    e.w32(out, e.r32(r)); e.w32(out + 4, e.r32(r + 4));
    e.release(mk);
    return out;
}

#if defined(_M_IX86)
// x86 thunk env for 006A7BE0: the exe frame (LuaStateOwner at +1C0h, frame 690h) does not fit GameEnv::mem[512].
// Same GameEnv, bigger local buffer (name hiding: the port calls e.local / e.mark / e.release on E directly).
struct Iset4BigEnv : GameEnv {
    u8 big[0x800]; u32 bused = 0;
    u32 mark() { return bused; }
    void release(u32 m) { bused = m; }
    u32 local(u32 n) { u32 p = bused; bused += (n + 15u) & ~15u; return x32::low32(big) + p; }   // the env lives on the stack (below 4 GB), never static
};
#endif
}  // namespace ci