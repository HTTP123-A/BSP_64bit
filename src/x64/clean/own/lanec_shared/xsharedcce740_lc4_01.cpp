// xsharedcce740_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce740_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce740_lc4 {
namespace {
// CCE740
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE740(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::script::setTurnsValue;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08F44) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCE740 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDC8E0;
    memory<u32>(game::exe::var::script::setTurnsValue) = game::exe::var::rdata::rdata_CFB4BC;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCE740 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCE740), "lanec_shared", "sub_CCE740", enter_CCE740},
};
const bool installed = install(rows);
}  // namespace
}
