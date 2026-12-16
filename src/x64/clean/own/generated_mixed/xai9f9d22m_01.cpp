// xai9f9d22m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9f9d22m_calls.h"
#include "../auto/plain_support.h"

namespace game::xai9f9d22m {
namespace {
// A05552
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_A05552(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = esi;
    setLow(eax, u8(eax) | 0xB0u);
    memory<u32>(esi - 0x3E) += ebx;
    setLow(eax, u8(eax) + 0);
    x32::trap(c, game::exe::fn::shared::fn_A05552 + 0x8); return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_A05552), "auto_mixed", "sub_A05552", enter_A05552},
};
const bool installed = install(rows);
}  // namespace
}
