// xsharedcd907f_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd907f_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd907f_lc4 {
namespace {
// CD907F
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD907F(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = game::exe::var::data::data_109DCA8;
    enter(c, entry, game::exe::fn::shared::fn_BF58D4, game::exe::fn::shared::fn_CD907F + 0xA);
    word4 = game::exe::fn::shared::fn_CE10FA;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CD907F + 0x14);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CD9095
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9095(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CE1104;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CD9095 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD907F), "lanec_shared", "sub_CD907F", enter_CD907F},
    {s32(game::exe::fn::shared::fn_CD9095), "lanec_shared", "sub_CD9095", enter_CD9095},
};
const bool installed = install(rows);
}  // namespace
}
