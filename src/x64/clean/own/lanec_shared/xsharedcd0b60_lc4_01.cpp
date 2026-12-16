// xsharedcd0b60_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd0b60_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd0b60_lc4 {
namespace {
// CD0B60
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD0B60(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CDDCC0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CD0B60 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CD1070
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD1070(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CDDFA0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CD1070 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD0B60), "lanec_shared", "sub_CD0B60", enter_CD0B60},
    {s32(game::exe::fn::shared::fn_CD1070), "lanec_shared", "sub_CD1070", enter_CD1070},
};
const bool installed = install(rows);
}  // namespace
}
