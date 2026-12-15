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
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    memory<u32>(0xE18A88u) = x1.u[0];
    memory<u32>(0xE18A8Cu) = x0.u[0];
    memory<u32>(0xE18A90u) = x0.u[0];
    memory<u32>(0xE18A94u) = x0.u[0];
    memory<u32>(0xE18A98u) = x0.u[0];
    memory<u32>(0xE18A9Cu) = x1.u[0];
    memory<u32>(0xE18AA0u) = x0.u[0];
    memory<u32>(0xE18AA4u) = x0.u[0];
    memory<u32>(0xE18AA8u) = x0.u[0];
    memory<u32>(0xE18AACu) = x0.u[0];
    memory<u32>(0xE18AB0u) = x1.u[0];
    memory<u32>(0xE18AB4u) = x0.u[0];
    memory<u32>(0xE18AB8u) = x0.u[0];
    memory<u32>(0xE18ABCu) = x0.u[0];
    memory<u32>(0xE18AC0u) = x0.u[0];
    memory<u32>(0xE18AC4u) = x1.u[0];
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCC9E70, "lanec_shared", "sub_CC9E70", enter_CC9E70},
};
const bool installed = install(rows);
}  // namespace
}
