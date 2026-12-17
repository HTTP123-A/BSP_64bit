// xshared505620m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared505620m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared505620m {
namespace {
// 505620
// to be polished: plain form, because: stack at ret
void enter_505620(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    eax = 1;
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_ReserveNativeLoadingJobPointers, game::exe::fn::shared::fn_505620 + 0xD);  // ReserveNativeLoadingJobPointers
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(esi);
    eax = eax + edx * 4;
    if (eax == 0) goto at50563B;
    memory<u32>(eax) = edi;
at50563B:
    memory<u32>(esi + 4) += 1;
    ecx = memory<u32>(esp + 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x10u;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_505620), "auto_mixed", "sub_505620", enter_505620},
};
const bool installed = install(rows);
}  // namespace
}
