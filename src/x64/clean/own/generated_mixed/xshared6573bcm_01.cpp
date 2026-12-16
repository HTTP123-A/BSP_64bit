// xshared6573bcm_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared6573bcm_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared6573bcm {
namespace {
// 6573BC
// to be polished: plain form, because: stack at ret
void enter_6573BC(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &esi = c.esi;
    u32& esp = c.esp;
    eax = memory<u32>(esi + 4);
    eax += 0xCu;
    esi = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_6573BC), "auto_mixed", "sub_6573BC", enter_6573BC},
};
const bool installed = install(rows);
}  // namespace
}
