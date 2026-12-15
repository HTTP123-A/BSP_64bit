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
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    memory<u32>(0xF87610u) = x1.u[0];
    memory<u32>(0xF87614u) = x0.u[0];
    memory<u32>(0xF87618u) = x0.u[0];
    memory<u32>(0xF8761Cu) = x0.u[0];
    memory<u32>(0xF87620u) = x0.u[0];
    memory<u32>(0xF87624u) = x1.u[0];
    memory<u32>(0xF87628u) = x0.u[0];
    memory<u32>(0xF8762Cu) = x0.u[0];
    memory<u32>(0xF87630u) = x0.u[0];
    memory<u32>(0xF87634u) = x0.u[0];
    memory<u32>(0xF87638u) = x1.u[0];
    memory<u32>(0xF8763Cu) = x0.u[0];
    memory<u32>(0xF87640u) = x0.u[0];
    memory<u32>(0xF87644u) = x0.u[0];
    memory<u32>(0xF87648u) = x0.u[0];
    memory<u32>(0xF8764Cu) = x1.u[0];
    c.esp = entry + 4; return;
}

// CD7280
s32 function_CD7280() {
    exe::GuiCurvePool_Construct(0xF8BE5Cu);
    return exe::function_BF6FF5(kFunction_CE0AA0);
}

x32::Rep rows[] = {
    {0xCD2580, "lanec_shared", "sub_CD2580", enter_CD2580},
    {0xCD7280, "lanec_shared", "function_CD7280", GAME_STDCALL(function_CD7280)},
};
const bool installed = install(rows);
}  // namespace
}
