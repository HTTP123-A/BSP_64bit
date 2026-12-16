// xsharedccc550_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccc550_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccc550_lc4 {
namespace {
// CCC550
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCC550(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CDB610;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCC550 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCC550), "lanec_shared", "sub_CCC550", enter_CCC550},
};
const bool installed = install(rows);
}  // namespace
}
