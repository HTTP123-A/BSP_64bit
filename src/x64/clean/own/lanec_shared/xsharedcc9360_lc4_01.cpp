// xsharedcc9360_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcc9360_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcc9360_lc4 {
namespace {
// CC9360
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9360(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = game::exe::var::data::data_E18514;
    enter(c, entry, game::exe::fn::scene::startNamePool, game::exe::fn::shared::fn_CC9360 + 0xA);  // EnumNodePool_Construct14h
    word4 = game::exe::fn::shared::fn_CD9740;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CC9360 + 0x14);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CC9360), "lanec_shared", "sub_CC9360", enter_CC9360},
};
const bool installed = install(rows);
}  // namespace
}
