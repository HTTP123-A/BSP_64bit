// xshared65dad6m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared65dad6m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared65dad6m {
namespace {
// 65DAD6
// to be polished: plain form, because: leaves another value in ebx
void enter_65DAD6(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx;
    const u32 entry = c.esp;
    setLow(ebx, u8(ebx) + high(eax));
    --memory<u32>(ebx + 0x3B182444);
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_65DAD6), "auto_mixed", "sub_65DAD6", enter_65DAD6},
};
const bool installed = install(rows);
}  // namespace
}
