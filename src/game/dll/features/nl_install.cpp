extern "C" { extern volatile long nl32_calls[]; }
// nl_install.cpp (claude3 g5_install_net_lift_1212, 12/12): installs the net_lift machine lift (modules/net_lift = claude3
// port_net_lift_1211: 229 sites, 161 hookable per HOOK_NOTES.md "hook" = co; group 1 = g0 [0x451E50..0x770D40],
// group 2 = g1 [0x770FF0..0xCD6F03]; mkgame32 layer src/nl_game32.cpp + nl_game32_g0/g1.cpp, stubs nl32_l_<va>).
// Same recipe as ba_install.cpp / effect_install.cpp: [net_lift] keys go to nl32_set_option; nl32_want(i) picks the sites
// (replace=0 = none, only NL32_HOOKABLE rows); HookJmp(va, prolog, n, nl32_entry(i)) checks the original bytes and adds the
// register-keeping thunk when [hook] preserve_regs=1 (keepregs.inc has 16 hookable net_lift VAs). Trampolines (NL32_TRAMP_OK) feed
// the lift's out-of-stack fallback.
// SECURITY (TASK g5): most sites are xlive (GFWL) callers. The lift runs ONLY with our own offline xlive
// (MOD/migrate/xlive/stub, marker export BspXliveStub_Version @10001): before hooking anything, every xlive.dll IAT slot of
// the exe must point into the loaded stub module; otherwise nothing is installed (no override key on purpose).
// Extra gates (agents/claude3/g5_install_net_lift_1212/audit_nl.py -> nl_gate.inc): SEH-frame prologues need seh=1;
// kNlNoHook = hookcheck failures on bsp_hybrid.exe, a runtime patch inside the lifted body (0xA40DF0: the xlive stub NOPs
// the call at 0xA40F5E, the lift would undo that), and sites that call an xlive import whose stdcall arg count is not
// vetted (g5_vet_imports_1212) - sites= cannot force them.
// [net_lift] replace=1 (default 0), groups=0x3, sites=, exclude= (hex VA lists), fail_break=0, seh=0. CHUA THU in game.
#include "../ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>

extern "C" {
struct Nl32Site {   // = modules/net_lift/src/nl_game32.cpp
    int idx; uint32_t va; char conv; uint8_t pop; uint8_t group; uint8_t flags;
    void* lift_entry; void* hand_entry; const char* name; const char* why; uint8_t n; uint8_t prolog[16];
};
extern const Nl32Site nl32_sites[];
extern const int nl32_nsites;
extern void* nl32_orig[];
extern void(__cdecl* nl32_fail_hook)(int site, uint32_t va, uint32_t got, uint32_t want);
void* nl32_entry(int i);
int nl32_want(int i);
int nl32_set_option(const char* key, const char* val);
void nl32_stats(long long* calls, long long* esp_bad, long long* fallback);
}

namespace ultra::netlift {
namespace {
#include "nl_gate.inc"   // kNlSeh[], kNlNoHook[] (generated)
constexpr uint8_t kTrampOk = 2;
bool In(const uint32_t* a, size_t n, uint32_t v) { for (size_t i = 0; i < n; i++) if (a[i] == v) return true; return false; }
volatile LONG g_ok, g_tramp;
volatile LONG g_espLogs;

void __cdecl LogNlEsp(int site, uint32_t va, uint32_t got, uint32_t want) {
    if (InterlockedIncrement(&g_espLogs) <= 20)
        Log("NLESP site=%d va=%08X esp got=%08X want=%08X", site, va, got, want);
}

// Every xlive.dll import slot of the game exe must resolve into the loaded module that exports BspXliveStub_Version
// (our offline stub). Returns the number of xlive slots checked (> 0) or a negative reason code.
int CheckOwnXlive(const char** why) {
    HMODULE x = GetModuleHandleA("xlive.dll");
    if (!x) { *why = "xlive.dll not loaded"; return -1; }
    using VerFn = const char*(__stdcall*)();
    const auto ver = reinterpret_cast<VerFn>(GetProcAddress(x, "BspXliveStub_Version"));
    if (!ver || reinterpret_cast<FARPROC>(ver) != GetProcAddress(x, MAKEINTRESOURCEA(10001))) {
        *why = "xlive.dll is not our stub (no BspXliveStub_Version @10001)"; return -2;
    }
    const char* v = ver();
    if (!v || strncmp(v, "xlive_stub B18", 14) != 0) { *why = "xlive.dll version string is not xlive_stub B18*"; return -6; }
    const auto* xd = reinterpret_cast<const IMAGE_DOS_HEADER*>(x);
    const auto* xn = reinterpret_cast<const IMAGE_NT_HEADERS32*>(reinterpret_cast<const uint8_t*>(x) + xd->e_lfanew);
    const uintptr_t lo = reinterpret_cast<uintptr_t>(x), hi = lo + xn->OptionalHeader.SizeOfImage;
    const auto* base = reinterpret_cast<const uint8_t*>(GetModuleHandleA(nullptr));
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(base + reinterpret_cast<const IMAGE_DOS_HEADER*>(base)->e_lfanew);
    const IMAGE_DATA_DIRECTORY& dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (!dir.VirtualAddress) { *why = "exe has no import directory"; return -3; }
    int slots = 0;
    for (const auto* d = reinterpret_cast<const IMAGE_IMPORT_DESCRIPTOR*>(base + dir.VirtualAddress); d->Name; ++d) {
        if (_stricmp(reinterpret_cast<const char*>(base + d->Name), "xlive.dll") != 0) continue;
        for (const auto* t = reinterpret_cast<const uint32_t*>(base + d->FirstThunk); *t; ++t, ++slots)
            if (*t < lo || *t >= hi) { *why = "an xlive.dll IAT slot points outside our stub"; return -4; }
    }
    if (!slots) { *why = "exe imports nothing from xlive.dll"; return -5; }
    *why = "";
    return slots;
}

uint8_t* g_pool; size_t g_poolUsed;
void* Trampoline(const uint8_t* bytes, size_t len, uintptr_t cont) {   // whole original prologue + jmp back (TRAMP_OK = position independent)
    if (!g_pool) {
        g_pool = static_cast<uint8_t*>(VirtualAlloc(nullptr, 0x2000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        if (!g_pool) return nullptr;
    }
    if (g_poolUsed + 32 > 0x2000 || len > 16) return nullptr;   // 229 sites x 32 bytes = 7328
    uint8_t* t = g_pool + g_poolUsed; g_poolUsed += 32;
    memcpy(t, bytes, len);
    t[len] = 0xE9; const int32_t rel = static_cast<int32_t>(cont - (reinterpret_cast<uintptr_t>(t) + len + 5)); memcpy(t + len + 1, &rel, 4);
    FlushInstructionCache(GetCurrentProcess(), t, len + 5);
    return t;
}
void Comp(CompStats& s) {
    long long calls = 0, espBad = 0, fallback = 0;
    nl32_stats(&calls, &espBad, &fallback);
    s.calls = calls; s.fallback = fallback; s.bad = espBad; s.mode = "replace";
    Log("NLSTAT calls=%lld esp_bad=%lld fallback=%lld", calls, espBad, fallback);
    Log("BSPCHECK net_lift_hooked=%ld net_lift_calls=%lld net_lift_esp_bad=%lld net_lift_fallback=%lld net_lift_tramp=%ld",
        g_ok, calls, espBad, fallback, g_tramp);
}
}  // namespace

int OwnXlive(const char** why) { return CheckOwnXlive(why); }

void Install() {
    const bool iniOn = IniInt("net_lift", "replace", 0) != 0;
    bool lab = false;   // ax 13/12: [lift_lab] multiplayer=1 lists single rows (same xlive guard below)
    for (int i = 0; i < nl32_nsites && !lab; i++) lab = ::liftlab::Force(nl32_sites[i].va);
    if (!iniOn && !lab) return;
    const char* why = "";
    const int slots = CheckOwnXlive(&why);
    if (slots <= 0) {
        Log("net_lift port: NOT installed - %s (net_lift runs only with our offline xlive stub, MOD/migrate/xlive)", why);
        Log("BSPCHECK net_lift_hooked=0 net_lift_xlive_guard=%d", slots);
        return;
    }
    static const char* kKeys[] = {"replace", "groups", "sites", "exclude", "fail_break"};
    char buf[1024];
    for (const char* k : kKeys) {
        IniString("net_lift", k, "", buf, sizeof buf);
        if (buf[0]) nl32_set_option(k, buf);
    }
    if (lab) nl32_set_option("replace", "1");
    nl32_fail_hook = &LogNlEsp;
    const bool seh = IniInt("net_lift", "seh", 0) != 0;
    int ok = 0, bad = 0, off = 0, sehOff = 0, noHook = 0;
    int perGroup[3] = {};
    for (int i = 0; i < nl32_nsites; i++) {
        if (!nl32_want(i)) { ++off; continue; }   // replace=0, groups/exclude, or HOOK_NOTES "KHONG"
        const Nl32Site& s = nl32_sites[i];
        const bool forced = ::liftlab::Force(s.va);
        if (!iniOn && !forced) { ++off; continue; }
        if (s.n < 5) { ++noHook; continue; }
        if (In(kNlNoHook, _countof(kNlNoHook), s.va) && !forced) { ++noHook; continue; }
        if (!seh && In(kNlSeh, _countof(kNlSeh), s.va) && !forced) { ++sehOff; continue; }
        void* entry = nl32_entry(i);
        if (!entry) { ++bad; continue; }
        if ((s.flags & kTrampOk) && !nl32_orig[i]) {
            nl32_orig[i] = Trampoline(s.prolog, s.n, s.va + s.n);
            if (nl32_orig[i]) InterlockedIncrement(&g_tramp);
        }
        char nm[96]; snprintf(nm, sizeof nm, "net_lift %s", s.name);
        if (HookJmpCounted(nm, s.va, s.prolog, s.n, entry, CheckedLiftCounter(&nl32_calls[i]))) { ++ok; if (s.group == 1 || s.group == 2) ++perGroup[s.group]; } else ++bad;
    }
    g_ok = ok;
    Log("net_lift port: %d of %d sites REPLACED by the machine lift (g0 %d, g1 %d; %d not selected / not hookable, %d gated "
        "(hookcheck / body patch / unvetted import), %d SEH off - seh=1, %d failed, %ld trampolines; xlive stub verified, %d IAT slots) "
        "- claude3 port_net_lift_1211, CHUA THU",
        ok, nl32_nsites, perGroup[1], perGroup[2], off, noHook, sehOff, bad, g_tramp, slots);
    if (ok) CompRegister("net_lift", "replace", &Comp);
}
}  // namespace ultra::netlift
