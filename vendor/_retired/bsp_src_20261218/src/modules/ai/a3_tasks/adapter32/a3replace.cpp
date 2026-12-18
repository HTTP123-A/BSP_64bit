// [a3tasks] A3 pilot-task SHADOW + REPLACE (claude2 replace_ai_data, 09/12/2026, built on a3shadow.cpp of shadow_ai_load_new;
// a3shadow.cpp itself is unchanged). CHUA THU trong game. Link THIS file instead of a3shadow.cpp (both define
// ultra::a3tasks::Install).
//
// REPLACE (replace=1, default 0): the entry hook runs the C++ port on the real game memory (RMem): reads / writes go to the
// real addresses the exe uses, every exe callee the port reaches is called for real with ECX + the stack args (XCallAsm:
// callee-saved registers kept, ESP restored, an ST0 result popped), the port's EAX / AL becomes the function's result and
// the thunk returns to the caller with the function's own RET n. EBX/ESI/EDI/EBP/ESP/x87/XMM0-7 are the caller's values;
// ECX/EDX (and EAX of void functions) are the caller's entry values: no direct caller reads them (callsite_regs_a3.txt +
// replace_ai_data\a3_callsite_xmm.txt), vtable callers follow the ABI. Direct callees take no register input beyond ECX
// (replace_ai_data\a3_callee_livein.txt). x87: PC24 -> port with float rounding, PC53 -> double, other CW -> exe (counted).
// check_every=N (default 64): every N-th call of a function goes the SHADOW way instead (exe clone + port in lock step,
// below); a difference there puts THAT function back on the exe for the rest of the process ("back to the exe" line).
// A port fault before any write / call -> the exe runs this call (counted); after effects -> logged, function back to the exe.
//
// ---- shadow (unchanged from a3shadow.cpp) ----
//
// The 40 ported pilot-task functions (MOD\migrate\ai\a3_tasks, bit-exact offline vs bsp_vanilla.exe in Unicorn) run beside the
// exe in the game process, passively:
//  * Entry: a 5-byte jmp at each function entry goes to a per-function stub -> EntryCommon (naked, keeps every register).
//    Not sampled (every=N, group mask, x87 CW neither PC24 nor PC53, no room) -> the trampoline (copied prologue + jmp back):
//    the exe code runs as before.
//  * Sampled: the exe function runs as a CLONE built at install from its own bytes (gen_a3sh.py table: instruction
//    boundaries, internal branches re-encoded rel32, call/tail sites rewritten). The clone executes the exe's instructions
//    with the caller's registers and stack, so the caller still sees the exe function's own EAX/ECX/EDX/XMM/ST0/ESP.
//    Every call / tail jump the harness intercepts becomes  push <target or r/m>; push <site>; call HubCall|HubTail.
//    The hub records target, ECX and the stack args, calls the real target ONCE (exact registers), and its return goes to
//    AfterHub, which records EAX / ST0. The caller's return address is swapped with ExitHub to see the function's end.
//  * The C++ port runs in lock step on a thread-local context, never touching game memory: reads see real memory (plus its
//    own pending writes), writes go to an overlay, locals to a private arena. The port reaches its next call and stops
//    there (custom longjmp, no exception); at the exe's matching call site the hub compares target / ECX / args, the
//    port's writes so far against real memory (the exe has done the same writes by then) and the local buffers it passes.
//    After the callee returned, the port is re-run from the start with every callee result known so far: earlier
//    segments replay their reads from a read log, writes and calls are not repeated, the new segment runs live.
//    No exe function is ever called by the port, so side effects (orders, state changes, RNG, allocations) happen once.
//  * x87: fnstcw per call; PC24 -> port with float rounding, PC53 -> port with double (m.r), anything else -> exe only.
//
//   [a3tasks]
//   enabled=0        ; 1 = install the hooks
//   mode=shadow      ; shadow sampling (every=N) when replace=0
//   replace=0        ; 1 = C++ port runs the function (groups below), exe only for checks / fallback
//   check_every=64   ; replace: 1 call in N per function is compared with the exe (shadow lock step); 0 = never
//   report_s=60      ; log line period
//   every=4          ; sample 1 call in N per function (every_<group>=N overrides)
//   divebomb=1 torpedo=1 dogfight=1 takeoff=1 moveto=1 attack=1   ; group mask
// Log: "a3tasks: N calls, D differences, S skipped, pc53 K, other cw O" every report_s (N = compared calls), a group line,
// "a3tasks: DIFF #k ..." (first 10) with the inputs the port read.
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
#include "../../../../shared/safe_probe.h"   // ultra::t_safeProbe (L 09/12): expected faults are not "CRASH AV"

#if !defined(_M_IX86)
#error "a3shadow.cpp is x86 only"
#endif

#include "../ports_divebomb.h"
#include "../ports_torpedo.h"
#include "../ports_dogfight.h"
#include "../ports_takeoff.h"
#include "../ports_moveto.h"
#include "../ports_states.h"
#include "../ports_attack.h"

namespace ultra::a3tasks {
namespace {

// ------------------------------------------------------------------ generated tables
struct A3Ins { uint32_t va; uint8_t len, kind; uint16_t site; uint32_t target; };
struct A3Out { int8_t arg; uint8_t n; };
struct A3Site { uint32_t va; uint8_t fn, tail, pop, nargs, st0; A3Out out[2]; A3Out inb; };
struct A3Fn { uint32_t va; const char* name; uint8_t group; uint16_t ins0, nins; uint8_t retn, nargs, rk, plen; uint32_t crc; uint16_t size; };
enum { K_COPY, K_JCC, K_JMP, K_CALLN, K_CALLD, K_CALLI, K_TAILD, K_TAILI, K_RET };
enum { RK_VOID, RK_AL, RK_EAX, RK_ST0 };
#include "a3sh_table.inc"
constexpr int kFns = int(sizeof kA3Fn / sizeof kA3Fn[0]);
constexpr int kGroups = 6;
const char* const kGroupName[kGroups] = {"divebomb", "torpedo", "dogfight", "takeoff", "moveto", "attack"};

// ------------------------------------------------------------------ per-thread context
constexpr int kMaxCalls = 48, kMaxReads = 2048, kMaxOv = 192, kArena = 1024, kMaxLocals = 8, kMaxPairs = 8, kMaxArgs = 8;
constexpr int kDepth = 4, kHub = 64;

struct CallRec { uint32_t fn, ecx, n, a[kMaxArgs]; uint8_t tail, isf; uint32_t eax, st0; };
struct ReadRec { uint32_t a; uint32_t n; uint64_t v; };
struct OvRec { uint32_t a, v, n; };
struct Pair { uint32_t L, S, n; };

enum Status { ST_RUN, ST_PEND, ST_DONE, ST_FAULT, ST_NONDET, ST_FULL };
enum Skip { SK_FAULT, SK_DEEP, SK_FULL, SK_NONDET, SK_DEPTH, SK_NOCTX, SK_HUB, SK_N };
const char* const kSkipName[SK_N] = {"fault", "x87 deep", "buffer full", "nondeterministic", "nesting", "no context", "hub"};

struct Ctx {
    // jump buffer for the port run (offsets used by the asm below: keep first)
    uint32_t jbEsp, jbSeh, jbTop;               // +0 +4 +8
    uint32_t gen;                               // bumped at every start (hub entries check it)
    bool active;                                // comparing (false after a diff / skip: the clone still runs to the end)
    bool check;                                 // replace mode check (a difference puts the function back on the exe)
    bool used;                                  // slot on the context stack
    int fn;
    uint32_t self, args[kMaxArgs], nargs;
    bool pc53;
    uint32_t entryEsp, realRet;                 // where the caller's return address was / its value
    int tailSite;                               // >= 0: the clone tail-jumped through this site, result comes at ExitHub
    // port run state
    Status st;
    uint32_t ret;                               // port return value (ST_DONE)
    CallRec calls[kMaxCalls]; int ncalls;       // calls whose exe result is known
    CallRec pend;                               // the port's next call (ST_PEND)
    int callIdx;                                // calls issued in the current run
    ReadRec reads[kMaxReads]; int nreads, rpos;
    OvRec ov[kMaxOv]; int nov;
    uint8_t arena[kArena]; uint8_t def[kArena / 8];
    uint32_t arenaPos;
    uint32_t locA[kMaxLocals], locN[kMaxLocals]; int nloc;
    Pair pairs[kMaxPairs]; int npairs;          // local <-> exe stack buffer of the call in flight
    char why[200];                              // first difference
};
struct HubEnt { uint32_t cloneRet, argsEsp, pop; Ctx* c; uint32_t gen; int site; };
struct TC {
    Ctx ctx[kDepth];
    Ctx* stack[kDepth]; int depth;
    HubEnt hub[kHub]; int nhub;
    int lastSite;                               // selftest: site of the last hub call
};
thread_local TC* t_tc;

TC* GetTC() {
    if (!t_tc) {
        void* p = VirtualAlloc(nullptr, sizeof(TC), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);   // once per thread
        t_tc = static_cast<TC*>(p);
    }
    return t_tc;
}

// ------------------------------------------------------------------ settings / stats
struct FnStat {
    volatile long hooked, sampled, compared, diff, skipped, pc53, other, logged;
    volatile long repl, replPc53, exeFault, faultAfter, checks, checkDiff;   // replace
    volatile long skip[SK_N];
    volatile long seq;
};
FnStat g_fs[kFns];
struct FnRt { uint8_t* clone; uint8_t* tramp; uint8_t* stub; uint8_t* retStub; bool installed, on, repl; long every; volatile long back; };
FnRt g_fn[kFns];
volatile long g_diffLogged;
int g_reportS = 60;
long g_every = 4;
bool g_allowMutated;                           // selftest only: clone built from mutated exe bytes (CRC not checked)
bool g_replace;                                // [a3tasks] replace=1
long g_checkEvery = 64;                        // [a3tasks] check_every

// ------------------------------------------------------------------ ports
struct SMem;
using PortFn = uint32_t (*)(SMem&, uint32_t, const uint32_t*);
struct PortEnt { uint32_t fid; PortFn f; };
#define A3P(fid, name, kind, fn) {fid, &a3::fn<SMem>},

[[noreturn]] void Abort(Ctx* c);
bool SafeCopy(void* dst, uint32_t src, uint32_t n) {
    bool ok;
    ++ultra::t_safeProbe;   // L 09/12: VEH loggers skip this expected AV
    __try { memcpy(dst, reinterpret_cast<const void*>(static_cast<uintptr_t>(src)), n); ok = true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; }
    --ultra::t_safeProbe;
    return ok;
}
bool InArena(const Ctx* c, uint32_t a, uint32_t n) {
    const uint32_t b = uint32_t(uintptr_t(c->arena));
    return a >= b && a + n <= b + kArena && a + n >= a;
}

uint64_t LiveRead(Ctx* c, uint32_t a, uint32_t n) {
    uint8_t b[8] = {};
    if (InArena(c, a, n)) {
        memcpy(b, c->arena + (a - uint32_t(uintptr_t(c->arena))), n);
    } else {
        if (!SafeCopy(b, a, n)) { c->st = ST_FAULT; Abort(c); }
        for (int i = 0; i < c->nov; ++i) {
            const OvRec& w = c->ov[i];
            if (w.a >= a + n || a >= w.a + w.n) continue;
            for (uint32_t k = 0; k < w.n; ++k) {
                const uint32_t at = w.a + k;
                if (at >= a && at < a + n) b[at - a] = uint8_t(w.v >> (8 * k));
            }
        }
    }
    uint64_t v = 0;
    memcpy(&v, b, n);
    return v;
}
uint64_t Rd(Ctx* c, uint32_t a, uint32_t n) {
    if (c->callIdx < c->ncalls) {                                   // replayed segment
        if (c->rpos >= c->nreads) { c->st = ST_NONDET; Abort(c); }
        const ReadRec& r = c->reads[c->rpos++];
        if (r.a != a || r.n != n) { c->st = ST_NONDET; Abort(c); }
        return r.v;
    }
    if (c->rpos != c->nreads) { c->st = ST_NONDET; Abort(c); }
    if (c->nreads >= kMaxReads) { c->st = ST_FULL; Abort(c); }
    const uint64_t v = LiveRead(c, a, n);
    c->reads[c->nreads++] = ReadRec{a, n, v};
    c->rpos = c->nreads;
    return v;
}
void Wr(Ctx* c, uint32_t a, uint32_t v, uint32_t n) {
    if (c->callIdx < c->ncalls) return;                             // replay: already compared
    if (InArena(c, a, n)) {
        const uint32_t o = a - uint32_t(uintptr_t(c->arena));
        memcpy(c->arena + o, &v, n);
        for (uint32_t k = 0; k < n; ++k) c->def[(o + k) >> 3] |= uint8_t(1u << ((o + k) & 7));
        return;
    }
    if (c->nov >= kMaxOv) { c->st = ST_FULL; Abort(c); }
    c->ov[c->nov++] = OvRec{a, v, n};
}
uint32_t Local(Ctx* c, uint32_t n) {
    const uint32_t sz = (n + 15) & ~15u;
    if (c->arenaPos + sz > kArena || c->nloc >= kMaxLocals) { c->st = ST_FULL; Abort(c); }
    const uint32_t a = uint32_t(uintptr_t(c->arena)) + c->arenaPos;
    c->arenaPos += sz;
    c->locA[c->nloc] = a;
    c->locN[c->nloc++] = n;
    return a;
}
uint32_t PortCall(Ctx* c, uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> args, bool tail, bool isf) {
    CallRec q{};
    q.fn = fn; q.ecx = ecx; q.tail = tail; q.isf = isf;
    q.n = uint32_t(args.size() > kMaxArgs ? kMaxArgs : args.size());
    for (uint32_t i = 0; i < q.n; ++i) q.a[i] = args.begin()[i];
    const int idx = c->callIdx++;
    if (idx < c->ncalls) {                                          // replayed call: same request, recorded result
        const CallRec& r = c->calls[idx];
        if (r.fn != q.fn || r.ecx != q.ecx || r.n != q.n || r.tail != q.tail || memcmp(r.a, q.a, 4 * q.n) != 0) {
            c->st = ST_NONDET; Abort(c);
        }
        if (idx + 1 == c->ncalls && c->rpos != c->nreads) { c->st = ST_NONDET; Abort(c); }
        return isf ? r.st0 : r.eax;
    }
    if (idx >= kMaxCalls) { c->st = ST_FULL; Abort(c); }
    c->pend = q;
    c->st = ST_PEND;
    Abort(c);
}

struct SMem {
    Ctx* c;
    bool pc53;
    double r(double v) const { return pc53 ? v : double(float(v)); }
    uint8_t u8(uint32_t a) { return uint8_t(Rd(c, a, 1)); }
    uint16_t u16(uint32_t a) { return uint16_t(Rd(c, a, 2)); }
    uint32_t u32(uint32_t a) { return uint32_t(Rd(c, a, 4)); }
    float f32(uint32_t a) { const uint32_t v = uint32_t(Rd(c, a, 4)); float f; memcpy(&f, &v, 4); return f; }
    double f64(uint32_t a) { const uint64_t v = Rd(c, a, 8); double d; memcpy(&d, &v, 8); return d; }
    void w8(uint32_t a, uint8_t v) { Wr(c, a, v, 1); }
    void w32(uint32_t a, uint32_t v) { Wr(c, a, v, 4); }
    void wf(uint32_t a, float v) { uint32_t b; memcpy(&b, &v, 4); Wr(c, a, b, 4); }
    uint32_t local(uint32_t n) { return Local(c, n); }
    uint32_t call(uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> args = {}) { return PortCall(c, fn, ecx, args, false, false); }
    float callf(uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> args = {}) {
        const uint32_t b = PortCall(c, fn, ecx, args, false, true);
        float f; memcpy(&f, &b, 4); return f;
    }
    uint32_t tail(uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> args = {}) { return PortCall(c, fn, ecx, args, true, false); }
};

const PortEnt kPorts[] = {
#include "../ports_list.inc"
};
#undef A3P
PortFn g_port[kFns];

// ------------------------------------------------------------------ port run (custom setjmp / longjmp, no exception)
struct RunArg { Ctx* c; PortFn f; };
void __cdecl PortTramp(RunArg* ra) {
    Ctx* c = ra->c;
    SMem m{c, c->pc53};
    __try {
        c->ret = ra->f(m, c->self, c->args);
        c->st = ST_DONE;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        c->st = ST_FAULT;
    }
}
// PortRunAsm(c, ra): saves EBX/ESI/EDI/EBP, ESP, fs:[0] and the x87 TOP in c->jb*, calls PortTramp(ra). Abort() comes
// back here through PortAbortAsm. Returns nothing: c->st tells what happened.
__declspec(naked) void __cdecl PortRunAsm(Ctx* /*c*/, RunArg* /*ra*/) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp + 20]          ; c
        mov [eax], esp               ; jbEsp
        mov ecx, fs:[0]
        mov [eax + 4], ecx           ; jbSeh
        fnstsw ax
        movzx ecx, ax
        mov eax, [esp + 20]
        mov [eax + 8], ecx           ; jbTop (status word)
        push dword ptr [esp + 24]    ; ra
        call PortTramp
        add esp, 4
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}
#pragma warning(push)
#pragma warning(disable : 4733)   // fs:[0] restored to the value saved by PortRunAsm (drops the port's SEH frames)
__declspec(naked) void __cdecl PortAbortAsm(Ctx* /*c*/) {
    __asm {
        mov edx, [esp + 4]           ; c
        ; pop x87 registers the port left (TOP moved down)
        fnstsw ax
        movzx eax, ax
        mov ecx, [edx + 8]
        shr eax, 11
        and eax, 7
        shr ecx, 11
        and ecx, 7
        sub ecx, eax                 ; pushes = (topSaved - topNow) & 7
        and ecx, 7
    popx:
        test ecx, ecx
        jz popd
        fstp st(0)
        dec ecx
        jmp popx
    popd:
        mov ecx, [edx + 4]
        mov fs:[0], ecx
        mov esp, [edx]
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}
#pragma warning(pop)
[[noreturn]] void Abort(Ctx* c) {
    PortAbortAsm(c);
    __assume(0);
}

// One run from the start: replays known calls, stops at the next unknown call (ST_PEND) or the end (ST_DONE).
void RunPort(Ctx* c) {
    c->callIdx = 0;
    c->rpos = 0;
    c->arenaPos = 0;
    c->nloc = 0;
    c->st = ST_RUN;
    RunArg ra{c, g_port[c->fn]};
    ++ultra::t_safeProbe;   // a port fault ends as ST_FAULT (PortTramp __except), not a game crash
    PortRunAsm(c, &ra);
    --ultra::t_safeProbe;
}

// ------------------------------------------------------------------ helpers
// 0 = PC24, 2 = PC53, both with round-to-nearest; anything else (PC64, RC down/up/chop) -> the exe (review 09/12:
// the rounding-control bits 10-11 were not looked at, the port rounds to nearest only)
int PcClass() {
    unsigned short cw;
    __asm fnstcw cw
    return (cw >> 8) & 0xF;
}
int X87Used() {
    uint8_t env[28];
    __asm {
        fnstenv env
        fldenv env
    }
    uint16_t tag;
    memcpy(&tag, env + 8, 2);
    int n = 0;
    for (int i = 0; i < 8; ++i) n += ((tag >> (2 * i)) & 3) != 3;
    return n;
}
constexpr int kPortX87 = 4;
bool OnStack(uint32_t a) {
    const NT_TIB* tib = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return a >= uint32_t(uintptr_t(tib->StackLimit)) && a < uint32_t(uintptr_t(tib->StackBase));
}
int LocalOf(const Ctx* c, uint32_t a) {
    for (int i = 0; i < c->nloc; ++i)
        if (a == c->locA[i]) return i;
    return -1;
}

void SkipCase(Ctx* c, Skip why) {
    if (!c->active) return;
    c->active = false;
    FnStat& s = g_fs[c->fn];
    _InterlockedIncrement(&s.skipped);
    _InterlockedIncrement(&s.skip[why]);
}
void StatusSkip(Ctx* c) {
    SkipCase(c, c->st == ST_FAULT ? SK_FAULT : c->st == ST_FULL ? SK_FULL : SK_NONDET);
}

// DIFF: count + first 10 lines with the inputs (this, args, the first reads the port made = the inputs it used)
void Differ(Ctx* c, const char* fmt, ...) {
    if (!c->active) return;
    c->active = false;
    FnStat& s = g_fs[c->fn];
    _InterlockedIncrement(&s.compared);
    _InterlockedIncrement(&s.diff);
    if (c->pc53) _InterlockedIncrement(&s.pc53);
    if (c->check) {
        _InterlockedIncrement(&s.checkDiff);
        if (_InterlockedExchange(&g_fn[c->fn].back, 1) == 0)
            Log("a3tasks: %s differs in a replace check - back to the exe for the rest of the process", kA3Fn[c->fn].name);
    }
    const long k = _InterlockedIncrement(&g_diffLogged);
    if (k > 10) return;
    char what[260];
    va_list ap;
    va_start(ap, fmt);
    _vsnprintf_s(what, sizeof what, _TRUNCATE, fmt, ap);
    va_end(ap);
    char in[600];
    size_t u = 0;
    in[0] = 0;
    u += size_t(_snprintf_s(in + u, sizeof in - u, _TRUNCATE, "this=%08X args=", c->self));
    for (uint32_t i = 0; i < c->nargs && u + 12 < sizeof in; ++i) u += size_t(_snprintf_s(in + u, sizeof in - u, _TRUNCATE, "%s%08X", i ? "," : "", c->args[i]));
    u += size_t(_snprintf_s(in + u, sizeof in - u, _TRUNCATE, " calls=%d reads=", c->ncalls));
    for (int i = 0; i < c->nreads && u + 30 < sizeof in; ++i)
        u += size_t(_snprintf_s(in + u, sizeof in - u, _TRUNCATE, "%s%08X:%llX", i ? "," : "", c->reads[i].a, c->reads[i].v));
    Log("a3tasks: DIFF #%ld %s %s %s in: %s", k, kA3Fn[c->fn].name, c->pc53 ? "pc53" : "pc24", what, in);
}
void Matched(Ctx* c) {
    if (!c->active) return;
    c->active = false;
    FnStat& s = g_fs[c->fn];
    _InterlockedIncrement(&s.compared);
    if (c->pc53) _InterlockedIncrement(&s.pc53);
}

// the port's writes since the last call vs real memory (the exe has done them by now); clears the overlay
bool CheckOverlay(Ctx* c, const char* where) {
    for (int i = 0; i < c->nov; ++i) {
        const OvRec& w = c->ov[i];
        // last write wins per byte
        for (uint32_t k = 0; k < w.n; ++k) {
            const uint32_t at = w.a + k;
            bool later = false;
            for (int j = i + 1; j < c->nov && !later; ++j) later = at >= c->ov[j].a && at < c->ov[j].a + c->ov[j].n;
            if (later) continue;
            uint8_t real;
            if (!SafeCopy(&real, at, 1)) { SkipCase(c, SK_FAULT); return false; }
            const uint8_t want = uint8_t(w.v >> (8 * k));
            if (real != want) {
                uint32_t rv = 0;
                SafeCopy(&rv, w.a, w.n);
                Differ(c, "%s: write [%08X] exe %08X port %08X (n%u)", where, w.a, rv, w.v, w.n);
                return false;
            }
        }
    }
    c->nov = 0;
    return true;
}

// ------------------------------------------------------------------ hub frames (layout built by the naked thunks)
struct Regs {
    uint8_t xmm[8][16];                         // +0
    uint32_t edi, esi, ebp, esp_, ebx, edx, ecx, eax;   // +128 pushad
    uint32_t slot;                              // +160
    uint32_t w1, w2, w3;                        // +164.. (meaning per thunk)
};
static_assert(offsetof(Regs, edi) == 128 && offsetof(Regs, slot) == 160, "Regs layout");

void __cdecl EntryC(Regs* R);
void __cdecl BeforeC(Regs* R);
void __cdecl BeforeTailC(Regs* R);
void __cdecl AfterC(Regs* R);
void __cdecl ExitC(Regs* R);

#define A3_SAVE                                         \
    __asm pushad                                        \
    __asm sub esp, 128                                  \
    __asm movups xmmword ptr [esp], xmm0                \
    __asm movups xmmword ptr [esp + 16], xmm1           \
    __asm movups xmmword ptr [esp + 32], xmm2           \
    __asm movups xmmword ptr [esp + 48], xmm3           \
    __asm movups xmmword ptr [esp + 64], xmm4           \
    __asm movups xmmword ptr [esp + 80], xmm5           \
    __asm movups xmmword ptr [esp + 96], xmm6           \
    __asm movups xmmword ptr [esp + 112], xmm7
#define A3_RESTORE                                      \
    __asm movups xmm0, xmmword ptr [esp]                \
    __asm movups xmm1, xmmword ptr [esp + 16]           \
    __asm movups xmm2, xmmword ptr [esp + 32]           \
    __asm movups xmm3, xmmword ptr [esp + 48]           \
    __asm movups xmm4, xmmword ptr [esp + 64]           \
    __asm movups xmm5, xmmword ptr [esp + 80]           \
    __asm movups xmm6, xmmword ptr [esp + 96]           \
    __asm movups xmm7, xmmword ptr [esp + 112]          \
    __asm add esp, 128                                  \
    __asm popad

// entry stub: push k; jmp EntryCommon   ->  [esp] = k, [esp+4] = caller's return, [esp+8] = args
// Regs: slot = continuation, w1 = k, w2 = caller's return (may be swapped with ExitHub), args at +172
__declspec(naked) void EntryCommon() {
    __asm push 0
    A3_SAVE
    __asm push esp
    __asm call EntryC
    __asm add esp, 4
    A3_RESTORE
    __asm ret 4
}
// clone call site: push target; push site; call HubCall -> [esp] = clone return, w1 = site, w2 = target, args at +172
__declspec(naked) void HubCall() {
    A3_SAVE
    __asm push esp
    __asm call BeforeC
    __asm add esp, 4
    A3_RESTORE
    __asm lea esp, [esp + 4]      ; slot (clone return, kept by BeforeC) dropped; [esp] = target, [esp+4] = AfterHub
    __asm ret
}
// clone tail jump: push target; push site; call HubTail -> w1 = site, w2 = target, w3 = the function's return (ExitHub)
__declspec(naked) void HubTail() {
    A3_SAVE
    __asm push esp
    __asm call BeforeTailC
    __asm add esp, 4
    A3_RESTORE
    __asm lea esp, [esp + 8]      ; [esp] = target, [esp+4] = ExitHub
    __asm ret
}
// callee returned here: slot = clone return (AfterC)
__declspec(naked) void AfterHub() {
    __asm push 0
    A3_SAVE
    __asm push esp
    __asm call AfterC
    __asm add esp, 4
    A3_RESTORE
    __asm ret
}
// sampled function returned here: slot = the caller's real return (ExitC)
__declspec(naked) void ExitHub() {
    __asm push 0
    A3_SAVE
    __asm push esp
    __asm call ExitC
    __asm add esp, 4
    A3_RESTORE
    __asm ret
}
uint32_t U(const void* p) { return uint32_t(uintptr_t(p)); }

// ------------------------------------------------------------------ replace: the port on the real game memory
// XCallAsm(x): calls x->fn like the exe does (ECX = x->ecx, x->n stack args pushed right to left), keeps EBX/ESI/EDI/EBP,
// restores ESP whatever the callee popped (thiscall / stdcall / cdecl alike), stores EAX and, when the callee left one more
// value on the x87 stack (float result in ST0), pops it into x->st0 (hasSt0 = 1).
struct XCall { uint32_t fn, ecx, n, a[kMaxArgs], eax, st0, hasSt0; };
static_assert(offsetof(XCall, a) == 12 && offsetof(XCall, eax) == 44 && offsetof(XCall, st0) == 48 && offsetof(XCall, hasSt0) == 52, "XCall layout");
__declspec(naked) void __cdecl XCallAsm(XCall* /*x*/) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov ebx, esp
        mov esi, [esp + 20]          ; x
        fnstsw ax
        push eax                     ; [ebx - 4] = status word before (x87 TOP)
        mov ecx, [esi + 8]           ; n
    pa:
        test ecx, ecx
        jz pd
        push dword ptr [esi + ecx * 4 + 8]   ; a[ecx - 1]
        dec ecx
        jmp pa
    pd:
        mov ecx, [esi + 4]
        call dword ptr [esi]
        mov esi, [ebx + 20]
        mov [esi + 44], eax
        mov dword ptr [esi + 52], 0
        fnstsw ax
        movzx eax, ax
        mov edx, [ebx - 4]
        shr eax, 11
        and eax, 7
        shr edx, 11
        and edx, 7
        cmp eax, edx
        je nost
        fstp dword ptr [esi + 48]
        mov dword ptr [esi + 52], 1
    nost:
        mov esp, ebx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

// per-thread local arena (the exe's stack buffers), stack discipline so nested replaced calls never overlap
constexpr uint32_t kRArena = 16384;
struct RArena { uint8_t buf[kRArena]; uint32_t pos; };
thread_local RArena* t_ra;
constexpr DWORD kExArena = 0xE0A3A301u;        // arena full: raised, caught by RunReplace (no effects -> exe runs)

struct RMem {
    bool pc53;
    uint32_t effects;                           // writes + exe calls done (a fault after them cannot fall back)
    RArena* ra;
    double r(double v) const { return pc53 ? v : double(float(v)); }
    uint8_t u8(uint32_t a) { return *reinterpret_cast<volatile uint8_t*>(uintptr_t(a)); }
    uint16_t u16(uint32_t a) { return *reinterpret_cast<volatile uint16_t*>(uintptr_t(a)); }
    uint32_t u32(uint32_t a) { return *reinterpret_cast<volatile uint32_t*>(uintptr_t(a)); }
    float f32(uint32_t a) { return *reinterpret_cast<volatile float*>(uintptr_t(a)); }
    double f64(uint32_t a) { return *reinterpret_cast<volatile double*>(uintptr_t(a)); }
    void w8(uint32_t a, uint8_t v) { ++effects; *reinterpret_cast<volatile uint8_t*>(uintptr_t(a)) = v; }
    void w32(uint32_t a, uint32_t v) { ++effects; *reinterpret_cast<volatile uint32_t*>(uintptr_t(a)) = v; }
    void wf(uint32_t a, float v) { uint32_t b; memcpy(&b, &v, 4); w32(a, b); }
    uint32_t local(uint32_t n) {
        const uint32_t sz = (n + 15) & ~15u;
        if (ra->pos + sz > kRArena) RaiseException(kExArena, 0, 0, nullptr);
        const uint32_t a = U(ra->buf + ra->pos);
        ra->pos += sz;
        memset(ra->buf + (a - U(ra->buf)), 0xCC, sz);   // the exe's stack slot is garbage too; never left from a previous call
        return a;
    }
    void x(XCall& q, uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> args) {
        q.fn = fn; q.ecx = ecx;
        q.n = uint32_t(args.size() > kMaxArgs ? kMaxArgs : args.size());
        for (uint32_t i = 0; i < q.n; ++i) q.a[i] = args.begin()[i];
        ++effects;
        XCallAsm(&q);
    }
    uint32_t call(uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> args = {}) { XCall q; x(q, fn, ecx, args); return q.eax; }
    float callf(uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> args = {}) {
        XCall q; x(q, fn, ecx, args);
        float f = 0.0f;
        if (q.hasSt0) memcpy(&f, &q.st0, 4);
        return f;
    }
    uint32_t tail(uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> args = {}) { return call(fn, ecx, args); }
};
using RPortFn = uint32_t (*)(RMem&, uint32_t, const uint32_t*);
#define A3P(fid, name, kind, fn) {fid, &a3::fn<RMem>},
struct RPortEnt { uint32_t fid; RPortFn f; };
const RPortEnt kRPorts[] = {
#include "../ports_list.inc"
};
#undef A3P
RPortFn g_rport[kFns];
enum RStatus { RS_DONE, RS_FAULT };
struct RRun { uint32_t self, args[kMaxArgs]; uint32_t ret; RStatus st; DWORD code; uint32_t effects; };
int RFilter(DWORD code) {
    // hardware faults of the port (and the arena flag) end here; C++ exceptions of exe callees keep unwinding as in the exe
    return code == 0xE06D7363u ? EXCEPTION_CONTINUE_SEARCH : EXCEPTION_EXECUTE_HANDLER;
}
void RunReplace(RRun* rr, RPortFn f, bool pc53) {
    RArena* ra = t_ra;
    if (!ra) {
        ra = static_cast<RArena*>(VirtualAlloc(nullptr, sizeof(RArena), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));   // once per thread
        if (!ra) { rr->st = RS_FAULT; rr->code = kExArena; rr->effects = 0; return; }
        t_ra = ra;
    }
    const uint32_t pos0 = ra->pos;
    RMem m{pc53, 0, ra};
    rr->st = RS_FAULT;
    __try {
        __try {
            rr->ret = f(m, rr->self, rr->args);
            rr->st = RS_DONE;
        } __except (RFilter(rr->code = GetExceptionCode())) {
            rr->st = RS_FAULT;
        }
    } __finally {                                     // also when a C++ exception of an exe callee unwinds through here
        rr->effects = m.effects;
        ra->pos = pos0;
    }
}

// returns to the caller with the function's RET n (built at install: C3 / C2 n 00)
void ReplaceCall(Regs* R, int k, int pc) {
    FnStat& s = g_fs[k];
    FnRt& F = g_fn[k];
    const A3Fn& D = kA3Fn[k];
    RRun rr;
    rr.self = R->ecx;
    const uint32_t* a = &R->w3;                       // stack args at +172
    for (uint32_t i = 0; i < kMaxArgs; ++i) rr.args[i] = i < D.nargs ? a[i] : 0;
    rr.ret = 0; rr.code = 0; rr.effects = 0;
    RunReplace(&rr, g_rport[k], pc == 2);
    if (rr.st == RS_DONE) {
        if (D.rk == RK_AL) R->eax = (R->eax & 0xFFFFFF00u) | (rr.ret & 0xFFu);
        else if (D.rk == RK_EAX) R->eax = rr.ret;
        R->slot = U(F.retStub);
        _InterlockedIncrement(&s.repl);
        if (pc == 2) _InterlockedIncrement(&s.replPc53);
        return;
    }
    if (rr.effects == 0) {                            // nothing done yet: the exe runs this call (and faults the same way)
        _InterlockedIncrement(&s.exeFault);
        R->slot = U(F.tramp);
        return;
    }
    _InterlockedIncrement(&s.faultAfter);
    if (_InterlockedExchange(&F.back, 1) == 0)
        Log("a3tasks: %s: port fault %08lX after %u writes/calls (this=%08X) - call ended, back to the exe", D.name, rr.code,
            rr.effects, rr.self);
    R->slot = U(F.retStub);
}

// ------------------------------------------------------------------ entry
// shadow / check: the exe clone runs, the port in lock step. Returns false when the shadow could not start (exe or replace runs).
bool StartShadow(Regs* R, int k, int pc, bool check) {
    FnRt& F = g_fn[k];
    FnStat& s = g_fs[k];
    _InterlockedIncrement(&s.sampled);
    TC* tc = GetTC();
    if (!tc) { _InterlockedIncrement(&s.skipped); _InterlockedIncrement(&s.skip[SK_NOCTX]); return false; }
    const uint32_t entryEsp = U(&R->w2);
    while (tc->depth > 0 && tc->stack[tc->depth - 1]->entryEsp <= entryEsp) {   // unwound by an exception: stale
        tc->stack[tc->depth - 1]->used = false;
        --tc->depth;
    }
    if (tc->depth >= kDepth) { _InterlockedIncrement(&s.skipped); _InterlockedIncrement(&s.skip[SK_DEPTH]); return false; }
    if (X87Used() > kPortX87) { _InterlockedIncrement(&s.skipped); _InterlockedIncrement(&s.skip[SK_DEEP]); return false; }
    Ctx* c = nullptr;
    for (int i = 0; i < kDepth && !c; ++i)
        if (!tc->ctx[i].used) c = &tc->ctx[i];
    if (!c) { _InterlockedIncrement(&s.skipped); _InterlockedIncrement(&s.skip[SK_DEPTH]); return false; }
    const A3Fn& D = kA3Fn[k];
    c->used = true;
    c->active = true;
    c->check = check;
    if (check) _InterlockedIncrement(&s.checks);
    ++c->gen;
    c->fn = k;
    c->self = R->ecx;
    c->nargs = D.nargs;
    const uint32_t* a = &R->w3;                       // args at +172
    for (uint32_t i = 0; i < kMaxArgs; ++i) c->args[i] = i < c->nargs ? a[i] : 0;
    c->pc53 = pc == 2;
    c->entryEsp = entryEsp;
    c->realRet = R->w2;
    c->tailSite = -1;
    c->ncalls = c->nreads = c->nov = c->npairs = 0;
    memset(c->def, 0, sizeof c->def);
    c->why[0] = 0;
    RunPort(c);                                        // segment 0 before the exe starts
    if (c->st != ST_PEND && c->st != ST_DONE) StatusSkip(c);
    tc->stack[tc->depth++] = c;
    R->w2 = U(&ExitHub);
    R->slot = U(F.clone);
    return true;
}

void __cdecl EntryC(Regs* R) {
    const int k = int(R->w1);
    FnRt& F = g_fn[k];
    FnStat& s = g_fs[k];
    R->slot = U(F.tramp);
    _InterlockedIncrement(&s.hooked);
    if (F.repl && !F.back) {
        const int pc = PcClass();
        if (pc != 0 && pc != 2) { _InterlockedIncrement(&s.other); return; }   // PC64 / reserved: the exe
        const long n = _InterlockedIncrement(&s.seq);
        if (g_checkEvery > 0 && (n % g_checkEvery) == 0 && StartShadow(R, k, pc, true)) return;
        ReplaceCall(R, k, pc);
        return;
    }
    if (!F.on || F.repl) return;                       // off, or replaced and back on the exe
    const long n = _InterlockedIncrement(&s.seq);
    if (F.every > 1 && (n % F.every) != 0) return;
    const int pc = PcClass();
    if (pc != 0 && pc != 2) { _InterlockedIncrement(&s.other); return; }
    StartShadow(R, k, pc, false);
}

// ------------------------------------------------------------------ call sites
Ctx* CtxOfClone(TC* tc) { return tc && tc->depth ? tc->stack[tc->depth - 1] : nullptr; }

// compares the exe's call (site, target, ECX, args) with the port's pending call; pairs local buffers
void CompareCall(Ctx* c, int site, uint32_t target, uint32_t ecx, const uint32_t* args, bool tail) {
    if (!c->active) return;
    const A3Site& S = kA3Site[site];
    if (c->st == ST_DONE) { Differ(c, "exe call #%d site %08X -> %08X after the port returned", c->ncalls, S.va, target); return; }
    if (c->st != ST_PEND) { StatusSkip(c); return; }
    const CallRec& p = c->pend;
    char ctx[48];
    _snprintf_s(ctx, sizeof ctx, _TRUNCATE, "call #%d site %08X", c->ncalls, S.va);
    if (!CheckOverlay(c, ctx)) return;
    if (p.fn != target || bool(p.tail) != tail) {
        Differ(c, "%s: exe -> %08X%s, port -> %08X%s", ctx, target, tail ? " (tail)" : "", p.fn, p.tail ? " (tail)" : "");
        return;
    }
    c->npairs = 0;
    auto norm = [&](uint32_t pv, uint32_t ev, const char* what, int i) -> bool {
        const int li = LocalOf(c, pv);
        if (li >= 0) {
            if (!OnStack(ev)) { Differ(c, "%s: %s%d port local, exe %08X not on the stack", ctx, what, i); return false; }
            const uint32_t L = c->locA[li], n = c->locN[li], o = L - U(c->arena);
            uint8_t eb[256];
            const uint32_t m = n > sizeof eb ? uint32_t(sizeof eb) : n;
            if (!SafeCopy(eb, ev, m)) { SkipCase(c, SK_FAULT); return false; }
            for (uint32_t b = 0; b < m; ++b)
                if ((c->def[(o + b) >> 3] >> ((o + b) & 7)) & 1)
                    if (c->arena[o + b] != eb[b]) {
                        Differ(c, "%s: %s%d local buffer byte %u exe %02X port %02X", ctx, what, i, b, eb[b], c->arena[o + b]);
                        return false;
                    }
            if (c->npairs < kMaxPairs) c->pairs[c->npairs++] = Pair{L, ev, m};
            return true;
        }
        if (pv != ev) { Differ(c, "%s -> %08X: %s%d exe %08X port %08X", ctx, target, what, i, ev, pv); return false; }
        return true;
    };
    if (p.ecx != 0 && !norm(p.ecx, ecx, "ecx", 0)) return;
    const uint32_t n = S.nargs;
    if (p.n != n) { Differ(c, "%s -> %08X: exe %u args, port %u", ctx, target, n, p.n); return; }
    for (uint32_t i = 0; i < n; ++i)
        if (!norm(p.a[i], args[i], "arg", int(i))) return;
}

void __cdecl BeforeC(Regs* R) {
    // R->slot = clone return, w1 = site, w2 = target, args from +172
    TC* tc = t_tc;
    const int site = int(R->w1);
    const uint32_t target = R->w2;
    const uint32_t argsEsp = U(&R->w3);
    tc->lastSite = site;
    Ctx* c = CtxOfClone(tc);
    if (c && c->active) CompareCall(c, site, target, R->ecx, &R->w3, false);
    // purge stale entries (deeper or equal frames left by an exception), then push
    while (tc->nhub > 0 && tc->hub[tc->nhub - 1].argsEsp <= argsEsp) --tc->nhub;
    if (tc->nhub < kHub) tc->hub[tc->nhub++] = HubEnt{R->slot, argsEsp, kA3Site[site].pop, c, c ? c->gen : 0, site};
    else Log("a3tasks: hub stack full (thread %lu) - this must not happen", GetCurrentThreadId());
    R->w1 = target;                                   // ret -> target
    R->w2 = U(&AfterHub);                             // the callee returns to AfterHub
}
void __cdecl BeforeTailC(Regs* R) {
    // w1 = site, w2 = target, w3 = ExitHub (the function's swapped return), args from +176
    TC* tc = t_tc;
    const int site = int(R->w1);
    tc->lastSite = site;
    Ctx* c = CtxOfClone(tc);
    if (c) {
        if (c->active) CompareCall(c, site, R->w2, R->ecx, &R->w3 + 1, true);
        c->tailSite = site;
    }
}

void Resume(Ctx* c, uint32_t eax, uint32_t st0) {
    CallRec& r = c->calls[c->ncalls];
    r = c->pend;
    r.eax = eax;
    r.st0 = st0;
    ++c->ncalls;
    for (int i = 0; i < c->npairs; ++i) {           // the callee may have filled the exe's buffer: the port sees it
        const Pair& p = c->pairs[i];
        const uint32_t o = p.L - U(c->arena);
        if (!SafeCopy(c->arena + o, p.S, p.n)) { SkipCase(c, SK_FAULT); return; }
        for (uint32_t b = 0; b < p.n; ++b) c->def[(o + b) >> 3] |= uint8_t(1u << ((o + b) & 7));
    }
    c->npairs = 0;
    if (X87Used() > kPortX87) { SkipCase(c, SK_DEEP); return; }
    RunPort(c);
    if (c->st != ST_PEND && c->st != ST_DONE) StatusSkip(c);
}

void __cdecl AfterC(Regs* R) {
    TC* tc = t_tc;
    const uint32_t espAfter = U(&R->w1);
    int i = tc->nhub - 1;
    while (i >= 0 && tc->hub[i].argsEsp + tc->hub[i].pop != espAfter) --i;
    if (i < 0) {                                       // never expected: keep the game running with the top entry
        static volatile long once;
        if (_InterlockedIncrement(&once) == 1) Log("a3tasks: hub frame not found at %08X (thread %lu)", espAfter, GetCurrentThreadId());
        i = tc->nhub - 1;
    }
    const HubEnt e = tc->hub[i];
    tc->nhub = i;
    R->slot = e.cloneRet;
    Ctx* c = e.c;
    if (!c || !c->used || c->gen != e.gen || !c->active) return;
    if (c->st != ST_PEND) return;
    uint32_t sb = 0;
    if (kA3Site[e.site].st0) {                         // ST0 as the callee left it (fst: not popped, no x87 use before)
        float st0f;
        __asm { fst dword ptr st0f }
        memcpy(&sb, &st0f, 4);
    }
    // EAX: al-only sites keep the garbage high bytes, as in the harness (the port masks)
    Resume(c, R->eax, sb);
}

void __cdecl ExitC(Regs* R) {
    float st0f = 0.0f;
    TC* tc = t_tc;
    const uint32_t espAfter = U(&R->w1);
    int i = tc->depth - 1;
    for (; i >= 0; --i) {
        const Ctx* c = tc->stack[i];
        const uint32_t pop = c->tailSite >= 0 ? kA3Site[c->tailSite].pop : kA3Fn[c->fn].retn;
        if (c->entryEsp + 4 + pop == espAfter) break;
    }
    if (i < 0) {
        static volatile long once;
        if (_InterlockedIncrement(&once) == 1) Log("a3tasks: exit frame not found at %08X (thread %lu)", espAfter, GetCurrentThreadId());
        i = tc->depth - 1;
    }
    Ctx* c = tc->stack[i];
    for (int j = i; j < tc->depth; ++j) tc->stack[j]->used = false;
    tc->depth = i;
    R->slot = c->realRet;
    if (!c->active) return;
    if (c->tailSite >= 0) {                            // result of the tail-called function = the port's tail() value
        uint32_t sb = 0;
        if (kA3Site[c->tailSite].st0) {
            __asm { fst dword ptr st0f }
            memcpy(&sb, &st0f, 4);
        }
        if (c->st != ST_PEND) { StatusSkip(c); return; }
        Resume(c, R->eax, sb);
        if (!c->active) return;
    }
    if (c->st == ST_PEND) {
        Differ(c, "exe returned, port still calls %08X (call #%d)", c->pend.fn, c->ncalls);
        return;
    }
    if (c->st != ST_DONE) { StatusSkip(c); return; }
    if (!CheckOverlay(c, "return")) return;
    const A3Fn& D = kA3Fn[c->fn];
    if (D.rk == RK_AL && (R->eax & 0xFF) != (c->ret & 0xFF)) { Differ(c, "return al exe %02X port %02X", R->eax & 0xFF, c->ret & 0xFF); return; }
    if (D.rk == RK_EAX && R->eax != c->ret) { Differ(c, "return eax exe %08X port %08X", R->eax, c->ret); return; }
    Matched(c);
}

// ------------------------------------------------------------------ install: clones, trampolines, entry stubs
uint8_t* g_code;
size_t g_codeCap, g_codeUsed;

uint32_t Crc32(uint32_t crc, const uint8_t* p, size_t n) {
    crc = ~crc;
    while (n--) {
        crc ^= *p++;
        for (int k = 0; k < 8; ++k) crc = (crc & 1) ? 0xEDB88320u ^ (crc >> 1) : crc >> 1;
    }
    return ~crc;
}
const uint8_t* Code(uint32_t va) { return reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(va)); }
int CloneSize(const A3Ins& I) {
    switch (I.kind) {
    case K_JCC: return 6;
    case K_JMP: return 5;
    case K_CALLN: return 5;
    case K_CALLD: case K_TAILD: return 15;
    case K_CALLI: case K_TAILI: return I.len + 10;
    default: return I.len;
    }
}
bool EndsPath(const A3Ins& I) { return I.kind == K_JMP || I.kind == K_RET || I.kind == K_TAILD || I.kind == K_TAILI; }
void Rel32(uint8_t* at, uint32_t target) { const int32_t r = int32_t(target - (U(at) + 4)); memcpy(at, &r, 4); }

// builds the clone of function k at p; returns bytes used, or -1 (logged) when something is unsupported
int BuildClone(int k, uint8_t* p, bool emit) {
    const A3Fn& D = kA3Fn[k];
    uint32_t off[2048];
    if (D.nins > 2048) return -1;
    auto find = [&](uint32_t va) -> int {
        for (int i = 0; i < D.nins; ++i) if (kA3Ins[D.ins0 + i].va == va) return i;
        return -1;
    };
    // pass 1: offsets
    uint32_t pos = 0;
    for (int i = 0; i < D.nins; ++i) {
        const A3Ins& I = kA3Ins[D.ins0 + i];
        off[i] = pos;
        pos += uint32_t(CloneSize(I));
        const bool lastOrGap = i + 1 == D.nins || kA3Ins[D.ins0 + i + 1].va != I.va + I.len;
        if (!EndsPath(I) && lastOrGap) {
            if (find(I.va + I.len) < 0) { Log("a3tasks: %s: fall-through %08X leaves the body", D.name, I.va + I.len); return -1; }
            pos += 5;
        }
    }
    if (!emit) return int(pos);
    const int entry = find(D.va);
    if (entry != 0) { Log("a3tasks: %s: entry is not the first instruction", D.name); return -1; }
    for (int i = 0; i < D.nins; ++i) {
        const A3Ins& I = kA3Ins[D.ins0 + i];
        uint8_t* o = p + off[i];
        const uint8_t* src = Code(I.va);
        switch (I.kind) {
        case K_JCC: {
            int b = 0;
            while (b < I.len && (src[b] == 0x2E || src[b] == 0x3E)) ++b;   // branch hints
            uint8_t cc;
            if ((src[b] & 0xF0) == 0x70) cc = src[b] & 0x0F;
            else if (src[b] == 0x0F && (src[b + 1] & 0xF0) == 0x80) cc = src[b + 1] & 0x0F;
            else { Log("a3tasks: %s: jcc at %08X not decodable", D.name, I.va); return -1; }
            const int t = find(I.target);
            if (t < 0) return -1;
            o[0] = 0x0F; o[1] = uint8_t(0x80 | cc);
            Rel32(o + 2, U(p + off[t]));
            break;
        }
        case K_JMP: {
            const int t = find(I.target);
            if (t < 0) return -1;
            o[0] = 0xE9;
            Rel32(o + 1, U(p + off[t]));
            break;
        }
        case K_CALLN:
            o[0] = 0xE8;
            Rel32(o + 1, I.target);
            break;
        case K_CALLD: case K_TAILD:
            o[0] = 0x68; memcpy(o + 1, &I.target, 4);
            o[5] = 0x68; { const uint32_t s = I.site; memcpy(o + 6, &s, 4); }
            o[10] = 0xE8; Rel32(o + 11, I.kind == K_CALLD ? U(&HubCall) : U(&HubTail));
            break;
        case K_CALLI: case K_TAILI: {
            memcpy(o, src, I.len);
            int b = 0;
            while (b < I.len && o[b] != 0xFF) ++b;
            const int reg = b + 1 < I.len ? (o[b + 1] >> 3) & 7 : -1;
            if (b + 1 >= I.len || reg != (I.kind == K_CALLI ? 2 : 4)) { Log("a3tasks: %s: site %08X not FF /2|/4", D.name, I.va); return -1; }
            o[b + 1] = uint8_t((o[b + 1] & 0xC7) | (6 << 3));            // call/jmp r/m32 -> push r/m32 (same addressing)
            uint8_t* q = o + I.len;
            q[0] = 0x68; { const uint32_t s = I.site; memcpy(q + 1, &s, 4); }
            q[5] = 0xE8; Rel32(q + 6, I.kind == K_CALLI ? U(&HubCall) : U(&HubTail));
            break;
        }
        default:
            memcpy(o, src, I.len);
            break;
        }
        const bool lastOrGap = i + 1 == D.nins || kA3Ins[D.ins0 + i + 1].va != I.va + I.len;
        if (!EndsPath(I) && lastOrGap) {
            uint8_t* j = o + CloneSize(I);
            j[0] = 0xE9;
            Rel32(j + 1, U(p + off[find(I.va + I.len)]));
        }
    }
    return int(pos);
}
// trampoline: the prologue instructions (call rel32 re-encoded) + jmp back
int BuildTramp(int k, uint8_t* p) {
    const A3Fn& D = kA3Fn[k];
    uint32_t done = 0;
    int pos = 0;
    for (int i = 0; i < D.nins && done < D.plen; ++i) {
        const A3Ins& I = kA3Ins[D.ins0 + i];
        if (I.va != D.va + done) return -1;
        const uint8_t* src = Code(I.va);
        if ((I.kind == K_CALLD || I.kind == K_CALLN) && src[0] == 0xE8) {
            p[pos] = 0xE8; Rel32(p + pos + 1, I.target); pos += 5;
        } else if (I.kind == K_COPY) {
            memcpy(p + pos, src, I.len); pos += I.len;
        } else {
            return -1;
        }
        done += I.len;
    }
    p[pos] = 0xE9; Rel32(p + pos + 1, D.va + D.plen); pos += 5;
    return pos;
}

// ------------------------------------------------------------------ report
void ReportLines() {
    long N = 0, D = 0, S = 0, K = 0, O = 0, H = 0, sk[SK_N] = {};
    long gN[kGroups] = {}, gD[kGroups] = {}, gS[kGroups] = {}, gH[kGroups] = {};
    for (int k = 0; k < kFns; ++k) {
        const FnStat& s = g_fs[k];
        const int g = kA3Fn[k].group;
        N += s.compared; D += s.diff; S += s.skipped; K += s.pc53; O += s.other; H += s.hooked;
        gN[g] += s.compared; gD[g] += s.diff; gS[g] += s.skipped; gH[g] += s.hooked;
        for (int j = 0; j < SK_N; ++j) sk[j] += s.skip[j];
    }
    Log("a3tasks: %ld calls, %ld differences, %ld skipped, pc53 %ld, other cw %ld (hooked calls %ld)", N, D, S, K, O, H);
    if (g_replace) {
        long rp = 0, r53 = 0, ef = 0, fa = 0, ch = 0, cd = 0, back = 0;
        for (int k = 0; k < kFns; ++k) {
            const FnStat& s = g_fs[k];
            rp += s.repl; r53 += s.replPc53; ef += s.exeFault; fa += s.faultAfter; ch += s.checks; cd += s.checkDiff;
            back += g_fn[k].repl && g_fn[k].back;
        }
        Log("a3tasks: replace %ld by C++ (pc53 %ld), exe fallback %ld (port fault before effects %ld, after %ld), check %ld differ %ld, "
            "functions back on the exe %ld", rp, r53, ef + O, ef, fa, ch, cd, back);
        if (back) {
            char t[700];
            size_t u = 0;
            t[0] = 0;
            for (int k = 0; k < kFns; ++k)
                if (g_fn[k].repl && g_fn[k].back) u += size_t(_snprintf_s(t + u, sizeof t - u, _TRUNCATE, " %s", kA3Fn[k].name));
            Log("a3tasks: back on the exe:%s", t);
        }
    }
    char t[700];
    size_t u = 0;
    t[0] = 0;
    for (int g = 0; g < kGroups; ++g)
        u += size_t(_snprintf_s(t + u, sizeof t - u, _TRUNCATE, " %s %ld/%ld/%ld/%ld", kGroupName[g], gH[g], gN[g], gD[g], gS[g]));
    Log("a3tasks: groups hooked/compared/diff/skipped:%s", t);
    if (S) {
        u = 0; t[0] = 0;
        for (int j = 0; j < SK_N; ++j)
            if (sk[j]) u += size_t(_snprintf_s(t + u, sizeof t - u, _TRUNCATE, " %s %ld", kSkipName[j], sk[j]));
        Log("a3tasks: skipped by reason:%s", t);
    }
    if (D) {
        u = 0; t[0] = 0;
        for (int k = 0; k < kFns; ++k)
            if (g_fs[k].diff) u += size_t(_snprintf_s(t + u, sizeof t - u, _TRUNCATE, " %s %ld/%ld", kA3Fn[k].name, g_fs[k].diff, g_fs[k].compared));
        Log("a3tasks: differences per function (diff/compared):%s", t);
    }
}
DWORD WINAPI ReportThread(void*) {
    for (;;) {
        Sleep(DWORD(g_reportS) * 1000);
        ReportLines();
    }
}
void __cdecl AtExit() { ReportLines(); }

}  // namespace

// selftest access (MOD\migrate\ai\a3_tasks\adapter32\a3shadow_selftest.cpp)
void TestAllowMutated(bool on) { g_allowMutated = on; }
void TestCounters(long* compared, long* diff, long* skipped, long* hooked) {
    *compared = *diff = *skipped = *hooked = 0;
    for (int k = 0; k < kFns; ++k) { *compared += g_fs[k].compared; *diff += g_fs[k].diff; *skipped += g_fs[k].skipped; *hooked += g_fs[k].hooked; }
}
void TestReset() { memset(g_fs, 0, sizeof g_fs); g_diffLogged = 0; }
void TestReport() { ReportLines(); }
int TestFnCount() { return kFns; }
uint32_t TestFnVa(int k) { return kA3Fn[k].va; }
const char* TestFnName(int k) { return kA3Fn[k].name; }
int TestFnArgs(int k) { return kA3Fn[k].nargs; }
int TestFnRk(int k) { return kA3Fn[k].rk; }
bool TestInstalled(int k) { return g_fn[k].installed; }
// rebuild the clone of k from the current exe bytes (mutation test: same instruction lengths, CRC not checked)
bool TestRebuild(int k) {
    const int n = BuildClone(k, nullptr, false);
    return g_fn[k].clone && n > 0 && BuildClone(k, g_fn[k].clone, true) == n &&
           FlushInstructionCache(GetCurrentProcess(), g_code, g_codeCap);
}
int TestLastSite() { return t_tc ? t_tc->lastSite : -1; }
uint32_t TestSiteVa(int s) { return kA3Site[s].va; }
int TestSitePop(int s) { return kA3Site[s].pop; }
int TestSiteCount() { return int(sizeof kA3Site / sizeof kA3Site[0]); }
int TestSiteFn(int s) { return kA3Site[s].fn; }
int TestSiteSt0(int s) { return kA3Site[s].st0; }
int TestSiteNargs(int s) { return kA3Site[s].nargs; }
int TestSiteTail(int s) { return kA3Site[s].tail; }
uint32_t TestSiteTarget(int s) {   // direct target of the site (0 = indirect)
    for (const A3Ins& I : kA3Ins) if (I.site == s && (I.kind == K_CALLD || I.kind == K_TAILD)) return I.target;
    return 0;
}
void TestFnSpan(int k, uint32_t* lo, uint32_t* hi) {   // byte span of the body instructions
    const A3Fn& F = kA3Fn[k];
    *lo = 0xFFFFFFFFu; *hi = 0;
    for (int i = 0; i < F.nins; ++i) { const A3Ins& I = kA3Ins[F.ins0 + i]; if (I.va < *lo) *lo = I.va; if (I.va + I.len > *hi) *hi = I.va + I.len; }
}
bool TestInBody(int k, uint32_t va) {   // va inside function k (body instructions, any byte)
    const A3Fn& F = kA3Fn[k];
    for (int i = 0; i < F.nins; ++i) { const A3Ins& I = kA3Ins[F.ins0 + i]; if (va >= I.va && va < I.va + I.len) return true; }
    return false;
}
int TestInsLen(uint32_t va) { for (const A3Ins& I : kA3Ins) if (I.va == va) return I.len; return 0; }
int TestSiteAtRet(uint32_t ret) {   // site whose call instruction ends at ret (reference run, unhooked exe)
    for (const A3Ins& I : kA3Ins) if (I.va + I.len == ret && I.site != 0xFFFF) return I.site;
    return -1;
}
void TestSetReplace(bool on, long checkEvery) {
    g_replace = on;
    g_checkEvery = checkEvery;
    for (int k = 0; k < kFns; ++k) { g_fn[k].repl = on && g_fn[k].installed && g_rport[k] != nullptr; g_fn[k].back = 0; }
}
bool TestBack(int k) { return g_fn[k].back != 0; }
void TestClearBack(int k) { g_fn[k].back = 0; }
void TestReplCounters(long* repl, long* exeFb, long* faultAfter, long* checks, long* checkDiff) {
    *repl = *exeFb = *faultAfter = *checks = *checkDiff = 0;
    for (int k = 0; k < kFns; ++k) {
        *repl += g_fs[k].repl; *exeFb += g_fs[k].exeFault; *faultAfter += g_fs[k].faultAfter; *checks += g_fs[k].checks; *checkDiff += g_fs[k].checkDiff;
    }
}
bool TestIsLocal(uint32_t a) { return t_ra && a >= U(t_ra->buf) && a < U(t_ra->buf) + kRArena; }
void TestResetThread() { if (t_ra) t_ra->pos = 0; if (t_tc) { for (Ctx& c : t_tc->ctx) c.used = false; t_tc->depth = 0; t_tc->nhub = 0; } }
uint32_t TestFnNative(int k, int i) {   // i-th native call target of k (CRT helpers the test runs for real), 0 = none
    const A3Fn& D = kA3Fn[k];
    for (int j = 0; j < D.nins; ++j) if (kA3Ins[D.ins0 + j].kind == K_CALLN && i-- == 0) return kA3Ins[D.ins0 + j].target;
    return 0;
}

void Install() {
    char mode[32];
    IniString("a3tasks", "mode", "shadow", mode, sizeof mode);
    g_replace = IniInt("a3tasks", "replace", 0) != 0 || _stricmp(mode, "replace") == 0;
    if (!g_replace && _stricmp(mode, "shadow") != 0) Log("a3tasks: mode=%s is not supported (shadow / replace): shadow used", mode);
    g_checkEvery = IniInt("a3tasks", "check_every", 64);
    if (g_checkEvery < 0) g_checkEvery = 0;
    g_reportS = IniInt("a3tasks", "report_s", 60);
    if (g_reportS < 5) g_reportS = 5;
    g_every = IniInt("a3tasks", "every", 4);
    if (g_every < 1) g_every = 1;
    bool groupOn[kGroups];
    long groupEvery[kGroups];
    for (int g = 0; g < kGroups; ++g) {
        groupOn[g] = IniInt("a3tasks", kGroupName[g], 1) != 0;
        char key[32];
        _snprintf_s(key, sizeof key, _TRUNCATE, "every_%s", kGroupName[g]);
        groupEvery[g] = IniInt("a3tasks", key, int(g_every));
        if (groupEvery[g] < 1) groupEvery[g] = 1;
    }
    // ports by fid
    for (int k = 0; k < kFns; ++k) {
        g_port[k] = nullptr;
        g_rport[k] = nullptr;
        for (const PortEnt& e : kPorts) if (e.fid == kA3Fn[k].va) g_port[k] = e.f;
        for (const RPortEnt& e : kRPorts) if (e.fid == kA3Fn[k].va) g_rport[k] = e.f;
    }
    // code buffer: clones + trampolines + stubs
    size_t need = 0;
    for (int k = 0; k < kFns; ++k) {
        const int n = BuildClone(k, nullptr, false);
        need += size_t(n > 0 ? n : 0) + 64 + 16 + 32 + 16;
    }
    g_codeCap = (need + 0xFFF) & ~size_t(0xFFF);
    g_code = static_cast<uint8_t*>(VirtualAlloc(nullptr, g_codeCap, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!g_code) { Log("a3tasks: code alloc failed - NOT installed"); return; }
    int ok = 0;
    for (int k = 0; k < kFns; ++k) {
        const A3Fn& D = kA3Fn[k];
        FnRt& F = g_fn[k];
        F.installed = false;
        if (!g_port[k]) { Log("a3tasks: %s: no port - NOT installed", D.name); continue; }
        uint32_t crc = 0;
        for (int i = 0; i < D.nins; ++i) crc = Crc32(crc, Code(kA3Ins[D.ins0 + i].va), kA3Ins[D.ins0 + i].len);
        if (crc != D.crc && !g_allowMutated) {
            Log("a3tasks: %s: exe bytes differ from bsp_vanilla.exe (crc %08X, want %08X) - NOT installed", D.name, crc, D.crc);
            continue;
        }
        uint8_t* clone = g_code + g_codeUsed;
        const int n = BuildClone(k, nullptr, false);
        if (n <= 0 || BuildClone(k, clone, true) != n) { Log("a3tasks: %s: clone not built - NOT installed", D.name); continue; }
        g_codeUsed += (size_t(n) + 15) & ~size_t(15);
        uint8_t* tr = g_code + g_codeUsed;
        const int tn = BuildTramp(k, tr);
        if (tn <= 0) { Log("a3tasks: %s: trampoline not built - NOT installed", D.name); continue; }
        g_codeUsed += (size_t(tn) + 15) & ~size_t(15);
        uint8_t* st = g_code + g_codeUsed;
        st[0] = 0x68; { const uint32_t kk = uint32_t(k); memcpy(st + 1, &kk, 4); }
        st[5] = 0xE9; Rel32(st + 6, U(&EntryCommon));
        g_codeUsed += 16;
        uint8_t* rs = g_code + g_codeUsed;            // replace: return to the caller with RET n
        if (D.retn) { rs[0] = 0xC2; rs[1] = uint8_t(D.retn); rs[2] = 0; } else { rs[0] = 0xC3; }
        g_codeUsed += 16;
        F.clone = clone; F.tramp = tr; F.stub = st; F.retStub = rs;
        F.on = groupOn[D.group];
        F.every = groupEvery[D.group];
        F.back = 0;
        // replace needs the RMem port, and every tail jump must pop what the function pops (the thunk uses RET retn)
        bool tailOk = true;
        for (const A3Site& S : kA3Site) if (S.fn == k && S.tail && S.pop != D.retn) tailOk = false;
        F.repl = g_replace && F.on && g_rport[k] && tailOk;
        if (g_replace && F.on && !F.repl) Log("a3tasks: %s: replace not possible (%s) - shadow only", D.name, tailOk ? "no port" : "tail pop");
        FlushInstructionCache(GetCurrentProcess(), g_code, g_codeCap);
        uint8_t orig[5];
        memcpy(orig, Code(D.va), 5);
        char name[64];
        _snprintf_s(name, sizeof name, _TRUNCATE, "a3tasks %s", D.name);
        if (!HookJmpCounted(name, D.va, orig, 5, st, &g_fs[k].hooked)) continue;
        F.installed = true;
        ++ok;
    }
    static bool threadOn;
    if (!threadOn) {
        threadOn = true;
        if (HANDLE h = CreateThread(nullptr, 0, &ReportThread, nullptr, 0, nullptr)) CloseHandle(h);
        atexit(&AtExit);
    }
    int nrep = 0;
    for (int k = 0; k < kFns; ++k) nrep += g_fn[k].installed && g_fn[k].repl;
    if (g_replace)
        Log("a3tasks: A3 pilot task replace on, %d of %d functions by C++ (check_every %ld; groups divebomb %d torpedo %d dogfight %d "
            "takeoff %d moveto %d attack %d; code %u bytes)", nrep, kFns, g_checkEvery, int(groupOn[0]), int(groupOn[1]), int(groupOn[2]),
            int(groupOn[3]), int(groupOn[4]), int(groupOn[5]), unsigned(g_codeUsed));
    if (!g_replace || nrep < ok) Log("a3tasks: A3 pilot task shadow on, %d of %d functions hooked (every %ld; groups divebomb %d torpedo %d dogfight %d takeoff %d "
        "moveto %d attack %d; code %u bytes)", ok, kFns, g_every, int(groupOn[0]), int(groupOn[1]), int(groupOn[2]), int(groupOn[3]),
        int(groupOn[4]), int(groupOn[5]), unsigned(g_codeUsed));
}

}  // namespace ultra::a3tasks
