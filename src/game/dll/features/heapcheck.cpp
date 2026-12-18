#include "bsp_ckpt.h"
#include "ultra.h"
#include "safe_probe.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <intrin.h>
#include <windows.h>
#include <psapi.h>   // K32EnumProcessModules (io_audit)

namespace ultra::heapcheck {
void IoSweep();           // [heapcheck] io_audit: re-check remembered overlapped reads (defined below)
int IoPatchAll();          // [heapcheck] io_audit: every module's ReadFile imports (defined below)
volatile LONG g_ioOn;
int g_validate = 1;   // [heapcheck] validate (default 1)
namespace dl { void Report(); }
long DrawListDropped();   // [exefix] drawlist_bound (defined below)   // [heapcheck] drawlist (defined below)
void RawTrace(const char* a, const char* b, const char* c);   // raw trace line (defined below), used by the write trap
namespace {
constexpr unsigned Buckets = 4096, Pool = 0xE1768C;
SRWLOCK gate = SRWLOCK_INIT;
volatile LONG enabled;
DWORD g_nulledAtTick;   // when the lockit singleton pointer went to 0 (shutdown, normally)
// L 11/12: per-phase minimum gap (phase_gap_ms, default 250): VFSHOOK fires on every lib read and mmodload on every reply;
// a full scan + two HeapValidate each time would stretch loading and change the timing being hunted.
DWORD g_gapMs = 250;
struct PhaseTick { const char* phase; DWORD tick; };
PhaseTick g_last[8];
DWORD interval;
unsigned reportLimit, reports;
unsigned long long checks, bad, buckets, nodes;
unsigned chunks[4096], chunkCount;
uint64_t baseline[Buckets], current[Buckets];
bool snapped;
char cleanPhase[96] = "<none>";
DWORD cleanTick;
struct Fault { int bucket = -1; unsigned node = 0; const char* why = nullptr; };

bool LoadChunks() {
    auto* lock = reinterpret_cast<CRITICAL_SECTION*>(Pool + 0xc);
    if (!TryEnterCriticalSection(lock)) return false;
    __try {
        chunkCount = At<unsigned>(Pool + 0x2c);
        if (chunkCount > _countof(chunks) || chunkCount > At<unsigned>(Pool + 0x30)) return false;
        memcpy(chunks, At<void*>(Pool + 0x28), chunkCount * sizeof(unsigned));
        return true;
    } __finally { LeaveCriticalSection(lock); }
}

bool InPool(unsigned p) {
    for (unsigned i = 0; i < chunkCount; ++i) {
        unsigned offset = p - chunks[i];
        if (chunks[i] && offset < 0x7000 && offset % 28 == 0) return true;
    }
    return false;
}

bool PrivateRW(unsigned p) {
    MEMORY_BASIC_INFORMATION m{};
    return VirtualQuery(reinterpret_cast<void*>(p), &m, sizeof m) && m.State == MEM_COMMIT &&
        m.Type == MEM_PRIVATE && m.Protect == PAGE_READWRITE &&
        uint64_t(p) + 28 <= uintptr_t(m.BaseAddress) + uint64_t(m.RegionSize);
}

void Mix(uint64_t& h, unsigned v) { h = (h ^ v) * 1099511628211ULL; }

const char* Walk(Fault& f, unsigned table, bool strict, bool& populated) {
    uint64_t& hash = current[f.bucket];
    hash = 14695981039346656037ULL;
    unsigned head = At<unsigned>(table + 0x14 + 4 * f.bucket);
    unsigned prev = 0, anchor = head, span = 1, distance = 0;
    for (unsigned p = head, count = 0; p; ++count) {
        f.node = p;
        populated = true;
        if (count && p == anchor) return "cycle";
        if (distance == span) { anchor = p; span *= 2; distance = 0; }
        ++distance;
        if (count == 4096) return "chain cap";
        ++nodes;
        if (p & 3) return "unaligned node";
        if (strict ? !InPool(p) : !PrivateRW(p)) return strict ? "outside pool slot" : "outside private RW";
        const unsigned* w = reinterpret_cast<const unsigned*>(p);
        unsigned length = w[0], key = w[1], next = w[5];
        if (length >= 256) return "length";
        if ((next | w[4]) & 3) return "unaligned link";
        if (w[4] != prev) return "back-link";
        Mix(hash, p);
        for (unsigned j = 0; j < 7; ++j) Mix(hash, w[j]);
        const volatile unsigned char* bytes = reinterpret_cast<const volatile unsigned char*>(key);
        for (unsigned j = 0; j < (length ? length : 1); ++j) Mix(hash, bytes[j]);
        prev = p;
        p = next;
    }
    f.node = head;
    return snapped && baseline[f.bucket] != hash ? "bucket hash changed" : nullptr;
}

void Remember(Fault& first, Fault f) { if (!first.why) first = f; }

void Scan(Fault& first, bool& populated) {
    unsigned table = At<unsigned>(0xF8BC4C);
    if (!table) {
        // 11/12 (bis_asset seed 11: "BAD" 3 s after quit): the singleton pointer goes to 0 when the lockit table is destroyed at
        // shutdown; corruption would not null exactly this global. Not a fault: stop checking (nothing left to check).
        if (snapped && InterlockedExchange(&enabled, 0)) {
            Log("HEAPCHECK lockit table destroyed (game shutting down): heap checks stop");
            g_nulledAtTick = GetTickCount();   // DX11: if the game keeps running long after this, it was not shutdown (Timer logs it)
        }
        return;
    }
    if (At<unsigned>(table) != 0xCFF140) { Remember(first, {-1, table, "singleton vtable"}); return; }
    bool strict = false;
    __try { strict = LoadChunks(); } __except(EXCEPTION_EXECUTE_HANDLER) {}
    static bool warned;
    if (!strict && !warned) { warned = true; Log("HEAPCHECK pool list unavailable: using committed private RW regions"); }
    for (unsigned i = 0; i < Buckets; ++i) {
        Fault f{int(i)};
        ++buckets;
        __try { f.why = Walk(f, table, strict, populated); }
        __except(EXCEPTION_EXECUTE_HANDLER) { f.why = "unreadable bucket/node/key"; }
        if (f.why) Remember(first, f);
    }
}

const char* WtCoverage(uintptr_t a);   // write trap: is this address on a protected page (defined with the trap)
void Evidence(const Fault& f, const char* phase) {
    char hex[193]{};
    for (unsigned i = 0; i < 64; ++i) {
        __try { sprintf_s(hex + 3*i, 4, "%02X ", At<unsigned char>(f.node - 16 + i)); }
        __except(EXCEPTION_EXECUTE_HANDLER) { memcpy(hex + 3*i, "?? ", 3); }
    }
    Log("HEAPCHECK BAD phase=%s bucket=%d node=%08X reason=%s (write trap: node page %s)", phase, f.bucket, f.node, f.why, WtCoverage(f.node));
    Log("HEAPCHECK bytes node-16: %s", hex);
    Log("HEAPCHECK last clean phase=%s at tick %lu", cleanPhase, cleanTick);
}

// ---- [heapcheck] write_trap=1 (11/12, user: "breakpoint test to screen memory bugs"; A9ECB8 hunt) -------------------
// After the first clean scan, the pages lying wholly inside lockit's node chunks (0xE1768C pool, 0x7000 bytes each) are
// made read-only. The first write into one faults: a VEH records the writing instruction (EIP, target, thread, EBP
// chain), makes the page writable for ONE instruction (trap flag), and re-protects it on the single step. The game goes
// on. Lockit's own legitimate writes show up too; they are told apart by EIP. Lines go to heapcheck_trace.txt raw
// (no Log lock inside the handler) and a per-EIP summary goes to the log every 20 s.
constexpr unsigned kWtMaxPages = 256, kWtMaxEips = 64;
uintptr_t g_wtPage[kWtMaxPages]; volatile unsigned g_wtPages; DWORD g_wtPageSize = 4096;
volatile LONG g_wtHits, g_wtLines, g_wtOverflow;
volatile LONG g_ioLines, g_ioHits, g_ioNoAccess;   // [heapcheck] io_audit (below)
struct WtEip { volatile LONG eip; volatile LONG count; uintptr_t firstAddr; DWORD firstTid; };
WtEip g_wtEip[kWtMaxEips];
thread_local uintptr_t t_wtPending, t_wtPending2;   // DX11: a write can span two protected pages
int g_wtOn, g_wtMaxLines = 200;
char* WtHex(char* p, uintptr_t v) { for (int s = 28; s >= 0; s -= 4) *p++ = "0123456789ABCDEF"[(v >> s) & 15]; return p; }
bool WtProtected(uintptr_t a) {
    const uintptr_t pg = a & ~uintptr_t(g_wtPageSize - 1);
    for (unsigned i = 0; i < g_wtPages; ++i) if (g_wtPage[i] == pg) return true;
    return false;
}
const char* WtCoverage(uintptr_t a) {
    if (!g_wtOn) return "trap off";
    if (WtProtected(a)) return "PROTECTED";
    return g_wtPages >= kWtMaxPages ? "NOT protected (page cap reached)" : "NOT protected (chunk edge page or chunk not armed)";
}
LONG CALLBACK WtHandler(EXCEPTION_POINTERS* e) {
    const DWORD code = e->ExceptionRecord->ExceptionCode;
    if (code == EXCEPTION_SINGLE_STEP && t_wtPending) {
        DWORD old; VirtualProtect(reinterpret_cast<void*>(t_wtPending), g_wtPageSize, PAGE_READONLY, &old);
        if (t_wtPending2) VirtualProtect(reinterpret_cast<void*>(t_wtPending2), g_wtPageSize, PAGE_READONLY, &old);
        t_wtPending = t_wtPending2 = 0;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (code != EXCEPTION_ACCESS_VIOLATION || e->ExceptionRecord->NumberParameters < 2 || e->ExceptionRecord->ExceptionInformation[0] != 1)
        return EXCEPTION_CONTINUE_SEARCH;
    const uintptr_t addr = e->ExceptionRecord->ExceptionInformation[1];
    if (!WtProtected(addr)) return EXCEPTION_CONTINUE_SEARCH;
    InterlockedIncrement(&g_wtHits);
    const uintptr_t eip = e->ContextRecord->Eip;
    bool fresh = false; unsigned slot = kWtMaxEips;
    for (unsigned i = 0; i < kWtMaxEips; ++i) {
        const LONG cur = g_wtEip[i].eip;
        if (cur == LONG(eip)) { slot = i; break; }
        if (cur == 0 && InterlockedCompareExchange(&g_wtEip[i].eip, LONG(eip), 0) == 0) {
            slot = i; fresh = true; g_wtEip[i].firstAddr = addr; g_wtEip[i].firstTid = GetCurrentThreadId(); break;
        }
        if (g_wtEip[i].eip == LONG(eip)) { slot = i; break; }
    }
    if (slot < kWtMaxEips) InterlockedIncrement(&g_wtEip[slot].count); else InterlockedIncrement(&g_wtOverflow);
    // a raw line for every new EIP and for the first g_wtMaxLines hits: EIP, target, thread, EBP chain (6 frames)
    if (fresh || InterlockedIncrement(&g_wtLines) <= g_wtMaxLines) {
        char buf[200], *q = buf;
        for (const char* s = "WTRAP eip "; *s; ) *q++ = *s++; q = WtHex(q, eip);
        for (const char* s = " write "; *s; ) *q++ = *s++; q = WtHex(q, addr);
        for (const char* s = " tid "; *s; ) *q++ = *s++; q = WtHex(q, GetCurrentThreadId());
        for (const char* s = " ebp-chain"; *s; ) *q++ = *s++;
        uintptr_t bp = e->ContextRecord->Ebp;
        for (int f = 0; f < 6 && bp; ++f) {
            uintptr_t next = 0, ret = 0;
            __try { next = *reinterpret_cast<uintptr_t*>(bp); ret = *reinterpret_cast<uintptr_t*>(bp + 4); }
            __except(EXCEPTION_EXECUTE_HANDLER) { break; }
            *q++ = ' '; q = WtHex(q, ret);
            if (next <= bp) break;
            bp = next;
        }
        *q = 0;
        RawTrace(buf, fresh ? " NEW" : "", nullptr);
    }
    const uintptr_t pg = addr & ~uintptr_t(g_wtPageSize - 1);
    DWORD old; VirtualProtect(reinterpret_cast<void*>(pg), g_wtPageSize, PAGE_READWRITE, &old);
    if (t_wtPending && t_wtPending != pg) t_wtPending2 = pg; else t_wtPending = pg;   // second page of the same instruction
    e->ContextRecord->EFlags |= 0x100;   // trap flag: re-protect after this one instruction
    return EXCEPTION_CONTINUE_EXECUTION;
}
unsigned g_wtChunk[4096], g_wtChunks;   // chunks already protected
void WtArm() {   // under gate, after EVERY clean populated scan (DX11: chunks allocated later must be armed too); chunks[] from LoadChunks
    if (!g_wtOn || !chunkCount) return;
    static bool vehOn;
    if (!vehOn) { vehOn = true; SYSTEM_INFO si; GetSystemInfo(&si); g_wtPageSize = si.dwPageSize; AddVectoredExceptionHandler(1, &WtHandler); }
    unsigned bytes = 0, added = 0;
    for (unsigned i = 0; i < chunkCount && g_wtPages < kWtMaxPages; ++i) {
        if (!chunks[i]) continue;
        bool known = false;
        for (unsigned j = 0; j < g_wtChunks; ++j) if (g_wtChunk[j] == chunks[i]) { known = true; break; }
        if (known || g_wtChunks >= 4096) continue;
        g_wtChunk[g_wtChunks++] = chunks[i]; ++added;
        const unsigned before = g_wtPages;
        const uintptr_t lo = (uintptr_t(chunks[i]) + g_wtPageSize - 1) & ~uintptr_t(g_wtPageSize - 1);
        const uintptr_t hi = (uintptr_t(chunks[i]) + 0x7000) & ~uintptr_t(g_wtPageSize - 1);
        for (uintptr_t pg = lo; pg + g_wtPageSize <= hi && g_wtPages < kWtMaxPages; pg += g_wtPageSize) {
            DWORD old;
            // DX11 review 70D88132: publish the page BEFORE protecting it (a game write in between would otherwise be a real AV
            // that the handler does not recognise). A page whose protect fails stays listed: harmless, it never faults.
            g_wtPage[g_wtPages] = pg; MemoryBarrier(); g_wtPages = g_wtPages + 1;
            if (VirtualProtect(reinterpret_cast<void*>(pg), g_wtPageSize, PAGE_READONLY, &old)) bytes += g_wtPageSize;
        }
        Log("HEAPCHECK write trap +%u pages (chunk %08X, protected %08X..%08X = %u of 0x7000 bytes; %u of %u chunks)", g_wtPages - before, chunks[i],
            static_cast<unsigned>(lo), static_cast<unsigned>(hi), static_cast<unsigned>(hi > lo ? hi - lo : 0), g_wtChunks, chunkCount);
    }
    if (g_ioOn) { const int n = IoPatchAll(); if (n) Log("HEAPCHECK io_audit: %d more import slots hooked", n); }
    if (added) Log("HEAPCHECK write trap armed: %u pages in total; writers -> WTRAP lines in heapcheck_trace.txt", g_wtPages);
    // 11/12 self-test (wtrap run had 0 hits): rewrite one byte of the first armed page with its own value. It must fault
    // into WtHandler (hits +1, page re-protected after one instruction); the value is unchanged, so the game sees nothing.
    static bool tested;
    if (added && !tested && g_wtPages) {
        tested = true;
        const LONG before = g_wtHits;
        volatile uint8_t* b = reinterpret_cast<volatile uint8_t*>(g_wtPage[0] + 0x10);
        bool av = false;
        __try { InterlockedOr8(reinterpret_cast<volatile char*>(b), 0); } __except(EXCEPTION_EXECUTE_HANDLER) { av = true; }   // DX11: atomic RMW, no lost update
        MEMORY_BASIC_INFORMATION mbi{};
        VirtualQuery(reinterpret_cast<void*>(g_wtPage[0]), &mbi, sizeof mbi);
        const bool ok = !av && g_wtHits >= before + 1 && mbi.Protect == PAGE_READONLY;   // >=: a real writer may hit at the same time
        Log("HEAPCHECK write trap self-test %s (hits %ld -> %ld, unhandled AV %d, page %08X protect %08lX after)", ok ? "OK" : "FAILED",
            before, g_wtHits, int(av), static_cast<unsigned>(g_wtPage[0]), mbi.Protect);
        if (ok) InterlockedDecrement(&g_wtHits);   // keep the counter for real writers only
    }
}
void WtReport() {   // Timer thread, every 20 s
    if (!g_wtOn || !g_wtPages) return;
    Log("BSPCHECK heapcheck_wtrap_hits=%ld heapcheck_wtrap_pages=%u heapcheck_wtrap_eip_overflow=%ld heapcheck_io_hits=%ld heapcheck_io_noaccess=%ld",
        g_wtHits, g_wtPages, g_wtOverflow, g_ioHits, g_ioNoAccess);
    for (unsigned i = 0; i < kWtMaxEips; ++i)
        if (g_wtEip[i].eip) Log("HEAPCHECK wtrap eip %08lX: %ld writes (first %08X tid %lu)", static_cast<unsigned long>(g_wtEip[i].eip), g_wtEip[i].count,
                                static_cast<unsigned>(g_wtEip[i].firstAddr), g_wtEip[i].firstTid);
}
} // namespace

// raw trace (DX11): one line written with CreateFile/WriteFile before and after each HeapValidate, no CRT, no Log lock
char g_tracePath[MAX_PATH];
DWORD g_lastValidateMs;
DWORD g_validateMsMax;   // BSPCHECK heapcheck_validate_ms_max (DX11: back off past 20 ms)
// 11/12 light mode for out\game (user: keep a heap safety net on, cheap): [heapcheck] validate_every_ms (default 0 = every
// timer check, the old behaviour). HeapValidate holds the heap lock up to ~16 ms, so the light config runs it rarely while
// the lockit table scan (~6k nodes, well under 1 ms) keeps the every_ms rhythm.
DWORD g_validateEveryMs, g_lastValidateTick;
void RawTrace(const char* a, const char* b, const char* c) {
    char buf[160]; int n = 0;
    for (const char* s : {a, b, c}) for (; s && *s && n < 150; ++s) buf[n++] = *s;
    buf[n++] = 13; buf[n++] = 10;   // CR LF
    HANDLE h = CreateFileA(g_tracePath, FILE_APPEND_DATA, FILE_SHARE_READ, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h != INVALID_HANDLE_VALUE) { DWORD w; WriteFile(h, buf, DWORD(n), &w, nullptr); CloseHandle(h); }
}
bool ValidateTimed(HANDLE heap, const char* which, const char* phase) {
    RawTrace("validate begin heap=", which, phase ? " phase=timer" : "");
    const ULONGLONG t0 = GetTickCount64();
    const BOOL ok = HeapValidate(heap, 0, nullptr);
    g_lastValidateMs = DWORD(GetTickCount64() - t0);
    if (g_lastValidateMs > g_validateMsMax) g_validateMsMax = g_lastValidateMs;
    RawTrace("validate end heap=", which, ok ? " ok" : " BAD");
    return ok != FALSE;
}
void Check(const char* phase) {
    BSP_CKPT(kHeapPhase, reinterpret_cast<uintptr_t>(phase), 0);   // a = phase string address (name in the log)
    if (!InterlockedCompareExchange(&enabled, 0, 0) || !TryAcquireSRWLockExclusive(&gate)) return;
    {   // throttle per phase (pointer identity: callers pass string literals); "mission load done" is never throttled
        const DWORD now = GetTickCount(); PhaseTick* slot = nullptr;
        for (PhaseTick& t : g_last) if (t.phase == phase || !t.phase) { slot = &t; break; }
        if (slot && slot->phase == phase && now - slot->tick < g_gapMs && strcmp(phase, "mission load done") != 0) { ReleaseSRWLockExclusive(&gate); return; }
        if (slot) { slot->phase = phase; slot->tick = now; }
    }
    Fault first;
    bool populated = false;
    ++checks;
    ++t_safeProbe;
    __try {
        Scan(first, populated);
        IoSweep();
        // DX11 11/12: HeapValidate only on the timer thread (it holds the heap lock for the whole walk: at a phase point the
        // caller may hold its own lock -> deadlock), timed with back-off, and announced by a raw line first (a heap already
        // corrupt can fail-fast C0000374, which SEH cannot catch: the line shows the process died while validating).
        if (g_validate && strcmp(phase, "timer") == 0 && (!g_validateEveryMs || !g_lastValidateTick || GetTickCount() - g_lastValidateTick >= g_validateEveryMs)) {
            g_lastValidateTick = GetTickCount();
            HANDLE process = GetProcessHeap(), crt = At<HANDLE>(0x109E1BC);
            if (!ValidateTimed(process, "process", phase)) Remember(first, {-1, 0, "process HeapValidate"});
            if (crt != process && (!crt || !ValidateTimed(crt, "exe CRT", phase))) Remember(first, {-1, 0, "exe CRT HeapValidate"});
        }
    } __except(EXCEPTION_EXECUTE_HANDLER) { Remember(first, {-1, 0, "table or heap exception"}); }
    bool dump = false;
    if (first.why) {
        ++bad;
        BSP_CKPT(kHeapBad, first.bucket, 0);
        ckpt::Dump("heap-bad");
        if (reports < reportLimit) { ++reports; Evidence(first, phase); dump = true; }
    } else if (populated) {
        if (!snapped) { memcpy(baseline, current, sizeof baseline); snapped = true; }
        WtArm();
        snprintf(cleanPhase, sizeof cleanPhase, "%s", phase);
        BSP_CKPT(kHeapClean, 0, 0);
        cleanTick = GetTickCount();
    }
    --t_safeProbe;
    if (dump) r4null::WriteFullDump("heapcheck");
    ReleaseSRWLockExclusive(&gate);
}

static DWORD WINAPI Timer(void*) {
    ULONGLONG next = GetTickCount64() + interval, report = GetTickCount64() + 20000;
    for (;;) {
        auto now = GetTickCount64();
        auto due = next < report ? next : report;
        if (due > now) { Sleep(DWORD(due - now)); continue; }
        if (now >= next) {
            Check("timer");
            if (g_lastValidateMs > 20 && interval < 60000) { interval *= 2; Log("heapcheck: HeapValidate took %lu ms, timer interval now %lu ms", g_lastValidateMs, interval); }
            next = GetTickCount64() + interval;
        }
        if (g_nulledAtTick && GetTickCount() - g_nulledAtTick > 30000) {   // DX11: a shutdown never takes 30 s
            g_nulledAtTick = 0;
            Log("HEAPCHECK BAD singleton nulled while running: the lockit table pointer went to 0 and the game still runs 30 s later");
        }
        if (now >= report) {
            AcquireSRWLockExclusive(&gate);
            Log("BSPCHECK heapcheck_checks=%llu heapcheck_bad=%llu heapcheck_buckets=%llu heapcheck_nodes=%llu heapcheck_validate_ms_max=%lu", checks,bad,buckets,nodes,g_validateMsMax);
            WtReport();
            dl::Report();
            Log("BSPCHECK exefix_drawlist_dropped=%ld", DrawListDropped());   // DX11: must stay 0 at cap 40000; > 0 = dense frames lose draws
            ReleaseSRWLockExclusive(&gate);
            report = GetTickCount64() + 20000;
        }
    }
}

// ---- [heapcheck] io_audit=1 (11/12, DX11's idea; default 0, test copies only) ---------------------------------------
// A kernel-mode write (ReadFile / overlapped I/O completing into a buffer) never raises an exception, so the write trap
// cannot see it; into a READONLY page it fails with ERROR_NOACCESS (998) instead. Import hooks on ReadFile / ReadFileEx /
// GetOverlappedResult in the exe, binkw32, fmodex and fmod_event log one line when the destination overlaps a lockit
// chunk (armed or not) or the call fails with 998: buffer, length, file name, module, exe callers.
using ReadFileFn = BOOL(WINAPI*)(HANDLE, LPVOID, DWORD, LPDWORD, LPOVERLAPPED);
using ReadFileExFn = BOOL(WINAPI*)(HANDLE, LPVOID, DWORD, LPOVERLAPPED, LPOVERLAPPED_COMPLETION_ROUTINE);
using GetOvlFn = BOOL(WINAPI*)(HANDLE, LPOVERLAPPED, LPDWORD, BOOL);
ReadFileFn g_realRead; ReadFileExFn g_realReadEx; GetOvlFn g_realGetOvl;
bool IoOverlapsLockit(uintptr_t a, size_t n) {
    for (unsigned i = 0; i < chunkCount; ++i)
        if (chunks[i] && a < uintptr_t(chunks[i]) + 0x7000 && uintptr_t(chunks[i]) < a + n) return true;
    return false;
}
void IoLog(const char* what, HANDLE h, const void* buf, size_t n, DWORD err, void* ret) {
    InterlockedIncrement(&g_ioHits);
    if (InterlockedIncrement(&g_ioLines) > 60) return;
    char path[300] = "?";
    if (h && h != INVALID_HANDLE_VALUE) { const DWORD m = GetFinalPathNameByHandleA(h, path, sizeof path - 1, 0); if (!m || m >= sizeof path) strcpy_s(path, "?"); }
    HMODULE mod = nullptr; char mname[64] = "?";
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, static_cast<LPCSTR>(ret), &mod) && mod) {
        char full[MAX_PATH]; GetModuleFileNameA(mod, full, MAX_PATH); const char* s = strrchr(full, '\\'); strcpy_s(mname, s ? s + 1 : full);
    }
    Log("HEAPCHECK IO %s buf %08X len %u err %lu file %s caller %08X (%s) lockit-chunk %d trap-page %s", what, static_cast<unsigned>(uintptr_t(buf)),
        static_cast<unsigned>(n), err, path, static_cast<unsigned>(uintptr_t(ret)), mname, int(IoOverlapsLockit(uintptr_t(buf), n)),
        WtProtected(uintptr_t(buf)) || (n && WtProtected(uintptr_t(buf) + n - 1)) ? "yes" : "no");
}
// DX11 (11/12): an overlapped read can complete AFTER its buffer was freed and reused by lockit; the submit-time check misses
// that. 64 recent overlapped reads are remembered (round robin); GetOverlappedResult and every heapcheck scan re-check them.
struct IoPending { volatile LONG used; const void* o; uintptr_t buf; DWORD len; HANDLE h; void* ret; };
IoPending g_ioPend[64]; volatile LONG g_ioPendNext;
void IoRemember(LPOVERLAPPED o, const void* b, DWORD n, HANDLE h, void* ret) {
    IoPending& s = g_ioPend[(InterlockedIncrement(&g_ioPendNext) - 1) & 63];
    InterlockedExchange(&s.used, 0); s.o = o; s.buf = uintptr_t(b); s.len = n; s.h = h; s.ret = ret; InterlockedExchange(&s.used, 1);
}
void IoRecheck(const void* o, const char* when) {   // o == nullptr: every slot (scan); else only that OVERLAPPED
    for (IoPending& s : g_ioPend) {
        if (!s.used || (o && s.o != o)) continue;
        if (IoOverlapsLockit(s.buf, s.len) && InterlockedExchange(&s.used, 0)) IoLog(when, s.h, reinterpret_cast<const void*>(s.buf), s.len, 0, s.ret);
        else if (o) InterlockedExchange(&s.used, 0);
    }
}
void IoSweep() {
    if (!g_ioOn) return;
    IoRecheck(nullptr, "overlapped buffer NOW overlaps lockit (scan)");
    static LONG n; if ((++n % 10) == 0) { const int k = IoPatchAll(); if (k) Log("HEAPCHECK io_audit: %d more import slots hooked (late module)", k); }   // DX11: modules loaded later, also with write_trap=0
}

BOOL WINAPI IoReadFile(HANDLE h, LPVOID b, DWORD n, LPDWORD got, LPOVERLAPPED o) {
    void* ret = _ReturnAddress();
    const bool hit = IoOverlapsLockit(uintptr_t(b), n);
    const BOOL ok = g_realRead(h, b, n, got, o);
    const DWORD err = ok ? 0 : GetLastError();
    if (err == ERROR_NOACCESS) InterlockedIncrement(&g_ioNoAccess);
    if (hit || err == ERROR_NOACCESS) IoLog(o ? "ReadFile(overlapped)" : "ReadFile", h, b, n, err, ret);
    if (o && (ok || err == ERROR_IO_PENDING)) IoRemember(o, b, n, h, ret);
    if (!ok) SetLastError(err);
    return ok;
}
BOOL WINAPI IoReadFileEx(HANDLE h, LPVOID b, DWORD n, LPOVERLAPPED o, LPOVERLAPPED_COMPLETION_ROUTINE cr) {
    void* ret = _ReturnAddress();
    const bool hit = IoOverlapsLockit(uintptr_t(b), n);
    const BOOL ok = g_realReadEx(h, b, n, o, cr);
    const DWORD err = ok ? 0 : GetLastError();
    if (err == ERROR_NOACCESS) InterlockedIncrement(&g_ioNoAccess);
    if (hit || err == ERROR_NOACCESS) IoLog("ReadFileEx", h, b, n, err, ret);
    if (ok) IoRemember(o, b, n, h, ret);
    if (!ok) SetLastError(err);
    return ok;
}
BOOL WINAPI IoGetOvl(HANDLE h, LPOVERLAPPED o, LPDWORD got, BOOL wait) {
    void* ret = _ReturnAddress();
    const BOOL ok = g_realGetOvl(h, o, got, wait);
    IoRecheck(o, "overlapped read COMPLETED into lockit");
    const DWORD err = ok ? 0 : GetLastError();
    if (err == ERROR_NOACCESS || (o && o->Internal == 0xC0000005u)) { InterlockedIncrement(&g_ioNoAccess); IoLog("GetOverlappedResult", h, nullptr, 0, err ? err : 998, ret); }
    if (!ok) SetLastError(err);
    return ok;
}
// 11/12 (coordinator: every trap-armed run is clean, so suspect a kernel writer; FMOD matched 0 of 3 named imports because it
// reads through its CRT): patch EVERY loaded module's import slot that holds kernel32's OR KernelBase's ReadFile /
// ReadFileEx / GetOverlappedResult, whatever DLL name the descriptor uses (KERNEL32, api-ms-win-core-file-*). Our own
// module is skipped (the hooks call the real functions). Re-run on every arm: modules loaded later get patched too.
int IoPatchAll() {
    static void* real[6]; static void* hook[6];
    if (!real[0]) {
        HMODULE k = GetModuleHandleA("kernel32.dll"), kb = GetModuleHandleA("kernelbase.dll");
        const char* names[3] = {"ReadFile", "ReadFileEx", "GetOverlappedResult"};
        void* hooks[3] = {reinterpret_cast<void*>(&IoReadFile), reinterpret_cast<void*>(&IoReadFileEx), reinterpret_cast<void*>(&IoGetOvl)};
        for (int i = 0; i < 3; ++i) {
            real[i] = k ? reinterpret_cast<void*>(GetProcAddress(k, names[i])) : nullptr; hook[i] = hooks[i];
            real[i + 3] = kb ? reinterpret_cast<void*>(GetProcAddress(kb, names[i])) : nullptr; hook[i + 3] = hooks[i];
        }
    }
    HMODULE self = nullptr;
    GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCSTR>(&IoPatchAll), &self);
    HMODULE mods[512]; DWORD need = 0;
    if (!K32EnumProcessModules(GetCurrentProcess(), mods, sizeof mods, &need)) return 0;
    int patched = 0;
    for (DWORD m = 0; m < need / sizeof(HMODULE) && m < 512; ++m) {
        if (mods[m] == self) continue;
        auto* base = reinterpret_cast<uint8_t*>(mods[m]);
        __try {
            auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(base + reinterpret_cast<IMAGE_DOS_HEADER*>(base)->e_lfanew);
            const auto& dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
            if (!dir.VirtualAddress) continue;
            for (auto* d = reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(base + dir.VirtualAddress); d->Name; ++d)
                for (auto* th = reinterpret_cast<IMAGE_THUNK_DATA*>(base + d->FirstThunk); th->u1.Function; ++th)
                    for (int i = 0; i < 6; ++i)
                        if (real[i] && reinterpret_cast<void*>(th->u1.Function) == real[i]) {
                            DWORD old;
                            if (VirtualProtect(&th->u1.Function, sizeof(void*), PAGE_READWRITE, &old)) {
                                th->u1.Function = reinterpret_cast<uintptr_t>(hook[i]);
                                VirtualProtect(&th->u1.Function, sizeof(void*), old, &old);
                                ++patched;
                                char nm[MAX_PATH] = "?"; GetModuleFileNameA(mods[m], nm, MAX_PATH);
                                const char* s = strrchr(nm, '\\');
                                Log("HEAPCHECK io_audit: hooked import %d in %s", i % 3, s ? s + 1 : nm);
                            }
                            break;
                        }
        } __except(EXCEPTION_EXECUTE_HANDLER) {}
    }
    return patched;
}

void IoAuditInstall() {
    HMODULE k = GetModuleHandleA("kernel32.dll");
    g_realRead = reinterpret_cast<ReadFileFn>(GetProcAddress(k, "ReadFile"));
    g_realReadEx = reinterpret_cast<ReadFileExFn>(GetProcAddress(k, "ReadFileEx"));
    g_realGetOvl = reinterpret_cast<GetOvlFn>(GetProcAddress(k, "GetOverlappedResult"));
    const char* mods[] = {nullptr, "binkw32.dll", "fmodex.dll", "fmod_event.dll"};
    for (const char* m : mods) {
        HMODULE h = m ? GetModuleHandleA(m) : nullptr;
        if (m && !h) { Log("HEAPCHECK io_audit: %s not loaded", m); continue; }
        int n = 0;
        n += PatchIat("KERNEL32.dll", reinterpret_cast<void*>(g_realRead), reinterpret_cast<void*>(&IoReadFile), h);
        n += PatchIat("KERNEL32.dll", reinterpret_cast<void*>(g_realReadEx), reinterpret_cast<void*>(&IoReadFileEx), h);
        n += PatchIat("KERNEL32.dll", reinterpret_cast<void*>(g_realGetOvl), reinterpret_cast<void*>(&IoGetOvl), h);
        Log("HEAPCHECK io_audit: %s: %d of 3 imports hooked (ReadFile/ReadFileEx/GetOverlappedResult)", m ? m : "exe", n);
    }
}


// ---- [heapcheck] drawlist=1 (L 11/12, A9ECB8 hunt): the PageHeap run caught the exe writing a 40-byte record past the
// end of a heap array: exe 0xB51A20 (record init) <- 0xB730B2, record = [[0x108FE88]+4] + (InterlockedIncrement(
// [0x108FE88]+8) - 1) * 40, no bounds check. The count is reset only at 0xB2DB8F in the end-of-frame / Present function.
// This hook sits on the reset (0xB2DB8A `mov eax,[0x108FE88]`, 5 bytes) and measures, per frame, the count reached vs
// the array's real heap size (HeapSize on the exe CRT heap 0x109E1BC, else the process heap): too many records in one
// frame and a skipped reset look different. Read only: it changes nothing the game sees. Default off.
}  // namespace ultra::heapcheck
namespace ultra::r4null { extern volatile LONG g_dlPresents, g_dlTexFrees, g_dlSweeps; }
namespace ultra::heapcheck {
namespace dl {
LONG g_lastPresents, g_lastTexFrees, g_lastSweeps, g_noPresent, g_multiPresent;
LONG g_ge9990, g_eq9999;   // DX11 12/12: is 9,999 a hidden limit? frames ending at >= 9990 / exactly 9999
volatile LONG g_on, g_resets, g_over90, g_overflow, g_lines;
volatile LONG g_maxCount, g_cap, g_lastArr;
DWORD g_lastResetTick;
extern "C" void __stdcall DlAtReset(DWORD hrEax) {
    __try {
        // per reset: Presents through our device, R6 texture frees and R6 sweeps since the previous reset
        const LONG pr = r4null::g_dlPresents, tf = r4null::g_dlTexFrees, sw = r4null::g_dlSweeps;
        const LONG dPr = pr - g_lastPresents, dTf = tf - g_lastTexFrees, dSw = sw - g_lastSweeps;
        g_lastPresents = pr; g_lastTexFrees = tf; g_lastSweeps = sw;
        if (dPr == 0) ++g_noPresent; else if (dPr > 1) ++g_multiPresent;
        if ((hrEax & 0xFFFF0000u) == 0x88760000u && InterlockedIncrement(&g_lines) <= 60) Log("HEAPCHECK drawlist: end-of-frame saw HRESULT %08lX", hrEax);
        const uint8_t* g = *reinterpret_cast<uint8_t* const*>(0x108FE88);
        if (!g) return;
        const uintptr_t arr = *reinterpret_cast<const uintptr_t*>(g + 4);
        const LONG count = *reinterpret_cast<const volatile LONG*>(g + 8);
        InterlockedIncrement(&g_resets);
        if (arr != static_cast<uintptr_t>(g_lastArr)) {
            SIZE_T sz = HeapSize(*reinterpret_cast<HANDLE*>(0x109E1BC), 0, reinterpret_cast<void*>(arr));
            if (sz == static_cast<SIZE_T>(-1)) sz = HeapSize(GetProcessHeap(), 0, reinterpret_cast<void*>(arr));
            const LONG cap = sz == static_cast<SIZE_T>(-1) ? 0 : static_cast<LONG>(sz / 40);
            if (InterlockedIncrement(&g_lines) <= 20)
                Log("HEAPCHECK drawlist: array %08X (was %08X) heap size %ld bytes = %ld records of 40", static_cast<unsigned>(arr),
                    static_cast<unsigned>(g_lastArr), sz == static_cast<SIZE_T>(-1) ? -1L : static_cast<long>(sz), cap);
            g_lastArr = static_cast<LONG>(arr); g_cap = cap;
        }
        if (count > g_maxCount) g_maxCount = count;
        if (count >= 9990) { ++g_ge9990; if (count == 9999) ++g_eq9999; }
        const DWORD now = GetTickCount(), gap = g_lastResetTick ? now - g_lastResetTick : 0;
        g_lastResetTick = now;
        if (g_cap && count > g_cap) {
            InterlockedIncrement(&g_overflow);
            if (InterlockedIncrement(&g_lines) <= 60)
                Log("HEAPCHECK BAD drawlist OVERFLOW: %ld records written into an array of %ld (%ld bytes past its end), %lu ms since the previous reset; since then: %ld Present, %ld R6 texture frees, %ld R6 sweeps",
                    count, g_cap, (count - g_cap) * 40, gap, dPr, dTf, dSw);
        } else if (g_cap && count * 10 > g_cap * 9) {
            if (InterlockedIncrement(&g_over90) <= 20) Log("HEAPCHECK drawlist near full: %ld of %ld records, %lu ms since the previous reset; since then: %ld Present, %ld R6 texture frees, %ld R6 sweeps", count, g_cap, gap, dPr, dTf, dSw);
        }
        if (gap > 1000 && InterlockedIncrement(&g_lines) <= 60) Log("HEAPCHECK drawlist: no reset for %lu ms (count %ld of %ld; %ld Present, %ld R6 texture frees, %ld R6 sweeps in between)", gap, count, g_cap, dPr, dTf, dSw);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}
__declspec(naked) void DlStub() {
    __asm {
        pushad
        pushfd
        push eax
        call DlAtReset
        popfd
        popad
        mov eax, dword ptr ds:[0x108FE88]
        push 0x00B2DB8F
        ret
    }
}
// DX11 11/12: who pumps the records? Entry of the record init 0xB51A20: once the count passes 5000, every 64th call logs
// the thread, the direct caller ([esp]) and the next exe return addresses found on the stack (20 lines at most).
volatile LONG g_recCalls, g_recLines;
extern "C" void __stdcall DlAtRecord(const uintptr_t* sp) {
    __try {
        const uint8_t* g = *reinterpret_cast<uint8_t* const*>(0x108FE88);
        if (!g) return;
        const LONG count = *reinterpret_cast<const volatile LONG*>(g + 8);
        if (count <= 5000 || (InterlockedIncrement(&g_recCalls) & 63) != 0) return;
        if (InterlockedIncrement(&g_recLines) > 20) return;
        uintptr_t ra[4] = {sp[0], 0, 0, 0}; int n = 1;
        for (int i = 1; i < 128 && n < 4; ++i) {
            const uintptr_t v = sp[i];
            if (v < 0x401000 || v >= 0xCB0000) continue;
            const uint8_t* c = reinterpret_cast<const uint8_t*>(v);
            if (c[-5] == 0xE8 || (c[-6] == 0xFF && (c[-5] & 0x38) == 0x10) || (c[-2] == 0xFF && (c[-1] & 0xF8) == 0xD0) || (c[-3] == 0xFF && (c[-2] & 0x38) == 0x10)) ra[n++] = v;
        }
        Log("HEAPCHECK drawlist pump: count %ld, thread %lu, record caller %08X, then %08X %08X %08X; Presents so far %ld, R6 texture frees %ld",
            count, GetCurrentThreadId(), static_cast<unsigned>(ra[0]), static_cast<unsigned>(ra[1]), static_cast<unsigned>(ra[2]), static_cast<unsigned>(ra[3]),
            r4null::g_dlPresents, r4null::g_dlTexFrees);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}
__declspec(naked) void DlRecStub() {
    __asm {
        pushad
        pushfd
        lea eax, [esp + 36]          // the caller's esp at entry (9 dwords pushed)
        push eax
        call DlAtRecord
        popfd
        popad
        movss xmm0, dword ptr [esp + 4]   // the 6 bytes we replaced
        push 0x00B51A26
        ret
    }
}
void Install() {
    static const uint8_t kRecOrig[6] = {0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04};
    HookJmp("heapcheck drawlist pump", 0xB51A20, kRecOrig, 6, reinterpret_cast<const void*>(&DlRecStub));
    static const uint8_t kOrig[5] = {0xA1, 0x88, 0xFE, 0x08, 0x01};
    if (HookJmp("heapcheck drawlist", 0xB2DB8A, kOrig, 5, reinterpret_cast<const void*>(&DlStub))) InterlockedExchange(&g_on, 1);
}
void Report() {
    if (g_on) Log("BSPCHECK heapcheck_drawlist_resets=%ld heapcheck_drawlist_max=%ld heapcheck_drawlist_cap=%ld heapcheck_drawlist_over90=%ld heapcheck_drawlist_overflow=%ld heapcheck_drawlist_no_present=%ld heapcheck_drawlist_multi_present=%ld heapcheck_drawlist_presents=%ld heapcheck_drawlist_dropped=%ld heapcheck_drawlist_ge9990=%ld heapcheck_drawlist_eq9999=%ld",
                  g_resets, g_maxCount, g_cap, g_over90, g_overflow, g_noPresent, g_multiPresent, r4null::g_dlPresents, DrawListDropped(), g_ge9990, g_eq9999);
}
}  // namespace dl

// ---- [exefix] drawlist_cap (L 12/12): ROOT FIX of the A9ECB8 heap corruption. The exe's per-frame draw-record array
// ([0x108FE88]+4, 40-byte records, appended with InterlockedIncrement and NO bounds check from ~10 render sites, reset
// once per frame at 0xB2DB8F) is allocated once with a hard-coded 10,000 records (0xBED20E `push 0x2710` -> 0xBEC3E0
// new[n*40]). Measured with [heapcheck] drawlist=1 on 12/12: the VANILLA control peaks at 8,861 records in one dense
// battle frame (88.6%), our full set at 7,950, so a denser frame writes past the array into the CRT heap (lockit nodes ->
// A9ECB8 / 6920AC crashes, PageHeap caught the write at 0xB51A3D). Nothing else in the exe assumes 10,000. Default
// 40,000 records (1.6 MB); 0 = keep the exe's 10,000 (A/B only). Before the game's init (UltraInit), bytes checked.
// The bound (coordinator 12/12): every append goes through the exe's InterlockedIncrement import (0xCE221C). Our
// wrapper only acts when the target is the draw-record counter AND the new count passes the cap: it undoes the increment
// and returns cap+1, so the exe writes that record into one spare slot allocated after the cap (never drawn: the count
// stays at the cap) instead of past the array. Extra records are dropped (logged once + counted), nothing is overwritten.
namespace dlbound {
LONG g_cap;
volatile LONG g_dropped, g_logged;
// DX11 review A3FF2FE2: never increment past the cap and undo it (the per-frame reset on another thread could land in
// between and leave -1 -> a record written BEFORE the array). Bounded CAS loop: a concurrent reset only makes the CAS
// fail and retry from 0. Every other exe InterlockedIncrement pays one read + one compare.
LONG WINAPI Inc(LONG volatile* p) {
    const uint8_t* g = *reinterpret_cast<uint8_t* const volatile*>(0x108FE88);
    if (!g || p != reinterpret_cast<const LONG volatile*>(g + 8)) return InterlockedIncrement(p);
    LONG v = *p;
    for (;;) {
        if (v >= g_cap) {
            InterlockedIncrement(&g_dropped);
            if (!InterlockedExchange(&g_logged, 1))
                Log("exefix: draw-record array FULL (%ld records in one frame): extra records are dropped this frame (written to the spare slot), not past the array", g_cap);
            return g_cap + 1;   // spare slot; the count is unchanged
        }
        const LONG w = InterlockedCompareExchange(p, v + 1, v);
        if (w == v) return v + 1;
        v = w;
    }
}
}  // namespace dlbound
long DrawListDropped() { return dlbound::g_dropped; }

void DrawListCap() {
    const int cap = IniInt("exefix", "drawlist_cap", 40000);
    if (cap <= 10000) { Log("exefix: draw-record array left at the exe's 10000 ([exefix] drawlist_cap=%d)", cap); return; }
    auto* p = reinterpret_cast<uint8_t*>(0xBED20E);
    static const uint8_t kOrig[5] = {0x68, 0x10, 0x27, 0x00, 0x00};
    if (memcmp(p, kOrig, 5) != 0) { Log("exefix: draw-record capacity NOT changed: bytes at 00BED20E are not push 0x2710"); return; }
    DWORD old;
    if (!VirtualProtect(p, 5, PAGE_EXECUTE_READWRITE, &old)) { Log("exefix: VirtualProtect failed %lu", GetLastError()); return; }
    const uint32_t n = static_cast<uint32_t>(cap) + 1;   // + 1 spare slot for the bound below
    memcpy(p + 1, &n, 4);
    VirtualProtect(p, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), p, 5);
    Log("exefix: draw-record array 10000 -> %d records (+1 spare, %d KB) at 00BED20E (A9ECB8 root fix)", cap, (cap + 1) * 40 / 1024);
    dlbound::g_cap = cap;
    if (IniInt("exefix", "drawlist_bound", 1)) {
        // the exe's import slot holds kernel32's export (not the compiler intrinsic): match it by GetProcAddress
        void* real = reinterpret_cast<void*>(GetProcAddress(GetModuleHandleA("kernel32.dll"), "InterlockedIncrement"));
        const bool ok = real && PatchIat("KERNEL32.dll", real, reinterpret_cast<void*>(&dlbound::Inc), nullptr);
        Log("exefix: draw-record bound %s (exe InterlockedIncrement import -> drop records past %d)", ok ? "on" : "NOT installed (import slot not found)", cap);
    }
}

void Install() {
    if (!IniInt("heapcheck", "enabled", 0)) return;
    interval = DWORD((std::max)(1, IniInt("heapcheck", "every_ms", 2000)));
    reportLimit = unsigned((std::max)(0, IniInt("heapcheck", "max_reports", 3)));
    g_gapMs = DWORD((std::max)(0, IniInt("heapcheck", "phase_gap_ms", 250)));
    g_validateEveryMs = DWORD((std::max)(0, IniInt("heapcheck", "validate_every_ms", 0)));
    g_validate = IniInt("heapcheck", "validate", 1);   // L 12/12: 0 = no HeapValidate (it holds the CRT heap lock 16-47 ms: one stall per check)
    g_wtOn = IniInt("heapcheck", "write_trap", 0);
    g_wtMaxLines = (std::max)(0, IniInt("heapcheck", "write_trap_lines", 200));
    if (IniInt("heapcheck", "drawlist", 0)) dl::Install();   // L 11/12: per-frame draw-record count vs its array (A9ECB8)
    if (IniInt("heapcheck", "io_audit", 0)) { IoAuditInstall(); InterlockedExchange(&g_ioOn, 1); Log("HEAPCHECK io_audit: %d import slots hooked across all modules", IoPatchAll()); }
    GetModuleFileNameA(nullptr, g_tracePath, MAX_PATH);
    if (char* sl = strrchr(g_tracePath, '\\')) strcpy_s(sl + 1, MAX_PATH - (sl + 1 - g_tracePath), "heapcheck_trace.txt");
    InterlockedExchange(&enabled, 1);
    Log("HEAPCHECK validating process and executable CRT heaps; using fixed-block pool slots");
    HANDLE thread = CreateThread(nullptr, 0, Timer, nullptr, 0, nullptr);
    if (thread) CloseHandle(thread);
    else Log("HEAPCHECK timer creation failed (%lu)", GetLastError());
}
} // namespace ultra::heapcheck
