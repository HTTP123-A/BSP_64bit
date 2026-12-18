// Example feature = C++ port of the asm patch WINGSWEEP (_ultra_tools\scripts\wingsweep_build.py).
// Only one of the two may be active: HookJmp() refuses if the asm patch already sits at 0x7DBE2E
// (uninstall it with exe_parts_patch.ps1 -Json wingsweep_patch.json -Off, then set [wingsweep] enabled=1).
// Thresholds come from bsp_ultra.ini, so tuning needs no rebuild:
//   [wingsweep]
//   enabled=1
//   sweep_above=135
//   spread_below=120
//   min_altitude=30
#include "ultra.h"

namespace ultra::wingsweep {
namespace {
// engine (evidence: disassembly 06/12, see wingsweep_build.py header)
constexpr uintptr_t kHook = 0x7DBE2E, kBack = 0x7DBE34;        // fld [edi+100h] in the per-plane physics step
constexpr uint8_t kOrig[6] = {0xD9, 0x87, 0x00, 0x01, 0x00, 0x00};
using SpeedFn = float(__thiscall*)(void* dyn);                  // 0x7D99C0 forward speed (st0)
using WingFn = void(__thiscall*)(void* plane);                  // 0x7B8DA0 sweep / 0x7B8DC0 spread
const auto Speed = reinterpret_cast<SpeedFn>(0x7D99C0);
const auto Sweep = reinterpret_cast<WingFn>(0x7B8DA0);
const auto Spread = reinterpret_cast<WingFn>(0x7B8DC0);

float g_hi = 135.f, g_lo = 120.f, g_alt = 30.f;

// called for every plane, every physics step (dyn = esi, plane = edi)
void __stdcall Step(void* dyn, void* plane) {
    void* cls = Field<void*>(plane, 0x538);
    if (!Ptr(cls) || !Field<uint8_t>(cls, 0x144)) return;            // JetEngines
    uint8_t* act = Field<uint8_t*>(plane, 0xDEC);                     // actuator block
    if (!Ptr(act) || !act[0x44]) return;                              // Wings channel enabled
    if (Field<float>(plane, 0x100) <= g_alt) return;                  // altitude: leave the engine's deck fold alone
    const bool spreadTarget = act[0x45] != 0;
    if (act[0x28] && (act[0x29] || Field<uint32_t>(act, 0x2C))) {     // gear down / commanded down
        if (!spreadTarget) Spread(plane);
        return;
    }
    const float v = Speed(dyn);
    if (spreadTarget && v > g_hi) Sweep(plane);
    else if (!spreadTarget && v < g_lo) Spread(plane);
}

// thunk: keeps every register and flag, calls Step, replays the overwritten instruction, jumps back
__declspec(naked) void Thunk() {
    __asm {
        pushad
        pushfd
        push edi
        push esi
        call Step
        popfd
        popad
        fld dword ptr [edi + 100h]
        push 7DBE34h          // kBack
        ret
    }
}
}  // namespace

void Install() {
    g_hi = IniFloat("wingsweep", "sweep_above", g_hi);
    g_lo = IniFloat("wingsweep", "spread_below", g_lo);
    g_alt = IniFloat("wingsweep", "min_altitude", g_alt);
    if (HookJmp("wingsweep", kHook, kOrig, sizeof kOrig, &Thunk)) Log("wingsweep: sweep > %.0f, spread < %.0f m/s, above %.0f m", g_hi, g_lo, g_alt);
}
}  // namespace ultra::wingsweep
