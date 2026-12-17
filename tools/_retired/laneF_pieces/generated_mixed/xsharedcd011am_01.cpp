// xsharedcd011am_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd011am_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd011am {
namespace {
// CD011A
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD011A(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::other::fn_CDD6C0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CD011A + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD011A), "auto_mixed", "sub_CD011A", enter_CD011A},
};
const bool installed = install(rows);
}  // namespace
}
