// xnetwork8e24f0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork8e24f0o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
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
    push(c, game::exe::var::rdata::rdata_DD62C8);
    push(c, game::exe::fn::other::except_handler3);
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
    push(c, floatBits(3.704317f));
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_RaiseException), game::exe::fn::other::BSP_Thread_SetDebugName + 0x4D);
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
    {s32(game::exe::fn::other::BSP_Thread_SetDebugName), "auto_network", "Thread_SetDebugName", enter_8E24F0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_008E24F0 = &::game::xnetwork8e24f0o::enter_8E24F0; extern "C" void k3_008E24F0(x32::Cpu& c) { k3a_008E24F0(c); }   // K3 direct target (batch 6: adapter of this module)
