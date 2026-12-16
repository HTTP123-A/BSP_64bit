// xsharedcdc9a0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdc9a0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdc9a0_lc4 {
namespace {
// CDC9A0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDC9A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A70);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(game::exe::var::ai::land) = game::exe::var::rdata::rdata_CFB378;
    if (zero) goto atCDC9D0;
    ecx = game::exe::var::ai::land;
atCDC9B8:
    if (memory<u32>(eax + 8) == ecx) goto atCDC9C5;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDC9B8;
    c.esp = entry + 4; return;
atCDC9C5:
    word4 = eax;
    ecx = game::exe::var::data::data_E19A6C;
    enter(c, entry - 4, game::exe::fn::other::TMPL_DList_EraseNode_00522b70, game::exe::fn::shared::fn_CDC9A0 + 0x30);  // TMPL_DList_EraseNode_00522b70
atCDC9D0:
    c.esp = entry + 4; return;
}

// CDC9E0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDC9E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A70);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_E08F60) = game::exe::var::rdata::rdata_CFB378;
    if (zero) goto atCDCA10;
    ecx = game::exe::var::data::data_E08F60;
atCDC9F8:
    if (memory<u32>(eax + 8) == ecx) goto atCDCA05;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDC9F8;
    c.esp = entry + 4; return;
atCDCA05:
    word4 = eax;
    ecx = game::exe::var::data::data_E19A6C;
    enter(c, entry - 4, game::exe::fn::other::TMPL_DList_EraseNode_00522b70, game::exe::fn::shared::fn_CDC9E0 + 0x30);  // TMPL_DList_EraseNode_00522b70
atCDCA10:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDC9A0), "lanec_shared", "sub_CDC9A0", enter_CDC9A0},
    {s32(game::exe::fn::shared::fn_CDC9E0), "lanec_shared", "sub_CDC9E0", enter_CDC9E0},
};
const bool installed = install(rows);
}  // namespace
}
