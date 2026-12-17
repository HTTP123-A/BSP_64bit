// xshared74696em_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared74696em_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared74696em {
namespace {
// 74696E
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_74696E(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    c.esp = entry + 0x14; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_74696E), "auto_mixed", "sub_74696E", enter_74696E},
};
const bool installed = install(rows);
}  // namespace
}
