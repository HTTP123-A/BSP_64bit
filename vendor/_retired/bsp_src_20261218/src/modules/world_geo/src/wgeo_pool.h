// wgeo_pool.h - containers, slab pools, refcount helpers, quadnode teardown, atlas tokens, small wrappers of the
// world_geo cluster (port_world_geo_1211 luot 2, 11/12/2026). CHUA THU trong game.
// Reverse: capstone (agents\claude3\port_world_geo_1211\asm\*.asm), vanilla == hybrid bytes for every function here.
// CRT (operator new 0xBF55BE / 0xBF681B, free 0xBF65AC / 0xBF6989, strncpy 0xBF9280, memcpy 0xBF7680, eh vector
// ctor/dtor iterators 0xBF7CD1 / 0xBF7C6E) and Win32 imports (critical sections, InterlockedDecrement) are called
// through the exe like the original (native64: replace by the 64-bit standard library).
#pragma once
#include "wgeo_env.h"

namespace wgeo {

constexpr u32 kOpNew = ::game::exe::fn::memory::takeBytes;       // operator new (cdecl)
constexpr u32 kOpNew2 = ::game::exe::fn::crt::newMemory;      // operator new (cdecl, slab allocations)
constexpr u32 kFree = ::game::exe::fn::ship::deleteSlot;        // _free (cdecl)
constexpr u32 kFree2 = ::game::exe::fn::crt::free;       // _free_00bf6989 (cdecl)
constexpr u32 kStrncpy = ::game::exe::fn::other::strncpy;     // _strncpy (cdecl)
constexpr u32 kMemcpy = ::game::exe::fn::other::memcpy;      // _memcpy (cdecl)
constexpr u32 kEhVecCtor = ::game::exe::fn::other::fn_BF7CD1;   // `eh vector constructor iterator' (stdcall, 5 args)
constexpr u32 kEhVecDtor = ::game::exe::fn::other::fn_BF7C6E;   // `eh vector destructor iterator' (stdcall, 4 args)
constexpr u32 kIatLeaveCS = ::game::exe::var::imports::leaveCriticalSection;  // [IAT] LeaveCriticalSection
constexpr u32 kIatDeleteCS = ::game::exe::var::imports::deleteCriticalSection; // [IAT] DeleteCriticalSection
constexpr u32 kIatEnterCS = ::game::exe::var::imports::enterCriticalSection;  // [IAT] EnterCriticalSection
constexpr u32 kIatInitCS = ::game::exe::var::scene::startLock;   // [IAT] InitializeCriticalSection
constexpr u32 kIatIDec = ::game::exe::var::imports::interlockedDecrement;     // [IAT] InterlockedDecrement
constexpr u32 kPoolSingleton = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton;   // BSP_SizedStoragePool_GetSingleton (no args)
constexpr u32 kPoolReturn = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock;      // BSP_SizedStoragePool_ReturnBlock thiscall(ptr, size, 1) ret 0xC
constexpr u32 kPoolAlloc = ::game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock;       // BSP_SizedStoragePool_AllocateBlock thiscall(size, 1) ret 8
constexpr u32 kNodeUnlink = ::game::exe::fn::effects::endNode;      // BSP_Node_UnlinkAndRelease thiscall()
constexpr u32 kPoolListHead = ::game::exe::var::scene::newestPool;    // global intrusive list of pools

template <class E> inline u32 iat_call1(E& e, u32 iat, u32 a) { return call_i(e, e.r32(iat), 0, {a}); }

// refcounted object {vtbl, +4 refcount}: if (InterlockedDecrement(&rc) == 0) vtbl[0](this) (thiscall, no args)
template <class E> inline void release_rc(E& e, u32 p) {
    if (iat_call1(e, kIatIDec, p + 4) == 0) call_v(e, vfn(e, p, 0), p, {});
}
template <class E> inline void pool_return_block(E& e, u32 ptr, u32 size) {
    const u32 pool = call_i(e, kPoolSingleton, 0, {});
    call_v(e, kPoolReturn, pool, {ptr, size, 1});
}

// ---------------------------------------------------------------- pointer vectors {data, i32 count, i32 cap}
// 00B1C660 BSP_InstanceGroupPointers_Reserve / 00B1C500 BSP_InstanceEntryPointers_Reserve: thiscall(n) ret 4.
// n < 1 -> 1; cap >= n (signed) -> nothing; else new[4n], copy count words (slot skipped if its address is 0),
// free(old) (also when old is null), data = new, cap = n.
template <class E>
void ptrvec_reserve_b1c660(E& e, u32 self, u32 nb) {
    i32 n = (i32)nb;
    if (n < 1) n = 1;
    if ((i32)e.r32(self + 8) >= n) return;
    const u32 nw = call_i(e, kOpNew, 0, {4u * (u32)n});
    for (i32 i = 0; i < (i32)e.r32(self + 4); ++i) {
        const u32 d = nw + 4u * (u32)i;
        if (d) e.w32(d, e.r32(e.r32(self) + 4u * (u32)i));
    }
    call_v(e, kFree2, 0, {e.r32(self)});
    e.w32(self, nw);
    e.w32(self + 8, (u32)n);
}

// 00B1C7C0 / 00B49700 / 00B7BC70 ..._ResizeCleared/_Resize (4-byte slots): thiscall(n) ret 4.
// n > cap (signed) -> reserve(n); slots [count, n) = 0 (address 0 skipped); count = n.
template <class E, class Res>
void ptrvec_resize_cleared(E& e, u32 self, u32 nb, Res reserve) {
    const i32 n = (i32)nb;
    if (n > (i32)e.r32(self + 8)) reserve(n);
    for (i32 i = (i32)e.r32(self + 4); i < n; ++i) {
        const u32 d = e.r32(self) + 4u * (u32)i;
        if (d) e.w32(d, 0);
    }
    e.w32(self + 4, (u32)n);
}
template <class E> void ptrvec_resize_b1c7c0(E& e, u32 self, u32 n) {
    ptrvec_resize_cleared(e, self, n, [&](i32 k) { ptrvec_reserve_b1c660(e, self, (u32)k); });
}
constexpr u32 kPhysPtrReserve = ::game::exe::fn::other::BSP_NativePhysicalBufferPointerArray_Reserve;   // BSP_NativePhysicalBufferPointerArray_Reserve thiscall(n) ret 4
constexpr u32 kBacklinkReserve = ::game::exe::fn::other::BSP_AmbientBacklinks_Reserve;  // BSP_AmbientBacklinks_Reserve thiscall(n) ret 4
constexpr u32 kDistReserve8 = ::game::exe::fn::mission::DistortionRecords_Reserve8;     // BSP_DistortionRecords_Reserve8 thiscall(n) ret 4
template <class E> void ptrvec_resize_b49700(E& e, u32 self, u32 n) {
    ptrvec_resize_cleared(e, self, n, [&](i32 k) { call_v(e, kPhysPtrReserve, self, {(u32)k}); });
}
template <class E> void ptrvec_resize_b7bc70(E& e, u32 self, u32 n) {
    ptrvec_resize_cleared(e, self, n, [&](i32 k) { call_v(e, kBacklinkReserve, self, {(u32)k}); });
}
// 00B4EE20 BSP_DistortionRecords_Resize8: same with 8-byte records {0, 0}.
template <class E>
void distrec_resize8_b4ee20(E& e, u32 self, u32 nb) {
    const i32 n = (i32)nb;
    if (n > (i32)e.r32(self + 8)) call_v(e, kDistReserve8, self, {nb});
    for (i32 i = (i32)e.r32(self + 4); i < n; ++i) {
        const u32 d = e.r32(self) + 8u * (u32)i;
        if (d) {
            e.w32(d, 0);
            e.w32(d + 4, 0);
        }
    }
    e.w32(self + 4, nb);
}

// 00BAEFB0 BSP_CoastSegmentVector_Reserve (28-byte records: 6 floats FLD/FSTP + 1 dword) /
// 00BAF450 BSP_CoastPointVector_Reserve (44-byte records: 9 floats FLD/FSTP + 2 dwords): thiscall(n) ret 4.
// n < 32 -> 32 (signed); cap >= n -> nothing; else new[elem*n], copy, free(old), data = new, cap = n.
template <class E>
void coastvec_reserve(E& e, u32 self, u32 nb, u32 elem, u32 nfloat) {
    i32 n = (i32)nb;
    if (n < 0x20) n = 0x20;
    if ((i32)e.r32(self + 8) >= n) return;
    const u32 nw = call_i(e, kOpNew, 0, {elem * (u32)n});
    for (i32 i = 0; i < (i32)e.r32(self + 4); ++i) {
        const u32 d = nw + elem * (u32)i;
        if (!d) continue;
        const u32 s = e.r32(self) + elem * (u32)i;
        for (u32 k = 0; k < elem; k += 4) e.w32(d + k, k < 4 * nfloat ? x87copy(e.r32(s + k)) : e.r32(s + k));
    }
    call_v(e, kFree2, 0, {e.r32(self)});
    e.w32(self, nw);
    e.w32(self + 8, (u32)n);
}
template <class E> void coastseg_reserve_baefb0(E& e, u32 self, u32 n) { coastvec_reserve(e, self, n, 28, 6); }
template <class E> void coastpt_reserve_baf450(E& e, u32 self, u32 n) { coastvec_reserve(e, self, n, 44, 9); }

// ---------------------------------------------------------------- slab pools
// pool: +0C CRITICAL_SECTION (+24 = its +18 recursion-style counter bumped by hand), +28 slabs*, +2C u32 count,
// +30 u32 cap, +34 i32 first slab with free slots (-1 none).
// 0070AFD0 BSP_FlagPool_ReleaseEmptyBlocks / 00B4A270 BSP_PhysicalBufferPool_TrimEmptySlabs /
// 00B8F270 BSP_GroupPool_TrimEmptySlabs: thiscall ret 0. Every slab whose u16 free count (+cnt) == 32 is freed and
// replaced by the last one (whose 32 slot back-indices at +idx + k*stride are restamped), index re-checked.
// Then +34 = first slab with free count != 0, else -1.
template <class E>
void pool_trim_slabs(E& e, u32 self, u32 cnt, u32 idx, u32 stride) {
    for (u32 i = 0; i < e.r32(self + 0x2C); ++i) {
        const u32 slab = e.r32(e.r32(self + 0x28) + 4 * i);
        if (e.r16(slab + cnt) != 0x20) continue;
        call_v(e, kFree, 0, {slab});
        const u32 arr = e.r32(self + 0x28);
        const u32 c = e.r32(self + 0x2C);
        e.w32(arr + 4 * i, e.r32(arr + 4 * c - 4));
        e.w32(self + 0x2C, c - 1);
        if (i < e.r32(self + 0x2C)) {
            const u32 s2 = e.r32(e.r32(self + 0x28) + 4 * i);
            for (u32 k = 0; k < 0x20; ++k) e.w32(s2 + idx + k * stride, i);
        }
        --i;
    }
    e.w32(self + 0x34, 0xFFFFFFFFu);
    const u32 arr = e.r32(self + 0x28);
    for (u32 i = 0; i < e.r32(self + 0x2C); ++i) {
        if (e.r16(e.r32(arr + 4 * i) + cnt) != 0) {
            e.w32(self + 0x34, i);
            return;
        }
    }
}
template <class E> void flagpool_release_70afd0(E& e, u32 s) { pool_trim_slabs(e, s, 0x3440, 0x19C, 0x1A0); }
template <class E> void physpool_trim_b4a270(E& e, u32 s) { pool_trim_slabs(e, s, 0x640, 0x2C, 0x30); }
template <class E> void grouppool_trim_b8f270(E& e, u32 s) { pool_trim_slabs(e, s, 0x31C0, 0x188, 0x18C); }

// signed division by a constant exactly as MSVC emits it (imul magic, [add n], sar, + sign bit)
inline i32 magic_div(i32 n, u32 magic, int sh, bool add) {
    i32 hi = (i32)(((int64_t)(i32)magic * (int64_t)n) >> 32);
    if (add) hi += n;
    hi >>= sh;
    return hi + (i32)((u32)hi >> 31);
}

// 00AF1D30 BSP_NativeTracelinePool_ReturnRawSlot: thiscall(pool) (slot) ret 4. Slab = slabs[slot+1B8];
// free list u16 at slab+3780, count u16 at slab+37C0, element 0x1BC; +34 = min(+34, slab index) (unsigned).
template <class E>
void tracepool_return_af1d30(E& e, u32 self, u32 slot) {
    const u32 cs = self + 0xC;
    iat_call1(e, kIatEnterCS, cs);
    e.w32(cs + 0x18, e.r32(cs + 0x18) + 1);
    const u32 si = e.r32(slot + 0x1B8);
    const u32 slab = e.r32(e.r32(self + 0x28) + 4 * si);
    const i32 k = magic_div((i32)(slot - slab), 0x939A85C5u, 8, true);
    const u32 n = e.r16(slab + 0x37C0);
    e.w16(slab + 2 * n + 0x3780, (u16)k);
    e.w16(slab + 0x37C0, (u16)(e.r16(slab + 0x37C0) + 1));
    if (si < e.r32(self + 0x34)) e.w32(self + 0x34, si);
    e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
    iat_call1(e, kIatLeaveCS, cs);
}
// 00AF1EA0 BSP_NativeTraceline_ReturnRawSlot: thiscall(slot) ret 0 -> pool 0xF8C288.
constexpr u32 kTracePool = ::game::exe::var::data::data_F8C288;
template <class E> void trace_return_slot_af1ea0(E& e, u32 slot) { tracepool_return_af1d30(e, kTracePool, slot); }

// 00AF32F0 BSP_NativeTracelinePool_AllocateRawSlot / 00B4B0A0 BSP_LogicalIndexPool_AllocateSlot: thiscall ret 0,
// eax = slot. No slab with room (+34 == -1): new slab (operator new 0xBF681B, init thiscall(index) ret 4, 0 if new
// failed) appended (array grows to 2*cap+2). Pops a slot index from the free list, +34 moves to the next slab with
// room when this one is full.
struct SlabKind {
    u32 size, init, cnt, flist, elem;
};
constexpr SlabKind kTraceSlab{0x37C4, ::game::exe::fn::app::BSP_NativeTracelineSlab_Initialize, 0x37C0, 0x3780, 0x1BC};
constexpr SlabKind kLogIdxSlab{0x544, ::game::exe::fn::app::BSP_LogicalIndexPool_InitializeSlab, 0x540, 0x500, 40};
template <class E>
u32 pool_allocate_slot(E& e, u32 self, const SlabKind& k) {
    const u32 cs = self + 0xC;
    iat_call1(e, kIatEnterCS, cs);
    e.w32(cs + 0x18, e.r32(cs + 0x18) + 1);
    if (e.r32(self + 0x34) == 0xFFFFFFFFu) {
        e.w32(self + 0x34, e.r32(self + 0x2C));
        const u32 m = call_i(e, kOpNew2, 0, {k.size});
        const u32 slab = m ? call_i(e, k.init, m, {e.r32(self + 0x34)}) : 0;
        if (e.r32(self + 0x2C) == e.r32(self + 0x30)) {
            const u32 cap = 2 * e.r32(self + 0x30) + 2;
            e.w32(self + 0x30, cap);
            const u32 nw = call_i(e, kOpNew, 0, {4 * cap});
            for (u32 i = 0; i < e.r32(self + 0x2C); ++i) {
                const u32 d = nw + 4 * i;
                if (d) e.w32(d, e.r32(e.r32(self + 0x28) + 4 * i));
            }
            const u32 old = e.r32(self + 0x28);
            if (old) call_v(e, kFree2, 0, {old});
            e.w32(self + 0x28, nw);
        }
        const u32 d = e.r32(self + 0x28) + 4 * e.r32(self + 0x2C);
        if (d) e.w32(d, slab);
        e.w32(self + 0x2C, e.r32(self + 0x2C) + 1);
    }
    const u32 slab = e.r32(e.r32(self + 0x28) + 4 * e.r32(self + 0x34));
    const u16 c = (u16)(e.r16(slab + k.cnt) - 1);
    e.w16(slab + k.cnt, c);
    const u32 res = slab + e.r16(slab + k.flist + 2u * c) * k.elem;
    if (c == 0) {
        u32 j = e.r32(self + 0x34) + 1;
        e.w32(self + 0x34, 0xFFFFFFFFu);
        if (j < e.r32(self + 0x2C)) {
            for (; j < e.r32(self + 0x2C); ++j) {
                if (e.r16(e.r32(e.r32(self + 0x28) + 4 * j) + k.cnt) != 0) {
                    e.w32(self + 0x34, j);
                    break;
                }
            }
        }
    }
    e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
    iat_call1(e, kIatLeaveCS, cs);
    return res;
}
template <class E> u32 tracepool_alloc_af32f0(E& e, u32 s) { return pool_allocate_slot(e, s, kTraceSlab); }
template <class E> u32 logidxpool_alloc_b4b0a0(E& e, u32 s) { return pool_allocate_slot(e, s, kLogIdxSlab); }

// 00B4AFC0 BSP_LogicalIndexBufferPool_Construct: thiscall ret 0, eax = self. Links the pool at the head of the
// global list 0xE188B4, vtbl 0xD61D68, InitializeCriticalSection(+0C), empty slab array then reserve 32.
template <class E>
u32 logidxpool_construct_b4afc0(E& e, u32 self) {
    e.w32(self, ::game::exe::var::scene::poolBase);
    e.w32(self + 4, 0);
    e.w32(self + 8, e.r32(kPoolListHead));
    const u32 h = e.r32(kPoolListHead);
    if (h) e.w32(h + 4, self);
    e.w32(kPoolListHead, self);
    e.w32(self, ::game::exe::var::rdata::rdata_D61D68);
    iat_call1(e, kIatInitCS, self + 0xC);
    e.w32(self + 0x24, 0);
    e.w32(self + 0x28, 0);
    e.w32(self + 0x2C, 0);
    e.w32(self + 0x30, 0);
    e.w32(self + 0x34, 0xFFFFFFFFu);
    if (e.r32(self + 0x30) < 0x20) {
        e.w32(self + 0x30, 0x20);
        const u32 nw = call_i(e, kOpNew, 0, {0x80});
        for (u32 i = 0; i < e.r32(self + 0x2C); ++i) {
            const u32 d = nw + 4 * i;
            if (d) e.w32(d, e.r32(e.r32(self + 0x28) + 4 * i));
        }
        const u32 old = e.r32(self + 0x28);
        if (old) call_v(e, kFree2, 0, {old});
        e.w32(self + 0x28, nw);
    }
    return self;
}

// 00B4A190 BSP_PhysicalBufferPool_Destroy (vtbl 0xD61D60) / 00BF33A0 BSP_NativePhysicalProviderPool_Destroy
// (vtbl 0xD68E68): thiscall ret 0. Free every slab, free the array, leave the critical section as many times as
// +24 says, DeleteCriticalSection, unlink from the global pool list.
template <class E>
void pool_destroy(E& e, u32 self, u32 vt) {
    e.w32(self, vt);
    for (u32 i = 0; i < e.r32(self + 0x2C); ++i) call_v(e, kFree, 0, {e.r32(e.r32(self + 0x28) + 4 * i)});
    const u32 a = e.r32(self + 0x28);
    if (a) call_v(e, kFree2, 0, {a});
    const u32 cs = self + 0xC;
    if ((i32)e.r32(self + 0x24) > 0) {
        do {
            e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
            iat_call1(e, kIatLeaveCS, cs);
        } while ((i32)e.r32(cs + 0x18) > 0);
    }
    iat_call1(e, kIatDeleteCS, cs);
    e.w32(self, ::game::exe::var::scene::poolBase);
    const u32 prev = e.r32(self + 4);
    if (prev) e.w32(prev + 8, e.r32(self + 8));
    else e.w32(kPoolListHead, e.r32(self + 8));
    const u32 next = e.r32(self + 8);
    if (next) e.w32(next + 4, e.r32(self + 4));
}
template <class E> void physpool_destroy_b4a190(E& e, u32 s) { pool_destroy(e, s, ::game::exe::var::rdata::rdata_D61D60); }
template <class E> void provpool_destroy_bf33a0(E& e, u32 s) { pool_destroy(e, s, ::game::exe::vtable::NativePhysicalProviderPool); }

// 00B4B490 BSP_NativePhysicalIndexBuffer_DestroyBase: thiscall ret 0. Pointer array +8 resized to 0, freed,
// then 0xBD30F0 RefCounted_DestroyBase.
template <class E>
void physib_destroy_base_b4b490(E& e, u32 self) {
    ptrvec_resize_b49700(e, self + 8, 0);
    call_v(e, kFree2, 0, {e.r32(self + 8)});
    call_v(e, ::game::exe::fn::counted::end, self, {});
}

// 00B20F60 / 00B210A0 / 00B60070 BSP_ComObject_GetRefCount: thiscall ret 0, eax. null -> 0; else AddRef (vtbl+4,
// stdcall(this)) then Release (vtbl+8, vtbl re-read), returns AddRef() - 1.
template <class E>
u32 com_refcount_b20f60(E& e, u32 self) {
    if (!self) return 0;
    const u32 r = call_i(e, vfn(e, self, 4), self, {self});
    call_i(e, vfn(e, self, 8), self, {self});
    return r - 1;
}

// ---------------------------------------------------------------- instance groups
// 00B1C4F0 BSP_InstanceEntryPointers_Construct: thiscall ret 0, eax = self; {0, 0, 0}.
template <class E> u32 entryptrs_construct_b1c4f0(E& e, u32 self) {
    e.w32(self, 0);
    e.w32(self + 4, 0);
    e.w32(self + 8, 0);
    return self;
}
// 00B1D1D0 BSP_InstanceEntryPointers_Destroy: thiscall ret 0. ResizeCleared(0) (0xB1C770, exe) then free(data).
template <class E> void entryptrs_destroy_b1d1d0(E& e, u32 self) {
    call_v(e, ::game::exe::fn::other::BSP_InstanceEntryPointers_ResizeCleared, self, {0});
    call_v(e, kFree2, 0, {e.r32(self)});
}
// 00B1D6F0 BSP_InstanceGroup_Construct: thiscall ret 0, eax = self. +0/+4/+8 = 0, 2 x 12-byte entry-pointer
// vectors at +24 built by the eh vector ctor (ctor 0xB1C4F0, dtor 0xB1D1D0), +0C..+20 = 0.
template <class E> u32 instgroup_construct_b1d6f0(E& e, u32 self) {
    e.w32(self, 0);
    e.w32(self + 4, 0);
    e.w32(self + 8, 0);
    call_v(e, kEhVecCtor, 0, {self + 0x24, 0xC, 2, ::game::exe::fn::other::BSP_InstanceEntryPointers_Construct, ::game::exe::fn::other::BSP_InstanceEntryPointers_Destroy});
    e.w32(self + 0x20, 0);
    e.w32(self + 0x1C, 0);
    e.w32(self + 0x10, 0);
    e.w32(self + 0x0C, 0);
    e.w32(self + 0x18, 0);
    e.w32(self + 0x14, 0);
    return self;
}
// 00B1D760 BSP_InstanceGroup_Destroy: thiscall ret 0.
template <class E> void instgroup_destroy_b1d760(E& e, u32 self) {
    const u32 p = e.r32(self);
    if (p) {
        release_rc(e, p);
        e.w32(self, 0);
    }
    for (u32 off : {0x1Cu, 0x20u}) {
        const u32 n = e.r32(self + off);
        if (n) {
            call_v(e, kNodeUnlink, n, {});
            e.w32(self + off, 0);
        }
    }
    call_v(e, kEhVecDtor, 0, {self + 0x24, 0xC, 2, ::game::exe::fn::other::BSP_InstanceEntryPointers_Destroy});
    const u32 a = e.r32(self + 8);
    if (a) pool_return_block(e, a, e.r32(self + 4) + 1);
}

// 00B4EF90 BSP_DistortionOwner_AddObject: thiscall(owner) (obj a, obj b) ret 8.
// b == 0: 0xB6D890 PropagateRootRegistration thiscall(a) (owner+3C). Else na = a->vt10(0,0), SetVisibility(na, 0.0,
// 0), nb = b->vt10(0,0), record {na, nb} appended to the 8-byte vector +254 (grows 2x, min 1).
template <class E> void distowner_add_b4ef90(E& e, u32 self, u32 a, u32 b) {
    if (!b) {
        call_v(e, ::game::exe::fn::ship::initModel, a, {e.r32(self + 0x3C)});
        return;
    }
    const u32 na = call_i(e, vfn(e, a, 0x10), a, {0, 0});
    call_v(e, ::game::exe::fn::node::setVisibility, na, {0, 0});
    const u32 nb = call_i(e, vfn(e, b, 0x10), b, {0, 0});
    const u32 v = self + 0x254;
    if (e.r32(v + 4) == e.r32(v + 8)) {
        i32 n = (i32)(2 * e.r32(v + 8));
        if (n <= 1) n = 1;
        call_v(e, kDistReserve8, v, {(u32)n});
    }
    const u32 d = e.r32(v) + 8 * e.r32(v + 4);
    if (d) {
        e.w32(d, na);
        e.w32(d + 4, nb);
    }
    e.w32(v + 4, e.r32(v + 4) + 1);
}
// 00B4F030 BSP_DistortionOwner_ReleaseObjects: thiscall ret 0.
template <class E> void distowner_release_b4f030(E& e, u32 self) {
    for (u32 i = 0; i < e.r32(self + 0x258); ++i) {
        const u32 r = e.r32(self + 0x254) + 8 * i;
        const u32 c = e.r32(r), s = e.r32(r + 4);
        if (c) call_v(e, kNodeUnlink, c, {});
        if (s) release_rc(e, s);
    }
    distrec_resize8_b4ee20(e, self + 0x254, 0);
}

// ---------------------------------------------------------------- quadtree teardown
// 00AE09D0 BSP_BushQuadNode_DestroyChildren: thiscall ret 0, children +1C..+28 (recursive, free, null).
template <class E> void bushnode_destroy_children_ae09d0(E& e, u32 self) {
    for (u32 off = 0x1C; off <= 0x28; off += 4) {
        const u32 c = e.r32(self + off);
        if (!c) continue;
        bushnode_destroy_children_ae09d0(e, c);
        call_v(e, kFree, 0, {c});
        e.w32(self + off, 0);
    }
}
// 00AE4F70 BSP_TreeQuadNode_DestroyChildren: thiscall ret 0. Children +2C..+38 only when +24 > 0 (signed);
// refcounted +54 released; +14 freed; +14/+18/+1C = 0.
template <class E> void treenode_destroy_children_ae4f70(E& e, u32 self) {
    if ((i32)e.r32(self + 0x24) > 0) {
        for (u32 off = 0x2C; off <= 0x38; off += 4) {
            const u32 c = e.r32(self + off);
            if (!c) continue;
            treenode_destroy_children_ae4f70(e, c);
            call_v(e, kFree, 0, {c});
            e.w32(self + off, 0);
        }
    }
    const u32 p = e.r32(self + 0x54);
    if (p) {
        release_rc(e, p);
        e.w32(self + 0x54, 0);
    }
    const u32 a = e.r32(self + 0x14);
    if (a) call_v(e, kFree, 0, {a});
    e.w32(self + 0x14, 0);
    e.w32(self + 0x18, 0);
    e.w32(self + 0x1C, 0);
}
// 00AE08E0 BSP_BushQuadNode_DeleteOwned / 00AE2EC0 BSP_TreeQuadNodePtr_Delete_Unreferenced: thiscall(node**) ret 0.
template <class E> void bushnode_delete_ae08e0(E& e, u32 self) {
    const u32 p = e.r32(self);
    if (!p) return;
    bushnode_destroy_children_ae09d0(e, p);
    call_v(e, kFree, 0, {p});
    e.w32(self, 0);
}
template <class E> void treenode_delete_ae2ec0(E& e, u32 self) {
    const u32 p = e.r32(self);
    if (!p) return;
    treenode_destroy_children_ae4f70(e, p);
    call_v(e, kFree, 0, {p});
    e.w32(self, 0);
}

// ---------------------------------------------------------------- atlas text tokens
inline bool printable_gt20(u8 c) { return (int8_t)c > 0x20; }
// 00AEE340 BSP_AtlasToken_AssignPrintablePrefix: thiscall(PooledText {ptr}) (const char* s) ret 4, eax = length.
// Length = run of bytes in (0x20, 0x7F) (signed char compares); 0 -> nothing. Else release the old bytes
// (0xAEE1E0), allocate n+1 from the sized pool, strncpy, terminate.
template <class E> u32 atlas_assign_prefix_aee340(E& e, u32 self, u32 s) {
    if (!s) return 0;
    i32 n = 0;
    u8 c = e.r8(s);
    if ((int8_t)c > 0x20) {
        while ((int8_t)c < 0x7F) {
            c = e.r8(s + (u32)n + 1);
            ++n;
            if (!printable_gt20(c)) break;
        }
    }
    if (n == 0) return 0;
    const u32 old = e.r32(self);
    if (old) call_v(e, ::game::exe::fn::menu::NativePooledText_ReleaseBytes, self, {old});
    const u32 pool = call_i(e, kPoolSingleton, 0, {});
    const u32 blk = call_i(e, kPoolAlloc, pool, {(u32)n + 1, 1});
    e.w32(self, blk);
    call_v(e, kStrncpy, 0, {blk, s, (u32)n});
    e.w8(e.r32(self) + (u32)n, 0);
    return (u32)n;
}
// 00AEE3C0 BSP_AtlasLine_GetToken: thiscall(PooledText line) (PooledText* out, i32 k) ret 8, eax = out.
// k-th token (tokens = printable runs separated by spaces; scanning stops at the first byte outside [0x20, 0x7F)).
// Found: local {0,0} gets the prefix, out = copy, local[1] = 1, Clear(local). Else out = copy of the empty local.
template <class E> u32 atlas_get_token_aee3c0(E& e, u32 self, u32 out, u32 k) {
    const u32 m = e.local_mark();
    const u32 L = e.local(8);
    e.w32(L, 0);
    e.w32(L + 4, 0);
    const u32 s = e.r32(self);
    auto pr = [](u8 c) { return (int8_t)c >= 0x20 && (int8_t)c < 0x7F; };
    if (s) {
        i32 len = 0;
        while (e.r8(s + (u32)len)) ++len;
        if (len > 0) {
            i32 cnt = pr(e.r8(s)) ? 0 : -1;
            i32 i = 0;
            for (;;) {
                const u8 c = e.r8(s + (u32)i);
                if (!pr(c)) break;
                if (cnt == (i32)k) {
                    atlas_assign_prefix_aee340(e, L, s + (u32)i);
                    call_v(e, ::game::exe::fn::hud::BSP_NativePooledText_CopyConstruct, out, {L});
                    e.w32(L + 4, 1);
                    call_v(e, ::game::exe::fn::scene::endText, L, {});
                    e.local_release(m);
                    return out;
                }
                if (c == 0x20) {
                    ++cnt;
                    if (i >= len) break;
                    while (i < len && e.r8(s + (u32)i) == 0x20) ++i;
                    if (i >= len) break;
                } else {
                    ++i;
                    if (i >= len) break;
                }
            }
        }
    }
    call_v(e, ::game::exe::fn::hud::BSP_NativePooledText_CopyConstruct, out, {L});
    e.local_release(m);
    return out;
}

// ---------------------------------------------------------------- misc
// 00880A60 BSP_PatchIndexList_Push: thiscall(list {hdr*}) (const u16* v) ret 4. hdr {data, i32 count, i32 cap}
// (null hdr = empty). Full -> 0x4E7690 Reserve(max(cap + cap/4, 32)). data[count++] = *v.
template <class E> void patchidx_push_880a60(E& e, u32 self, u32 v) {
    u32 h = e.r32(self);
    const u32 cnt = h ? e.r32(h + 4) : 0, cap = h ? e.r32(h + 8) : 0;
    if (cnt == cap) {
        const i32 c = h ? (i32)e.r32(h + 8) : 0;
        i32 n = c / 4 + c;   // cdq / and 3 / sar 2 = truncating division
        if (n <= 0x20) n = 0x20;
        call_v(e, ::game::exe::fn::scene::PatchIndexList_Reserve, self, {(u32)n});
    }
    h = e.r32(self);
    const u32 data = e.r32(h);
    const u32 idx = h ? e.r32(h + 4) : 0;
    e.w16(data + 2 * idx, e.r16(v));
    h = e.r32(self);
    if (h) e.w32(h + 4, e.r32(h + 4) + 1);
    else e.w32(4, 1);
}

// 00473DF0 BSP_BuoyClass_Construct: NamedClassBase ctor (0x489E60), vtbl 0xCE5E14, eax = self.
template <class E> u32 buoyclass_construct_473df0(E& e, u32 self) {
    call_v(e, ::game::exe::fn::other::NamedClassBase_Construct_00489E60, self, {});
    e.w32(self, ::game::exe::var::text::n0AG);
    return self;
}
// 004B4F10 BSP_SamplerOwner_ClearPublicationBase: [0xF8D420] = 0, vtbl 0xCE3818.
template <class E> void sampler_clear_pub_4b4f10(E& e, u32 self) {
    e.w32(::game::exe::var::data::data_F8D420, 0);
    e.w32(self, ::game::exe::vtable::NoTable);
}
// 00AF1980 BSP_NativeTraceline_Destroy: vtbl 0xD0C8C8, free(+188), tail jmp 0xB750C0 Model_Destroy.
template <class E> u32 trace_destroy_af1980(E& e, u32 self) {
    const u32 a = e.r32(self + 0x188);
    e.w32(self, ::game::exe::var::rdata::rdata_D0C8C8);
    if (a) call_v(e, kFree2, 0, {a});
    return call_i(e, ::game::exe::fn::effects::endModel, self, {});
}
// 00858380 BSP_NativeTraceline_ScalarDelete: thiscall(flags) ret 4, eax = self.
template <class E> u32 trace_scalar_delete_858380(E& e, u32 self, u32 flags) {
    trace_destroy_af1980(e, self);
    if (flags & 1) trace_return_slot_af1ea0(e, self);
    return self;
}
// 00AF1AC0 BSP_NativeTracelinePoolTable_FreeBacking: free(*self) when non-null.
template <class E> void trace_free_backing_af1ac0(E& e, u32 self) {
    const u32 a = e.r32(self);
    if (a) call_v(e, kFree2, 0, {a});
}
// 00B33A90: +8 = v (ret 4).  00B40000: eax = self + 1B4.  00B40750: out[0..3] = +390..+39C (FLD/FSTP, ret 4).
template <class E> void tagged_write08_b33a90(E& e, u32 self, u32 v) { e.w32(self + 8, v); }
template <class E> u32 tagged_addr1b4_b40000(E&, u32 self) { return self + 0x1B4; }
template <class E> void tagged_f32x4_b40750(E& e, u32 self, u32 out) {
    for (u32 k = 0; k < 16; k += 4) e.w32(out + k, x87copy(e.r32(self + 0x390 + k)));
}
// 00B48000 BSP_HardwareLayoutSlab_StampSlabIndex: 32 slots (+40, stride 0x44) = v (ret 4).
template <class E> void hwslab_stamp_b48000(E& e, u32 self, u32 v) {
    for (u32 k = 0; k < 0x20; ++k) e.w32(self + 0x40 + 0x44 * k, v);
}
// 00B48FE0 BSP_LogicalIndexSlab_PushFreeSlot: (slot) ret 4, index = (slot - slab) / 40 pushed on the u16 free list.
template <class E> void logidx_push_free_b48fe0(E& e, u32 self, u32 slot) {
    const i32 k = magic_div((i32)(slot - self), 0x66666667u, 4, false);
    const u32 n = e.r16(self + 0x540);
    e.w16(self + 2 * n + 0x500, (u16)k);
    e.w16(self + 0x540, (u16)(e.r16(self + 0x540) + 1));
}
// 00B4BB20 BSP_NativePrivateIndexBuffer_ScalarDelete: (flags) ret 4: 0xB4B900 destruct, free(self) if flags & 1.
template <class E> u32 privib_scalar_delete_b4bb20(E& e, u32 self, u32 flags) {
    call_v(e, ::game::exe::fn::render::BSP_D3D9IndexBuffer_Destruct, self, {});
    if (flags & 1) call_v(e, kFree, 0, {self});
    return self;
}
// 00B56AF0 BSP_MshdNode_ReturnNameStorage: +8 != 0 -> sized pool ReturnBlock(+8, +4 + 1, 1).
template <class E> void mshd_return_name_b56af0(E& e, u32 self) {
    const u32 a = e.r32(self + 8);
    if (a) pool_return_block(e, a, e.r32(self + 4) + 1);
}
// 00B87110: fastcall(ECX dst, EDX src) ret 0: dst != 0 -> dst[0..1] = src[0..1].
template <class E> void dwpair_copy_b87110(E& e, u32 dst, u32 src) {
    if (!dst) return;
    e.w32(dst, e.r32(src));
    e.w32(dst + 4, e.r32(src + 4));
}
// 00B8F450 BSP_GroupPool_AllocateStaticRawSlot: tail jmp 0xB8F310 AllocateRawSlot(pool 0x10902F4).
template <class E> u32 grouppool_static_alloc_b8f450(E& e) { return call_i(e, ::game::exe::fn::groupPool::allocateRawSlot, ::game::exe::var::scene::backValue, {}); }

// 00B44FD0 BSP_ConstructNativeGenericInstanceGenerator: thiscall(a, b) ret 8, eax = self. Local NativeString
// {0, 0} resized to 0x11 and filled from 0xD61C08 (17 chars + NUL), ConstructDeclarations(a, b, &str), the string
// storage returned to the sized pool, vtbl 0xD61BFC.
template <class E> u32 generic_instgen_construct_b44fd0(E& e, u32 self, u32 a, u32 b) {
    const u32 m = e.local_mark();
    const u32 S = e.local(8);
    e.w32(S, 0);
    e.w32(S + 4, 0);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, S, {0x11, 1});
    if (e.r32(S + 4)) call_v(e, kMemcpy, 0, {e.r32(S + 4), ::game::exe::var::text::uf44uf44uf44_mvfm, e.r32(S) + 1});
    call_v(e, ::game::exe::fn::other::BSP_InstanceGenerator_ConstructDeclarations, self, {a, b, S});
    const u32 p = e.r32(S + 4);
    if (p) pool_return_block(e, p, e.r32(S) + 1);
    e.w32(self, ::game::exe::var::rdata::rdata_D61BFC);
    e.local_release(m);
    return self;
}

// 00B49F80 BSP_LogicalIndexBuffer_SaveForDeviceReset: thiscall ret 0. Skipped for pool type (+10 & F000) == 1000
// or no buffer (+8). Device check (vt+1C), AddRef/Release probe, copy of the locked index data into new[size]
// (+1C), unlock, 0xB23180 ReleaseForReset.
template <class E> void logib_save_reset_b49f80(E& e, u32 self) {
    if ((e.r32(self + 0x10) & 0xF000) == 0x1000) return;
    u32 ib = e.r32(self + 8);
    if (!ib) return;
    if (!call_i(e, vfn(e, ib, 0x1C), ib, {})) return;
    ib = e.r32(self + 8);
    const u32 d = call_i(e, vfn(e, ib, 0x1C), ib, {});
    if (d) {
        call_i(e, vfn(e, d, 4), d, {d});
        call_i(e, vfn(e, d, 8), d, {d});
    }
    ib = e.r32(self + 8);
    const u32 sz = call_i(e, vfn(e, ib, 0x18), ib, {});
    e.w32(self + 0x1C, call_i(e, kOpNew, 0, {sz}));
    const u32 m = e.local_mark();
    const u32 L = e.local(4);
    e.w32(L, 0);
    ib = e.r32(self + 8);
    const u32 vt = e.r32(ib);
    const u32 sz2 = call_i(e, e.r32(vt + 0x18), ib, {});
    ib = e.r32(self + 8);
    const u32 data = call_i(e, e.r32(vt + 8), ib, {sz2, 0, 1, L, 1});
    ib = e.r32(self + 8);
    const u32 sz3 = call_i(e, vfn(e, ib, 0x18), ib, {});
    call_v(e, kMemcpy, 0, {e.r32(self + 0x1C), data, sz3});
    ib = e.r32(self + 8);
    call_v(e, vfn(e, ib, 0xC), ib, {});
    call_v(e, ::game::exe::fn::other::BSP_PhysicalIndexBuffer_ReleaseForReset, e.r32(self + 8), {});
    e.local_release(m);
}

// 00B5BBC0 BSP_SystemConstant_ConstructRecord: thiscall(NativeString* name, a1, rows, cols, a4) ret 0x14, eax = self.
// +0 = 0xFFFF, +4 = rows*cols, name copied into +14 {len, ptr} (skipped if it IS +14), +8 rows, +C cols, +10 a4,
// +1C a1.
template <class E> u32 sysconst_record_b5bbc0(E& e, u32 self, u32 name, u32 a1, u32 rows, u32 cols, u32 a4) {
    const u32 s = self + 0x14;
    e.w32(s, 0);
    e.w32(s + 4, 0);
    e.w32(self, 0xFFFF);
    e.w32(self + 4, rows * cols);
    if (s != name) {
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, s, {e.r32(name), 1});
        if (e.r32(name) != 0) call_v(e, kMemcpy, 0, {e.r32(s + 4), e.r32(name + 4), e.r32(s)});
    }
    e.w32(self + 0xC, cols);
    e.w32(self + 8, rows);
    e.w32(self + 0x10, a4);
    e.w32(self + 0x1C, a1);
    return self;
}

// 00880080 byte_grid_propagate_falloff: stdcall(rows u8**, i32 W, i32 H, bool mode) ret 0x10 (ECX unused).
// Repeated passes over the dirty box (grown by 1/2 cells, clamped): each cell takes max over k (step 1, or 1/2
// alternating when !mode) of 0x412070 SampleNeighbor (ECX rows, EDX W, stack H, x, y, k, 0; ret 0x14); when that
// max exceeds cell + 1 the cell becomes max - 1 and the box grows. Until a pass changes nothing.
template <class E> void bytegrid_falloff_880080(E& e, u32 rows, u32 Wb, u32 Hb, u32 mode) {
    const i32 W = (i32)Wb, H = (i32)Hb;
    i32 minx = 0, maxx = W, miny = 0, maxy = H, stepin = 2;
    for (;;) {
        const i32 xs = (minx - 1 < 0) ? 0 : minx - 1;
        bool clean = true;
        const i32 xe = (maxx + 2 < W) ? maxx + 2 : W;
        const i32 ys = (miny - 1 < 0) ? 0 : miny - 1;
        const i32 ye = (maxy + 2 < H) ? maxy + 2 : H;
        minx = xe;
        maxx = 0;
        miny = ye;
        maxy = 0;
        const i32 step = (mode & 0xFF) ? 1 : 3 - stepin;
        stepin = step;
        if (xs >= xe) return;
        for (i32 x = xs; x < xe; ++x) {
            const u32 rowp = rows + 4u * (u32)x;
            for (i32 y = ys; y < ye; ++y) {
                int8_t bl = 0;
                for (i32 k = 0; k < 8; k += step) {
                    const u32 r = e.call(::game::exe::fn::save::ByteGrid_SampleNeighbor, rows, std::initializer_list<u32>{Hb, (u32)x, (u32)y, (u32)k, 0}.begin(),
                                         5, RET_EAX, Wb).eax;
                    const int8_t al = (int8_t)(r & 0xFF);
                    if (!(bl > al)) bl = al;
                }
                const u32 p = e.r32(rowp) + (u32)y;
                const i32 cur = (int8_t)e.r8(p);
                if ((i32)bl > cur + 1) {
                    bl = (int8_t)(bl - 1);
                    e.w8(p, (u8)bl);
                    clean = false;
                    if (x < minx) minx = x;
                    if (x > maxx) maxx = x;
                    if (y < miny) miny = y;
                    if (y > maxy) maxy = y;
                }
            }
        }
        if (clean) return;
    }
}

// 00B1E990 BSP_InstanceGroups_UploadAndQueue: thiscall(renderer) ret 0. For every group g of the vector +38/+3C and
// pass j = 0, 1 with an instance count g[3+j]: model m = g[7+j] gets the lighting owner (vt+50); pass 1 sorts its
// entries (0xB1DCE0, compare 0xB51AB0); the vertex stream (GetGeometry(0) -> GetVertexStream(1)) is locked (vt+10
// (count, 0, 0)) and every instance (g[9+3j] vector) written by the generator (g[0]+0C, vt+8 (instance, offset)),
// offset += declaration size (+CC); unlock (vt+14); section 0 of geometry 0 gets the instance count; render entry
// g[5+j] initialised (0xB51A20: 0.0, section, geometry, model, (+28)+8, 1.0 | 0.5 for pass 1, 0.0, 0x555) and queued
// in batch (+10) for pass 1, else batch (+0C + 4 * effect batch index).
template <class E> void instgroups_upload_b1e990(E& e, u32 self) {
    u32 it = e.r32(self + 0x38);
    if (it == e.r32(self + 0x38) + 4 * e.r32(self + 0x3C)) return;
    do {
        const u32 g = e.r32(it);
        for (u32 j = 0; j < 2; ++j) {
            if (e.r32(g + 4 * j + 0xC) == 0) continue;
            const u32 m0 = e.r32(g + 4 * j + 0x1C);
            const u32 slot = e.r32(m0) + 0x50;
            // push 0 before 0xB72110 (ret 0, no args) is the 2nd argument of vt+50
            const u32 lo = call_i(e, ::game::exe::fn::render::BSP_Scene_GetLightingOwner, e.r32(self + 4), {});
            call_v(e, e.r32(slot), e.r32(g + 4 * j + 0x1C), {lo, 0});
            const u32 kv = g + 4 * (3 * j + 9);
            if (j) {
                const u32 b = e.r32(kv);
                const u32 end = b + 4 * e.r32(kv + 4);
                // 0xB1DCE0 is (ecx=first, EDX=last, [esp+4]=count, [esp+8]=cmp): exe sets edx = end at 0xB1E9FB.
                // Fix 11/12 (user crash 13:21:55 at B1C8CE): EDX was not passed, so the sort ran on a garbage range.
                { const u32 A2[] = {(u32)((i32)(end - b) >> 2), ::game::exe::fn::render::byDistance};
                  e.call(::game::exe::fn::render::sort, b, A2, 2, RET_VOID, end); }
            }
            u32 geo = call_i(e, ::game::exe::fn::effects::geometry, e.r32(g + 4 * j + 0x1C), {0});
            u32 vs = call_i(e, ::game::exe::fn::effects::vertexStream, geo, {1});
            u32 off = call_i(e, vfn(e, vs, 0x10), vs, {e.r32(g + 4 * j + 0xC), 0, 0});
            for (u32 p = e.r32(kv); p != e.r32(kv) + 4 * e.r32(kv + 4); p += 4) {
                const u32 gen = e.r32(e.r32(g) + 0xC);
                call_v(e, vfn(e, gen, 8), gen, {e.r32(p), off});
                const u32 decl = call_i(e, ::game::exe::fn::other::BSP_InstanceGenerator_GetInstanceDeclaration, e.r32(e.r32(g) + 0xC), {});
                off += e.r32(decl + 0xCC);
            }
            geo = call_i(e, ::game::exe::fn::effects::geometry, e.r32(g + 4 * j + 0x1C), {0});
            vs = call_i(e, ::game::exe::fn::effects::vertexStream, geo, {1});
            call_v(e, vfn(e, vs, 0x14), vs, {});
            const u32 geo0 = call_i(e, ::game::exe::fn::effects::geometry, e.r32(g + 4 * j + 0x1C), {0});
            const u32 sec = call_i(e, ::game::exe::fn::effects::part, geo0, {0});
            call_v(e, ::game::exe::fn::render::BSP_DrawSection_SetInstanceCount, sec, {e.r32(g + 4 * j + 0xC)});
            const u32 scale = j ? 0x3F000000u : 0x3F800000u;   // movss [0xCE3800] = 0.5f / [0xD7A24C] = 1.0f (.rdata)
            const u32 c28 = e.r32(e.r32(self + 0x28) + 8);
            call_v(e, ::game::exe::fn::render::BSP_RenderEntry_Initialize, e.r32(g + 4 * j + 0x14), {0, sec, geo0, e.r32(g + 4 * j + 0x1C), c28, scale, 0, 0x555});
            if (j) {
                call_v(e, ::game::exe::fn::render::BSP_RenderBatch_AppendEntry, e.r32(self + 0x10), {e.r32(g + 4 * j + 0x14)});
            } else {
                const u32 bi = call_i(e, ::game::exe::fn::effects::Effect_GetBatchIndex, e.r32(e.r32(sec + 0x20) + 0x7C), {});
                call_v(e, ::game::exe::fn::render::BSP_RenderBatch_AppendEntry, e.r32(self + 4 * bi + 0xC), {e.r32(g + 0x14)});
            }
        }
        it += 4;
    } while (it != e.r32(self + 0x38) + 4 * e.r32(self + 0x3C));
}

}  // namespace wgeo
