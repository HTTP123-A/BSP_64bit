// xsharedccc510_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccc510_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccc510_lc4 {
namespace {
// CCC510
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCC510(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CDB3C0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCC510 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCC520
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCC520(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CDB400;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCC520 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCC510), "lanec_shared", "sub_CCC510", enter_CCC510},
    {s32(game::exe::fn::shared::fn_CCC520), "lanec_shared", "sub_CCC520", enter_CCC520},
};
const bool installed = install(rows);
}  // namespace
}
