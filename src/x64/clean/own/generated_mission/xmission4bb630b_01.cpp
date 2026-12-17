// xmission4bb630b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission4bb630b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmission4bb630b {
namespace {
// 4BB630
// to be polished: plain form, because: plain form asked for
void enter_4BB630(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    edx = arg1;
    eax = arg2;
    memory<u32>(ecx + eax * 4 + 0x18CC) = edx;
    memory<u32>(edx + 0x20) = eax;
    eax = eax * 0x118u;
    eax += ecx;
    ecx = memory<u32>(eax + 0x1030);
    memory<u32>(edx + 0x28) = ecx;
    eax = memory<u32>(eax + 0x102C);
    memory<u32>(edx + 0x24) = eax;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_Game_BindParticipantRecordToSlot), "auto_mission", "Game_BindParticipantRecordToSlot", enter_4BB630},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004BB630 = &::game::xmission4bb630b::enter_4BB630; extern "C" void k3_004BB630(x32::Cpu& c) { k3a_004BB630(c); }   // K3 direct target (batch 6: adapter of this module)
