extern "C" { extern volatile long dp32_calls[]; }
// dp_install.cpp (claude3 g3_install_dyn_physics_1212, 12/12): installs the dyn_physics lift (modules/dyn_physics_lift =
// port_dyn_physics_lift_1211, mkgame32 layer: 72 sites, 51 hookable = HOOK_NOTES.md column "hook" = co; g0 39 + g1 33 rows).
// Same recipe as effect_install.cpp: [dyn_physics] keys go to dp32_set_option; dp32_want(i) picks the sites (replace=0 = none,
// only DP32_HOOKABLE rows); HookJmp(va, prolog, dp32_entry(i)) checks the original bytes (and adds the keep-regs thunk when
// [hook] preserve_regs=1). Trampolines feed the lift's out-of-private-stack fallback (dp32_orig[]).
// Gates (agents/claude3/g3_install_dyn_physics_1212/check_dp_sites.py = check_fx_sites.py on dp32_sites + out/game/bsp_hybrid.exe):
//   kDpSeh: SEH-frame prologues (6A FF / 64 A1 00000000) -> need [dyn_physics] seh=1;
//   kDpNoHook: rows hookcheck cannot verify (prologue / reachable ret N) -> never installed. 12/12: none (51/51 verified).
//   Live-in registers are not a gate here: every dp32_l_<va> thunk passes eax..ebp (Dp32Regs -> Game32Env::rin_), like conv X.
// [dyn_physics] replace=1 (default 0), groups=0x3 (1 = g0, 2 = g1), sites=, exclude= (hex VA lists), fail_break=0, seh=0.
// CHUA THU in game.
#include "../ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>

extern "C" {
struct Dp32Site {   // = modules/dyn_physics_lift/src/dp_game32.cpp
    int idx; uint32_t va; char conv; uint8_t pop; uint8_t group; uint8_t flags;
    void* lift_entry; void* hand_entry; const char* name; const char* why; uint8_t n; uint8_t prolog[16];
};
extern const Dp32Site dp32_sites[];
extern const int dp32_nsites;
extern void* dp32_orig[];
extern void(__cdecl* dp32_fail_hook)(int site, uint32_t va, uint32_t got, uint32_t want);
void* dp32_entry(int i);
int dp32_want(int i);
int dp32_set_option(const char* key, const char* val);
void dp32_stats(long long* calls, long long* esp_bad, long long* fallback);
}

namespace ultra::dynphysport {
namespace {
// check_dp_sites.py 12/12 (regenerate when dp_game32.cpp changes)
const uint32_t kDpSeh[] = {0, 0xC36F10, 0xC44000, 0xC43C00, 0xC4D5A0};
const uint32_t kDpNoHook[] = {0};
constexpr uint8_t kHookable = 1, kTrampOk = 2;   // DP32_HOOKABLE, DP32_TRAMP_OK
bool In(const uint32_t* a, size_t n, uint32_t v) { for (size_t i = 0; i < n; i++) if (a[i] && a[i] == v) return true; return false; }
volatile LONG g_ok, g_tramp, g_trampJcc;
volatile LONG g_espLogs;

void __cdecl LogDpEsp(int site, uint32_t va, uint32_t got, uint32_t want) {
    if (InterlockedIncrement(&g_espLogs) <= 20)
        Log("DPESP site=%d va=%08X esp got=%08X want=%08X", site, va, got, want);
}
uint8_t* g_pool; size_t g_poolUsed;
uint8_t* PoolSlot() {
    if (!g_pool) {
        g_pool = static_cast<uint8_t*>(VirtualAlloc(nullptr, 0x2000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        if (!g_pool) return nullptr;
    }
    if (g_poolUsed + 32 > 0x2000) return nullptr;
    uint8_t* t = g_pool + g_poolUsed; g_poolUsed += 32;
    return t;
}
void PutRel32(uint8_t* at, uintptr_t target) {   // at = the rel32 field, the instruction ends at at + 4
    const int32_t rel = static_cast<int32_t>(target - (reinterpret_cast<uintptr_t>(at) + 4)); memcpy(at, &rel, 4);
}
void* Trampoline(const uint8_t* bytes, size_t len, uintptr_t cont) {   // whole original prologue + jmp back (TRAMP_OK = position independent)
    if (len > 16) return nullptr;
    uint8_t* t = PoolSlot();
    if (!t) return nullptr;
    memcpy(t, bytes, len);
    t[len] = 0xE9; PutRel32(t + len + 1, cont);
    FlushInstructionCache(GetCurrentProcess(), t, len + 5);
    return t;
}
// Rows without TRAMP_OK (0x4095D0, 0x409960, 0x40A560, 0x40D760): the prologue ends with a jcc (HOOK_NOTES: "khong trampoline:
// 0x...4 jcc"). Copy the bytes before it, re-emit the jcc as 0F 8x rel32 to the same absolute target, then jmp va + n.
// Only the exact shapes seen here (jcc at the end of the prologue, rel8 n = k+2 or rel32 n = k+6); anything else -> no trampoline.
void* TrampolineJcc(const uint8_t* bytes, size_t len, uintptr_t va) {
    for (size_t k = 1; k + 2 <= len; ++k) {
        size_t jl = 0; uint8_t cc = 0; int32_t disp = 0;
        if (k + 2 == len && bytes[k] >= 0x70 && bytes[k] <= 0x7F) { jl = 2; cc = bytes[k] & 0x0F; disp = static_cast<int8_t>(bytes[k + 1]); }
        else if (k + 6 == len && bytes[k] == 0x0F && bytes[k + 1] >= 0x80 && bytes[k + 1] <= 0x8F) {
            jl = 6; cc = bytes[k + 1] & 0x0F; memcpy(&disp, bytes + k + 2, 4);
        }
        if (!jl) continue;
        uint8_t* t = PoolSlot();
        if (!t) return nullptr;
        memcpy(t, bytes, k);
        t[k] = 0x0F; t[k + 1] = static_cast<uint8_t>(0x80 | cc); PutRel32(t + k + 2, va + len + static_cast<uintptr_t>(static_cast<intptr_t>(disp)));
        t[k + 6] = 0xE9; PutRel32(t + k + 7, va + len);
        FlushInstructionCache(GetCurrentProcess(), t, k + 11);
        return t;
    }
    return nullptr;
}
void Comp(CompStats& s) {
    long long calls = 0, espBad = 0, fallback = 0;
    dp32_stats(&calls, &espBad, &fallback);
    s.calls = calls; s.fallback = fallback; s.bad = espBad; s.mode = "replace";
    Log("DPSTAT calls=%lld esp_bad=%lld fallback=%lld", calls, espBad, fallback);
    Log("BSPCHECK dyn_physicsport_hooked=%ld dyn_physicsport_calls=%lld dyn_physicsport_esp_bad=%lld "
        "dyn_physicsport_fallback=%lld dyn_physicsport_tramp=%ld", g_ok, calls, espBad, fallback, g_tramp);
}
}  // namespace

void Install() {
    if (!IniInt("dyn_physics", "replace", 0)) return;
    static const char* kKeys[] = {"replace", "groups", "sites", "exclude", "fail_break"};
    char buf[1024];
    for (const char* k : kKeys) {
        IniString("dyn_physics", k, "", buf, sizeof buf);
        if (buf[0]) dp32_set_option(k, buf);
    }
    dp32_set_option("replace", "1");   // IniInt said 1 (an ini value like "1 ; note" would not reach atoi cleanly otherwise)
    dp32_fail_hook = &LogDpEsp;
    const bool seh = IniInt("dyn_physics", "seh", 0) != 0;
    int ok = 0, bad = 0, off = 0, sehOff = 0, noHook = 0, perGroup[2] = {0, 0};
    for (int i = 0; i < dp32_nsites; i++) {
        const Dp32Site& s = dp32_sites[i];
        if ((!(s.flags & kHookable) && !::liftlab::Has(s.va)) || !dp32_want(i)) { ++off; continue; }   // HOOK_NOTES "hook" = KHONG never passes
        if (In(kDpNoHook, _countof(kDpNoHook), s.va)) { ++noHook; continue; }
        if (!seh && In(kDpSeh, _countof(kDpSeh), s.va)) { ++sehOff; continue; }
        void* entry = dp32_entry(i);
        if (!entry || s.n < 5) { ++bad; continue; }
        if (!dp32_orig[i]) {
            dp32_orig[i] = (s.flags & kTrampOk) ? Trampoline(s.prolog, s.n, s.va + s.n) : TrampolineJcc(s.prolog, s.n, s.va);
            if (dp32_orig[i]) { InterlockedIncrement(&g_tramp); if (!(s.flags & kTrampOk)) InterlockedIncrement(&g_trampJcc); }
            else { ++bad; continue; }   // f_merge_ready 12/12 (rl_install rule): no trampoline -> fallback would hit __ud2()
        }
        char nm[96]; snprintf(nm, sizeof nm, "dyn_physics %s", s.name);
        if (HookJmpCounted(nm, s.va, s.prolog, s.n, entry, CheckedLiftCounter(&dp32_calls[i]))) {
            ++ok;
            if (s.group == 1) ++perGroup[0]; else if (s.group == 2) ++perGroup[1];
        } else ++bad;
    }
    g_ok = ok;
    Log("dyn_physics port: %d of %d sites REPLACED by the lift (g0 %d, g1 %d; %d not selected / not hookable, %d unverified, "
        "%d SEH off - seh=1, %d failed, %ld trampolines of which %ld jcc-relocated) - claude3 port_dyn_physics_lift_1211, CHUA THU",
        ok, dp32_nsites, perGroup[0], perGroup[1], off, noHook, sehOff, bad, g_tramp, g_trampJcc);
    if (ok) CompRegister("dyn_physicsport", "replace", &Comp);
}
}  // namespace ultra::dynphysport
