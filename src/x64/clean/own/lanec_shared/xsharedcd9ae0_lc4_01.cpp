// xsharedcd9ae0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd9ae0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd9ae0_lc4 {
namespace {
// CD9AE0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9AE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E18790);
    if (eax == 0) goto atCD9AF2;
    word4 = eax;
    enter(c, entry - 4, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CD9AE0 + 0xF);  // _free
atCD9AF2:
    memory<u32>(game::exe::var::data::data_E18790) = 0;
    memory<u32>(game::exe::var::data::data_E18794) = 0;
    memory<u32>(game::exe::var::data::data_E18798) = 0;
    c.esp = entry + 4; return;
}

// CD9B20
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD9B20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E187B0);
    if (eax == 0) goto atCD9B32;
    word4 = eax;
    enter(c, entry - 4, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CD9B20 + 0xF);  // _free
atCD9B32:
    memory<u32>(game::exe::var::data::data_E187B0) = 0;
    memory<u32>(game::exe::var::data::data_E187B4) = 0;
    memory<u32>(game::exe::var::data::data_E187B8) = 0;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD9AE0), "lanec_shared", "sub_CD9AE0", enter_CD9AE0},
    {s32(game::exe::fn::shared::fn_CD9B20), "lanec_shared", "sub_CD9B20", enter_CD9B20},
};
const bool installed = install(rows);
}  // namespace
}
