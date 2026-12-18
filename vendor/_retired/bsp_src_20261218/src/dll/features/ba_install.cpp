extern "C" { extern volatile long ba32_calls[]; }
// ba_install.cpp (claude3 g3_install_bot_ai_1212, 12/12): installs the bot_ai machine lift (modules/bot_ai_lift = claude3
// port_bot_ai_lift_1211: 81 sites, 66 hookable per HOOK_NOTES.md "hook" = co; group 1 = g0 [0x410FE0..0x9BFEE0],
// group 2 = g1 [0x9C18C0..0xA31000]; mkgame32 layer src/ba_game32.cpp + ba_game32_g0/g1.cpp, stubs ba32_l_<va>).
// Same recipe as effect_install.cpp: [bot_ai] keys go to ba32_set_option; ba32_want(i) picks the sites (replace=0 = none,
// only BA32_HOOKABLE rows = HOOK_NOTES "co"); HookJmp(va, prolog, n, ba32_entry(i)) checks the original bytes and adds the
// register-keeping thunk when [hook] preserve_regs=1. Trampolines (BA32_TRAMP_OK) feed the lift's out-of-stack fallback.
// Extra gates (agents/claude3/g3_install_bot_ai_1212/audit_ba.py -> ba_gate.inc, rules of tools/check_fx_sites.py):
// SEH-frame prologues need [bot_ai] seh=1; rows hookcheck cannot verify on bsp_hybrid.exe (0xA15970: indirect jump) are
// never installed. 0x9C18C0 (BotStateMoveTo_Tick) belongs to [a3tasks] (moveto_statetick_9C18C0, CRC-checked clone):
// skipped while [a3tasks] enabled=1, else a3tasks would refuse it.
// [bot_ai] replace=1 (default 0), groups=0x3, sites=, exclude= (hex VA lists), fail_break=0, seh=0. CHUA THU in game.
#include "../ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>

extern "C" {
struct Ba32Site {   // = modules/bot_ai_lift/src/ba_game32.cpp
    int idx; uint32_t va; char conv; uint8_t pop; uint8_t group; uint8_t flags;
    void* lift_entry; void* hand_entry; const char* name; const char* why; uint8_t n; uint8_t prolog[16];
};
extern const Ba32Site ba32_sites[];
extern const int ba32_nsites;
extern void* ba32_orig[];
extern void(__cdecl* ba32_fail_hook)(int site, uint32_t va, uint32_t got, uint32_t want);
void* ba32_entry(int i);
int ba32_want(int i);
int ba32_set_option(const char* key, const char* val);
void ba32_stats(long long* calls, long long* esp_bad, long long* fallback);
}

namespace ultra::botaiport {
namespace {
#include "ba_gate.inc"   // kBaSeh[], kBaNoHook[] (generated)
constexpr uint8_t kTrampOk = 2;
const uint32_t kBaA3Owned[] = {0x9C18C0};   // [a3tasks] kA3Fn moveto_statetick_9C18C0 (hooked in game logs 09-12/12)
bool In(const uint32_t* a, size_t n, uint32_t v) { for (size_t i = 0; i < n; i++) if (a[i] == v) return true; return false; }
volatile LONG g_ok, g_tramp;
volatile LONG g_espLogs;

void __cdecl LogBaEsp(int site, uint32_t va, uint32_t got, uint32_t want) {
    if (InterlockedIncrement(&g_espLogs) <= 20)
        Log("BAESP site=%d va=%08X esp got=%08X want=%08X", site, va, got, want);
}
uint8_t* g_pool; size_t g_poolUsed;
void* Trampoline(const uint8_t* bytes, size_t len, uintptr_t cont) {   // whole original prologue + jmp back (TRAMP_OK = position independent)
    if (!g_pool) {
        g_pool = static_cast<uint8_t*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        if (!g_pool) return nullptr;
    }
    if (g_poolUsed + 32 > 0x1000 || len > 16) return nullptr;   // 81 sites x 32 bytes = 2592
    uint8_t* t = g_pool + g_poolUsed; g_poolUsed += 32;
    memcpy(t, bytes, len);
    t[len] = 0xE9; const int32_t rel = static_cast<int32_t>(cont - (reinterpret_cast<uintptr_t>(t) + len + 5)); memcpy(t + len + 1, &rel, 4);
    FlushInstructionCache(GetCurrentProcess(), t, len + 5);
    return t;
}
void Comp(CompStats& s) {
    long long calls = 0, espBad = 0, fallback = 0;
    ba32_stats(&calls, &espBad, &fallback);
    s.calls = calls; s.fallback = fallback; s.bad = espBad; s.mode = "replace";
    Log("BASTAT calls=%lld esp_bad=%lld fallback=%lld", calls, espBad, fallback);
    Log("BSPCHECK bot_aiport_hooked=%ld bot_aiport_calls=%lld bot_aiport_esp_bad=%lld bot_aiport_fallback=%lld bot_aiport_tramp=%ld",
        g_ok, calls, espBad, fallback, g_tramp);
}
}  // namespace

void Install() {
    if (!IniInt("bot_ai", "replace", 0)) return;
    static const char* kKeys[] = {"replace", "groups", "sites", "exclude", "fail_break"};
    char buf[1024];
    for (const char* k : kKeys) {
        IniString("bot_ai", k, "", buf, sizeof buf);
        if (buf[0]) ba32_set_option(k, buf);
    }
    ba32_fail_hook = &LogBaEsp;
    const bool seh = IniInt("bot_ai", "seh", 0) != 0;
    const bool a3 = IniInt("a3tasks", "enabled", 0) != 0;
    int ok = 0, bad = 0, off = 0, sehOff = 0, noHook = 0, a3Off = 0;
    int perGroup[3] = {};
    for (int i = 0; i < ba32_nsites; i++) {
        if (!ba32_want(i)) { ++off; continue; }   // replace=0, groups/exclude, or HOOK_NOTES "KHONG"
        const Ba32Site& s = ba32_sites[i];
        if (In(kBaNoHook, _countof(kBaNoHook), s.va) && !::liftlab::Force(s.va)) { ++noHook; continue; }
        if (!seh && In(kBaSeh, _countof(kBaSeh), s.va)) { ++sehOff; continue; }
        if (a3 && In(kBaA3Owned, _countof(kBaA3Owned), s.va)) { ++a3Off; continue; }
        void* entry = ba32_entry(i);
        if (!entry) { ++bad; continue; }
        if ((s.flags & kTrampOk) && !ba32_orig[i]) {
            ba32_orig[i] = Trampoline(s.prolog, s.n, s.va + s.n);
            if (ba32_orig[i]) InterlockedIncrement(&g_tramp);
        }
        char nm[96]; snprintf(nm, sizeof nm, "bot_ai %s", s.name);
        if (HookJmpCounted(nm, s.va, s.prolog, s.n, entry, CheckedLiftCounter(&ba32_calls[i]))) { ++ok; if (s.group == 1 || s.group == 2) ++perGroup[s.group]; } else ++bad;
    }
    g_ok = ok;
    Log("bot_ai port: %d of %d sites REPLACED by the machine lift (g0 %d, g1 %d; %d not selected / not hookable, %d unverified, "
        "%d SEH off - seh=1, %d left to [a3tasks], %d failed, %ld trampolines) - claude3 port_bot_ai_lift_1211, CHUA THU",
        ok, ba32_nsites, perGroup[1], perGroup[2], off, noHook, sehOff, a3Off, bad, g_tramp);
    if (ok) CompRegister("bot_aiport", "replace", &Comp);
}
}  // namespace ultra::botaiport
