// xsharedc0706fm_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedc0706fm_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedc0706fm {
namespace {
// C0706F
// to be polished: plain form, because: stack pointer: mov esp, dword ptr [ebp - 0x18]
void enter_C0706F(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esp = memory<u32>(ebp - 0x18);
    enter(c, esp, game::exe::fn::other::fn_C0522E, game::exe::fn::shared::fn_C0706F + 0x8);
    memory<u32>(eax + 0x20C) &= 0;
    esi = memory<u32>(ebp + 0x14);
    edi = memory<u32>(ebp + 0xC);
    if (s32(memory<u32>(esi + 4)) > 128) goto atC07093;
    ecx = u32(s32(s8(memory<u8>(edi + 8))));
    goto atC07096;
atC07093:
    ecx = memory<u32>(edi + 8);
atC07096:
    ebx = memory<u32>(esi + 0x10);
    memory<u32>(ebp - 0x20) &= 0;
atC0709D:
    eax = memory<u32>(ebp - 0x20);
    if (eax >= memory<u32>(esi + 0xC)) goto atC070BD;
    eax = eax * 0x14u;
    eax += ebx;
    edx = memory<u32>(eax + 4);
    if (s32(ecx) <= s32(edx)) goto atC070F1;
    if (s32(ecx) > s32(memory<u32>(eax + 8))) goto atC070F1;
    eax = memory<u32>(esi + 8);
    ecx = memory<u32>(eax + edx * 8 + 8);
atC070BD:
    push(c, ecx);
    push(c, esi);
    push(c, 0);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::fn_C069A2, game::exe::fn::shared::fn_C0706F + 0x58);
    esp += 0x10u;
    memory<u32>(ebp - 0x1C) &= 0;
    memory<u32>(ebp - 4) &= 0;
    esi = memory<u32>(ebp + 8);
    memory<u32>(ebp - 4) = u32(-2);
    memory<u32>(ebp + 0x10) = 0;
    enter(c, esp, game::exe::fn::other::fn_C070FC, game::exe::fn::shared::fn_C0706F + 0x79);
    eax = memory<u32>(ebp - 0x1C);
    enter(c, esp, game::exe::fn::other::SEH_epilog4, game::exe::fn::shared::fn_C0706F + 0x81);  // __SEH_epilog4
    c.esp = esp + 4; return;
atC070F1:
    ++memory<u32>(ebp - 0x20);
    goto atC0709D;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_C0706F), "auto_mixed", "sub_C0706F", enter_C0706F},
};
const bool installed = install(rows);
}  // namespace
}
