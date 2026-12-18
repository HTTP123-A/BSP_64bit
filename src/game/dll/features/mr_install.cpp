// mr_install.cpp (L 11/12): installs the claude3 mission_rules port round 1 (modules/mission_rules, 34 functions:
// WarningManager, PowerUp, Marker, Recon, MapPing, LogicalDialog, ProximityTrigger, RepairZone, SpawnRequest_TryFrame
// 0x949300; harness PC24/PC53 0 off). L checked all 34 rows with tools/check_sites.py against out/game/bsp_hybrid.exe:
// bytes, flow rets, live-in, 0 bad. The 7 SEH functions of the job's list stay behind seh=1. 0x94C8F0's prologue is a
// call rel32 (overwritten whole, never executed).
// Round 2 (52 rows): 22 SEH-frame functions (job list + check_sites) behind seh=1, incl. per-frame DrainOneRequest 94C490.
// [mission_rules] replace=1 (default 0 = nothing), enable_mask = hex bit mask of site numbers (default all), seh=1. CHUA THU.
#include "../ultra.h"
#include <windows.h>
#include <cstdint>
#include <cstdlib>
#include <cstdio>

extern "C" {
struct Mr32Site { int fn; uint32_t addr; uint8_t n; uint8_t prolog[11]; uint8_t pop; void* entry; const char* name; };
extern const Mr32Site mr32_sites[];
extern const int mr32_nsites;
extern volatile long mr32_calls[256];   // round 5: MR_MAX_FN 256
extern volatile long mr32_pc53[256];
}

namespace ultra::mrport {
namespace {
const uint32_t kSeh[] = {0x8053C0, 0x96BF70, 0x8E8C30, 0x8EB110, 0x6DC1A0, 0x97FF90, 0x980070, 0x977CD0, 0x96EF60,
                         0x97F970, 0x97FBB0, 0x975AC0, 0x806B10, 0x8EAB00, 0x8E8A30, 0x984EB0, 0x983F50, 0x982120,
                         0x983780, 0x9832F0, 0x94C490, 0x97BBC0, 0x985F30, 0x980E50, 0x986B00, 0x982C50, 0x9813A0,
                         0x8EDDC0, 0x8EADA0, 0x94B600, 0x94BFF0, 0x988510, 0x703FF0, 0x705E00, 0x948CC0, 0x6D8FC0,
                         0x6DE5C0, 0x884FC0, 0x886840, 0x800160, 0x83B120, 0x8D78D0, 0xA77F80, 0x66E510, 0x49C000,
                         0x4CB2F0, 0x750090, 0x809880, 0x958E90, 0x706160, 0x706FC0, 0x733DC0, 0x805240, 0x805680,
                         0x805D90, 0x805F60, 0x8E6170, 0x8EC650, 0x98A020, 0x975540, 0x979990, 0x97E360, 0x97F570,
                         0x978A70};   // SEH-frame prologue: C++ builds none (seh=1)
const uint32_t kNoHook[] = {0};   // not verifiable by hookcheck (none in round 4)
bool In(const uint32_t* a, size_t n, uint32_t v) { for (size_t i = 0; i < n; i++) if (a[i] == v) return true; return false; }
volatile LONG g_ok;
void Comp(CompStats& s) {
    long long n = 0, p53 = 0; int used = 0;
    for (int k = 0; k < 256; k++) { n += mr32_calls[k]; p53 += mr32_pc53[k]; used += mr32_calls[k] > 0; }
    s.calls = n; s.mode = "replace";
    Log("BSPCHECK mrport_hooked=%ld mrport_calls=%lld mrport_used=%d mrport_pc53=%lld", g_ok, n, used, p53);
}
}  // namespace

void Install() {
    if (!IniInt("mission_rules", "replace", 0)) return;
    char buf[64];
    unsigned long long masks[4];   // enable_mask, _hi, _hi2, _hi3 = sites 0-63, 64-127, 128-191, 192-255 (default all)
    const char* keys[4] = {"enable_mask", "enable_mask_hi", "enable_mask_hi2", "enable_mask_hi3"};
    for (int m = 0; m < 4; m++) { IniString("mission_rules", keys[m], "0xFFFFFFFFFFFFFFFF", buf, sizeof buf); masks[m] = _strtoui64(buf, nullptr, 0); }
    const bool seh = IniInt("mission_rules", "seh", 0) != 0;
    int ok = 0, bad = 0, off = 0, sehOff = 0;
    for (int k = 0; k < mr32_nsites; k++) {
        const Mr32Site& s = mr32_sites[k];
        if (s.fn < 0 || s.fn > 255 || !((masks[s.fn >> 6] >> (s.fn & 63)) & 1)) { ++off; continue; }
        if (In(kNoHook, _countof(kNoHook), s.addr)) { ++off; continue; }
        if (!seh && In(kSeh, _countof(kSeh), s.addr)) { ++sehOff; continue; }
        char nm[96]; snprintf(nm, sizeof nm, "mission_rules %s", s.name);
        if (HookJmpCounted(nm, s.addr, s.prolog, s.n, s.entry, &mr32_calls[s.fn])) ++ok; else ++bad;
    }
    g_ok = ok;
    Log("mission_rules port: %d of %d sites REPLACED by the C++ port (%d off by mask / not hookable, %d SEH off - seh=1, %d failed) - claude3 port_mission_rules_1211, CHUA THU",
        ok, mr32_nsites, off, sehOff, bad);
    if (ok) CompRegister("mrport", "replace", &Comp);
}
}  // namespace ultra::mrport
