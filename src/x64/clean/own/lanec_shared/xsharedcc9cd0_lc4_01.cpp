// xsharedcc9cd0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcc9cd0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcc9cd0_lc4 {
namespace {
// CC9CD0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9CD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = game::exe::var::data::data_E18A60;
    enter(c, entry, game::exe::fn::other::BSP_RawTreeNode_Allocate18_004c26b0, game::exe::fn::shared::fn_CC9CD0 + 0xA);  // RawTreeNode_Allocate18_004c26b0
    memory<u32>(game::exe::var::data::data_E18A64) = eax;
    memory<u8>(eax + 0x15) = u8(1);
    eax = memory<u32>(game::exe::var::data::data_E18A64);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(game::exe::var::data::data_E18A64);
    memory<u32>(eax) = eax;
    eax = memory<u32>(game::exe::var::data::data_E18A64);
    memory<u32>(eax + 8) = eax;
    word4 = game::exe::fn::shared::fn_CD9E80;
    memory<u32>(game::exe::var::data::data_E18A68) = 0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CC9CD0 + 0x3E);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CC9D10
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9D10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = game::exe::var::data::data_E18A6C;
    enter(c, entry, game::exe::fn::shared::fn_4C2900, game::exe::fn::shared::fn_CC9D10 + 0xA);
    memory<u32>(game::exe::var::data::data_E18A70) = eax;
    memory<u8>(eax + 0x19) = u8(1);
    eax = memory<u32>(game::exe::var::data::data_E18A70);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(game::exe::var::data::data_E18A70);
    memory<u32>(eax) = eax;
    eax = memory<u32>(game::exe::var::data::data_E18A70);
    memory<u32>(eax + 8) = eax;
    word4 = game::exe::fn::shared::fn_CD9F00;
    memory<u32>(game::exe::var::data::data_E18A74) = 0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CC9D10 + 0x3E);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CC9CD0), "lanec_shared", "sub_CC9CD0", enter_CC9CD0},
    {s32(game::exe::fn::shared::fn_CC9D10), "lanec_shared", "sub_CC9D10", enter_CC9D10},
};
const bool installed = install(rows);
}  // namespace
}
