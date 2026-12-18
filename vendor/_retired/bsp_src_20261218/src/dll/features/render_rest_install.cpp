#include "../ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <intrin.h>

extern "C" {
struct Rr32Site {   // = modules/render_rest/src/rr_game32.cpp
    int idx; uint32_t va; char conv; uint8_t pop; uint8_t group; uint8_t flags;
    void* lift_entry; void* hand_entry; const char* name; const char* why; uint8_t n; uint8_t prolog[16];
};
extern const Rr32Site rr32_sites[];
extern const int rr32_nsites;
extern void* rr32_orig[];
extern void(__cdecl* rr32_fail_hook)(int site, uint32_t va, uint32_t got, uint32_t want);
extern "C" void (*rr32_pop_hook)(uint32_t site, uint32_t lifted, uint32_t real);   // rr_game32.cpp (L 12/12)
extern volatile long rr32_prof, rr32_calls[];           // L 12/12 [render_rest] prof
extern unsigned long long rr32_cyc[];
extern volatile long rr32_fpu_watch, rr32_fpu_bad;   // L 12/12 [render_rest] fpu_watch
extern void(__cdecl* rr32_fpu_hook)(uint32_t va, uint32_t before, uint32_t after);
void* rr32_entry(int i);
void* rr_clean_entry(unsigned va, unsigned batches, volatile long** counter);   // rr_clean.cpp
extern volatile long rr_clean_calls[];
int rr32_want(int i);
int rr32_set_option(const char* key, const char* val);
void rr32_stats(long long* calls, long long* esp_bad, long long* fallback);
int rr32_depth(uint32_t* va);   // DX11/L 12/12: lifted render_rest frames on this thread + innermost VA
extern volatile long rr32_slow, rr32_leaf_on, rr32_direct_on;   // k_lift_entry_cost 12/12 (rr_game32.cpp)
extern unsigned char rr32_live[];
int rr32_direct_build();
}

namespace ultra::renderrest {
namespace {
#include "rr_gate.inc"   // kRrSeh[], kRrNoHook[] (generated)
constexpr uint8_t kTrampOk = 2;
bool In(const uint32_t* a, size_t n, uint32_t v) { for (size_t i = 0; i < n; i++) if (a[i] == v) return true; return false; }
volatile LONG g_ok, g_tramp;
volatile LONG g_espLogs;
volatile LONG g_ehInside, g_ehLogs;   // DX11/L 12/12: exceptions raised under a lifted render_rest frame (elided EH frames)
// L 12/12 (A19e Clone): a lifted call whose assumed callee pop (esp += 4k) differs from what the real callee popped =
// the lifter split pushes wrongly between calls. Logged once per site (4096-slot set), counted in BSPCHECK rr_pop_bad.
volatile LONG g_popBad, g_popSites;
volatile LONG g_popSeen[4096];
void LogRrPop(uint32_t site, uint32_t lifted, uint32_t real) {
    uint32_t h = (site * 2654435761u) >> 20;
    for (int i = 0; i < 4096; i++, h = (h + 1) & 4095) {
        const LONG cur = InterlockedCompareExchange(&g_popSeen[h], (LONG)site, 0);
        if (cur == (LONG)site) return;          // already reported
        if (cur == 0) break;                    // newly claimed
    }
    InterlockedIncrement(&g_popBad);
    if (InterlockedIncrement(&g_popSites) <= 300)
        Log("RRPOP site %08X: lifted call assumes callee pops %u args, the real callee popped %u (lifter split the pushes wrongly)",
            site, lifted, real);
}
}  // namespace (reopened below)
// L 12/12 (DX11 note 3): effect ('F') / model_anim ('M') lifted calls report through this; statically set, so it works
// whatever installs (render_rest replace=0 included). Same once-per-site set as RRPOP (site VAs do not collide in meaning).
extern "C" void LogLiftPop(uint32_t mod, uint32_t site, uint32_t lifted, uint32_t real) {
    uint32_t h = (site * 2654435761u) >> 20;
    for (int i = 0; i < 4096; i++, h = (h + 1) & 4095) {
        const LONG cur = InterlockedCompareExchange(&g_popSeen[h], (LONG)site, 0);
        if (cur == (LONG)site) return;
        if (cur == 0) break;
    }
    InterlockedIncrement(&g_popBad);
    if (InterlockedIncrement(&g_popSites) <= 300)
        Log("RRPOP [%c] site %08X: lifted call assumes callee pops %u args, the real callee popped %u (lifter split the pushes wrongly)",
            (char)mod, site, lifted, real);
}
extern "C" void (*bsp_lift_pop_hook)(uint32_t mod, uint32_t site, uint32_t lifted, uint32_t real) = &LogLiftPop;
namespace {

// First chance, before any frame handler: an exception raised while lifted render_rest code is on this thread's stack
// would unwind through functions whose EH frame the lifter dropped (GAP_CORE #3). Count it; the gate wants 0.
LONG CALLBACK RrEhWatch(EXCEPTION_POINTERS* x) {
    uint32_t va = 0;
    if (rr32_depth(&va) <= 0) return EXCEPTION_CONTINUE_SEARCH;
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
        Log("RREH exception %08X at eip %08X under lifted render_rest %08X (depth %d) - its EH frame is elided (GAP_CORE #3)",
            code, static_cast<unsigned>(x->ContextRecord->Eip), va, rr32_depth(nullptr));
    return EXCEPTION_CONTINUE_SEARCH;
}

void __cdecl LogRrEsp(int site, uint32_t va, uint32_t got, uint32_t want) {
    if (InterlockedIncrement(&g_espLogs) <= 20)
        Log("RRESP site=%d va=%08X esp got=%08X want=%08X", site, va, got, want);
}
uint8_t* g_pool; size_t g_poolUsed;
void* Trampoline(const uint8_t* bytes, size_t len, uintptr_t cont) {   // whole original prologue + jmp back (TRAMP_OK = position independent)
    if (!g_pool) {
        g_pool = static_cast<uint8_t*>(VirtualAlloc(nullptr, 0x4000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        if (!g_pool) return nullptr;
    }
    if (g_poolUsed + 32 > 0x4000 || len > 16) return nullptr;
    uint8_t* t = g_pool + g_poolUsed; g_poolUsed += 32;
    memcpy(t, bytes, len);
    t[len] = 0xE9; const int32_t rel = static_cast<int32_t>(cont - (reinterpret_cast<uintptr_t>(t) + len + 5)); memcpy(t + len + 1, &rel, 4);
    return t;
}
// Verified TerrainShape slot 3 and D3D9Renderer primary slot 22.
bool InstallVerifiedSlot(const Rr32Site& site, void* entry) {
    static_assert(sizeof(void*) == 4, "PE32 vtable");
    auto* image = reinterpret_cast<uint8_t*>(GetModuleHandleW(nullptr));
    void* original = image + (site.va - 0x400000);
    auto** slot = reinterpret_cast<void**>(image + ((site.va == 0x404550 ? 0xD7A1A0 : 0xD5F100) - 0x400000));
    if (memcmp(original, site.prolog, site.n) || *slot != original) return false;
    DWORD protection, ignored;
    if (!VirtualProtect(slot, sizeof(*slot), PAGE_READWRITE, &protection)) return false;
    void* previous = InterlockedCompareExchangePointer(slot, entry, original);
    if (!VirtualProtect(slot, sizeof(*slot), protection, &ignored))
        Log("render_rest vtable slot protection restore failed (%lu)", GetLastError());
    return previous == original;
}
void __cdecl LogRrFpu(uint32_t va, uint32_t before, uint32_t after) {   // L 12/12: first 40 imbalances only
    static volatile LONG n; const LONG k = InterlockedIncrement(&n); if (k > 40) return;
    Log("RRFPU #%ld lifted %08X changed the x87 stack: TOP %u tags %04X -> TOP %u tags %04X (thread %lu)", k, va, before >> 16, before & 0xFFFF, after >> 16, after & 0xFFFF, GetCurrentThreadId());
}
// L 12/12 (USN21 fps): [render_rest] prof=1 -> per report the 25 sites with the most time; cyc = without nested render_rest lifts, with exe callees
void ProfReport() {
    static long* c0; static unsigned long long* y0; static unsigned long long t0;
    const int n = rr32_nsites;
    if (!c0) { c0 = (long*)calloc(n, sizeof(long)); y0 = (unsigned long long*)calloc(n, 8); }
    if (!c0 || !y0) return;
    const unsigned long long now = __rdtsc(), wall = t0 ? now - t0 : 0;
    double allC = 0, allY = 0;
    static unsigned char used[4096];
    memset(used, 0, sizeof used);
    for (int i = 0; i < n; i++) { allC += rr32_calls[i] - c0[i]; allY += double(rr32_cyc[i] - y0[i]); }
    Log("RRPROF all sites: calls %.0f, Mcyc %.0f, %.1f%% of one core since the last report", allC, allY / 1e6, wall ? allY * 100.0 / double(wall) : 0.0);
    for (int k = 0; k < 25; k++) {
        int b = -1; unsigned long long by = 0;
        for (int i = 0; i < n && i < 4096; i++) if (!used[i] && rr32_cyc[i] - y0[i] > by) { b = i; by = rr32_cyc[i] - y0[i]; }
        if (b < 0) break;
        used[b] = 1;
        const long c = rr32_calls[b] - c0[b];
        Log("RRPROF #%d %08X %s: calls %ld, Mcyc %.1f, %.0f cyc/call, %.2f%% of a core", k + 1, rr32_sites[b].va, rr32_sites[b].name, c, double(by) / 1e6, c ? double(by) / c : 0.0, wall ? double(by) * 100.0 / double(wall) : 0.0);
    }
    for (int k = 0; k < 25; k++) {   // and by calls
        int b = -1; long bc = 0;
        for (int i = 0; i < n && i < 4096; i++) if (!(used[i] & 2) && rr32_calls[i] - c0[i] > bc) { b = i; bc = rr32_calls[i] - c0[i]; }
        if (b < 0) break;
        used[b] |= 2;
        Log("RRPROF calls #%d %08X %s: %ld", k + 1, rr32_sites[b].va, rr32_sites[b].name, bc);
    }
    for (int i = 0; i < n; i++) { c0[i] = rr32_calls[i]; y0[i] = rr32_cyc[i]; }
    t0 = now;
}
void Comp(CompStats& s) {
    if (rr32_prof) ProfReport();
    Log("BSPCHECK clean_sort_calls=%ld clean_append_calls=%ld clean_init_calls=%ld", rr_clean_calls[0], rr_clean_calls[1], rr_clean_calls[2]);
    long long calls = 0, espBad = 0, fallback = 0;
    rr32_stats(&calls, &espBad, &fallback);
    s.calls = calls; s.mode = "replace";
    Log("RRSTAT calls=%lld esp_bad=%lld fallback=%lld", calls, espBad, fallback);
    Log("BSPCHECK rrport_hooked=%ld rrport_calls=%lld rrport_esp_bad=%lld rrport_fallback=%lld rrport_tramp=%ld rr_eh_inside=%ld rr_pop_bad=%ld",
        g_ok, calls, espBad, fallback, g_tramp, g_ehInside, g_popBad);
}
}  // namespace

void Install() {
    if (!IniInt("render_rest", "replace", 0)) return;
    static const char* kKeys[] = {"replace", "groups", "sites", "exclude", "fail_break"};
    char buf[1024];
    for (const char* k : kKeys) {
        IniString("render_rest", k, "", buf, sizeof buf);
        if (buf[0]) rr32_set_option(k, buf);
    }
    rr32_fail_hook = &LogRrEsp;
    rr32_pop_hook = &LogRrPop;
    rr32_fpu_hook = &LogRrFpu;
    rr32_fpu_watch = IniInt("render_rest", "fpu_watch", 0);
    rr32_prof = IniInt("render_rest", "prof", 0);
    if (rr32_fpu_watch) Log("render_rest: x87 balance watch ON (RRFPU lines)");
    // k_lift_entry_cost 12/12 (CHUA THU trong game): lean entry path unless a diagnostic needs the old one.
    // checks=1 or [hook] lift_checks=1: old path (RrDepth for rr_eh_inside, exact LOCK counters); fast=0: old path; leaf= / direct=: steps c / d.
    const int rrChecks = IniInt("render_rest", "checks", 0) || IniInt("hook", "lift_checks", 0);   // lift_checks: all modules
    rr32_slow = (rrChecks || rr32_fpu_watch || rr32_prof || !IniInt("render_rest", "fast", 1)) ? 1 : 0;
    const bool seh = IniInt("render_rest", "seh", 0) != 0;
    int ok = 0, bad = 0, off = 0, sehOff = 0, noHook = 0;
    const unsigned batches = (IniInt("clean_cpp", "draw_sort", 0) ? 1u : 0u) | (IniInt("clean_cpp", "draw_entries", 0) ? 2u : 0u)
                           | (IniInt("clean_cpp", "wave_scene_water", 0) ? 4u : 0u);
    int clean = 0;
    for (int i = 0; i < rr32_nsites; i++) {
        if (!rr32_want(i)) { ++off; continue; }
        const Rr32Site& s = rr32_sites[i];
        // Harness FAIL at 0xAD4C30. Always keep the original entry.
        if (s.va == 0xAD4C30 || (In(kRrNoHook, _countof(kRrNoHook), s.va) && !(s.va == 0x40EF40 && ::liftlab::Has(s.va)) && !::liftlab::Force(s.va))) { ++noHook; continue; }
        if (!seh && In(kRrSeh, _countof(kRrSeh), s.va)) { ++sehOff; continue; }
        void* entry = rr32_entry(i);
        if (!entry) { ++bad; continue; }
        volatile long* counter = CheckedLiftCounter(&rr32_calls[i]);
        if (void* better = rr_clean_entry(s.va, batches, &counter)) { entry = better; ++clean; Log("clean_cpp: %08X %s: plain C++ body", s.va, s.name); }
        if (s.va == 0xB75E50 && reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr)) != 0x400000) { ++bad; continue; }
        if (s.va == 0x404550 || s.va == 0xB1FE50) {
            if (InstallVerifiedSlot(s, entry)) ++ok; else ++bad;
            continue;
        }
        if ((s.flags & kTrampOk) && !rr32_orig[i]) {
            rr32_orig[i] = Trampoline(s.prolog, s.n, s.va + s.n);
            if (!rr32_orig[i]) { ++bad; continue; }
            InterlockedIncrement(&g_tramp);
        }
        char nm[96]; snprintf(nm, sizeof nm, "render_rest %s", s.name);
        // live (k_lift_entry_cost step d): only a site whose entry is the rr32 stub (not a clean_cpp body)
        if (HookJmpCounted(nm, s.va, s.prolog, s.n, entry, counter)) { ++ok; if (entry == rr32_entry(i)) rr32_live[i] = 1; } else ++bad;
    }
    g_ok = ok;
    if (!rr32_slow) {   // k_lift_entry_cost 12/12
        rr32_leaf_on = IniInt("render_rest", "leaf", 1) ? 1 : 0;
        const int nd = IniInt("render_rest", "direct", 1) ? rr32_direct_build() : 0;
        rr32_direct_on = nd > 0 ? 1 : 0;
        Log("render_rest fast entry: leaf=%ld direct=%ld (%d sites reachable lift->lift)", rr32_leaf_on, rr32_direct_on, nd);
    } else {
        Log("render_rest fast entry OFF (checks / fpu_watch / prof / fast=0): old entry path");
    }
    Log("render_rest port: %d of %d sites REPLACED by the C++ port (%d not selected / not hookable, %d unverified, %d SEH off - seh=1, "
        "%d failed, %ld trampolines)", ok, rr32_nsites, off, noHook, sehOff, bad, g_tramp);
    Log("clean_cpp: render_rest has %d plain C++ bodies installed (draw_sort %u, draw_entries %u, wave_scene_water %u)", clean, batches & 1, (batches >> 1) & 1, (batches >> 2) & 1);
    if (ok) {
        CompRegister("rrport", "replace", &Comp);
        if (!AddVectoredExceptionHandler(1, &RrEhWatch)) Log("render_rest: rr_eh_inside watch NOT installed (%lu)", GetLastError());
    }
}
}  // namespace ultra::renderrest
