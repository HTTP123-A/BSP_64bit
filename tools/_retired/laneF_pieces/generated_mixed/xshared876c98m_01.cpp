// xshared876c98m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared876c98m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared876c98m {
namespace {
// 876C98
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_876C98(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_876C98), "auto_mixed", "sub_876C98", enter_876C98},
};
const bool installed = install(rows);
}  // namespace
}
