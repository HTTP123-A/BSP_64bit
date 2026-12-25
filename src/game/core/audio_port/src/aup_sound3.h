// aup_sound3.h - audio port turn 2, part 3: DSP / channel-group configuration from Lua, sample event parameters /
// event group loading, sample-cache STL helpers, ref-counted vectors (port_audio_1211 luot 2). CHUA THU trong game.
// Lua objects (LuaObject, 0x14 bytes on the exe stack) stay in the exe: construct / iterate / destruct are called
// through e.call() on locals of the same size.
#pragma once
#include "aup_sound2.h"

namespace aup {

constexpr u32 kDspPtrReserve = ::game::exe::fn::sound::BSP_SoundSystemDspPointers_Reserve;     // thiscall(vector)(n), ret 4
constexpr u32 kGroupFxResize = ::game::exe::fn::sound::BSP_SoundGroupEffectPointers_Resize;     // thiscall(vector)(n), ret 4
constexpr u32 kGroupFxReserve = ::game::exe::fn::sound::BSP_SoundGroupEffectPointers_Reserve;    // thiscall(vector)(n), ret 4
constexpr u32 kCreateConfiguredDsp = ::game::exe::fn::sound::BSP_SoundSystem_CreateConfiguredDsp; // thiscall(sys)(LuaObject*) -> FMOD::DSP*, ret 4
constexpr u32 kLuaIsTable = ::game::exe::fn::luaObject::isTable;        // thiscall(obj) -> al
constexpr u32 kLuaConstruct = ::game::exe::fn::luaObject::construct;      // thiscall(obj)
constexpr u32 kLuaIterFirst = ::game::exe::fn::mission::firstPair;      // thiscall(table)(key*, value*), ret 8
constexpr u32 kLuaIsUnbound = ::game::exe::fn::mission::pairsOver;      // thiscall(table)(key*) -> al, ret 4
constexpr u32 kLuaToDisplay = ::game::exe::fn::script::BSP_LuaObject_ToDisplayString;      // thiscall(obj)(NativeString* out), ret 4
constexpr u32 kLuaIterNext = ::game::exe::fn::mission::nextPair;       // thiscall(table)(key*, value*), ret 8
constexpr u32 kLuaDestruct = ::game::exe::fn::lua::end;       // thiscall(obj)
constexpr u32 kLuaGetByName = ::game::exe::fn::lua::byName;      // thiscall(table)(out, name) -> eax, ret 8
constexpr u32 kLuaGetFloat = ::game::exe::fn::luaReference::getFloatOrDefault;       // thiscall(ref)(float default) -> ST0, ret 4
constexpr u32 kSysAddDsp = ::game::exe::fn::other::fn_C2DE72;         // FMOD::System::addDSP(dsp, connection*)
constexpr u32 kSysCreateChannelGroup = ::game::exe::fn::other::fn_C2DE6C;
constexpr u32 kCgSetVolume = ::game::exe::fn::other::fn_C2DE66;
constexpr u32 kCgSetPitch = ::game::exe::fn::other::fn_C2DE60;
constexpr u32 kCgAddDsp = ::game::exe::fn::other::fn_C2DE5A;
constexpr u32 kStrVolume = ::game::exe::var::text::Volume;         // "Volume"
constexpr u32 kStrPitch = ::game::exe::var::text::Pitch;          // "Pitch"
constexpr u32 kStrDSP = ::game::exe::var::text::DSP;            // "DSP"
constexpr u32 kEmptyStrB = ::game::exe::var::data::data_F8BBE0;         // "" (channel group without a name)
constexpr u32 kEmptyStrC = ::game::exe::var::data::data_F8BBEC;         // "" (sample without event / group name)
constexpr u32 kOpNew = ::game::exe::fn::crt::newMemory;             // cdecl operator new
constexpr u32 kOpNew2 = ::game::exe::fn::memory::takeBytes;            // cdecl operator new (vectors)
constexpr u32 kSampleConstruct = ::game::exe::fn::sound::BSP_SoundSample_Construct;   // thiscall(sample)(arg) -> eax, ret 4
constexpr u32 kTreeDecChecked = ::game::exe::fn::sound::STL_SoundSampleTree_DecrementCheckedIterator;    // thiscall(iterator)
constexpr u32 kExcCtor = ::game::exe::fn::other::exception;           // std::exception(const char* const&), ret 4
constexpr u32 kCxxThrow = ::game::exe::fn::other::fn_BF6885;          // _CxxThrowException(obj, info) (no return)
constexpr u32 kBadAllocVt = ::game::exe::var::rdata::rdata_D6923C;
constexpr u32 kBadAllocInfo = ::game::exe::var::rdata::rdata_E03CC0;
constexpr u32 kSampleParamsReserve = ::game::exe::fn::sound::BSP_SoundSampleParameters_Reserve; // thiscall(vector)(n), ret 4
constexpr u32 kEvGetNumParameters = ::game::exe::fn::other::fn_C2DF7A;
constexpr u32 kEpGetRange = ::game::exe::fn::other::fn_C2DF6E;
constexpr u32 kEpGetInfo = ::game::exe::fn::other::fn_C2DF68;
constexpr u32 kStrVecReserve = ::game::exe::fn::stringArray::reserve;     // thiscall(vector<NativeString>)(n), ret 4
constexpr u32 kStrVecResize = ::game::exe::fn::stringArray::resize;      // thiscall(vector<NativeString>)(n), ret 4
constexpr u32 kSplitOnByte = ::game::exe::fn::text::splitAt;       // ecx = string, dl = separator, (vector* out), ret 4
constexpr u32 kDebugPrintf = ::game::exe::fn::planes::complain;       // cdecl (fmt, ...)
constexpr u32 kFmtLoadGroup = ::game::exe::var::text::SOUND_s_mem_d_D5B13C;
constexpr u32 kLuaObjSize = 0x14;

// "key -> display string -> free" leftover of the exe loops (no visible effect except the pool calls)
template <class E> inline void lua_key_string_drop(E& e, u32 key, u32 str) {
    call_v(e, kLuaToDisplay, key, {str});
    if (const u32 p = e.r32(str + 4)) pool_return(e, p, e.r32(str) + 1);
}
// push_back on {ptr, count, cap} of pointers, grow = cap + step (min = minc), exe Reserve child
template <class E> inline void ptr_push(E& e, u32 arr, u32 v, u32 reserve, i32 step, i32 minc) {
    if (e.r32(arr + 4) == e.r32(arr + 8)) {
        i32 n = (i32)e.r32(arr + 8) + step;
        if (!(n > minc)) n = minc;
        call_v(e, reserve, arr, {(u32)n});
    }
    const u32 p = e.r32(arr) + e.r32(arr + 4) * 4u;
    if (p) e.w32(p, v);
    e.w32(arr + 4, e.r32(arr + 4) + 1);
}

// ================================================================== 00A7A980 SoundSystemDsps_Resize(n)
// Shrink loop of the exe (count -= 1 until count <= n, then count = n) collapsed to count = n (same final state).
template <class E> void dsps_resize_a7a980(E& e, u32 s, u32 n) {
    if ((i32)n > (i32)e.r32(s + 8)) call_v(e, kDspPtrReserve, s, {n});
    for (i32 i = (i32)e.r32(s + 4); i < (i32)n; ++i) {
        const u32 p = e.r32(s) + (u32)i * 4u;
        if (p) e.w32(p, 0);
    }
    e.w32(s + 4, n);
}

// ================================================================== 00A7BFE0 SoundConfiguredGroup_DestroyStorage
template <class E> void group_destroy_storage_a7bfe0(E& e, u32 s) {
    call_v(e, kGroupFxResize, s + 0xc, {0});
    call_v(e, kFree2, 0, {e.r32(s + 0xc)});
    if (const u32 p = e.r32(s + 4)) pool_return(e, p, e.r32(s) + 1);
}

// ================================================================== 00A7E0D0 SoundSystem_ConfigureSystemDsps(LuaObject* table)
// for each value of the table: CreateConfiguredDsp -> push to +134h {ptr, count, cap} -> FMOD System::addDSP.
template <class E> void configure_system_dsps_a7e0d0(E& e, u32 s, u32 tbl) {
    if (!(call_i(e, kLuaIsTable, tbl, {}) & 0xFF)) return;
    const u32 mk = e.local_mark();
    const u32 K = e.local(kLuaObjSize), V = e.local(kLuaObjSize), S = e.local(8);
    call_v(e, kLuaConstruct, K, {});
    call_v(e, kLuaConstruct, V, {});
    call_v(e, kLuaIterFirst, tbl, {K, V});
    if (!(call_i(e, kLuaIsUnbound, tbl, {K}) & 0xFF)) {
        do {
            lua_key_string_drop(e, K, S);
            const u32 dsp = call_i(e, kCreateConfiguredDsp, s, {V});
            if (dsp) {
                ptr_push(e, s + 0x134, dsp, kDspPtrReserve, 0x10, 0x10);
                const u32 r = call_i(e, kSysAddDsp, 0, {e.r32(s + 0x44), dsp, 0});
                fm_check_stats(e, r);
            }
            call_v(e, kLuaIterNext, tbl, {K, V});
        } while (!(call_i(e, kLuaIsUnbound, tbl, {K}) & 0xFF));
    }
    call_v(e, kLuaDestruct, V, {});
    call_v(e, kLuaDestruct, K, {});
    e.local_release(mk);
}

// ================================================================== 00A7DE10 SoundSystem_ConfigureChannelGroup(group, name, table)
// group: +0 NativeString name, +8 FMOD::ChannelGroup*, +0C {ptr, count, cap} DSPs. Lua: Volume (default 1),
// Pitch (default 1), DSP = table of DSP configs (CreateConfiguredDsp + ChannelGroup::addDSP).
template <class E> void configure_channel_group_a7de10(E& e, u32 s, u32 grp, u32 name, u32 tbl) {
    if (grp != name) {
        call_v(e, kStrResize, grp, {e.r32(name), 1});
        if (e.r32(name)) call_i(e, kMemcpy, 0, {e.r32(grp + 4), e.r32(name + 4), e.r32(grp)});
    }
    u32 nm = e.r32(name + 4);
    if (!nm) nm = kEmptyStrB;
    const u32 cgp = grp + 8;
    u32 r = call_i(e, kSysCreateChannelGroup, 0, {e.r32(s + 0x44), nm, cgp});
    fm_check_stats(e, r);
    const u32 mk = e.local_mark();
    const u32 tmp = e.local(kLuaObjSize);
    u32 ref = call_i(e, kLuaGetByName, tbl, {tmp, kStrVolume});
    float v = (float)call_d(e, kLuaGetFloat, ref, {kOne});          // FSTP dword of the returned ST0
    r = call_i(e, kCgSetVolume, 0, {e.r32(cgp), bitsf(v)});
    call_v(e, kLuaDestruct, tmp, {});
    fm_check_stats(e, r);
    ref = call_i(e, kLuaGetByName, tbl, {tmp, kStrPitch});
    v = (float)call_d(e, kLuaGetFloat, ref, {kOne});
    r = call_i(e, kCgSetPitch, 0, {e.r32(cgp), bitsf(v)});
    call_v(e, kLuaDestruct, tmp, {});
    fm_check_stats(e, r);
    const u32 T2 = e.local(kLuaObjSize);
    call_i(e, kLuaGetByName, tbl, {T2, kStrDSP});
    if (call_i(e, kLuaIsTable, T2, {}) & 0xFF) {
        const u32 K = e.local(kLuaObjSize), V = e.local(kLuaObjSize), S = e.local(8);
        call_v(e, kLuaConstruct, K, {});
        call_v(e, kLuaConstruct, V, {});
        call_v(e, kLuaIterFirst, T2, {K, V});
        if (!(call_i(e, kLuaIsUnbound, T2, {K}) & 0xFF)) {
            do {
                lua_key_string_drop(e, K, S);
                const u32 dsp = call_i(e, kCreateConfiguredDsp, s, {V});
                if (dsp) {
                    ptr_push(e, grp + 0xc, dsp, kGroupFxReserve, 4, 8);
                    r = call_i(e, kCgAddDsp, 0, {e.r32(cgp), dsp, 0});
                    fm_check_stats(e, r);
                }
                call_v(e, kLuaIterNext, T2, {K, V});
            } while (!(call_i(e, kLuaIsUnbound, T2, {K}) & 0xFF));
        }
        call_v(e, kLuaDestruct, V, {});
        call_v(e, kLuaDestruct, K, {});
    }
    call_v(e, kLuaDestruct, T2, {});
    e.local_release(mk);
}

// ================================================================== 00A85440 SoundSampleCache_AllocateSample(arg) -> SoundSample*
template <class E> u32 allocate_sample_a85440(E& e, u32 /*self*/, u32 arg) {
    const u32 p = call_i(e, kOpNew, 0, {0x7c});
    if (!p) return 0;
    return call_i(e, kSampleConstruct, p, {arg});
}

// ================================================================== 00A81D10 SoundSampleTree_AllocateNodes(ecx = n) -> new(n * 28)
// n > 0xFFFFFFFF / 28 -> std::bad_alloc through the exe's _CxxThrowException (not reachable in the game; the harness
// does not drive it: the exe stub path ends in int3).
template <class E> u32 tree_allocate_nodes_a81d10(E& e, u32 n) {
    if (n != 0 && 0xFFFFFFFFu / n < 0x1c) {
        const u32 l0 = e.local(16);
        e.w32(l0, 0);
        call_v(e, kExcCtor, l0 + 4, {l0});
        e.w32(l0 + 4, kBadAllocVt);
        call_v(e, kCxxThrow, 0, {l0 + 4, kBadAllocInfo});   // noreturn: throws std::bad_alloc (SEH unwind)
        e.noreturn_after_call();                              // never falls through to operator new
        return 0;
    }
    return call_i(e, kOpNew, 0, {n * 28u});
}

// ================================================================== 00A819C0 SoundSampleTree_RotateRight(node) -> eax = left child
// node: +0 left, +4 parent, +8 right, +19h is-nil; tree: +4 header (+4 root).
template <class E> u32 tree_rotate_right_a819c0(E& e, u32 tree, u32 node) {
    const u32 x = e.r32(node);
    e.w32(node, e.r32(x + 8));
    const u32 y = e.r32(x + 8);
    if (e.r8(y + 0x19) == 0) e.w32(y + 4, node);
    e.w32(x + 4, e.r32(node + 4));
    const u32 hdr = e.r32(tree + 4);
    if (node == e.r32(hdr + 4)) {
        e.w32(hdr + 4, x);
    } else {
        const u32 p = e.r32(node + 4);
        if (node == e.r32(p + 8)) e.w32(p + 8, x);
        else e.w32(p, x);
    }
    e.w32(x + 8, node);
    e.w32(node + 4, x);
    return x;
}

// ================================================================== 00A823C0 SoundSampleTree --iterator -> this
template <class E> u32 tree_predecrement_a823c0(E& e, u32 it) {
    call_v(e, kTreeDecChecked, it, {});
    return it;
}

// ================================================================== 00A83700 SoundSampleTree_ConstructNode(l, p, r, NativeString* key, color)
template <class E> u32 tree_construct_node_a83700(E& e, u32 s, u32 l, u32 p, u32 r, u32 key, u32 color) {
    e.w32(s, l);
    e.w32(s + 4, p);
    e.w32(s + 8, r);
    const u32 d = s + 0xc;
    e.w32(d, 0);
    e.w32(d + 4, 0);
    if (d != key) {
        call_v(e, kStrResize, d, {e.r32(key), 1});
        if (e.r32(key)) call_i(e, kMemcpy, 0, {e.r32(d + 4), e.r32(key + 4), e.r32(d)});
    }
    e.w32(d + 8, e.r32(key + 8));
    e.w8(s + 0x18, (u8)color);
    e.w8(s + 0x19, 0);
    return s;
}

// ================================================================== 00A893D0 SoundEventParameters_Reserve(n) (12-byte elements)
template <class E> void event_params_reserve_a893d0(E& e, u32 s, u32 n0) {
    const i32 n = (i32)n0 < 1 ? 1 : (i32)n0;
    if ((i32)e.r32(s + 8) >= n) return;
    const u32 p = call_i(e, kOpNew2, 0, {(u32)n * 12u});
    for (i32 i = 0; i < (i32)e.r32(s + 4); ++i) {
        const u32 d = p + (u32)i * 12u;
        if (!d) continue;
        const u32 src = e.r32(s) + (u32)i * 12u;
        e.w32(d, e.r32(src));
        e.w32(d + 4, e.r32(src + 4));
        e.w32(d + 8, e.r32(src + 8));
    }
    call_v(e, kFree2, 0, {e.r32(s)});
    e.w32(s, p);
    e.w32(s + 8, (u32)n);
}

// ================================================================== 00A7BBE0 SoundClassTable_Reserve(n) (ref-counted pointers)
template <class E> void class_table_reserve_a7bbe0(E& e, u32 s, u32 n0) {
    const i32 n = (i32)n0 < 1 ? 1 : (i32)n0;
    if ((i32)e.r32(s + 8) >= n) return;
    const u32 p = call_i(e, kOpNew2, 0, {(u32)n * 4u});
    for (i32 i = 0; i < (i32)e.r32(s + 4); ++i) {
        const u32 d = p + (u32)i * 4u;
        if (!d) continue;
        const u32 src = e.r32(s) + (u32)i * 4u;
        e.w32(d, 0);
        const u32 o = e.r32(src);
        if (o) { e.w32(d, o); iat_inc(e, o + 4); }
    }
    for (i32 i = 0; i < (i32)e.r32(s + 4); ++i) {
        const u32 slot = e.r32(s) + (u32)i * 4u;
        const u32 o = e.r32(slot);
        if (!o) continue;
        ref_release(e, o);
        e.w32(slot, 0);
    }
    call_v(e, kFree2, 0, {e.r32(s)});
    e.w32(s, p);
    e.w32(s + 8, (u32)n);
}

// ================================================================== 0093F950 SoundSampleParameters_Resize(n) (16-byte zeroed elements)
// The exe zeroes [count, n) four at a time then the rest, and shrinks count one by one: same final memory.
template <class E> void sample_params_resize_93f950(E& e, u32 s, u32 n) {
    if ((i32)n > (i32)e.r32(s + 8)) call_v(e, kSampleParamsReserve, s, {n});
    for (i32 i = (i32)e.r32(s + 4); i < (i32)n; ++i) {
        const u32 a = e.r32(s) + (u32)i * 16u;
        if (!a) continue;
        e.w32(a, 0); e.w32(a + 4, 0); e.w32(a + 8, 0); e.w32(a + 12, 0);
    }
    e.w32(s + 4, n);
}

// ================================================================== 00A828B0 SoundSample_ReadEventParameters
// EventSystem::getEvent(name, FMOD_EVENT_INFOONLY = 4) -> getNumParameters -> per index: {index, min, max, name}.
template <class E> void read_event_parameters_a828b0(E& e, u32 s) {
    const u32 es = e.r32(e.r32(kSoundSys) + 0x48);
    u32 nm = e.r32(s + 0x64);
    if (!nm) nm = kEmptyStrC;
    const u32 mk = e.local_mark();
    const u32 ev = e.local(4), cnt = e.local(4), prm = e.local(4), idx = e.local(4);
    u32 r = call_i(e, vfn(e, es, 0x48), nm, {es, nm, 4, ev});          // ECX = name in the exe
    fm_check_mem(e, r);
    e.w32(cnt, 0);
    r = call_i(e, kEvGetNumParameters, 0, {e.r32(ev), cnt});
    fm_check_mem(e, r);
    const u32 arr = s + 0x44;
    call_v(e, kSampleParamsReserve, arr, {e.r32(cnt)});
    for (i32 i = 0; i < (i32)e.r32(cnt); ++i) {
        sample_params_resize_93f950(e, arr, (u32)i + 1);
        const u32 off = (u32)i * 16u;
        r = call_i(e, kEvGetParameterByIndex, 0, {e.r32(ev), (u32)i, prm});
        fm_check_mem(e, r);
        u32 e0 = e.r32(arr) + off;
        r = call_i(e, kEpGetRange, 0, {e.r32(prm), e0 + 4, e0 + 8});
        fm_check_mem(e, r);
        e0 = e.r32(arr) + off;
        r = call_i(e, kEpGetInfo, 0, {e.r32(prm), idx, e0 + 0xc});
        fm_check_mem(e, r);
        e.w32(e.r32(arr) + off, (u32)i);
    }
    e.local_release(mk);
}

// ================================================================== 00A83850 SoundSample_LoadEventGroup
// name "project/group/sub/.../event" split on '/': EventProject::getGroup(parts[1]) -> EventGroup::getGroup(parts[2..n-2])
// -> loadEventData(0, 0); FMOD memory delta added to data+28h and printed through the exe debug printf.
template <class E> void load_event_group_a83850(E& e, u32 s) {
    const u32 mk = e.local_mark();
    const u32 cur0 = e.local(4), cur1 = e.local(4), vec = e.local(12);
    call_i(e, kFmMemGetStats, 0, {cur0, 0});
    e.w32(vec, 0); e.w32(vec + 4, 0); e.w32(vec + 8, 0);
    call_v(e, kStrVecReserve, vec, {8});
    const u32 sa[1] = {vec};
    e.call(kSplitOnByte, s + 0x60, sa, 1, RET_VOID, 0x2f);            // ECX = string, DL = '/'
    // memreview: "file.fev:project/group/event" with a file, project or group that does not exist (one wrong letter in a class or effect row): the exe
    // called through address 0. The sample keeps group 0 = no sound of its own; the caller asks the event system by the whole path and gets none
    auto silent = [&] {
        const u32 whole = e.r32(s + 0x5c);
        x32::glog("sound \"%s\": there is no such file, project or group; it stays silent", whole ? reinterpret_cast<const char*>(uintptr_t(whole)) : "");
        e.w32(s + 0x68, 0);
        call_v(e, kStrVecResize, vec, {0});
        call_v(e, kFree2, 0, {e.r32(vec)});
        e.local_release(mk);
    };
    const u32 owner = e.r32(s + 0x78), proj = owner ? e.r32(owner + 8) : 0;
    if (!proj || (i32)e.r32(vec + 4) < 2) return silent();
    u32 nm = e.r32(e.r32(vec) + 0xc);
    if (!nm) nm = kEmptyStrC;
    e.w32(s + 0x68, 0);                                                   // memreview: nothing found is no group, not the one asked before
    u32 r = call_i(e, vfn(e, proj, 8), nm, {proj, nm, 0, s + 0x68});   // EventProject::getGroup (ECX = name)
    fm_check_mem(e, r);
    for (i32 i = 2; i < (i32)(e.r32(vec + 4) - 1u); ++i) {
        u32 n2 = e.r32(e.r32(vec) + (u32)i * 8u + 4);
        if (!n2) n2 = kEmptyStrC;
        const u32 g = e.r32(s + 0x68);
        if (!g) return silent();
        e.w32(s + 0x68, 0);
        r = call_i(e, vfn(e, g, 0xc), n2, {g, n2, 0, s + 0x68});       // EventGroup::getGroup
        fm_check_mem(e, r);
    }
    const u32 g = e.r32(s + 0x68);
    if (!g) return silent();
    r = call_i(e, vfn(e, g, 4), e.r32(vec + 4) - 1u, {g, 0, 0});       // EventGroup::loadEventData (ECX = count-1)
    fm_check_mem(e, r);
    call_i(e, kFmMemGetStats, 0, {cur1, 0});
    const u32 d = e.r32(cur1) - e.r32(cur0);
    const u32 dat = e.r32(s + 0x78);
    e.w32(dat + 0x28, e.r32(dat + 0x28) + d);
    u32 n3 = e.r32(s + 0x54);
    if (!n3) n3 = kEmptyStrC;
    call_v(e, kDebugPrintf, 0, {kFmtLoadGroup, n3, e.r32(cur1) - e.r32(cur0)});
    call_v(e, kStrVecResize, vec, {0});
    call_v(e, kFree2, 0, {e.r32(vec)});
    e.local_release(mk);
}

}  // namespace aup
