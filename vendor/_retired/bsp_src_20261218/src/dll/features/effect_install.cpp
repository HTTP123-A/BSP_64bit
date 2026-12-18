extern "C" { extern volatile long fx32_calls[]; }
// effect_install.cpp (L 11/12): installs the claude3 effect port (modules/effect = snapshot of agents/claude3/port_effect_1211,
// 269 sites / 259 hookable: Effect, particle writers, material/post; machine lift via tools/fxlift.py + 19 hand ports).
// Recipe from modules/effect/HOOK_NOTES.md: [effect] keys go to fx32_set_option; fx32_want(i) picks the sites (replace=0 = none);
// memcmp prologue, then HookJmp(va, fx32_entry(i)). Trampolines (FX32_TRAMP_OK) feed the port's out-of-stack fallback.
// Extra gates (tools/check_fx_sites.py -> fx_gate.inc): SEH-frame prologues need [effect] seh=1; rows hookcheck cannot verify
// (indirect jump / ret mismatch / live-in) are never installed. 0xB06B10 (ParticleAxial_EmitQuad) is not hookable in the
// port table until the exe has the PARTICLE_CAP fix (70602C3A).
// [effect] replace=1 (default 0), groups=0xF, sites=, exclude=, impl=hand|lift, fail_break=0, seh=0. CHUA THU in game.
#include "../ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>

extern "C" {
struct Fx32Site {   // = modules/effect/src/fx_game32.cpp
    int idx; uint32_t va; char conv; uint8_t pop; uint8_t group; uint8_t flags;
    void* lift_entry; void* hand_entry; const char* name; const char* why; uint8_t n; uint8_t prolog[16];
};
extern const Fx32Site fx32_sites[];
extern const int fx32_nsites;
extern void* fx32_orig[];
extern void(__cdecl* fx32_fail_hook)(int site, uint32_t va, uint32_t got, uint32_t want);
void* fx32_entry(int i);
void __stdcall sceneManagerEntry(float,unsigned);
extern volatile long sceneManagerCleanCalls;   // hook_calls.tsv reads this one while [clean_cpp] scene_manager=1
int fx32_want(int i);
int fx32_set_option(const char* key, const char* val);
void fx32_stats(long long* calls, long long* esp_bad, long long* fallback);
extern volatile long fx32_slow, fx32_leaf_on, fx32_direct_on;   // k_lift_entry_cost 12/12 (*_game32.cpp)
extern unsigned char fx32_live[];
int fx32_direct_build();
}

namespace ultra::effectport {
namespace {
#include "fx_gate.inc"   // kFxSeh[], kFxNoHook[] (generated)
constexpr uint8_t kTrampOk = 2;
bool In(const uint32_t* a, size_t n, uint32_t v) { for (size_t i = 0; i < n; i++) if (a[i] == v) return true; return false; }
volatile LONG g_ok, g_tramp;
volatile LONG g_espLogs;

void __cdecl LogFxEsp(int site, uint32_t va, uint32_t got, uint32_t want) {
    if (InterlockedIncrement(&g_espLogs) <= 20)
        Log("FXESP site=%d va=%08X esp got=%08X want=%08X", site, va, got, want);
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
void Comp(CompStats& s) {
    long long calls = 0, espBad = 0, fallback = 0;
    fx32_stats(&calls, &espBad, &fallback);
    s.calls = calls; s.mode = "replace";
    Log("FXSTAT calls=%lld esp_bad=%lld fallback=%lld", calls, espBad, fallback);
    Log("BSPCHECK fxport_hooked=%ld fxport_calls=%lld fxport_esp_bad=%lld fxport_fallback=%lld fxport_tramp=%ld",
        g_ok, calls, espBad, fallback, g_tramp);
}
}  // namespace

void Install() {
    if (!IniInt("effect", "replace", 0)) return;
    static const char* kKeys[] = {"replace", "groups", "sites", "exclude", "impl", "fail_break"};
    char buf[1024];
    for (const char* k : kKeys) {
        IniString("effect", k, "", buf, sizeof buf);
        if (buf[0]) fx32_set_option(k, buf);
    }
    fx32_fail_hook = &LogFxEsp;
    // k_lift_entry_cost 12/12 (CHUA THU trong game): lean entry path unless a check is asked for. ONE switch for all lifted
    // modules: [hook] lift_checks=1 (or [effect] checks=1, or fast=0) -> the old entry path, exactly today's behaviour.
    const bool liftChecks = IniInt("hook", "lift_checks", 0) != 0 || IniInt("effect", "checks", 0) != 0;
    fx32_slow = (liftChecks || !IniInt("effect", "fast", 1)) ? 1 : 0;
    const bool cleanManager = IniInt("clean_cpp", "scene_manager", 0) != 0;
    const bool seh = IniInt("effect", "seh", 0) != 0;
    int ok = 0, bad = 0, off = 0, sehOff = 0, noHook = 0;
    for (int i = 0; i < fx32_nsites; i++) {
        if (!fx32_want(i)) { ++off; continue; }
        const Fx32Site& s = fx32_sites[i];
        if (In(kFxNoHook, _countof(kFxNoHook), s.va) && !::liftlab::Force(s.va)) { ++noHook; continue; }
        if (!seh && In(kFxSeh, _countof(kFxSeh), s.va)) { ++sehOff; continue; }
        const bool useClean = cleanManager && s.va == 0x867ee0u;
        void* entry = useClean ? reinterpret_cast<void*>(&sceneManagerEntry) : fx32_entry(i);
        if (!entry) { ++bad; continue; }
        if ((s.flags & kTrampOk) && !fx32_orig[i]) {
            fx32_orig[i] = Trampoline(s.prolog, s.n, s.va + s.n);
            if (fx32_orig[i]) InterlockedIncrement(&g_tramp);
        }
        char nm[96]; snprintf(nm, sizeof nm, "effect %s", s.name);
        if (HookJmpCounted(nm, s.va, s.prolog, s.n, entry, useClean ? &sceneManagerCleanCalls : CheckedLiftCounter(&fx32_calls[i]))) {
            ++ok;
            if (useClean) Log("clean_cpp scene_manager enabled at 867EE0");
            if (entry == s.lift_entry) fx32_live[i] = 1;   // k_lift_entry_cost step d: the lift entry (not the hand port) is hooked
        } else ++bad;
    }
    g_ok = ok;
    if (!fx32_slow) {   // k_lift_entry_cost 12/12
        fx32_leaf_on = IniInt("effect", "leaf", 1) ? 1 : 0;
        const int nd = IniInt("effect", "direct", 1) ? fx32_direct_build() : 0;
        fx32_direct_on = nd > 0 ? 1 : 0;
        Log("effect fast entry: leaf=%ld direct=%ld (%d sites reachable lift->lift)", fx32_leaf_on, fx32_direct_on, nd);
    } else {
        Log("effect fast entry OFF (lift_checks / checks / fast=0): old entry path");
    }
    Log("effect port: %d of %d sites REPLACED by the C++ port (%d not selected / not hookable, %d unverified, %d SEH off - seh=1, "
        "%d failed, %ld trampolines) - claude3 port_effect_1211, CHUA THU", ok, fx32_nsites, off, noHook, sehOff, bad, g_tramp);
    if (ok) CompRegister("fxport", "replace", &Comp);
}
}  // namespace ultra::effectport
