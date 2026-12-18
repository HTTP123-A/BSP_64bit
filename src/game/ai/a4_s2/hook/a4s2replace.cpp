// [a4s2] A4 S2 REPLACE (claude2 replace_ai_data, 09/12/2026): the C++ port (a4s2_core.h) RUNS INSTEAD of the exe's
// AI coordinator compose pass 0xA2E720 (cdecl, no args) and party brain think 0xA181A0 (thiscall brain, no stack args).
// CHUA THU trong game. New file: hook\a4s2cap.cpp (capture + its old crude replace=1) is left untouched.
//
//   [a4s2]
//   replace=0        ; 1 = install (default 0: nothing is hooked)
//   check_every=64   ; 1 call in N per function runs the exe AND the port in lock step and compares them; 0 = never
//   compose=1 party=1
//   report_s=60      ; summary line period
//
// Entry: 5-byte jmp at each function (prologue copied to a trampoline, as a4s2cap) -> naked ThunkCommon (pushad/pushfd,
// keeps every GPR, EFLAGS.DF, x87 stack) -> EntryC decides:
//  * x87 CW precision (fnstcw): PC24 -> port with 24-bit rounding (m.rnd = pc24), PC53 -> port in double (m.rnd = x);
//    any other precision, x87 rounding not nearest or MXCSR rounding not nearest -> the exe (counted "other cw").
//  * a function that differed in a check ("back") -> the exe for the rest of the process.
//  * replace: a4s2pc::compose_a2e720 / party_think_a181a0 (hook\a4s2_core_pc.h, generated from a4s2_core.h) on real memory;
//    every exe callee is called through XCallAsm (ECX + stack args, EBX/ESI/EDI/EBP kept, ESP restored, ST0 result popped).
//    A fault in the port before any write/call -> the exe runs this call; after effects -> logged, function back.
//  * check (1 in check_every): the exe runs as a CLONE of its own bytes (a4s2rep_table.inc from gen_a4s2rep.py: internal
//    branches re-encoded, every call / call reg / tail jmp rewritten to push target; push site; call HubCall|HubTail).
//    The port runs on its own fiber, never touching game memory (reads real memory + its own pending writes, writes to an
//    overlay, calls are handed to the hub). Lock step: after each exe callee returns (AfterHub) the port runs its next
//    segment up to its next call; when the exe reaches that call the hub compares target, ECX (thiscall), stack args
//    (a port local buffer must match an exe stack address) and the port's pending writes against real memory (the exe
//    has made its own by then), then the callee runs ONCE for both. At the end the port must be finished with equal
//    writes. Any difference -> the exe's result stands (it is the one that ran), the function goes back to the exe.
// Callers (callsite_regs.py / scan): 0xA32D59 and 0xA183AB read no EAX/ECX/EDX after the call; callees take only ECX
// (callee_livein.py), so a C++ body with full register restore is safe. Check runs are exclusive (one at a time, on the
// first thread that ran one; that thread is converted to a fiber once and stays so).
// Log: "a4s2: compose/party replace on ...", every report_s "a4s2: replace compose N party N by C++ ...", "a4s2: check
// DIFF ..." (first 10), "a4s2: <fn> differs in a replace check - back to the exe for the rest of the process".
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <windows.h>
#include <intrin.h>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include "ultra.h"
#include "a4s2_core_pc.h"
#include "../../../../shared/safe_probe.h"   // ultra::t_safeProbe (L 09/12): expected faults are not "CRASH AV"

namespace ultra::a4s2rep {
namespace {
static_assert(sizeof(void*) == 4, "a4s2replace hooks exe code: 32-bit DLL only");
using a4s2pc::CDECL_;
using a4s2pc::THISCALL;

struct RepIns { uint32_t addr; uint8_t len, kind; uint32_t target, extra; };
struct RepFn { uint32_t entry, lo, hi, crc; const RepIns* ins; int n; };
enum { K_COPY, K_JCC, K_JMP, K_CALLD, K_CALLI, K_TAILD, K_RET };
#include "a4s2rep_table.inc"

const char* const kName[2] = {"compose", "party"};
const RepFn* const kFn[2] = {&kFn_compose, &kFn_party};
const uint8_t kOrigCompose[6] = {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8};
const uint8_t kOrigParty[9] = {0x57, 0x8B, 0xF9, 0x8B, 0x0D, 0xA8, 0x88, 0xE1, 0x00};
const uint8_t* const kOrig[2] = {kOrigCompose, kOrigParty};
const uint32_t kOrigLen[2] = {6, 9};

struct Stat { long calls, repl, replPc53, otherCw, exeBack, faultBefore, faultAfter, checks, checkDiff; };
Stat g_st[2];
volatile LONG g_back[2];
long g_cnt[2];
long g_checkEvery = 64;
bool g_on[2];
uintptr_t g_tramp[2], g_clone[2];
ULONGLONG g_lastLog, g_reportMs = 60000;
long g_diffLogged;

inline uint32_t U(const void* p) { return uint32_t(uintptr_t(p)); }
inline uint32_t Crc32(const uint8_t* p, size_t n) {
    uint32_t c = 0xFFFFFFFFu;
    for (size_t i = 0; i < n; ++i) { c ^= p[i]; for (int k = 0; k < 8; ++k) c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1))); }
    return ~c;
}

// ------------------------------------------------------------------ XCallAsm: an exe callee called the way the exe does
struct XCall { uint32_t fn, ecx, n, a[4], eax, hasSt0; double st0; };
static_assert(offsetof(XCall, a) == 12 && offsetof(XCall, eax) == 28 && offsetof(XCall, hasSt0) == 32 && offsetof(XCall, st0) == 40, "XCall");
__declspec(naked) void __cdecl XCallAsm(XCall* /*x*/) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov ebx, esp
        mov esi, [esp + 20]
        fnstsw ax
        push eax                     ; [ebx - 4] = x87 status before (TOP)
        mov ecx, [esi + 8]
    pa:
        test ecx, ecx
        jz pd
        push dword ptr [esi + ecx * 4 + 8]
        dec ecx
        jmp pa
    pd:
        mov ecx, [esi + 4]
        call dword ptr [esi]
        mov esi, [ebx + 20]
        mov [esi + 28], eax
        mov dword ptr [esi + 32], 0
        fnstsw ax
        movzx eax, ax
        mov edx, [ebx - 4]
        shr eax, 11
        and eax, 7
        shr edx, 11
        and edx, 7
        cmp eax, edx
        je nost
        fstp qword ptr [esi + 40]    ; the exe stores this ST0 result with fstp qword
        mov dword ptr [esi + 32], 1
    nost:
        mov esp, ebx
        pop edi
        pop esi
        pop ebx
        pop ebp
        cld
        ret
    }
}

// ------------------------------------------------------------------ replace adapter: real memory, real calls
struct RMem {
    alignas(16) uint8_t buf[64];
    bool pc53 = false;
    uint32_t effects = 0;
    static uint8_t r8(uint32_t a) { return *(volatile uint8_t*)(uintptr_t)a; }
    static uint32_t r32(uint32_t a) { return *(volatile uint32_t*)(uintptr_t)a; }
    void w8(uint32_t a, uint8_t v) { ++effects; *(volatile uint8_t*)(uintptr_t)a = v; }
    void w32(uint32_t a, uint32_t v) { ++effects; *(volatile uint32_t*)(uintptr_t)a = v; }
    static bool halted() { return false; }
    uint32_t local64() { return U(buf); }
    double rnd(double x) const { return pc53 ? x : a4s2pc::pc24(x); }
    XCall Do(uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> a) {
        ++effects;
        XCall x = {};
        x.fn = fn; x.ecx = ecx; x.n = uint32_t(a.size());
        for (uint32_t i = 0; i < x.n && i < 4; ++i) x.a[i] = a.begin()[i];
        XCallAsm(&x);
        return x;
    }
    void invalid_parameter() { Do(a4s2pc::FN_INVALID_PARAM, 0, {}); }
    uint32_t call(int, uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> a) { return Do(fn, ecx, a).eax; }
    double call_st0(int, uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> a) {
        const XCall x = Do(fn, ecx, a);
        return x.hasSt0 ? x.st0 : 0.0;
    }
};

int RFilter(unsigned code) {   // a C++ exception of an exe callee goes on to the exe's own handlers
    return code == 0xE06D7363u ? EXCEPTION_CONTINUE_SEARCH : EXCEPTION_EXECUTE_HANDLER;
}
int RunReplace(RMem& m, uint32_t kind, uint32_t ecx) {   // 0 done, 1 fault before effects, 2 fault after effects
    __try {
        if (kind == 0) a4s2pc::compose_a2e720(m);
        else a4s2pc::party_think_a181a0(m, ecx);
        return 0;
    } __except (RFilter(GetExceptionCode())) {
        return m.effects ? 2 : 1;
    }
}

struct ProbeGuard { ProbeGuard() { ++ultra::t_safeProbe; } ~ProbeGuard() { --ultra::t_safeProbe; } };   // L 09/12: a C++ exception of a callee unwinds through here too
int RunReplaceProbe(RMem& m, uint32_t kind, uint32_t ecx) { ProbeGuard g; return RunReplace(m, kind, ecx); }

// ------------------------------------------------------------------ check: port on a fiber in lock step with the clone
struct Pend { int conv; uint32_t fn, ecx, n, a[4]; };
struct Chk {
    uint32_t kind, ecx;
    bool pc53, halt, portDone, portFault, pendValid, await;
    Pend pend;
    uint32_t resEax;
    double resSt0;
    uint32_t nOver;
    uint32_t overA[512];
    uint8_t overV[512];
    bool overFull;
    uint8_t local[64];
    long exeCalls;
    char diff[320];
};
Chk g_c;
volatile LONG g_busy;
LPVOID g_mainFiber, g_portFiber;
DWORD g_fiberThread;
bool g_fiberBad;
// hub scratch (check runs are exclusive)
uint32_t g_hubRet, g_hubTarget, g_hubWantSt0;
double g_hubSt0;
uint32_t g_afterHubAddr;   // = &AfterHub (set at install)

struct FMem {
    bool pc53;
    static int Find(uint32_t a) {
        for (int i = int(g_c.nOver) - 1; i >= 0; --i) if (g_c.overA[i] == a) return i;
        return -1;
    }
    static uint8_t r8(uint32_t a) {
        const int i = Find(a);
        return i >= 0 ? g_c.overV[i] : *(volatile uint8_t*)(uintptr_t)a;
    }
    static uint32_t r32(uint32_t a) {
        uint32_t v = 0;
        for (uint32_t k = 0; k < 4; ++k) v |= uint32_t(r8(a + k)) << (8 * k);
        return v;
    }
    static void w8(uint32_t a, uint8_t v) {
        const int i = Find(a);
        if (i >= 0) { g_c.overV[i] = v; return; }
        if (g_c.nOver >= 512) { g_c.overFull = true; return; }
        g_c.overA[g_c.nOver] = a; g_c.overV[g_c.nOver] = v; ++g_c.nOver;
    }
    static void w32(uint32_t a, uint32_t v) { for (uint32_t k = 0; k < 4; ++k) w8(a + k, uint8_t(v >> (8 * k))); }
    static bool halted() { return g_c.halt; }
    static uint32_t local64() { return U(g_c.local); }
    double rnd(double x) const { return pc53 ? x : a4s2pc::pc24(x); }
    static void PortYield(int conv, uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> a) {
        Pend& p = g_c.pend;
        p.conv = conv; p.fn = fn; p.ecx = ecx; p.n = uint32_t(a.size());
        for (uint32_t i = 0; i < p.n && i < 4; ++i) p.a[i] = a.begin()[i];
        g_c.pendValid = true;
        SwitchToFiber(g_mainFiber);   // back when the exe's callee has returned (or the check halted)
    }
    static void invalid_parameter() { if (!g_c.halt) PortYield(CDECL_, a4s2pc::FN_INVALID_PARAM, 0, {}); }
    static uint32_t call(int conv, uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> a) {
        if (g_c.halt) return 0;
        PortYield(conv, fn, ecx, a);
        return g_c.halt ? 0 : g_c.resEax;
    }
    static double call_st0(int conv, uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> a) {
        if (g_c.halt) return 0.0;
        PortYield(conv, fn, ecx, a);
        return g_c.halt ? 0.0 : g_c.resSt0;
    }
};

void WINAPI PortFiber(void*) {
    for (;;) {
        FMem m{g_c.pc53};
        __try {
            if (g_c.kind == 0) a4s2pc::compose_a2e720(m);
            else a4s2pc::party_think_a181a0(m, g_c.ecx);
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            g_c.portFault = true;
        }
        g_c.portDone = true;
        g_c.pendValid = false;
        SwitchToFiber(g_mainFiber);
    }
}

void Resume() { if (!g_c.portDone) SwitchToFiber(g_portFiber); }

void Diverge(const char* fmt, ...) {
    if (g_c.halt) return;
    g_c.halt = true;
    va_list a;
    va_start(a, fmt);
    _vsnprintf(g_c.diff, sizeof g_c.diff - 1, fmt, a);
    va_end(a);
    g_c.diff[sizeof g_c.diff - 1] = 0;
    while (!g_c.portDone) Resume();   // halted: every port call returns at once, the port unwinds to its end
}

bool SafeByte(uint32_t a, uint8_t* v) {
    bool ok; ++ultra::t_safeProbe;
    __try { *v = *(volatile uint8_t*)(uintptr_t)a; ok = true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; }
    --ultra::t_safeProbe; return ok;
}
bool OverlayMatches(uint32_t site) {
    if (g_c.overFull) { Diverge("port wrote more than 512 bytes before %06X", site); return false; }
    for (uint32_t i = 0; i < g_c.nOver; ++i) {
        uint8_t v = 0;
        if (!SafeByte(g_c.overA[i], &v) || v != g_c.overV[i]) {
            Diverge("memory at %08X before %06X: exe %02X, port %02X", g_c.overA[i], site, v, g_c.overV[i]);
            return false;
        }
    }
    g_c.nOver = 0;   // equal: from here the port reads what the exe (and the callee) leave in memory
    return true;
}

// f: [0] EFLAGS, [1..8] EDI ESI EBP ESP EBX EDX ECX EAX, [9] clone return (tail: junk), [10] site, [11] target, [12..] args
extern "C" void __cdecl A4s2HubC(uint32_t* f) {
    const RepIns& I = *reinterpret_cast<const RepIns*>(uintptr_t(f[10]));
    g_hubWantSt0 = (I.extra & 0x100) ? 1 : 0;
    ++g_c.exeCalls;
    if (g_c.halt) return;
    const uint32_t target = f[11], ecx = f[7], nargs = I.extra & 0xFF;
    if (!g_c.pendValid) {
        Diverge("exe calls %06X at %06X, the port %s", target, I.addr, g_c.portFault ? "faulted" : "made no call");
        return;
    }
    const Pend& p = g_c.pend;
    if (p.fn != target || (p.conv == THISCALL && p.ecx != ecx) || p.n != nargs) {
        Diverge("call at %06X: exe %06X(ecx %08X, %u args), port %06X(ecx %08X, %u args)", I.addr, target, ecx, nargs, p.fn, p.ecx, p.n);
        return;
    }
    for (uint32_t i = 0; i < nargs; ++i) {
        const uint32_t e = f[12 + i], q = p.a[i];
        const bool same = q == U(g_c.local) ? (e > U(f) && e < U(f) + 0x10000) : e == q;   // port local <-> exe stack local
        if (!same) { Diverge("call %06X at %06X arg %u: exe %08X, port %08X", target, I.addr, i, e, q); return; }
    }
    if (!OverlayMatches(I.addr)) return;
    g_c.pendValid = false;
    g_c.await = true;
}
// f: [0..7] EDI..EAX, [8] EFLAGS, [9] clone return
extern "C" void __cdecl A4s2AfterC(uint32_t* f) {
    if (!g_c.await) return;
    g_c.await = false;
    g_c.resEax = f[7];
    g_c.resSt0 = g_hubWantSt0 ? g_hubSt0 : 0.0;
    Resume();
}

__declspec(naked) void AfterHub() {
    __asm {
        push dword ptr [g_hubRet]
        pushfd
        cmp dword ptr [g_hubWantSt0], 0
        je nost
        fst qword ptr [g_hubSt0]
    nost:
        pushad
        cld
        push esp
        call A4s2AfterC
        add esp, 4
        popad
        popfd
        ret
    }
}
// clone call site: push target; push site; call HubCall
__declspec(naked) void HubCall() {
    __asm {
        pushad
        pushfd
        cld
        push esp
        call A4s2HubC
        add esp, 4
        popfd
        popad
        pop dword ptr [g_hubRet]
        lea esp, [esp + 4]
        pop dword ptr [g_hubTarget]
        push dword ptr [g_afterHubAddr]
        jmp dword ptr [g_hubTarget]
    }
}
// clone tail jump: push target; push site; call HubTail -> the callee returns straight to ThunkCommon
__declspec(naked) void HubTail() {
    __asm {
        pushad
        pushfd
        cld
        push esp
        call A4s2HubC
        add esp, 4
        popfd
        popad
        lea esp, [esp + 8]
        pop dword ptr [g_hubTarget]
        jmp dword ptr [g_hubTarget]
    }
}

bool FiberReady() {
    if (g_fiberBad) return false;
    if (!g_mainFiber) {
        g_mainFiber = IsThreadAFiber() ? GetCurrentFiber() : ConvertThreadToFiber(nullptr);
        g_portFiber = g_mainFiber ? CreateFiber(256 * 1024, &PortFiber, nullptr) : nullptr;
        g_fiberThread = GetCurrentThreadId();
        if (!g_portFiber) { g_fiberBad = true; Log("a4s2: no fiber for the check (error %lu) - checks off", GetLastError()); return false; }
    }
    return g_fiberThread == GetCurrentThreadId();
}

bool CheckBegin(uint32_t kind, uint32_t ecx, bool pc53) {
    if (!g_clone[kind] || !FiberReady()) return false;
    memset(&g_c, 0, offsetof(Chk, overA));
    g_c.nOver = 0; g_c.overFull = false; g_c.exeCalls = 0; g_c.diff[0] = 0;
    g_c.kind = kind; g_c.ecx = ecx; g_c.pc53 = pc53;
    SwitchToFiber(g_portFiber);   // the port runs its first segment on the memory the exe is about to see
    return true;
}

void Summary(const char* why) {
    char back[64] = "";
    for (int k = 0; k < 2; ++k) if (g_back[k]) { strcat(back, " "); strcat(back, kName[k]); }
    const Stat &a = g_st[0], &b = g_st[1];
    Log("a4s2 %s: replace compose %ld party %ld by C++ (pc53 %ld), exe fallback: other cw %ld, back %ld, port fault before "
        "effects %ld, after %ld; check %ld differ %ld; functions back on the exe:%s",
        why, a.repl, b.repl, a.replPc53 + b.replPc53, a.otherCw + b.otherCw, a.exeBack + b.exeBack, a.faultBefore + b.faultBefore,
        a.faultAfter + b.faultAfter, a.checks + b.checks, a.checkDiff + b.checkDiff, back[0] ? back : " -");
}

// 0 = done by C++, 1 = run the exe (trampoline), 2 = check (clone + port in lock step)
extern "C" int __cdecl A4s2EntryC(uint32_t kind, uint32_t ecx) {
    Stat& S = g_st[kind];
    ++S.calls;
    const ULONGLONG now = GetTickCount64();
    if (!g_lastLog) g_lastLog = now;
    if (g_reportMs && now - g_lastLog >= g_reportMs) { g_lastLog = now; Summary("periodic"); }
    unsigned short cw;
    __asm fnstcw cw
    const unsigned pc = (cw >> 8) & 3, rc = (cw >> 10) & 3;
    if (rc != 0 || (pc != 0 && pc != 2) || (_mm_getcsr() & 0x6000) != 0) { ++S.otherCw; return 1; }
    if (g_back[kind]) { ++S.exeBack; return 1; }
    const bool pc53 = pc == 2;
    if (g_checkEvery > 0 && ++g_cnt[kind] % g_checkEvery == 0 && InterlockedCompareExchange(&g_busy, 1, 0) == 0) {
        if (CheckBegin(kind, ecx, pc53)) return 2;
        g_busy = 0;
    }
    RMem m;
    m.pc53 = pc53;
    const int r = RunReplaceProbe(m, kind, ecx);
    if (r == 1) { ++S.faultBefore; return 1; }
    if (r == 2) {
        ++S.faultAfter;
        if (!InterlockedExchange(&g_back[kind], 1))
            Log("a4s2: %s port faulted after %u effects - back to the exe for the rest of the process", kName[kind], m.effects);
        return 0;
    }
    ++S.repl;
    if (pc53) ++S.replPc53;
    return 0;
}

extern "C" void __cdecl A4s2CheckEndC(uint32_t eax) {
    if (g_c.await) { g_c.await = false; g_c.resEax = eax; g_c.resSt0 = 0.0; Resume(); }   // tail-jumped callee returned here
    const uint32_t kind = g_c.kind;
    if (!g_c.halt) {
        if (g_c.pendValid) Diverge("the exe returned, the port still calls %06X", g_c.pend.fn);
        else if (g_c.portFault) Diverge("the port faulted");
        else OverlayMatches(0);
    }
    while (!g_c.portDone) Resume();
    ++g_st[kind].checks;
    if (g_c.halt) {
        ++g_st[kind].checkDiff;
        if (g_diffLogged < 10) { ++g_diffLogged; Log("a4s2: check DIFF %s: %s", kName[kind], g_c.diff); }
        if (!InterlockedExchange(&g_back[kind], 1))
            Log("a4s2: %s differs in a replace check - back to the exe for the rest of the process", kName[kind]);
    }
    g_busy = 0;
}

// [esp] = kind, [esp+4] = the caller's return address
__declspec(naked) void ThunkCommon() {
    __asm {
        pushad
        pushfd
        cld
        mov eax, [esp + 36]
        push ecx
        push eax
        call A4s2EntryC
        add esp, 8
        cmp eax, 1
        je run_exe
        cmp eax, 2
        je run_check
        popfd
        popad
        lea esp, [esp + 4]
        ret
    run_exe:
        mov eax, [esp + 36]
        mov eax, g_tramp[eax * 4]
        mov [esp + 36], eax
        popfd
        popad
        ret                          ; into the trampoline, [esp] = the caller's return: the function's own entry state
    run_check:
        mov eax, [esp + 36]
        mov eax, g_clone[eax * 4]
        mov [esp + 36], eax
        popfd
        popad
        call dword ptr [esp]         ; the clone (no stack args: it never reads above its return address)
        pushad
        pushfd
        cld
        push eax
        call A4s2CheckEndC
        add esp, 4
        popfd
        popad
        lea esp, [esp + 4]
        ret
    }
}
__declspec(naked) void ThunkCompose() { __asm { push 0 } __asm { jmp ThunkCommon } }
__declspec(naked) void ThunkParty() { __asm { push 1 } __asm { jmp ThunkCommon } }

// ------------------------------------------------------------------ clone builder
void Rel32(uint8_t* at, uint32_t to) { const int32_t r = int32_t(to - (U(at) + 4)); memcpy(at, &r, 4); }
uint32_t InsSize(const RepIns& I) {
    switch (I.kind) {
    case K_JCC: return 6;
    case K_JMP: return 5;
    case K_CALLD: case K_TAILD: return 15;
    case K_CALLI: return 11;
    default: return I.len;
    }
}
// k: 0 compose, 1 party. The entry prologue is copied from kOrig (the live bytes there may already be the hook jmp).
uintptr_t BuildClone(int k, uint8_t* mem, uint32_t cap) {
    const RepFn& F = *kFn[k];
    uint32_t* off = static_cast<uint32_t*>(HeapAlloc(GetProcessHeap(), 0, sizeof(uint32_t) * F.n));
    if (!off) return 0;
    uint32_t pos = 0;
    for (int i = 0; i < F.n; ++i) { off[i] = pos; pos += InsSize(F.ins[i]); }
    uintptr_t entry = 0;
    if (pos > cap) { HeapFree(GetProcessHeap(), 0, off); return 0; }
    auto at = [&](uint32_t addr) -> uint32_t {   // clone address of an exe instruction start
        int lo = 0, hi = F.n - 1;
        while (lo <= hi) { const int m = (lo + hi) / 2; if (F.ins[m].addr == addr) return U(mem) + off[m]; if (F.ins[m].addr < addr) lo = m + 1; else hi = m - 1; }
        return 0;
    };
    bool ok = true;
    for (int i = 0; i < F.n && ok; ++i) {
        const RepIns& I = F.ins[i];
        uint8_t* o = mem + off[i];
        const uint32_t rel = I.addr - F.entry;
        const uint8_t* src = rel < kOrigLen[k] ? kOrig[k] + rel : reinterpret_cast<const uint8_t*>(uintptr_t(I.addr));
        if (rel < kOrigLen[k] && rel + I.len > kOrigLen[k]) { ok = false; continue; }   // prologue copy ends mid-instruction
        if (I.addr == F.entry) entry = U(o);
        switch (I.kind) {
        case K_JCC: { const uint32_t t = at(I.target); ok = t != 0; o[0] = 0x0F; o[1] = uint8_t(0x80 | (I.extra & 0xF)); Rel32(o + 2, t); break; }
        case K_JMP: { const uint32_t t = at(I.target); ok = t != 0; o[0] = 0xE9; Rel32(o + 1, t); break; }
        case K_CALLD: case K_TAILD:
            o[0] = 0x68; memcpy(o + 1, &I.target, 4);
            o[5] = 0x68; { const uint32_t s = U(&I); memcpy(o + 6, &s, 4); }
            o[10] = 0xE8; Rel32(o + 11, I.kind == K_CALLD ? U(&HubCall) : U(&HubTail));
            break;
        case K_CALLI:
            o[0] = uint8_t(0x50 + I.target);
            o[1] = 0x68; { const uint32_t s = U(&I); memcpy(o + 2, &s, 4); }
            o[6] = 0xE8; Rel32(o + 7, U(&HubCall));
            break;
        default: memcpy(o, src, I.len); break;
        }
    }
    HeapFree(GetProcessHeap(), 0, off);
    return ok ? entry : 0;
}

uintptr_t MakeTrampoline(uint8_t* at, const uint8_t* orig, size_t len, uintptr_t back) {
    memcpy(at, orig, len);
    at[len] = 0xE9;
    Rel32(at + len + 1, uint32_t(back));
    return U(at);
}

uint8_t* g_code;   // [0, 0x40) trampolines, [0x40, ...) clones
constexpr uint32_t kCodeBytes = 0x4000;

bool BodyMatches(const RepFn& F) {
    bool ok; ++ultra::t_safeProbe;
    __try { ok = Crc32(reinterpret_cast<const uint8_t*>(uintptr_t(F.lo)), F.hi - F.lo) == F.crc; }
    __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; }
    --ultra::t_safeProbe; return ok;
}
}  // namespace

void Install() {
    if (!IniInt("a4s2", "replace", 0)) return;
    g_checkEvery = IniInt("a4s2", "check_every", 64);
    if (g_checkEvery < 0) g_checkEvery = 0;
    g_reportMs = ULONGLONG(IniInt("a4s2", "report_s", 60)) * 1000u;
    const bool want[2] = {IniInt("a4s2", "compose", 1) != 0, IniInt("a4s2", "party", 1) != 0};
    g_afterHubAddr = U(reinterpret_cast<const void*>(&AfterHub));
    g_code = static_cast<uint8_t*>(VirtualAlloc(nullptr, kCodeBytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!g_code) { Log("a4s2: no code memory - replace NOT installed"); return; }
    uint32_t pos = 0x40;
    bool ready[2] = {false, false};
    for (int k = 0; k < 2; ++k) {
        if (!want[k]) continue;
        const RepFn& F = *kFn[k];
        if (!BodyMatches(F)) { Log("a4s2: %s body bytes differ from bsp_vanilla.exe (CRC) - not replaced", kName[k]); continue; }
        g_tramp[k] = MakeTrampoline(g_code + 0x20 * k, kOrig[k], kOrigLen[k], F.entry + kOrigLen[k]);
        if (g_checkEvery > 0) {
            g_clone[k] = BuildClone(k, g_code + pos, kCodeBytes - pos);
            if (!g_clone[k]) Log("a4s2: %s clone not built - checks off for it", kName[k]);
            for (int i = 0; i < F.n; ++i) pos += InsSize(F.ins[i]);
            pos = (pos + 15) & ~15u;
        }
        ready[k] = true;
    }
    DWORD old;
    VirtualProtect(g_code, kCodeBytes, PAGE_EXECUTE_READ, &old);
    FlushInstructionCache(GetCurrentProcess(), g_code, kCodeBytes);
    const void* thunk[2] = {reinterpret_cast<const void*>(&ThunkCompose), reinterpret_cast<const void*>(&ThunkParty)};
    for (int k = 0; k < 2; ++k)
        g_on[k] = ready[k] && HookJmpCounted(k ? "a4s2 replace party" : "a4s2 replace compose", kFn[k]->entry, kOrig[k], kOrigLen[k], thunk[k], &g_st[k].calls);
    Log("a4s2: AI coordinator compose/party replace on: compose %s, party %s, check_every %ld (CHUA THU)",
        g_on[0] ? "yes" : "no", g_on[1] ? "yes" : "no", g_checkEvery);
}

void Report() { Summary("final"); }

}  // namespace ultra::a4s2rep
