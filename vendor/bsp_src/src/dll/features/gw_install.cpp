// gw_install.cpp (L 11/12): installs the claude3 game_world port round 1 (modules/game_world, 21 functions: world/entity
// loop, fixed-step children, SpatialIndex; RunFixedSimulationSteps 0x875BB0 reuses migrate/frame FixedStepCpp; harness
// PC24/PC53 0 off, ABI checked). L re-checked all 21 rows with tools/hookcheck.py against out/game/bsp_hybrid.exe:
// prologue bytes, every reachable ret == pop, no undeclared live-in register, no SEH prologue.
// Round 2 (04:31): 74 rows; 17 SEH-frame prologues behind seh=1, B6DFA0 (indirect jump) left out.
// [game_world] replace=1 (default 0 = nothing), enable_mask = hex bit mask of site numbers (default all), seh=1.
// Bits 1 and 13 (0x904BF0, 0x875160) are where a frameloop probe would sit (probes=1/jobs=1): gw installs LAST in main.cpp,
// so such a probe wins and HookJmp refuses the second hook (bytes changed). CHUA THU in game.
#include "../ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <cstdint>
#include <cstdlib>
#include <cstdio>

extern "C" {
struct Gw32Site { int fn; uint32_t addr; uint8_t n; uint8_t prolog[11]; uint8_t pop; void* entry; const char* name; };
extern const Gw32Site gw32_sites[];
extern const int gw32_nsites;
extern volatile long gw32_calls[160];   // round 4: GW_MAX_FN = 160
extern volatile long gw32_pc53[160];
extern volatile int gw32_lift_checks;   // o_port_entry_cost step a: [hook] lift_checks
}

namespace ultra::gwport {
namespace {
const uint32_t kSeh[] = {0xB724E0, 0x47BEC0, 0x653400, 0x6E0860, 0x6587C0, 0x7B3FC0, 0x694280, 0x694A60, 0x6956A0,
                         0x9FCFD0, 0x4A9800, 0x781F60, 0x7B4400, 0x4C86A0, 0x4D0FC0, 0x4D94F0, 0x4CA2F0, 0x98C510,
                         0x9273A0, 0xB6F440, 0xB6F5A0, 0x4E4A40, 0x6952A0, 0x694850, 0x6944C0, 0x695F90, 0x5A3EF0,
                         0x780DB0, 0x4DC6A0, 0x6F7360, 0x4E5540, 0x77FAD0, 0x766FC0, 0x4E1D70, 0x4DCF90, 0x4DDB90,
                         0x781910};   // SEH-frame prologue: C++ builds none (seh=1)
const uint32_t kNoHook[] = {0xB6DFA0};   // not verifiable by hookcheck
bool In(const uint32_t* a, size_t n, uint32_t v) { for (size_t i = 0; i < n; i++) if (a[i] == v) return true; return false; }
volatile LONG g_ok;
void Comp(CompStats& s) {
    long long n = 0, p53 = 0; int used = 0;
    for (int k = 0; k < 160; k++) { n += gw32_calls[k]; p53 += gw32_pc53[k]; used += gw32_calls[k] > 0; }
    s.calls = n; s.mode = "replace";
    Log("BSPCHECK gwport_hooked=%ld gwport_calls=%lld gwport_used=%d gwport_pc53=%lld", g_ok, n, used, p53);
}
}  // namespace

void Install() {
    if (!IniInt("game_world", "replace", 0)) return;
    gw32_lift_checks = IniInt("hook", "lift_checks", 0) ? 1 : 0;   // once, before any HookJmp (1 = today's counters)
    char buf[64];
    unsigned long long masks[3];   // enable_mask, _hi, _hi2 = sites 0-63, 64-127, 128-159 (default all)
    const char* keys[3] = {"enable_mask", "enable_mask_hi", "enable_mask_hi2"};
    for (int m = 0; m < 3; m++) { IniString("game_world", keys[m], "0xFFFFFFFFFFFFFFFF", buf, sizeof buf); masks[m] = _strtoui64(buf, nullptr, 0); }
    const bool seh = IniInt("game_world", "seh", 0) != 0;
    int ok = 0, bad = 0, off = 0, sehOff = 0;
    for (int k = 0; k < gw32_nsites; k++) {
        const Gw32Site& s = gw32_sites[k];
        if (s.fn < 0 || s.fn > 159 || !((masks[s.fn >> 6] >> (s.fn & 63)) & 1)) { ++off; continue; }
        if (In(kNoHook, _countof(kNoHook), s.addr) && !::liftlab::Has(s.addr)) { ++off; continue; }
        if (!seh && In(kSeh, _countof(kSeh), s.addr)) { ++sehOff; continue; }
        char nm[96]; snprintf(nm, sizeof nm, "game_world %s", s.name);
        if (HookJmpCounted(nm, s.addr, s.prolog, s.n, s.entry, &gw32_calls[s.fn])) ++ok; else ++bad;
    }
    g_ok = ok;
    Log("game_world port: %d of %d sites REPLACED by the C++ port (%d off by mask / not hookable, %d SEH off - seh=1, %d failed) - claude3 port_game_world_1211, CHUA THU",
        ok, gw32_nsites, off, sehOff, bad);
    if (ok) CompRegister("gwport", "replace", &Comp);
}
}  // namespace ultra::gwport
