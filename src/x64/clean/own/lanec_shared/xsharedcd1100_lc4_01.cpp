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
    ecx = game::exe::var::data::data_F87478;
    enter(c, entry, game::exe::fn::other::Mit_PoolAllocator_532_2_Construct, game::exe::fn::shared::fn_CD1100 + 0xA);  // Mit_PoolAllocator_532_2_Construct
    word4 = game::exe::fn::shared::fn_CDE020;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CD1100 + 0x14);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD1100), "lanec_shared", "sub_CD1100", enter_CD1100},
};
const bool installed = install(rows);
}  // namespace
}
