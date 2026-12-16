// xshared736874m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared736874m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared736874m {
namespace {
// 736874
// to be polished: plain form, because: stack at ret
void enter_736874(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x18u;
    c.esp = esp + 4; return;
}

// 736D61
// to be polished: plain form, because: stack at ret
void enter_736D61(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    u32& esp = c.esp;
    esp += 4;
    if (eax == 0) goto at736D83;
    memory<u32>(eax + 4) = game::exe::var::rdata::rdata_CFEA04;
    memory<u32>(eax) = game::exe::var::rdata::rdata_CFEA2C;
    memory<u32>(eax + 4) = game::exe::var::rdata::rdata_CFEA28;  // "`]s"
    memory<u32>(game::exe::var::singleton010904F8::at) = eax;
    goto at736D8D;
at736D83:
    memory<u32>(game::exe::var::singleton010904F8::at) = 0;
at736D8D:
    eax = memory<u32>(game::exe::var::singleton010904F8::at);
    if (eax == 0) goto at736D9B;
    eax += 4;
    goto at736D9D;
at736D9B:
    eax = 0;
at736D9D:
    push(c, eax);
    enter(c, esp, game::exe::fn::shared::getSingletons, game::exe::fn::shared::fn_736D61 + 0x42);  // SingletonLifetime_GetManager
    ecx = eax;
    enter(c, esp, game::exe::fn::scene::endSingleton, game::exe::fn::shared::fn_736D61 + 0x49);  // SingletonLifetime_Register
    if (esi == 0) goto at736DB9;
    memory<u32>(esi + 0x18) += 0xFFFFFFFFu;
    push(c, esi);
    enter(c, esp, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::shared::fn_736D61 + 0x58);
at736DB9:
    eax = memory<u32>(game::exe::var::singleton010904F8::at);
    esi = pop(c);
    ecx = memory<u32>(esp + 8);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x14u;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_736874), "auto_mixed", "sub_736874", enter_736874},
    {s32(game::exe::fn::shared::fn_736D61), "auto_mixed", "sub_736D61", enter_736D61},
};
const bool installed = install(rows);
}  // namespace
}
