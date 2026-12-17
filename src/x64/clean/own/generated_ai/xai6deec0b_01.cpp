// xai6deec0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai6deec0b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai6deec0b {
namespace {
// 6DEEC0
// to be polished: plain form, because: plain form asked for
void enter_6DEEC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    ecx = memory<u32>(ecx + 0x50);
    eax = arg1;
    eax = memory<u32>(ecx + eax * 4 + 0x1AC);
    if (eax == 8) goto at6DEEE2;
    word4 = eax;
    enter(c, entry - 4, game::exe::fn::entity::isComputerPlayer, game::exe::fn::planes::BSP_PilotBot_PartySlotAiControlled + 0x19);  // PartySlot_IsAiHeld
    if (u8(eax) != 0) goto at6DEEE2;
    eax = 0;
    c.esp = entry + 8; return;
at6DEEE2:
    eax = 1;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::planes::BSP_PilotBot_PartySlotAiControlled), "auto_ai", "PilotBot_PartySlotAiControlled", enter_6DEEC0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_006DEEC0 = &::game::xai6deec0b::enter_6DEEC0; extern "C" void k3_006DEEC0(x32::Cpu& c) { k3a_006DEEC0(c); }   // K3 direct target (batch 6: adapter of this module)
