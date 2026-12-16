// xsharedcce4f0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce4f0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce4f0_lc4 {
namespace {
// CCE4F0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE4F0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CDCD20;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCE4F0 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCE540
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE540(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::planes::orderCancel;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08F04) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCE540 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDC6E0;
    memory<u32>(game::exe::var::planes::orderCancel) = game::exe::var::rdata::rdata_CFB3B8;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCE540 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCE4F0), "lanec_shared", "sub_CCE4F0", enter_CCE4F0},
    {s32(game::exe::fn::shared::fn_CCE540), "lanec_shared", "sub_CCE540", enter_CCE540},
};
const bool installed = install(rows);
}  // namespace
}
