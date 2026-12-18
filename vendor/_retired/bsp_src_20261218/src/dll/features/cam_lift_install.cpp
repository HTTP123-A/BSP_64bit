#include "../ultra.h"
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "camera_decl.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"

extern "C" void x32_enter();
namespace x32 { void host_install(); }

namespace ultra::camlift {
namespace {
// LTCG callers may observe the incoming upper bits of EAX. The leaf also sets flags.
extern "C" __declspec(naked) void camera_false_ret4() {
    __asm { xor al, al }
    __asm { ret 4 }
}
struct Row { uint32_t va; uint32_t n; uint8_t bytes[20]; x32::Fn fn; void (*direct)(); };
const Row kRows[] = {
#include "cam_unified.inc"
};
constexpr size_t kN0 = sizeof kRows / sizeof kRows[0];
// 13/12 (cam_ui_unlock_1213): lifted functions refused only by the static x32 ESP estimate (gen_camera_lift_sites.py), sorted;
// hooked only when the lift lab lists the address. va 0 ends the list.
const Row kLab[] = {
#include "cam_lift_lab.inc"
    {0u, 0u, {}, nullptr, nullptr}};
constexpr size_t kL = sizeof kLab / sizeof kLab[0] - 1;
constexpr size_t kN = kN0 + kL;
volatile LONG g_calls[kN];
LONG g_hooked;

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
    Log("BSPCHECK camlift_hooked=%ld camlift_calls=%lld camlift_used=%d", g_hooked, n, used);
}
}  // namespace

void Install() {
    if (!IniInt("camera_input", "lift", 0)) return;
    static bool installed = false;
    if (installed) return;
    char only[4096];
    IniString("camera_input", "lift_only", "", only, sizeof only);
    const bool all = IniInt("camera_input", "lift_all", 0) != 0;
    if (!all && !*only) { Log("camera_input lift: lift=1 but neither lift_only= nor lift_all=1 - nothing hooked"); return; }
    auto* stubs = static_cast<uint8_t*>(VirtualAlloc(nullptr, kN * 20, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!stubs) { Log("camera_input lift: VirtualAlloc failed - not installed"); return; }
    static x32::Entry active[kN];
    for (auto& entry : active) entry = {UINT32_MAX, nullptr};
    x32::host_install();
    if (!x32::register_table("camera_input", active, kN)) {
        Log("camera_input lift: table registration failed");
        VirtualFree(stubs, 0, MEM_RELEASE);
        return;
    }
    installed = true;
    // both tables are sorted: merge them so the published prefix of active[] stays sorted for x32::find
    static const Row* order[kN];
    for (size_t i = 0, j = 0, k = 0; k < kN; k++)
        order[k] = (j >= kL || (i < kN0 && kRows[i].va < kLab[j].va)) ? &kRows[i++] : &kLab[j++];
    int ok = 0, bad = 0, owned = 0, lab = 0;
    // k_lift_entry_cost 12/12 (CHUA THU trong game): `nop; inc [count]` (same 17 bytes, same flags) instead of `lock inc`
    // unless [hook] lift_checks=1 / [camera_input] checks=1 (the count is statistics: COMP camlift, call list)
    const bool liftChecks = IniInt("hook", "lift_checks", 0) != 0 || IniInt("camera_input", "checks", 0) != 0;
    for (size_t k = 0; k < kN; k++) {
        const Row& r = *order[k];
        const bool isLab = order[k] >= kLab && order[k] < kLab + kL;
        if (isLab && !::liftlab::Has(r.va)) continue;
        if (!all && !Listed(only, r.va)) continue;
        if ((r.direct || r.va == 0x006965A0) && !Listed(only, r.va) && !::liftlab::Force(r.va)) continue;
        if (x32::find(r.va)) { ++owned; continue; }
        if (r.direct) {
            if (HookJmp("camera_input DeviceQuery1CFalse", r.va, r.bytes, r.n, r.direct)) ++g_hooked;
            else ++bad;
            continue;
        }
        uint8_t* s = stubs + k * 20;
        // F0 FF 05 <&g_calls[k]>   lock inc dword ptr [count]   (flags: free at a call boundary)
        s[0] = liftChecks ? 0xF0 : 0x90; s[1] = 0xFF; s[2] = 0x05;   // F0 = lock prefix, 90 = nop
        using Legacy32_Address = uintptr_t;
        static_assert(sizeof(Legacy32_Address) == 4);
        const auto cnt = reinterpret_cast<Legacy32_Address>(&g_calls[k]);
        memcpy(s + 3, &cnt, 4);
        s[7] = 0x68; memcpy(s + 8, &r.va, 4);                     // push VA
        s[12] = 0xE9;                                              // jmp x32_enter
        const Legacy32_Address rel = reinterpret_cast<Legacy32_Address>(&x32_enter) - reinterpret_cast<Legacy32_Address>(s + 17);
        memcpy(s + 13, &rel, 4);
        char nm[48]; snprintf(nm, sizeof nm, "camera_input lift %08X", r.va);
        FlushInstructionCache(GetCurrentProcess(), s, 17);
        // Startup registration is single-threaded. Keep the published prefix sorted.
        active[ok] = {r.va, r.fn};
        if (HookJmpCounted(nm, r.va, r.bytes, r.n, s, &g_calls[k])) { ++ok; lab += isLab; }
        else { active[ok] = {UINT32_MAX, nullptr}; ++bad; }
    }
    FlushInstructionCache(GetCurrentProcess(), stubs, kN * 20);
    g_hooked += ok;
    Log("camera_input lift: %d lifted functions REPLACED (%d of them lift lab; %d failed, %d already registered, %s)", static_cast<int>(g_hooked), lab, bad, owned, all ? "lift_all=1" : "lift_only=");
    if (g_hooked) CompRegister("camlift", "replace", &Comp);
}
}  // namespace ultra::camlift

