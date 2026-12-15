// xnetwork787aa0_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork787aa0_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xnetwork787aa0_lc5 {
namespace {
// 787AA0
// to be polished: plain form, because: plain form asked for
void enter_787AA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, edi);
    edi = ecx;
    if (memory<u8>(edi + 0x762900) == 0) goto at787AF1;
    push(c, ebx);
    ebx = memory<u32>(esp + 0x10);
    if (ebx == 0) goto at787AF0;
    push(c, esi);
    esi = memory<u32>(edi + 0x7628FC);
    push(c, esi);
    enter(c, esp, memory<u32>(0xCE2218u), 0x787AC3u);
    eax = memory<u32>(esp + 0x18);
    memory<u32>(esi + 0x18) += 1;
    push(c, 0);
    push(c, 0);
    eax += 0xFFFFFFF8u;
    push(c, eax);
    ebx += 8;
    push(c, ebx);
    ecx = edi;
    enter(c, esp, 0x787850u, 0x787ADEu);  // NetworkPacketStatistics_AccumulatePacket
    eax = memory<u32>(edi + 0x7628FC);
    memory<u32>(eax + 0x18) += 0xFFFFFFFFu;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2210u), 0x787AEFu);
    esi = pop(c);
at787AF0:
    ebx = pop(c);
at787AF1:
    edi = pop(c);
    c.esp = esp + 0x10; return;
}

x32::Rep rows[] = {
    {0x787AA0, "lanec_network", "NetworkPacketStatistics_RecordReceived", enter_787AA0},
};
const bool installed = install(rows);
}  // namespace
}
