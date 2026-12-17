// xnetwork787aa0_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork787aa0_lc5_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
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
    enter(c, esp, memory<u32>(game::exe::var::imports::enterCriticalSection), game::exe::fn::network::BSP_NetworkPacketStatistics_RecordReceived + 0x23);
    eax = memory<u32>(esp + 0x18);
    memory<u32>(esi + 0x18) += 1;
    push(c, 0);
    push(c, 0);
    eax += u32(-8);
    push(c, eax);
    ebx += 8;
    push(c, ebx);
    ecx = edi;
    enter(c, esp, game::exe::fn::network::BSP_NetworkPacketStatistics_AccumulatePacket, game::exe::fn::network::BSP_NetworkPacketStatistics_RecordReceived + 0x3E);  // NetworkPacketStatistics_AccumulatePacket
    eax = memory<u32>(edi + 0x7628FC);
    memory<u32>(eax + 0x18) += 0xFFFFFFFFu;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::network::BSP_NetworkPacketStatistics_RecordReceived + 0x4F);
    esi = pop(c);
at787AF0:
    ebx = pop(c);
at787AF1:
    edi = pop(c);
    c.esp = esp + 0x10; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_NetworkPacketStatistics_RecordReceived), "lanec_network", "NetworkPacketStatistics_RecordReceived", enter_787AA0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00787AA0 = &::game::xnetwork787aa0_lc5::enter_787AA0; extern "C" void k3_00787AA0(x32::Cpu& c) { k3a_00787AA0(c); }   // K3 direct target (batch 6: adapter of this module)
