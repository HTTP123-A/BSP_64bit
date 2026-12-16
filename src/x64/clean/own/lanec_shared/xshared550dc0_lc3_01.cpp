// xshared550dc0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared550dc0_lc3_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared550dc0_lc3 {
namespace {
// 550DC0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_550DC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    eax = ecx;
    ecx = 0;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax + 8) = ecx;
    memory<u32>(eax + 0xC) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_550DC0), "lanec_shared", "sub_550DC0", enter_550DC0},
};
const bool installed = install(rows);
}  // namespace
}
