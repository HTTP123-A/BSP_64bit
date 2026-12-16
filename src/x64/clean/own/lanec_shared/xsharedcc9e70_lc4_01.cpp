// xsharedcc9e70_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcc9e70_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcc9e70_lc4 {
namespace {
// CC9E70
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9E70(Cpu& c) {
    using namespace plain;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const u32 entry = c.esp;
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_E18A88) = x1.u[0];
    memory<u32>(game::exe::var::data::data_E18A8C) = x0.u[0];
    memory<u32>(game::exe::var::data::data_E18A90) = x0.u[0];
    memory<u32>(game::exe::var::data::data_E18A94) = x0.u[0];
    memory<u32>(game::exe::var::data::data_E18A98) = x0.u[0];
    memory<u32>(game::exe::var::data::data_E18A9C) = x1.u[0];
    memory<u32>(game::exe::var::data::data_E18AA0) = x0.u[0];
    memory<u32>(game::exe::var::data::data_E18AA4) = x0.u[0];
    memory<u32>(game::exe::var::data::data_E18AA8) = x0.u[0];
    memory<u32>(game::exe::var::data::data_E18AAC) = x0.u[0];
    memory<u32>(game::exe::var::data::data_E18AB0) = x1.u[0];
    memory<u32>(game::exe::var::data::data_E18AB4) = x0.u[0];
    memory<u32>(game::exe::var::data::data_E18AB8) = x0.u[0];
    memory<u32>(game::exe::var::data::data_E18ABC) = x0.u[0];
    memory<u32>(game::exe::var::data::data_E18AC0) = x0.u[0];
    memory<u32>(game::exe::var::data::data_E18AC4) = x1.u[0];
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CC9E70), "lanec_shared", "sub_CC9E70", enter_CC9E70},
};
const bool installed = install(rows);
}  // namespace
}
