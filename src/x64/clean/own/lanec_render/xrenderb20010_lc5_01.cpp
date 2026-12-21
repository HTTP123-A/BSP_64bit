// xrenderb20010_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb20010_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xrenderb20010_lc5 {
namespace {
// B20010
// to be polished: plain form, because: plain form asked for
void enter_B20010(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false;
    esp -= 0x10u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    edi = ecx;
    eax = memory<u32>(edi + 0x1990);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 0x18);
    push(c, 0x16u);
    push(c, 0);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::render::BSP_D3D9Renderer_HasAdapterMode + 0x1B);
    ebx = eax;
    esi = 0;
    { const u32 result = u32(ebx); carry = false; zero = result == 0; }
    if (carry || zero) goto atB20073;
    ebp = memory<u32>(esp + 0x28);
    goto atB20040;
atB20040:
    eax = memory<u32>(edi + 0x1990);
    ecx = memory<u32>(eax);
    edx = esp + 0x10;
    push(c, edx);
    push(c, esi);
    push(c, 0x16u);
    push(c, 0);
    push(c, eax);
    eax = memory<u32>(ecx + 0x1C);
    enter(c, esp, eax, game::exe::fn::render::BSP_D3D9Renderer_HasAdapterMode + 0x48);
    if (eax != 0) goto atB2006C;
    ecx = memory<u32>(esp + 0x24);
    if (ecx != memory<u32>(esp + 0x10)) goto atB2006C;
    if (ebp == memory<u32>(esp + 0x14)) goto atB2007F;
atB2006C:
    esi += 1;
    if (esi < ebx) goto atB20040;
atB20073:
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    setLow(eax, 0);
    ebx = pop(c);
    esp += 0x10u;
    c.esp = esp + 0xC; return;
atB2007F:
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    setLow(eax, 1);
    ebx = pop(c);
    esp += 0x10u;
    c.esp = esp + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_D3D9Renderer_HasAdapterMode), "lanec_render", "D3D9Renderer_HasAdapterMode", enter_B20010},
};
const bool installed = install(rows);
}  // namespace
}
