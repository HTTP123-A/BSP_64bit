// wgeo_install.cpp (L 11/12): installs the claude3 world_geo port round 1 (modules/world_geo, 13 functions: FlagCloth
// ApplyWind/Integrate, Traceline, Group/Flare bounding spheres, HardwareLayout map, terrain vsub; harness PC24/PC53 0 off).
// L re-checked all 13 rows with tools/hookcheck.py against out/game/bsp_hybrid.exe: prologue bytes, every reachable ret == pop,
// no SEH prologue; AF22B0 reads EDX and its thunk takes it. AF26A0 / B55780 carry hybrid byte patches: not in the table.
// Round 2 (67 rows): 8 SEH-frame prologues behind seh=1 (check_sites 11/12).
// [world_geo] replace=1 (default 0 = nothing), enable_mask / enable_mask_hi = hex bit masks of sites 0-63 / 64-127 (default all), seh=1. Round 2 (71 rows): the port's
// wgeo_enable_mask[4] / calls[128] / prolog[12] layout; AEBFF0 fixed to return al (round 1 hook was void). CHUA THU in game.
#include "../ultra.h"
#include <windows.h>
#include <cstdint>
#include <cstdlib>
#include <cstdio>

extern "C" {
struct Wgeo32Site { int fn; uint32_t addr; uint8_t n; uint8_t prolog[12]; uint8_t pop; void* entry; const char* name; };   // round 2 layout (gen_sites.py)
extern const Wgeo32Site wgeo32_sites[];
extern const int wgeo32_nsites;
extern volatile long wgeo32_calls[128];
extern volatile long wgeo32_pc53[128];
extern volatile int wgeo32_lift_checks;   // o_port_entry_cost step a: [hook] lift_checks
}

namespace ultra::wgeoport {
namespace {
const uint32_t kSeh[] = {0xB4AFC0, 0xB4B490, 0xB1D6F0, 0xB1D760, 0xAE4F70, 0xAEE3C0, 0xB44FD0, 0xB5BBC0, 0xBBDFF0,
                         0xB55F00, 0xBBAD60, 0x487A70, 0x4A5F30, 0xB8DD60, 0xB98BE0, 0xAE0F10, 0xAE5160, 0xB1A4F0,
                         0xAF3440};   // round 2: SEH prologue (seh=1)
// sync_gate: allow 0xB8BDD0 (round 4: exe tail-jumps through the vtable; the port calls Unlock and returns)
bool In(const uint32_t* a, size_t n, uint32_t v) { for (size_t i = 0; i < n; i++) if (a[i] == v) return true; return false; }
volatile LONG g_ok;
void Comp(CompStats& s) {
    long long n = 0, p53 = 0; int used = 0;
    for (int k = 0; k < 128; k++) { n += wgeo32_calls[k]; p53 += wgeo32_pc53[k]; used += wgeo32_calls[k] > 0; }
    s.calls = n; s.mode = "replace";
    Log("BSPCHECK wgeoport_hooked=%ld wgeoport_calls=%lld wgeoport_used=%d wgeoport_pc53=%lld", g_ok, n, used, p53);
}
}  // namespace

void Install() {
    if (!IniInt("world_geo", "replace", 0)) return;
    wgeo32_lift_checks = IniInt("hook", "lift_checks", 0) ? 1 : 0;   // once, before any HookJmp (1 = today's counters)
    char buf[64];
    IniString("world_geo", "enable_mask", "0xFFFFFFFFFFFFFFFF", buf, sizeof buf);
    char bufHi[64];
    IniString("world_geo", "enable_mask_hi", "0xFFFFFFFFFFFFFFFF", bufHi, sizeof bufHi);   // sites 64..127
    const unsigned long long maskHi = _strtoui64(bufHi, nullptr, 0);
    const unsigned long long mask = _strtoui64(buf, nullptr, 0);
    const bool seh = IniInt("world_geo", "seh", 0) != 0;
    int ok = 0, bad = 0, off = 0, sehOff = 0;
    for (int k = 0; k < wgeo32_nsites; k++) {
        const Wgeo32Site& s = wgeo32_sites[k];
        if (s.fn < 0 || s.fn > 127 || !(s.fn < 64 ? ((mask >> s.fn) & 1) : ((maskHi >> (s.fn - 64)) & 1))) { ++off; continue; }
        if (!seh && In(kSeh, _countof(kSeh), s.addr)) { ++sehOff; continue; }
        char nm[96]; snprintf(nm, sizeof nm, "world_geo %s", s.name);
        if (HookJmpCounted(nm, s.addr, s.prolog, s.n, s.entry, &wgeo32_calls[s.fn])) ++ok; else ++bad;
    }
    g_ok = ok;
    Log("world_geo port: %d of %d sites REPLACED by the C++ port (%d off by mask, %d SEH off - seh=1, %d failed) - claude3 port_world_geo_1211, CHUA THU",
        ok, wgeo32_nsites, off, sehOff, bad);
    if (ok) CompRegister("wgeoport", "replace", &Comp);
}
}  // namespace ultra::wgeoport
