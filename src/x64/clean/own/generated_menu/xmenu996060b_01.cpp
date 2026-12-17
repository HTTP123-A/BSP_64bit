// xmenu996060b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu996060b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu996060b {
namespace {
// 996060
// to be polished: plain form, because: plain form asked for
void enter_996060(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = esi;
    esi = edx;
    enter(c, entry - 4, game::exe::fn::other::BSP_Localization_LanguageRowForLcid, game::exe::fn::other::BSP_Localization_AlreadyRunningMessage + 0x8);  // Localization_LanguageRowForLcid
    ecx = esi + esi * 2;
    edx = eax + ecx * 2;
    eax = memory<u32>(edx * 4 + game::exe::var::rdata::rdata_D1E918);
    esi = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_Localization_AlreadyRunningMessage), "auto_menu", "Localization_AlreadyRunningMessage", enter_996060},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00996060 = &::game::xmenu996060b::enter_996060; extern "C" void k3_00996060(x32::Cpu& c) { k3a_00996060(c); }   // K3 direct target (batch 6: adapter of this module)
