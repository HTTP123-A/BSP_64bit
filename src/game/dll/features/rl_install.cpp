extern "C" { extern volatile long rl32_calls[]; }
// rl_install.cpp (claude3 g5_install_rest_lift_1212, 12/12): installs the rest_lift machine lift (modules/rest_lift: 100 sites
// carved out of render_rest's leftovers, all group g0 = bit 1; mkgame32 layer src/rl_game32.cpp + rl_game32_g0.cpp, stubs
// rl32_l_<va>). Same recipe as render_rest_install.cpp: [rest_lift] keys go to rl32_set_option; rl32_want(i) picks the sites
// (replace=0 = none); HookJmp(va, prolog, n, rl32_entry(i)) checks the original bytes and adds the register-keeping thunk
// when [hook] preserve_regs=1 (19 rest_lift VAs are in keepregs.inc). Trampolines (RL32_TRAMP_OK: all 100) feed the lift's
// out-of-stack fallback; a site whose trampoline cannot be built is not hooked (render_rest rule).
// API = the CURRENT render_rest mkgame32 template renamed rr32 -> rl32 (needs rl32_depth, like rr32_depth). The rl_game32.cpp
// in modules/rest_lift/src of 12/12 predates it (no rl32_depth / rl32_pop_hook): regenerate it before linking this file.
// Pop check (e.popchk): reported by the lifted env itself through bsp_lift_pop_hook (defined + statically set in
// render_rest_install.cpp, module letter 'L', log RRPOP [L], counted in rr_pop_bad). Not defined here, not set here.
// Extra gates (agents/claude3/g5_install_rest_lift_1212/install/audit_rl.py -> rl_gate.inc, rules of tools/check_fx_sites.py
// on out/game/bsp_hybrid.exe 70602C3A): SEH-frame prologues (26) need [rest_lift] seh=1; rows hookcheck cannot verify
// (0x9013D0 reads edx on entry, 0x9A9D90 / 0x9B3770 indirect jumps) are never installed.
// Owned by other sections (conflicts.tsv; they would refuse or be refused by the original-byte check):
//   0x9AAFA0 / 0x9CC690 = [a3tasks] kA3Fn dogfight_rule_9AAFA0 / strafe_rule_9CC690 (CRC-checked clones; a3tasks installs
//     LATER in main.cpp and is on in kReplaceAll + out/game ini; game logs show both hooked) -> skipped while [a3tasks] enabled=1.
// Held back: 0xC0DC9A (CRT _seh_longjmp_unwind4: sets ebp from the jmp_buf and calls __local_unwind4, whose __finally
//   handlers need that ebp; the lifted e.call does not pass ebp, and longjmp never returns through the private stack).
// [rest_lift] replace=1 (default 0), groups=0x1, sites=, exclude= (hex VA lists), fail_break=0, seh=0. CHUA THU in game.
#include "../ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>

extern "C" {
struct Rl32Site {   // = modules/rest_lift/src/rl_game32.cpp
    int idx; uint32_t va; char conv; uint8_t pop; uint8_t group; uint8_t flags;
    void* lift_entry; void* hand_entry; const char* name; const char* why; uint8_t n; uint8_t prolog[16];
};
extern const Rl32Site rl32_sites[];
extern const int rl32_nsites;
extern void* rl32_orig[];
extern void(__cdecl* rl32_fail_hook)(int site, uint32_t va, uint32_t got, uint32_t want);
void* rl32_entry(int i);
int rl32_want(int i);
int rl32_set_option(const char* key, const char* val);
void rl32_stats(long long* calls, long long* esp_bad, long long* fallback);
int rl32_depth(uint32_t* va);   // current mkgame32 template: lifted rest_lift frames on this thread + innermost VA
}

namespace ultra::restlift {
namespace {
#include "rl_gate.inc"   // kRlSeh[], kRlNoHook[] (generated)
constexpr uint8_t kTrampOk = 2, kHasLift = 8;   // RL32_TRAMP_OK, RL32_HAS_LIFT
const uint32_t kRlA3Owned[] = {0x9AAFA0, 0x9CC690};   // [a3tasks] dogfight_rule_9AAFA0 / strafe_rule_9CC690
const uint32_t kRlHold[] = {0xC0DC9A,                 // CRT _seh_longjmp_unwind4 (see top)
                            0xB748E0};               // NativeGeneratedModel_Render: harness n=200 on the laptop 1/200 ret differs
                                                     // (seed 125, not reproduced on main) - held until checked (claude3 g5 12/12)
bool In(const uint32_t* a, size_t n, uint32_t v) { for (size_t i = 0; i < n; i++) if (a[i] == v) return true; return false; }
volatile LONG g_ok, g_tramp;
volatile LONG g_espLogs;
volatile LONG g_ehInside, g_ehLogs;

// First chance, before any frame handler: an exception raised while lifted rest_lift code is on this thread's stack
// unwinds through functions whose EH frame the lifter dropped (seh=1 sites). Count it; the gate wants 0.
LONG CALLBACK RlEhWatch(EXCEPTION_POINTERS* x) {
    uint32_t va = 0;
    if (rl32_depth(&va) <= 0) return EXCEPTION_CONTINUE_SEARCH;
    const DWORD code = x->ExceptionRecord->ExceptionCode;
    switch (code) {
    case 0x406D1388:            // MSVC thread name
    case DBG_PRINTEXCEPTION_C:  // OutputDebugStringA
    case 0x4001000A:            // OutputDebugStringW
    case EXCEPTION_BREAKPOINT:
    case EXCEPTION_SINGLE_STEP:
        return EXCEPTION_CONTINUE_SEARCH;
    }
    InterlockedIncrement(&g_ehInside);
    if (InterlockedIncrement(&g_ehLogs) <= 20)
        Log("RLEH exception %08X at eip %08X under lifted rest_lift %08X (depth %d) - its EH frame is elided",
            code, static_cast<unsigned>(x->ContextRecord->Eip), va, rl32_depth(nullptr));
    return EXCEPTION_CONTINUE_SEARCH;
}

void __cdecl LogRlEsp(int site, uint32_t va, uint32_t got, uint32_t want) {
    if (InterlockedIncrement(&g_espLogs) <= 20)
        Log("RLESP site=%d va=%08X esp got=%08X want=%08X", site, va, got, want);
}
uint8_t* g_pool; size_t g_poolUsed;
void* Trampoline(const uint8_t* bytes, size_t len, uintptr_t cont) {   // whole original prologue + jmp back (TRAMP_OK = position independent)
    if (!g_pool) {
        g_pool = static_cast<uint8_t*>(VirtualAlloc(nullptr, size_t(rl32_nsites) * 32, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        if (!g_pool) return nullptr;
    }
    if (g_poolUsed + 32 > size_t(rl32_nsites) * 32 || len > 16) return nullptr;
    uint8_t* t = g_pool + g_poolUsed; g_poolUsed += 32;
    memcpy(t, bytes, len);
    // These three lab entries end their overwritten span with a relative transfer.
    const uintptr_t entry = cont - len;
    if (entry == 0x700B10 || entry == 0x74D000) {
        int32_t original;
        memcpy(&original, bytes + len - 4, sizeof original);
        const int32_t relocated = static_cast<int32_t>(cont + original - reinterpret_cast<uintptr_t>(t + len));
        memcpy(t + len - 4, &relocated, sizeof relocated);
    } else if (entry == 0x9CC2F0) {
        // Widen the final short JE so its original destination stays reachable.
        const uintptr_t target = cont + static_cast<int8_t>(bytes[len - 1]);
        t[len - 2] = 0x0F;
        t[len - 1] = 0x84;
        const int32_t relocated = static_cast<int32_t>(target - reinterpret_cast<uintptr_t>(t + len + 4));
        memcpy(t + len, &relocated, sizeof relocated);
        len += 4;
    }
    t[len] = 0xE9; const int32_t rel = static_cast<int32_t>(cont - (reinterpret_cast<uintptr_t>(t) + len + 5)); memcpy(t + len + 1, &rel, 4);
    FlushInstructionCache(GetCurrentProcess(), t, len + 5);
    return t;
}
void Comp(CompStats& s) {
    long long calls = 0, espBad = 0, fallback = 0;
    rl32_stats(&calls, &espBad, &fallback);
    s.calls = calls; s.fallback = fallback; s.bad = espBad; s.mode = "replace";
    Log("RLSTAT calls=%lld esp_bad=%lld fallback=%lld", calls, espBad, fallback);
    Log("BSPCHECK restlift_hooked=%ld restlift_calls=%lld restlift_esp_bad=%lld restlift_fallback=%lld restlift_tramp=%ld restlift_eh_inside=%ld",
        g_ok, calls, espBad, fallback, g_tramp, g_ehInside);
}
}  // namespace

void Install() {
    if (!IniInt("rest_lift", "replace", 0)) return;
    static const char* kKeys[] = {"replace", "groups", "sites", "exclude", "fail_break"};
    char buf[1024];
    for (const char* k : kKeys) {
        IniString("rest_lift", k, "", buf, sizeof buf);
        if (buf[0]) rl32_set_option(k, buf);
    }
    rl32_fail_hook = &LogRlEsp;
    const bool seh = IniInt("rest_lift", "seh", 0) != 0;
    const bool a3 = IniInt("a3tasks", "enabled", 0) != 0;
    int ok = 0, bad = 0, off = 0, sehOff = 0, noHook = 0, owned = 0, held = 0;
    for (int i = 0; i < rl32_nsites; i++) {
        if (!rl32_want(i)) { ++off; continue; }   // replace=0, groups/exclude
        const Rl32Site& s = rl32_sites[i];
        // rows without a lift entry (e.g. render_rest's hand-written leaf rows if mkgame32 emits them: 0x404550 / 0xB1FE50 are
        // render_rest vtable-slot installs, n < 5) and gate-refused rows are never hooked here
        if (!(s.flags & kHasLift) || s.n < 5 || (In(kRlNoHook, _countof(kRlNoHook), s.va) && !::liftlab::Force(s.va))) { ++noHook; continue; }
        if (In(kRlHold, _countof(kRlHold), s.va) && !::liftlab::Force(s.va)) { ++held; continue; }
        if (!seh && In(kRlSeh, _countof(kRlSeh), s.va)) { ++sehOff; continue; }
        if (a3 && In(kRlA3Owned, _countof(kRlA3Owned), s.va)) {
            Log("rest_lift %s %08X: left to [a3tasks]", s.name, s.va);
            ++owned; continue;
        }
        void* entry = rl32_entry(i);
        if (!entry) { ++bad; continue; }
        if ((s.flags & kTrampOk) && !rl32_orig[i]) {
            rl32_orig[i] = Trampoline(s.prolog, s.n, s.va + s.n);
            if (!rl32_orig[i]) { ++bad; continue; }
            InterlockedIncrement(&g_tramp);
        }
        char nm[96]; snprintf(nm, sizeof nm, "rest_lift %s", s.name);
        if (HookJmpCounted(nm, s.va, s.prolog, s.n, entry, CheckedLiftCounter(&rl32_calls[i]))) ++ok; else ++bad;   // refuses a VA another section hooked first
    }
    g_ok = ok;
    Log("rest_lift port: %d of %d sites REPLACED by the machine lift (%d not selected, %d unverified, %d held back, %d SEH off - seh=1, "
        "%d left to [a3tasks], %d failed, %ld trampolines) - claude3 rest_lift, CHUA THU",
        ok, rl32_nsites, off, noHook, held, sehOff, owned, bad, g_tramp);
    if (ok) {
        CompRegister("restlift", "replace", &Comp);
        if (!AddVectoredExceptionHandler(1, &RlEhWatch)) Log("rest_lift: restlift_eh_inside watch NOT installed (%lu)", GetLastError());
    }
}
}  // namespace ultra::restlift
