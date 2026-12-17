// xmenu923080b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu923080b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu923080b {
namespace {
// 923080
// to be polished: plain form, because: plain form asked for
void enter_923080(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    eax = memory<u32>(ecx * 4 + game::exe::var::data::data_E0CF24);
    c.esp = entry + 4; return;
}

// 927F10
// to be polished: plain form, because: plain form asked for
void enter_927F10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    eax = arg1;
    ecx = memory<u32>(game::exe::var::theGame);
    edx = memory<u32>(ecx + eax * 4 + 0x18CC);
    setLow(eax, memory<u8>(edx + 9));
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::menu::fn_923080), "auto_menu", "sub_923080", enter_923080},
    {s32(game::exe::fn::entity::isComputerPlayer), "auto_menu", "PartySlot_IsAiHeld", enter_927F10},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00923080 = &::game::xmenu923080b::enter_923080; extern "C" void k3_00923080(x32::Cpu& c) { k3a_00923080(c); }   // K3 direct target (batch 6: adapter of this module)
