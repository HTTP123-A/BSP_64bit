extern "C" { extern volatile long slod32_calls[]; }
// slod_install.cpp (L 11/12): installs the claude3 scene/LOD/visibility port (modules/scene_lod, job port_scene_lod_1211,
// 34/34 functions, harness PC24/PC53 bad 0, run_slod.py --abi: exe ret N + prologue bytes checked) into the hybrid DLL.
// The sites table and entries come with the port (modules/scene_lod/src/slod_game32.cpp: thunks with the exe convention,
// PcScope from fnstcw at each entry); this file only reads the ini and places the jmps.
// [scene_lod] replace=1 (default 0 = nothing), enable_mask = hex bit mask of site numbers (default all), seh=1 to include
// the 7 functions whose exe version has an SEH frame (the C++ builds none; the port job: switch them on last; default off).
// Site 8 (0x7297B0 Gun_ApplyWreckVisibility) is also weapon site 3: whichever installs first wins, HookJmp refuses the
// other (bytes already changed) and logs it. CHƯA THỬ in game.
#include "../ultra.h"
#include <windows.h>
#include <cstdint>
#include <cstdlib>
#include <cstdio>

extern "C" {
struct Slod32Site { int fn; uint32_t addr; uint8_t n; uint8_t prolog[11]; uint8_t pop; void* entry; const char* name; };
extern const Slod32Site slod32_sites[];
extern const int slod32_nsites;
}

namespace ultra::slodport {
namespace {
const uint32_t kSeh[] = {0xAB6120, 0xACDF10, 0xB5B240, 0x88E1B0, 0x8A13D0, 0x4D9830, 0xADC930, 0x864680};   // HOOK_NOTES: exe has an SEH frame
bool IsSeh(uint32_t a) { for (uint32_t s : kSeh) if (s == a) return true; return false; }
volatile LONG g_ok;
void Comp(CompStats& s) { s.calls = g_ok; s.mode = "replace"; Log("BSPCHECK slodport_hooked=%ld", g_ok); }
}  // namespace

void Install() {
    char buf[64];
    IniString("scene_lod", "enable_mask", "0xFFFFFFFFFFFFFFFF", buf, sizeof buf);
    const unsigned long long mask = _strtoui64(buf, nullptr, 0);
    const bool seh = IniInt("scene_lod", "seh", 0) != 0;
    int ok = 0, bad = 0, off = 0, sehOff = 0;
    for (int k = 0; k < slod32_nsites; k++) {
        const Slod32Site& s = slod32_sites[k];
        if (s.fn < 0 || s.fn > 63 || !((mask >> s.fn) & 1)) { ++off; continue; }
        if (IsSeh(s.addr) && !seh) { ++sehOff; continue; }
        char nm[96]; snprintf(nm, sizeof nm, "scene_lod %s", s.name);
        if (HookJmpCounted(nm, s.addr, s.prolog, s.n, s.entry, &slod32_calls[s.fn])) ++ok; else ++bad;
    }
    g_ok = ok;
    Log("scene_lod port: %d of %d sites REPLACED by the C++ port (%d off by mask, %d SEH sites off - seh=1 to include, %d failed) - claude3 port_scene_lod_1211, CHUA THU",
        ok, slod32_nsites, off, sehOff, bad);
    if (ok) CompRegister("slodport", "replace", &Comp);
}
}  // namespace ultra::slodport
