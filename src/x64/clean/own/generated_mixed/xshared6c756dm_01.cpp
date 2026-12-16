// xshared6c756dm_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared6c756dm_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared6c756dm {
namespace {
// 6C756D
// to be polished: plain form, because: stack at ret
void enter_6C756D(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    setLow(eax, u8(eax) & 0);
at6C7570:
    eax = memory<u32>(esi + 0xA8);
    if (eax == 0) goto at6C7658;
    ecx = memory<u32>(esi + 0xAC);
    ecx -= eax;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx >= eax) goto at6C7658;
    eax = memory<u32>(esi + 0xA8);
    if (eax == 0) goto at6C75C6;
    ecx = memory<u32>(esi + 0xAC);
    ecx -= eax;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx < eax) goto at6C75CB;
at6C75C6:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_6C756D + 0x5E);  // LIBCRT_unmatched_00bf6713
at6C75CB:
    eax = memory<u32>(esi + 0xA8);
    ecx = memory<u32>(eax + ebp);
    edx = memory<u32>(esp + 0x1C);
    if (memory<u32>(ecx + 0x9D4) != edx) goto at6C764D;
    edi = eax;
    if (edi <= memory<u32>(esi + 0xAC)) goto at6C75EF;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_6C756D + 0x82);  // LIBCRT_unmatched_00bf6713
at6C75EF:
    edi += ebp;
    if (edi > memory<u32>(esi + 0xAC)) goto at6C7601;
    if (edi >= memory<u32>(esi + 0xA8)) goto at6C7606;
at6C7601:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_6C756D + 0x99);  // LIBCRT_unmatched_00bf6713
at6C7606:
    edx = memory<u32>(esi + 0xAC);
    eax = edi + 0x14;
    if (eax == edx) goto at6C763C;
    ecx = eax - 0x14;
at6C7616:
    edi = memory<u32>(eax);
    memory<u32>(ecx) = edi;
    edi = memory<u32>(eax + 4);
    memory<u32>(ecx + 4) = edi;
    edi = memory<u32>(eax + 8);
    memory<u32>(ecx + 8) = edi;
    edi = memory<u32>(eax + 0xC);
    memory<u32>(ecx + 0xC) = edi;
    edi = memory<u32>(eax + 0x10);
    memory<u32>(ecx + 0x10) = edi;
    eax += 0x14u;
    ecx += 0x14u;
    if (eax != edx) goto at6C7616;
at6C763C:
    memory<u32>(esi + 0xAC) += u32(-20);
    edi = memory<u32>(esp + 0x14);
    ebx -= 1;
    ebp -= 0x14u;
at6C764D:
    ebx += 1;
    ebp += 0x14u;
    goto at6C7570;
at6C7658:
    if (edi == 0) goto at6C7667;
    memory<u32>(edi + 0x18) += 0xFFFFFFFFu;
    push(c, edi);
    enter(c, esp, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::shared::fn_6C756D + 0xFA);
at6C7667:
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 8;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_6C756D), "auto_mixed", "sub_6C756D", enter_6C756D},
};
const bool installed = install(rows);
}  // namespace
}
