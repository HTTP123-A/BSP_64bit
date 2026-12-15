// appc_install.cpp (L 11/12): installs the claude3 app_core port (modules/app_core, job port_app_core_1211, 62 functions:
// FrameClock, FrameStats, singletons/getters, GameDynamicsList, UnitInstance timers, FlagCloth, FrameJobPool/Scope; harness
// PC24/PC53 0 off, ABI 0 errors). L re-checked all 62 rows with tools/hookcheck.py against out/game/bsp_hybrid.exe: prologue
// bytes equal, every reachable ret == pop.
// [app_core] replace=1 (default 0 = nothing), enable_mask = hex mask of site numbers 0..63 (default all),
// seh=1 adds the 14 functions with an SEH-frame prologue (not rebuilt in C++), jobs=1 adds the job pool / job scope sites
// (fn 1-4, 21: the exe's non-atomic Enqueue is ported as is). Both default 0: the job job's advice is clock/stats/getters
// first, job pool last. CHUA THU in game.
#include "../ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <cstdint>
#include <cstdlib>
#include <cstdio>

extern "C" {
struct Appc32Site { int fn; uint32_t addr; uint8_t n; uint8_t prolog[11]; uint8_t pop; void* entry; const char* name; };
extern const Appc32Site appc32_sites[];
extern const int appc32_nsites;
extern volatile long appc32_calls[256];
extern volatile long appc32_pc53[256];
}

namespace ultra::appcport {
namespace {
const uint32_t kSeh[] = {0xBEDFB0, 0x956600, 0x447B80, 0x419CC0, 0x4C1130, 0x4E1CA0, 0x424C40, 0x4C1E90, 0x437F50,
                         0x4A9890, 0x4DC200, 0x42E740, 0x4C1C50, 0x415350};   // 6A FF / fs:[0] prologue (hookcheck scan 11/12)
const int kJobs[] = {1, 2, 3, 4, 21};   // FrameJobPool_DrainAndWait/Enqueue, FrameJobScope_Enter/Leave, FrameJobPool_GetSingleton
bool IsSeh(uint32_t a) { for (uint32_t s : kSeh) if (s == a) return true; return false; }
bool IsJob(int fn) { for (int j : kJobs) if (j == fn) return true; return false; }
volatile LONG g_ok;
void Comp(CompStats& s) {
    long long n = 0, p53 = 0; int used = 0;
    for (int k = 0; k < 256; k++) { n += appc32_calls[k]; p53 += appc32_pc53[k]; used += appc32_calls[k] > 0; }
    s.calls = n; s.mode = "replace";
    Log("BSPCHECK appcport_hooked=%ld appcport_calls=%lld appcport_used=%d appcport_pc53=%lld", g_ok, n, used, p53);
}
}  // namespace

void Install() {
    if (!IniInt("app_core", "replace", 0)) return;
    char buf[64];
    IniString("app_core", "enable_mask", "0xFFFFFFFFFFFFFFFF", buf, sizeof buf);
    const unsigned long long mask = _strtoui64(buf, nullptr, 0);
    const bool seh = IniInt("app_core", "seh", 0) != 0, jobs = IniInt("app_core", "jobs", 0) != 0;
    int ok = 0, bad = 0, off = 0, sehOff = 0, jobOff = 0;
    for (int k = 0; k < appc32_nsites; k++) {
        const Appc32Site& s = appc32_sites[k];
        if (s.fn < 0 || s.fn > 63 || !((mask >> s.fn) & 1)) { ++off; continue; }
        if (IsJob(s.fn) && !jobs && !(s.fn >= 1 && s.fn <= 4 && ::liftlab::Has(s.addr)) && !::liftlab::Force(s.addr)) { ++jobOff; continue; }
        if (IsSeh(s.addr) && !seh) { ++sehOff; continue; }
        char nm[96]; snprintf(nm, sizeof nm, "app_core %s", s.name);
        if (HookJmpCounted(nm, s.addr, s.prolog, s.n, s.entry, &appc32_calls[s.fn])) ++ok; else ++bad;
    }
    g_ok = ok;
    Log("app_core: %d of %d sites REPLACED by the C++ port (%d off by mask, %d job-pool off - jobs=1, %d SEH off - seh=1, %d failed) - claude3 port_app_core_1211, CHUA THU",
        ok, appc32_nsites, off, jobOff, sehOff, bad);
    if (ok) CompRegister("appcport", "replace", &Comp);
}
}  // namespace ultra::appcport
