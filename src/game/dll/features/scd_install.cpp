// scd_install.cpp (L 11/12): installs the claude3 scene_data port (modules/scene_data, 43 of 95 functions: SceneNode,
// PropertyBag/Tokenizer, Enum, SceneDatabase, save (bit-exact), Path, Traffic; harness PC24/PC53 0 off).
// tools/check_sites.py 11/12: round 3 = 60 sites; 0x922FD0 SceneNode_Kill back in (port resolves the tail jump); SEH-frame
// prologues behind seh=1. 4F0520/4F06C0 and 6D9140/A82FF0 have the same bytes: separate sites, each checked at its own VA.
// [scene_data] replace=1 (default 0 = nothing), enable_mask, seh=1. CHUA THU in game.
#include "../ultra.h"
#include <windows.h>
#include <cstdint>
#include <cstdlib>
#include <cstdio>

extern "C" {
struct Scd32Site { int fn; uint32_t addr; uint8_t n; uint8_t prolog[11]; uint8_t pop; void* entry; const char* name; };
extern const Scd32Site scd32_sites[];
extern const int scd32_nsites;
extern volatile long scd32_calls[128];   // round 3
extern volatile long scd32_pc53[128];
extern volatile int scd32_lift_checks;   // o_port_entry_cost step a: [hook] lift_checks
}

namespace ultra::scdport {
namespace {
const uint32_t kSeh[] = {0x8F38A0, 0x8EFB00, 0x48E8D0, 0x469610, 0x6FBFD0, 0x922240, 0x45CFC0, 0x46EFB0, 0x71FDE0,
                         0x4F6F20, 0x49C9C0, 0x4D4720, 0x925CE0, 0x8F5A00, 0x8F4F60, 0x8F6FC0, 0x4A4B70, 0x93DE10,
                         0x4C6520, 0x8F54F0};   // SEH-frame prologue: C++ builds none (seh=1)
const uint32_t kNoHook[] = {0};   // sync_gate: allow 0x922FD0 (round 3: port calls the [[edi]+84h] target and returns, like vfs 7F9500)
bool In(const uint32_t* a, size_t n, uint32_t v) { for (size_t i = 0; i < n; i++) if (a[i] == v) return true; return false; }
volatile LONG g_ok;
void Comp(CompStats& s) {
    long long n = 0, p53 = 0; int used = 0;
    for (int k = 0; k < 128; k++) { n += scd32_calls[k]; p53 += scd32_pc53[k]; used += scd32_calls[k] > 0; }
    s.calls = n; s.mode = "replace";
    Log("BSPCHECK scdport_hooked=%ld scdport_calls=%lld scdport_used=%d scdport_pc53=%lld", g_ok, n, used, p53);
}
}  // namespace

void Install() {
    if (!IniInt("scene_data", "replace", 0)) return;
    scd32_lift_checks = IniInt("hook", "lift_checks", 0) ? 1 : 0;   // once, before any HookJmp (1 = today's counters)
    char buf[64];
    IniString("scene_data", "enable_mask", "0xFFFFFFFFFFFFFFFF", buf, sizeof buf);
    const unsigned long long mask = _strtoui64(buf, nullptr, 0);
    char bufHi[64];
    IniString("scene_data", "enable_mask_hi", "0xFFFFFFFFFFFFFFFF", bufHi, sizeof bufHi);   // sites 64..127
    const unsigned long long maskHi = _strtoui64(bufHi, nullptr, 0);
    const bool seh = IniInt("scene_data", "seh", 0) != 0;
    int ok = 0, bad = 0, off = 0, sehOff = 0;
    for (int k = 0; k < scd32_nsites; k++) {
        const Scd32Site& s = scd32_sites[k];
        if (s.fn < 0 || s.fn > 127 || !(s.fn < 64 ? ((mask >> s.fn) & 1) : ((maskHi >> (s.fn - 64)) & 1))) { ++off; continue; }
        if (In(kNoHook, _countof(kNoHook), s.addr)) { ++off; continue; }
        if (!seh && In(kSeh, _countof(kSeh), s.addr)) { ++sehOff; continue; }
        char nm[96]; snprintf(nm, sizeof nm, "scene_data %s", s.name);
        if (HookJmpCounted(nm, s.addr, s.prolog, s.n, s.entry, &scd32_calls[s.fn])) ++ok; else ++bad;
    }
    g_ok = ok;
    Log("scene_data port: %d of %d sites REPLACED by the C++ port (%d off by mask / not hookable, %d SEH off - seh=1, %d failed) - claude3 port_scene_data_1211, CHUA THU",
        ok, scd32_nsites, off, sehOff, bad);
    if (ok) CompRegister("scdport", "replace", &Comp);
}
}  // namespace ultra::scdport
