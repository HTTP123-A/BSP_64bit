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
    memory<u32>(eax + 4) = 0xCFEA04u;
    memory<u32>(eax) = 0xCFEA2Cu;
    memory<u32>(eax + 4) = 0xCFEA28u;  // "`]s"
    memory<u32>(0x10904F8u) = eax;
    goto at736D8D;
at736D83:
    memory<u32>(0x10904F8u) = 0;
at736D8D:
    eax = memory<u32>(0x10904F8u);
    if (eax == 0) goto at736D9B;
    eax += 4;
    goto at736D9D;
at736D9B:
    eax = 0;
at736D9D:
    push(c, eax);
    enter(c, esp, 0x415350u, 0x736DA3u);  // SingletonLifetime_GetManager
    ecx = eax;
    enter(c, esp, 0xBD0C30u, 0x736DAAu);  // SingletonLifetime_Register
    if (esi == 0) goto at736DB9;
    memory<u32>(esi + 0x18) += 0xFFFFFFFFu;
    push(c, esi);
    enter(c, esp, memory<u32>(0xCE2210u), 0x736DB9u);
at736DB9:
    eax = memory<u32>(0x10904F8u);
    esi = pop(c);
    ecx = memory<u32>(esp + 8);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x14u;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {0x736874, "auto_mixed", "sub_736874", enter_736874},
    {0x736D61, "auto_mixed", "sub_736D61", enter_736D61},
};
const bool installed = install(rows);
}  // namespace
}
