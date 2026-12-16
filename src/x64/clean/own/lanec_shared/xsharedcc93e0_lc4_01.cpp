// xsharedcc93e0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcc93e0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcc93e0_lc4 {
namespace {
// CC93E0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC93E0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CD97D0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CC93E0 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CC99F0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC99F0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CD9B60;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CC99F0 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CC93E0), "lanec_shared", "sub_CC93E0", enter_CC93E0},
    {s32(game::exe::fn::shared::fn_CC99F0), "lanec_shared", "sub_CC99F0", enter_CC99F0},
};
const bool installed = install(rows);
}  // namespace
}
