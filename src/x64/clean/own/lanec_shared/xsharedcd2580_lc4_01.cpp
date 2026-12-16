// xsharedcd2580_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd2580_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd2580_lc4 {
namespace {
// CD2580
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD2580(Cpu& c) {
    using namespace plain;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const u32 entry = c.esp;
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F87610) = x1.u[0];
    memory<u32>(game::exe::var::data::data_F87614) = x0.u[0];
    memory<u32>(game::exe::var::data::data_F87618) = x0.u[0];
    memory<u32>(game::exe::var::data::data_F8761C) = x0.u[0];
    memory<u32>(game::exe::var::data::data_F87620) = x0.u[0];
    memory<u32>(game::exe::var::data::data_F87624) = x1.u[0];
    memory<u32>(game::exe::var::data::data_F87628) = x0.u[0];
    memory<u32>(game::exe::var::data::data_F8762C) = x0.u[0];
    memory<u32>(game::exe::var::data::data_F87630) = x0.u[0];
    memory<u32>(game::exe::var::data::data_F87634) = x0.u[0];
    memory<u32>(game::exe::var::data::data_F87638) = x1.u[0];
    memory<u32>(game::exe::var::data::data_F8763C) = x0.u[0];
    memory<u32>(game::exe::var::data::data_F87640) = x0.u[0];
    memory<u32>(game::exe::var::data::data_F87644) = x0.u[0];
    memory<u32>(game::exe::var::data::data_F87648) = x0.u[0];
    memory<u32>(game::exe::var::data::data_F8764C) = x1.u[0];
    c.esp = entry + 4; return;
}

// CD7280
s32 function_CD7280() {
    exe::GuiCurvePool_Construct(game::exe::var::data::data_F8BE5C);
    return exe::function_BF6FF5(kFunction_CE0AA0);
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD2580), "lanec_shared", "sub_CD2580", enter_CD2580},
    {EXE_ROW(fn::shared::function_CD7280), "lanec_shared", "function_CD7280", GAME_STDCALL(function_CD7280)},
};
const bool installed = install(rows);
}  // namespace
}
