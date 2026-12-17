// xshared87fe70m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared87fe70m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared87fe70m {
namespace {
// 87FE70
// to be polished: plain form, because: stack at ret
void enter_87FE70(Cpu& c) {
    using namespace plain;
    u32& esp = c.esp;
    esp += 0x40u;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_87FE70), "auto_mixed", "sub_87FE70", enter_87FE70},
};
const bool installed = install(rows);
}  // namespace
}
