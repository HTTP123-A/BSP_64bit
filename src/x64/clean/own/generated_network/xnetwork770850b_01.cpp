// xnetwork770850b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork770850b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork770850b {
namespace {
// 770850
// to be polished: plain form, because: plain form asked for
void enter_770850(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    eax = arg1;
    edx = memory<u8>(eax + 0x1C);
    eax = memory<u32>(eax + 0x18);
    arg2 = edx;
    arg1 = eax;
    { leaveTo(c, entry, game::exe::fn::render::BSP_Session_SetPlayerSurrender); return; }  // Session_SetPlayerSurrender
}

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_Session_ReceivePlayerSurrender), "auto_network", "Session_ReceivePlayerSurrender", enter_770850},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00770850 = &::game::xnetwork770850b::enter_770850; extern "C" void k3_00770850(x32::Cpu& c) { k3a_00770850(c); }   // K3 direct target (batch 6: adapter of this module)
