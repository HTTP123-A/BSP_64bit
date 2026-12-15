// xrenderb33c20b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb33c20b_calls.h"
#include "../auto/plain_support.h"

namespace game::xrenderb33c20b {
namespace {
// B33DA0
// to be polished: plain form, because: plain form asked for
void enter_B33DA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    x0 = {};
    push(c, esi);
    esi = ecx;
    push(c, edi);
    edi = esi + 0x14;
    memory<u32>(esi) = 0xD5F1F0u;
    memory<u8>(esi + 4) = u8(0);
    memory<u8>(esi + 5) = u8(0);
    memory<u32>(esi + 8) = 0;
    memory<u32>(edi) = 0;
    setLow(ecx, 0);
    memory<u32>(0x108D6E4u) = x0.u[0];
    enter(c, esp, 0xBD1970u, 0xB33DD4u);  // Event_Create
    setLow(ecx, 0);
    memory<u32>(esi + 0xC) = eax;
    enter(c, esp, 0xBD1970u, 0xB33DDEu);  // Event_Create
    push(c, edi);
    push(c, 4);
    push(c, esi);
    push(c, 0xB33C20u);
    push(c, 0);
    push(c, 0);
    memory<u32>(esi + 0x10) = eax;
    enter(c, esp, memory<u32>(0xCE2238u), 0xB33DF4u);
    push(c, 0xFFFFFFFEu);
    push(c, eax);
    memory<u32>(esi + 8) = eax;
    enter(c, esp, memory<u32>(0xCE22A0u), 0xB33E00u);
    eax = memory<u32>(esi + 8);
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE22CCu), 0xB33E0Au);
    edi = pop(c);
    eax = esi;
    esi = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {0xB33DA0, "auto_render", "RendererControlWorker_Construct", enter_B33DA0},
};
const bool installed = install(rows);
}  // namespace
}
