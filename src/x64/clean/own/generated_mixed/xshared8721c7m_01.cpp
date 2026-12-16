// xshared8721c7m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared8721c7m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared8721c7m {
namespace {
// 8721C7
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_8721C7(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    setLow(eax, 1);
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_8721C7), "auto_mixed", "sub_8721C7", enter_8721C7},
};
const bool installed = install(rows);
}  // namespace
}
