// xshared646165m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared646165m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared646165m {
namespace {
// 646165
// to be polished: plain form, because: stack at ret
void enter_646165(Cpu& c) {
    using namespace plain;
    u32& esp = c.esp;
    esp += 8;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_646165), "auto_mixed", "sub_646165", enter_646165},
};
const bool installed = install(rows);
}  // namespace
}
