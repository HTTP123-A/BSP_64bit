// xnetworka391a0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka391a0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xnetworka391a0b {
namespace {
// A391A0
// to be polished: plain form, because: plain form asked for
void enter_A391A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    esp -= 0x14u;
    push(c, esi);
    esi = ecx;
    if (memory<u8>(esi + 0x818) == 0) goto atA392F0;
    if (memory<u8>(esi + 0x861) != 0) goto atA392F0;
    push(c, edi);
    edi = esi + 4;
    push(c, ebp);
    goto atA391D0;
atA391D0:
    edx = memory<u32>(esi + 0x858);
    push(c, 0);
    push(c, 0x800u);
    push(c, edi);
    eax = esp + 0x1C;
    push(c, eax);
    ecx = esp + 0x1C;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::data::data_F8ABDC);
    push(c, edx);
    enter(c, esp, game::exe::fn::network::BSP_NetworkConsoleSend_ReceivePacket, game::exe::fn::network::BSP_cNetworkConsole_PumpReceive + 0x54);  // NetworkConsoleSend_ReceivePacket
    ebp = eax;
    if (s32(ebp) < 0) goto atA39270;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 4);
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esi + 0x819) = u8(0);
    enter(c, esp, edx, game::exe::fn::network::BSP_cNetworkConsole_PumpReceive + 0x6F);
    { const u32 result = u32(eax); zero = result == 0; }
    push(c, ebp);
    push(c, edi);
    if (zero) goto atA39225;
    ecx = memory<u32>(esp + 0x14);
    edx = memory<u32>(esi);
    edx = memory<u32>(edx);
    push(c, ecx);
    push(c, eax);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::network::BSP_cNetworkConsole_PumpReceive + 0x83);
    goto atA391D0;
atA39225:
    eax = memory<u32>(esp + 0x18);
    ecx = memory<u32>(esp + 0x1C);
    edx = memory<u32>(esp + 0x20);
    memory<u32>(esi + 0x808) = eax;
    eax = memory<u32>(esp + 0x24);
    memory<u32>(esi + 0x80C) = ecx;
    memory<u32>(esi + 0x810) = edx;
    edx = memory<u32>(esi);
    edx = memory<u32>(edx);
    memory<u32>(esi + 0x814) = eax;
    eax = memory<u32>(esp + 0x14);
    push(c, eax);
    push(c, 0);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::network::BSP_cNetworkConsole_PumpReceive + 0xBC);
    goto atA391D0;
atA39261:
    edx = memory<u32>(edx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::network::BSP_cNetworkConsole_PumpReceive + 0xC7);
    goto atA39270;
atA39270:
    edx = memory<u32>(esi + 0x858);
    push(c, 1);
    push(c, 0x800u);
    push(c, edi);
    eax = esp + 0x1C;
    push(c, eax);
    ecx = esp + 0x1C;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::data::data_F8ABDC);
    push(c, edx);
    enter(c, esp, game::exe::fn::network::BSP_NetworkConsoleSend_ReceivePacket, game::exe::fn::network::BSP_cNetworkConsole_PumpReceive + 0xF4);  // NetworkConsoleSend_ReceivePacket
    ebp = eax;
    if (s32(ebp) < 0) goto atA392EE;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 4);
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::network::BSP_cNetworkConsole_PumpReceive + 0x108);
    { const u32 result = u32(eax); zero = result == 0; }
    push(c, ebp);
    push(c, edi);
    if (zero) goto atA392B8;
    ecx = memory<u32>(esp + 0x14);
    edx = memory<u32>(esi);
    push(c, ecx);
    push(c, eax);
    goto atA39261;
atA392B8:
    eax = memory<u32>(esp + 0x18);
    ecx = memory<u32>(esp + 0x1C);
    edx = memory<u32>(esp + 0x20);
    memory<u32>(esi + 0x808) = eax;
    eax = memory<u32>(esp + 0x24);
    memory<u32>(esi + 0x80C) = ecx;
    memory<u32>(esi + 0x810) = edx;
    edx = memory<u32>(esi);
    memory<u32>(esi + 0x814) = eax;
    eax = memory<u32>(esp + 0x14);
    push(c, eax);
    push(c, 0);
    goto atA39261;
atA392EE:
    ebp = pop(c);
    edi = pop(c);
atA392F0:
    esi = pop(c);
    esp += 0x14u;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_cNetworkConsole_PumpReceive), "auto_network", "cNetworkConsole_PumpReceive", enter_A391A0},
};
const bool installed = install(rows);
}  // namespace
}
