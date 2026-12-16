// xsharedcdcc20_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdcc20_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdcc20_lc4 {
namespace {
// CDCC20
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDCC20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A70);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(game::exe::var::script::setTurnsValue3) = game::exe::var::rdata::rdata_CFB378;
    if (zero) goto atCDCC50;
    ecx = game::exe::var::script::setTurnsValue3;
atCDCC38:
    if (memory<u32>(eax + 8) == ecx) goto atCDCC45;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDCC38;
    c.esp = entry + 4; return;
atCDCC45:
    word4 = eax;
    ecx = game::exe::var::data::data_E19A6C;
    enter(c, entry - 4, game::exe::fn::other::TMPL_DList_EraseNode_00522b70, game::exe::fn::shared::fn_CDCC20 + 0x30);  // TMPL_DList_EraseNode_00522b70
atCDCC50:
    c.esp = entry + 4; return;
}

// CDCC60
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDCC60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A70);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_E08FB0) = game::exe::var::rdata::rdata_CFB378;
    if (zero) goto atCDCC90;
    ecx = game::exe::var::data::data_E08FB0;
atCDCC78:
    if (memory<u32>(eax + 8) == ecx) goto atCDCC85;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDCC78;
    c.esp = entry + 4; return;
atCDCC85:
    word4 = eax;
    ecx = game::exe::var::data::data_E19A6C;
    enter(c, entry - 4, game::exe::fn::other::TMPL_DList_EraseNode_00522b70, game::exe::fn::shared::fn_CDCC60 + 0x30);  // TMPL_DList_EraseNode_00522b70
atCDCC90:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDCC20), "lanec_shared", "sub_CDCC20", enter_CDCC20},
    {s32(game::exe::fn::shared::fn_CDCC60), "lanec_shared", "sub_CDCC60", enter_CDCC60},
};
const bool installed = install(rows);
}  // namespace
}
