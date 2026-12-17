// xmenu43df90b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu43df90b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu43df90b {
namespace {
// 43DF90
// to be polished: plain form, because: plain form asked for
void enter_43DF90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_HudObserverSet_Construct_0043df90;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = ebx;
    ebx = 0;
    word18 = esi;
    esi = ecx;
    word10 = esi;
    memory<u32>(esi + 4) = ebx;
    memory<u32>(esi + 8) = ebx;
    memory<u32>(esi + 0xC) = ebx;
    eax = entry + 8;
    word1C = eax;
    word4 = ebx;
    enter(c, entry - 0x1C, game::exe::fn::other::fn_43DCA0, game::exe::fn::hud::BSP_HudObserverSet_Construct_0043df90 + 0x37);
    ecx = entry + 4;
    word1C = ecx;
    ecx = esi;
    enter(c, entry - 0x1C, game::exe::fn::other::fn_43DCA0, game::exe::fn::hud::BSP_HudObserverSet_Construct_0043df90 + 0x43);
    ecx = wordC;
    memory<u8>(esi + 0x18) = u8(u8(ebx));
    eax = esi;
    esi = word18;
    ebx = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::hud::BSP_HudObserverSet_Construct_0043df90), "auto_menu", "HudObserverSet_Construct", enter_43DF90},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0043DF90 = &::game::xmenu43df90b::enter_43DF90; extern "C" void k3_0043DF90(x32::Cpu& c) { k3a_0043DF90(c); }   // K3 direct target (batch 6: adapter of this module)
