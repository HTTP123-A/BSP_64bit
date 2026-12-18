// vdclass_replace.cpp - B10 [vdclass] replace=1: the DeviceClass table is built by C++ instead of 0x443090
// (claude2 b10_class_replace, 09/12/2026). CHUA THU trong game.
//
// 0x443090 ResolveFromLua (ECX = id, DL = retain; ret; callers 443491 / 9614F9 / 961591 read EAX only):
//   entry jmp -> vdr_Entry (naked): saves EFLAGS, GPRs, XMM0-7, x87 (fnsave, then fldcw of the game's own control
//   word so the C++ and the exe helpers run at the thread's precision), calls vdr_EntryC, restores everything and
//   "ret"s into one of:
//     - the trampoline (original 8 bytes + jmp 443098): the exe builds the class (fallback, cached ids, verify)
//     - vdr_RetStub (ret): replaced, EAX = the class built by the plan (or 0 for an unknown Type)
//   For a fresh id: (1) read DeviceClass[id] from the Lua heap without calling Lua (vdr_walk.h), (2) plan it with
//   the C++ reader (vdr_core.h), (3) run the plan, which calls the exe's own helpers in the exe's order
//   (vdr_exec.cpp). Every fallback reason is decided in (1)-(2), before any side effect.
//   Cached ids (registry slot set) always go to the exe: same pointer, same InterlockedIncrement.
//   Precision: PC24 (device thread) and PC53 (workers) are reproduced (X87Div); any other PC -> exe.
// verify_every=N (N > 0): every Nth fresh resolve is NOT replaced; the exe builds it and at its exit the descriptor
//   memory is compared with the plan (every store, string, vector length, id, registry slot; host handles are
//   not predictable and are skipped). Passive: reads only (SEH).
//
// ini [vdclass]: enabled=1 replace=1 (main.cpp calls InstallReplace instead of the capture Install),
//   verify_every=0, report_s=60, log_fallback=10 (first N fallback lines), log_diff=10.
// Log every report_s while something happened (shadow_all.ps1 format):
//   "vdclass: N calls, D differences, S skipped, pc53 K, other cw O (replace: R replaced, U null, F fallback,
//    H cached, V verified, E exec errors)"
// Hook regex: "vdclass: replace on"; calls regex: "vdclass: (\d+) calls"; bad regex: "vdclass: (DIFF|EXEC ERROR)|replace OFF".
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "ultra.h"
#include "safe_probe.h"

#include <cstdio>
#include <cstring>
#include <memory>
#include <new>
#include <string>
#include <vector>

#include "vdr_core.h"
#include "vdr_walk.h"
#include "vdc_r64.h"   // [vdclass] remote64=1: vdr::BuildPlan on the 64-bit worker (logic-64 09/12)

extern "C" uint32_t __cdecl vdx_Run(const uint8_t* plan, uint32_t size, uint32_t* result);   // vdr_exec.cpp

namespace ultra::vdclass {
namespace {
static_assert(sizeof(void*) == 4, "vdclass replace hooks exe code: 32-bit DLL only");

const uint8_t kOrigResolve[8] = {0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00};   // push -1; mov eax, fs:[0]
// exe addresses as variables only so that test\vdr_selftest.cpp can run the real hook on synthetic memory
uint32_t g_registryPtr = ::game::exe::var::data::data_E17BF4;   // DeviceClass registry pointer
uint32_t g_worldPtr = ::game::exe::var::theGame;      // world (L = [world + 1A10h])

struct SehMem {
    static bool Copy(void* dst, uint32_t src, uint32_t n) {
        if (!n) return true;
        if (src < 0x10000) return false;
        bool ok;
        ++ultra::t_safeProbe;
        __try { memcpy(dst, reinterpret_cast<const void*>(uintptr_t(src)), n); ok = true; }
        __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; }
        --ultra::t_safeProbe;
        return ok;
    }
};
uint32_t RU(uint32_t a, bool* ok) { uint32_t v = 0; if (!SehMem::Copy(&v, a, 4)) *ok = false; return v; }

struct Regs { uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax, eflags, word; };   // pushad + pushfd + target word
constexpr int kSave = 236;   // XMM0-7 (128) + fnsave (108) below Regs
uint16_t SavedCw(const Regs* r) { uint16_t cw; memcpy(&cw, reinterpret_cast<const uint8_t*>(r) - kSave + 128, 2); return cw; }

uint8_t* g_tramp;
volatile long g_on;   // 0 after an exec error: everything goes to the exe
volatile long g_calls, g_diffs, g_skipped, g_pc53, g_other, g_replaced, g_null, g_fallback, g_cached, g_verified,
    g_execErr, g_fresh;
int g_verifyEvery, g_logFallback, g_logDiff;
volatile long g_fallbackLogged, g_diffLogged;

// fallback reasons (counted by text; the planner's reasons are a short fixed set)
struct Reason { char text[96]; volatile long n; };
Reason g_reasons[24];
CRITICAL_SECTION g_cs;
void CountReason(const char* why, int32_t id) {
    EnterCriticalSection(&g_cs);
    int i = 0;
    for (; i < 24 && g_reasons[i].text[0]; ++i)
        if (!strncmp(g_reasons[i].text, why, sizeof g_reasons[i].text - 1)) break;
    if (i < 24) {
        if (!g_reasons[i].text[0]) strncpy_s(g_reasons[i].text, why, _TRUNCATE);
        ++g_reasons[i].n;
    }
    LeaveCriticalSection(&g_cs);
    if (_InterlockedIncrement(&g_fallbackLogged) <= g_logFallback) Log("vdclass: fallback id %d: %s", int(id), why);
}

// ------------------------------------------------------------------ verify: compare the exe's descriptor with the plan
struct VFrame { uint32_t slot, realRet; int32_t id; std::vector<uint8_t>* plan; };
struct TFrames { int n; VFrame f[16]; };
TFrames& Frames() { thread_local TFrames t; return t; }
void vdr_ExitThunk();

void Diff(int32_t id, const char* what, uint32_t off, uint32_t exeV, uint32_t planV) {
    _InterlockedIncrement(&g_diffs);
    if (_InterlockedIncrement(&g_diffLogged) <= g_logDiff)
        Log("vdclass: DIFF id %d: %s +%X exe %08X plan %08X", int(id), what, unsigned(off), unsigned(exeV), unsigned(planV));
}

void VerifyPlan(int32_t id, const std::vector<uint8_t>& plan, uint32_t eax) {
    const uint8_t* p = plan.data();
    uint32_t nops, strAt;
    memcpy(&nops, p + 8, 4);
    memcpy(&strAt, p + 16, 4);
    const char* pool = reinterpret_cast<const char*>(p + strAt);
    bool ok = true;
    uint32_t elem = 0, nsec = 0, nfake = 0, nbul = 0, diffs = 0;
    const auto chk = [&](const char* what, uint32_t off, uint32_t a, uint32_t b) { if (a != b) { Diff(id, what, off, a, b); ++diffs; } };
    for (uint32_t i = 0; i < nops; ++i) {
        const uint8_t* q = p + vdr::kHeader + i * vdr::kOpSize;
        const uint8_t op = q[0], base = q[1];
        uint16_t off;
        uint32_t a, b;
        memcpy(&off, q + 2, 2);
        memcpy(&a, q + 4, 4);
        memcpy(&b, q + 8, 4);
        const uint32_t at = (base == vdr::BASE_ELEM ? elem : eax) + off;
        switch (op) {
        case vdr::OP_RETNULL: chk("null class", 0, eax, 0); return;
        case vdr::OP_NEW:
            if (!eax) { chk("class", 0, 0, 1); return; }
            break;
        case vdr::OP_W32: chk(base ? "elem" : "class", off, RU(at, &ok), a); break;
        case vdr::OP_W8: chk(base ? "elem byte" : "class byte", off, RU(at, &ok) & 0xFF, a); break;
        case vdr::OP_STRDUP: {
            const uint32_t s = RU(at, &ok);
            if (a == vdr::kNoStr || !s) { chk("Name ptr null", off, s ? 1 : 0, a == vdr::kNoStr ? 0 : 1); break; }
            const size_t n = strlen(pool + a);
            std::vector<char> t(n + 1);
            if (!SehMem::Copy(t.data(), s, uint32_t(n + 1)) || memcmp(t.data(), pool + a, n + 1)) chk("Name", off, 1, 0);
            break;
        }
        case vdr::OP_NSSET: {
            const uint32_t len = RU(at, &ok), s = RU(at + 4, &ok);
            chk("NativeString len", off, len, b);
            if (len == b && b) {
                std::vector<char> t(b);
                if (!SehMem::Copy(t.data(), s, b) || memcmp(t.data(), pool + a, b)) chk("NativeString text", off, 1, 0);
            }
            break;
        }
        case vdr::OP_SECPUSH: elem = RU(eax + 0x1C, &ok) + 0x30 * nsec++; break;
        case vdr::OP_FAKEPUSH: elem = RU(eax + 0x0C, &ok) + 0x10 * nfake++; break;
        case vdr::OP_BULPUSH: elem = RU(eax + 0x74, &ok) + 0x48 * nbul++; break;
        case vdr::OP_PUBLISH: {
            chk("id", 0x6C, RU(eax + 0x6C, &ok), a);
            const uint32_t reg = RU(g_registryPtr, &ok), data = RU(reg + 4, &ok);
            chk("registry slot", 0, RU(data + 4 * a, &ok), eax);
            break;
        }
        default: break;   // SETGOT (Lua side), host handles (not predictable)
        }
        if (!ok) { _InterlockedIncrement(&g_skipped); return; }
    }
    if (eax) {
        chk("sections", 0x1C, (RU(eax + 0x20, &ok) - RU(eax + 0x1C, &ok)) / 0x30, nsec);
        chk("fake explosions", 0x0C, RU(eax + 0x0C, &ok) ? (RU(eax + 0x10, &ok) - RU(eax + 0x0C, &ok)) / 0x10 : 0, nfake);
        chk("bullets", 0x78, RU(eax + 0x78, &ok), nbul);
    }
    if (ok) _InterlockedIncrement(&g_verified);
}

void __cdecl vdr_ExitC(Regs* r) {
    const uint32_t slot = uint32_t(uintptr_t(&r->word));   // = where the return address was (the thunk's push lands there)
    TFrames& T = Frames();
    int i = T.n - 1;
    while (i >= 0 && T.f[i].slot != slot) --i;
    if (i < 0) { r->word = 0; Log("vdclass: verify frame lost - the game will crash"); return; }   // cannot happen
    const VFrame f = T.f[i];
    T.n = i;
    r->word = f.realRet;
    VerifyPlan(f.id, *f.plan, r->eax);
    delete f.plan;
}

// ------------------------------------------------------------------ entry
void vdr_RetStub();
void __cdecl vdr_EntryC(Regs* r) {
    r->word = uint32_t(uintptr_t(g_tramp));   // default: the exe runs
    _InterlockedIncrement(&g_calls);
    const uint16_t cw = SavedCw(r);
    const unsigned pc = (cw >> 8) & 3;
    if (pc == 2) _InterlockedIncrement(&g_pc53);
    else if (pc != 0) { _InterlockedIncrement(&g_other); _InterlockedIncrement(&g_skipped); return; }
    if (!g_on) { _InterlockedIncrement(&g_skipped); return; }
    const int32_t id = int32_t(r->ecx);
    const bool retain = (r->edx & 0xFF) != 0;
    bool ok = true;
    const uint32_t reg = RU(g_registryPtr, &ok);
    if (ok && reg && id >= 0) {   // cached: the exe returns the same pointer (and adds the reference for DL)
        const uint32_t data = RU(reg + 4, &ok), count = RU(reg + 8, &ok);
        if (ok && int32_t(id) < int32_t(count) && data && RU(data + 4 * uint32_t(id), &ok) && ok) { _InterlockedIncrement(&g_cached); return; }
    }
    if (!ok) { _InterlockedIncrement(&g_fallback); CountReason("registry not readable", id); return; }
    std::unique_ptr<std::vector<uint8_t>> plan;
    try {
        std::vector<uint8_t> row;
        bool meta = false;
        const vdr::RowStatus st = vdr::SerializeRow<SehMem>(vdr::GameLuaState<SehMem>(g_worldPtr), id, row, &meta);
        if (st != vdr::ROW_OK) {
            static const char* const kSt[] = {"ok", "no lua_State", "no globals table", "no DeviceClass table",
                                              "row unreadable / limits", "DeviceClass[id] is nil"};
            _InterlockedIncrement(&g_fallback);
            CountReason(kSt[st < 6 ? st : 4], id);
            return;
        }
        vdr::PlanResult pr;
        int rv = 0;   // logic-64 09/12: [vdclass] remote64=1 -> the 64-bit worker plans it; false = the local planner
        if (::ultra::vdc64::Plan(row, id, retain, pc == 0, rv, pr.why, pr.plan))
            pr.verdict = rv == 0 ? vdr::Verdict::Ok : rv == 1 ? vdr::Verdict::Null : vdr::Verdict::Fallback;
        else
            pr = vdr::BuildPlan(row.data(), row.size(), id, retain);
        if (pr.verdict == vdr::Verdict::Fallback) {
            _InterlockedIncrement(&g_fallback);
            CountReason(pr.why.c_str(), id);
            return;
        }
        plan = std::make_unique<std::vector<uint8_t>>(std::move(pr.plan));
    } catch (const std::bad_alloc&) {
        _InterlockedIncrement(&g_fallback);
        CountReason("out of memory in the planner", id);
        return;
    }
    const long fresh = _InterlockedIncrement(&g_fresh);
    if (g_verifyEvery > 0 && fresh % g_verifyEvery == 0) {   // the exe builds this one; compare at its exit
        TFrames& T = Frames();
        uint32_t* st = reinterpret_cast<uint32_t*>(&r->word + 1);   // [0] = return address of 0x443090
        if (T.n < 16) {
            T.f[T.n++] = VFrame{uint32_t(uintptr_t(st)), st[0], id, plan.release()};   // key: the return address slot
            st[0] = uint32_t(uintptr_t(&vdr_ExitThunk));
        } else {
            _InterlockedIncrement(&g_skipped);
        }
        return;
    }
    uint32_t result = 0;
    const uint32_t ex = vdx_Run(plan->data(), uint32_t(plan->size()), &result);
    if (ex == vdr::EX_BADPLAN) {   // rejected before the first exe call: the exe can still do it
        _InterlockedIncrement(&g_fallback);
        CountReason("executor rejected the plan", id);
        return;
    }
    if (ex != vdr::EX_OK) {   // stopped half way (the exe would have failed at the same place): no fallback possible
        _InterlockedIncrement(&g_execErr);
        _InterlockedExchange(&g_on, 0);
        Log("vdclass: EXEC ERROR %u id %d - replace OFF for the rest of the session (CHUA THU)", unsigned(ex), int(id));
    }
    if (result) _InterlockedIncrement(&g_replaced);
    else _InterlockedIncrement(&g_null);
    r->eax = result;
    r->word = uint32_t(uintptr_t(&vdr_RetStub));
}

#define VDR_SAVE                                       \
    __asm pushfd                                       \
    __asm pushad                                       \
    __asm sub esp, 236                                 \
    __asm movups xmmword ptr [esp], xmm0               \
    __asm movups xmmword ptr [esp + 16], xmm1          \
    __asm movups xmmword ptr [esp + 32], xmm2          \
    __asm movups xmmword ptr [esp + 48], xmm3          \
    __asm movups xmmword ptr [esp + 64], xmm4          \
    __asm movups xmmword ptr [esp + 80], xmm5          \
    __asm movups xmmword ptr [esp + 96], xmm6          \
    __asm movups xmmword ptr [esp + 112], xmm7         \
    __asm fnsave [esp + 128]                           \
    __asm fldcw word ptr [esp + 128]                   \
    __asm lea eax, [esp + 236]                         \
    __asm push eax
#define VDR_RESTORE                                    \
    __asm add esp, 4                                   \
    __asm frstor [esp + 128]                           \
    __asm movups xmm0, xmmword ptr [esp]               \
    __asm movups xmm1, xmmword ptr [esp + 16]          \
    __asm movups xmm2, xmmword ptr [esp + 32]          \
    __asm movups xmm3, xmmword ptr [esp + 48]          \
    __asm movups xmm4, xmmword ptr [esp + 64]          \
    __asm movups xmm5, xmmword ptr [esp + 80]          \
    __asm movups xmm6, xmmword ptr [esp + 96]          \
    __asm movups xmm7, xmmword ptr [esp + 112]         \
    __asm add esp, 236                                 \
    __asm popad                                        \
    __asm popfd

// [esp] = return address of 0x443090 (reached by the jmp at 0x443090)
__declspec(naked) void vdr_Entry() {
    __asm {
        push 0                  // target word: trampoline (exe) or vdr_RetStub (replaced)
        VDR_SAVE
        call vdr_EntryC
        VDR_RESTORE
        ret                     // pops the target word
    }
}
__declspec(naked) void vdr_RetStub() {
    __asm ret                   // back to the caller of 0x443090 with EAX = the class
}
__declspec(naked) void vdr_ExitThunk() {
    __asm {
        push eax                // target word = the real return address (set by vdr_ExitC)
        VDR_SAVE
        call vdr_ExitC
        VDR_RESTORE
        ret
    }
}

// COMP line (MOD\native\COMP_LINE.md, claude2 comp_lines 09/12): reporter thread / exit, reads the counters only.
//   calls = classes built by the C++ plan (incl. a null result for an unknown Type, as the exe returns),
//   fallback = fresh ids the exe built (planner / registry / executor fallback) + skipped (other x87 CW, replace off,
//   verify frame full / descriptor unreadable); cached ids go to the exe by design and are not counted;
//   bad = verify differences + exec errors; mode off after an exec error
void Comp(ultra::CompStats& s) {
    s.calls = g_replaced + g_null;
    s.fallback = g_fallback + g_skipped;
    s.bad = g_diffs + g_execErr;
    s.mode = g_on ? "replace" : "off";
    if (g_on && ::ultra::vdc64::On()) {   // remote64: calls = plans made by the worker, fallback += planned locally
        long long rem = 0, loc = 0;
        ::ultra::vdc64::Counters(rem, loc);
        s.calls = rem; s.fallback += loc; s.mode = "remote64";
    }
}

long g_reportS = 60;
DWORD WINAPI ReportThread(void*) {
    long last = -1;
    for (;;) {
        Sleep(DWORD(g_reportS) * 1000);
        const long c = g_calls;
        if (c == last) continue;
        last = c;
        Log("vdclass: %ld calls, %ld differences, %ld skipped, pc53 %ld, other cw %ld (replace: %ld replaced, %ld null, "
            "%ld fallback, %ld cached, %ld verified, %ld exec errors%s)", g_calls, g_diffs, g_skipped, g_pc53, g_other,
            g_replaced, g_null, g_fallback, g_cached, g_verified, g_execErr, g_on ? "" : ", replace OFF");
        EnterCriticalSection(&g_cs);
        for (const Reason& x : g_reasons)
            if (x.text[0]) Log("vdclass:   fallback %ld x %s", x.n, x.text);
        LeaveCriticalSection(&g_cs);
        ::ultra::vdc64::Report();
    }
}
bool InstallAt(uintptr_t at) {   // trampoline (original 8 bytes + jmp at+8), then the entry jmp
    uint8_t* t = static_cast<uint8_t*>(VirtualAlloc(nullptr, 64, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!t) { Log("vdclass: VirtualAlloc failed - replace NOT installed"); return false; }
    memcpy(t, kOrigResolve, sizeof kOrigResolve);   // position independent prologue
    t[8] = 0xE9;
    const int32_t rel = int32_t((at + 8) - (uintptr_t(t) + 13));
    memcpy(t + 9, &rel, 4);
    FlushInstructionCache(GetCurrentProcess(), t, 64);
    g_tramp = t;
    g_on = 1;
    if (!HookJmpCounted("vdclass replace 443090", at, kOrigResolve, sizeof kOrigResolve, reinterpret_cast<const void*>(&vdr_Entry), &g_calls)) {
        Log("vdclass: 443090 bytes differ - replace NOT installed");
        return false;
    }
    return true;
}
}  // namespace

void InstallReplace() {
    InitializeCriticalSection(&g_cs);
    g_reportS = IniInt("vdclass", "report_s", 60);
    if (g_reportS < 5) g_reportS = 5;
    g_verifyEvery = IniInt("vdclass", "verify_every", 0);
    g_logFallback = IniInt("vdclass", "log_fallback", 10);
    g_logDiff = IniInt("vdclass", "log_diff", 10);
    if (!InstallAt(vdr::exe::Resolve)) return;
    ::ultra::vdc64::Init();
    ultra::CompRegister("vdclass", ::ultra::vdc64::On() ? "remote64" : "replace", &Comp);
    CloseHandle(CreateThread(nullptr, 0, &ReportThread, nullptr, 0, nullptr));
    Log("vdclass: replace on (443090 -> C++ plan + exe helpers), verify_every %d (CHUA THU)", g_verifyEvery);
}

}  // namespace ultra::vdclass
