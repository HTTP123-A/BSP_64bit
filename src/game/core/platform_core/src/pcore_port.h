// pcore_port.h - platform_core port (port_platform_core_1211, claude3, 11/12/2026; round 3 = fn 50..61). CHUA THU trong game.
// Every function = translation of the capstone listing in MOD\agents\claude3\port_platform_core_1211\asm\<addr>_*.asm
// (bsp_vanilla.exe; bsp_hybrid.exe has the same bytes for every function here, fdis "hybrid exe differs: 0").
// Template over an Env (pcore_env.h): exe memory by u32 address, unported children through e.call (harness: logged stub),
// imports through e.imp(IAT slot). No SEH frame is rebuilt (no C++ exception crosses these functions in the game).
// CRT (memcpy/sprintf/stricmp/free/operator new/_allmul) = "thay thu vien": the hybrid calls the exe copy (same as the
// original), native64 uses the 64-bit CRT; _allmul (64-bit multiply) is done inline.
// Save/profile functions (ProfileBonusRecord_Assign, SaveReader_ReadObserverRef, StorageOperation_ReadImmediate,
// PcStorage_StampValidMarker): only integer copies / stream calls, the harness compares them bit-exact.
#pragma once
#include "pcore_env.h"
#include "appc_singleton.h"   // app_core: singleton_get (same instruction sequence, reused - not rewritten)
#include "../../../entry_x64/common/driven_gate.h"   // W1 (worker32_1312): BSP.exe drives the frame (RunLoop below)

namespace pcore {

// ------------------------------------------------------------------ exe addresses
constexpr u32 kIatInterlockedExchangeAdd = ::game::exe::var::import::kernel32_InterlockedExchangeAdd;
constexpr u32 kIatSleep = ::game::exe::var::import::kernel32_Sleep;
constexpr u32 kIatEnterCS = ::game::exe::var::imports::enterCriticalSection;
constexpr u32 kIatLeaveCS = ::game::exe::var::imports::leaveCriticalSection;
constexpr u32 kIatCreateFileA = ::game::exe::var::imports::createFile;
constexpr u32 kIatCloseHandle = ::game::exe::var::imports::closeHandle;
constexpr u32 kIatGetSystemTime = ::game::exe::var::imports::systemTime;
constexpr u32 kIatSystemTimeToFileTime = ::game::exe::var::imports::toFileTime;
constexpr u32 kIatSetFileTime = ::game::exe::var::imports::setFileTime;
constexpr u32 kIatPeekMessageA = ::game::exe::var::import::user32_PeekMessageA;
constexpr u32 kIatDispatchMessageA = ::game::exe::var::import::user32_DispatchMessageA;
constexpr u32 kIatTranslateMessage = ::game::exe::var::import::user32_TranslateMessage;
constexpr u32 kIatShowCursor = ::game::exe::var::import::user32_ShowCursor;
constexpr u32 kXLivePreTranslateMessage = ::game::exe::fn::network::XLivePreTranslateMessage;   // thunk jmp [0xCE25DC], stdcall 1 arg
constexpr u32 kOperatorNew = ::game::exe::fn::crt::newMemory;                // cdecl
constexpr u32 kFree = ::game::exe::fn::ship::deleteSlot;                       // cdecl
constexpr u32 kFree2 = ::game::exe::fn::crt::free;                      // cdecl (jmp _free)
constexpr u32 kMemcpy = ::game::exe::fn::other::memcpy;                     // cdecl
constexpr u32 kSprintf = ::game::exe::fn::other::sprintf;                    // cdecl
constexpr u32 kStricmp = ::game::exe::fn::other::stricmp;                    // cdecl
constexpr u32 kStringResize = ::game::exe::fn::other::BSP_NativeString_Resize;               // thiscall (len, keep) ret 8
constexpr u32 kPoolGetSingleton = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton;
constexpr u32 kPoolReturnBlock = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock;            // thiscall (ptr, size, 1) ret 12

// ------------------------------------------------------------------ helpers (inlined exe idioms)
// NativeString {u32 len; char* data} assignment as the exe inlines it everywhere:
//   Resize(dst, src.len, 1); if (src.len) memcpy(dst.data, src.data, dst.len)  (dst.len read AFTER the resize)
template <class E>
inline void str_assign_body(E& e, u32 dst, u32 src) {
    call_v(e, kStringResize, dst, {e.r32(src), 1});
    if (e.r32(src) != 0) call_v(e, kMemcpy, 0, {e.r32(dst + 4), e.r32(src + 4), e.r32(dst)});
}
// pooled string release: if (data) SizedStoragePool_GetSingleton()->ReturnBlock(data, len + 1, 1)
template <class E>
inline void pool_release(E& e, u32 data, u32 len) {
    if (!data) return;
    const u32 pool = call_i(e, kPoolGetSingleton, 0, {});
    call_v(e, kPoolReturnBlock, pool, {data, len + 1, 1});
}
template <class E>
inline u32 xadd(E& e, u32 a, u32 v) { return (u32)e.xadd(a, (i32)v, kIatInterlockedExchangeAdd); }

// ================================================================== Profiler
// 00BE3260 BSP_Profiler_BeginCounterRecord (ret 0). 18.75% "inclusive" in CLUSTERS_KHAC is the stack-scan artefact:
// a 25-instruction leaf (InterlockedExchangeAdd + QPC).
template <class E>
void profiler_begin_record_be3260(E& e, u32 rec) {
    e.w32(rec + 0x24, e.r32(rec + 0x24) + 1);
    if (xadd(e, rec + 0x20, 1) != 0) return;
    const u32 t = e.local(8);
    imp_v(e, kIatQueryPerformanceCounter, {t});
    const u32 lo = e.r32(t), hi = e.r32(t + 4);
    const bool zero = (e.r32(rec) | e.r32(rec + 4)) == 0;
    e.w32(rec + 8, lo);
    e.w32(rec + 0xC, hi);
    if (zero) {
        e.w32(rec + 0x10, lo);
        e.w32(rec + 0x14, hi);
    }
}

// shared tail of 00BE32B0 / 00BE3660: if (--rec.depth == 0) { t = QPC; rec.total += t - rec.start; rec.last = t; }
template <class E>
void profiler_end_record_body(E& e, u32 rec) {
    if ((i32)e.xdec(rec + 0x20, kIatInterlockedDecrement) != 0) return;
    const u32 t = e.local(8);
    imp_v(e, kIatQueryPerformanceCounter, {t});
    const u32 lo = e.r32(t), hi = e.r32(t + 4);
    const u64 now = ((u64)hi << 32) | lo;
    const u64 start = ((u64)e.r32(rec + 0xC) << 32) | e.r32(rec + 8);
    const u64 tot = (((u64)e.r32(rec + 4) << 32) | e.r32(rec)) + (now - start);
    e.w32(rec, (u32)tot);
    e.w32(rec + 0x18, lo);
    e.w32(rec + 0x1C, hi);
    e.w32(rec + 4, (u32)(tot >> 32));
}

// 00BE32B0 BSP_ProfilerCounterRecord_End (ret 0)
template <class E>
void profiler_record_end_be32b0(E& e, u32 rec) { profiler_end_record_body(e, rec); }

// 00BE3640 BSP_Profiler_BeginCounter (ret 4): rec = counters[idx] (40-byte records at +14h)
template <class E>
void profiler_begin_counter_be3640(E& e, u32 self, u32 idx) {
    if (idx == 0) return;
    profiler_begin_record_be3260(e, e.r32(self + 0x14) + idx * 40);
}

// 00BE3660 BSP_Profiler_EndCounter (ret 4)
template <class E>
void profiler_end_counter_be3660(E& e, u32 self, u32 idx) {
    if (idx == 0) return;
    profiler_end_record_body(e, e.r32(self + 0x14) + idx * 40);
}

// 00BE3310 BSP_PerfCounter_CalibrateTicksPerSecond (ret 0, ST0 = fild of the int64 product): ticks in 100 ms * 10
// (0BF7DF0 = _allmul: `mov eax,[esp+8]; mov ecx,[esp+10h]; or ecx,eax` fast path, verified in the harness)
template <class E>
double perfcounter_calibrate_be3310(E& e) {
    const u32 a = e.local(8), b = e.local(8);
    imp_v(e, kIatQueryPerformanceCounter, {a});
    imp_v(e, kIatSleep, {100});
    imp_v(e, kIatQueryPerformanceCounter, {b});
    const u64 ta = ((u64)e.r32(a + 4) << 32) | e.r32(a);
    const u64 tb = ((u64)e.r32(b + 4) << 32) | e.r32(b);
    const int64_t q = (int64_t)((tb - ta) * 10u);   // _allmul (low 64 bits)
    return (double)q;
}

// 004C1DD0 BSP_Profiler_GetInstance (ret 0) = app_core singleton_get: global 0109DB50, new(0x30), Profiler_Construct
constexpr appc::SingletonDef kProfilerSingleton = {::game::exe::fn::other::BSP_Profiler_GetInstance, ::game::exe::var::data::data_109DB50, 0x30, ::game::exe::fn::other::BSP_Profiler_Construct};
template <class E>
u32 profiler_get_instance_4c1dd0(E& e) { return appc::singleton_get(e, kProfilerSingleton); }

// ================================================================== static init / misc
// 00CCD6A0 BSP_ObserverDispatchStorage_StaticPublish (ret 0)
template <class E>
u32 observer_static_publish_ccd6a0(E& e) {
    const u32 v = call_i(e, ::game::exe::fn::other::BSP_ObserverDispatchOwner_Get, 0, {}) + 4;
    e.w32(::game::exe::var::shared::telling, v);
    return v;
}

// 00CE10F0 BSP_Static_DestroyPhysicalProviderPool: mov ecx, 0109DBF0; jmp NativePhysicalProviderPool_Destroy
template <class E>
u32 static_destroy_provider_pool_ce10f0(E& e) { return call_i(e, ::game::exe::fn::other::BSP_NativePhysicalProviderPool_Destroy, ::game::exe::var::physicalProviderPool::pool, {}); }

// 00BD9F90 BSP_FileManager_SetCachedLoad (ret 4)
template <class E>
void filemanager_set_cached_load_bd9f90(E& e, u32 self, u32 v) { e.w8(self + 0x78, (u8)v); }

// 00CDF500 BSP_EntityRegistry_DestroyIdPair (ret 0, atexit)
template <class E>
void entity_registry_destroy_pair_cdf500(E& e) {
    call_v(e, ::game::exe::fn::scene::EntityRegistry_DestroyIdTableSlotsPlain, ::game::exe::var::mission::otherEntityIds, {});
    call_v(e, ::game::exe::fn::scene::EntityRegistry_DestroyIdTableSlotsPlain, ::game::exe::var::mission::entityIds, {});
}

// 00B31D20 BSP_DeclarationRegistry_Acquire (ret 4): InterlockedIncrement(&p->refs); return p
template <class E>
u32 declaration_acquire_b31d20(E& e, u32 p) {
    e.xinc(p + 4, kIatInterlockedIncrement);
    return p;
}

// 00B316A0 BSP_NativeDeclarationRecordArray_Destroy (ret 0)
template <class E>
void declaration_array_destroy_b316a0(E& e, u32 self) {
    call_v(e, ::game::exe::fn::other::BSP_NativeDeclarationRecordArray_Resize, self, {0});
    call_v(e, kFree2, 0, {e.r32(self)});
}

// 00BB8E00 BSP_MPKG_EntryExists (ret 4, AL): linear search of 24h-byte entries {NativeString name; ...}
template <class E>
u32 mpkg_entry_exists_bb8e00(E& e, u32 self, u32 name) {
    if ((i32)e.r32(self + 0x2C) <= 0) return 0;
    u32 off = 0;
    for (i32 i = 0;;) {
        const u32 ent = e.r32(self + 0x28) + off;
        const u32 el = e.r32(ent);
        const u32 nl = e.r32(name);
        if (nl == el) {
            u32 r;
            if (nl == 0) r = el ? 0xFFFFFFFFu : 0u;      // neg/sbb (el == 0 here)
            else if (el == 0) r = 1;
            else r = call_i(e, kStricmp, 0, {e.r32(name + 4), e.r32(ent + 4)});
            if (r == 0) return 1;
        }
        ++i;
        off += 0x24;
        if (!(i < (i32)e.r32(self + 0x2C))) return 0;
    }
}

// ================================================================== StructuredNode (save/profile tree reader)
// 00715BF0 BSP_StructuredNode_HasRemaining (ret 0)
template <class E>
u32 structured_has_remaining_715bf0(E& e, u32 h) {
    const u32 n = e.r32(h);
    return (n && e.r32(n + 0x20)) ? 1u : 0u;
}
// 00BE99E0 BSP_StructuredNode_ReadU32Discarded / 00BE99F0 _ReadDwordSlot38 (ret 0): child(stream = node+8, &node.remaining)
template <class E>
u32 structured_read_dword(E& e, u32 h, u32 child) {
    const u32 n = e.r32(h);
    return call_i(e, child, e.r32(n + 8), {n + 0x20});
}
// 00BE9A80 BSP_StructuredNode_ReadU32ToOutParam (ret 4): *out = ReadDwordSlot34(...); return handle
template <class E>
u32 structured_read_u32_out_be9a80(E& e, u32 h, u32 out) {
    const u32 v = structured_read_dword(e, h, ::game::exe::fn::files::BSP_StreamReader_ReadDwordSlot34AndDebit);
    e.w32(out, v);
    return h;
}
// 00BE9B80 BSP_StructuredNodeRef_Release (ret 0, returns the ref) / 00BE9ED0 BSP_StructuredNodeHandle_Release (void)
template <class E>
void structured_ref_release_body(E& e, u32 ref) {
    const u32 p = e.r32(ref);
    if (!p) return;
    if (e.xdec(p + 4, kIatInterlockedDecrement) == 0) call_v(e, vfn(e, p, 0), p, {});
    e.w32(ref, 0);
}
template <class E>
u32 structured_ref_release_be9b80(E& e, u32 ref) { structured_ref_release_body(e, ref); return ref; }
template <class E>
void structured_handle_release_be9ed0(E& e, u32 ref) { structured_ref_release_body(e, ref); }

// 00BE9DF0 BSP_StructuredNode_Destroy (ret 0)
template <class E>
void structured_node_destroy_be9df0(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_D68BB4);
    if (e.r32(s + 8)) {
        const u32 par = e.r32(s + 0xC);
        if (par) e.w32(par + 0x20, e.r32(par + 0x20) - e.r32(s + 0x1C));
        const u32 rd = e.r32(s + 8);
        e.w32(rd + 0x60, e.r32(rd + 0x60) - 1);
        e.w32(s + 8, 0);
    }
    pool_release(e, e.r32(s + 0x14), e.r32(s + 0x10));
    call_v(e, ::game::exe::fn::counted::end, s, {});
}
// 00BE9FC0 BSP_StructuredNode_DeletingDestructor (ret 4)
template <class E>
u32 structured_node_delete_be9fc0(E& e, u32 s, u32 flags) {
    structured_node_destroy_be9df0(e, s);
    if (flags & 1) call_v(e, kFree, 0, {s});
    return s;
}
// 00BE9F10 BSP_StructuredReader_Destroy (ret 0)
template <class E>
void structured_reader_destroy_be9f10(E& e, u32 s) {
    pool_release(e, e.r32(s + 0x6C), e.r32(s + 0x68));
    call_v(e, ::game::exe::fn::other::fn_BF7C6E, 0, {s + 0x10, 8, 0xA, ::game::exe::fn::other::BSP_NativeString_DestroyStorage});   // `eh vector destructor iterator'(p, 8, 10, NativeString dtor)
    call_v(e, ::game::exe::fn::files::BSP_StreamReader_Destroy, s, {});
}
// 00BE9FE0 BSP_StructuredNode_ReadString (ret 4, sret)
template <class E>
u32 structured_read_string_be9fe0(E& e, u32 node, u32 out) {
    call_v(e, ::game::exe::fn::files::BSP_StreamReader_ReadStringAndDebit, e.r32(node + 8), {out, node + 0x20});
    return out;
}
// 00BEA680 BSP_StructuredNode_CreateChild (ret 4, sret handle)
template <class E>
u32 structured_create_child_bea680(E& e, u32 h, u32 out) {
    const u32 p = call_i(e, kOperatorNew, 0, {0x24});
    if (p) {
        const u32 r = call_i(e, ::game::exe::fn::other::BSP_StructuredNode_ConstructChild, p, {e.r32(h)});
        e.w32(out, r);
    } else {
        e.w32(out, 0);
    }
    return out;
}

// ================================================================== save / profile / storage
// 0061F4A0 BSP_ProfileBonusRecord_Assign (ret 4): 3 NativeStrings + dword
template <class E>
u32 profile_bonus_assign_61f4a0(E& e, u32 dst, u32 src) {
    if (dst != src) str_assign_body(e, dst, src);
    if (dst + 8 != src + 8) str_assign_body(e, dst + 8, src + 8);
    if (dst + 0x10 != src + 0x10) str_assign_body(e, dst + 0x10, src + 0x10);
    e.w32(dst + 0x18, e.r32(src + 0x18));
    return dst;
}

// 006E6A60 BSP_SaveReader_ReadObserverRef (ecx = reader, EDX = owner, ret 8): reader->ReadValue(a0, a1, {4, &id});
// owner.ref(+14h) = id with Observer unregister/register.
template <class E>
void savereader_read_observer_ref_6e6a60(E& e, u32 rd, u32 owner, u32 a0, u32 a1) {
    const u32 L = e.local(4);
    e.w32(L, rd);                         // `push ecx` slot: initial value = ECX
    call_v(e, vfn(e, rd, 0x10), rd, {a0, a1, 4, L});
    const u32 id = e.r32(L);
    const u32 old = e.r32(owner + 0x14);
    if (old == id) return;
    if (old) e.call(::game::exe::fn::entity::watchEnds, old, nullptr, 0, RET_VOID, owner);
    e.w32(owner + 0x14, id);
    if (id) e.call(::game::exe::fn::entity::watch, id, nullptr, 0, RET_VOID, owner);
}

// 00BD4380 BSP_StorageOperation_ReadImmediate (ret 8)
template <class E>
void storage_read_immediate_bd4380(E& e, u32 op, u32 path, u32 a1) {
    if (op + 0x24 != path) str_assign_body(e, op + 0x24, path);
    e.w32(op + 0x2C, a1);
    call_v(e, ::game::exe::fn::files::BSP_StorageOperation_ReadArchive, op, {});
    e.w32(op + 8, e.r8(op + 0x20) != 0 ? 1u : 0u);
}

// 00BEAF70 BSP_PcStorage_StampValidMarker (ret 4): writes "<fmt>" marker file, stamps its time; on failure flag +20h
template <class E>
void pcstorage_stamp_marker_beaf70(E& e, u32 self, u32 name) {
    const u32 ft = e.local(8), st = e.local(16), buf = e.local(0xF4);
    u32 nm = e.r32(name + 4);
    if (!nm) nm = ::game::exe::var::strings::missing;
    u32 dir = e.r32(self + 0x534);
    if (!dir) dir = ::game::exe::var::strings::missing;
    call_v(e, kSprintf, 0, {buf, ::game::exe::var::text::s_s_s, dir, nm, e.r32(::game::exe::var::data::data_E15320)});
    const u32 h = imp_v(e, kIatCreateFileA, {buf, 0x40000000, 2, 0, 2, 0, 0});
    if (h != 0xFFFFFFFFu) {
        imp_v(e, kIatGetSystemTime, {st});
        imp_v(e, kIatSystemTimeToFileTime, {st, ft});
        const bool ok = imp_v(e, kIatSetFileTime, {h, 0, 0, ft}) != 0;
        imp_v(e, kIatCloseHandle, {h});
        if (ok && (u8)call_i(e, vfn(e, self, 0x20), self, {name}) != 0) return;
    }
    e.w8(self + 0x20, 1);
}

// ================================================================== PhysicalDirectory / FileProvider
// 00BF0FB0 BSP_FileProvider_ResolveLogicalName (ret 8, AL)
template <class E>
u32 fileprovider_resolve_bf0fb0(E& e, u32 self, u32 src, u32 dst) {
    if ((u8)call_i(e, vfn(e, self, 0x10), self, {src}) == 0) return 0;
    if (dst != src) str_assign_body(e, dst, src);
    return 1;
}

// 00BF2FC0 BSP_PhysicalProviderPool_ReturnSlot (ret 4): free-list of u16 slot indices per 3Ch-byte block
template <class E>
void provider_pool_return_slot_bf2fc0(E& e, u32 self, u32 item) {
    const u32 cs = self + 0xC;
    imp_v(e, kIatEnterCS, {cs});
    e.w32(cs + 0x18, e.r32(cs + 0x18) + 1);
    const u32 blk_idx = e.r32(item + 0x38);
    const u32 blk = e.r32(e.r32(self + 0x28) + blk_idx * 4);
    const i32 slot = (i32)(item - blk) / 60;
    const u32 n = e.r16(blk + 0x1F0);
    e.w16(blk + n * 2 + 0x1E0, (u16)slot);
    e.w16(blk + 0x1F0, (u16)(e.r16(blk + 0x1F0) + 1));
    if (blk_idx < e.r32(self + 0x34)) e.w32(self + 0x34, blk_idx);
    e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
    imp_v(e, kIatLeaveCS, {cs});
}

// 00BF3970 BSP_PhysicalDirectory_BuildPath (ret 8, sret): out = root + name; '/' -> '\\' after the root part
template <class E>
u32 physdir_build_path_bf3970(E& e, u32 self, u32 out, u32 name) {
    const u32 root = self + 8;
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Concat, root, {out, name});
    for (u32 i = e.r32(root); i < e.r32(out); ++i) {
        const u32 c = e.r32(out + 4) + i;
        if (e.r8(c) == '/') e.w8(c, '\\');
    }
    return out;
}

// 00BF39C0 BSP_PhysicalDirectory_ReplacePathIfExists (ret 4, AL)
template <class E>
u32 physdir_replace_if_exists_bf39c0(E& e, u32 self, u32 path) {
    if ((u8)call_i(e, vfn(e, self, 0x10), self, {path}) == 0) return 0;
    const u32 tmp = e.local(8);
    const u32 r = call_i(e, vfn(e, self, 0x1C), self, {tmp, path});
    if (path != r) str_assign_body(e, path, r);
    pool_release(e, e.r32(tmp + 4), e.r32(tmp));
    return 1;
}

// ================================================================== Win32Platform
// 00BEC1A0 BSP_Win32Platform_RunLoop (ret 0)
template <class E>
void platform_run_loop_bec1a0(E& e, u32 self) {
    const u32 msg = e.local(0x1C);
    do {
        if (imp_v(e, kIatPeekMessageA, {msg, 0, 0, 0, 1}) != 0) {
            if (call_i(e, kXLivePreTranslateMessage, 0, {msg}) == 0) {
                imp_v(e, kIatTranslateMessage, {msg});
                imp_v(e, kIatDispatchMessageA, {msg});
            }
        } else if (e.r8(self + 0x42) != 0) {
            const bspe::DrivenFrameFn d = bspe::g_drivenFrame;   // W1: set only in bsp_ultra.dll while BSP.exe drives (null in every harness)
            if (!d || !d(self)) call_v(e, vfn(e, self, 0x20), self, {});
        }
    } while (e.r8(self + 0x181) == 0);
    e.w8(self + 0x43, 1);
}

// 00BECCD0 BSP_Win32Platform_PumpLoadMessages (ret 0)
template <class E>
void platform_pump_load_messages_beccd0(E& e, u32 self) {
    const u32 msg = e.local(0x1C);
    for (;;) {
        if (imp_v(e, kIatPeekMessageA, {msg, 0, 0, 0, 1}) == 0) break;
        if (call_i(e, kXLivePreTranslateMessage, 0, {msg}) != 0) continue;
        imp_v(e, kIatTranslateMessage, {msg});
        imp_v(e, kIatDispatchMessageA, {msg});
    }
    call_v(e, ::game::exe::fn::other::BSP_Win32Platform_UpdateCursorFocusState, self, {1});   // Win32Platform_UpdateCursorFocusState(1) (exe entry: hooked or not)
}

// 00BECB20 BSP_Win32Platform_UpdateCursorFocusState (ret 4). Globals: F8ABE8 XLiveSystem, F8BBF4 input backend,
// 109DB8E cursor shown, 109DB8F pending release, 109DB90 last overlay state.
constexpr u32 kXLive = ::game::exe::var::users, kInput = ::game::exe::var::inputDevices, kCurShown = ::game::exe::var::data::data_109DB8E, kPending = ::game::exe::var::data::data_109DB8F, kLastOv = ::game::exe::var::data::data_109DB90;
template <class E>
void platform_mouse_release(E& e, u32 self, bool arg) {   // ResetMouseFocus + input->vt4(0.1f) when arg
    call_v(e, ::game::exe::fn::camera_and_input::Platform_ResetMouseFocus_Provisional, self, {});
    if (arg) {
        const u32 in = e.r32(kInput);
        call_v(e, vfn(e, in, 4), in, {::game::exe::floatBits(0.1f)});       // fld [00D7A2F0] (0.1f) / fstp [esp]
    }
}
template <class E>
void platform_update_cursor_becb20(E& e, u32 self, u32 arg_) {
    const bool arg = (u8)arg_ != 0;
    if (!e.r32(kXLive)) return;
    if (!e.r32(kInput)) return;
    if (!call_i(e, ::game::exe::fn::menu::device, e.r32(kInput), {1, 0})) return;
    if (arg) call_v(e, ::game::exe::fn::network::BSP_XLiveSystem_Pump, e.r32(kXLive), {});
    const u8 ov = e.r8(e.r32(kXLive) + 0x3E8);             // overlay (guide) active
    const u8 al = (e.r8(self + 0x41) != 0 && ov == 0) ? 0 : 1;
    bool bl = false;
    enum { X, Y, Z, W } at;
    if (ov != 0) {
        if (e.r8(kLastOv) == 0) {
            call_v(e, ::game::exe::fn::camera_and_input::Platform_ResetMouseFocus_Provisional, self, {});
            bl = true;
            const u32 dev = call_i(e, ::game::exe::fn::menu::device, e.r32(kInput), {1, 0});
            call_v(e, ::game::exe::fn::camera_and_input::MouseInput_SetCooperativeLevel_Provisional, dev, {6});
            if (arg) {
                const u32 in = e.r32(kInput);
                call_v(e, vfn(e, in, 4), in, {::game::exe::floatBits(0.1f)});
            }
        }
        at = X;
    } else if (e.r8(kLastOv) == 0) {
        at = X;
    } else if (al) {
        e.w8(kPending, 1);
        at = Y;
    } else {
        at = Z;
    }
    if (at == X) {
        if (e.r8(kPending) != 0) at = al ? Y : Z;
        else at = al ? Y : W;
    }
    if (at == Z) {
        call_v(e, ::game::exe::fn::camera_and_input::Platform_ResetMouseFocus_Provisional, self, {});
        bl = true;
        if (arg) {
            const u32 in = e.r32(kInput);
            call_v(e, vfn(e, in, 4), in, {::game::exe::floatBits(0.1f)});
        }
        e.w8(kPending, 0);
        at = W;
    }
    if (at == Y) {
        if (e.r8(kCurShown) == 0) {
            e.w8(kCurShown, 1);
            while ((i32)imp_v(e, kIatShowCursor, {1}) < 0) {}
            e.w8(kLastOv, ov);
            return;
        }
        if (al) {
            e.w8(kLastOv, ov);
            return;
        }
        at = W;
    }
    // W
    if (e.r8(kCurShown) != 0) {
        if (!bl) platform_mouse_release(e, self, arg);
        e.w8(kCurShown, 0);
        while ((i32)imp_v(e, kIatShowCursor, {0}) >= 0) {}
    }
    e.w8(kLastOv, ov);
}


// ================================================================== round 2 (port_platform_core_1211 luot 2, 11/12)
constexpr u32 kIatGetFileAttributesA = ::game::exe::var::import::kernel32_GetFileAttributesA;
constexpr u32 kIatGetFileSizeEx = ::game::exe::var::imports::fileSize;
constexpr u32 kIatGetOverlappedResult = ::game::exe::var::import::kernel32_GetOverlappedResult;
constexpr u32 kIatReadFile = ::game::exe::var::imports::readFile;
constexpr u32 kIatGetLastError = ::game::exe::var::import::kernel32_GetLastError;
constexpr u32 kDbgLog = ::game::exe::fn::planes::complain;          // cdecl variadic trace (fmt, ...): called through the exe like the original
constexpr u32 kOperatorNew2 = ::game::exe::fn::memory::takeBytes;    // cdecl (jmp operator_new)
constexpr u32 kStrEqualsI = ::game::exe::fn::menu::equalNames;      // NativeString_EqualsInsensitive thiscall(other) ret 4, AL
constexpr u32 kStrDestroy = ::game::exe::fn::other::BSP_NativeString_DestroyStorage;      // NativeString_DestroyStorage thiscall
constexpr u32 kStrAssignHeader = ::game::exe::fn::other::BSP_NativeString_AssignHeader; // thiscall(src NativeString*) ret 4
constexpr u32 kEmptyCStr = ::game::exe::var::data::data_109DBEC;      // "" used when a NativeString has no data
template <class E, class... A>
inline void dbg_log(E& e, A... a) { call_v(e, kDbgLog, 0, {(u32)a...}); }

// 00BF3F70 BSP_PhysicalDirectory_Exists (ret 4, AL). Locals (exe frame E = esp after the prolog): E+10 iterator
// {container, node} (first holds self+20h), E+18 resolved path S1, E+20 file name S3, E+28 "\\"-string S2 / end iterator.
template <class E>
u32 physdir_exists_bf3f70(E& e, u32 self, u32 path) {
    if (e.r32(path) == 0) return 0;
    const u32 it = e.local(8), s1 = e.local(8), s3 = e.local(8), s2 = e.local(8);
    e.w32(it, self + 0x20);
    if ((u8)call_i(e, kStrEqualsI, path, {self + 0x20}) != 0) return 1;
    if (e.r8(self + 0x28) != 0) return 1;
    call_v(e, vfn(e, self, 0x1C), self, {s1, path});
    if (e.r8(self + 0x28) == 0 && e.r32(self + 0x34) != 0) {
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, s2, {::game::exe::var::rdata::rdata_CE7898});
        const u32 pos = call_i(e, ::game::exe::fn::other::BSP_NativeString_ReverseFindHeader, path, {s2, 0x7FFFFFFFu});
        call_v(e, kStrDestroy, s2, {});
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Substring, path, {s3, pos + 1, 0x7FFFFFFFu});
        const u32 set = self + 0x2C;
        call_v(e, ::game::exe::fn::scene::PhysicalDirectory_FindIndexedName, set, {it, s3});
        e.w32(s2 + 4, e.r32(set + 4));     // end iterator {set, set.head}
        e.w32(s2, set);
        bool found = false;
        if ((u8)call_i(e, ::game::exe::fn::other::STL_inst_00bd92c0, it, {s2}) == 0) {
            u32 esi = e.r32(it), edi = e.r32(it + 4);
            for (;;) {
                if (!esi) invalid_param(e);
                if (edi == e.r32(esi + 4)) invalid_param(e);
                if ((u8)call_i(e, kStrEqualsI, edi + 0x14, {path}) != 0) { found = true; break; }
                call_v(e, ::game::exe::fn::other::BSP_PhysicalDirectory_AdvanceIndexIterator, it, {});                 // PhysicalDirectory_AdvanceIndexIterator
                esi = e.r32(it);
                if (!esi || esi != set) invalid_param(e);
                edi = e.r32(it + 4);
                if (edi == e.r32(s2 + 4)) break;
                if (!esi) invalid_param(e);
                if (edi == e.r32(esi + 4)) invalid_param(e);
                if ((u8)call_i(e, ::game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, edi + 0xC, {s3}) != 0) break;   // NativeString_NotEqualCaseInsensitive
            }
        }
        call_v(e, kStrDestroy, s3, {});
        call_v(e, kStrDestroy, s1, {});
        return found ? 1u : 0u;
    }
    u32 nm = e.r32(s1 + 4);
    if (!nm) nm = kEmptyCStr;
    const u32 attr = imp_v(e, kIatGetFileAttributesA, {nm});
    const u32 tgt = e.r32(it);                                 // ecx = [E+10] = self+20h
    const bool ok = attr != 0xFFFFFFFFu;
    if (ok) call_v(e, kStrAssignHeader, tgt, {path});
    else call_v(e, ::game::exe::fn::other::BSP_NativeString_AssignCString, tgt, {::game::exe::var::strings::empty});                 // NativeString_AssignCString
    pool_release(e, e.r32(s1 + 4), e.r32(s1));
    return ok ? 1u : 0u;
}

// 00BEA250 BSP_StructuredNode_ConstructChild (ret 4, returns this)
template <class E>
u32 structured_construct_child_bea250(E& e, u32 s, u32 par) {
    e.w32(s, ::game::exe::vtable::EffectsCounted);
    e.w32(s + 4, 1);
    e.w32(s, ::game::exe::var::rdata::rdata_D68BB4);
    e.w32(s + 8, e.r32(par + 8));
    e.w32(s + 0xC, par);
    e.w32(s + 0x10, 0);
    e.w32(s + 0x14, 0);
    const u32 depth = e.r32(par + 0x18) + 1;
    const u32 tmp = e.local(8);
    const u32 key = e.r32(s + 0xC) + 0x20;
    e.w32(s + 0x18, depth);
    const u32 r = call_i(e, ::game::exe::fn::files::BSP_StreamReader_ReadStringAndDebit, e.r32(s + 8), {tmp, key});    // StreamReader_ReadStringAndDebit
    if (r != s + 0x10) str_assign_body(e, s + 0x10, r);
    pool_release(e, e.r32(tmp + 4), e.r32(tmp));
    const u32 v = call_i(e, ::game::exe::fn::files::BSP_StreamReader_ReadDwordSlot34AndDebit, e.r32(s + 8), {e.r32(s + 0xC) + 0x20});
    e.w32(s + 0x1C, v);
    e.w32(s + 0x20, v);
    const u32 rd = e.r32(s + 8);
    const u32 n = e.r32(rd + 0x60);
    const u32 slot = rd + 0x10 + n * 8;
    e.w32(rd + 0x60, n + 1);
    if (slot != s + 0x10) str_assign_body(e, slot, s + 0x10);
    return s;
}

// 00BF4BA0 BSP_PhysicalDirectory_Open (ret 8): stream = pool.Acquire(); stream.Open(resolve(name), mode)
template <class E>
u32 physdir_open_bf4ba0(E& e, u32 self, u32 name, u32 mode) {
    const u32 pool = call_i(e, ::game::exe::fn::scene::PhysicalStreamPool_GetSingleton, self, {});                // PhysicalStreamPool_GetSingleton (ECX = self)
    const u32 st = call_i(e, ::game::exe::fn::files::BSP_PhysicalStreamPool_Acquire, pool + 4, {});
    const u32 tmp = e.local(8);
    const u32 r = call_i(e, vfn(e, self, 0x1C), self, {tmp, name});
    call_v(e, ::game::exe::fn::scene::PhysicalStream_OpenThunk, st, {r, mode});                            // PhysicalStream_OpenThunk
    pool_release(e, e.r32(tmp + 4), e.r32(tmp));
    if ((u8)call_i(e, vfn(e, st, 0x18), st, {}) != 0) return st;
    if (e.xdec(st + 4, kIatInterlockedDecrement) == 0) call_v(e, vfn(e, st, 0), st, {});
    return 0;
}

// 00BF46B0 BSP_PhysicalDirectory_PollReadCompletions (ret 0): pending queue at self+14h ({ptr, count}), 38h-byte entries
template <class E>
void physdir_poll_bf46b0(E& e, u32 self) {
    i32 i = 0;
    if ((i32)e.r32(self + 0x18) <= 0) return;
    const u32 q = self + 0x14;
    u32 off = 0;
    const u32 tr = e.local(4);
    do {
        const u32 ent = e.r32(q) + off;
        const u32 ov = e.r32(ent + 4);
        if (e.r32(ov) == 0x103) {          // STATUS_PENDING
            ++i;
            off += 0x38;
            continue;
        }
        if (imp_v(e, kIatGetOverlappedResult, {e.r32(ent), ov, tr, 0}) == 0) {
            const u32 err = imp_v(e, kIatGetLastError, {});
            u32 nm = e.r32(e.r32(q) + off + 0x24);
            if (!nm) nm = kEmptyCStr;
            dbg_log(e, ::game::exe::var::text::cPhysicalDirectoryX86_OpenFileOverlapped, err, nm);
        } else {
            const u32 esi = e.r32(q) + off;
            if (e.r32(esi + 8) == 1) {
                dbg_log(e, ::game::exe::var::text::cPhysicalDirectoryX86_Tick_before_memory);
                const u32 ms = call_i(e, ::game::exe::fn::scene::MemoryStream_CreateFromCopy, e.r32(esi + 0x10), {e.r32(esi + 0x18), e.r32(esi + 0x1C)});
                dbg_log(e, ::game::exe::var::text::cPhysicalDirectoryX86_Tick_before_callba);
                const u32 en = e.r32(q) + off;
                call_v(e, e.r32(en + 0x30), 0, {ms, en + 0x20, en + 0x28});   // stdcall completion callback
                if (e.xdec(ms + 4, kIatInterlockedDecrement) == 0) call_v(e, vfn(e, ms, 0), ms, {});
            }
        }
        const u32 en = e.r32(q) + off;
        call_v(e, kFree, 0, {e.r32(en + 0xC)});
        if (e.r32(en + 4)) {
            call_v(e, kFree, 0, {e.r32(en + 4)});
            e.w32(en + 4, 0);
        }
        imp_v(e, kIatCloseHandle, {e.r32(en)});
        call_v(e, ::game::exe::fn::scene::PhysicalPendingQueue_Erase, q, {(u32)i});                              // PhysicalPendingQueue_Erase(i)
    } while (i < (i32)e.r32(self + 0x18));
}

// 00BF43B0 BSP_PhysicalDirectory_OpenFileOverlapped (ret 10h, AL): request REQ (34h bytes) = {h, OVERLAPPED*, 1,
// raw buf, 64K-aligned buf, ?, size64, name, logical name, callback}; queued with PhysicalReadQueue_Append.
template <class E>
u32 physdir_open_overlapped_bf43b0(E& e, u32 self, u32 a0, u32 a1, u32 a2, u32 a3) {
    dbg_log(e, ::game::exe::var::text::cPhysicalDirectoryX86_OpenFileOverlapped_D690C8);
    const u8 fl = (u8)a3;
    if (fl & 1) return 0;
    if ((fl & 0xE) != 2) return 0;
    dbg_log(e, ::game::exe::var::text::cPhysicalDirectoryX86_OpenFileOverlapped_D6908C);
    const u32 t = e.local(8);
    u32 nm = e.r32(call_i(e, vfn(e, self, 0x1C), self, {t, a0}) + 4);
    if (!nm) nm = kEmptyCStr;
    const u32 h = imp_v(e, kIatCreateFileA, {nm, 0x80000000u, 1, 0, 3, 0x60000000u, 0});
    pool_release(e, e.r32(t + 4), e.r32(t));
    dbg_log(e, ::game::exe::var::text::cPhysicalDirectoryX86_OpenFileOverlapped_D69050);
    if (h == 0xFFFFFFFFu) {
        const u32 err = imp_v(e, kIatGetLastError, {});
        u32 n2 = e.r32(a0 + 4);
        if (!n2) n2 = kEmptyCStr;
        dbg_log(e, ::game::exe::var::text::cPhysicalDirectoryX86_OpenFileOverlapped_D69008, err, n2);
        return 0;
    }
    const u32 rq = e.local(0x34);
    e.w32(rq + 4, 0);
    e.w32(rq + 0xC, 0);
    e.w32(rq + 0x10, 0);
    for (u32 o = 0x18; o <= 0x30; o += 4) e.w32(rq + o, 0);
    e.w32(rq, h);
    e.w32(rq + 8, 1);
    dbg_log(e, ::game::exe::var::text::cPhysicalDirectoryX86_OpenFileOverlapped_D68FCC);
    bool ok = false;
    if (imp_v(e, kIatGetFileSizeEx, {h, rq + 0x18}) == 0) {
        const u32 err = imp_v(e, kIatGetLastError, {});
        if (err != 0) {
            u32 n2 = e.r32(a0 + 4);
            if (!n2) n2 = kEmptyCStr;
            dbg_log(e, ::game::exe::var::text::cPhysicalDirectoryX86_OpenFileOverlapped_D68F78, err, n2, e.r32(rq + 0x18), e.r32(rq + 0x1C));
            goto fail;
        }
    }
    {
        const u32 lo = e.r32(rq + 0x18), hi = e.r32(rq + 0x1C);
        const u32 buf = call_i(e, kOperatorNew2, 0, {lo + 0x20000});
        e.w32(rq + 0xC, buf);
        e.w32(rq + 0x10, buf);
        if (buf & 0xFFFF) e.w32(rq + 0x10, buf - (buf & 0xFFFF) + 0x10000);
        u32 sz = lo;
        (void)hi;
        if (lo & 0xFFFF) sz = lo + (0x10000 - (lo & 0xFFFF));      // 64-bit add, only the low half is used
        const u32 ovl = call_i(e, kOperatorNew, 0, {0x14});
        e.w32(rq + 4, ovl);
        for (u32 o = 0; o < 0x14; o += 4) e.w32(e.r32(rq + 4) + o, 0);
        e.w32(rq + 0x30, a2);
        dbg_log(e, ::game::exe::var::text::cPhysicalDirectoryX86_OpenFileOverlapped_D68F40);
        const u32 rf = imp_v(e, kIatReadFile, {h, e.r32(rq + 0x10), sz, 0, e.r32(rq + 4)});
        if (rf != 0) ok = true;
        else {
            const u32 err = imp_v(e, kIatGetLastError, {});
            if (err == 0x3E5) ok = true;   // ERROR_IO_PENDING
            else {
                u32 n2 = e.r32(a0 + 4);
                if (!n2) n2 = kEmptyCStr;
                dbg_log(e, ::game::exe::var::text::cPhysicalDirectoryX86_OpenFileOverlapped, err, n2);
                call_v(e, kFree, 0, {e.r32(rq + 0x10)});          // exe frees the ALIGNED pointer (as the original)
            }
        }
    }
    if (ok) {
        call_v(e, kStrAssignHeader, rq + 0x20, {a0});
        call_v(e, kStrAssignHeader, rq + 0x28, {a1});
        call_v(e, ::game::exe::fn::scene::PhysicalReadQueue_Append, self + 0x14, {rq});                     // PhysicalReadQueue_Append
        dbg_log(e, ::game::exe::var::text::cPhysicalDirectoryX86_OpenFileOverlapped_D68EC4);
        call_v(e, ::game::exe::fn::other::BSP_PhysicalReadRequest_DestroyNames, rq, {});                                // PhysicalReadRequest_DestroyNames
        return 1;
    }
fail:
    imp_v(e, kIatCloseHandle, {h});
    call_v(e, ::game::exe::fn::other::BSP_PhysicalReadRequest_DestroyNames, rq, {});
    return 0;
}

// 00437250 BSP_ProfileManager_WriteOtherCheckpoints (ret 0, save = bit-exact stream calls): for every table entry of the
// Lua global "<CE4124>" whose name differs from the current checkpoint, LuaSlot_WriteArchive(writer, key, value).
template <class E>
void profile_write_other_checkpoints_437250(E& e, u32 self) {
    if (e.r32(e.r32(::game::exe::var::mission::storage) + 8) == 1) return;
    const u32 W = e.local(8), key = e.local(0x14), tbl = e.local(0x14), val = e.local(0x14), glob = e.local(0x18),
              nm = e.local(8);
    e.w32(W, ::game::exe::vtable::FileWriter);
    e.w32(W + 4, 0);
    call_v(e, ::game::exe::fn::files::BSP_ArchiveTextWriter_BeginSection, W, {0, ::game::exe::var::text::BSP_Chk_Save});                         // ArchiveTextWriter_BeginSection({0, name}) by value
    const u32 g = call_i(e, ::game::exe::fn::lua::globals, e.r32(::game::exe::var::theGame) + 0x1A0C, {glob});
    call_v(e, ::game::exe::fn::lua::byName, g, {tbl, ::game::exe::var::text::BSP_Chk_Save});                       // LuaObject_GetByName
    call_v(e, ::game::exe::fn::lua::end, glob, {});
    if ((u8)call_i(e, ::game::exe::fn::script::LuaObject_IsBound, tbl, {}) != 0) {                   // IsBound
        call_v(e, ::game::exe::fn::luaObject::construct, key, {});
        call_v(e, ::game::exe::fn::luaObject::construct, val, {});
        call_v(e, ::game::exe::fn::mission::firstPair, tbl, {key, val});                      // IterateFirst
        while ((u8)call_i(e, ::game::exe::fn::mission::pairsOver, tbl, {key}) == 0) {         // !IsUnbound
            bool same = false;
            if ((u8)call_i(e, ::game::exe::fn::luaObject::isTable, val, {}) != 0) {           // IsTable
                const u32 str = call_i(e, ::game::exe::fn::lua::text, key, {});
                call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, nm, {str});
                const u32 gm = e.r32(::game::exe::var::theGame);
                const u32 data = e.r32(nm + 4), len = e.r32(nm);
                if (e.r32(gm + 0x2198) == 0) same = len == 0;
                else if (len != 0) same = call_i(e, kStricmp, 0, {e.r32(gm + 0x219C), data}) == 0;
                pool_release(e, data, len);
            }
            if (!same) call_v(e, ::game::exe::fn::script::BSP_LuaSlot_WriteArchive, self, {W, key, val});    // LuaSlot_WriteArchive
            call_v(e, ::game::exe::fn::mission::nextPair, tbl, {key, val});                  // IterateNext
        }
        call_v(e, ::game::exe::fn::lua::end, val, {});
        call_v(e, ::game::exe::fn::lua::end, key, {});
    }
    call_v(e, ::game::exe::fn::files::BSP_ArchiveTextWriter_EndSection, W, {});                                     // EndSection
    call_v(e, ::game::exe::fn::mission::afterStorage, ::game::exe::fn::session::nothingToDo, {});                              // StorageOperation_RunContinuation (exe entry)
    call_v(e, ::game::exe::fn::lua::end, tbl, {});
}


// ------------------------------------------------------------------ HardwareInfo / Win32 helpers (round 2)
// 0098D4E0 BSP_HardwareRegistry_ReadValue (ecx = value name, EDX = expected type, ret 8, AL): HKLM\<D1CEF0> query.
// The exe keeps HKEY in its `push ecx` slot (initial value = ECX) and lpType in the a1 stack slot (initial value a1).
template <class E>
u32 hwreg_read_value_98d4e0(E& e, u32 name, u32 type, u32 data, u32 cb) {
    const u32 hk = e.local(4), ty = e.local(4);
    e.w32(hk, name);
    e.w32(ty, cb);
    if (imp_v(e, ::game::exe::var::mission::importRegOpenKeyExA, {0x80000002u, ::game::exe::var::text::SOFTWARE_Eidos_BSM_HWD, 0, 0x20019, hk}) != 0) return 0;     // RegOpenKeyExA
    bool ok = false;
    if (imp_v(e, ::game::exe::var::mission::importRegQueryValueExA, {e.r32(hk), name, 0, ty, data, cb}) == 0 && e.r32(ty) == type) ok = true;  // RegQueryValueExA
    imp_v(e, ::game::exe::var::mission::closeKey, {e.r32(hk)});                                                    // RegCloseKey
    return ok ? 1u : 0u;
}
// 0098D5F0 BSP_HardwareRegistry_ReadString (ecx = name, EDX = data, ret 4): ReadValue(name, REG_SZ, data, cb)
template <class E>
u32 hwreg_read_string_98d5f0(E& e, u32 name, u32 data, u32 cb) {
    const u32 a[2] = {data, cb};
    return e.call(::game::exe::fn::other::BSP_HardwareRegistry_ReadValue, name, a, 2, RET_EAX, 1).eax;
}
// 0098F430 BSP_HardwareInfo_WriteDefaultOptionsFile (ret 4, AL)
template <class E>
u32 hwinfo_write_default_options_98f430(E& e, u32 self, u32 path) {
    const u32 f = call_i(e, ::game::exe::fn::mission::openFile, 0, {path, ::game::exe::var::text::wb});                 // fopen
    if (!f) return 0;
    const u32 t = call_i(e, ::game::exe::fn::menu::HardwareInfo_BuildDefaultOptionsText, self, {});                            // BuildDefaultOptionsText
    u32 n = 0;
    while (e.r8(t + n)) ++n;
    const u32 t2 = call_i(e, ::game::exe::fn::menu::HardwareInfo_BuildDefaultOptionsText, self, {});
    call_v(e, ::game::exe::fn::mission::writeToFile, 0, {t2, n, 1, f});                                  // fwrite
    call_v(e, ::game::exe::fn::mission::closeFile, 0, {f});                                            // fclose
    return 1;
}
// 0098E0E0 BSP_HardwareInfo_SupportsDisplayMode (ret 8, AL): modes = 8-byte {w, h} vector at +4
template <class E>
u32 hwinfo_supports_mode_98e0e0(E& e, u32 self, u32 w, u32 h) {
    u32 i = 0;
    if (call_i(e, ::game::exe::fn::save::function_98D610, self, {}) == 0) return 0;
    do {
        u32 b = e.r32(self + 4);
        if (!b || !(i < (u32)((i32)(e.r32(self + 8) - b) >> 3))) invalid_param(e);
        if (e.r32(e.r32(self + 4) + i * 8) == w) {
            b = e.r32(self + 4);
            if (!b || !(i < (u32)((i32)(e.r32(self + 8) - b) >> 3))) invalid_param(e);
            if (e.r32(e.r32(self + 4) + i * 8 + 4) == h) return 1;
        }
        ++i;
    } while (i < call_i(e, ::game::exe::fn::save::function_98D610, self, {}));
    return 0;
}
// 00439100 BSP_Win32_GetUserGeographyRegion (ret 0): region code string by GEO_ISO2 of the user GeoID
template <class E>
u32 win32_geo_region_439100(E& e) {
    const u32 buf = e.local(0x64);
    const u32 id = imp_v(e, ::game::exe::var::import::kernel32_GetUserGeoID, {0x10});                              // GetUserGeoID(GEOCLASS_NATION)
    if (id == 0xFFFFFFFFu) return ::game::exe::var::text::EU;
    if (imp_v(e, ::game::exe::var::import::kernel32_GetGeoInfoA, {id, 8, buf, 0x64, 0}) == 0) return ::game::exe::var::text::EU;    // GetGeoInfoA(GEO_ISO2)
    if (call_i(e, kStricmp, 0, {buf, ::game::exe::var::text::United_States}) == 0) return ::game::exe::var::text::USA;
    if (call_i(e, kStricmp, 0, {buf, ::game::exe::var::text::Canada}) == 0) return ::game::exe::var::text::USA;
    if (call_i(e, kStricmp, 0, {buf, ::game::exe::var::text::Japan}) == 0) return ::game::exe::var::text::JAP;
    return ::game::exe::var::text::EU;
}
// 00551CD0 BSP_Win32_IsUserAdministrator (ret 0, AL): CheckTokenMembership(BUILTIN\Administrators)
template <class E>
u32 win32_is_admin_551cd0(E& e) {
    const u32 mem = e.local(4), psid = e.local(4), auth = e.local(8);
    for (u32 k = 0; k < 5; ++k) e.w8(auth + k, 0);
    e.w8(auth + 5, 5);                                                      // SECURITY_NT_AUTHORITY
    if (imp_v(e, ::game::exe::var::import::advapi32_AllocateAndInitializeSid, {auth, 2, 0x20, 0x220, 0, 0, 0, 0, 0, 0, psid}) == 0) return 0;   // AllocateAndInitializeSid
    e.w32(mem, 0);
    if (imp_v(e, ::game::exe::var::import::advapi32_CheckTokenMembership, {0, e.r32(psid), mem}) == 0) e.w32(mem, 0);      // CheckTokenMembership
    imp_v(e, ::game::exe::var::image::rdataFirst, {e.r32(psid)});   // FreeSid: its import slot 0xCE2000 is the first word of .rdata, named image::rdataFirst (4eccc946f)
    return e.r32(mem) != 0 ? 1u : 0u;
}
// 00BF1FB0 BSP_ErrorReporter_FailUnknownAssertion (ret 0): Fail("<D68E44>", 18h chars)
template <class E>
void error_fail_unknown_bf1fb0(E& e, u32 rep) {
    const u32 S = e.local(8);
    e.w32(S, 0);
    e.w32(S + 4, 0);
    call_v(e, kStringResize, S, {0x18, 1});
    const u32 data = e.r32(S + 4), len = e.r32(S);
    if (data) call_v(e, kMemcpy, 0, {data, ::game::exe::var::text::Unknown_assertion_failed, len + 1});
    call_v(e, ::game::exe::fn::menu::ErrorReporter_Fail, rep, {S});                                          // ErrorReporter_Fail
    pool_release(e, data, len);
}
// 00BEFFA0 BSP_RamImage_LoadTgaFile (ecx = NativeString path, ret 0): stream = fs->vt4(path, 2); DecodeTga(stream)
template <class E>
u32 ramimage_load_tga_beffa0(E& e, u32 path) {
    u32 nm = e.r32(path + 4);
    if (!nm) nm = ::game::exe::var::data::data_109DBB8;
    const u32 S = e.local(8);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, S, {nm});                                           // NativeString_Assign
    const u32 fs = e.r32(::game::exe::var::mission::fileSystem);
    const u32 st = call_i(e, vfn(e, fs, 4), fs, {S, 2});
    pool_release(e, e.r32(S + 4), e.r32(S));
    const u32 img = call_i(e, ::game::exe::fn::other::BSP_RamImage_DecodeTga, st, {});                            // RamImage_DecodeTga
    if (e.xdec(st + 4, kIatInterlockedDecrement) == 0) call_v(e, vfn(e, st, 0), st, {});
    return img;
}


// ================================================================== round 3 (11/12): save checkpoint, storage
// continuation, declaration registry, profiler construct, TGA save, assertion report, file date, byte profile,
// detail level. Same rules: exe order, children through e.call, CRT through the exe, save/file formats bit-exact.

// NativeString from a C string as the exe inlines it: {0,0}; Resize(S, n, 1); if (S.data) memcpy(S.data, src, S.len+1)
template <class E>
inline void str_from_cstr_n(E& e, u32 S, u32 src, u32 n) {
    e.w32(S, 0);
    e.w32(S + 4, 0);
    call_v(e, kStringResize, S, {n, 1});
    const u32 d = e.r32(S + 4);
    if (d) call_v(e, kMemcpy, 0, {d, src, e.r32(S) + 1});
}
template <class E>
inline u32 cstr_len(E& e, u32 p) {
    u32 n = 0;
    while (e.r8(p + n)) ++n;
    return n;
}

// 00438020 BSP_ProfileManager_SaveCheckpoint (ecx = ProfileManager, ret 0). Save = bit-exact: every child call and
// every value written through ArchiveTextWriter / LuaObject / PlayerProfile goes in the exe order with the exe values.
// Exe frame (esp after the prolog) -> locals here: +10 S (NativeString, later the ArchiveTextWriter W {vt, 0}),
// +18 W2 (wide string {len, data}, later the name copy of the last loop), +24 R (ProfileCheckpointRecord: +0 int,
// +4 class index, +8 class ptr, +C NativeString name), +3C A, +50 B, +64/+B4 K1/V1, +8C/+C8 K2/V2, +78/+A0 K3/V3,
// +DC T (LuaObject 14h each).
template <class E>
void profile_save_checkpoint_438020(E& e, u32 self) {
    const u32 S = e.local(8), W2 = e.local(8), R = e.local(0x18), A = e.local(0x14), B = e.local(0x14),
              T = e.local(0x14), K1 = e.local(0x14), V1 = e.local(0x14), K2 = e.local(0x14), V2 = e.local(0x14),
              K3 = e.local(0x14), V3 = e.local(0x14), RV = e.local(8);
    const u32 L = self + 4;                                        // LuaObject member (checkpoint table)
    call_v(e, ::game::exe::fn::save::ProfileCheckpointRecord_Construct, R, {});                                    // ProfileCheckpointRecord_Construct
    const u32 reg = call_i(e, ::game::exe::fn::mission::unitClasses, 0, {});                    // VehicleClassRegistry_GetSingleton
    const u32 cnt = e.r32(reg + 8);
    if ((i32)cnt > 0) {
        u32 i = 0;
        // exe: `cmp [esi], ecx` with ecx = the index: first slot whose value differs from its own index
        while (e.r32(reg + 0x10 + i * 4) == i) {
            ++i;
            if (!((i32)i < (i32)cnt)) goto no_class;
        }
        e.w32(R + 4, i);
        const u32 cls = e.r32(reg + 0x10 + i * 4);
        e.w32(R + 8, cls);
        e.w32(W2, 0);
        e.w32(W2 + 4, 0);
        const u32 vc = e.call(::game::exe::fn::unitClass::byNumber, cls, nullptr, 0, RET_EAX, (cnt & 0xFFFFFF00u) | 1u).eax;   // GetOrCreate(dl=1)
        const u32 nm = vc ? e.r32(vc + 0x54) : ::game::exe::vtable::UnknownText;
        str_from_cstr_n(e, S, nm, cstr_len(e, nm));
        call_v(e, ::game::exe::fn::mission::translate, e.r32(::game::exe::var::mission::translator), {W2, S});             // Localization_ResolveKeyList(out wide, key)
        pool_release(e, e.r32(S + 4), e.r32(S));
        u32 ws = e.r32(W2 + 4);
        if (!ws) ws = ::game::exe::var::data::data_E17688;
        call_v(e, ::game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, S, {ws});                              // NativeString_ConstructFromWideLowBytes
        const u32 slen = e.r32(S);
        call_v(e, kStringResize, R + 0xC, {slen, 1});
        const u32 sdat = e.r32(S + 4);
        if (slen) call_v(e, kMemcpy, 0, {e.r32(R + 0x10), sdat, e.r32(R + 0xC)});
        pool_release(e, sdat, slen);
        const u32 wd = e.r32(W2 + 4);
        if (wd) {
            const u32 pool = call_i(e, kPoolGetSingleton, 0, {});
            call_v(e, kPoolReturnBlock, pool, {wd, e.r32(W2) * 2 + 2, 1});
        }
    }
no_class:
    e.w32(R, e.r32(e.r32(::game::exe::var::theGame) + 0x6AC));
    {
        const u32 g = call_i(e, ::game::exe::fn::lua::globals, e.r32(::game::exe::var::theGame) + 0x1A0C, {T});   // LuaStateOwner_GetGlobals
        call_v(e, ::game::exe::fn::lua::byName, g, {A, ::game::exe::var::text::BSP_Chk_Save});                     // LuaObject_GetByName
        call_v(e, ::game::exe::fn::lua::end, T, {});                                 // LuaObject_Destruct
    }
    call_v(e, ::game::exe::fn::mission::setTableAtName, A, {e.r32(::game::exe::var::theGame) + 0x2198});            // SetNewTable
    call_v(e, ::game::exe::fn::units::valueAtString, A, {B, e.r32(::game::exe::var::theGame) + 0x2198});         // GetByNativeString
    const u32 fld[3][3] = {{0xC, ::game::exe::var::text::difficulty, R}, {0xC, ::game::exe::var::text::unlockFrom, R + 4}, {0xA, ::game::exe::var::text::unlockTo, R + 8}};
    for (const auto& f : fld) {
        str_from_cstr_n(e, S, f[1], f[0]);
        call_v(e, ::game::exe::fn::scriptArgs::setField, B, {S, e.r32(f[2])});                  // LuaObject_SetNativeStringInteger
        pool_release(e, e.r32(S + 4), e.r32(S));
    }
    call_v(e, ::game::exe::fn::luaObject::setString, B, {::game::exe::var::text::unlockName, R + 0xC});                   // LuaObject_SetString
    str_from_cstr_n(e, S, ::game::exe::var::text::playTime, 0xA);
    {
        const u32 fb = x87copy(e.r32(e.r32(e.r32(::game::exe::var::theGame) + 0x21A0) + 0x14A0));   // fld/fstp dword (twice)
        e.w32(W2, fb);
        call_v(e, ::game::exe::fn::mission::setNumberAtName, B, {S, fb});                           // LuaObject_SetNumberField
    }
    pool_release(e, e.r32(S + 4), e.r32(S));
    call_v(e, ::game::exe::fn::luaObject::construct, K1, {});
    call_v(e, ::game::exe::fn::luaObject::construct, V1, {});
    call_v(e, ::game::exe::fn::mission::firstPair, L, {K1, V1});                               // IterateFirst
    while ((u8)call_i(e, ::game::exe::fn::mission::pairsOver, L, {K1}) == 0) {                // !IsUnbound
        call_v(e, ::game::exe::fn::script::BSP_ProfileManager_CopyLuaValueAcrossStates, self, {B, K1, V1});                    // CopyLuaValueAcrossStates
        call_v(e, ::game::exe::fn::mission::nextPair, L, {K1, V1});                          // IterateNext
    }
    {   // PlayerProfile_SetCheckpointRecord(name, ProfileCheckpointRecord by value: 3 dwords + NativeString copy)
        const u32 f0 = e.r32(R), f1 = e.r32(R + 4), f2 = e.r32(R + 8);
        e.w32(RV, 0);
        e.w32(RV + 4, 0);
        call_v(e, kStringResize, RV, {e.r32(R + 0xC), 1});
        if (e.r32(R + 0xC) != 0) call_v(e, kMemcpy, 0, {e.r32(RV + 4), e.r32(R + 0x10), e.r32(RV)});
        const u32 gm = e.r32(::game::exe::var::theGame);
        call_v(e, ::game::exe::fn::files::BSP_PlayerProfile_SetCheckpointRecord, gm + 0x650, {gm + 0x2198, f0, f1, f2, e.r32(RV), e.r32(RV + 4)});
    }
    if (e.r8(e.r32(::game::exe::var::users) + 0x120) != 0 && e.r32(e.r32(::game::exe::var::mission::storage) + 8) != 1) {   // A3E540 inlined (2-insn getter)
        const u32 W = S;
        e.w32(W, ::game::exe::vtable::FileWriter);
        e.w32(W + 4, 0);
        call_v(e, ::game::exe::fn::files::BSP_ArchiveTextWriter_BeginSection, W, {0, ::game::exe::var::text::BSP_Chk_Save});                     // BeginSection({0, name}) by value
        u32 cp = e.r32(e.r32(::game::exe::var::theGame) + 0x2198 + 4);
        if (!cp) cp = ::game::exe::var::data::data_E17684;
        call_v(e, ::game::exe::fn::files::BSP_ArchiveTextWriter_BeginSection, W, {0, cp});
        call_v(e, ::game::exe::fn::files::BSP_ArchiveTextWriter_WriteField, W, {0, ::game::exe::var::text::difficulty, 1, e.r32(R)});        // WriteField(name, {type, value})
        call_v(e, ::game::exe::fn::files::BSP_ArchiveTextWriter_WriteField, W, {0, ::game::exe::var::text::unlockFrom, 1, e.r32(R + 4)});
        call_v(e, ::game::exe::fn::files::BSP_ArchiveTextWriter_WriteField, W, {0, ::game::exe::var::text::unlockTo, 1, e.r32(R + 8)});
        u32 rn = e.r32(R + 0x10);
        if (!rn) rn = ::game::exe::var::data::data_E17684;
        call_v(e, ::game::exe::fn::files::BSP_ArchiveTextWriter_WriteField, W, {0, ::game::exe::var::text::unlockName, 0, rn});
        call_v(e, ::game::exe::fn::files::BSP_ArchiveTextWriter_WriteField, W, {0, ::game::exe::var::text::playTime, 2, e.r32(e.r32(e.r32(::game::exe::var::theGame) + 0x21A0) + 0x14A0)});   // movss: exact
        call_v(e, ::game::exe::fn::luaObject::construct, K2, {});
        call_v(e, ::game::exe::fn::luaObject::construct, V2, {});
        call_v(e, ::game::exe::fn::mission::firstPair, L, {K2, V2});
        while ((u8)call_i(e, ::game::exe::fn::mission::pairsOver, L, {K2}) == 0) {
            call_v(e, ::game::exe::fn::script::BSP_LuaSlot_WriteArchive, self, {W, K2, V2});                // LuaSlot_WriteArchive
            call_v(e, ::game::exe::fn::mission::nextPair, L, {K2, V2});
        }
        call_v(e, ::game::exe::fn::files::BSP_ArchiveTextWriter_EndSection, W, {});                                 // EndSection
        if (e.r8(self + 0x18) != 0 && (u8)call_i(e, ::game::exe::fn::script::LuaObject_IsBound, A, {}) != 0) {   // IsBound
            call_v(e, ::game::exe::fn::luaObject::construct, K3, {});
            call_v(e, ::game::exe::fn::luaObject::construct, V3, {});
            call_v(e, ::game::exe::fn::mission::firstPair, A, {K3, V3});
            while ((u8)call_i(e, ::game::exe::fn::mission::pairsOver, A, {K3}) == 0) {
                bool same = false;
                if ((u8)call_i(e, ::game::exe::fn::luaObject::isTable, V3, {}) != 0) {        // IsTable
                    const u32 str = call_i(e, ::game::exe::fn::lua::text, K3, {});   // GetString
                    str_from_cstr_n(e, W2, str, cstr_len(e, str));
                    const u32 data = e.r32(W2 + 4), len = e.r32(W2);
                    const u32 gm = e.r32(::game::exe::var::theGame);
                    if (e.r32(gm + 0x2198) == 0) same = len == 0;
                    else if (len != 0) same = call_i(e, kStricmp, 0, {e.r32(gm + 0x219C), data}) == 0;
                    pool_release(e, data, len);
                }
                if (!same) call_v(e, ::game::exe::fn::script::BSP_LuaSlot_WriteArchive, self, {W, K3, V3});
                call_v(e, ::game::exe::fn::mission::nextPair, A, {K3, V3});
            }
            call_v(e, ::game::exe::fn::lua::end, V3, {});
            call_v(e, ::game::exe::fn::lua::end, K3, {});
        }
        call_v(e, ::game::exe::fn::files::BSP_ArchiveTextWriter_EndSection, W, {});
        call_v(e, ::game::exe::fn::mission::afterStorage, ::game::exe::fn::session::nothingToDo, {});                          // StorageOperation_RunContinuation(empty)
        call_v(e, ::game::exe::fn::lua::end, V2, {});
        call_v(e, ::game::exe::fn::lua::end, K2, {});
        e.w32(W, ::game::exe::var::rdata::rdata_CE3784);
    }
    call_v(e, ::game::exe::fn::lua::end, V1, {});
    call_v(e, ::game::exe::fn::lua::end, K1, {});
    call_v(e, ::game::exe::fn::lua::end, B, {});
    call_v(e, ::game::exe::fn::lua::end, A, {});
    pool_release(e, e.r32(R + 0x10), e.r32(R + 0xC));
}

// 006ADB50 BSP_StorageOperation_RunContinuation (ecx = continuation fn, ret 0). Pumps the storage operation
// [0109CECC] until its state is 0/1 or 2, raising the MenuPromptScreen for prompts; then calls the continuation.
// L mirrors the exe frame E+10..E+2F: prompt flags at +1/+2/+3 (written as bytes by CopyPrompt), response slot +4
// (UNINITIALISED in the exe: read once before the loop - kept: read of a fresh local), T +8, prompt text +10.
// 6AD150 HasUnobservedPrompt / 6AD120 IsStateZeroOrOne / BD3550 SetResponse are pure field getters/setters: inlined.
template <class E>
void storage_run_continuation_6adb50(E& e, u32 cont) {
    const u32 L = e.local(0x20), U = e.local(8);
    const u32 op = e.r32(::game::exe::var::mission::storage);
    auto state01 = [&]() { const u32 s = e.r32(op + 8); return s == 0 || s == 1; };
    auto update = [&]() {
        call_v(e, ::game::exe::fn::save::StorageOperation_BeginUpdateGuard, 0, {});                                 // BeginUpdateGuard
        call_v(e, ::game::exe::fn::save::StorageOperation_Update, op, {});                                // Update (vt[44h] tail)
        call_v(e, ::game::exe::fn::save::StorageOperation_EndUpdateGuard, 0, {});                                 // EndUpdateGuard
    };
    if (e.r32(::game::exe::var::data::data_E198F8) == 0) update();
    u32 resp = e.r32(L + 4);
    e.w32(::game::exe::var::data::data_E198F8, cont);
    for (;;) {
        if (e.r8(op + 0xC) != 0 && e.r8(op + 0x10) == 0) {        // HasUnobservedPrompt
            e.w8(op + 0x10, 1);
            e.w32(L + 0x10, 0);
            e.w32(L + 0x14, 0);
            call_v(e, ::game::exe::fn::other::BSP_StorageOperation_CopyPrompt, op, {L + 0x10, L + 3, L + 1, L + 2});   // CopyPrompt(text, &b13, &b11, &b12)
            const u8 b13 = e.r8(L + 3), b11 = e.r8(L + 1), b12 = e.r8(L + 2);
            if (b13 != 0) {
                if (b11 != 0 && b12 == 0) resp = 1;
            } else if (b11 == 0) {
                resp = b12 != 0 ? 2u : 3u;
            }
            str_from_cstr_n(e, L + 8, ::game::exe::var::strings::empty, 0);
            e.w32(L + 4, U);                                        // exe: mov [esp+20h], esp (by-value arg address)
            str_from_cstr_n(e, U, ::game::exe::var::strings::empty, 0);
            const u32 m = call_i(e, ::game::exe::fn::mission::promptScreen, 0, {});               // MenuPromptScreen_GetSingleton
            call_v(e, ::game::exe::fn::menuPromptScreen::raise, m, {0, L + 0x10, resp, ::game::exe::fn::save::StorageOperation_RespondPrompt, 0, L + 8, 0u /*0.0f*/, 0, e.r32(U), e.r32(U + 4), 1});
            pool_release(e, e.r32(L + 0xC), e.r32(L + 8));
            if (resp != 3) {
                pool_release(e, e.r32(L + 0x14), e.r32(L + 0x10));
                return;
            }
            call_v(e, ::game::exe::fn::render::BSP_Game_TryBeginRenderFrame, e.r32(::game::exe::var::theGame), {});              // Game_TryBeginRenderFrame
            call_v(e, ::game::exe::fn::render::BSP_Game_Render, e.r32(::game::exe::var::theGame), {});              // Game_Render
            call_v(e, ::game::exe::fn::render::BSP_Game_FinishRenderFrame, e.r32(::game::exe::var::theGame), {});              // Game_FinishRenderFrame
            e.w32(op + 0x1C, resp);                                  // SetResponse
            e.w8(op + 0xC, 0);
            e.w8(op + 0x10, 0);
            pool_release(e, e.r32(L + 0x14), e.r32(L + 0x10));
        }
        if (!state01() && e.r32(op + 8) != 2) update();
        if (state01() || e.r32(op + 8) == 2) break;
    }
    const u32 c = e.r32(::game::exe::var::data::data_E198F8);
    e.w32(::game::exe::var::data::data_E198F8, 0);
    if (c) {
        call_v(e, c, op, {});                                       // ecx = op (left by IsStateZeroOrOne)
        const u32 m = call_i(e, ::game::exe::fn::mission::promptScreen, 0, {});
        call_v(e, ::game::exe::fn::menu::dismissPrompt, m, {0});                                // MenuPromptScreen_DismissSlot(0)
    }
}

// ------------------------------------------------------------------ NativeDeclarationRegistry
// 00B30270 BSP_NativeDeclarationRecordArray_Resize (ecx = {data, count, cap}, ret 4); record = 2Ch bytes
template <class E>
void declaration_array_resize_b30270(E& e, u32 arr, u32 n) {
    if ((i32)n > (i32)e.r32(arr + 8)) call_v(e, ::game::exe::fn::render::NativeDeclarationRecordArray_Reserve, arr, {n});    // Reserve
    u32 i = e.r32(arr + 4);
    if ((i32)i < (i32)n) {
        do {
            const u32 rec = i * 0x2C + e.r32(arr);
            if (rec != 0) {
                e.w32(rec, 0);
                e.w32(rec + 4, 0);
                const u32 s = call_i(e, ::game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, rec + 8, {});         // PooledStringList_AllocateSentinel
                e.w32(rec + 0xC, s);
                e.w32(rec + 0x10, 0);
                e.w32(rec + 0x24, 0);
                e.w32(rec + 0x20, 0);
                e.w32(rec + 0x1C, 0);
                e.w32(rec + 0x18, 0);
                e.w32(rec + 0x14, 0);
            }
            ++i;
        } while ((i32)i < (i32)n);
    }
    while ((i32)n < (i32)e.r32(arr + 4)) {
        e.w32(arr + 4, e.r32(arr + 4) - 1);
        call_v(e, ::game::exe::fn::other::BSP_NativeDeclarationRecord_Destroy, e.r32(arr + 4) * 0x2C + e.r32(arr), {});   // NativeDeclarationRecord_Destroy
    }
    e.w32(arr + 4, n);
}

// alias-node name {len +8, data +C} == NativeString s (exe inline compare; stricmp(node, s) when both non-empty)
template <class E>
inline bool decl_name_eq(E& e, u32 node, u32 s) {
    const u32 a = e.r32(node + 8), c = e.r32(s);
    if (a != c) return false;
    if (a == 0) return true;
    return call_i(e, kStricmp, 0, {e.r32(node + 0xC), e.r32(s + 4)}) == 0;
}
// NativeString a == b with the operand order of the call site (a.len == 0: equal iff b.len == 0)
template <class E>
inline bool nstr_eq(E& e, u32 a, u32 b) {
    if (e.r32(a) == 0) return e.r32(b) == 0;
    if (e.r32(b) == 0) return false;
    return call_i(e, kStricmp, 0, {e.r32(a + 4), e.r32(b + 4)}) == 0;
}
// list insert of an alias node holding `name` into the PooledStringList at `lst` (+4 = sentinel)
template <class E>
inline void decl_alias_push(E& e, u32 lst, u32 name) {
    const u32 head = e.r32(lst + 4);
    const u32 nd = call_i(e, ::game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, lst, {head, e.r32(head + 4), name});   // AliasNode_AllocateCopy
    call_v(e, ::game::exe::fn::other::BSP_NativeAliasList_GrowCount, lst, {1});                                         // AliasList_GrowCount
    e.w32(head + 4, nd);
    e.w32(e.r32(nd + 4), nd);
}

// 00B305F0 BSP_NativeDeclarationRegistry_Load (ecx = registry, ret 10h: name, a1, b_release (byte), b_create (byte)).
// Locals = exe frame E+14 R2 (resolved name / found decl), +1C F (resolved name), +24 N (normalized name),
// +2C file date (14h), +40 D (new record 2Ch).
template <class E>
u32 declaration_registry_load_b305f0(E& e, u32 self, u32 name, u32 a1, u32 a2, u32 a3) {
    const u32 R2 = e.local(8), F = e.local(8), N = e.local(8), FD = e.local(0x14), D = e.local(0x2C);
    call_v(e, ::game::exe::fn::effects::pumpMessages, e.r32(::game::exe::var::application), {});                     // Win32Platform_PumpLoadMessages
    u32 decl = 0;
    e.w32(N, 0);
    e.w32(N + 4, 0);
    if (N != name) str_assign_body(e, N, name);
    call_v(e, ::game::exe::fn::effects::normalizePath, N, {});                                     // Path_NormalizeResourceName
    {   // search 1: alias lists of every record
        const u32 b = e.r32(self + 4), end = e.r32(self + 8) * 0x2C + b;
        for (u32 it = b; it != end; it += 0x2C) {
            const u32 lp = it + 0xC;
            const u32 head = e.r32(lp);
            u32 nd = e.r32(head);
            bool hit = false;
            while (nd != head) {
                if (nd == e.r32(lp)) invalid_param(e);
                if (decl_name_eq(e, nd, N)) { hit = true; break; }
                if (nd == e.r32(lp)) invalid_param(e);
                nd = e.r32(nd);
            }
            if (hit) {
                decl = e.r32(lp + 0x1C);
                if (decl != 0) break;
            }
        }
    }
    e.w32(F, 0);
    e.w32(F + 4, 0);
    u32 ret = 0;
    if (decl == 0) {
        const u32 r = call_i(e, vfn(e, self, 4), self, {R2, N, a1});   // ResolveName -> NativeString*
        if (F != r) str_assign_body(e, F, r);
        pool_release(e, e.r32(R2 + 4), e.r32(R2));
        call_v(e, ::game::exe::fn::effects::normalizePath, F, {});
        u32 found = 0;
        if (!nstr_eq(e, F, N)) {                                    // search 2: first alias of every record
            const u32 b = e.r32(self + 4), end = e.r32(self + 8) * 0x2C + b;
            for (u32 rec = b; rec != end; rec += 0x2C) {
                const u32 head = e.r32(rec + 0xC);
                const u32 nd = e.r32(head);
                if (nd == head) invalid_param(e);
                if (decl_name_eq(e, nd, F)) { found = rec; break; }
            }
        }
        if (found) {
            decl_alias_push(e, found + 8, N);
            decl = e.r32(found + 0x28);
            e.w32(R2, decl);
        }
        if (decl == 0) {
            if ((u8)a3 == 0) {
                ret = 0;
            } else {
                const u32 dc = call_i(e, vfn(e, self, 8), self, {F, a1});   // CreateDeclaration
                e.w32(D, 0);
                e.w32(D + 4, 0);
                e.w32(D + 0xC, call_i(e, ::game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, D + 8, {}));
                e.w32(D + 0x10, 0);
                e.w32(D + 0x24, 0);
                e.w32(D + 0x20, 0);
                e.w32(D + 0x1C, 0);
                e.w32(D + 0x18, 0);
                e.w32(D + 0x14, 0);
                str_assign_body(e, D, F);
                decl_alias_push(e, D + 8, F);
                const u32 dt = call_i(e, ::game::exe::fn::effects::fileDate, e.r32(::game::exe::var::mission::fileSystem), {FD, F});   // VFS_GetFileDate
                for (u32 k = 0; k < 0x14; k += 4) e.w32(D + 0x14 + k, e.r32(dt + k));
                if (!nstr_eq(e, N, F)) decl_alias_push(e, D + 8, N);
                e.w32(D + 0x28, dc);
                call_v(e, ::game::exe::fn::other::BSP_NativeDeclarationRecordArray_Append, self + 4, {D});                 // RecordArray_Append
                if (dc) e.w32(self + 0x10, e.r32(self + 0x10) + e.r32(dc + 0xCC));
                if ((u8)a2 != 0 && dc != 0) {
                    ret = call_i(e, vfn(e, self, 0xC), self, {dc});
                } else {
                    ret = dc;
                }
                call_v(e, ::game::exe::fn::other::BSP_NativeDeclarationRecord_Destroy, D, {});                         // NativeDeclarationRecord_Destroy
                pool_release(e, e.r32(F + 4), e.r32(F));
                pool_release(e, e.r32(N + 4), e.r32(N));
                return ret;
            }
            pool_release(e, e.r32(F + 4), e.r32(F));
            pool_release(e, e.r32(N + 4), e.r32(N));
            return ret;
        }
    }
    ret = call_i(e, vfn(e, self, 0xC), self, {decl});               // AcquireDeclaration
    pool_release(e, e.r32(F + 4), e.r32(F));
    pool_release(e, e.r32(N + 4), e.r32(N));
    return ret;
}

// ------------------------------------------------------------------ Profiler
// 00BE3820 BSP_Profiler_Construct (ecx = this, ret 0, eax = this). Counters = [E15118] + 50.
template <class E>
u32 profiler_construct_be3820(E& e, u32 s) {
    auto sz = [](u32 n, u32 k) { const u64 p = (u64)n * k; return (p >> 32) ? 0xFFFFFFFFu : (u32)p; };   // mul + seto
    e.w32(s, ::game::exe::var::rdata::rdata_D6867C);
    const u32 n = e.r32(::game::exe::var::data::data_E15118) + 0x32;
    u32 p = call_i(e, kOperatorNew2, 0, {sz(n, 0x28)});
    if (p) call_v(e, ::game::exe::fn::shared::vector_constructor_iterator, 0, {p, 0x28, n, ::game::exe::fn::mixed::TMPL_Rec_ZeroInit});         // `vector constructor iterator' (stdcall)
    else p = 0;
    e.w32(s + 0x14, p);
    const u32 n20 = n * 20;
    e.w32(s + 0x18, call_i(e, kOperatorNew2, 0, {sz(n20, 4)}));
    e.w32(s + 0x1C, call_i(e, kOperatorNew2, 0, {sz(n20, 4)}));
    e.w32(s + 0x20, call_i(e, kOperatorNew2, 0, {sz(n, 4)}));
    e.w32(s + 0x24, call_i(e, kOperatorNew2, 0, {sz(n, 4)}));
    const u32 h = call_i(e, kOperatorNew2, 0, {sz(n, 0x1C)});
    e.w32(s + 4, ::game::exe::floatBits(0.1f));                                     // 0.1f   ([D7A2F0])
    e.w32(s + 0x28, h);
    e.w32(s + 0x2C, 0);
    e.w32(s + 8, 0x3CB60B61u);                                     // 0.0222222228f ([D68680])
    e.w32(s + 0xC, 0);
    e.w8(s + 0x10, 0);
    call_v(e, ::game::exe::fn::render::Profiler_ClearHistory, s, {});                                     // Profiler_ClearHistory
    for (u32 i = 0; (i32)i < (i32)n; ++i) e.w32(e.r32(s + 0x24) + i * 4, uint32_t(-241));
    static constexpr u32 kColor[17][2] = {
        {::game::exe::var::data::data_109DB08, 0xFF00FF00}, {::game::exe::var::data::data_109DB14, uint32_t(-65536)}, {::game::exe::var::data::data_109CF98, uint32_t(-49408)}, {::game::exe::var::data::data_109CF28, 0xFF0000FF},
        {::game::exe::var::data::data_109DB3C, uint32_t(-256)}, {::game::exe::var::data::data_109DB44, 0xFF40FF00}, {::game::exe::var::data::data_109CFFC, uint32_t(-256)}, {::game::exe::var::data::data_109CF90, 0xFF8080FF},
        {::game::exe::var::data::data_109CF94, 0xFF8080FF}, {::game::exe::var::data::data_109CF4C, uint32_t(-65281)}, {::game::exe::var::data::data_109D008, 0xFF0000FF}, {::game::exe::var::data::data_109D00C, 0xFF0000FF},
        {::game::exe::var::data::data_109DB38, 0xFF800000}, {::game::exe::var::data::data_109CFB4, 0xFF008080}, {::game::exe::var::data::data_109CF84, uint32_t(-256)}, {::game::exe::var::data::data_109CF9C, 0xFF0000FF},
        {::game::exe::var::data::data_109CFA4, 0xFFFFFFFF}};
    for (const auto& c : kColor) e.w32(e.r32(s + 0x24) + e.r32(c[0]) * 4, c[1]);
    return s;
}

// ------------------------------------------------------------------ RamImage
// 00BF0050 BSP_RamImage_SaveTgaFile (ecx = NativeString path, EDX = RamImage, ret 0). File format = bit-exact:
// 18-byte header {0, 0, type, 0.., w16 @C, h16 @E, bpp @10, bpp @11}, rows bottom-up (row = bpp/8 * w).
// RamImage getters BEFB60..BEFBA0 (`mov eax,[ecx+X]; ret`) are inlined.
template <class E>
void ramimage_save_tga_bf0050(E& e, u32 path, u32 img) {
    const u32 S = e.local(8), H = e.local(0x14);
    u32 nm = e.r32(path + 4);
    if (!nm) nm = ::game::exe::var::data::data_109DBB8;
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, S, {nm});                                   // NativeString_Assign
    const u32 fs = e.r32(::game::exe::var::mission::fileSystem);
    const u32 st = call_i(e, vfn(e, fs, 4), fs, {S, 5});           // open for write
    pool_release(e, e.r32(S + 4), e.r32(S));
    if (!st) {
        u32 p = e.r32(path + 4);
        if (!p) p = ::game::exe::var::data::data_109DBB8;
        imp_v(e, ::game::exe::var::import::user32_MessageBoxA, {0, p, ::game::exe::var::text::File_is_write_protected, 0});                    // MessageBoxA
        return;
    }
    for (u32 k = 0; k < 0x12; k += 2) e.w16(H + k, 0);
    switch (e.r32(img + 0x14)) {                                    // GetFormat -> image type (jump table BF0230)
    case 0x14: e.w8(H + 2, 0x18); break;
    case 0x15: e.w8(H + 2, 0x20); break;
    case 0x18: e.w8(H + 2, 0x10); break;
    case 0x32: e.w8(H + 2, 3); break;
    default: break;
    }
    e.w16(H + 0xC, (u16)e.r32(img + 8));                            // width
    e.w16(H + 0xE, (u16)e.r32(img + 0xC));                          // height
    e.w8(H + 0x10, (u8)(e.r32(img + 0x10) * 8));                    // depth * 8
    e.w8(H + 0x11, (u8)(e.r32(img + 0x10) * 8));
    call_v(e, vfn(e, st, 0x28), st, {H, 0x12, 0});                  // Write
    const u32 data = e.r32(img + 0x18);
    const u32 row = (u32)(e.r8(H + 0x10) >> 3) * e.r16(H + 0xC);
    const u32 tmp = call_i(e, kOperatorNew2, 0, {row});
    i32 y = (i32)e.r16(H + 0xE) - 1;
    if (y >= 0) {
        u32 p = (u32)y * row + data;
        do {
            call_v(e, vfn(e, st, 0x28), st, {p, row, 0});
            p -= row;
            --y;
        } while (y >= 0);
    }
    call_v(e, kFree2, 0, {tmp});
    if (e.xdec(st + 4, kIatInterlockedDecrement) == 0) call_v(e, vfn(e, st, 0), st, {});
}

// ------------------------------------------------------------------ AssertionRecord / ErrorReporter
// 00BD2760 BSP_AssertionRecord_FormatReport (ecx = record, ret 4: out NativeString, eax = out)
template <class E>
u32 assertion_format_report_bd2760(E& e, u32 rec, u32 out) {
    constexpr u32 kAppC = ::game::exe::fn::other::BSP_StringBuilder_AppendCString, kAppH = ::game::exe::fn::other::BSP_StringBuilder_AppendHeader, kAppI = ::game::exe::fn::other::BSP_StringBuilder_AppendInt;
    const u32 it = e.local(8), SB = e.local(0x20);
    call_v(e, ::game::exe::fn::other::BSP_StringBuilder_ConstructFormats, SB, {});                                    // StringBuilder_ConstructFormats
    switch (e.r32(rec + 0x28)) {
    case 0: call_v(e, kAppC, SB, {::game::exe::var::text::WARNING}); break;
    case 1: call_v(e, kAppC, SB, {::game::exe::var::text::DEBUG}); break;
    case 2: call_v(e, kAppC, SB, {::game::exe::var::text::ERROR_}); break;
    case 3: call_v(e, kAppC, SB, {::game::exe::var::text::FATAL}); break;
    default: break;
    }
    call_v(e, kAppC, SB, {::game::exe::var::rdata::rdata_D68254});
    u32 r = call_i(e, kAppC, SB, {::game::exe::var::text::Expression});
    r = call_i(e, kAppH, r, {rec + 0xC});
    call_v(e, kAppC, r, {::game::exe::var::rdata::rdata_CE4390});
    const u32 line = e.r32(rec + 8);
    r = call_i(e, kAppC, SB, {::game::exe::var::text::File});
    r = call_i(e, kAppH, r, {rec});
    r = call_i(e, kAppC, r, {::game::exe::var::rdata::rdata_D08B78});
    r = call_i(e, kAppI, r, {line});
    call_v(e, kAppC, r, {::game::exe::var::rdata::rdata_D18C14});
    call_v(e, kAppH, SB, {rec + 0x20});
    const u32 lst = rec + 0x14;
    e.w32(it + 4, e.r32(e.r32(rec + 0x18)));                        // checked list iterator {container, node}
    e.w32(it, lst);
    for (;;) {
        const u32 cont = e.r32(it), nd = e.r32(it + 4);
        const u32 head = e.r32(lst + 4);
        if (cont == 0 || cont != lst) invalid_param(e);
        if (nd == head) break;
        if (cont == 0) invalid_param(e);
        if (nd == e.r32(cont + 4)) invalid_param(e);
        if (nd == e.r32(cont + 4)) invalid_param(e);
        const u32 v = nd + 0xC;
        r = call_i(e, kAppC, SB, {::game::exe::var::rdata::rdata_D57D9C});
        r = call_i(e, kAppH, r, {v});
        r = call_i(e, kAppC, r, {::game::exe::var::rdata::rdata_CF1A80});
        r = call_i(e, kAppH, r, {v + 8});
        call_v(e, kAppC, r, {::game::exe::var::rdata::rdata_CE4390});
        call_v(e, ::game::exe::fn::other::fn_480620, it, {});                                // ++iterator (checked)
    }
    e.w32(out, 0);
    e.w32(out + 4, 0);
    if (out != SB) str_assign_body(e, out, SB);
    call_v(e, ::game::exe::fn::other::BSP_StringBuilder_Destroy, SB, {});                                    // StringBuilder_Destroy
    return out;
}

// 00BD2A50 BSP_AssertionRecord_Destroy (ecx = record, ret 0)
template <class E>
void assertion_destroy_bd2a50(E& e, u32 rec) {
    const u32 tmp = e.local(4);
    pool_release(e, e.r32(rec + 0x24), e.r32(rec + 0x20));
    const u32 lst = rec + 0x14, head = e.r32(rec + 0x18);
    call_v(e, ::game::exe::fn::other::fn_49A230, lst, {tmp, lst, e.r32(head), lst, head});  // list erase(begin, end) -> out iterator
    call_v(e, kFree, 0, {e.r32(lst + 4)});
    e.w32(lst + 4, 0);
    e.w32(lst + 8, 0);
    pool_release(e, e.r32(rec + 0x10), e.r32(rec + 0xC));
    pool_release(e, e.r32(rec + 4), e.r32(rec));
}

// 00BD2B30 BSP_ErrorReporter_FailWithLocation (ecx = record, ret 0): custom handler [01090AB8](context) or
// ErrorReporter_Fail(context + S3 + record text + S2 + line + S1); then AssertionRecord_Destroy.
template <class E>
void error_fail_with_location_bd2b30(E& e, u32 rec) {
    const u32 h = e.r32(::game::exe::var::data::data_1090AB8);
    if (h != 0) {
        const u32 T = e.local(8);
        const u32 c = call_i(e, ::game::exe::fn::shared::AssertionRecord_FormatContext, rec, {T});                // AssertionRecord_FormatContext
        call_v(e, h, c, {});
        pool_release(e, e.r32(T + 4), e.r32(T));
    } else {
        const u32 S3 = e.local(8), S2 = e.local(8), S1 = e.local(8), R5 = e.local(8), R4 = e.local(8),
                  R3 = e.local(8), R2 = e.local(8), R1 = e.local(8), CT = e.local(8), S4 = e.local(8);
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, S1, {::game::exe::var::rdata::rdata_CE584C});
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, S2, {::game::exe::var::text::line});
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, S3, {::game::exe::var::text::file_D682B0});
        const u32 txt = call_i(e, ::game::exe::fn::shared::NativeString_CopyConstructInto, rec, {S4});             // NativeString_CopyConstructInto
        u32 r = call_i(e, ::game::exe::fn::shared::AssertionRecord_FormatContext, rec, {CT});
        r = call_i(e, ::game::exe::fn::other::BSP_NativeString_Concat, r, {R1, S3});                       // NativeString_Concat
        r = call_i(e, ::game::exe::fn::other::BSP_NativeString_Concat, r, {R2, txt});
        r = call_i(e, ::game::exe::fn::other::BSP_NativeString_Concat, r, {R3, S2});
        r = call_i(e, ::game::exe::fn::other::BSP_NativeString_ConcatInt, r, {R4, e.r32(rec + 8)});           // ConcatInt
        r = call_i(e, ::game::exe::fn::other::BSP_NativeString_Concat, r, {R5, S1});
        const u32 rep = call_i(e, ::game::exe::fn::app::BSP_Singleton0109DBDC_Get, 0, {});                 // Singleton0109DBDC_Get
        call_v(e, ::game::exe::fn::menu::ErrorReporter_Fail, rep, {r});                              // ErrorReporter_Fail
        for (u32 s : {R5, R4, R3, R2, R1, CT, S4, S3, S2, S1}) pool_release(e, e.r32(s + 4), e.r32(s));
    }
    call_v(e, ::game::exe::fn::other::BSP_AssertionRecord_Destroy, rec, {});                                   // AssertionRecord_Destroy (exe entry)
}

// ------------------------------------------------------------------ PhysicalDirectory
// 00BF3A80 BSP_PhysicalDirectory_GetFileDate (ecx = dir, ret 8: out {year, month, day, seconds of day, ms}, path;
// eax = out). Contains 00BF3ACC GetFileDate_EnabledContinuation (the part after the "file dates disabled" test):
// hooked at the real entry BF3A80 because BF3ACC is reached by a jump inside this frame.
template <class E>
u32 physdir_get_file_date_bf3a80(E& e, u32 self, u32 out, u32 path) {
    if (e.r8(e.r32(::game::exe::var::mission::fileSystem) + 0x78) != 0) {
        for (u32 k = 0x10;; k -= 4) { e.w32(out + k, 0); if (!k) break; }
        return out;
    }
    const u32 S = e.local(8), ST = e.local(0x14), AD = e.local(0x24);
    u32 y = 0, mo = 0, d = 0, secs = 0, ms = 0;
    e.w32(ST + 0x10, 0);                                            // exe zeroes E+2C and E+28 first
    e.w32(ST + 0xC, 0);
    e.w32(S, 0);
    e.w32(S + 4, 0);
    if (S != path) str_assign_body(e, S, path);
    call_v(e, vfn(e, self, 0x18), self, {S});                        // ResolvePath
    u32 nm = e.r32(S + 4);
    if (!nm) nm = kEmptyCStr;
    if (imp_v(e, ::game::exe::var::import::kernel32_GetFileAttributesExA, {nm, 0, AD}) != 0) {                     // GetFileAttributesExA
        imp_v(e, ::game::exe::var::import::kernel32_FileTimeToSystemTime, {AD + 0x14, ST});                        // FileTimeToSystemTime(ftLastWriteTime)
        y = e.r16(ST);
        mo = e.r16(ST + 2);
        d = e.r16(ST + 6);
        secs = (u32)e.r16(ST + 0xC) + ((u32)e.r16(ST + 0xA) + (u32)e.r16(ST + 8) * 60u) * 60u;
        ms = e.r16(ST + 0xE);
    } else {
        u32 p = e.r32(path + 4);
        if (!p) p = kEmptyCStr;
        const u32 err = imp_v(e, kIatGetLastError, {});
        dbg_log(e, ::game::exe::var::text::cPhysicalDirectoryX86_GetFileDate_GetFil, p, err);
        secs = e.r32(ST + 0xC);
        ms = e.r32(ST + 0x10);
    }
    e.w32(out, y);
    e.w32(out + 4, mo);
    e.w32(out + 8, d);
    e.w32(out + 0xC, secs);
    e.w32(out + 0x10, ms);
    pool_release(e, e.r32(S + 4), e.r32(S));
    return out;
}

// ------------------------------------------------------------------ ByteProfile65
// 009D6E50 BSP_ByteProfile65_Sample (ecx = 65-byte profile (+100h disabled flag), ret 4: float* x, ST0 = level).
// x clamped to [-2, 2] (SSE comiss, NaN kept); slot = _ftol2((x + 2) * 16 + 0.5) on x87 (PC24: each op rounded to
// float; PC53: double), clamped to 0..64; then the nearest local minimum of the profile; *x = slot/16 - 2 (exact),
// Math_ClampInPlace(x, EDX = &-2.0f, &2.0f); returns fild(profile byte).
template <class E>
double byteprofile_sample_9d6e50(E& e, u32 self, u32 px) {
    const u32 lo = e.local(4), hi = e.local(4);
    float x = e.rf(px);
    if (-2.0f > x) x = -2.0f;
    else if (x > 2.0f) x = 2.0f;
    e.wf(px, x);
    if (e.r8(self + 0x100) != 0) return 0.0;
    double t;
    if (pc_mode() == PC24) {
        const float a = x + 2.0f;
        const float b = a * 16.0f;
        t = (double)(b + 0.5f);
    } else {
        t = ((double)x + 2.0) * 16.0 + 0.5;
    }
    i32 idx = (t >= -2147483648.0 && t < 2147483648.0) ? (i32)t : (i32)0x80000000;   // _ftol2 (truncate)
    if (idx < 0) idx = 0;
    else if (idx > 0x40) idx = 0x40;
    const u8 bl0 = e.r8(self + (u32)idx);
    if (bl0 == 0) return 0.0;
    u8 bl = bl0, dl = bl0, rmin = bl0;
    i32 lpos = idx, rpos = idx, ledge = 0, redge = 0x40;
    if (idx > 0) {
        i32 i = idx;
        do {
            if (dl == 0) break;
            const u8 c = e.r8(self + (u32)(i - 1));
            --i;
            if (c < dl) { dl = c; lpos = i; }
            else if (c > bl && i > ledge) ledge = i;
        } while (i > 0);
    }
    if (idx < 0x40) {
        i32 i = idx;
        while (rmin != 0) {
            const u8 c = e.r8(self + (u32)(i + 1));
            ++i;
            if (c < rmin) { rmin = c; rpos = i; }
            else if (c > bl && i < redge) redge = i;
            if (i >= 0x40) break;
        }
    }
    i32 pos;
    if (rmin > dl) { pos = lpos; bl = dl; }
    else if (rmin < dl) { pos = rpos; bl = rmin; }
    else if (dl < bl) {
        bl = dl;
        pos = (idx - lpos < rpos - idx) ? lpos : rpos;
    } else if (ledge == 0 && redge == 0x40) {
        pos = idx < 0x40 - idx ? 0 : 0x40;
    } else {
        pos = ledge < 0x40 - redge ? ledge : redge;
    }
    e.wf(px, (float)((double)pos * 0.0625 - 2.0));                   // exact for |pos| < 2^20
    e.w32(lo, 0xC0000000u);                                          // -2.0f (written into the arg slot by the exe)
    e.w32(hi, 0x40000000u);                                          // 2.0f
    { const u32 a[1] = {hi}; e.call(::game::exe::fn::other::BSP_Math_ClampInPlace, px, a, 1, RET_VOID, lo); }   // Math_ClampInPlace(ecx, edx = lo, hi)
    return (double)bl;
}

// ------------------------------------------------------------------ HardwareInfo
// 0098DF90 BSP_HardwareInfo_RecommendDetailLevel (ecx = HardwareInfo, ret 0, eax = 0..3). Score =
// (cpu_class * 1.6 + mem_class * 0.5 + gpu_score * 0.9) / 3 in x87 (fstp float after the sum and after the divide).
template <class E>
u32 hwinfo_recommend_detail_98df90(E& e, u32 hw) {
    const u32 mem = e.r32(hw + 0x2C);
    if (mem < 0x1F4) return 0;
    const u32 cpu = e.r32(hw + 0x30);
    if (cpu < 0x640) return 0;
    const u32 gi = e.r32(hw + 0x28);
    const u32 g0 = e.r32(::game::exe::var::data::data_E0CFF0);
    u32 gs;
    if (gi != 0xFFFFFFFFu) gs = e.r32(gi * 12 + ::game::exe::var::data::data_E0CFF0);
    else {
        if (e.r32(hw + 0x20) < 0x101) return 0;
        gs = g0;
    }
    if (gs == 0) return 0;
    const i32 A = mem < 0x201 ? 1 : (mem < 0x3E8 ? 2 : 3);
    const i32 B = cpu < 0x9C4 ? 1 : (cpu < 0xC80 ? 2 : 3);
    const i32 C = (i32)(gi != 0xFFFFFFFFu ? e.r32(gi * 12 + ::game::exe::var::data::data_E0CFF0) : (e.r32(hw + 0x20) < 0x101 ? 0u : g0));
    const double k16 = 1.6000000238418579, k05 = 0.5, k09 = 0.89999997615814209;
    float sum, s;
    if (pc_mode() == PC24) {
        const float b = (float)((double)B * k16);
        const float a = (float)((double)A * k05);
        const float ab = (float)((double)b + (double)a);
        const float c = (float)((double)C * k09);
        sum = (float)((double)ab + (double)c);
        s = (float)((double)sum / 3.0);
    } else {
        sum = (float)((double)B * k16 + (double)A * k05 + (double)C * k09);
        s = (float)((double)sum / 3.0);
    }
    if (s > 0.0f && 1.5f > s) return 1;
    if (!(s < 1.5f) && !(s != s) && 2.5f > s) return 2;
    return 3;
}

}  // namespace pcore
