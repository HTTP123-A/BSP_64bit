// xsharedcdcba0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdcba0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdcba0_lc4 {
namespace {
// CDCBA0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDCBA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A70);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(game::exe::var::returnToBaseOrder) = game::exe::var::rdata::rdata_CFB378;
    if (zero) goto atCDCBD0;
    ecx = game::exe::var::returnToBaseOrder;
atCDCBB8:
    if (memory<u32>(eax + 8) == ecx) goto atCDCBC5;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDCBB8;
    c.esp = entry + 4; return;
atCDCBC5:
    word4 = eax;
    ecx = game::exe::var::data::data_E19A6C;
    enter(c, entry - 4, game::exe::fn::other::TMPL_DList_EraseNode_00522b70, game::exe::fn::shared::fn_CDCBA0 + 0x30);  // TMPL_DList_EraseNode_00522b70
atCDCBD0:
    c.esp = entry + 4; return;
}

// CDCBE0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDCBE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A70);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(game::exe::var::ship::moveCommand) = game::exe::var::rdata::rdata_CFB378;
    if (zero) goto atCDCC10;
    ecx = game::exe::var::ship::moveCommand;
atCDCBF8:
    if (memory<u32>(eax + 8) == ecx) goto atCDCC05;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDCBF8;
    c.esp = entry + 4; return;
atCDCC05:
    word4 = eax;
    ecx = game::exe::var::data::data_E19A6C;
    enter(c, entry - 4, game::exe::fn::other::TMPL_DList_EraseNode_00522b70, game::exe::fn::shared::fn_CDCBE0 + 0x30);  // TMPL_DList_EraseNode_00522b70
atCDCC10:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDCBA0), "lanec_shared", "sub_CDCBA0", enter_CDCBA0},
    {s32(game::exe::fn::shared::fn_CDCBE0), "lanec_shared", "sub_CDCBE0", enter_CDCBE0},
};
const bool installed = install(rows);
}  // namespace
}
