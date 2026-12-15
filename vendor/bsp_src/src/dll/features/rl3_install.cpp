extern "C" { extern volatile long rl332_calls[]; }
#include "../ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>

extern "C" {
struct Rl332Site {   // = modules/rest_lift3/src/rl3_game32.cpp
    int idx; uint32_t va; char conv; uint8_t pop; uint8_t group; uint8_t flags;
    void* lift_entry; void* hand_entry; const char* name; const char* why; uint8_t n; uint8_t prolog[16];
};
extern const Rl332Site rl332_sites[];
extern const int rl332_nsites;
extern void* rl332_orig[];
extern void(__cdecl* rl332_fail_hook)(int site, uint32_t va, uint32_t got, uint32_t want);
void* rl332_entry(int i);
int rl332_want(int i);
int rl332_set_option(const char* key, const char* val);
void rl332_stats(long long* calls, long long* esp_bad, long long* fallback);
int rl332_depth(uint32_t* va);   // current mkgame32 template: lifted rest_lift3 frames on this thread + innermost VA
}

namespace ultra::restlift3 {
namespace {
constexpr uint8_t kTrampOk = 2, kHasLift = 8;
volatile LONG g_ok, g_tramp;
volatile LONG g_espLogs;
volatile LONG g_ehInside, g_ehLogs;

// First chance, before any frame handler: an exception raised while lifted rest_lift3 code is on this thread's stack
// unwinds through functions whose EH frame the lifter dropped (seh=1 sites). Count it; the gate wants 0.
LONG CALLBACK RlEhWatch(EXCEPTION_POINTERS* x) {
    uint32_t va = 0;
    if (rl332_depth(&va) <= 0) return EXCEPTION_CONTINUE_SEARCH;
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
        Log("RLEH exception %08X at eip %08X under lifted rest_lift3 %08X (depth %d) - its EH frame is elided",
            code, static_cast<unsigned>(x->ContextRecord->Eip), va, rl332_depth(nullptr));
    return EXCEPTION_CONTINUE_SEARCH;
}

void __cdecl LogRlEsp(int site, uint32_t va, uint32_t got, uint32_t want) {
    if (InterlockedIncrement(&g_espLogs) <= 20)
        Log("RLESP site=%d va=%08X esp got=%08X want=%08X", site, va, got, want);
}
uint8_t* g_pool; size_t g_poolUsed;
void* Trampoline(const uint8_t* bytes, size_t len, uintptr_t cont) {   // whole original prologue + jmp back (TRAMP_OK = position independent)
    if (!g_pool) {
        g_pool = static_cast<uint8_t*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        if (!g_pool) return nullptr;
    }
    if (g_poolUsed + 32 > 0x1000 || len > 16) return nullptr;   // 100 sites x 32 bytes = 3200
    uint8_t* t = g_pool + g_poolUsed; g_poolUsed += 32;
    memcpy(t, bytes, len);
    t[len] = 0xE9; const int32_t rel = static_cast<int32_t>(cont - (reinterpret_cast<uintptr_t>(t) + len + 5)); memcpy(t + len + 1, &rel, 4);
    FlushInstructionCache(GetCurrentProcess(), t, len + 5);
    return t;
}
void Comp(CompStats& s) {
    long long calls = 0, espBad = 0, fallback = 0;
    rl332_stats(&calls, &espBad, &fallback);
    s.calls = calls; s.fallback = fallback; s.bad = espBad; s.mode = "replace";
    Log("RLSTAT calls=%lld esp_bad=%lld fallback=%lld", calls, espBad, fallback);
    Log("BSPCHECK restlift3_hooked=%ld restlift3_calls=%lld restlift3_esp_bad=%lld restlift3_fallback=%lld restlift3_tramp=%ld restlift3_eh_inside=%ld",
        g_ok, calls, espBad, fallback, g_tramp, g_ehInside);
}
}  // namespace

void Install() {
    if (!IniInt("rest_lift3", "replace", 0)) return;
    static const char* kKeys[] = {"replace", "groups", "sites", "exclude", "fail_break"};
    char buf[1024];
    for (const char* k : kKeys) {
        IniString("rest_lift3", k, "", buf, sizeof buf);
        if (buf[0]) rl332_set_option(k, buf);
    }
    rl332_fail_hook = &LogRlEsp;
    const bool seh = IniInt("rest_lift3", "seh", 0) == 1;
    int ok = 0, bad = 0, off = 0, sehOff = 0, noHook = 0, owned = 0, held = 0;
    for (int i = 0; i < rl332_nsites; i++) {
        if (!rl332_want(i)) { ++off; continue; }   // replace=0, groups/exclude
        const Rl332Site& s = rl332_sites[i];
        // rows without a lift entry (e.g. render_rest's hand-written leaf rows if mkgame32 emits them: 0x404550 / 0xB1FE50 are
        // render_rest vtable-slot installs, n < 5) and gate-refused rows are never hooked here
        if (!(s.flags & kHasLift) || s.n < 5) { ++noHook; continue; }
        if (!seh && (s.flags & 32) && !::liftlab::Force(s.va)) { ++sehOff; continue; }
        void* entry = rl332_entry(i);
        if (!entry) { ++bad; continue; }
        if ((s.flags & kTrampOk) && !rl332_orig[i]) {
            rl332_orig[i] = Trampoline(s.prolog, s.n, s.va + s.n);
            if (!rl332_orig[i]) { ++bad; continue; }
            InterlockedIncrement(&g_tramp);
        }
        char nm[96]; snprintf(nm, sizeof nm, "rest_lift3 %s", s.name);
        if (HookJmpCounted(nm, s.va, s.prolog, s.n, entry, CheckedLiftCounter(&rl332_calls[i]))) ++ok; else ++bad;   // refuses a VA another section hooked first
    }
    g_ok = ok;
    Log("rest_lift3 installed=%d off=%d invalid=%d seh_off=%d failed=%d", ok, off, noHook, sehOff, bad);
    if (ok) {
        CompRegister("restlift3", "replace", &Comp);
        if (!AddVectoredExceptionHandler(1, &RlEhWatch)) Log("rest_lift3: restlift3_eh_inside watch NOT installed (%lu)", GetLastError());
    }
}
}  // namespace ultra::restlift3
