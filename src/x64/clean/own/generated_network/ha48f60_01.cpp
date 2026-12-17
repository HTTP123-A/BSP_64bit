// by hand: fix_network, 15.12.2026; the judge: weak
#include "ha48f60_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ha48f60 {
namespace {
// A48F60
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_A48F60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false;
    esp -= 0x88u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    edx = esp + 0x18;
    push(c, edx);
    ebx = ecx;
    eax = memory<u32>(ebx + 0x78);
    edx = esp + 0x14;
    memory<u32>(esp + 0x14) = 0x10u;
    ecx = memory<u32>(eax);
    push(c, edx);
    push(c, eax);
    eax = memory<u32>(ecx + 0x30);
    enter(c, esp, eax, game::exe::fn::sound::BSP_XLiveVoice_ApplyMuteListToRemoteTalkers + 0x29);
    eax = memory<u32>(esp + 0x10);
    edi = 0;
    ebp = ebx + 0x108;
atA48F95:
    if (memory<u32>(ebp) == 0) goto atA48FEB;
    esi = 0;
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    if (carry || zero) goto atA48FE0;
atA48FA1:
    edx = memory<u32>(esp + esi * 8 + 0x1C);
    eax = memory<u32>(esp + esi * 8 + 0x18);
    ecx = esp + 0x14;
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::XUserMuteListQuery, game::exe::fn::sound::BSP_XLiveVoice_ApplyMuteListToRemoteTalkers + 0x56);  // XUserMuteListQuery
    edx = memory<u32>(esp + 0x14);
    eax = memory<u32>(ebx + 0x78);
    ecx = memory<u32>(eax);
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    push(c, edx);
    edx = memory<u32>(esp + esi * 8 + 0x20);
    push(c, edi);
    push(c, edx);
    edx = memory<u32>(esp + esi * 8 + 0x24);
    push(c, edx);
    push(c, eax);
    eax = memory<u32>(ecx + 0x48);
    enter(c, esp, eax, game::exe::fn::sound::BSP_XLiveVoice_ApplyMuteListToRemoteTalkers + 0x75);
    eax = memory<u32>(esp + 0x10);
    esi += 1;
    if (esi < eax) goto atA48FA1;
atA48FE0:
    edi += 1;
    ebp += 4;
    if (edi < 1) goto atA48F95;
atA48FEB:
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0x88u;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_XLiveVoice_ApplyMuteListToRemoteTalkers), "auto_network", "XLiveVoice_ApplyMuteListToRemoteTalkers", enter_A48F60},
};
extern "C" const x32::Fn k3a_00A48F60 = enter_A48F60; extern "C" void k3_00A48F60(x32::Cpu& c) { k3a_00A48F60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
