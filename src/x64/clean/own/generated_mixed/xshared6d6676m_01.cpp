// xshared6d6676m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared6d6676m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared6d6676m {
namespace {
// 6D6676
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_6D6676(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    c.esp = entry + 8; return;
}

// 6D7B43
// to be polished: plain form, because: flags unknown
void enter_6D7B43(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebp = c.ebp;
    bool carry = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = ebp;
    eax = eax + 0xCCCCCCC3u + u32(carry);
    x32::trap(c, game::exe::fn::shared::fn_6D7B43 + 0x6); return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_6D6676), "auto_mixed", "sub_6D6676", enter_6D6676},
    {s32(game::exe::fn::shared::fn_6D7B43), "auto_mixed", "sub_6D7B43", enter_6D7B43},
};
const bool installed = install(rows);
}  // namespace
}
