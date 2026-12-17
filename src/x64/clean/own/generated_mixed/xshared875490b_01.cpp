// xshared875490b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared875490b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared875490b {
namespace {
// 875490
// to be polished: plain form, because: plain form asked for
void enter_875490(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    eax = memory<u32>(ecx + 4);
    edx = memory<u32>(ecx + 8);
    memory<u32>(ecx) = game::exe::var::rdata::rdata_D0DEC8;
    memory<u32>(eax + 8) = edx;
    eax = memory<u32>(ecx + 8);
    edx = memory<u32>(ecx + 4);
    memory<u32>(eax + 4) = edx;
    ecx += 0x1Cu;
    { leaveTo(c, entry, game::exe::fn::other::BSP_UnitTickElement_ClearSubList); return; }  // UnitTickElement_ClearSubList
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_UnitTickElement_Destruct), "auto_mixed", "UnitTickElement_Destruct", enter_875490},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00875490 = &::game::xshared875490b::enter_875490; extern "C" void k3_00875490(x32::Cpu& c) { k3a_00875490(c); }   // K3 direct target (batch 6: adapter of this module)
