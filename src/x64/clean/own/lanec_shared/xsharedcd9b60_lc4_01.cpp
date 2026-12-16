// xsharedcd9b60_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd9b60_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd9b60_lc4 {
namespace {
// CD9B60
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9B60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E18760);
    if (eax == 0) goto atCD9B72;
    word4 = eax;
    enter(c, entry - 4, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CD9B60 + 0xF);  // _free
atCD9B72:
    memory<u32>(game::exe::var::data::data_E18760) = 0;
    memory<u32>(game::exe::var::data::data_E18764) = 0;
    memory<u32>(game::exe::var::data::data_E18768) = 0;
    c.esp = entry + 4; return;
}

// CD9BA0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9BA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E18770);
    if (eax == 0) goto atCD9BB2;
    word4 = eax;
    enter(c, entry - 4, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CD9BA0 + 0xF);  // _free
atCD9BB2:
    memory<u32>(game::exe::var::data::data_E18770) = 0;
    memory<u32>(game::exe::var::data::data_E18774) = 0;
    memory<u32>(game::exe::var::data::data_E18778) = 0;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD9B60), "lanec_shared", "sub_CD9B60", enter_CD9B60},
    {s32(game::exe::fn::shared::fn_CD9BA0), "lanec_shared", "sub_CD9BA0", enter_CD9BA0},
};
const bool installed = install(rows);
}  // namespace
}
