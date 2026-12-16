// xshared737461m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared737461m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared737461m {
namespace {
// 737461
// to be polished: plain form, because: stack at ret
void enter_737461(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::shared::forgetSingleton, game::exe::fn::shared::fn_737461 + 0x8);  // SingletonLifetime_Unregister
    memory<u32>(game::exe::var::data::data_109CF00) = 0;
    if (esi == 0) goto at737482;
    memory<u32>(esi + 0x18) += 0xFFFFFFFFu;
    push(c, esi);
    enter(c, esp, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::shared::fn_737461 + 0x21);
at737482:
    ecx = memory<u32>(esp + 0x14);
    memory<u32>(edi) = game::exe::vtable::NoTable;  // "@$A"
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x18u;
    c.esp = esp + 4; return;
}

// 74656B
// to be polished: plain form, because: stack at ret
void enter_74656B(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    ecx = memory<u32>(esp + 0x44);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0x40u;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_737461), "auto_mixed", "sub_737461", enter_737461},
    {s32(game::exe::fn::shared::fn_74656B), "auto_mixed", "sub_74656B", enter_74656B},
};
const bool installed = install(rows);
}  // namespace
}
