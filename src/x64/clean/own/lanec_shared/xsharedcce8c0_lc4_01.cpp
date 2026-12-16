// xsharedcce8c0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce8c0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce8c0_lc4 {
namespace {
// CCE8C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE8C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::script::setTurnsValue2;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08F74) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCE8C0 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDCA60;
    memory<u32>(game::exe::var::script::setTurnsValue2) = game::exe::var::rdata::rdata_CFB554;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCE8C0 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCE900
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE900(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::attackMoveOrder;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08F7C) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCE900 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDCAA0;
    memory<u32>(game::exe::var::attackMoveOrder) = game::exe::var::rdata::rdata_CFB590;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCE900 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCE8C0), "lanec_shared", "sub_CCE8C0", enter_CCE8C0},
    {s32(game::exe::fn::shared::fn_CCE900), "lanec_shared", "sub_CCE900", enter_CCE900},
};
const bool installed = install(rows);
}  // namespace
}
