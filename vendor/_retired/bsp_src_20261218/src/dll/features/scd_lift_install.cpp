// scd_lift_install.cpp (L 11/12): the 17 scene_data functions machine-lifted by tools/x32lift.py (claude3 port_scene_data_1211
// round 5, modules/scene_data/lift), installed exactly like ui_menu: stub `lock inc [count]; push VA; jmp x32_enter`, table
// x32::scd_table registered with the x32common runtime. Sites: src/ultra/features/scd_lift_hooks.inc (tools/gen_ui_hooks.py).
// One owner per function: a VA the hand port (scd32_sites) also has is skipped while [scene_data] replace=1 (e.g. 8F54F0).
// [scene_data] lift=1 and one of lift_only=<hex VA list> or lift_all=1. Default nothing. CHUA THU in game.
#include "../ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

extern "C" void x32_enter();
namespace x32 {   // modules/x32common (L 11/12: one runtime, one table per lifted module)
struct Entry;
void host_install();
bool register_table(const char* mod, const Entry* table, uint32_t n);
extern const Entry scd_table[];
extern const uint32_t scd_table_n;
}

extern "C" {
struct Scd32Site { int fn; uint32_t addr; uint8_t n; uint8_t prolog[11]; uint8_t pop; void* entry; const char* name; };
extern const Scd32Site scd32_sites[];
extern const int scd32_nsites;
}
namespace ultra::scdlift {
namespace {
struct Row { uint32_t va; uint32_t n; uint8_t bytes[20]; };
const Row kRows[] = {
#include "scd_lift_hooks.inc"
};
constexpr size_t kN = sizeof kRows / sizeof kRows[0];
volatile LONG g_calls[kN];
LONG g_hooked;

constexpr uint32_t kAxLab[] = {0x4EA080, 0x46B730, 0x49D690};   // ax 13/12: refused by the static ESP estimate only; hooked when [lift_lab] lists them
bool AxLab(uint32_t va) { for (uint32_t a : kAxLab) if (a == va) return true; return false; }
bool Listed(const char* list, uint32_t va) {
    for (const char* p = list; *p;) {
        char* end = nullptr;
        const unsigned long v = strtoul(p, &end, 16);
        if (end == p) { ++p; continue; }
        if (v == va) return true;
        p = end;
    }
    return false;
}
void Comp(CompStats& s) {
    long long n = 0; int used = 0;
    for (size_t k = 0; k < kN; k++) { n += g_calls[k]; used += g_calls[k] > 0; }
    s.calls = n; s.mode = "replace";
    Log("BSPCHECK scdlift_hooked=%ld scdlift_calls=%lld scdlift_used=%d", g_hooked, n, used);
}
}  // namespace

void Install() {
    if (!IniInt("scene_data", "lift", 0)) return;
    const bool handOn = IniInt("scene_data", "replace", 0) != 0;
    char only[4096];
    IniString("scene_data", "lift_only", "", only, sizeof only);
    const bool all = IniInt("scene_data", "lift_all", 0) != 0;
    if (!all && !*only) { Log("scene_data lift: lift=1 but neither lift_only= nor lift_all=1 - nothing hooked"); return; }
    auto* stubs = static_cast<uint8_t*>(VirtualAlloc(nullptr, kN * 20, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!stubs) { Log("scene_data lift: VirtualAlloc failed - not installed"); return; }
    x32::host_install();
    x32::register_table("scene_data", x32::scd_table, x32::scd_table_n);
    int ok = 0, bad = 0, owned = 0;
    for (size_t k = 0; k < kN; k++) {
        const Row& r = kRows[k];
        if (AxLab(r.va) ? !::liftlab::Has(r.va) : (!all && !Listed(only, r.va))) continue;
        bool hand = false;
        for (int h = 0; h < scd32_nsites && handOn; h++) if (scd32_sites[h].addr == r.va) { hand = true; break; }
        if (hand) { ++owned; continue; }   // the hand port owns it
        uint8_t* s = stubs + k * 20;
        // F0 FF 05 <&g_calls[k]>   lock inc dword ptr [count]   (flags: free at a call boundary)
        s[0] = 0xF0; s[1] = 0xFF; s[2] = 0x05;
        const uint32_t cnt = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&g_calls[k]));
        memcpy(s + 3, &cnt, 4);
        s[7] = 0x68; memcpy(s + 8, &r.va, 4);                     // push VA
        s[12] = 0xE9;                                              // jmp x32_enter
        const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(&x32_enter) - reinterpret_cast<uintptr_t>(s + 17));
        memcpy(s + 13, &rel, 4);
        char nm[48]; snprintf(nm, sizeof nm, "scene_data lift %08X", r.va);
        if (HookJmpCounted(nm, r.va, r.bytes, r.n, s, &g_calls[k])) ++ok; else ++bad;
    }
    FlushInstructionCache(GetCurrentProcess(), stubs, kN * 20);
    g_hooked = ok;
    Log("scene_data lift: %d lifted functions REPLACED (%d failed, %d owned by the hand port, %s) - claude3 port_scene_data_1211 r5, CHUA THU", ok, bad, owned, all ? "lift_all=1" : "lift_only=");
    if (ok) CompRegister("scdlift", "replace", &Comp);
}
}  // namespace ultra::scdlift
