// xscripta6b640_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscripta6b640_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xscripta6b640_lc5 {
namespace {
// A6B6D0
// to be polished: plain form, because: plain form asked for
void enter_A6B6D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    goto atA6B6D0;
atA69330:
    push(c, esi);
    esi = ecx;
    eax = memory<u32>(esi + 0x70);
    if (eax == 0) goto atA6934B;
    memory<u32>(eax + 0x44) = edx;
    eax = memory<u32>(esi + 0x70);
    push(c, 1);
    eax += 4;
    push(c, eax);
    enter(c, esp, 0xC03570u, 0xA6934Bu);
atA6934B:
    ecx = memory<u32>(esi + 0x10);
    memory<u8>(esi + 6) = u8(u8(edx));
    if (memory<u32>(ecx + 0x58) == 0) goto atA69367;
    push(c, edx);
    enter(c, esp, 0xA692B0u, 0xA6935Du);  // resetstack
    edx = memory<u32>(esi + 0x10);
    eax = memory<u32>(edx + 0x58);
    ecx = esi;
    enter(c, esp, eax, 0xA69367u);
atA69367:
    push(c, 1);
    enter(c, esp, 0xBFBDBBu, 0xA6936Eu);
    x32::trap(c, 0xA6936Eu); return;
atA6B640:
    push(c, esi);
    esi = ecx;
    eax = memory<u32>(esi + 0x74);
    if (eax == 0) goto atA6B6B5;
    push(c, edi);
    edi = memory<u32>(esi + 0x20);
    edi += eax;
    if (memory<u32>(edi + 8) == 6) goto atA6B660;
    edx = 5;
    enter(c, esp, 0xA69330u, 0xA6B660u);
atA6B660:
    eax = memory<u32>(esi + 8);
    ecx = memory<u32>(eax - 0x10);
    memory<u32>(eax) = ecx;
    edx = memory<u32>(eax - 0xC);
    memory<u32>(eax + 4) = edx;
    ecx = memory<u32>(eax - 8);
    memory<u32>(eax + 8) = ecx;
    eax = memory<u32>(esi + 8);
    edx = memory<u32>(edi);
    eax -= 0x10u;
    memory<u32>(eax) = edx;
    ecx = memory<u32>(edi + 4);
    memory<u32>(eax + 4) = ecx;
    edx = memory<u32>(edi + 8);
    memory<u32>(eax + 8) = edx;
    eax = memory<u32>(esi + 0x1C);
    eax -= memory<u32>(esi + 8);
    edi = pop(c);
    if (s32(eax) > 16) goto atA6B6A2;
    edx = 1;
    ecx = esi;
    enter(c, esp, 0xA68D50u, 0xA6B6A2u);  // luaD_growstack
atA6B6A2:
    memory<u32>(esi + 8) += 0x10u;
    eax = memory<u32>(esi + 8);
    push(c, 1);
    edx = eax - 0x20;
    ecx = esi;
    enter(c, esp, 0xA69580u, 0xA6B6B5u);
atA6B6B5:
    ecx = esi;
    edx = 2;
    esi = pop(c);
    goto atA69330;
atA6B6D0:
    push(c, ebp);
    ebp = esp;
    edx = memory<u32>(ebp + 0xC);
    push(c, edi);
    edi = memory<u32>(ebp + 8);
    eax = ebp + 0x10;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0xA6BC20u, 0xA6B6E5u);  // luaO_pushvfstring
    push(c, eax);
    enter(c, esp, 0xA6B5D0u, 0xA6B6EBu);  // addinfo
    ecx = edi;
    edi = pop(c);
    ebp = pop(c);
    goto atA6B640;
}

x32::Rep rows[] = {
    {0xA6B6D0, "lanec_script", "sub_A6B6D0", enter_A6B6D0},
};
const bool installed = install(rows);
}  // namespace
}
