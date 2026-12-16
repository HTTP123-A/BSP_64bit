// xsharedcce9c0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce9c0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce9c0_lc4 {
namespace {
// CCE9C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE9C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::ai::returnToMap;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08F94) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCE9C0 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDCB60;
    memory<u32>(game::exe::var::ai::returnToMap) = game::exe::var::rdata::rdata_CFB5C0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCE9C0 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCE9C0), "lanec_shared", "sub_CCE9C0", enter_CCE9C0},
};
const bool installed = install(rows);
}  // namespace
}
