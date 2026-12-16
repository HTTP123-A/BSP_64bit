// xshared87fbd0m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared87fbd0m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared87fbd0m {
namespace {
// 87FC58
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_87FC58(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_87FC58), "auto_mixed", "sub_87FC58", enter_87FC58},
};
const bool installed = install(rows);
}  // namespace
}
