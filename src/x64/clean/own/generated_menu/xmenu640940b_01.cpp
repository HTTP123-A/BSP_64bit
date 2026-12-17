// xmenu640940b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu640940b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu640940b {
namespace {
// 640940
// to be polished: plain form, because: plain form asked for
void enter_640940(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_InGameHudMarkers_AcquireCommandUnitMarker;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = ebx;
    ebx = ecx;
    ecx = memory<u32>(ebx + 0x70);
    { const u32 result = u32(ecx); zero = result == 0; }
    word18 = esi;
    esi = ebx + 0x6C;
    word1C = edi;
    if (!zero) goto at640969;
    eax = 0;
    goto at640971;
at640969:
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
at640971:
    if (memory<u32>(ebx + 0x84) != eax) goto at6409BD;
    word20 = 8;
    enter(c, entry - 0x20, game::exe::fn::crt::newMemory, game::exe::fn::hud::BSP_InGameHudMarkers_AcquireCommandUnitMarker + 0x40);  // operator_new_00bf681b
    word10 = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0;
    if (zero) goto at6409A3;
    ecx = memory<u32>(ebx + 0x8C);
    word20 = ecx;
    ecx = eax;
    enter(c, entry - 0x20, game::exe::fn::hud::BSP_HudNameMarker_Construct, game::exe::fn::hud::BSP_InGameHudMarkers_AcquireCommandUnitMarker + 0x61);  // HudNameMarker_Construct
    goto at6409A5;
at6409A3:
    eax = 0;
at6409A5:
    edx = entry - 0x10;
    word20 = edx;
    ecx = esi;
    word4 = 0xFFFFFFFFu;
    word10 = eax;
    enter(c, entry - 0x20, game::exe::fn::other::fn_6402C0, game::exe::fn::hud::BSP_InGameHudMarkers_AcquireCommandUnitMarker + 0x7D);
at6409BD:
    edi = memory<u32>(ebx + 0x84);
    eax = edi + 1;
    memory<u32>(ebx + 0x84) = eax;
    ecx = memory<u32>(esi + 4);
    if (ecx == 0) goto at6409DF;
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at6409FC;
at6409DF:
    enter(c, entry - 0x1C, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_InGameHudMarkers_AcquireCommandUnitMarker + 0xA4);  // LIBCRT_unmatched_00bf6713
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx + edi * 4);
    edi = word1C;
    esi = word18;
    ebx = word14;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
at6409FC:
    edx = ecx;
    eax = memory<u32>(edx + edi * 4);
    ecx = wordC;
    edi = word1C;
    esi = word18;
    ebx = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::hud::BSP_InGameHudMarkers_AcquireCommandUnitMarker), "auto_menu", "InGameHudMarkers_AcquireCommandUnitMarker", enter_640940},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00640940 = &::game::xmenu640940b::enter_640940; extern "C" void k3_00640940(x32::Cpu& c) { k3a_00640940(c); }   // K3 direct target (batch 6: adapter of this module)
