// xshared6e7547m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared6e7547m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared6e7547m {
namespace {
// 6E7547
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_6E7547(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_6E7547), "auto_mixed", "sub_6E7547", enter_6E7547},
};
const bool installed = install(rows);
}  // namespace
}
