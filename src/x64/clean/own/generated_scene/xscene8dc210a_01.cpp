// xscene8dc210a_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene8dc210a_calls.h"
#include "../auto/plain_support.h"

namespace game::xscene8dc210a {
namespace {
// 8DC210
// to be polished: plain form, because: plain form asked for
void enter_8DC210(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    push(c, ecx);
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    esp -= 8;
    eax = esp;
    edi = ecx;
    memory<u32>(eax) = 0;
    ecx = memory<u32>(edi + 8);
    if (ecx != 0) goto at8DC22E;
    ecx = 0xF88C14u;
at8DC22E:
    esi = memory<u32>(esp + 0x20);
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCE59B4u;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    enter(c, esp, edx, 0x8DC250u);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    ecx = memory<u32>(edi + 0x10);
    if (ecx != 0) goto at8DC267;
    ecx = 0xF88C14u;
at8DC267:
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF1010u;  // "text"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    enter(c, esp, edx, 0x8DC285u);
    setLow(ecx, memory<u8>(edi + 0x14));
    esp -= 8;
    eax = esp;
    memory<u8>(eax + 4) = u8(u8(ecx));
    memory<u32>(eax) = 3;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xD16048u;  // "quiet"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    enter(c, esp, edx, 0x8DC2B1u);
    ebx = memory<u32>(edi + 0x18);
    esp -= 8;
    eax = esp;
    edx = 0xCE4AD0u;  // "type"
    ecx = 0;
    push(c, edx);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, 0x8DC2D4u);
    ebx = memory<u32>(edi + 0x1C);
    esp -= 8;
    eax = esp;
    edx = 0xCE7324u;  // "state"
    ecx = 0;
    push(c, edx);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, 0x8DC2F7u);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xD1603Cu;  // "positions"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 4);
    ecx = esi;
    enter(c, esp, edx, 0x8DC312u);
    eax = memory<u32>(edi + 0x24);
    ebp = edi + 0x20;
    edi = memory<u32>(eax);
    memory<u32>(esp + 0x18) = 0;
at8DC322:
    { const u32 left = ebp, right = ebp, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(ebp + 4);
    if (zero) goto at8DC32E;
    enter(c, esp, 0xBF6713u, 0x8DC32Eu);  // LIBCRT_unmatched_00bf6713
at8DC32E:
    if (edi == ebx) goto at8DC3C0;
    if (edi != memory<u32>(ebp + 4)) goto at8DC340;
    enter(c, esp, 0xBF6713u, 0x8DC340u);  // LIBCRT_unmatched_00bf6713
at8DC340:
    ecx = memory<u32>(esp + 0x18);
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 4);
    ebx = memory<u32>(edi + 8);
    push(c, ecx);
    eax = 1;
    push(c, eax);
    ecx = esi;
    enter(c, esp, edx, 0x8DC357u);
    ecx = memory<u32>(ebx);
    esp -= 8;
    { const u32 result = u32(ecx); zero = result == 0; }
    eax = esp;
    if (zero) goto at8DC37A;
    ebx = 0xCE5818u;  // "entity"
    memory<u32>(esp + 0x18) = esp;
    edx = 0;
    push(c, ebx);
    memory<u32>(eax) = 4;
    memory<u32>(eax + 4) = ecx;
    push(c, edx);
    goto at8DC398;
at8DC37A:
    ebx += 4;
    memory<u32>(eax) = 5;
    memory<u32>(eax + 4) = ebx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF8FA4u;  // "pos"
at8DC398:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    enter(c, esp, edx, 0x8DC3A1u);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 8);
    ecx = esi;
    enter(c, esp, edx, 0x8DC3AAu);
    if (edi != memory<u32>(ebp + 4)) goto at8DC3B4;
    enter(c, esp, 0xBF6713u, 0x8DC3B4u);  // LIBCRT_unmatched_00bf6713
at8DC3B4:
    edi = memory<u32>(edi);
    memory<u32>(esp + 0x18) += 1;
    goto at8DC322;
at8DC3C0:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 8);
    ecx = esi;
    enter(c, esp, edx, 0x8DC3C9u);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    ecx = pop(c);
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {0x8DC210, "auto_scene", "MapPingEntry_DescribeProperties", enter_8DC210},
};
const bool installed = install(rows);
}  // namespace
}
