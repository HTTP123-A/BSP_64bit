// xsharedccacc0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccacc0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccacc0_lc4 {
namespace {
// CCACC0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCACC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    edx = 0x1Fu;
    eax = game::exe::var::data::data_E18EB0;
    ecx = 0;
atCCACD0:
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = ecx;
    memory<u32>(eax - 4) = ecx;
    memory<u32>(eax - 8) = ecx;
    eax += 0x10u;
    edx -= 1;
    if (s32(edx) >= 0) goto atCCACD0;
    c.esp = entry + 4; return;
}

// CCACF0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCACF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    edx = 0x1Fu;
    eax = game::exe::var::data::data_E190B0;
    ecx = 0;
atCCAD00:
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = ecx;
    memory<u32>(eax - 4) = ecx;
    memory<u32>(eax - 8) = ecx;
    eax += 0x10u;
    edx -= 1;
    if (s32(edx) >= 0) goto atCCAD00;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCACC0), "lanec_shared", "sub_CCACC0", enter_CCACC0},
    {s32(game::exe::fn::shared::fn_CCACF0), "lanec_shared", "sub_CCACF0", enter_CCACF0},
};
const bool installed = install(rows);
}  // namespace
}
