// xnetwork8e24f0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork8e24f0o_calls.h"
#include "../auto/plain_support.h"

namespace game::xnetwork8e24f0o {
namespace {
// 8E24F0
// to be polished: plain form, because: plain form asked for
void enter_8E24F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, ebp);
    ebp = esp;
    push(c, 0xFFFFFFFFu);
    push(c, 0xDD62C8u);
    push(c, 0xBFB8F0u);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x18u;
    push(c, ebx);
    push(c, esi);
    push(c, edi);
    memory<u32>(ebp - 0x18) = esp;
    memory<u32>(ebp - 0x28) = 0x1000u;
    memory<u32>(ebp - 0x24) = edx;
    memory<u32>(ebp - 0x20) = ecx;
    eax = 0;
    memory<u32>(ebp - 0x1C) = eax;
    memory<u32>(ebp - 4) = eax;
    ecx = ebp - 0x28;
    push(c, ecx);
    push(c, 4);
    push(c, eax);
    push(c, 0x406D1388u);
    enter(c, esp, memory<u32>(0xCE2280u), 0x8E253Du);
    goto at8E2546;
at8E2546:
    memory<u32>(ebp - 4) = 0xFFFFFFFFu;
    ecx = memory<u32>(ebp - 0x10);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {0x8E24F0, "auto_network", "Thread_SetDebugName", enter_8E24F0},
};
const bool installed = install(rows);
}  // namespace
}
