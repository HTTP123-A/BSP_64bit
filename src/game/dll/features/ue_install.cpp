// ue_install.cpp (L 11/12): installs the claude3 unit_entity port round 1 (modules/unit_entity, 60 functions:
// UnitInstance_Update 0x8255B0, UpdatePropellers 0x834E90 (re-creates the hybrid RUDDER_LAG + RADAR_SPIN patches),
// PropSpray, SensorsDetect, AirOps/LandFort/Projectile; harness PC24/PC53 0 off). tools/check_sites.py 11/12: 60 rows;
// 6 SEH-frame prologues behind seh=1. Site 16 (0x834E90) flows into the RADAR_SPIN cave (0xCE1E00, return through
// jmp [0xCE1FD4]) which hookcheck cannot follow: it needs props=1 (and seh=1, it has an SEH frame) and installs only when
// ue32_propellers_patch_state() >= 0 (the known vanilla / hybrid bytes).
// Round 2: 110 sites, fn to 114, prolog[16], calls[256]; native-only 95ABE0 / 821E80 / 6CDC70 are not in the table. The C++
// propellers intentionally do NOT copy the RADAR_SPIN xmm1 clobber (HOOK_NOTES).
// [unit_entity] replace=1 (default 0 = nothing), enable_mask / _hi / _hi2 / _hi3, seh=1, props=1. CHUA THU in game.
#include "../ultra.h"
#include <windows.h>
#include <cstdint>
#include <cstdlib>
#include <cstdio>

extern "C" {
struct Ue32Site { int fn; uint32_t addr; uint8_t n; uint8_t prolog[16]; uint8_t pop; void* entry; const char* name; };   // round 2 layout
extern const Ue32Site ue32_sites[];
extern const int ue32_nsites;
int __cdecl ue32_propellers_patch_state();
extern volatile long ue32_calls[256];   // round 2
extern volatile long ue32_pc53[256];
extern volatile int ue32_lift_checks;   // o_port_entry_cost step a: [hook] lift_checks
}

namespace ultra::ueport {
namespace {
const uint32_t kSeh[] = {0x479FE0, 0x834E90, 0x8255B0, 0x6BC690, 0x6EBFF0, 0x747000, 0x957740, 0x4B1F90, 0x47A800,
                         0x489F30, 0x77EED0, 0x4E7F90, 0x4F2660, 0x6E25A0, 0x6E7B00, 0x929E50, 0x6F3FE0, 0x87C700,
                         0x743F90, 0x4CEE30, 0x7112E0, 0x934150, 0x7135C0, 0x711C60, 0x939E50, 0x92D1F0, 0x92A240,
                         0x92A040, 0x925780, 0x9583C0, 0x958A30, 0x959230, 0x8196B0, 0x81EC00, 0x81C550, 0x818EA0,
                         0x851850, 0x965480, 0x816E30, 0x81ED40, 0x81F3A0, 0x824B60, 0x808F90, 0x6C7E20, 0x6C0B50,
                         0x6CA410, 0x6C47F0, 0x6C83B0, 0x6C3F80, 0x74DFC0, 0x742C10, 0x4F0DB0, 0x4F2700, 0x6E6C20,
                         0x6E8430, 0x6FD210, 0x7AC2C0, 0x6ED690, 0x77B0C0, 0x720180, 0x4581E0, 0x6CADD0};   // SEH-frame prologue: C++ builds none (seh=1)
const uint32_t kNoHook[] = {0};   // sync_gate: allow 0x834E90 (propellers, gated by props=1 below)   // 0x834E90 propellers is gated by props=1 below, not here   // not verifiable by hookcheck
bool In(const uint32_t* a, size_t n, uint32_t v) { for (size_t i = 0; i < n; i++) if (a[i] == v) return true; return false; }
volatile LONG g_ok;
void Comp(CompStats& s) {
    long long n = 0, p53 = 0; int used = 0;
    for (int k = 0; k < 256; k++) { n += ue32_calls[k]; p53 += ue32_pc53[k]; used += ue32_calls[k] > 0; }
    s.calls = n; s.mode = "replace";
    Log("BSPCHECK ueport_hooked=%ld ueport_calls=%lld ueport_used=%d ueport_pc53=%lld", g_ok, n, used, p53);
}
}  // namespace

void Install() {
    if (!IniInt("unit_entity", "replace", 0)) return;
    ue32_lift_checks = IniInt("hook", "lift_checks", 0) ? 1 : 0;   // once, before any HookJmp (1 = today's counters)
    char buf[64];
    unsigned long long masks[4];   // enable_mask, _hi, _hi2, _hi3 = sites 0-63, 64-127, 128-191, 192-255 (default all)
    const char* keys[4] = {"enable_mask", "enable_mask_hi", "enable_mask_hi2", "enable_mask_hi3"};
    for (int m = 0; m < 4; m++) { IniString("unit_entity", keys[m], "0xFFFFFFFFFFFFFFFF", buf, sizeof buf); masks[m] = _strtoui64(buf, nullptr, 0); }
    const bool seh = IniInt("unit_entity", "seh", 0) != 0;
    const bool props = IniInt("unit_entity", "props", 0) != 0;
    int ok = 0, bad = 0, off = 0, sehOff = 0;
    for (int k = 0; k < ue32_nsites; k++) {
        const Ue32Site& s = ue32_sites[k];
        if (s.fn < 0 || s.fn > 255 || !((masks[s.fn >> 6] >> (s.fn & 63)) & 1)) { ++off; continue; }
        if (In(kNoHook, _countof(kNoHook), s.addr)) { ++off; continue; }
        if (!seh && In(kSeh, _countof(kSeh), s.addr)) { ++sehOff; continue; }
        if (s.addr == 0x834E90 && (!props || ue32_propellers_patch_state() < 0)) { ++off; continue; }   // propellers: props=1 + known patch bytes
        char nm[96]; snprintf(nm, sizeof nm, "unit_entity %s", s.name);
        if (HookJmpCounted(nm, s.addr, s.prolog, s.n, s.entry, &ue32_calls[s.fn])) ++ok; else ++bad;
    }
    g_ok = ok;
    Log("unit_entity port: %d of %d sites REPLACED by the C++ port (%d off by mask / not hookable, %d SEH off - seh=1, %d failed) - claude3 port_unit_entity_1211, CHUA THU",
        ok, ue32_nsites, off, sehOff, bad);
    if (ok) CompRegister("ueport", "replace", &Comp);
}
}  // namespace ultra::ueport
