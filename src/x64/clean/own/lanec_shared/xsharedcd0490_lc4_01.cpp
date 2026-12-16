// xsharedcd0490_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd0490_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd0490_lc4 {
namespace {
// CD0490
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD0490(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = game::exe::var::data::data_F87194;
    enter(c, entry, game::exe::fn::other::fn_4C1630, game::exe::fn::shared::fn_CD0490 + 0xA);
    word4 = game::exe::fn::shared::fn_CDD8E0;
    memory<u32>(game::exe::var::data::data_F87198) = eax;
    memory<u32>(game::exe::var::data::data_F8719C) = 0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CD0490 + 0x23);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD0490), "lanec_shared", "sub_CD0490", enter_CD0490},
};
const bool installed = install(rows);
}  // namespace
}
