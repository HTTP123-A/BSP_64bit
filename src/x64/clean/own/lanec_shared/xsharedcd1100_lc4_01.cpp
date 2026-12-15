// xsharedcd1100_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd1100_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd1100_lc4 {
namespace {
// CD1100
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD1100(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = 0xF87478u;
    enter(c, entry, 0x800C60u, 0xCD110Au);  // Mit_PoolAllocator_532_2_Construct
    word4 = 0xCDE020u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCD1114u);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCD1100, "lanec_shared", "sub_CD1100", enter_CD1100},
};
const bool installed = install(rows);
}  // namespace
}
