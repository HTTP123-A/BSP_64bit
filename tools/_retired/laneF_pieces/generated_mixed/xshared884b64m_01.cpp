// xshared884b64m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared884b64m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared884b64m {
namespace {
// 885458
// to be polished: plain form, because: stack at ret
void enter_885458(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    u32& esp = c.esp;
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_885458 + 0x7);  // NativeString_FromInt
    eax = esi;
    esi = pop(c);
    ecx = pop(c);
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_885458), "auto_mixed", "sub_885458", enter_885458},
};
const bool installed = install(rows);
}  // namespace
}
