// xshared736369m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared736369m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared736369m {
namespace {
// 736369
// to be polished: plain form, because: stack at ret
void enter_736369(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    u32& esp = c.esp;
    ecx = memory<u32>(game::exe::var::data::registry);
    if (ecx == 0) goto at73637B;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::shared::fn_736369 + 0x12);
at73637B:
    memory<u32>(game::exe::var::data::registry) = 0;
    if (esi == 0) goto at736394;
    memory<u32>(esi + 0x18) += 0xFFFFFFFFu;
    push(c, esi);
    enter(c, esp, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::shared::fn_736369 + 0x2B);
at736394:
    esi = pop(c);
    ecx = memory<u32>(esp + 8);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x14u;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_736369), "auto_mixed", "sub_736369", enter_736369},
};
const bool installed = install(rows);
}  // namespace
}
