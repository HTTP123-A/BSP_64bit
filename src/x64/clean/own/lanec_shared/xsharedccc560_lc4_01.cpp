// xsharedccc560_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccc560_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccc560_lc4 {
namespace {
// CCC560
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCC560(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CDB660;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCC560 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCC570
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCC570(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CDB320;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCC570 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCC560), "lanec_shared", "sub_CCC560", enter_CCC560},
    {s32(game::exe::fn::shared::fn_CCC570), "lanec_shared", "sub_CCC570", enter_CCC570},
};
const bool installed = install(rows);
}  // namespace
}
