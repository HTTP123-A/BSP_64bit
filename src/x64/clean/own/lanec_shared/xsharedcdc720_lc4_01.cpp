// xsharedcdc720_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdc720_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdc720_lc4 {
namespace {
// CDC720
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDC720(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A70);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(game::exe::var::ai::stopOrder) = game::exe::var::rdata::rdata_CFB378;
    if (zero) goto atCDC750;
    ecx = game::exe::var::ai::stopOrder;
atCDC738:
    if (memory<u32>(eax + 8) == ecx) goto atCDC745;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDC738;
    c.esp = entry + 4; return;
atCDC745:
    word4 = eax;
    ecx = game::exe::var::data::data_E19A6C;
    enter(c, entry - 4, game::exe::fn::other::TMPL_DList_EraseNode_00522b70, game::exe::fn::shared::fn_CDC720 + 0x30);  // TMPL_DList_EraseNode_00522b70
atCDC750:
    c.esp = entry + 4; return;
}

// CDC760
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDC760(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A70);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(game::exe::var::data::orderRecords) = game::exe::var::rdata::rdata_CFB378;
    if (zero) goto atCDC790;
    ecx = game::exe::var::data::orderRecords;
atCDC778:
    if (memory<u32>(eax + 8) == ecx) goto atCDC785;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDC778;
    c.esp = entry + 4; return;
atCDC785:
    word4 = eax;
    ecx = game::exe::var::data::data_E19A6C;
    enter(c, entry - 4, game::exe::fn::other::TMPL_DList_EraseNode_00522b70, game::exe::fn::shared::fn_CDC760 + 0x30);  // TMPL_DList_EraseNode_00522b70
atCDC790:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDC720), "lanec_shared", "sub_CDC720", enter_CDC720},
    {s32(game::exe::fn::shared::fn_CDC760), "lanec_shared", "sub_CDC760", enter_CDC760},
};
const bool installed = install(rows);
}  // namespace
}
