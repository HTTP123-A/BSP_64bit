// xsharedcdc8e0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdc8e0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdc8e0_lc4 {
namespace {
// CDC8E0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDC8E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A70);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(game::exe::var::script::setTurnsValue) = game::exe::var::rdata::rdata_CFB378;
    if (zero) goto atCDC910;
    ecx = game::exe::var::script::setTurnsValue;
atCDC8F8:
    if (memory<u32>(eax + 8) == ecx) goto atCDC905;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDC8F8;
    c.esp = entry + 4; return;
atCDC905:
    word4 = eax;
    ecx = game::exe::var::data::data_E19A6C;
    enter(c, entry - 4, game::exe::fn::other::TMPL_DList_EraseNode_00522b70, game::exe::fn::shared::fn_CDC8E0 + 0x30);  // TMPL_DList_EraseNode_00522b70
atCDC910:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDC8E0), "lanec_shared", "sub_CDC8E0", enter_CDC8E0},
};
const bool installed = install(rows);
}  // namespace
}
