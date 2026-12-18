extern "C" { extern volatile long ma32_calls[]; }
// model_anim_install.cpp (L 11/12): installs the claude3 model_anim port (modules/model_anim = snapshot of
// agents/claude3/port_model_anim_1211: 200 sites = 188 machine lifts + 12 hand ports, 184 hookable; Codex bind, abi_check 200/200).
// The port's own ma32_install(writer) walks ma32_want() sites (replace=0 = none), checks the prologue and calls our writer,
// which adds the gates every port has: tools/check_fx_sites.py model_anim -> ma_gate.inc (kMaSeh: SEH-frame prologue needs
// [model_anim] seh=1; kMaNoHook: rows hookcheck cannot verify), a trampoline for MA32_TRAMP_OK sites (out-of-stack fallback),
// and HookJmp (first installer wins: 16 sites shared with camera / math_geom / game_world / world_geo / weapon / anim / Lua ...).
// [model_anim] replace=1 (default 0), groups=0xF, sites=, exclude=, impl=, fail_break=0, seh=0. CHUA THU in game.
#include "../ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>

extern "C" {
struct Ma32Site {   // = modules/model_anim/lift/src/fx_game32.cpp
    int idx; uint32_t va; char conv; uint8_t pop; uint8_t group; uint8_t flags;
    void* lift_entry; void* hand_entry; const char* name; const char* why; uint8_t n; uint8_t prolog[16];
};
extern const Ma32Site ma32_sites[];
extern const int ma32_nsites;
extern void* ma32_orig[];
extern void(__cdecl* ma32_fail_hook)(int site, uint32_t va, uint32_t got, uint32_t want);
int ma32_set_option(const char* key, const char* val);
void ma32_stats(long long* calls, long long* esp_bad, long long* fallback);
int ma32_install(int(__cdecl* install)(uint32_t va, void* entry, void** orig, unsigned n));
extern volatile long ma32_slow, ma32_leaf_on, ma32_direct_on;   // k_lift_entry_cost 12/12 (*_game32.cpp)
extern unsigned char ma32_live[];
int ma32_direct_build();
}

namespace ultra::modelanim {
namespace {
#include "ma_gate.inc"   // kMaSeh[], kMaNoHook[] (generated)
constexpr uint8_t kTrampOk = 2;
bool In(const uint32_t* a, size_t n, uint32_t v) { for (size_t i = 0; i < n; i++) if (a[i] == v) return true; return false; }
volatile LONG g_ok, g_tramp;
volatile LONG g_espLogs;

void __cdecl LogFxEsp(int site, uint32_t va, uint32_t got, uint32_t want) {
    if (InterlockedIncrement(&g_espLogs) <= 20)
        Log("MAESP site=%d va=%08X esp got=%08X want=%08X", site, va, got, want);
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
    ma32_stats(&calls, &espBad, &fallback);
    s.calls = calls; s.mode = "replace";
    Log("MASTAT calls=%lld esp_bad=%lld fallback=%lld", calls, espBad, fallback);
    Log("BSPCHECK maport_hooked=%ld maport_calls=%lld maport_esp_bad=%lld maport_fallback=%lld maport_tramp=%ld",
        g_ok, calls, espBad, fallback, g_tramp);
}

bool g_seh;
int g_sehOff, g_noHook, g_bad;
int __cdecl Writer(uint32_t va, void* entry, void** orig, unsigned n) {   // called by ma32_install per wanted site (prologue already checked)
    const Ma32Site* s = nullptr;
    for (int i = 0; i < ma32_nsites; i++) if (ma32_sites[i].va == va) { s = &ma32_sites[i]; break; }
    if (!s || n != s->n || !entry) { ++g_bad; return 0; }
    if (In(kMaNoHook, _countof(kMaNoHook), va) && !::liftlab::Force(va)) { ++g_noHook; return 0; }
    if (!g_seh && In(kMaSeh, _countof(kMaSeh), va)) { ++g_sehOff; return 0; }
    char nm[96]; snprintf(nm, sizeof nm, "model_anim %s", s->name);
    if (!HookJmpCounted(nm, va, s->prolog, s->n, entry, CheckedLiftCounter(&ma32_calls[s - ma32_sites]))) { ++g_bad; return 0; }
    if ((s->flags & kTrampOk) && orig && !*orig) { *orig = Trampoline(s->prolog, s->n, va + s->n); if (*orig) InterlockedIncrement(&g_tramp); }
    return 1;
}
}  // namespace

void Install() {
    if (!IniInt("model_anim", "replace", 0)) return;
    static const char* kKeys[] = {"replace", "groups", "sites", "exclude", "impl", "fail_break"};
    char buf[1024];
    for (const char* k : kKeys) {
        IniString("model_anim", k, "", buf, sizeof buf);
        if (buf[0]) ma32_set_option(k, buf);
    }
    ma32_fail_hook = &LogFxEsp;
    // k_lift_entry_cost 12/12 (CHUA THU trong game): lean entry path unless a check is asked for. ONE switch for all lifted
    // modules: [hook] lift_checks=1 (or [model_anim] checks=1, or fast=0) -> the old entry path, exactly today's behaviour.
    const bool liftChecks = IniInt("hook", "lift_checks", 0) != 0 || IniInt("model_anim", "checks", 0) != 0;
    ma32_slow = (liftChecks || !IniInt("model_anim", "fast", 1)) ? 1 : 0;
    g_seh = IniInt("model_anim", "seh", 0) != 0;
    const int ok = ma32_install(&Writer);
    g_ok = ok;
    if (!ma32_slow) {   // k_lift_entry_cost 12/12
        ma32_leaf_on = IniInt("model_anim", "leaf", 1) ? 1 : 0;
        const int nd = IniInt("model_anim", "direct", 1) ? ma32_direct_build() : 0;
        ma32_direct_on = nd > 0 ? 1 : 0;
        Log("model_anim fast entry: leaf=%ld direct=%ld (%d sites reachable lift->lift)", ma32_leaf_on, ma32_direct_on, nd);
    } else {
        Log("model_anim fast entry OFF (lift_checks / checks / fast=0): old entry path");
    }
    Log("model_anim port: %d of %d sites REPLACED by the C++ port (%d unverified, %d SEH off - seh=1, %d failed / taken by another port, "
        "%ld trampolines) - claude3 port_model_anim_1211, CHUA THU", ok, ma32_nsites, g_noHook, g_sehOff, g_bad, g_tramp);
    if (ok) CompRegister("maport", "replace", &Comp);
}
}  // namespace ultra::modelanim
