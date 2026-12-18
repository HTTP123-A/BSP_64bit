// allochook.cpp (B17 allocator, claude2 09/12/2026): [alloc] - the exe's two sized pools in C++ (bsp_ultra.dll, x86).
//
//   string pool: 0xBD1120 allocate (thiscall size, unused; ret 8) / 0xBD1510 release (block, size, unused; ret 0Ch)
//   game pool:   0xBD11F0 allocate (thiscall size; ret 4)          / 0xBD1620 release (block, size; ret 8)
//
// mode=shadow : the exe's code still runs (trampoline). Around it, under the pool's own CRITICAL_SECTION, the C++ core
//               (..\include\alloc_core.h) runs on a private copy of the ring taken at the first call (attach) and the
//               result is compared: returned pointer, head/tail of every class touched, count, high water, bump offset,
//               newest slot; full 2 MB ring compare every report. trace_ops=N records the first N small operations +
//               the attach / final state to alloc_trace_<pool>.balt (replay offline: alloc_replay.exe, also x64).
// mode=replace: the C++ core runs IN PLACE on the exe's pool object (same layout, same lock and depth counter, same
//               _malloc 0xBF9F1A / _free 0xBF9DC8), so it can be switched with the exe code at any time and the pool's
//               ctor/dtor (exe) keep working. Options (both NOT in the exe, default off):
//                 guard=1          : a carve past the arena end takes _malloc instead (exe: silent overflow, GD3 crash)
//                 game_threshold=N : with guard=1, raise the game pool threshold (installed exe: 0x01) up to 129 again
//                                    (Lua blocks back in the pool). Only raising is allowed (blocks malloc'ed before
//                                    are later pushed on the ring, never handed to _free with a pool pointer).
// small_replace=1 (claude2 b17_frame_replace 09/12, own flag, default 0, overrides mode/pools/guard; CHUA THU): the
//               smallest replace. STRING pool only (the game pool is idle with the installed exe's GD3 threshold 0x01),
//               SMALL blocks only (size < the exe's threshold 0x96) run the C++ core in place; big blocks, and every
//               operation after a fallback, go through the exe's own code (trampoline). No guard, no threshold change:
//               same pointers, same reuse order as the exe. Three steps:
//                 verify : the first small_verify (default 20000) small operations run as shadow (exe code on the pool,
//                          C++ on a private copy, every op compared) + a full ring compare at the end;
//                 live   : only if that window had 0 differences, the switch to C++ (under the pool lock, between two
//                          operations); ring invariants of the class are checked before and after every C++ operation;
//                 exe    : any difference in the window or any broken invariant -> exe code for good (one log line).
//               Switching at any operation boundary is safe because both codes work in place on the same pool object
//               under the same CRITICAL_SECTION (the shadow / replace design above).
// Thresholds are read from the exe (cmp immediates 0xBD1127 / 0xBD1517 / 0xBD11F7 / 0xBD1627) at install.
// Registers: thunks keep ECX, EDX, XMM0-7 of the caller (more than the exe, which clobbers ECX/EDX); return EAX like the
// exe; EFLAGS as left by the C++ code (the exe's own code leaves compare results there too; DF stays 0). No x87 instruction anywhere
// (integer only; FPU control word untouched, PC24 / PC53 callers alike). Lock-protected state only, no thread_local
// needed: every small operation runs inside the pool's critical section, big operations only touch Interlocked counters.
#include "bsp_ckpt.h"
#include "ultra.h"
#include "../include/alloc_core.h"
#include "../include/alloc_guard.h"
#include <new>
#include <cstring>
#include <cstdio>
#include <intrin.h>

namespace ultra { namespace allochook {

#ifdef ALLOC_SELFTEST
struct Config { int pools = 3; int replace = 0; int guard = 0; int gameThreshold = 0; int reportS = 30; int traceOps = 0;
                int smallReplace = 0; int smallVerify = 20000; };
#endif

namespace {
using namespace bspalloc;

#include "alloc_sites.inc"

constexpr uintptr_t kShutdownFlag = 0x1090AA4;   // set by both pool destructors (0xBD14D0 / 0xBD15E0)
constexpr uintptr_t kExeMalloc = 0xBF9F1A, kExeFree = 0xBF9DC8;
constexpr uintptr_t kIatEnterCs = 0xCE2218, kIatLeaveCs = 0xCE2210;
using MallocFn = void*(__cdecl*)(uint32_t);
using FreeFn = void(__cdecl*)(void*);
using CsFn = void(WINAPI*)(CRITICAL_SECTION*);
// thiscall == fastcall with a dummy EDX (callee pops the stack arguments)
using StrAllocFn = void*(__fastcall*)(void* pool, void* edx, uint32_t size, uint32_t unused);
using GameAllocFn = void*(__fastcall*)(void* pool, void* edx, uint32_t size);
using StrFreeFn = void(__fastcall*)(void* pool, void* edx, void* block, uint32_t size, uint32_t unused);
using GameFreeFn = void(__fastcall*)(void* pool, void* edx, void* block, uint32_t size);

struct Hook {
    const PoolSpec* sp = nullptr;
    const char* name = "";
    uintptr_t allocAt = 0, freeAt = 0, immAlloc = 0, immFree = 0;
    bool on = false, replace = false, guard = false;
    uint32_t thrAlloc = 0, thrFree = 0;            // effective thresholds (exe immediates, or raised in replace)
    void* trAlloc = nullptr; void* trFree = nullptr;   // trampolines to the exe code (shadow)
    // shadow model (private ring copy, valid while `attached`)
    bool attached = false; uintptr_t pool = 0;
    uint32_t* mSlot = nullptr; uint32_t mHead[256]; uint32_t mTail[256]; int32_t mCount = 0, mHw = 0; uint32_t mBump = 0;
    uint32_t touched[256];
    // statistics (small path: under the pool lock; big path: Interlocked)
    PoolStats st; LONG64 bigAlloc = 0, bigFree = 0;
    uint64_t diffs = 0, checks = 0, fullChecks = 0, fullDiffs = 0, attaches = 0, resyncs = 0, cycles = 0, timed = 0;
    uint32_t sample = 0;   // rdtsc on every 64th small operation only (it costs ~20 cycles)
    uint32_t shownDiffs = 0, guardLogged = 0, fullLogged = 0, opsSinceReport = 0; DWORD lastReport = 0;
    // trace
    uint8_t* tr = nullptr; uint32_t trCap = 0, trOps = 0; bool trDone = false;
    // small_replace (read without the lock by the thunks: a stale value only picks a path that is still correct)
    bool smallOnly = false; volatile long phase = 0; uint64_t verifyOps = 0, verifyTarget = 0, liveOps = 0, exeOps = 0;
    const char* fallbackWhy = "";
};
enum SmallPhase : long { kSrVerify = 0, kSrLive = 1, kSrExe = 2 };
Hook g_h[2];
int g_reportS = 30;
int g_traceOps = 0;

inline uint8_t* P(uintptr_t a) { return reinterpret_cast<uint8_t*>(a); }
inline CRITICAL_SECTION* Cs(uintptr_t pool, const PoolSpec& sp) { return reinterpret_cast<CRITICAL_SECTION*>(pool + sp.csOff); }
inline volatile LONG& Depth(uintptr_t pool, const PoolSpec& sp) { return *reinterpret_cast<volatile LONG*>(pool + sp.csOff + 0x18); }
// The exe goes through its IAT (Enter [0xCE2218], Leave [0xCE2210]); so do we (same function even if someone hooks it).
inline void Lock(uintptr_t pool, const PoolSpec& sp) { At<CsFn>(kIatEnterCs)(Cs(pool, sp)); Depth(pool, sp) = Depth(pool, sp) + 1; }
inline void Unlock(uintptr_t pool, const PoolSpec& sp) { Depth(pool, sp) = Depth(pool, sp) - 1; At<CsFn>(kIatLeaveCs)(Cs(pool, sp)); }
inline Ring<uint32_t> ExeRing(uintptr_t pool, const PoolSpec& sp) { return RingInPlace32(P(pool + sp.ringOff), sp.classes); }
inline uint32_t& ExeBump(uintptr_t pool, const PoolSpec& sp) { return *reinterpret_cast<uint32_t*>(pool + sp.bumpOff); }

// Hooks remain installed through CRT teardown. Let the OS reclaim this arena at exit.
alignas(GuardArena) unsigned char g_debugStorage[sizeof(GuardArena)];
GuardArena* g_debug = nullptr;
CRITICAL_SECTION g_debugCs;
int g_debugMode = 0;
DWORD g_sweepMs = 0, g_lastSweep = 0;
struct GuardLock {
    GuardLock() { At<CsFn>(kIatEnterCs)(&g_debugCs); }
    ~GuardLock() { At<CsFn>(kIatLeaveCs)(&g_debugCs); }
};
void SweepIfDue() {
    if (!g_sweepMs) return;
    DWORD now = GetTickCount();
    if (now - g_lastSweep >= g_sweepMs) {
        g_lastSweep = now;
        g_debug->sweep();
    }
}
void ReportGuard() {
    GuardLock lock;
    Log("ALLOC GUARD mode=%d blocks=%llu guard foreign frees=%llu size_mismatch=%llu double_free=%llu redzone_bad=%llu "
        "interior=%llu use_after_free=%llu exhausted=%llu oversize=%llu",
        g_debugMode, g_debug->blocks, g_debug->foreign, g_debug->mismatch, g_debug->doubles, g_debug->redzoneBad,
        g_debug->interior, g_debug->useAfterFree, g_debug->exhausted, g_debug->oversize);
    Log("BSPCHECK alloc_guard_blocks=%llu alloc_guard_foreign_frees=%llu alloc_guard_size_mismatch=%llu alloc_guard_double_free=%llu alloc_guard_redzone_bad=%llu "
        "alloc_guard_interior=%llu alloc_guard_use_after_free=%llu alloc_guard_exhausted=%llu alloc_guard_oversize=%llu",
        g_debug->blocks, g_debug->foreign, g_debug->mismatch, g_debug->doubles, g_debug->redzoneBad,
        g_debug->interior, g_debug->useAfterFree, g_debug->exhausted, g_debug->oversize);
}

// ------------------------------------------------------------------ trace (shadow, trace_ops > 0)
void TraceState(Hook& h, uint8_t*& w, const uint32_t* head, const uint32_t* tail, const uint32_t* slot) {
    memcpy(w, head, 4 * h.sp->classes); w += 4 * h.sp->classes;
    memcpy(w, tail, 4 * h.sp->classes); w += 4 * h.sp->classes;
    memcpy(w, slot, 4 * kRingSlots); w += 4 * kRingSlots;
}
size_t StateBytes(const Hook& h) { return 8 * size_t(h.sp->classes) + 4 * size_t(kRingSlots); }
void TraceBegin(Hook& h, uintptr_t pool) {
    if (g_traceOps <= 0 || h.trDone) return;
    // called again after a re-attach: the recording restarts from the new state (ops recorded before it could not be
    // replayed against the old start state)
    h.trCap = uint32_t(g_traceOps);
    const size_t bytes = sizeof(TraceHeader) + 2 * StateBytes(h) + size_t(h.trCap) * sizeof(TraceOp) + sizeof(TraceEnd);
    if (!h.tr) h.tr = static_cast<uint8_t*>(VirtualAlloc(nullptr, bytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!h.tr) { Log("alloc: %s trace buffer (%u ops) not allocated", h.name, h.trCap); h.trDone = true; return; }
    TraceHeader th{};
    th.magic = kTraceMagic; th.version = 1; th.kind = h.sp->kind; th.classes = h.sp->classes; th.stride = h.sp->stride;
    th.arenaBytes = h.sp->arenaBytes; th.round4 = h.sp->round4; th.threshold = h.thrAlloc; th.thresholdFree = h.thrFree;
    th.poolVa = uint32_t(pool); th.arenaVa = uint32_t(pool + h.sp->arenaOff); th.bump = h.mBump; th.count = h.mCount;
    th.hw = h.mHw; th.source = 0;
    memcpy(h.tr, &th, sizeof th);
    uint8_t* w = h.tr + sizeof th;
    TraceState(h, w, h.mHead, h.mTail, h.mSlot);
    h.trOps = 0;
}
void TraceFlush(Hook& h, uintptr_t pool) {   // under the lock: END1 + exe state, write the file once
    if (!h.tr || h.trDone) return;
    uint8_t* w = h.tr + sizeof(TraceHeader) + StateBytes(h) + size_t(h.trOps) * sizeof(TraceOp);
    Ring<uint32_t> er = ExeRing(pool, *h.sp);
    TraceEnd e{kTraceEndMagic, h.trOps, ExeBump(pool, *h.sp), *er.count, *er.hw};
    memcpy(w, &e, sizeof e); w += sizeof e;
    TraceState(h, w, er.head, er.tail, er.slot);
    char path[MAX_PATH]; GetModuleFileNameA(nullptr, path, MAX_PATH);
    char* sl = strrchr(path, '\\'); if (sl) sl[1] = 0;
    char file[MAX_PATH + 64]; sprintf_s(file, "%salloc_trace_%s.balt", path, h.name);
    HANDLE f = CreateFileA(file, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    DWORD wr = 0; bool ok = false;
    if (f != INVALID_HANDLE_VALUE) { ok = WriteFile(f, h.tr, DWORD(w - h.tr), &wr, nullptr) && wr == DWORD(w - h.tr); CloseHandle(f); }
    Log("alloc: %s trace %u ops -> %s %s", h.name, h.trOps, file, ok ? "written" : "WRITE FAILED");
    h.trDone = true;
    VirtualFree(h.tr, 0, MEM_RELEASE); h.tr = nullptr;
}
inline void TraceOpAdd(Hook& h, uintptr_t pool, uint8_t type, uint32_t size, uint32_t value) {
    if (!h.tr) return;
    TraceOp op{type, {0, 0, 0}, size, value};
    memcpy(h.tr + sizeof(TraceHeader) + StateBytes(h) + size_t(h.trOps) * sizeof(TraceOp), &op, sizeof op);
    if (++h.trOps >= h.trCap) TraceFlush(h, pool);
}

// ------------------------------------------------------------------ shadow
void Attach(Hook& h, uintptr_t pool) {   // under the lock
    if (!h.mSlot) h.mSlot = static_cast<uint32_t*>(VirtualAlloc(nullptr, 4 * kRingSlots, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!h.mSlot) return;
    Ring<uint32_t> er = ExeRing(pool, *h.sp);
    memcpy(h.mSlot, er.slot, 4 * kRingSlots);
    memcpy(h.mHead, er.head, 4 * h.sp->classes); memcpy(h.mTail, er.tail, 4 * h.sp->classes);
    h.mCount = *er.count; h.mHw = *er.hw; h.mBump = ExeBump(pool, *h.sp);
    if (h.attached && h.pool != pool) Log("alloc: %s pool object moved %08X -> %08X (re-attached)", h.name, unsigned(h.pool), unsigned(pool));
    h.pool = pool; h.attached = true; ++h.attaches;
    Log("alloc: %s shadow attached to pool %08X: arena used %u / %u, ring count %d, high water %d", h.name, unsigned(pool),
        h.mBump, h.sp->arenaBytes, h.mCount, h.mHw);
    TraceBegin(h, pool);
}
inline Ring<uint32_t> ModelRing(Hook& h) { return Ring<uint32_t>{h.mSlot, h.mHead, h.mTail, &h.mCount, &h.mHw, h.sp->classes}; }
// Before each small operation (under the lock): the model must still describe the exe's pool. A pool rebuilt by its
// constructor (same or another address) or any write outside the two hooked functions shows here -> attach again.
// Real port differences are counted AFTER the operation (Diff), so this only re-synchronises.
inline void EnsureAttached(Hook& h, uintptr_t pool, uint32_t size) {
    if (h.attached && h.pool == pool) {
        Ring<uint32_t> er = ExeRing(pool, *h.sp);
        if (*er.count == h.mCount && ExeBump(pool, *h.sp) == h.mBump && er.head[size] == h.mHead[size] && er.tail[size] == h.mTail[size]) return;
        ++h.resyncs;
        if (h.resyncs <= 5) Log("alloc: %s pool state changed outside the hooks (count %d/%d, bump %u/%u) - re-attaching", h.name,
                                h.mCount, *er.count, h.mBump, ExeBump(pool, *h.sp));
    }
    Attach(h, pool);
}

void Diff(Hook& h, const char* what, uint32_t size, uint32_t cpp, uint32_t exe) {
    ++h.diffs;
    if (h.shownDiffs < 20) { ++h.shownDiffs; Log("alloc: %s DIFF %s (size %u): C++ %08X exe %08X", h.name, what, size, cpp, exe); }
}
bool CompareClass(Hook& h, const Ring<uint32_t>& er, uint32_t c, uint32_t size) {
    bool ok = true;
    if (er.head[c] != h.mHead[c]) { Diff(h, "head", size, h.mHead[c], er.head[c]); ok = false; }
    if (er.tail[c] != h.mTail[c]) { Diff(h, "tail", size, h.mTail[c], er.tail[c]); ok = false; }
    const uint32_t t = h.mTail[c];
    if (t < kRingSlots && er.slot[t] != h.mSlot[t]) { Diff(h, "slot[tail]", size, h.mSlot[t], er.slot[t]); ok = false; }
    return ok;
}
void FullCompare(Hook& h, uintptr_t pool) {   // under the lock
    Ring<uint32_t> er = ExeRing(pool, *h.sp);
    ++h.fullChecks;
    uint32_t bad = 0;
    if (memcmp(er.head, h.mHead, 4 * h.sp->classes) || memcmp(er.tail, h.mTail, 4 * h.sp->classes)) ++bad;
    if (*er.count != h.mCount || *er.hw != h.mHw || ExeBump(pool, *h.sp) != h.mBump) ++bad;
    if (memcmp(er.slot, h.mSlot, 4 * kRingSlots)) ++bad;
    if (bad) {
        ++h.fullDiffs;
        if (h.fullDiffs <= 3) Log("alloc: %s FULL COMPARE DIFF (count %d/%d, hw %d/%d, bump %u/%u) - re-attaching", h.name,
                                  h.mCount, *er.count, h.mHw, *er.hw, h.mBump, ExeBump(pool, *h.sp));
        TraceFlush(h, pool);   // a real difference: keep the recording that leads to it
        Attach(h, pool);
    }
}

// COMP line (L 09/12, MOD/native/COMP_LINE.md): counters only, read without the pool locks (a stale total is fine).
// small_replace: calls = C++ ops, fallback = exe ops after a fallback, bad = verify differences, mode off after the fallback.
// shadow / replace: calls = small allocs + frees of the hooked pools, bad = differences + full-compare differences.
void Comp(ultra::CompStats& s) {
    for (const Hook& h : g_h) {
        if (!h.on) continue;
        s.bad += (long long)(h.diffs + h.fullDiffs);
        if (h.smallOnly) { s.calls += (long long)h.liveOps; s.fallback += (long long)h.exeOps; s.mode = h.phase == kSrExe ? "off" : h.phase == kSrLive ? "replace" : "shadow"; }
        else { s.calls += (long long)(h.st.allocSmall + h.st.freeSmall); s.mode = h.replace ? "replace" : "shadow"; }
    }
}

const char* ModeName(const Hook& h) {
    if (!h.smallOnly) return h.replace ? "replace" : "shadow";
    return h.phase == kSrLive ? "small_replace LIVE (C++)" : h.phase == kSrVerify ? "small_replace verify (shadow)" : "small_replace EXE (fallback)";
}
void Report(Hook& h, uintptr_t pool) {   // under the lock
    if (g_debugMode) ReportGuard();
    if (!h.replace && h.attached && !(h.smallOnly && h.phase != kSrVerify)) FullCompare(h, pool);
    if (h.smallOnly)
        Log("ALLOC %s %s: verify %llu/%llu ops, C++ ops %llu, exe ops after fallback %llu%s%s", h.name, ModeName(h),
            (unsigned long long)h.verifyOps, (unsigned long long)h.verifyTarget, (unsigned long long)h.liveOps,
            (unsigned long long)h.exeOps, h.phase == kSrExe ? ", fallback: " : "", h.phase == kSrExe ? h.fallbackWhy : "");
    Ring<uint32_t> er = ExeRing(pool, *h.sp);
    const uint32_t bump = ExeBump(pool, *h.sp);
    Log("ALLOC %s %s: small alloc %llu (arena %llu, guard->malloc %llu), small free %llu (dropped %llu), big %lld/%lld, "
        "cascades %llu (slots %llu, max %llu), arena %u / %u (%u%%), ring %d (hw %d), %llu cyc/op, diffs %llu (checks %llu, "
        "full %llu/%llu, resync %llu)", h.name, ModeName(h), (unsigned long long)h.st.allocSmall,
        (unsigned long long)h.st.allocArena, (unsigned long long)h.st.allocGuard, (unsigned long long)h.st.freeSmall,
        (unsigned long long)h.st.freeDropped, (long long)h.bigAlloc, (long long)h.bigFree, (unsigned long long)h.st.cascades,
        (unsigned long long)h.st.cascadeSlots, (unsigned long long)h.st.cascadeMax, bump, h.sp->arenaBytes,
        unsigned(uint64_t(bump) * 100 / h.sp->arenaBytes), *er.count, *er.hw,
        (unsigned long long)(h.timed ? h.cycles / h.timed : 0), (unsigned long long)h.diffs, (unsigned long long)h.checks,
        (unsigned long long)h.fullDiffs, (unsigned long long)h.fullChecks, (unsigned long long)h.resyncs);
}
inline void MaybeReport(Hook& h, uintptr_t pool) {   // under the lock
    if (++h.opsSinceReport < 4096 || g_reportS <= 0) return;
    h.opsSinceReport = 0;
    const DWORD now = GetTickCount();
    if (now - h.lastReport < DWORD(g_reportS) * 1000u) return;
    h.lastReport = now;
    Report(h, pool);
}

// ------------------------------------------------------------------ small_replace helpers (claude2 b17_frame_replace)
inline void* ExeAllocT(Hook& h, uintptr_t pool, uint32_t size, uint32_t unused) {   // the exe's own code (it locks itself)
    return h.sp->kind == kGamePool ? reinterpret_cast<GameAllocFn>(h.trAlloc)(P(pool), nullptr, size)
                                   : reinterpret_cast<StrAllocFn>(h.trAlloc)(P(pool), nullptr, size, unused);
}
inline void ExeFreeT(Hook& h, uintptr_t pool, void* block, uint32_t size, uint32_t unused) {
    if (h.sp->kind == kGamePool) reinterpret_cast<GameFreeFn>(h.trFree)(P(pool), nullptr, block, size);
    else reinterpret_cast<StrFreeFn>(h.trFree)(P(pool), nullptr, block, size, unused);
}
void SrFallback(Hook& h, const char* why) {   // under the lock
    if (h.phase == kSrExe) return;
    const long was = h.phase;
    h.fallbackWhy = why;
    h.replace = false;
    InterlockedExchange(&h.phase, kSrExe);
    Log("alloc: %s small_replace FALLBACK (%s) during %s after %llu verify / %llu C++ ops - the exe's code runs this pool from now on",
        h.name, why, was == kSrLive ? "live" : "verify", (unsigned long long)h.verifyOps, (unsigned long long)h.liveOps);
}
// after every small shadow operation of the verify window (under the lock)
void SrAfterVerifyOp(Hook& h, uintptr_t pool) {
    if (h.phase != kSrVerify) return;
    if (h.diffs || h.fullDiffs) { SrFallback(h, "difference in the verify window"); return; }
    if (!h.attached) return;
    if (++h.verifyOps < h.verifyTarget) return;
    FullCompare(h, pool);
    if (h.diffs || h.fullDiffs) { SrFallback(h, "full ring compare at the end of the verify window"); return; }
    h.replace = true;
    InterlockedExchange(&h.phase, kSrLive);
    Log("alloc: %s small_replace: verify window passed (%llu small ops, %llu checks, full compare equal, 0 differences) - small blocks "
        "now run in C++", h.name, (unsigned long long)h.verifyOps, (unsigned long long)h.checks);
}
// ring invariants of class c that every exe state satisfies (indices inside the ring, count in range)
inline bool SrInvariant(const Hook& h, const Ring<uint32_t>& er, uint32_t c) {
    return *er.count >= 0 && *er.count < int32_t(kRingSlots) && *er.hw >= *er.count && er.head[c] < kRingSlots && er.tail[c] < kRingSlots &&
           c < h.sp->classes;
}

void* ShadowAlloc(Hook& h, uintptr_t pool, uint32_t size, uint32_t unused) {
    if (size >= h.thrAlloc) {
        InterlockedIncrement64(&h.bigAlloc);
        return h.sp->kind == kGamePool ? reinterpret_cast<GameAllocFn>(h.trAlloc)(P(pool), nullptr, size)
                                       : reinterpret_cast<StrAllocFn>(h.trAlloc)(P(pool), nullptr, size, unused);
    }
    Lock(pool, *h.sp);
    if (h.smallOnly && h.phase != kSrVerify) {   // small_replace: a thread that picked shadow just before the switch
        void* p = ExeAllocT(h, pool, size, unused);   // exe code, in place: correct in every phase (the model is not used any more)
        Unlock(pool, *h.sp);
        return p;
    }
    EnsureAttached(h, pool, size);
    uint32_t want = 0; bool arena = false;
    if (h.attached) { Ring<uint32_t> mr = ModelRing(h); want = SmallAlloc<uint32_t>(mr, *h.sp, size, h.mBump, uint32_t(pool + h.sp->arenaOff), false, arena); }
    const bool tm = (++h.sample & 63) == 0;
    const uint64_t t0 = tm ? __rdtsc() : 0;
    void* p = h.sp->kind == kGamePool ? reinterpret_cast<GameAllocFn>(h.trAlloc)(P(pool), nullptr, size)
                                      : reinterpret_cast<StrAllocFn>(h.trAlloc)(P(pool), nullptr, size, unused);
    if (tm) { h.cycles += __rdtsc() - t0; ++h.timed; }
    ++h.st.allocSmall; if (arena) ++h.st.allocArena;
    if (h.attached) {
        ++h.checks;
        Ring<uint32_t> er = ExeRing(pool, *h.sp);
        if (uint32_t(uintptr_t(p)) != want) Diff(h, arena ? "alloc(arena)" : "alloc(ring)", size, want, uint32_t(uintptr_t(p)));
        if (*er.count != h.mCount) Diff(h, "count", size, uint32_t(h.mCount), uint32_t(*er.count));
        if (ExeBump(pool, *h.sp) != h.mBump) Diff(h, "bump", size, h.mBump, ExeBump(pool, *h.sp));
        CompareClass(h, er, size, size);
        TraceOpAdd(h, pool, kOpAllocSmall, size, uint32_t(uintptr_t(p)));
    }
    if (h.smallOnly) SrAfterVerifyOp(h, pool);
    MaybeReport(h, pool);
    Unlock(pool, *h.sp);
    return p;
}

void ShadowFree(Hook& h, uintptr_t pool, void* block, uint32_t size, uint32_t unused) {
    auto orig = [&] {
        if (h.sp->kind == kGamePool) reinterpret_cast<GameFreeFn>(h.trFree)(P(pool), nullptr, block, size);
        else reinterpret_cast<StrFreeFn>(h.trFree)(P(pool), nullptr, block, size, unused);
    };
    if (size >= h.thrFree) { InterlockedIncrement64(&h.bigFree); orig(); return; }
    if (At<volatile uint32_t>(kShutdownFlag) != 0) { orig(); return; }   // exe drops the block (pool being destroyed)
    Lock(pool, *h.sp);
    if (h.smallOnly && h.phase != kSrVerify) { orig(); Unlock(pool, *h.sp); return; }   // small_replace straggler: exe code
    EnsureAttached(h, pool, size);
    uint32_t n = 0;
    if (h.attached) { Ring<uint32_t> mr = ModelRing(h); n = RingPush<uint32_t>(mr, uint32_t(uintptr_t(block)), size, h.touched); }
    const bool tm = (++h.sample & 63) == 0;
    const uint64_t t0 = tm ? __rdtsc() : 0;
    orig();
    if (tm) { h.cycles += __rdtsc() - t0; ++h.timed; }
    ++h.st.freeSmall;
    if (n) { ++h.st.cascades; h.st.cascadeSlots += n; if (n > h.st.cascadeMax) h.st.cascadeMax = n; }
    if (h.attached) {
        ++h.checks;
        Ring<uint32_t> er = ExeRing(pool, *h.sp);
        if (*er.count != h.mCount) Diff(h, "count", size, uint32_t(h.mCount), uint32_t(*er.count));
        if (*er.hw != h.mHw) Diff(h, "hw", size, uint32_t(h.mHw), uint32_t(*er.hw));
        CompareClass(h, er, size, size);
        for (uint32_t i = 0; i < n; ++i) CompareClass(h, er, h.touched[i], size);
        TraceOpAdd(h, pool, kOpFreeSmall, size, uint32_t(uintptr_t(block)));
    }
    if (h.smallOnly) SrAfterVerifyOp(h, pool);
    MaybeReport(h, pool);
    Unlock(pool, *h.sp);
}

// ------------------------------------------------------------------ replace (in place on the exe's pool object)
void* ReplaceAlloc(Hook& h, uintptr_t pool, uint32_t size) {
    if (size >= h.thrAlloc) { InterlockedIncrement64(&h.bigAlloc); return reinterpret_cast<MallocFn>(kExeMalloc)(size); }
    Lock(pool, *h.sp);
    const bool tm = (++h.sample & 63) == 0;
    const uint64_t t0 = tm ? __rdtsc() : 0;
    Ring<uint32_t> er = ExeRing(pool, *h.sp);
    bool arena = false;
    uint32_t p = SmallAlloc<uint32_t>(er, *h.sp, size, ExeBump(pool, *h.sp), uint32_t(pool + h.sp->arenaOff), h.guard, arena);
    if (!p && arena) {   // guard: the arena is full -> CRT heap (a later release pushes it on the ring like any block)
        p = uint32_t(uintptr_t(reinterpret_cast<MallocFn>(kExeMalloc)(size ? size : 1)));
        ++h.st.allocGuard;
        if (!h.guardLogged) { h.guardLogged = 1; Log("alloc: %s arena full (%u / %u bytes) - guard: small blocks now come from _malloc",
                                                      h.name, ExeBump(pool, *h.sp), h.sp->arenaBytes); }
    }
    if (tm) { h.cycles += __rdtsc() - t0; ++h.timed; }
    ++h.st.allocSmall; if (arena) ++h.st.allocArena;
    MaybeReport(h, pool);
    Unlock(pool, *h.sp);
    return reinterpret_cast<void*>(uintptr_t(p));
}
void ReplaceFree(Hook& h, uintptr_t pool, void* block, uint32_t size) {
    if (size >= h.thrFree) { InterlockedIncrement64(&h.bigFree); reinterpret_cast<FreeFn>(kExeFree)(block); return; }
    if (At<volatile uint32_t>(kShutdownFlag) != 0) return;   // exe: block dropped while the pool is destroyed
    Lock(pool, *h.sp);
    const bool tm = (++h.sample & 63) == 0;
    const uint64_t t0 = tm ? __rdtsc() : 0;
    Ring<uint32_t> er = ExeRing(pool, *h.sp);
    // guard also covers the ring itself (review 09/12): without the arena limit more than 0x80000 blocks can be free at
    // once, and a push into a full ring hands the same block out twice. A block from _malloc goes back to _free, an
    // arena block is dropped (leaked). The exe has no such check; without guard the push stays as in the exe.
    if (h.guard && *er.count >= int32_t(kRingSlots - 1)) {
        const uint32_t b = uint32_t(uintptr_t(block)), arena = uint32_t(pool + h.sp->arenaOff);
        if (b < arena || b >= arena + h.sp->arenaBytes) reinterpret_cast<FreeFn>(kExeFree)(block);
        if (!h.fullLogged) { h.fullLogged = 1; Log("alloc: %s free ring full (%d blocks) - guard: further small releases are freed / dropped", h.name, *er.count); }
        ++h.st.freeDropped;
        MaybeReport(h, pool);
        Unlock(pool, *h.sp);
        return;
    }
    const uint32_t n = RingPush<uint32_t>(er, uint32_t(uintptr_t(block)), size);
    if (tm) { h.cycles += __rdtsc() - t0; ++h.timed; }
    ++h.st.freeSmall;
    if (n) { ++h.st.cascades; h.st.cascadeSlots += n; if (n > h.st.cascadeMax) h.st.cascadeMax = n; }
    MaybeReport(h, pool);
    Unlock(pool, *h.sp);
}

// ------------------------------------------------------------------ small_replace (claude2 b17_frame_replace)
// big blocks and the fallback: the exe's code. verify: shadow (+ SrAfterVerifyOp). live: alloc_core.h in place, no guard,
// invariants of the class checked before (fallback before touching anything) and after.
void* SrAlloc(Hook& h, uintptr_t pool, uint32_t size, uint32_t unused) {
    if (size >= h.thrAlloc) { InterlockedIncrement64(&h.bigAlloc); return ExeAllocT(h, pool, size, unused); }
    const long ph = h.phase;
    if (ph == kSrExe) { InterlockedIncrement64(reinterpret_cast<LONG64*>(&h.exeOps)); return ExeAllocT(h, pool, size, unused); }
    if (ph == kSrVerify) return ShadowAlloc(h, pool, size, unused);
    Lock(pool, *h.sp);
    Ring<uint32_t> er = ExeRing(pool, *h.sp);
    if (h.phase != kSrLive || !SrInvariant(h, er, size)) {
        if (h.phase == kSrLive) SrFallback(h, "ring invariant broken before a C++ allocate");
        void* p = ExeAllocT(h, pool, size, unused);
        Unlock(pool, *h.sp);
        return p;
    }
    const bool tm = (++h.sample & 63) == 0;
    const uint64_t t0 = tm ? __rdtsc() : 0;
    bool arena = false;
    const uint32_t p = SmallAlloc<uint32_t>(er, *h.sp, size, ExeBump(pool, *h.sp), uint32_t(pool + h.sp->arenaOff), false, arena);
    if (tm) { h.cycles += __rdtsc() - t0; ++h.timed; }
    ++h.st.allocSmall; if (arena) ++h.st.allocArena;
    ++h.liveOps;
    if (!SrInvariant(h, er, size)) SrFallback(h, "ring invariant broken after a C++ allocate");
    MaybeReport(h, pool);
    Unlock(pool, *h.sp);
    return reinterpret_cast<void*>(uintptr_t(p));
}
void SrFree(Hook& h, uintptr_t pool, void* block, uint32_t size, uint32_t unused) {
    if (size >= h.thrFree) { InterlockedIncrement64(&h.bigFree); ExeFreeT(h, pool, block, size, unused); return; }
    const long ph = h.phase;
    if (ph == kSrExe) { InterlockedIncrement64(reinterpret_cast<LONG64*>(&h.exeOps)); ExeFreeT(h, pool, block, size, unused); return; }
    if (ph == kSrVerify) { ShadowFree(h, pool, block, size, unused); return; }
    if (At<volatile uint32_t>(kShutdownFlag) != 0) return;   // exe: block dropped while the pool is destroyed
    Lock(pool, *h.sp);
    Ring<uint32_t> er = ExeRing(pool, *h.sp);
    if (h.phase != kSrLive || !SrInvariant(h, er, size)) {
        if (h.phase == kSrLive) SrFallback(h, "ring invariant broken before a C++ release");
        ExeFreeT(h, pool, block, size, unused);
        Unlock(pool, *h.sp);
        return;
    }
    const bool tm = (++h.sample & 63) == 0;
    const uint64_t t0 = tm ? __rdtsc() : 0;
    const uint32_t n = RingPush<uint32_t>(er, uint32_t(uintptr_t(block)), size, h.touched);
    if (tm) { h.cycles += __rdtsc() - t0; ++h.timed; }
    ++h.st.freeSmall;
    ++h.liveOps;
    if (n) { ++h.st.cascades; h.st.cascadeSlots += n; if (n > h.st.cascadeMax) h.st.cascadeMax = n; }
    bool ok = SrInvariant(h, er, size);
    for (uint32_t i = 0; i < n && ok; ++i) ok = SrInvariant(h, er, h.touched[i]);
    if (!ok) SrFallback(h, "ring invariant broken after a C++ release");
    MaybeReport(h, pool);
    Unlock(pool, *h.sp);
}

// ------------------------------------------------------------------ entry points called by the thunks (fastcall)
uint32_t __fastcall ImplStrAlloc(uint32_t pool, uint32_t size, uint32_t unused, uint32_t) {
    Hook& h = g_h[kStringPool];
    const uint32_t r = h.smallOnly ? uint32_t(uintptr_t(SrAlloc(h, pool, size, unused)))
        : uint32_t(uintptr_t(h.replace ? ReplaceAlloc(h, pool, size) : ShadowAlloc(h, pool, size, unused)));
    BSP_CKPT(kStrAlloc, r, size);
    return r;
}
uint32_t __fastcall ImplGameAlloc(uint32_t pool, uint32_t size, uint32_t, uint32_t) {
    Hook& h = g_h[kGamePool];
    const uint32_t r = uint32_t(uintptr_t(h.replace ? ReplaceAlloc(h, pool, size) : ShadowAlloc(h, pool, size, 0)));
    BSP_CKPT(kGameAlloc, r, size);
    return r;
}
uint32_t __fastcall ImplStrFree(uint32_t pool, uint32_t block, uint32_t size, uint32_t unused) {
    Hook& h = g_h[kStringPool];
    BSP_CKPT(kStrFree, block, size);
    if (h.smallOnly) { SrFree(h, pool, reinterpret_cast<void*>(uintptr_t(block)), size, unused); return 0; }
    if (h.replace) ReplaceFree(h, pool, reinterpret_cast<void*>(uintptr_t(block)), size);
    else ShadowFree(h, pool, reinterpret_cast<void*>(uintptr_t(block)), size, unused);
    return 0;
}
uint32_t __fastcall ImplGameFree(uint32_t pool, uint32_t block, uint32_t size, uint32_t) {
    Hook& h = g_h[kGamePool];
    BSP_CKPT(kGameFree, block, size);
    if (h.replace) ReplaceFree(h, pool, reinterpret_cast<void*>(uintptr_t(block)), size);
    else ShadowFree(h, pool, reinterpret_cast<void*>(uintptr_t(block)), size, 0);
    return 0;
}

// Thunks: keep ECX, EDX, XMM0-7; impl(ecx = pool, edx = arg1, [stack] arg2, arg3); ret like the exe.
// After push ecx/push edx/sub esp,128: the caller's arg1 is at [esp+140], arg2 [esp+144], arg3 [esp+148].
#define ALLOC_THUNK_PRE                                                                                              \
    __asm push ecx __asm push edx __asm sub esp, 128                                                    \
    __asm movdqu [esp], xmm0 __asm movdqu [esp + 16], xmm1 __asm movdqu [esp + 32], xmm2 __asm movdqu [esp + 48], xmm3 \
    __asm movdqu [esp + 64], xmm4 __asm movdqu [esp + 80], xmm5 __asm movdqu [esp + 96], xmm6 __asm movdqu [esp + 112], xmm7
#define ALLOC_THUNK_POST(n)                                                                                          \
    __asm movdqu xmm0, [esp] __asm movdqu xmm1, [esp + 16] __asm movdqu xmm2, [esp + 32] __asm movdqu xmm3, [esp + 48] \
    __asm movdqu xmm4, [esp + 64] __asm movdqu xmm5, [esp + 80] __asm movdqu xmm6, [esp + 96] __asm movdqu xmm7, [esp + 112] \
    __asm add esp, 128 __asm pop edx __asm pop ecx __asm ret n

__declspec(naked) void ThunkStrAlloc() {   // (size, unused) ret 8
    ALLOC_THUNK_PRE
    __asm push 0
    __asm push dword ptr [esp + 148]   // arg2 (unused): +4 for the push above
    __asm mov edx, dword ptr [esp + 148]   // arg1 (size): +8
    __asm call ImplStrAlloc
    ALLOC_THUNK_POST(8)
}
__declspec(naked) void ThunkGameAlloc() {   // (size) ret 4
    ALLOC_THUNK_PRE
    __asm push 0
    __asm push 0
    __asm mov edx, dword ptr [esp + 148]   // arg1 (size): +8
    __asm call ImplGameAlloc
    ALLOC_THUNK_POST(4)
}
__declspec(naked) void ThunkStrFree() {   // (block, size, unused) ret 0Ch
    ALLOC_THUNK_PRE
    __asm push dword ptr [esp + 148]   // arg3 (unused)
    __asm push dword ptr [esp + 148]   // arg2 (size): +4
    __asm mov edx, dword ptr [esp + 148]   // arg1 (block): +8
    __asm call ImplStrFree
    ALLOC_THUNK_POST(0Ch)
}
__declspec(naked) void ThunkGameFree() {   // (block, size) ret 8
    ALLOC_THUNK_PRE
    __asm push 0
    __asm push dword ptr [esp + 148]   // arg2 (size): +4
    __asm mov edx, dword ptr [esp + 148]   // arg1 (block): +8
    __asm call ImplGameFree
    ALLOC_THUNK_POST(8)
}

// Diagnostic thunks forward the game's _ReturnAddress() from the saved entry stack.
template<int Kind>
uint32_t __fastcall DebugAlloc(uint32_t pool, uint32_t size, uint32_t unused, void* site) {
    Hook& h = g_h[Kind];
    if (size < h.thrAlloc) {
        Lock(pool, *h.sp);
        void* ptr = nullptr;
        if (h.smallOnly && h.phase == kSrLive && !SrInvariant(h, ExeRing(pool, *h.sp), size))
            SrFallback(h, "ring invariant broken before guarded allocate");
        if (h.replace) {
            GuardLock lock;
            SweepIfDue();
            ptr = g_debug->alloc(size, site);
        }
        if (ptr) {
            ++h.st.allocSmall;
            if (h.smallOnly) ++h.liveOps;
            MaybeReport(h, pool);
        }
        if (ptr) {
            Unlock(pool, *h.sp);
            if constexpr (Kind == kStringPool) { BSP_CKPT(kStrAlloc, uint32_t(uintptr_t(ptr)), size); }
            else { BSP_CKPT(kGameAlloc, uint32_t(uintptr_t(ptr)), size); }
            return uint32_t(uintptr_t(ptr));
        }
        // Keep verification and its possible transition to LIVE in the same lock interval.
        uint32_t result;
        if constexpr (Kind == kStringPool) result = ImplStrAlloc(pool, size, unused, 0);
        else result = ImplGameAlloc(pool, size, 0, 0);
        Unlock(pool, *h.sp);
        return result;
    }
    if constexpr (Kind == kStringPool) return ImplStrAlloc(pool, size, unused, 0);
    else return ImplGameAlloc(pool, size, 0, 0);
}
template<int Kind>
uint32_t __fastcall DebugFree(uint32_t pool, uint32_t block, uint32_t size, uint32_t unused, void* site) {
    {
        GuardLock lock;
        SweepIfDue();
        if (g_debug->release(P(block), size, site)) {
            if constexpr (Kind == kStringPool) { BSP_CKPT(kStrFree, block, size); }
            else { BSP_CKPT(kGameFree, block, size); }
            return 0;
        }
    }
    if constexpr (Kind == kStringPool) return ImplStrFree(pool, block, size, unused);
    else return ImplGameFree(pool, block, size, 0);
}
uint32_t __fastcall DStrAlloc(uint32_t p, uint32_t a, uint32_t b, void* site) {
    return DebugAlloc<kStringPool>(p, a, b, site);
}
__declspec(naked) void GuardStrAlloc() {
    ALLOC_THUNK_PRE
    __asm push dword ptr [esp + 136]
    __asm push dword ptr [esp + 148]
    __asm mov edx, dword ptr [esp + 148]
    __asm call DStrAlloc
    ALLOC_THUNK_POST(8)
}
uint32_t __fastcall DStrFree(uint32_t p, uint32_t a, uint32_t b, uint32_t u, void* site) {
    return DebugFree<kStringPool>(p, a, b, u, site);
}
__declspec(naked) void GuardStrFree() {
    ALLOC_THUNK_PRE
    __asm push dword ptr [esp + 136]
    __asm push dword ptr [esp + 152]
    __asm push dword ptr [esp + 152]
    __asm mov edx, dword ptr [esp + 152]
    __asm call DStrFree
    ALLOC_THUNK_POST(12)
}
uint32_t __fastcall DGameAlloc(uint32_t p, uint32_t a, uint32_t b, void* site) {
    return DebugAlloc<kGamePool>(p, a, b, site);
}
__declspec(naked) void GuardGameAlloc() {
    ALLOC_THUNK_PRE
    __asm push dword ptr [esp + 136]
    __asm push 0
    __asm mov edx, dword ptr [esp + 148]
    __asm call DGameAlloc
    ALLOC_THUNK_POST(4)
}
uint32_t __fastcall DGameFree(uint32_t p, uint32_t a, uint32_t b, uint32_t u, void* site) {
    return DebugFree<kGamePool>(p, a, b, u, site);
}
__declspec(naked) void GuardGameFree() {
    ALLOC_THUNK_PRE
    __asm push dword ptr [esp + 136]
    __asm push 0
    __asm push dword ptr [esp + 152]
    __asm mov edx, dword ptr [esp + 152]
    __asm call DGameFree
    ALLOC_THUNK_POST(8)
}

bool CheckSite(const AllocSite& s) {
    const uint8_t* p = P(s.at);
    for (uint32_t i = 0; i < s.len; ++i)
        if (s.bytes[i] < 0x100 && p[i] != s.bytes[i]) { Log("alloc: %s bytes at %08X differ from the vanilla exe - pool not hooked", s.name, s.at + i); return false; }
    return true;
}
uint8_t* Trampoline(uintptr_t at) {   // 5 prologue bytes (push ebx; mov ebx,[esp+N]: no relative operand) + jmp at+5
    auto* t = static_cast<uint8_t*>(VirtualAlloc(nullptr, 16, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!t) return nullptr;
    memcpy(t, P(at), 5);
    t[5] = 0xE9; const int32_t rel = int32_t(at + 5 - (uintptr_t(t) + 10)); memcpy(t + 6, &rel, 4);
    FlushInstructionCache(GetCurrentProcess(), t, 16);
    return t;
}

void ResetHook(Hook& h) {
    h.on = h.replace = h.guard = h.attached = h.trDone = false; h.pool = 0; h.mSlot = nullptr; h.tr = nullptr;
    h.trAlloc = h.trFree = nullptr; h.st = PoolStats{}; h.bigAlloc = h.bigFree = 0;
    h.diffs = h.checks = h.fullChecks = h.fullDiffs = h.attaches = h.resyncs = h.cycles = h.timed = 0;
    h.shownDiffs = h.guardLogged = h.fullLogged = h.opsSinceReport = h.sample = 0; h.lastReport = 0; h.trCap = h.trOps = 0;
    h.smallOnly = false; h.phase = kSrVerify; h.verifyOps = h.verifyTarget = h.liveOps = h.exeOps = 0; h.fallbackWhy = "";
}
// smallVerify >= 0: small_replace (replace must be false: shadow hooks + trampolines; 0 = no verify window, live at once)
bool InstallPool(Hook& h, uint32_t kind, bool replace, bool guard, int gameThreshold, int smallVerify = -1) {
    ResetHook(h);
    h.sp = &Spec(kind); h.name = kind == kGamePool ? "game" : "string";
    h.allocAt = kind == kGamePool ? 0xBD11F0 : 0xBD1120; h.freeAt = kind == kGamePool ? 0xBD1620 : 0xBD1510;
    h.immAlloc = kind == kGamePool ? 0xBD11F7 : 0xBD1127; h.immFree = kind == kGamePool ? 0xBD1627 : 0xBD1517;
    const char* names[2][5] = {{"StringAlloc", "StringRelease", "StringPush", "StringRingCtor", "StringCtor"},
                               {"GameAlloc", "GameRelease", "GamePush", "GameRingCtor", "GameCtor"}};
    for (const char* n : names[kind])
        for (const AllocSite& s : kAllocSites)
            if (!strcmp(s.name, n) && !CheckSite(s)) return false;
    h.thrAlloc = At<uint32_t>(h.immAlloc); h.thrFree = At<uint32_t>(h.immFree);
    if (h.thrAlloc > h.sp->classes || h.thrFree > h.sp->classes) {
        Log("alloc: %s thresholds %#x/%#x exceed %u classes - pool not hooked", h.name, h.thrAlloc, h.thrFree, h.sp->classes);
        return false;
    }
    if (h.thrAlloc != h.thrFree) Log("alloc: %s note: allocate threshold %#x != release threshold %#x (kept as the exe has them)", h.name, h.thrAlloc, h.thrFree);
    h.replace = replace; h.guard = replace && guard;
    if (replace && kind == kGamePool && gameThreshold > 0) {
        const uint32_t want = uint32_t(gameThreshold) > h.sp->classes ? h.sp->classes : uint32_t(gameThreshold);
        if (!h.guard) Log("alloc: game_threshold=%d ignored: needs guard=1 (the arena would overflow again)", gameThreshold);
        else if (want <= h.thrAlloc || h.thrAlloc != h.thrFree) Log("alloc: game_threshold=%d ignored (exe %#x/%#x; raise only)", gameThreshold, h.thrAlloc, h.thrFree);
        else { Log("alloc: game pool threshold raised %#x -> %#x (guard on)", h.thrAlloc, want); h.thrAlloc = h.thrFree = want; }
    }
    if (!replace) {
        h.trAlloc = Trampoline(h.allocAt); h.trFree = Trampoline(h.freeAt);
        if (!h.trAlloc || !h.trFree) { Log("alloc: %s trampoline allocation failed", h.name); return false; }
    }
    static const uint8_t kAllocPro[5] = {0x53, 0x8B, 0x5C, 0x24, 0x08}, kFreePro[5] = {0x53, 0x8B, 0x5C, 0x24, 0x0C};
    if (smallVerify >= 0 && !replace) {
        h.smallOnly = true;
        h.verifyTarget = uint64_t(smallVerify);
        h.phase = smallVerify == 0 ? kSrLive : kSrVerify;
        h.replace = smallVerify == 0;
    }
    h.on = true;   // before the jumps go in: the thunks may run on another thread right away
    const void* ta = kind == kGamePool ? reinterpret_cast<const void*>(&ThunkGameAlloc) : reinterpret_cast<const void*>(&ThunkStrAlloc);
    const void* tf = kind == kGamePool ? reinterpret_cast<const void*>(&ThunkGameFree) : reinterpret_cast<const void*>(&ThunkStrFree);
    if (g_debugMode) {
        ta = kind == kGamePool ? reinterpret_cast<const void*>(&GuardGameAlloc) : reinterpret_cast<const void*>(&GuardStrAlloc);
        tf = kind == kGamePool ? reinterpret_cast<const void*>(&GuardGameFree) : reinterpret_cast<const void*>(&GuardStrFree);
    }
    // release first: in replace mode a block from either code path is a valid pool block for the other
    if (!HookJmp(kind == kGamePool ? "alloc game release 0xBD1620" : "alloc string release 0xBD1510", h.freeAt, kFreePro, 5, tf)) { h.on = false; return false; }
    if (!HookJmp(kind == kGamePool ? "alloc game allocate 0xBD11F0" : "alloc string allocate 0xBD1120", h.allocAt, kAllocPro, 5, ta)) {
        Log("alloc: %s allocate not hooked; release stays hooked (same semantics)", h.name);
    }
    return true;
}
}  // namespace

#ifdef ALLOC_SELFTEST
// test access (alloc_stress.cpp)
bool InstallWith(const Config& c) {
    g_reportS = c.reportS; g_traceOps = c.traceOps;
    if (c.smallReplace) { g_traceOps = 0; return InstallPool(g_h[kStringPool], kStringPool, false, false, 0, c.smallVerify < 0 ? 0 : c.smallVerify); }
    bool ok = true;
    if (c.pools & 1) ok &= InstallPool(g_h[kStringPool], kStringPool, c.replace != 0, c.guard != 0, 0);
    if (c.pools & 2) ok &= InstallPool(g_h[kGamePool], kGamePool, c.replace != 0, c.guard != 0, c.gameThreshold);
    return ok;
}
uint64_t Diffs(int k) { return g_h[k].diffs + g_h[k].fullDiffs; }
uint64_t Checks(int k) { return g_h[k].checks; }
uint64_t GuardHits(int k) { return g_h[k].st.allocGuard; }
uint64_t Cascades(int k) { return g_h[k].st.cascades; }
void ForceReport(int k) { Hook& h = g_h[k]; if (h.on && h.attached) { Lock(h.pool, *h.sp); Report(h, h.pool); Unlock(h.pool, *h.sp); } }
void FlushTrace(int k) { Hook& h = g_h[k]; if (h.on && h.attached) { Lock(h.pool, *h.sp); TraceFlush(h, h.pool); Unlock(h.pool, *h.sp); } }
uint32_t Threshold(int k) { return g_h[k].thrAlloc; }
long SrPhase(int k) { return g_h[k].phase; }
uint64_t SrLiveOps(int k) { return g_h[k].liveOps; }
uint64_t SrVerifyOps(int k) { return g_h[k].verifyOps; }
uint64_t SrExeOps(int k) { return g_h[k].exeOps; }
bool SrOn(int k) { return g_h[k].on && g_h[k].smallOnly; }
void Uninstall() {   // put the 5 prologue bytes back (test only; the game never uninstalls)
    static const uint8_t kAllocPro[5] = {0x53, 0x8B, 0x5C, 0x24, 0x08}, kFreePro[5] = {0x53, 0x8B, 0x5C, 0x24, 0x0C};
    for (Hook& h : g_h) {
        if (!h.on) continue;
        DWORD old;
        for (int i = 0; i < 2; ++i) {
            uint8_t* p = P(i ? h.freeAt : h.allocAt);
            VirtualProtect(p, 5, PAGE_EXECUTE_READWRITE, &old); memcpy(p, i ? kFreePro : kAllocPro, 5);
            VirtualProtect(p, 5, old, &old); FlushInstructionCache(GetCurrentProcess(), p, 5);
        }
        if (h.mSlot) VirtualFree(h.mSlot, 0, MEM_RELEASE);
        if (h.tr) VirtualFree(h.tr, 0, MEM_RELEASE);
        h.mSlot = nullptr; h.tr = nullptr; h.on = false;
    }
}
#endif

void Install() {
    const int requested = IniInt("alloc", "guard", 0);
    if (requested == 1 || requested == 2) {
        char alignment[32];
        IniString("alloc", "guard_align", "right", alignment, sizeof alignment);
        alignment[strcspn(alignment, " \t;")] = 0;
        int mb = IniInt("alloc", "guard_mb", 1024);
        int delay = IniInt("alloc", "guard_quarantine", 4096);
        int sweep = IniInt("alloc", "guard_sweep_ms", 1000);
        InitializeCriticalSection(&g_debugCs);
        g_debug = new (g_debugStorage) GuardArena;
        g_debug->init(requested, !_stricmp(alignment, "left"), delay < 0 ? 0 : delay, mb < 0 ? 0 : mb, &Log);
        g_debugMode = requested;
        g_sweepMs = requested == 2 && sweep > 0 ? DWORD(sweep) : 0;
        g_lastSweep = GetTickCount();
    }
    g_reportS = IniInt("alloc", "report_s", 30);
    if (IniInt("alloc", "small_replace", 0)) {   // claude2 b17_frame_replace: the smallest replace, own flag (overrides mode/pools/guard)
        int verify = IniInt("alloc", "small_verify", 20000);
        if (verify < 0) verify = 0;
        g_traceOps = 0;
        const bool ok = InstallPool(g_h[kStringPool], kStringPool, false, false, 0, verify);
        Log("alloc: B17 small_replace %s: string pool small blocks (< %#x) -> C++ after a verify window of %d small ops (0 = none); "
            "big blocks and any fallback -> exe code; game pool untouched; mode/pools/game_threshold/trace_ops ignored. CHUA THU",
            ok ? "installed" : "NOT installed (exe code kept)", g_h[kStringPool].thrAlloc, verify);
        if (ok) CompRegister("alloc", "replace", &Comp);
        return;
    }
    char mode[32];
    IniString("alloc", "mode", "shadow", mode, sizeof mode);
    mode[strcspn(mode, " \t;")] = 0;   // GetPrivateProfileString keeps "replace   ; comment" as one value
    const bool replace = !_stricmp(mode, "replace");
    if (!replace && _stricmp(mode, "shadow")) Log("alloc: unknown mode \"%s\" - running shadow", mode);
    const int pools = IniInt("alloc", "pools", 1);
    const int guard = requested;
    const int gameThr = IniInt("alloc", "game_threshold", 0);
    g_reportS = IniInt("alloc", "report_s", 30);
    g_traceOps = replace ? 0 : IniInt("alloc", "trace_ops", 0);
    if (g_traceOps > 4000000) g_traceOps = 4000000;
    int n = 0;
    if ((pools & 1) && InstallPool(g_h[kStringPool], kStringPool, replace, guard != 0, 0)) ++n;
    if ((pools & 2) && InstallPool(g_h[kGamePool], kGamePool, replace, guard != 0, gameThr)) ++n;
    Log("alloc: B17 %s, %d pool(s) hooked (pools=%d: 1 string, 2 game), guard %d, thresholds string %#x/%#x game %#x/%#x, "
        "trace_ops %d", replace ? "REPLACE" : "shadow", n, pools, replace ? guard : 0, g_h[0].thrAlloc, g_h[0].thrFree,
        g_h[1].thrAlloc, g_h[1].thrFree, g_traceOps);
    if (n) CompRegister("alloc", replace ? "replace" : "shadow", &Comp);
}

}}  // namespace ultra::allochook
