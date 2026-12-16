// xsharedcdcae0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdcae0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdcae0_lc4 {
namespace {
// CDCAE0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDCAE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A70);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(game::exe::var::ai::followPath) = game::exe::var::rdata::rdata_CFB378;
    if (zero) goto atCDCB10;
    ecx = game::exe::var::ai::followPath;
atCDCAF8:
    if (memory<u32>(eax + 8) == ecx) goto atCDCB05;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDCAF8;
    c.esp = entry + 4; return;
atCDCB05:
    word4 = eax;
    ecx = game::exe::var::data::data_E19A6C;
    enter(c, entry - 4, game::exe::fn::other::TMPL_DList_EraseNode_00522b70, game::exe::fn::shared::fn_CDCAE0 + 0x30);  // TMPL_DList_EraseNode_00522b70
atCDCB10:
    c.esp = entry + 4; return;
}

// CDCB20
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDCB20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A70);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(game::exe::var::ai::patrol) = game::exe::var::rdata::rdata_CFB378;
    if (zero) goto atCDCB50;
    ecx = game::exe::var::ai::patrol;
atCDCB38:
    if (memory<u32>(eax + 8) == ecx) goto atCDCB45;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDCB38;
    c.esp = entry + 4; return;
atCDCB45:
    word4 = eax;
    ecx = game::exe::var::data::data_E19A6C;
    enter(c, entry - 4, game::exe::fn::other::TMPL_DList_EraseNode_00522b70, game::exe::fn::shared::fn_CDCB20 + 0x30);  // TMPL_DList_EraseNode_00522b70
atCDCB50:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDCAE0), "lanec_shared", "sub_CDCAE0", enter_CDCAE0},
    {s32(game::exe::fn::shared::fn_CDCB20), "lanec_shared", "sub_CDCB20", enter_CDCB20},
};
const bool installed = install(rows);
}  // namespace
}
