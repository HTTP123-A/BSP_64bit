// pcore_install.cpp (L 11/12): installs the claude3 platform_core port (modules/platform_core, 35 of 67 functions: Profiler,
// StructuredNode, save/profile (bit-exact), PhysicalDirectory, Win32Platform RunLoop / PumpLoadMessages /
// UpdateCursorFocusState; harness PC24/PC53 0 off). tools/check_sites.py 11/12: 35 rows, 0 bad; 6 SEH-frame prologues
// behind seh=1. RunLoop 0xBEC1A0 and UpdateCursorFocusState 0xBECB20 run every frame: only with frame=1 (job: last).
// [platform_core] replace=1 (default 0 = nothing), enable_mask, seh=1, frame=1. CHUA THU in game.
#include "../ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <cstdint>
#include <cstdlib>
#include <cstdio>

extern "C" {
struct Pcore32Site { int fn; uint32_t addr; uint8_t n; uint8_t prolog[11]; uint8_t pop; void* entry; const char* name; };
extern const Pcore32Site pcore32_sites[];
extern const int pcore32_nsites;
extern volatile long pcore32_calls[128];   // round 3
extern volatile long pcore32_pc53[128];
}

namespace ultra::pcoreport {
namespace {
const uint32_t kSeh[] = {0x4C1DD0, 0xCDF500, 0xBE9DF0, 0xBE9F10, 0xBEA680, 0xBF39C0, 0xBEA250, 0xBF4BA0, 0xBF43B0,
                         0xBF1FB0, 0xBEFFA0, 0xB30270, 0xB305F0, 0xBE3820, 0xBF0050, 0xBD2760, 0xBD2A50, 0xBD2B30,
                         0xBF3A80};   // SEH-frame prologue: C++ builds none (seh=1)
const uint32_t kNoHook[] = {0xBF0050};   // not verifiable by hookcheck
bool In(const uint32_t* a, size_t n, uint32_t v) { for (size_t i = 0; i < n; i++) if (a[i] == v) return true; return false; }
volatile LONG g_ok;
void Comp(CompStats& s) {
    long long n = 0, p53 = 0; int used = 0;
    for (int k = 0; k < 128; k++) { n += pcore32_calls[k]; p53 += pcore32_pc53[k]; used += pcore32_calls[k] > 0; }
    s.calls = n; s.mode = "replace";
    Log("BSPCHECK pcoreport_hooked=%ld pcoreport_calls=%lld pcoreport_used=%d pcoreport_pc53=%lld", g_ok, n, used, p53);
}
}  // namespace

void Install() {
    if (!IniInt("platform_core", "replace", 0)) return;
    char buf[64];
    IniString("platform_core", "enable_mask", "0xFFFFFFFFFFFFFFFF", buf, sizeof buf);
    const unsigned long long mask = _strtoui64(buf, nullptr, 0);
    char bufHi[64];
    IniString("platform_core", "enable_mask_hi", "0xFFFFFFFFFFFFFFFF", bufHi, sizeof bufHi);   // sites 64..127
    const unsigned long long maskHi = _strtoui64(bufHi, nullptr, 0);
    const bool seh = IniInt("platform_core", "seh", 0) != 0;
    const bool frame = IniInt("platform_core", "frame", 0) != 0;
    int ok = 0, bad = 0, off = 0, sehOff = 0;
    for (int k = 0; k < pcore32_nsites; k++) {
        const Pcore32Site& s = pcore32_sites[k];
        if (s.fn < 0 || s.fn > 127 || !(s.fn < 64 ? ((mask >> s.fn) & 1) : ((maskHi >> (s.fn - 64)) & 1))) { ++off; continue; }
        if (In(kNoHook, _countof(kNoHook), s.addr)) { ++off; continue; }
        if (!seh && In(kSeh, _countof(kSeh), s.addr)) { ++sehOff; continue; }
        if (!frame && ((s.addr == 0xBEC1A0 && !::liftlab::Has(s.addr)) || s.addr == 0xBECB20)) { ++off; continue; }   // per-frame: frame=1
        char nm[96]; snprintf(nm, sizeof nm, "platform_core %s", s.name);
        if (HookJmpCounted(nm, s.addr, s.prolog, s.n, s.entry, &pcore32_calls[s.fn])) ++ok; else ++bad;
    }
    g_ok = ok;
    Log("platform_core port: %d of %d sites REPLACED by the C++ port (%d off by mask / not hookable, %d SEH off - seh=1, %d failed) - claude3 port_platform_core_1211, CHUA THU",
        ok, pcore32_nsites, off, sehOff, bad);
    if (ok) CompRegister("pcoreport", "replace", &Comp);
}
}  // namespace ultra::pcoreport
