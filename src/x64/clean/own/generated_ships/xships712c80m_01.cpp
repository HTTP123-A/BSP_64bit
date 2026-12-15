// xships712c80m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships712c80m_calls.h"
#include "../auto/plain_support.h"

namespace game::xships712c80m {
namespace {
// 720065
// to be polished: plain form, because: stack at ret
void enter_720065(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    ecx = memory<u32>(eax + ebp * 4 + 0x1A4);
    if (ecx == edi) goto at720075;
    eax = ecx + 0x10;
    goto at72007E;
at720075:
    eax = memory<u32>(eax + 0x1A4);
    eax += 0x10u;
at72007E:
    eax = memory<u32>(eax + 8);
    push(c, eax);
    ecx = esi;
    enter(c, esp, 0x7B1FB0u, 0x720089u);  // Point3Vector_PruneFromIndex
    if (memory<u8>(esp + 0x80) == 0) goto at7200ED;
    { const u32 bits = memory<u32>(0xF87574u); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(ebx + 4);
    memory<u32>(esp + 0x3C) = x0.u[0];
    { const u32 bits = memory<u32>(0xF87578u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x40) = x0.u[0];
    { const u32 bits = memory<u32>(0xF8757Cu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x44) = x0.u[0];
    x0 = {};
    memory<u16>(esp + 0x34) = u16(u16(edi));
    eax = esp + 0x34;
    memory<u32>(esp + 0x38) = edi;
    memory<u8>(esp + 0x34) = u8(0);
    memory<u16>(esp + 0x36) = u16(u16(edi));
    memory<u32>(esp + 0x48) = x0.u[0];
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x60);
    push(c, eax);
    push(c, 0xE08F80u);
    enter(c, esp, edx, 0x7200EDu);
at7200ED:
    eax = memory<u32>(0xE188A8u);
    if (memory<u32>(eax + 0x1FE4) == 2) goto at720166;
    ecx = memory<u32>(ebx + 4);
    ecx = memory<u32>(ecx + 0x34);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x13C);
    push(c, edi);
    push(c, 2);
    enter(c, esp, eax, 0x72010Eu);
    ecx = eax;
    enter(c, esp, 0x77C470u, 0x720115u);  // UnitInstance_SendRoleTransfer
    ecx = memory<u32>(ebx + 4);
    esi = memory<u32>(ecx + 0x34);
    push(c, 0x57u);
    ecx = esp + 0x50;
    enter(c, esp, 0x75B430u, 0x720126u);  // SessionMessage_ConstructBase
    memory<u16>(esp + 0x64) = u16(u16(edi));
    memory<u8>(esp + 0x66) = u8(0);
    memory<u32>(esp + 0x50) = 1;
    memory<u8>(esp + 0x68) = u8(0);
    memory<u32>(esp + 0x4C) = 0xCECCB4u;
    eax = memory<u32>(esi);
    push(c, edi);
    push(c, edi);
    edx = esp + 0x54;
    push(c, edx);
    edx = memory<u32>(eax + 0x13C);
    ecx = esi;
    memory<u32>(esp + 0x80) = edi;
    enter(c, esp, edx, 0x72015Fu);
    ecx = eax;
    enter(c, esp, 0x77C2A0u, 0x720166u);  // Session_RouteMessage
at720166:
    ecx = memory<u32>(esp + 0x6C);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x68u;
    c.esp = esp + 0x10; return;
}

x32::Rep rows[] = {
    {0x720065, "auto_ships", "sub_720065", enter_720065},
};
const bool installed = install(rows);
}  // namespace
}
