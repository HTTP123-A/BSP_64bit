// xweapons855bb0_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons855bb0_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xweapons855bb0_lc5 {
namespace {
// 855BB0
// to be polished: plain form, because: plain form asked for
void enter_855BB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = memory<u32>(ecx + 0x464);
    if (eax == 0) goto at855BCA;
    fpu.push(0.0);
    word4 = 0;
    word8 = ecx;
    part<float>(word8, 0) = float(fpu.pop());
    ecx = memory<u32>(eax + 0xC);
    enter(c, entry - 8, game::exe::fn::node::setVisibility, game::exe::fn::weapons::BSP_TorpedoProjectile_HideNode + 0x1A);  // SceneNode_SetVisibilityFactor
at855BCA:
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::BSP_TorpedoProjectile_HideNode), "lanec_weapons", "TorpedoProjectile_HideNode", enter_855BB0},
};
const bool installed = install(rows);
}  // namespace
}
