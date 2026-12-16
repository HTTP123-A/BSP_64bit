// xsharedcc9ad0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcc9ad0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcc9ad0_lc4 {
namespace {
// CC9AD0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9AD0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CD9CA0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CC9AD0 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CC9C80
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9C80(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CD9E00;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CC9C80 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CC9AD0), "lanec_shared", "sub_CC9AD0", enter_CC9AD0},
    {s32(game::exe::fn::shared::fn_CC9C80), "lanec_shared", "sub_CC9C80", enter_CC9C80},
};
const bool installed = install(rows);
}  // namespace
}
