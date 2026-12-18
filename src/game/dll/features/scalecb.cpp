// scalecb.cpp (claude3 scale_cb_proto, 10/12/2026, CHUA THU in game): [scale] - binoculars of the ship captain camera,
// step 1 "B" of agents\claude3\scale_study\REPORT.md. Merge: agents\claude3\scale_cb_proto\HOOK_NOTES.md.
//
//   [scale]
//   enabled=1          main.cpp gate (default 0 = nothing patched)
//   binoc_offset=1     1 = stock. 0 = raising the binoculars no longer moves the camera forward |offset.xz| x ZoomOffset
//                      (ShipCamera.ZoomOffset 1.25: Yamato 306 m, Fletcher 162 m)
//   binoc_zoom=0.25    binocular FOV factor at full zoom. 0.25 = stock (no zoom patch). 0.1..0.9 accepted.
//
// Exe facts (capstone on battlestationspacific.exe.orig ADAC0DDC = bsp_hybrid.exe F619B431 at every site; tools\sites.py):
//   0042C610 ApplyZoom (ship camera, thiscall): target = [+3A0h] raised ? [+3A4h] (zoom length) : 0, then the camera
//            moves along the view by it. 0x42C61D `je 42C629` (74 0A) -> `jmp` (EB 0A): target always 0.
//   0051EAA0 zoom stepper, shared by the binoculars (call 0x51EFDF) and the sub view / periscope (0x651F76, 0x6520EE,
//            0x652568). ecx = &value, edx = &limit, stack: divisor (float), dt, &active, &rising, &falling, keep; ret 18h.
//            1/divisor = analog / wheel minimum; toggle: limit > [0CE3868] (0.25f) ? limit -= [0CEC9D8] (0.75, only
//            keep == 0) : reset to 1. Both constants are shared .rdata (74 / 31 other readers): never written.
//            Instead the two operands of the stepper (0x51EC0D, 0x51EC26) point to our cells, which hold the stock
//            values except during the binocular call (BinocStepHook sets z / 1 - z and the divisor 1/z, then restores).
//   0051E7E0 binocular raise/lower: lowers only at value == 0.25f ([0CE3868] at 0x51E800) or 1.0 -> operand = &g_min.
//   005485FE instant full zoom (binocular object [[0E198C4]+4Ch]+38h = 0.25f) -> operand = &g_min.
// Everything is checked before the first write (all-or-nothing per group). No x87, no caller registers touched: the
// wrapper only uses eax (the binocular caller at 0x51EFE4 reloads ecx and ignores eax).
#include "ultra.h"
#include <cmath>
#include <cstring>

// Cells read by the patched exe operands (plain globals: fixed addresses, any thread may read them).
extern "C" {
float g_scalecb_thresh = 0.25f;      // stepper 0x51EC0A comiss operand (stock 0.25f)
double g_scalecb_step = 0.75;        // stepper 0x51EC24 fsub qword operand (stock 0.75)
float g_scalecb_min = 0.25f;         // 0x51E7FD ucomiss / 0x5485FE movss operand: binocular full-zoom value
float g_scalecb_div = 4.0f;          // divisor given to the stepper by the binocular call (1 / g_scalecb_min)
double g_scalecb_stepBin = 0.75;     // 1 - g_scalecb_min, used during the binocular call
uintptr_t g_scalecb_target = 0x51EAA0;   // the stepper (a cell so the offline test can call a fake one)
volatile long g_scalecb_calls = 0;
}

namespace ultra::scalecb {
namespace {
constexpr uintptr_t kOffsetJe = 0x42C61D, kBinocCall = 0x51EFDF, kThresh = 0x51EC0A, kStep = 0x51EC24, kToggle = 0x51E7FD,
                    kInstant = 0x5485FE, kStepper = 0x51EAA0;
long g_bad = 0;
bool g_offset = false, g_zoom = false;

// thiscall-like wrapper of 0x51EAA0 for the binocular call site only (6 stack args, ret 18h).
__declspec(naked) void BinocStepHook() {
    __asm {
        mov eax, dword ptr [g_scalecb_div]
        mov dword ptr [esp + 4], eax                 // arg 0 = divisor
        mov eax, dword ptr [g_scalecb_min]
        mov dword ptr [g_scalecb_thresh], eax        // toggle threshold = full-zoom value
        mov eax, dword ptr [g_scalecb_stepBin]
        mov dword ptr [g_scalecb_step], eax          // toggle step = 1 - full-zoom value
        mov eax, dword ptr [g_scalecb_stepBin + 4]
        mov dword ptr [g_scalecb_step + 4], eax
        lock inc dword ptr [g_scalecb_calls]
        push dword ptr [esp + 18h]                   // keep
        push dword ptr [esp + 18h]                   // &falling
        push dword ptr [esp + 18h]                   // &rising
        push dword ptr [esp + 18h]                   // &active
        push dword ptr [esp + 18h]                   // dt
        push dword ptr [esp + 18h]                   // divisor
        call dword ptr [g_scalecb_target]            // ecx / edx untouched
        mov dword ptr [g_scalecb_thresh], 3E800000h  // back to stock 0.25f / 0.75 for the sub view and periscope
        mov dword ptr [g_scalecb_step], 0
        mov dword ptr [g_scalecb_step + 4], 3FE80000h
        ret 18h
    }
}

struct Site { const char* what; uintptr_t at; uint8_t orig[8]; size_t n; size_t opnd; const void* cell; };

bool Same(uintptr_t at, const uint8_t* b, size_t n) { return memcmp(reinterpret_cast<const void*>(at), b, n) == 0; }

bool Write(uintptr_t at, const void* b, size_t n) {
    DWORD old;
    if (!VirtualProtect(reinterpret_cast<void*>(at), n, PAGE_EXECUTE_READWRITE, &old)) { Log("scale: VirtualProtect %08X failed %lu", at, GetLastError()); return false; }
    memcpy(reinterpret_cast<void*>(at), b, n);
    VirtualProtect(reinterpret_cast<void*>(at), n, old, &old);
    FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void*>(at), n);
    return true;
}

void Comp(CompStats& s) { s.calls = g_scalecb_calls; s.fallback = 0; s.bad = g_bad; s.mode = (g_offset || g_zoom) ? "patch" : "off"; }

void InstallOffset() {
    static const uint8_t je[2] = {0x74, 0x0A}, jmp[1] = {0xEB};
    if (!Same(kOffsetJe, je, 2)) {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(kOffsetJe);
        Log("scale: binoc_offset NOT patched: %08X holds %02X %02X, not 74 0A", kOffsetJe, p[0], p[1]); ++g_bad; return;
    }
    if (Write(kOffsetJe, jmp, 1)) { g_offset = true; Log("scale: binoc_offset=0: %08X je -> jmp, binoculars no longer move the camera forward", kOffsetJe); }
    else ++g_bad;
}

void InstallZoom(float z) {
    // the same float rounding the stepper uses (fld1 / fdivrp, fstp dword): full zoom = float(1 / divisor)
    g_scalecb_div = static_cast<float>(1.0 / z);
    g_scalecb_min = static_cast<float>(1.0 / g_scalecb_div);
    g_scalecb_stepBin = 1.0 - static_cast<double>(g_scalecb_min);     // exact; 1 - stepBin rounds back to g_scalecb_min
    uint8_t call[5] = {0xE8};
    const int32_t relStock = static_cast<int32_t>(kStepper - (kBinocCall + 5));
    memcpy(call + 1, &relStock, 4);
    const Site s[] = {
        {"stepper threshold", kThresh, {0x0F, 0x2F, 0x05, 0x68, 0x38, 0xCE, 0x00}, 7, 3, &g_scalecb_thresh},
        {"stepper step", kStep, {0xDC, 0x25, 0xD8, 0xC9, 0xCE, 0x00}, 6, 2, &g_scalecb_step},
        {"binocular lower", kToggle, {0x0F, 0x2E, 0x0D, 0x68, 0x38, 0xCE, 0x00}, 7, 3, &g_scalecb_min},
        {"instant zoom", kInstant, {0xF3, 0x0F, 0x10, 0x05, 0x68, 0x38, 0xCE, 0x00}, 8, 4, &g_scalecb_min},
    };
    bool ok = Same(kBinocCall, call, 5);
    if (!ok) Log("scale: binoc_zoom: %08X is not `call %08X`", kBinocCall, kStepper);
    for (const Site& x : s)
        if (!Same(x.at, x.orig, x.n)) { ok = false; Log("scale: binoc_zoom: %s %08X not the original bytes", x.what, x.at); }
    if (!ok) { ++g_bad; Log("scale: binoc_zoom NOT patched (nothing written)"); return; }
    for (const Site& x : s) {
        const uint32_t a = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(x.cell));
        if (!Write(x.at + x.opnd, &a, 4)) { ++g_bad; return; }
    }
    const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(&BinocStepHook) - (kBinocCall + 5));
    if (!Write(kBinocCall + 1, &rel, 4)) { ++g_bad; return; }
    g_zoom = true;
    Log("scale: binoc_zoom %.4f: binocular divisor %.4f, toggle step %.6f, 4 operands -> cells %08X/%08X/%08X, %08X call -> %08X",
        g_scalecb_min, g_scalecb_div, g_scalecb_stepBin, reinterpret_cast<uintptr_t>(&g_scalecb_thresh), reinterpret_cast<uintptr_t>(&g_scalecb_step),
        reinterpret_cast<uintptr_t>(&g_scalecb_min), kBinocCall, reinterpret_cast<uintptr_t>(&BinocStepHook));
}
}  // namespace

void Install() {
    const int off = IniInt("scale", "binoc_offset", 1);
    float z = IniFloat("scale", "binoc_zoom", 0.25f);
    if (!off) InstallOffset();
    if (!(z >= 0.1f && z <= 0.9f)) { Log("scale: binoc_zoom %.3f out of 0.1..0.9 - stock zoom kept", z); z = 0.25f; }
    if (std::fabs(z - 0.25f) > 1e-6f) InstallZoom(z);
    Log("scale: binoc_offset=%d (%s), binoc_zoom=%.3f (%s)", off, off ? "stock" : (g_offset ? "patched" : "FAILED"), z,
        std::fabs(z - 0.25f) <= 1e-6f ? "stock" : (g_zoom ? "patched" : "FAILED"));
    CompRegister("scale", (g_offset || g_zoom) ? "patch" : "off", &Comp);
}
}  // namespace ultra::scalecb
