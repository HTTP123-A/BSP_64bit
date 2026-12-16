// xsharedcdcce0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdcce0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdcce0_lc4 {
namespace {
// CDCCE0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDCCE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A70);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_E08FC0) = game::exe::var::rdata::rdata_CFB378;
    if (zero) goto atCDCD10;
    ecx = game::exe::var::data::data_E08FC0;
atCDCCF8:
    if (memory<u32>(eax + 8) == ecx) goto atCDCD05;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDCCF8;
    c.esp = entry + 4; return;
atCDCD05:
    word4 = eax;
    ecx = game::exe::var::data::data_E19A6C;
    enter(c, entry - 4, game::exe::fn::other::TMPL_DList_EraseNode_00522b70, game::exe::fn::shared::fn_CDCCE0 + 0x30);  // TMPL_DList_EraseNode_00522b70
atCDCD10:
    c.esp = entry + 4; return;
}

// CDCD20
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDCD20(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = game::exe::var::data::data_E19A6C;
    { leaveTo(c, entry, game::exe::fn::other::TMPL_NodeList_Clear_005234f0); return; }  // TMPL_NodeList_Clear_005234f0
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDCCE0), "lanec_shared", "sub_CDCCE0", enter_CDCCE0},
    {s32(game::exe::fn::shared::fn_CDCD20), "lanec_shared", "sub_CDCD20", enter_CDCD20},
};
const bool installed = install(rows);
}  // namespace
}
