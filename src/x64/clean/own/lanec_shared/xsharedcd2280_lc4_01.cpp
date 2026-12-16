// xsharedcd2280_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd2280_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd2280_lc4 {
namespace {
// CD2280
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD2280(Cpu& c) {
    using namespace plain;
    x32::Xmm &x0 = c.x[0];
    const u32 entry = c.esp;
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B68C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F8758C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B690); x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F87590) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B694); x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F87594) = x0.u[0];
    c.esp = entry + 4; return;
}

// CD22C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD22C0(Cpu& c) {
    using namespace plain;
    x32::Xmm &x0 = c.x[0];
    const u32 entry = c.esp;
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B698); x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F87598) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B69C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F8759C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B6A0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F875A0) = x0.u[0];
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD2280), "lanec_shared", "sub_CD2280", enter_CD2280},
    {s32(game::exe::fn::shared::fn_CD22C0), "lanec_shared", "sub_CD22C0", enter_CD22C0},
};
const bool installed = install(rows);
}  // namespace
}
