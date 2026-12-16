// xsharedcce580_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce580_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce580_lc4 {
namespace {
// CCE580
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE580(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::ai::stopOrder;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08F0C) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCE580 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDC720;
    memory<u32>(game::exe::var::ai::stopOrder) = game::exe::var::rdata::rdata_CFB3CC;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCE580 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCE5C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE5C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::data::orderRecords;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08F14) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCE5C0 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDC760;
    memory<u32>(game::exe::var::data::orderRecords) = game::exe::var::rdata::rdata_CFB3E0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCE5C0 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCE580), "lanec_shared", "sub_CCE580", enter_CCE580},
    {s32(game::exe::fn::shared::fn_CCE5C0), "lanec_shared", "sub_CCE5C0", enter_CCE5C0},
};
const bool installed = install(rows);
}  // namespace
}
