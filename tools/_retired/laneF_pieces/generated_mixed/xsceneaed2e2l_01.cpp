// xsceneaed2e2l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneaed2e2l_calls.h"
#include "../auto/plain_support.h"

namespace game::xsceneaed2e2l {
namespace {
// C08264
// to be polished: plain form, because: plain form asked for
void enter_C08264(Cpu& c) {
    using namespace plain;
    const Fpu fpu{c};
    const u32 entry = c.esp;
     fpu.drop();
     fpu.drop();
    fpu.push(0.0);
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_C08264), "auto_mixed", "sub_C08264", enter_C08264},
};
const bool installed = install(rows);
}  // namespace
}
