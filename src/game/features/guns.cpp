// GUNS (08/12, session L for guns-cpp B5): installs the site table of MOD\migrate\guns\src\guns_game32.cpp
// (HOOK_NOTES.md). Tier A (fn 1/2/3/30/31/32/34): copy the checked prologue to a trampoline + jmp back, guns32_orig[fn] =
// trampoline, then jmp entry at the exe address; the wrapper returns the exe's result and logs "GUNSHADOW fn=N diff ...".
// Tier B (replace only, 09/12): checked prologue from guns32_tierb_prolog[] (guns_game32.cpp), jmp entry, no trampoline.
// Callers: fn 20/33/40 are vtable slots, 0x70C210 direct callers read no register after the call (callsite_regs 09/12).
// Do not enable [prof] with tier B replace: lg_prof also hooks 0x70C370.
// guns32_shadow_report() runs every report_s seconds on a small thread (counters are Interlocked, Log is locked).
//   [guns]
//   enabled=1        ; tier A shadow
//   replace_mask=0   ; hex or decimal bit mask fn -> C++ only (tier A and tier B bits honoured)
//   report_s=10
#include <cstdlib>
#include <cstring>
#include "ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"

extern "C" {
struct Guns32Site { int fn; uint32_t addr; uint8_t nprolog; char tier; void* entry; const char* name; };
extern const Guns32Site guns32_sites[];
extern const int guns32_nsites;
struct Guns32Prolog { int fn; uint8_t n; uint8_t bytes[8]; };   // guns-cpp 09/12: tier B prologues read from bsp_vanilla.exe
extern const Guns32Prolog guns32_tierb_prolog[];
extern const int guns32_ntierb_prolog;
extern void* guns32_orig[64];
extern volatile unsigned long long guns_enable_mask;
extern void(__cdecl* guns32_log)(const char*);
void guns32_shadow_report();
volatile long* guns32_entry_counter(int fn);
void guns32_comp_stats(long long* calls, long long* fallback, long long* bad, const char** mode);   // 09/12 guns-cpp: COMP line
// claude2 fast_guns (migrate\guns\fast, guns-cpp reviewed 09/12, L merged): fast entries registered into guns_game32's
// wrappers; guns32_fast_sites[] is NOT hooked (same addresses as guns32_sites[]), hooks stay as they are
int guns32_fast_init(int fast, int shadow);
struct Guns32FastSite { int fn; uint32_t addr; uint8_t nprolog; char tier; void* entry; const char* name; };
extern const Guns32FastSite guns32_fast_sites[];
extern const int guns32_fast_nsites;
void guns_fast_register(int fn, void* entry);
unsigned long long guns_fast_registered_mask();
extern volatile unsigned long long guns_fast_mask;
extern volatile long guns_fast_check;
}

namespace ultra::guns {
namespace {
struct Prolog { int fn; uint8_t bytes[8]; };
// checked against the vanilla exe (08/12, L): every prologue is whole instructions with no relative operand
const Prolog kProlog[] = {
    {1, {0x51, 0x56, 0x8B, 0xF1, 0xD9, 0x06}},
    {2, {0xD9, 0x44, 0x24, 0x04, 0xD8, 0x64, 0x24, 0x08}},
    {3, {0xD9, 0x44, 0x24, 0x0C, 0xD9, 0xC0}},
    {34, {0xD9, 0x44, 0x24, 0x04, 0xD8, 0x44, 0x24, 0x08}},
    {30, {0x83, 0xEC, 0x10, 0xD9, 0x01}},
    {31, {0xD9, 0x44, 0x24, 0x04, 0x83, 0xEC, 0x18}},
    {32, {0xF3, 0x0F, 0x10, 0x05, 0x58, 0x39, 0xCE, 0x00}},
};
int g_reportS = 10;

void __cdecl LogLine(const char* s) { Log("%s", s); }

DWORD WINAPI ReportThread(void*) {
    for (;;) {
        Sleep(static_cast<DWORD>(g_reportS) * 1000);
        guns32_shadow_report();
    }
}

void GunsComp(ultra::CompStats& s) { guns32_comp_stats(&s.calls, &s.fallback, &s.bad, &s.mode); }

const uint8_t* PrologFor(int fn) {
    for (const auto& p : kProlog)
        if (p.fn == fn) return p.bytes;
    return nullptr;
}
}  // namespace

void Install() {
    guns32_log = &LogLine;
    char mask[32] = {};
    IniString("guns", "replace_mask", "0", mask, sizeof mask);
    const unsigned long long m = strtoull(mask, nullptr, 0);
    g_reportS = IniInt("guns", "report_s", 10);
    if (g_reportS < 1) g_reportS = 1;
    guns_enable_mask = m;                                // before any jmp goes in
    // [guns] fast=1 (default 0): register the fast entries before the hooks go in; 0 = no claude2-style shadow,
    // guns_game32's FASTCHK compares 1/fast_check tier-A calls with the bit-exact path
    if (IniInt("guns", "fast", 0) && guns32_fast_init(1, 0)) {
        for (int i = 0; i < guns32_fast_nsites; ++i) guns_fast_register(guns32_fast_sites[i].fn, guns32_fast_sites[i].entry);
        char fm[32] = {};
        IniString("guns", "fast_mask", "", fm, sizeof fm);
        const unsigned long long want = fm[0] ? strtoull(fm, nullptr, 0) : ~0ull;
        guns_fast_check = IniInt("guns", "fast_check", 64);
        guns_fast_mask = want & guns_fast_registered_mask();
        Log("guns: fast mask %llX (registered %llX, check 1/%ld)", guns_fast_mask, guns_fast_registered_mask(), guns_fast_check);
    }
    // opt_release_preset (claude2 09/12, CHUA THU): [guns] shadow=0 (preset=release) = a tier-A site that is neither in
    // replace_mask nor a fast entry is NOT hooked: the exe runs it natively (today its wrapper runs exe + C++ + compare on
    // EVERY call, guns_game32.cpp Shadow(fn) has no sampling). Default 1 = as before.
    const bool shadow = IniInt("guns", "shadow", 1) != 0;
    int a = 0, r = 0, skipped = 0, plain = 0;
    for (int i = 0; i < guns32_nsites; ++i) {
        const Guns32Site& s = guns32_sites[i];
        const bool replace = s.fn < 64 && ((m >> s.fn) & 1ull);
        if (s.tier != 'A') {                             // tier B: replace only, no trampoline (C++ does the whole function)
            if (!replace) continue;
            const Guns32Prolog* pp = nullptr;
            for (int k = 0; k < guns32_ntierb_prolog; ++k)
                if (guns32_tierb_prolog[k].fn == s.fn) pp = &guns32_tierb_prolog[k];
            static const Guns32Prolog axFire = {8, 8, {0x56, 0x8B, 0xF1, 0xE8, 0x48, 0xB9, 0xED, 0xFF}};   // ax 13/12: 84C4E0, whole body replaced, no trampoline needed
            if (s.addr == ::game::exe::fn::script::STGun_FireIfReady) { if (!::liftlab::Force(::game::exe::fn::script::STGun_FireIfReady)) continue; pp = &axFire; }
            if (!pp || pp->n < 5 || pp->n > 8) { Log("guns: fn %d %s tier B has no checked prologue - skipped", s.fn, s.name); ++skipped; continue; }
            if (memcmp(reinterpret_cast<const void*>(static_cast<uintptr_t>(s.addr)), pp->bytes, pp->n) != 0) {
                Log("guns: fn %d %s: bytes at %08X are not the original - skipped", s.fn, s.name, s.addr);
                ++skipped;
                continue;
            }
            guns32_orig[s.fn] = nullptr;
            char nameB[64];
            wsprintfA(nameB, "guns fn %d %s", s.fn, s.name);
            if (HookJmpCounted(nameB, s.addr, pp->bytes, pp->n, s.entry, guns32_entry_counter(s.fn))) ++r; else ++skipped;
            continue;
        }
        if (!replace && !shadow && !(s.fn < 64 && ((guns_fast_mask >> s.fn) & 1ull))) { ++plain; continue; }   // exe only, no hook
        const uint8_t* orig = PrologFor(s.fn);
        if (!orig || s.nprolog < 5 || s.nprolog > 8) { Log("guns: fn %d %s has no checked prologue - skipped", s.fn, s.name); ++skipped; continue; }
        if (memcmp(reinterpret_cast<const void*>(static_cast<uintptr_t>(s.addr)), orig, s.nprolog) != 0) {
            Log("guns: fn %d %s: bytes at %08X are not the original - skipped", s.fn, s.name, s.addr);
            ++skipped;
            continue;
        }
        if (!replace) {
            auto* t = static_cast<uint8_t*>(VirtualAlloc(nullptr, 32, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
            if (!t) { Log("guns: trampoline alloc failed for fn %d", s.fn); ++skipped; continue; }
            memcpy(t, orig, s.nprolog);
            t[s.nprolog] = 0xE9;
            const int32_t rel = static_cast<int32_t>((s.addr + s.nprolog) - (reinterpret_cast<uintptr_t>(t) + s.nprolog + 5));
            memcpy(t + s.nprolog + 1, &rel, 4);
            FlushInstructionCache(GetCurrentProcess(), t, 32);
            guns32_orig[s.fn] = t;                       // before the jmp goes in
        }
        char name[64];
        wsprintfA(name, "guns fn %d %s", s.fn, s.name);
        if (HookJmpCounted(name, s.addr, orig, s.nprolog, s.entry, guns32_entry_counter(s.fn))) (replace ? r : a)++;
        else if (!replace) guns32_orig[s.fn] = nullptr;
    }
    if (a + r) CloseHandle(CreateThread(nullptr, 0, &ReportThread, nullptr, 0, nullptr));
    Log("guns: B5 shadow %d site(s), replace %d, skipped %d, exe-only %d (shadow=%d; replace_mask %s, report every %d s)", a, r, skipped,
        plain, int(shadow), mask, g_reportS);
    if (a + r) ultra::CompRegister("guns", guns_enable_mask ? "replace" : "shadow", &GunsComp);
}
}  // namespace ultra::guns
