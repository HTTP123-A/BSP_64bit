// xshared889931m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared889931m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared889931m {
namespace {
// 88D6C0
// to be polished: plain form, because: stack at ret
void enter_88D6C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    ecx = memory<u32>(esp + 0x508);
    edi = pop(c);
    eax = esi;
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp += 0x504u;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_88D6C0), "auto_mixed", "sub_88D6C0", enter_88D6C0},
};
const bool installed = install(rows);
}  // namespace
}
