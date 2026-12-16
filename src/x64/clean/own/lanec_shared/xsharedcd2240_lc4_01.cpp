// xsharedcd2240_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd2240_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd2240_lc4 {
namespace {
// CD2240
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD2240(Cpu& c) {
    using namespace plain;
    x32::Xmm &x0 = c.x[0];
    const u32 entry = c.esp;
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B680); x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F87580) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B684); x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F87584) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B688); x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F87588) = x0.u[0];
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD2240), "lanec_shared", "sub_CD2240", enter_CD2240},
};
const bool installed = install(rows);
}  // namespace
}
